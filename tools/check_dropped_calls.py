#!/usr/bin/env python3
"""Verify that no ported game-code caller (<0x510000) drops a direct callee VA.

Disassembles ChaosLegion.exe (0x00401000..0x00510000), reconstructs true
function boundaries (Ghidra function starts + call targets + 16-byte aligned
post-nop starts), excludes MSVC static destructor / atexit thunks
(jmp 0x58b759 / 0x58c765 / 0x431210), and checks every direct call target
(<0x510000) emitted from a caller whose VA appears in decomp/src/.

Exits 0 if 0 ported-caller callee VAs are missing, else prints every missing
(callee <- caller @ site) pair and exits 1.
"""

import bisect
import collections
import os
import re
import shutil
import subprocess
import sys

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC_ROOT = os.path.join(REPO_ROOT, "decomp", "src")
EXE_CANDIDATES = [
    os.environ.get("CL_ORIG_EXE", ""),
    os.path.join(os.path.dirname(REPO_ROOT), "Chaos_Legion_(ran setup)", "ChaosLegion.exe"),
]
ATEXIT_THUNK_TARGETS = {"0x58b759", "0x58c765", "0x431210"}


def find_exe():
    for p in EXE_CANDIDATES:
        if p and os.path.isfile(p):
            return p
    return None


def find_objdump():
    for name in ("llvm-objdump", "/usr/bin/objdump", "objdump"):
        p = shutil.which(name)
        if p:
            return p
    return None


def collect_ported_vas():
    va_files = collections.defaultdict(set)
    rx = re.compile(r"0x0*([45][0-9a-fA-F]{5})\b")
    for dp, _, fs in os.walk(SRC_ROOT):
        for f in fs:
            if not f.endswith((".cpp", ".h", ".inc")):
                continue
            full = os.path.join(dp, f)
            rel = os.path.relpath(full, SRC_ROOT)
            with open(full, "r", errors="ignore") as fp:
                txt = fp.read()
            for m in rx.finditer(txt):
                va_files[int(m.group(1), 16)].add(rel)
    return va_files


def collect_ghidra_starts():
    starts = set()
    for sub in ("decompiled_core", "decompiled_mid", "decompiled_io_dx"):
        d = os.path.join(REPO_ROOT, "analysis", sub, "functions")
        if os.path.isdir(d):
            for f in os.listdir(d):
                if f.startswith("0x") and f.endswith(".c"):
                    try:
                        starts.add(int(f[2:-2], 16))
                    except ValueError:
                        pass
    return starts


def main():
    exe = find_exe()
    if not exe:
        print("SKIP: ChaosLegion.exe not found (set CL_ORIG_EXE)")
        return 0
    objdump = find_objdump()
    if not objdump:
        print("FAIL: objdump / llvm-objdump not found", file=sys.stderr)
        return 1

    out = subprocess.check_output(
        [
            objdump,
            "-d",
            "--x86-asm-syntax=intel",
            "--start-address=0x401000",
            "--stop-address=0x510000",
            exe,
        ],
        text=True,
    )

    insn_rx = re.compile(r"\s*([0-9a-f]+):\s+(?:[0-9a-f]{2}\s+)+\s*(.*)")
    call_rx = re.compile(r"call\s+0x([0-9a-f]+)")

    insns = []
    va_to_idx = {}
    func_starts = collect_ghidra_starts()

    for line in out.splitlines():
        m = insn_rx.match(line)
        if not m:
            continue
        va = int(m.group(1), 16)
        txt = m.group(2).strip()
        va_to_idx[va] = len(insns)
        insns.append((va, txt))
        mc = call_rx.match(txt)
        if mc:
            tgt = int(mc.group(1), 16)
            if 0x401000 <= tgt < 0x510000:
                func_starts.add(tgt)

    for i in range(1, len(insns)):
        va, txt = insns[i]
        if (va & 0xF) == 0 and insns[i - 1][1] == "nop" and txt != "nop":
            func_starts.add(va)

    sorted_starts = sorted(func_starts)

    def find_fn(va):
        i = bisect.bisect_right(sorted_starts, va) - 1
        return sorted_starts[i] if i >= 0 else 0

    def is_atexit_thunk(va):
        ci = va_to_idx.get(va, -1)
        if ci < 0:
            return False
        snippet = " ; ".join(insns[k][1] for k in range(ci, min(ci + 3, len(insns))))
        return any(f"jmp\t{t}" in snippet or f"jmp {t}" in snippet for t in ATEXIT_THUNK_TARGETS)

    va_files = collect_ported_vas()

    missing = collections.defaultdict(list)
    checked_calls = 0
    for va, txt in insns:
        mc = call_rx.match(txt)
        if not mc:
            continue
        callee = int(mc.group(1), 16)
        if not (0x401000 <= callee < 0x510000):
            continue
        caller = find_fn(va)
        if caller not in va_files:
            continue
        checked_calls += 1
        if callee in va_files:
            continue
        if is_atexit_thunk(callee):
            continue
        missing[callee].append((caller, va, sorted(va_files[caller])[0]))

    if missing:
        print(f"FAIL: {len(missing)} dropped callee VA(s) from ported callers:")
        for callee in sorted(missing):
            sites = ", ".join(
                f"0x{c:08x}({fn})@0x{s:08x}" for c, s, fn in missing[callee][:3]
            )
            print(f"  callee 0x{callee:08x} <- {sites}")
        return 1

    print(
        f"PASS: 0 dropped callee VAs from ported callers "
        f"(checked {checked_calls} direct calls across {len(va_files)} ported VAs)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
