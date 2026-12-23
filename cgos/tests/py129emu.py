#!/usr/bin/env python3
"""V200PY129: scripts on the emulated calculator (cgemu: OS 02.20, the loader, CGOS.g3a; v200animemu.py's driver): the time
from Run to the script's end on Casio's 1.9.4 (+ off) and on 1.29 (+ on), and that nothing crashes there: too deep, too big.
py129emu.py [speed] [safe] [KEEP=folder: the last screens]         not in run.sh: needs the emulator and a calculator build
45 million instructions a second, no caches: real times differ, the two against each other hardly."""
import os, re, sys
os.environ.setdefault('CG_V200ANIM_WORK', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'out', 'py129emu'))
from concurrent.futures import ThreadPoolExecutor
import v200animemu as A
SPEED = {
 'loop': 'n=0\nfor i in range(60000):\n  n+=i%7\nprint(n)\n',
 'while': 'i=0\nwhile i<40000:\n  i+=1\nprint(i)\n',
 'floats': 'x=0.5\nfor i in range(12000):\n  x=3.7*x*(1-x)\nprint(x)\n',
 'maths': 'from math import *\ns=0\nfor i in range(3000):\n  s+=sin(i)*sqrt(i)\nprint(s)\n',
 'lists': 'l=[]\nfor i in range(8000): l.append((i*7919)%10007)\nl.sort()\nm=[x*2 for x in l if x%3==0]\nprint(sum(m),len(m))\n',
 'calls': 'def fib(n):\n  return n if n<2 else fib(n-1)+fib(n-2)\nprint(fib(18))\n',
 'strings': 's=""\nfor i in range(1500): s+=str(i)\nprint(len(s),s.count("9"))\n',
 'printing numbers': 'for i in range(60): print(i/7,i*i)\n',
 'big numbers': 'a=1\nfor i in range(1,400): a*=i\nprint(len(str(a)))\n',
 'primes': 'p=[]\nn=2\nwhile len(p)<250:\n  if all([n%q for q in p if q*q<=n]): p.append(n)\n  n+=1\nprint(p[-1])\n',
 'turtle': 'from turtle import *\nspeed(0)\nfor i in range(24):\n  fd(4*i)\n  lt(91)\n',
 'pyplot': 'import matplotlib.pyplot as p\nx=[i/10 for i in range(40)]\np.plot(x,[v*v for v in x])\np.show()\n',
 'casioplot': 'from casioplot import *\nfor y in range(60):\n  for x in range(100): set_pixel(x,y,(x,y,99))\nshow_screen()\n',
}
def run(name, text, plus, wait=20000, shot=None, more=()):
    """(ms from the first switch to the script's stack to the last back, the driver's log)"""
    n = 's_' + re.sub(r'\W', '_', name)
    f = os.path.join(A.WORK, n + '.py')
    if not os.path.exists(f) or open(f).read() != text: open(f, 'w').write(text)
    st = A.installed(n, {}, files=((f, 'module.py'),))
    sw = '%x' % A.sym('mpy_switch')
    o = A.drv('load=' + st, 'poke=%x:%s' % (A.sym('os_extras'), '01' if plus else '00'), 'press=POW', 'wait=2500', 'slice=1', 'bpt=%s:100000' % sw, 't0',
              'press=NEXTTAB', 'wait=%d' % wait, *more, 'shot=%s' % shot if shot else '')
    t = [float(x) for x in re.findall(r'^BP %s ([\d.]+)' % sw, o, re.M)]
    return (t[-1] - t[0] if len(t) > 1 else -1), o
if __name__ == '__main__':
    if A.missing(): sys.exit('needs: %s' % A.missing())
    A.build()
    keep = next((a[5:] for a in sys.argv[1:] if a.startswith('KEEP=')), None)
    what = [a for a in sys.argv[1:] if '=' not in a] or ['speed', 'safe']
    if 'speed' in what:
        def one(a):
            n, t = a
            return n, *[run(n, t, p, shot=keep and '%s/%s_%d.png' % (keep, re.sub(r'\W', '_', n), p))[0] for p in (0, 1)]
        for n, a, b in ThreadPoolExecutor(6).map(one, SPEED.items()): print('%-18s 1.9.4 %8.0f ms   1.29 %8.0f ms   %.2f' % (n, a, b, b / a if a > 0 else 0))
    if 'safe' in what:
        def scripts(f): return [p.split('\n', 1) for p in re.split(r'(?m)^### ', open(A.HERE + '/' + f).read())[1:]]
        S = [(n, t, False) for n, t in scripts('py129safe.txt')] + [(n, t, True) for n, t in scripts('py129hang.txt')]
        S = [s for s in S if all(w in s[0] for w in os.environ.get('ONLY', '').split(','))]
        at = '%x' % A.sym('stack.lto_priv.0')
        # the scripts' stack is where the first run has it: the same for all
        low = int(''.join(re.search(r'peek %s ((?:\w\w ){4})' % at, run('stack', 'print(1)\n', 1, 2000, more=('peek=%s:4' % at,))[1]).group(1).split()), 16)
        def one(s):
            n, t, ac = s
            # (AC for one that never ends, after 3 s; a write to the stack's last 1.5 KB is one too deep)
            more = ('watch=%x:1536' % low, 'wait=%d' % (3000 if ac else 60000)) + (('t0', 'down=AC', 'wait=1500', 'up=AC', 'wait=4000') if ac else ())
            d, o = run('safe_' + n, t, 1, 100, shot=keep and '%s/safe_%s.png' % (keep, re.sub(r'\W', '_', n)), more=more + tuple('peek=%x:1' % A.sym(x) for x in ('mpy_ok', 'mpy_stopped')))
            v = [int(x, 16) for x in re.findall(r'^peek \w+ (\w\w) <nil>', o, re.M)]
            hits = re.findall(r'^BP \w+ ([\d.]+)', o, re.M)
            return n, 'FAULT' in o, len(hits) % 2 == 0, v, float(hits[-1]) if hits else -1, len(re.findall(r'^watch', o, re.M)), ac
        bad = 0
        for n, fault, back, v, ms, deep, ac in ThreadPoolExecutor(8).map(one, S):
            ok = not fault and back and not deep and len(v) == 2 and (not v[0] and v[1] if ac else True)
            bad += not ok
            print('%s %-40s %s ok=%s stopped=%s %6.0f ms%s' % ('ok  ' if ok else 'FAIL', n, 'back' if back else 'still running', *(v + [0, 0])[:2], ms, ', %d writes at the end of the stack' % deep if deep else ''))
        print('safe: %d of %d' % (len(S) - bad, len(S)))
