#!/usr/bin/env python3
"""Print decomp progress from the repository's own files (no game data needed).

Reads linked_units.tsv (which source file builds which text range), layout.tsv
(function boundaries) and functions.tsv (names), and scans src/ for compiler
tricks and placeholder names.

Usage:
  python3 tools/progress.py               # human-readable table
  python3 tools/progress.py --json        # machine-readable JSON on stdout
  python3 tools/progress.py --badge b.json  # also write a shields.io endpoint JSON
"""
import argparse
import bisect
import json
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
C_EXTS = (".c", ".cpp", ".cc", ".cxx")
SRC_EXTS = C_EXTS + (".h", ".hpp", ".inc")

PLACEHOLDER_RE = re.compile(
    r"\b(?:func|FUN|sub|fn)_[0-9A-Fa-f]{6,8}\b|\bu_[A-Za-z]+[0-9]*_[0-9A-Fa-f]{6,8}\b")
FIELD_RE = re.compile(r"\bfield_(?:0x)?[0-9A-Fa-f]+\b")
PIN_RE = re.compile(r"""\basm\s*\(\s*"\$""")
EMPTY_ASM_RE = re.compile(
    r"""\b(?:__asm__|asm)\s*(?:__volatile__|volatile)?\s*\(\s*""\s*(?::[^;]*)?\)""")
# extern T x asm("symbol"); -- an assembler label (symbol name), not inline code
LABEL_RE = re.compile(r"""\b(?:__asm__|asm)\s*\(\s*"[A-Za-z_.][\w.$]*"\s*\)""")
ANY_ASM_RE = re.compile(r"\b(?:__asm__|asm)\b\s*(?:__volatile__|volatile)?\s*\(")


def tsv_rows(name):
    with open(os.path.join(ROOT, name)) as f:
        for line in f:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            yield line.split("\t")


def load_units():
    units = []
    for row in tsv_rows("linked_units.tsv"):
        if row[0] == "source" or len(row) < 3:
            continue
        units.append((row[0], int(row[1], 16), int(row[2], 16)))
    return units


def load_functions():
    starts = []
    for row in tsv_rows("layout.tsv"):
        if row[0] == "addr":
            continue
        starts.append(int(row[0], 16))
    starts.sort()
    return starts


def load_names():
    names = defaultdict(list)
    for row in tsv_rows("functions.tsv"):
        if len(row) >= 2:
            try:
                names[int(row[1], 16)].append(row[0])
            except ValueError:
                pass
    return names


def folder_of(path):
    parts = path.split("/")
    return parts[1] if len(parts) > 2 and parts[0] == "src" else parts[0]


def is_placeholder(name):
    base = name.split("(")[0].split("::")[-1]
    return bool(PLACEHOLDER_RE.fullmatch(base))


def scan_sources():
    stats = defaultdict(lambda: defaultdict(int))
    ph_ids = set()
    field_ids = set()
    for dirpath, _, files in os.walk(os.path.join(ROOT, "src")):
        for fn in files:
            if not fn.endswith(SRC_EXTS):
                continue
            full = os.path.join(dirpath, fn)
            rel = os.path.relpath(full, ROOT)
            with open(full, errors="replace") as f:
                text = f.read()
            s = stats[folder_of(rel)]
            pins = len(PIN_RE.findall(text))
            empty = len(EMPTY_ASM_RE.findall(text))
            labels = len(LABEL_RE.findall(text))
            anyasm = len(ANY_ASM_RE.findall(text)) - labels
            s["asm_symbol_labels"] += labels
            s["register_pins"] += pins
            s["empty_asm_barriers"] += empty
            s["other_inline_asm"] += max(0, anyasm - pins - empty)
            ph = PLACEHOLDER_RE.findall(text)
            s["placeholder_name_uses"] += len(ph)
            ph_ids.update(ph)
            fl = FIELD_RE.findall(text)
            s["field_xxx_uses"] += len(fl)
            field_ids.update(fl)
    return stats, len(ph_ids), len(field_ids)


def pct(a, b):
    return 100.0 * a / b if b else 0.0


