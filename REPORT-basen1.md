# REPORT: basen1 (9 Dec 2026)

Brief (Sayer, 8 Dec 20:45): "can Base-N get fully built and have all the extras added for the A Level im doing":
AQA A-level Computer Science 7517 (the one exception to "AQA Maths only"). Branch `basen1` (from main 646ed76),
worktree ~/dev/cg100-addins-basen1. Worked alone. Nothing was flashed, copied to a calculator, pushed or released.

Result: `cd cgos && tests/run.sh`: **ALL AT BASELINE**, every suite in baseline.txt, with the new
**basen1test 205 of 205** added to it. Calculator build `./build.sh cgos`: exit 0, 0 errors, no warnings from the
new files; **CGOS.g3a 1,548,408 bytes** (under 2 MiB).

Inbox: ~/dev/cg100/inbox-basen1.md did not exist at the start, before the extras, before the full run, or before
finishing. No notes were acted on.

"Measured" below means Casio's own OS 02.20 on the emulator (CDP 9335, a US unit, where Base-N is HOME key 9; on
the UK CG100+ HOME it is the x² badge), compared with the simulator in RGB565, pixel for pixel.

## 1. Vanilla Base-N (was: a stub, HOME > Base-N did nothing)

What was wrong: `apps.c` had `STUB(basen_run, 13)`; the app did not exist.

What changed: `cgos/src/basen.c` (new), the whole app as OS 02.20 has it. Everything measured is written in the
comment at its top. In short:
- The screen: status bar; the input line in the maths font at y 37 from x 0 (no empty box on an empty line);
  "[Decimal]" (menu font) at (14,73) with the FORMAT icon after it (a 17x18 square filled 0xFFDF with a black
  ring); a dotted rule on row 94; Hex/Dec/Oct/Bin labels in blue and the values in the small maths font (bold A-F,
  the maths minus), Hex 8 digits, Dec signed, Oct 11 digits, Bin 32 bits in two rows of four groups.
- Keys: FORMAT and SHIFT FORMAT cycle Decimal > Hexadecimal > Binary > Octal (with an answer shown it also clears the
  line); ALPHA FORMAT is Ans (0 on opening); A-F are XTT FRAC SQRT POW x² EXP in any base; TOOLS, SETTINGS,
  VARIABLE, BACK, UP, DOWN do nothing; after a result a typed key starts a new line, RIGHT edits the old one, LEFT/
  DEL/UP/DOWN do nothing; AC clears.
- Maths: 32-bit two's complement; brackets/Neg(/Not( > sign > x ÷ and implied x > + - > and > or/xor/xnor (equal,
  left to right); ÷ truncates toward 0; a missing ) at the end is fine.
- Errors: Syntax ERROR (also a digit not in the base), Math ERROR (÷0), Out of Domain (a literal past 2147483647 in
  decimal, past FFFFFFFF in the others, at the digit that went past), Out of Range (a result outside 32 bits
  signed). After the popup the cursor is where the OS puts it (the start of the token after the fault).
