# REPORT v101geom2: Geometry's TOOLS > Animate, for CG100+ 1.1.0

Branch v101geom2 (worktree ~/dev/cg100-addins-v101geom2), from main 5117f3b4 (v110geom merged). No other repo was
touched, so there are no v101geom2 branches elsewhere. Nothing was flashed, copied to a calculator, pushed or published;
cgemu was only run. The inbox (~/dev/cg100/inbox-v101geom2.md) had no notes at the start or the end.

Done: **item 1, all of TOOLS > Animate**, plus Option > Area Calc's message (part of item 2). Items 2-6 are briefed as
**v101geom3** (~/dev/cg100/brief-v101geom3.md, queued after v101geom2 in chain-queue.txt) with what was measured here.

## Item 1: TOOLS > Animate

What was wrong: every Animate item showed "Coming in a future update." (frame a4, Edit Animation, was 28,427 px off).

What changed (cgos/src/geom.c; all measured in cgemu --os against OS 02.20):
- **Add / Replace Animation**: a point on a curve (GK_ON) and that curve both selected; else the OS's "First select /
  the applicable figure.". A circle runs from angle 0 anticlockwise, an arc or semicircle from its start, a polygon
  round its sides, a line by t. Up to 8 animations; the figure's save state (GEOM_STATE 3, still reads 2) keeps them,
  with the traces and the table's columns, and drops any whose objects are deleted.
- **Trace**: "First select point(s)." without a point. OS 02.20 in the emulator draws **no** trace marks (its VRAM and
  panel only ever show black and white), so vanilla draws none; outside vanilla CG100+ leaves blue dots along the path
  (a heap array, freed with the figure). DEVICE-TODO asks what a real calculator does.
- **Go (once) / Go (repeat)**: deselects, no pointer, an empty status bar; Steps frames at t0 + k(t1-t0)/(Steps-1),
  **one every 500 ms**, the last held 500 ms, then everything as it was; AC/BACK stop it, HOME leaves; Times 0 = for
  ever. No hover on the object under the pointer until the next key (as the OS). "First configure / animation
  settings." without an animation.
- **Edit Animation**: the OS's screen (math font rows: Times, Steps, Animations with each point and its t0/t1,
  Traces), the lit row's ">" / pen / "..." icon, the scrollbar, the Times dialog "Times(0=∞)" "[0~20]:" (the big ∞ as
  the OS draws it), Steps "[2~100]:" (its line 18 px longer for three digits), t0/t1 typed in the row (-10..10, else
  "Out of Domain" over the dimmed dialog), TOOLS > Delete for an animation, a trace, all of either.
