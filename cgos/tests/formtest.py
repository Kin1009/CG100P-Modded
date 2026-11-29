#!/usr/bin/env python3
"""The Formula Solver (src/x_formula.c).
    formtest.py [-v] [--update]
1. Engine: build tests/formtest.c with the sanitizers and run it.
2. Screens: every Formula Solver screen from the simulator against
   formtest_screens.txt (a hash of each; the real OS has no such screens, so
   they were checked by eye). -v saves them in out/form/; after a change look
   at those, then --update. With CG100+'s extras off (SIM_VANILLA) TOOLS must
   do nothing on Equation's type screen.
Run without SIM_VANILLA."""
import hashlib, io, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
SRC = HERE + '/../src'
SIM = HERE + '/../sim/build/sim'
VERBOSE, UPDATE = '-v' in sys.argv, '--update' in sys.argv

DROP = '2 0 EXE 0 EXE DOWN 9 DOT 8 EXE'                     # s=20 u=0 a=9.8
TWICE = '1 5 EXE 2 0 EXE DOWN MINUS 9 DOT 8 EXE'            # s=15 u=20 a=-9.8
BEAM = '6 EXE 1 0 0 EXE 1 EXE 5 EXE 5 0 EXE 2 EXE'
SCREENS = {
    'popup': 'TOOLS',
    'pure_list': 'TOOLS 3',
    'ap_result': 'TOOLS 3 1 3 EXE 2 EXE 1 0 EXE NEXTTAB',
    'gp_letters': 'TOOLS 3 2 ALPHA XTT EXE ALPHA 6 EXE DOWN DOWN DOWN NEXTTAB',
    'triangle_two': 'TOOLS 3 3 5 EXE 6 EXE DOWN 5 0 EXE NEXTTAB',
    'triangle_two_second': 'TOOLS 3 3 5 EXE 6 EXE DOWN 5 0 EXE NEXTTAB RIGHT',
    'arc_result': 'TOOLS 3 4 2 EXE 1 DOT 5 EXE NEXTTAB',
    'tools_form': 'TOOLS 1 6 TOOLS',
    'assumptions_collisions': 'TOOLS 1 6 TOOLS EXE',
    'assumptions_scrolled': 'TOOLS 1 6 TOOLS EXE DOWN DOWN DOWN',
    'assumptions_projectile': 'TOOLS 1 2 TOOLS EXE',
    'tools_result_letters': 'TOOLS 1 2 ALPHA 1 EXE ALPHA XTT EXE DOWN ALPHA COMMA EXE NEXTTAB TOOLS',
    'mech_list': 'TOOLS 1',
    'normal_list': 'TOOLS 2',
    'mech_list_back': 'TOOLS 1 BACK',
    'collisions': 'TOOLS 1 6',
    'collisions_result': 'TOOLS 1 6 2 EXE 3 EXE 4 EXE MINUS 1 EXE DOWN DOWN DOT 5 EXE NEXTTAB',
    'collisions_letters': 'TOOLS 1 6 ALPHA 7 EXE ALPHA 7 EXE ALPHA 1 EXE 0 EXE DOWN DOWN ALPHA SQUARE EXE NEXTTAB',
    'collisions_letters_down': 'TOOLS 1 6 ALPHA 7 EXE ALPHA 7 EXE ALPHA 1 EXE 0 EXE DOWN DOWN ALPHA SQUARE EXE NEXTTAB DOWN DOWN',
    'energy': 'TOOLS 1 7',
    'power': 'TOOLS 1 8',
    'circular': 'TOOLS 1 9',
    'circular_result': 'TOOLS 1 9 DOT 5 EXE 2 EXE 3 EXE NEXTTAB',
    'elastic': 'TOOLS 1 0',
    'shm': 'TOOLS 1 ALPHA XTT',
    'letters_form': 'TOOLS 1 2 ALPHA 1 EXE ALPHA XTT EXE DOWN ALPHA COMMA EXE',
    'letters_result': 'TOOLS 1 2 ALPHA 1 EXE ALPHA XTT EXE DOWN ALPHA COMMA EXE NEXTTAB',
    'letters_scrolled': 'TOOLS 1 2 ALPHA 1 EXE ALPHA XTT EXE DOWN ALPHA COMMA EXE NEXTTAB DOWN',
    'letters_working': 'TOOLS 1 2 ALPHA 1 EXE ALPHA XTT EXE DOWN ALPHA COMMA EXE NEXTTAB FORMAT',
    'letters_suvat': 'TOOLS 1 1 DOWN ALPHA 1 EXE ALPHA 2 EXE ALPHA XTT EXE NEXTTAB',
    'normal2_form': 'TOOLS 2 2 5 0 EXE 0 DOT 8 EXE DOWN 4 0 EXE 0 DOT 1 EXE',
    'normal2_result': 'TOOLS 2 2 5 0 EXE 0 DOT 8 EXE DOWN 4 0 EXE 0 DOT 1 EXE NEXTTAB',
    'normal1_result': 'TOOLS 2 1 DOWN 0 DOT 9 5 EXE DOWN 1 0 0 EXE 1 5 EXE NEXTTAB',
    'popup_back': 'TOOLS BACK',
    'suvat': 'TOOLS 1 1',
    'suvat_filled': 'TOOLS 1 1 ' + DROP,
    'suvat_result': 'TOOLS 1 1 ' + DROP + ' NEXTTAB',
    'suvat_execute': 'TOOLS 1 1 ' + DROP + ' DOWN EXE',
    'result_back': 'TOOLS 1 1 ' + DROP + ' NEXTTAB BACK',
    'form_back': 'TOOLS 1 1 2 0 EXE BACK',
    'kept': 'TOOLS 1 1 2 0 EXE BACK TOOLS 1 1',
    'two_first': 'TOOLS 1 1 ' + TWICE + ' NEXTTAB',
    'two_second': 'TOOLS 1 1 ' + TWICE + ' NEXTTAB RIGHT',
    'small_number': 'TOOLS 1 1 DOWN 0 EXE DOT 0 0 0 1 5 EXE DOWN 1 0 EXE NEXTTAB',
    'long_number': 'TOOLS 1 1 DOWN MINUS 1 DOT 2 3 4 5 6 7 8 9 1 2 EXP10 1 5 EXE UP',
    'typing': 'TOOLS 1 1 SQRT 2',
    'typing_tall_top': 'TOOLS 1 1 1 FRAC 2',
    'typing_tall_bottom': 'TOOLS 1 1 DOWN DOWN DOWN DOWN 1 FRAC 2',
    'edit': 'TOOLS 1 1 2 0 EXE UP OK',
    'edit_emptied': 'TOOLS 1 1 2 0 EXE UP OK AC EXE',
    'edit_cancelled': 'TOOLS 1 1 2 0 EXE UP 5 BACK',
    'shift': 'TOOLS 1 1 SHIFT',
    'err_not_enough': 'TOOLS 1 1 2 0 EXE NEXTTAB',
    'err_no_solution': 'TOOLS 1 1 2 5 EXE 2 0 EXE DOWN MINUS 1 0 EXE NEXTTAB',
    'err_range': 'TOOLS 1 1 DOWN DOWN DOWN DOWN MINUS 2 EXE NEXTTAB',
    'err_syntax': 'TOOLS 1 1 2 PLUS EXE',
    'proj': 'TOOLS 1 2',
    'proj_emptied_default': 'TOOLS 1 2 DOWN DOWN DEL',
    'proj_result': 'TOOLS 1 2 2 0 EXE 3 5 EXE NEXTTAB',
    'proj_two_angles': 'TOOLS 1 2 2 0 EXE DOWN DOWN DOWN DOWN 3 0 EXE NEXTTAB',
    'proj_straight_up': 'TOOLS 1 2 2 0 EXE 9 0 EXE NEXTTAB',
    'forces': 'TOOLS 1 3',
    'forces_result': 'TOOLS 1 3 3 0 EXE 5 EXE DOWN DOT 2 EXE 4 0 EXE NEXTTAB',
    'down': 'TOOLS 1 4',
    'down_result': 'TOOLS 1 4 3 0 EXE 4 EXE DOWN DOT 2 EXE 0 EXE NEXTTAB',
    'moments': 'TOOLS 1 5',
    'moments_bottom': 'TOOLS 1 5 UP UP',
    'moments_filled': 'TOOLS 1 5 ' + BEAM,
    'moments_result': 'TOOLS 1 5 ' + BEAM + ' NEXTTAB',
}


