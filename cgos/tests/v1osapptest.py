#!/usr/bin/env python3
r"""V1OSAPP: HOME's icons for the apps CG100+ doesn't build open Casio's OWN app (REPORT-v1osapp.md).

Sayer, 18 Dec: Spreadsheet, Geometry, Prob Sim, Conic Graphs, Python and E-CON5 on CG100+'s HOME open Casio's
app (the real OS 02.20 is still on the calculator under CG100+) instead of "Not built yet". CG100+ ends as when
it is left (state and variables saved), asks the loader (cu-loader branch v1osapp: info tag 0x21, exit code
-0x4F) to open the OS app by its name, and the loader has Casio's HOME open it as EXE on its icon would (HOME's
own checks, Exam Mode's included). HOME, then TOOLS goes straight back into CG100+.

1. sim      SIM_OSAPP=1 (a loader with tag 0x21): each of the six from its badge, extras on and off (SIM_VANILLA),
            asks for the right OS app and leaves CG100+ with the variables saved; the arrows + EXE way too
2. page     no tag 0x21 (an older loader): a short page "Leave CG100+ and open <app> / from Casio's HOME",
            HOME or BACK back to CG100+'s HOME
3. stubs    Financial, Dyna Graph and 3D Graph keep "Not built yet" (never handed over)
4. src      the wiring: the request after cg_quit(), the key released first (lib/keys.c's wait), the exit code
            an int8 (gint keeps main()'s value as int8_t), cu-loader's constants the same
5. emu      cgemu with Casio's OS 02.20 (Sayer's dump, PRIVATE: ~/dev/cg100/v1osapp, mode 700, never in a repo),
            the v1osapp mpm.bin and this CGOS.g3a: each app's first screen is the one EXE on its icon in Casio's
            HOME gives (and the scrape's reference frame, E-CON5's excepted: the web emulator's "Not supported"),
            one key posted, the return record; HOME then TOOLS back into CG100+ (the record erased); a held key
            doesn't reach Casio's app; Python's whole heap used and the record still there; a cold start with
            Start in CG100+ On (the v1hooks OS image spliced into the dump); an older loader shows the page
    python3 tests/v1osapptest.py [-v] [--previews]   --previews: PNGs in shots/v1osapp/"""
import os, re, sys, struct, hashlib, subprocess, tempfile, shutil
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
SIM = '../sim/build/sim'
V = '-v' in sys.argv
PREVIEWS = '--previews' in sys.argv
HOMED = os.path.expanduser('~')
WORK = os.environ.get('CG_OSAPP_WORK', os.path.join(HOMED, 'dev/cg100/v1osapp'))
EMU_GO = os.environ.get('CG_EMU_GO', os.path.join(HOMED, 'dev/cg100/casio-emu/casio-cg50/emu_go'))
DUMP = os.environ.get('CG_EMU_DUMP', os.path.join(HOMED, 'dev/cg100/casio-emu/dump/flash_full.bin'))
CUL = os.environ.get('CU_LOADER', os.path.join(HOMED, 'dev/cu-loader-v1osapp'))
CU_OLD = os.environ.get('CU_OLD_MPM', os.path.join(HOMED, 'dev/cu-loader-v1hooks/build/mpm.bin'))
SCRAPE = os.path.join(os.environ.get('CG_REF', os.path.join(HOMED, 'dev/cg100/emu/ref')), 'scrape', 'frames')   # run.sh's REF
passed = total = 0


def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok:
        print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, str(why)[:300]))


def sim(keys, extra=None, store=None):
    env = dict(os.environ, SIM_APP='os', SIM_RAD='1', SIM_TEXTLOG='1')
    for k in ('SIM_VANILLA', 'SIM_STORE', 'SIM_THEME', 'SIM_FULL', 'SIM_PANEL', 'SIM_OSAPP', 'SIM_LOWER', 'SIM_ONBOARD'):
        env.pop(k, None)
    if store:
        env['SIM_STORE'] = store
    env.update(extra or {})
    p = subprocess.run([SIM] + keys.split(), env=env, capture_output=True, timeout=300)
    return p.stdout, p.stderr.decode('latin1')


