#!/usr/bin/env python3
"""V200PY129: the modules of the + 's Python (MicroPython 1.29): py129libtest.py [-v] [word ...]   words: only those programs
py129lib.txt: programs that use statistics, datetime, itertools, functools, string, fractions (cgos/mpy129/pylib), what
math and random have more (mathmore.h, randmore.h), cmath, json, re, struct, binascii, array, collections, heapq, sys, gc,
errno, io and time as a script does; what each prints is what the PC's own Python prints (P: decimals to 12 figures).
Then: a script's own file of a module's name goes before the module, as on 1.9.4; errors in ours do not tell our lines."""
import glob, os, re, subprocess, sys, tempfile
os.chdir(os.path.dirname(os.path.abspath(__file__)))
WORDS = [w for w in sys.argv[1:] if w != '-v']
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if VERB or not ok: print('%s %s%s' % ('ok  ' if ok else 'FAIL', name, '' if ok else '\n' + str(why)[:3000]))
P = '''def _s(x):
    if isinstance(x,float): return "%.12g"%x
    if isinstance(x,complex): return "(%.10g,%.10g)"%(x.real+0.0,x.imag+0.0)
    if type(x) is list: return "["+",".join([_s(y) for y in x])+"]"
    if type(x) is tuple: return "("+",".join([_s(y) for y in x])+")"
    return repr(x) if isinstance(x,(str,bytes)) else str(x)
def P(*a): print(*[_s(x) for x in a])
'''
D = tempfile.TemporaryDirectory()
O = '../sim/build/'
def build(out, src, inc, objs):
    r = subprocess.run(['gcc', '-w', '-O1', '-DM2_HOST', '-DNDEBUG', '-I' + inc, '-o', D.name + '/' + out, src] + objs + ['-lm'], capture_output=True, text=True)
    check('the harness %s builds' % out, r.returncode == 0, r.stderr[-600:])
build('new', 'pyharness129.c', '../mpy129', glob.glob(O + 'objpy129/*.o') + [O + 'objpy/formatfloat.o', '../src/inflate.c'])
build('old', 'pyharness.c', '../mpy', glob.glob(O + 'objpy/*.o'))
def run(exe, files, *lines):
    with tempfile.TemporaryDirectory(dir=D.name) as d:
        for n, t in files.items(): open(os.path.join(d, n), 'w').write(t)
        return subprocess.run([D.name + '/' + exe, d] + list(lines), capture_output=True, timeout=60).stdout.decode('latin1')
for part in re.split(r'(?m)^### ', open('py129lib.txt').read())[1:]:
    name, text = part.split('\n', 1)
    if not all(w in name for w in WORDS): continue
    text = P + text
    pc = subprocess.run([sys.executable, '-W', 'ignore', '-'], input=text, capture_output=True, text=True)
    got = run('new', {'t.py': text}, 'import t')
    a, b = got.split('\n'), pc.stdout.split('\n')
    i = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b)) - 1)
    check(name, pc.returncode == 0 and pc.stdout.count('\n') and got == pc.stdout, '%shere %s\nPC   %s' % (pc.stderr[-400:], '\n'.join(a[i:i + 4]), b[i]))
if not WORDS:
    #--- our own text: it is what tools/mkpylib.py makes of pylib/ -------------------------------------
    sys.path.insert(0, '../tools')
    sys.dont_write_bytecode = True
    here = os.getcwd()
    import mkpylib
    raw = {os.path.basename(f)[:-3]: mkpylib.small(open(f).read()) for f in glob.glob('mpy129/pylib/*.py')}
    c = open('mpy129/pylib.c').read()
    os.chdir(here)
    import zlib
    was = {n: zlib.decompress(bytes(int(x) for x in b.replace('\n', '').replace(' ', '').strip(',').split(','))).decode()
           for n, b in re.findall(r'uint8_t const z_(\w+)\[\d+\] = \{(.*?)\};', c, re.S)}
    check('pylib.c is made from pylib/', raw == was, [n for n in raw if raw[n] != was.get(n)])
    #--- a script's own file of the name ----------------------------------------------------------------
    for n in ['statistics', 'datetime', 'itertools', 'functools', 'string', 'fractions', 'cmath', 'os', 'time', 'json', 're', 'struct', 'binascii', 'array', 'collections', 'heapq', 'sys', 'io', 'gc',
              'errno', 'random', 'math', 'casioplot', 'builtins', 'uos', 'utime', 'ujson', 'urandom', 'ucollections', 'micropython', 'umath', 'uarray', 'uio', 'usys', 'numbers', 'typing']:
        t = ({n + '.py': 'mine=5\n', 'm.py': 'import %s\nprint("mine" in dir(%s))\nfrom %s import mine\nprint(mine)\n' % (n, n, n)}, 'import m')
        a, b = run('old', *t), run('new', *t)
        check('own file %s.py' % n, a == b and a, 'old %s\nnew %s' % (a, b))
    for n in ('statistics', 'datetime', 'itertools', 'functools', 'string', 'fractions', 'cmath', 'time', 'json', 're', 'struct', 'binascii', 'array', 'collections', 'heapq', 'sys', 'io', 'gc', 'errno'):
        o = run('new', {}, 'import %s' % n, 'from %s import *' % n, 'print(type(%s))' % n if n != 'array' else 'print("<module>")')
        check('import %s in the Shell' % n, '!' not in o and 'module' in o or n in ('time', 'datetime') and '!' not in o, o)
    o = run('new', {'m.py': 'from statistics import mean\nmean([])\n'}, 'import m')
    check('an error inside ours: only the script\'s own line', o == '!File "m.py", line 2, in <module>\n!StatisticsError: mean requires at least one data point\n', o)
print('py129libtest: passed %d of %d' % (passed, total))
