# REPORT-rig1: the real calculator as a hands-off test rig on the TR

6 Dec 2026. Branch `rig1` (from main 62ddbc2) in ~/dev/cg100-addins-rig1. **The calculator was not plugged in**
(lsusb showed no 07cf device all session), so nothing here has run on the device: every device check is in
~/dev/cg100/DEVICE-TODO.md. Inbox: no notes (~/dev/cg100/inbox-rig1.md never existed).

## What there is now
`rig` (cgos/tools/rig.py; installed as ~/dev/cg100/bin/rig, on PATH through ~/.local/bin):

| command | what it does |
|---|---|
| `rig status` | not connected / USB Flash mode / connected with no add-in / CG100+ running + build id (`ver`), last upload (`putstat`), the fallback build, a screenshot in ~/dev/cg100/rig/status.png |
| `rig reload [BUILD] [--build]` | checks the file, keeps a copy in ~/dev/cg100/rig/builds/, presses HOME and waits 6 s (CG100+'s pause save), uploads over the cable while CG+ runs, CG+ restarts itself into it (no key by a person), then checks the new build answers with **its own** id and draws a screen. BUILD: a .g3a, a folder, a worktree name (`bat1` = ~/dev/cg100-addins-bat1, `main`), `previous`, or a stored id |
| `rig run [--safe] STEP…` | cg100-remote's steps (keys, shot=, wait=, hold=, osshot, putstat, ver, cfg=, bl=, restart). `--safe`: in the sandbox, restart at the end |
| `rig replay SUITE [-k TEXT] [-n N] [--fresh]` | runs the suite with a recording sim, then replays each sim call on the calculator from HOME (HOME, the app's badge key, the keys) in the sandbox, compares with the sim's frame at 16-bit colour (two shots 0.5 s apart for the cursor), writes sheets (sim / calc / differences in red) and summary.txt to ~/dev/cg100/rig/replay/SUITE-time/, restarts CG+ at the end (on HOME) |
| `rig flash [BUILD]` | the USB Flash route (cg100-push; a person picks USB Flash). `rig flash previous` = rescue |
| `rig todo [run \| add JOB TEXT]` | lists DEVICE-TODO.md; `run` runs the lines that name a `rig …` command in backticks and removes those that pass (never `rig flash`) |
| `rig setup` | the udev and polkit rules below |

**No calculator: nothing fails.** reload/run/replay add one line to DEVICE-TODO.md (`job: \`rig …\` (what to check)`,
job = $RIG_JOB or "rig", never twice) and exit 0. status says "not connected" and how many lines wait.

### On the calculator side (CG100+ and any add-in on lib/)
- lib/remote.c, new messages: `ver` → `ver 1 CG100+ <build>` (the id is also in the file as `CGBUILD:<id>`, so the rig
  knows which build it sent and checks the one running is that one); `cfg` → the add-in's `cg_remote_cfg()` (CG100+:
  cgos/src/rigcfg.c sets the + extras and the angle unit the suites run with, nothing saved); `sandbox`.
- **Sandbox** (lib/files.c `cg_files_sandbox`): writes and deletes do nothing and return 0, so replayed keys can't
  change the student's files (lists, history, settings). Only a restart ends it (everything is read back from
  storage). It also ends itself: no message for 2 min, or the link gone (cable out) → CG+ restarts. An upload always
  saves (put_end clears it). replay refuses to run on a build without the sandbox.
- build.sh writes build-cg/cg_build.h: `<branch>-<commit>[-dirty]-<MMDD-HHMM>`, e.g. `rig1-62ddbc2-dirty-1206-0738`.

### The previous build to fall back to
Kept on the TR (~/dev/cg100/rig/state.json: current, previous; builds/ keeps every file sent). After a reload:
- the new build comes back but answers a different id, or draws a blank screen → rig uploads the previous build
  again by itself and says so;
- it doesn't come back at all (crashed at start) → nothing over the cable can help: the add-in that owns the cable
  is gone and the OS's error needs a key. rig writes a DEVICE-TODO line ("press EXIT/AC, then `rig flash previous`")
  and says so.
- Before sending, rig refuses a file that isn't a g3a or lacks the receiver (putb/putc/pute/putstat/restart): such
  a build would need hands for every later update.