def last(err):
    i = err.rfind('\nKEY ')
    return err[i:] if i >= 0 else err


def texts(err):
    return [l.split(' ', 3)[3] for l in last(err).splitlines() if l.startswith('TEXT ') and len(l.split(' ', 3)) == 4]


def ppm(out):
    m = re.match(rb'P6\s+(\d+)\s+(\d+)\s+255\s', out)
    return (int(m.group(1)), int(m.group(2)), out[m.end():]) if m else (0, 0, b'')


# app: (CG100+'s badge key, its name, the OS's name, Casio's HOME position in the dump's Country order, scrape frame)
APPS = {
    'sheet':   ('FRAC',  'Spreadsheet',  '@SSHEET',  3,  'a151f8e1'),
    'conic':   ('8',     'Conic Graphs', '@CONICS',  6,  '50aed0f9'),
    'python':  ('POW',   'Python',       '@PYTHON',  11, '2db557b6'),
    'geom':    ('COMMA', 'Geometry',     '@GEOM',    14, '7dbafa72'),
    'probsim': ('SIN',   'Prob Sim',     '@PROBSIM', 16, '57e859f0'),
    'econ':    ('RPAR',  'E-CON5',       '@E-CON5',  17, None),     # the scrape's frame is the web emulator's "Not supported"
}
STUBS = {'9': '3D Graph', 'XTT': 'Dyna Graph', 'EXP': 'Financial'}

# 1. sim: the hand-over ---------------------------------------------------------------------------
jobs = {}
for n, (k, name, osn, pos, ref) in APPS.items():
    jobs[n] = (k, {'SIM_OSAPP': '1'})
    jobs[n + '/vanilla'] = (k, {'SIM_OSAPP': '1', 'SIM_VANILLA': '1'})
    jobs[n + '/page'] = (k, {})
jobs['sheet/arrows'] = ('DOWN DOWN RIGHT RIGHT EXE', {'SIM_OSAPP': '1'})
jobs['sheet/page-back'] = ('FRAC BACK', {})
jobs['sheet/page-home'] = ('FRAC HOME', {})
jobs['sheet/page-vanilla'] = ('FRAC', {'SIM_VANILLA': '1'})
jobs['sheet/home-on-it'] = ('DOWN DOWN RIGHT RIGHT', {})
for k in STUBS:
    jobs['stub/' + k] = (k, {'SIM_OSAPP': '1'})
with ThreadPoolExecutor(8) as ex:
    res = dict(zip(jobs, ex.map(lambda j: sim(*j), jobs.values())))
saved = []
for keys in ('1 PLUS 2 EXE HOME', '1 PLUS 2 EXE HOME FRAC'):     # Calculate's history: written as CG100+ ends
    with tempfile.TemporaryDirectory() as st:
        sim(keys, {'SIM_OSAPP': '1'}, store=st)
        saved.append(sorted(os.listdir(st)))


def osapp(err):
    return re.findall(r'^OSAPP (\S+)$', err, re.M)


for n, (k, name, osn, pos, ref) in APPS.items():
    for mode in ('', '/vanilla'):
        out, err = res[n + mode]
        check('sim %s%s: %s asks for %s once and CG100+ ends' % (n, mode, k, osn),
              osapp(err) == [osn] and 'LEAVE CG100+' in err and 'Not built yet' not in err, osapp(err))
out, err = res['sheet/arrows']
check('sim sheet: DOWN DOWN RIGHT RIGHT EXE (the cursor on it) asks for @SSHEET', osapp(err) == ['@SSHEET'], osapp(err))
check('sim: the hand-over saves as leaving CG100+ does (Calculate\'s history: CG100P.VAR, not there before)',
      'CG100P.VAR' not in saved[0] and 'CG100P.VAR' in saved[1], saved)

