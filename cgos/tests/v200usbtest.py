#!/usr/bin/env python3
r"""V200KINFIX: Link's USB functions through Casio's own OS, 02.20 and 02.00, in cgemu.

The OS's Select Connection Mode and OS Update are its own functions, called by address (lib/usbflash.c). Here the real OS
runs, the Casio Unlocked loader starts this CGOS.g3a, and the driver (tests/v200usb_emu, built with a copy of the emulator
that has a cable: the port bit both read) counts the calls and takes the screens:
  - Link > USB Flash with the cable in, Link > OS Update (AC, Terminated!, back to Link), and the cable going in on HOME:
    the OS's function runs once and CG100+'s screen comes back exactly as it was
  - without a cable, and with Pop-up on HOME off, nothing is called
  - an add-in that runs from its file's own flash pages (hwbig's HwBigF). During the pop-up the file is left alone (a new
    file beside it is fine), replaced by the same one, deleted, or one bit of it changed: it goes on only in the first case,
    and is never run again in the others: the OS's own restart, Casio's HOME, no first-use setup
  - CG100+ with giac's file, which it runs in place (V200GIAC): the same five while giac is open, between two sums: the next
    one is giac's again, or CG100+'s own where the file is gone or damaged
PRIVATE: both flashes hold Casio's bytes and stay out of the repo (02.20: tests/v101emu.py; 02.00: CG_V200_FLASH).
    python3 tests/v200usbtest.py [-v]"""
import os, re, shutil, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
sys.path.insert(0, HERE)
import v101emu as E, partfiles
from PIL import Image
E.WORK = W = os.environ.get('CG_V200USB_WORK', os.path.join(HERE, 'out', 'v200usb'))
F200 = os.environ.get('CG_V200_FLASH', os.path.expanduser('~/dev/cg100/v200kinfix/flash-200.bin'))
V = '-v' in sys.argv
passed = total = 0


def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok:
        print('ok   ' + name if ok else 'FAIL %s %s' % (name, why))


N = 37
BIG = '../../hwbig/HwBigF.g3a'
miss = E.missing() + [p for p in (E.NORMAL, E.GIAC, BIG, F200) if not os.path.exists(p)]
if miss:
    print('not run: missing', *miss)
    print('v200usbtest: passed 0 of %d' % N)
    sys.exit(1)


def patched(path, old, new):
    s = open(path).read()
    assert old in s, (path, old)
    open(path, 'w').write(s.replace(old, new, 1))


def build():
    """the driver, with a copy of the emulator that has a cable and lets a file be changed under an add-in"""
    src = os.path.join(HERE, 'v200usb_emu', 'main.go')
    exe, bd, emu = os.path.join(W, 'usb'), os.path.join(W, 'usb-src'), os.path.join(W, 'emu_go')
    key = E.sha(src, os.path.join(HERE, 'v200usb_emu', 'os200.go.txt'), os.path.join(E.EMU_GO, 'memory.go'), os.path.join(E.EMU_GO, 'oscall.go'), __file__)
    kf = exe + '.key'
    if os.path.exists(exe) and os.path.exists(kf) and open(kf).read() == key:
        return exe
    for d in (bd, emu):
        shutil.rmtree(d, ignore_errors=True)
    os.makedirs(bd)
    shutil.copytree(E.EMU_GO, emu, ignore=shutil.ignore_patterns('*_test.go'))
    read = 'func (m *Memory) Read(va, size uint32) uint32 {\n'
    patched(os.path.join(emu, 'memory.go'), read, 'var Cable uint32 // the port bit "the USB cable is in"\n\n' + read
            + '\tif va == 0xA4050162 && Cable != 0 {\n\t\treturn m.mmio.Read(va, size) | Cable\n\t}\n')
    shutil.copy(os.path.join(HERE, 'v200usb_emu', 'os200.go.txt'), os.path.join(emu, 'os200.go'))
    patched(os.path.join(emu, 'memory.go'), 'cg100OSs = []osAddrs{\n', 'cg100OSs = []osAddrs{\n\t\tcg100OS200,\n')
    patched(os.path.join(emu, 'oscall.go'), ' && !e.mem.mmuAt', '')     # the OS waits for a key, an add-in is mapped
    open(os.path.join(emu, 'v200usb.go'), 'w').write(r'''package cg50emu

func (e *Emulator) DeleteFile(name string) error {
	e.mu.Lock()
	defer e.mu.Unlock()
	if !e.osIdle() {
		return errNotIdle
	}
	p, err := e.syscall(sysMalloc, installBudget, 0x200)
	if err != nil {
		return err
	}
	for i, ch := range "\\\\fls0\\" + name + "\x00" {
		e.mem.W16(uint32(p)+uint32(2*i), uint32(ch))
	}
	_, err = e.syscall(sysBfileDelete, installBudget, uint32(p))
	e.syscall(sysFree, installBudget, uint32(p))
	return err
}

func (e *Emulator) FlashFlip(a uint32) { e.mu.Lock(); defer e.mu.Unlock(); e.mem.flash[a] ^= 1 }
''')
    shutil.copy(src, bd)
    open(os.path.join(bd, 'go.mod'), 'w').write('module drv\n\ngo 1.26\n\nrequire cg50emu v0.0.0\n\nreplace cg50emu => %s\n' % emu)
    subprocess.run([E.GO, 'build', '-o', exe, '.'], cwd=bd, check=True)
    open(kf, 'w').write(key)
    return exe


