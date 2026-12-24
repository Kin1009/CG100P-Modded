#!/usr/bin/env python3
"""V200SIZE: a part's unpacker (cgos/src/unlz.S), the machine code of this build run here instruction by instruction, on everything its
format has: each number of literals and length of match around where one more byte says it, each kind of distance at both its ends, matches
that run into themselves, packed bytes right behind the unpacked ones as parts.c has them. Its answer is compared with the bytes that were packed
(lib/host/lzpack.c) or, for streams made up here, with lib/host/unlz.py's; no byte may be written outside, and r8 to r15 come back as they were.
Prints 'passed N of M'."""
import os, random, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, '..', 'tools'), os.path.join(HERE, '..', '..', 'lib', 'host')]
import scratch, sizes
from unlz import unlz
B = os.path.join(HERE, '..', 'build-cg')
T = tempfile.mkdtemp(prefix='unlztest-')
passed = total = 0


def check(name, ok, what=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or '-v' in sys.argv: print('%s %-34s %s' % ('ok  ' if ok else 'FAIL', name, what))


if not os.path.exists(B + '/cgos.packs'): sys.exit('unlztest: no build: ./build.sh cgos')
elf = B + '/cgos.packs'
at = int(re.search(r'^(\w+) \w _unlz$', subprocess.check_output([sizes.tool(B, 'nm'), elf], text=True), re.M)[1], 16)
subprocess.check_call([sizes.tool(B, 'objcopy'), '-O', 'binary', '-j', '.text', elf, T + '/text'])
text = open(T + '/text', 'rb').read()
code = [text[at - 0x300000 + i] << 8 | text[at - 0x300000 + i + 1] for i in range(0, 1024, 2)]
M32, HOME = 0xffffffff, 0x10000000
s8 = lambda x: x - 256 if x & 128 else x
s32 = lambda x: x - (1 << 32) if x & 0x80000000 else x


def run(mem, z, n, room):
    """mem: the memory from address 0, z where the packed bytes are, n of them; room: bytes that may be written. (r0, instructions)"""
    r = [0] * 16
    r[4], r[5], r[6] = 0, z, n
    keep = [0x11110000 + i for i in range(8, 15)]
    r[8:15] = keep
    stack = {}
    r[15] = HOME
    t = pc = steps = 0
    slot = None                         # where a branch goes after the instruction behind it
    while True:
        w = code[pc]
        steps += 1
        a, b, i = w >> 8 & 15, w >> 4 & 15, w & 255
        top, low = w >> 12, w & 15
        goto, now = None, None
        if top == 6:
            if low == 4: r[a] = s8(mem[r[b]]) & M32; r[b] += a != b
            elif low == 3: r[a] = r[b]
            elif low == 12: r[a] = r[b] & 255
            elif low == 11: r[a] = -r[b] & M32
            elif low == 6: r[a] = stack[r[b]]; r[b] += 4
            else: raise ValueError('unlztest: %04x' % w)
        elif top == 8:
            if a == 0:
                p = r[b] + low & M32
                if not 0 <= p < room: raise IndexError('writes at %d of %d' % (p, room))
                mem[p] = r[0] & 255
            elif a == 8: t = r[0] == s8(i) & M32
            elif a in (9, 11, 13, 15):
                if t == (a in (9, 13)):
                    if a > 11: goto = pc + 2 + s8(i)
                    else: now = pc + 2 + s8(i)
                elif a > 11: goto = pc + 2
            else: raise ValueError('unlztest: %04x' % w)
        elif top == 7: r[a] = r[a] + s8(i) & M32
        elif top == 14: r[a] = s8(i) & M32
        elif top == 3:
            if low == 12: r[a] = r[a] + r[b] & M32
            elif low == 8: r[a] = r[a] - r[b] & M32
            elif low == 7: t = s32(r[a]) > s32(r[b])
            elif low == 2: t = r[a] >= r[b]
            else: raise ValueError('unlztest: %04x' % w)
        elif top == 12 and a in (8, 9):
            if a == 9: r[0] &= i
            else: t = r[0] & i == 0
        elif top == 4:
            if i == 0x10: r[a] = r[a] - 1 & M32; t = r[a] == 0
            elif i == 0x01: t = r[a] & 1; r[a] >>= 1
            elif i in (0x09, 0x19, 0x29): r[a] >>= {0x09: 2, 0x19: 8, 0x29: 16}[i]
            elif i in (0x08, 0x18, 0x28): r[a] = r[a] << {0x08: 2, 0x18: 8, 0x28: 16}[i] & M32
            else: raise ValueError('unlztest: %04x' % w)
        elif top == 2:
            if low == 0:
                if not 0 <= r[a] < room: raise IndexError('writes at %d of %d' % (r[a], room))
                mem[r[a]] = r[b] & 255
            elif low == 6: r[a] -= 4; stack[r[a]] = r[b]
            elif low == 8: t = r[a] & r[b] == 0
            else: raise ValueError('unlztest: %04x' % w)
        elif top == 10: d = w & 4095; goto = pc + 2 + (d - 4096 if d & 2048 else d)
        elif top == 0 and i == 0x23: goto = pc + 2 + (s32(r[a]) >> 1)
        elif w == 0x000b: goto = 'back'
        elif w != 9: raise ValueError('unlztest: %04x' % w)
        if slot is not None:
            if slot == 'back':
                if r[8:15] != keep or r[15] != HOME: raise ValueError('registers')
                return r[0], steps
            pc, slot = slot, None
        elif now is not None: pc = now
        else: pc, slot = pc + 1, goto


def on(name, z, raw):
    room = len(raw) + (len(z) >> 8) + 64         # (coldlink.py's ROOM, parts.c's open_part)
    mem = bytearray(b'\xa5' * (room - len(z))) + z
    mem = mem if len(z) <= room else None
    if mem is None: return check(name, False, 'larger packed than not')
    try: n, steps = run(mem, room - len(z), len(z), len(raw))
    except (IndexError, ValueError) as e: return check(name, False, e)
    check(name, n == len(raw) and mem[:n] == raw, '%d bytes from %d, %.1f instructions a byte' % (len(raw), len(z), steps / max(1, len(raw))))


subprocess.check_call(['gcc', '-O2', '-w', '-o', T + '/lzpack', os.path.join(HERE, '..', '..', 'lib', 'host', 'lzpack.c')])
def packed(name, raw):
    open(T + '/in', 'wb').write(raw)
    subprocess.check_call([T + '/lzpack', T + '/in', T + '/out'])
    z = open(T + '/out', 'rb').read()
    check(name + ': unlz.py', unlz(z, len(raw) + (len(z) >> 8) + 64 - len(z)) == raw)
    on(name, z, raw)
    return z


R = random.Random(200)
noise = lambda n: bytes(R.randrange(256) for _ in range(n))
for n in (1, 2, 3, 4, 5, 17, 257, 258, 259, 513, 3000): packed('noise, %d' % n, noise(n))
for n in (1, 2, 3, 8, 9, 10, 300, 5000, 20000): packed('zeros, %d' % n, bytes(n))
for p in range(1, 21): packed('every %d bytes the same' % p, noise(p) * (700 // p))
# a match as far back as each kind of distance reaches, and one byte less and more
for d in (255, 256, 257, 511, 512, 513, 767, 768, 769, 65535, 65536, 65537, 131072, 131073, 196608, 196609, 262143, 262144, 262145):
    word = noise(40)
    packed('the same %d back' % d, word + R.randbytes(d - 40) + word + b'end')
z = packed('a long run, then what packs', noise(40000) + b'the same again, ' * 2000)          # (the parser must come out of a long run of literals)
check('a long run is left again', len(z) < 40600, len(z))
z = packed('words', b' '.join(R.choice([b'integrate', b'the', b'tangent', b'x', b'normal', b'to', b'curve']) for _ in range(4000)))
check('words pack', len(z) < 9000, len(z))


# streams made up: every number of literals with every length, in each kind of distance
def more(v, most): return b'' if v < most else b'\xff' * ((v - most) // 255) + bytes([(v - most) % 255])
def token(lits, c, dist, l): return bytes([min(len(lits), 3) << 6 | min(l, 7) << 3 | c]) + more(len(lits), 3) + lits + dist + more(l, 7)
COUNTS = (*range(0, 21), 256, 257, 258, 259, 512, 513)
for c in range(8):
    z = token(noise(900), 1, b'\x07', 0)
    size = 900 + 2
    for lits in COUNTS:
        for l in R.sample(COUNTS, 8) if lits else COUNTS:
            if c in (1, 2, 3): dist = noise(1)
            elif c == 4: dist = R.randrange(size + lits if size < 65536 else 65536).to_bytes(2, 'little')
            elif c > 4: dist = noise(2)
            else: dist = b''
            if c > 4 and size + lits <= (c - 4 << 16) + int.from_bytes(dist, 'little') + 1: z += token(noise(70000 * (c - 4) + 70000 - size), 1, b'\x01', 0); size = 70000 * (c - 3) + 2
            z += token(noise(lits), c, dist, l)
            size += lits + l + (3 if c > 3 else 2)
    z += token(noise(5), 0, b'', 0)             # (the last one: literals only)
    raw = unlz(z)
    mem = bytearray(len(raw)) + bytearray(64) + z          # (such a stream may be larger than what it says: it lies behind)
    try: n, _ = run(mem, len(raw) + 64, len(z), len(raw)); ok = n == len(raw) and mem[:n] == raw
    except (IndexError, ValueError) as e: ok, n = False, e
    check('made up, distance %d' % c, ok, n)
print('unlztest: passed %d of %d' % (passed, total))
sys.exit(passed != total)
