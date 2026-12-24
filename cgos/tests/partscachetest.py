#!/usr/bin/env python3
"""V200CORE: latecodetest.py --mixed 1: one long session through all the parts with a strict model of the processor's caches. Nothing of a part is
fetched before it was written back, or from a line of another part that was there before. Prints 'passed N of M'."""
import os, runpy, sys
HERE = os.path.dirname(os.path.abspath(__file__))
EMU = os.path.expanduser('~/dev/cg100/casio-emu/casio-cg50-v200snap/emu_go')
if os.path.exists(EMU): os.environ.setdefault('CG_EMU_GO', EMU)
os.environ.setdefault('CG_LATECODE_WORK', os.path.join(HERE, 'out', 'partscache'))
os.environ['PATH'] += os.pathsep + os.path.expanduser('~/.local/go/bin')
sys.argv = [os.path.join(HERE, 'latecodetest.py'), '--mixed', '1'] + sys.argv[1:]
runpy.run_path(sys.argv[0], run_name='__main__')
