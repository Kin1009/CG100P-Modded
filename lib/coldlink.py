#!/usr/bin/env python3
"""V110FIN: the link of an add-in with COLD files (cg100.cmake): their text (string literals) is kept deflated.
    coldlink.py DEFLATE.PY  LINK COMMAND...        (CMake's RULE_LAUNCH_LINK)

cold.ld puts the string literals of the COLD files into a section of their own in static RAM, left out of the file (its
name, .gint_bss, is one that fxsdk's objcopy drops). A literal holds no address, so what is in that section does not
depend on where anything else is: link once, deflate the section, link again with the packed bytes as cold_z[] (and
cold_len, cold_zlen), and check that the second link's section is the same bytes. The add-in inflates cold_z to cold_ram
(coldstr.c) before any of those files runs."""
import importlib.util, os, subprocess, sys, zlib
dfl, cmd = sys.argv[1], sys.argv[2:]
if '-o' not in cmd: sys.exit(subprocess.call(cmd))
out = cmd[cmd.index('-o') + 1]
gcc = next(c for c in cmd if os.path.basename(c).endswith('gcc'))
objcopy = gcc[:-3] + 'objcopy'
spec = importlib.util.spec_from_file_location('deflate', dfl)
sys.path.insert(0, os.path.dirname(dfl))
deflate = importlib.util.module_from_spec(spec); spec.loader.exec_module(deflate)

def link(raw, z):
    with open('cold_z.bin', 'wb') as f: f.write(z)
    with open('cold_z.s', 'w') as f:
        f.write('    .section .rodata.cold_z\n    .balign 4\n    .global _cold_z, _cold_len, _cold_zlen\n'
                '_cold_len: .long %d\n_cold_zlen: .long %d\n_cold_z: .incbin "cold_z.bin"\n    .balign 4\n' % (raw, len(z)))
    subprocess.check_call([gcc, '-c', 'cold_z.s', '-o', 'cold_z.o'])
    i = cmd.index('-o')
    r = subprocess.call(cmd[:i] + ['cold_z.o'] + cmd[i:])
    if r: sys.exit(r)
    subprocess.check_call([objcopy, '-O', 'binary', '-j', '.gint_bss', out, 'cold.bin'])
    return open('cold.bin', 'rb').read()

# (the first link has no room to spare when the add-in is near its 2 MiB: 4 bytes stand in for the packed text)
raw = link(0, b'\0' * 4)
z = deflate.pack(raw)
assert zlib.decompress(z) == raw
if link(len(raw), z) != raw:
    os.remove(out)
    sys.exit('coldlink: the text moved between the two links')
print('coldlink: %d B of text kept as %d B' % (len(raw), len(z)))
