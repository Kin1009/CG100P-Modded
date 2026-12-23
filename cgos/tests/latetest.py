#!/usr/bin/env python3
"""The late packs (src/coldstr.h): the constants of the files that CMakeLists.txt lists as LATE are not there until
LATE_READY(name) has unpacked them, and the simulator, where they are always there, would not notice a way in that forgets it.
    tests/latetest.py [-v]
1. ways in   what other files use of a pack: only functions that ask LATE_READY first, or that read no constant (NONE), and
             the tables in READ, by files that ask themselves.
2. the start a simulator whose packs can't be read until LATE_READY asks for them: it starts, and shows the same screens as the
             ordinary one in the apps that use them; no pack is asked for by the start itself.
Prints 'passed N of M'."""
import glob, os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from sciplay import LET
os.chdir(os.path.dirname(os.path.abspath(__file__)))
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, info))

LATE = dict(x.split('=') for x in re.search(r'\n  LATE (.*)', open('../CMakeLists.txt').read()).group(1).split())
SRC = {n: sorted(glob.glob('../' + p[:-4] + ('.c' if not p.endswith('.c.obj') else ''))) for n, p in LATE.items()}
SRC['python'] += glob.glob('../mpy/py/*.c')
NONE = {'xf_has_letters', 'mpy_running', 'mpy_heap_size', 'mpy_stop', 'mpy_line', 'mpy_syntax_ok'}    # (the last three: only after mpy_start)
READ = {('x_solve.c', 'xf_forms')}
obj = lambda f: '../sim/build/obj%s/%s.o' % ('py' if '/mpy/' in f else '', os.path.basename(f)[:-2])

#--- 1. ways in
def nm(o): return [l.split() for l in subprocess.run(['nm', o], capture_output=True, text=True).stdout.splitlines()]
every = sorted(glob.glob('../sim/build/obj/*.o') + glob.glob('../sim/build/objpy/*.o'))
for name, files in SRC.items():
    own = {os.path.normpath(obj(f)) for f in files}
    check('%s: its files' % name, files and all(os.path.exists(o) for o in own), own)
    defined = {s[2]: s[1] for o in own for s in nm(o) if len(s) == 3 and s[1] in 'TRDB'}
    text = '\n'.join(open(f, encoding='latin1').read() for f in files)
    used = {}
    for o in every:
        if os.path.normpath(o) in own: continue
        for s in nm(o):
            if s[0] == 'U' and s[1] in defined: used.setdefault(s[1], set()).add(os.path.basename(o)[:-2] + '.c')
    check('%s: used by other files' % name, used)
    for s, by in sorted(used.items()):
        if defined[s] == 'T':
            body = re.search(r'\n[a-z][^\n;]*\b%s\([^;{]*\)\s*\{(.*?\n.*?\n.*?\n)' % s, text, re.S)
            check('%s: %s asks first (%s)' % (name, s, ', '.join(sorted(by))), s in NONE or body and 'LATE_READY(%s)' % name in body.group(1), body and body.group(1))
        elif defined[s] == 'R':
            check('%s: the table %s only where it is asked for' % (name, s), all((f, s) in READ for f in by), by)
for f, s in sorted(READ):
    code = open('../src/' + f, encoding='latin1').read()
    fn = [b for b in re.split(r'\n}\n', code) if re.search(r'\b%s\b' % s, re.sub(r'/\*.*?\*/', '', b, flags=re.S))]
    check('%s asks before it reads %s' % (f, s), fn and all(0 <= b.find('LATE_READY') < re.search(r'= *&?%s\b' % s, b).start() for b in fn))

