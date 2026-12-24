#!/usr/bin/env python3
"""A stand-in for CASIO's OS image, for whoever has none (GitHub's machines, contributors): standin.py OUT
The simulator reads its fonts and a few hundred words from the OS image. This makes a file of the same shape out of this repository
alone: our own fonts (lib/fonts) where CASIO's would be, the names of functions from tools/mkcatalog.py, nothing for the rest.
Nothing in it comes from CASIO's image. Every screen looks different with it: what is compared with a real screen can't pass,
values, words and what a key does can (tests/README.md, "Without the OS image")."""
import os, re, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
SIZE, BASE = 12 << 20, 0x80000000
os_ = bytearray(SIZE)
CELL = {'font_s': (11, 13), 'font_m': (14, 17), 'font_l': (25, 23)}


def font(name):
    """{character: (advance, [a row's pixels as bits, the leftmost highest, 32 wide])}"""
    w, h = CELL[name]
    out = {}
    for start, n in ((0x20, 96), (0xa0, 96), (0x390, 64), (0x2190, 16), (0x2200, 112)):
        im = Image.open('%s/../../lib/fonts/%s/U+%04X.png' % (HERE, name, start)).convert('L')
        px = im.load()
        for i in range(n):
            x0, y0 = i % 16 * w, i // 16 * h
            adv = max([x + 1 for x in range(w) for y in range(h) if px[x0 + x, y0 + y] < 250], default=0)
            if adv: out[start + i] = adv, [sum(1 << (31 - x) for x in range(w) if px[x0 + x, y0 + y] < 100) for y in range(h)]
    return out


# CASIO's character codes that aren't ASCII: what they show (docs: the codes the sources use)
ONE = {0x0f: '×', 0x10: '≤', 0x11: '≠', 0x12: '≥', 0x13: '→', 0x86: '√', 0x87: '-', 0x89: '+', 0x90: 'x', 0x99: '-', 0x9c: '°', 0xa9: '×', 0xb9: '÷'}
E5 = {0x51: 'Σ', 0x5d: '∞', 0x98: '←', 0x99: '→', 0x9a: '↑', 0x9b: '↓', 0xc2: '²', 0xc3: '³', 0xdb: '¯'}
E6 = {0x91: '→', 0x9e: '→', 0xbb: '∫', 0xaa: '·', 0xb7: '≈'}
GREEK = 'ΑΒΓΔΕΖΗΘΙΚΛΜΝΞΟΠΡΣΤΥΦΧΨΩ'
for i, c in enumerate(GREEK): E5.setdefault(0x40 + i, c); E6.setdefault(0x40 + i, c.lower())
for i in range(10): E5.setdefault(0xc0 + i, str(i)); E5.setdefault(0xd0 + i, str(i))
for i, c in enumerate(' ÀÁÂÃÄÅÇÈÉÊËÌÍÎÏÑÒÓÔÕÖØÙÚÛÜ'):
    if i: E5[i] = c; E6[i] = c.lower()
E7 = {i: chr(i) for i in range(0x21, 0x7f)}
F7 = {0x50: 'i', 0x53: '∞', 0x54: '∠'}
PAGE = {0: {**{i: chr(i) for i in range(0x20, 0x7f)}, **ONE}, 0xe5: E5, 0xe6: E6, 0xe7: E7, 0x7f: F7}


