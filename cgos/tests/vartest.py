#!/usr/bin/env python3
"""The shared variable store (vars.c) and the VARIABLE menu's filled rows.
    vartest.py [-v]          -v: side-by-side sheets in conform/var

1. Screens: CG100P.VAR files are written here (the documented format), loaded
   by the simulator (SIM_STORE) and the VARIABLE menu is compared with screens
   taken from the real OS 02.20 holding the same variables (tests/varref/;
   the popup's inside only: what is behind it differs).
2. Round trips: values stored with keys are saved when the app is left and are
   there after a fresh start; a file with every kind of variable comes back
   unchanged through a load and a save.
3. Damaged files (short, wrong magic, bad checksum, bad records, noise) are
   ignored: the simulator runs on and the menu shows an empty store."""
import io, math, os, random, shutil, struct, subprocess, sys, tempfile, zlib
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from conform import cursor_mask
os.chdir(os.path.dirname(os.path.abspath(__file__)))
SHEET = '-v' in sys.argv
ALPHA, LIST, VCT, MAT, FN, META = range(1, 7)
FILE = 'CG100P.VAR'
ANS = 26

# ---- the file format (little endian here, as the simulator is) ----
def rec(tag, idx, data):
    return struct.pack('<BBI', tag, idx, len(data)) + data

def alpha(i, v, terms=()):
    d = struct.pack('<ddBB', v, 0.0, 1 if terms else 0, len(terms))
    for p, q, s, pi in terms:
        d += struct.pack('<qqib', p, q, s, pi)
    return rec(ALPHA, i, d)

def lst(n, vals, sub=b'', file=0):
    return rec(LIST, file * 27 + n, struct.pack('<H18s', len(vals), sub) + struct.pack('<%dd' % len(vals), *vals))

def matrix(tag, m, rows):
    flat = [x for r in rows for x in r]
    return rec(tag, m, struct.pack('<HH', len(rows), len(rows[0])) + struct.pack('<%dd' % len(flat), *flat))

# an expression: a list of items; an item is a Casio code or ('pow', expr)
def pack(e, small=False):
    out = struct.pack('>H', len(e) | (0x8000 if small else 0))
    for it in e:
        if isinstance(it, tuple):
            kind = {'frac': 1, 'sqrt': 2, 'pow': 3}[it[0]]
            slots = it[1:]
            out += struct.pack('>BH', kind | ((1 << len(slots)) - 1) << 4, 0)
            for s in slots:
                out += pack(s, small or it[0] == 'pow')
        else:
            out += struct.pack('>BH', 0, it)
    return out

def chars(s):
    return [ord(c) for c in s]

def fn(f, expr, typ=0, on=True, second=None, rel=0, style=0, colour=1):
    a, b = pack(expr), pack(second) if second else b''
    return rec(FN, f, struct.pack('<6BHH', typ, rel, style, colour, on, 0, len(a), len(b)) + a + b)

def varfile(records, version=1):
    body = b''.join(records)
    return b'CGVR' + struct.pack('<HHII', version, 16, len(body), zlib.adler32(body)) + body

def parse(data):
    assert data[:4] == b'CGVR'
    version, head, size, sum_ = struct.unpack('<HHII', data[4:16])
    body = data[head:head + size]
    assert len(body) == size and zlib.adler32(body) == sum_, 'bad file written'
    out, at = {}, 0
    while at < len(body):
        tag, idx, n = struct.unpack('<BBI', body[at:at + 6])
        out[tag, idx] = body[at + 6:at + 6 + n]
        at += 6 + n
    return out

# ---- the simulator ----
def sim(keys, store=None, app=None):
    env = dict(os.environ, SIM_VANILLA='1')
    env.pop('SIM_STORE', None)
    if store: env['SIM_STORE'] = store
    if app: env['SIM_APP'] = app
    r = subprocess.run(['sim/sim'] + keys.split(), capture_output=True, env=env, timeout=30)
    if r.returncode or not r.stdout:
        raise RuntimeError('sim failed %s %s' % (r.returncode, r.stderr[-300:]))
    return Image.open(io.BytesIO(r.stdout)).convert('RGB')

def q(im):
    a = np.asarray(im.convert('RGB'), int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)

def differ(want, got, name, box=(31, 39, 354, 196)):
    d = (q(want) != q(got)).any(axis=2)
    if box:
        m = np.zeros_like(d)
        m[box[1]:box[3], box[0]:box[2]] = True
        d &= m
    n = int(d.sum())
    if n and SHEET:
        s = Image.new('RGB', (384 * 3 + 8, 216), (90, 90, 90))
        s.paste(want, (0, 0)); s.paste(got, (388, 0))
        red = np.zeros((216, 384, 3), np.uint8); red[d] = (255, 0, 0)
        s.paste(Image.fromarray(red), (776, 0))
        os.makedirs('conform/var', exist_ok=True)
        s.save('conform/var/%s.png' % name)
    return n

