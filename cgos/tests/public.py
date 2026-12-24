#!/usr/bin/env python3
"""The suites as anybody can run them: from a public checkout alone, without CASIO's OS image, the emulator or any private file. GitHub does
it for every pull request and every push to main (.github/workflows/build.yml). The simulator draws with a stand-in for the image
(sim/standin.py), so a check against a real screen can't pass there. public.txt has, for each suite, how many checks pass that way and what
the others need: those are "skipped", never "passed".
    public.py run [suite...]          these (none: all) in a copy of this checkout, with an empty home folder, so that nothing private helps:
                                      out-public/results.json, and the report. tests/run.sh --public does the same
        --shard K/N                   the K-th of N parts that take about as long       --out FILE    the results go there
        --in-place [--root DIR]       here (or in that checkout), not in a copy: on GitHub's machines there is nothing private
    public.py report FILE... [--base FILE]    what a person reads (Markdown); --base: the results of the commit before, for the suites that got
                                      worse. Exit 1 if this change made a suite worse (--main: if any is)
    public.py worse FILE...           the names of the suites that are below public.txt
    public.py update FILE... [-- suite...]    writes the results into public.txt
    public.py touched [BASE]          runs the suites whose own test files changed, and says what public.txt should have"""
import glob, json, os, re, shutil, signal, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import groups, score
LIST = HERE + '/public.txt'
NEEDS = {'image': 'the OS image', 'emulator': 'the emulator with the OS in it', 'giac': 'giac', 'counter': "the processor's instruction counter",
         'loader': "the loader's own files", 'installer': 'the installer', 'history': 'the whole history', 'private': 'other files that are not public'}


def recorded(path=LIST):
    """{suite: (pass here, don't, seconds, [what those need])}"""
    r = {}
    for l in open(path):
        k = l.split('#')[0].split()
        if k:
            v = (int(k[1]), int(k[2]), int(k[3]), k[4:])
            if k[0] not in r or v[0] > r[k[0]][0]: r[k[0]] = v          # (twice after a merge, .gitattributes: the higher one)
    return r


def full():
    return {k[0]: int(k[2]) for k in map(str.split, open(HERE + '/baseline.txt')) if len(k) == 3}


def write(r):
    head = ''.join(l for l in open(LIST) if l.startswith('#')) if os.path.exists(LIST) else ''
    with open(LIST, 'w') as f: f.write(head + ''.join('%s %d %d %d %s\n' % (n, *r[n][:3], ' '.join(r[n][3])) for n in sorted(r)).replace(' \n', '\n'))


def shard(names, k, n):
    """the k-th (from 1) of n parts: the longest suites first, each to the part that has least to do"""
    rec, parts = recorded(), [[0, []] for _ in range(n)]
    for s in sorted(names, key=lambda s: (-rec.get(s, (0, 0, 30))[2], s)):
        p = min(parts, key=lambda p: p[0])
        p[0] += rec.get(s, (0, 0, 30))[2] + 2; p[1].append(s)
    return parts[k - 1][1]


# ---- running
def copy(to):
    """this checkout as a public one: git's files (and new ones), what was built from them, no history, nothing beside it"""
    files = subprocess.run(['git', '-C', ROOT, 'ls-files', '-co', '--exclude-standard', '-z'], capture_output=True, check=True).stdout.decode().split('\0')
    for f in files:
        a, b = os.path.join(ROOT, f), os.path.join(to, f)
        if f and os.path.isfile(a): os.makedirs(os.path.dirname(b), exist_ok=True); shutil.copy2(a, b)
    git = ['git', '-C', to, '-c', 'user.name=t', '-c', 'user.email=t', '-c', 'gc.auto=0']
    subprocess.run(git + ['init', '-q'], check=True)
    subprocess.run(git + ['add', '-A'], check=True)
    subprocess.run(git + ['commit', '-qm', 'copy'], check=True)
    for p in ['sim/build', 'CGOS.g3a', 'parts.json'] + [os.path.relpath(p, ROOT + '/cgos') for p in glob.glob(ROOT + '/cgos/CG*.CGP')]:
        a, b = ROOT + '/cgos/' + p, to + '/cgos/' + p
        if os.path.isdir(a): shutil.copytree(a, b, symlinks=True, ignore=shutil.ignore_patterns('sim-giac', 'giac_host.o', 'objg'))      # (GitHub has no giac)
        elif os.path.exists(a): shutil.copy2(a, b)
    if os.path.isdir(ROOT + '/cgos/build-cg'):
        shutil.copytree(ROOT + '/cgos/build-cg', to + '/cgos/build-cg', ignore=lambda d, n: {'lto', 'CMakeFiles'} & set(n))


