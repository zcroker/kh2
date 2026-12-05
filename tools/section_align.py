#!/usr/bin/env python3
"""Record the alignment of every placed section (notes/shiftable.md, step 8).

`scan` reads the full link (out/linked.tmp.elf, every section at its retail address) and writes
section_align.tsv: one row per placed output section (.kh2unit_*, .kh2unit_*_<sec>, .kh2data_*,
.kh2cxx_*) and one for the .bss block (.kh2bss), with the alignment it needs and why. Evidence:

  obj=N      the largest alignment of the section's input sections (the objects say so; gcc aligns
             functions to 8, a `.align` or `__attribute__((aligned))` says more)
  lq=16      an lq/sq/lqc2/sqc2 in the code reads or writes a constant address inside the section
             (lui + addiu/load/store on one register, also through a move; a lui in the delay slot of
             a branch-likely does not count on the fall-through path); the EE ignores the low 4
             address bits of a quadword access, so a misaligned target silently reads the wrong bytes
  ld=8       an ld/sd on a constant address inside the section (address error when misaligned)
  dma=16     a constant address passed to sceDmaSend/sceDma*/addRefPacket*/...Kick (DMA moves qwords)
  vu=16      a VU microcode program (an LMA in src/elf/elf_sections.s .DVP.ovlytab), sent by DMA
  agg=8      a data object of 8 bytes or more at an 8-aligned address: ee-gcc 3.2 aligns every
             array/struct of 8 bytes or more to 8, so the original data objects were placed so
  cache=64   a data object of 64 bytes or more at a 64-aligned address: the EE cache line. Buffers
             handed to the IOP or to DMA must be cache-line aligned (libpad2's scePad2CreateSocket
             refuses a buffer that is not 64-aligned: pad_ports, 2026-12-05 emulator test), and
             ee-gcc never aligns to 64 by itself, so such an object was most likely aligned on purpose
             (if not, keeping it costs at most 60 bytes of padding in a grown build)
  bss=128    .bss starts on a 128-byte boundary in the retail ELF (crt0 clears it by qwords)

Only targets that are aligned at their retail address count (the scan does not follow branches, so a
register can hold a stale value; a misaligned target is such a false hit).

The ordered link (build_elf.py link-sections --ordered) keeps each section's start at the same
address modulo its alignment as in retail (phase = retail address % align): a section whose range
starts with alignment padding (a unit range that begins 4 bytes before its 8-aligned function) keeps
that padding, and nothing inside the section moves relative to its start. A grow of less than the
alignment is absorbed by padding before the next section that needs it, as the original linker did.
link-sections uses max(table, the objects' alignment of the last full link), so an object that gains
a `.align` is honoured before the table is rescanned.

Usage: section_align.py scan [--elf out/linked.tmp.elf] [--out section_align.tsv]
"""
from __future__ import annotations

import argparse
import bisect
import collections
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TABLE = ROOT / "section_align.tsv"
DVP_SECTIONS_S = ROOT / "src/elf/elf_sections.s"
BSS_START, BSS_END, BSS_ALIGN = 0x0037A880, 0x01E4C868, 0x80
DMA_CALL_RE = re.compile(r"addRefPacket|sceDma|Dma.*Send|Kick", re.I)
QWORD_OPS = {0x1E: "lq", 0x1F: "sq", 0x36: "lqc2", 0x3E: "sqc2"}
DWORD_OPS = {0x37: "ld", 0x3F: "sd"}
# I-type opcodes that do not write rt: stores, branches, cache/pref.
NO_RT_WRITE = {0x28, 0x29, 0x2B, 0x2A, 0x2E, 0x2C, 0x2D, 0x3F, 0x1F, 0x39, 0x3E, 0x3D,
               1, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17, 0x2F, 0x33, 0x10, 0x11, 0x12, 0x13}


def load_table(path: Path = TABLE) -> dict[str, int]:
    """section name -> alignment (empty if the table is missing)."""
    out: dict[str, int] = {}
    if not path.exists():
        return out
    for line in path.read_text().splitlines():
        if not line or line.startswith("#") or line.startswith("section\t"):
            continue
        f = line.split("\t")
        out[f[0]] = int(f[2])
    return out