#--- 2. a simulator that faults
HOOK = '''#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include "coldstr.h"
%s
static void fault(int s, siginfo_t *i, void *c) { fprintf(stderr, "LATE fault at %%p\\n", i->si_addr); _exit(99); }
__attribute__((constructor)) static void hide(void)
{
    struct sigaction a = { .sa_sigaction = fault, .sa_flags = SA_SIGINFO };
    sigaction(SIGSEGV, &a, NULL);
    %s
}
bool late_unpack(late_t const *p)
{
    if(!*p->done) { *p->done = 1; mprotect(p->ram, p->len, PROT_READ); fprintf(stderr, "LATE unpacked\\n"); }
    return true;
}
'''
PAD = '__attribute__((section("late_%s"), aligned(4096))) char const late_%s_%s[4096] = { 1 };\n'
tmp = tempfile.mkdtemp()
try:
    open(tmp + '/head.c', 'w').write(''.join(PAD % (n, n, 'head') for n in SRC))
    open(tmp + '/tail.c', 'w').write(''.join(PAD % (n, n, 'tail') for n in SRC))
    decl = ''.join('extern char const late_%s_head[], late_%s_tail[]; static int32_t done_%s; late_t late_%s = { 0 };\n' % (n, n, n, n) for n in SRC)
    init = ''.join('late_{0}.ram = (uint8_t *)late_{0}_head; late_{0}.done = &done_{0}; late_{0}.len = late_{0}_tail - late_{0}_head; mprotect(late_{0}.ram, late_{0}.len, PROT_NONE); '.format(n) for n in SRC)
    open(tmp + '/hook.c', 'w').write(HOOK % (decl, init))
    base = 'gcc -w -O1 -fno-pie -fno-merge-constants -DM2_HOST -DCG_LATE_TEST'.split()
    def cc(a):
        n, f = a
        o = '%s/%s%s.o' % (tmp, 'py_' if '/mpy/' in f else '', os.path.basename(f)[:-2])
        fl = ['-DNDEBUG', '-I../mpy'] if '/mpy/' in f else '-DSIM_COST_ON -I../sim -I../src -include fxprintf.h -DSIM_WRAP_TEXT'.split()
        rc = subprocess.run(base + fl + ['-c', f, '-o', o]).returncode
        if n: rc |= subprocess.run(['objcopy', '--rename-section', '.rodata=late_' + n, o]).returncode
        return rc, o
    jobs = [(n, f) for n, fs in SRC.items() for f in fs] + [('', '../src/coldstr.c'), ('', '../src/x_solve.c')]
    with ThreadPoolExecutor(6) as ex: made = list(ex.map(cc, jobs))
    mine = {os.path.normpath(obj(f)) for _, f in jobs}
    rest = [o for o in every if os.path.normpath(o) not in mine]
    pads = []
    for f in ('head', 'hook', 'tail'):
        pads.append('%s/%s_.o' % (tmp, f))
        made.append((subprocess.run(['gcc', '-w', '-fno-pie', '-I../src', '-c', '%s/%s.c' % (tmp, f), '-o', pads[-1]]).returncode, ''))
    rc = subprocess.run(['gcc', '-w', '-no-pie', '-Wl,--wrap=os_text', '-Wl,--wrap=m2_draw', '-Wl,--wrap=m2_draw_color', '-o', tmp + '/sim', pads[0], pads[1]]
                        + [o for _, o in made if o] + rest + ['../sim/build/assets.o', pads[2], '-lm']).returncode
    check('the simulator with hidden packs builds', not any(r for r, _ in made) and not rc)
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    def shot(exe, keys):
        st = tempfile.mkdtemp(dir=tmp)
        r = subprocess.run([exe] + keys.split(), capture_output=True, env=dict(env, SIM_APP='os', SIM_STORE=st))
        return r.returncode, r.stdout, r.stderr.decode('latin1').count('LATE unpacked'), r.stderr.decode('latin1')[-200:]
    W = lambda s: 'CATALOG ' + ' '.join(LET[c] for c in s)
    # keys from HOME, and how many packs they need: HOME's search has the science forms' names, Equation the Formula Solver
    WAYS = [('', 0), ('1 1 PLUS 2 EXE', 0), ('CATALOG', 0), ('SETTINGS', 0), (W('MASS'), 1), (W('MASS') + ' OK', 1), (W('NORMAL') + ' OK', 1),
            ('SQRT', 1), ('SQRT DOWN DOWN DOWN DOWN OK', 1), ('SQRT DOWN DOWN DOWN DOWN DOWN OK OK OK', 1),
            ('2', 0), ('2 TOOLS', 1), ('2 TOOLS 1 1 2 0 EXE NEXTTAB', 1), ('POW', 0), ('POW NEXTTAB 2 POW 1 0 EXE', 1)]
    for keys, n in WAYS:
        a, b = shot('../sim/build/sim', keys), shot(tmp + '/sim', keys)
        check('[%s]: the same screen, %d unpacked' % (keys, n), a[0] == b[0] == 0 and a[1] == b[1] and b[2] == n, (a[0], b[0], a[1] == b[1], b[2:]))
finally:
    shutil.rmtree(tmp, ignore_errors=True)
print('latetest: passed %d of %d' % (passed, total))
