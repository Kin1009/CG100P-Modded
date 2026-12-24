#!/usr/bin/env python3
"""The late packs' format (tools/deflate.py pack64: Deflate64, matches from up to 64 KB back) and its reader (src/inflate.c zinflate_late).
    tests/inflate64test.py
1. packs back as they were, with matches that only Deflate64 can have, long runs and data that can't be packed; and no bigger than pack()
2. zinflate, which reads the user's files, doesn't take the format
3. damaged and cut streams, under the address sanitizer: an end, and nothing read or written outside
Prints 'passed N of M'."""
import os, random, subprocess, sys, tempfile
os.chdir(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, '../tools')
import deflate
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok: print('FAIL', name, info)
SRC = r'''#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inflate.h"
static uint8_t z[1 << 20], raw[1 << 20];
int main(int c, char **v)
{
    FILE *f = fopen(v[1], "rb"); int n = fread(z, 1, sizeof z, f); fclose(f);
    f = fopen(v[2], "rb"); int m = fread(raw, 1, sizeof raw, f); fclose(f);
    uint8_t *o = malloc(m), *q = malloc(n);
    memcpy(q, z, n);
    int late = zinflate_late(o, m, q, n), good = late == m && !memcmp(o, raw, m);
    printf("%d %d ", good, zinflate(o, m, q, n));
    free(o); free(q);
    srand(1);
    for(int t = 0; t < 300; t++) {
        int k = t % 3 ? n : rand() % n;
        q = malloc(k ? k : 1); o = malloc(m);
        memcpy(q, z, k);
        if(t % 3) for(int j = 0; j <= t % 7; j++) q[2 + rand() % (k - 2)] ^= 1 << rand() % 8;
        if(zinflate_late(o, m, q, k) > m) return 2;
        free(q); free(o);
    }
    printf("safe");
    return c - 3;
}
'''
random.seed(1)
noise = lambda n: bytes(random.getrandbits(8) for _ in range(n))
far = noise(45000)
code = open('../src/x_solve.c', 'rb').read()
DATA = {'far matches': far + far + far[:20000], 'text': code[:290000], 'a run': b'\0' * 200000 + far[:100], 'noise': noise(70000), 'short': code[:9000]}
with tempfile.TemporaryDirectory() as t:
    open(t + '/t.c', 'w').write(SRC)
    check('it builds', subprocess.run(['gcc', '-g', '-O1', '-w', '-DCG_COLD', '-fsanitize=address,undefined', '-I../src', t + '/t.c', '../src/inflate.c', '-o', t + '/t']).returncode == 0)
    for n, raw in DATA.items():
        z = deflate.pack64(raw)
        open(t + '/z', 'wb').write(z); open(t + '/raw', 'wb').write(raw)
        r = subprocess.run([t + '/t', t + '/z', t + '/raw'], capture_output=True, text=True)
        o = r.stdout.split() + ['', '', '']
        check(n + ': back as it was', o[0] == '1', r)
        check(n + ': zinflate takes only deflate', o[1] == (str(len(raw)) if z[0] == 0x78 else '-1'), (z[:2], o))
        check(n + ': damaged and cut', r.returncode == 0 and o[2] == 'safe', r.stderr[-400:])
        check(n + ': no bigger', len(z) <= len(deflate.pack(raw)))
    if deflate.shutil.which('7z') or deflate.shutil.which('7za'): check('far matches: found', len(deflate.pack64(DATA['far matches'])) < 50000)
    else: check('no 7z: plain deflate', deflate.pack64(DATA['text'])[0] == 0x78)
print('inflate64test: passed %d of %d' % (passed, total))
