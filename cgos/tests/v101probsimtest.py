#!/usr/bin/env python3
"""V101PROBSIM: Prob Sim (HOME badge H) against OS 02.20, every pixel in RGB565, then its counts.
    v101probsimtest.py [-v] [word ...]      -v: side-by-side sheets in conform/v101probsim

References:
  the scrape (ref/scrape, "Prob Sim/...", 45 frames, keys from HOME). wf1/result2, ok2 and
    dice/result2 come after draws the scraped calculator had made first: one 1-coin toss here
    (SCRAPE_PFX) puts the generator where it was. wf1/result, ok, dice/setup, dice/result and
    survey/tab2 were shot mid-animation (not built yet: v101probsim2), so they differ.
  v101probsim_ref/anim (V101PROBSIM2): the animations, the run and Trace's blink, frame by frame.
  v101probsim_ref/: the emulator's OS 02.20 (cgemu --os, 19-20 Dec 2026), every activity's
    setup, choices, results, Table and Graph views, Trace, Bias, Store and the lists it makes.
    keys.json gives each one's emulator keys (wait= dropped here); sim_keys.json the keys
    where the sim's HOME differs (Statistics is badge 4 here, 2 on the US emulator).
    The emulator's generator starts from seed 1, as the sim's does.
Then the counts (SIM_TEXTLOG "PS act v ..." a trial) against Casio's generator modelled here
(probsim_rng.c): Dice Roll seed 1 is the OS's own 20 rolls; the rest follow the model."""
import json, sys, numpy as np, subprocess, io, os
from decimal import Decimal as Dm, getcontext, ROUND_FLOOR, ROUND_HALF_UP, ROUND_DOWN
from PIL import Image
from ref_index import scrape
from conform import cursor_mask, list_strip_mask
os.chdir(os.path.dirname(os.path.abspath(__file__)))
SIM = 'sim/sim'
env = dict(os.environ, SIM_APP='os')
words = sys.argv[1:]
sheet = '-v' in words
words = [w for w in words if w != '-v']

def q(im):
    a = np.asarray(im, int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)

SCRAPE_PFX = 'SIN OK NEXTTAB BACK OK BACK HOME'.split()
entries = [x for x in scrape('Prob Sim/') if x['path'].startswith('Prob Sim/')]
by = {x['path'][len('Prob Sim/'):]: x['keys'] for x in entries}
def scrape_keys(name):
    if name in ('wf1/result2', 'wf1/ok2'):
        return SCRAPE_PFX + by[name]
    if name == 'wf1/dice/result2':
        return SCRAPE_PFX + by['wf1/ok2'] + ['HOME'] + by[name]
    return by[name]

# frames with Casio's blinking cursor (a number being typed): the cursor is masked there
CURSOR = {'wf1/trials', 'os/n_trials', 'os/n_trials5', 'os/n_seed', 'os/n_start', 'os/n_end', 'os/n_ood',
          'os/n_ood2', 'os/st_ok', 'os/st_ok30', 'os/b_edit', 'os/b_prob3', 'os/b_type3', 'os/b_type34',
          'os/b_type345', 'os/rv_end4', 'os/rv_end4_exe', 'os/rv_start50'}

cases = [(x['path'][len('Prob Sim/'):], scrape_keys(x['path'][len('Prob Sim/'):]),
          'ref/scrape/frames/%s.png' % x['frame']) for x in entries]
extra = json.load(open('v101probsim_ref/keys.json'))
extra.update(json.load(open('v101probsim_ref/sim_keys.json')))
cases += [('os/' + n, [k for k in v.split() if not k.startswith('wait=')], 'v101probsim_ref/%s.png' % n)
          for n, v in sorted(extra.items())]
# V101PROBSIM2: the animations, the run (Refresh Freq) and Trace's blink, frame by frame: anim_keys.json
# gives each one's emulator keys (cgemu --os -raw -key-ms 10: the shot after the last wait) and the
# sim's (PAUSE=ms after the last key; TRIAL=i: the run's frame after trial i; BLINK: the blink's off)
anim = json.load(open('v101probsim_ref/anim_keys.json'))
cases += [('anim/' + n, v['sim'].split(), 'v101probsim_ref/anim/%s.png' % n) for n, v in sorted(anim.items())]
# (the spinner's arrow is drawn, close to the OS's but not its pixels: its disc is left out)
_yy, _xx = np.mgrid[0:216, 0:384]
ARROW = (_xx - 189) ** 2 + (_yy - 121) ** 2 <= 28 ** 2

