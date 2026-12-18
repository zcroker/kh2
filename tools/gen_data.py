#!/usr/bin/env python3
"""Write data units (.s files that hold only initialized data) for address ranges of the game.

    python3 tools/gen_data.py RANGE [RANGE ...] [--split 8192] [--add] [--dry-run]

RANGE is START-END in hex (END exclusive), for example 325bcc-366390. The tool:
- leaves out every piece that something else already owns: layout.tsv functions, linked unit text
  ranges, the data sections of linked units (the `sections` column of linked_units.tsv) and the rows of data_units.tsv and data_units.local.tsv;
- cuts what is left into files of about --split bytes (between half and twice that), at labels;
- writes src/data/data_<start>.s per file and, with --add, adds the rows to data_units.local.tsv.
  Both are git-ignored: they hold game data from your own copy and must never be committed.

What goes into a file (bytes from SLPM_666.75):
- a label at every address that something references: lui+addiu/lw pairs and $gp-relative accesses
  (gp = 0x37a800) in the layout.tsv functions, and aligned words in the data that point into the data.
  Names: the names in out/generated/symbols.ld at that address, else D_<addr>. Labels are global.
- `.word <symbol>` (a relocation) for an aligned word whose value is a function start, a place inside
  a function (`func+0x10`, jump tables), a label, or a 4-aligned place inside a linked unit's .rodata
  or the .ctors/.dtors tables (`D_003719e8+0x48`, `__DTOR_LIST__+0x4`), except inside VU microcode; `.word 0x...` for other words;
- `.asciz`/`.ascii` for clear ASCII / Shift-JIS strings (non-ASCII bytes as octal escapes);
- `.space N` for zero runs, `.byte` for the rest.

It needs a built tree (out/linked.tmp.elf from a full link, out/generated/symbols.ld): the names of
functions and of data defined by other objects come from there. Run `make` after it.
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import (  # noqa: E402
    ROOT, SLPM_PATH, load_boundaries, load_data_units, load_units, parse_elf_load_segments,
)

ORIG_GP = 0x37A800
IMAGE_END = 0x37A800        # end of the file bytes of the load segment
DATA_LO = 0x100000          # pointers are recognised in [DATA_LO, BSS_HI)
BSS_HI = 0x2000000
LINKED_ELF = ROOT / "out" / "linked.tmp.elf"
SYMBOLS_LD = ROOT / "out" / "generated" / "symbols.ld"
DATA_DIR = ROOT / "src" / "data"
DATA_UNITS_LOCAL_TSV = ROOT / "data_units.local.tsv"   # git-ignored list of the local data files
# Data words that are pointers into the middle of a linked unit's .data (see forced_ptr in main()):
# 0x36e640 D_0036e640 = save_data + 0x3fc4, the battle report counters (battle_report_counter_get).
FORCED_PTR_WORDS = {0x36E640}
# Data words that only look like pointers (they equal a label address) but are numbers: pairs of s16
# whose high half happens to be 0x0010-0x0037. Relocating them changes the numbers in a grown build.
# 0x3727a0: the id of a Tz::CampMenu entry in D_003726d0 ({s16 id, s16 menu id, init, exit, ...}),
#           0x0034000c = id 12, menu 52 (the other two bad ids there, 8 and 13, are caught by the
#           general rules below: a place inside a function, an unaligned label).
# 0x372e80, 0x373108, 0x3755e0, 0x3755e8: UTF-16 digit pairs ("46", "44") in s16 tables.
NOT_PTR_WORDS = {0x3727A0, 0x372E80, 0x373108, 0x3755E0, 0x3755E8}


# ---------------------------------------------------------------- inputs
class Image:
    def __init__(self, data: bytes):
        self.data = data
        seg = next(s for s in parse_elf_load_segments(data) if s.vaddr == 0x100000)
        self.base, self.off, self.size = seg.vaddr, seg.offset, seg.filesz

    def get(self, addr: int, n: int) -> bytes:
        o = self.off + addr - self.base
        return self.data[o:o + n]

    def word(self, addr: int) -> int:
        return struct.unpack_from("<I", self.data, self.off + addr - self.base)[0]


def elf_symbols(path: Path):
    """Global/weak symbols of an ELF: (name, value, section name or ABS/UND)."""
    d = path.read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shs = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
    shstr = shs[shstrndx][4]

    def cstr(off: int) -> str:
        return d[off:d.index(b"\0", off)].decode("latin-1")

    names = [cstr(shstr + sh[0]) for sh in shs]
    out = []
    for sh in shs:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        strtab = shs[sh[6]][4]
        for i in range(sh[5] // 16):
            st_name, st_value, _sz, st_info, _o, st_shndx = struct.unpack_from("<IIIBBH", d, sh[4] + i * 16)
            if st_info >> 4 not in (1, 2) or not st_name:
                continue
            sec = "ABS" if st_shndx == 0xFFF1 else "UND" if st_shndx == 0 else names[st_shndx] if st_shndx < shnum else "?"
            out.append((cstr(strtab + st_name), st_value, sec))
    return out


def elf_sections(path: Path):
    """(name, address, size) of the allocated sections of an ELF."""
    d = path.read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    shs = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
    shstr = shs[shstrndx][4]
    out = []
    for sh in shs:
        if sh[2] & 2:  # SHF_ALLOC
            out.append((d[shstr + sh[0]:d.index(b"\0", shstr + sh[0])].decode("latin-1"), sh[3], sh[5]))
    return out


def vu_microcode_ranges() -> list[tuple[int, int]]:
    """[(start, end)] of the VU microcode in main: per DVP overlay its LMA (from .DVP.ovlytab in
    src/elf/elf_sections.s), minus the 8-byte VIF header, plus the overlay size."""
    src = (ROOT / "src" / "elf" / "elf_sections.s").read_text()
    lmas = [int(m.group(1), 16) + int(m.group(2), 16) for m in
            re.finditer(r"\.word\s+ovly_name_\w+ - ovlystrtab,\s*D_([0-9a-fA-F]{8})\s*\+\s*0x([0-9a-fA-F]+)", src)]
    sizes = [int(m.group(1), 16) for m in
             re.finditer(r'\.section\s+"\.DVP\.overlay\.\.[^"]+"[^\n]*\n\s*\.space\s+0x([0-9a-fA-F]+)', src)]
    if len(lmas) != len(sizes):
        sys.exit(f"gen_data: {len(lmas)} ovlytab entries but {len(sizes)} overlay sections")
    return [(a - 8, a + n) for a, n in zip(lmas, sizes)]


def owned_ranges() -> list[tuple[int, int, str]]:
    """Ranges that functions, linked-unit data sections and data units already own."""
    out = [(b.addr, b.end, "function") for b in load_boundaries()]
    out += [(u.start, u.end, u.source) for u in load_units()]   # text ranges include alignment padding
    for d in load_data_units():
        out.append((d.start, d.end, d.source))
    if LINKED_ELF.exists():
        from build_elf import load_alloc_sections
        for s in load_alloc_sections(LINKED_ELF):
            if re.match(r"\.kh2unit_[0-9a-f]{8}_", s.name):
                out.append((s.addr, s.addr + s.size, s.name))
    return sorted(out)


def subtract(lo: int, hi: int, owned) -> list[tuple[int, int]]:
    free = [(lo, hi)]
    for a, b, _ in owned:
        nxt = []
        for x, y in free:
            if b <= x or a >= y:
                nxt.append((x, y))
                continue
            if x < a:
                nxt.append((x, a))
            if b < y:
                nxt.append((b, y))
        free = nxt
    return [r for r in free if r[1] > r[0]]


# ---------------------------------------------------------------- code references
def dest_reg(w: int) -> int | None:
    op = w >> 26
    if op == 0 or op == 0x1C:          # SPECIAL / MMI: rd
        return (w >> 11) & 31
    if op == 3:                         # jal
        return 31
    if 0x08 <= op <= 0x0F or 0x18 <= op <= 0x1A or op in (0x1E,) or 0x20 <= op <= 0x27 or op == 0x37:
        return (w >> 16) & 31
    if op == 0x11 and ((w >> 21) & 31) in (0, 1, 2):   # mfc1/dmfc1/cfc1
        return (w >> 16) & 31
    return None


MEM_OPS = set(range(0x20, 0x30)) | {0x09, 0x0D, 0x31, 0x35, 0x39, 0x3D, 0x37, 0x3F, 0x1E, 0x1F}


def code_refs(img: Image) -> set[int]:
    refs: set[int] = set()
    for b in load_boundaries():
        if b.end > IMAGE_END:
            continue
        words = struct.unpack_from(f"<{(b.end - b.addr) // 4}I", img.data, img.off + b.addr - img.base)
        for i, w in enumerate(words):
            op = w >> 26
            if op in MEM_OPS and ((w >> 21) & 31) == 28:          # gp-relative
                imm = w & 0xFFFF
                refs.add(ORIG_GP + (imm - 0x10000 if imm & 0x8000 else imm))
            if op != 0x0F:                                         # lui
                continue
            rt = (w >> 16) & 31
            hi = (w & 0xFFFF) << 16
            for w2 in words[i + 1:i + 40]:
                op2 = w2 >> 26
                if op2 in MEM_OPS and ((w2 >> 21) & 31) == rt:
                    imm = w2 & 0xFFFF
                    if op2 == 0x0D:                                # ori: unsigned
                        refs.add(hi + imm)
                    else:
                        refs.add((hi + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF)
                if dest_reg(w2) == rt or w2 == 0x03E00008:         # rt redefined, or jr ra
                    break
    return refs


# ---------------------------------------------------------------- strings
def sjis_or_ascii_run(buf: bytes, i: int, stop: int) -> int:
    """Length of a printable ASCII / Shift-JIS run at buf[i:stop] (0 if none)."""
    j = i
    while j < stop:
        c = buf[j]
        if 0x20 <= c <= 0x7E or c in (9, 10, 13):
            j += 1
        elif (0x81 <= c <= 0x9F or 0xE0 <= c <= 0xEF) and j + 1 < stop and (0x40 <= buf[j + 1] <= 0xFC and buf[j + 1] != 0x7F):
            j += 2
        else:
            break
    return j - i


def looks_like_text(bs: bytes) -> bool:
    """Reject byte tables that only look printable (colour tables like 0xe6 0xe6 0xe6 0x80)."""
    hi = [c for c in bs if c >= 0x80]
    if len(bs) < 8 and hi:
        return False             # short runs with high bytes are mostly floats ("H\341z?" = 0.98f)
    if sum(chr(c).isalpha() for c in bs if c < 0x80) >= 2:
        return True
    if not hi:
        return False
    # Shift-JIS without ASCII letters: no byte value three times in a row, and at least 2 characters.
    return len(hi) >= 2 and not any(bs[k] == bs[k + 1] == bs[k + 2] for k in range(len(bs) - 2))


def quote(bs: bytes) -> str:
    out = []
    for c in bs:
        if c == 0x22:
            out.append('\\"')
        elif c == 0x5C:
            out.append("\\\\")
        elif 0x20 <= c <= 0x7E:
            out.append(chr(c))
        elif c == 10:
            out.append("\\n")
        elif c == 9:
            out.append("\\t")
        else:
            out.append(f"\\{c:03o}")
    return '"' + "".join(out) + '"'


# ---------------------------------------------------------------- generator
class Names:
    def __init__(self):
        self.provide: dict[int, list[str]] = {}
        if SYMBOLS_LD.exists():
            for m in re.finditer(r"PROVIDE\((\S+) = 0x([0-9a-fA-F]+)\);", SYMBOLS_LD.read_text()):
                self.provide.setdefault(int(m.group(2), 16), []).append(m.group(1))
        # Names that objects define (not data units, not linker-script symbols): never redefine them.
        self.obj_defined: set[str] = set()
        self.obj_at: dict[int, str] = {}
        # Labels of the data units that stay (rows still in data_units.tsv): pointers may use them.
        self.data_at: dict[int, str] = {}
        kept = [(d.start, d.end) for d in load_data_units()]
        if LINKED_ELF.exists():
            for name, val, sec in elf_symbols(LINKED_ELF):
                if sec.startswith(".kh2data_"):
                    if any(x <= val < y for x, y in kept):
                        self.data_at.setdefault(val, name)
                    continue
                if sec in ("ABS", "UND"):
                    continue
                self.obj_defined.add(name)
                # Only sections linked at their game address (not the .cxx_* collection areas).
                if sec.startswith((".kh2unit_", ".kh2cxx_")):
                    self.obj_at.setdefault(val, name)
        self.funcs = sorted((b.addr, b.end) for b in load_boundaries())
        # Sections whose inside may be pointed at (inside(): symbol + offset): linked-unit .rodata and
        # the .ctors/.dtors tables.
        self.in_secs: list[tuple[int, int, str]] = []
        self.in_secs_any: list[tuple[int, int, str]] = []
        self.in_syms: dict[str, list[tuple[int, str]]] = {}
        if LINKED_ELF.exists():
            for name, start, size in elf_sections(LINKED_ELF):
                if re.fullmatch(r"\.kh2unit_[0-9a-f]{8}_rodata|\.ctors|\.dtors", name) and size:
                    self.in_secs.append((start, start + size, name))
                if re.fullmatch(r"\.kh2unit_[0-9a-f]{8}_(rodata|data)|\.ctors|\.dtors", name) and size:
                    self.in_secs_any.append((start, start + size, name))
            self.in_secs_any.sort()
            self.in_secs.sort()
            for name, val, sec in elf_symbols(LINKED_ELF):
                self.in_syms.setdefault(sec, []).append((val, name))
            for v in self.in_syms.values():
                v.sort()

    def inside(self, addr: int, any_data: bool = False) -> str | None:
        import bisect
        secs = self.in_secs_any if any_data else self.in_secs
        i = bisect.bisect_right(secs, (addr, 0xFFFFFFFF, "")) - 1
        if i < 0 or not secs[i][0] <= addr < secs[i][1]:
            return None
        syms = self.in_syms.get(secs[i][2], [])
        j = bisect.bisect_right(syms, (addr, "\xff")) - 1
        if j < 0:
            return None
        val, name = syms[j]
        return name if val == addr else f"{name}+0x{addr - val:x}"

    def label_names(self, addr: int) -> list[str]:
        names = [n for n in self.provide.get(addr, []) if n not in self.obj_defined]
        d = f"D_{addr:08x}"
        if not names:
            names = [d if d not in self.obj_defined else f"D_{addr:08x}_data"]
        return names

    def func_name(self, addr: int) -> str | None:
        n = self.obj_at.get(addr)
        if n:
            return n
        p = self.provide.get(addr)
        return p[0] if p else None


def function_at(funcs, v: int):
    import bisect
    i = bisect.bisect_right(funcs, (v, 0xFFFFFFFF)) - 1
    if i >= 0 and funcs[i][0] <= v < funcs[i][1]:
        return funcs[i][0]
    return None


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("ranges", nargs="+", help="START-END in hex")
    ap.add_argument("--split", type=lambda t: int(t, 0), default=8192, help="target file size (bytes)")
    ap.add_argument("--add", action="store_true", help="add the rows to data_units.local.tsv (git-ignored)")
    ap.add_argument("--dry-run", action="store_true", help="only print the pieces")
    args = ap.parse_args()

    img = Image(SLPM_PATH.read_bytes())
    names = Names()
    owned = owned_ranges()
    pieces: list[tuple[int, int, int]] = []
    for ri, r in enumerate(args.ranges):
        a, b = (int(x, 16) for x in r.split("-"))
        if b > IMAGE_END:
            sys.exit(f"range {r} goes past the file image end 0x{IMAGE_END:x}")
        pieces += [(x, y, ri) for x, y in subtract(a, b, owned)]
    starts = [p[0] for p in pieces]

    def in_pieces(v: int) -> bool:
        import bisect
        i = bisect.bisect_right(starts, v) - 1
        return i >= 0 and pieces[i][0] <= v < pieces[i][1]

    # VU microcode (the DVP overlays listed in src/elf/elf_sections.s): its words are VU instructions,
    # never addresses, even when one happens to equal a function address (a relocation there changes
    # the microcode in a grown build: 2026-12-05 emulator test, "Unknown Micro VU opcode").
    vu_ranges = vu_microcode_ranges()

    def in_vu(a: int) -> bool:
        return any(x <= a < y for x, y in vu_ranges)

    # Labels: code references and pointers in the data of the whole data area.
    labels: set[int] = {p[0] for p in pieces}
    for v in code_refs(img):
        if in_pieces(v):
            labels.add(v)
    data_ptr_words: dict[int, int] = {}
    for x, y, _ in pieces:
        for a in range((x + 3) & ~3, y - 3, 4):
            v = img.word(a)
            if DATA_LO <= v < BSS_HI:
                if not in_vu(a):
                    data_ptr_words[a] = v
    # Pointers anywhere in the data (also in other data files and unit data) need a label here.
    funcs = names.funcs
    prev_end = DATA_LO
    for fa, fe in funcs + [(IMAGE_END, IMAGE_END)]:
        for a in range((prev_end + 3) & ~3, fa - 3, 4):
            v = img.word(a)
            if in_pieces(v):
                labels.add(v)
        prev_end = max(prev_end, fe)
    def ptr_expr(v: int) -> str | None:
        if in_pieces(v):
            return names.label_names(v)[0] if v in labels else None
        f = function_at(names.funcs, v)
        if f is not None and v & 3 == 0:
            n = names.func_name(f)
            if n:
                return n if v == f else f"{n}+0x{v - f:x}"
            return None
        n = names.obj_at.get(v) or names.data_at.get(v)
        if n:
            return n
        # A .bss target must be 4-aligned: 0x00ffffff is a mask, even though some code builds it with
        # lui/addiu and so it got a name (D_00ffffff).
        if v >= IMAGE_END and v & 3:
            return None
        p = [x for x in names.provide.get(v, []) if x not in names.obj_defined]
        if p:
            return p[0]
        # A 4-aligned place inside the .rodata of a linked unit (a string) or inside the constructor
        # tables: the symbol before it in the same section, plus the offset. Not for a word whose bytes
        # read as text (a piece of a string that only looks like an address).
        if v & 3 or all(b == 0 or 0x20 <= b < 0x7F for b in v.to_bytes(4, "little")):
            return None
        return names.inside(v)

    # Words known to be pointers into the middle of a linked unit's .data (the general rule skips
    # .data: too many numbers land in save_data). Checked by reading the code that uses each one.
    def forced_ptr(a: int, v: int) -> str | None:
        return names.inside(v, any_data=True) if a in FORCED_PTR_WORDS else None

    # A word that points inside a function (not at its start) is a jump table entry only if the
    # instruction two before the target ends a block (jr, j, b): case labels follow such a jump. A
    # word next to it must be one too. Otherwise it is a number (sound command words 0x00201e0c,
    # s16 pairs such as the camp menu id 0x00320008, bit masks) and must not be relocated.
    def ends_block(w: int) -> bool:
        op = w >> 26
        return ((op == 0 and w & 0x3F == 8) or op == 2
                or (op in (4, 0x14) and (w >> 16) & 0x3FF == 0))

    def case_label(v: int) -> bool:
        f = function_at(names.funcs, v)
        return f is not None and v & 3 == 0 and v - 8 >= f and ends_block(img.word(v - 8))

    def inside_func(v: int) -> bool:
        f = function_at(names.funcs, v)
        return f is not None and v != f and not in_pieces(v)

    def number_word(a: int, v: int) -> bool:
        if a in NOT_PTR_WORDS:
            return True
        # An unaligned label (a byte inside a string or a u8 table) as a whole data word: an s16 pair.
        if v & 3 and in_pieces(v) and v < IMAGE_END:
            return True
        if a in FORCED_PTR_WORDS or not inside_func(v):
            return False
        if not case_label(v):
            return True
        return not any(inside_func(n) and case_label(n) and function_at(names.funcs, n) == function_at(names.funcs, v)
                       for n in (data_ptr_words.get(a - 4, 0), data_ptr_words.get(a + 4, 0)))

    # Pointer words (a relocation each) must stay whole words. A label at an unaligned address inside
    # one comes from a number that only looks like an address (a string, a lui pair that builds an
    # offset): drop it, or the word would be cut into bytes and lose its relocation. Then the words
    # that pointed at a dropped label are numbers again, so repeat until nothing changes.
    piece_starts = {p[0] for p in pieces}
    while True:
        ptr_words = {a: e for a, v in data_ptr_words.items()
                     if not number_word(a, v) and (e := ptr_expr(v) or forced_ptr(a, v))}
        drop = {l for l in labels if l & 3 and (l & ~3) in ptr_words and l not in piece_starts}
        if not drop:
            break
        labels -= drop

    # Split each piece at labels into chunks of about args.split bytes.
    chunks: list[tuple[int, int, int]] = []   # (start, end, index of the range argument)
    srt = sorted(labels)
    import bisect
    for x, y, ri in pieces:
        cur = x
        while y - cur > args.split * 2:
            want = cur + args.split
            lo = bisect.bisect_left(srt, cur + args.split // 2)
            hi = bisect.bisect_right(srt, cur + args.split * 2)
            cands = [l for l in srt[lo:hi] if l < y]
            if not cands:
                break
            cut = min(cands, key=lambda l: (l & 15 != 0, l & 3 != 0, abs(l - want)))
            if cut & 3:
                break
            chunks.append((cur, cut, ri))
            cur = cut
        chunks.append((cur, y, ri))

    # Group neighbouring chunks (small pieces between linked-unit sections) into files of about
    # args.split bytes. A file never spans two range arguments.
    files: list[list[tuple[int, int]]] = []
    size = 0
    last_ri = None
    for a, b, ri in chunks:
        if files and ri == last_ri and size + (b - a) <= args.split * 3 // 2:
            files[-1].append((a, b))
            size += b - a
        else:
            files.append([(a, b)])
            size = b - a
        last_ri = ri

    if args.dry_run:
        for f in files:
            print(f"{f[0][0]:08x}-{f[-1][1]:08x} {sum(b - a for a, b in f)} bytes in {len(f)} chunk(s)")
        print(f"{len(files)} files, {len(chunks)} chunks, {sum(b - a for a, b, _ in chunks)} bytes")
        return 0

    DATA_DIR.mkdir(parents=True, exist_ok=True)
    rows = []
    for f in files:
        a, b = f[0][0], f[-1][1]
        path = DATA_DIR / f"data_{a:08x}.s"
        path.write_text(render(img, f, labels, names, ptr_words))
        rows.append(f"{path.relative_to(ROOT).as_posix()}\t{a:08x}\t{b:08x}\n")
        print(f"wrote {path.relative_to(ROOT)} 0x{a:08x}-0x{b:08x} ({sum(y - x for x, y in f)} bytes, {len(f)} chunk(s))")
    if args.add:
        old = DATA_UNITS_LOCAL_TSV.read_text() if DATA_UNITS_LOCAL_TSV.exists() else (
            "# Local data units made from your own SLPM_666.75 by tools/gen_data.py (make local-data).\n"
            "# Git-ignored: never commit it. Same columns as data_units.tsv; the build reads both.\n"
            "source\tstart\tend\n")
        head = [l for l in old.splitlines(keepends=True) if l.startswith("#") or l.startswith("source\t")]
        body = [l for l in old.splitlines(keepends=True) if l not in head and l.strip()]
        body = sorted(set(body + rows), key=lambda l: int(l.split("\t")[1], 16))
        DATA_UNITS_LOCAL_TSV.write_text("".join(head + body))
    return 0


def render(img: Image, chunks, labels: set[int], names: Names, ptrs: dict[int, str]) -> str:
    a0, b0 = chunks[0][0], chunks[-1][1]
    out = [f"# Data 0x{a0:08x}-0x{b0:08x}. Generated by tools/gen_data.py; see notes/data.md.\n",
           "# Each \".data.<address>\" section is linked at that address (data_units.tsv row: start, end).\n"]
    if len(chunks) > 1:
        out.append("# The gaps between the sections belong to linked units (their data sections).\n")
    for a, b in chunks:
        out.append(f"\n\t.section .data.{a:08x}, \"aw\"\t# 0x{a:08x}-0x{b:08x} ({b - a} bytes)\n")
        render_chunk(out, img, a, b, labels, names, ptrs)
    return "".join(out)


def render_chunk(out: list, img: Image, a: int, b: int, labels: set[int], names: Names, ptrs: dict[int, str]) -> None:
    """ptrs: address -> symbol expression of every pointer word (written as `.word <expr>`)."""
    buf = img.get(a, b - a)
    # Stops: labels and pointer words. A string, zero run or byte run never runs into a pointer word
    # (a pointer such as 0x001f5100 starts with a zero byte that a zero run would take).
    lab = sorted(l for l in labels | ptrs.keys() if a <= l < b)
    import bisect
    i = 0
    n = b - a
    pending_words: list[str] = []
    # ee-as aligns a .word to 4 bytes within the section; a chunk that starts at an unaligned address
    # uses .4byte (never aligned), so no padding byte can appear.
    word = ".word" if a & 3 == 0 else ".4byte"

    def flush():
        if pending_words:
            out.append(f"\t{word} " + ", ".join(pending_words) + "\n")
            pending_words.clear()

    while i < n:
        addr = a + i
        if addr in labels:
            flush()
            for nm in names.label_names(addr):
                out.append(f"\t.globl {nm}\n{nm}:\n")
        k = bisect.bisect_right(lab, addr)
        nxt = (lab[k] - a) if k < len(lab) else n          # next label offset
        # string?
        run = sjis_or_ascii_run(buf, i, nxt)
        # (a pointer word never starts a run: its top byte is 0x00/0x01, not printable)
        if run >= 4 and looks_like_text(buf[i:i + run]) and (i + run < nxt and buf[i + run] == 0 or i + run == nxt):
            flush()
            note = ""
            if any(c >= 0x80 for c in buf[i:i + run]):
                try:
                    note = "\t# " + buf[i:i + run].decode("shift_jis").replace("\n", " ")
                except UnicodeDecodeError:
                    pass
            if i + run < nxt and buf[i + run] == 0:
                out.append(f"\t.asciz {quote(buf[i:i + run])}{note}\n")
                i += run + 1
            else:
                out.append(f"\t.ascii {quote(buf[i:i + run])}{note}\n")
                i += run
            continue
        # zero run
        z = i
        while z < nxt and buf[z] == 0:
            z += 1
        if z - i >= 16:
            flush()
            out.append(f"\t.space {z - i}\n")
            i = z
            continue
        if addr & 3 == 0 and i + 4 <= nxt:
            w = struct.unpack_from("<I", buf, i)[0]
            e = ptrs.get(addr)
            pending_words.append(e if e else f"0x{w:08x}")
            if len(pending_words) == 4 or e:
                flush()
            i += 4
            continue
        flush()
        m = min(nxt, (addr + 4) & ~3 if addr & 3 else addr + 4, n) - a
        m = max(m, i + 1)
        out.append("\t.byte " + ", ".join(f"0x{c:02x}" for c in buf[i:m]) + "\n")
        i = m
    flush()


if __name__ == "__main__":
    raise SystemExit(main())
