"""Test XShell's FTP server and clock sync.

Usage: python tools/test_ftp.py                  boot out/Release/XShell.xbe in xemu
       python tools/test_ftp.py --unplugged      the same, the cable put in late
       python tools/test_ftp.py --host 1.2.3.4   against a running console

In xemu the console's clock is started in 2005, so a new file dated today shows
that the clock was set from the internet (which this PC must be able to reach).
The emulator's disk is not written. On a console only a folder named ftptest on
E: is made, and it is removed again.
"""
import argparse
import ftplib
import io
import os
import shutil
import subprocess
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

import xemu_test

ROOT = Path(__file__).resolve().parent.parent
PORT = 2121
FAILED = []


def check(name, ok, detail=""):
    print(("ok    " if ok else "FAIL  ") + name + (f"  ({detail})" if detail and not ok else ""))
    if not ok:
        FAILED.append(name)


def refused(name, action):
    try:
        action()
    except ftplib.error_perm:
        check(name, True)
    except ftplib.all_errors as error:
        check(name, False, repr(error))
    else:
        check(name, False, "it was allowed")


def connect(host, port, password="xbox", user="xbox"):
    ftp = ftplib.FTP()
    ftp.connect(host, port, timeout=20)
    ftp.login(user, password)
    return ftp


def account(host, port, qmp):
    """The user and password are read from xlaunch.ini when XShell starts."""
    ftp = connect(host, port)
    ftp.cwd("/C")
    text = "\ufeff"
    if "xlaunch.ini" in listing(ftp, ""):
        old = io.BytesIO()
        ftp.retrbinary("RETR xlaunch.ini", old.write)
        text = old.getvalue().decode("utf-16-le")
    lines = [line for line in text.split("\r\n") if line and not line.startswith("Ftp")]
    lines += ['FtpUser="tester"', 'FtpPassword="secret 1"']
    ftp.storbinary("STOR xlaunch.ini",
                   io.BytesIO(("\r\n".join(lines) + "\r\n").encode("utf-16-le")))
    ftp.quit()
    time.sleep(3)  # for the disk cache
    qmp.call("system_reset")
    time.sleep(5)

    changed = None
    for _ in range(90):
        try:
            changed = connect(host, port, "secret 1", "tester")
            break
        except (OSError, EOFError, ftplib.Error):
            time.sleep(1)
    check("the account in xlaunch.ini signs in after a restart", changed is not None)
    if changed:
        changed.quit()
    try:
        connect(host, port).close()
        check("xbox/xbox no longer does", False, "it was allowed")
    except ftplib.all_errors:
        check("xbox/xbox no longer does", True)


def listing(ftp, path):
    lines = []
    ftp.retrlines(f"LIST {path}", lines.append)
    return {line.split(None, 8)[8]: line for line in lines}


def many_files(ftp, count=60):
    """Lots of small files, as a theme is: every copy and listing takes a new data
    connection, and none may be turned away or kept waiting."""
    busy, slowest, started = [], 0.0, time.time()
    for number in range(count):
        for action in (lambda: ftp.storbinary(f"STOR {number}.tmp", io.BytesIO(b"x" * 500)),
                       lambda: ftp.retrlines("LIST", lambda line: None)):
            began = time.time()
            while True:
                try:
                    action()
                    break
                except ftplib.error_temp as error:
                    busy.append(str(error))
                    if len(busy) > 20:
                        check(f"{count} small files in a row", False, f"{number} done, {error}")
                        return
                    time.sleep(3)
            slowest = max(slowest, time.time() - began)
    print(f"      {count} small files in {time.time() - started:.1f} s, "
          f"the slowest step {slowest:.1f} s")
    check(f"{count} small files in a row, none turned away", not busy, f"{len(busy)}: {busy[:1]}")
    check("no copy or listing is kept waiting", slowest < 2, f"{slowest:.1f} s")
    for number in range(count):
        ftp.delete(f"{number}.tmp")


