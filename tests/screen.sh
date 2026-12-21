#!/bin/bash
# Starts the program on a virtual screen, presses keys and compares what is drawn.
# Usage: tests/screen.sh PROGRAM   (needs Xvfb, xdotool, imagemagick)
set -eu
program=$(realpath "$1")
root=$(dirname "$(dirname "$(realpath "$0")")")
work=$(mktemp -d)
cp -r "$root/img" "$root/font" "$work"
cp "$program" "$work/bongo"
mkdir -p "$root/pictures"
export DISPLAY=:77 SDL_VIDEODRIVER=x11 LIBGL_ALWAYS_SOFTWARE=1
Xvfb :77 -screen 0 1920x1080x24 > /dev/null 2>&1 &
trap 'kill $(jobs -p) 2> /dev/null || true' EXIT
sleep 2
failed=0
check() { if [ "$2" = "$3" ]; then echo "ok   $1"; else echo "FAIL $1"; failed=1; fi; }
differ() { if [ "$2" != "$3" ]; then echo "ok   $1"; else echo "FAIL $1"; failed=1; fi; }
start() {
    printf '%s' "$1" > "$work/config.json"
    # from another folder, as with a shortcut
    (cd / && exec "$work/bongo") > "$work/output" 2>&1 &
    pid=$!
    sleep 3
    xdotool mousemove 900 500
    window=$(xdotool search --name "Bongo Cat for osu!" | head -n 1) || true
}
shot() { sleep 0.5; import -window "$window" "$root/pictures/$1.png"; identify -format '%#' "$root/pictures/$1.png"; }
stop() { kill "$pid" 2> /dev/null || true; wait "$pid" 2> /dev/null || true; }

start '{"mode": 1, "decoration": {"scalar": [1, 1]}, "osu": {"key1": ["W"], "key2": ["space", 88]}}'
none=$(shot osu-none)
xdotool keydown w; one=$(shot osu-w)
xdotool keydown space; both=$(shot osu-w-space)
xdotool keyup space; again=$(shot osu-w-again)
xdotool keyup w; end=$(shot osu-end)
differ "a key moves the paw" "$none" "$one"
differ "the second key moves the other paw" "$one" "$both"
check "after letting go of the second key, the first counts again" "$one" "$again"
check "at the end the paw is up" "$none" "$end"
stop

start '{"mode": 5, "custom": {"keyContainers": [{"defaultImage": "img/osu/up.png", "keys": [
    {"keyCodes": ["W"], "image": "img/osu/left.png"}, {"keyCodes": ["space"], "image": "img/osu/wave.png"}]}]}}'
none=$(shot custom-none)
xdotool keydown w; one=$(shot custom-w)
xdotool keydown space; both=$(shot custom-w-space)
xdotool keyup space; again=$(shot custom-w-again)
xdotool keyup w
differ "custom: a key shows its picture" "$none" "$one"
differ "custom: the second key shows its own" "$one" "$both"
check "custom: then the first counts again" "$one" "$again"
stop

for wrong in '{"osu": {"key1": ["foo"]}}' '{"osu": {"key1": [9999]}}' '{"mode": 5, "custom": {"keyContainers": [{"keys": 5}]}}' '{ broken'; do
    start "$wrong"
    # It either waits at the message, or has ended by itself (1) because there is no one to ask. A crash is above 128.
    if kill -0 "$pid" 2> /dev/null; then code=0; else code=0; wait "$pid" || code=$?; fi
    if [ "$code" -le 1 ] && grep -q "^Error reading configs: ." "$work/output"; then
        echo "ok   $(head -n 1 "$work/output")"
    else
        echo "FAIL $wrong gives code $code"; cat "$work/output"; failed=1
    fi
    stop
done
exit $failed
