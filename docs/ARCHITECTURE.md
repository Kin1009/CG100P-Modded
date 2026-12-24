# How CG100+ is put together

CG100+ is a **core** and **parts**. The core (`CGOS.g3a`) is what everyone needs all the time: HOME, Calculate, graphs,
input, drawing, search, settings. A part is a subject or an app that is opened now and then: Question's solver, Python, the
sciences. Parts are files of their own beside the core (`CG*.CGP`). They stay in storage until they are opened.

State: decided on 23 Dec 2026, being built. Python is a part; a trial build with the solver, the formula forms and the sciences as
parts runs in the emulator. Numbers marked (est.) are worked out, not measured.

## Why

The loader copies an add-in to RAM, up to 0x370000 bytes (55 of the processor's 64 page entries, 64 KiB each). A larger
file runs from flash. CG100+ had grown to 3,577,108 bytes of the 3,604,480, and every new subject meant squeezing bytes out
of the others. But most of that RAM held things that were not in use:

| in RAM all the time (build of 23 Dec) | bytes |
|---|---|
| code of Question's solver (x_solve, x_eqx, x_alg, x_mech) | 781,036 |
| code of the formula forms | 129,880 |
| code of the two Python interpreters | 243,460 |
| code of the science forms' frame | 38,494 |
| packed constants and code, unpacked into more RAM when opened | about 340,000 |

The free RAM is one block of about 5.9 MB for code and heap together, so what the code takes, the heap loses.

## The ways to do it

| | A: one file, only its start copied | B: parts run in place from flash | **C: parts in files of their own** | D: all from flash, hot code in RAM | E: larger limit (1 MiB pages) |
|---|---|---|---|---|---|
| RAM all the time | 2.13 MB | 2.13 MB | **2.13 MB** (3.58 before) | least | 3.6 MB and growing |
| storage | 3.46 MB | about 4.0 MB (est.): not packed | 3.46 MB with every part, 2.16 MB with none | about 5 MB: not packed | 3.6 MB and growing |
| opening the largest part | as C | a page table, about 270 file calls | 378 ms the first time, then nothing | nothing | nothing |
| asks of the loader | a new one, or it all runs from flash | nothing new | **nothing** | nothing new | a new one |
| after every write to storage | nothing | the page table again: the OS moves files | nothing | the page table again | nothing |
| people choose subjects | no | if in files | **yes** | no | no |
| goes wrong when | the file is replaced while it runs | as A, and at every write | core and parts of different builds | every key slower | the heap is eaten |

**C it is.** It does what A does and asks nothing of the loader: the core is under the limit, so every loader that starts
CG100+ 1.0 copies it to RAM as before, and nobody needs a new menu file or OS image. It is the only one where people can leave
out what they don't want. What it costs is that core and parts can be of different builds; the checks below are for that.

B is kept in mind for one thing: giac (3 MB of code, with the 15 MB storage). It is too large to unpack into RAM.

E alone only moves the problem: the RAM comes out of the heap, and Python wants 1 MB of it.

## How a part gets into memory

Addresses are free, RAM is not. The add-in has a page table (lib/codemap.c, one word for each 4 KiB) that both the add-in's and
the OS side's miss handlers read. So **every part has addresses of its own**, from 0x00680000 up, and memory only while it
is open. Two parts can be open at once and call each other, for no part ever lies where another one is linked to.

1. Code outside a part calls one of its functions. What it reaches is a small stub in the core (lib/coldlink.py makes one
   for each function of a part that anything else names). Part open: a jump, some eight instructions.
2. Not open: memory from the heap, the file's bytes read, their sum compared with the one **the core was linked with**, unpacked,
   data cache written back, instruction cache dropped. Then the jump. A part that can't be opened is remembered: its stubs answer 0
   without a look at storage, until its app is opened again.
3. It stays open. When memory runs short, parts that nothing is running in are closed, the one not used longest first.
   "Running" is looked up on the stack: a part with a return address there stays.

A part's variables are in the core's static RAM and keep their values when it is closed.

## How a part is packed

As one LZ4 block (lib/host/lzpack.c). Measured in the emulator, which runs 45 million instructions a second:

| | storage | first opening |
|---|---|---|
| Python 1.29 (178 KB), deflate and a CRC over its bytes | 118 KB | 185 ms |
| the same, LZ4 and a sum over its words | 136 KB | 59 ms |
| Question's solver (1,094 KB), LZ4 | 761 KB | 378 ms: 82 to read, 285 to unpack |

## What may not go in a part

Whatever runs for each key or each frame, whatever runs from an interrupt, and whatever is needed to show an error.
Nothing outside a part may keep a pointer into it.

## When it can't be opened

The caller asks first (part_open). It can say: not installed, from another version, damaged, not enough memory. Each is one
plain line, and nothing is lost. A stub that is called all the same answers 0: no rows, not found, false.

A part of another build is never run: its bytes must have the length and sum that this core was linked with.

## File calls

They hand control to the OS. A part is read once, when it is opened, never for each key or frame.

## Limits

The build stops on the size of the **core**. Parts have no limit but the storage, 4.7 MB in all on a normal calculator with the
person's own files.
