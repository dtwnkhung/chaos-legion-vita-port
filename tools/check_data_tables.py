#!/usr/bin/env python3
"""Audit address-labelled C++ arrays against PE32 data; no third-party modules.

A next label/xref is a candidate boundary, not a type/extent proof. Interior
labels are common (struct fields/strided projections). Unknown initializers and
unproven extents are reported, never silently counted as verified.
"""
import argparse
import ast
import bisect
from collections import Counter
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
from scan_va_tables import PE, DEFAULT_EXE, ROOT
from check_unaligned_puns import OWNED

FORMATS = {'char': 'b', 'int8_t': 'b', 'uint8_t': 'B', 'short': 'h',
           'int16_t': 'h', 'uint16_t': 'H', 'int': 'i', 'int32_t': 'i',
           'uint32_t': 'I', 'float': 'f', 'double': 'd', 'int64_t': 'q', 'uint64_t': 'Q'}
ARRAY = re.compile(r'\b(?P<type>\w+(?:\s*\*)?)\s+(?:const\s+)?(?P<name>\w+)\s*(?P<dims>(?:\[[^\]\n]*\]\s*)+)\s*=\s*(?P<init>\{|"|\w+)')
HEX_ADDRESS = re.compile(r'(?:0x|\b(?:DAT|PTR|UNK|FLOAT|DOUBLE|WORD|DWORD|BYTE|LAB|s)_)0*([0-9a-fA-F]{6,8})\b')


def number(s):
    s = re.sub(r'\b0[xX][0-9a-fA-F]+[uUlL]*|(?:\d+\.\d*|\.\d+|\d+)(?:[eE][+-]?\d+)?[fFuUlL]*', lambda m: re.sub(r'[uUlL]+$', '', m[0]) if m[0].lower().startswith('0x') else re.sub(r'[fFuUlL]+$', '', m[0]), s.strip())
    s = re.sub(r'\bnullptr\b', '0', s)
    node = ast.parse(s, mode='eval').body
    def calc(n):
        if isinstance(n, ast.Constant) and type(n.value) in (int, float): return n.value
        if isinstance(n, ast.UnaryOp):
            v = calc(n.operand)
            if isinstance(n.op, ast.USub): return -v
            if isinstance(n.op, ast.UAdd): return v
            if isinstance(n.op, ast.Invert): return ~v
        if isinstance(n, ast.BinOp):
            a, b = calc(n.left), calc(n.right)
            ops = {ast.Add: lambda: a+b, ast.Sub: lambda: a-b, ast.Mult: lambda: a*b,
                   ast.LShift: lambda: a<<b, ast.RShift: lambda: a>>b, ast.BitOr: lambda: a|b,
                   ast.BitAnd: lambda: a&b, ast.Div: lambda: a/b}
            if type(n.op) in ops: return ops[type(n.op)]()
        raise ValueError('nonliteral expression: '+s[:70])
    return calc(node)


def arrays(source):
    # Match declarations in comment-free text, but preserve offsets for annotations.
    clean = re.sub(r'//[^\n]*|/\*[\s\S]*?\*/', lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0]), source)
    for m in ARRAY.finditer(clean):
        name = m['name']
        addr = re.search(r'(?:00)([0-9a-fA-F]{6})(?:\b|_)', name)
        # An unaddressed array only inherits an immediately preceding comment
        # block; function-level VA comments must not leak into local variables.
        previous = source[:m.start()].rsplit('\n', 12)
        comments = []
        if re.fullmatch(r'\s*(?:(?:static|const|constexpr|inline)\s+)*', previous[-1]):
            for line in reversed(previous[:-1]):
                if line.strip().startswith('//'): comments.insert(0,line)
                elif not line.strip() or re.fullmatch(r'namespace\s+\w+\s*\{\s*',line.strip()): continue
                else: break
        vas = re.findall(r'0x(00[0-9a-fA-F]{6})\b', '\n'.join(comments))
        start = m.end()-len(m['init'])
        end = clean.find(';', start)
        if end < 0: continue
        trailing = source[end+1:source.find(chr(10),end) if chr(10) in source[end:] else len(source)]
        if trailing.lstrip().startswith('//'):
            vas += re.findall(r'0x(00[0-9a-fA-F]{6})\b',trailing)
        if addr: va = int(addr[1], 16)
        elif vas: va = int(vas[0], 16)
        else: continue
        init = clean[start:end].strip()
        # Ignore declarations swallowed from string content / lambda bodies.
        yield {'name': name, 'type': m['type'], 'dims_text': m['dims'],
               'init': init, 'va': va, 'line': source.count('\n', 0, m.start())+1,
               'pos': m.start(), 'end': end,
               'mutable': not re.search(r'\b(?:const|constexpr)\b',source[source.rfind(chr(10),0,m.start())+1:m.start()])}


