#!/usr/bin/env python3
"""V101TLB: is the normal CG100+ without lib/tlb as quick as with it? cgemu's calculator time (45 M instructions/s, not
the real CPU's pace: the calculator check is in DEVICE-TODO.md) from a key to the screen settling, for main's CGOS.g3a
(lib/tlb, the shared toolchain) and this branch's (lib/codemap, gint-cu v1hw), both copied to RAM by the 1.0.0 loader
(cu-loader v1release) on the 15 MB storage OS. A panel every 10 ms after the key until it stops changing; the time is
the first frame equal to the last.   python3 tests/v101tlbmeasure.py [OLD.g3a]   (default ~/dev/cg100-addins/cgos/CGOS.g3a)"""
import hashlib, os, subprocess, sys
import partfiles
HERE = os.path.dirname(os.path.abspath(__file__))
VG = os.path.expanduser('~/dev/cg100/v1giac')
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
MPM = os.path.expanduser('~/dev/cu-loader-v1release/build/mpm.bin')
OLD = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser('~/dev/cg100-addins/cgos/CGOS.g3a')
NEW = os.path.join(ROOT, 'cgos', 'CGOS.g3a')
OUT = os.path.join(HERE, 'out', 'v101tlbmeasure')
os.makedirs(OUT, exist_ok=True)
STEP, N = 10, 250
START = ['TOOLS', 'wait=3000', 'EXE', 'wait=3000']
L = dict(A='XTT', E='SQUARE', G='COMMA', I='COS', R='6', T='DIV', N='8', O='9', P='4', M='7', D='POW', F='EXP',
         H='SIN', J='TAN', K='LPAR', L='RPAR', Q='5', S='MUL', U='1', V='2', W='3', X='PLUS', Y='MINUS', Z='0', B='FRAC', C='SQRT')
def cmd(w): return ['1', 'SHIFT', 'CATALOG'] + [L[c] for c in w] + ['EXE']
CASES = [
    ('startup', ['TOOLS', 'wait=3000'], 'EXE'),
    ('integrate', START + cmd('INTEGRATE') + 'XTT SQUARE EXP XTT RIGHT SIN XTT'.split() + ['wait=500'], 'EXE'),
    ('exit', START + ['1', '1', 'PLUS', '2', 'EXE', 'wait=500', 'HOME', 'TOOLS', 'wait=500'], 'OK'),
]
def measure(g3a, tag, pre, key):
    shots = ['%s/%s-%03d.png' % (OUT, tag, i) for i in range(N)]
    steps = pre + [key] + sum((['wait=%d' % STEP, 'panel=' + s] for s in shots), [])
    states = os.path.join(OUT, 'states-' + tag)
    subprocess.run(['rm', '-rf', states]); os.makedirs(states)
    subprocess.run([os.path.join(VG, 'cgemu'), '-flash', os.path.join(VG, 'flash-storage.bin'), '-states', states,
                    '--os', '--raw', '--key-ms', '20', '--file', MPM + ':mpm.bin', *partfiles.files(g3a), '--g3a', g3a] + steps,
                   capture_output=True, text=True, timeout=3600)
    h = [hashlib.sha256(open(s, 'rb').read()).hexdigest() if os.path.exists(s) else '' for s in shots]
    first = next(i for i in range(N) if h[i:] == [h[-1]] * (N - i))
    return (first + 1) * STEP
for name, pre, key in CASES:
    o, n = measure(OLD, 'old-' + name, pre, key), measure(NEW, 'new-' + name, pre, key)
    print('%-10s  main (lib/tlb) %5d ms   v101tlb (codemap) %5d ms' % (name, o, n))
