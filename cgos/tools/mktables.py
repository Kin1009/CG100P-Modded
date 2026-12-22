#!/usr/bin/env python3
"""V110G3D: the tables of texts that the calculator's build keeps deflated (src/tables.h).

  mktables.py CC OUT.h      CC: the calculator's compiler (sh-elf-gcc)

Each table is compiled as it is written, linked alone at two addresses, and the words that differ are its
pointers. Run by CMake (cgos/CMakeLists.txt) whenever a table changes, so nothing here is committed."""
import os, struct, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import deflate

SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src')
TABLES = [
    ('EQX', '#include "x_eqx_tab.h"\neqx_tab_t const tab_root = { forms, sforms };'),
    ('FORMULA', '#include "x_formula_tab.h"\nxf_tab_t const tab_root = { xf_forms, (void const *)taught, notes, descs, ap_f, gp_f };'),
    ('CATALOG', '#include "catalog_tab.h"\nvoid const *const tab_root = screens;'),
    ('NOTES', '#include "x_statnotes_tab.h"\nvoid const *const tab_root = tpl;'),
]
LD = 'SECTIONS { .all %s : { KEEP(*(.rodata.tab_root)) KEEP(*(.data.rel.ro* .rodata* .data*)) } /DISCARD/ : { *(*) } }'

def image(cc, d, name, text, base):
    c, ld, elf, out = (os.path.join(d, name + e) for e in ('.c', '.ld', '.elf', '.bin'))
    open(c, 'w').write(text + '\n')
    open(ld, 'w').write(LD % base)
    subprocess.check_call([cc, '-std=gnu11', '-m4-nofpu', '-mb', '-O2', '-fno-lto', '-fdata-sections', '-DMKTABLES', '-w', '-I', SRC,
                           '-nostdlib', '-T', ld, '-Wl,-O2', '-Wl,--build-id=none', '-Wl,-e,0', '-o', elf, c])
    subprocess.check_call([cc[:-3] + 'objcopy', '-O', 'binary', elf, out])
    return open(out, 'rb').read()

def pack(cc, d, name, text):
    a, b = image(cc, d, name, text, '0x10000'), image(cc, d, name, text, '0x20000')
    assert len(a) == len(b) < 65536
    a = bytearray(a + bytes(-len(a) & 3))
    b = b + bytes(-len(b) & 3)
    gap, delta, at, to = [], [], 0, 0
    for i in range(0, len(a), 4):
        p, q = struct.unpack_from('>I', a, i)[0], struct.unpack_from('>I', b, i)[0]
        if p == q:
            continue
        assert q - p == 0x10000 and 0x10000 <= p < 0x10000 + len(a), (name, i)
        g = i // 4 - at
        gap.append(g)
        delta.append((p - 0x10000 - to) & 0xffff)
        at, to = i // 4, p - 0x10000
        a[i:i + 4] = bytes(4)
    n = len(gap)
    head = struct.pack('>H', n) + bytes(x >> 8 for x in gap) + bytes(x & 255 for x in gap) + bytes(x >> 8 for x in delta) + bytes(x & 255 for x in delta)
    raw = head + bytes(-len(head) & 3) + bytes(a)
    z = deflate.pack(raw)
    print('mktables: %s %d bytes, %d pointers: %d packed' % (name, len(a), n, len(z)))
    return raw, z

def main():
    cc, out = sys.argv[1:3]
    with tempfile.TemporaryDirectory() as d:
        t = [pack(cc, d, n, s) for n, s in TABLES]
    s = '/* made by cgos/tools/mktables.py */\n'
    for (n, _), (raw, z) in zip(TABLES, t):
        s += 'static uint8_t const tab_%s[%d] = {%s};\n' % (n.lower(), len(z), ','.join(map(str, z)))
    s += 'static uint8_t const *const tables_z[] = { %s };\n' % ', '.join('tab_' + n.lower() for n, _ in TABLES)
    s += 'static uint16_t const tables_len[] = { %s };\n' % ', '.join(str(len(z)) for _, z in t)
    s += 'static uint32_t const tables_raw[] = { %s };\n' % ', '.join(str(len(r)) for r, _ in t)
    open(out, 'w').write(s)

main()