def encode(t):
    fmt = FORMATS.get(t['type'])
    if fmt is None: raise ValueError('non-scalar layout '+t['type'])
    dims = [int(number(x)) if x.strip() else None for x in re.findall(r'\[([^]]*)\]', t['dims_text'])]
    if any(d is None for d in dims[1:]): raise ValueError('unknown inner dimension')
    init = t['init']
    if init.startswith('"'):
        if len(dims) != 1 or struct.calcsize(fmt) != 1: raise ValueError('non-byte string')
        data = ast.literal_eval(init).encode('latin1') + b'\0'
        dims[0] = dims[0] or len(data)
        if len(data) == dims[0]+1: data = data[:-1]  # C char[N] may omit NUL
        if len(data) > dims[0]: raise ValueError('excess string initializer')
        return data.ljust(dims[0], b'\0'), dims
    if not init.startswith('{'): raise ValueError('indirect initializer')
    # Parse nested braces so partial rows receive C++ zero-fill individually.
    tokens = re.findall(r'\{|\}|[^,{}]+', init)
    def tree(i):
        out = []
        while i < len(tokens):
            tok = tokens[i].strip(); i += 1
            if tok == '}': return out, i
            if tok == '{': child, i = tree(i); out.append(child)
            elif tok: out.append(number(tok))
        raise ValueError('unterminated initializer')
    values, _ = tree(1)
    stride = 1
    for d in dims[1:]: stride *= d
    if dims[0] is None:
        dims[0] = len(values) if any(isinstance(x, list) for x in values) else (len(values)+stride-1)//stride
    def fill(vals, shape):
        if not shape: return [vals]
        if not any(isinstance(x, list) for x in vals):
            count = 1
            for d in shape: count *= d
            if len(vals) > count: raise ValueError('excess initializer')
            return vals + [0]*(count-len(vals))
        if len(vals) > shape[0]: raise ValueError('excess rows')
        result = []
        for row in vals + [[]]*(shape[0]-len(vals)):
            if not isinstance(row, list): raise ValueError('mixed brace elision')
            result.extend(fill(row, shape[1:]))
        return result
    values = fill(values, dims)
    width = struct.calcsize(fmt)
    data = bytearray()
    for value in values:
        if fmt not in 'fd':
            value = int(value) % (1 << (width*8))
            data.extend(value.to_bytes(width, 'little'))
        else: data.extend(struct.pack('<'+fmt, value))
    return bytes(data), dims


def image_bytes(pe, va, count):
    """PE loader semantics: file-backed section bytes followed by zero-fill."""
    for start, data, virtual_size in pe.sections.values():
        if start <= va and va+count <= start+max(len(data),virtual_size):
            off=va-start
            return data[off:off+count].ljust(count,b'\0')
    return b''


def is_data(pe, va):
    return any(name != '.text' and start <= va < start+max(len(data), size)
               for name, (start, data, size) in pe.sections.items())


