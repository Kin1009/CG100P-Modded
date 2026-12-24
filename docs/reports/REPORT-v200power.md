# v200power: CG100+ does less while nobody presses a key (CG100+ 2.0.0)

## In short

- **The backlight now dims in places where it stayed full:** during a long sum or solve, and in a Python script that waits for a key.
  It comes back at a key or with the answer. Such a script also lets Auto Power Off work, and goes on where it was at ON.
- **On a dimmed screen nothing moves any more:** the cursor stays shown, Dyna Graph and Geometry's blinking point stand still. A key starts them again.
- **A Python script that waits with getkey()** kept the processor busy all the time. It is awake 2 % of the time now.
- **Screens that just wait were already quiet**, about ten times quieter than Casio's own. There was little left to gain there, and little was gained. HOME even costs a little more, because of Link's cable box.
- **When it is switched off, nothing of CG100+ runs.** It costs what Casio's own off costs, before and after.
- **Nothing here has run on a real calculator**, and no current was measured. This report doesn't say how much longer batteries last.
- **One choice for Sayer:** Battery Saver could also dim sooner (section 4, with pictures). It is not switched on.

## 1. Measured

In the emulator, with the calculator build and Casio's OS 02.20: per second, before -> after. "Left alone" is after the backlight has dimmed.
"Before" is main when this job began; "after" has what landed since (AC stops long work, Link, 3D Graph in stages, a cursor that glides and fades, Geometry's new look).
The emulator runs 45 million instructions a second, has no caches or bus waits and can't measure current: the numbers compare builds, they are not a battery life.

| Screen | wake-ups | microseconds awake | pixels sent |
|---|---|---|---|
| HOME before the first key | 62.1 -> 63.0 | 4,128 -> 4,166 | 0 |
| HOME | 1.0 -> 1.1 | 428 -> 480 | 0 |
| Statistics, a menu, a graph, Spreadsheet, Database, 3D Graph, Search | 1.0 -> 1.0 | 428 -> 369 | 0 |
| Calculate with the cursor | 2.1 -> 2.1 | 1,058 -> 1,066 | 132 -> 132 |
| Calculate, left alone | 2.1 -> **1.0** | 932 -> **123** | 132 -> **0** |
| Calculate, a cursor with Fade (new, the default) | 8.1 | 2,426 | 528 |
| Calculate, a cursor with Pulse (new) | 12.1 | 3,342 | 792 |
| either, left alone | 1.0 | 123 | 0 |
| Geometry with a point lit | 1.1 -> 1.1 | 8,788 -> **851** | 88,704 -> **225** |
| Geometry, left alone | 1.1 -> 1.0 | 8,595 -> **123** | 87,965 -> **0** |
| Dyna Graph turning | 5.7 -> 5.7 | 35,390 -> 33,731 | 496,742 -> **86,010** |
| Dyna Graph, left alone | 5.2 -> 1.0 | 31,669 -> **124** | 442,042 -> **0** |
| Python editor | 2.1 -> 1.3 | 880 -> 510 | 64 -> 20 |
| Python, input() | 2.1 -> 2.1 | 754 -> 758 | 64 -> 64 |
| Python, input(), left alone | 2.1 -> 1.0 | 877 -> **124** | 64 -> **0** |
| Python, a getkey() loop | never asleep -> 160 | 1,000,000 -> **16,658** | 3,082 -> 3,404 |
| the same, left alone | never asleep -> 159 | 1,000,000 -> **15,438** | 3,070 -> **0** |
| Python, sleep() | 161 -> 82 | 7,663 -> 4,836 | 3,404 -> 3,404 |
| the same, left alone | 161 -> 82 | 7,673 -> 3,585 | 3,416 -> **0** |
| a menu sliding in (0.4 s) | | 285,998 -> 195,745 | the same |
| a selection bar gliding (0.3 s) | | 519,593 -> **133,363** | the same |
| Calculate, six minutes with a cable in and no computer answering | 2.5 -> 2.6 | 468 -> **279** | |
| switched off | 2.0 -> 2.0 | 254 -> 254 | 0 |
| switched off, a cable in | 2.0 -> 2.0 | 250 -> 250 | 0 |
| Casio's HOME | 65.5 | 5,271 | 0 |
| Casio's Calculate | 65.5 | 8,326 | 940 |
| Casio's off | 2.0 | 254 | 0 |

- **Battery readings:** one every 10 s before. Now one a minute after a minute without a key; still every 10 s while keys are pressed.
- **Cable:** looked at about once a second, before and after. It is part of the one wake-up a second and tiny, so it stays.
- **Storage:** nothing is written while a screen waits. What was typed is saved once, about 5 s after a burst of typing; that was so before.
- **HOME costs a little more than before, not less.** Link, which landed meanwhile, looks once a second whether a cable goes in, to open Casio's box. That costs
  more there than this job saved. One of its three looks a second was needless and is gone. It is still a tenth of Casio's HOME.
- **Fade and Pulse cost more than Casio's blink** while the screen is lit (v200caret, which landed meanwhile), still a third of Casio's own Calculate. Dimmed, they stop
  with the cursor whole, and cost nothing more.
- **A cable in:** the emulator only pretends the cable is there, and no computer answers. CG100+ offers its link for 30 s, then ever more rarely (up to every 5 minutes),
  as before. **A cable with a computer that talks to it is not measured.**
- **Before the first key** CG100+ wakes 62 times a second until the key interrupt has proved itself; the first key ends that. Left alone: it is still
  under Casio's own, and it is what keeps a calculator from missing its first key.

## 2. What was wrong, what changed, how it is checked

All of it is in `cgos/tests/v200powertest.py` (139 checks): the table above, where 10 % more than the new number fails, and what each screen does.

| What was wrong | What changed |
|---|---|
| Animations waited for their next picture awake | They sleep until it is due (`cg_nap` in `lib/sys.c`, used by `theme.c`). The last millisecond is waited out awake, or a held key's steps came up to 5 ms late. The same pictures at the same times as before |
| A long sum or script kept the backlight full: only a key wait looked at the time | The timer tick looks too, while CG100+ works (`keywait.c`). A picture on its way to the screen goes first |
| Screens that redraw by themselves counted as use: a step of over a second started the dimming time again | Only a key counts |
| The cursor, Dyna Graph and Geometry's point went on when dimmed | They stand still until a key |
| Geometry sent the whole screen for each blink of a point, Dyna Graph for its busy icon | Only the point's box, only the icon |
| Python's getkey() in a loop never slept, never dimmed, never switched off | After 100 quick looks in a row each further look sleeps 10 ms. Games that draw between looks run as before. Dimming and Auto Power Off work, and ON isn't taken for the script's key |
| Python's sleep() woke every 10 ms | Every 50 ms; AC still ends it |
| USB Flash and Add files from PC redrew their screen five times a second while they waited for the cable | Only when the cable's state changes |
| The ring that shows work goes on turning on a dimmed screen (it landed with v200stop) | It stands still, and turns again after a key |
| A 3D graph left turning jumped ahead after a pause | Its clock starts again |

**Dimming and Auto Power Off, tried one by one** (30 s and 1 min.): Equation, Distribution, Statistics, Graph&Table, Num Ineq, Recursion, Conic Graphs,
3D Graph, Dyna Graph, Geometry, Memory, Prob Sim, System, a drawn graph, Math ERROR, Syntax ERROR, the Tools list, "Exit CG100+?", "Delete All?" and Search.
Each dims, goes off, and is lit at ON. A sum of 99,999 terms dims while it works.

![a long sum](../shots/v200power/long-sum.png)

- A cable is still noticed on a dimmed screen: on HOME, in Link and in Add files from PC (`os_key_wait_watch`).
- A long *calculation* dims but doesn't switch the calculator off: its answer would be lost.
- With the + off, everything moves and blinks as on Casio's OS. That has its own checks.
- The user's times and level, and the defaults, are as they were.
- Two older tests looked for the exact source lines this job changed (`batlogtest`, `v200timetest`). They look for the new lines now, with as many checks.

**Three ways to dim during long work were weighed:** asking in every loop that can be long (dozens of places, and the next one forgets it); a second
timer (one more thing that wakes the processor); or the tick that already reads the keys while CG100+ works. The third was taken: nothing new runs, and no app has to know.

## 3. Long work: which clock is cheapest

- **Normal keeps the OS's clock** (118 MHz); nothing changed there.
- **Fast (236 MHz) and Normal should cost about the same per job, as far as the processor goes.** The voltage doesn't change with the clock, so a job of the same
  length in instructions uses about the same energy at any speed. What is left is everything that is on *while* it works: the backlight, the memory, the panel.
  That favours finishing sooner and sleeping, so Fast should be no dearer, and Battery Saver's 59 MHz no cheaper.
- **This is reasoning from clk1's clock settings, not a measurement.** clk1 has no current figures, and work that waits for the bus gains less from Fast,
  because the bus runs at the same speed. Only a meter or section 5's test can tell.
- So nothing was changed. No bus or flash wait states, refresh rate or colour depth were touched, and no OS-wide hook was added.

## 4. For Sayer to decide: Battery Saver

By the same reasoning, Battery Saver's slow clock alone probably saves little. The backlight is what a setting can still change.

**Proposal: choosing Battery Saver sets Backlight to 10 Sec.; choosing Normal or Fast puts your own time back.** It shows in its row, and can be changed there. It uses
only rows that exist. Not proposed: a lower Backlight Level by itself. **Not built and not switched on.** (The pictures have Auto Power Off at 1 Min. for the test.)

![the proposal](../shots/v200power/saver-proposal.png)

## 5. On the real calculator, without a meter

The steps are in the calculator to-do list. In short: CG100+'s Battery Log (or CUCheck, page 5) shows the battery reading. Fresh alkaline batteries read
above 475, and three bars become two at 475, two become one at 429.

1. Find the noise first: five readings a minute apart, untouched. The gap from lowest to highest is the noise.
2. The same batteries, in the order old build, new build, old build: each time the same job for the same hours. Rest 10 minutes before every reading, because
   batteries recover after work.
3. A difference means something only if the new build's drop is smaller than **both** old ones by more than twice the noise. Otherwise the answer is "no difference seen".

Best job for it: a script with `while not getkey(): pass` with Auto Power Off long, where the builds differ most. HOME left alone will most likely show no difference.

## 6. Also

- **`lib/` changed:** `cg_nap()` is new in `lib/sys.c` and `lib/cg.h`. cg100-sdk needs the same change; nothing was done there. No other repository was touched.
- **Size:** CGOS.g3a is 1,793,864 bytes with everything in main; about 7,800 of them are this job's. The limit is 2,097,152.
- **Builds:** all four (normal, giac, codemap test, hwbig) without errors, and no warning in a file this job changed.
- **Inbox:** one note, about the shared main, followed: merged without the lock, the OS image named by `CG100_OS`.
- **v200dim is not in main yet.** Whoever lands after this should run v200powertest: a new animation that goes on while dimmed fails it.
- **For Criftal:** nothing found.
- Nothing was flashed, copied to a calculator, pushed or published.
