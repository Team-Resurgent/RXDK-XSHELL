"""Check that every asset XShell opens is where it opens it.

Usage: python tools/test_assets.py

Needs no emulator. B: is XShell, the folder of themes, and "b:\\x" is the chosen
theme's x, else Default's. So every path on B: that src/ or a strings file
names must be a file in Default, and a theme may hold only files that Default
has: any other is never opened. No asset may be named on another drive. Every
picture is a PNG: none is shipped or named in another format. If there is a
build, its layout is checked too. A theme.json is JSON holding only colours
XShell knows, and Default's holds them all as the console has them.
"""
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SKINS = ROOT / "assets" / "XShell"
BUILT = ROOT / "out" / "Release" / "Build" / "XShell"
ASSET = re.compile(r"\.(strings|ttf|xtf|bmp|dds|tga|png|jpg|wav|wma|ogg|xbx|xpr|xbg|json)$", re.I)
NOT_PNG = re.compile(r"\.(bmp|dib|dds|tga|jpg|jpeg|gif|ppm|xbx|xpr)$", re.I)
PATH = re.compile(r"^[a-z]:\\", re.I)
# Named by the code, but never been among the assets: the image copied into a
# new saved game by CopyImagesBody.
NEVER_SHIPPED = {r"data\defsave.png"}
# A theme's own to have or not: Default has no music.
OPTIONAL = {r"sounds\music.ogg", "animation.json"}
FAILED = []


def check(name, ok, detail=""):
    print(("ok    " if ok else "FAIL  ") + name + (f"  ({detail})" if detail and not ok else ""))
    if not ok:
        FAILED.append(name)


def source_paths():
    """Every drive path in a string literal in src/, and the file it is in."""
    for source in sorted((ROOT / "src").glob("*.[ch]*")):
        for literal in re.findall(r'"((?:[^"\\\n]|\\.)*)"', source.read_text("utf-8")):
            path = literal.replace("\\\\", "\\")
            if PATH.match(path) and "%" not in path:  # not a pattern to fill in
                yield path, source.name


def read_strings(file):
    """One language's file as ({number: string}, its language), as XShell reads
    it: every name starting "0x" is a string's number, however it is grouped."""
    strings, language, wrong = {}, [None], []

    def walk(node):
        for key, value in node.items():
            if isinstance(value, dict):
                walk(value)
            elif not isinstance(value, str):
                wrong.append(key)
            elif key == "language":
                language[0] = value
            elif re.fullmatch(r"0x[0-9a-fA-F]{1,8}", key):
                if int(key, 16) in strings:
                    wrong.append(key + " twice")
                strings[int(key, 16)] = value
            else:
                wrong.append(key)

    name = f"{file.parent.parent.name}: {file.name}"
    try:
        walk(json.loads(file.read_text("utf-8-sig")))
    except ValueError as error:
        check(name + " is JSON", False, str(error))
        return strings, language[0]
    check(name + " is read whole", file.stat().st_size <= 0x40000)
    check(name + " holds only numbered strings", not wrong, ", ".join(wrong[:8]))
    return strings, language[0]


def languages():
    """The files XShell reads its strings from (string_table.cpp)."""
    code = (ROOT / "src" / "string_table.cpp").read_text("utf-8")
    return [n for n in re.findall(r'"b:\\\\data\\\\(\w+\.json)"', code)]


def has(folder, relative):
    return folder.joinpath(*relative.split("\\")).is_file()


def colour_table():
    """What theme.json may set, and the console's colour for each."""
    header = (ROOT / "src" / "theme_colours.h").read_text("utf-8")
    named = dict(re.findall(r"constexpr DWORD (k\w+) = 0x([0-9a-f]{8});", header))
    code = (ROOT / "src" / "theme_colours.cpp").read_text("utf-8")
    return {key: int(named[name], 16)
            for key, name in re.findall(r'\{"([\w.]+)", colour::(k\w+)\}', code)}