good = total = 0
def check(name, ok, why=''):
    global good, total
    total += 1
    if ok: good += 1
    else: print('FAIL %-34s %s' % (name, why))

class Store:
    def __init__(self, records=None, raw=None):
        self.records, self.raw = records, raw
    def __enter__(self):
        self.dir = tempfile.mkdtemp(prefix='vartest')
        if self.records is not None: self.raw = varfile(self.records)
        if self.raw is not None:
            open(os.path.join(self.dir, FILE), 'wb').write(self.raw)
        return self
    def __exit__(self, *a):
        shutil.rmtree(self.dir)
    def read(self):
        p = os.path.join(self.dir, FILE)
        return open(p, 'rb').read() if os.path.exists(p) else None

def values(d):
    return [alpha(ord(k) - 65, v) for k, v in d.items()]

# ---- 1. the filled menu against the real OS ----
OPEN = '1 AC VARIABLE '
sub = {'alpha': 'OK', 'fn': 'DOWN OK', 'vct': 'DOWN DOWN OK', 'mat': 'DOWN DOWN DOWN OK',
       'list': 'DOWN DOWN DOWN DOWN OK'}
def downs(n): return ' DOWN' * n

BIG = 6.3668123e33
screens = [
    ('alpha_big', 'alpha', 0, values(dict(A=2345678, B=-12345678, C=-1234567, D=12345.6789, E=1234567.89))),
    ('alpha_mid', 'alpha', 9, values(dict(F=-1234567890123, G=-0.000015, H=100000000, I=-0.33333333333, J=0.01))),
    ('alpha_small', 'alpha', 11, values(dict(H=100000000, I=-0.33333333333, J=0.01, K=0.001, L=1234567.5))),
    ('alpha_dec', 'alpha', 0, values(dict(A=999999999, B=123456, C=0.0123456789, D=0.00123456789, E=BIG))),
    ('alpha_first', 'alpha', 0, values(dict(A=1 / 3, B=-2.5, C=1234567890123, D=math.sqrt(2), E=BIG))),
    ('alpha_letters', 'alpha', 11, values(dict(H=9999999999, I=12345678901, J=0, K=123456789, L=0))),
    ('mat_long', 'mat', 0, [matrix(MAT, 0, [[123456789, 1 / 3], [-2.5, 7]])]),
    ('mat_formats', 'mat', 5, [matrix(MAT, i + 1, [[v]]) for i, v in
                               enumerate([-123456789, -1 / 3, 0.000012345, 1234567, -99999.5])]),
    ('vct_one', 'vct', 0, [matrix(VCT, 0, [[-2.5]])]),
    ('fn_three', 'fn', 0, [fn(0, [0x90, ('pow', chars('2'))] + chars('-2') + [0x90] + chars('-3')),
                           fn(1, [0xF000, 0x90, ord(')')]),
                           fn(2, chars('2') + [0x90] + chars('+1'))]),
    ('fn_templates', 'fn', 5, [fn(0, [0x90, ('pow', chars('2'))] + chars('-2') + [0x90] + chars('-3')),
                               fn(1, [0xF000, 0x90, ord(')')]),
                               fn(2, chars('2') + [0x90] + chars('+1')),
                               fn(3, [('frac', [0x90] + chars('+1'), chars('2'))]),
                               fn(4, [('sqrt', [0x90]), ord('+'), 0x90, ('pow', chars('3'))]),
                               fn(5, [ord('e'), ('pow', [0x90]), ord('-'), ('frac', chars('1'), [0x90])])]),
    ('list_three', 'list', 0, [lst(0, [1, 2, 3, 4, 5, 6, 7, 8]), lst(1, [2, 4, 5, 4, 5, 7, 8, 9]),
                               lst(2, [3, 5, 7, 9])]),
    ('list_end', 'list', 26, []),
]
for name, kind, sel, records in screens:
    keys = OPEN + sub[kind] + (' UP' if sel == 26 else downs(sel))
    with Store(records) as s:
        n = differ(Image.open('varref/%s.png' % name), sim(keys, s.dir), name)
    check('screen ' + name, n == 0, '%d pixels' % n)

