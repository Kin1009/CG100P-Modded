#!/bin/sh
# V101WORK: build sim/build/v101h (and v101h-giac when the sim-giac build can be made): the survey harness
set -e
cd "$(dirname "$0")/../sim"
SRC=../src
FILES=$(ls $SRC/*.c | grep -v -e '/main\.c$' -e '/packed_assets\.c$')
[ -f build/assets.o ] || ./build.sh
gcc -w -O1 -g -DM2_HOST -DSIM_COST_ON -I. -I$SRC -include fxprintf.h -DSIM_WRAP_TEXT -Wl,--wrap=os_text -Wl,--wrap=m2_draw -Wl,--wrap=m2_draw_color -o build/v101h ../tests/v101harness.c build/assets.o $FILES -lm &
if [ -f /usr/include/giac/giac.h ]; then
    G=${SIM_GIAC:-$HOME/dev/khicas-cg100/build/light/giaccore}
    [ -f "$G/giac_cg.h" ] || G=$(pwd)
    [ -f build/giac_host.o ] || g++ -O1 -g -c giac_host.cc -I"$G" -o build/giac_host.o
    gcc -w -O1 -g -DM2_HOST -DSIM_COST_ON -DCG_GIAC=1 -I. -I$SRC -I"$G" -include fxprintf.h -DSIM_WRAP_TEXT -Wl,--wrap=os_text -Wl,--wrap=m2_draw -Wl,--wrap=m2_draw_color -o build/v101h-giac ../tests/v101harness.c build/assets.o $FILES build/giac_host.o -lgiac -lgmp -lstdc++ -lm &
fi
wait
