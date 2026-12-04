#!/usr/bin/env python3
"""Pack kh2.elf from the link output and source files alone (no SLPM_666.75 read).

notes/shiftable.md, step 9. Inputs:
  - the linked ELF (ee-ld output, the full link of `make`): every code and data section,
    .ctors/.dtors, .reginfo, .kh2bss (the game's .bss), _gp, the entry point and ELF flags.
  - the assembled src/elf/elf_sections.s: the sections that are not in the link (the DVP overlay
    sections with .DVP.ovlytab/.DVP.ovlystrtab, the empty 'overlay' NOBITS section and
    .mdebug.eabi64). The ovlytab's R_MIPS_32 relocations are resolved here against the linked
    ELF's symbols (they point at the VU microcode in main).

Output layout (the retail one):
  ELF header, 2 program headers, page 0x1000: 'main' (every code/data byte from the lowest linked
  address up to .ctors), .ctors, .dtors; next page: .reginfo (address _gp), .mdebug.eabi64,
  .DVP.ovlytab, .DVP.ovlystrtab, .DVP.overlay..*, .shstrtab, then the section table.
  Section order: overlay, main, .ctors, .dtors, .reginfo, .bss, .mdebug.eabi64, .DVP.*, .shstrtab.
  Program headers: LOAD main..(_gp) with memsz up to the end of .bss; LOAD 'overlay' (no file bytes).

Usage:
  pack_elf.py pack --linked-elf out/pack/linked.elf --sections-obj out/build/src/elf/elf_sections.o --out out/pack/kh2.elf
  pack_elf.py compare A B        (first differences, by section of A)
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

PAGE = 0x1000
SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_NOBITS, SHT_REL = 1, 2, 3, 8, 9
SHF_WRITE, SHF_ALLOC, SHF_EXECINSTR = 1, 2, 4
R_MIPS_32 = 2
SHN_UNDEF, SHN_ABS = 0, 0xFFF1
# Section attributes of the retail container that the link does not give.
MAIN_NAME, MAIN_FLAGS, MAIN_ALIGN = "main", SHF_WRITE | SHF_ALLOC | SHF_EXECINSTR, 0x80
BSS_LINK_NAME, BSS_NAME, BSS_ALIGN = ".kh2bss", ".bss", 0x80
PF_X, PF_W, PF_R = 1, 2, 4


def align(x: int, a: int) -> int:
    return (x + a - 1) // a * a if a > 1 else x


class Sec:
    def __init__(self, idx, name, t, flags, addr, off, size, link, info, al, ent, data):
        self.idx, self.name, self.type, self.flags, self.addr = idx, name, t, flags, addr
        self.offset, self.size, self.link, self.info, self.align, self.entsize = off, size, link, info, al, ent
        self.data = data


class Elf:
    def __init__(self, path: Path):
        self.path = path
        d = self.raw = path.read_bytes()
        if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 1:
            raise SystemExit(f"pack_elf: {path} is not a 32-bit little-endian ELF")
        (self.type, self.machine, self.version, self.entry, self.phoff, self.shoff, self.flags,
         _ehsize, _phentsize, self.phnum, shentsize, shnum, shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", d, 16)
        self.ident = d[:16]
        hdrs = [struct.unpack_from("<10I", d, self.shoff + i * shentsize) for i in range(shnum)]
        strs = hdrs[shstrndx]
        self.sections: list[Sec] = []
        for i, h in enumerate(hdrs):
            name = d[strs[4] + h[0] : d.index(b"\0", strs[4] + h[0])].decode()
            data = b"" if h[1] == SHT_NOBITS else d[h[4] : h[4] + h[5]]
            self.sections.append(Sec(i, name, *h[1:], data))
        self.phdrs = [struct.unpack_from("<8I", d, self.phoff + i * 32) for i in range(self.phnum)]
        self.symbols: list[tuple[str, int, int, int]] = []  # name, value, info, shndx
        sym = next((s for s in self.sections if s.type == SHT_SYMTAB), None)
        if sym is not None:
            st = self.sections[sym.link].data
            for o in range(0, sym.size, 16):
                n, v, _sz, info, _oth, shndx = struct.unpack_from("<IIIBBH", sym.data, o)
                self.symbols.append((st[n : st.index(b"\0", n)].decode(), v, info, shndx))

    def section(self, name: str) -> Sec:
        for s in self.sections:
            if s.name == name:
                return s
        raise SystemExit(f"pack_elf: {self.path}: no section {name}")

    def global_symbols(self) -> dict[str, int]:
        return {n: v for n, v, info, shndx in self.symbols if n and shndx != SHN_UNDEF and (info >> 4) in (1, 2)}


def build_main(link: Elf, start: int, end: int) -> bytes:
    """Every allocated PROGBITS section of the link inside [start, end), in address order. Where two
    sections overlap, the later one wins (a warning if the bytes differ)."""
    img = bytearray(end - start)
    have = bytearray(end - start)
    secs = sorted((s for s in link.sections
                   if s.type == SHT_PROGBITS and s.flags & SHF_ALLOC and s.size and start <= s.addr < end),
                  key=lambda s: (s.addr, s.idx))
    for s in secs:
        if s.addr + s.size > end:
            raise SystemExit(f"pack_elf: {s.name} (0x{s.addr:08x}+0x{s.size:x}) runs past main's end 0x{end:08x}")
        lo, hi = s.addr - start, s.addr - start + s.size
        clash = [i for i in range(lo, hi) if have[i] and img[i] != s.data[i - lo]]
        if clash:
            print(f"pack_elf: WARNING {s.name} at 0x{s.addr:08x} overwrites {len(clash)} different bytes of an "
                  f"earlier section (first 0x{start + clash[0]:08x})")
        img[lo:hi] = s.data
        have[lo:hi] = b"\1" * s.size
    holes = have.count(0)
    if holes:
        print(f"pack_elf: WARNING {holes} bytes of main are in no linked section (zeros)")
    return bytes(img)


def pack(linked: Path, sections_obj: Path, out: Path) -> int:
    link = Elf(linked)
    obj = Elf(sections_obj)
    syms = link.global_symbols()

    ctors, dtors = link.section(".ctors"), link.section(".dtors")
    reginfo, bss = link.section(".reginfo"), link.section(BSS_LINK_NAME)
    gp = syms.get("_gp")
    if gp is None:
        raise SystemExit("pack_elf: the link has no _gp")
    main_start = min(s.addr for s in link.sections
                     if s.type == SHT_PROGBITS and s.flags & SHF_ALLOC and s.size and s.addr < ctors.addr)
    if dtors.addr != ctors.addr + ctors.size or gp != dtors.addr + dtors.size:
        raise SystemExit(f"pack_elf: expected .ctors, .dtors and _gp back to back: .ctors 0x{ctors.addr:08x}+0x{ctors.size:x}, "
                         f".dtors 0x{dtors.addr:08x}+0x{dtors.size:x}, _gp 0x{gp:08x}")
    if struct.unpack_from("<I", reginfo.data, 20)[0] != gp:
        raise SystemExit("pack_elf: .reginfo's gp value is not _gp")
    main = build_main(link, main_start, ctors.addr)

    # Sections from src/elf/elf_sections.s, in file order.
    extra = [s for s in obj.sections if s.name in ("overlay", ".mdebug.eabi64") or s.name.startswith(".DVP.")]
    overlay = next(s for s in extra if s.name == "overlay")
    overlay_vma = obj.global_symbols().get("__kh2_overlay_vma")
    if overlay_vma is None:
        raise SystemExit("pack_elf: elf_sections.o has no __kh2_overlay_vma")
    obj_syms = obj.symbols
    datas = {s.idx: bytearray(s.data) for s in extra}
    for rel in (s for s in obj.sections if s.type == SHT_REL and s.info in datas):
        buf = datas[rel.info]
        for o in range(0, rel.size, 8):
            r_off, r_info = struct.unpack_from("<II", rel.data, o)
            name, value, _info, shndx = obj_syms[r_info >> 8]
            if (r_info & 0xFF) != R_MIPS_32:
                raise SystemExit(f"pack_elf: {rel.name}+0x{r_off:x}: relocation type {r_info & 0xFF} not supported")
            if shndx == SHN_UNDEF:
                if name not in syms:
                    raise SystemExit(f"pack_elf: {rel.name}+0x{r_off:x}: {name} is not in the link")
                value = syms[name]
            elif shndx != SHN_ABS:
                raise SystemExit(f"pack_elf: {rel.name}+0x{r_off:x}: {name} is not an external symbol")
            struct.pack_into("<I", buf, r_off, (struct.unpack_from("<I", buf, r_off)[0] + value) & 0xFFFFFFFF)

    # File layout.
    ehsize, phnum = 0x34, 2
    off_main = align(ehsize + 32 * phnum, PAGE) + main_start % PAGE
    load_size = gp - main_start
    off_reginfo = align(off_main + load_size, PAGE)

    # (name, type, flags, addr, offset, size, link, info, align, entsize, bytes or None)
    out_secs: list[list] = [["", 0, 0, 0, 0, 0, 0, 0, 0, 0, None]]
    out_secs.append(["overlay", overlay.type, overlay.flags, overlay_vma, off_reginfo, overlay.size, 0, 0,
                     overlay.align, overlay.entsize, None])
    out_secs.append([MAIN_NAME, SHT_PROGBITS, MAIN_FLAGS, main_start, off_main, len(main), 0, 0, MAIN_ALIGN, 0, main])
    for s in (ctors, dtors):
        out_secs.append([s.name, s.type, s.flags, s.addr, off_main + s.addr - main_start, s.size, 0, 0,
                         s.align, s.entsize, s.data])
    out_secs.append([".reginfo", reginfo.type, reginfo.flags, gp, off_reginfo, reginfo.size, 0, 0,
                     reginfo.align, reginfo.entsize, reginfo.data])
    out_secs.append([BSS_NAME, SHT_NOBITS, bss.flags, bss.addr, off_main + bss.addr - main_start, bss.size, 0, 0,
                     BSS_ALIGN, 0, None])
    pos = off_reginfo + reginfo.size
    obj_to_out = {}
    for s in extra:
        if s is overlay:
            continue
        pos = align(pos, s.align)
        obj_to_out[s.idx] = len(out_secs)
        out_secs.append([s.name, s.type, s.flags, 0, pos, s.size, s.link, s.info, s.align, s.entsize, bytes(datas[s.idx])])
        pos += s.size
    for row, s in zip(out_secs[-len(obj_to_out):], [s for s in extra if s is not overlay]):
        row[6] = obj_to_out.get(s.link, 0)  # .DVP.ovlytab -> .DVP.ovlystrtab
    names = [r[0] for r in out_secs[1:]]
    shstr = b"\0.shstrtab\0" + b"".join(n.encode() + b"\0" for n in names)
    out_secs.append([".shstrtab", SHT_STRTAB, 0, 0, pos, len(shstr), 0, 0, 1, 0, shstr])
    pos += len(shstr)
    shoff = align(pos, 4)

    name_off = {".shstrtab": 1}
    o = 11
    for n in names:
        name_off[n] = o
        o += len(n) + 1

    f = bytearray(shoff + 40 * len(out_secs))
    f[0:16] = link.ident
    struct.pack_into("<HHIIIIIHHHHHH", f, 16, link.type, link.machine, link.version, link.entry, ehsize, shoff,
                     link.flags, ehsize, 32, phnum, 40, len(out_secs), len(out_secs) - 1)
    struct.pack_into("<8I", f, ehsize, 1, off_main, main_start, main_start, load_size,
                     bss.addr + bss.size - main_start, PF_R | PF_W | PF_X, PAGE)
    struct.pack_into("<8I", f, ehsize + 32, 1, off_reginfo, overlay_vma, overlay_vma, 0, overlay.size, PF_R | PF_X, PAGE)
    for i, (n, t, fl, addr, off, size, lnk, info, al, ent, data) in enumerate(out_secs):
        struct.pack_into("<10I", f, shoff + 40 * i, name_off.get(n, 0) if i else 0, t, fl, addr, off, size, lnk, info, al, ent)
        if data is not None:
            f[off : off + len(data)] = data
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(bytes(f))
    print(f"pack_elf: wrote {out} ({len(f)} bytes)")
    return 0


def compare(a_path: Path, b_path: Path, limit: int = 10) -> int:
    a, b = a_path.read_bytes(), b_path.read_bytes()
    if a == b:
        print(f"pack_elf: {a_path.name} and {b_path.name} are the same")
        return 0
    if len(a) != len(b):
        print(f"pack_elf: sizes differ: {len(a)} vs {len(b)}")
    ea = Elf(a_path)
    where = []
    for s in ea.sections:
        if s.type != SHT_NOBITS and s.size:
            where.append((s.offset, s.offset + s.size, s.name, s.addr))
    where.append((0, 0x34, "ELF header", 0))
    where.append((ea.phoff, ea.phoff + 32 * ea.phnum, "program headers", 0))
    where.append((ea.shoff, ea.shoff + 40 * len(ea.sections), "section headers", 0))
    n = min(len(a), len(b))
    runs = []
    i = 0
    while i < n and len(runs) < limit:
        if a[i] != b[i]:
            j = i
            while j < n and a[j] != b[j]:
                j += 1
            runs.append((i, j))
            i = j
        i += 1
    total = sum(1 for i in range(n) if a[i] != b[i])
    print(f"pack_elf: {total} bytes differ; first {len(runs)} runs:")
    for i, j in runs:
        loc = next(((nm, ad) for lo, hi, nm, ad in where if lo <= i < hi), ("?", 0))
        extra = f" addr 0x{loc[1] + i - next(lo for lo, hi, nm, ad in where if nm == loc[0]):08x}" if loc[1] else ""
        print(f"  file 0x{i:06x}-0x{j:06x} in {loc[0]}{extra}: {a[i:min(j, i + 8)].hex()} vs {b[i:min(j, i + 8)].hex()}")
    return 1


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = p.add_subparsers(dest="cmd", required=True)
    pk = sub.add_parser("pack")
    pk.add_argument("--linked-elf", type=Path, required=True)
    pk.add_argument("--sections-obj", type=Path, required=True)
    pk.add_argument("--out", type=Path, required=True)
    cp = sub.add_parser("compare")
    cp.add_argument("a", type=Path)
    cp.add_argument("b", type=Path)
    args = p.parse_args()
    if args.cmd == "pack":
        return pack(args.linked_elf, args.sections_obj, args.out)
    return compare(args.a, args.b)


if __name__ == "__main__":
    sys.exit(main())
