# REPORT v200join: the finished branches that had no room, brought in

Five branches were finished, and some of them were over the old size limit. All five are in now: **v200crash, v200kinfix, v200stop, v200g3d and
v200aqafm**. Nothing was left out, and nothing in them clashed with a decision already made. What main got meanwhile is merged in as well: Discrete
(v200disc), the Further options of every board (v200fmopts, which had v200aqafm in it) and the suites in groups (v200batch). The switch to one
main came after the branches were in: ordinary merges, with every author's commits.

**None of this was run on a real calculator.** It ran in the simulator and in the emulator with Casio's OS and the loader. What each branch wants
checked on a calculator was put on the device list by that branch.

## A better path

- **Further Maths as a part of its own.** `CGMATHS.CGP` holds A-level Maths and Further Maths, 1.55 MB. An A-level Maths student carries and
  unpacks the Further types without ever opening one: the first opening of Solve a Question went from 379 ms to 466 with v200aqafm and 539 with v200fmopts. They share one table of
  types, one form engine and the symbolic maths with A-level, so a split means the solver functions in a second part that calls the first, as
  GCSE Maths does now. That is a job of its own, and it is the next thing to do before more Further types are added.
- **A type's number should not be used in tests.** `v200crashtest` named a question type by its number, and 15 new types moved it. It asks by name now.

## Sizes

In bytes, after each branch. The core may be 2,097,152.

| after | core `CGOS.g3a` | change | `CGMATHS.CGP` | change |
|---|---|---|---|---|
| main (v200core) | 1,827,304 | | 1,288,080 | |
| v200crash | 1,827,572 | +268 | 1,288,816 | +736 |
| v200kinfix | 1,857,172 | +29,600 | 1,288,868 | +52 |
| v200stop | 1,863,660 | +6,488 | 1,287,804 | -1,064 |
| v200g3d | 1,878,276 | +14,616 | 1,287,892 | +88 |
| v200aqafm | 1,882,032 | +3,756 | 1,382,388 | +94,496 |
| main with v200disc | 1,893,840 | +11,808 | 1,382,488 | +100 |
| main with v200fmopts | 1,901,712 | +7,872 | 1,545,596 | +163,108 |

**195,440 bytes of the core are left.** The other parts changed by a few bytes; Discrete is its own part (`CGDISC.CGP`, 107,828). The giac build is
5,084,032.

What stays in the core, and why:

- **v200kinfix's Memory file tools and text editor** (most of its 29.6 KB) are file calls from end to end, and a part may make none. Memory also
  has to work when a part is missing or damaged.
- **v200stop** is asked in every loop of the evaluator and by the key interrupt.
- **v200g3d**'s stages are the drawing of 3D Graph, an app of the core.

## The branches

**v200crash** (19 faults found by the crash hunt). Clashed in the question forms and with a type v200core had renamed.

