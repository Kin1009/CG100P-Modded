# REPORT-cab1: Update CG100+ over the cable past 921,600 B packed

2 Dec 2026. Branches: `cab1` in ~/dev/cg100-addins-cab1 (CG100+ side) and `cab1` in ~/dev/cg100-installer
(from `round2` a317a3e, 0.5.5). Nothing pushed, released, or run on the calculator or over USB.

## Where the 921,600 came from
The receiver, not the packer or MPM: lib/remote.c `put_begin` mallocs the **whole packed upload** in one
RAM block and refuses one over `900 << 10` = 921,600 B (error 5), because bigger malloc blocks run into
memory the OS still uses (a 1.1 MB upload froze the calculator). The installer copies that cap
(src/link.rs `CAP`) and refuses before sending anything. Saving can't stream while the link is open: an OS
file call with the link open freezes the calculator, and reopening the link in the same run after a long
save never came back. That's why it saves only after `pute`, with the link closed, and then exits with 3.

## The fix: parts, one per run of the add-in
- **CG100+** (`lib/putrecv.c`, new and gint-free; `lib/remote.c` keeps only the USB glue):
  - `putv` answers `putv 2 921600`.
  - A 28-byte `putb` (name, packed size of this part, file size, AT, STAGE) starts one part, of at most
    900 KiB packed. A part before STAGE is unpacked into `PUTPART.BIN` (STAGE bytes long). PUTLAST.TXT then
    says `part NAME END SIZE STAGE 0` and the add-in exits with 3 as it is: the old CGOS.g3a is untouched,
    and MPM starts it again.
  - The next run reads PUTLAST.TXT. A part that doesn't follow on gets `error 6`.
  - The last part (AT = STAGE) first checks there is room for the new file beside PUTPART.BIN. It makes and
    deletes a file of the extra size; if that fails the result is rc -204 and nothing changes. Then it writes
    CGOS.g3a from PUTPART.BIN, unpacks the part after it, deletes PUTPART.BIN and gives `put NAME SIZE 0`.
  - The 16- and 20-byte `putb` (one go) work exactly as before. A whole upload also clears a PUTPART.BIN
    left by a stopped one. Only proven OS calls are used: Remove, Create, Open, Write, Seek, Read, Size.
- **Installer** (src/link.rs):
  - Packed size up to 921,600: one go, as before, so any CG100+ takes it.
  - Bigger: it asks `putv` (waits 3 s). With an answer it cuts the blocks into parts, the last as big as the
    cap allows so PUTPART.BIN (copied once more) stays small, and sends them one after another. The last
    part's timeout is 10 minutes plus 10 minutes per MB staged.
  - **No answer means a CG100+ from before cab1**: `TooBig`, nothing sent but putstat/putv. The window says
    "Use USB Flash this time." with `TO_FLASH` (the one-line HOME / unplug / plug in / choose USB Flash
    instruction) and that later updates can use the cable again. After USB Flash puts this CG100+ on, the
    cable carries any size.
  - The pre-check that greyed out the cable when the packed size was over 921,600 is gone, since the
    calculator's CG100+ decides now.
  - New: `UpEv::Part(k, n)`, so the window shows "(part k of n)" and "keeping part k of n" between parts.
    `UpFail::NoRoom` ("Not enough room…, nothing changed, use USB Flash"). Demo states `update-toobig` and
    `update-noroom`.
- **Better packer** (src/lz.rs `pack_block`): an optimal parse (the longest match per position, then a
  shortest path) instead of greedy. The format is the same, so every CG100+ unpacks it. 6a68bb9's
  1,290,052 B goes from 1,010,747 to **973,025** B (CGDoom 199,501 to 191,314), in about 0.1 s. That's
  still over 921,600: within 32 KiB blocks (fixed by the old receiver's `out[32768]`) no packer gets this
  build under the cap. So **the CG100+ now on the calculator can't take current builds over the cable; it
  needs one USB Flash update**, and the installer says so.

Capacity: per part 900 KiB packed. Parts are unlimited, so 2 MB builds (about 1.6 MB packed, 2 parts) and
bigger go over the cable. Cost per extra part: one save plus a restart of CG100+. Storage needed at the last
part: PUTPART.BIN plus the new file. PUTPART.BIN is small: about 100 KB for today's build, about 0.9 MB at
2 MB.

## Tests
- **cgos/tests/puttest.py** (new suite, in baseline.txt as 20/20): builds tests/puthost.c with putrecv.c
  under ASan/UBSan. Files live in RAM with the calculator's rules, the add-in restarts after every pute, and
  the installer's split is mirrored. It covers:
  - a 2 MB file and this branch's real CGOS.g3a (1,291,440 B), both sent in 900 KiB parts;
  - 200 KiB parts (many through PUTPART.BIN);
  - stopping after part 1, which leaves the old CGOS.g3a whole;
  - out-of-turn, foreign and failed parts (error 6), then a fresh start;
  - no room (-204: old file whole, PUTPART.BIN gone) and bad block lengths (-203);
  - the old 16- and 20-byte uploads, error 5 and error 1;
  - a whole upload clearing a stale PUTPART.BIN. **20 of 20.**
- **All CG100+ suites: ALL AT BASELINE** (40 suites including puttest, tests/run.sh).
- **Calculator build** (`./build.sh cgos`): clean, CGOS.g3a 1,291,440 B. putrecv.c and remote.c compile
  without warnings; the 12 warnings in the log are the existing ones (cas_series.c, statmath.h, popup.c).
- **Installer**: `tools/make-dist.sh /tmp/cab1-dist`: **selftest linux 140 checks PASSED, exe under wine
  140 PASSED**. Linux tar.xz 9,916,876 B, Windows zip 9,453,559 B, both under the 10 MB cap. dist/ was not
  touched. New checks:
  - an old CG100+ (no putv) gives TooBig with only [putstat, putv] sent;
  - 1 MB of noise goes in 2 parts, saved byte for byte, with part events and progress over the whole;
  - split rules hold at caps of 900 KiB, 200 KiB and 40 KB;
  - 2.5 MB goes in 3 parts with 400 s per restart, saved byte for byte;
  - NoRoom; stopping in the last part (Broke, nothing saved); a part not kept (Broke, no next part);
  - helper lines round-trip.
- Not tested: anything on a real calculator. Before release, check on hardware: one parts update, with the
  CG100+ from this branch already installed by USB Flash. Things to watch: the restart between parts, that
  PUTPART.BIN isn't listed in MPM's menu (its name isn't .g3a), and how long the last part takes.

## For Sayer / the next job
- Merging cab1 (CG100+) and releasing an installer from installer `cab1` go together, but either is safe on
  its own. A new CG100+ still takes one-go uploads from installer 0.5.5. A new installer with an old CG100+
  falls back to USB Flash after a 3 s putv wait.
- The first update to a CG100+ with this receiver must be by USB Flash (today's calculators have the old
  one). From then on the cable carries any size.
- ~/dev/cg100/refresh-installer.sh (left unchanged): its log line still says "cable-packed N B of 921600",
  using cgos/tools/lzpack.py (greedy, 1,010,747). After the merge, a fairer line would be "packed N B (one go
  up to 921600, in parts above)".
- cg100-remote (`put=`) isn't on this machine. Its put should follow src/link.rs `put` (`putv`, then
  `split` and 28-byte `putb` per part), or it stays one-go and limited to 921,600 B packed.
- Possible later saving: cgos/tools/lzpack.py (the build-time asset packer, same format) could use the same
  optimal parse to shrink packed assets in the g3a by about 4%. Not done, as it changes build output.