def run(host, port, emulator):
    ftp = None
    for _ in range(90):
        try:
            ftp = connect(host, port)
            break
        except (OSError, EOFError, ftplib.Error):
            time.sleep(1)
    check("connects and signs in", ftp is not None)
    if ftp is None:
        return

    try:
        connect(host, port, "wrong").close()
        check("a wrong password is refused", False, "it was allowed")
    except ftplib.all_errors:
        check("a wrong password is refused", True)
    time.sleep(3)  # after a wrong one everyone waits

    drives = sorted(listing(ftp, "/"))
    print("      drives:", " ".join(drives))
    check("the hard disk's drives are listed", {"C", "E", "X", "Y", "Z"} <= set(drives), drives)
    if emulator:
        check("the disc is listed", "D" in drives, drives)
        ftp.cwd("/D")
        check("the disc's files are listed", "default.xbe" in listing(ftp, ""), "")
        out = io.BytesIO()
        ftp.retrbinary("RETR default.xbe", out.write)
        check("a file comes off the disc whole",
              out.getvalue() == (ROOT / "out/Release/XShell.xbe").read_bytes(), len(out.getvalue()))
        refused("the disc can't be written",
                lambda: ftp.storbinary("STOR new.txt", io.BytesIO(b"x")))
    check("a drive's files are listed", bool(listing(ftp, "/C")))

    ftp.cwd("/E")
    if "ftptest" in listing(ftp, ""):
        ftp.cwd("/E/ftptest")
        for name in listing(ftp, ""):
            ftp.delete(name)
        ftp.cwd("/E")
        ftp.rmd("ftptest")
    ftp.mkd("ftptest")
    ftp.cwd("ftptest")
    check("MKD, CWD and PWD", ftp.pwd() == "/E/ftptest", ftp.pwd())

    many_files(ftp)

    data = os.urandom(3 * 1024 * 1024 + 123)
    started = time.time()
    ftp.storbinary("STOR big.bin", io.BytesIO(data))
    up = time.time() - started
    check("SIZE", ftp.size("big.bin") == len(data), ftp.size("big.bin"))
    out = io.BytesIO()
    started = time.time()
    ftp.retrbinary("RETR big.bin", out.write)
    down = time.time() - started
    check("STOR then RETR gives the same bytes", out.getvalue() == data, len(out.getvalue()))
    check("an upload doesn't stall", len(data) / up > 500e3, f"{len(data) / up / 1e3:.0f} KB/s")
    print(f"      {len(data) / up / 1e6:.1f} MB/s up, {len(data) / down / 1e6:.1f} MB/s down")
    out = io.BytesIO()
    ftp.retrbinary("RETR big.bin", out.write, rest=1000000)
    check("REST resumes", out.getvalue() == data[1000000:], len(out.getvalue()))
    ftp.storbinary("STOR empty.bin", io.BytesIO(b""))
    check("an empty file", ftp.size("empty.bin") == 0)
    check("NLST", sorted(ftp.nlst()) == ["big.bin", "empty.bin"], ftp.nlst())

    written = datetime.strptime(ftp.sendcmd("MDTM empty.bin")[4:], "%Y%m%d%H%M%S")
    off = abs((datetime.now(timezone.utc).replace(tzinfo=None) - written).total_seconds())
    check("the clock was set from the internet (a new file is dated now)", off < 120,
          f"file dated {written}")

    ftp.rename("big.bin", "moved.bin")
    check("RNFR and RNTO", sorted(ftp.nlst()) == ["empty.bin", "moved.bin"], ftp.nlst())
    refused("no path out of a drive", lambda: ftp.size("..\\..\\x"))
    refused("a drive can't be removed", lambda: ftp.rmd("/E"))
    refused("nothing can be made at the top", lambda: ftp.mkd("/Q"))
    refused("PORT is not offered", lambda: ftp.sendcmd("PORT 10,0,0,1,4,1"))
    refused("a missing file", lambda: ftp.size("nothing.bin"))
    ftp.delete("moved.bin")
    ftp.delete("empty.bin")
    ftp.cwd("..")
    ftp.rmd("ftptest")
    check("DELE and RMD", "ftptest" not in listing(ftp, ""))

    second = connect(host, port)
    check("two at once", "C" in listing(second, "/") and ftp.pwd() == "/E")
    second.quit()
    ftp.quit()


def boot(paused=False):
    """XShell from a disc image in xemu, with networking and a monitor."""
    work = ROOT / "out" / "test_ftp"
    work.mkdir(parents=True, exist_ok=True)
    iso = xemu_test.make_iso(ROOT / "out" / "Release" / "XShell.xbe", work, "ftp")
    config = xemu_test.config(work, iso)
    text = config.read_text(encoding="utf-8").replace("[net]\nenable = false",
                                                      "[net]\nenable = true")
    config.write_text(text, encoding="utf-8")
    return work, subprocess.Popen(
        [str(xemu_test.KIT / "xemu.exe"), "-config_path", str(config), "-snapshot",
         "-rtc", "base=2005-03-04T12:00:00",
         "-qmp", f"tcp:127.0.0.1:{xemu_test.PORT},server,nowait"]
        + (["-S"] if paused else []),
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def forward(qmp):
    """Forwards this PC's ports to XShell. The debug monitor may hold the first
    address, so XShell's is the one seen asking a time server."""
    for _ in range(90):
        time.sleep(1)
        for line in qmp.monitor("info usernet").splitlines():
            words = line.split()
            if words and words[0].startswith("UDP") and words[-3] == "123":
                guest = words[-6]
                for host, port in [(PORT, 21)] + [(p, p) for p in range(50000, 50016)]:
                    qmp.monitor(f"hostfwd_add xemu-netdev tcp:127.0.0.1:{host}-{guest}:{port}")
                return guest
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--host", help="a console's address; without it, xemu is used")
    parser.add_argument("--unplugged", action="store_true",
                        help="start xemu with no cable and put it in after half a minute")
    arguments = parser.parse_args()
    if arguments.host:
        run(arguments.host, 21, False)
    else:
        work, process = boot(arguments.unplugged)
        try:
            qmp = xemu_test.Qmp()
            if arguments.unplugged:
                qmp.call("set_link", name="nvnet.0", up=False)
                qmp.call("cont")
                time.sleep(30)
                check("nothing is sent without a cable",
                      " 123 " not in qmp.monitor("info usernet"))
                qmp.call("set_link", name="nvnet.0", up=True)
            guest = forward(qmp)
            check("asks an internet time server", guest is not None)
            if guest:
                print("      XShell is at", guest)
                run("127.0.0.1", PORT, True)
                if not FAILED:
                    account("127.0.0.1", PORT, qmp)
        finally:
            process.kill()
    print("FAILED: " + ", ".join(FAILED) if FAILED else "all passed")
    return 1 if FAILED else 0


if __name__ == "__main__":
    sys.exit(main())
