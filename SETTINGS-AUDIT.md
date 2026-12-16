# SETTINGS-AUDIT (set2, 9 Dec 2026)

Every setting CG100+ has, where it lived on main (f624787), the keys from HOME, the word a student would
type for it, and where it is after set2. **Hard** = a student looking for it by its name would not find it
on main (below the fold of a list they would not open, under an unrelated page, or only in one app).
On main no setting could be found from search. After set2 every one below can (SHIFT CATALOG on any
screen with CG100+ on, or CATALOG on HOME): typed by its name, the setting is listed after every tool and
command (so no tool moved for it), and EXE opens its page or list with the row lit.

Keys: HOME badge keys (1 Calculate, 2 Equation, 3 Distribution, 4 Statistics, 5 Graph&Table, 6 Num Ineq,
7 Recursion, TAN System). "row n" counts from 1.

## CG100+'s own settings (all moved to System > CG100+)

| Setting | Main: where | Main: keys from HOME | Student's word | Hard on main? | After set2 (keys from HOME) |
|---|---|---|---|---|---|
| Theme | System > Display Settings > Theme (row 3) | TAN, 4 DOWN, OK, 2 DOWN, OK | theme, colour, dark mode | medium: "Display" is a fair guess | System > CG100+ > Theme: TAN, UP, OK, DOWN, OK |
| Full Screen | System > Display Settings (row 2) | TAN, 4 DOWN, OK, DOWN, OK | full screen, bigger | medium | ... > Full Screen: TAN, UP, OK, 2 DOWN, OK |
| Boot Screen (boot and power-off pictures) | System > Power Properties (row 4 of 4; 3 shown: below the fold) | TAN, 5 DOWN, OK, UP, OK | boot, animation, logo | **hard** (hidden under the fold) | ... > Boot Screen: TAN, UP, OK, 3 DOWN |
| Start in CG100+ | System > Power Properties (row 3) | TAN, 5 DOWN, OK, 2 DOWN, OK | start, startup, launch | **hard** (Casio's power page) | ... > Start in CG100+: TAN, UP, OK, 5 DOWN |
| Power Mode (Battery Saver / Normal / Fast) | System > Battery Settings (row 2, under the battery type) | TAN, 6 DOWN, OK, DOWN, OK | speed, fast, battery saver | **hard** (a speed setting under batteries) | ... > Power Mode: TAN, UP, OK, 4 DOWN, OK |
| Lowercase Letters | Calculate's SETTINGS, row 10 of 13 | 1, SETTINGS, 4 UP | lowercase, small letters | **hard** (only in Calculate, below Casio's rows) | ... > Lowercase Letters: TAN, UP, OK, 4 UP |
| Unlimited Integers | Calculate's SETTINGS, row 11 | 1, SETTINGS, 3 UP | big numbers, digits | **hard** | ... > Unlimited Integers: TAN, UP, OK, 3 UP |
| Error Reasons | Calculate's SETTINGS, row 12 | 1, SETTINGS, 2 UP | error, why | **hard** | ... > Error Reasons: TAN, UP, OK, 2 UP |
| Exact ln and e | Calculate's SETTINGS, row 13 | 1, SETTINGS, UP | exact ln, log | **hard** | ... > Exact ln and e: TAN, UP, OK, UP |
| **Level: Student / Advanced** (new) | - | - | level, advanced, student, university | - | ... > Level: TAN, UP, OK, OK (first row) |
| Degree/Radian swap (SHIFT SETTINGS in Calculate and Graph&Table) | a key, not a row | SHIFT SETTINGS | radians, degrees | **hard** (shown nowhere) | unchanged; the Angle setting itself is now found by "radians", "degrees" |

Not settings a student can change (listed because the brief named them):
- The "+" extras toggle is not a user setting. `os_extras` (os.h) is always on on the calculator; only the
  screen suites (SIM_VANILLA) and the TR rig (`extras=0`) turn it off. There is no switch for it anywhere.
