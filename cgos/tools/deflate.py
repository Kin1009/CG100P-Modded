"""V110DYNA: the smallest zlib stream we can make, for the pictures and texts packed into CGOS.g3a (2 MiB at most).
7-Zip's deflate encoder is 5 to 10 % smaller than zlib -9 and unpacks the same way (inflate.c), at the same speed.
Without 7z the stream is zlib's own: it works the same, the add-in is about 10 KB bigger."""
import os, shutil, struct, subprocess, sys, tempfile, zlib

def pack(raw):
    raw = bytes(raw)
    best = zlib.compress(raw, 9)
    for strat in range(4):
        for mem in range(5, 10):
            c = zlib.compressobj(9, zlib.DEFLATED, 15, mem, strat)
            best = min(best, c.compress(raw) + c.flush(), key=len)
    exe = shutil.which('7z') or shutil.which('7za')
    if not exe:
        print('deflate.py: no 7z: zlib streams, about 10 KB bigger in all', file=sys.stderr)
        return best
    with tempfile.TemporaryDirectory() as t:
        src = os.path.join(t, 'raw')
        open(src, 'wb').write(raw)
        for fb in (32, 64, 128, 258):
            gz = os.path.join(t, '%d.gz' % fb)
            subprocess.run([exe, 'a', '-tgzip', '-mx=9', '-mfb=%d' % fb, '-mpass=15', gz, src], check=True, stdout=subprocess.DEVNULL)
            g = open(gz, 'rb').read()
            at = g.index(b'\0', 10) + 1 if g[3] & 8 else 10        # (the gzip header, with its file name)
            best = min(best, b'\x78\xda' + g[at:-8] + struct.pack('>I', zlib.adler32(raw)), key=len)
    assert zlib.decompress(best) == raw
    return best