good = tot = pixels = 0
for name, keys, ref in cases:
    if words and not any(w in name for w in words):
        continue
    r = subprocess.run([SIM] + keys, capture_output=True, env=env, timeout=30)
    if r.returncode or not r.stdout:
        print('%-44s sim failed %s %s' % (name, r.returncode, r.stderr[-300:])); tot += 1; continue
    imb = Image.open(io.BytesIO(r.stdout)).convert('RGB')
    ima = Image.open(ref).convert('RGB')
    d = (q(ima) != q(imb)).any(axis=2)
    d &= ~list_strip_mask(d)        # V101FIX: the lists' right-hand strips (conform.py)
    if name.startswith('anim/spin'):
        d &= ~ARROW
    if name in CURSOR:
        dark = lambda im: np.asarray(im, int).sum(axis=2) < 200
        d &= ~(cursor_mask(dark(ima)) | cursor_mask(dark(imb)))
    n = int(d.sum())
    tot += 1; good += n == 0; pixels += n
    if n:
        ys, xs = np.nonzero(d)
        print('%-44s %d  x %d-%d y %d-%d' % (name, n, xs.min(), xs.max(), ys.min(), ys.max()))
    if sheet and n:
        s = Image.new('RGB', (1160, 216), (255, 0, 255))
        s.paste(ima, (0, 0)); s.paste(imb, (388, 0))
        dd = np.asarray(imb).copy(); dd[d] = (255, 128, 0)
        s.paste(Image.fromarray(dd), (776, 0))
        os.makedirs('conform/v101probsim', exist_ok=True)
        s.save('conform/v101probsim/' + name.replace('/', '_') + '.png')
frames_good, frames_tot = good, tot

# ---- the counts: Casio's generator (probsim_rng.c's notes) ----
getcontext().prec = 50
M = 4294967295
def xs(x):
    x ^= (x << 13) & 0xffffffff; x ^= x >> 17; x ^= (x << 5) & 0xffffffff
    return x
def r15(d):
    return d if d == 0 else d.quantize(Dm(1).scaleb(d.adjusted() - 14), rounding=ROUND_HALF_UP)
def conv(u):
    return int(r15(u * M).to_integral_value(rounding=ROUND_FLOOR))
class Gen:
    def __init__(s, seed=1):
        s.u = Dm(seed).scaleb(-5)
        s.step(); s.step()
    def step(s):
        s.u = r15(Dm(xs(conv(s.u))) / M)
    def ran(s):                     # Ran#: 10 decimals, cut
        s.step()
        return s.u.quantize(Dm(1).scaleb(-10), rounding=ROUND_DOWN)
    def int(s, n):
        return int(s.ran() * n)
    def pick(s, w):
        t, run = s.ran() * sum(w), 0
        for i, x in enumerate(w):
            run += x
            if t < run: return i
        return len(w) - 1

A_COIN, A_DICE, A_SPIN, A_MARBLE, A_CARD, A_RANDOM = range(6)
def model(act, n, g, coins=1, dice=1, sides=6, sections=4, w=None, types=5, repl=True, decks=1,
          decksize=52, nums=6, start=1, end=40, repeat=True):
    out = []
    if act == A_MARBLE:
        w = w or [10] * types
        left = list(w)
    if act == A_CARD:
        deck = [i % decksize for i in range(decksize * decks)]
    for _ in range(n):
        if act == A_COIN:
            t = [g.pick(w or [1, 1]) for _ in range(coins)]
        elif act == A_DICE:
            t = [1 + g.pick(w or [1] * sides) for _ in range(dice)]
        elif act == A_SPIN:
            t = [1 + g.pick(w or [1] * sections)]
        elif act == A_MARBLE:
            if repl:
                t = [g.pick(w)]
            else:
                if not sum(left): break         # "No More Marbles": the OS stops (measured)
                k = g.pick(left); left[k] -= 1; t = [k]
        elif act == A_CARD:
            if repl:
                t = [g.int(decksize * decks) % decksize]
            else:
                if not deck: break              # "No More Cards"
                t = [deck.pop(g.int(len(deck)))]
        else:
            t = []
            for i in range(nums):
                tries = 0
                while True:
                    v = start + g.int(end - start + 1)
                    if repeat or tries >= 1000 or v not in t: break
                    tries += 1
                t.append(v)
        out.append((act, t))
    return out

