#!/usr/bin/env python3
"""Check which address references survive a shift (make shift-test).

BASE is a link where nothing moved, GROWN a link of the same objects where some sections moved
(link-sections --ordered --grow). Every object is relocatable, so the default mode decides by the
objects' relocations (the grown link's -Map file says where each input section went):

  relocated   the object has a relocation there (R_MIPS_26/32/HI16/LO16/...). It must resolve to the
              same (output section, offset) in both links; if not it is "reloc-broken" (should be 0).
              HI16 is paired with the next LO16 of the same symbol in its input section (MIPS ABI),
              so a lui in a branch-likely delay slot is never paired with the wrong load/store.
  hardcoded   no relocation, but the value is an address that the shift moved:
                jal, j     in a .text input section, the 26-bit target
                lui-pair   lui + the next addiu or load/store on the same register (up to 9 words);
                           lui + ori is a number (gcc never builds an address with ori), e.g. the
                           VU clip mask 0x0028514a
                text->code a word in a .text input section that is the start of a function of BASE
                           (SPECIAL opcode range, so a data word: the hand-written libkernl patch tables)
                data       a word in a non-.text input section that equals a symbol address of BASE
                           (4-aligned if it points into code)
  Targets in .kh2bss (the game's .bss, one moving block) count as lui->bss / data->bss; .ctors/.dtors
  are scanned as data; an address just past a section (_gp, _fbss, _end) counts as that section.
  numbers     no relocation and not address-like by the rules above (short pairs, GS packets,
              microcode, strings, constants): counted, not listed.

Before the references, it prints how far the sections moved and checks that each one still starts
at its retail address modulo its alignment (section_align.tsv or the objects', whichever is larger).

--values: the old value heuristic (no relocations; lui pairs by decoding, every data word that
points into a placed section; data words that look like addresses count as stale).

Usage: refcheck.py BASE.elf GROWN.elf [--map GROWN.map] [--list OUT.tsv] [--top N] [--values --ld SCRIPT]
"""
from __future__ import annotations

import argparse
import bisect
import collections
import re
import struct
import sys
from pathlib import Path

PLACED_RE = re.compile(r"\.kh2(unit|cxx|data)_[0-9a-f]{8}(_(?!bss|sbss)\w+)?")
CODE_RE = re.compile(r"\.kh2(unit|cxx)_[0-9a-f]{8}")
# lui pair partners: addiu, ori and loads/stores (lb lh lw lbu lhu lwu sb sh sw ld sd lwc1 swc1 lq sq)
PAIR_OPS = {0x09, 0x0D, 0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x39, 0x37, 0x3F, 0x1E, 0x1F}
LO_ADDR, HI_ADDR = 0x100000, 0x1F20000
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6
KINDS = ("jal", "j", "lui-pair", "lui->bss", "text->code", "data->code", "data->data", "data->bss")
# .kh2bss: the game's .bss as one NOLOAD block (link-sections); .ctors/.dtors: the constructor tables.
BSS_SEC, TABLE_SECS = ".kh2bss", (".ctors", ".dtors")


def elf_headers(d: bytes):
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, shstr = struct.unpack_from("<HH", d, 0x30)
    hdrs = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
    strtab = hdrs[shstr][4]
    names = [d[strtab + h[0]: d.index(b"\0", strtab + h[0])].decode() for h in hdrs]
    return hdrs, names


def load(path: str):
    d = open(path, "rb").read()
    hdrs, names = elf_headers(d)
    secs, funcs, syms = {}, set(), set()
    for h, name in zip(hdrs, names):
        if h[2] & 2 and h[5] and name.startswith((".kh2", ".ctors", ".dtors", ".cxx")):
            secs[name] = (h[3], h[3] + h[5], h[4], h[1])  # start, end, file offset, type
        if h[1] == 2:  # SHT_SYMTAB
            for o in range(h[4], h[4] + h[5], 16):
                _, value, _, info, _, shndx = struct.unpack_from("<IIIBBH", d, o)
                if shndx and info & 15 in (0, 1, 2):  # notype, object, func
                    syms.add(value)
                    if info & 15 == 2:
                        funcs.add(value)
    order = sorted((v[0], v[1], k) for k, v in secs.items())
    starts = [x[0] for x in order]
    big = [x for x in order if x[1] - x[0] >= 0x100000]

    def where(a: int):
        i = bisect.bisect_right(starts, a) - 1
        for j in range(i, max(i - 4, -1), -1):  # nested sections: innermost first
            if order[j][0] <= a < order[j][1]:
                return order[j][2], a - order[j][0]
        for s0, s1, name in big:  # .kh2bss holds the function path's .cxx_* sections (fixed addresses)
            if s0 <= a <= s1:  # (a == s1: _end)
                return name, a - s0
        if i >= 0 and a < order[i][1] + 0x80:
            # Just past a section: _gp/_fbss after .dtors, _end at the end of .kh2bss.
            return order[i][2], a - order[i][0]
        return "ABS", a

    return d, secs, where, funcs, syms