def number_table():
    """The numbers theme.json may set, and the console's."""
    code = (ROOT / "src" / "theme_colours.cpp").read_text("utf-8")
    return {key: int(value) for key, value in re.findall(r'\{"([\w.]+)", (\d+)\}', code)}


def stray_colours():
    """Colours written in src/ rather than named in theme_colours.h. tables.cpp
    holds checksum tables; 0xFFFFFFFF and 0xFF000000 are mostly not colours."""
    for source in sorted((ROOT / "src").glob("*.[ch]*")):
        if source.name in ("theme_colours.h", "tables.cpp"):
            continue
        for number, line in enumerate(source.read_text("utf-8").splitlines(), 1):
            for found in re.findall(r"\b0x(?:ff[0-9a-f]{6}|10002000)(?=u?\b)", line, re.I):
                if found.lower() not in ("0xffffffff", "0xff000000"):  # that one is a mask
                    yield f"{found} in {source.name}:{number}"


def colours(folder):
    """Its theme.json as {"keyboard.key": 0xAARRGGBB}, or None if it has none."""
    file = folder / "theme.json"
    if not file.is_file():
        return None
    found, wrong, numbers = {}, [], {}

    def walk(node, prefix):
        for key, value in node.items():
            if isinstance(value, dict):
                walk(value, prefix + key + ".")
            elif type(value) is int:
                numbers[prefix + key] = value
            elif not (isinstance(value, str)
                      and re.fullmatch(r"#([0-9a-fA-F]{2})?[0-9a-fA-F]{6}", value)):
                wrong.append(prefix + key)
            else:
                digits = value[1:]
                found[prefix + key] = int(digits if len(digits) == 8 else "ff" + digits, 16)

    try:
        walk(json.loads(file.read_text("utf-8-sig")), "")
    except ValueError as error:
        check(f"{folder.name}: theme.json is JSON", False, str(error))
        return found
    check(f"{folder.name}: theme.json is read whole", file.stat().st_size <= 0x4000)
    check(f"{folder.name}: every value in theme.json is a colour", not wrong, ", ".join(wrong))
    unknown = sorted(set(found) - set(colour_table()))
    unknown += sorted(set(numbers) - set(number_table()))
    check(f"{folder.name}: XShell knows every name in theme.json", not unknown,
          ", ".join(unknown))
    found.update(numbers)
    return found


def pictures(folder):
    """The checks every theme gets."""
    name = folder.name
    unwanted = [p.name for p in folder.rglob("*") if NOT_PNG.search(p.name)]
    check(f"{name}: no picture is shipped in another format than PNG", not unwanted,
          ", ".join(unwanted))
    broken = [p.name for p in folder.rglob("*.png")
              if p.read_bytes()[:8] != b"\x89PNG\r\n\x1a\n"]
    check(f"{name}: every .png is a PNG", not broken, ", ".join(broken))


def named_paths(strings):
    """What src/ and the {file name: strings} name."""
    named = sorted({(value, file) for file, table in strings.items()
                    for value in table.values() if PATH.match(value)})
    return named + list(source_paths())


