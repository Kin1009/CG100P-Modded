#!/usr/bin/env python3
"""V110COLOUR: the optional 18-bit colour of the shared base (lib/opt/colour18.c, lib/cg.h; REPORT-v110colour.md).
1. os        OS 02.20's panel start-up sends pixel format 5 (16 bits) by command 0x3A, and nowhere else in the OS is
             that command sent; ID 50 and 82 take that path
2. source    the format changes only with the interrupts masked; CG100+ has none of it linked in
3. emulator  the demo (colour18/) in cgemu under Casio's OS and the loader: exact 18-bit pixels, a popup, a file, leaving,
             the kill chord, a crash right after an 18-bit frame, a panel with another ID: every 18-bit format is taken
             back with the interrupts masked all through, and the OS never writes to a panel in the wrong format
Needs: cgos/CGOS.g3a's build, cgemu's branch v110colour, the PRIVATE flash of v101emu.py. The demo is built here.
  python3 tests/v110colourtest.py [-v]"""
import hashlib, os, re, shutil, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import v101emu
VERB = '-v' in sys.argv
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
H = os.path.expanduser('~')
WORK = os.environ.get('CG_COLOUR_WORK', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'out', 'v110colour'))    # a folder a lane
EMU = os.environ.get('CG_COLOUR_EMU', os.path.join(H, 'dev/cg100/casio-emu/casio-cg50-v110colour/emu_go'))
NM = os.path.join(H, 'dev/cg100/toolchain-v1hw/bin/sh-elf-nm')
OS = os.environ.get('CG100_OS', os.path.join(H, 'dev/cg100/os-images/os-2.20.bin'))
W, HT = 396, 224
passed = total = 0


def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, info))


def done():
    print('passed %d of %d' % (passed, total))
    sys.exit(0 if passed == total else 1)


# --- 1. the OS
img = open(OS, 'rb').read()
u16 = lambda a: struct.unpack_from('>H', img, a - 0x80000000)[0]
check('OS: 0x8007416C sends command 0x3A (mov #58,r4; bsr 0x80075090) ...', u16(0x8007416C) == 0xE43A
      and u16(0x8007416E) >> 12 == 0xB and 0x8007416E + 4 + 2 * (u16(0x8007416E) & 0xFFF) == 0x80075090)
check('OS: ... with 5: 16 bits a pixel', u16(0x80074174) == 0xE405 and u16(0x80074176) == 0x2E41)
check('OS: panel IDs 50 and 82 take that path', (u16(0x80073FDE), u16(0x80073FE4)) == (0x8832, 0x8852)
      and u16(0x80073FE0) >> 8 == 0x89 and u16(0x80073FE6) >> 8 == 0x89)


def sends(a):
    """does the code at a (mov #58,r4) call the panel's command routine next?"""
    for b in range(a - 6, a + 8, 2):
        w = u16(b)
        if w >> 12 == 0xB and b + 4 + 2 * ((w & 0xFFF) - (0x1000 if w & 0x800 else 0)) == 0x80075090: return True
        if w >> 12 == 0xD:
            p = (b & ~3) + 4 + 4 * (w & 0xFF)
            if p - 0x80000000 + 4 <= len(img) and struct.unpack_from('>I', img, p - 0x80000000)[0] == 0x80075090:
                return True
    return False


hits = [a for a in range(0x80020000, 0x80400000, 2) if u16(a) == 0xE43A and sends(a)]
check('OS: no other code sends it', hits == [0x8007416C], [hex(a) for a in hits])

# --- 2. the source
src = open(os.path.join(ROOT, 'lib/opt/colour18.c')).read()
fn = lambda n: re.search(r'^static void %s\(.*?^}' % n, src, re.S | re.M).group(0)
b, p = fn('band'), fn('probe')
for n, t in (('band', b), ('probe', p)):
    i = [t.index(s) for s in ('take();', 'format(FORMAT_18);', 'format(FORMAT_OS);', 'cpu_atomic_end();')]
    check('%s(): masked, 18-bit, the OS\'s, unmasked, in that order' % n, i == sorted(i))
check('18-bit is set nowhere else', src.count('format(FORMAT_18)') == 2)
elf = os.path.join(ROOT, 'cgos/build-cg/cgos')
sym = subprocess.run([NM, elf], capture_output=True, text=True)
check('CG100+: built, and nothing of colour18.c is in it', sym.returncode == 0 and len(sym.stdout) > 10000
      and 'colour18' not in sym.stdout, elf)

# --- 3. the emulator
env = dict(os.environ, PATH=os.path.join(H, '.local/go/bin') + ':' + os.environ['PATH'])
r = subprocess.run(['./build.sh', 'colour18'], cwd=ROOT, env=env, capture_output=True, text=True)
g3a, demo = os.path.join(ROOT, 'colour18/Colour18.g3a'), os.path.join(ROOT, 'colour18/build-cg/colour18')
check('the demo builds without a warning', r.returncode == 0 and 'warning' not in r.stdout + r.stderr,
      (r.stdout + r.stderr)[-300:] if r.returncode else '')
