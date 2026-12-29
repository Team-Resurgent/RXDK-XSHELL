"""Copy the built XShell to a console over FTP, ready to test.

Writes the XBE to C:\\xshell.xbe and the assets to C:\\XShell. The first time,
the console's own XBE is kept as xshell_original.xbe. Asks for the FTP sign-in;
nothing is saved.

Usage: python push_xshell.py [console-ip]
"""
import ftplib
import getpass
import sys
import time
from pathlib import Path

HOST = sys.argv[1] if len(sys.argv) > 1 else "192.168.1.118"
PORT = 21
HERE = Path(__file__).resolve().parent
XBE = HERE / "out" / "Release" / "XShell.xbe"
ASSETS = HERE / "assets" / "XShell"
ROOT = "/HDD0-C"
NAME = "xshell.xbe"
ORIGINAL = "xshell_original.xbe"


def patiently(transfer):
    """Retries a transfer the server is too busy for: XShell's own FTP server
    answers 425 while the ports of the last few are still winding down."""
    for _ in range(60):
        try:
            return transfer()
        except ftplib.error_temp:
            time.sleep(3)
    return transfer()


def names(ftp, folder):
    """The names in a folder, in lower case, and each file's size."""
    ftp.cwd(folder)

    def listed():
        lines = []
        ftp.retrlines("LIST", lines.append)
        return lines

    lines = patiently(listed)
    found = {}
    for line in lines:
        parts = line.split(None, 8)
        if len(parts) == 9:
            found[parts[8].lower()] = parts[4]
    return found


def copy(ftp, source, target):
    """Copy one file to the console, and check the size it arrived with."""
    size = source.stat().st_size
    folder, _, name = target.rpartition("/")
    ftp.cwd(folder)

    def send():
        with open(source, "rb") as data:
            ftp.storbinary(f"STOR {name}", data)

    patiently(send)
    copied = names(ftp, folder).get(name.lower())
    if copied != str(size):
        sys.exit(f"Copy failed: {target} is {copied} bytes on the console, {size} here.")


def copy_assets(ftp):
    """The XShell folder, with every skin in it."""
    for path in [ASSETS, *sorted(ASSETS.rglob("*"))]:
        target = "/".join([ROOT, "XShell", *path.relative_to(ASSETS).parts])
        if path.is_dir():
            parent, _, name = target.rpartition("/")
            if name.lower() not in names(ftp, parent):
                ftp.mkd(target)
        else:
            print(f"  {target}")
            copy(ftp, path, target)


def main():
    if not XBE.is_file():
        sys.exit(f"Build first: {XBE} is missing.")
    size = XBE.stat().st_size

    ftp = ftplib.FTP()
    ftp.connect(HOST, PORT, timeout=30)
    ftp.login(input("FTP user: "), getpass.getpass("FTP password: "))
    # The assets first: a new XBE without them would not start.
    copy_assets(ftp)
    there = names(ftp, ROOT)

    # Only ever once, so that a later copy cannot write over the console's own.
    if NAME in there and ORIGINAL not in there:
        ftp.rename(NAME, ORIGINAL)
        print(f"The console's {NAME} is kept as {ORIGINAL}.")
    copy(ftp, XBE, f"{ROOT}/{NAME}")
    ftp.quit()
    print(f"Done. {NAME} ({size} bytes) and its assets are on C:. Start it from the console.")


if __name__ == "__main__":
    main()
