#!/usr/bin/env python3
"""XShell checks every allocation for null, so it may only use the forms of
operator new that return it. The plain ones throw, and nothing here catches.

Run after tools/relink_rxdk.sh: it reads the objects that leaves in analysis/.
"""

import glob
import os
import subprocess
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
NM = "C:/ProgramData/RXDK/llvm/xbox-windows-x64/bin/llvm-nm.exe"

# operator new and new[] for a 32-bit size_t, plain, in both manglings.
THROWING = {"__Znwj", "__Znaj", "??2@YAPAXI@Z", "??_U@YAPAXI@Z"}
RETURNING = {"__ZnwjRKSt9nothrow_t", "__ZnajRKSt9nothrow_t"}
# The FTP server is not the console's: it uses std::string and std::vector, and
# running out of memory there ends the launcher.
EXEMPT = {"xs_ftp_drives.obj", "xs_ftp_server.obj", "xs_network.obj"}


def main():
    objects = glob.glob(os.path.join(ROOT, "analysis", "xs_*.obj"))
    sources = glob.glob(os.path.join(ROOT, "src", "*.cpp"))
    names = {"xs_" + os.path.splitext(os.path.basename(s))[0] + ".obj" for s in sources}
    objects = [o for o in objects if os.path.basename(o) in names]
    if len(objects) != len(names):
        sys.exit("run tools/relink_rxdk.sh first")

    wrong, users = [], 0
    for path in sorted(objects):
        undefined = set(subprocess.check_output(
            [NM, "--undefined-only", "--just-symbol-name", path], text=True).split())
        users += bool(undefined & RETURNING)
        if os.path.basename(path) not in EXEMPT:
            wrong += ["%s uses %s" % (os.path.basename(path), symbol)
                      for symbol in sorted(undefined & THROWING)]

    for line in wrong:
        print(line)
    # No users at all would mean the symbol names above no longer match.
    print("%d objects allocate with nothrow, %d uses of a throwing new" % (users, len(wrong)))
    sys.exit(1 if wrong or not users else 0)


if __name__ == "__main__":
    main()