def symbol(elf, name):
    """a symbol's address in an SH (big endian) ELF"""
    b = open(elf, 'rb').read()
    off, = struct.unpack('>I', b[32:36])
    size, num = struct.unpack('>HH', b[46:50])
    sec = [struct.unpack('>10I', b[off + i * size:off + i * size + 40]) for i in range(num)]
    for s in sec:
        if s[1] == 2:                       # SHT_SYMTAB
            text = b[sec[s[6]][4]:sec[s[6]][4] + sec[s[6]][5]]
            for i in range(s[4], s[4] + s[5], 16):
                n, v = struct.unpack('>II', b[i:i + 8])
                if text[n:n + len(name) + 1] == name.encode() + b'\0':
                    return '%08x' % v


EMU = None
def drv(flash, *steps):
    # (CG_EMU_CORE=old: the emulator's quick core reads past the cable that build() puts into Memory.Read)
    p = subprocess.run([EMU, flash] + [s for s in ' '.join(steps).split(' ') if s], capture_output=True, timeout=3600, cwd=W, env=dict(os.environ, CG_EMU_CORE='old'))
    return p.stdout.decode('latin1') + p.stderr.decode('latin1')


def P(name):
    return os.path.join(W, 'shots', name + '.png')


def drawn(name):
    """not one colour, and there"""
    return os.path.exists(P(name)) and len(set(E.px(P(name)))) > 3


def hits(out, a):
    m = re.search(r'hits %08x (\d+)' % a, out)
    return int(m.group(1)) if m else -1


E.build()
os.makedirs(os.path.join(W, 'shots'), exist_ok=True)
for f in os.listdir(os.path.join(W, 'shots')):
    os.remove(os.path.join(W, 'shots', f))
EMU = build()
LINK = 'CATALOG RPAR COS 8 LPAR wait=500 EXE wait=700'                  # HOME's search: LINK
RESTART = 0x80020766
AT = {'n': symbol('../build-cg/cgos', '_gint_vram'), 'g': symbol('../../hwbig/build-cg/hwbigf', '_gint_vram')}


def big():
    def make(st):
        drv(E.FLASH, 'load=' + E.base(), 'put=%s:HwBigF.g3a' % os.path.abspath(BIG), 'launch=HwBigF.g3a wait=2500', 'save=' + st)
    return E.cached('hwbigf', E.sha(E.base(), BIG, EMU), make)


def inst200():
    def make(st):
        drv(F200, 'boot wait=2000', 'put=%s:mpm.bin' % E.MPM, 'put=%s:CGOS.g3a' % E.NORMAL, 'launch=CGOS.g3a wait=2500',
            *E.TOUR_START_OFF, 'save=' + st)
    return E.cached('os200', E.sha(F200, E.MPM, E.NORMAL, EMU, ' '.join(E.TOUR_START_OFF)), make)


