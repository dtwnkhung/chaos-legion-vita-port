#!/usr/bin/env python3
"""Evidence-based PE32 function-pointer table coverage (no third-party modules)."""
import argparse
import json
import os
from pathlib import Path
import re
import struct
import subprocess

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_EXE = Path(os.environ.get('CL_ORIG_EXE') or (ROOT.parent / 'Chaos_Legion_(ran setup)' / 'ChaosLegion.exe'))

class PE:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        pe = self.u32(0x3c)
        if self.data[pe:pe+4] != b'PE\0\0':
            raise ValueError('not PE')
        opt = pe + 24
        if self.u16(opt) != 0x10b:
            raise ValueError('expected PE32')
        self.base = self.u32(opt + 28)
        self.sections = {}
        off = opt + self.u16(pe + 20)
        for i in range(self.u16(pe + 6)):
            p = off + 40 * i
            name = self.data[p:p+8].rstrip(b'\0').decode()
            vs, rva, size, raw = struct.unpack_from('<IIII', self.data, p+8)
            self.sections[name] = (self.base+rva, self.data[raw:raw+size], vs)
    def u16(self, p): return struct.unpack_from('<H', self.data, p)[0]
    def u32(self, p): return struct.unpack_from('<I', self.data, p)[0]
    def at(self, va, n=1):
        for start, data, _ in self.sections.values():
            if start <= va and va+n <= start+len(data):
                return data[va-start:va-start+n]
        return b''


