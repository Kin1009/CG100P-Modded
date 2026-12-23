#!/usr/bin/env python3
"""latetest: the science subjects' text is packed in the add-in and unpacked at its first use (src/coldstr.h), REPORT-imp2.md.
    tests/latetest.py [-v]
1. source    the three subjects are LATE in CMakeLists.txt; sci.c hands out a subject or a form only after late_text(); no
             other file reads their tables
2. build     cgos/build-cg: the unpacked text is static RAM and not in the file, and 15 KB of static RAM are left
3. emulator  the calculator's own build (cgos/CGOS.g3a) on Casio's OS in cgemu: the first use through HOME's search, and through
             Database without a search before; every frame is the simulator's, where the text is never packed. Without the
             emulator, the OS or the build these cases fail (v101emu.py says what it needs)"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
V = '-v' in sys.argv
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or V: print('ok  ' if ok else 'FAIL', name, info if not ok else '')
def read(p):
    try: return open(p, encoding='latin-1').read()
    except OSError: return ''
code = lambda s: re.sub(r'/\*.*?\*/|//[^\n]*', '', s, flags=re.S)

# --- 1. source
cm, sci = read('../CMakeLists.txt'), code(read('../src/sci.c'))
m = re.search(r'^\s*LATE (.*)$', cm, re.M)
late = m[1].split() if m else []
check('CMakeLists: the three subjects are LATE', late == ['sci_chem.c', 'sci_bio.c', 'sci_phys.c'], late)
own = re.search(r'NOT n MATCHES "\^\((boot\|main[^)]*)\)', cm)
check('CMakeLists: none of them is link-time optimised (its text would be unpacked at the start)', own and all(f[:-2] in own[1].split('|') for f in late))
for fn in ('sci_subject', 'sci_form'):
    b = re.search(r'\*%s\([^)]*\)\s*\{(.*)' % fn, sci)
    check('sci.c: %s() unpacks first' % fn, b and re.search(r'\*%s\([^)]*\)\s*\{\s*late_text\(\);' % fn, sci))
names = 'sci_chem|sci_bio|sci_phys|sci_rf_[fe]|sci_unc_[fe]|sci_rf'
who = [f for f in sorted(os.listdir('../src')) if f.endswith(('.c', '.inc')) and not f.startswith('sci_') and re.search(r'\b(%s)\b' % names, code(read('../src/' + f)))]
check('only sci.c reads the subjects\' tables', who == ['sci.c'], who)

# --- 2. build
mp = read('../build-cg/cgos.map')
at = {n: int(a, 16) for a, n in re.findall(r'^\s+0x0*([0-9a-f]+)\s+(_late_ram|_euram|_late_z)\b', mp, re.M)}
check('build: the unpacked text is static RAM, its packed bytes in the file', 0x08100000 < at.get('_late_ram', 0) < at.get('_euram', 0) and at.get('_late_z', 0) < 0x08000000, at)
check('build: 15 KB of static RAM are left', 0 < at.get('_euram', 0) <= 0x08180000 - 15 * 1024, hex(at.get('_euram', 0)))
elf = '../build-cg/cgos'
b = open(elf, 'rb').read() if os.path.exists(elf) else b''
check('build: the section is out of the linked file', b and b'.gint_late\0' not in b)

# --- 3. emulator
import v101emu as E
LET = dict(zip('ABCDEFGHIJKLMNOPQRSTUVWXYZ', 'XTT FRAC SQRT POW SQUARE EXP COMMA SIN COS TAN LPAR RPAR 7 8 9 4 5 6 MUL DIV 1 2 3 PLUS MINUS 0'.split()))
word = lambda w: [LET[c] for c in w]
# name: the keys to each frame
RUNS = {
    'search': [('TITRATION in the search', ['CATALOG'] + word('TITRATION')), ('its form', ['EXE'])],
    'search-bio': [('MITOTIC in the search', ['CATALOG'] + word('MITOTIC')), ('its form', ['EXE'])],
    'database': [('the subjects', ['SQRT', 'DOWN', 'DOWN', 'DOWN', 'DOWN']), ('Chemistry', ['OK']), ('its first topic', ['OK']), ('its first form', ['OK'])],
    'database-bio': [('Biology lit', ['SQRT', 'DOWN', 'DOWN', 'DOWN', 'DOWN', 'DOWN']), ('Biology', ['OK']), ('its first topic', ['OK'])],
}
SIMENV = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
def ppm(keys):
    from PIL import Image
    import io
    return Image.open(io.BytesIO(subprocess.run(['../sim/build/sim'] + keys, capture_output=True, env=dict(SIMENV, SIM_APP='os')).stdout)).convert('RGB')
def frames(name):
    steps, keys = [], []
    for i, (_, k) in enumerate(RUNS[name]):
        for q in k: steps += [q, 'wait=250']
        steps += ['wait=1200', 'shot=' + E.shot('late-%s-%d' % (name, i))]
    E.drv('load=' + st, *steps)
if E.missing() or not os.path.exists(E.NORMAL):
    for n in RUNS:
        for w, _ in RUNS[n]: check('emulator: %s: %s' % (n, w), False, 'not here: %s' % (E.missing() or E.NORMAL))
else:
    from PIL import Image, ImageChops
    E.build()
    os.makedirs(os.path.join(E.WORK, 'shots'), exist_ok=True)
    st = E.installed(E.NORMAL, 'late', E.TOUR_START_OFF)
    with ThreadPoolExecutor(4) as ex: list(ex.map(frames, RUNS))
    for n in RUNS:
        keys = []
        for i, (w, k) in enumerate(RUNS[n]):
            keys += k
            p = E.shot('late-%s-%d' % (n, i))
            a = Image.open(p).convert('RGB') if os.path.exists(p) else None
            s = ppm(keys)       # (the driver's picture starts 4 rows above the simulator's; 5 bits a colour on both)
            five = lambda im: im.point(lambda q: q >> 3).crop((33, 38, 350, 196) if 'search' in w else (0, 0, 384, 212))      # (HOME's cells behind the box are a setting's)
            box = ImageChops.difference(five(a.crop((0, 4, 384, 216))), five(s.crop((0, 0, 384, 212)))).getbbox() if a and a.size == s.size == (384, 216) else 'no frame'
            check('emulator: %s: %s' % (n, w), box is None, box)
print('passed %d of %d' % (passed, total))
