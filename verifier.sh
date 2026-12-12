#!/bin/bash
set -eu
mkdir -p out
r=.
m=$r/machine/Emu68
gcc -O2 -Wall -Wextra -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections -fdata-sections -Wl,--gc-sections -I$m/third_party/tinyusb/src -I$m/src/frf_usb/tinyusb "$r/tests/test_frfpad.c" -o out/test_pad
out/test_pad
gcc -O2 "$r/tests/test_pi3_rc22_mouse.c" -o out/test_mouse
out/test_mouse
