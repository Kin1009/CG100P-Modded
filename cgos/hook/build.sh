#!/bin/sh
# V1PWR: build the OS hook's power-off payload (offhook.c: boot.c's picture) and
# write it into ../src/offhook_bin.c, which CG100+ writes to \\fls0\CUHOOKS.BIN.
# Byte-reproducible: the same toolchain gives the same bytes (v1pwrtest.py checks
# the committed offhook_bin.c against a fresh build when the toolchain is here).
#   hook/build.sh [out.c]      (default ../src/offhook_bin.c)
set -e
cd "$(dirname "$0")"
TC=${TC:-${CG100_TOOLCHAIN:-$HOME/.local/share/cg100-toolchain}/bin/sh-elf-}
OUT=${1:-../src/offhook_bin.c}
B=${HOOK_BUILD:-build}
mkdir -p "$B"
${TC}gcc -m4-nofpu -mb -Os -ffreestanding -nostdlib -fno-builtin -fno-jump-tables \
    -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections -Wall -Wextra \
    -Wno-unused-function -I../src -T offhook.ld -Wl,--gc-sections -Wl,--no-warn-rwx-segments \
    -Wl,-Map="$B/offhook.map" -o "$B/offhook.elf" offhook_start.S offhook.c ../src/fxdraw.c -lgcc
${TC}objcopy -O binary -j .text "$B/offhook.elf" "$B/offhook.bin"
python3 mkbin.py "$B/offhook.bin" "$B/offhook.elf" "${TC}nm" > "$OUT.tmp"
mv "$OUT.tmp" "$OUT"
echo "hook: $B/offhook.bin $(stat -c %s "$B/offhook.bin") bytes -> $OUT"
