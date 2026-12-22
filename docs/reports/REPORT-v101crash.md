# REPORT v101crash: an error log on the calculator that the installer sends home

Sayer, 18 Dec 15:37: "an error logger that piles up over time so when people plug their calc in it auto gets sent".

Branches (nothing pushed, deployed, released or flashed):
- `cg100-addins` branch `v101crash` (this one, from main 1c5abf59): the log and the crash screen.
- `cg100-installer-v1` branch `v101crash`, worktree `~/dev/cg100-installer-v101crash` (from v101inst 1ae5359), commit
  c98beea: reading, sending and emptying it.
- No other repo was changed (no cu-loader or gint-cu branch was needed).

Inbox: `~/dev/cg100/inbox-v101crash.md` was looked for before each major step and before finishing; it never existed, so
no inbox notes were acted on.

![crash screen, real OS in the emulator](../shots/v101crash/crash-screen.png)

(`docs/shots/v101crash/crash-screen-sim.png` is the same screen from the simulator.)

## 1. The log on the calculator

**What was wrong.** A crash showed registers and was gone at RESTART; a failed save or a damaged file was shown, or not
even that, and nobody heard of it.

**What changed.** `cgos/src/elog.c`, `elog.h` (new). One record per event in `\\fls0\\CG100P.LOG`, plain text:

```
CG100P.LOG 1
== 2010-02-01 00:00:02 crash
build v101crash-98620cc-1220-1847 normal, OS 02.20.0000
in Calculate, screen 0030ADC6
Illegal instruction (180)
PC 8C000001 PR 0045CA16 TEA 00000000 SR 40001100 SP 8C15FADC
calls 00452286 0045D8D0 0044F9EC ...
log 12.486 open Calculate
```

- **What makes a record:** every crash; `abort()` and failed asserts; the SHIFT 7 3 AC way out of a hang; a storage call
  that fails (hooked once, in lib/files.c, so every caller is covered); no memory for a file transfer, symbolic maths or
  CG100P.VAR; giac out of memory; "File damaged", "Not enough memory" and "Memory ERROR" popups; a damaged Database index;
  a damaged CG100P.VAR or CG100P.CFG (both used to be dropped in silence). A file that just isn't there is no error, and
  neither are Math ERROR, Syntax ERROR and giac's answers to the student's maths.
- **What is never in it:** what was typed, answers, file names and file contents. The only names written are CG100+'s own
  `CG100P.*`; a popup's title only if it is fixed text in the program; "calls" keeps only addresses in the program's code,
  never the data between them.
- **Writes:** a record is made in RAM and written at the next quiet moment (the 5 s pause save, power-off, leaving CG100+,
  opening Add files). One write an event, usually under 1.4 KB in place. The same error in the same app is one record a run,
  at most 24 a run. If the log itself can't be written there is one try, and the record waits for the next event.
- **Cap:** 32 KB. Full: the oldest quarter goes in one write. Anything in the file that isn't in its form: started again.

## 2. A crash: RAM that survives RESTART

The crash handler must not call the OS, so it only leaves the record in RAM, and the next start of CG100+ writes it.

**What was found** (cgemu, OS 02.20; RESTART modelled as a new CPU on the same flash with the 8 MB of RAM carried over):
- The OS's start-up clears or uses RAM up to 0x8C4EFFFF and the last 4 KiB (0x8C7FF000 on). It leaves
  **0x8C4F0000-0x8C7FEFFF** as it was.
- The record is at **0x8C7FE000** (3 KiB, used past the cache, with a magic number, length and checksum). That is the unused
  end of the Casio Unlocked loader's own 64 KiB, so no heap has it. It also survived the loader starting CG100+ again and
  Casio's own apps opened from HOME. Under any other loader CG100+ sees that the RAM isn't free and logs nothing.
- **cu-loader must keep 0x8C7FE000-0x8C7FEFFF free from now on** (its bss ends before 0x8C7F4000 in every version so far).
- **Only the emulator has shown this.** Real RAM over the RESTART button is the first thing to check on the calculator
  (DEVICE-TODO). Lost RAM means no record and no harm; AC after a crash doesn't depend on it.

