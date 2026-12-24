"""V200CORE: the parts of a build (CG*.CGP, docs/ARCHITECTURE.md) for the suites that put it on the emulated calculator: beside
CGOS.g3a, in cgos/parts-cmtest/ for CGOS-cmtest.g3a. A build from before the parts has none. V200GIAC: giac's file belongs to every build and
is only for the 15 MB storage: a suite that wants it installed too uses GIAC, the same CGOS.g3a by another path."""
import glob, os, re, tempfile

CG = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
GIAC_FILE = os.path.join(CG, 'CGGIAC.CGP')                                      # tools/build-giac.sh
GIAC = os.path.join(CG, 'tests', 'out', 'withgiac', 'CGOS.g3a')
if os.path.exists(GIAC_FILE) and not os.path.exists(GIAC):
    os.makedirs(os.path.dirname(GIAC), exist_ok=True)
    t = tempfile.mktemp(dir=os.path.dirname(GIAC))
    os.symlink(os.path.join('..', '..', '..', 'CGOS.g3a'), t)
    os.replace(t, GIAC)                                                         # (several suites at once)
elif not os.path.exists(GIAC_FILE) and os.path.islink(GIAC): os.remove(GIAC)


def of(g3a):
    """[(path, name on the calculator)], those that belong to this very build"""
    folder, name = os.path.split(os.path.abspath(g3a))
    kind = re.match(r'CGOS-(\w+)\.g3a$', name)
    if kind: folder = os.path.join(folder, 'parts-' + kind.group(1))
    giac = os.path.abspath(g3a) == GIAC and os.path.exists(GIAC_FILE)
    if giac: folder = CG
    mark = re.search(rb'CGSET:([0-9a-f]{8})', open(g3a, 'rb').read()) if os.path.exists(g3a) else None
    return [(p, os.path.basename(p)) for p in sorted(glob.glob(folder + '/*.CGP')) if mark and open(p, 'rb').read(24)[16:] == mark.group(1)] + [(GIAC_FILE, 'CGGIAC.CGP')] * giac


def unpacked(g3a):
    """{pack: its bytes in memory}: the LZ4 blocks of its files"""
    r = {}
    for p in paths(g3a):
        if p == GIAC_FILE: continue                                             # (it runs in place: nothing is packed)
        b = open(p, 'rb').read()
        for i in range(int.from_bytes(b[64:66], 'big')):
            row = b[96 + 32 * i:128 + 32 * i]
            at, n = int.from_bytes(row[12:16], 'big'), int.from_bytes(row[16:20], 'big')
            z, out, i_ = b[at:at + n], bytearray(), 0
            while True:
                t, i_ = z[i_], i_ + 1
                def more(l):
                    nonlocal i_
                    while l >= 15 and z[i_] == 255: l, i_ = l + 255, i_ + 1
                    if l >= 15: l, i_ = l + z[i_], i_ + 1
                    return l
                l = more(t >> 4)
                out += z[i_:i_ + l]
                i_ += l
                if i_ >= len(z): break
                d, i_ = z[i_] | z[i_ + 1] << 8, i_ + 2
                for _ in range(more(t & 15) + 4): out.append(out[-d])
            r[row[:12].rstrip(b'\0').decode()] = bytes(out)
    return r


def puts(g3a): return ['put=%s:%s' % f for f in of(g3a)]                         # steps of the drivers (v101boot_emu, v200snap_emu ...)
def files(g3a): return [x for f in of(g3a) for x in ('--file', '%s:%s' % f)]     # cgemu's arguments
def paths(g3a): return [p for p, _ in of(g3a)]
