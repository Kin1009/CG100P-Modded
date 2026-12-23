#!/bin/sh
# Build the simulator from this working copy and run every screen suite against
# the real-OS frames.   tests/run.sh [suite ...]     (default: all in baseline.txt)
# Prints one score line per suite and FAIL if a score is below tests/baseline.txt.
# Full output of each suite: tests/out/<suite>.txt
set -e
cd "$(dirname "$0")"
REF=${CG_REF:-$HOME/dev/cg100/emu/ref}
[ -e ref ] || [ -L ref ] || ln -s "$REF" ref
[ -e sim ] || [ -L sim ] || ln -s ../sim/build sim
# GIAC1: also sim-giac (giac1test.py) when the host has giac (libgiac-dev): giac_cg.h from khicas-cg100's
# giaccore (make core there) if built, else sim/giac_cg.h, the same interface (V1IMP)
G=${SIM_GIAC:-$HOME/dev/khicas-cg100/build/light/giaccore}
[ -f "$G/giac_cg.h" ] || G=$(cd ../sim && pwd)
if [ -f /usr/include/giac/giac.h ]; then SIM_GIAC=$G ../sim/build.sh; else ../sim/build.sh; fi
export SIM_VANILLA=1      # the suites compare with the real OS: CG100+'s extra menu items hidden
export SIM_RAD=1          # ... scraped in Radian (a fresh CG100+ starts in Degree: gt5test checks that)
export SIM_LOWER=0        # ... and recorded with capital letters (a fresh CG100+ draws a, b, c: ez3test checks that)
mkdir -p out
SUITES=${*:-$(cut -d' ' -f1 baseline.txt)}
# V110MERGE: 1800 s, not 900: with both lanes' suites running at once (load 77 on 24 cores) the cgemu
# suites took up to 868 s (v1giactest) and v101tlbtest went past 900 before it ran its runs side by side
for n in $SUITES; do
    ( timeout ${SUITE_TIMEOUT:-5400} python3 $n.py > out/$n.txt 2>&1 || echo "exit $?" >> out/$n.txt ) &
done
wait
python3 score.py $SUITES
