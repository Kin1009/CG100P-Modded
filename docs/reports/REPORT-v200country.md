# v200country: System > Country, as on the calculator (CG100+ 2.0.0)

Branch `v200country`, from main, main merged back in. System > Country now does what Casio's OS 02.20 does: International,
Portugal, United Kingdom and United States, with each country's HOME and Catalog. CG100+ and Casio's OS share the choice.

**Nothing here has run on a real calculator.** The checks were made in the PC simulator, and with the calculator build in an
emulator running the real OS. Nothing was flashed, copied to a calculator, pushed or published. There was no inbox note.
No other repo was changed, so there are no other branches.

![HOME in each country](../shots/v200country/home.png)
![before and after](../shots/v200country/before-after.png)

## 1. What the country changes

Two sources settle this, and they agree. **Frames:** the same 2,345 key sequences through every app and its menus were
pressed in the real OS in each of the four countries, and the pictures compared. **Code:** in the OS 02.20 image the country
is read in 16 places, and each was looked up.

| Where | What differs from United Kingdom |
|---|---|
| HOME | The order of the apps, so also the key that opens each; the badge in the status bar (PT, UK, US; none for International). Portugal's order is International's. |
| Catalog | The groups' order, some groups' items and their order (below). "All" is the same everywhere. |
| System > Country | The name on the page and the tick in its list. |
| Get Started's QR code | The number in it (from the code; CG100+ read it already). |
| Exam Mode | It reads the country. Left alone, as asked. |
| Calculate, Statistics, Distribution, Spreadsheet, Graph&Table, Dyna Graph, Conic Graphs, 3D Graph, Recursion, Equation, Num Ineq, Python, Base-N, Financial, Geometry, Database, Prob Sim, E-CON5, Memory, the rest of System | **None** (outside the Catalog). |
| Q1Q3 type, decimal and thousands separators, units, number and angle formats, other defaults, wording, formula names | **None**. No code for them reads the country. |

![the rest of HOME](../shots/v200country/home-second.png)

### The Catalog

![the Catalog](../shots/v200country/catalog.png)

| | International and Portugal | United States |
|---|---|---|
| Groups | Function Analysis, Probability, Numeric Calc, Vector, Matrix, Complex, Statistics, Distribution, Angle/Coord/Sexa, Hyperbolic, Engineer Symbol, Unit Conversions, Variable Data, All | the same order |
| Function Analysis | Solve Equation (Solve) added, 6th | the same |
| Numeric Calc | Absolute Value added, 3rd | as UK |
| Complex | Real Part and Imaginary Part before the two conversions | the same |
| Distribution | five more items first (P(t), Q(t), R(t), t(x), Normal Probability Density); t, chi-squared and F before Binomial | the same |
| Variable Data > Statistics > X | another order | the same |
| Unit Conversions | as UK | the units inside Length, Volume, Time, Temperature, Velocity and Mass in another order (°F first, ft/s before m/s, ounces and pounds first, the smallest lengths and times last) |
| Probability, Vector, Matrix, Statistics, Angle, Hyperbolic, Engineer Symbol, All; Recursion's and Spreadsheet's own groups | as UK | as UK |

## 2. Point by point

**1. The four choices.** *Was:* the list opened, but anything except United Kingdom said "CG100+ is set up for the UK only".
The list stood 26 pixels too low and the lit globe was the unlit picture. *Now:* each is picked and shown as the OS does it.
After a change HOME lights Calculate again and System opens at its first row, as measured on the OS. *Checked:* 27 screens of
the page and of switching in each country are identical to the OS.

