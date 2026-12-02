# REPORT arr1: the arrow over the first digit (Discord "Arrow thing is kinda annoying", ad3908)

## Cause
The video (~/dev/cg100/bugs/arrow-ad3908.mov) shows CG100+'s **overwrite cursor** "|▶" over the first "3",
on and off with the blink. It's not the ◀ scroll marker and not the thin cursor. CG100+ treated
SHIFT DEL (INS) as a lasting **overwrite mode** (a global `m2_overwrite`, never cleared: it outlived
EXE, AC, HOME and leaving the app, and any editor that draws through m2_draw would show it), and drew
its |▶ on top of the character after the cursor, which shows through as a dark blob.

OS 02.20 (emulator, frames in /tmp/arr1 → cgos/tests/arr_ref/), Math input. The manual says overwrite is
"linear input only":
- INS lasts **one key**. Its |▶ takes the place of the item after the cursor: "|▶3" for |33 (the first 3 is
  not drawn), "2|▶3" for 2|+3. On an empty line it's |▶ (box in the off phase). At the end of a line it's
  the thin bar.
- A character typed next is **inserted** (|33, INS, 7 → 7|33). A cursor move cancels it. sin( and x² are
  unaffected.
- √ next takes the run after the cursor, sign included: |33 → √(33); 1+|7/6 → 1+√(7/6) (the manual's
  example); 2|+3 → 2√(+3); at the end → an empty √. FRAC already takes what follows (unchanged).

Also found and fixed (the same "blue arrow over the first digit" in a different form):
- **End-of-line scroll**: CG100+ kept the cursor at x ≤ 342 by scrolling the exact overflow. A line that
  only just passed 342 (e.g. the Expansion "32+240x+720x²+1080x³") scrolled a few pixels, and the blue ◀
  was drawn over its first digit. OS 02.20 scrolls in **24 px steps while the cursor would be right of
  x 360** (25 digits: scrolled 96 px, cursor at 354; the scrape's long-scroll frames fit 360-365).
- **Under the right ▶**: a character that starts right of x 359 isn't drawn ("…890▶", not "…890 1▶");
  one that starts before is drawn with the ▶ on top ("9×▶", as the scrape shows).
- The ◀ condition itself (`hscroll > 0`) was already right: no ◀ at the start of a long line (checked
  against the real OS).

## Changes
- math2d.c/.h: `m2_overwrite` → `m2_ins` (one key). draw_cursor: |▶ only before an item or on an empty
  line. m2_draw: the item after the INS cursor is not drawn when it's one character; anything else is
  cleared under the arrow. `m2_insert_wrap()` (INS then √). `m2_last_start` (whole-character drawing:
  the last start x).
- calc.c: INS is armed for one key (SHIFT and ALPHA keep it); overwrite removed; INS then √ wraps;
  draw_typing scrolls in 24 px steps to x 360 and leaves out a character starting under the ▶.
- sim.c: the key `BLINK` fires the blink timer once (the cursor's off phase), for tests.
- Other editors (Equation, Graph&Table rows, forms, search bar) draw their cursor through the same
  m2_draw. They never arm INS, and it can no longer leak to them. No other editor has the ◀/▶ input
  scroll (grep).

## Tests
- New **tests/arrtest.py: 22/22**, pixel for pixel against real-OS crops (arr_ref/): cursor at the start
  of a short line on/off; INS at start on/off, on an empty line on/off, before an operator, at the end,
  then a digit, then RIGHT, then sin(, then x², then √ (3 cases + the manual's example), then FRAC; a long
  line at its end (scrolled, ◀), at its start (no ◀, ▶) on/off, INS at its start on/off; INS not
  outliving HOME. Added to baseline.txt.
- calctest 1864/2015 (baseline 1858: +6, the long-scroll frames now 26/26). All other suites at baseline.
  Expectations updated after looking at them (3 frames, all long lines under the new scroll):
  homes4 "ok pastes the expansion" (no more ◀ over the "3"), ux "hint-third-point-no-commas" and
  "error-wrong-shape" (scroll by a whole 24 px step).
- puttest: 19 of 19, but baseline.txt says 20 20. It's 19/19 on main 89dcd3a too, so the baseline line was
  already stale (not this change). Left as it is.
- `./build.sh cgos` clean (only the old unused-function warnings in statmath.h/popup.c). CGOS.g3a
  1,312,020 B.

## Not done / open
- INS before other templates (nth root, |x|, log_a, e^, ×10^) not measured: they behave as without INS.
- The left ◀ over a partly visible character: in the one scrolled real frame the character next to ◀
  is drawn overlapping it slightly (as CG100+ does). Not measured further.
