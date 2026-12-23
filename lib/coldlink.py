#!/usr/bin/env python3
"""V110FIN: the link of an add-in with COLD files (cg100.cmake): their text (string literals) is kept deflated.
    coldlink.py DEFLATE.PY  LINK COMMAND...        (CMake's RULE_LAUNCH_LINK)

cold.ld puts the string literals of the COLD files into a section of their own in static RAM, left out of the file (its
name, .gint_bss, is one that fxsdk's objcopy drops). A literal holds no address, so what is in that section does not
depend on where anything else is: link once, deflate the section, link again with the packed bytes as cold_z[] (and
cold_len, cold_zlen), and check that the second link's section is the same bytes. The add-in inflates cold_z to cold_ram
(coldstr.c) before any of those files runs.

The LATE packs (cg100.cmake) are the same with all the constants of some files, tables too, each unpacked when the add-in
asks for it. Tables do hold addresses (of functions, of other tables): nothing in front of the packed bytes moves when
those get their real length, for they are the last of .rodata, and the check of the second link covers them.
Those that SHARE names are linked to the same address, each in a section of its own (.late_name). Once their bytes are packed
the sections come out of the ELF file (fxsdk's objcopy drops only .bss and .gint_bss by itself)."""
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
# _start in it (its .text.entry) keeps its text as it is. Its number comes from the map, and is kept for the next build.
script = next((i for i, c in enumerate(cmd) if 'cold.ld' in c), None)
LTO = '*.ltrans.o(.rodata.str1.4 .rodata.*.str1.4)'
lto = script is not None and LTO in open('cold.ld').read()

def start_unit():
    m = re.search(r'^ \.text\.entry\s+0x\w+\s+0x\w+ \S*?\.(ltrans\d+)\.ltrans\.o', open(next(c for c in cmd if '-Map' in c).split('=')[-1].split(',')[-1]).read(), re.M)
    return m and m.group(1)

def keep(unit):
    ex = 'EXCLUDE_FILE(*.%s.ltrans.o) ' % unit
    with open('cold_lto.ld', 'w') as f: f.write(open('cold.ld').read().replace(LTO, '*.ltrans.o(%s.rodata.str1.4 %s.rodata.*.str1.4)' % (ex, ex)))
    with open('cold_unit.txt', 'w') as f: f.write(unit)
    cmd[script] = re.sub(r'cold(_lto)?\.ld', 'cold_lto.ld', cmd[script])

def syms():
    """the packs of .gint_bss in the linked add-in: [(name, start, end)] from cold_ram, cold text first"""
    v = dict((n, int(a, 16)) for a, _, n in (l.split() for l in subprocess.check_output([gcc[:-3] + 'nm', out], text=True).splitlines() if len(l.split()) == 3))
    late = sorted((v[n], v[n[:-3] + 'end'], n[6:-4]) for n in v if n.startswith('_late_') and n.endswith('_ram') and n[6:-4] not in share)
    return [('', 0, late[0][0] - v['_cold_ram'] if late else None)] + [(n, a - v['_cold_ram'], b - v['_cold_ram']) for a, b, n in late]

def link(z):
    """z: {name: (length, packed bytes)}, '' the cold text; returns {name: bytes} as linked"""
    a = ['    .section .rodata.cold_z', '    .balign 4', '    .global _cold_z, _cold_len, _cold_zlen',
         '_cold_len: .long %d' % z[''][0], '_cold_zlen: .long %d' % len(z[''][1])]
    # each pack's late_t (coldstr.h), before anything whose length changes: tables may hold their addresses
    for n, (raw, packed) in z.items():
        if n: a += ['    .global _late_' + n, '_late_{0}: .long _late_{0}_ram, _late_{0}_done, {1}, {2}, {3}, _late_{0}_z'.format(n, raw, len(packed), int(n in share))]
    for n, (_, packed) in z.items():
        with open('cold_z%s.bin' % n, 'wb') as f: f.write(packed)
        a += ['%s: .incbin "cold_z%s.bin"' % ('_late_%s_z' % n if n else '_cold_z', n), '    .balign 4']
    a += ['    .section .bss', '    .balign 4'] + ['_late_%s_done: .space 4' % n for n in z if n]
    with open('cold_z.s', 'w') as f: f.write('\n'.join(a) + '\n')
    subprocess.check_call([gcc, '-c', 'cold_z.s', '-o', 'cold_z.o'])
    i = cmd.index('-o')
    r = subprocess.call(cmd[:i] + ['cold_z.o'] + cmd[i:])
    if r: sys.exit(r)
    subprocess.check_call([objcopy, '-O', 'binary', '-j', '.gint_bss', out, 'cold.bin'])
    b = open('cold.bin', 'rb').read()
    r = {n: b[x:y] for n, x, y in syms()}
    for n in share:
        subprocess.check_call([objcopy, '-O', 'binary', '-j', '.late_' + n, out, 'cold.bin'])
        r[n] = open('cold.bin', 'rb').read()
    return r

# (the first link has no room to spare when the add-in is near its 2 MiB: 4 bytes stand in for the packed text)
if lto: keep(open('cold_unit.txt').read() if os.path.exists('cold_unit.txt') else 'ltrans0')
late = re.findall(r'_late_(\w+)_ram = ', open('cold.ld').read())
share = re.findall(r'^\s*\.late_(\w+) \{', open('cold.ld').read(), re.M)
empty = {n: (0, b'\0' * 4) for n in [''] + late}
raw = link(empty)
if lto and start_unit() != open('cold_unit.txt').read():
    keep(start_unit())
    raw = link(empty)
if lto and (start_unit() != open('cold_unit.txt').read() or b'UUUUUUUUUU' in raw[''] or b'810A\0' in raw['']):
    os.remove(out)
    sys.exit("coldlink: gint's start reads text that is not unpacked yet")
z = {n: (len(b), deflate.pack(b)) for n, b in raw.items()}
for n, (_, packed) in z.items(): assert zlib.decompress(packed) == raw[n]
if link(z) != raw:
    os.remove(out)
    sys.exit('coldlink: the text or the tables moved between the two links')
if share: subprocess.check_call([objcopy] + [a for n in share for a in ('-R', '.late_' + n)] + [out])
for n, (size, packed) in z.items(): print('coldlink: %s, %d B kept as %d B' % ((n or 'text') + (' (shared)' if n in share else ''), size, len(packed)))