need = [f for f in (EMU, v101emu.FLASH, v101emu.MPM, g3a) if not os.path.exists(f)]
check('the emulator, its flash, the loader', not need, need)
if need: done()
os.makedirs(os.path.join(WORK, 'drv-src'), exist_ok=True)
os.chmod(WORK, 0o700)
shutil.copy(os.path.join(HERE, 'v110colour_emu/main.go'), os.path.join(WORK, 'drv-src'))
open(os.path.join(WORK, 'drv-src/go.mod'), 'w').write(
    'module drv\n\ngo 1.26\n\nrequire cg50emu v0.0.0\n\nreplace cg50emu => %s\n' % EMU)
subprocess.run([v101emu.GO, 'build', '-o', '../drv', '.'], cwd=os.path.join(WORK, 'drv-src'), check=True, env=env)


def drv(*steps):
    r = subprocess.run([os.path.join(WORK, 'drv'), v101emu.FLASH] + list(steps), cwd=WORK, capture_output=True, text=True,
                       timeout=1500)
    return r.stdout + r.stderr


def panel(name):
    d = open(os.path.join(WORK, name + '.raw'), 'rb').read()
    return struct.unpack('>%dI' % (W * HT), d)


def formats(out):
    """[(now, OS writes in the wrong format, [(value, mask, cycles)])] of each formats step"""
    return [(int(a), int(b), [tuple(map(int, c.split('/'))) for c in l.split()])
            for a, b, l in re.findall(r'^formats (\d+) (\d+) ?(.*)$', out, re.M)]


def safe(name, f, least):
    now, os18, l = f
    pairs = list(zip(l[::2], l[1::2]))
    check(name + ': 18-bit is always taken back, interrupts masked at both ends, a band at a time', now == 5 and os18 == 0
          and len(l) % 2 == 0 and len(pairs) >= least
          and all(a[:2] == (6, 15) and b[:2] == (5, 15) and b[2] - a[2] < 20000 for a, b in pairs),     # (a band: ~6,300 emulated instructions)
          'now %d, OS %d, %d changes' % (now, os18, len(l)))


key = hashlib.sha256(b''.join(open(f, 'rb').read() for f in (v101emu.FLASH, v101emu.MPM, os.path.join(WORK, 'drv')))).hexdigest()
kf = os.path.join(WORK, 'base.key')
if not (os.path.exists(kf) and open(kf).read() == key and os.path.exists(os.path.join(WORK, 'base.state'))):
    out = drv('boot', 'panel=home0.raw', 'formats', 'wait=1500', 'put=%s:mpm.bin' % v101emu.MPM, 'wait=500', 'save=base.state')
    open(os.path.join(WORK, 'boot.txt'), 'w').write(out)
    open(kf, 'w').write(key)
f = formats(open(os.path.join(WORK, 'boot.txt')).read())
check('a cold start: the OS sets the format to 5 and to nothing else', f and f[0][0] == 5 and f[0][2]
      and all(v == 5 for v, _, _ in f[0][2]), f)

START = ['load=base.state', 'put=%s:Colour18.g3a' % g3a, 'launch=Colour18.g3a']
drv(*START, 'save=demo.state', 'panel=p1.raw')
D = 'load=demo.state'
out = drv(*START, 'formats', 'RIGHT', 'formats', 'panel=p2.raw', 'OK', 'formats', 'panel=p2b.raw', 'RIGHT', 'formats',
          'panel=p3.raw', 'OK', 'formats', 'panel=pop.raw', 'OK', 'wait=1500', 'formats', 'panel=p3b.raw',
          'BACK', 'wait=1500', 'formats', 'BACK', 'wait=3000', 'panel=home1.raw', 'formats')
f = formats(out)
check('the demo runs to the end', len(f) == 8 and 'FAULT' not in out, out[-300:])
if len(f) != 8: done()
safe('start (measuring: 25 frames, page 1)', f[0], 1 + 26 * 7)
safe('page 2', f[1], 7)
check('page 2 in 16-bit: dupdate() needs no change of format', f[2] == (5, 0, []), f[2][:2])
safe('page 3', f[3], 7)
check('a popup right after an 18-bit frame: 16-bit, no change needed', f[4] == (5, 0, []), f[4][:2])
safe('a file written and read between 18-bit frames', f[5], 14)
check('leaving: the format is the OS\'s, the OS changes nothing', f[6] == (5, 0, []) and f[7] == (5, 0, []), f[6:])
check('Casio\'s HOME after it, the same pixels as before', panel('home1') == panel('home0'))