def python_path():
    """SymPy, if this python has none but the PC does (CG_VENV)"""
    if subprocess.run([sys.executable, '-c', 'import sympy'], capture_output=True).returncode == 0: return ''
    d = glob.glob(os.path.join(os.environ.get('CG_VENV', os.path.expanduser('~/dev/cg100/venv')), 'lib/python3*/site-packages/sympy'))
    return os.path.dirname(d[0]) if d else ''


def suites_in(tests, names, tmp):
    """runs them in that tests folder; {suite: what came out}"""
    env = {k: v for k, v in os.environ.items() if not k.startswith(('CG', 'SIM_', 'GIT_', 'SCORE_', 'PYTHON'))}
    for d in ('home', 't'): os.makedirs(tmp + '/' + d, exist_ok=True)
    out = tests + '/out-public'
    for d in (out, tests + '/out'): os.makedirs(d, exist_ok=True)       # (out/, as run.sh makes it: suites compile into it)
    env.update(HOME=tmp + '/home', TMPDIR=tmp + '/t', SCORE_OUT='out-public', SIM_VANILLA='1', SIM_RAD='1', SIM_LOWER='0', HOST_NO_COUNTER='1', PYTHONPATH=python_path(),
               CG100_OS=os.path.join(tests, '../sim/build/standin.bin'), SUITE_TIMEOUT=os.environ.get('SUITE_TIMEOUT', '1500'),
               CG_QUICK_JOBS=os.environ.get('CG_QUICK_JOBS') or str(os.cpu_count()))
    subprocess.run([sys.executable, HERE + '/../sim/standin.py', env['CG100_OS']], check=True)        # (the base's checkout may not have it yet)
    if not os.path.lexists(tests + '/sim'): os.symlink('../sim/build', tests + '/sim')
    if not os.path.lexists(tests + '/ref'):                             # (the list of the OS's frames, with none in it: a suite goes on to its other checks)
        os.makedirs(tests + '/ref/scrape')
        with open(tests + '/ref/scrape/index.json', 'w') as f: f.write('[]')
    here = [n for n in names if os.path.exists('%s/%s.py' % (tests, n))]
    if here:
        p = subprocess.Popen([sys.executable, HERE + '/runsuites.py'] + here, cwd=tests, env=env)
        try: p.wait()
        except BaseException: p.terminate(); p.wait(); raise                # (stopped: it stops its suites and deletes what they had)
        if p.returncode: sys.exit('runsuites.py: exit %d' % p.returncode)
    cpu = {l.split()[0]: int(l.split()[1]) for l in open(out + '/cpu.txt')} if here else {}
    res = {}
    for n in here:
        text = open('%s/%s.txt' % (out, n), encoding='utf-8', errors='replace').read()
        m = score.found(n, text)
        said = [l[:300] for l in text.splitlines() if l.strip() and not re.match(r'(ok|PASS)\b', l) and not re.search(r'\bok$', l) and not score.found(n, l)]
        res[n] = {'passed': m and m[0], 'total': m and m[1], 'secs': cpu.get(n, 0), 'said': said[:600] if m else said[-30:]}
        if os.path.exists('%s/%s.left' % (out, n)): res[n]['left'] = open('%s/%s.left' % (out, n)).read().split()[:5]
    return res


def verdict(n, r, rec):
    """worse, better, same, new (not in public.txt yet)"""
    if r['passed'] is None or r.get('left'): return 'worse'
    if n not in rec: return 'new'
    p, no = rec[n][:2]
    if r['passed'] < p or r['total'] - r['passed'] > no: return 'worse'
    return 'same' if (r['passed'], r['total'] - r['passed']) == (p, no) else 'better'


