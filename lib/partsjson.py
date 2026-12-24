#!/usr/bin/env python3
"""V200CORE: parts.json for the installer: the add-in and its part files with their sizes and SHA-256.
    partsjson.py build-cg/parts/parts.json CGOS.g3a BUILD_ID OUT      (build.sh, in the add-in's folder)
It ends in an error when the add-in's mark (CGSET:) and the parts' are not the same."""
import hashlib, json, re, sys
src, g3a, build, out = sys.argv[1:]
def digest(f): b = open(f, 'rb').read(); return {'size': len(b), 'sha256': hashlib.sha256(b).hexdigest()}
j = json.load(open(src))
marks = re.findall(rb'CGSET:([0-9a-f]{8})', open(g3a, 'rb').read())
if marks != [j['set'].encode()]: sys.exit('partsjson: %s has the marks %s, the parts %s' % (g3a, marks, j['set']))
for p in j['parts']: p.update(digest(p['file']))
json.dump({'format': j['format'], 'version': j['version'], 'build': build, 'set': j['set'], 'core': dict({'file': g3a}, **digest(g3a)), 'parts': j['parts']}, open(out, 'w'), indent=1)
