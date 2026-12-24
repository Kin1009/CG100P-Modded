#!/usr/bin/env python3
r"""V110FIXES (Sayer, 21 Dec: "put down for a moment, whole calc frozen", the last picture on a dimmed backlight, SHIFT AC
dead; "there's still a mini flashbang when I power my calc on"). The calculator builds left alone in cgemu (PRIVATE, as
tests/v103powertest.py; its driver): HOME, Calculate (a save pending), Graph&Table, System's Display Settings, the tour's last page, and
each Power-off Effect; the giac build too (HOME, Calculate).
In each place: 40 s (the backlight has dimmed) then SHIFT AC and ON; 6 minutes (the battery log's reading) then a key;
11 minutes (Auto Power Off) then ON; SHIFT AC, ON. After every one the screen is the one that was left, lit,
and at ON nothing was seen before it. (No computer on the cable here: cgemu's USB module is a register file:
tests/v110linktest.py has the link.)
    python3 tests/v110idletest.py [-v]"""
import os, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
sys.path.insert(0, HERE)
import partfiles
import v101emu as E
V = '-v' in sys.argv
passed = total = 0


def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok:
        print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, why))


WORK = os.environ.get('CG_V110_WORK', os.path.join(HERE, 'out', 'v110idle'))    # a folder a worktree: lanes run at once
PAGE = ['TAN', 'wait=400'] + ['DOWN', 'wait=300'] * 4 + ['OK', 'wait=600']      # System > Display Settings
CASES = {       # name: (build, installed how, keys)
    'home': ('n', 'on', []),
    'calc': ('n', 'on', ['EXE', 'wait=500', '9', 'MUL', '9', 'EXE', 'wait=800']),
    'graph': ('n', 'on', ['5', 'wait=1500']),
    'settings': ('n', 'on', PAGE),
    'tour': ('n', 'tour', []),
    'fx-off': ('n', 'on', ['EFFECT=3']),
    'fx-casio': ('n', 'on', ['EFFECT=2']),
    'giac-home': ('g', 'on', []),
    'giac-calc': ('g', 'on', ['EXE', 'wait=500', '9', 'MUL', '9', 'EXE', 'wait=800']),
}
PARTS = 6
exe = os.path.join(WORK, 'drv')
need = E.missing() + [p for p in (E.NORMAL, E.GIAC) if not os.path.exists(p)]
if need:
    for c in CASES:
        for i in range(PARTS):
            check('%s: not ready' % c, False, need)
    print('v110idletest: passed %d of %d' % (passed, total))
    sys.exit(0)
os.makedirs(WORK, exist_ok=True)
os.chmod(os.path.dirname(WORK), 0o700)
bd = os.path.join(WORK, 'drv-src')
os.makedirs(bd, exist_ok=True)
shutil.copy('v103power_emu/main.go', bd)
open(os.path.join(bd, 'go.mod'), 'w').write('module drv\n\ngo 1.26\n\nrequire cg50emu v0.0.0\n\nreplace cg50emu => %s\n' % E.EMU_GO)
subprocess.run([E.GO, 'build', '-o', exe, '.'], cwd=bd, check=True)


def drv(*steps):
    p = subprocess.run([exe, E.FLASH] + list(steps), capture_output=True, timeout=1500, cwd=WORK)
    return p.stdout.decode('latin1') + p.stderr.decode('latin1')


def installed(b, how):
    g = E.GIAC if b == 'g' else E.NORMAL
    st = os.path.join(WORK, b + how + '.state')
    tour = E.TOUR_START_ON if how == 'on' else E.TOUR
    key = E.sha(E.FLASH, E.MPM, g, exe, ' '.join(tour), *partfiles.paths(g))
    kf = st + '.key'
    if not os.path.exists(st) or not os.path.exists(kf) or open(kf).read() != key:
        drv('boot', 'wait=1500', 'put=%s:mpm.bin' % E.MPM, 'wait=500', *partfiles.puts(g), 'put=%s:CGOS.g3a' % g, 'launch=CGOS.g3a',
            'wait=%d' % (6000 if b == 'g' else 2000), *tour, 'wait=7000', 'save=' + st)
        open(kf, 'w').write(key)
    return st