E.base()                                                                # (made once: the two below share it)
with ThreadPoolExecutor(4) as ex:
    s220, s200, sb, sg = [f.result() for f in (ex.submit(E.installed, E.NORMAL, 'usb-n', E.TOUR_START_OFF), ex.submit(inst200), ex.submit(big),
                                               ex.submit(E.installed, E.GIAC, 'usb-g', E.TOUR_START_OFF))]
jobs = {}
for v, fl, st, box, upd in (('220', E.FLASH, s220, '800E9310', '800E9674'), ('200', F200, s200, '800E7988', '800E7CA0')):
    go = 'load=%s bp=%s bp=%s ' % (st, box, upd)
    own = lambda n: ' own=%s:%s ' % (P(v + n), AT['n'])
    osv = lambda n: ' os=%s ' % P(v + n)
    jobs[v + 'link'] = (fl, go + LINK + ' cable=1 wait=1500' + own('link') + 'EXE wait=1500' + osv('box') + 'BACK wait=1500' + own('back'))
    jobs[v + 'upd'] = (fl, go + LINK + ' cable=1 wait=700 DOWN wait=1500' + own('row') + 'EXE wait=1000 OK wait=2500' + osv('recv')
                       + 'hold=AC:600 wait=4000' + osv('term') + 'EXE wait=2500' + own('row2'))
    jobs[v + 'home'] = (fl, go + own('home') + 'cable=1 wait=5000' + osv('homebox') + 'BACK wait=2500' + own('home2'))
    jobs[v + 'out'] = (fl, go + LINK + ' EXE wait=3000' + own('plug') + 'cable=1 wait=2500' + osv('plugbox') + 'BACK wait=1000')
    jobs[v + 'off'] = (fl, go + LINK + ' DOWN DOWN EXE wait=500 HOME wait=1000 cable=1 wait=6000')
g = 'load=%s bp=800E9310 bp=%08X own=%%s:%s cable=1 wait=700 EXE wait=1500 %%s BACK wait=1500 own=%%s:%s wait=6000 os=%%s' % (sb, RESTART, AT['g'], AT['g'])
for n, step in (('same', ''), ('beside', 'put=%s:beside.png' % os.path.abspath('../assets/home_link.png')), ('replaced', 'put=%s:HwBigF.g3a' % os.path.abspath(BIG)),
                ('deleted', 'del=HwBigF.g3a'), ('changed', 'flip=%s:%d' % (os.path.abspath(BIG), 0x9000))):
    jobs['g' + n] = (E.FLASH, g % (P('g' + n + '-was'), step, P('g' + n), P('g' + n + '-os')))
# x^4-4x^3+2x^2+4x-1=0: exact by giac, decimals without it. AC EXE: "Delete All?", so that both pictures are of the same screen
SUM = ' '.join(k + ' wait=700' for k in 'AC EXE SHIFT CATALOG MUL 9 RPAR 2 SQUARE EXE XTT POW 4 RIGHT MINUS 4 XTT POW 3 RIGHT PLUS 2 XTT SQUARE PLUS 4 XTT MINUS 1 SHIFT LPAR 0 EXE'.split()) + ' wait=1500 own=%s:' + AT['n']
GF = partfiles.GIAC_FILE
p = 'load=%s bp=800E9310 1 wait=1000 ' % sg + SUM + ' HOME wait=1500 ' + LINK + ' cable=1 wait=700 EXE wait=1500 %s BACK wait=1500 cable=0 HOME wait=1500 1 wait=1000 ' + SUM
for n, step in (('same', ''), ('beside', 'put=%s:beside.png' % os.path.abspath('../assets/home_link.png')), ('replaced', 'put=%s:CGGIAC.CGP' % GF),
                ('deleted', 'del=CGGIAC.CGP'), ('changed', 'flip=%s:%d' % (GF, 0x107000))):
    jobs['p' + n] = (E.FLASH, p % (P('p' + n), step, P('p' + n + '-after')))
jobs['casio'] = (E.FLASH, 'load=%s wait=500 os=%s' % (E.base(), P('casio')))
with ThreadPoolExecutor(int(os.environ.get('CG_USB_JOBS', '4'))) as ex:
    out = dict(zip(jobs, ex.map(lambda k: drv(*jobs[k]), jobs)))

