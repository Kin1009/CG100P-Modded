# Host build of BlockWorld: the engine in ../src with host.c as platform.
#   make            -> bw-host
#   make shots      -> runs the test scripts, PNGs into ../shots
SRC = ../src/world.c ../src/render.c ../src/game.c host.c
CFLAGS = -O2 -g -std=gnu11 -Wall -Wextra -Wno-unused-parameter -DBW_PNG

bw-host: $(SRC) ../src/bw.h ../src/font.h ../src/sintab.h
	$(CC) $(CFLAGS) -o $@ $(SRC) -lz

shots: bw-host
	mkdir -p run
	rm -f run/BWORLD.SAV
	./bw-host scripts/title.txt ../shots run
	./bw-host scripts/tour.txt ../shots run
	./bw-host scripts/build.txt ../shots run
	./bw-host scripts/reload.txt ../shots run

# SH4 instruction counts per frame in the GDB simulator (see ../README.md)
bench-sim:
	./sim.sh scripts/bench.txt 2>&1 | grep -E '^bench|SIMSTATS' | tee bench-sim.txt

clean:
	rm -f bw-host
	rm -rf run
