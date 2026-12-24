# REPORT mend1: sizetest passes on main again

**Failed:** `sizetest`, 3 of 4. The core is 1,817,032 bytes, 23,432 more than `cgos/tests/sizes.txt` had; it allows 1 % (17,936).

**Why:** two jobs crossed. v200size wrote `sizes.txt` (core 1,793,600) on a branch that did not have v200smooth yet. v200smooth landed first, with the 22 KB for
Graph Lines that its report names (1,794,136 to 1,815,868). Together they are over the limit from v200size's landing on. v200direct, after it, changed no size.

Where it went, v200size's own build against main (bytes of storage):

| | v200size | main | |
|---|---|---|---|
| Graph & Table (the curves) | 146,367 | 157,695 | +11,328 |
| Add-in base, gint, C library, and files with no app of their own | 243,256 | 250,113 | +6,857 |
| 3D Graph, Conics | 113,941 | 119,843 | +5,902 |
| Statistics, Distribution, Recursion | 156,609 | 158,533 | +1,924 |
| Settings, System, themes | 80,782 | 82,268 | +1,486 |

**Mended:** the growth is meant and is in the core because the core's own graph screens draw with it. So the test's numbers were out of date, not the code:
`sizetest.py --update`, core 1,817,032 and together 4,036,664. Still 4 checks and the same 1 % limit; the baseline is as it was. The core has 280,120 bytes left of 2 MiB.

**groups.txt:** nothing to add. `sizetest` is a quick suite, so every landing runs it, and v200size's did: 3 of 4.

**A better path (not in this repository, not changed here):** the landing script let it through. It runs a failed suite on main too, and excuses the job if main fails as well. On main
the suite did not exist yet, which gave "no score", and that counted as main's own failure. A suite that main does not have should be judged by its baseline in the
branch. The same hole is open for every new suite.

**Run:** the four builds and `run.sh --touched` on the merged branch. Nothing was run on a real calculator; the add-in's code is unchanged.
