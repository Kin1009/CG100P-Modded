#!/usr/bin/env python3
"""V200CORE: parts.json for the installer: the add-in and its part files with their sizes and SHA-256.
    partsjson.py build-cg/parts/parts.json CGOS.g3a BUILD_ID OUT      (build.sh, in the add-in's folder)
It says how large the core is, of the most it may be (ROM_K in the add-in's CMakeLists.txt; a build that runs from flash has no such limit),
and its parts. It ends in an error when the add-in's mark (CGSET:) and the parts' are not the same."""
import hashlib, json, re, sys
src, g3a, build, out = sys.argv[1:]
def digest(f): b = open(f, 'rb').read(); return {'size': len(b), 'sha256': hashlib.sha256(b).hexdigest()}
j = json.load(open(src))
marks = re.findall(rb'CGSET:([0-9a-f]{8})', open(g3a, 'rb').read())
if marks != [j['set'].encode()]: sys.exit('partsjson: %s has the marks %s, the parts %s' % (g3a, marks, j['set']))
for p in j['parts']: p.update(digest(p['file']))
core = digest(g3a)
json.dump({'format': j['format'], 'version': j['version'], 'build': build, 'set': j['set'], 'core': dict({'file': g3a}, **core), 'parts': j['parts']}, open(out, 'w'), indent=1)
k = re.search(r'ROM_K (\d+)', open('CMakeLists.txt').read())
most = (int(k.group(1)) + 28) * 1024 if k else 0            # (28 KiB: the file's header and icons)
parts = sum(p['size'] for p in j['parts'])
print('core %s: %d bytes%s' % (g3a, core['size'], ', %d left of %d' % (most - core['size'], most) if core['size'] <= most else ' (from flash)'))
print('parts: %d bytes in %d files (%s)' % (parts, len(j['parts']), ', '.join('%s %d' % (p['file'], p['size']) for p in j['parts'])))
print('together %d bytes of storage' % (core['size'] + parts))
