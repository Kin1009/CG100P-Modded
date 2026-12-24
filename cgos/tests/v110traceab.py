#!/usr/bin/env python3
"""v110trace: Light screens the job does not touch stay pixel-identical to main's (and every screen with + off).
    tests/v110traceab.py MAIN_SIM [BRANCH_SIM]
Each screen runs from HOME on both simulators, + on and + off (SIM_VANILLA=1); prints the ones that differ.
The changes the job makes on purpose are listed in EXPECT (+ on only)."""
import os, sys, subprocess, tempfile, shutil
import scratch
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
MAIN = os.path.abspath(sys.argv[1])
MINE = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, '../sim/build/sim'))
def lst(vals): return ' '.join(' '.join('DOT' if c == '.' else 'MINUS' if c == '-' else c for c in v) + ' EXE' for v in vals)
G = '5 XTT SQUARE MINUS 2 EXE SIN XTT RPAR EXE NEXTTAB OK'
G1 = '5 XTT SQUARE MINUS 2 EXE NEXTTAB OK'
ST = '4 RIGHT LEFT ' + lst('12345678') + ' RIGHT ' + lst('24545789') + ' LEFT' + ' UP' * 8
REG = ' NEXTTAB PGUP PGUP OK 1 DOWN OK 3 NEXTTAB'
SG = ' NEXTTAB PGUP PGUP OK 2 NEXTTAB'
SCREENS = [
    ('HOME', 'wait=100'), ('HOME page 2', 'PGDOWN'), ('Calculate', 'OK 1 FRAC 2 RIGHT PLUS SQRT 3 EXE SIN 3 0 EXE 2 POW'),
    ('Calculate Tools', 'OK TOOLS'), ('Catalog', 'OK CATALOG'), ('Settings', 'OK SETTINGS'), ('Equation', '2'),
    ('Distribution', '3'), ('Statistics', '4 1 EXE 2 EXE 3 EXE'), ('Periodic Table', 'SQRT OK'), ('System', 'TAN'),
    ('Spreadsheet', 'FRAC 1 EXE 2 EXE DOWN RIGHT'), ('Prob Sim', 'SIN wait=800'),
    ('G&T functions', '5 XTT SQUARE MINUS 2 EXE SIN XTT RPAR EXE'), ('G&T graph', G), ('G&T Tools', G + ' TOOLS'),
    ('G-Solve list', G + ' TOOLS 2'), ('G-Solve Root', G + ' TOOLS 2 1 OK'), ('G-Solve Root next', G + ' TOOLS 2 1 OK RIGHT'),
    ('G-Solve Max', G1 + ' TOOLS 2 2'), ('G-Solve Min', G1 + ' TOOLS 2 3'), ('G-Solve Isect', G + ' TOOLS 2 4 OK OK'),
    ('G-Solve y-Icept', G + ' TOOLS 2 6 OK'), ('Trace', G + ' TOOLS 3'), ('Trace RIGHT', G + ' TOOLS 3 RIGHT'),
    ('Trace LEFT x3', G + ' TOOLS 3 LEFT LEFT LEFT'), ('Trace number', G + ' TOOLS 3 1 EXE'),
    ('Sketch', G + ' TOOLS 4'), ('Zoom', G + ' TOOLS 5'), ('Table', '5 XTT SQUARE EXE NEXTTAB NEXTTAB'),
    ('Stat list', ST), ('Stat LinearReg', ST + REG), ('Stat LinearReg Tools', ST + REG + ' TOOLS'),
    ('Stat Comment', ST + REG + ' TOOLS 3'), ('Stat graph', ST + SG), ('Stat graph Tools', ST + SG + ' TOOLS'),
    ('Stat Trace scatter', ST + SG + ' TOOLS 2'), ('Stat Trace scatter RIGHT', ST + SG + ' TOOLS 2 RIGHT'),
    ('Stat reg graph', ST + SG + ' NEXTTAB 2 NEXTTAB TOOLS 1 1'),
    ('Help', 'OK SHIFT TOOLS'),
]
# + on, by design: the Trace start (x=0 is a key point: its name), Graph Solve's 10th row, Help's scroll mark (a
# longer page); none else
EXPECT = {'Trace', 'Trace number', 'G-Solve list', 'Help'}
def run(sim, keys, vanilla):
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    tmp = tempfile.mkdtemp()
    e.update(SIM_APP='os', SIM_RAD='1', SIM_LOWER='0', SIM_STORE=tmp)
    if vanilla: e['SIM_VANILLA'] = '1'
    try: return subprocess.run([sim] + keys.split(), capture_output=True, timeout=300, env=e).stdout
    finally: shutil.rmtree(tmp, ignore_errors=True)
def job(a):
    (name, keys), van = a
    return name, van, run(MAIN, keys, van) == run(MINE, keys, van)
with ThreadPoolExecutor(16) as ex:
    res = list(ex.map(job, [(s, v) for s in SCREENS for v in (False, True)]))
same = sum(1 for r in res if r[2])
bad = [(n, v) for n, v, ok in res if not ok and (v or n not in EXPECT)]
exp = [n for n, v, ok in res if not ok and not v and n in EXPECT]
print('identical %d of %d runs; differ by design (+ on): %s' % (same, len(res), exp))
print('UNEXPECTED: %s' % bad if bad else 'no other screen differs')
