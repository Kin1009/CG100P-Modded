# BlockWorld

An original voxel sandbox for the fx-CG100: walk round a generated world of blocks, dig, build,
watch the day turn to night, and save the world. The textures, block set, HUD and menus are all
original, drawn in code (`src/render.c`, `src/game.c`).

    ./build.sh voxel                      # -> voxel/BlockWorld.g3a
    make -C voxel/host                    # host build (gcc, zlib)
    make -C voxel/host shots              # runs the test scripts -> voxel/shots/*.png
    make -C voxel/host bench-sim          # SH4 instruction counts per frame (GDB simulator)

![title](shots/01-title.png) ![meadow](shots/04-meadow.png)
![dusk](shots/17-dusk.png) ![night](shots/18-night-lamps.png)

## Controls

| Key | In the world |
|---|---|
| Arrows | look around |
| 8 / 5 | walk forward / back |
| 4 / 6 | step left / right |
| EXE or 0 | jump (swim up in water, rise in fly mode) |
| 2 | sink (fly mode) |
| 7 | break the block in the sights (hold to keep breaking) |
| 9 | place the hotbar block (hold to keep placing) |
| 1 / 3 (or − / +) | hotbar left / right |
| OK (or TOOLS) | pause menu |
| BACK | leave: save and quit, quit without saving, or keep playing |
| X,θ,T | frame rate, render time, position and clock on / off |

In menus: Up/Down (Left/Right in the block list) and OK or EXE; BACK goes back.
The same list is on the Controls screen (title screen, or the pause menu).

Pause menu: resume, save, load, choose the block for the current hotbar slot (all 20 blocks),
view mode (fast 132×75 ×3, sharp 198×112 ×2, turbo 99×56 ×4), view distance 12–28 blocks,
fly mode, skip 3 hours, stop time, controls, new world, quit.

## The game

- **World:** 128 × 128 columns × 32 blocks, one byte per block (512 KiB on the heap). X and Z wrap
  round (a torus), so there is no edge. Layer 0 is unbreakable basalt.
- **Generation** (`src/world.c`): integer value noise that tiles with the 128-block period; a height
  map from four octaves; four biomes from temperature / moisture / mountain noise: meadow (turf,
  round trees), desert (sand over ochre, rock spires), tundra (snow, pines, frozen lakes) and
  highlands (bare slate, snow caps); lakes at sea level 10 with sand shores; winding caves from two
  3-D noise fields; copper veins and glow crystals in the slate.
- **Blocks:** turf, soil, slate, sand, trunk, foliage, snow, frost, ochre, copper vein, glow crystal,
  basalt, water, clay brick, boards, mosaic, lamp, needles, rose dye, cobalt dye. Each has 8 × 8
  textures (top, side, bottom) made procedurally from colour ramps.
- **Player:** 0.6 × 1.75 box, eye at 1.6, gravity, jumping (1.3 blocks), axis-by-axis collision,
  slower movement and swimming in water, fly mode. Physics runs at a fixed 30 ticks a second, so
  speed does not depend on the frame rate.
- **Editing:** a ray from the eye picks the block within 5 blocks (outlined in white); break, or
  place against the face looked at (never inside the player). Creative: blocks are unlimited.
- **Day and night:** 10-minute day. Light level, sky gradient (with a dusk glow), a square sun and
  moon, stars at night, fog colour; lamps glow at full brightness at night.
- **Saving:** `BWORLD.SAV`, only from the menu or the quit dialog. The world is regenerated from
  its seed, so the file holds the seed, the player and the run-length-encoded XOR of the world
  against the fresh generation: an edited world is usually a few hundred bytes. Written with the
  base's `save_write` (checksum), read with `save_read`; a damaged file is refused.

## How the renderer works (`src/render.c`)

- One ray per low-res pixel, walked cell by cell through the grid with the Amanatides–Woo DDA in
  16.16 fixed point; no FPU anywhere.
- Ray directions are `forward + a·right + b·up` with |forward| = 1, so the ray parameter is the
  depth along the view axis: fog needs no square root and there is no fish-eye. Directions are
  built incrementally (adds only) along each row.
- The per-axis step `1/|d|` comes from a 257-entry reciprocal table with linear interpolation
  (error < 3·10⁻⁵), not a division.
- The cell walk is specialised for the 8 direction-sign octants (and for "inside water"), so steps
  are constants; one cell step is ~17 SH4 instructions. Columns are 32 bytes, one cache line, and
  the index is `z<<12 | x<<5 | y`, so wrapping is one AND.
- The hit point on the face gives the texel; colour = `lut[face shade][fog level][palette index]`
  (5 × 8 × 128 RGB565 entries), rebuilt only when the light or fog colour changes. Fog is dithered
  over the last 8 blocks of the view distance and blends into the horizon colour of the sky.
- Water is see-through: the first water surface is remembered and the ray goes on; the result is a
  50 % blend. Inside water everything is tinted.
- The low-res frame is scaled up into gint's VRAM with 32-bit stores (the VRAM is uncached), then
  the HUD and menus are drawn at full resolution with a font converted from the base's `font_s`.

## Frame-rate estimate

Measured: SH4 instructions per frame in the GDB SH simulator (`host/sim.sh`, same C, sh-elf-gcc
16.2 `-m4-nofpu -O2` as the calculator build), from `host/bench-sim.txt`:

