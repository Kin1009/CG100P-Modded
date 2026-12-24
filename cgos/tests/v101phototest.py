#!/usr/bin/env python3
"""V101PHOTO: the Periodic Table's element photos, read from the OS at run time
(REPORT-v101photo.md).

  1. src/inflate.c (CG100+'s own zlib decoder), built for the host with ASan and
     UBSan: streams Python's zlib makes (every level and strategy, stored, fixed and
     dynamic blocks, up to 300 KB) come out exactly; a buffer too small, a wrong
     Adler-32 or a broken header give -1; 2000 damaged streams never crash or read
     past the end.
  2. Every element 1-118 in the sim (Database > Periodic Table > OK): the photo
     at 192-383 x 24-119 is exactly what Python's zlib makes of the OS's own stream
     (the OS's table of 118 records, read here from os-2.20.bin: nothing is stored).
  3. Full Screen: the photo keeps to the right edge (at_right).
  4. A damaged photo or table in the OS: the photo stays white, the rest of the
     screen as the OS's, no crash.
  5. v1db_ref has no masked frame left.
    python3 tests/v101phototest.py [-v]"""
import json
import scratch
import os
import random
import struct
import subprocess
import sys
import tempfile
import zlib
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.path.join(HERE, '..', 'sim', 'build', 'sim')
REF = os.path.join(HERE, 'v1db_ref')
OS_IMG = os.environ.get('CG100_OS', os.path.expanduser('~/dev/cg100/os-images/os-2.20.bin'))
VERB = '-v' in sys.argv
passed = total = 0
TABLE = 0x72d87c          # 02.20: 118 pointers to the photos' records


