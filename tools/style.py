"""python tools/style.py [-v]: counts what the bytes needed and a reader does not (docs/standards.md). -v shows the places."""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
UNUSED = ('train.c', 'stest.c')         # programs the finished game never runs; they come last
RULES = [
    ('code that is only there for the compiler (before.h)', r'#include "before\.h"'),
    ('do { } while (0) outside a macro', r'\} while \(0\);\s*$'),
    ('volatile on a use', r'\*\(volatile'),
    ('casts to (long) that change nothing', r'\(long\)'),
    ('a field read through a cast pointer', r'(?<![\w)] )\*\((?:s8|u8|s16|u16|s32|u32) \*\)&'),
    ('a numbered place in a structure', r'\(\([su]\d+ \*\)\w+\)\[\d+\]'),
    ('goto', r'\bgoto \w+;'),
    ('names without a meaning', r'\b(?:temp|var)_\w+|\bunk_?[0-9a-f]+\b|\bw9\b'),
]


def main():
    verbose = '-v' in sys.argv
    files = [f for f in sorted(glob.glob(os.path.join(ROOT, 'src', '*', '*.c')))
             if os.path.basename(f) not in UNUSED and os.sep + 'script' + os.sep not in f and os.sep + 'floor_data' + os.sep not in f]
    found = collections.defaultdict(list)
    said = collections.defaultdict(lambda: collections.defaultdict(list))
    for f in files:
        name = os.path.relpath(f, ROOT).replace(os.sep, '/')
        with open(f, encoding='utf-8') as h:
            text = h.read()
        for n, line in enumerate(text.split('\n'), 1):
            for rule, what in RULES:
                if re.search(what, line) and not line.rstrip().endswith('\\'):
                    found[rule].append('%s:%d' % (name, n))
        for m in re.finditer(r'^extern (?!__declspec)([\w ]+?[ *]+)(\w+)\(([^;{}]*)\);', text, re.M):
            pars = tuple(re.sub(r'\s*\b\w+$', '', p.strip()) if ' ' in p.strip() else p.strip() for p in m[3].split(','))
            if pars != ('',) and not any(')' in p for p in pars):
                said[m[2]][(re.sub(r'\s+', ' ', m[1]).strip(), pars)].append(name)
    twice = {k: v for k, v in said.items() if len(v) > 1}
    for rule, _ in RULES:
        print('%5d  %s' % (len(found[rule]), rule))
        if verbose:
            for p in found[rule]:
                print('         ' + p)
    print('%5d  functions that two files declare differently' % len(twice))
    if verbose:
        for k, v in sorted(twice.items()):
            print('         %s: %s' % (k, '; '.join('%s (%s) in %s' % (r, ', '.join(p), fs[0]) for (r, p), fs in v.items())))


main()
