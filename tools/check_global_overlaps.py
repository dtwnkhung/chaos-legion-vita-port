#!/usr/bin/env python3
"""Check decomp/include/cl_globals.h for overlapping independent global storage (RC6).

In ChaosLegion.exe (32-bit x86), globals live at fixed VAs, so two names whose
address ranges overlap share memory. On host/Vita, each non-alias `extern`
declaration in `cl_globals.h` allocates separate C++ storage unless it is a
reference alias (`extern T&` or `extern T (&name)[N]`) bound to the container.

This checker:
1. Parses every `extern` global with a `// 0x...` VA annotation in `cl_globals.h`
   (evaluating full array-dimension expressions like `[3 * 16 * 2]`).
2. Validates every reference alias (`ALIAS of <container>+0x<ofs>`): container
   must exist, `alias_va == container_va + ofs`, and the alias must fit inside
   the container.
3. Fails (exit 1) if any two independent-storage globals have overlapping
   original EXE address ranges `[va, va + size)`, except for the single
   explicitly synchronized 32<->64-bit pointer bridge (`g_TexCacheRoot_01b4e068`
   <-> `g_TexCacheHead` in `cl_tex_mgr.cpp:83-97`).
"""

import ast
import os
import re
import sys

TYPE_SIZES = {
    "uint8_t": 1,
    "int8_t": 1,
    "char": 1,
    "bool": 1,
    "uint16_t": 2,
    "int16_t": 2,
    "uint32_t": 4,
    "int32_t": 4,
    "float": 4,
    "uint64_t": 8,
    "int64_t": 8,
    "double": 8,
    "uintptr_t": 4,       # 32-bit pointer width in original x86 ChaosLegion.exe
    "void*": 4,
    "int16_t*": 4,
    "const int16_t*": 4,
    "CL2DSprite": 0x68,
    "CLMsgSlot": 8,
    "CLVfsPoolNode": 8,
}

# Explicitly synchronized 32<->64-bit host pointer bridges (not accidental RC6 overlaps).
ALLOWED_OVERLAPS = {
    ("g_TexCacheRoot_01b4e068", "g_TexCacheHead"),  # synced in cl_tex_mgr.cpp:83-97
}


def eval_dim(expr: str) -> int:
    node = ast.parse(expr.strip(), mode="eval").body

    def _eval(n):
        if isinstance(n, ast.Constant) and isinstance(n.value, int):
            return n.value
        if isinstance(n, ast.BinOp):
            l, r = _eval(n.left), _eval(n.right)
            if isinstance(n.op, ast.Mult):
                return l * r
            if isinstance(n.op, ast.Add):
                return l + r
            if isinstance(n.op, ast.Sub):
                return l - r
        raise ValueError(f"Unsupported array dimension expression: {expr!r}")

    return _eval(node)