def owner(path):
    parts = Path(path).parts
    if 'src' in parts:
        i = parts.index('src')
        return 'Codex' if parts[i+1] in OWNED or parts[i+1] == 'cl_globals.cpp' else 'Antigravity'
    return 'Antigravity' if Path(path).name == 'test_agy_fidelity.inc' else 'Codex'


def consumer_checks(t, source, dims, declarations=None):
    """Prove only literal subscripts and simple for(i=0;i<N;++i) subscripts."""
    notes, errors = [], []
    pattern = re.compile(r'\b'+re.escape(t['name'])+r'\s*((?:\[[^\]\n]*\]\s*)+)')
    if declarations is None: declarations = {(x['pos'], x['end']) for x in arrays(source)}
    for m in pattern.finditer(source):
        if any(a <= m.start() <= b for a,b in declarations): continue
        # Simple block depth excludes unrelated local variables with same name.
        prefix = source[:t['pos']]
        if prefix.count('{') > prefix.count('}') + 2:
            tail = source[t['end']+1:m.start()]
            if m.start() < t['pos'] or tail.count('}') > tail.count('{'): continue
        indices = re.findall(r'\[([^]]*)\]', m[1])
        for axis, idx in enumerate(indices[:len(dims)]):
            bound = None
            try: bound = int(number(idx)) + 1
            except (ValueError, SyntaxError, TypeError):
                if re.fullmatch(r'\w+', idx.strip()):
                    loops = list(re.finditer(r'for\s*\([^;]*\b'+re.escape(idx.strip())+r'\s*=\s*0\s*;\s*'+re.escape(idx.strip())+r'\s*<\s*(0x[\da-fA-F]+|\d+)[uU]?\s*;', source[:m.start()]))
                    if loops:
                        loop = loops[-1]
                        between = source[loop.end():m.start()]
                        if between.count('{') > between.count('}') and len(between)<3000:
                            bound = int(loop[1], 0)
            if bound is not None and (bound <= 0 or bound > dims[axis]):
                errors.append(f'consumer line {source.count(chr(10),0,m.start())+1}: axis {axis} needs {bound}, declared {dims[axis]}')
        notes.append(f'L{source.count(chr(10),0,m.start())+1} `{m[0].strip()}`')
    return sorted(set(errors)), list(dict.fromkeys(notes))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=ROOT)
    ap.add_argument('--exe', type=Path, default=DEFAULT_EXE)
    ap.add_argument('--report', type=Path)
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--objdump', default='/Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/bin/llvm-objdump')
    args = ap.parse_args()
    pe = PE(args.exe)
    sources = {str(p.relative_to(args.root)): p.read_text() for p in sorted((args.root/'decomp').rglob('*')) if p.suffix in ('.cpp','.h','.inc')}
    labels = {}
    def add(va, why):
        if is_data(pe, va): labels.setdefault(va, set()).add(why)
    tables = []
    declarations_by_path = {}
    layouts = json.loads((ROOT/'tools/data_table_layouts.json').read_text())
    for path, source in sources.items():
        declarations = list(arrays(source))
        declarations_by_path[path] = {(x['pos'],x['end']) for x in declarations}
        for t in declarations:
            if not is_data(pe,t['va']): continue
            t.update(path=path, owner=owner(path)); tables.append(t)
            add(t['va'], path+':'+t['name'])
        for m in HEX_ADDRESS.finditer(source): add(int(m[1],16), 'port label/reference')
    ghidra_refs = {}
    for folder in sorted((args.root/'analysis').glob('decompiled_*/functions')):
        for p in sorted(folder.glob('*.c')):
            s=p.read_text()
            refs={int(m[1],16) for m in HEX_ADDRESS.finditer(s)}
            for va in refs:
                add(va, 'Ghidra '+p.name)
                if not is_data(pe,va): continue
                tag=f'{va:x}'
                excerpt=[f'{i}: {line.strip()}' for i,line in enumerate(s.splitlines(),1) if tag in line.lower() or re.search(r'\b(?:while|for)\s*\(',line)]
                ghidra_refs.setdefault(va,[]).append(str(p.relative_to(args.root))+' — '+'; '.join(excerpt)[:800])
    # Decoded instruction operands, not arbitrary immediate-shaped bytes in .text.
    dis = subprocess.check_output([args.objdump, '-d', '--x86-asm-syntax=intel', str(args.exe)], text=True)
    for m in re.finditer(r'0x([0-9a-fA-F]{6,8})\b', dis): add(int(m[1],16), 'EXE instruction operand')
    boundaries = sorted(labels)
    findings = []
    for t in tables:
        va=t['va']; status=[]; details=[]
        ix=bisect.bisect_right(boundaries,va)
        nxt=boundaries[ix] if ix<len(boundaries) else None
        t['boundary']=nxt
        try:
            data,dims=encode(t); t['bytes']=len(data); t['dims']=dims
            layout=layouts.get(t['name'], {})
            if layout: details.append('Layout evidence: '+layout['evidence'])
            if 'stride' in layout:
                chunk=layout['chunk']; count=len(data)//chunk
                original=b''.join(image_bytes(pe,va+layout.get('offset',0)+i*layout['stride'],chunk) for i in range(count))
            else: original=image_bytes(pe,va,len(data))
            skip=layout.get('skip_prefix',0); limit=layout.get('compare_bytes',len(data))
            data=data[skip:limit]; original=original[skip:limit]
            if layout.get('min_bytes',0)>t['bytes']:
                status.append('SHORT'); details.append(f"original minimum {layout['min_bytes']} bytes, port {t['bytes']}")
            if layout.get('required_rows',0)>dims[0]:
                status.append('INDEX-OOB'); details.append(f"original consumer requires {layout['required_rows']} rows; declared {dims[0]}")
            if len(original)!=len(data): status.append('UNVERIFIED'); details.append('outside mapped PE section')
            elif original!=data and t['mutable'] and re.fullmatch(r'\{\s*0?[uU]?\s*\}', t['init']):
                status.append('RUNTIME-INIT'); details.append('zero-filled port storage differs from EXE; initialization/relocation requires runtime audit')
            elif original!=data:
                status.append('MISMATCH'); differences=[i for i,(a,b) in enumerate(zip(data,original)) if a!=b]
                details.append(f'{len(differences)} differing bytes; first +0x{differences[0]:x}: port {data[differences[0]]:02x}, EXE {original[differences[0]]:02x}')
            else: status.append('BYTES-OK')
            span=t['bytes']
            if 'stride' in layout: span=(t['bytes']//layout['chunk']-1)*layout['stride']+layout.get('offset',0)+layout['chunk']
            if nxt and nxt-va>span and 'SHORT' not in status:
                status.append('SHORT?'); details.append(f'{span} EXE span bytes vs next boundary span {nxt-va}; gap may be padding/unlabelled adjacency')
            elif nxt and nxt-va<span: details.append('next reference is interior; cannot infer extent from it')
            errs,uses=consumer_checks(t,sources[t['path']],dims,declarations_by_path[t['path']])
            if errs: status.append('INDEX-OOB'); details.extend(errs)
            t['uses']=uses
        except (ValueError,SyntaxError,TypeError,OverflowError,struct.error) as e:
            status.append('UNVERIFIED'); details.append(str(e))
        # Ghidra evidence includes actual source lines for direct table references,
        # plus loop conditions in those functions (manual review, not range proof).
        gh=ghidra_refs.get(va,[])
        t.update(status=status,details=details,ghidra=gh); findings.append(t)
    lines=['# EXE data-table audit (Round 8)','',f'EXE: `{args.exe}`. {len(tables)} address-labelled array definitions; {len(boundaries)} data labels/references.','',
           'Byte comparisons include PE virtual zero-fill and use PE32 little-endian widths, explicit C++ dimensions and per-row zero-fill. Symbolic/function-pointer/struct initializers remain UNVERIFIED. BYTES-OK verifies the declared span only, not full original extent. SHORT? is a review candidate, not proof: a next label/xref may follow padding or unrelated data, and an interior reference may split a table. No unproven padding is copied into arrays. Dynamic consumer indices remain review items; literal/simple loop bounds are checked. Ghidra reference/loop excerpts follow each table where available.','']
    lines += ['## Action summary', '',
              'Confirmed truncations are listed first. Raw MISMATCH records below are discrepancies against contiguous EXE bytes; some other-owner arrays may also be field projections or runtime representations and require consumer review before editing. They remain visible/failing until their layout is evidenced. No game logic was changed in the other worktree.', '']
    for own in ('Codex','Antigravity'):
        bad=[t for t in findings if t['owner']==own and any(x in t['status'] for x in ('SHORT','MISMATCH','INDEX-OOB'))]
        lines += [f'### {own} action list ({len(bad)} definitions)', '']
        if not bad: lines += ['No unresolved byte mismatches or proven short/range violations in parseable owned tables. Runtime/unsupported definitions below remain unverified.', '']
        for t in sorted(bad,key=lambda t: ('SHORT' not in t['status'],t['path'],t['line'])):
            lines.append(f"- **{', '.join(t['status'])}** `{t['name']}` — `{t['path']}:{t['line']}`: {'; '.join(t['details'])}")
        lines.append('')
    lines += ['## Owned repair', '',
              'Restored all 128 EXE bytes at 005ce9c4 in sound/cl_sound.cpp. The old port replaced live sound-bank IDs at slots 0x5c..0x7f with 0xff. Original 00481b3b and 00481c25 index these bytes directly. Runtime regression checks bank masks for nine representative restored slots; the scanner verifies all 128 bytes.', '',
              'Extent limitations: PE has no complete data-symbol size/type database. Next labelled/xref addresses are computed for every definition but do not certify object ends. SHORT? candidates and unsupported/initialized storage are retained for review. tools/data_table_layouts.json records asm-backed projections and established original minimum extents; it is not an error allowlist. Dynamic cross-function index ranges and symbolic initializer bytes still require analysis.', '']
    for own in ('Codex','Antigravity'):
        rows=[t for t in findings if t['owner']==own]
        lines += ['## '+own,'',str(dict(Counter(s for t in rows for s in t['status']))),'','| Table / location | Port bytes | Next label/xref | Result |','|---|---:|---|---|']
        for t in rows:
            lines.append(f"| `{t['name']}` ({t['va']:08x}) `{t['path']}:{t['line']}` | {t.get('bytes','?')} | {hex(t['boundary']) if t['boundary'] else 'unknown'} | {', '.join(t['status'])} |")
        lines.append('')
        for t in rows:
            lines += [f"### {t['name']} — {t['path']}:{t['line']}", '']
            lines += [f'- {x}' for x in t['details']]
            lines += [f"- Consumer: {x}" for x in t.get('uses',[])[:12]]
            lines += [f'- Ghidra: {x}' for x in t['ghidra']]
            if t['boundary']: lines.append('- Boundary evidence: '+', '.join(sorted(labels[t['boundary']])[:6]))
            lines.append('')
    report='\n'.join(lines)+'\n'
    if args.report: args.report.write_text(report)
    counts=Counter(s for t in findings for s in t['status'])
    print(f'data tables: {len(tables)} definitions; '+', '.join(f'{k}={v}' for k,v in sorted(counts.items())))
    for t in findings:
        if any(x in t['status'] for x in ('MISMATCH','SHORT','INDEX-OOB')):
            print(f"{t['owner']} {t['path']}:{t['line']} {t['name']}: {', '.join(t['status'])}: {'; '.join(t['details'])}")
    return int(args.check and any(any(x in t['status'] for x in ('MISMATCH','SHORT','INDEX-OOB')) for t in findings))

if __name__ == '__main__':
    sys.exit(main())