for v, name, box, upd in (('220', '02.20', 0x800E9310, 0x800E9674), ('200', '02.00', 0x800E7988, 0x800E7CA0)):
    o = out[v + 'link']
    check(name + ': Link > USB Flash: the OS\'s Select Connection Mode runs, once', hits(o, box) == 1 and drawn(v + 'box'), o[-200:])
    check(name + ': ... BACK: Link as it was', drawn(v + 'link') and E.same(P(v + 'link'), P(v + 'back')), E.diff(P(v + 'link'), P(v + 'back')))
    o = out[v + 'upd']
    check(name + ': Link > OS Update: the OS\'s own OS Update runs, once', hits(o, upd) == 1 and hits(o, box) == 0 and drawn(v + 'recv'), o[-200:])
    check(name + ': ... AC: Terminated!', E.diff(P(v + 'recv'), P(v + 'term')) > 5000, E.diff(P(v + 'recv'), P(v + 'term')))
    check(name + ': ... OK: Link as it was', drawn(v + 'row') and E.same(P(v + 'row'), P(v + 'row2')), E.diff(P(v + 'row'), P(v + 'row2')))
    o = out[v + 'home']
    check(name + ': the cable going in on HOME: the OS\'s pop-up, once', hits(o, box) == 1 and drawn(v + 'homebox'), o[-200:])
    check(name + ': ... BACK: HOME as it was', drawn(v + 'home') and E.same(P(v + 'home'), P(v + 'home2')), E.diff(P(v + 'home'), P(v + 'home2')))
    o = out[v + 'out']
    check(name + ': USB Flash without a cable waits, the pop-up opens when it goes in', hits(o, box) == 1 and drawn(v + 'plug'), o[-200:])
    check(name + ': Pop-up on HOME off: the cable going in does nothing', hits(out[v + 'off'], box) == 0, out[v + 'off'][-200:])
    check(name + ': no fault in any run', not any('FAULT' in out[v + k] or 'panic' in out[v + k] for k in ('link', 'upd', 'home', 'out', 'off')))
for n, what, on in (('same', 'its file as it was', True), ('beside', 'another file written', True), ('replaced', 'its file replaced by the same one', False),
                    ('deleted', 'its file deleted', False), ('changed', 'one bit of its file changed', False)):
    o = out['g' + n]
    if on:
        check('from flash, %s: it goes on' % what, hits(o, RESTART) == 0 and hits(o, 0x800E9310) == 1 and E.same(P('g' + n + '-was'), P('g' + n)), o[-200:])
    else:
        check('from flash, %s: restarted, not run again' % what, hits(o, RESTART) == 1 and 'FAULT' not in o, o[-200:])
        check('from flash, %s: Casio\'s HOME, not its first-use setup' % what, drawn('casio') and 0 <= E.diff(P('g' + n + '-os'), P('casio')) < 400,
              E.diff(P('g' + n + '-os'), P('casio')))
for n, what, on in (('same', 'as it was', True), ('beside', 'as it was, another file written', True), ('replaced', 'replaced by the same one', True),
                    ('deleted', 'deleted', False), ('changed', 'one bit of it changed', False)):
    o, d = out['p' + n], E.diff(P('p' + n), P('p' + n + '-after'))              # (the cursor blinks)
    check('giac open, its file %s: the next sum is %s' % (what, 'the same' if on else 'CG100+\'s own'), hits(o, 0x800E9310) == 1 and 'FAULT' not in o
          and drawn('p' + n) and (0 <= d < 100 if on else d > 200), (d, o[-200:]))
s = open('../../lib/usbflash.c').read()
check('src: an OS that is not known by its bytes: nothing is called', 'if(cg_files_sandbox || !o) return false;' in s)
check('src: an add-in in flash has no session without the guard', 'if(cg_flash_mode() && !(run = guard_make(o, call, arg))) return false;' in s)
check('src: what is unsaved is saved before every session', open('../src/usblink.c').read().count('os_save_now()') >= 1)
check('src: remote.c still refuses a cable update of an add-in that runs from flash', 'cg_flash_mode()' in open('../../lib/remote.c').read())
print('v200usbtest: passed %d of %d' % (passed, total))