def screen(keys, vanilla=False):
    env = dict(os.environ, SIM_APP='equation')
    env.pop('SIM_VANILLA', None)
    if vanilla:
        env['SIM_VANILLA'] = '1'
    return subprocess.run([SIM] + keys.split(), env=env, capture_output=True, check=True).stdout


exe = '/tmp/formtest-%d' % os.getpid()
subprocess.check_call(['gcc', '-O1', '-g', '-fsanitize=address,undefined', '-DXF_HOST', '-I', SRC, '-o', exe,
                       HERE + '/formtest.c', SRC + '/x_formula.c', SRC + '/distmath.c'] + [SRC + '/' + f for f in ('cas.c', 'cas_alg.c', 'cas_int.c', 'cas_trig.c', 'cas_ineq.c', 'cas_sim.c', 'cas_series.c', 'cas_ode.c', 'cas_tools.c')] + ['-lm'])
run = subprocess.run([exe] + (['-v'] if VERBOSE else []), capture_output=True, text=True)
os.remove(exe)
print(run.stdout + run.stderr, end='')
m = re.search(r'passed (\d+) of (\d+)', run.stdout)
passed, total = (int(m[1]), int(m[2])) if m else (0, 1)

subprocess.check_call([HERE + '/../sim/build.sh'])
listing = HERE + '/formtest_screens.txt'
want = dict(line.split() for line in open(listing)) if os.path.exists(listing) else {}
got = {}
for name, keys in SCREENS.items():
    ppm = screen(keys)
    got[name] = hashlib.sha1(ppm).hexdigest()
    if VERBOSE:
        from PIL import Image
        os.makedirs(HERE + '/out/form', exist_ok=True)
        Image.open(io.BytesIO(ppm)).save(HERE + '/out/form/%s.png' % name)
if UPDATE:
    open(listing, 'w').write(''.join('%s %s\n' % kv for kv in got.items()))
    want = got
checks = [(name, want.get(name) == got[name]) for name in SCREENS]
checks.append(('vanilla TOOLS', screen('TOOLS', True) == screen('', True)))
for name, ok in checks:
    if not ok:
        print('FAIL screen', name)
passed += sum(ok for _, ok in checks)
total += len(checks)
print('passed %d of %d' % (passed, total))
sys.exit(passed != total)