# 2. page: an older loader ----------------------------------------------------------------------
for n, (k, name, osn, pos, ref) in APPS.items():
    out, err = res[n + '/page']
    t = texts(err)
    check('page %s: its name, "Leave CG100+ and open %s", "from Casio\'s HOME", "HOME or BACK returns"' % (n, name),
          not osapp(err) and name in t and 'Leave CG100+ and open ' + name in t and "from Casio's HOME" in t
          and 'HOME or BACK returns' in t, t)
for how in ('back', 'home'):
    out, err = res['sheet/page-' + how]
    check('page: %s goes back to CG100+\'s HOME, on Spreadsheet (the frame of HOME with the arrows on it)' % how.upper(),
          out and out == res['sheet/home-on-it'][0] and not osapp(err))
out, err = res['sheet/page-vanilla']
check('page: the same with the extras off (SIM_VANILLA)', 'Leave CG100+ and open Spreadsheet' in texts(err), texts(err))

# 3. stubs ----------------------------------------------------------------------------------------
for k, name in STUBS.items():
    out, err = res['stub/' + k]
    t = texts(err)
    check('stub %s: "Not built yet" even with tag 0x21' % name,
          name in t and 'Not built yet. HOME or BACK returns.' in t and not osapp(err), t)

# 4. src ------------------------------------------------------------------------------------------
mainc = open('../src/main.c').read()
appsc = open('../src/apps.c').read()
libh = open(os.path.join(ROOT, 'lib', 'cg.h')).read()
simh = open('../sim/cg.h').read()
sysc = open(os.path.join(ROOT, 'lib', 'sys.c')).read()
i = mainc.find('cg_quit();')
check('src: main.c asks for the app after cg_quit() (CG100+ has ended: saved, keys up, clock back)',
      i > 0 and 'if(os_handoff && cg_osapp_request(os_handoff))' in mainc[i:] and 'rc = CG_OSAPP_EXIT;' in mainc[i:])
m = re.search(r'static os_next_t casio_app\(.*?\n\}', appsc, re.S)
check('src: casio_app waits with lib/keys.c\'s (key_wait_release)() before GO_QUIT (os.h\'s macro only marks it)',
      m is not None and re.search(r'cg_osapp_available\(\)\) \{.*?\(key_wait_release\)\(\);\s*os_handoff = os_name;\s*return GO_QUIT;',
                                  m.group(0), re.S) is not None)
codes = [re.search(r'#define CG_OSAPP_EXIT\s+\((-0x[0-9A-Fa-f]+)\)', s) for s in (libh, simh)]
check('src: CG_OSAPP_EXIT the same in lib/cg.h and sim/cg.h, an int8 that is not 3 nor 0x40+n',
      all(codes) and codes[0].group(1) == codes[1].group(1) and -128 <= int(codes[0].group(1), 16) < 0)
check('src: lib/sys.c takes tag 0x21\'s buffer only aligned and in RAM, and copies a valid name with its NUL',
      'load_info_tag(0x21)' in sysc and re.search(r'0x8C000000.*0x8CFFFFF0|0x8CFFFFF0.*0x8C000000', sysc, re.S) is not None)
m = re.search(r'static uint32_t load_info_tag\(uint32_t tag\)\n\{.*?\nbool cg_osapp_request\(char const \*name\)\n\{.*?\n\}\n',
              sysc, re.S)