def trials(keys):
    r = subprocess.run([SIM] + keys.split(), capture_output=True, env=dict(env, SIM_TEXTLOG='1'), timeout=30)
    got = []
    for l in r.stderr.decode('latin-1').splitlines():
        if l.startswith('PS '):
            v = [int(x) for x in l.split()[1:]]
            got.append((v[0], v[1:]))
    return got

sums = []
def check(name, keys, want):
    if words and not any(w in 'sum/' + name for w in words):
        return
    got = trials(keys)
    ok = got == want
    sums.append(ok)
    if not ok:
        print('%-44s want %s\n%44s got  %s' % ('sum/' + name, want[:12], '', got[:12]))

# the OS's own: Dice Roll from a reset (seed 1), 20 rolls
os_rolls = [1, 3, 1, 5, 3, 6, 3, 1, 4, 1, 5, 5, 5, 3, 1, 2, 5, 4, 5, 1]
check('dice seed 1 = OS', 'SIN DOWN OK 2 0 EXE NEXTTAB', [(A_DICE, [v]) for v in os_rolls])
check('model = OS rolls', 'SIN DOWN OK 2 0 EXE NEXTTAB', model(A_DICE, 20, Gen(1)))
# Again ([OK] on the result) goes on with the same sequence; so does the next Execute (after
# the result is cleared, another activity)
g = Gen(1)
check('dice again', 'SIN DOWN OK 2 0 EXE NEXTTAB OK', model(A_DICE, 40, g))
g = Gen(1); w = model(A_DICE, 20, g)
check('dice then coin', 'SIN DOWN OK 2 0 EXE NEXTTAB PREVTAB OK PREVTAB UP OK 5 EXE NEXTTAB',
      w + model(A_COIN, 5, g))
# seeds: entered on a setup's Random Seed line (the line above Execute)
check('coin 3 coins seed 4242', 'SIN OK DOWN OK DOWN DOWN EXE UP 1 0 EXE UP UP 4 2 4 2 EXE NEXTTAB',
      model(A_COIN, 10, Gen(4242), coins=3))
check('dice 2d20 seed 99999', 'SIN DOWN OK DOWN OK DOWN EXE DOWN OK DOWN DOWN DOWN DOWN EXE UP UP 3 0 EXE '
      'UP UP 9 9 9 9 9 EXE NEXTTAB', model(A_DICE, 30, Gen(99999), dice=2, sides=20))
check('spinner 8 seed 77', 'SIN DOWN DOWN OK DOWN OK DOWN DOWN DOWN DOWN DOWN DOWN EXE UP 2 5 EXE UP UP 7 7 EXE NEXTTAB',
      model(A_SPIN, 25, Gen(77), sections=8))
check('marble seed 12', 'SIN DOWN DOWN DOWN OK 4 0 EXE UP UP 1 2 EXE NEXTTAB', model(A_MARBLE, 40, Gen(12)))
check('card seed 5', 'SIN DOWN DOWN DOWN DOWN OK 3 0 EXE UP UP 5 EXE NEXTTAB', model(A_CARD, 30, Gen(5)))
check('random seed 31', 'SIN UP OK 1 2 EXE UP UP 3 1 EXE NEXTTAB', model(A_RANDOM, 12, Gen(31)))
# Replacement Off: the bag and the deck run out ("No More Marbles" after 20, "No More Cards" after 32,
# as the emulator's ro_marb and ro_card40 frames)
check('marbles off, 2 types, 25', 'SIN DOWN DOWN DOWN OK DOWN OK EXE DOWN OK DOWN EXE UP UP 2 5 EXE NEXTTAB',
      model(A_MARBLE, 25, Gen(1), types=2, repl=False))
check('cards off, 32-card deck, 40', 'SIN DOWN DOWN DOWN DOWN OK DOWN DOWN OK EXE DOWN OK DOWN EXE UP UP UP 4 0 EXE NEXTTAB',
      model(A_CARD, 40, Gen(1), decksize=32, repl=False))
check('cards off, 2 decks, seed 8', 'SIN DOWN DOWN DOWN DOWN OK DOWN OK DOWN EXE DOWN DOWN OK DOWN EXE UP UP UP 6 0 EXE '
      'UP UP 8 EXE NEXTTAB', model(A_CARD, 60, Gen(8), decks=2, repl=False))
# Random Numbers, Repeat Off (range 1-6: each try a different order, as the emulator's ro_rand frame);
# Start = End (allowed: every number is 1)
check('random repeat off 1-6', 'SIN UP OK DOWN DOWN DOWN 6 EXE DOWN OK DOWN EXE UP UP UP UP 1 0 EXE NEXTTAB',
      model(A_RANDOM, 10, Gen(1), end=6, repeat=False))