- **Add Table / Display Table**: the columns the OS offers for the selection (X/Y, Length, Slope, Radius, Circumf,
  Area; Perimeter and the angles by the same rule, not measured), values cut to 6 characters as the OS, the table's
  boxes and bars to the pixel, LEFT/RIGHT/UP/DOWN, TOOLS > Store > List Memory ("List[1~26]:", into CG100+'s lists) and
  > Spreadsheet ("Spreadsheet Name:", into the Spreadsheet app: new sheet.c sheet_store_table), TOOLS > Delete /
  Delete All (the OS's confirmation). The measurement box's ^ menu: Add Table (only with an animation), Paste, Unlock,
  Lock, as the OS.
- Found on the way and fixed: the dialogs' value is right-aligned with a cursor cell as the OS (2 px further left),
  no cursor in an empty Times/Steps/List dialog and no cursor cell under an error (the OS's "55" ends at 322); the
  status bar under an error shows Deg/Rad, not the measurement (frame att 549 -> 0); a coordinate's minus is Casio's
  narrow negative sign in the status bar and box; point + circle/arc gives the distance and On measurements.
- **The hover over a selected object** (item 4's "dithered pattern", done here because Animate's frames need it):
  three levels as the OS — none right after OK/ALPHA/XTT picked it; its marks dithered after a tool, a dialog or the
  box going back (and the line redrawn over its marks); dithered and the line yellow after the pointer moves or an
  Animate action. With a transformation tool on, only what the tool can pick is lit (rot 283 -> 10 again). A selected
  curve's marks are drawn after the points (the OS inverts them over a point at a mark).
- **Key-to-frame speed on the calculator build** (cgemu --raw, 20/50 ms samples, OS beside CGOS.g3a, same keys):
  Go first stepped 250 ms ahead of the OS (the sim had been tuned to a first wait of 250 ms); with 500 ms every step
  lands in the same 50 ms sample as the OS (6, 16, 26 of 34). Edit Animation opens within 40 ms of the key on the
  calculator build, the OS in 60-80 ms. The calculator build had lost the lit row's ">" and icons (placed from
  at_right(0), off the bar in the wider frame): now placed from the bar's end; Full Screen showed the same and is fixed.

How it was checked:
- **v101geomtest**: 59 new cgemu frames (anim_*: Add, Trace, Edit Animation and every dialog, Delete, the table and its
  menus, Store, the box's ^ menu, the table's Radius / Circumf / Area / Slope columns, Go at 150 ms, 1.1 s, 5.1 s and 12 s) plus area_calc. **287 of 438**
  identical (baseline was 232 of 378; 51 of the 60 new ones exact). Older frames improved: a4 28,427 -> 0, att 549 -> 0,
  pan_ok 347 -> 165, sc_pt25n 89 -> 17, sc_i_nb 230 -> 82, ngon_dlg 66 -> 0, trs_go 249 -> 222, refl/nfmt_sel 228 -> 205,
  f6 777 -> 754; none got worse. Still off: a selected point on a selected segment at one of its marks (anim_an_sel2
  42 px, anim_an_add/ed_back/ed_t0back 27, anim_tr/at_c_back 13), a circle's rasterisation (anim_c_add 136), one pixel
  in anim_a_free.
- Four blink-phase frames (the OS's cursor shows about 260 ms after a key) were taken with the cursor on (wait=390 in
  their emu keys), as the sim draws it at once.
- **v110geomtest 43 of 43** (was 42): its theme section now runs Edit Animation, the Times dialog, its Tools, the table
  and its Tools > Delete, the box's ^ menu, Go, Store in List Memory and a trace in every theme with the readability
  check, and a new check runs them all in Full Screen.
- cgemu running the calculator build (not --os): Edit Animation, the Times dialog, the table, Tools > Delete, the ^
  menu, Store in List Memory, Area and the trace row draw as in the sim.

## Item 2 (part): Option > Area Calc

The OS says "Create at least one figure / with a fill color." when no figure has a fill colour; CG100+'s Geometry
has no fill colours, so that message is the OS's answer here (frame area_calc: 0 px). Option > Expression and
Construct > Attached Angle are briefed (v101geom3 items 1-2, with the OS's behaviour measured here).

## The 2 MiB budget, start-up time

- Animate took CGOS.g3a to 2,104,312 B, 7,160 B past 2 MiB (merge-base main: 2,092,580 B).
- tools/mkpacked.py: the eight non-HOME pictures that save the most as zlib (Backlight Level's page bl_a, Language and
  Country's art, Spreadsheet's status bar, Memory's two tab bars, Distribution's full-screen bar): 10,226 B less.
- As zlib they made ON 5-15 ms slower (v103powertest: CG+'s HOME at 2425 ms against 2420, 855 against 840), so they
  are a new **ONE** set: not unpacked at start but when first drawn (assets_unpack_img, a weak no-op in the sim, which
  has its pictures unpacked). v103powertest 42 of 42.
- **CGOS.g3a 2,094,128 B** (+1,548 B on the merge-base; 3,024 B under 2 MiB). Calculator build: 0 errors.
- Checked on the calculator build in cgemu: Backlight Level, Language, Country and Spreadsheet's status bar draw
  as in the sim (Memory's tabs and Distribution's full bar use the same call; not looked at in the emulator: a
  DEVICE-TODO line).
- The giac build (CGOS-giac.g3a 5,182,264 B) and the codemap test build were built; v1hwtest (static RAM under
  512 KiB), v1giactest, v101tlbtest at baseline. opt1test: only the seven changed pictures' lines of opt1_packed.txt
  were edited (397 of 397); v110mergetest's list of zlib pictures has the eight (36 of 36).

## Suites

`cd cgos && tests/run.sh` (go on PATH, all builds present): **ALL AT BASELINE**. baseline.txt: v101geomtest 287 438,
v110geomtest 43 43.

## Shots (docs/shots/v101geom2/)

- animate-os-vs-sim.png: OS 02.20 (cgemu) | sim | differences, for Edit Animation, the Times dialog, its Tools, the
  table, its Tools, the box's ^ menu, Go, Store in List Memory, an Area column.
- animate-dark.png, animate-casio-unlocked.png, animate-high-contrast-dark.png, animate-sunset.png: those screens in
  four themes. animate-full.png: Full Screen.
- home-unchanged.png: HOME (the daily screens were not changed; only cold start's unpacking moved, see above).

## DEVICE-TODO (v101geom2 lines)

Go's 0.5 s steps; whether a real calculator draws trace marks; Edit Animation's row icons and the dialog cursor;
the table's Store to List / Spreadsheet; cold start and the eight pictures unpacked when first drawn; themes and Full
Screen.

## Traps

- cgemu's key tap runs until the calculator is idle (at least --key-ms): time key-to-frame only with --raw (and
  wait= between keys, as the OS needs more than a short tap's time to open Geometry).
- cgemu frames of the calculator build are 396 wide: anything placed with at_right() on a 384 layout falls off.
- The hover rules depend on how the selection was made (OK vs pointer move vs TOOLS action): qlev in geom.c.
