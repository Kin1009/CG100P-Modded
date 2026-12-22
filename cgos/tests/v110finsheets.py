#!/usr/bin/env python3
"""V110FIN: the contact sheets of Financial, docs/shots/v110fin/ (python3 v110finsheets.py)"""
import io, json, os, re, subprocess
from PIL import Image, ImageDraw
os.chdir(os.path.dirname(os.path.abspath(__file__)))
SIM, OUT = '../sim/build/sim', '../../docs/shots/v110fin'
os.makedirs(OUT, exist_ok=True)
clean = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
src = open('v1fintest.py').read()
ns = {}
exec('import re\n' + re.search(r'def T\(v\).*?(?=def results)', src, re.S).group(0), ns)
exec(re.search(r"GCSE = .*", src).group(0) + '\n' + re.search(r"AMT = .*?(?=def theme)", src, re.S).group(0), ns)
exec(re.search(r"L = dict.*?SEARCH = [^\n]*", src, re.S).group(0), ns)
SCR = ns['SCR']
def shot(keys, **kw):
    r = subprocess.run([SIM] + keys.split(), capture_output=True, env=dict(clean, SIM_APP='os', SIM_RAD='1', **kw))
    return Image.open(io.BytesIO(r.stdout)).convert('RGB')
def sheet(name, items, cols=3):
    w, h = max(i.width for _, i in items) + 8, max(i.height for _, i in items) + 20
    s = Image.new('RGB', (w * cols, h * ((len(items) + cols - 1) // cols)), (90, 90, 90))
    d = ImageDraw.Draw(s)
    for k, (t, i) in enumerate(items):
        x, y = k % cols * w + 4, k // cols * h
        d.text((x, y + 4), t, fill=(255, 255, 255))
        s.paste(i, (x, y + 18))
    s.save('%s/%s.png' % (OUT, name))
sheet('home', [('HOME', shot('PAUSE=100')), ('EXP: Financial', shot('EXP'))], 2)
names = list(SCR)
sheet('main1', [(n, shot(SCR[n])) for n in names[:12]])
sheet('main2', [(n, shot(SCR[n])) for n in names[12:]])
F = 'EXP DOWN OK '
W = [('compound FV', ns['GCSE']), ('compounded monthly', ns['ask'](1, 4, [48, 3, -2000, 0, None, 12, 12])), ('rate', ns['ask'](1, 1, [2, None, -1000, 0, 1210, 1, 1])),
     ('years', ns['ask'](1, 0, [None, 10, -1000, 0, 1210, 1, 1])), ('simple interest', ns['ask'](0, 1, [90, 4, -500])), ('margin', ns['ask'](5, 2, [80, 100])),
     ('payment', ns['ask'](1, 3, [60, 6, 10000, None, 0, 12, 12])), ('apr', ns['ask'](4, 0, [12, None, 5])), ('straight line', ns['DEP'])]
sheet('working', [(n, shot(k + ' TOOLS UP OK')) for n, k in W])
sheet('search', [(w, shot(ns['SEARCH'] + ns['typed'](w))) for w in ('compound interest', 'depreciation', 'loan', 'profit', 'interest paid', 'financial')])
K = json.load(open('v1fin_ref/keys.json'))
pairs = []
for x in ('F048_06', 'F133_06', 'F150_03', 'F020_03', 'F095_00', 'dd1_09'):
    v = K[x]
    pairs += [('OS ' + x, Image.open('v1fin_ref/%s.png' % v['png']).convert('RGB')), ('CG100+', shot(v['sim'], SIM_VANILLA='1', SIM_LOWER='0'))]
sheet('vs_os', pairs, 2)
few = ('list', 'answer', 'date', 'compound graph', 'table', 'memorandum')
NT = int(re.search(r'THEMES (\d+)', subprocess.run([SIM, '--palettes'], capture_output=True, text=True, env=dict(clean, SIM_APP='os')).stdout).group(1))
sheet('themes', [('theme %d: %s' % (t, n), shot(SCR[n], SIM_THEME=str(t))) for t in range(1, NT) for n in few], 6)
sheet('fullscreen', [(n, shot(SCR[n], SIM_FULL='1')) for n in ('list', 'answer', 'date', 'compound trace', 'table', 'depreciation graph', 'bond graph', 'memorandum', 'typing')])
