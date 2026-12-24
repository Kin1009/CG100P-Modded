#!/usr/bin/env python3
r"""V110FIXES (Sayer, 21 Dec: "my entire calc is frozen", a dimmed picture, SHIFT AC dead, USB not answering; his
computer's log: the link dropped and came back 28 times that day, the freeze at one of those). lib/remote.c and
lib/remotefs.c built for the host on a computer that enumerates (tests/linkhost): the clock simulated, an hour at a time.
  - the OS never runs with the USB module powered: not while a host still asks who this is, at any moment of it
  - a link nobody talks to does not cycle: next to a computer it opens once and stays; with pauses, 8 times an hour
  - one in use is back within half a second of every save; a cable put in again: at once; no cable: never opened
  - a host that stops reading in the middle of a message: given up after 2 s, and the close does not wait for ever
src: every world switch in lib and cgos/src is inside cg_remote_hold / cg_remote_release, or behind cg_remote_open.
tool: cgos/tools/cg100-remote's ls, get, rm and log against the same build; its screenshot is the panel's rows.
    python3 tests/v110linktest.py [-v]"""
import importlib.machinery, importlib.util, os, re, shutil, struct, subprocess, sys, tempfile
import scratch
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
V = '-v' in sys.argv
passed = total = 0


def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok:
        print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, why))


tmp = tempfile.mkdtemp()
exe = os.path.join(tmp, 'linkhost')
r = subprocess.run(['gcc', '-O1', '-g', '-w', '-fsanitize=address,undefined', '-Ilinkhost', '-I../sim', '-I../../lib', '-o', exe,
                    'linkhost/linkhost.c', '../../lib/remote.c', '../../lib/remotefs.c'], capture_output=True, text=True)
check('host: builds', r.returncode == 0, r.stderr[-600:])


def run(s):
    p = subprocess.run([exe, s], capture_output=True, text=True, timeout=300)
    t = p.stdout.split()
    return {a: int(b) for a, b in zip(t[::2], t[1::2])} if p.returncode == 0 else {}


R = {s: run(s) for s in ('lying', 'work', 'pauses', 'enum', 'nocable', 'charger', 'used', 'replug', 'cut')}
g = lambda s, k: R[s].get(k, -1)
for s, what in (('lying', 'an hour next to a computer'), ('work', 'an hour of keys and saves'), ('pauses', 'keys, saves and pauses'),
                ('enum', 'a save and a battery reading at every moment of an enumeration'), ('used', 'a host talking'),
                ('charger', 'a charger'), ('cut', 'a cut-off message')):
    check('host: %s: the OS never runs with the module on, no close hangs' % what, g(s, 'bad') == 0 and g(s, 'hang') == 0, R[s])
check('host: an hour next to a computer, no keys: one opening, and it stays up', g('lying', 'opens') == 1 and g('lying', 'up') == 1, R['lying'])
check('host: an hour of work with a save every 30 s: the computer sees it once', g('work', 'host') <= 2, R['work'])
check('host: 12 pauses of 5 minutes in an hour: at most 8 openings', 1 <= g('pauses', 'opens') <= 8, R['pauses'])
check('host: no cable: the module is never powered', g('nocable', 'opens') == 0, R['nocable'])
check('host: a charger: at most 13 looks an hour', 1 <= g('charger', 'opens') <= 13, R['charger'])
check('host: a link in use is back within 500 ms of every save', g('used', 'opens') >= 59 and 0 < g('used', 'gap') <= 500, R['used'])
check('host: the cable put in again: open within 2.5 s', g('replug', 'again') == 1 and g('replug', 'up') == 1, R['replug'])
check('host: a host that stops reading: given up after 2 s', 2000 <= g('cut', 'took') <= 2100, R['cut'])
check('host: every close takes the calculator off the bus first', all(g(s, 'onbus') == 0 for s in R), R)

# ---- src
bad = []
n = 0
for d in ('../../lib', '../src'):
    for f in sorted(os.listdir(d)):
        if not f.endswith('.c'):
            continue
        s = open(os.path.join(d, f)).read()
        s = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), s, flags=re.S)
        for m in re.finditer(r'gint_world_switch\s*\(', s):
            n += 1
            if 'CG_CODEMAP_TEST' in s[max(0, m.start() - 900):m.start()]:
                continue        # (a test build's own)
            fn = s.rfind('\n{', 0, m.start())
            body = s[fn:m.start()]
            if not ('cg_remote_hold()' in body or re.search(r'if\([^\n]*cg_remote_open\(\)\) return', body)):
                bad.append('%s:%d' % (f, s.count('\n', 0, m.start()) + 1))