def animation(theme, described="animation.json"):
    """Its animation.json or screensaver.json (animation.cpp), and the pictures
    it moves."""
    file = theme / described
    if not file.is_file():
        return set()
    name, used, wrong = theme.name, {described}, []
    try:
        layers = json.loads(file.read_text("utf-8-sig"))["layers"]
    except (ValueError, KeyError) as error:
        check(f"{name}: {described} is JSON with layers", False, str(error))
        return used
    keys = {"image", "count", "move", "area", "scale", "sway", "twinkle", "fade", "tile",
            "lines", "speed", "grow", "thickness", "colors"}
    for n, layer in enumerate(layers, 1):
        wrong += [f"layer {n}: {key}" for key in set(layer) - keys]
        if "lines" in layer:
            if not 1 <= layer["lines"] <= 64:
                wrong.append(f"layer {n}: lines")
            continue
        if not 1 <= layer.get("count", 1) <= 64:
            wrong.append(f"layer {n}: count")
        image = theme / "images" / layer.get("image", "")
        used.add("images\\" + layer.get("image", "").lower())
        if not image.is_file():
            wrong.append(f"layer {n}: no picture {image.name}")
            continue
        width, height = struct.unpack(">II", image.read_bytes()[16:24])
        if width & (width - 1) or height & (height - 1):
            wrong.append(f"layer {n}: {image.name} is {width} by {height}, not powers of two")
    check(f"{name}: {described} is read by XShell",
          len(layers) <= 8 and file.stat().st_size <= 0x4000 and not wrong, ", ".join(wrong))
    return used


def check_theme(theme):
    """A folder beside Default: replaces some of its files."""
    name, default = theme.name, SKINS / "Default"
    pictures(theme)
    moving = animation(theme) | animation(theme, "screensaver.json") | {"images\\panels.png"}
    listed = colours(theme)
    if listed is not None:
        missing = sorted((set(colour_table()) | set(number_table())) - set(listed))
        check(f"{name}: theme.json lists every colour and number", not missing,
              ", ".join(missing))
    unknown = [str(p.relative_to(theme)) for p in theme.rglob("*")
               if p.is_file() and not (default / p.relative_to(theme)).is_file()
               and str(p.relative_to(theme)).lower().replace("/", "\\") not in OPTIONAL
               and str(p.relative_to(theme)).lower().replace("/", "\\") not in moving
               # An animated background's later frames are its own.
               and not re.fullmatch(r"images[\\/]background[12]_[2-4]\.png",
                                    str(p.relative_to(theme)), re.I)]
    check(f"{name}: every file replaces one of Default's", not unknown, ", ".join(unknown))
    theirs = {}
    for file in languages():
        if (theme / "data" / file).is_file():
            theirs[file], _ = read_strings(theme / "data" / file)
            own, _ = read_strings(default / "data" / file)
            unused = [f"0x{k:04x}" for k in theirs[file] if k not in own]
            check(f"{name}: {file} changes only strings Default has", not unused,
                  ", ".join(unused))
    if theirs:
        check_paths(name, named_paths(theirs))


def check_previews():
    """The theme list shows each theme's preview.png (pictures.cpp)."""
    without = [p.name for p in sorted(SKINS.glob("*"))
               if p.is_dir() and not (p / "preview.png").is_file()]
    check("every theme here has a preview.png", not without, ", ".join(without))


def check_music():
    """music.ogg is decoded by stb_vorbis as it plays: OGG Vorbis, not Opus,
    mono or stereo, at no more than the 48000 Hz the console puts out."""
    for music in sorted(SKINS.glob("*/sounds/music.*")):
        name = f"{music.parent.parent.name}: {music.name}"
        head = music.read_bytes()[:64]
        # The first page holds Vorbis's identification header.
        at = head.find(b"\x01vorbis")
        ok = music.name == "music.ogg" and head[:4] == b"OggS" and at >= 0 and len(head) >= at + 16
        check(name + " is OGG Vorbis", ok)
        if ok:
            channels, rate = struct.unpack_from("<BI", head, at + 11)
            check(name + " is mono or stereo, up to 48000 Hz",
                  channels in (1, 2) and 8000 <= rate <= 48000, f"{channels} channels, {rate} Hz")


def check_decoder_memory():
    """The decoder ran out of the C library's heap and no music played."""
    code = (ROOT / "src" / "music.cpp").read_text("utf-8")
    opens = re.findall(r"stb_vorbis_open_filename\(([^;]*)\)", code)
    check("the music decoder is handed its memory",
          opens and all(o.split(",")[-1].strip() not in ("nullptr", "NULL", "0") for o in opens))


