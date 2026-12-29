"""Check the drives "Programs Folder" offers, and the letters it maps them to.

Usage: python tools/test_drives.py

Needs no emulator. Only the data partitions E:, F: and G: may be offered. A
letter XShell already uses for something else keeps its first meaning, so the
folder would be read from the wrong place: each must be free, or be the letter
the FTP server gives the same partition.
"""
import re
import sys
from pathlib import Path

SRC = Path(__file__).resolve().parent.parent / "src"
FAILED = []


def check(name, ok, detail=""):
    print(("ok    " if ok else "FAIL  ") + name + (f"  ({detail})" if detail and not ok else ""))
    if not ok:
        FAILED.append(name)


def read(name):
    return (SRC / name).read_text("utf-8")


def main():
    offered = re.findall(r"\{'([A-Z])', '([a-z])', (nullptr|\"[^\"]*\"),", read("programs_drive.cpp"))
    check("the table of drives is found", len(offered) >= 3)
    check("only E:, F: and G: are offered", {name for name, _, _ in offered} <= set("EFG"),
          " ".join(name for name, _, _ in offered))

    ftp = {letter.lower(): device for _, letter, device in
           re.findall(r"\{'([A-Z])', '([A-Z])', (\"[^\"]*\")\}", read("ftp_drives.cpp"))}
    taken = {}  # letter: who uses it
    for source in SRC.glob("*.cpp"):
        if source.name == "programs_drive.cpp":
            continue
        code = read(source.name)
        for letter in re.findall(r"(?:Map\(|m_letter = |sprintf\([^;]*?, )'([A-Z])'", code):
            taken.setdefault(letter.lower(), source.name)
    for letter in "fghijklm":  # XMountMURoot gives the memory units these
        taken.setdefault(letter, "memory units")

    for name, letter, device in offered:
        if device == "nullptr":  # already mapped, as C: here
            continue
        check(f"{name}: letter {letter.upper()}: is free", letter not in taken,
              taken.get(letter, ""))
        check(f"{name}: letter {letter.upper()}: means nothing else to the FTP server",
              ftp.get(letter, device) == device, ftp.get(letter, ""))

    print(f"{len(FAILED)} failed" if FAILED else "all passed")
    return 1 if FAILED else 0


if __name__ == "__main__":
    sys.exit(main())
