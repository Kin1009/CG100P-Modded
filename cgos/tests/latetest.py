#!/usr/bin/env python3
"""The late packs (src/coldstr.h): the constants of the files that CMakeLists.txt lists as LATE are not there until
LATE(name) has unpacked them, and the simulator, where they are always there, would not notice a way in that forgets it.
    tests/latetest.py [-v]
1. ways in   what other files use of a pack: only functions that ask LATE() first, or that read no constant (NONE), and
             the tables in READ, by files that ask themselves.
2. the start a simulator whose packs can't be read until LATE() asks for them: it starts, and shows the same screens as the
             ordinary one in the apps that use them; no pack is asked for by the start itself.
3. the shared area (SHARE)  the packs that take turns: one that another has taken the place of can't be read again until it is
             asked for (on the calculator that would be the other's bytes). From every screen of one to every screen of
             another and back, all the text drawn on the way is the ordinary simulator's; and at each change all of the
             memory is searched for pointers into the pack that goes: only its own files may keep one.
             The functions of the files under LATE_CODE are in their pack here too: called while it is not there, they fault.
Prints 'passed N of M'."""
import bisect, glob, os, re, shutil, subprocess, sys, tempfile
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
SHARE = re.search(r'\n  SHARE (.*)', open('../CMakeLists.txt').read()).group(1).split()
CODE = [q.split('.obj/')[0].removesuffix('.obj') + '.obj' for x in re.search(r'\n  LATE_CODE (.*)', open('../CMakeLists.txt').read()).group(1).split() for q in x.split('=')[1].split(',')]      # (their functions are in the pack too)
SRC = {n: sorted(f for q in p.split(',') for f in glob.glob('../' + q[:-4] + ('' if q.endswith('.c.obj') else '.c'))) for n, p in LATE.items()}
SRC['python'] += glob.glob('../mpy/py/*.c')
NONE = {'xf_has_letters', 'mpy_running', 'mpy_heap_size', 'mpy_stop', 'mpy_line', 'mpy_syntax_ok'}    # (the last three: only after mpy_start)
READ = {('x_solve.c', 'xf_forms')}
NOTES = {(f, 'sn_notes') for f in ('dist.c', 'stat.c', 'stattests.c')}      # (the table of the statistics notes: only x_statnotes.h's functions read it)
SUBJECTS = [n for n in SHARE if n not in ('solve', 'notes')]
ADDR = {('catalog.c', 'sci_gcse')}        # (its address only, for sci_first)
SCIENCES = {os.path.basename(f) for n in SUBJECTS for f in SRC[n]}       # (they run only inside sci.c, and use its functions freely)
SUBJ = {('sci.c', os.path.basename(f)[:-2]) for n in SUBJECTS for f in SRC[n]}      # (its table of subjects: read after LATE_TAKE, 3. below)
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
            if s[0] == 'U' and s[1] in defined and not (name == 'sci' and os.path.basename(o)[:-2] + '.c' in SCIENCES): used.setdefault(s[1], set()).add(os.path.basename(o)[:-2] + '.c')
    check('%s: used by other files' % name, used)
    for s, by in sorted(used.items()):
        if defined[s] == 'T':
            body = re.search(r'\n[a-z][^\n;]*\b%s\([^;{]*\)(?: */\*[^\n]*?\*/)?\s*\{(.*?\n.*?\n.*?\n)' % s, text, re.S)
            check('%s: %s asks first (%s)' % (name, s, ', '.join(sorted(by))), s in NONE or body and 'LATE(%s);' % name in body.group(1), body and body.group(1))
        elif defined[s] == 'R':
            check('%s: the table %s only where it is asked for' % (name, s), all((f, s) in READ | SUBJ | ADDR | NOTES for f in by), by)
for f, s in sorted(ADDR):
    code = re.sub(r'/\*.*?\*/', '', open('../src/' + f, encoding='latin1').read(), flags=re.S)
    check('%s takes only the address of %s' % (f, s), re.findall(r'\b%s\b' % s, code) and len(re.findall(r'\b%s\b' % s, code)) == len(re.findall(r'sci_first\(&%s\)' % s, code)))
