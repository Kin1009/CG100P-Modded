#!/usr/bin/env python3
"""V200CORE: the parts that are files of their own (src/parts.h, docs/ARCHITECTURE.md), on the calculator build in cgemu
with Casio's OS and the loader that came out with 1.0.0: opened from storage, and what happens with a file that is not
there, from another build, damaged, cut off, or replaced while its part is open.
    tests/partstest.py [-v] [times]      times: how long the openings take (not counted)
Prints 'passed N of M'."""
import json, os, re, struct, sys, zlib
os.environ.setdefault('CG_V200ANIM_WORK', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'out', 'partsemu'))
from concurrent.futures import ThreadPoolExecutor
import v200animemu as A
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, info if not ok or VERB else ''))

need = A.missing() + [p for p in (A.HERE + '/../CGPYTHON.CGP', A.HERE + '/../parts.json') if not os.path.exists(p)]
if need:
    print('needs: %s' % need)
    sys.exit(1)
A.build()
CGP = os.path.join(A.HERE, '..', 'CGPYTHON.CGP')
good = open(CGP, 'rb').read()

#--- the files as the format says (docs/ARCHITECTURE.md)
j = json.load(open(A.HERE + '/../parts.json'))
core = open(A.HERE + '/../CGOS.g3a', 'rb').read()
check('the core is under what every loader copies to RAM', len(core) - 0x7000 <= 0x370000, len(core))
check('the core has the mark once', re.findall(rb'CGSET:([0-9a-f]{8})', core) == [j['set'].encode()])
for p in j['parts']:
    b = open(os.path.join(A.HERE, '..', p['file']), 'rb').read()
    size, head = struct.unpack('>II', b[8:16])
    n = struct.unpack('>H', b[64:66])[0]
    check('%s: header' % p['file'], b[:8] == b'CGPARTS\x01' and size == len(b) == p['size'] and head == 96 + 32 * n and b[16:24].decode() == j['set'])
    check('%s: sums' % p['file'], struct.unpack('>I', b[92:96])[0] == zlib.crc32(b[:92] + b'\0' * 4 + b[96:head]) and struct.unpack('>I', b[68:72])[0] == zlib.crc32(b[head:]))
    for i in range(n):
        at, zlen, ln, crc, _ = struct.unpack('>5I', b[96 + 32 * i + 12:96 + 32 * i + 32])
        check('%s: part %d' % (p['file'], i), at + zlen <= len(b) and zlib.crc32(b[at:at + zlen]) == crc and at % 4 == 0)

#--- on the emulated calculator
# (how the test knows that a script ran, and ran right: 'right' ends in an error if the sum is wrong, 'wrong' if it is right)
SCRIPTS = {k: os.path.join(A.WORK, 'job_%s.py' % k) for k in ('right', 'wrong')}
for k, f in SCRIPTS.items(): open(f, 'w').write('n=0\nfor i in range(300): n+=i*i\nprint(n)\nif n%s8955050: 1/0\n' % ('!=' if k == 'right' else '=='))
def other():
    b = bytearray(good)
    b[16:24] = b'00000000'
    b[92:96] = b'\0' * 4
    head = struct.unpack('>I', b[12:16])[0]
    b[92:96] = struct.pack('>I', zlib.crc32(bytes(b[:head])))
    return bytes(b)
