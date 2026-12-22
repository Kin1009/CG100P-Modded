#!/usr/bin/env bash
# V1GIAC: CG100+ with giac behind its CAS (src/giac_fb.c), run from flash by the Casio Unlocked
# loader (cu-loader flash3, FLASH1-3). Writes cgos/CGOS-giac.g3a; `./build.sh cgos` and its
# CGOS.g3a are untouched (this builds a copy of cgos/ and lib/ in build-giac/, git-ignored).
#   tools/build-giac.sh
# A CG100+ built this way is GPL-3.0-or-later as a whole, because giac is (REPORT-v1giac.md).
# Needs (environment, with defaults):
#   CG_GIAC       khicas-cg100's giac core: `make VARIANT=light core` there -> build/light/giaccore
#                 (default ~/dev/khicas-cg100-v1giac/build/light/giaccore)
#   CG_TOOLCHAIN  a toolchain whose gint is gint-cu with GINT_CU_FLASH (gint-cu flash3):
#                 `~/dev/gint-cu-v1hw/cu-build.sh PREFIX` (default ~/dev/cg100/toolchain-v1hw: gint-cu v1hw,
#                 the cache flush after storage writes, cached VRAM, up to 1 MiB of static RAM, REPORT-v1hw.md)
# On the calculator the file goes in as CGOS.g3a (the name the loader's "Start in CG100+" and the
# rig look for), with cu-loader flash3's mpm.bin (or later) and the 15 MB storage unlock.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
export CG_GIAC=${CG_GIAC:-$HOME/dev/khicas-cg100-v1giac/build/light/giaccore}
export CG_TOOLCHAIN=${CG_TOOLCHAIN:-$HOME/dev/cg100/toolchain-v1hw}
[ -f "$CG_GIAC/libgiaccore.a" ] || { echo "build-giac: no $CG_GIAC/libgiaccore.a (make VARIANT=light core in khicas-cg100)"; exit 1; }
stage=$root/build-giac
mkdir -p "$stage/cgos"
rsync -a --delete --exclude build-cg/ --exclude '*.g3a' "$root/lib/" "$stage/lib/"
for d in src assets tools mpy; do rsync -a --delete "$root/cgos/$d/" "$stage/cgos/$d/"; done
cp "$root/cgos/CMakeLists.txt" "$stage/cgos/"
cp "$root/build.sh" "$stage/"
# (build.sh's build id comes from git in build-giac/, i.e. this tree's branch and commit)
"$stage/build.sh" cgos
cp "$stage/cgos/CGOS.g3a" "$root/cgos/CGOS-giac.g3a"
ls -la "$root/cgos/CGOS-giac.g3a"
