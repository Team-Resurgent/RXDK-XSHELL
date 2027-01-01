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
# C: as XShell's own FTP server names it, and as other dashboards' do.
ROOTS = ("/C", "/HDD0-C")
NAME = "xshell.xbe"
ORIGINAL = "xshell_original.xbe"


def patiently(transfer):
    """Retries a transfer the server is too busy for: an older XShell's FTP server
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


def drive_c(ftp):
    """The console's C: drive, whatever this server calls it."""
    for root in ROOTS:
        try:
            patiently(lambda: ftp.cwd(root))
            return root
        except ftplib.error_perm:
            pass
    sys.exit(f"The console has none of these folders: {', '.join(ROOTS)}")


def size_of(ftp, path):
    """The size of a file on the console, or None. Unlike a listing, asking
    takes none of the server's few data ports."""
    try:
        ftp.voidcmd("TYPE I")
        return ftp.size(path)
    except ftplib.error_perm:
        return None


def copy(ftp, source, target):
    """Copy one file to the console, and check the size it arrived with."""
    size = source.stat().st_size
    folder, _, name = target.rpartition("/")
    ftp.cwd(folder)

    def send():
        with open(source, "rb") as data:
            ftp.storbinary(f"STOR {name}", data)

    patiently(send)
    copied = size_of(ftp, target)
    if copied != size:
        sys.exit(f"Copy failed: {target} is {copied} bytes on the console, {size} here.")


def copy_assets(ftp, root):
    """The XShell folder, with every skin in it. A file the console has at the
    same size is left alone; JSON is small and always sent, as an edit need not
    change its size."""
    skipped = 0
    for path in [ASSETS, *sorted(ASSETS.rglob("*"))]:
        target = "/".join([root, "XShell", *path.relative_to(ASSETS).parts])
        if path.is_dir():
            try:
                ftp.cwd(target)
            except ftplib.error_perm:
                ftp.mkd(target)
        elif path.suffix != ".json" and size_of(ftp, target) == path.stat().st_size:
            skipped += 1
        else:
            print(f"  {target}")
            copy(ftp, path, target)
    print(f"{skipped} files were already there.")


def main():
    if not XBE.is_file():
        sys.exit(f"Build first: {XBE} is missing.")
    size = XBE.stat().st_size

    ftp = ftplib.FTP()
    ftp.connect(HOST, PORT, timeout=30)
    ftp.login(input("FTP user: "), getpass.getpass("FTP password: "))
    # The assets first: a new XBE without them would not start.
    root = drive_c(ftp)
    copy_assets(ftp, root)
    there = names(ftp, root)

    # Only ever once, so that a later copy cannot write over the console's own.
    if NAME in there and ORIGINAL not in there:
        ftp.rename(NAME, ORIGINAL)
        print(f"The console's {NAME} is kept as {ORIGINAL}.")
    copy(ftp, XBE, f"{root}/{NAME}")
    ftp.quit()
    print(f"Done. {NAME} ({size} bytes) and its assets are on C:. Start it from the console.")


if __name__ == "__main__":
    main()
