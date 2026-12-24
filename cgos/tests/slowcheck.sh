#!/bin/sh
# Every frame of every screen suite drawn twice: as the OS draws it now (pictures
# kept, only changed rows drawn) and with SIM_SLOW=1 (everything drawn again on
# every key). The two must be the same pixel for pixel.   tests/slowcheck.sh [suite ...]
cd "$(dirname "$0")"
../sim/build.sh
export SIM_VANILLA=1
SUITES=${*:-$(cut -d' ' -f1 baseline.txt)}
D=$(mktemp -d); trap 'rm -rf "$D"' EXIT; trap 'exit 130' INT TERM
# (one pass after the other: two copies of a suite at once share its scratch files)
for n in $SUITES; do
    ( SIM_HASHLOG=$D/fast.$n timeout 900 python3 $n.py > /dev/null 2>&1 ) &
done
wait
for n in $SUITES; do
    ( SIM_SLOW=1 SIM_HASHLOG=$D/slow.$n timeout 900 python3 $n.py > /dev/null 2>&1 ) &
done
wait
for n in $SUITES; do
    [ -f $D/fast.$n ] || continue
    sort $D/fast.$n >> $D/fast; sort $D/slow.$n >> $D/slow
    rm -f $D/fast.$n $D/slow.$n
done
echo "frames: $(wc -l < $D/fast)"
if cmp -s $D/fast $D/slow; then echo "SLOWCHECK: ALL THE SAME"
else diff $D/fast $D/slow | head -20; echo "SLOWCHECK: DIFFERENT"; exit 1; fi