def object_relocs(path: str, cache: dict) -> dict:
    """{input section name: {offset: (type, symbol index)}} of a relocatable object."""
    if path in cache:
        return cache[path]
    d = open(path, "rb").read()
    hdrs, names = elf_headers(d)
    out: dict = {}
    for h in hdrs:
        if h[1] not in (4, 9):  # SHT_RELA, SHT_REL
            continue
        ent = 12 if h[1] == 4 else 8
        tgt = out.setdefault(names[h[7]], {})
        for o in range(h[4], h[4] + h[5], ent):
            off, info = struct.unpack_from("<II", d, o)
            tgt[off] = (info & 0xFF, info >> 8)
    cache[path] = out
    return out


def parse_map(path: str):
    """[(output section, input section, object, address, size)] from an ld -Map file."""
    out, cur, pend = [], None, None
    for line in open(path):
        if line and not line[0].isspace():
            cur = line.split()[0]
            pend = None
            continue
        t = line.split()
        if line.startswith(" ") and not line.startswith("  ") and len(t) == 1 and "(" not in t[0]:
            pend = t[0]  # long input section name; address, size and file on the next line
            continue
        if pend and len(t) == 3 and t[0].startswith("0x"):
            t = [pend] + t
        pend = None
        if (line.startswith(" ") and len(t) == 4 and t[1].startswith("0x") and t[2].startswith("0x")
                and not t[0].startswith("*") and t[3].endswith(".o")):
            out.append((cur, t[0], t[3], int(t[1], 16), int(t[2], 16)))
    return out


def lui_full(h: int, lo: int, op: int) -> int:
    return (h << 16) + (lo if op == 0x0D else lo - 0x10000 if lo & 0x8000 else lo)


def run_values(args, bd, bsecs, wb, gd, gsecs, wg):
    """The old value heuristic (no relocations)."""
    objs = section_objects(args.ld) if args.ld else {}
    total, broken, per_obj, rows = collections.Counter(), collections.Counter(), collections.Counter(), []

    def check(kind, ab, ag, sec, off):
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
                            check("lui-pair", lui_full(w & 0xFFFF, w2 & 0xFFFF, w2 >> 26),
                                  lui_full(v & 0xFFFF, v2 & 0xFFFF, v2 >> 26), name, off)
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

    print(f"{'kind':12} {'refs':>7} {'stale':>7} {'wrong':>7}")
    for kind in KINDS:
        print(f"{kind:12} {total[kind]:7d} {broken[(kind, 'stale')]:7d} {broken[(kind, 'wrong')]:7d}")
    print(f"broken: {sum(broken.values())} in {len(per_obj)} objects; top {args.top}:")
    for obj, c in per_obj.most_common(args.top):
        print(f"  {c:6d}  {obj}")
    if args.list:
        with open(args.list, "w") as f:
            f.write("kind\tstatus\tobject\tsection\toffset\tbase_target\tgrown_target\ttarget_section\ttarget_offset\n")
            for kind, tag, obj, sec, off, ab, ag, ts, to in rows:
                f.write(f"{kind}\t{tag}\t{obj}\t{sec}\t0x{off:x}\t0x{ab:08x}\t0x{ag:08x}\t{ts}\t0x{to:x}\n")


