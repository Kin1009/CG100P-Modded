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
export SIM_LINES=1        # V200SMOOTH: Graph Lines Casio, what the frames are (v200smoothtest checks Smooth)
mkdir -p out
SUITES=${*:-$(cut -d' ' -f1 baseline.txt)}
# V110MERGE: 1800 s, not 900: with both lanes' suites running at once (load 77 on 24 cores) the cgemu
# suites took up to 868 s (v1giactest) and v101tlbtest went past 900 before it ran its runs side by side
# 23 Dec: first every suite that is not a long run of Casio's OS in the emulator, at once; then those, CG_HEAVY_JOBS at a time.
# All together they starved each other: with lanes at work on a slowed PC they ran out of time (limits of 600 to 900 s), staged they need 25 min
HEAVY=" partscachetest partstest partsgiactest v200stoptest v200g3dtest v200smoothtest v200boottest v103powertest v200animtest v110idletest v200snaptest v101tlbtest v101boottest v101settest v101darktest v1giactest v1pwrtest v1hwtest onbtest latetest packstest "
one() { timeout ${SUITE_TIMEOUT:-5400} python3 $1.py > out/$1.txt 2>&1 || echo "exit $?" >> out/$1.txt; }
later=
for n in $SUITES; do
    case "$HEAVY" in *" $n "*) ;; *) one $n & ;; esac
done
wait
# (HEAVY has the longest first, and the next one starts as soon as one is done: in fixed groups of four, three waited for the slowest)
for n in $HEAVY; do case " $(echo $SUITES) " in *" $n "*) later="$later $n";; esac; done
export SUITE_TIMEOUT
[ -z "$later" ] || printf '%s\n' $later | xargs -P "${CG_HEAVY_JOBS:-4}" -I{} sh -c 'timeout ${SUITE_TIMEOUT:-5400} python3 {}.py > out/{}.txt 2>&1 || echo "exit $?" >> out/{}.txt'
r=0; python3 score.py $SUITES || r=$?
# CG_TESTED_DIR: a full run that passed is noted there under the tree it ran on, so that the same tree needn't be tested twice
# (the chain's merge of a job that had main in it already). Only when what was tested is what is committed: nothing changed, and every
# build the suites load is of this code
if [ $r = 0 ] && [ -n "$CG_TESTED_DIR" ] && [ $# = 0 ] && [ -z "$(git status --porcelain -uno)" ]; then
    ok=1
    for f in ../CGOS.g3a ../CGOS-giac.g3a ../CGOS-cmtest.g3a ../../hwbig/HwBig.g3a ../../hwbig/HwBigF.g3a; do
        id=$(grep -aoE 'CGBUILD:[-A-Za-z0-9]+' "$f" 2>/dev/null | head -1)
        case "$id" in ""|*-dirty-*) ok=0; break;; esac
        c=$(echo "$id" | sed -E 's/.*-([0-9a-f]{7,})-[0-9]{4}-[0-9]{4}$/\1/')
        git diff --quiet "$c" HEAD -- ../src ../assets ../mpy ../mpy129 ../tools ../CMakeLists.txt ../../lib ../../hwbig ../../build.sh ../../tools 2>/dev/null || { ok=0; break; }
    done
    [ $ok = 0 ] || { mkdir -p "$CG_TESTED_DIR"; date > "$CG_TESTED_DIR/$(git rev-parse 'HEAD^{tree}')"; }
fi
exit $r