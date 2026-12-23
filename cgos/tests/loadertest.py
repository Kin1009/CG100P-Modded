#!/usr/bin/env python3
"""Does the Casio Unlocked loader copy CGOS.g3a to RAM? Its rule (cu-loader, src/launch.c): the file without its header (G3A_HEADER) is
at most CODE_MAX bytes. A larger file runs from flash, which only the giac build is made for, or an older loader says "It's too big".
On 23 Dec 2026, in the emulated calculator, a file of 3,633,152 bytes started and one of 3,633,153 was refused.
The other places that say the limit (ROM_K, CI, the documents) have to say the same.
    tests/loadertest.py [ADD-IN.g3a]        CU_LOADER=a cu-loader checkout (../../../cu-loader, ~/dev/cu-loader): its numbers are compared too
Prints 'passed N of M'."""
import os, re, struct, sys
g3a = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else None
os.chdir(os.path.dirname(os.path.abspath(__file__)))
g3a = g3a or '../CGOS.g3a'
G3A_HEADER, CODE_MAX = 0x7000, 0x370000
MOST = G3A_HEADER + CODE_MAX
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok: print('FAIL', name, info)
read = lambda p: open(p, encoding='utf-8').read()
copied = lambda size: size - G3A_HEADER <= CODE_MAX              # (launch.c: size -= G3A_HEADER; if(size > CODE_MAX) from flash)
check('the most is 3,633,152 bytes', copied(MOST) and not copied(MOST + 1) and MOST == 3633152 == 3548 << 10, MOST)
if os.path.exists(g3a):
    b = open(g3a, 'rb').read()
    check('CGOS.g3a: the loader copies it to RAM', copied(len(b)), '%d bytes, %d too many' % (len(b), len(b) - MOST))
    check('CGOS.g3a: header, image, 4 bytes of checksum', struct.unpack('>I', b[0x2e:0x32])[0] + G3A_HEADER + 4 == len(b) and b[-4:] == b[0x20:0x24], len(b))
    print('CGOS.g3a: %d bytes, %d left' % (len(b), MOST - len(b)))
else: print('no CGOS.g3a: ./build.sh cgos')
check('ROM_K: the linker allows no larger image', re.findall(r'ROM_K (\d+)', read('../CMakeLists.txt')) == [str(CODE_MAX >> 10)])
check('CI looks for the same number', re.findall(r'-le (\d+) \]', read('../../.github/workflows/build.yml')) == [str(MOST)])
for f in ('../../AGENTS.md', '../../docs/DEVELOPING.md'): check(f[6:] + ' says it', '3,633,152' in read(f) and '3,584,000' not in read(f))
src = next((d + '/src/' for d in (os.environ.get('CU_LOADER', ''), '../../../cu-loader', os.path.expanduser('~/dev/cu-loader')) if d and os.path.exists(d + '/src/loader.h')), None)
if src:
    n = {k: int(v, 16) for k, v in re.findall(r'#define (G3A_HEADER|CODE_MAX)\s+(0x\w+)', read(src + 'loader.h'))}
    c = re.sub(r'/\*.*?\*/', '', read(src + 'launch.c'), flags=re.S)
    if n == dict(G3A_HEADER=G3A_HEADER, CODE_MAX=CODE_MAX) and re.search(r'size -= G3A_HEADER;\s*if \(size > CODE_MAX\)', c): print("cu-loader's own numbers and rule: the same")
    else: check("cu-loader's own numbers and rule", False, n)        # (counted only then: not every PC has it)
else: print('no cu-loader next to this checkout: its numbers were not compared')
print('loadertest: passed %d of %d' % (passed, total))
sys.exit(passed != total)