p1 = panel('p1')
bad = 0
for i, (kr, kg, kb) in enumerate(((1, 0, 0), (0, 1, 0), (0, 0, 1), (1, 1, 1))):
    for x in range(336):
        v = x * 128 // 336
        six, five = v >> 2, (v >> 3) << 1 | v >> 7
        want18 = kr * six << 12 | kg * six << 6 | kb * six
        want16 = kr * five << 12 | kg * six << 6 | kb * five
        for y in range(17):
            bad += p1[W * (32 + 38 * i + y) + 52 + x] != want16
            bad += p1[W * (49 + 38 * i + y) + 52 + x] != want18
check('page 1: every pixel of the eight bars', bad == 0, bad)
grey = [len(set(p1[W * y + 52:W * y + 388])) for y in (150, 170)]
check('page 1: grey in 32 steps, in 16-bit 32 with only 16 of red and blue', grey[1] == 32
      and len({c >> 12 for c in p1[W * 150 + 52:W * 150 + 388]}) == 16, grey)
p2, p2b = panel('p2'), panel('p2b')


def sky(x, y):
    d, s = y * 256 // HT, x * 64 // W
    return 12 + d * 150 // 256 + s // 2, 16 + d * 70 // 256, 60 + d * 40 // 256 - s // 4


wide = lambda v: (v >> 3) << 1 | v >> 7
want18 = [(r >> 2) << 12 | (g >> 2) << 6 | b >> 2 for y in range(204) for x in range(W) for r, g, b in [sky(x, y)]]
want16 = [wide(r) << 12 | (g >> 2) << 6 | wide(b) for y in range(204) for x in range(W) for r, g, b in [sky(x, y)]]
check('page 2: the whole picture, 18 bits a pixel', list(p2[:W * 204]) == want18)
check('page 2: OK: the same in 16-bit', list(p2b[:W * 204]) == want16)
check('page 2: 18-bit has at least twice the colours', len(set(want18)) >= 2 * len(set(want16)),
      (len(set(want18)), len(set(want16))))
bar = 6 << 12 | 8 << 6 | 12     # the title bar, C_RGB(3, 4, 6)
for n in ('p3', 'pop', 'p3b'):
    q = panel(n)
    check('%s: the title bar and the white page are where they belong' % n, q[W * 3 + 300] == bar and q[W * 180 + 200] == 0x3FFFF)
check('page 3: the file check says done (a line more than before)', panel('p3') != panel('p3b')
      and sum(c != 0x3FFFF for c in panel('p3b')[W * 140:W * 165]) > 200)

# the kill chord: SHIFT 7 3 AC held 2 s
out = drv(D, 'down=SHIFT', 'down=7', 'down=3', 'down=AC', 'wait=2600', 'up=SHIFT', 'up=7', 'up=3', 'up=AC', 'wait=2500',
          'formats', 'panel=chord.raw')
f = formats(out)
check('the kill chord: out of the add-in, the OS\'s format', len(f) == 1 and f[0][:2] == (5, 0) and 'FAULT' not in out
      and panel('chord') != p1, out[-200:])

# a crash: check() starts with an illegal instruction; the page before it was an 18-bit frame
a = [l.split() for l in subprocess.run([NM, demo], capture_output=True, text=True).stdout.splitlines()]
at = [s[0] for s in a if s[-1] in ('_file_write',)]
out = drv(D, 'LEFT', 'poke=%s:FFFDFFFD' % at[0], 'OK', 'panel=c0.raw', 'OK', 'wait=1500', 'formats', 'panel=crash.raw', 'AC',
          'wait=2500', 'formats', 'BACK', 'wait=3000', 'panel=home2.raw', 'formats')
f = formats(out)
ok = len(f) == 3 and 'FAULT' not in out
check('a crash after an 18-bit frame: runs on', ok, out[-300:])
if ok:
    q = panel('crash')
    safe('up to the crash', f[0], 14)
    check('the crash screen: 16-bit, in place (black title over a white page)', q[W * 1 + 390] == 0 and q[W * 14 + 390] == 0
          and q[W * 17 + 390] == 0x3FFFF and q[W * 223 + 395] == 0x3FFFF)
    check('AC there, then HOME: the OS\'s format all the way, the same pixels', f[1] == (5, 0, []) and f[2] == (5, 0, [])
          and panel('home2') == panel('home0'))

# a panel with another ID: 16-bit, its format is never touched
out = drv('load=base.state', 'put=%s:Colour18.g3a' % g3a, 'TOOLS', 'panelid=99', 'EXE', 'wait=6000', 'formats')
f = formats(out)
check('a panel it does not know: the format is never sent', len(f) == 1 and f[0] == (5, 0, []) and 'FAULT' not in out, out[-200:])
done()
