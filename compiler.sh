#!/bin/bash
set -eu
export CFLAGS=-fno-pie
cmake -S machine/Emu68 -B out/kernel \
 -DCMAKE_TOOLCHAIN_FILE="$PWD/machine/Emu68/toolchains/aarch64_be-arm-gnu.cmake" \
 -DCMAKE_C_FLAGS=-D_FORTIFY_SOURCE=3 -DEMU68_SKIP_FIRMWARE=ON -DVARIANT=pistorm-classic -DAGA_PI3=ON \
 -DAGA_PISTORM="$PWD/machine" -DFRF_VIRTUAL_AGA=ON \
 -DFRF_USB_HOST=ON -DFRF_USB_NATIVE_DWC2=ON \
 -DFRF_USB_TINYUSB=ON -DFRF_TINYUSB_MSC_WRITE=ON \
 -DFRF_DISTRIBUTION_BUILD=ON -DFRF_RTG_HANDOFF=ON -DFRF_SNAP_DEV_CAPTURE=ON -DAGA_DIAG=OFF -DAGA_PROBES=OFF -DFRF_USB_DIAG_HOLD=OFF
cmake --build out/kernel -j8
gzip -dc out/kernel/Emu68.img.gz > out/kernel8.img
dtc -@ -I dts -O dtb -o out/frfpad5.dtbo gamepad/frfpad5.dts
cp gamepad/gamepad.cfg out/