def run(a):
    here, root, part, out = '--in-place' in a, ROOT, None, HERE + '/out-public/results.json'
    a = [x for x in a if x != '--in-place']
    for k in ('--root', '--shard', '--out'):
        if k in a:
            i = a.index(k); v = a[i + 1]; del a[i:i + 2]
            if k == '--root': root = os.path.abspath(v)
            elif k == '--out': out = os.path.abspath(v)
            else: part = tuple(map(int, v.split('/')))
    rec = recorded()
    names = a or [n for n in full() if n not in rec or rec[n][0]]          # (nothing of the others can run)
    if part: names = shard(names, *part)
    tmp = tempfile.mkdtemp(prefix='cg100-public-')
    try:
        if not here:
            subprocess.run([ROOT + '/cgos/sim/build.sh'], check=True)
            root = tmp + '/cg100-plus'; os.makedirs(root); copy(root)
        res = suites_in(root + '/cgos/tests', names, tmp)
        again = [n for n in res if verdict(n, res[n], rec) == 'worse']
        if 0 < len(again) <= 12:                                        # (as run.sh: a busy machine makes a suite run out of time)
            for n, r in suites_in(root + '/cgos/tests', again, tmp).items():
                if verdict(n, r, rec) != 'worse': r['second'] = True
                res[n] = r
        if root == ROOT or not here: res = {**res, **{n: {'passed': None, 'total': None, 'secs': 0, 'said': ['no such suite']} for n in names if n not in res}}
    finally: shutil.rmtree(tmp, ignore_errors=True)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'w') as f: json.dump(res, f, indent=1)
    return res


# ---- what a person reads
def load(files):
    r = {}
    for f in files: r.update(json.load(open(f)))
    return r


def told(n, now, was):
    """the lines of a suite that got worse which the commit before did not say, each with what that said about the same check"""
    name = lambda l: re.split(r'\s{2,}|: | \(|\d+ */', re.sub(r'^(FAIL|wrong|WRONG)\s*', '', l.strip()))[0][:60]
    old = {name(l): l for l in was['said']} if was else {}
    rows = []
    for l in now['said']:
        if was and l in was['said']: continue
        rows.append('now:    ' + l.strip())
        if name(l) in old: rows.append('before: ' + old[name(l)].strip())
    return rows


def report(files, base=None, main=False, whole=True):
    """(the text, whether this change is to blame for something)"""
    rec, res, was, tot = recorded(), load(files), load([base]) if base else {}, full()
    missing = [n for n in tot if (n not in rec or rec[n][0]) and n not in res] if whole else []
    kind = {n: verdict(n, r, rec) for n, r in res.items()}
    worse = [n for n in res if kind[n] == 'worse']
    show = lambda r: 'no score' if r['passed'] is None else '%d pass, %d don\'t' % (r['passed'], r['total'] - r['passed'])
    def at_fault(n):                                                    # no better before this change: not its fault
        r, w = res[n], was.get(n)
        if not w: return True
        if w['passed'] is None: return False
        return r['passed'] is None or bool(r.get('left')) > bool(w.get('left')) or r['passed'] < w['passed'] or r['total'] - r['passed'] > w['total'] - w['passed']
    mine, old = [n for n in worse if at_fault(n)], [n for n in worse if not at_fault(n)]
    bad = bool(mine or missing or (main and old))
    o = ['## ' + ('%d suite%s got worse' % (len(mine), 's' * (len(mine) > 1)) if mine else 'Not every suite ran' if missing else 'Red already before this change' if old else 'Every suite is as it should be'), '']
    ran = {n: r for n, r in res.items() if r['passed'] is not None}
    skip = {n: max(0, tot.get(n, ran[n]['total'] if n in ran else 0) - (ran[n]['passed'] if n in ran else 0)) for n in (list(tot) if whole else list(res)) if n not in worse}
    o += ['%d checks in %d suites passed. **%d were skipped**: they need %s, which is not public. Only the maintainer\'s PC runs those.'
          % (sum(r['passed'] for r in ran.values()), len(ran), sum(skip.values()), NEEDS['image'] + ' or more'), '']
    if missing: o += ['**Did not run** (a job was stopped or failed): ' + ', '.join(missing), '']
    def block(n):
        r = res[n]
        o.extend(['### ' + n, '', '| should be | before this change | now |', '|---|---|---|', '| %s | %s | %s |' % (
            '%d pass, %d don\'t' % rec[n][:2] if n in rec else 'not in public.txt yet', show(was[n]) if n in was else 'not looked at', show(r)), ''])
        if r.get('left'): o.append('It left files in its temporary folder: `%s` (`import scratch`, tests/scratch.py)\n' % ', '.join(r['left']))
        rows = told(n, r, was.get(n))
        if rows and n in was and not any(x.startswith('before:') for x in rows): o.append('None of this was said before the change:\n')
        if rows: o.extend(['````'] + [x.replace('````', "''''") for x in rows[:40]] + (['... %d more lines' % (len(rows) - 40)] if len(rows) > 40 else []) + ['````', ''])
    for n in mine: block(n)
    if old:
        o += ['## Not this change\'s fault', '', 'Below their numbers before it as well: ' + ', '.join('%s (%s)' % (n, show(res[n])) for n in old), '']
    new, better, second = [n for n in res if kind[n] == 'new'], [n for n in res if kind[n] == 'better'], [n for n in res if res[n].get('second')]
    if new: o += ['**Not in tests/public.txt yet:** ' + ', '.join('%s (%s)' % (n, show(res[n])) for n in new) + '. Look at those that don\'t pass, then `cgos/tests/run.sh --public --update %s`.' % ' '.join(new), '']
    if better: o += ['**Better than tests/public.txt:** ' + ', '.join('%s (%s)' % (n, show(res[n])) for n in better) + '. `cgos/tests/run.sh --public --update %s` records it.' % ' '.join(better), '']
    if second: o += ['Passed only at the second try: ' + ', '.join(second), '']
    if whole:
        why = lambda n: ', '.join(NEEDS.get(x, x) for x in (rec[n][3] if n in rec else [])) or '-'
        o += ['<details><summary>Every suite: what ran, what was skipped and why</summary>', '', '| suite | passed here | skipped | they need |', '|---|---|---|---|']
        o += ['| %s | %s | %s | %s |' % (n, ran[n]['passed'] if n in ran else 0, skip[n] or '', why(n) if skip[n] else '') for n in sorted(skip)] + ['', '</details>']
    return '\n'.join(o) + '\n', bad, mine


