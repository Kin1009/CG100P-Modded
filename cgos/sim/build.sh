#!/bin/sh
# Build the simulator from THIS working copy: cgos/sim/build/sim
#   ./build.sh [extra gcc flags, e.g. -fsanitize=address,undefined]
set -e
cd "$(dirname "$0")"
SRC=../src
O=${SIM_OUT:-build}      # V200CRASH: another folder for a special build (SIM_OUT=build-hunt); SIM_LINK: more to link (tests/crashhunt.py)
mkdir -p "$O"
# images: only when a PNG changed
if [ ! -f $O/assets.o ] || [ -n "$(find ../assets -name '*.png' -newer $O/assets.o)" ] || [ mkassets.py -nt $O/assets.o ]; then
    python3 mkassets.py ../assets $O/assets.c
    gcc -w -O0 -I. -c $O/assets.c -o $O/assets.o
fi
# every source file except the calculator-only ones
FILES=$(ls $SRC/*.c | grep -v -e '/main\.c$' -e '/packed_assets\.c$')
# One object per file, compiled side by side through ccache (22 Dec: the one-command build took 45 s idle and over
# 2 min with four lanes running; an edit now recompiles only what it touches, and every worktree shares the cache).
GCC=${SIM_CC:-gcc}        # (V200CRASH: SIM_CC=clang for its memory sanitizer)
CC="$GCC"; CXX="g++"
if command -v ccache >/dev/null 2>&1; then CC="ccache $GCC"; CXX="ccache g++"; export CCACHE_NOHASHDIR=1; fi
J=${SIM_JOBS:-12}
WRAP="-Wl,--wrap=os_text -Wl,--wrap=m2_draw -Wl,--wrap=m2_draw_color"
# compile DIR FLAGS...: sim.c and every source into DIR/*.o; a failure stops the build
compile() {
    dir=$1; shift
    rm -rf "$dir"; mkdir -p "$dir"
    for f in sim.c $FILES; do echo "$f"; done | xargs -P "$J" -I{} sh -c '
        f=$1; d=$2; shift 2; exec "$@" -c "$f" -o "$d/$(basename "$f" .c).o"' sh {} "$dir" $CC "$@"
}
# fxprintf.h: printf without '*', as on the calculator; os_text wrapped for SIM_TEXTLOG (sim.c)
compile $O/obj -w -O1 -g -DM2_HOST -DSIM_COST_ON "$@" -I. -I$SRC -include fxprintf.h -DSIM_WRAP_TEXT
# V110PYTHON: the Python app's interpreter (cgos/mpy), its own objects and flags
rm -rf $O/objpy; mkdir -p $O/objpy
for f in ../mpy/port.c ../mpy/mod*.c ../mpy/py/*.c; do echo "$f"; done | xargs -P "$J" -I{} sh -c '
    f=$1; o=$2; shift 2; exec "$@" -c "$f" -o "$o/objpy/$(basename "$f" .c).o"' sh {} "$O" $CC -w -O1 -g -DM2_HOST -DNDEBUG "$@" -I../mpy
# PY129: ... and the + 's, 1.29 (its folders' names in the objects' names)
rm -rf $O/objpy129; mkdir -p $O/objpy129
(cd ../mpy129; ls *.c py/*.c extmod/*.c shared/*/*.c) | xargs -P "$J" -I{} sh -c '
    f=$1; o=$2; shift 2; exec "$@" -c "../mpy129/$f" -o "$o/objpy129/$(echo "$f" | tr / _ | sed "s/c$/o/")"' sh {} "$O" $CC -w -O1 -g -DM2_HOST -DNDEBUG "$@" -I../mpy129
$GCC -g "$@" $WRAP -o $O/sim $O/obj/*.o $O/objpy/*.o $O/objpy129/*.o $O/assets.o $SIM_LINK -lm
# GIAC1: with SIM_GIAC=<khicas-cg100's build/<variant>/giaccore> (its giac_cg.h) and the host's giac
# (libgiac-dev), also build/sim-giac: CG100+ with giac behind its CAS (CG_GIAC), giac being the host's
# through giac_host.cc. build/sim stays without giac. tests/giac1test.py runs sim-giac.
if [ -n "$SIM_GIAC" ]; then
    $CXX -O1 -g -c giac_host.cc -I"$SIM_GIAC" -o $O/giac_host.o
    compile $O/objg -w -O1 -g -DM2_HOST -DSIM_COST_ON -DCG_GIAC=1 "$@" -I. -I$SRC -I"$SIM_GIAC" -include fxprintf.h -DSIM_WRAP_TEXT
    gcc -g "$@" $WRAP -o $O/sim-giac $O/objg/*.o $O/objpy/*.o $O/objpy129/*.o $O/assets.o $O/giac_host.o -lgiac -lgmp -lstdc++ -lm
fi