def glyph(f, page, code, rows, width):
    """rows of 32 bits and the advance; a code with no picture here: a box with the code in it as dots, so that no two are alike"""
    c = PAGE[page].get(code)
    if c and ord(c) in f:
        adv, g = f[ord(c)]
        cut = max(0, len(g) - rows) // 2
        g = g[cut:cut + rows]
        top = (rows - len(g)) // 2
        return min(adv, width), [0] * top + g + [0] * (rows - top - len(g))
    if page == 0 and code < 0x20: return 0, [0] * rows
    g, w = [0] * rows, 8
    bits = (page & 15) << 8 | code
    for r in range(8):
        g[(rows - 8) // 2 + r] = 0xfe000000 if r in (0, 7) else 0x82000000 | (bits >> 2 * (r - 1) & 3) << 27
    return w, g


pool, POOL = {}, [0x804bf000]


def prop(data, index, rows, name, page, more):
    f, ROOM = font(name), [data]
    for code in range(256):
        w, g = glyph(f, page, code, rows, 16)
        if not w: continue
        w = max(2, min(16, w + more)) if chr(code) != ' ' or more >= 0 else w
        n = 1 if w <= 8 else 2
        b = b''.join((r >> 16).to_bytes(2, 'big')[:n] for r in g)
        if not data <= pool.get(b, 0) < data + 65536:                   # in the font's own room, then in the one behind them all
            at = ROOM if ROOM[0] + len(b) <= index else POOL
            pool[b] = at[0]; os_[at[0] - BASE:at[0] - BASE + len(b)] = b; at[0] += len(b)
        off = pool[b] - data
        assert 0 <= off < 65536
        os_[index - BASE + 4 * code:index - BASE + 4 * code + 4] = off.to_bytes(2, 'big') + w.to_bytes(2, 'big')


# (the places are osfont.c's and math2d.c's. The last number: columns added to each letter, so that a line is about as long as the screens
# are laid out for and wraps about where it should)
for data, index, rows, name, page, more in (
        (0x804b4e1c, 0x804b6040, 18, 'font_m', 0, 2), (0x804b6956, 0x804b8606, 18, 'font_m', 0xe5, 2), (0x804b8a06, 0x804ba6c8, 18, 'font_m', 0xe6, 2),
        (0x804baac8, 0x804bb2f0, 18, 'font_m', 0xe7, -1), (0x804b6440, 0x804b6506, 18, 'font_m', 0x7f, 2), (0x804bb718, 0x804bbbb2, 11, 'font_s', 0, 1),
        (0x804bccc6, 0x804bd2c0, 11, 'font_s', 0, 3), (0x804bd75c, 0x804bde7c, 16, 'font_s', 0, 2), (0x804be27c, 0x804be56c, 16, 'font_s', 0xe5, 2),
        (0x804be96c, 0x804bebec, 16, 'font_s', 0xe6, 2)):
    prop(data, index, rows, name, page, more)
big, mid = font('font_l'), font('font_m')
for first, last, page in ((0, 0xd8, 0), (218, 0xaf, 0xe7), (394, 0xfe, 0xe6), (649, 0xfd, 0xe5), (903, 0xc7, 0x7f)):
    for code in range(last + 1):
        w, g = glyph(big, page, code, 24, 18)
        a = 0x8049b184 - BASE + 72 * (first + code)
        os_[a:a + 72] = b''.join((r >> max(0, 18 - w) // 2 >> 8).to_bytes(3, 'big') for r in g)
for first, page in ((0, 0), (217, 0xe5), (471, 0xe6)):
    for code in range(0xd9 if not page else 254):
        w, g = glyph(mid, page, code, 18, 12)
        a = 0x804ae804 - BASE + 36 * (first + code)
        os_[a:a + 36] = b''.join((r >> 16).to_bytes(2, 'big') for r in g)
os_[0x20020:0x2002a] = b'STAND-IN  '


def catalog_names():
    """The Catalog's labels are read from the image too. Their words are in tools/mkcatalog.py, their places in src/catalog_data.h: its
    lists are gone through once more with a number for each text, and the n-th there is the n-th here"""
    src = open(HERE + '/../tools/mkcatalog.py', encoding='utf-8').read()
    src = src[:src.index("\nh = ['/* Generated")].replace("D = open(OS, 'rb').read()", 'D = b""').replace('def os_find(', 'def unused(')
    texts = []
    def os_find(s, windows=None): texts.append(s); return 0, len(texts) - 1
    g = {'__name__': 'catalog', '__file__': HERE + '/../tools/mkcatalog.py', 'os_find': os_find}
    sys.path.insert(0, HERE + '/../tools')
    exec(compile(src, 'mkcatalog.py', 'exec'), g)
    head = open(HERE + '/../src/catalog_data.h').read()
    def arr(name): return [int(x, 0) for x in re.findall(r'\b0x[0-9a-f]+|\b\d+', re.search(name + r'\[[^=]*= \{(.*?)\};', head, re.S)[1])]
    win, off, info, names, menus = (arr(n) for n in ('cat_windows', 'cat_off', 'cat_info', 'cat_names', 'cat_menus'))
    def put(at, s): os_[at - BASE:at - BASE + len(s) + 1] = s + b'\0'
    for (w, o, a), h, i in zip(g['labels'], off, info):
        if w != 3 and i & 3 != 3: put(win[i & 3] + h, texts[o])
    for (o, ref), h in zip(g['entries'], names):
        if h and o and not (h | o) & 0x8000: put(win[0] + h, texts[o])
    for (o, *_), h in zip(g['table'], menus[::3]):
        if h and o and not (h | o) & 0x8000: put(win[0] + h, texts[o])


catalog_names()


if __name__ == '__main__':
    out = sys.argv[1] if len(sys.argv) > 1 else HERE + '/build/standin.bin'
    with open(out + '.new', 'wb') as f: f.write(os_)
    os.replace(out + '.new', out)
