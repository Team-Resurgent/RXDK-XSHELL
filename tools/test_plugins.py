"""Check the DXT Plugins screen in xemu: it lists the monitor's plug-ins, A
renames one between .dxt and .dxt.off, Y offers a reboot only while something
has changed, and the reboot happens.

Usage: python tools/test_plugins.py <work dir>      after sh tools/relink_rxdk.sh

Two empty stand-in plug-ins are put on the emulator's disk over FTP (this PC
must be able to reach an internet time server, as for test_ftp.py). The disk
image itself is not written. Screenshots are left in the work dir.
"""
import io
import struct
import subprocess
import sys
import time
from pathlib import Path

import xemu_test
from test_ftp import PORT as FTP_PORT, connect, forward, listing
from test_power import press, wait
from xemu_input import Pad, get_state_address, save_screen
from xemu_trace import GDB_PORT, Gdb, relocated, symbols

ROOT = Path(__file__).resolve().parent.parent
XBE = ROOT / "analysis" / "xshell_rxdk.xbe"
FOLDER = "/E/devkit/dxt"
NAMES = ["xs_test_a.dxt", "xs_test_b.dxt.off"]
PLUGIN, REBOOT = 46, 0x7A  # sizeof(Plugin) in plugins.cpp, the hint's string
FAILED = []


def check(name, ok, detail=""):
    print(("ok    " if ok else "FAIL  ") + name + (f"  ({detail})" if detail and not ok else ""))
    if not ok:
        FAILED.append(name)


def ftp_session(action):
    for _ in range(90):
        try:
            ftp = connect("127.0.0.1", FTP_PORT)
            break
        except Exception:
            time.sleep(1)
    else:
        raise OSError("no FTP server")
    try:
        return action(ftp)
    finally:
        ftp.quit()


def install(ftp):
    ftp.cwd("/E")
    if "devkit" not in (name.lower() for name in listing(ftp, "")):
        ftp.mkd("devkit")
    ftp.cwd("devkit")
    if "dxt" not in (name.lower() for name in listing(ftp, "")):
        ftp.mkd("dxt")
    ftp.cwd("dxt")
    for name in NAMES:
        ftp.storbinary(f"STOR {name}", io.BytesIO(b"not a real plug-in"))


def run(work, qmp, table):
    gdb = Gdb()
    pad = Pad(gdb, table["_XInputGetState@8"])

    def plugins():
        """{file: on} for the stand-ins, and the row each is on."""
        data = bytes.fromhex(gdb.ask(f"m{table['(anonymous namespace)::s_plugins']:x},{16 * PLUGIN:x}"))
        found = {}
        for row in range(16):
            entry = data[row * PLUGIN:(row + 1) * PLUGIN]
            name = entry[:43].split(b"\0")[0].decode("latin-1")
            if name:
                found[name] = (bool(entry[43]), row, bool(entry[45]))
        return found

    def hinted():
        return REBOOT in gdb.words(table["_g_buttonHints"] + 0x38, 4)

    wait(pad, 400)
    press(pad, "x")            # Settings and Tools
    wait(pad, 90)
    press(pad, "down", 8)      # DXT Plugins
    press(pad, "a")
    wait(pad, 120)
    save_screen(gdb, work / "plugins_list.png")
    found = plugins()
    a, b = found.get("xs_test_a.dxt"), found.get("xs_test_b.dxt")
    check("both stand-ins are listed", bool(a and b), found)
    if not (a and b):
        return
    check("one is on and one off", a[0] and not b[0], found)
    check("the stand-ins are not loaded", not a[2] and not b[2], found)
    if "osd.dxt" in found:     # the test disk's own plug-in
        check("a real plug-in is marked loaded", found["osd.dxt"][2], found)
    check("no reboot offered before a change", not hinted())

    press(pad, "down", a[1])
    press(pad, "a")
    wait(pad, 60)
    check("A switches a plug-in off", not plugins()["xs_test_a.dxt"][0])
    check("then a reboot is offered", hinted())
    save_screen(gdb, work / "plugins_changed.png")
    press(pad, "a")
    wait(pad, 60)
    check("A again switches it back", plugins()["xs_test_a.dxt"][0])
    check("and the offer goes", not hinted())

    press(pad, "a")            # a off
    press(pad, "down", b[1] - a[1])
    press(pad, "a")            # b on
    wait(pad, 60)

    pad.frame("y")
    reboot = table["_RebootNow"]
    gdb.ask(f"z0,{pad.poll:x},1")
    gdb.ask(f"Z0,{reboot:x},1")
    gdb.send("c")
    gdb.receive(30)
    check("Y reboots", gdb.registers()["eip"] == reboot)
    gdb.ask(f"z0,{reboot:x},1")
    gdb.send("D")
    gdb.sock.close()


def main(work):
    work = Path(work).resolve()
    work.mkdir(parents=True, exist_ok=True)
    map_file = XBE.with_suffix(".map")
    table = relocated(symbols(map_file), map_file, XBE)
    iso = xemu_test.make_iso(XBE, work, "plugins")
    settings = xemu_test.config(work, iso)
    text = settings.read_text(encoding="utf-8").replace("[net]\nenable = false",
                                                        "[net]\nenable = true")
    settings.write_text(text + "[input.bindings]\nport1 = 'keyboard'\n", encoding="utf-8")
    process = subprocess.Popen(
        [str(xemu_test.KIT / "xemu.exe"), "-config_path", str(settings), "-snapshot",
         "-accel", "tcg", "-gdb", f"tcp:127.0.0.1:{GDB_PORT}",
         "-qmp", f"tcp:127.0.0.1:{xemu_test.PORT},server,nowait"],
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        qmp = xemu_test.Qmp()
        check("XShell is on the network", forward(qmp) is not None)
        ftp_session(install)
        time.sleep(3)          # for the disk cache
        qmp.call("system_reset")
        time.sleep(20)         # XShell lists the folder as it starts
        run(work, qmp, table)
        time.sleep(20)         # the reboot
        names = ftp_session(lambda ftp: sorted(listing(ftp, FOLDER)))
        check("the files were renamed, and stay so after the reboot",
              {"xs_test_a.dxt.off", "xs_test_b.dxt"} <= set(names)
              and not {"xs_test_a.dxt", "xs_test_b.dxt.off"} & set(names), names)
    finally:
        process.kill()
        process.wait()
    print("all passed" if not FAILED else f"{len(FAILED)} failed")
    return 1 if FAILED else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
