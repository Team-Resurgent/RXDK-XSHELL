"""Check XShell's added screens in xemu: the Team Resurgent theme is what comes
up, "System Info" reads something on every line, and the screensaver comes on,
moves, is woken by a press that does nothing else, and can be turned off. Then
every theme's screensaver is read and seen to move.

Usage: python tools/test_screens.py <work dir>      after sh tools/relink_rxdk.sh

Screenshots are left in the work dir.
"""
import struct
import subprocess
import sys
from pathlib import Path

from test_power import press, wait
from xemu_input import Pad, get_state_address, save_screen
from xemu_test import KIT, config, make_iso
from xemu_trace import GDB_PORT, Gdb, relocated, symbols

ROOT = Path(__file__).resolve().parent.parent
XBE = ROOT / "analysis" / "xshell_rxdk.xbe"
FAILED = []
ROWS = ["Temperature", "Fan", "Console", "Kernel", "Memory", "Debug Memory",
        "Hard Disk", "Game IP", "Debug IP"]
MINUTE = 60000


def check(name, ok, detail=""):
    print(("ok    " if ok else "FAIL  ") + name + (f"  ({detail})" if detail and not ok else ""))
    if not ok:
        FAILED.append(name)


class Console:
    def __init__(self, gdb):
        self.gdb = gdb
        map_file = XBE.with_suffix(".map")
        self.table = relocated(symbols(map_file), map_file, XBE)

    def bytes(self, name, count, offset=0):
        return bytes.fromhex(self.gdb.ask(f"m{self.table[name] + offset:x},{count:x}"))

    def word(self, name):
        return struct.unpack("<I", self.bytes(name, 4))[0]

    def write(self, name, value):
        data = struct.pack("<I", value & 0xFFFFFFFF)
        self.gdb.ask(f"M{self.table[name]:x},4:{data.hex()}")

    def text(self, name, size, offset=0):
        return self.bytes(name, size * 2, offset).decode("utf-16-le", "replace").split("\0")[0]

    def screen(self):
        """The menu screen that is up."""
        return self.gdb.words(self.word("_g_menuSystem") + 8, 1)[0]


def run(work, pad, console):
    gdb = pad.gdb
    showing = lambda: console.bytes("_g_screensaverShowing", 1)[0]
    level = lambda: console.word("(anonymous namespace)::s_level_screensaver")

    def shot(label):
        save_screen(gdb, work / f"screens_{label}.png")

    def idle_for(minutes):
        console.write("_g_screensaverSince", console.word("_g_screensaverSince") - minutes * MINUTE)
        wait(pad, 30)

    wait(pad, 400)
    theme = console.text("(anonymous namespace)::s_theme", 43)
    check("Team Resurgent is the theme with none chosen", theme == "Team Resurgent", theme)
    shot("programs")

    press(pad, "x")            # Settings and Tools
    wait(pad, 90)
    press(pad, "down", 7)      # System Info
    press(pad, "a")
    wait(pad, 120)
    shot("system_info")
    for row, name in enumerate(ROWS):
        value = console.text("_g_systemInfo", 48, row * 96)
        print(f"      {name}: {value}")
        check(f"System Info: {name} is read", value not in ("", "Unknown"), value)
    before = console.screen()
    press(pad, "a")
    wait(pad, 30)
    check("System Info: A does nothing", console.screen() == before)
    press(pad, "b")
    wait(pad, 60)

    press(pad, "up", 10)       # to the top
    press(pad, "down")         # System Settings is second
    press(pad, "a")
    wait(pad, 90)
    press(pad, "down", 9)      # Screensaver
    wait(pad, 30)
    shot("setting")
    check("the screensaver waits 5 minutes to start with", level() == 2, level())
    press(pad, "a")
    wait(pad, 30)
    check("A changes how long it waits", level() == 3, level())

    idle_for(9)
    check("not before its time", showing() == 0)
    idle_for(2)
    check("the screensaver comes on", showing() == 1)
    shot("saver_1")
    wait(pad, 240)
    shot("saver_2")
    first, second = ((work / f"screens_saver_{n}.png").read_bytes() for n in (1, 2))
    check("its picture moves", first != second)
    press(pad, "a")
    wait(pad, 30)
    check("a press wakes it", showing() == 0)
    check("and does nothing else", level() == 3, level())

    for skin in sorted(p.name for p in (ROOT / "assets" / "XShell").iterdir() if p.is_dir()):
        name = (skin + "\0").encode("utf-16-le")
        at = console.table["(anonymous namespace)::s_theme"]
        gdb.ask(f"M{at:x},{len(name):x}:{name.hex()}")
        gdb.ask(f"M{console.table['_g_screensaverRead']:x},1:00")
        idle_for(11)
        wait(pad, 60)
        shot(f"theme_{skin}")
        picture = (work / f"screens_theme_{skin}.png").read_bytes()
        wait(pad, 90)
        shot("later")
        layers = console.word("_g_screensaverLayers")
        check(f"{skin}: screensaver.json is read", showing() == 1 and layers > 0, layers)
        check(f"{skin}: and moves", (work / "screens_later.png").read_bytes() != picture)
        press(pad, "a")
        wait(pad, 10)
    (work / "screens_later.png").unlink()

    press(pad, "a")            # 10 minutes to Off
    wait(pad, 30)
    idle_for(60)
    check("Off stays off", level() == 0 and showing() == 0, (level(), showing()))


def main(work):
    work = Path(work).resolve()
    work.mkdir(parents=True, exist_ok=True)
    iso = make_iso(XBE, work, "screens")
    settings = config(work, iso)
    settings.write_text(settings.read_text(encoding="utf-8") + "[input.bindings]\nport1 = 'keyboard'\n",
                        encoding="utf-8")
    process = subprocess.Popen(
        [str(KIT / "xemu.exe"), "-config_path", str(settings), "-snapshot",
         "-accel", "tcg", "-S", "-gdb", f"tcp:127.0.0.1:{GDB_PORT}"],
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        pad = Pad(Gdb(), get_state_address(XBE))
        console = Console(pad.gdb)
        # Every unnamed namespace's s_level has one name in the map: take the
        # screensaver's from the line under its own object file.
        console.table["(anonymous namespace)::s_level_screensaver"] = level_address(console)
        run(work, pad, console)
    except OSError as error:
        check("finished", False, repr(error))
    finally:
        process.kill()
        process.wait()
    print("all passed" if not FAILED else f"{len(FAILED)} failed")
    return 1 if FAILED else 0


def level_address(console):
    lines = XBE.with_suffix(".map").read_text(errors="replace").splitlines()
    for at, line in enumerate(lines):
        if "xs_screensaver.obj:(.data)" in line:
            return relocate(int(lines[at + 1].split()[0], 16))
    raise SystemExit("no screensaver data in the map")


def relocate(linked):
    map_file = XBE.with_suffix(".map")
    exe = map_file.with_suffix(".exe").read_bytes()
    base = struct.unpack_from("<I", exe, struct.unpack_from("<I", exe, 0x3C)[0] + 52)[0]
    return relocated({"at": base + linked}, map_file, XBE)["at"]


if __name__ == "__main__":
    sys.exit(main(sys.argv[1]))
