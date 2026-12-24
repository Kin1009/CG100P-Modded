#!/usr/bin/env python3
"""Runs suites side by side, for run.sh: runsuites.py [-j N] QUICK... -- SLOW...
First every quick one at once, then the slow ones (long runs of the emulated calculator), N at a time (CG_HEAVY_JOBS, 4), in
the order given: all together they starve each other and run out of time. Output of each: out/<suite>.txt. out/cpu.txt gets a
line for each: suite, CPU seconds (its own and those of everything it started), seconds by the clock."""
import os, signal, subprocess, sys, threading, time
from concurrent.futures import ThreadPoolExecutor
OUT = os.environ.get('SCORE_OUT', 'out')
LIMIT = float(os.environ.get('SUITE_TIMEOUT') or 5400)
lock, cost = threading.Lock(), {}


def one(n):
    t0 = time.time()
    with open('%s/%s.txt' % (OUT, n), 'wb') as f:
        p = subprocess.Popen([sys.executable, n + '.py'], stdout=f, stderr=subprocess.STDOUT, start_new_session=True)
        late = threading.Timer(LIMIT, lambda: os.killpg(p.pid, signal.SIGTERM))
        late.start()
        _, st, ru = os.wait4(p.pid, 0)
        late.cancel()
        p.returncode = rc = os.waitstatus_to_exitcode(st)
        if rc: f.write(b'exit %d\n' % (124 if rc == -signal.SIGTERM else rc))
    with lock: cost[n] = (ru.ru_utime + ru.ru_stime, time.time() - t0)


def main(a):
    jobs = int(os.environ.get('CG_HEAVY_JOBS') or 4)
    if a[:1] == ['-j']: jobs, a = int(a[1]), a[2:]
    k = a.index('--') if '--' in a else len(a)
    for part, n in ((a[:k], len(a[:k])), (a[k + 1:], jobs)):
        if part:
            with ThreadPoolExecutor(n) as ex: list(ex.map(one, part))
    with open(OUT + '/cpu.txt', 'w') as f:
        for n, (c, t) in sorted(cost.items(), key=lambda x: -x[1][0]): f.write('%s %.0f %.0f\n' % (n, c, t))


if __name__ == '__main__':
    main(sys.argv[1:])