def go(c):
    b, how, keys = CASES[c]
    d = os.path.join(WORK, c)
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    k = []
    for s in keys:
        k += ([s] if not s.startswith('EFFECT=') else FX(s[7:]))
    shot = lambda n: ['wait=1200', 'shot=%s/%s.png' % (d, n)]
    on = lambda n: ['wait=3000', 'seqname=%s/%s' % (d, n), 'press=ON', 't0', 'trace=5:300:400', *shot(n)]
    off = ['SHIFT', 'press=AC', 'wait=2500']
    return drv('load=' + states[b + how], *k, *shot('a'),
               'long=40', 'trace=5:1', *off, *on('dim'),
               'long=360', 'SHIFT', 'wait=200', 'SHIFT', *shot('log'),
               'long=660', *on('apo'),
               *off, *on('again'))


def FX(n):
    return PAGE + ['DOWN', 'wait=300'] * 3 + ['OK', 'wait=400', n, 'wait=800', 'shot=%s/fx%s.png' % (WORK, n), 'HOME', 'wait=3500']


def wakes(out):
    """each ON's (panel frames seen before its last screen, the time of the first seen)"""
    res = []
    for seg in out.split('\nt0\n')[1:]:
        duty = lit = 0
        seen, last = [], None
        for l in seg.split('TEND')[0].splitlines():
            p = l.split(' ')
            if p[0] == 'D':
                was, duty = duty, int(p[3])
                if duty and not was and lit and last:
                    seen.append((float(p[1]), last))
            elif p[0] == 'T':
                lit, last = p[3] == '1', p[6]
                if lit and duty:
                    seen.append((float(p[1]), last))
        res.append(seen)
    return res


def white(png):
    p = E.px(os.path.join(WORK, png))
    return sum(1 for c in p if min(c) > 230) > len(p) * 0.9


states = {b + h: None for b, h, _ in CASES.values()}
with ThreadPoolExecutor(3) as ex:
    states = dict(zip(states, ex.map(lambda k: installed(k[0], k[1:]), states)))
with ThreadPoolExecutor(int(os.environ.get('CG_V110_JOBS', '9'))) as ex:
    R = dict(zip(CASES, ex.map(go, CASES)))
for c in CASES:
    d = os.path.join(WORK, c)
    f = lambda n: os.path.join(d, n + '.png')
    try:
        diff = {n: E.diff(f(n), f('a')) for n in ('dim', 'log', 'apo', 'again')}
    except Exception as e:
        diff = {}
    ok = lambda n: diff.get(n, 99999) <= 60         # (the cursor)
    check('%s: 40 s, dimmed: SHIFT AC turns it off, ON brings the screen back' % c, ok('dim'), diff)
    check('%s: 6 minutes (a battery log reading): keys still work' % c, ok('log'), diff)
    check('%s: 11 minutes: off by itself, ON brings the screen back' % c, ok('apo'), diff)
    check('%s: SHIFT AC, ON again' % c, ok('again'), diff)
    w = wakes(R[c])
    duty = [int(l.split()[3]) for l in R[c].split('long 40', 1)[-1].split('TEND')[0].splitlines() if l.startswith('D ')]
    check('%s: dimmed after 40 s, dark after 11 minutes until ON' % c, duty and 0 < duty[0] < 30 and len(w) == 3 and w[1]
          and w[1][0][0] >= 20 and 'fault' not in R[c].lower(), (duty, w[1][:1] if len(w) == 3 else ''))
    check('%s: each ON: the screen within 45 ms, nothing white before it' % c,
          len(w) == 3 and all(s and s[0][0] <= 45 and not any(white(p) for _, p in s) for s in w),
          [[(t, os.path.basename(p)) for t, p in s[:3]] for s in w])
print('v110idletest: passed %d of %d' % (passed, total))