check('random 1-1', 'SIN UP OK DOWN DOWN DOWN 1 EXE UP UP UP 3 EXE NEXTTAB', model(A_RANDOM, 3, Gen(1), end=1))
# 9999 in all: the tenth Again draws 9 more, then "Too Many Trials / Max: 9999" (measured)
if not words or any(w in 'sum/9999' for w in words):
    keys = 'SIN DOWN OK 9 9 9 EXE NEXTTAB' + ' OK' * 10
    r = subprocess.run([SIM] + keys.split(), capture_output=True, env=dict(env, SIM_TEXTLOG='1'), timeout=60)
    err = r.stderr.decode('latin-1')
    got = [(int(l.split()[1]), [int(x) for x in l.split()[2:]]) for l in err.splitlines() if l.startswith('PS ')]
    ok = got == model(A_DICE, 9999, Gen(1)) and 'Too Many Trials' in err and 'Max: 9999' in err
    if not ok:
        print('%-44s %d trials, message %s' % ('sum/9999', len(got), 'Too Many Trials' in err))
    sums.append(ok)
# Bias: side 1 weighs 5 (the emulator's b_dice_r frame), marble A 3, spinner section 1 4
check('dice bias 5', 'SIN DOWN OK TOOLS OK 5 EXE BACK 1 0 EXE NEXTTAB',
      model(A_DICE, 10, Gen(1), w=[5, 1, 1, 1, 1, 1]))
check('marble bias 3', 'SIN DOWN DOWN DOWN OK TOOLS OK 3 EXE BACK 1 0 EXE NEXTTAB',
      model(A_MARBLE, 10, Gen(1), w=[3, 10, 10, 10, 10]))
check('spinner bias 4', 'SIN DOWN DOWN OK TOOLS OK 4 EXE BACK 1 0 EXE NEXTTAB',
      model(A_SPIN, 10, Gen(1), w=[4, 1, 1, 1]))
# saved in CG100P.VAR: 2 dice, 20 rolls, seed 42; HOME, the calculator off; then Prob Sim opens on the
# same Result (the same screen as without the off) and Again goes on with the same sequence
if not words or any(w in 'sum/saved' for w in words):
    import tempfile
    RUN = 'SIN DOWN OK DOWN OK DOWN EXE UP 2 0 EXE UP UP 4 2 EXE NEXTTAB HOME'
    with tempfile.TemporaryDirectory() as store:
        e2 = dict(env, SIM_STORE=store)
        subprocess.run([SIM] + (RUN + ' SHIFT AC').split(), capture_output=True, env=e2, timeout=30)
        cfg = os.path.join(store, 'CG100P.CFG')
        if os.path.exists(cfg):
            os.remove(cfg)      # (the CFG would reopen the last app)
        a = subprocess.run([SIM, 'SIN'], capture_output=True, env=e2, timeout=30).stdout
        b = subprocess.run([SIM] + (RUN + ' SIN').split(), capture_output=True, env=env, timeout=30).stdout
        r = subprocess.run([SIM, 'SIN', 'OK'], capture_output=True, env=dict(e2, SIM_TEXTLOG='1'), timeout=30)
        got = [(int(l.split()[1]), [int(x) for x in l.split()[2:]]) for l in r.stderr.decode('latin-1').splitlines()
               if l.startswith('PS ')]
        want = model(A_DICE, 40, Gen(42), dice=2)[20:]
        ok = bool(a) and a == b and got == want
        if not ok:
            print('%-44s screen %s, Again %s' % ('sum/saved', 'same' if a and a == b else 'differs',
                                                 'same' if got == want else got[:6]))
        sums.append(ok)
# (FIXCOIN) the animations' lists are read up to their { -1 }: the coin's had none, so a toss on the calculator read on past
# it and hung. On this PC what followed ended the loop by luck, so the frames above did not see it
if not words or any(w in 'sum/ends' for w in words):
    import re
    T = re.findall(r'psa_put_t const (\w+)\[\d*\] = \{(.*?)\};', open('../src/probsim_anim_data.c').read(), re.S)
    bad = [n for n, t in T if not t.rstrip().endswith('{ -1 }')]
    if bad or len(T) < 7:
        print('%-44s no { -1 } at the end: %s (%d lists)' % ('sum/ends', bad, len(T)))
    sums.append(not bad and len(T) >= 7)
print('exact: %d of %d; differing pixels in the rest: %d' % (frames_good + sum(sums), frames_tot + len(sums), pixels))
