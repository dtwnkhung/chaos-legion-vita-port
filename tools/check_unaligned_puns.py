#!/usr/bin/env python3
"""Reject constant misaligned scalar pointer casts in Codex-owned game sources.

This is a source lint, not an alignment proof: it checks simple named-base +
integer-literal casts and uses the nearest scalar declaration to scale offsets.
Dynamic offsets, member bases, aggregate types and base alignment need review.
"""
import argparse
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
OWNED = ('stage', 'framework', 'd3d8_render', 'cpc_anim', 'sound', 'file_vfs',
         'config_save', 'input', 'movie', 'task')
WIDTH = {'char': 1, 'uint8_t': 1, 'int8_t': 1, 'uint16_t': 2, 'int16_t': 2,
         'uint32_t': 4, 'int32_t': 4, 'float': 4, 'int': 4,
         'uint64_t': 8, 'int64_t': 8, 'double': 8}
TYPES = '|'.join(WIDTH)
CAST = re.compile(r'reinterpret_cast\s*<\s*(?:const\s+)?(' + TYPES +
                  r')\s*\*\s*>\s*\(\s*(\w+)\s*\+\s*(0[xX][\da-fA-F]+|\d+)[uUlL]*\s*\)')
DECL = re.compile(r'\b(?:const\s+)?(' + TYPES + r')\s*(\*\s*(?:const\s+)?|\s+)(\w+)\s*(\[|[=,;)])')


def violations(source):
    # Retain newlines/positions while ignoring comments and string literals.
    clean = re.sub(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
                   lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0]), source)
    declarations = list(DECL.finditer(clean))
    for cast in CAST.finditer(clean):
        target, base, literal = cast.groups()
        candidates = [d for d in declarations if d.start() < cast.start() and d[3] == base
                      and ('*' in d[2] or d[4] == '[')]
        if not candidates:
            # Unknown/aggregate bases are outside the narrow scalar lint.
            continue
        stride = WIDTH[candidates[-1][1]]
        offset = int(literal, 0) * stride
        if offset % WIDTH[target]:
            yield clean.count('\n', 0, cast.start()) + 1, cast[0], offset


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('paths', nargs='*', type=Path)
    args = parser.parse_args()
    folders = [ROOT / 'decomp/src' / folder for folder in OWNED]
    folders += [ROOT / 'decomp/include', ROOT / 'decomp/platform',
                ROOT / 'decomp/unit_tests']
    paths = args.paths or sorted([p for folder in folders for p in folder.rglob('*')
                                 if p.suffix in ('.cpp', '.h', '.inc') and p.name != 'test_agy_fidelity.inc']
                                + [ROOT / 'decomp/src/cl_globals.cpp'])
    errors = 0
    for path in paths:
        for line, cast, offset in violations(path.read_text()):
            print(f'{path}:{line}: misaligned byte offset {offset:#x}: {cast}')
            errors += 1
    print(f'alignment lint: {len(paths)} files, {errors} misaligned scalar casts')
    return bool(errors)


if __name__ == '__main__':
    sys.exit(main())