- Long lines scroll a character at a time as the OS's do (the cursor kept between the first slot and x 360).
- CATALOG opens Base-N's own Catalog (Logic Operation, Base Prefix, Hex Value), already in catalog.c (`catalog_run
  (&cur, 13)`).

Small changes outside: `math2d.c` `m2_small_char` (one small-maths glyph) and `m2_no_box` (no empty box on Base-N's
empty top line); `catalog.c` `catalog_solid_edge`: over Base-N's white screen the OS draws the Catalog panel's
bottom-right edge solid black, not dithered (measured run by run; other apps unchanged, catalogtest at baseline).

How checked: 101 emulator shots (`cgos/tests/basen1_ref`, keys in keys.json): opening, every key above, each base,
every error with its cursor, long-line scrolling, the Catalog, results of each operator and precedence case. All
101 match the simulator exactly except the blinking text cursor on the input line, which the test masks (Casio's
blinks; the shots catch it on or off).

## 2. AQA 7517 extras: Base-N > TOOLS > "Computer Science" (CG100+ only)

What was wrong: none of AQA 7517 section 4.5 was on the calculator.

What changed: `cgos/src/x_basen.c` (new). TOOLS in Base-N (unused by the OS there) opens a "Computer Science" list
with eight tools. Each is a setup form in the Equation forms' look (blue title, labelled rows in the question's
words, the lit row black with the pencil, choices from a popup list, Execute), then a result screen: the answer
first (menu font), then a blue "Working" and the lines an exam answer writes, in the small maths font so that rows
of bits line up column for column. UP/DOWN scroll, BACK returns to the setup with the values kept, HOME goes home.
Typed input that cannot be worked gets a plain popup saying what to type (never a guess). With the extras off
(SIM_VANILLA, the plain OS) TOOLS does nothing, as on Casio's.

1. **Binary, Denary, Hex**: a number typed in denary, binary or hex, in 1-32 bits, as two's complement, unsigned or
   sign and magnitude. Answer: the bits (groups of 4) and hex, or the denary value. Working: for a negative two's
   complement, the positive in binary, Flip, Add 1, rows lined up; the place-value table (-128 64 ... 1, or "sign")
   over the bits and the sum of the set ones; hex 4 bits a digit; the range for that many bits. Too big: "does not
   fit" with the range.
2. **Binary +, -, x**: A and B in binary, unsigned or two's complement, Bits optional (empty: as typed). Answer with
   its denary value. Working: the carry row over the columns, the sum, the carry out kept or discarded; subtraction
   as adding -B (B, Flip, Add 1); overflow said and why (two's complement: same signs gave the other sign; unsigned:
   the carry out); multiply as shift-and-add rows (<<1, <<2...). Check line in denary.
3. **Floating Point** (two's complement mantissa and exponent, sizes chosen): binary to denary (mantissa place
   values, exponent, the point moved, the value; normalised or not); denary to binary as AQA works it (the
   positive normalised to 0.1..., then flip and add 1 for a negative one, and 1.1000 moved once more); the stored
   value, absolute and relative error when it is not exact; underflow and overflow; largest, smallest positive
   normalised and most negative for those sizes, and "more mantissa bits: precision, more exponent bits: range";
   Normalise (bits moved left, exponent down as many, value unchanged; 0 and underflow said).
4. **Fixed Point**: binary with its point to denary (place values, left bit negative for two's complement), and
   denary to binary with Bits and After Point (flip/add 1 for negatives, nearest value, absolute and relative error,
   precision, range).
5. **Shifts and Masks**: logical, arithmetic and circular shifts left/right by n places, AND/OR/XOR masks. Rows
   lined up, the bits lost, what comes in, x2^n / ÷2^n (rounding down) and overflow.
6. **File Size, Units**: sound (sample rate x resolution x seconds), image (width x height x colour depth, and 2^depth
   colours), and unit conversion; every answer in bits, bytes, kB, KiB ... TB, TiB with the divisor shown.
7. **Parity, BCD, Check Digit**: even/odd parity bit, majority vote (each group of 3, disagreeing groups marked),
   denary to BCD and back (groups over 9 rejected), ISBN-13 and ISBN-10 check digits with the weighted sum.
8. **Character Codes (ASCII)**: a character to its code (denary, hex, 7-bit and byte binary, U+ number, the
   upper/lower case +32, a digit's code is not its value) and a code (denary, binary or hex) to its character,
   control codes named.

How checked: `tests/basen1test.py` (in run.sh and baseline.txt, 205 cases):
- 101 vanilla screens against the real OS (section 1);
- 84 tool cases through the SIM_BNTOOL harness, each answer worked by hand from the AQA specification: e.g. -37 =
  1101 1011 (DB); 10110110 = -74 / 182 / -54; -128 = 1000 0000 and 128, -129 "does not fit" in 8 bits; 0110+0011
  two's complement = 1001 overflow; 11111111+00000001 = 00000000 with the carry discarded; 10000000-00000001
  overflow; 1011x0110 = 1000010 (66); float 01101000/0011 = 6.5, 10110000/0010 = -2.5, 6.75 -> 0.1101100/0011,
  -6.75 -> 1.0010100/0011, -0.5 -> 1.0000000/1111, 0.1 -> 0.1100110/1101 with error 0.0003906, 7.96875 rounding to
  8, 0.001 underflow, 200 overflow, normalise 00011010/0101 -> 0.1101000/0011 and 11110100/0011 -> 1.0100000/0000;
  fixed 0101.1010 = 5.625, 1101.1000 = -2.5 / 13.5, -2.75 -> 1101.0100, 3.3 -> 0011.0101 (3.3125); shifts and masks
  on 10110110; 44100 Hz 16 bit 10 s = 7056000 bits = 882 kB; 1920x1080x24 = 6220.8 kB; ISBN 978030640615 -> 7,
  030640615 -> 2, 123456789 -> X; 'A' = 65, 97 = 'a', 20 hex = space;
- 12 inputs that cannot be worked (empty, 40 bits, 012 as binary, BCD 1010, a 4-bit majority vote...): one plain
  error, no answer;
- 7 novice routes from HOME with the extras on (SIM_APP=os, x² for Base-N, then TOOLS and the form's keys, the
  result screen read back from SIM_TEXTLOG): convert -37, float 6.75, a two's complement add, hex A6 in, a sound
  file, 'A' to its code, BACK to change a value and run again;
- 1 check that with the extras off TOOLS leaves Base-N's screen unchanged.

Not done (listed in ~/dev/cg100/TODO.md under "basen1 remaining"): Boolean truth tables and simplification with
identity / De Morgan steps (how NOT and XOR are typed needs a decision), Karnaugh maps (the stretch item),
checksums, Search entries for the tools (searchtest/homesearchtest pin the order; a tool entry needs Search to
open Base-N then the tool). The brief's "most exam-common first" order was followed: two's complement, binary
arithmetic, floating point, shifts/masks and units/file sizes are in, plus fixed point, parity/majority vote/BCD/
check digits and character codes.

## 3. Calculator-only checks

Four lines in ~/dev/cg100/DEVICE-TODO.md ("basen1: ..."): Base-N side by side with the OS's own; whether the OS keeps
the chosen base across power off; a Floating Point result screen on the panel; the carry row's columns on the
panel.

## 4. Notes

- The emulator: Base-N's base was left in Decimal, as found. One SHIFT x10 press while probing made a screen
  capture (Capt01) in the emulator's storage. No setting was changed. The headless browser was stopped at the end.
- The simulator's printf has no "*" width/precision, like the calculator's: the tools build their aligned rows
  with memcpy and padding loops, and every appending snprintf goes through a bounded APP() macro (a 32-bit sum once
  overran a 200-byte buffer in testing).
- Numbers past 64 bits (an 8-bit exponent's 2^127) are shown to 10 significant figures as "1.134274489x10^38";
  everything smaller is exact (dyadic fractions printed digit by digit).
- Rules (a trial): the Equation-form pattern ("Casio-style setup forms with fields in question language") fitted
  every tool well. "One obvious way" held: each tool is one TOOLS item, the base keys A-F type hex in the forms as
  they do in Base-N. No rule made things worse here.
