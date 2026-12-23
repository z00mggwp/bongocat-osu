> **Note:** This fork is no longer actively maintained. The code and releases stay available.

# Description
An osu! Bongo Cat overlay with smooth paw movement and simple skinning ability, written in C++. Originally created by [HamishDuncanson](https://github.com/HamishDuncanson).

**This is a fork.** The [original](https://github.com/kuroni/bongocat-osu) was archived in January 2026. [What has changed](CHANGELOG.md)

**[Download](https://github.com/z00mggwp/bongocat-osu/releases/latest)**: unpack the zip and start `bongo.exe`.

## Settings

Make a file `config.json` next to the program. It only needs what you want to change:

```json
{
    "mode": 1,
    "osu": { "key1": ["Z", "left click"], "key2": ["X", "right click"] }
}
```

The modes are 1 osu!, 2 taiko, 3 catch, 4 mania and 5 custom. Click the window and press Ctrl + R after a change. The [wiki of the original](https://github.com/kuroni/bongocat-osu/wiki/Settings) explains all settings.

For OBS, add a window or game capture and a chroma key, and set the background, for example `"decoration": {"rgb": [0, 255, 0]}`.

### Keys

| | |
| --- | --- |
| Letters and digits | `"W"`, `"7"` |
| Arrows | `"left"`, `"up"`, `"right"`, `"down"` |
| Others | `"space"`, `"enter"`, `"tab"`, `"shift"`, `"ctrl"`, `"alt"`, `"esc"`, `"backspace"`, `"caps lock"`, `"insert"`, `"delete"`, `"home"`, `"end"`, `"page up"`, `"page down"`, `"pause"`, `"F1"` to `"F15"` |
| Characters | `";"` `"="` `","` `"-"` `"."` `"/"` `` "`" `` `"["` `"\\"` `"]"` `"'"` |
| Number pad | `"num 0"` to `"num 9"`, `"num +"`, `"num -"`, `"num *"`, `"num /"`, `"num ."` |
| Mouse | `"left click"`, `"right click"`, `"middle click"`, `"mouse4"`, `"mouse5"` |

Walking with WASD, for example, is one paw with `"key1": ["W", "A", "S", "D"]`. Codes such as `87` work too.
Hugs and kisses to [CSaratakij](https://github.com/CSaratakij) for creating the Linux port for this project!

Any suggestion and/or collaboration, especially that relating to sprites, is welcomed! Thank you!

[Original post](https://www.reddit.com/r/osugame/comments/9hrkte/i_know_bongo_cat_is_getting_old_but_heres_a_nicer/) by [Kuvster](https://github.com/Kuvster).

## Further information
In order to play with fullscreen on Windows 10, run both osu! and this application in Windows 7 compability mode.

Press Ctrl + R to reload configuration and images (will only reload configurations when the window is focused).

Supported operating system:
* Windows
* Linux (tested with Arch Linux with WINE Staging 5). Note: You **must** use WINE Staging, because for whatever reason on stable WINE bongocat-osu doesn't register keyboard input from other windows.

_Notice_: If you're using WINE on Linux, make sure that osu! and this application run in the same `WINEPREFIX`.

## For developers
This project uses [SFML](https://www.sfml-dev.org/index.php) and [JsonCpp](https://github.com/open-source-parsers/jsoncpp). JsonCpp libraries are directly included in the source using the provided `amalgamation.py` from the developers.

### Building and testing

On Windows, CMake and Visual Studio are enough; SFML is downloaded and built in. On Linux, install SFML 2, libxdo, SDL 2 and Xrandr first (Debian and Ubuntu: `libsfml-dev libxdo-dev libsdl2-dev libxrandr-dev`).

```sh
cmake -B build
cmake --build build --config Release
ctest --test-dir build -C Release
```

`tests/screen.sh` starts the program on a virtual screen, presses keys and compares the pictures.