def run_relocs(args, bd, bsecs, wb, bfuncs, bsyms, gd, gsecs, wg):
    reloc_n, hard, numbers, per_obj = (collections.Counter() for _ in range(4))
    rows = []
    cache: dict = {}
    targets, cands, maybe = set(), [], []  # addresses some relocation points to; data words to decide at the end
    for outsec, insec, obj, gaddr, size in parse_map(args.map):
        if (outsec not in bsecs or outsec not in gsecs or bsecs[outsec][3] == 8
                or not (PLACED_RE.fullmatch(outsec) or outsec in TABLE_SECS) or size < 4):
            continue
        b0, g0 = bsecs[outsec][0], gsecs[outsec][0]
        o0 = gaddr - g0  # input section offset inside the output section (grown link)
        n = min(size, bsecs[outsec][1] - b0 - o0)
        boff, goff = bsecs[outsec][2] + o0, gsecs[outsec][2] + o0
        rel = object_relocs(obj, cache).get(insec, {})
        bw = lambda o: struct.unpack_from("<I", bd, boff + o)[0]
        gw = lambda o: struct.unpack_from("<I", gd, goff + o)[0]
        hi_lo = sorted(o for o, (t, _) in rel.items() if t == R_MIPS_LO16)

        def note(kind, tag, o, ab, ag):
            x, y = wb(ab), wg(ag)
            if x[0] == BSS_SEC and kind in ("lui-pair", "data->data"):
                kind = "lui->bss" if kind == "lui-pair" else "data->bss"
            if tag == "reloc":
                targets.add(ab)
                if x == y:
                    return
            tag = "reloc-broken" if tag == "reloc" else tag
            hard[(kind, tag)] += 1
            per_obj[obj] += 1
            rows.append((kind, tag, obj, outsec, o0 + o, ab, ag, x[0], x[1]))

        is_text = insec.startswith(".text") and (b0 + o0) % 4 == 0
        start = (-(b0 + o0)) % 4
        for o in range(start, n - 3, 4):
            w = bw(o)
            r = rel.get(o)
            if r:
                t, sym = r
                reloc_n[t] += 1
                if t == R_MIPS_26:
                    op = w >> 26
                    note("jal" if op == 3 else "j", "reloc", o, ((b0 + o0 + o) & 0xF0000000) | (w & 0x3FFFFFF) << 2,
                         ((g0 + o0 + o) & 0xF0000000) | (gw(o) & 0x3FFFFFF) << 2)
                elif t == R_MIPS_32:
                    note("data->code" if CODE_RE.fullmatch(wb(w)[0]) else "data->data", "reloc", o, w, gw(o))
                elif t == R_MIPS_HI16:
                    i = bisect.bisect_right(hi_lo, o)
                    lo = next((x for x in hi_lo[i:] if rel[x][1] == sym), None)
                    if lo is not None and lo + 4 <= n:
                        w2, v2 = bw(lo), gw(lo)
                        note("lui-pair", "reloc", o, lui_full(w & 0xFFFF, w2 & 0xFFFF, w2 >> 26),
                             lui_full(gw(o) & 0xFFFF, v2 & 0xFFFF, v2 >> 26))
                continue
            if is_text:
                op = w >> 26
                if (op == 0 and LO_ADDR <= w < HI_ADDR and w % 4 == 0 and w in bfuncs
                        and not ((w & 0x3F) in (0, 2, 3) and (w >> 21) & 31 == 0)):
                    # a data word inside a code section (hand-written .s blobs, e.g. the libkernl
                    # kernel-patch (syscall, handler) tables): the start of a function and not a
                    # shift instruction (sll/srl/sra with rs = 0 are real code), so an address
                    ag = gw(o)
                    if wb(w) != wg(ag):
                        note("text->code", "hardcoded", o, w, ag)
                    else:
                        numbers["text->code"] += 1
                    continue
                if op in (2, 3):
                    ab = ((b0 + o0 + o) & 0xF0000000) | (w & 0x3FFFFFF) << 2
                    if LO_ADDR <= ab < HI_ADDR:
                        ag = ((g0 + o0 + o) & 0xF0000000) | (gw(o) & 0x3FFFFFF) << 2
                        if wb(ab) != wg(ag):
                            note("jal" if op == 3 else "j", "hardcoded", o, ab, ag)
                        else:
                            numbers["jal" if op == 3 else "j"] += 1
                elif op == 0x0F:
                    rt = (w >> 16) & 31
                    for k in range(1, 10):
                        p = o + 4 * k
                        if p + 4 > n:
                            break
                        w2 = bw(p)
                        if (w2 >> 21) & 31 == rt and w2 >> 26 in PAIR_OPS:
                            if p in rel or w2 >> 26 == 0x0D:  # %lo of something else / ori = number
                                numbers["lui-pair"] += 1
                                break
                            ab = lui_full(w & 0xFFFF, w2 & 0xFFFF, w2 >> 26)
                            ag = lui_full(gw(o) & 0xFFFF, gw(p) & 0xFFFF, w2 >> 26)
                            if LO_ADDR <= ab < HI_ADDR and wb(ab) != wg(ag):
                                note("lui-pair", "hardcoded", o, ab, ag)
                            else:
                                numbers["lui-pair"] += 1
                            break
            elif (b0 + o0 + o) % 4 == 0 and LO_ADDR <= w < HI_ADDR:
                t = wb(w)[0]
                code = bool(CODE_RE.fullmatch(t))
                if not (code or PLACED_RE.fullmatch(t) or t in TABLE_SECS or t == BSS_SEC) or wb(w) == wg(gw(o)):
                    continue
                cands.append((code, obj, outsec, o0 + o, w, gw(o)))

    # A data word without a relocation is an address when it is one some relocation also points to,
    # or the start of a function (4-aligned for code).
    for code, obj, outsec, off, w, v in cands:
        kind = "data->code" if code else "data->bss" if wb(w)[0] == BSS_SEC else "data->data"
        if (w in targets or w in bfuncs) and (not code or w % 4 == 0):
            x = wb(w)
            hard[(kind, "hardcoded")] += 1
            per_obj[obj] += 1
            rows.append((kind, "hardcoded", obj, outsec, off, w, v, x[0], x[1]))
        elif w in bsyms and (not code or w % 4 == 0):
            x = wb(w)
            maybe.append((kind, "maybe", obj, outsec, off, w, v, x[0], x[1]))
        else:
            numbers[kind] += 1

    tot = sum(reloc_n.values())
    print(f"relocations checked: {tot} (R_MIPS_26 {reloc_n[R_MIPS_26]}, 32 {reloc_n[R_MIPS_32]}, "
          f"HI16 {reloc_n[R_MIPS_HI16]}, LO16 {reloc_n[R_MIPS_LO16]}, other {tot - sum(reloc_n[t] for t in (2, 4, 5, 6))})")
    nmaybe = collections.Counter(r[0] for r in maybe)
    print(f"{'kind':12} {'hardcoded':>9} {'reloc-broken':>12} {'maybe':>6} {'numbers':>8}")
    for kind in KINDS:
        print(f"{kind:12} {hard[(kind, 'hardcoded')]:9d} {hard[(kind, 'reloc-broken')]:12d} {nmaybe[kind]:6d} {numbers[kind]:8d}")
    nh = sum(v for (k, t), v in hard.items() if t == "hardcoded")
    print(f"broken: {nh} hardcoded + {sum(hard.values()) - nh} reloc-broken in {len(per_obj)} objects; top {args.top}:")
    for obj, c in per_obj.most_common(args.top):
        print(f"  {c:6d}  {obj}")
    if args.list:
        write_list(args.list, rows)
        if maybe:
            write_list(re.sub(r"(\.tsv)?$", "_maybe.tsv", args.list, count=1), maybe)