def case(name, ok, detail=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB:
        print('%s %s%s' % ('ok  ' if ok else 'FAIL', name, '' if ok else ': ' + str(detail)[:300]))


# --- 1. the decoder ------------------------------------------------------------------

def build_harness(d):
    exe = os.path.join(d, 'inflatecheck')
    r = subprocess.run(['gcc', '-O1', '-g', '-fsanitize=address,undefined', '-fno-sanitize-recover=all',
                        '-o', exe, os.path.join(HERE, 'inflatecheck.c'), os.path.join(HERE, '..', 'src', 'inflate.c')],
                       capture_output=True, text=True)
    return exe if r.returncode == 0 else None, r.stderr


def run(exe, data, outmax):
    r = subprocess.run([exe, str(outmax)], input=data, capture_output=True, timeout=60)
    return r.returncode, r.stdout, r.stderr


def payloads():
    rnd = random.Random(7)
    text = (b'The quick brown fox jumps over the lazy dog. ' * 400) + bytes(range(256)) * 8
    grad = b''.join(struct.pack('>H', ((x * 31 // 191) << 11) | ((y * 63 // 95) << 5) | ((x + y) & 31))
                    for y in range(96) for x in range(192))
    return [('empty', b''), ('one', b'A'), ('text', text), ('random1k', bytes(rnd.getrandbits(8) for _ in range(1024))),
            ('random300k', bytes(rnd.getrandbits(8) for _ in range(300000))), ('zeros70k', bytes(70000)),
            ('runs', b''.join(bytes([i % 7]) * (i % 300 + 1) for i in range(600))), ('rgb565', grad)]


def decoder_cases(exe):
    for name, data in payloads():
        for lv in (0, 1, 6, 9):
            s = zlib.compress(data, lv)
            code, out, err = run(exe, s, len(data))
            case('inflate %s level %d' % (name, lv), code == 0 and out == data, (code, len(out), err[-200:]))
        for sname, st in (('fixed', zlib.Z_FIXED), ('huffman', zlib.Z_HUFFMAN_ONLY), ('rle', zlib.Z_RLE)):
            c = zlib.compressobj(9, zlib.DEFLATED, 15, 9, st)
            s = c.compress(data) + c.flush()
            code, out, err = run(exe, s, len(data))
            case('inflate %s %s' % (name, sname), code == 0 and out == data, (code, len(out), err[-200:]))
    data = payloads()[2][1]
    s = zlib.compress(data, 9)
    code, out, err = run(exe, s, len(data) - 1)
    case('inflate: a buffer one byte short gives -1', code == 3, (code, err[-200:]))
    bad = s[:-1] + bytes([s[-1] ^ 1])
    code, out, err = run(exe, bad, len(data))
    case('inflate: a wrong Adler-32 gives -1', code == 3, (code, err[-200:]))
    code, out, err = run(exe, b'\x78\x9b' + s[2:], len(data))
    case('inflate: a broken zlib header gives -1', code == 3, (code, err[-200:]))
    # damaged streams: never a crash, never past the end (ASan), -1 or a whole good result
    rnd = random.Random(11)
    src = [zlib.compress(p, lv) for _, p in payloads()[2:4] for lv in (1, 9)]
    src.append(zlib.compress(payloads()[7][1], 9))
    bad = []

    def one(i):
        s = bytearray(rnd.choice(src))
        k = i % 4
        if k == 0:
            s = s[:rnd.randrange(len(s))]
        else:
            for _ in range(1 + k * 2):
                p = rnd.randrange(len(s))
                s[p] ^= 1 << rnd.randrange(8)
        return run(exe, bytes(s), 40000)
    jobs = list(range(2000))
    with ThreadPoolExecutor(16) as ex:
        for code, out, err in ex.map(one, jobs):
            if code not in (0, 3) or b'Sanitizer' in err or b'runtime error' in err:
                bad.append((code, err[-200:]))
    case('inflate: 2000 damaged streams, no crash or bad read', not bad, bad[:2])


# --- 2.-4. the photos in the sim ----------------------------------------------------------

def os_photos(img):
    """element -> RGB565 pixels (192 x 96, big-endian), decoded here by Python's zlib"""
    t = [struct.unpack('>I', img[TABLE + 4 * i:TABLE + 4 * i + 4])[0] - 0x80000000 for i in range(118)]
    out = {}
    for n in range(1, 119):
        r = t[n - 1]
        w, h, bpp, kind = struct.unpack('>HHHB', img[r:r + 7])
        size, ptr = struct.unpack('>II', img[r + 8:r + 16])
        assert (w, h, bpp, kind) == (192, 96, 16, 9), n
        out[n] = zlib.decompress(img[ptr - 0x80000000:ptr - 0x80000000 + size])
    return out


def keys_for(n):
    """Database (SQRT on the UK HOME) > Periodic Table > the element > OK"""
    if n <= 56:
        k = ['RIGHT'] * (n - 1)
    elif n <= 71:
        k = ['RIGHT'] * 56 + ['OK'] + ['RIGHT'] * (n - 57)
    elif n <= 88:
        k = ['LEFT'] * (90 - (57 + n - 72))
    elif n <= 103:
        k = ['LEFT'] * 16 + ['OK'] + ['RIGHT'] * (n - 89)
    else:
        k = ['LEFT'] * (90 - (75 + n - 104))
    return ['SQRT', 'OK'] + k + ['OK']


def sim(keys, env_extra=None):
    env = dict(os.environ, SIM_APP='os', SIM_RAD='1', SIM_LOWER='0', SIM_VANILLA='1')
    env.update(env_extra or {})
    r = subprocess.run([SIM] + keys, env=env, capture_output=True, timeout=300)
    w, h = 384, 216
    head = b'P6\n'
    if not r.stdout.startswith(head):
        return r.returncode, None, 0, r.stderr
    p = r.stdout.split(b'\n', 3)
    w, h = map(int, p[1].split())
    return r.returncode, p[3], w, r.stderr


def region(px, w, x0, y0):
    """192 x 96 from the frame as RGB565 big-endian"""
    b = bytearray()
    for y in range(96):
        for x in range(192):
            i = 3 * ((y0 + y) * w + x0 + x)
            v = (px[i] >> 3) << 11 | (px[i + 1] >> 2) << 5 | px[i + 2] >> 3
            b += struct.pack('>H', v)
    return bytes(b)


def name_line(err):
    return [l for l in err.decode('latin1').splitlines()][:0]


def photo_cases(img):
    if not any(img[TABLE:TABLE + 472]): return case('the photos are in the OS image', False, 'a stand-in, not the image')
    ph = os_photos(img)
    names = img[0x1a8be2:0x1a8be2 + 2000].split(b'\0')

    def one(n):
        code, px, w, err = sim(keys_for(n), {'SIM_TEXTLOG': '1'})
        ok = code == 0 and px is not None and region(px, w, 192, 24) == ph[n]
        return n, ok, code, err
    with ThreadPoolExecutor(8) as ex:
        for n, ok, code, err in ex.map(one, range(1, 119)):
            nm = names[n - 1].decode('latin1')
            case('photo %d %s' % (n, nm), ok and nm.encode() in err, 'exit %d' % code)
    # Full Screen: the photo keeps to the right edge (frame x 192 + 12)
    code, px, w, err = sim(keys_for(26), {'SIM_FULL': '1'})
    case('Full Screen: Iron\'s photo at the right edge', code == 0 and px is not None and w == 396
         and region(px, w, 204, 24) == ph[26], 'exit %d w %d' % (code, w))
    # a theme leaves the photo in its own colours (the page round it is the theme's)
    for th in ('Dark', 'Femboy'):
        code, px, w, err = sim(keys_for(26), {'SIM_THEME': th})
        page = px[3 * (200 * w + 10):3 * (200 * w + 10) + 3] if px else b''
        case('%s theme: Iron\'s photo in its own colours' % th, code == 0 and px is not None
             and region(px, w, 192, 24) == ph[26] and page != b'\xff\xff\xff', 'exit %d' % code)
        code, px, w, err = sim(keys_for(26) + ['TOOLS'], {'SIM_THEME': th})
        case('%s theme: Tools over the photo, no crash' % th, code == 0 and px is not None
             and region(px, w, 192, 24) != ph[26], 'exit %d' % code)


def broken_cases(img):
    if not any(img[TABLE:TABLE + 472]): return
    from PIL import Image
    fe = Image.open(os.path.join(REF, 'd_fe.png')).convert('RGB').tobytes()
    h_ref = Image.open(os.path.join(REF, 'det_H.png')).convert('RGB').tobytes()
    white = struct.pack('>H', 0xFFFF) * (192 * 96)
    d = tempfile.mkdtemp(prefix='v101p')
    try:
        def check(name, data, keys, ref):
            p = os.path.join(d, name)
            open(p, 'wb').write(data)
            code, px, w, err = sim(keys, {'CG100_OS': p})
            if code != 0 or px is None:
                case(name, False, 'exit %d %s' % (code, err[-200:]))
                return
            outside = sum(1 for i in range(0, len(px), 3)
                          if not (192 <= (i // 3) % 384 <= 383 and 24 <= (i // 3) // 384 <= 119)
                          and px[i:i + 3] != ref[i:i + 3])
            case(name, region(px, w, 192, 24) == white and outside == 0, '%d px differ outside' % outside)
        # Iron's stream damaged in the middle: Adler-32 or the codes catch it
        t = struct.unpack('>I', img[TABLE + 4 * 25:TABLE + 4 * 26])[0] - 0x80000000
        size, ptr = struct.unpack('>II', img[t + 8:t + 16])
        b = bytearray(img)
        b[ptr - 0x80000000 + size // 2] ^= 0x55
        check('damaged photo: white, the rest as the OS', bytes(b), keys_for(26), fe)
        # the table broken (an entry not a photo record): no photos at all, white
        b = bytearray(img)
        b[TABLE + 4 * 50:TABLE + 4 * 51] = b'\0\0\0\0'
        check('broken table: white, the rest as the OS', bytes(b), keys_for(1), h_ref)
        # a record that is not 192 x 96
        b = bytearray(img)
        t = struct.unpack('>I', img[TABLE:TABLE + 4])[0] - 0x80000000
        b[t + 1] = 0xC1
        check('a record of the wrong size: white', bytes(b), keys_for(1), h_ref)
    finally:
        for f in os.listdir(d):
            os.remove(os.path.join(d, f))
        os.rmdir(d)


def guard_cases():
    from PIL import Image
    cs = json.load(open(os.path.join(REF, 'cases.json')))
    masked = [n for n, c in cs.items() if 'mask' in c]
    case('v1db_ref: no case is masked', not masked, masked[:5])
    mag = []
    for n, c in cs.items():
        im = Image.open(os.path.join(REF, c['ref'])).convert('RGB')
        if (255, 0, 255) in [px for _, px in (im.getcolors(1 << 17) or [])]:
            mag.append(n)
    case('v1db_ref: no frame has a magenta mask', not mag, mag[:5])
    det = [n for n in cs if n.startswith('d2_')]
    case('v1db_ref: at least 10 more elements\' details', len(det) >= 10, len(det))


d = tempfile.mkdtemp(prefix='v101pi')
try:
    exe, err = build_harness(d)
    case('inflate: harness builds (ASan, UBSan)', exe is not None, err)
    if exe:
        decoder_cases(exe)
finally:
    for f in os.listdir(d):
        os.remove(os.path.join(d, f))
    os.rmdir(d)
if os.path.exists(OS_IMG):
    img = open(OS_IMG, 'rb').read()
    photo_cases(img)
    broken_cases(img)
else:
    case('the OS image (CG100_OS) is there', False, OS_IMG)
guard_cases()
print('passed %d of %d' % (passed, total))
