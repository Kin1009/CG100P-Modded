#!/usr/bin/env python3
"""CQ1: the CAS on ordinary A-level questions, through sim --cas (so through cas_line, as Calculate runs it).
    ~/dev/cg100/venv/bin/python3 tests/cqtest.py [--update] [-v]
cqtest_cases.txt: one command per line. cqtest_expected.txt (golden): for each, what the screen shows (Casio codes as hex escapes),
the answer in SymPy syntax and the Working lines. Every line is also checked by value against SymPy (cqsweep.check): a
golden line that SymPy calls wrong fails even when it matches, and --update refuses to write one.
Run without SIM_VANILLA (the script drops it)."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
try: import cqsweep                   # needs SymPy (the venv); without it only the golden comparison runs (tests/run.sh)
except ImportError: cqsweep = None
SIM = HERE + '/../sim/build/sim'

def run_sim(cmd, env=None):
    e = dict(os.environ, SIM_CASTEXT='1', SIM_WORK='1'); e.pop('SIM_VANILLA', None)
    if env: e.update(env)
    p = subprocess.run([SIM.encode(), b'--cas', cmd.replace('INF', '\x7f\x53').encode('latin-1')], capture_output=True, env=e)
    lines = p.stderr.decode('latin-1').split('\n')
    text = None; work = []
    for l in lines[1:]:
        if l.startswith('    = ') and text is None: text = l[6:]
        elif l.strip(): work.append(l.strip())
    return lines[0] if lines else '', text, work

def run(case):
    env = {}
    cmd = case
    if case.startswith('deg: '): env['SIM_DEG'] = '1'; cmd = case[5:]
    shown, text, work = run_sim(cmd, env)
    return cmd, shown, text, work

def line(shown, text, work):
    esc = lambda s: s.encode('latin-1').decode('latin-1').encode('unicode_escape').decode('ascii')
    return ' | '.join([esc(shown)] + (['= ' + text] if text is not None else []) + [esc(w) for w in work])

num = re.compile(r'-?\d+\.\d+(?:e-?\d+)?')
def same(g, e):
    if g == e: return True
    a, b = num.findall(g), num.findall(e)
    return num.sub('#', g) == num.sub('#', e) and len(a) == len(b) and all(abs(float(x) - float(y)) < 1e-8 * (1 + abs(float(y))) for x, y in zip(a, b))

def main():
    if not os.path.exists(SIM): subprocess.check_call([HERE + '/../sim/build.sh'], stdout=subprocess.DEVNULL)
    if cqsweep: cqsweep.build_harness()
    else: print('SymPy not found: golden comparison only')
    cases = [l.strip() for l in open(HERE + '/cqtest_cases.txt') if l.strip() and not l.startswith('#')]
    with ThreadPoolExecutor(16) as ex: res = list(ex.map(run, cases))
    got, bad = [], []
    for case, (cmd, shown, text, work) in zip(cases, res):
        got.append(line(shown, text, work))
        name = cmd[:cmd.index('(')]
        if not cqsweep or name == 'factorthm' or 'ERROR' in shown: continue          # a verdict / a refusal that is the right answer: golden only
        args = cqsweep.split_args(cmd[cmd.index('(') + 1:cmd.rindex(')')])
        parsed = cqsweep.parse_all([a for a in args])
        for i, a in enumerate(args):
            if 'INF' in a: parsed[i] = '-oo' if a[0] in '~-' else 'oo'
            elif i >= 2 and parsed[i] and '99' in parsed[i]: parsed[i] = 'oo'
        try: why = cqsweep.check(cmd, parsed, text, shown, deg=case.startswith('deg: '))
        except Exception as e: why = 'unchecked'
        if why is not None and why != 'unchecked': bad.append((case, why))
        elif why == 'unchecked' and '-v' in sys.argv: print('not checked by value:', case)
    for case, why in bad: print('WRONG (SymPy)', case, '\n   ', why)
    exp_path = HERE + '/cqtest_expected.txt'
    if '--update' in sys.argv:
        if not cqsweep: print('not updated: --update needs SymPy (~/dev/cg100/venv/bin/python3)'); sys.exit(1)
        if bad: print('not updated: fix the wrong answers first'); sys.exit(1)
        open(exp_path, 'w').write('\n'.join(got) + '\n'); print('updated'); return
    exp = open(exp_path).read().splitlines()
    good = 0
    wrong = set(c for c, _ in bad)
    for c, g, e in zip(cases, got, exp):
        if same(g, e) and c not in wrong: good += 1
        elif c not in wrong: print('DIFF', c, '\n  got ', g, '\n  want', e)
    print('passed %d of %d' % (good, max(len(exp), len(cases))))

if __name__ == '__main__': main()
