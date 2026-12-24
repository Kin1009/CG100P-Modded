# REPORT v200cs: A-level Computer Science, AQA 7517 (CG100+ 2.0.0)

## A better path first: this subject has to be a part

**The CGOS.g3a that people install has only the number tools for now.** The loader copies at most 3,604,480 bytes of code to RAM and main had
about 1 KB left when this began. The other seven topics are **83 KB** too many, and squeezing can't find that. So:

- the usual build has Computer Science with its first topic (nine number tools, also under Base-N's TOOLS). It is 3,598,468 bytes of code
- the builds that run from flash (`tools/build-giac.sh`, `CG_ROM_MIB=8`) have **all of it today**; `CG_CS=1` or `0` before any build says otherwise
- when CG100+ is a core with parts in storage (docs/ARCHITECTURE.md, the v200core job), Computer Science should be one of the first parts. It is
  written for it: ten files, a handful of functions called from outside, listed in `cs.h`. Unpacked it is about 150 KB. The core has to
  keep the tools' names and search words, so that HOME's search still finds them

What follows describes the full subject. The simulator has it all.

## In short, for a 7517 student

HOME, Database, **Computer Science** (the last row), or type the question's own word in HOME's search: DIJKSTRA, HASH TABLE, TRUTH TABLE. Eight topics:

- **Binary, Files, Bits:** bases, two's complement sums, floating point both ways with the method lines, errors, file sizes, parity, checksum, check digits
- **Boolean Algebra:** simplifies with the law named on each line; truth table with a column for each gate; are two expressions equal; expression from a table
- **Trace Tables:** AQA's assembly language, pseudocode, and recursive functions, traced on the question's own program
- **Algorithms:** sorts, searches, Dijkstra, breadth and depth first, trees, Reverse Polish, Big-O
- **Data Structures:** hash tables with collisions, vectors, sets
- **Theory of Computation:** finite state and Turing machines, regular expressions, BNF, map, filter and fold
- **Networks, Ciphers:** subnets, bit and baud rate, Caesar, Vernam, compression
- **Facts to Learn:** 13 short pages in the words of the course

Marks on real Paper 2s, sat in the simulator by someone who knows no computer science and copies what the calculator shows:

| 7517/2 | before | with this | after fixing what it showed |
|---|---|---|---|
| June 2023 | 11 | 61 | 84 (not a test any more) |
| June 2024 | 11 | 60 | 86 (not a test any more) |
| **June 2025, held out to the end** | **8** | **60** | see below |

**60 of 100 is the honest number.** The papers were marked by the job that built the tools, not by an examiner. About **59 marks in 100 are pure recall**
(56, 63 and 57). The fact pages gave about six in ten of those (39, 31, 33); the rest a student has to know. Of the marks that are worked out on data
(44, 37, 43), the tools gave 22, 29 and 27.

What the held-out paper showed was fixed afterwards only where it was short facts (processor parts, optical disks, public and private addresses). It wasn't marked again.

**None of this was run on a real calculator.** The number tools were opened in the emulator with Casio's OS; the other topics were run only in the simulator,
and have been compiled and linked for the calculator. Nothing was flashed, copied to a calculator, pushed or published.

![the topics and five tools](../shots/v200cs/tools1.png)
![search, floating point, hash table, regular expression, networks, a fact page](../shots/v200cs/tools2.png)

## The specification, section by section

| section | a tool | a fact page | neither, and why |
|---|---|---|---|
| 4.1 Programming | Pseudocode, Recursive Function (trace) | Programming, OOP | writing a program: Paper 1, on a computer |
| 4.2 Data structures | Hash Table, Vectors, Trees, Graphs | in the tools' notes | stacks and queues: only named in Graphs |
| 4.3 Algorithms | Sort, Search, Graphs (Dijkstra, breadth, depth), Trees, Reverse Polish | Big-O tool has the table | |
| 4.4 Theory of computation | State Machine, Turing Machine, Regular Expression, BNF, Sets, Big-O | halting problem, in Big-O | abstraction: recall |
| 4.5 Data representation | Binary, floating and fixed point, shifts, sizes, parity, checksum, characters, compression, ciphers | Sound, Images; Numbers, Functions | |
| 4.6 Computer systems | the four Boolean tools | Software, Translators; Adders, Flip-Flop, Laws | drawing a circuit |
| 4.7 Organisation | Assembly Language; Bits, Buses, Opcodes | Processor; Storage, Devices | |
| 4.8 Consequences | | Big Data, Ethics | essays: only the headings help |
| 4.9 Networks | IP Address, Subnet; Bit Rate, Baud Rate | Networks; WiFi; Security | |
| 4.10 Databases | | Databases; SQL | designing tables, drawing relationships |
| 4.11 Big Data | | Big Data | |
| 4.12 Functional programming | Map, Filter, Fold; Recursive Function | Numbers, Functions | |

## 1. What was there: Base-N's tools

*Was:* right on floating point, but hard to find (only Base-N's TOOLS), with no checksum, sizes in one unit, and errors rounded.

*Now:* the same tools in the new forms, with a checksum, sample resolution, sizes in every unit (bytes to GiB), absolute errors in full, how the parity bit is
made up, and address, data bus and opcode sizes. Base-N's TOOLS opens them as before. Hamming code is not in 7517, so there is no tool for it.

*Checked:* `basen1test` 205 of 205 in the full simulator, and in one built like the RAM build; `latetest` opens the first form on Casio's OS in the emulator, and
its frames are the simulator's.

## 2. The tools

*Was:* nothing.

*Now:* the list above. Each is a form with the question's words, an example under TOOLS (the number tools excepted), then the answer and its working. A mistake in what was typed says which row.

*Checked:* `v200cstest`, 1933 checks: every algorithm against a Python version written apart from the C, on random cases (other seeds were clean too), the mistakes and
sizes, and the keys from HOME of a typical question of each topic. The tests use our own wording and numbers, none of AQA's.

What the two open papers showed, fixed after they were marked:

- **a wrong answer:** Compression took a list of colours with commas in it one character at a time
- Simplify could stop too early
- no trace of a recursive function; Truth Table didn't say that its columns are the circuit's gates; fact pages too short for 3 and 4 marks

## 3. The way in

*Was:* no place for the subject; HOME's search found some of the words among the maths.

*Now:* a row in Database, last, hidden with the + off. In the search, a term that means nothing in A-level Maths (hash table, finite state) lists the
tools first; VECTOR, GRAPH, MATRIX and SIMPLIFY keep their maths first. Python isn't touched, and nothing links to it: the trace tools ask for the question's program, not for Python.

*Checked:* some 55 of AQA's words typed in HOME. In the simulator a letter typed in the search costs about 0.1 million instructions more, of 7. The search suites pass: `searchtest` 692, `homesearchtest` 48, `v110searchtest` 368. With the + off, the new pages' keys
show pixel for pixel what a simulator without this job shows (`v200edgestest`, five new pages).

## 4. Room

Both Pythons' messages are now packed with the forms' text and unpacked before Python starts. That made the room for the new number tools and leaves 6,012 bytes.
`latetest` checks that both ways into Python unpack first.

## Why it is built this way

1. **Base-N's form engine taken out into `cs.c`, each topic a file of its own (chosen).** The forms were there, students know them, and the subject has few ways in, so it can be a part.
2. The sciences' forms: made for one formula with numbers and units. Programs, lists and tables don't fit in them.
3. Python scripts: slow to open, and no forms for someone who doesn't know Python.

## Left out, and why

- a Truth Table of more than five letters (the held-out paper has a circuit with seven inputs): 128 rows are no use on this screen
- calling a subroutine in Pseudocode
- a builder for SQL: the page shows the pattern, the conditions are the student's
- questions on what a program is for, on reading a design, and anything to draw
- more pages of facts: past the headings, a book is better
- sharing graph code with the Further Maths network tools: theirs isn't merged. Graphs is in `cs_algo.c`

## Test changes that are not new checks

Database has one row more, so eight of `v110polishtest`'s pictures and three of `v1dbtest`'s were recorded again (in `v110polishtest` only the scroll bar differs; I looked at one
of the eight) and `v110audituitest` presses the page key once more. `x_basen.c` is packed with the forms' text now, so `v1fintest` expects five start files, not six. Two Python tests looked
for a message in the file that is packed now; they look at the build's list instead.

## For Criftal

Nothing.

## Branches, notes, calculator checks

Only this repository, branch `v200cs`. No notes arrived in the inbox. The checks that need a real calculator are in the device list.
