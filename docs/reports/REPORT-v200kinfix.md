# v200kinfix: fixes, Link and Memory's file tools from Kin1009's pull request (CG100+ 2.0.0)

Branch `v200kinfix`, from main, main merged back in. No other repository was changed.

[Kin1009](https://github.com/Kin1009) found the bugs in part 1 and wrote the file explorer and text editor in part 3
([#149](https://github.com/PointOfPressure/cg100-plus/pull/149)). Every claim was checked again here, and only the parts named below were taken, by
hand, onto today's main. The commits with that work name Kin1009 as co-author.

**Nothing here has run on a real calculator.** The checks are the simulator's and Casio's own OS 02.20 and 02.00 in an emulator (cgemu)
with this build in it. The emulator has no computer at the other end of a cable. What only a calculator can tell is in DEVICE-TODO.

**Link's icon: three ideas, A is used.** To use another: `LINK` in `cgos/tools/mklink.py`, run it, then `cgos/tools/mkpacked.py`.

![the three ideas in HOME's last row, 4x](../shots/v200kinfix/link-icons-4x.png)

![the same at real size, in six themes](../shots/v200kinfix/link-icons-real-size.png)

## In short

| | before | now | whose |
|---|---|---|---|
| SHIFT AC with the cable plugged in while CG100+ was open | came straight back on | stays off | Kin1009 found and fixed it; checked in both OSes |
| User Name on OS 02.00 | lost without a word | kept; a name that can't be saved is said | Kin1009 found it |
| `>=` and `<=` in SolveN( and Solve( | read as `=` | solved as inequalities, or said why not | Kin1009 found it |
| HOME on OS 02.00 | E-CON5 there, 02.20's list | as OS 02.00 has it, in all four countries | Kin1009 found it |
| Exam Mode, E-CON5 | a page | a pop-up over HOME; their icons are grey | Kin1009's idea |
| USB Flash | deep in Database > My files | **Link**, HOME's search, and by itself when the cable goes in | new |
| the giac build after USB Flash | ran on in a file that may be gone | checks the file from RAM first | new |
| Storage Memory with the + on | names, sizes, delete | open, edit, make, copy, move, sort | Kin1009's |

## 1. Fixes

**SHIFT AC with a cable.** *Was:* the OS's own power-off looks at an event that says "a cable went in". CG100+ takes the cable's interrupt
itself, so that event was still waiting when the OS went to sleep, and woke it. *Now:* `lib/power.c` clears it first, and asks the OS whether it
is really off. *The battery reading:* it does not share a byte with this. The event is a byte in RAM with one writer and one reader in the
OS; the battery reading takes the cable's port, which this only reads. *Checked:* `pwr1test` runs the real
PowerOff of both OSes with a cable in, out, and put in while CG100+ was open (130 of 130).

**User Name on OS 02.00.** *Was:* CG100+ writes the OS's own record, which is only known on 02.20; the failed write was not looked at. *Now:* it
goes to CG100+'s own file there, and is said if that fails too. *Checked:* on OS 02.00 in the emulator: typed,
left, 40 bytes written; the simulator reads it back and fails a write on purpose.

**`>=` in Solve.** *Was:* `SolveN(x²-5x+6>=0)` solved the equation. *Now:* `{x≤2, x≥3}`, with its Working. What it can't do as an
inequality it says, and never answers as an equation.

![before and after](../shots/v200kinfix/solve.png)

**HOME on OS 02.00.** Taken from the real OS 02.00, all four countries, first and last screen; with the + off every pixel is the same. Only
E-CON5 is missing there: the order is 02.20's without it.

![OS 02.00, before, after](../shots/v200kinfix/home-os200.png)

**The Maclaurin overrun** (`cas_series.c`), which Kin1009 also found, is **not on main yet**: `cx q[2]` is still there. The fix is on
branch `imp2` (b47288a9b) and comes with it.

## 2. Coming in a future update

![before, after, Dark](../shots/v200kinfix/coming.png)

BACK, OK or any other key closes it, and HOME is as it was. The icons are grey while they are not lit; that reads well in every theme. The build
without Exam Mode has no trace of it, as before: `noexamtest` is as strict as it was.

## 3. Memory

![Storage Memory](../shots/v200kinfix/memory.png)

Memory opens on Main Memory as Casio's does. The Storage Memory tab has the new tools while the + is on; with short names the list is Casio's, pixel for pixel.

- **Files:** Open, New File (text, note, table, Python), New Folder, Copy, Move, Paste Here, Rename, Delete, Detail, Sort (name, size, kind). A letter
  key goes to the next name that starts with it.
- **The editor:** up to 64 KB, wraps between words, letters and numbers, signs (CATALOG), copy and paste, undo, find. A PC's line ends and
  letters the calculator can't show stay as they were.
- **Care:** CG100+'s own files and those that start it are shown but never changed: `CG100P.*`, `CGOS.g3a`, `CUSTART.BIN`,
  `CUHOOKS.BIN`, `mpm.bin`, `PUTPART.BIN`, `PUTROOM.BIN`. A file is replaced only when the new one is written whole and
  read back. A move deletes the original only after that. Text not saved when the calculator goes off is asked about the next time.

*Checked:* `memfilestest` (Kin1009's, adapted), 257 cases: real folders, failed writes, the power going at each step of a save and a
move, 60 random editing sessions against a model of the text. The same with memory checks on (ASan, UBSan): nothing found.

Not taken: the byte viewer, and opening pictures from Memory.

## 4. Link

![Link](../shots/v200kinfix/link.png)

Link is in HOME after Casio's apps, and HOME's search finds it by usb, cable, connect, link and transfer; USB Flash also by flash, drive and computer.

- **USB Flash** opens the OS's Select Connection Mode. Without a cable it says "Plug in the USB cable" and opens when it goes in. It is the same code as
  My files' Add files.
- **OS Update** asks, then starts the OS's own.
- **Pop-up on HOME** (on): putting the cable in while HOME is on the screen opens the same box, as on Casio's HOME. Only when it goes in, only on
  HOME. It waits 2 seconds, and does nothing if the installer or the rig talks over the cable by then.

**The cable link is as it was.** Kin1009's change that closes it outside Link was not taken. `lib/remote.c` only got a function that says whether somebody
is talking; the link opens at the start as before. `v110linktest`, `batlogtest` and `clk1test` pass. With a real computer it is not tested: DEVICE-TODO.

**The OS's functions, proved in the emulator.** `v200usbtest` runs this build in OS 02.20 and OS 02.00: Link > USB Flash, Link > OS Update (AC,
"Terminated!", OK), and the cable going in on HOME each start the OS's function exactly once, and CG100+'s screen comes back pixel for
pixel. CG100+ compares the functions' bytes first; on any other OS nothing is called.

**The giac build after USB Flash.** It runs from its own file in storage, and the computer may have replaced that. Now a routine of about 400 bytes is
copied to RAM and calls the OS's box; when it returns, it asks the OS where the file's 4 KB pages are, compares each with where it was, and a sum of 16 words
of each. Anything different: the OS's own restart. Everything unsaved is saved before. In the emulator, with the file changed while the box was open:

| CGOS.g3a during the session | after it |
|---|---|
| left alone; another file written | back in Link |
| replaced by the same file | restart: Casio's HOME, or CG100+ if it is set to start |
| deleted | the same |
| one bit changed in place | the same |

The first version restarted onto the OS's first-use setup (Language, Country); it now uses the OS's own restart, which does not. If the check can't be set
up, USB Flash does not open. A change that misses all the sampled words, in a file that has not moved, is not seen: 1 word in 64 is read.

## 5. Size

| part | bytes in CGOS.g3a |
|---|---|
| SHIFT AC with a cable | 332 |
| User Name | 36 |
| `>=` in Solve | 532 |
| HOME on 02.00, the pop-up, Link with its pictures | 4,584 |
| Memory's file tools | 13,728 |
| the restart mark, HOME drawn with less work | about 220 |
| **all, measured on today's main** (3,307,048 to 3,326,476) | **19,428** |

Main's limit is 3,480 KiB (3,563,520 bytes): 237,044 are left. Branch `imp2` is not merged yet; without Python 1.29 and without this job it
was already 3,590,032 bytes, so whichever comes second has to make room.

Static RAM ends at 0x08167810 (limit 0x0817C000), in the giac build at 0x08178260 (limit 0x08180000).

## 6. Checks

`cd cgos && tests/run.sh` on this branch with today's main merged in (Python 1.29 included): **ALL AT BASELINE**, 180 suites. No baseline
went down. The calculator build, the giac build and the code-map build finish with 0 errors, and none of the warnings are in the new files. `costtest`: the same 17
keys are over its old baseline as on main, at the same cost.

The first full run failed one suite: `recurtest` links the sources without HOME, and the search had begun to ask HOME which apps this OS has. The
question is now answered in `country.c`.

New: `v200kinfixtest` (105), `memfilestest` (257), `v200usbtest` (32), and 42 more cases in `pwr1test`. `v200usbtest` needs private flash images of both OSes
and both builds (`tools/build-giac.sh` too).

**Notes acted on** (the job's inbox, 23 Dec 14:32): USB Flash first in Link, its search words, the pop-up on HOME with a setting, and the check
after a USB session.

**For Criftal:** nothing.

**For the SDK:** `lib/power.c`, `lib/usbflash.c`, `lib/usbguard.S` (new), `lib/remote.c` and `lib/cg.h` changed and need copying there.
