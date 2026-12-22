<div align="center">

# CG100+

**The fx-CG100 OS, rebuilt as an add-in, with A-level maths added inside the apps.**

<img src="docs/img/home.png" width="600" alt="HOME screen">

[Install with Casio Unlocked](https://casio-unlocked.pages.dev) · [Notice](NOTICE.md) · [Developing](docs/DEVELOPING.md) · [Plan](docs/PLAN.md) · [Contributing](AGENTS.md)

</div>

CG100+ redraws CASIO's OS 02.20 pixel for pixel, so the apps, menus and keys work the way they already do.
On top of that it adds exact answers, step-by-step Working, and A-level setups in the apps you already use.
Turn the + off in SETTINGS and it behaves like the stock calculator.

For revision and homework.

**`main` is 2.0.0 in progress.** For the released version, use [Casio Unlocked](https://casio-unlocked.pages.dev).
The full development history is here from the first commit, with private emails and local paths cleaned out and one
report on CASIO's Exam Mode internals left out.

## Screens

<table>
<tr>
<td width="50%"><img src="docs/img/integrate.png" alt="Integration"><br>Integrals with an exact answer.</td>
<td width="50%"><img src="docs/img/binomial.png" alt="Binomial expansion"><br>Binomial expansion with its range of validity.</td>
</tr>
<tr>
<td><img src="docs/img/trig-working.png" alt="Trig solve working"><br>Trig equations, every root in the interval, with Working.</td>
<td><img src="docs/img/graph.png" alt="Graph maximum"><br>Graph solve gives exact coordinates.</td>
</tr>
<tr>
<td><img src="docs/img/ztest.png" alt="Z test"><br>Hypothesis tests end with a written conclusion.</td>
<td><img src="docs/img/normal.png" alt="Normal mean and sd"><br>Find μ and σ from two Normal values.</td>
</tr>
<tr>
<td><img src="docs/img/search.png" alt="Search"><br>Search every command from one key.</td>
<td></td>
</tr>
</table>

## What's added

- Exact answers: fractions, surds, π
- Show Working on results
- Equation: trig solve beside Solver, Polynomial and Simultaneous
- Graph&Table: exact roots, max/min, intersections
- Statistics and Distribution: tests with conclusions, inverse Normal setups
- Recursion: A-level sequences and series
- Calculus: differentiate, integrate, binomial and Maclaurin series
- CAS commands: simplify, expand, factorise
- Degree by default, Radian on a toggle

## Install

Needs an fx-CG100 / Graph Math+ jailbroken with Casio Unlocked (its own add-in loader, not MPM).

1. Get the [Casio Unlocked](https://casio-unlocked.pages.dev) app. It jailbreaks the calculator and installs CG100+.
2. Plug the calculator in. The app keeps CG100+ up to date.
3. On the calculator: HOME, TOOLS, CG100+, EXE.

## Build from source

Toolchain, simulator and screen tests: [docs/DEVELOPING.md](docs/DEVELOPING.md).

    cgos/tests/run.sh        # build the simulator, compare every screen suite
    ./build.sh cgos          # cgos/CGOS.g3a

CG100+ with giac (the build a calculator with 15 MB storage gets) needs three more pieces:

1. A toolchain from [cgdoom-cg100](https://github.com/cheparukhin/cgdoom-cg100)'s `tools/build-toolchain.sh`.
2. [gint-cu](https://github.com/PointOfPressure/gint-cu/tree/v1giac), branch `v1giac`, installed into that toolchain
   from a gint-cu checkout: `./cu-build.sh <toolchain prefix>`.
3. giac's core from [khicas-cg100](https://github.com/PointOfPressure/khicas-cg100/tree/v1giac), branch `v1giac`:
   with the toolchain at `./toolchain` (a symlink is fine), `make VARIANT=light core`.

Then:

    CG_GIAC=<khicas-cg100>/build/light/giaccore CG_TOOLCHAIN=<toolchain prefix> tools/build-giac.sh   # cgos/CGOS-giac.g3a

To run a CGOS.g3a you built, copy it to the calculator as `CGOS.g3a` in USB Flash mode.

## Contribute with an AI agent

Paste this into Claude Code, Codex or any coding agent with `gh` signed in:

    Clone https://github.com/PointOfPressure/cg100-plus, read AGENTS.md and follow
    "Working through the queue": take one open agent-ready issue, do it, check it, and open a pull request.

It picks an unclaimed task, builds and checks it in the simulator, and opens a PR saying what it did and didn't test.
Doing it by hand works the same way: read [AGENTS.md](AGENTS.md).

## Contributors

- [PointOfPressure](https://github.com/PointOfPressure): maintainer.
- [Criftal](https://github.com/Criftal): main contributor. AQA Paper 3 statistics, each fix checked against real papers and mark schemes.

## Licence

CG100+ (`cgos/`) is GPL-3.0-or-later from 1.0.0 (`cgos/COPYING`). The add-in base (`lib/`) is LGPL-3.0-or-later.
CG100+ with giac includes giac by Bernard Parisse (GPL-3.0-or-later). Exceptions (lib/tlb is GPL-2.0, CASIO screen
assets, fonts and the OS image not included) are in [NOTICE.md](NOTICE.md).
Not affiliated with or endorsed by CASIO.