if m:
    fn = m.group(0).replace('a < 0x8C000000u || a > 0x8CFFFF80u', '!ram_ok(a, 64)').replace(
        'a < 0x8C000000u || a > 0x8CFFFFF0u', '!ram_ok(a, 16)').replace('(char *)(uintptr_t)a', '(char *)a')
    harness = r'''#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
static uint32_t ram[64];
static char req[20];
static bool ram_ok(uintptr_t a, int n) { return (a >= (uintptr_t)ram && a + n <= (uintptr_t)(ram + 64))
    || (a >= (uintptr_t)req && a + n <= (uintptr_t)req + 16); }
uint32_t *gint_load_info;
''' + fn.replace('uint32_t a = load_info_tag(0x21);', 'uintptr_t a = load_info_tag(0x21) ? (uintptr_t)req + load_info_tag(0x21) - 1 : 0;') + r'''
static void list(uint32_t v) { memset(ram, 0, sizeof ram); uint32_t l[] = {1, 1, 0x20, 1, 0x21, v, 0, 0};
    memcpy(ram, l, sizeof l); gint_load_info = ram; memset(req, 'x', sizeof req); }
int main(void) {
    char const *names[] = {"@SSHEET", "@E-CON5", "@3DGRAPH", "@A", "SSHEET", "@", "@ssheet", "@SSHEET.", "@ABCDEFGHIJKLMNO", "@ABCDEFGHIJKLMN", 0};
    list(1);
    printf("%d", cg_osapp_available());
    for(int i = 0; names[i]; i++) { list(1); int ok = cg_osapp_request(names[i]);
        printf("%d", ok && !strcmp(req, names[i]) ? 1 : !ok && req[0] == 'x' ? 0 : 9); }
    list(0); printf("%d", cg_osapp_available());           /* no tag 0x21 */
    list(3); printf("%d", cg_osapp_available());           /* not aligned */
    gint_load_info = 0; printf("%d", cg_osapp_available());
    list(1); ram[2] = 0; printf("%d\n", cg_osapp_available());   /* the list ends first */
    return 0;
}
'''
    with tempfile.TemporaryDirectory() as td:
        open(os.path.join(td, 'h.c'), 'w').write(harness)
        p = subprocess.run(['cc', '-o', os.path.join(td, 'h'), os.path.join(td, 'h.c')], capture_output=True, text=True)
        got = subprocess.run([os.path.join(td, 'h')], capture_output=True, text=True).stdout.strip() if not p.returncode else p.stderr
    check('lib: tag 0x21: available; @SSHEET @E-CON5 @3DGRAPH @A asked for (with the NUL), no "@", lower case, ".", '
          '16 chars refused (nothing written), 15 taken; no tag, unaligned, no list, past the end: none',
          got == '1' + '1111000001' + '0000', got)
else:
    check('lib: load_info_tag ... cg_osapp_request in lib/sys.c', False)
lh = os.path.join(CUL, 'src', 'loader.h')
oc = os.path.join(CUL, 'src', 'osapp.c')
if os.path.exists(lh) and os.path.exists(oc):
    lht, oct_ = open(lh).read(), open(oc).read()
    m2 = re.search(r'#define OSAPP_EXIT\s+\((-0x[0-9A-Fa-f]+)\)', lht)
    check('src: cu-loader v1osapp\'s OSAPP_EXIT and OSAPP_TAG are CG100+\'s',
          m2 and codes[0] and m2.group(1) == codes[0].group(1) and re.search(r'#define OSAPP_TAG\s+0x21', lht))
    check('src: cu-loader opens the app only out of Exam Mode, through HOME (home_open)',
          re.search(r'exam_state\(exam_log\(\)\) == EXAM_OFF && home_open\(', oct_) is not None)
else:
    for _ in range(2):
        check('src: cu-loader v1osapp not here (%s)' % CUL, False)

# 5. emu ------------------------------------------------------------------------------------------
GO = shutil.which('go') or os.path.join(HOMED, '.local/go/bin/go')
MPM = os.path.join(CUL, 'build', 'mpm.bin')
CUIMG = os.path.join(CUL, 'build', 'os-2.20-cu-876.bin')
STOCK = next((p for p in (os.path.join(CUL, 'testdata/os/os-2.20-stock-876.bin'),
                          os.path.join(HOMED, 'dev/cu-loader-v1hooks/testdata/os/os-2.20-stock-876.bin')) if os.path.exists(p)), '')
G3A = os.path.join(HERE, '..', 'CGOS.g3a')
GIAC = os.path.join(HERE, '..', 'CGOS-giac.g3a')              # the 1.0.0 CG100+ (tools/build-giac.sh): run from flash
GFLASH = os.environ.get('CG_GIAC_FLASH', os.path.join(HOMED, 'dev/cg100/v1giac/flash-storage.bin'))   # v1giactest's
ready = all(os.path.exists(p) for p in (GO, EMU_GO, DUMP, MPM, CUIMG, STOCK, G3A, CU_OLD, SCRAPE))
N_EMU = 28
SHOTS = os.path.join(WORK, 'shots')