def write_list(path: str, rows: list) -> None:
    with open(path, "w") as f:
        f.write("kind\tstatus\tobject\tsection\toffset\tbase_target\tgrown_target\ttarget_section\ttarget_offset\n")
        for kind, tag, obj, sec, off, ab, ag, ts, to in sorted(rows, key=lambda r: (r[2], r[3], r[4])):
            f.write(f"{kind}\t{tag}\t{obj}\t{sec}\t0x{off:x}\t0x{ab:08x}\t0x{ag:08x}\t{ts}\t0x{to:x}\n")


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


def check_alignment(base: str, bsecs: dict, gsecs: dict) -> None:
    """Every section must start at its retail address modulo its alignment (section_align.tsv, or the
    objects' alignment in BASE if larger): print the shifts and the sections that broke that."""
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from section_align import load_table
    table = load_table()
    d = open(base, "rb").read()
    hdrs, names = elf_headers(d)
    obj_align = {n: max(h[8], 1) for h, n in zip(hdrs, names)}
    shifts, bad = collections.Counter(), []
    for n, v in bsecs.items():
        if n not in gsecs:
            continue
        delta = gsecs[n][0] - v[0]
        shifts[delta] += 1
        a = max(table.get(n, 1), obj_align.get(n, 1))
        if delta % a:
            bad.append(f"{n} (align {a}, moved {delta:+d})")
    print("moved by: " + ", ".join(f"{k:+d}: {v}" for k, v in sorted(shifts.items())))
    print(f"alignment: {len(bad)} sections off their retail phase" + (": " + ", ".join(bad[:8]) if bad else ""))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("base")
    ap.add_argument("grown")
    ap.add_argument("--map", help="ld -Map file of the grown link (needed unless --values)")
    ap.add_argument("--values", action="store_true", help="old value heuristic instead of relocations")
    ap.add_argument("--ld", help="--values: linker script of the grown link (section -> object)")
    ap.add_argument("--list", help="write every broken reference to this TSV")
    ap.add_argument("--top", type=int, default=15, help="objects to print")
    args = ap.parse_args()

    bd, bsecs, wb, bfuncs, bsyms = load(args.base)
    gd, gsecs, wg, _, _ = load(args.grown)
    moved = sum(1 for n, v in bsecs.items() if n in gsecs and gsecs[n][0] != v[0])
    print(f"sections moved: {moved} of {len(bsecs)}")
    check_alignment(args.base, bsecs, gsecs)
    if args.values or not args.map:
        run_values(args, bd, bsecs, wb, gd, gsecs, wg)
    else:
        run_relocs(args, bd, bsecs, wb, bfuncs, bsyms, gd, gsecs, wg)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
