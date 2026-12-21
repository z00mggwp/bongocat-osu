# Changelog

This is a fork of [kuroni/bongocat-osu](https://github.com/kuroni/bongocat-osu), which was archived in January 2026. Your `config.json` and pictures keep working: unpack the new version and copy them into it.

The program is not signed, so Windows SmartScreen warns the first time.

## 1.7.0

### New

* **Names of keys in `config.json`**: `"key1": ["W", "space"]` instead of looking up codes. Codes still work, and both can be mixed. The [README](https://github.com/z00mggwp/bongocat-osu#keys) has the list.
* Mouse buttons as keys: `"left click"`, `"right click"`, `"middle click"`, `"mouse4"`, `"mouse5"`.
* `"custom"`, `"scalar"` works: it changes the size of the mouse picture. Before, it was read but never used.

### Fixed

* **The program could crash because of another program**: when the window in front had a title of more than 256 characters, such as some web pages, the title was written over other memory.
* **The wrong paw stayed down.** With two keys held, letting go of the last one kept its picture. Now the one that is still held counts ([#148](https://github.com/kuroni/bongocat-osu/issues/148)). This was the case in all modes but mania.
* The mouse paw follows the cursor on screens of any size and position on Windows, not only 1920x1080, when osu! is not in front.
* A mistake in the settings of the custom mode, or a key code above 255, crashed the program instead of showing what is wrong.
* Messages about the settings name the entry that is wrong.
* `1` is accepted where the default is `1.0`.
* Pictures and settings are found when a shortcut or OBS starts the program from another folder.
* Ctrl + R also reloads the resolution and `leftHanded`.
* Both Alt keys count for the code 18.

### Known

* In games that capture the mouse for the camera, the mouse paw does not move, because the cursor does not move either.
* If the game runs as administrator, this program needs that too to see the keys.
