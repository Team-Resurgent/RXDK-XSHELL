"""Boot an XBE from a disc image in xemu and record what happens.

Usage: python xemu_test.py <xbe> <label> <work dir> [seconds]
Uses the xbdmtest BIOS and disk image with QEMU's -snapshot, so the disk image
is not written. Saves screenshots, CPU state and the serial log in the work dir.
"""
import json
import shutil
import socket
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
KIT = Path(r"D:\Git\xemu-devkit-xbdmtest")
XDVDFS = r"D:\Git\xdvdfs\target\release\xdvdfs.exe"
PORT = 4476


def make_iso(xbe, work, label):
    tree = work / f"disc_{label}"
    shutil.rmtree(tree, ignore_errors=True)
    tree.mkdir(parents=True)
    shutil.copy(xbe, tree / "default.xbe")
    source = ROOT / "assets"
    shutil.copytree(source / "XShell", tree / "XShell")
    shutil.copy(source / "xlaunch.ini", tree)
    iso = work / f"{label}.iso"
    iso.unlink(missing_ok=True)
    subprocess.run([XDVDFS, "pack", str(tree), str(iso)], check=True, capture_output=True)
    return iso


def config(work, iso):
    roms = KIT / "roms"
    path = work / "xemu.toml"
    path.write_text(f"""[general]
show_welcome = false
skip_boot_anim = true
screenshot_dir = '{work}'
[general.updates]
check = false
[display.window]
last_width = 1280
last_height = 720
[net]
enable = false
[sys.files]
bootrom_path = '{roms / "mcpx_1.0.bin"}'
flashrom_path = '{roms / "Cerbios Hybrid V3.0.0 Beta.bin"}'
eeprom_path = '{work / "eeprom.bin"}'
hdd_path = '{roms / "insignia_hdd.bin"}'
dvd_path = '{iso}'
""", encoding="utf-8")
    shutil.copy(roms / "eeprom1.0.bin", work / "eeprom.bin")
    return path


class Qmp:
    def __init__(self):
        for _ in range(60):
            try:
                self.sock = socket.create_connection(("127.0.0.1", PORT), timeout=10)
                break
            except OSError:
                time.sleep(0.5)
        self.file = self.sock.makefile("rw", encoding="utf-8")
        self.file.readline()
        self.call("qmp_capabilities")

    def call(self, command, **arguments):
        self.file.write(json.dumps({"execute": command, "arguments": arguments}) + "\n")
        self.file.flush()
        while True:
            reply = json.loads(self.file.readline())
            if "return" in reply or "error" in reply:
                return reply

    def monitor(self, line):
        return self.call("human-monitor-command", **{"command-line": line}).get("return", "")


def main(xbe, label, work, seconds="45"):
    work = Path(work).resolve()
    work.mkdir(parents=True, exist_ok=True)
    disk = KIT / "roms" / "insignia_hdd.bin"
    before = disk.stat().st_mtime_ns
    iso = make_iso(Path(xbe).resolve(), work, label)
    process = subprocess.Popen(
        [str(KIT / "xemu.exe"), "-config_path", str(config(work, iso)), "-snapshot",
         "-serial", f"file:{work / (label + '.serial.log')}",
         "-qmp", f"tcp:127.0.0.1:{PORT},server,nowait"],
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        qmp = Qmp()
        samples = []
        for t in range(1, int(seconds) + 1):
            time.sleep(1)
            if process.poll() is not None:
                print("xemu exited", process.returncode)
                return
            if t % 5 == 0:
                registers = qmp.monitor("info registers")
                eip = registers.split("EIP=")[1][:8] if "EIP=" in registers else "?"
                samples.append(f"{t}s:{eip}")
        print("EIP samples:", " ".join(samples))
        (work / f"{label}.registers.txt").write_text(qmp.monitor("info registers"))
        subprocess.run(["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File",
                        str(ROOT / "tools" / "capture_window.ps1"), "-ProcessId", str(process.pid),
                        "-Path", str(work / f"{label}.png")], check=False)
        (work / f"{label}.stack.txt").write_text(qmp.monitor("x /32wx $esp"))
        qmp.call("quit")
        process.wait(timeout=20)
    finally:
        if process.poll() is None:
            process.kill()
        print("disk image unchanged:", disk.stat().st_mtime_ns == before)


if __name__ == "__main__":
    main(*sys.argv[1:])