**v200kinfix** (Link, Memory's file tools, SHIFT AC with a cable, "Coming in a future update"). Clashed in HOME, its search, Memory and the build's file
list. Three things showed only with the parts there:

- The giac build restarted after every USB session: the check for "was CG100+ itself changed?" also counted the pages of the parts. It counts the
  add-in's own file only (`cg_codemap_file_pages`), and the parts are looked up again after a session.
- The file tools could delete or rename a `.CGP` file. They protect them now, as they do CGOS.g3a.
- The file list did not draw the row cut by the bottom edge, as every other list does since v200edges.

**v200stop** (AC stops what takes long). Clashed in Calculate, the symbolic maths and Settings. Its way to put back the old answer moved to the core, so
a plain sum opens no part. An AC that stops work also drops the keys typed ahead of it. Settings has one row more, so two suites count one UP more.
`v200stoptest` ran without the parts, so without the symbolic maths: it installs them now.

**v200g3d** (3D Graph in stages). Only the list of suites clashed.

**v200aqafm** (15 more Further Maths types for AQA). Clashed in the forms, the search and their recorded screens, as Edexcel's, Computer Science's
and the languages' changes are in the same tables. Both sides are kept. Found on the way:

- The search from HOME went over its own limit (2 million instructions more than Calculate's search). It was made cheaper instead of moving
  the limit: a rule is skipped by the first two letters of its words, a list's scores are only looked for if there are any, and a constant whose
  score is known is not looked up again. HOME's slowest letter costs less than before this branch.
- The searches were compared with the build before it, 9,487 lists: every row is there in the same order. What is new in them: `sech`,
  `cosech` and `coth`, shown after `sec`, `cosec` and `cot`, and the new types.
- `sim --solve` read past its 17 fields where a form may have 20. Only the simulator's test command was affected, not CG100+.

**main** (v200disc). Clashed in the forms and the tests' lists. `latecalltest` took a pack's variables for code and named five calls that are none:
it starts at the pack's code now. v200fmopts had joined v200aqafm its own way: its forms and tests were taken as they
landed, with v200crash's and v200stop's fixes in them.

## Speed

- costtest: 18 keys are over its old baseline, 17 of them on main too. The new one is Trig Solve's result (9.0 to 9.9 million). v200stop does that:
  its report has it as 1.5 to 2 % of the time in the emulated calculator.
- Over all 579 keys the count is 1.4 % higher, nearly all of it v200stop asking for AC, about 8,000 instructions for a frame of a graph.
  Trace's first key counts 8 % more. v200stop explains part of that; about 5 % came with v200aqafm, which changes nothing in the graph or
  the evaluator. Code that moved in memory does that in this count, but it was not proved here.
- HOME after a start: 672 ms in the emulated calculator (714 when v200core measured it).

## Tests

- `v200animtest` was 202 of 203: a held key in HOME came late. HOME ends one icon later now (Link), the hold reaches the end, and only there the
  repeat, which moves nothing, waits. The check allows that at the end of the list and nowhere before it.
- `v200snaptest` and `latetest`, which v200kinfix had seen fail on builds that did not fit, pass.
- Recorded again, after looking at each: 6 search lists (the new rows), the forms v200aqafm changed or added (29 checks in `lettertest`), 5 pages
  with the + off that go through E-CON5 (v200kinfix's window), and the counts that grew. No baseline went down.
- A first full run, before v200fmopts was in, failed in nine suites. Six of them only needed what v200fmopts had already done. `partscachetest`
  chose the Exam Board by counting Settings' rows and v200stop adds one (`latetest` did the same and did not notice); `v101tlbtest` read the source
  too strictly; `v1hwtest`'s four memory maps are 16 bytes on, as the base has more variables.
- A second run, on main with v200batch, failed only in `v200usbtest`: the suites share a quicker emulator core now, which reads past the USB cable
  that suite puts into the emulator. It asks for the old core and passes 32 of 32.
- The last step is `tests/run.sh --touched` on the commit with this report. As `lib/` changed, that is every suite.

## For Criftal

Nothing broken was found in Edexcel or GCSE. Edexcel's Discrete X has its rows one lower, because the shared form got a "Given X>" row, and its
list in Solve a Question is longer, so `edxstatstest` presses PGDOWN 42 times instead of 25.

## For the SDK

v200kinfix's changes in `lib/` (codemap, usbflash, usbguard.S, power, remote, cg.h) and `cg_codemap_file_pages` are not in cg100-sdk yet.

## Inbox

- The switch to one main: `git merge main` as usual, the OS image named by `CG100_OS`.
- 00:35, v200kinfix: acted on. `v200snaptest`, `v200animtest` and `latetest` were looked at on a build that fits (above).
- 09:05, v200batch: `v1mergetest.py` was taken from that branch. It landed meanwhile, so the last run is `run.sh --touched`, and
  `v200stoptest`, `v200g3dtest` and `v200usbtest` have their lines in `cgos/tests/groups.txt`.
