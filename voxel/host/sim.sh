#!/usr/bin/env bash
# Builds the engine + host.c for the GDB SH simulator (SH4, no FPU, -O2 as the
# calculator build) and runs a script there: prints SH4 instructions per frame.
#   ./sim.sh scripts/bench.txt
# Needs ~/dev/cgdoom-cg100 (toolchain, src/sim runtime) and a sim64 simulator
# in /tmp/bwsim/tools (see README: "Frame-rate estimate").
set -e
cd "$(dirname "$0")"
CG=$HOME/dev/cgdoom-cg100
SIMDIR=$CG/src/sim
B=${SIM_BUILD:-/tmp/bwsim}
CC=$CG/toolchain/bin/sh-elf-gcc
[ -f $B/sim/crt0.o ] || make -C $SIMDIR SIM_BUILD=$B sim-runtime
FL="-m4-nofpu -mb -O2 -std=gnu11 -fno-strict-aliasing -ffunction-sections -fdata-sections -fno-asynchronous-unwind-tables -I$SIMDIR -DBW_SIM"
mkdir -p $B/bw
for f in ../src/world.c ../src/render.c ../src/game.c host.c; do
    $CC $FL -c $f -o $B/bw/$(basename $f .c).o
done
$CC -m4-nofpu -mb -nostdlib -nostartfiles -T $SIMDIR/sim.ld -Wl,--gc-sections -Wl,--no-warn-rwx-segments \
    -o $B/bw/bw-sim.elf $B/sim/crt0.o $B/sim/syscalls.o $B/sim/libc-glue.o $B/bw/*.o \
    -Wl,--start-group -lc -lopenlibm -lgcc -Wl,--end-group
mkdir -p run-sim
SIM_BUILD=$B $SIMDIR/simrun --stats $B/bw/bw-sim.elf "${1:-scripts/bench.txt}" /tmp run-sim
