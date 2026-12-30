"""Check the Power screen: Reboot, Quick Reboot and Shut Down, in xemu.

Usage: python tools/test_power.py <work dir>      after sh tools/relink_rxdk.sh

Each entry is picked with the controller. The test then checks which kernel call
XShell makes, and that the console does what the entry says: comes back up after
either restart, or switches off.
"""
import struct
import subprocess
import sys
import time
from pathlib import Path

from xemu_input import HOLD, Pad, get_state_address
from xemu_test import KIT, config, make_iso
from xemu_trace import GDB_PORT, Gdb

ROOT = Path(__file__).resolve().parent.parent
XBE = ROOT / "analysis" / "xshell_rxdk.xbe"
FAILED = []
HAL_RETURN, HAL_SHUTDOWN = 49, 360  # kernel ordinals
# entry: (times down on the Power screen, kernel call, its argument)
ENTRIES = {
    "Reboot": (0, HAL_RETURN, 1),
    "Quick Reboot": (1, HAL_RETURN, 2),
    "Shut Down": (4, HAL_SHUTDOWN, None),  # the list stops at the last
}


def check(name, ok, detail=""):
    print(("ok    " if ok else "FAIL  ") + name + (f"  ({detail})" if detail and not ok else ""))
    if not ok:
        FAILED.append(name)


def kernel_thunks():
    """Where XBE's kernel imports are once loaded: {ordinal: address of the pointer}."""
    x = XBE.read_bytes()
    u = lambda at: struct.unpack_from("<I", x, at)[0]
    base = u(0x104)
    sections = [struct.unpack_from("<IIII", x, u(0x120) - base + 0x38 * i + 4) for i in range(u(0x11C))]
    for key in (0xEFB1F152, 0x5B6D40B6):  # debug, retail
        table = u(0x158) ^ key
        for address, size, raw, _ in sections:
            if address <= table < address + size:
                found, i = {}, 0
                while entry := u(raw + table - address + 4 * i):
                    found[entry & 0x7FFFFFFF] = table + 4 * i
                    i += 1
                return {each: found[each] for each in (HAL_RETURN, HAL_SHUTDOWN)}
    raise ValueError("no kernel thunk table in " + XBE.name)


def press(pad, button, times=1):
    for _ in range(times):
        for _ in range(HOLD):
            pad.frame(button)
        for _ in range(HOLD * 2):
            pad.frame()


def wait(pad, frames):
    for _ in range(frames):
        pad.frame()


def run(name, work, iso, thunks):
    downs, call, argument = ENTRIES[name]
    process = subprocess.Popen(
        [str(KIT / "xemu.exe"), "-config_path", str(work / "xemu.toml"), "-snapshot",
         "-accel", "tcg", "-S", "-gdb", f"tcp:127.0.0.1:{GDB_PORT}"],
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        pad = Pad(Gdb(), get_state_address(XBE))
        wait(pad, 400)
        press(pad, "x")          # Settings and Tools
        wait(pad, 90)
        press(pad, "down", 10)   # Power is last, and the list stops there
        press(pad, "a")
        wait(pad, 90)
        press(pad, "down", downs)
        pad.frame("a")

        gdb = pad.gdb
        gdb.ask(f"z0,{pad.poll:x},1")
        targets = {gdb.words(at, 1)[0]: ordinal for ordinal, at in thunks.items()}
        for address in targets:
            gdb.ask(f"Z0,{address:x},1")
        gdb.send("c")
        gdb.receive(30)
        registers = gdb.registers()
        made = targets.get(registers["eip"])
        check(f"{name}: makes the right kernel call", made == call, made)
        if argument is not None and made == call:
            got = gdb.words(registers["esp"] + 4, 1)[0]
            check(f"{name}: with the right restart", got == argument, got)
        for address in targets:
            gdb.ask(f"z0,{address:x},1")

        if argument is None:
            gdb.send("c")
            for _ in range(30):
                if process.poll() is not None:
                    break
                time.sleep(1)
            check(f"{name}: the console switches off", process.poll() is not None)
        else:
            gdb.send("c")
            time.sleep(2)
            gdb.sock.sendall(b"\x03")
            gdb.receive(30)
            gdb.ask(f"Z0,{pad.poll:x},1")
            gdb.send("c")
            gdb.receive(120)     # XShell reading the controller again
            check(f"{name}: the console comes back", gdb.registers()["eip"] == pad.poll)
    except OSError as error:
        check(f"{name}: finished", False, repr(error))
    finally:
        process.kill()
        process.wait()


def main(work):
    work = Path(work).resolve()
    work.mkdir(parents=True, exist_ok=True)
    thunks = kernel_thunks()
    iso = make_iso(XBE, work, "power")
    settings = config(work, iso)
    settings.write_text(settings.read_text(encoding="utf-8") + "[input.bindings]\nport1 = 'keyboard'\n",
                        encoding="utf-8")
    for name in ENTRIES:
        run(name, work, iso, thunks)
    print("all passed" if not FAILED else f"{len(FAILED)} failed")
    return 1 if FAILED else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