def sha(*paths):
    h = hashlib.sha256()
    for p in paths:
        h.update(open(p, 'rb').read())
    return h.hexdigest()


def drv(flash, *steps):
    p = subprocess.run([os.path.join(WORK, 'drv'), flash] + list(steps), capture_output=True, timeout=600, cwd=WORK)
    return p.stdout.decode('latin1') + p.stderr.decode('latin1')


def img(path):
    from PIL import Image
    return Image.open(path).convert('RGB')


def same565(a, b):
    """pixels equal at RGB565 (the scrape's PNGs and cgemu's frame both come from RGB565)"""
    q = lambda p: (p[0] >> 3, p[1] >> 2, p[2] >> 3)
    return sum(q(x) == q(y) for x, y in zip(img(a).getdata(), img(b).getdata()))


def same(a, b):
    return list(img(a).getdata()) == list(img(b).getdata())


def posts(out, upto=None):
    """the keys put in the OS's key queue (0x8029C938), before the line starting upto (E-CON5 puts a 0 itself on HOME)"""
    if upto and upto in out:
        out = out[:out.index(upto)]
    return re.findall(r'^bpr 8029C938 r6=([0-9a-f]+)', out, re.M)


def peek(out, addr):
    m = re.findall(r'^peek %s ([0-9a-f ]+) ' % addr, out, re.M)
    return [bytes.fromhex(x.replace(' ', '')) for x in m]


def record_ok(b, name=b'CGOS.g3a'):
    if len(b) < 32 or b[:4] != b'CURT':
        return False
    h = 0x811C9DC5
    for x in b[:28]:
        h = ((h ^ x) * 0x01000193) & 0xFFFFFFFF
    return b[4:28] == name.ljust(24, b'\0') and struct.unpack('>I', b[28:32])[0] == h