def starts(pe, root, exe, objdump):
    result = set()
    ghidra = set()
    for path in (root/'analysis').glob('decompiled_*/decompile-index.json'):
        for f in json.loads(path.read_text())['functions']:
            va = int(f['address'], 16)
            result.add(va)
            if f.get('status') == 'written': ghidra.add(va)
    text, data, _ = pe.sections['.text']
    # Standard MSVC framed prologues; direct call targets are decoded instructions,
    # never arbitrary E8 bytes from immediates or embedded data.
    for m in re.finditer(b'\x55\x8b\xec', data): result.add(text+m.start())
    dis = subprocess.check_output([objdump, '-d', '--x86-asm-syntax=intel', str(exe)], text=True)
    for m in re.finditer(r'\bcall\s+0x([0-9a-fA-F]+)', dis):
        va = int(m[1], 16)
        if text <= va < text+len(data): result.add(va)
    return result, ghidra


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--exe', type=Path, default=DEFAULT_EXE)
    ap.add_argument('--root', type=Path, default=ROOT)
    ap.add_argument('--objdump', default='/Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/llvm-objdump')
    ap.add_argument('--noops-only', action='store_true')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--report', type=Path)
    args = ap.parse_args()
    pe = PE(args.exe)
    functions, ghidra = starts(pe, args.root, args.exe, args.objdump)
    noops = {v for v in functions if pe.at(v) == b'\xc3'}
    if args.noops_only:
        print('// Generated from evidenced EXE function starts: first opcode C3 (ret).')
        for va in sorted(noops): print(f'case 0x{va:08x}U: return true;')
        return
    # Resolver cases and annotated symbolic pointer bindings are coverage evidence.
    mapped = set(noops)
    sources = {}
    binding_evidence = {}
    bindings_by_source = {}
    for p in (args.root/'decomp').rglob('*'):
        if p.suffix not in ('.cpp', '.inc', '.h'): continue
        if 'unit_tests' in p.parts: continue
        s = p.read_text()
        source_path=str(p.relative_to(args.root))
        sources[source_path] = s
        refs=re.findall(r'(?:reinterpret_cast<[^>]*>\(\s*&?([A-Za-z_]\w*)\s*\)|&([A-Za-z_]\w*)\b)',s)
        bindings_by_source[source_path]={a or b for a,b in refs}
        # Globals outside cl_decomp bind exported handlers with qualified names.
        # Keep the final symbol for the unambiguous external-symbol pass below.
        bindings_by_source[source_path].update(re.findall(r'&(?:[A-Za-z_]\w*::)+([A-Za-z_]\w*)\b', s))
        mapped.update(int(v,16) for v in re.findall(r'case\s+(0x00[0-9a-fA-F]{6})[uU]?\s*:', s))
        # Direct symbolic function-pointer bindings also resolve VAs (player
        # state arrays do not use switch cases). Scope names to their source file.
        annotated = re.findall(r'//\s*(0x00[0-9a-fA-F]{6})[^\n]*\n(?:(?://[^\n]*|\s*)\n)*[^;{}\n]*?\b([A-Za-z_]\w*)\([^;{}]*?\)\s*\{', s)
        for va, symbol in annotated:
            if symbol in bindings_by_source[source_path]:
                mapped.add(int(va,16))
                binding_evidence.setdefault(int(va,16),[]).append(str(p.relative_to(args.root))+': '+symbol)

    # Extern game handlers are often declared in one file and bound in another.
    # Accept only unambiguous annotated names; raw numeric table entries are not bindings.
    external_symbols = {}
    for s in sources.values():
        for va, symbol in re.findall(r'//\s*(0x00[0-9a-fA-F]{6})[^\n]*\n(?:(?://[^\n]*|\s*)\n)*[^;{}\n]*?\b(CL_\w*)\([^;{}]*?\)\s*\{', s):
            external_symbols.setdefault(symbol,set()).add(int(va,16))
    for path, refs in bindings_by_source.items():
        for symbol in refs:
            vas=external_symbols.get(symbol,set())
            if len(vas) != 1: continue
            mapped.update(vas)
            for va in vas: binding_evidence.setdefault(va,[]).append(path+': '+symbol)
    allow = {}
    for line in (args.root/'tools/va_allowlist.txt').read_text().splitlines():
        line = line.strip()
        if not line or line.startswith('#'): continue
        va, reason = line.split(None, 1)
        if not reason.strip(): raise ValueError('allowlist reason required')
        allow[int(va,16)] = reason
    owners_by_address = {}
    for p, s in sources.items():
        for token in set(re.findall(r"(?:0x|_)([0-9a-fA-F]{6,8})(?![0-9a-fA-F])", s)):
            owners_by_address.setdefault(int(token, 16), set()).add(p)
    tables = []
    for name in ('.data', '.rdata'):
        if name not in pe.sections: continue
        start, data, _ = pe.sections[name]
        run = []
        for off in range(0, len(data)-3, 4):
            va = struct.unpack_from('<I', data, off)[0]
            if va in functions:
                run.append((start+off,va))
            else:
                if run: tables.append(run)
                run = []
        if run: tables.append(run)
    lines = ['# EXE function table coverage', '',
             'Candidates use Ghidra starts, decoded direct-call targets and MSVC prologues. Contiguous aligned pointer runs include singletons; data adjacency alone does not prove semantic table boundaries. Owner inference uses exact table-address references in port source. Cases measure mapping coverage, not semantic fidelity. Xrefs not recovered by this scanner remain unassigned.', '',
             '| Table | Referenced port owner | Entries | Mapped | Missing VAs | No Ghidra file |',
             '|---|---|---:|---:|---|---|']
    failures = []
    reviewed = []
    classifications = json.loads((args.root/'tools/va_table_evidence.json').read_text())
    for run in tables:
        address = run[0][0]
        # A port can reference an interior slot, including g_ names with hex suffixes.
        owners = sorted(set().union(*(owners_by_address.get(a, set()) for a,_ in run)))
        vals = {v for _,v in run}
        missing = vals - mapped
        required = missing - allow.keys()
        if owners and required: failures.append((address,owners,required))
        if owners and (missing or f'0x{address:08x}' in classifications):
            reviewed.append((address,owners,missing,required))
        fmt = lambda xs: ', '.join(f'0x{v:08x}' for v in sorted(xs)) or '—'
        lines.append(f'| 0x{address:08x} | '+(', '.join(owners) or 'unassigned')+f' | {len(run)} | {sum(v in mapped for _,v in run)} | {fmt(missing)} | {fmt(vals-ghidra)} |')
    summary = ['## Referenced missing-handler work list', '',
               'Includes the 20 originally reviewed FAIL runs, plus any new failures. Direct annotated symbolic pointer bindings now count as coverage; resolved baseline candidates remain listed for review. No classification is an allowlist. Unproven candidates require xref recovery before being called game dispatch defects.', '']
    for group in ('Antigravity', 'Codex'):
        summary += [f'### {group}', '', '| Run | Owner | Still missing | Classification / evidence |', '|---|---|---|---|']
        for address, owners, missing, required in reviewed:
            agy = any(re.search(r'/src/(enemy|legion|player|gameplay|hud_ui|title|fx)/',p) for p in owners)
            if (group == 'Antigravity') != agy: continue
            evidence = classifications.get(f'0x{address:08x}', 'Unproven data adjacency; indirect-dispatch xref not recovered.')
            owner = ', '.join(p for p in owners if '/src/' in p) or ', '.join(owners)
            summary.append(f'| 0x{address:08x} | {owner} | {fmt(missing)} | {evidence} |')
        summary += ['']
    lines[4:4] = summary + ['## Full candidate listing', '']
    lines += ['', f'Tables: {len(tables)}. Referenced tables with unallowlisted misses: {len(failures)}.', '',
              'Missing VAs in enemy/legion/player/gameplay/hud_ui/title/fx owners belong to Antigravity. Unassigned entries require owner investigation; they are not silently allowlisted.']
    if args.report: args.report.write_text('\n'.join(lines)+'\n')
    print(f'tables={len(tables)} referenced_tables_with_misses={len(failures)}')
    for a,o,v in failures: print(f'FAIL table=0x{a:08x} owners={",".join(o)} missing='+','.join(f'0x{x:08x}' for x in sorted(v)))
    if args.check and failures: raise SystemExit(1)

if __name__ == '__main__': main()