**The crash screen** is CG100+'s own now (gint-cu's is kept for a crash inside it): what happened, "Saved to CG100P.LOG.
Casio Unlocked sends it to us next time you plug in.", the two ways out, then the technical lines small.

## 3. The installer

**What was wrong.** It never read the calculator for errors. Also found: log lines of a send that failed were never sent later.

**What changed** (`src/calclog.rs` new; `log.rs`, `ui.rs`):
- The drive is read in one place for every USB Flash step (Add apps, Add files, Update CG100+, the jailbreak's Save files,
  Put files back and Add apps). CG100P.LOG is read there, up to 64 KB and only if its first line is CG100+'s.
- The window gets its answer first; the send runs beside it, so a slow network holds nobody up.
- It travels **in the same one text file as the app's own log**, after it, headed "calculator log: 1 crash, 3 errors".
- It is emptied only if the relay answered "ok" (a school network's login page isn't a yes), only if the file is still
  byte for byte what was sent, and never while a copy has the drive: then the copy empties it just before it ejects.
- No internet: "kept on the calculator for next time". Each step is a line in casio-unlocked.log.
- A failed send's lines now go with the next send.
- README.txt, the site's "If it fails" text and the public README say that it is sent, what is in it and what isn't.

**The relay (functions/api/log.js) did not need changing.** It takes one text file up to 3 MB; this adds 32 KB at most. A second
file would have been dropped by the relay that is live now, which still answers "ok", and the calculator's log would have been
emptied unread. Its limits (30 sends in 10 minutes per address) and checks are as they were, and a refused send keeps the log.

## 4. How it was checked

- **v101crashtest 54 of 54 (new, in baseline.txt, so run.sh runs it).** Simulator: one record and one write an event, the cap (160
  crashes in a row), seven kinds of damaged log, a file the installer emptied, CG100P.VAR and CG100P.CFG damaged, the student's
  own maths errors leaving none, and privacy (a damaged picture and a note with odd names, a typed product and its answer: none
  of it in the log). Emulator with Casio's OS, **both calculator builds**: an illegal instruction in Calculate then RESTART, then
  AC; a full log; a damaged log; the OS's own create call failing; RAM lost.
- **Full `tests/run.sh`:** ALL AT BASELINE, 125 suites, on the final code. onbtest scored 159 of 159 against a baseline of
  154; that baseline was left as it is. No suite count went down.
- **Calculator builds:** normal and giac, 0 errors. Normal 2,080,140 bytes (limit 2,097,152), giac 5,168,320.
- **Installer selftests:** Linux 283, Windows under Wine 282, all pass (19 new). `tools/calclog-test.mjs` (new, 10 of 10) runs the app's
  real curl send through the real functions/api/log.js on this computer with a stand-in for Discord. Nothing was sent out.
- The installer also read the logs the emulator's calculator wrote (a crash, a full log, a failed save).

**Not checked:** the crash screen and RESTART on a real calculator; emptying the file on a real calculator's drive (the tests use a
plain folder: this computer has no FAT tools without root); a giac crash inside giac itself. DEVICE-TODO has 8 lines.

**Frames re-recorded:** `v1hw_ref/hwbig-hw, hwbigf-hw, hwbigf-f3, hwbig-f3`. HwBig prints where free RAM starts, and the library's two new
variables moved it from 8C2A24A0 to 8C2A24B0: one digit differs in each, nothing else.

## 5. Worth knowing

- After a crash the record reaches the file when CG100+ is next started. Someone who crashes and plugs in without opening CG100+
  sends it the time after.
- If the cable is pulled between the send and the emptying, the same records are sent once more.
- The addresses need that build's ELF: keep `cgos/build-cg/`'s ELF of each release, or rebuild it from the hash in the record.
- A crash in Casio's own code outside CG100+ isn't seen.
- Backups made by "Save files" hold CG100P.LOG like any other file.

## 6. What Sayer must deploy

1. The CG100+ builds (normal and giac) with the next release: without them there is no log.
2. The installer, merged after v101inst, through `tools/release.sh`. That also puts up README.txt.
3. The site text (`tools/site-src/index.html.in`), with the site's next deploy. It should go up no later than the installer, since it is
   what tells people the calculator's log is sent.
4. The relay: nothing to deploy.
