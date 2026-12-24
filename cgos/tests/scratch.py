"""import scratch: whatever this test puts in a temporary place goes into one folder of its own, scratch.DIR (tempfile uses it by itself, the
compiler and the programs it starts too), and that folder is gone when the test ends: at its end, after a mistake, after Ctrl-C, when it
is stopped. A test file never names /tmp itself (groupstest looks); tests/run.sh fails a suite that leaves something."""
import atexit, os, shutil, signal, sys, tempfile
DIR = tempfile.mkdtemp(prefix='cg100-%s-' % os.path.basename(sys.argv[0] or 'py').split('.')[0])
_ME, _ALL = os.getpid(), [DIR]


def path(name): return os.path.join(DIR, name)


def memory():
    """a folder like DIR, in memory if the PC has that: for thousands of small files"""
    _ALL.append(tempfile.mkdtemp(prefix=os.path.basename(DIR) + '-', dir='/dev/shm' if os.path.isdir('/dev/shm') else DIR))
    return _ALL[-1]


def clean():
    for d in _ALL if os.getpid() == _ME else []: shutil.rmtree(d, ignore_errors=True)          # (not in a process this one was split into)


def _stopped(sig, frame):
    clean(); signal.signal(sig, signal.SIG_DFL); os.kill(os.getpid(), sig)


tempfile.tempdir = os.environ['TMPDIR'] = DIR
atexit.register(clean)
for _s in (signal.SIGTERM, signal.SIGHUP):
    if signal.getsignal(_s) == signal.SIG_DFL: signal.signal(_s, _stopped)
