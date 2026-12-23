#!/usr/bin/env python3
"""V110FIN: the link of an add-in with COLD files (cg100.cmake): their text (string literals) is kept deflated.
    coldlink.py DEFLATE.PY  LINK COMMAND...        (CMake's RULE_LAUNCH_LINK)

cold.ld puts the string literals of the COLD files into a section of their own in static RAM, left out of the file (its
name, .gint_bss, is one that fxsdk's objcopy drops). A literal holds no address, so what is in that section does not
depend on where anything else is: link once, deflate the section, link again with the packed bytes as cold_z[] (and
cold_len, cold_zlen), and check that the second link's section is the same bytes. The add-in inflates cold_z to cold_ram
(coldstr.c) before any of those files runs.

LATE files (cg100.cmake) are the same with a section and a stream of their own, .gint_late, late_z[], late_len, late_zlen and
late_ram: unpacked at the first use. objcopy does not know that name, so the section is taken out of the linked file here."""
import importlib.util, os, re, subprocess, sys, zlib
dfl, cmd = sys.argv[1], sys.argv[2:]
if '-o' not in cmd: sys.exit(subprocess.call(cmd))
out = cmd[cmd.index('-o') + 1]
gcc = next(c for c in cmd if os.path.basename(c).endswith('gcc'))
objcopy = gcc[:-3] + 'objcopy'
spec = importlib.util.spec_from_file_location('deflate', dfl)
sys.path.insert(0, os.path.dirname(dfl))
deflate = importlib.util.module_from_spec(spec); spec.loader.exec_module(deflate)

# V110G3D: the pattern *.ltrans.o takes the text of every link-time optimised file, gint's too; but gint's start compares
# strings (the OS's version, the calculator's model) before the add-in's constructors can unpack anything. The unit with
# _start in it (its .text.entry) keeps its text as it is. Its number comes from the map, and is kept for the next build
# (x.ltrans4.ltrans.o, or lto/ltrans0004.ltrans.o with -flto-incremental).
script = next((i for i, c in enumerate(cmd) if 'cold.ld' in c), None)
LTO = '*.ltrans.o(.rodata.str1.4 .rodata.*.str1.4)'
lto = script is not None and LTO in open('cold.ld').read()

def start_unit():
    m = re.search(r'^ \.text\.entry\s+0x\w+\s+0x\w+ \S*?(ltrans\d+)\.ltrans\.o', open(next(c for c in cmd if '-Map' in c).split('=')[-1].split(',')[-1]).read(), re.M)
    return m and m.group(1)

def keep(unit):
    ex = 'EXCLUDE_FILE(*%s.ltrans.o) ' % unit
    with open('cold_lto.ld', 'w') as f: f.write(open('cold.ld').read().replace(LTO, '*.ltrans.o(%s.rodata.str1.4 %s.rodata.*.str1.4)' % (ex, ex)))
    with open('cold_unit.txt', 'w') as f: f.write(unit)
    cmd[script] = re.sub(r'cold(_lto)?\.ld', 'cold_lto.ld', cmd[script])

late = script is not None and '.gint_late' in open('cold.ld').read()
PARTS = ['cold', 'late'] if late else ['cold']
SECTION = {'cold': '.gint_bss', 'late': '.gint_late'}

def link(raw, z):
    with open('cold_z.s', 'w') as f:
        f.write('    .section .rodata.cold_z\n')
        for p, n, d in zip(PARTS, raw, z):
            with open(p + '_z.bin', 'wb') as g: g.write(d)
            f.write('    .balign 4\n    .global _{0}_z, _{0}_len, _{0}_zlen\n_{0}_len: .long {1}\n_{0}_zlen: .long {2}\n'
                    '_{0}_z: .incbin "{0}_z.bin"\n    .balign 4\n'.format(p, n, len(d)))
    subprocess.check_call([gcc, '-c', 'cold_z.s', '-o', 'cold_z.o'])
    i = cmd.index('-o')
    r = subprocess.call(cmd[:i] + ['cold_z.o'] + cmd[i:])
    if r: sys.exit(r)
    for p in PARTS: subprocess.check_call([objcopy, '-O', 'binary', '-j', SECTION[p], out, p + '.bin'])
    return [open(p + '.bin', 'rb').read() for p in PARTS]

# (the first link has no room to spare when the add-in is near its 2 MiB: 4 bytes stand in for the packed text)
if lto: keep(open('cold_unit.txt').read() if os.path.exists('cold_unit.txt') else 'ltrans0')
raw = link([0] * len(PARTS), [b'\0' * 4] * len(PARTS))
if lto and start_unit() != open('cold_unit.txt').read():
    keep(start_unit())
    raw = link([0] * len(PARTS), [b'\0' * 4] * len(PARTS))
if lto and (start_unit() != open('cold_unit.txt').read() or b'UUUUUUUUUU' in raw[0] or b'810A\0' in raw[0]):
    os.remove(out)
    sys.exit("coldlink: gint's start reads text that is not unpacked yet")
z = [deflate.pack(r) for r in raw]
assert [zlib.decompress(d) for d in z] == raw
if link([len(r) for r in raw], z) != raw:
    os.remove(out)
    sys.exit('coldlink: the text moved between the two links')
if late: subprocess.check_call([objcopy, '--remove-section', '.gint_late', out])
for p, r, d in zip(PARTS, raw, z): print('coldlink: %d B of text kept as %d B%s' % (len(r), len(d), ', unpacked at its first use' if p == 'late' else ''))
