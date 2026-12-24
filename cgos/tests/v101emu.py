"""V101FIX: the cgemu harness of v101boottest, v101settest and v101darktest.

The real chain as on Sayer's calculator: Casio's OS 02.20 with the storage unlock and the Casio Unlocked loader as
1.0.0 installs them (cu-loader v1release), from a PRIVATE flash: that OS image spliced into Sayer's dump
(~/dev/cg100/v101fix/p100/flash-100.bin; Casio's bytes, never in a repo), the loader's mpm.bin, and a CG100+
build put in the storage and started from the loader's list as on the calculator. The driver
(tests/v101boot_emu/main.go) is built into WORK (mode 700: Casio's frames and states stay there)."""
import hashlib, os, shutil, subprocess
import partfiles
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
HOMED = os.path.expanduser('~')
WORK = os.environ.get('CG_V101_WORK', os.path.join(HERE, 'out', 'v101emu'))    # a folder a worktree: lanes run at once
FLASH = os.environ.get('CG_V101_FLASH', os.path.join(HOMED, 'dev/cg100/v101fix/p100/flash-100.bin'))
EMU_GO = os.environ.get('CG_EMU_GO', os.path.join(HOMED, 'dev/cg100/casio-emu/casio-cg50/emu_go'))
MPM = os.environ.get('CU_MPM', os.path.join(HOMED, 'dev/cu-loader-v1release/build/mpm.bin'))
GO = shutil.which('go') or os.path.join(HOMED, '.local/go/bin/go')
NORMAL = os.path.join(HERE, '..', 'CGOS.g3a')
GIAC = os.path.join(HERE, '..', 'CGOS-giac.g3a')
# the welcome tour: pages 1-6 (OK), then on its choices the focus is on Start: OK keeps the choices (Start in
# CG100+ Off), UP OK DOWN OK turns Start in CG100+ On first
# V110FIXES: Full Screen is On for a new setup: the suites' frames are Casio's frame, so it goes Off first (4 UP
# from Start, OK, back down to Start); TOUR_PAGE leaves it as a new user has it
TOUR_PAGE = ['OK', 'wait=300'] * 6 + ['wait=500']
TOUR = TOUR_PAGE + ['UP', 'wait=300'] * 4 + ['OK', 'wait=500'] + ['DOWN', 'wait=300'] * 4
TOUR_START_OFF = TOUR + ['OK', 'wait=3000']
TOUR_START_ON = TOUR + ['UP', 'wait=300', 'UP', 'wait=300', 'OK', 'wait=500', 'DOWN', 'wait=300', 'DOWN', 'wait=300', 'OK', 'wait=3000']   # V102: Question on HOME is the row above Start


# V110FIXES: from HOME, CG100+'s settings on Casio's pages: Display Settings with Theme lit; Power Properties with
# Start in CG100+ lit (OK: its list, 1 On, 2 Off)
def sysrow(n): return ['TAN', 'wait=1500'] + ['DOWN', 'wait=300'] * n + ['EXE', 'wait=1500']
SYS_THEME = sysrow(4) + ['DOWN', 'wait=300']
SYS_START = sysrow(5) + ['UP', 'wait=300']


def missing():
    return [p for p in (GO, EMU_GO, FLASH, MPM) if not os.path.exists(p)]


def sha(*paths):
    h = hashlib.sha256()
    for p in paths:
        h.update(open(p, 'rb').read() if os.path.exists(p) else p.encode())
    return h.hexdigest()


def build():
    os.makedirs(WORK, exist_ok=True)
    os.chmod(WORK, 0o700)
    src = os.path.join(HERE, 'v101boot_emu', 'main.go')
    bd = os.path.join(WORK, 'drv-src')
    os.makedirs(bd, exist_ok=True)
    gomod = 'module drv\n\ngo 1.26\n\nrequire cg50emu v0.0.0\n\nreplace cg50emu => %s\n' % EMU_GO
    exe = os.path.join(WORK, 'drv')
    if (not os.path.exists(exe) or not os.path.exists(os.path.join(bd, 'main.go'))
            or open(os.path.join(bd, 'main.go')).read() != open(src).read()
            or open(os.path.join(bd, 'go.mod')).read() != gomod):
        shutil.copy(src, os.path.join(bd, 'main.go'))
        open(os.path.join(bd, 'go.mod'), 'w').write(gomod)
        subprocess.run([GO, 'build', '-o', exe, '.'], cwd=bd, check=True)


def drv(*steps, flash=None):
    p = subprocess.run([os.path.join(WORK, 'drv'), flash or FLASH] + [s for s in steps if s], capture_output=True,
                       timeout=3600, cwd=WORK)
    return p.stdout.decode('latin1') + p.stderr.decode('latin1')


def cached(name, key, make):
    """a state in WORK, made again when its key (the inputs' hashes) changes"""
    st, kf = os.path.join(WORK, name + '.state'), os.path.join(WORK, name + '.key')
    if not os.path.exists(st) or not os.path.exists(kf) or open(kf).read() != key:
        make(st)
        open(kf, 'w').write(key)
    return st


# V200COUNTRY: a new CG100+ starts in the OS's country, International in this flash: the suites' keys are the United
# Kingdom's, so Casio's own System > Country is set to it first, and an off has the OS save it (SHIFT AC, ON)
CASIO_UK = (['LPAR', 'wait=1500'] + ['DOWN', 'wait=300'] * 3 + ['OK', 'wait=800', 'OK', 'wait=800', '3', 'wait=800', 'HOME', 'wait=1500',
             'SHIFT', 'press=AC', 'wait=8000', 'press=ON', 'wait=4000'])


def base():
    """Casio's HOME after a cold start, set to the United Kingdom, the 1.0.0 loader in the storage"""
    return cached('base', sha(FLASH, MPM, os.path.join(WORK, 'drv'), ' '.join(CASIO_UK)),
                  lambda st: drv('boot', 'wait=1500', *CASIO_UK, 'put=%s:mpm.bin' % MPM, 'wait=500', 'save=' + st))


def installed(g3a, name, tour):
    """g3a put in the storage as CGOS.g3a and started from the loader's list; the welcome tour done with tour's keys:
    CG100+'s HOME"""
    b = base()
    return cached(name, sha(b, g3a, ' '.join(tour), *partfiles.paths(g3a)),
                  lambda st: drv('load=' + b, *partfiles.puts(g3a), 'put=%s:CGOS.g3a' % g3a, 'launch=CGOS.g3a', 'wait=2000', *tour, 'save=' + st))


def shot(name):
    return os.path.join(WORK, 'shots', name + '.png')


def px(path):
    return list(Image.open(path).convert('RGB').getdata())


def same(a, b):
    return os.path.exists(a) and os.path.exists(b) and px(a) == px(b)


def diff(a, b):
    if not (os.path.exists(a) and os.path.exists(b)):
        return -1
    return sum(x != y for x, y in zip(px(a), px(b)))
