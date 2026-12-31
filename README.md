# RXDK-XShell

<p align="center"><b>The original Xbox XDK Launcher, rebuilt from source against the open RXDK SDK</b></p>

<p align="center">
  <a href="https://github.com/Team-Resurgent/RXDK-VSCode"><img src="https://img.shields.io/badge/built%20with-RXDK-107C10.svg" alt="Built with RXDK"></a>
  <a href="https://discord.gg/VcdSfajQGK"><img src="https://img.shields.io/badge/chat-on%20discord-7289da.svg?logo=discord" alt="Discord"></a>
</p>

<p align="center">
  <a href="https://ko-fi.com/J3J7L5UMN"><img src="https://img.shields.io/badge/ko--fi-Support-FF5E5B?style=for-the-badge&logo=ko-fi&logoColor=white" alt="ko-fi"></a>
  <a href="https://www.patreon.com/teamresurgent"><img src="https://img.shields.io/badge/Patreon-F96854?style=for-the-badge&logo=patreon&logoColor=white" alt="Patreon"></a>
</p>

The XDK Launcher (XShell), written again in C++ from a console's `xshell.xbe` and
built with the RXDK libraries. The build links `src/` and RXDK only: no code or
data is taken from the console's binary. It runs on a real console.

## What's new

Things the console's own XDK Launcher doesn't have:

- **FTP server.** Runs whenever XShell has a network address. Sign in from any FTP
  program (passive mode, port 21) as `xbox`, password `xbox`, or whatever you set
  under **Network Settings > FTP User** and **FTP Password**. The hard disk's
  partitions (`C`, `E`, `X`, `Y`, `Z`, and `F` and `G` where there are any) and the
  disc drive (`D`, read again each time it is listed, so a swapped disc shows) can
  be browsed, and all but the disc written to. Only machines on your own network
  are answered, but anyone on it can sign in.
