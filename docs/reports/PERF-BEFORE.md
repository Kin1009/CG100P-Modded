# PERF-BEFORE: CG100+ speed and size before OPT1

Branch opt1 from main b8941a7 (gint1 merged), measured 9 Dec 2026 on the threadripper.

## How it is measured

`cgos/tests/perfbench.py` (new) replays what a student does as key sequences from HOME (`SIM_APP=os`), in the
simulator with its cost counter (`SIM_COST=1`, sim/sim.c). For every key it records:

- **cost**: this PC's instructions between taking the key and asking for the next one (perf counter, user mode),
  plus pixels copied back from kept pictures (as tests/costtest.py counts);
- **frames**: dupdate calls (whole-screen pushes); **glyphs**: characters drawn; **evals**: lines evaluated
  (a graph is some hundreds); **written**: bytes written to storage files (a flash write on the calculator);
- **the screen the key left**, as a hash of VRAM (new 12th number on the sim's COST line). PERF-AFTER compares
  every one of these between the builds: an optimisation must leave every screen the same.

Each sequence is run 3 times and the least count kept (the count moves about 3% run to run).
`perfbench.py --corpus` also replays every key file the novice critics saved (~/dev/cg100/critiques/nov0..nov5,
194 sequences, 6140 keys): real exam questions typed the way a student types them.

### What the simulator's count can't stand in for

- **The CPU.** The count is x86-64 instructions. The calculator's SH-4 runs without an FPU (`-m4-nofpu`): every
  double operation is a library call of tens to hundreds of instructions, where x86 needs one. Number-heavy keys
  (graphs, CAS, statistics) are relatively slower on the calculator than this count says; parsing and searching
  text relatively less so. 64-bit integer multiply/divide (the exact arithmetic) are library calls too.
- **Drawing primitives.** The sim's `dclear`, `drect`, `dsubimage` are plain C loops, one store a pixel; gint's
  are tuned assembly. Screen clears and the status bar weigh more here than there.
- **The display.** A frame push (dupdate) is a 177 KB DMA to the panel on the calculator; the sim only counts it.
- **Flash.** Bytes written to storage are counted, not timed; a flash write is far slower than RAM.
- **The boot and power-off animations** run for a fixed time by design; their cost here is per frame drawn.

So the numbers rank work and show what an optimisation removed; they are not milliseconds. Where an item matters
only on the calculator, it is a line in ~/dev/cg100/DEVICE-TODO.md.

## The benchmark set

| sequence | what it is |
|---|---|
| start-up | the first screen: boot to HOME drawn |
| home | moving on HOME |
| open-apps | HOME, open an app, HOME, for eight apps |
| calc-typing | typing a long expression in Calculate (68 keys) |
| calc-exe | EXE on ten A-level answers (exact forms) |
| calc-history | scrolling up and down the history |
| search | the search: typing "stationary", then "integrate" |
| catalog | CATALOG browsed |
| integrate | integrate(x^2+3x), Show Working |
| solve | solve(x^2-5x+6=0), Show Working |
| diff-working | differentiate e^-x(sin x+cos x), Show Working (nov5 q16a) |
| statpts | stationary points of e^(3x-5)/x^2, Show Working (nov5 q13) |
| area | Area form: exact area under 2x^3/(x^2+1), 0 to 4 (nov5 q14b) |
| trigsolve | Equation > Trig Solve sin2x=cos x, result |
| simult | Equation > Simultaneous, 2 unknowns, solved |
| binomial-exp | Binomial Expansion form (search "binomial") |
| binomial-cd | Distribution > Binomial, n=10 p=0.3, result and graph |
| series | Arithmetic Series form (nov0 q10a) |
| signchange | Sign Change form (nov5 q7b) |
| graph-draw | Graph&Table: three functions typed, graph drawn |
| graph-pan | the graph panned |
| graph-gsolve | Graph Solve: Root, next root, Intersection |
| graph-trig | sin x and cos x: Intersection (no picking), next |
| graph-trace | Trace along the graph |
| table | Table: made and scrolled |
| stat-100 | Statistics: 100 values typed into List 1 |
| stat-100-calc | ... 1-Variable on them, then back to the list |
| stat-100-graph | ... a histogram of them |
| theme | System > Display Settings > Theme: Dark picked, HOME, Calculate |
| save-resume | off (SHIFT AC) with work in two apps, then on again where it was |
| idle-save | the 1.5 s idle save after typing |
| --sim | --runs |

## Before (main b8941a7)

| sequence | keys | cost (M) | worst key (M) | frames | glyphs | evals | written B |
|---|---:|---:|---:|---:|---:|---:|---:|
| start-up | 1 | 2.42 | 2.42 (open) | 1 | 0 | 0 | 0 |
| home | 10 | 2.97 | 0.30 DOWN | 10 | 0 | 0 | 0 |
| open-apps | 16 | 33.42 | 3.61 TAN | 24 | 328 | 0 | 0 |
| calc-typing | 64 | 80.65 | 1.52 FRAC | 66 | 3809 | 0 | 0 |
| calc-exe | 62 | 75.61 | 1.51 EXE | 64 | 2793 | 8 | 0 |
| calc-history | 12 | 18.06 | 1.54 UP | 12 | 1044 | 0 | 0 |
| search | 32 | 389.70 | 18.92 DEL | 33 | 2815 | 0 | 0 |
| catalog | 17 | 16.58 | 1.93 CATALOG | 17 | 1135 | 0 | 0 |
| integrate | 11 | 13.95 | 2.01 TOOLS | 11 | 959 | 0 | 0 |
| solve | 15 | 19.83 | 1.95 TOOLS | 16 | 1497 | 0 | 0 |
| diff-working | 22 | 28.07 | 2.23 TOOLS | 22 | 2347 | 0 | 0 |
| statpts | 14 | 21.60 | 3.02 EXE | 14 | 1463 | 0 | 0 |
| area | 23 | 33.96 | 8.45 EXE | 23 | 1047 | 0 | 0 |
| trigsolve | 13 | 24.83 | 8.76 NEXTTAB | 14 | 795 | 0 | 0 |
| simult | 16 | 16.20 | 1.30 OK | 16 | 489 | 6 | 0 |
| binomial-exp | 9 | 11.11 | 1.30 EXE | 9 | 631 | 0 | 0 |
| binomial-cd | 13 | 15.60 | 1.24 EXE | 13 | 730 | 2 | 0 |
| series | 13 | 16.65 | 1.34 EXE | 13 | 1116 | 2 | 0 |
| signchange | 25 | 37.74 | 3.79 SQUARE | 27 | 1230 | 0 | 0 |
| graph-draw | 19 | 33.41 | 6.88 OK | 19 | 456 | 381 | 0 |
| graph-pan | 7 | 46.77 | 6.72 RIGHT | 7 | 322 | 2667 | 0 |
| graph-gsolve | 17 | 53.10 | 18.64 OK | 17 | 765 | 2276 | 0 |
| graph-trig | 7 | 12.40 | 7.88 4 | 7 | 147 | 758 | 0 |
| graph-trace | 9 | 5.34 | 1.26 TOOLS | 9 | 470 | 7 | 0 |
| table | 17 | 28.40 | 6.88 OK | 17 | 924 | 561 | 0 |
| stat-100 | 300 | 315.33 | 1.08 8 | 300 | 12753 | 100 | 0 |
| stat-100-calc | 9 | 10.05 | 1.34 NEXTTAB | 9 | 447 | 0 | 0 |
| stat-100-graph | 3 | 4.94 | 2.46 OK | 3 | 265 | 0 | 0 |
| theme | 24 | 34.73 | 3.61 TAN | 26 | 987 | 1 | 192 |
| save-resume | 4 | 199.66 | 116.59 ON | 6 | 261 | 0 | 2292 |
| idle-save | 2 | 1.50 | 1.49 1 | 1 | 90 | 0 | 0 |

novice key files: 194 sequences, 6140 keys, cost 37467.6M, frames 6759
the 15 costliest keys:
    nov:nov4/q8b#0           XTT           72.97M  frames 1 evals 0
    nov:nov4/q8b#0           MINUS         71.55M  frames 1 evals 0
    nov:nov4/q15#1           1             71.25M  frames 1 evals 0
    nov:nov4/q8b#0           MUL           71.22M  frames 1 evals 0
    nov:nov4/q15#1           SIN           70.58M  frames 1 evals 0
    nov:nov4/q15#1           6             69.82M  frames 1 evals 0
    nov:nov4/q15#1           2             69.79M  frames 1 evals 0
    nov:nov4/q15#1           SQUARE        69.75M  frames 1 evals 0
    nov:nov4/q15#1           MUL           69.62M  frames 1 evals 0
    nov:nov5/q12b#0          DIV           61.28M  frames 1 evals 0
    nov:nov5/q12b#1          DIV           61.26M  frames 1 evals 0
    nov:nov4/q8b#0           POW           58.27M  frames 1 evals 0
    nov:nov4/q15#1           SQRT          56.44M  frames 1 evals 0
    nov:nov4/q15#1           DIV           55.76M  frames 1 evals 0
    nov:nov4/q10bii#1        SQUARE        55.46M  frames 1 evals 0


What stands out:

1. **The search (SHIFT CATALOG)**: each letter typed cost 7-70M, growing with the length of the query
   (multi-word questions: "area of the shaded region"). Every other key costs about 1M. On the calculator this is
   a visible pause per letter, the worst lag a student meets: the 15 costliest keys in the critics' files are all
   letters typed into the search.
2. **Graph plotting** re-parses each function's text for every point (about 130 points a curve): drawing, panning
   (6.7M a step), the Table and Graph Solve (Root: 18.6M) all pay it.
3. **Trig Solve's result tab** (8.8M) and **Area's EXE** (8.5M): the CAS doing the work, once per answer.
4. **Every key redraws the whole screen** (about 1M a key in Calculate): glyphs drawn one pixel at a time from the
   OS font, the status bar, the clear.
5. Off (SHIFT AC, 80M) and on (ON, 117M) are the power-off and boot animations: fixed length by design.

## Size

CGOS.g3a (`./build.sh cgos`, 0 errors): **1,566,840 B**. ELF: text 1,532,244 B, data 5,920 B, bss 280,912 B.
The build already uses `-Os -ffunction-sections -fdata-sections -Wl,--gc-sections`, so functions nothing calls are
not in the file.
