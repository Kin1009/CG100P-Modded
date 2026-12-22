# PERF-AFTER: CG100+ speed and size after OPT1

Branch opt1 (from main b8941a7), measured 9 Dec 2026 on the threadripper, the same way as PERF-BEFORE.md
(`cgos/tests/perfbench.py`, the least of 3 runs, x86 instructions in the simulator; see PERF-BEFORE.md for what
that count can and can't stand in for).

```
python3 cgos/tests/perfbench.py --corpus --json /tmp/opt1/after.json
python3 cgos/tests/perfbench.py --same    /tmp/opt1/before.json /tmp/opt1/after.json
python3 cgos/tests/perfbench.py --compare /tmp/opt1/before.json /tmp/opt1/after.json
```

**Every screen is the same.** `--same` compares the VRAM hash after every key of every sequence and of the 194
novice key files: 6946 of 6946 screens are the same as main's. The frame counts (dupdate calls) are the same
for every sequence too: nothing here was done by drawing less, only by computing the same picture with less work.

## Before and after, per benchmark

Cost in millions of x86 instructions for the whole sequence. The worst key is the costliest single key in it,
which is what a student feels as a pause.

| sequence | before (M) | after (M) | after/before | frames before | after | worst key before (M) | after |
|---|---:|---:|---:|---:|---:|---:|---:|
| start-up | 2.42 | 2.42 | 100% | 1 | 1 | 2.42 | 2.42 |
| home | 2.97 | 2.97 | 100% | 10 | 10 | 0.30 | 0.30 |
| open-apps | 33.42 | 32.91 | 98% | 24 | 24 | 3.61 | 3.46 |
| calc-typing | 80.65 | 74.09 | 92% | 66 | 66 | 1.52 | 1.36 |
| calc-exe | 75.61 | 70.54 | 93% | 64 | 64 | 1.51 | 1.36 |
| calc-history | 18.06 | 16.23 | 90% | 12 | 12 | 1.54 | 1.39 |
| search | 389.70 | 62.20 | 16% | 33 | 33 | 18.92 | 2.19 |
| catalog | 16.58 | 15.24 | 92% | 17 | 17 | 1.93 | 1.84 |
| integrate | 13.95 | 12.87 | 92% | 11 | 11 | 2.01 | 1.88 |
| solve | 19.83 | 18.06 | 91% | 16 | 16 | 1.95 | 1.83 |
| diff-working | 28.07 | 25.42 | 91% | 22 | 22 | 2.23 | 2.05 |
| statpts | 21.60 | 20.09 | 93% | 14 | 14 | 3.02 | 2.97 |
| area | 33.96 | 32.43 | 95% | 23 | 23 | 8.45 | 8.37 |
| trigsolve | 24.83 | 23.61 | 95% | 14 | 14 | 8.76 | 8.61 |
| simult | 16.20 | 15.51 | 96% | 16 | 16 | 1.30 | 1.16 |
| binomial-exp | 11.11 | 10.15 | 91% | 9 | 9 | 1.30 | 1.21 |
| binomial-cd | 15.60 | 14.41 | 92% | 13 | 13 | 1.24 | 1.16 |
| series | 16.65 | 14.76 | 89% | 13 | 13 | 1.34 | 1.19 |
| signchange | 37.74 | 31.68 | 84% | 27 | 27 | 3.79 | 2.31 |
| graph-draw | 33.41 | 28.48 | 85% | 19 | 19 | 6.88 | 2.57 |
| graph-pan | 46.77 | 16.43 | 35% | 7 | 7 | 6.72 | 2.36 |
| graph-gsolve | 53.10 | 24.81 | 47% | 17 | 17 | 18.64 | 8.39 |
| graph-trig | 12.40 | 9.03 | 73% | 7 | 7 | 7.88 | 4.66 |
| graph-trace | 5.34 | 4.73 | 89% | 9 | 9 | 1.26 | 1.21 |
| table | 28.40 | 21.27 | 75% | 17 | 17 | 6.88 | 2.57 |
| stat-100 | 315.33 | 299.69 | 95% | 300 | 300 | 1.08 | 1.02 |
| stat-100-calc | 10.05 | 9.40 | 94% | 9 | 9 | 1.34 | 1.22 |
| stat-100-graph | 4.94 | 4.52 | 91% | 3 | 3 | 2.46 | 2.25 |
| theme | 34.73 | 32.94 | 95% | 26 | 26 | 3.61 | 3.46 |
| save-resume | 199.66 | 199.20 | 100% | 6 | 6 | 116.59 | 116.44 |
| idle-save | 1.50 | 1.34 | 89% | 1 | 1 | 1.49 | 1.33 |
| all novice key files | 37467.6 | 10041.2 | 27% | | | | |

## The novice corpus

194 sequences and 6140 keys of real exam questions, typed the way the critics typed them:
**37,468M before, 10,041M after (27%)**. Before, the 15 costliest keys were all letters typed into the search,
at 55-73M each. After, the search letters are gone from that list. What is left at the top is EXE on CAS answers,
work done once per answer:

```
novice key files: 194 sequences, 6140 keys, cost 10041.2M, frames 6759
the 15 costliest keys:
  nov:nov5/q12b#1          EXE           22.55M  frames 1 evals 0
  nov:nov3/q8b#2           EXE           10.89M  frames 1 evals 0
  nov:nov3/q8b#1           EXE           10.61M  frames 1 evals 0
  nov:nov4/recheck-nov3#3  EXE           10.61M  frames 1 evals 0
  nov:nov4/q8a#1           EXE            9.47M  frames 1 evals 346
  nov:nov5/recheck-nov4#1  EXE            9.47M  frames 1 evals 346
  nov:nov4/recheck-nov3#5  EXE            8.43M  frames 1 evals 0
  nov:nov5/q14b#0          EXE            8.37M  frames 1 evals 0
  nov:nov3/recheck-nov2#0  EXE            7.92M  frames 1 evals 0
  nov:nov4/q8b#0           EXE            7.53M  frames 1 evals 261
  nov:nov0/q5#0            EXE            7.03M  frames 1 evals 0
  nov:nov0/q5#2            EXE            7.02M  frames 1 evals 0
  nov:nov5/recheck-nov4#3  EXE            6.07M  frames 1 evals 0
  nov:nov1/q10ai#0         EXE            5.52M  frames 1 evals 0
  nov:nov4/q8b#0           MINUS          5.42M  frames 1 evals 0
```

## What changed the numbers

| where | before | after | why |
|---|---:|---:|---|
| a letter in the search (worst) | 18.9M (70M on long queries) | 2.2M (3.8-5.2M on long queries) | screen scores computed once per query, not once per item; the query split once; item names from a table; the cheap prefix test before the stem test |
| graph drawn (OK) | 6.88M | 2.57M | each function read once into a step list, then replayed per point (the line cache) |
| graph pan, a step | 6.72M | 2.36M | the same |
| G-Solve Root | 18.6M | 8.4M | the same (the solver's many evaluations) |
| Table made | 6.88M | 2.57M | the same |
| a key in Calculate (typing) | 1.52M | 1.36M | glyphs: the font bits walked only to the last set one, the cell found once |

The line cache replays the parser's own calls (v_add, v_mul, v_pow, the function bodies) in the same order on the
same values, so each value is bit for bit what the parser gives. Anything it does not handle (lists, matrices,
sigma, derivatives, integrals, add-in functions, Ans, i, factorial, degrees, errors) goes to the parser as before.

## Size

| | main (before) | opt1 (after) | change |
|---|---:|---:|---:|
| CGOS.g3a | 1,566,840 B | **1,565,020 B** | -1,820 B |
| ELF text (code and read-only data) | 1,532,244 B | 1,530,424 B | -1,820 B |
| ELF data | 5,920 B | 5,920 B | 0 |
| ELF bss (RAM, not in the file) | 280,912 B | 289,856 B | +8,944 B |

Where the file changed:

- **+3,048 B** for the speed work (the line cache's readers and stack machine, the search caches). Pass 1 added
  4,424 B; 1,376 B of that was the search word cache's initial value, which went once the cache was made
  zero-initialised (it is in bss now, not the file).
- **-2,168 B**: five small pictures were copied into 2 to 5 files each (the F-key badge strip, the pen strokes, the
  fraction and mixed-fraction icons, the More icon). Each is now defined once, in `cgos/src/art.c`.
- **-2,700 B**: 51 of the 134 packed image arrays were copies of others (mostly the same 16-colour palette, plus
  two images that are the same picture under two names). `tools/mkpacked.py` now writes each array once.

The RAM growth is the line cache (5.1 KB: 4 lines of steps), the search word cache (1.4 KB) and the item-row
table. It is checked on the calculator in DEVICE-TODO.md.

Dead code: the build already links with `-ffunction-sections -fdata-sections --gc-sections`, so functions that
nothing calls are not in the file. The few unused statics the compiler warns about (statmath.h helpers,
equation.c `image`) were therefore never in the g3a, and removing them would not change its size.
