#!/usr/bin/env python3
"""check-credits.py [BASE]: nobody's work goes out without their name.

1. Everybody who wrote a commit, or whom a patch names as its author, finder or source, is in CREDITS.md.
2. The change log and the patch tables name people: no "by a user", "by a contributor". Somebody who wants to stay
   anonymous is "someone who asked not to be named".
3. With BASE (origin/main in a pull request): a commit that adds or changes a patch written by somebody else has that
   person as its author or in a Co-authored-by line. GitHub counts only these two, and only with an address of their
   account: ID+login@users.noreply.github.com."""
import re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OURS = ('le-birnes', 'marcelo ferrari', 'lindobe', 'adobewine', 'claude', 'neutron lab')   # Neutron lab's patches name Neutron itself
git = lambda *a: subprocess.run(['git', '-C', str(ROOT), *a], capture_output=True, text=True, check=True).stdout
foreign = lambda n: n.strip() and not n.lower().startswith(OURS)
credits = (ROOT / 'CREDITS.md').read_text()
bad = []


def header(text):
    return re.split(r'(?m)^(?:diff --git |--- [^\n]*\n\+\+\+ )', text, maxsplit=1)[0]


def authors(text):
    h = header(text)
    return {n.strip() for n in re.findall(r'(?m)^(?:From|Signed-off-by|Co-authored-by|Found-by|Reported-by): *([^<\n]+?) *(?:<.*)?$', h)
            + re.findall(r'(?m)\b(?:Found|Written|Contributed) by ([A-Z][\w-]+|[a-z]+[\w-]*\d[\w-]*)', h) if foreign(n)}


def need(name, where):
    if name not in credits: bad.append(f'{name} ({where}) is missing in CREDITS.md')


for n in sorted({l for l in git('log', '--format=%an%n%(trailers:key=Co-authored-by,valueonly)').splitlines() if l}):
    n = n.split('<')[0].strip()
    if foreign(n): need(n, 'commit')
for p in sorted((ROOT / 'patches').glob('*.patch')) + sorted((ROOT / 'patches-deps').glob('*.patch')):
    for n in authors(p.read_text(errors='replace')): need(n, p.name)
for f in ('CHANGELOG.md', 'docs/PATCHES.md', 'patches/README.md'):
    for i, l in enumerate((ROOT / f).read_text().splitlines(), 1):
        if re.search(r'(?i)\bby a(nother)? (user|contributor|tester)\b', l): bad.append(f'{f}:{i}: says "a user" or "a contributor" instead of a name')
if len(sys.argv) > 1:
    for c in git('rev-list', '--no-merges', f'{sys.argv[1]}..HEAD').split():
        who = git('show', '-s', '--format=%an%n%ae%n%(trailers:key=Co-authored-by,valueonly)', c)
        for p in git('diff-tree', '--no-commit-id', '--name-only', '--diff-filter=AM', '-r', c, '--', 'patches', 'patches-deps').split():
            for n in authors(git('show', f'{c}:{p}')):
                if n not in who: bad.append(f'{c[:7]} touches {p} by {n}, without them as author or Co-authored-by')
for b in bad: print('::error::' + b)
print('credits: ' + (f'{len(bad)} missing' if bad else 'complete'))
sys.exit(bool(bad))
