#!/usr/bin/env python3
"""V200PY129: no script can hang or crash the + 's Python (MicroPython 1.29), from the interpreter alone (pyharness129.c)
py129safetest.py [-v] [word ...]        words: only the scripts with them in their names
py129hang.txt   scripts that go on for ever, or for hours (a loop, a long print, 10**n, a pattern, sum(range(10**9))): AC,
                looked at now and then, stops every one, with KeyboardInterrupt
py129safe.txt   too deep, too big, out of range: an error the script could catch, and the Shell goes on after it
Then: the memory after leaving is what it was before."""
import glob, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)))
WORDS = [w for w in sys.argv[1:] if w != '-v']
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if VERB or not ok: print('%s %s%s' % ('ok  ' if ok else 'FAIL', name, '' if ok else ': ' + str(why)[-500:]))
D = tempfile.TemporaryDirectory()
O = '../sim/build/'
EXE = D.name + '/py'
r = subprocess.run(['gcc', '-w', '-O1', '-DM2_HOST', '-DNDEBUG', '-I../mpy129', '-o', EXE, 'pyharness129.c'] + glob.glob(O + 'objpy129/*.o') + [O + 'objpy/formatfloat.o', '../src/inflate.c', '-lm'], capture_output=True, text=True)
check('the harness builds', r.returncode == 0, r.stderr)
def run(text, **env):
    with tempfile.TemporaryDirectory(dir=D.name) as d:
        open(d + '/module.py', 'w').write(text)
        try: r = subprocess.run([EXE, d, 'from module import *', 'print("[end]")'], capture_output=True, timeout=60, env=dict(os.environ, **env), stdin=subprocess.DEVNULL)
        except subprocess.TimeoutExpired: return 'still running', '', ''
        return r.returncode, r.stdout.decode('latin1'), r.stderr.decode('latin1')
def scripts(f): return [p.split('\n', 1) for p in re.split(r'(?m)^### ', open(f).read())[1:]]
def errors(o): return re.findall(r'(?m)^!(\w+Error|KeyboardInterrupt)\b', o)
with ThreadPoolExecutor(8) as ex:
    todo = [s for s in scripts('py129hang.txt') if all(w in s[0] for w in WORDS)]
    for (n, t), (rc, o, e) in zip(todo, ex.map(lambda s: run(s[1], PY_AC='300'), todo)):
        check('AC stops: ' + n, rc == 0 and 'KeyboardInterrupt' in errors(o), (rc, o[-200:]))
    todo = [s for s in scripts('py129safe.txt') if all(w in s[0] for w in WORDS)]
    for (n, t), (rc, o, e) in zip(todo, ex.map(lambda s: run(s[1]), todo)):
        n, want = n.split(' | ')
        er = errors(o)
        # (what a module has filled stays filled: the next line of the Shell may say so too)
        check('safe: ' + n, rc == 0 and (o.endswith('[end]\n') or er[-1:] == ['MemoryError']) and (not er if want == 'ok' else er and er[0] in want.split('|')), (rc, o[-200:]))
if not WORDS:
    for n, t in (('a list', 'l=list(range(9000))'), ('an error', 'l=[0]*999\n1/0'), ('files left open', 'l=[open("f%d"%i,"w") for i in range(20)]\nfor f in l: f.write("x"*999)'),
                 ('memory full', 'l=[]\nwhile 1: l.append("x"*99)'), ('modules', 'import datetime,statistics,itertools,fractions,re,json\nprint(re.sub("a","b",json.dumps(["a"])))'), ('no such file', 'open("none.txt")')):
        rc, o, e = run(t, PY_LOOP='6')
        grown = [int(x) for x in e.split()][2:]
        check('left: %s: all the memory is back' % n, rc == 0 and len(grown) == 4 and not any(grown), (rc, e, o[-200:]))
print('py129safetest: passed %d of %d' % (passed, total))