**2. HOME and the Catalog.** *Was:* United Kingdom's, always. *Now:* the table above, with the Catalog's lists taken from the
OS's own menu tables. *Checked:* 94 HOME screens, 127 Catalog screens and 113 screens deep in its lists, in each country,
all identical to the OS. (Every comparison leaves out the scroll bars, which are CG100+'s own.)

**3. Exam Mode.** Not touched.

**4. Where it is kept.** The OS has one word in its RAM for the country, next to the language's. CG100+ now reads and writes
that word, only when the OS is a known version whose language words are as expected. So a change shows in Casio's System too,
and the other way round. If the word can't be trusted, CG100+ keeps its own choice.
* *Updating:* stays on United Kingdom, whatever the OS is on, until another is picked.
* *New install:* starts in the OS's country. The tour asks nothing. **Casio's default is International**, so a new user who
  never set a country now gets International's HOME, not the UK's.
* *Checked:* in the emulator, a new install with the OS on each of the four; in the simulator, a 1.x settings file.

**5. A choice made in CG100+ was lost with the RAM.** Found while testing a restart, and it was there for the language too.
The OS writes its settings to flash only while its own power-off message shows. CG100+'s power-off skips that message, so a
language or country picked in CG100+ was gone after a battery change. *Now:* the first off after a change is Casio's own,
message included, once; then CG100+'s again. *Checked:* in the emulator, with the off inside CG100+ and after leaving it,
then a cold start of the OS from its flash: United States and Spanish were both kept. Before the fix they were lost.

**6. CG100+'s own things.** Question on HOME, Recent, HOME search, coming back to the app you left, the Catalog's Algebra and
Calculus, themes, Full Screen and the languages work in every country.
Search finds the same in each. There is no way to rearrange, pin or hide HOME's apps on main yet, so there was no arrangement
to keep; a job that adds one should sort by app, not by place (`place_app` in home.c).

![CG100+'s own](../shots/v200country/own.png)

**7. United Kingdom.** The same as before except the two fixes in point 1, where it differed from the OS.

## 3. For Sayer

* **Casio's other data is still not saved at CG100+'s offs.** Point 5 covers Language and Country only. Everything else in
  Casio's main memory (its variables, lists and setup) goes back, after a battery change, to the last off that showed Casio's
  message. Main does this today. A cure is one Casio-style off now and then, or calling the OS's save directly; the second
  writes flash from an add-in and should be tried on a spare first. Your call.
* **After leaving CG100+, Casio's HOME shows the new badge over the old app order** until any Casio app has been opened and
  closed. The OS works the order out when HOME starts, and the loader comes back into a HOME already running. Left: the cure is
  in the loader.
* Settings have 80 places in CG100P.CFG and 77 are used now (two are new here).

## 4. Tests

* New: `v200countrytest.py`, 1,522 checks: 1,456 against private pictures of the real OS (not in the repo; skipped without
  them), the setting, CG100+'s own things, and a new install and restarts in the emulator.
* Changed because the behaviour did: `apps1test` (Portugal is picked instead of refused), `boot2test` and `v1pwrtest` (the off
  after a change), `opt1test` (one picture: the lit globe), `v110edexceltest` (the two new settings), `onbtest` (a new install follows the OS). The emulator suites now
  set Casio's Country to United Kingdom first, because their keys are the UK's.
* After merging main, all 162 suites of `tests/run.sh` are at baseline: 161 in one full run, and `v110edexceltest` in a second
  run after its list of settings got the two new ones. The calculator build has no errors.
* Speed (costtest, against main's simulator): 578 of 579 keys within 1%; one, an OK in the root finder's trig screen, costs 1.4% more; not looked into.
* Size: `CGOS.g3a` 2.35 MB of the 3 MiB allowed.
* Seen, not changed (the same in every country): in Calculate, Page Down on a typed line selects it on the OS and does nothing
  in CG100+.

## 5. For Criftal

Nothing found.

## 6. Left for a real calculator

* Pick United States, off and on: Casio's off message once, then CG100+'s own off again.
* The same, then a battery change: still United States and the same language, in CG100+ and in Casio's System.
* A new install on a calculator set to each country.
* A calculator with OS 02.00: the word is at the same place in its code, but its values and screens were not checked.