# ---- 2. round trips ----
# stored with keys, saved on HOME, shown after a fresh start
with Store() as s:
    sim('1 AC DOT 5 SHIFT XTT ALPHA XTT EXE 2 SHIFT XTT ALPHA FRAC EXE HOME', s.dir)
    data = s.read()
    check('keys: file written on leaving', data is not None)
    if data:
        r = parse(data)
        a, b = struct.unpack('<d', r[ALPHA, 0][:8])[0], struct.unpack('<d', r[ALPHA, 1][:8])[0]
        check('keys: A and B in the file', (a, b) == (0.5, 2.0), repr((a, b)))
        check('keys: Ans in the file', struct.unpack('<d', r[ALPHA, 28][:8])[0] == 2.0)
        # (HIST1: the history comes back too, and AC on an empty line with history asks "Delete All?": no AC here)
        shown = sim(OPEN.replace(' AC', '') + 'OK', s.dir)
        with Store(values(dict(A=0.5, B=2)) + [alpha(28, 2)]) as t:
            n = differ(shown, sim(OPEN + 'OK', t.dir), 'reload')
        check('keys: shown after a fresh start', n == 0, '%d pixels' % n)
        with Store() as t:
            n = differ(shown, sim(OPEN + 'OK', t.dir), 'empty', None)
        check('keys: not shown without the file', n > 0)
with Store() as s:
    sim('1 AC 5 SHIFT XTT ALPHA XTT EXE', s.dir)
    check('keys: nothing written while in the app', s.read() is None)
with Store() as s:
    sim('1 AC HOME', s.dir)
    check('nothing changed: nothing written', s.read() is None)

# every kind of variable, through a load and a save
every = [alpha(0, 1.5, [(3, 2, 1, 0)]), alpha(25, -4.25), alpha(26, 2.0), alpha(27, 3.0),
         alpha(28, math.sqrt(2) * math.pi, [(1, 1, 2, 1)]), alpha(29, 7.0),
         rec(META, 0, bytes([1, 2])),
         lst(0, [i * 1.5 for i in range(999)], b'SCORE'), lst(25, [-1.0], file=5), lst(3, [], b'EMPTY', file=2),
         lst(ANS, [4.0, 5.0]),
         matrix(MAT, 0, [[1, 2, 3], [4, 5, 6]]), matrix(MAT, ANS, [[9]]),
         matrix(MAT, 1, [[float(r * 40 + c) for c in range(40)] for r in range(40)]),
         matrix(VCT, 2, [[1], [2], [3]]), matrix(VCT, ANS, [[1, 2, 3]]),
         fn(0, [0x90, ('pow', chars('2'))]), fn(7, chars('1+') + [('frac', chars('1'), [0x90])], rel=2, style=3, colour=4, on=False),
         fn(19, chars('3'), typ=2, second=[('sqrt', [0x90])])]
with Store(every) as s:
    before = parse(s.read())
    # storing in C changes the file, so the whole store is written out again
    sim('1 AC 8 SHIFT XTT ALPHA SQRT EXE HOME', s.dir)
    after = parse(s.read())
    changed = {(ALPHA, 2), (ALPHA, 28), (7, 0)}     # (7, 0): Calculate's history (HIST1), a line longer each time
    missing = [k for k in before if k not in after]
    check('every kind: no record lost', not missing, str(missing))
    wrong = [k for k in before if k in after and k not in changed and after[k] != before[k]]
    check('every kind: records unchanged', not wrong, str(wrong))
    check('every kind: C stored', (ALPHA, 2) in after and struct.unpack('<d', after[ALPHA, 2][:8])[0] == 8.0)
    # a second load and save of what the C code wrote
    sim('1 AC 9 SHIFT XTT ALPHA SQRT EXE HOME', s.dir)
    again = parse(s.read())
    wrong = [k for k in after if k not in changed and again.get(k) != after[k]]
    check('every kind: stable over a second save', not wrong, str(wrong))

# a later version's file with an unknown record: the rest is read
with Store(raw=varfile([rec(99, 0, b'new stuff'), alpha(0, 42)], version=2)) as s:
    with Store(values(dict(A=42))) as t:
        n = differ(sim(OPEN + 'OK', s.dir), sim(OPEN + 'OK', t.dir), 'version2')
    check('later version: known records read', n == 0, '%d pixels' % n)

# ---- 3. damaged files ----
full = varfile(every)
empty = sim(OPEN + 'OK')
def bad(name, raw):
    try:
        with Store(raw=raw) as s:
            n = differ(empty, sim(OPEN + 'OK', s.dir), name.replace(' ', '_'))
            sim(OPEN + 'DOWN DOWN DOWN DOWN OK', s.dir)
        check('damaged: ' + name, n == 0, '%d pixels' % n)
    except Exception as e:
        check('damaged: ' + name, False, str(e))