- "Power-off Animation" (boot3): the boot3 branch has no commits of its own past main; the power-off picture is
  BOOT2's, switched with **Boot Screen**.
- Exam Mode is on the private exam1 branch only (memory: never main), not audited here.

## Casio's settings (unchanged places; now also found by search)

### System (TAN)

| Setting | Where | Keys from HOME | Student's word | Hard? |
|---|---|---|---|---|
| Backlight Level | Display Settings > Backlight Level | TAN, 4 DOWN, OK, OK | brightness, backlight | no |
| Auto Power Off | Power Properties (row 1) | TAN, 5 DOWN, OK | sleep, turn off | no |
| Backlight (time to dim) | Power Properties (row 2) | TAN, 5 DOWN, OK, DOWN | dim, backlight | medium (two "Backlight"s) |
| Battery type | Battery Settings | TAN, 6 DOWN, OK | battery | no |
| Separator / Decimal Separator / Import Sub Name | CSV Format | TAN, 7 DOWN, OK | csv | no (rarely wanted) |
| Capture Format | Capture Format | TAN, 8 DOWN, OK | screenshot | medium (screenshot is the word) |
| Language, Country | their rows | TAN, 2 or 3 DOWN, OK | language | no (English, UK only) |
| User Name | User Name | TAN, 9 DOWN, OK (set2: TAN, 2 UP) | name | no |
| Reset (Settings, Main Memory) | Reset | TAN, OK | reset, factory | no |

### Each built app's SETTINGS key (values shared by every app, as on the OS)

| List (SETTINGS key) | Rows (Casio's order) | Keys | Hard? |
|---|---|---|---|
| Calculate (1) | Angle, Complex Mode, Display (Fix/Sci/Norm, Engineer Symbol inside), Fraction Result, Simplify, √π Result, ×10 Key, Show Option Numbers, FORMAT Key | 1, SETTINGS | **Display** is hard for "decimal places" / "significant figures": its name says neither (search now lists it for both) |
| Equation (2) | Angle, Complex Mode, Display, Fraction Result, √π Result, ×10 Key, Show Option Numbers, FORMAT Key | 2, SETTINGS | no |
| Distribution (3) | Angle, Grid, Axes, Label, Display, Fraction Result, Background, ×10 Key, Show Option Numbers, FORMAT Key | 3, SETTINGS | no |
| Statistics (4) | Angle, View Window, Q1Q3 Type, Sub Name, List File, Coord, Grid, Axes, Label, Show Equation, Plot/Line Color, Sketch Line, + the tail | 4, SETTINGS | Q1Q3 Type: medium ("quartiles") |
| Graph&Table (5) | Angle, Table with Graph, Show V-Win Settings, Ineq Region Type, Derivative, Coord, Grid, Axes, Label, Show Equation, Graph Simultaneously, Plot/Line Color, Sketch Line, Draw Type, + the tail | 5, SETTINGS | 21 rows, 5 shown: Derivative (gradient on trace) is **hard** for "gradient" |
| Num Ineq (6) | Angle, Display, Fraction Result, √π Result, ×10 Key, Show Option Numbers, FORMAT Key | 6, SETTINGS | no |
| Recursion (7) | Σ Display, Angle, Table with Graph, Show V-Win Settings, Coord, Grid, Axes, Show Equation, Graph Simultaneously, Plot/Line Color, Sketch Line, Draw Type, + the tail | 7, SETTINGS | no |

("the tail": Complex Mode, Display, Fraction Result, Background, ×10 Key, Show Option Numbers, FORMAT Key.)

Conic Graphs, 3D Graph, Dyna Graph, Spreadsheet, Financial, Geometry and Prob Sim have their Casio lists in
settings.c, but those apps are not built in CG100+ (HOME opens a placeholder), so their own settings (Grid Space,
Length Unit, Payment Point ...) change nothing: search leaves them out rather than list a setting that does nothing.

## Search: the row each setting is on for its own name (set2test measures this)

Filled in from set2test's run (row 1 = first): see REPORT-set2.md, "Search positions".