class Elf:
    def __init__(self, path: Path):
        d = self.d = path.read_bytes()
        shoff, = struct.unpack_from("<I", d, 0x20)
        shnum, shstrndx = struct.unpack_from("<HH", d, 0x30)
        self.sh = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
        so = self.sh[shstrndx][4]
        self.names = [d[so + h[0]:d.index(b"\0", so + h[0])].decode() for h in self.sh]
        self.funcs: dict[int, str] = {}
        self.objects: list[tuple[int, int]] = []
        for i, h in enumerate(self.sh):
            if h[1] != 2:
                continue
            st = self.sh[h[6]][4]
            for k in range(h[5] // 16):
                nm, val, size, info, _o, shx = struct.unpack_from("<IIIBBH", d, h[4] + k * 16)
                if not size:
                    continue
                if info & 0xF == 2:
                    self.funcs.setdefault(val, d[st + nm:d.index(b"\0", st + nm)].decode())
                elif info & 0xF == 1:
                    self.objects.append((val, size))


def scan_code(elf: Elf) -> dict[int, set[tuple[int, str]]]:
    """Constant addresses used by quadword/doubleword accesses and DMA calls -> {(align, kind@pc)}."""
    d = elf.d
    need: dict[int, set[tuple[int, str]]] = collections.defaultdict(set)

    def step(regs: dict[int, int], w: int) -> bool:
        """Apply one address-building instruction to regs; True if it was one."""
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        imm = w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F:
            regs[rt] = imm << 16
        elif op in (0x09, 0x19) and rs in regs:
            regs[rt] = (regs[rs] + simm) & 0xFFFFFFFF
        elif op == 0 and (w & 0x3F) in (0x21, 0x2D, 0x25) and rt == 0 and rs in regs:
            regs[(w >> 11) & 31] = regs[rs]
        else:
            return False
        return True

    for i, h in enumerate(elf.sh):
        name = elf.names[i]
        if h[1] != 1 or not h[2] & 4 or not name.startswith(".kh2"):
            continue
        base, off, size = h[3], h[4], h[5]
        regs: dict[int, int] = {}
        likely_slot = False
        for k in range(size // 4):
            pc = base + 4 * k
            if pc in elf.funcs:
                regs = {}
            w, = struct.unpack_from("<I", d, off + 4 * k)
            op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
            imm = w & 0xFFFF
            simm = imm - 0x10000 if imm & 0x8000 else imm
            if likely_slot:  # delay slot of a branch-likely: on the fall-through path it never ran
                likely_slot = False
                if (w >> 26) == 0x0F or (w >> 26) in (0x09, 0x19):
                    regs.pop((w >> 16) & 31, None)
                    continue
            likely_slot = op in (0x14, 0x15, 0x16, 0x17) or (op == 1 and rt in (2, 3, 0x12, 0x13))
            if step(regs, w):
                continue
            if (op in QWORD_OPS or op in DWORD_OPS) and rs in regs:
                kind = QWORD_OPS.get(op) or DWORD_OPS[op]
                need[(regs[rs] + simm) & 0xFFFFFFFF].add((16 if op in QWORD_OPS else 8, f"{kind}@{pc:x}"))
                if op in (0x1E, 0x36, 0x37):
                    regs.pop(rt, None)
                continue
            if op == 3:  # jal: the delay slot runs first
                fn = elf.funcs.get((pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2), "")
                if DMA_CALL_RE.search(fn) and 4 * k + 4 < size:
                    r2 = dict(regs)
                    step(r2, struct.unpack_from("<I", d, off + 4 * k + 4)[0])
                    for r in (4, 5, 6, 7):
                        if r in r2:
                            need[r2[r]].add((16, f"dma@{pc:x}"))
                continue
            if op == 2 or (op == 0 and (w & 0x3F) in (8, 9)):
                regs = {}
            elif op in (0, 0x1C):
                regs.pop(rd, None)
            elif op not in NO_RT_WRITE:
                regs.pop(rt, None)
    return need


def vu_programs() -> list[int]:
    """Symbols that the .DVP.ovlytab LMAs are relative to (the VU microcode packets)."""
    if not DVP_SECTIONS_S.exists():
        return []
    return sorted({int(m, 16) for m in re.findall(r"\bD_([0-9a-f]{8}) \+", DVP_SECTIONS_S.read_text())})


def pow2_of(a: int, cap: int = 128) -> int:
    return min(a & -a, cap) if a else cap


def scan(elf_path: Path, out: Path) -> int:
    elf = Elf(elf_path)
    secs = []  # (addr, end, name, obj_align, retail_bss)
    for i, h in enumerate(elf.sh):
        name = elf.names[i]
        if not h[2] & 2 or not h[5]:
            continue
        if re.match(r"\.kh2(unit|data|cxx)_[0-9a-f]{8}", name) or name == ".kh2bss":
            secs.append((h[3], h[3] + h[5], name, max(h[8], 1)))
    secs.sort()
    starts = [s[0] for s in secs]
    ev: dict[str, dict[str, list[str]]] = {s[2]: collections.defaultdict(list) for s in secs}
    best: dict[str, int] = {s[2]: s[3] for s in secs}

    def owner(a: int):
        i = bisect.bisect_right(starts, a) - 1
        for j in range(i, max(i - 4, -1), -1):
            if secs[j][0] <= a < secs[j][1]:
                return secs[j]
        return None

    def add(a: int, n: int, kind: str, why: str) -> None:
        if a % n:
            return  # not aligned in retail: a false hit of the scan
        s = owner(a)
        if s is None or (kind != "vu" and re.fullmatch(r"\.kh2(unit|cxx)_[0-9a-f]{8}", s[2])):
            return  # code is never a quadword/DMA target (a number that looks like a code address)
        ev[s[2]][kind].append(why)
        best[s[2]] = max(best[s[2]], n)

    for a, hits in scan_code(elf).items():
        for n, why in hits:
            kind = why.split("@")[0]
            kind = {"sq": "lq", "lqc2": "lq", "sqc2": "lq", "sd": "ld"}.get(kind, kind)
            add(a, n, kind, f"{a:x}")
    for a in vu_programs():
        add(a, 16, "vu", f"{a:x}")
    for a, size in elf.objects:
        if size >= 8 and a % 8 == 0 and not BSS_START <= a < BSS_END:
            s = owner(a)
            if s is not None and s[2].startswith(".kh2data_"):
                add(a, 8, "agg", f"{a:x}")
        if size >= 64 and a % 64 == 0 and not BSS_START <= a < BSS_END:
            add(a, 64, "cache", f"{a:x}")
    for s in secs:
        if s[2] == ".kh2bss":
            ev[s[2]]["bss"].append(f"{s[0]:x}")
            best[s[2]] = max(best[s[2]], BSS_ALIGN)

    lines = [
        "# Alignment of every placed section (tools/section_align.py scan; notes/shiftable.md step 8).\n",
        "# The ordered link (link-sections --ordered) starts each section at its retail address modulo\n",
        "# align (phase = addr % align), so a grow keeps everything inside a section where it was.\n",
        "# Columns: section, retail address, align (the largest need below), retail (largest power of two\n",
        "# dividing the address, max 128), evidence: kind=align and how many hits (first target address).\n",
        "section\taddr\talign\tretail\tevidence\n",
    ]
    kinds = {"cache": 64, "lq": 16, "dma": 16, "vu": 16, "ld": 8, "agg": 8, "bss": BSS_ALIGN}
    counts = collections.Counter()
    for a, _e, name, obj in secs:
        parts = [f"obj={obj}"]
        for k, n in kinds.items():
            hits = sorted(set(ev[name].get(k, [])))
            if hits:
                parts.append(f"{k}={n}({len(hits)}:{hits[0]})")
        if best[name] % pow2_of(a) == 0 and best[name] > pow2_of(a):
            parts.append(f"phase={a % best[name]}")
        lines.append(f"{name}\t{a:08x}\t{best[name]}\t{pow2_of(a)}\t{' '.join(parts)}\n")
        counts[best[name]] += 1
    out.write_text("".join(lines))
    print(f"section_align: {len(secs)} sections -> {out.name}; by align: "
          + ", ".join(f"{k}: {v}" for k, v in sorted(counts.items())))
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("scan")
    p.add_argument("--elf", default=str(ROOT / "out/linked.tmp.elf"))
    p.add_argument("--out", default=str(TABLE))
    a = ap.parse_args()
    return scan(Path(a.elf), Path(a.out))


if __name__ == "__main__":
    sys.exit(main())