| view (view distance 20) | ray casting | rest (blit, HUD, physics) | total |
|---|---|---|---|
| fast 132×75, meadow / tundra | 5.5–6.1 M | 0.63 M | 6.2–6.7 M |
| fast, desert / lakeshore / looking up | 6.9–7.8 M | 0.63 M | 7.6–8.5 M |
| sharp 198×112, meadow | 12.9–13.6 M | 0.88 M | 13.8–14.5 M |
| sharp, desert / lakeshore | 15.5–16.6 M | 0.88 M | 16.4–17.4 M |
| turbo 99×56 | 3.4 M | 0.51 M | 3.9 M |

From instructions to time, at gint's F4 clock (235.9 MHz CPU, set by `main.c` as CGDoom does):

- 1.3 cycles per instruction: the simulator's own model gives 1.14 (taken branches cost 2); add
  load-use stalls in the cell loop, partly offset by the SH-4A's dual issue.
- The world reads are cache-friendly: a frame touches a few hundred 32-byte columns plus 10 KiB
  of colour table and 4 KiB of textures, about the size of the 32 KiB operand cache; allow ~2 ms
  of line fills from SDRAM.
- The upscale writes 44,352 longwords to uncached VRAM at ~13 cycles each: ~2.5 ms.
- `dupdate()` pushes the frame by DMA in the background (~11 ms) while the next frame is ray cast
  into cached RAM, so it adds little.

| mode | estimate per frame | frame rate |
|---|---|---|
| fast (default) | 6.2–8.5 M × 1.3 / 236 MHz + 4.5 ms = 39–51 ms | **~20–25 fps** |
| sharp | 13.8–17.4 M × 1.3 / 236 MHz + 4.5 ms = 80–100 ms | ~10–12 fps |
| turbo | 3.9 M × 1.3 / 236 MHz + 4 ms = 26 ms | ~35 fps |

So fast mode should stay well above 10 fps everywhere; sharp mode is at about 10 fps. A shorter
view distance (menu) makes both faster. World generation is ~65 M instructions (~0.4 s); saving
regenerates the world once to diff against it (~0.4 s plus the file write).
This is an estimate: nothing has run on the calculator yet. The stats line (X,θ,T) shows the
real frame rate and render time there.

## Testing on the PC (`host/`)

`host/host.c` is a second platform for the same engine: scripted input, frames written as PNG.

    ./bw-host script.txt [outdir [datadir]]
      hold A+B N | tap A | wait N | shot NAME | bench N [label] | tp X Y Z YAW PITCH | map NAME

Buttons: `FWD BACK SL SR LL LR LU LD JUMP DOWN BRK PLC PREV NEXT MENU QUIT OK STATS`.
Scripts in `host/scripts/`: `title` (title, controls), `tour` (biomes, water, digging, fly,
view modes, dusk, night), `build` (break, place, block list, pillar, save, quit dialog) and
`reload` (load from the title: `31-reloaded.png` matches `27-saved.png`). All of them also run
clean under AddressSanitizer and UBSan. `host/sim.sh` builds the same files for the GDB SH
simulator and prints instruction counts (needs `~/dev/cgdoom-cg100`; its patched simulator,
`make -C ~/dev/cgdoom-cg100/src/sim SIM_BUILD=/tmp/bwsim sim-tool`, failed to link here without
`-lm`, so `/tmp/bwsim/tools/sh-elf-run64` was linked by hand with `-lm` added).

## Files

    src/bw.h        engine interface (world, renderer, game, platform hooks)
    src/world.c     world storage, noise, generation, block names
    src/render.c    textures, palettes, sky, ray caster, picking, upscale
    src/game.c      states, physics, editing, HUD, menus, text, save/load
    src/main.c      calculator platform: keys, VRAM, files, F4 clock
    src/font.h      generated by tools/mkfont.py from lib/fonts/font_s (θ at code 127)
    src/sintab.h    generated by tools/mksin.py
    tools/          mkfont.py, mksin.py, mkicons.py (the menu icons)
    host/           host platform, scripts, simulator build, bench-sim.txt
    shots/          screenshots from the host build

## Notes on the base

- Nothing in `lib/` or `cgos/` was changed. The engine draws its own text into its framebuffer
  (font converted from the base's `font_s`) so that the host build renders exactly the same
  screens; the base's `text()` is not used.
- The base has no clock control: `main.c` calls gint's `clock_set_speed(CLOCK_SPEED_F4)` itself;
  gint restores the OS clock when the add-in returns.
- `new-addin.sh` allows 8-character names, so the target is `blockwld`; `CMakeLists.txt` then
  names the file `BlockWorld.g3a` and the add-in "BlockWorld" as asked. If the calculator's
  storage truncates the 10-character file name, rename it to `BLOCKWLD.G3A`.

## What is missing

- Not run on the calculator: the frame rate, the key map, F4 stability and saving to flash are
  untested there.
- No light propagation (lamps glow but do not light their surroundings), no shadows.
- Water does not flow; sand does not fall.
- Creative only: no inventory counts, crafting, health, creatures or sound (the fx-CG100 has none).
- A fixed 128 × 128 × 32 world; no chunks or streaming.