- **Themes.** Everything XShell loads is in `C:\XShell\Default` instead of loose
  in the root of `C:`, and its pictures are PNG files. A folder beside `Default`
  is a theme, picked in **System Settings > Theme**; see [Themes](#themes).
  A theme can have a moving background and a screensaver, each described in a
  small text file (see [Animation](#animation)), and its own music. XShell comes
  up in `Team Resurgent` until you pick another.
  When updating, copy the `XShell` folder over too: this build does not read the
  old folders.
- **Clock sync.** The clock is set from an internet time server when XShell
  starts. **System Settings > Synchronise Clock** shows how that went and tries
  again. The clock shows local time, so set the time zone to yours.
- **Power.** **Settings and Tools > Power** has **Quick Reboot**
  (the kernel and dashboard only, with no boot animation), **Reboot** and **Shut Down**. Each
  acts as soon as it is picked.
- **System Info.** **Settings and Tools > System Info** shows the CPU and board
  temperatures, fan speed, console revision, kernel version, memory, free debug memory, hard disk
  space and the game and debug IP addresses.
- **DXT Plugins.** **Settings and Tools > DXT Plugins** lists the debug
  monitor's plug-ins in `devkit\dxt` (on the Programs Folder's drive) and **A**
  switches each on or off, by renaming it between `.dxt` and `.dxt.off`. Each
  shows whether the monitor has it loaded: "On, not loaded" is one that failed,
  or that was switched on and has not had its reboot. The
  monitor loads them as it starts, so once something has changed **Y** offers a
  reboot. The first 16 are listed.
- **Screensaver.** After five minutes with no controller touched, the theme's
  screensaver takes over; any button brings XShell back and does nothing else.
  **System Settings > Screensaver** sets it to Off (the picture is only dimmed,
  as before), 2, 5 or 10 minutes. It waits while a pop-up is up.

With no cable in at start-up, both start once it is plugged in. On a console
running the debug monitor this needs an SDK newer than v1.3.26; until then,
restart the console with the cable in.

## Download

`xshell.zip` in the
[latest release](https://github.com/Team-Resurgent/RXDK-XShell/releases/latest)
holds `xshell.xbe` and the assets, as they go in the root of the console's `C:`:

```
C:\
  xshell.xbe
  xlaunch.ini            settings, shared by every theme
  XShell\
    Default\
      data\  fonts\  images\  sounds\
```

Copying the zip over an earlier install replaces `xlaunch.ini`, and so your
settings, unless you leave that file out.

## Build

You need an [RXDK](https://github.com/Team-Resurgent/RXDK-VSCode) install with SDK
v1.3.26 or later.

RXDK runs on Windows, Linux and macOS. Build from the project folder with the
`Rxdk.Cli` it installed:

| System | Command |
|---|---|
| Windows | `C:\ProgramData\RXDK\tools\Rxdk.Cli.exe build --project-root .` |
| Linux | `~/.local/share/rxdk/tools/Rxdk.Cli build --project-root .` |
| macOS | `~/Library/Application\ Support/RXDK/tools/Rxdk.Cli build --project-root .` |

This makes `out/Release/XShell.xbe`, and lays it out in `out/Release/Build/XShell/`
with the files in `assets/` as they go on the console. Every push and pull request is also built by
GitHub Actions, which uploads `xshell.xbe` and the assets as an artifact.

## Test

`python tools/test_assets.py` checks that every file XShell opens is in
`Default`, and that themes only replace files of it; the build on GitHub runs it too.

`python tools/test_ftp.py` boots the build in xemu and tests the FTP server and clock
sync; `--unplugged` does it with the cable put in late, and `--host <console-ip>`
runs it against a console. The emulator paths are at the top of `tools/xemu_test.py`.

## Run on a console

XShell reads its assets from `C:\XShell`, or from `XShell` on the disc when it is
started from one. To copy the build and the assets over FTP:

```powershell
python push_xshell.py <console-ip>
```

This writes `C:\XShell` and `C:\xshell.xbe`, keeping the console's own XBE as
`xshell_original.xbe`. The settings, restore and format screens change the console for real, so
keep a backup of its EEPROM.

## Themes

[Watch the themes in action on YouTube.](https://www.youtube.com/watch?v=k1_cfBwiYws)

A theme is a folder in `XShell`, beside `Default`, holding only the files it
changes. They keep the names and subfolders they have in `Default`, so
`XShell\Team Resurgent\images\logo.png` replaces the logo. Any file a theme does
not have, XShell takes from `Default`: images, sounds, fonts and
the strings alike.

Pick one in **System Settings > Theme**, which lists the folders. XShell restarts
to load it, as it does for a change of language. Until one is picked it is
`Team Resurgent`. The choice is remembered as
`Theme="..."` in `xlaunch.ini`. If that folder is gone, it shows `Default`.
Beside the list is the highlighted theme's `preview.png` (256 by 192 works well);
a theme without one shows nothing there.

The `Team Resurgent` theme, which replaces the backgrounds, buttons, colours and
sounds, and has music:

<p>
  <img src="docs/theme-team-resurgent-programs.png" width="49%" alt="The program list in the Team Resurgent theme: neon panels over a sunset grid">
  <img src="docs/theme-team-resurgent-keyboard.png" width="49%" alt="The on-screen keyboard in the Team Resurgent theme">
</p>

`Amber Terminal`, `Ember`, `Deep Sea`, `Vanguard`, `Nitro` and `Blockworld`
replace the backgrounds, buttons and colours, and use `Default`'s sounds.

The `Xbox Homebrew Store` theme, in the colours of xboxhomebrew.store, which replaces
the backgrounds, buttons, colours, launch screens and heading font
([Orbitron](https://github.com/theleagueof/orbitron), SIL Open Font License):

<p>
  <img src="docs/theme-xbox-homebrew-store-programs.png" width="49%" alt="The program list in the Xbox Homebrew Store theme: neon panels, a dim striped sun and the store's logo">
  <img src="docs/theme-xbox-homebrew-store-keyboard.png" width="49%" alt="The on-screen keyboard in the Xbox Homebrew Store theme">
</p>

### Colours

A theme's `theme.json` sets the colours of what XShell draws itself: text, the
lines round rows and keys, and the highlight. Panels and backgrounds are the
pictures. Each theme here lists every name, so you can see what there is to
change. A file of your own need list only what differs; the rest comes from
`Default`'s, which has the console's colours.

```json
{
  "heading": "#66F0FF",
  "keyboard": { "outline": "#A020C0", "highlightStart": "#FF00D0" },
  "highlight": { "start": "#FF00D0", "end": "#40300050" }
}
```

A colour is `#RRGGBB`, or `#AARRGGBB` to set how see-through it is. If
`theme.json` has a mistake, the line of help says what it is for a few seconds
when XShell starts.

**Both triggers and Back** start XShell again, to see a theme you have just
changed (upload the files over FTP first).

| Name | Colours |
|---|---|
| `heading`, `subtitle` | the title at the top and the line under it |
| `freeSpace`, `status` | the free space; the address and version |
| `buttonHint` | what each button does |
| `help.text`, `help.error` | the line of help, and when it refuses something |
| `programList.name`, `.size` | the programs |
| `menu.item` | menu entries and the names of settings |
| `menu.value`, `.valueWarning`, `.valueLocked` | a setting's value |
| `dialog.text`, `.choice`, `.button` | pop-ups |
| `keyboard.label`, `.key`, `.button` | the on-screen keyboard's text |
| `keyboard.input`, `.inputFull` | what is typed, and when no more fits |
| `keyboard.outline`, `.highlightStart`, `.highlightEnd` | its keys and highlight |
| `outline`, `highlight.start`, `highlight.end` | every other line and highlight |
| `passcode.button`, `.x`, `.y` | the digits of a passcode |
| `safeArea.hdtv`, `.standard` | the safe area guides |

### Positions and sizes

`theme.json` also takes whole numbers, so a theme's artwork need not fit the
console's layout. Positions are on a 640 by 480 screen.

```json
{
  "layout": { "heading": { "x": 120 }, "content": { "y": 6 } },
  "size": { "menu": 24 },
  "animation": { "frameTime": 100 }
}
```

| Name | Sets |
|---|---|
| `layout.heading`, `.subtitle`, `.freeSpace`, `.help`, `.address`, `.version` (`.x`, `.y`) | where each line of text is |
| `layout.content` (`.x`, `.y`) | moves every list and pop-up by this much |
| `layout.buttons` (`.x`, `.y`) | moves the button hints and scroll arrows by this much |
| `size.heading`, `.subtitle`, `.freeSpace`, `.help`, `.status`, `.buttonHint`, `.programName`, `.programSize`, `.menu`, `.dialog`, `.choice`, `.dialogButton`, `.key`, `.keyButton` | text height, 8 to 64; 0 keeps the language's |
| `animation.frameTime` | milliseconds each background frame shows |

### Animation

A theme's `animation.json` has XShell move things about on the background,
without a picture for every frame:

```json
{
  "layers": [
    { "image": "spark.png", "count": 30, "move": [0, -34], "sway": 7, "fade": true },
    { "lines": 9, "speed": 2.5, "grow": 1.22, "area": [0, 318, 640, 162],
      "colors": ["#BE1EDC", "#28BEF5"] }
  ]
}
```

Each layer moves copies of a picture, or draws lines. There may be up to 8.

| Name | Sets |
|---|---|
| `image` | a picture in `images\`, its sides powers of two |
| `count` | how many copies of it, up to 64 |
| `move` | `[across, down]` in pixels a second; a copy that leaves comes back on the other side |
| `area` | `[x, y, width, height]` they stay in; the whole screen if not given |
| `sway` | pixels each swings from side to side |
| `twinkle` | seconds for each to dim and brighten |
| `fade` | `true` to fade out on the way across |
| `tile` | `true` to repeat the picture edge to edge across the area, scrolling by the first of `move` |
| `scale` | `[smallest, largest]`, for copies of different sizes |
| `lines` | instead of `image`: how many horizontal lines, up to 64 |
| `speed` | how many places each line moves down in a second |
| `grow` | each gap between lines over the one above; above 1 looks like a floor |
| `thickness` | of the lines, in pixels |
| `colors` | the lines' colours at the top of the area and at the bottom |

The moving things are drawn over the background. Put the parts they should pass
behind, such as the panels, in a see-through `images\panels.png`, 640 by 480,
which is drawn over them and under the text. `Team Resurgent`, `Ember`,
`Deep Sea` and `Blockworld` do this.

A background can also be animated by frames: up to three more beside it,
`images\background1_2.png` to `background1_4.png` and the same for
`background2`, each shown for `animation.frameTime` and taking 2 MB of the
console's memory.

### Screensaver

A theme's `screensaver.json` has the same layers as `animation.json`, drawn over
a black screen. A theme without one shows `Default`'s starfield. Each theme here
has its own: a night drive for `Team Resurgent`, falling code for
`Amber Terminal`, fish for `Deep Sea`, and so on. Keep something moving
everywhere that is bright, to spare the television.

### Music

A theme with `sounds\music.ogg` plays it over and over. It is OGG Vorbis, mono or
stereo, up to 48000 Hz, and is decoded from the disk as it plays, so it can be
any length. **System Settings > Theme Music** sets it to Off, Low, Medium or
High (High until you change it). `Default` has none. To replace a track over FTP, pick another theme first:
XShell holds the one it is playing open.

### Programs without an icon

A program whose XBE has no title image gets `images\no_icon.png` in its place.

### Strings

Everything XShell says is in `data\english.json` and `data\japanese.json`: the
text, the font sizes and the paths of the files it opens, each under its number.

```json
{
  "language": "English",
  "text": { "0x0017": "XDK LAUNCHER", "0x0022": "Scanning for Xbox Executables\nPlease Wait ..." }
}
```

A theme's file need hold only what it changes, so a file like the one above
renames the launcher. Every name starting `0x` counts, in whatever objects you
group them. A theme's file with a mistake is left out, and the line of help says
where the mistake is. Keep `Default`'s files correct: with them there is nothing
to fall back on.

### Pictures

Pictures are all PNG. `images\titleimage.png` and `images\saveimage.png` are the
icons of saved games, which the
console reads as `.xbx` files: XShell makes those as it writes them, so keep
their sides powers of two (128 by 128 for `titleimage`, 64 by 64 for
`saveimage`).

In the code, every asset is named on drive `B:`, which `Initialise`
(`src/startup.cpp`) maps to the `XShell` folder. Open one through `AssetPath`
(`src/theme.h`), which turns `b:\x` into the theme's `x` or `Default`'s. Name
every colour in `src/theme_colours.h`; the asset test fails on one written
anywhere else.

## Programs folder

XShell lists the programs in `E:\devkit`. **System Settings > Programs Folder**
picks `F:\devkit` or `G:\devkit` instead, on a console whose disk has those
partitions; XShell restarts to read it, and remembers it as `ProgramsDrive="F"`
in `xlaunch.ini`. If the drive is gone, it reads `E:`. No other drive is offered.
Only the list moves: settings and tools that keep files in `E:\devkit`, Clear
Config among them, still use `E:`.

With [RXDK-XBDM](https://github.com/Team-Resurgent/RXDK-XBDM) as the debug
monitor, `xE:` on the PC follows too, so projects are copied to the folder XShell
lists, with nothing to change in them. The monitor reads the setting from
`xlaunch.ini`.

## Working on `src/`

- The original uses Microsoft's C++ layout. Declare a virtual destructor as an
  ordinary first virtual, `Destroy(flags)`, or the table slots shift by one.
- Declare virtual methods only, and never define them, so the compiler does not
  emit a second virtual table. `src/vtables.h` explains the tables.
- Run-time casts go to `DynamicCast` in `src/typeinfo.cpp`.
- An RXDK function whose symbol has no `@N` is `__cdecl`, even where the console's
  copy was `__stdcall`.
- The XBE must not mount the utility drive at start-up.