Why not a second copy on the calculator: MPM only restarts the same file after exit 3, and a crash stops at the OS's
error screen, so a copy there couldn't start without a person either, and a second CG100+ in MPM's menu would
confuse the student. If Sayer wants it, the cheap version is the loader starting CGOSPREV.g3a when CGOS.g3a fails
to load (mpm-0220 main.c, the `failed` path) — a loader change, not done here.

### The first update needs one USB Flash
This build packs to 1,062,689 B (> 921,600), so it goes in parts. A CG100+ from before cab1 doesn't answer putv:
rig then stops before sending anything ("toobig") and adds `rig flash …` to DEVICE-TODO. After one USB Flash update
to a build with rig1 in it, everything goes over the cable.

## Set up on the TR (done)
- /etc/udev/rules.d/70-cg100.rules: Casio (07cf) USB devices mode 0660 group plugdev + uaccess, so cg100-remote and
  rig need no sudo (`udevadm verify`: Success). cg100-remote now goes through sudo only when it can't open the device.
- /etc/polkit-1/rules.d/50-cg100-udisks.rules: sayer may mount, unmount, power off and eject removable drives with no
  prompt, also from tmux/ssh. pkcheck for filesystem-mount-other-seat and power-off-drive-other-seat: authorised;
  modify-system-configuration still asks. Tried for real: an 8 MB FAT image as a loop drive mounted, written and
  unmounted with no prompt.
- ~/dev/cg100/bin: cg100-remote, cg100-push, cg100-rm, cg100-screen, cg100-emu (scp from the HP), rig, lzpack.py;
  symlinks in ~/.local/bin. **After rig1 is merged, copy cgos/tools/rig.py to ~/dev/cg100/bin/rig again if it changed.**

## Tests
- **rigtest.py (new, 27 of 27, in baseline.txt)**: rig's upload against lib/putrecv.c (tests/rigdev.c, files in RAM,
  restart after each pute): 300 KB in one go (no putv asked), 2 MB in parts (PUTPART.BIN gone after), main's real
  CGOS.g3a in parts, the split at 900 KiB / 200 KiB / 40 KB caps, a CG100+ from before cab1 (small build in one go; big
  refused with only putv sent, old file whole), no room (refused, old file whole); preflight (not a g3a, no receiver,
  the real build passes); the build id; DEVICE-TODO lines (header, one line, not twice); which sim calls a replay
  drives (never Memory, System, Exam Mode; SIM_STORE etc. skipped); and **a whole `rig replay homes2test -n 12` with the
  simulator's own HOME (SIM_APP=os) standing in for the calculator: 12 of 12 screens 0 px off**, so the HOME + badge
  route reproduces the suites' fresh-app frames.
- **All suites: ALL AT BASELINE** (48 with rigtest, tests/run.sh).
- **Calculator build**: `./build.sh cgos` clean, no new warnings, CGOS.g3a 1,355,908 B, id found in the file.
- Without a device: rig status / reload / run / replay / todo were run against a scratch TODO file (RIG_TODO): all exit
  0 and write the right lines.
- **Not tested: anything on the calculator** (the ver/cfg/sandbox messages, the real upload, the replay timings).

## DEVICE-TODO.md
Added (rig1): status; the one USB Flash update; reload in parts (with cab1's hardware checks: restart between parts,
PUTPART.BIN not in MPM's menu, time of the last part); `rig run --safe` leaves files as they were; a first
`rig replay homes2test -n 12`; the sandbox ending itself; whether the link answers while CG100+ is "off" (if not,
rig needs a person each time the calc sleeps). From other jobs: inp1 (key repeat timing, pause-save time), cab1
(installer update in parts). bat1's lines were already there. Run them with `rig todo run` once the calc is plugged in.

## For Sayer / the next job
- Merge: with bat1 only cgos/tests/baseline.txt conflicts (both add a line at the end: keep both). lib/remote.c and
  lib/cg.h merge by themselves (bat1 changes the link's open/close, rig1 adds messages).
- Replay on the device will differ where an app keeps its state (Calculate's history, Graph&Table's last tab): the sim
  starts each app fresh. `--fresh` restarts CG+ before each case (slower); a per-app "fresh" message would be the
  next step if the differences are mostly that.
- Device frames are compared on the 384x216 OS area cut from the middle of the panel shot.
- North star: this job changes nothing a student sees (the + extras / angle set by `cfg` are only in RAM during a
  replay, and a restart reads the saved ones back). No rule made things worse here.
