#!/usr/bin/env python3
"""The Formula Solver's engine (src/x_formula.c): build tests/formtest.c with
the sanitizers and run it.    formtest.py [-v]"""
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
SRC = HERE + '/../src'
exe = '/tmp/formtest-%d' % os.getpid()
subprocess.check_call(['gcc', '-O1', '-g', '-fsanitize=address,undefined', '-DXF_HOST', '-I', SRC, '-o', exe,
                       HERE + '/formtest.c', SRC + '/x_formula.c'] + [SRC + '/cas.c', '-lm'])
rc = subprocess.call([exe] + sys.argv[1:])
os.remove(exe)
sys.exit(rc)
