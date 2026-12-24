#!/usr/bin/env python3
"""latetest: the text of the forms, the search and the sciences is packed in the add-in and unpacked after the first screen, or at
its first use when that comes sooner (src/coldstr.h), REPORT-imp2.md.
    tests/latetest.py [-v]
1. source    the files that are LATE in CMakeLists.txt; every function of theirs that another file calls says late_text() first
             (the simulator's objects tell which those are); no other file reads their tables
2. build     cgos/build-cg: the unpacked text is past the largest image and not in the file, 15 KB of static RAM are left,
             the loader copies the add-in to RAM, and the packed text is as large as a picture (offfx.c puts one there)
3. emulator  the calculator's own build (cgos/CGOS.g3a) on Casio's OS in cgemu: the first use through HOME's search, through
             Database without a search before, and with the keys pressed at once after the start (nothing unpacked by then);
             every frame is the simulator's, where the text is never packed. Without the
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
m = re.search(r'^\s*LATE (.*?)^\s*SOURCES', cm, re.M | re.S)
late = re.sub(r'#[^\n]*', '', m[1]).split() if m else []
CS = re.search(r'set\(CGOS_CS (cs_[^)]*)\)', cm)         # Computer Science's topics, in the builds that have them
PY = 'qstr objstr compile runtime objtype obj argcheck lexer bc'.split()        # the two Pythons'
check('CMakeLists: the forms, the search, the sciences, Computer Science and Python are LATE', late == [f + '.c' for f in 'catalog x_solve x_eqx x_formula x_mech x_alg sci sci_mr sci_chem sci_bio sci_phys cs x_basen'.split()] + ['${CGOS_CS}'] + [f + '.c' for f in PY], late)
late = [f for f in late if f[:-2] not in PY and f[0] != '$'] + (CS[1].split() if CS else [])
check('... and all of its files', sorted(f for f in late if f.startswith('cs_')) == sorted(f for f in os.listdir('../src') if re.fullmatch(r'cs_\w+\.c', f)), late)
pyr = code(read('../src/py_run.c'))
check('py_run.c: Python starts, and a script is looked at, after late_text()', re.search(r'bool start\(void\) \{ late_text\(\);', pyr) and re.search(r'late_text\(\);\s*bool ok = plus \? mpy129_syntax_ok', pyr))
own = re.search(r'NOT n MATCHES "\^\((boot\|main[^)]*)\)', cm)
check('CMakeLists: none of them is link-time optimised (its text would be unpacked at the start)', own and all(f[:-2] in own[1].split('|') for f in late))
# what the other files take from these, by the simulator's objects (calculator-only main.c takes nothing: its source is looked at)
OBJ = '../sim/build/obj/'
def nm(o, *a): return [l.split() for l in subprocess.run(['nm', *a, OBJ + o], capture_output=True, text=True).stdout.splitlines()]
lf = [f[:-2] for f in late]
given = {l[2]: (f, l[1]) for f in lf for l in nm(f + '.o', '-g') if len(l) == 3}
used = {l[-1] for o in sorted(os.listdir(OBJ)) if o.endswith('.o') and o[:-2] not in lf + ['sim'] for l in nm(o, '-u')}
taken = {n: given[n] for n in used if n in given}
funcs, data = sorted(n for n in taken if taken[n][1] == 'T'), sorted(n for n in taken if taken[n][1] != 'T')
# they use no text of these files themselves: cat_hint_find reads a name through cat_token_text only, sci_subjects counts
# (cs_harness: tests only, the simulator's)
FREE = ['cat_hint_find', 'cs_harness', 'sci_subjects']
src = {f: code(read('../src/%s.c' % f)) for f in lf}
bare = [n for n in funcs if n not in FREE and not re.search(r'^(?!static)[a-z][^\n;=]*[ *]%s\([^;{]*\)\s*\{\s*late_text\(\);' % n, src[taken[n][0]], re.M)]
check('every function of theirs that another file calls says late_text() first (%d of them)' % (len(funcs) - len(FREE)), len(funcs) > 30 and not bare, bare)
check('those that do not are there and are small', all(n in funcs for n in FREE), funcs)
# (flags, numbers and hooks, and Computer Science's number tools, whose address Base-N hands to cs_popup(); a table of names would be read with no late_text() before it)
HOOKS = 'catalog_area_pick catalog_behind catalog_fields catalog_go_home catalog_home catalog_home_calc catalog_home_exit catalog_solid_edge catalog_solve_home cs_basen xq_draw_e xq_home'.split()
check('no other file reads a table of theirs', data == HOOKS, data)
for f in ('main.c', 'packed_assets.c'):
    t = code(read('../src/' + f))
    check('%s, which is not in the simulator, takes nothing from them' % f, t and not [n for n in given if re.search(r'\b%s\b' % n, t) and n not in ('main',)], [n for n in given if re.search(r'\b%s\b' % n, t)])
for fn in ('sci_subject', 'sci_form'):
    check('sci.c: %s() unpacks first' % fn, re.search(r'\*%s\([^)]*\)\s*\{\s*late_text\(\);' % fn, sci))
kw = code(read('../src/keywait.c'))
check('keywait.c: a piece at a time while no key is down', re.search(r'if\(k == -1 && !late_done\) \{ late_step\(\); continue; \}', kw))

# --- 2. build
mp = read('../build-cg/cgos.map')
at = {n if n in ('_late_ram', '_euram') else n.strip('_'): int(a, 16) for a, n in re.findall(r'^\s+0x0*([0-9a-f]+)\s+(_late_ram|_euram|_?cold_z|_?late_z|_?late_piece)\b', mp, re.M)}
check('build: the unpacked text is past the largest image, its packed bytes in the file', at.get('_late_ram') == 0x00680000 and 0x00300000 < at.get('late_z', 0) < 0x00670000, at)
g = os.path.getsize('../CGOS.g3a') if os.path.exists('../CGOS.g3a') else 0
check('build: the loader copies the add-in to RAM (%d B of code, %d at most)' % (g - 0x7000, 0x370000), 0 < g - 0x7000 <= 0x370000)
check('build: 15 KB of static RAM are left', 0 < at.get('_euram', 0) <= 0x08180000 - 15 * 1024, hex(at.get('_euram', 0)))
check('build: the packed text has room for the first picture of the power-off once it is unpacked (coldstr.c)', at.get('late_piece', 0) - at.get('cold_z', 1 << 30) >= 396 * 224 * 2 + 64, at)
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
    # a form of every file, from a start with nothing unpacked: the keys come while the text still is
    'at once: question': [('PULLEY typed at once in the search', ['CATALOG'] + word('PULLEY')), ('its form', ['EXE'])],
    'at once: search': [('MASS typed at once in the search', ['CATALOG'] + word('MASS')), ('the first found', ['EXE'])],
    'at once: calculate': [('1+2 typed at once', ['1', '1', 'PLUS', '2', 'EXE'])],
    'database-bio': [('Biology lit', ['SQRT', 'DOWN', 'DOWN', 'DOWN', 'DOWN', 'DOWN']), ('Biology', ['OK']), ('its first topic', ['OK'])],
    # (its list of topics is longer in the simulator, which has them all: CMakeLists.txt, CG_CS)
    'database-cs': [('Computer Science: the number tools', ['SQRT', 'UP', 'OK', 'OK']), ('its first form', ['OK']), ('its example', ['TOOLS', 'OK']), ('the result', ['UP', 'OK'])],
}
START = 450        # ms from the loader's EXE to the first key: HOME has just come up
SIMENV = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
def ppm(keys):
    from PIL import Image
    import io
    return Image.open(io.BytesIO(subprocess.run(['../sim/build/sim'] + keys, capture_output=True, env=dict(SIMENV, SIM_APP='os')).stdout)).convert('RGB')
def frames(name):
    # ('at once': CG100+ left and started again from the loader's list, the first key as soon as HOME is there)
    steps = ['HOME', 'wait=300', 'TOOLS', 'wait=500', 'OK', 'wait=3000', 'press=EXE', 'wait=%d' % START] if name.startswith('at once') else []
    for i, (_, k) in enumerate(RUNS[name]):
        for q in k: steps += ['press=' + q, 'wait=80'] if name.startswith('at once') else [q, 'wait=250']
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
            five = lambda im: im.point(lambda q: q >> 3).crop((33, 38, 350, 196) if 'search' in w else (0, 0, 384, 66 if 'calculate' in n else 212))      # (HOME's cells behind the box are a setting's; Calculate's cursor blinks)
            box = ImageChops.difference(five(a.crop((0, 4, 384, 216))), five(s.crop((0, 0, 384, 212)))).getbbox() if a and a.size == s.size == (384, 216) else 'no frame'
            check('emulator: %s: %s' % (n, w), box is None, box)
print('passed %d of %d' % (passed, total))