by = [l for f in glob.glob('../src/*.[ch]') if not f.endswith('x_statnotes.c') for l in open(f, encoding='latin1').read().split('\n') if re.search(r'\bsn_notes\b', l) and not l.startswith('extern')]
check('the statistics notes: the pack asked for in each of the 5 calls of its table', len(by) == 5 and all(re.search(r'\{ LATE\(notes\); sn_notes\.\w+\([^;]*\); \}$', l) for l in by), by)
for f, s in sorted(READ):
    code = open('../src/' + f, encoding='latin1').read()
    fn = [b for b in re.split(r'\n}\n', code) if re.search(r'\b%s\b' % s, re.sub(r'/\*.*?\*/', '', b, flags=re.S))]
    check('%s asks before it reads %s' % (f, s), fn and all(0 <= b.find('LATE(') < re.search(r'= *&?%s\b' % s, b).start() for b in fn))

#--- 2. a simulator that faults
HOOK = '''#define _GNU_SOURCE
#include <malloc.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "coldstr.h"
%s
static void fault(int s, siginfo_t *i, void *c) { fprintf(stderr, "LATE fault at %%p\\n", i->si_addr); _exit(99); }
static void look(late_t const *p, int start);
__attribute__((constructor)) static void hide(void)
{
    struct sigaction a = { .sa_sigaction = fault, .sa_flags = SA_SIGINFO };
    sigaction(SIGSEGV, &a, NULL);
    if(getenv("LATE_LOOK")) mallopt(M_PERTURB, 0xa5);       /* (what is freed is overwritten: only what is in use is looked at) */
    %s
}
static char const *name(late_t const *p) { return %s; }
static struct { unsigned long *q, v; } was[64];      /* the C library's own numbers that look like one, there before main */
static int nwas;
static void look(late_t const *p, int start)           /* pointers into it, in everything writable but the stack */
{
    FILE *f = fopen("/proc/self/maps", "r");
    char l[400], r[8], w[300];
    unsigned long a, b;
    while(fgets(l, sizeof l, f)) {
        w[0] = 0;
        if(sscanf(l, "%%lx-%%lx %%7s %%*s %%*s %%*s %%299s", &a, &b, r, w) < 3 || r[1] != 'w' || r[0] != 'r' || (w[0] == '[' && strcmp(w, "[heap]")) || strstr(w, ".so")) continue;
        if(start && a < 1UL << 32) continue;
        for(unsigned long *q = (unsigned long *)a; (unsigned long)q < b; q++)
            if(*q >= (unsigned long)p->ram && *q < (unsigned long)p->ram + p->len && q != (unsigned long *)&p->ram) {
                int i = 0;
                if(start) { if(nwas < 64) { was[nwas].q = q; was[nwas++].v = ~*q; } continue; }
                while(i < nwas && (was[i].q != q || was[i].v != ~*q)) i++;
                if(i == nwas) fprintf(stderr, "LATE pointer %%s %%lx %%s %%lx\\n", name(p), (unsigned long)q, w[0] == '[' ? "heap" : "static", *q);
            }
    }
    fclose(f);
}
void late_unpack(late_t const *p, late_t const *over)
{
    if(over) { if(getenv("LATE_LOOK")) look(over, 0); *over->done = 0; mprotect(over->ram, over->len, PROT_NONE); fprintf(stderr, "LATE gone %%s\\n", name(over)); }
    *p->done = 1; mprotect(p->ram, p->len, PROT_READ | PROT_EXEC); fprintf(stderr, "LATE unpacked %%s\\n", name(p));
}
uint8_t *late_copy(late_t const *p)
{
    uint8_t *m = malloc(p->len);
    mprotect(p->ram, p->len, PROT_READ | PROT_EXEC); memcpy(m, p->ram, p->len); if(!*p->done) mprotect(p->ram, p->len, PROT_NONE);
    return m;
}
'''
# the shared packs at addresses that no number in memory looks like by chance (near 0x777777 every grey of a picture did)
AT = ['-Wl,--section-start=late_%s=%#x' % (n, 0x5b6d1000 + 0x400000 * i) for i, n in enumerate(SHARE)]
PAD = '__attribute__((section("late_%s"), aligned(4096))) char const late_%s_%s[4096] = { 1 };\n'
tmp = tempfile.mkdtemp()
try:
    open(tmp + '/head.c', 'w').write(''.join(PAD % (n, n, 'head') for n in SRC))
    open(tmp + '/tail.c', 'w').write(''.join(PAD % (n, n, 'tail') for n in SRC))
    decl = ''.join('extern char const late_%s_head[], late_%s_tail[]; static int32_t done_%s; late_t late_%s = { 0 };\n' % (n, n, n, n) for n in SRC)
    init = ''.join('late_{0}.ram = (uint8_t *)late_{0}_head; late_{0}.done = &done_{0}; late_{0}.len = late_{0}_tail - late_{0}_head; late_{0}.share = {1}; if({1} && getenv("LATE_LOOK")) look(&late_{0}, 1); mprotect(late_{0}.ram, late_{0}.len, PROT_NONE); '.format(n, int(n in SHARE)) for n in SRC)
    open(tmp + '/hook.c', 'w').write(HOOK % (decl, init, ' : '.join('p == &late_%s ? "%s"' % (n, n) for n in SRC) + ' : "?"'))
    base = 'gcc -w -O1 -fno-pie -fno-merge-constants -DM2_HOST -DCG_LATE_TEST'.split()
    def cc(a):
        n, f = a
        o = '%s/%s%s.o' % (tmp, 'py_' if '/mpy/' in f else '', os.path.basename(f)[:-2])
        fl = ['-DNDEBUG', '-I../mpy'] if '/mpy/' in f else '-DSIM_COST_ON -I../sim -I../src -include fxprintf.h -DSIM_WRAP_TEXT'.split()
        rc = subprocess.run(base + fl + ['-c', f, '-o', o]).returncode
        if n: rc |= subprocess.run(['objcopy', '--rename-section', '.rodata=late_' + n] + (['--rename-section', '.text=late_' + n] if f[3:] + '.obj' in CODE else []) + [o]).returncode
        return rc, o
    jobs = [(n, f) for n, fs in SRC.items() for f in fs] + [('', '../src/coldstr.c')] + [('', '../src/' + f) for f, _ in sorted(NOTES)]        # (those ask for the notes' pack themselves)
    with ThreadPoolExecutor(int(os.environ.get("SIM_JOBS", "6"))) as ex: made = list(ex.map(cc, jobs))
    mine = {os.path.normpath(obj(f)) for _, f in jobs}
    rest = [o for o in every if os.path.normpath(o) not in mine]
    pads = []
    for f in ('head', 'hook', 'tail'):
        pads.append('%s/%s_.o' % (tmp, f))
        made.append((subprocess.run(['gcc', '-w', '-fno-pie', '-DCG_LATE_TEST', '-I../src', '-c', '%s/%s.c' % (tmp, f), '-o', pads[-1]]).returncode, ''))
    rc = subprocess.run(['gcc', '-w', '-no-pie', '-Wl,--wrap=os_text', '-Wl,--wrap=m2_draw', '-Wl,--wrap=m2_draw_color', '-Wl,-Map=' + tmp + '/map', *AT, '-o', tmp + '/sim', pads[0], pads[1]]
                        + [o for _, o in made if o] + rest + ['../sim/build/assets.o', pads[2], '-lm']).returncode
    check('the simulator with hidden packs builds', not any(r for r, _ in made) and not rc)
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    def shot(exe, runs, **more):        # (runs: keys, then keys after the next start, on the same storage)
        st = tempfile.mkdtemp(dir=tmp)
        got = []
        for keys in runs:
            r = subprocess.run([exe] + keys.split(), capture_output=True, env=dict(env, SIM_APP='os', SIM_STORE=st, **more))
            err = r.stderr.decode('latin1')
            got.append((r.returncode, r.stdout, set(re.findall('LATE unpacked (\\w+)', err)), err[-200:], err))
        return got
    W = lambda s: 'CATALOG ' + ' '.join(LET[c] for c in s)
    SEARCH = {'catalog', 'solve', 'sci'}        # (the sciences' own packs only as copies, for the index)
    # keys from HOME, and the packs they need; ('a', 'b'): b after the next start
    WAYS = [('', set()), ('1 1 PLUS 2 EXE', None), ('SETTINGS', None), ('CATALOG', None), (W('MASS'), SEARCH), (W('MASS') + ' OK', SEARCH),
            (W('NORMAL') + ' OK', SEARCH), ('SQRT', {'sci'}), ('SQRT DOWN DOWN DOWN DOWN OK', {'sci', 'lab'}),
            ('SQRT DOWN DOWN DOWN DOWN DOWN OK OK OK', {'sci', 'lab'}), ('2 TOOLS', None), ('2 TOOLS 1 1 2 0 EXE NEXTTAB', None),
            ('POW', set()), ('POW CATALOG', set()), ('POW NEXTTAB 2 POW 1 0 EXE', {'python'}), ('1 CATALOG', {'catalog'}), ('1 CATALOG 1 OK', {'catalog'})]
    WAYS += [('HOME ' + k + e, None) for k in ('0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'XTT', 'FRAC', 'SQUARE', 'EXP', 'COMMA', 'SIN', 'COS')
             for e in ('', ' OK', ' TOOLS', ' TOOLS OK', ' TOOLS DOWN DOWN OK', ' CATALOG', ' VARIABLE', ' OK 2 EXE 3 EXE')]
    WAYS += [('%s %s' % (app, t), None) for app in ('4', '4 1 EXE 2 EXE 5 EXE', '3', '3 OK') for t in ('TOOLS', 'TOOLS 1', 'TOOLS 2', 'TOOLS 3', 'TOOLS 4', 'TOOLS 5', 'NEXTTAB TOOLS', 'NEXTTAB TOOLS 1', 'NEXTTAB TOOLS 2', 'NEXTTAB TOOLS 3')]
    jobs = [(k, n, {}) for k, n in WAYS]
    for k in (W('MASS') + ' OK', 'SQRT DOWN DOWN DOWN DOWN OK OK OK', '2 TOOLS 1 1 2 0 EXE', '0', '0 OK', '1 CATALOG', 'POW NEXTTAB', '2 DOWN OK'):
        for lang in ('fr', 'it'): jobs.append((k, None, {'SIM_LANG': lang}))
        for then in ('', 'HOME', '1 1 PLUS 2 EXE', 'SQRT', 'SHIFT BACK'): jobs.append(((k + ' PAUSE=3000', then), None, {}))
    def pair(j):
        runs = j[0] if isinstance(j[0], tuple) else (j[0],)
        return shot('../sim/build/sim', runs, **j[2]), shot(tmp + '/sim', runs, **j[2])
    with ThreadPoolExecutor(int(os.environ.get("SIM_JOBS", "6"))) as ex: res = list(ex.map(pair, jobs))
    for (keys, need, more), (A, B) in zip(jobs, res):
        for a, b in zip(A, B):
            check('[%s]%s: the same screen%s' % (keys, more or '', '' if need is None else ', unpacks ' + str(sorted(need))),
                  a[0] == b[0] == 0 and a[1] and a[1] == b[1] and need in (None, b[2]), (a[0], b[0], a[1] == b[1], sorted(b[2]), b[3] if b[0] else ''))
    for th in ('1', '6'):
        a, b = shot('../sim/build/sim', ('',), SIM_THEME=th), shot(tmp + '/sim', ('',), SIM_THEME=th)
        check('the start in theme %s unpacks nothing' % th, a[0][1] == b[0][1] and not b[0][2], b[0][2])
    #--- 3. the shared area
    sciences = [n for n in SUBJECTS if any(os.path.getsize(obj(f)) > 20000 for f in SRC[n])]      # (not one still without forms)
    CHEM, BIO = 'SQRT DOWN DOWN DOWN DOWN OK', 'SQRT DOWN DOWN DOWN DOWN DOWN OK'
    A = [W('TANGENT') + ' OK', W('PROJECTILE') + ' OK 2 0 EXE 3 0 EXE NEXTTAB', W('SOLVE') + ' OK', '2 TOOLS OK', '4 1 EXE 2 EXE 5 EXE TOOLS', '1 1 PLUS 2 EXE TOOLS DOWN OK']
    B = [CHEM, CHEM + ' OK OK 1 EXE 2 EXE 3 EXE NEXTTAB', CHEM + ' DOWN OK DOWN OK', BIO + ' OK OK 5 EXE', W('TITRATION') + ' OK 1 EXE NEXTTAB TOOLS', W('PHOTOSYNTHESIS') + ' OK TOOLS OK', 'SQRT DOWN DOWN DOWN DOWN']
    # (Physics and GCSE Maths, once their files have forms; that one with its exam board only)
    LT = 'SHIFT CATALOG ' + ' '.join(LET[c] for c in 'LESS') + ' DOWN EXE'
    MORE = {'phys': [(W('RESISTIVITY') + ' OK 1 EXE', {})],
            'gcse': [(k, {'SIM_BOARD': '2'}) for k in (W('PYRAMID') + ' OK 1 EXE', 'SQRT OK OK OK 1 EXE', W('INEQUALITY') + ' OK 2 XTT ' + LT + ' 6 EXE NEXTTAB TOOLS EXE', W('HISTOGRAM') + ' OK TOOLS OK')]}
    IN = ['CATALOG', 'OK CATALOG', '1 CATALOG', 'VARIABLE', 'TOOLS', 'SETTINGS', 'OK SHIFT CATALOG']         # (keys that open something over a screen)
    trips = ['%s HOME %s HOME %s' % (a, b, a) for a in A for b in B] + ['%s HOME %s HOME %s' % (b, a, b) for a in A for b in B]
    trips += ['%s HOME %s' % (a, b) for a in B for b in B if a != b]
    trips += ['%s %s HOME %s' % (a, i, b) for i in IN for x, y in ((A, B), (B, A)) for a in x for b in y[1:3]]
    trips += ['%s BACK BACK BACK BACK HOME %s BACK BACK BACK %s' % (a, b, W('TANGENT')) for x, y in ((A, B), (B, A)) for a in x for b in y]
    # the statistics notes, opened over their screens: Conditions, Assumptions, Comment, Sampling, Which Test?
    X = '1 EXE 2 EXE 3 EXE 9 EXE '
    N = ['HOME 3 OK TOOLS DOWN OK', 'HOME 3 DOWN OK TOOLS DOWN DOWN DOWN OK', 'HOME 4 NEXTTAB OK DOWN DOWN OK DOWN DOWN OK 2 DOWN DOWN 5 EXE 2 EXE 6 EXE 9 EXE NEXTTAB TOOLS DOWN OK',
         'HOME 4 ' + X + 'NEXTTAB NEXTTAB TOOLS OK OK', 'HOME 4 ' + X + 'NEXTTAB NEXTTAB TOOLS OK DOWN OK 9 EXE', 'HOME 4 ' + X + 'TOOLS UP OK OK 9 EXE 3 EXE',
         'HOME 4 ' + X + 'TOOLS UP OK DOWN DOWN OK 5 EXE', 'HOME 4 TOOLS UP OK UP OK', 'HOME 4 NEXTTAB OK DOWN DOWN OK TOOLS DOWN OK DOWN DOWN OK']
    trips += [t for n in N for x in A[:2] + B[1:3] for t in ('%s HOME %s HOME %s' % (n, x, n), '%s %s HOME %s' % (x, n, x), '%s CATALOG BACK DOWN HOME %s' % (n, x))]
    trips += ['%s %s DOWN BACK BACK' % (n, i) for n in N for i in IN]
    def text(e): return [l for l in e.split('\n') if not l.startswith('LATE ')]
    def both(j):
        more = dict(j[1], SIM_TEXTLOG='1')
        return shot('../sim/build/sim', j[0], **more), shot(tmp + '/sim', j[0], LATE_LOOK='1', **more)
    trips = [((t,), {}) for t in trips] + [((t,), {'SIM_LANG': 'fr'}) for t in trips[::9]] + [((a + ' PAUSE=3000', b + ' HOME ' + a), {}) for x, y in ((A, B), (B, A)) for a in x for b in y[:3]]
    for n in sciences:
        with_ = [k.replace('SQRT DOWN', 'SQRT DOWN DOWN') for k in A + B] if n == 'gcse' else A + B      # (GCSE Maths is Database's first row then)
        if n in MORE: trips += [((t,), e) for a in with_ for m, e in MORE[n] for t in ('%s HOME %s HOME %s' % (a, m, a), '%s HOME %s HOME %s' % (m, a, m))]
    # GCSE Maths' names are indexed when that board is chosen, which may be long after the start; and with it chosen, forms of every pack in turn
    if 'gcse' in sciences:
        G = [k for k, e in MORE['gcse']]
        board = lambda b: ' HOME 1 SETTINGS UP UP UP UP UP UP EXE ' + 'DOWN ' * b + 'EXE BACK HOME '
        trips += [(('%s HOME %s HOME %s' % (g, h, g),), {'SIM_BOARD': '2'}) for g in G for h in G if g != h]
        trips += [(('%s %s HOME %s' % (g, i, b),), {'SIM_BOARD': '2'}) for g in G for i in IN for b in (W('TITRATION') + ' OK', W('RESISTIVITY') + ' OK')]
        trips += [((x + board(b) + y + board(c) + x,), {'SIM_BOARD': str(a)}) for a, b, c in ((0, 2, 0), (2, 1, 2), (1, 2, 0)) for x in (W('VOLUME') + ' OK 1 EXE', W('TITRATION') + ' OK 1 EXE', 'SQRT OK HOME SQRT') for y in (G[0], W('PROJECTILE'))]
    # whose memory an address is: the object file, from the linker's map
    where_ = sorted((int(a, 16), int(n, 16), os.path.basename(o)[:-2]) for a, n, o in re.findall(r'^ (?:\.data|\.bss|COMMON)\S*\s+0x(\w+)\s+0x(\w+) (\S+\.o)$', open(tmp + '/map').read(), re.M) if int(n, 16))
    def owner(a):
        i = bisect.bisect_right(where_, (a, 1 << 60)) - 1
        return where_[i][2] if i >= 0 and a < where_[i][0] + where_[i][1] else 'somewhere'
    mine = {n: {os.path.basename(f)[:-2] for f in SRC[n]} | {'sim'} for n in SHARE}      # (and the simulator's own: what it notes of the text drawn)
    kept, turns = {}, set()
    with ThreadPoolExecutor(int(os.environ.get("SIM_JOBS", "6"))) as ex: res3 = list(ex.map(both, trips))
    for (runs, more), (A_, B_) in zip(trips, res3):
        ok = all(a[0] == b[0] == 0 and a[1] == b[1] and text(a[4]) == text(b[4]) for a, b in zip(A_, B_))
        check('area: %s %s: the same text and screens' % (runs, more or ''), ok, [(a[0], b[0], a[1] == b[1], b[3][-90:]) for a, b in zip(A_, B_)])
        for b in B_:
            turns |= set(re.findall(r'LATE gone (\w+)\nLATE unpacked (\w+)', b[4]))
            for n, at, where, to in re.findall(r'LATE pointer (\w+) (\w+) (\w+) (\w+)', b[4]):
                who = owner(int(at, 16)) if where == 'static' else 'heap'
                if who not in mine[n]: kept.setdefault((n, who), runs)
    check('area: no pointer into a pack that goes is kept outside its files', not kept, kept)
    check('area: each took the place of the others', {(a, b) for n in sciences for a, b in ((n, 'solve'), ('solve', n))} | {('notes', 'solve'), ('solve', 'notes')} <= turns, turns)
    seen = set().union(*(b[2] for A, B in res + res3 for b in B))
    check('every pack was used by some of these', seen >= {n for n in SRC if n not in SUBJECTS or n in sciences}, seen)
finally:
    shutil.rmtree(tmp, ignore_errors=True)
print('latetest: passed %d of %d' % (passed, total))