def check_default(skin):
    name = skin.name
    pictures(skin)
    table, listed = {**colour_table(), **number_table()}, colours(skin)
    check(f"{name}: theme.json lists every colour and number as the console has it",
          table and listed == table,
          ", ".join(sorted(k for k in set(table) | set(listed or {})
                           if (listed or {}).get(k) != table.get(k))))
    tables, spoken = {}, {}
    for file in languages():
        there = (skin / "data" / file).is_file()
        check(f"{name}: data\\{file}", there)
        if there:
            tables[file], spoken[file] = read_strings(skin / "data" / file)
    check(f"{name}: the strings files are found", len(tables) >= 2)
    check(f"{name}: each names its language, English among them",
          all(spoken.values()) and "English" in spoken.values(), str(spoken))
    numbers = {file: set(table) for file, table in tables.items()}
    everything = set().union(*numbers.values()) if numbers else set()
    short = [f"{file} lacks {len(everything - have)}" for file, have in numbers.items()
             if everything - have]
    check(f"{name}: every language has every string", not short, "; ".join(short))
    check_paths(name, named_paths(tables))


def check_paths(name, named):
    """Every path named is in Default, and names PNG if it is a picture."""
    default = SKINS / "Default"
    unwanted = [f"{path} in {where}" for path, where in named if NOT_PNG.search(path)]
    check(f"{name}: no picture is named in another format than PNG", not unwanted,
          "; ".join(unwanted))
    missing, elsewhere, count = [], [], 0
    for path, where in named:
        if not ASSET.search(path):
            continue
        if path[0].lower() != "b":
            elsewhere.append(f"{path} in {where}")
            continue
        count += 1
        # A path that says Default\\ is already in it.
        inside = re.sub(r"^default\\", "", path[3:], flags=re.I)
        if inside.lower() not in NEVER_SHIPPED | OPTIONAL and not has(default, inside):
            missing.append(f"{path} in {where}")
    check(f"{name}: all {count} asset paths are in Default", count and not missing,
          "; ".join(missing))
    check(f"{name}: no asset is opened from another drive", not elsewhere, "; ".join(elsewhere))


def main():
    check("there is a Default theme", (SKINS / "Default").is_dir())
    check_default(SKINS / "Default")
    check("there is a screensaver for a theme without one",
          (SKINS / "Default" / "screensaver.json").is_file())
    animation(SKINS / "Default", "screensaver.json")
    check_previews()
    check_music()
    check_decoder_memory()
    stray = list(stray_colours())
    check("every colour in src/ is named in theme_colours.h", not stray, "; ".join(stray))
    drawn = (ROOT / "src" / "animation.cpp").read_text("utf-8")
    check("moving pictures are smoothed, so slow ones don't jerk",
          "D3DTSS_MAGFILTER" in drawn and "D3DTEXF_LINEAR" in drawn)
    for theme in sorted(p for p in SKINS.glob("*") if p.is_dir() and p.name != "Default"):
        check_theme(theme)

    project = json.loads((ROOT / "rxdk.project.json").read_text("utf-8"))
    check("the build lays out the themes", "XShell=assets/XShell" in project["deployPaths"])
    if BUILT.is_dir():
        files = [p.relative_to(SKINS) for p in SKINS.rglob("*") if p.is_file()]
        absent = [str(p) for p in files
                  if not (BUILT / "XShell" / p).is_file()
                  or (BUILT / "XShell" / p).stat().st_size != (SKINS / p).stat().st_size]
        check("the build has every theme file under XShell\\", not absent, ", ".join(absent))
        stale = [p.name for p in BUILT.rglob("*") if NOT_PNG.search(p.name)]
        check("the build holds no picture in another format", not stale, ", ".join(stale))
    print(f"{len(FAILED)} failed" if FAILED else "all passed")
    return 1 if FAILED else 0


if __name__ == "__main__":
    sys.exit(main())