def parse_globals(header_path: str):
    independents = []  # (va, end, size, name, line_no)
    aliases = []       # (va, size, name, container, ofs, line_no)
    errors = []

    alias_scalar_re = re.compile(
        r"^\s*extern\s+(?:const\s+)?([\w* ]+?)&\s+(g_\w+)\s*;\s*//\s*(0x[0-9a-fA-F]+)(.*)$"
    )
    alias_array_re = re.compile(
        r"^\s*extern\s+(?:const\s+)?([\w* ]+?)\s+\(&(g_\w+)\)((?:\[[^\]]+\])+)\s*;\s*//\s*(0x[0-9a-fA-F]+)(.*)$"
    )
    indep_re = re.compile(
        r"^\s*extern\s+(?:const\s+)?([\w* ]+?)\s+(g_\w+)((?:\[[^\]]+\])*)\s*;\s*//\s*(0x[0-9a-fA-F]+)(.*)$"
    )
    alias_tag_re = re.compile(r"ALIAS\s+of\s+(g_\w+)\s*\+\s*(0x[0-9a-fA-F]+|\d+)")

    with open(header_path, "r", encoding="utf-8") as f:
        for line_no, line in enumerate(f, 1):
            m = alias_array_re.match(line)
            if m:
                t, name, dims, va_s, rest = m.groups()
                t = " ".join(t.split())
                if t not in TYPE_SIZES:
                    errors.append(f"L{line_no}: unknown alias type {t!r} for {name}")
                    continue
                sz = TYPE_SIZES[t]
                for d in re.findall(r"\[([^\]]+)\]", dims):
                    sz *= eval_dim(d)
                tm = alias_tag_re.search(rest)
                if not tm:
                    errors.append(f"L{line_no}: alias {name} missing 'ALIAS of <container>+0x<ofs>' comment")
                    continue
                aliases.append((int(va_s, 16), sz, name, tm.group(1), int(tm.group(2), 0), line_no))
                continue

            m = alias_scalar_re.match(line)
            if m:
                t, name, va_s, rest = m.groups()
                t = " ".join(t.split())
                if t not in TYPE_SIZES:
                    errors.append(f"L{line_no}: unknown alias type {t!r} for {name}")
                    continue
                sz = TYPE_SIZES[t]
                tm = alias_tag_re.search(rest)
                if not tm:
                    errors.append(f"L{line_no}: alias {name} missing 'ALIAS of <container>+0x<ofs>' comment")
                    continue
                aliases.append((int(va_s, 16), sz, name, tm.group(1), int(tm.group(2), 0), line_no))
                continue

            m = indep_re.match(line)
            if m:
                t, name, dims, va_s, _ = m.groups()
                t = " ".join(t.split())
                if t.endswith("* const"):
                    # Pointer alias into another storage buffer (e.g. g_BumpFallbackVecs).
                    continue
                if t not in TYPE_SIZES:
                    errors.append(f"L{line_no}: unknown type {t!r} for {name}")
                    continue
                sz = TYPE_SIZES[t]
                if dims:
                    for d in re.findall(r"\[([^\]]+)\]", dims):
                        sz *= eval_dim(d)
                va = int(va_s, 16)
                independents.append((va, va + sz, sz, name, line_no))

    return independents, aliases, errors


def main() -> int:
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    header_path = (
        sys.argv[1]
        if len(sys.argv) > 1
        else os.path.join(repo_root, "decomp", "include", "cl_globals.h")
    )

    independents, aliases, errors = parse_globals(header_path)
    by_name = {name: (va, end, sz, ln) for va, end, sz, name, ln in independents}

    for va, sz, name, container, ofs, ln in aliases:
        if container not in by_name:
            errors.append(f"L{ln}: alias {name} references unknown container {container}")
            continue
        c_va, c_end, c_sz, c_ln = by_name[container]
        if va != c_va + ofs:
            errors.append(
                f"L{ln}: alias {name} VA 0x{va:08x} != {container} (0x{c_va:08x}) + 0x{ofs:x}"
            )
        if va + sz > c_end:
            errors.append(
                f"L{ln}: alias {name} [0x{va:08x}..0x{va+sz:08x}) exceeds container {container} [0x{c_va:08x}..0x{c_end:08x})"
            )

    independents.sort()
    overlaps = []
    for i in range(len(independents)):
        a0, a1, s0, n0, l0 = independents[i]
        for j in range(i + 1, len(independents)):
            b0, b1, s1, n1, l1 = independents[j]
            if b0 >= a1:
                break
            if (n0, n1) in ALLOWED_OVERLAPS:
                continue
            overlaps.append((a0, n0, s0, l0, b0, n1, s1, l1))

    if errors or overlaps:
        for e in errors:
            print(f"[OVERLAP-ERR] {e}", file=sys.stderr)
        for a0, n0, s0, l0, b0, n1, s1, l1 in overlaps:
            print(
                f"[OVERLAP] 0x{a0:08x} {n0} ({s0} B, L{l0}) -> 0x{b0:08x} {n1} ({s1} B, L{l1})",
                file=sys.stderr,
            )
        print(
            f"FAIL: {len(overlaps)} unexpected global overlaps, {len(errors)} parse/alias errors "
            f"(checked {len(independents)} globals, {len(aliases)} verified aliases)",
            file=sys.stderr,
        )
        return 1

    print(
        f"PASS: 0 unexpected global overlaps "
        f"(checked {len(independents)} independent globals, {len(aliases)} verified aliases, "
        f"{len(ALLOWED_OVERLAPS)} allowed 32<->64 ptr bridge)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
