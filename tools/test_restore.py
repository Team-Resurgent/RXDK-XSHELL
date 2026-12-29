"""Check that restoring to factory state removes the development folders.

The port once left that step out, and only the other steps ran. Confirms the
restore in xemu and waits for src/'s RemoveDevFolders to be reached. xemu's
disk is a snapshot, so nothing is really erased.

Usage: python tools/test_restore.py <work dir>
"""
import socket
import sys
from pathlib import Path

import console_map
import xemu_input
import xemu_trace

ROOT = Path(__file__).resolve().parent.parent
XBE = ROOT / "analysis" / "xshell_rxdk.xbe"
REMOVE_DEV_FOLDERS = 0x27086  # the console's address for it
# Settings and Tools, Restore Xbox to Factory State, and over to OK.
STEPS = ["wait:200", "x", "wait:30"] + ["down"] * 6 + ["wait:20", "a", "wait:60", "left"]


def main(work):
    map_file = XBE.with_suffix(".map")
    target = xemu_trace.relocated(xemu_trace.symbols(map_file), map_file, XBE)[console_map.functions()[REMOVE_DEV_FOLDERS]]
    reached = []

    class Pad(xemu_input.Pad):
        def finish(self):
            self.frame("a")  # OK: the work starts after this poll returns
            self.gdb.ask(f"z0,{self.poll:x},1")
            self.gdb.ask(f"Z0,{target:x},1")
            self.gdb.send("c")
            try:
                self.gdb.receive(60)
            except socket.timeout:
                return
            reached.append(self.gdb.registers()["eip"] == target)

    original = xemu_input.Pad
    xemu_input.Pad = Pad
    try:
        xemu_input.main(str(XBE), "restore", work, *STEPS)
    finally:
        xemu_input.Pad = original
    ok = reached == [True]
    print("OK: the development folders are removed" if ok
          else "FAIL: the restore did not remove the development folders")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:]))
