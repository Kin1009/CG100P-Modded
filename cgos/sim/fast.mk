# V1APPS2: incremental sim build for development (same flags as build.sh): make -f fast.mk -j
SRC=../src
FILES=$(filter-out $(SRC)/main.c $(SRC)/packed_assets.c,$(wildcard $(SRC)/*.c))
OBJS=$(patsubst $(SRC)/%.c,build/obj/%.o,$(FILES)) build/obj/sim.o
CF=-w -O1 -g -DM2_HOST -DSIM_COST_ON -I. -I$(SRC) -include fxprintf.h -DSIM_WRAP_TEXT
build/sim: $(OBJS) build/assets.o
	gcc -o $@ $(OBJS) build/assets.o -Wl,--wrap=os_text -Wl,--wrap=m2_draw -Wl,--wrap=m2_draw_color -lm
build/obj/%.o: $(SRC)/%.c $(wildcard $(SRC)/*.h)
	@mkdir -p build/obj
	gcc $(CF) -c $< -o $@
build/obj/sim.o: sim.c $(wildcard *.h) $(wildcard $(SRC)/*.h)
	@mkdir -p build/obj
	gcc $(CF) -c $< -o $@
