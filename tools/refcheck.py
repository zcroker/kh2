#!/usr/bin/env python3
"""Check which address references survive a shift (make shift-test).

BASE is a link where nothing moved, GROWN a link of the same objects where some sections moved
(link-sections --ordered --grow). For every placed section in both, each reference is decoded in
both images and resolved to (output section, offset):
  jal, j        the 26-bit target
  lui-pair      lui + the next load/store/addiu/ori with the same register (up to 9 words later)
  data words    a word in a data section that points into a placed code or data section in BASE
A reference is broken when GROWN points somewhere else than BASE: "stale" (the same number, so a
hardcoded address or a name the link does not move) or "wrong" (it moved, but not by the right
amount, for example alignment padding). Data words are not checked against relocations, so a plain
number that happens to look like an address counts as stale.

Usage: refcheck.py BASE.elf GROWN.elf [--ld SCRIPT] [--list OUT.tsv] [--top N]
--ld maps output sections to objects (the KEEP(obj(...)) lines) for the per-object list.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import re
import struct

PLACED_RE = re.compile(r"\.kh2(unit|cxx|data)_[0-9a-f]{8}(_(?!bss|sbss)\w+)?")
CODE_RE = re.compile(r"\.kh2(unit|cxx)_[0-9a-f]{8}")
# lui pair partners: addiu, ori and loads/stores (lb lh lw lbu lhu lwu sb sh sw ld sd lwc1 swc1 lq sq)
PAIR_OPS = {0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x39, 0x37, 0x3F, 0x1E, 0x1F}
LO_ADDR, HI_ADDR = 0x100000, 0x1F20000


def load(path: str):
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, shstr = struct.unpack_from("<HH", d, 0x30)
    hdrs = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
    strtab = hdrs[shstr][4]
    secs = {}
    for h in hdrs:
        name = d[strtab + h[0]: d.index(b"\0", strtab + h[0])].decode()
        if h[2] & 2 and h[5] and name.startswith((".kh2", ".ctors", ".dtors", ".cxx")):
            secs[name] = (h[3], h[3] + h[5], h[4], h[1])  # start, end, file offset, type
    order = sorted((v[0], v[1], k) for k, v in secs.items())
    starts = [x[0] for x in order]

    def where(a: int):
        i = bisect.bisect_right(starts, a) - 1
        for j in range(i, max(i - 4, -1), -1):  # nested sections: innermost first
            if order[j][0] <= a < order[j][1]:
                return order[j][2], a - order[j][0]
        return "ABS", a

    return d, secs, where


def section_objects(script: str) -> dict[str, str]:
    out, cur = {}, None
    for line in open(script):
        m = re.match(r"\s*(\.kh2\w+)\s.*:\s*\{", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"\s*KEEP\(([^*(][^(]*)\(", line)
        if cur and m and cur not in out:
            out[cur] = m.group(1)
    return out


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("base")
    ap.add_argument("grown")
    ap.add_argument("--ld", help="linker script of the grown link (section -> object)")
    ap.add_argument("--list", help="write every broken reference to this TSV")
    ap.add_argument("--top", type=int, default=15, help="objects to print")
    args = ap.parse_args()

    bd, bsecs, wb = load(args.base)
    gd, gsecs, wg = load(args.grown)
    objs = section_objects(args.ld) if args.ld else {}
    total, broken, per_obj, rows = collections.Counter(), collections.Counter(), collections.Counter(), []
    moved = sum(1 for n, v in bsecs.items() if n in gsecs and gsecs[n][0] != v[0])

    def check(kind: str, ab: int, ag: int, sec: str, off: int) -> None:
        if not LO_ADDR <= ab < HI_ADDR:
            return
        x, y = wb(ab), wg(ag)
        total[kind] += 1
        if x != y:
            tag = "stale" if ab == ag else "wrong"
            broken[(kind, tag)] += 1
            obj = objs.get(sec, sec)
            per_obj[obj] += 1
            rows.append((kind, tag, obj, sec, off, ab, ag, x[0], x[1]))

    for name, (a0, a1, fo, ty) in sorted(bsecs.items()):
        if name not in gsecs or ty == 8 or not PLACED_RE.fullmatch(name):
            continue
        go = gsecs[name][2]
        n = min(a1 - a0, gsecs[name][1] - gsecs[name][0])
        db, dg = bd[fo:fo + n], gd[go:go + n]
        if CODE_RE.fullmatch(name):
            for off in range(0, n - 3, 4):
                w, = struct.unpack_from("<I", db, off)
                v, = struct.unpack_from("<I", dg, off)
                op = w >> 26
                if op in (2, 3) and v >> 26 == op:
                    check("jal" if op == 3 else "j", ((a0 + off) & 0xF0000000) | (w & 0x3FFFFFF) << 2,
                          ((gsecs[name][0] + off) & 0xF0000000) | (v & 0x3FFFFFF) << 2, name, off)
                elif op == 0x0F:
                    rt = (w >> 16) & 31
                    for k in range(1, 10):
                        if off + 4 * k + 4 > n:
                            break
                        w2, = struct.unpack_from("<I", db, off + 4 * k)
                        v2, = struct.unpack_from("<I", dg, off + 4 * k)
                        if (w2 >> 21) & 31 == rt and w2 >> 26 in PAIR_OPS:
                            def full(h, lo, o):
                                return (h << 16) + (lo if o == 0x0D else lo - 0x10000 if lo & 0x8000 else lo)
                            check("lui-pair", full(w & 0xFFFF, w2 & 0xFFFF, w2 >> 26),
                                  full(v & 0xFFFF, v2 & 0xFFFF, v2 >> 26), name, off)
                            break
        elif a0 % 4 == 0:
            for off in range(0, n - 3, 4):
                w, = struct.unpack_from("<I", db, off)
                v, = struct.unpack_from("<I", dg, off)
                t = wb(w)[0]
                if CODE_RE.fullmatch(t):
                    check("data->code", w, v, name, off)
                elif PLACED_RE.fullmatch(t):
                    check("data->data", w, v, name, off)

    print(f"sections moved: {moved} of {len(bsecs)}")
    print(f"{'kind':12} {'refs':>7} {'stale':>7} {'wrong':>7}")
    for kind in ("jal", "j", "lui-pair", "data->code", "data->data"):
        print(f"{kind:12} {total[kind]:7d} {broken[(kind, 'stale')]:7d} {broken[(kind, 'wrong')]:7d}")
    print(f"broken: {sum(broken.values())} in {len(per_obj)} objects; top {args.top}:")
    for obj, c in per_obj.most_common(args.top):
        print(f"  {c:6d}  {obj}")
    if args.list:
        with open(args.list, "w") as f:
            f.write("kind\tstatus\tobject\tsection\toffset\tbase_target\tgrown_target\ttarget_section\ttarget_offset\n")
            for kind, tag, obj, sec, off, ab, ag, ts, to in rows:
                f.write(f"{kind}\t{tag}\t{obj}\t{sec}\t0x{off:x}\t0x{ab:08x}\t0x{ag:08x}\t{ts}\t0x{to:x}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
