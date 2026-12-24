"""import scratch: whatever this test puts in a temporary place goes into one folder of its own, scratch.DIR (tempfile uses it by itself, the
compiler and the programs it starts too), and that folder is gone when the test ends: at its end, after a mistake, after Ctrl-C, when it
is stopped. A test file never names /tmp itself (groupstest looks); tests/run.sh fails a suite that leaves something."""
import atexit, os, shutil, signal, sys, tempfile
DIR = tempfile.mkdtemp(prefix='cg100-%s-' % os.path.basename(sys.argv[0] or 'py').split('.')[0])
_ME = os.getpid()


def path(name): return os.path.join(DIR, name)


def clean():
    if os.getpid() == _ME: shutil.rmtree(DIR, ignore_errors=True)          # (not in a process this one was split into)


def _stopped(sig, frame):
    clean(); signal.signal(sig, signal.SIG_DFL); os.kill(os.getpid(), sig)


tempfile.tempdir = os.environ['TMPDIR'] = DIR
atexit.register(clean)
for _s in (signal.SIGTERM, signal.SIGHUP):
    if signal.getsignal(_s) == signal.SIG_DFL: signal.signal(_s, _stopped)