bad('empty file', b'')
bad('header only', full[:16])
bad('half a header', full[:9])
bad('cut short', full[:len(full) // 2])
bad('one byte short', full[:-1])
bad('wrong magic', b'XXXX' + full[4:])
bad('one byte changed', full[:200] + bytes([full[200] ^ 1]) + full[201:])
bad('huge size', full[:8] + struct.pack('<I', 0xFFFFFFF0) + full[12:])
bad('version 0', full[:4] + b'\0\0' + full[6:])
bad('noise', bytes(random.Random(1).randrange(256) for _ in range(4096)))
# right checksum, wrong records: nothing may crash
rng = random.Random(7)
nasty = [rec(LIST, 0, struct.pack('<H18s', 60000, b'x')), rec(LIST, 200, b'\0' * 28),
         rec(MAT, 0, struct.pack('<HH', 65535, 65535)), rec(MAT, 90, struct.pack('<HHd', 1, 1, 1)),
         rec(FN, 0, struct.pack('<6BHH', 0, 0, 0, 0, 1, 0, 4, 0) + b'\x7f\xff\xff\xff'), rec(FN, 99, b'\0' * 10),
         rec(ALPHA, 40, b'\0' * 18), rec(ALPHA, 0, b'\0' * 17 + b'\x09'), rec(META, 0, b'\x01\x63')]
bad('bad records', varfile(nasty) )
crashed = []
for trial in range(150):
    body = bytearray(b''.join(every[:7] + every[11:]))
    for _ in range(rng.randrange(1, 12)):
        body[rng.randrange(len(body))] = rng.randrange(256)
    with Store(raw=varfile([bytes(body)])) as s:
        try:
            for keys in ('OK', 'DOWN OK', 'DOWN DOWN OK', 'DOWN DOWN DOWN OK', 'DOWN DOWN DOWN DOWN OK')[trial % 5:][:1]:
                sim(OPEN + keys, s.dir)
        except Exception as e:
            crashed.append((trial, str(e)))
check('damaged: 150 mangled files, no crash', not crashed, str(crashed[:3]))

# ---- 4. the other apps work on the same variables ----
def saved(s):
    data = s.read()
    return parse(data) if data else {}

def list_in(records, l, file=0):
    """(values, sub name) of a list record, or None"""
    d = records.get((LIST, file * 27 + l))
    if d is None: return None
    n = struct.unpack('<H', d[:2])[0]
    return list(struct.unpack('<%dd' % n, d[20:20 + 8 * n])), d[2:20].split(b'\0')[0]

# Statistics: the List Editor's SUB cell and Delete dialogs against the real OS
STAT_LISTS = [lst(0, [1, 2, 3, 4]), lst(1, [2, 4, 5, 4]), lst(2, [3, 5, 7, 9])]
SUB_AB = 'RIGHT RIGHT RIGHT UP ALPHA XTT ALPHA FRAC'
for name, keys, cursor in [
        ('stat_subedit', SUB_AB, True),
        ('stat_subdone', SUB_AB + ' EXE', False),
        ('stat_subsel', SUB_AB + ' EXE UP', False),
        ('stat_delone', SUB_AB + ' EXE UP TOOLS DOWN DOWN OK DOWN OK', False),
        ('stat_delall', 'RIGHT RIGHT RIGHT UP AC', False)]:
    with Store(STAT_LISTS) as s:
        want, got = Image.open('varref/%s.png' % name).convert('RGB'), sim(keys, s.dir, 'stat')
        d = (q(want) != q(got)).any(axis=2)
        if cursor:      # Casio's text cursor blinks
            dark = lambda im: np.asarray(im, int).sum(axis=2) < 200
            d &= ~(cursor_mask(dark(want)) | cursor_mask(dark(got)))
        check('screen ' + name, not d.sum(), '%d pixels' % d.sum())

# stored in Statistics, kept over a restart, read by Calculate
with Store() as s:
    sim('1 EXE 2 DOT 5 EXE UP UP UP ALPHA XTT ALPHA FRAC EXE HOME', s.dir, 'stat')
    r = saved(s)
    check('stat: list and SUB saved', list_in(r, 0) == ([1, 2.5], b'AB'), repr(list_in(r, 0)))
    with Store([lst(0, [1, 2.5], b'AB')]) as t:
        n = differ(sim('', s.dir, 'stat'), sim('', t.dir, 'stat'), 'stat_reopen', None)
    check('stat: shown after a fresh start', n == 0, '%d pixels' % n)
    with Store([lst(0, [1, 2.5])]) as t:
        n = differ(sim(OPEN + sub['list'], s.dir), sim(OPEN + sub['list'], t.dir), 'stat_to_calc')
    check('stat list read by Calculate', n == 0, '%d pixels' % n)
    n = differ(sim(OPEN + sub['list'], s.dir), sim(OPEN + sub['list']), 'stat_to_calc0', None)
    check('stat list: the menu is not empty', n > 0)
# edits through the Tools menu reach the store
with Store([lst(0, [5, 3, 9, 1], b'KEEP'), lst(1, [7, 8])]) as s:
    sim('TOOLS OK OK DOWN DEL TOOLS DOWN DOWN DOWN OK HOME', s.dir, 'stat')     # sort, delete 2nd, insert
    got = list_in(saved(s), 0)
    check('stat: sort, delete, insert saved', got == ([1, 0, 5, 9], b'KEEP'), repr(got))
    sim('TOOLS DOWN DOWN OK DOWN OK OK HOME', s.dir, 'stat')                   # Delete > One List
    r = saved(s)
    check('stat: One List gone with its SUB', list_in(r, 0) is None and list_in(r, 1) == ([7, 8], b''),
          repr((list_in(r, 0), list_in(r, 1))))
    sim('AC DOWN OK HOME', s.dir, 'stat')                                     # AC, Cancel
    check('stat: Delete All cancelled', list_in(saved(s), 1) == ([7, 8], b''))
    sim('AC OK HOME', s.dir, 'stat')
    check('stat: Delete All', list_in(saved(s), 1) is None)
# VARIABLE on a cell: the name is typed; a value from another app's memory
with Store([alpha(0, 6.5)]) as s:
    sim('VARIABLE OK OK EXE HOME', s.dir, 'stat')
    check('stat: VARIABLE > Alpha A into a cell', list_in(saved(s), 0) == ([6.5], b''), repr(list_in(saved(s), 0)))
with Store([alpha(0, 6.5)]) as s:
    sim('2 PLUS VARIABLE OK OK EXE HOME', s.dir, 'stat')
    check('stat: VARIABLE while typing', list_in(saved(s), 0) == ([8.5], b''), repr(list_in(saved(s), 0)))
# the list file: Settings > List File moves the editor to that file
with Store([lst(0, [1]), lst(0, [2, 2], file=1), rec(META, 0, bytes([1, 1]))]) as s:
    with Store([lst(0, [2, 2])]) as t:
        n = differ(sim('', t.dir, 'stat'), sim('', s.dir, 'stat'), 'stat_file', None)
    check('stat: the current list file is shown', n == 0, '%d pixels' % n)
# 999 rows: shown, summed
with Store([lst(0, [float(i) for i in range(1, 1000)])]) as s:
    a = sim('NEXTTAB NEXTTAB', s.dir, 'stat')
    b = sim('NEXTTAB NEXTTAB PGDOWN', s.dir, 'stat')
    check('stat: 1-Variable of 999 values runs', differ(a, b, 'stat_999', None) > 0)
    sim('UP UP EXE HOME', s.dir, 'stat')          # a 1000th row is refused
    check('stat: a list stops at 999', len(list_in(saved(s), 0)[0]) == 999)

# Graph&Table: the VARIABLE key on the Function tab, against the real OS
F3 = 'XTT SQUARE MINUS 2 XTT MINUS 3 EXE SIN XTT RPAR EXE 2 XTT PLUS 1 EXE '
for name, keys, cursor in [
        ('gt_varmenu', 'VARIABLE', False),
        ('gt_vartyped', 'VARIABLE OK OK', True),
        ('gt_varback', 'VARIABLE OK OK BACK', False),
        ('gt_varrow1', 'UP UP UP VARIABLE OK OK', True),
        ('gt_varrow1back', 'UP UP UP VARIABLE OK OK BACK', False)]:
    want, got = Image.open('varref/%s.png' % name).convert('RGB'), sim(F3 + keys, None, 'gt')
    d = (q(want) != q(got)).any(axis=2)
    if cursor:
        dark = lambda im: np.asarray(im, int).sum(axis=2) < 200
        d &= ~(cursor_mask(dark(want)) | cursor_mask(dark(got)))
    check('screen ' + name, not d.sum(), '%d pixels' % d.sum())

# the functions are y1-y20: kept over a restart, listed by Calculate's menu
with Store() as s:
    sim(F3 + 'HOME', s.dir, 'gt')
    r = saved(s)
    check('gt: three functions saved', sorted(i for t, i in r if t == FN) == [0, 1, 2], str(sorted(r)))
    n = differ(sim('DOWN DOWN DOWN', s.dir, 'gt'), sim(F3, None, 'gt'), 'gt_reopen', None)
    check('gt: shown after a fresh start', n == 0, '%d pixels' % n)
    n = differ(sim('DOWN DOWN DOWN DOWN DOWN OK', s.dir, 'gt'),
               sim(F3 + 'DOWN DOWN OK', None, 'gt'), 'gt_table', None)
    check('gt: same table after a fresh start', n == 0, '%d pixels' % n)
    n = differ(sim(OPEN + sub['fn'], s.dir), sim(OPEN + sub['fn']), 'gt_to_calc', None)
    check('gt functions in Calculate\'s menu', n > 0)
    sim('TOOLS UP OK OK HOME', s.dir, 'gt')       # Delete Formula: y1 goes, the rest move up
    r2 = saved(s)
    check('gt: Delete Formula saved',
          sorted(i for t, i in r2 if t == FN) == [0, 1] and r2[FN, 0] == r[FN, 1] and r2[FN, 1] == r[FN, 2],
          str(sorted(k for k in r2 if k[0] == FN)))
    sim('TOOLS UP OK DOWN OK OK HOME', s.dir, 'gt')                      # Delete All
    check('gt: Delete All saved', not [k for k in saved(s) if k[0] == FN])
# every attribute a row has, through a visit to Graph&Table
rows = [fn(0, [0x90, ('pow', chars('2'))], rel=2, style=3, colour=4, on=False),
        fn(1, chars('3'), typ=2, second=[('sqrt', [0x90])]),
        fn(3, [('frac', chars('1'), [0x90])], typ=1, colour=6)]
with Store(rows) as s:
    before = parse(s.read())
    sim('DOWN UP HOME', s.dir, 'gt')
    sim('1 AC 5 SHIFT XTT ALPHA XTT EXE HOME', s.dir)     # and another app's save
    after = parse(s.read())
    wrong = [k for k in before if k[0] == FN and after.get(k) != before[k]]
    check('gt: rows unchanged by a visit (with a gap)', not wrong and (FN, 2) not in after,
          str((wrong, sorted(after))))
# Store List puts the table's column in the shared list; Statistics shows it
with Store([lst(0, [9], b'OLD')]) as s:
    sim(F3 + 'DOWN DOWN OK RIGHT TOOLS DOWN DOWN DOWN DOWN DOWN DOWN OK OK HOME', s.dir, 'gt')
    got = list_in(saved(s), 0)
    check('gt: Store List (y1 column)', got == ([-4, -3, 0, 5, 12], b'OLD'), repr(got))
    with Store([lst(0, [-4, -3, 0, 5, 12], b'OLD')]) as t:
        n = differ(sim('', s.dir, 'stat'), sim('', t.dir, 'stat'), 'gt_to_stat', None)
    check('gt list shown by Statistics', n == 0, '%d pixels' % n)
# Set Table Domain > List reads a list typed in Statistics, and follows it
with Store(rows[:0]) as s:
    sim('7 EXE 8 EXE HOME', s.dir, 'stat')
    sim(F3 + 'DOWN DOWN OK TOOLS OK DOWN OK OK HOME', s.dir, 'gt')
    a = sim('DOWN DOWN DOWN DOWN DOWN OK TOOLS OK DOWN OK OK', s.dir, 'gt')
    with Store([lst(0, [7, 8])] + [rec(FN, k[1], v) for k, v in saved(s).items() if k[0] == FN]) as t:
        b = sim('DOWN DOWN DOWN DOWN DOWN OK TOOLS OK DOWN OK OK', t.dir, 'gt')
    check('gt: table from a Statistics list', differ(a, b, 'gt_domain', None) == 0)
    check('gt: that table is not the range table',
          differ(a, sim('DOWN DOWN DOWN DOWN DOWN OK', s.dir, 'gt'), 'gt_domain0', None) > 0)
# a list longer than the table's rows
with Store([lst(0, [float(i) for i in range(999)])] + rows[:1]) as s:
    sim('DOWN DOWN DOWN OK TOOLS OK DOWN OK OK PGDOWN PGDOWN HOME', s.dir, 'gt')
    check('gt: a 999-row list as table domain', len(list_in(saved(s), 0)[0]) == 999)

# Equation: VARIABLE on a coefficient, against the real OS; a stored value used
P2 = 'DOWN OK OK '
for name, keys, cursor in [
        ('eq_editor', '', False),
        ('eq_varmenu', 'VARIABLE', False),
        ('eq_vartyped', 'VARIABLE OK OK', True),
        ('eq_varback', 'VARIABLE OK OK BACK', False),
        ('eq_varinsert', '2 PLUS VARIABLE OK DOWN OK', True)]:
    want, got = Image.open('varref/%s.png' % name).convert('RGB'), sim(P2 + keys, None, 'equation')
    d = (q(want) != q(got)).any(axis=2)
    if cursor:
        dark = lambda im: np.asarray(im, int).sum(axis=2) < 200
        d &= ~(cursor_mask(dark(want)) | cursor_mask(dark(got)))
    check('screen ' + name, not d.sum(), '%d pixels' % d.sum())
with Store([alpha(0, 6)]) as s:           # A = 6 from another app
    a = sim(P2 + 'VARIABLE OK OK EXE MINUS 5 EXE 1 EXE', s.dir, 'equation')
    b = sim(P2 + '6 EXE MINUS 5 EXE 1 EXE', None, 'equation')
    check('equation: a coefficient from Alpha A', differ(a, b, 'eq_alpha', None) == 0)
    a = sim(P2 + '1 PLUS VARIABLE OK OK EXE', s.dir, 'equation')
    b = sim(P2 + '7 EXE', None, 'equation')
    check('equation: VARIABLE while typing', differ(a, b, 'eq_alpha2', None) == 0)

# Statistics' setup forms and Select List No. ignore VARIABLE too (emulator)
for name, before in [('form_row', 'NEXTTAB PGUP PGUP OK 3 DOWN DOWN DOWN DOWN'),
                     ('form_typing', 'NEXTTAB PGUP PGUP OK 3 DOWN DOWN DOWN DOWN 5'),
                     ('list_no', 'NEXTTAB DOWN DOWN OK')]:
    n = differ(sim(before, None, 'stat'), sim(before + ' VARIABLE', None, 'stat'), 'stat_' + name, None)
    check('stat: VARIABLE does nothing, ' + name, n == 0, '%d pixels' % n)

# Distribution: the OS ignores VARIABLE on a value, selected or being typed
# (checked on the emulator, OS 02.20: Normal's setup and "Enter Value")
for name, before in [('row', 'DOWN OK DOWN DOWN DOWN'), ('typing', 'DOWN OK DOWN DOWN DOWN 5'),
                     ('enter_value', 'DOWN OK NEXTTAB 5')]:
    n = differ(sim(before, None, 'dist'), sim(before + ' VARIABLE', None, 'dist'), 'dist_' + name, None)
    check('distribution: VARIABLE does nothing, ' + name, n == 0, '%d pixels' % n)

# Calculate's Vector and Matrix tabs show the shared variables' dimensions
# (the OS's frames: Vct A 1x11, the row selected and not)
ONE_BY_11 = [matrix(VCT, 0, [[0] * 11])]
for name, keys in [('calc_vct_sel', 'NEXTTAB'), ('calc_vct_b', 'NEXTTAB DOWN')]:
    with Store(ONE_BY_11) as s:
        n = differ(Image.open('varref/%s.png' % name).convert('RGB'), sim('1 AC ' + keys, s.dir), name,
                   (0, 24, 384, 192))
    check('screen ' + name, n == 0, '%d pixels' % n)
with Store(ONE_BY_11 + [matrix(MAT, 1, [[1, 2], [3, 4]])]) as s:
    none = sim('1 AC NEXTTAB NEXTTAB')
    got = sim('1 AC NEXTTAB NEXTTAB', s.dir)
    check('calc: Mat B shows its size', differ(none, got, 'calc_mat', None) > 0
          and differ(none, got, 'calc_mat_a', (0, 48, 360, 71)) == 0)
    sim('1 AC 5 SHIFT XTT ALPHA XTT EXE HOME', s.dir)
    r = saved(s)
    check('calc: vectors and matrices kept over a save', (VCT, 0) in r and (MAT, 1) in r)

# ---- HIST1: Calculate's history is kept when CG100+ closes (record 7, 0; calc.c hist_save / hist_load) ----
HIST = 7
LINES = '2 PLUS 3 EXE ALPHA FORMAT MUL 2 EXE 7 DIV 3 SHIFT EXE SIN SHIFT 7 DIV 6 RPAR EXE'
with Store() as s:
    sim(LINES + ' HOME', s.dir)
    r = saved(s)
    check('hist: saved on leaving, 4 lines', (HIST, 0) in r and r[HIST, 0][:2] == bytes([1, 4]), str(sorted(r)))
    n = differ(sim(LINES), sim('', s.dir), 'hist_reopen', None)
    check('hist: shown after a fresh start', n == 0, '%d pixels' % n)
    n = differ(sim(LINES + ' ALPHA FORMAT PLUS 1 EXE'), sim('ALPHA FORMAT PLUS 1 EXE', s.dir), 'hist_ans', None)
    check('hist: Ans carries on after it', n == 0, '%d pixels' % n)
    EDIT = 'UP UP UP UP UP UP UP UP LEFT DEL 4 EXE'
    n = differ(sim(LINES + ' ' + EDIT), sim(EDIT, s.dir), 'hist_edit', None)
    check('hist: a kept line is edited and run again with the lines below', n == 0, '%d pixels' % n)
    n = differ(sim(LINES + ' UP UP UP FORMAT'), sim('UP UP UP FORMAT', s.dir), 'hist_format', None)
    check('hist: FORMAT still works on a kept answer', n == 0, '%d pixels' % n)
    keep = r.get((HIST, 0), b'')
with Store() as s:
    sim(LINES + ' AC OK HOME', s.dir)
    check('hist: Delete All leaves no record', (HIST, 0) not in saved(s))
with Store() as s:      # a matrix answer is worked out again on start
    sim('CATALOG 6 5 2 EXE 5 EXE HOME', s.dir)
    n = differ(sim('CATALOG 6 5 2 EXE BACK DOWN 5 EXE'), sim('', s.dir), 'hist_matrix', None)
    check('hist: a matrix answer comes back', n == 0, '%d pixels' % n)
blank = sim('')
# GT4: a function typed in Graph&Table is a function in Calculate: y1(3) = 0, y1(10) = 77 (the real
# OS's frame, gt4_ref/), y3(y1(3)) = 2*0+1, and the answer as Calculate gives it for the same value typed
with Store() as s:
    sim(F3 + 'HOME', s.dir, 'gt')
    want = sim('1 AC 0 EXE')
    n = differ(want, sim('1 AC VARIABLE DOWN OK OK LPAR 3 RPAR EXE', s.dir), 'gt4_y1_3', (250, 38, 384, 64))
    check('gt4: y1(3) in Calculate after Graph&Table', n == 0, '%d pixels' % n)
    real = Image.open('gt4_ref/calc_y1-10.png').convert('RGB')
    got = sim('1 AC VARIABLE DOWN OK OK LPAR 1 0 RPAR EXE', s.dir)
    dark = lambda im: np.asarray(im, int).sum(axis=2) < 200
    d = (dark(real) != dark(got)) & ~(cursor_mask(dark(real)) | cursor_mask(dark(got)))
    check('gt4: y1(10) = 77, the real frame', not d.sum(), '%d pixels' % d.sum())
    want = sim('1 AC 1 EXE')
    n = differ(want, sim('1 AC VARIABLE DOWN OK DOWN DOWN OK LPAR VARIABLE DOWN OK OK LPAR 3 RPAR RPAR EXE', s.dir), 'gt4_y3_y1', (250, 38, 384, 64))
    check('gt4: y3(y1(3)) in Calculate', n == 0, '%d pixels' % n)

def hbad(name, payload, shows_nothing=True):
    try:
        with Store(records=[rec(HIST, 0, payload)]) as t:
            n = differ(blank, sim('', t.dir), 'hist_' + name.replace(' ', '_'), None)
            sim('UP UP LEFT 1 EXE UP OK HOME', t.dir)
        check('hist damaged: ' + name, n == 0 or not shows_nothing, '%d pixels' % n)
    except Exception as e:
        check('hist damaged: ' + name, False, str(e))
if keep:
    hbad('another version', bytes([9]) + keep[1:])
    hbad('another value size', keep[:2] + b'\x07\x00' + keep[4:])
    hbad('header only', keep[:4])
    hbad('one byte', b'\x01')
    hbad('a line longer than the record', keep[:6] + b'\xff\xff' + keep[8:])
    hbad('cut short', keep[:len(keep) // 2], False)
    hbad('noise', keep[:4] + bytes(random.Random(3).randrange(256) for _ in range(600)), False)
    rng = random.Random(11)
    crashed = []
    for trial in range(200):
        body = bytearray(keep)
        for _ in range(rng.randrange(1, 10)):
            body[rng.randrange(4 if trial % 2 else 0, len(body))] = rng.randrange(256)
        with Store(records=[rec(HIST, 0, bytes(body))]) as t:
            try: sim(('UP UP LEFT 1 EXE HOME', 'UP FORMAT UP UP RIGHT DEL EXE TOOLS 4 BACK HOME', 'ALPHA FORMAT PLUS 1 EXE UP OK EXE HOME')[trial % 3], t.dir)
            except Exception as e: crashed.append((trial, str(e)))
    check('hist damaged: 200 mangled records, no crash', not crashed, str(crashed[:3]))
else:
    check('hist damaged: (no record to damage)', False)

print('passed %d of %d' % (good, total))