def damaged():
    b = bytearray(good)
    for i in range(struct.unpack('>H', b[64:66])[0]):
        at, zlen = struct.unpack('>II', b[96 + 32 * i + 12:96 + 32 * i + 20])
        b[at + zlen // 2] ^= 0x10
    return bytes(b)
FILES = {'there': good, 'missing': None, 'other': other(), 'damaged': damaged(), 'short': good[:len(good) // 3], 'empty': b'\0' * 40}
WHY = {'there': 0, 'missing': 1, 'other': 2, 'damaged': 3, 'short': 3, 'empty': 3}
def state(name, script):
    files = [(SCRIPTS[script], 'module.py')]
    if FILES[name] is not None:
        f = os.path.join(A.WORK, name + '.cgp')
        open(f, 'wb').write(FILES[name])
        files.append((f, 'CGPYTHON.CGP'))
    return A.installed('p_%s_%s' % (name, script), {}, files=tuple(files))
def go(name, plus, script='right', more=()):
    """Python opened and its file run: (the part is open, the script ended without an error, the log, the picture)"""
    done = '%x' % A.sym('late_%s_done' % ('pyplus' if plus else 'python'))
    shot = os.path.join(A.WORK, 's_%s_%d_%s.png' % (name, plus, script))
    o = A.drv('load=' + state(name, script), 'poke=%x:%s' % (A.sym('os_extras'), '01' if plus else '00'), 'press=POW', 'wait=2500',
              'press=NEXTTAB', 'wait=4000', 'peek=%s:4' % done, 'peek=%x:1' % A.sym('mpy_ok'), 'shot=' + shot, *more)
    v = re.findall(r'^peek \w+ ((?:\w\w ?)+)', o, re.M)
    return (*[int(x.replace(' ', ''), 16) for x in v[:2]], o, shot) if len(v) > 1 else (-1, -1, o, shot)
def job(a): return a, go(*a)
R = dict(ThreadPoolExecutor(4).map(job, [(n, p) for n in FILES for p in (1, 0)] + [('there', p, 'wrong') for p in (1, 0)]))
for (name, plus, *k), (opened, ended, o, shot) in R.items():
    if k:
        check('%s: the sum is right (2)' % ('1.29' if plus else '1.9.4'), ended == 0, ended)
        continue
    if name == 'there': check('%s: the sum is right (1)' % ('1.29' if plus else '1.9.4'), ended == 1, ended)
    w = '%s, %s' % (name, '1.29' if plus else '1.9.4')
    check(w + ': no crash', 'FAULT' not in o and 'peek' in o, o[-400:])
    check(w + (': opened' if not WHY[name] else ': not opened'), opened == (0 if WHY[name] else 1), opened)
#--- a file that isn't there: storage is asked when the app is opened, not at each key (the Editor's text is typed on)
st = state('missing', 'right')
fr, oj = '%x' % A.sym('file_read_part'), 'press=POW'
o = A.drv('load=' + st, oj, 'wait=2500', 'press=NEXTTAB', 'wait=2000', 'press=OK', 'wait=1000', 'slice=1', 'bpt=%s:50' % fr, 't0',
          *[x for k in '1234' for x in ('press=' + k, 'wait=500')])
n = len(re.findall(r'^BP %s ' % fr, o, re.M))
check('missing: no file calls at a key', n == 0 and 't0' in o, n)
#--- the file goes, or another build's comes, while the part is open: what is open goes on, and nothing of the new one runs
for what in ('gone', 'other'):
    f = os.path.join(A.WORK, 'there.cgp' if what == 'gone' else 'other.cgp')
    done, ok = '%x' % A.sym('late_pyplus_done'), '%x' % A.sym('mpy_ok')
    swap = ['put=%s:CGPYTHON.CGP' % f] if what == 'other' else []
    o = A.drv('load=' + state('there', 'right'), 'press=POW', 'wait=2500', 'press=NEXTTAB', 'wait=4000', 'peek=%s:4' % done, *swap,
              'press=1', 'wait=300', 'press=PLUS', 'wait=300', 'press=2', 'wait=300', 'press=EXE', 'wait=2500', 'peek=%s:4' % done, 'peek=%s:1' % ok,
              'shot=%s/s_swap_%s.png' % (A.WORK, what))
    v = [int(x.replace(' ', ''), 16) for x in re.findall(r'^peek \w+ ((?:\w\w ?)+)', o, re.M)]
    check('its file %s while it is open: it goes on' % ('stays' if what == 'gone' else 'replaced by another build\'s'), v == [1, 1, 1] and 'FAULT' not in o, (v, o[-200:]))
if VERB: print('pictures in', A.WORK)
print('passed %d of %d' % (passed, total))