def collect():
    units = load_units()
    starts = load_functions()
    names = load_names()
    folders = defaultdict(lambda: defaultdict(int))
    for src, lo, hi in units:
        i = bisect.bisect_left(starts, lo)
        j = bisect.bisect_left(starts, hi)
        nfuncs = j - i
        kind = "c" if src.endswith(C_EXTS) else "asm"
        f = folders[folder_of(src)]
        f[kind + "_bytes"] += hi - lo
        f[kind + "_funcs"] += nfuncs
        f[kind + "_files"] += 1
        for a in starts[i:j]:
            ns = names.get(a, [])
            if ns and any(not is_placeholder(n) for n in ns):
                f["named_funcs"] += 1
            else:
                f["unnamed_funcs"] += 1
    src_stats, ph_distinct, field_distinct = scan_sources()
    keys = ["c_bytes", "asm_bytes", "c_funcs", "asm_funcs", "c_files", "asm_files",
            "named_funcs", "unnamed_funcs", "register_pins", "empty_asm_barriers",
            "other_inline_asm", "placeholder_name_uses", "field_xxx_uses", "asm_symbol_labels"]
    per = {}
    total = {k: 0 for k in keys}
    for name in sorted(set(folders) | set(src_stats)):
        d = {k: folders[name].get(k, 0) for k in keys[:8]}
        d.update({k: src_stats[name].get(k, 0) for k in keys[8:]})
        for k in keys:
            total[k] += d[k]
        per[name] = d
    for d in list(per.values()) + [total]:
        d["c_bytes_percent"] = round(pct(d["c_bytes"], d["c_bytes"] + d["asm_bytes"]), 2)
        d["c_funcs_percent"] = round(pct(d["c_funcs"], d["c_funcs"] + d["asm_funcs"]), 2)
    total["placeholder_names_distinct"] = ph_distinct
    total["field_xxx_names_distinct"] = field_distinct
    total["functions_in_layout"] = len(starts)
    return {"total": total, "folders": per}


def badge(total):
    p = total["c_bytes_percent"]
    color = ("brightgreen" if p >= 95 else "green" if p >= 80 else "yellow" if p >= 50
             else "orange" if p >= 25 else "red")
    return {"schemaVersion": 1, "label": "decompiled", "message": f"{p:.1f}%", "color": color}


def print_table(data):
    hdr = (f"{'folder':<12}{'C bytes':>10}{'.s bytes':>10}{'C %':>8}{'C fn':>7}{'.s fn':>7}"
           f"{'named':>7}{'pins':>6}{'empty':>6}{'asm':>5}{'ph':>7}{'field':>7}")
    print(hdr)
    print("-" * len(hdr))
    rows = list(data["folders"].items()) + [("TOTAL", data["total"])]
    for name, d in rows:
        if name == "TOTAL":
            print("-" * len(hdr))
        print(f"{name:<12}{d['c_bytes']:>10}{d['asm_bytes']:>10}{d['c_bytes_percent']:>7.2f}%"
              f"{d['c_funcs']:>7}{d['asm_funcs']:>7}{d['named_funcs']:>7}{d['register_pins']:>6}"
              f"{d['empty_asm_barriers']:>6}{d['other_inline_asm']:>5}"
              f"{d['placeholder_name_uses']:>7}{d['field_xxx_uses']:>7}")
    t = data["total"]
    nf = t["c_funcs"] + t["asm_funcs"]
    print()
    print(f"Code built from C/C++:  {t['c_bytes_percent']:.2f}% of bytes "
          f"({t['c_bytes']} / {t['c_bytes'] + t['asm_bytes']}), "
          f"{t['c_funcs']} / {nf} functions ({t['c_funcs_percent']:.2f}%)")
    print(f"Code still in .s files: {t['asm_bytes']} bytes, {t['asm_funcs']} functions, "
          f"{t['asm_files']} files")
    print(f"Functions with a real name: {t['named_funcs']} / {nf} ({pct(t['named_funcs'], nf):.2f}%)")
    print(f"Register pins: {t['register_pins']}   empty asm barriers: {t['empty_asm_barriers']}   "
          f"other inline asm: {t['other_inline_asm']}")
    print(f"asm(\"symbol\") labels on declarations (not inline code): {t['asm_symbol_labels']}")
    print(f"Placeholder names in src: {t['placeholder_names_distinct']} distinct "
          f"({t['placeholder_name_uses']} uses)   field_XXX: {t['field_xxx_names_distinct']} "
          f"distinct ({t['field_xxx_uses']} uses)")
    print("Columns: named = functions with a non-placeholder name in functions.tsv; "
          "ph/field = uses in source.")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--json", action="store_true", help="print JSON instead of a table")
    ap.add_argument("--badge", metavar="OUT", help="write a shields.io endpoint JSON file")
    args = ap.parse_args()
    data = collect()
    if args.badge:
        with open(args.badge, "w") as f:
            json.dump(badge(data["total"]), f)
            f.write("\n")
    if args.json:
        json.dump(data, sys.stdout, indent=2)
        print()
    else:
        print_table(data)
    return 0


if __name__ == "__main__":
    sys.exit(main())
