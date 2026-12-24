"""The frames scraped from the real OS 02.20, which can't be published: ref/ is a link to them (tests/run.sh makes it).
    from ref_index import scrape
    for x in scrape('Geometry/'): ...        # {path, keys, frame, ...}, the paths that start so ('' : all)
Without them (a public checkout) a suite runs what is left and says "skipped N: ..." at its end: score.py counts those neither as
passed nor as failed. Where they belong (this folder has a ref/, CG_REF is set, or ~/dev/cg100 is there) nothing is skipped:
a missing list or frame is a failure, as before. The frames in the *_ref folders beside this file are in the repository: never skipped.
"""
import atexit, json, os
HERE = os.path.dirname(os.path.abspath(__file__))
INDEX = os.path.join(HERE, 'ref', 'scrape', 'index.json')
# how many there are, for the line that says how many weren't looked at
COUNT = {'Calculate': 1907, 'Statistics': 488, 'Graph&Table': 453, 'Equation': 239, 'Distribution': 226, 'Recursion': 207, 'Spreadsheet': 159,
         'Geometry': 130, 'Conic Graphs': 124, 'Num Ineq': 121, 'Dyna Graph': 90, 'Financial': 87, '3D Graph': 52, 'Prob Sim': 45, 'Python': 27,
         'System': 20, 'Database': 19, 'Base-N': 16, 'Memory': 14, 'E-CON5': 1}
def here():
    """are they to be had on this machine?"""
    return os.path.isdir(os.path.join(HERE, 'ref')) or bool(os.environ.get('CG_REF')) or os.path.isdir(os.path.expanduser('~/dev/cg100'))
_skipped = {}
def _say(): print('skipped %d: the frames of the real OS (%s) are not here' % (sum(_skipped.values()), ', '.join(_skipped)), flush=True)
def skip(what, n):
    """n checks that need what is not here; False where it has to be"""
    if here(): return False
    if not _skipped: atexit.register(_say)
    _skipped[what] = n
    return True
def scrape(start=''):
    app = start.split('/')[0]
    if not os.path.isfile(INDEX) and skip(app or 'all', COUNT[app] if app else sum(COUNT.values())): return []
    return [x for x in json.load(open(INDEX)) if x['path'].startswith(start)]