def splice(flash, image, out):
    """the cu image's hooks area, blob and patched words put into a flash (the OS checksum kept right)"""
    D, I, S = bytearray(open(flash, 'rb').read()), open(image, 'rb').read(), open(STOCK, 'rb').read()
    CS = 0xB5FFF8
    rng = lambda d: sum(d[0x20000:0xB20000]) + sum(d[0xB5FEF0:CS])
    old = rng(D)
    D[0xB01000:0xB02000] = I[0xB01000:0xB02000]
    D[0xB00000:0xB00300] = I[0xB00000:0xB00300]
    for o in range(0x20000, 0xB00000, 4):
        if I[o:o + 4] != S[o:o + 4] and not 0x3A468C <= o < 0x3A4698:
            if D[o:o + 4] != S[o:o + 4]:
                return False
            D[o:o + 4] = I[o:o + 4]
    c = struct.unpack('>I', D[CS:CS + 4])[0]
    D[CS:CS + 4] = struct.pack('>I', (c + rng(D) - old) & 0xFFFFFFFF)
    fd = os.open(out, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
    os.write(fd, D)
    os.close(fd)
    return True


if ready:
    from onbcfg import seen_cfg
    os.makedirs(WORK, exist_ok=True)
    os.chmod(WORK, 0o700)                     # Casio's bytes (dump, states, frames): never in a repo
    os.makedirs(SHOTS, exist_ok=True)
    for f in os.listdir(SHOTS):
        if f.startswith('seq-sheet-'):
            os.remove(os.path.join(SHOTS, f))
    src = os.path.join(HERE, 'v1osapp_emu', 'main.go')
    bd = os.path.join(WORK, 'drv-src')
    os.makedirs(bd, exist_ok=True)
    gomod = 'module drv\n\ngo 1.26\n\nrequire cg50emu v0.0.0\n\nreplace cg50emu => %s\n' % EMU_GO
    if (not os.path.exists(os.path.join(WORK, 'drv')) or not os.path.exists(os.path.join(bd, 'main.go'))
            or open(os.path.join(bd, 'main.go')).read() != open(src).read()
            or open(os.path.join(bd, 'go.mod')).read() != gomod):
        shutil.copy(src, os.path.join(bd, 'main.go'))
        open(os.path.join(bd, 'go.mod'), 'w').write(gomod)
        subprocess.run([GO, 'build', '-o', os.path.join(WORK, 'drv'), '.'], cwd=bd, check=True)
    cfg = seen_cfg()
    state = os.path.join(WORK, 'osapp.state')
    key = sha(DUMP, MPM, G3A, cfg, os.path.join(WORK, 'drv'))
    kf = os.path.join(WORK, 'osapp.key')
    if not os.path.exists(state) or not os.path.exists(kf) or open(kf).read() != key:
        o = drv(DUMP, 'boot', 'put=%s:mpm.bin' % MPM, 'put=%s:CGOS.g3a' % G3A, 'put=%s:CG100P.CFG' % cfg, 'wait=500',
                'save=' + state)
        open(kf, 'w').write(key)
    LOAD = 'load=' + state
    L = [LOAD, 'launch=CGOS.g3a', 'wait=1500']
    S = lambda name: 'shot=' + os.path.join(SHOTS, name + '.png')
    P = lambda name: os.path.join(SHOTS, name + '.png')
    ej = {}
    for n, (k, name, osn, pos, ref) in APPS.items():
        ej['stock/' + n] = (LOAD, 'poke=8C0B130C:%04x' % pos, 'EXE', 'wait=2500', S('stock-' + n))
        ej['go/' + n] = L + ['bpr=8029C938:6', k, 'wait=2500', S('go-' + n), 'peek=8C0B130C:2', 'peek=8C7FFFE0:32',
                             'HOME', 'wait=1500', 'peek=8C0B130C:2', 'TOOLS', 'wait=6000', 'settle', S('back-' + n),
                             'peek=8C7FFFE0:32']
    ej['home'] = L + [S('cg-home')]
    ej['home-sheet'] = L + ['DOWN', 'DOWN', 'RIGHT', 'RIGHT', S('cg-home-sheet')]
    ej['arrows'] = L + ['DOWN', 'DOWN', 'RIGHT', 'RIGHT', 'EXE', 'wait=2500', S('arrows-sheet')]
    ej['seq'] = L + ['bpr=8029C938:4', 'seqname=' + os.path.join(SHOTS, 'seq-sheet'), 'press=FRAC', 'seq=10:250']
    ej['held'] = L + ['down=FRAC', 'wait=800', 'up=FRAC', 'wait=2500', S('held-sheet')]
    ej['python'] = L + ['POW', 'wait=2500', 'NEXTTAB', 'wait=2500', '9', 'POW', '9', '9', '9', '9', 'EXE', 'wait=8000',
                        S('python-memerr'), 'peek=8C7FFFE0:32', 'HOME', 'wait=1500', 'TOOLS', 'wait=6000', 'settle',
                        S('python-back'), 'peek=8C7FFFE0:32']
    ej['old'] = [LOAD, 'put=%s:mpm.bin' % CU_OLD, 'wait=300', 'launch=CGOS.g3a', 'wait=1500', 'bpr=8029C938:6', 'FRAC',
                 'wait=1500', S('old-page'), 'BACK', 'wait=1500', S('old-back')]
    with tempfile.TemporaryDirectory() as td:
        os.chmod(td, 0o700)
        cs = os.path.join(td, 'custart.bin')
        open(cs, 'wb').write(b'CUSTART1' + b'CGOS.g3a'.ljust(24, b'\0'))
        ch = os.path.join(td, 'cuhooks.bin')
        open(ch, 'wb').write(b'CUHF' + struct.pack('>HHII', 1, 1, 0, 0) + struct.pack('>HHIIIII8x', 2, 0, 0, 0, 0, 0, 0x811C9DC5))
        ff, fc = os.path.join(WORK, 'flash-files.bin'), os.path.join(WORK, 'flash-cu.bin')
        drv(DUMP, LOAD, 'put=%s:CUSTART.BIN' % cs, 'put=%s:CUHOOKS.BIN' % ch, 'wait=500', 'saveflash=' + ff)
        os.chmod(ff, 0o600)
        spliced = splice(ff, CUIMG, fc)
    gready = os.path.exists(GIAC) and os.path.exists(GFLASH)
    if gready:
        gstate = os.path.join(WORK, 'giac.state')
        key = sha(GFLASH, MPM, GIAC, cfg, os.path.join(WORK, 'drv'))
        kf = os.path.join(WORK, 'giac.key')
        if not os.path.exists(gstate) or not os.path.exists(kf) or open(kf).read() != key:
            drv(GFLASH, 'boot', 'put=%s:mpm.bin' % MPM, 'put=%s:CGOS.g3a' % GIAC, 'put=%s:CG100P.CFG' % cfg, 'wait=500',
                'save=' + gstate)
            open(kf, 'w').write(key)
        ej['giac'] = (GFLASH, 'load=' + gstate, 'launch=CGOS.g3a', 'wait=4000', S('giac-home'), 'bpr=8029C938:6', 'FRAC',
                      'wait=3000', S('giac-sheet'), 'peek=8C7FFFE0:32', 'HOME', 'wait=1500', 'TOOLS', 'wait=10000', 'settle',
                      S('giac-back'), 'peek=8C7FFFE0:32')
        ej['giac-stock'] = (GFLASH, 'load=' + gstate, 'poke=8C0B130C:0003', 'EXE', 'wait=2500', S('giac-stock'))
    if spliced:
        ej['cold'] = (fc, 'boot', S('cold-boot'), 'bpr=8029C938:6', 'FRAC', 'wait=2500', S('cold-sheet'), 'HOME', 'wait=1500',
                      'TOOLS', 'wait=6000', 'settle', S('cold-back'), 'peek=8C7FFFE0:32')
    with ThreadPoolExecutor(6) as ex:
        er = dict(zip(ej, ex.map(lambda j: drv(j[0], *j[1:]) if j[0] in (fc, GFLASH) else drv(DUMP, *j), ej.values())))
    home = P('cg-home')
    for n, (k, name, osn, pos, ref) in APPS.items():
        o = er['go/' + n]
        cur, rec = peek(o, '8C0B130C'), peek(o, '8C7FFFE0')
        check('emu %s: %s opens Casio\'s %s as EXE on its icon in Casio\'s HOME does (the same frame), one key posted (EXE), '
              'the return record' % (n, k, name),
              os.path.exists(P('go-' + n)) and same(P('go-' + n), P('stock-' + n)) and posts(o, 'peek 8C0B130C') == ['00007534']
              and cur[:1] == [struct.pack('>H', pos)] and rec[:1] and record_ok(rec[0]), (posts(o, 'peek 8C0B130C'), cur, rec[:1], o[-300:]))
        check('emu %s: HOME is Casio\'s, on it; TOOLS is CG100+\'s HOME again, the record erased' % n,
              cur[1:2] == [struct.pack('>H', pos)] and os.path.exists(P('back-' + n)) and same(P('back-' + n), home)
              and len(rec) == 2 and rec[1] == bytes(32), (cur, rec))
        if ref:
            r = os.path.join(SCRAPE, ref + '.png')
            check('emu %s: the scrape\'s reference frame (%s, RGB565)' % (n, ref),
                  os.path.exists(P('go-' + n)) and same565(P('go-' + n), r) == 384 * 216)
    check('emu: the arrows and EXE open Spreadsheet the same (the EXE not passed on: no Select Type)',
          same(P('arrows-sheet'), P('stock-sheet')))
    o = er['seq']
    seqf = sorted(f for f in os.listdir(SHOTS) if f.startswith('seq-sheet-'))
    body = lambda p: list(img(p).crop((0, 22, 384, 216)).getdata())
    hb, sb = body(P('cg-home-sheet')), body(P('stock-sheet'))
    check('emu: FRAC to Spreadsheet, a frame every 10 ms: only CG100+\'s HOME (its busy mark) then Spreadsheet, never '
          'Casio\'s HOME (EXE posted in column -6: GetKey puts nothing on the screen first)',
          seqf and all(body(os.path.join(SHOTS, f)) in (hb, sb) for f in seqf) and body(os.path.join(SHOTS, seqf[-1])) == sb
          and posts(o) == [] and re.findall(r'^bpr 8029C938 r4=([0-9a-f]+)', o, re.M) == ['fffffffa'], (seqf, o[-200:]))
    check('emu: FRAC held 0.8 s: Spreadsheet as EXE on its icon opens it (the key not passed on: no fraction mark)',
          same(P('held-sheet'), P('stock-sheet')))
    o = er['python']
    rec = peek(o, '8C7FFFE0')
    check('emu: Python\'s heap all used (9**9999: MemoryError), the record still there, TOOLS back into CG100+',
          len(rec) == 2 and record_ok(rec[0]) and rec[1] == bytes(32) and same(P('python-back'), home), rec)
    o = er['old']
    pg = P('old-page')
    sim_out, _ = sim('FRAC')
    w, h, px = ppm(sim_out)
    sp = os.path.join(SHOTS, 'sim-page.ppm')
    open(sp, 'wb').write(sim_out)
    check('emu: an older loader (v1hooks mpm.bin): the page (as the sim draws it), nothing posted',
          os.path.exists(pg) and not posts(o) and same565(pg, sp) > 0.9 * 384 * 216, posts(o))
    check('emu: an older loader: BACK is CG100+\'s HOME, on Spreadsheet',
          os.path.exists(P('old-back')) and same(P('old-back'), P('cg-home-sheet')))
    if gready:
        o = er['giac']
        rec = peek(o, '8C7FFFE0')
        check('emu giac build (the 1.0.0 CG100+, run from flash): FRAC opens Spreadsheet as EXE on its icon does, one key '
              'posted, the return record', same(P('giac-sheet'), P('giac-stock')) and posts(o, 'peek 8C7FFFE0') == ['00007534']
              and rec[:1] and record_ok(rec[0]), (posts(o), rec))
        check('emu giac build: HOME and TOOLS: its HOME again, the record erased',
              same(P('giac-back'), P('giac-home')) and rec[1:] == [bytes(32)], rec)
    else:
        for _ in range(2):
            check('emu: the giac build (%s) or v1giac\'s flash (%s) not here' % (GIAC, GFLASH), False)
    if spliced:
        o = er['cold']
        rec = peek(o, '8C7FFFE0')
        check('emu: a cold start with Start in CG100+ On (the start hook) is CG100+\'s HOME',
              'boot settled true' in o and same(P('cold-boot'), home), o[:200])
        check('emu: from there FRAC opens Casio\'s Spreadsheet as EXE on its icon does, one key posted',
              same(P('cold-sheet'), P('stock-sheet')) and posts(o) == ['00007534'], posts(o))
        check('emu: then HOME and TOOLS: CG100+\'s HOME, the record erased',
              same(P('cold-back'), home) and rec == [bytes(32)], rec)
    else:
        for _ in range(3):
            check('emu: the dump\'s OS is not the stock 02.20 at the hook sites: no cold start', False)
else:
    print('v1osapptest: no emulator here (go, %s, the dump, cu-loader v1osapp\'s build, CGOS.g3a, %s, the scrape)'
          % (EMU_GO, CU_OLD))
    for _ in range(N_EMU):
        check('emu: (not here)', False)

# previews ----------------------------------------------------------------------------------------
if PREVIEWS:
    from PIL import Image
    d = os.path.join(ROOT, 'shots', 'v1osapp')
    os.makedirs(d, exist_ok=True)
    for theme in ('light', 'dark'):
        out, _ = sim('FRAC', {'SIM_THEME': theme})
        w, h, px = ppm(out)
        Image.frombytes('RGB', (w, h), px).resize((w * 2, h * 2), Image.NEAREST).save(
            os.path.join(d, 'older-loader-page-%s.png' % theme))
    print('previews in', d)

print('v1osapptest: passed %d of %d' % (passed, total))
sys.exit(0 if passed == total else 1)