check('src: each of the %d world switches holds the link closed' % n, n >= 6 and not bad, bad)
src = open('../../lib/files.c').read() + open('../../lib/battery.c').read() + open('../../lib/power.c').read()
check('src: none of them asks usb_is_open()', 'usb_is_open()) return' not in src and '= usb_is_open()' not in src)
check('src: the screenshot is the theme\'s row', 'cg_remote_row' in open('../src/theme.c').read())

# ---- tool
sys.dont_write_bytecode = True
ld = importlib.machinery.SourceFileLoader('cg100_remote', '../tools/cg100-remote')
mod = importlib.util.module_from_spec(importlib.util.spec_from_loader('cg100_remote', ld))
ld.exec_module(mod)
store = os.path.join(tmp, 'store')
os.makedirs(os.path.join(store, 'Capt'))
big = bytes((i * 7 + (i >> 8)) & 255 for i in range(300001))
open(os.path.join(store, 'BIG.BIN'), 'wb').write(big)
open(os.path.join(store, 'EMPTY.TXT'), 'wb').close()
open(os.path.join(store, 'CG100P.LOG'), 'w').write('CG100+ error log\nstopped in: the USB link\n')
open(os.path.join(store, 'Capt', 'Capt01.bmp'), 'wb').write(b'BM12')


class Fake(mod.Link):
    """the tool's Link with the cable replaced by linkhost's pipe"""

    def __init__(self):
        self.p = subprocess.Popen([exe, 'pipe', store], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
        self.q, self.reopened = [], 0

    def where(self):
        return None

    def reopen(self, old, timeout_s=30):
        self.reopened += self.last == 'reopened'

    def send(self, mtype, payload=b''):
        self.p.stdin.write('cg %s %s\n' % (mtype, payload.hex()))
        self.p.stdin.flush()
        while True:
            l = self.p.stdout.readline().strip()
            if l in ('reopened', 'same', ''):
                self.last = l
                return
            self.q.append(bytes.fromhex(l))

    def read_message(self, timeout_ms=4000):
        b = self.q.pop(0)
        return b[12:28].rstrip(b'\0').decode(), b[28:44].rstrip(b'\0').decode(), b[44:]


L = Fake()
check('tool: ls', sorted(L.ls('')) == ['- Capt', '0 EMPTY.TXT', '300001 BIG.BIN', '42 CG100P.LOG'], sorted(L.ls('')))
check('tool: ... of a folder', L.ls('Capt') == ['4 Capt01.bmp'], L.ls('Capt'))
check('tool: ... that is not there: an error', isinstance(L.ls('Nope'), int))
L.reopened = 0
check('tool: get: 300001 bytes in 3 parts, the link closed for each and back', L.get('BIG.BIN') == big and L.reopened == 3, L.reopened)
check('tool: ... a file in a folder, an empty one', L.get('Capt\\Capt01.bmp') == b'BM12' and L.get('EMPTY.TXT') == b'')
check('tool: ... one that is not there: an error', isinstance(L.get('NO.TXT'), int))
check('tool: rm removes it', L.fs('rm EMPTY.TXT') == ((0, 0), b'') and not os.path.exists(os.path.join(store, 'EMPTY.TXT')))
check('tool: ... and says when there is none', isinstance(L.fs('rm EMPTY.TXT'), int))
t = L.log()
check('tool: log: the error log, then the battery log', 'stopped in: the USB link' in t and 'Battery log:\n(none)' in t, t)
L.send('shot')
app, typ, data = L.read_message()
w, h, fmt = struct.unpack('<III', data[:12])
check('tool: shot: 396 x 224, every row through cg_remote_row', (typ, len(data)) == ('image', 12 + 396 * 224 * 2), (typ, len(data)))
L.p.stdin.close()
check('tool: nothing ran with the module on', L.p.wait() == 0)
h = subprocess.run([sys.executable, '../tools/cg100-remote', '--help'], capture_output=True, text=True).stdout
check('tool: --help has ls, get, rm and log', all('cg100-remote ' + k in h for k in ('ls', 'get=', 'rm=', 'log')))
shutil.rmtree(tmp)
print('v110linktest: passed %d of %d' % (passed, total))
