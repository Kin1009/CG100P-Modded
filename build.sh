#!/usr/bin/env bash
# ./build.sh <addin-folder> [extra fxsdk args]     e.g. ./build.sh demo
# Run on the Threadripper. Builds <folder>/<Name>.g3a.
set -e
# GINT1: CG_TOOLCHAIN picks another toolchain. A build folder set up for another
# toolchain is started again (CMake keeps the compiler's path).
# V101TLB: the default is the giac build's, toolchain-v1hw (cgdoom-cg100's toolchain with
# gint-cu v1hw installed by its cu-build.sh): lib needs gint-cu's page-table miss handler
# (lib/codemap.c). The shared ~/dev/cgdoom-cg100/toolchain has no gint-cu and is refused.
TC=${CG_TOOLCHAIN:-$HOME/dev/cg100/toolchain-v1hw}
export PATH=$TC/bin:$PATH
cd "$(dirname "$0")/${1:?usage: ./build.sh <addin-folder>}"
shift
if [ -f build-cg/CMakeCache.txt ] && ! grep -q "$TC/share" build-cg/CMakeCache.txt; then
    rm -rf build-cg
fi
# RIG1: the build id (branch, commit, time) that lib/remote.c answers "ver" with,
# and that the rig finds in the file as CGBUILD:<id>
mkdir -p build-cg
id="$(git rev-parse --abbrev-ref HEAD 2>/dev/null || echo nogit)-$(git describe --always --dirty --abbrev=7 2>/dev/null || echo 0)-$(date +%m%d-%H%M)"
echo "#define CG_BUILD \"$id\"" > build-cg/cg_build.h
fxsdk build-cg "$@"
ls -la *.g3a