def update(files, only):
    rec, res = recorded() if os.path.exists(LIST) else {}, load(files)
    for n in only or res:
        r = res[n]
        no = r['total'] - r['passed'] if r['passed'] is not None else 0
        need = rec[n][3] if n in rec else ['image'] if no or r['passed'] is None else []
        rec[n] = (r['passed'] or 0, no, r['secs'], need if no or not r['passed'] or need and full().get(n, 0) > r['total'] else [])
    write({n: v for n, v in rec.items() if n in full()})


def touched(b):
    """the suites whose test files changed, for tests/run.sh --touched: their public numbers may be others now"""
    b = b or groups.base()
    own = [f[len(groups.T):].split('/')[0] for f in (groups.changed(b) or [] if b else []) if f.startswith(groups.T)]
    rec = recorded()
    names = [n for n in full() if (n not in rec or rec[n][0]) and (n + '.py' in own or any(x in groups.text(n) and not x.endswith('.py') for x in own if x.startswith(n[:-4])))]
    if not names: return
    res = run(names)
    said = [n for n in names if verdict(n, res[n], rec) != 'same']
    for n in said: print('without the OS image %s: %s of %s (public.txt: %s)' % (n, res[n]['passed'], res[n]['total'], '%d, %d don\'t' % rec[n][:2] if n in rec else 'not there'))
    if said: print('GitHub will show that. If it is right: tests/run.sh --public --update %s, and commit public.txt' % ' '.join(said))


def cli(k, a):
    if k == 'run':
        up = '--update' in a
        a = [x for x in a if x != '--update']
        out = os.path.abspath(a[a.index('--out') + 1]) if '--out' in a else HERE + '/out-public/results.json'
        whole = all(x.startswith('--') or a[i - 1] in ('--out', '--root', '--shard') for i, x in enumerate(a)) and '--shard' not in a
        res = run(a)
        if up: update([out], list(res))
        text, bad, _ = report([out], whole=whole)
        print(text)
        return bad and '--in-place' not in a
    if k in ('report', 'worse'):
        base = main = None
        if '--main' in a: a.remove('--main'); main = True
        if '--base' in a: i = a.index('--base'); base = a[i + 1]; del a[i:i + 2]
        if k == 'worse':
            rec, res = recorded(), load(a)
            print(' '.join(n for n in res if verdict(n, res[n], rec) == 'worse')); return 0
        text, bad, mine = report(a, base, main)
        print(text)
        for n in mine if os.environ.get('GITHUB_ACTIONS') else []: print('::error title=%s::%s is worse than before, see the summary' % (n, n), file=sys.stderr)
        return bad
    if k == 'update':
        i = a.index('--') if '--' in a else len(a)
        return update(a[:i], a[i + 1:])
    if k == 'touched': return touched(a[0] if a else None)
    print(__doc__); return 2


if __name__ == '__main__':
    signal.signal(signal.SIGTERM, lambda s, f: sys.exit(143))
    sys.exit(int(cli((sys.argv[1:2] or [''])[0], sys.argv[2:]) or 0))
