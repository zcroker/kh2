#!/usr/bin/env python3
"""The five disc overlays as source linked against the main ELF (notes/overlays.md).

The game loads code files from OVL.IMG to 0x1f18000: ovl_movie.x, ovl_title.x, ovl_gumibattle.x,
ovl_gumimenu.x and ovl_shop.x. They are flat, already-linked binaries that call and read the main ELF
at fixed addresses. When the main ELF moves (a function grows), those addresses must follow it.

This tool turns each overlay into an assembly source in which every reference into the main ELF is a
symbol (jal/j targets, lui + %lo pairs, data words), then assembles and links it against a main-ELF
link (the normal one gives the retail bytes; a grown one gives overlays that match the grown ELF).

Everything it reads or writes comes from the user's own disc and stays in out/ovl/ (git-ignored):
never commit or share it.

  extract   --iso ISO                      OVL.IDX + the five overlays -> out/ovl/orig/
  split     --linked ELF                   analyse out/ovl/orig/*.x -> out/ovl/src/*.s + refs
  syms      --linked ELF --out FILE.s      absolute symbols of a main link for the overlay link
  link      --linked ELF --out DIR         assemble + link out/ovl/src/*.s (needs the PS2 toolchain)
  verify    --linked ELF --built DIR       every reference of DIR's overlays points where it should
  selftest  --linked ELF --map MAP         run the reference finder on the main ELF's own code and
                                           compare it with the real relocations of the objects
  patch-iso --iso ISO --built DIR --out OUT.iso   a local test disc with the rebuilt overlays
"""
from __future__ import annotations

import argparse
import bisect
import collections
import os
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OVL_DIR = ROOT / "out" / "ovl"
BASE = 0x1F18000                       # every overlay loads here
MAIN_LO, MAIN_HI = 0x100000, BASE      # addresses inside the main ELF (code, data, bss)
NAMES = ["ovl_movie", "ovl_title", "ovl_gumibattle", "ovl_gumimenu", "ovl_shop"]
OVL_IMG_LBA = 1882                      # sector of OVL.IMG on the Japan disc (checked by `extract`)
EE_BIN = "/opt/ps2/gcc/bin"

# ---------------------------------------------------------------- MIPS (R5900) decoding helpers
LO_USERS = {0x09, 0x19,                                   # addiu daddiu
            0x1A, 0x1B, 0x1E, 0x1F,                       # ldl ldr lq sq
            0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,  # lb lh lwl lw lbu lhu lwr lwu
            0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E,     # sb sh swl sw sdl sdr swr
            0x31, 0x36, 0x37, 0x39, 0x3E, 0x3F}           # lwc1 lqc2 ld swc1 sqc2 sd
LOADS_RT = {0x1A, 0x1B, 0x1E, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x37}
ADDS = {0x20, 0x21, 0x2C, 0x2D}                           # add addu dadd daddu (SPECIAL funct)
LO_MNEM = {0x09: "addiu", 0x19: "daddiu", 0x1A: "ldl", 0x1B: "ldr", 0x1E: "lq", 0x1F: "sq",
           0x20: "lb", 0x21: "lh", 0x22: "lwl", 0x23: "lw", 0x24: "lbu", 0x25: "lhu", 0x26: "lwr",
           0x27: "lwu", 0x28: "sb", 0x29: "sh", 0x2A: "swl", 0x2B: "sw", 0x2C: "sdl", 0x2D: "sdr",
           0x2E: "swr", 0x31: "lwc1", 0x36: "lqc2", 0x37: "ld", 0x39: "swc1", 0x3E: "sqc2", 0x3F: "sd"}
FPR_OPS = {0x31, 0x39}                                    # rt is an FPR
VU_OPS = {0x36, 0x3E}                                     # rt is a VU register


def sext16(x: int) -> int:
    return x - 0x10000 if x & 0x8000 else x


def gpr_written(w: int):
    """The general register an instruction writes (None if none or $zero)."""
    op = w >> 26
    rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    r = None
    if op == 0:
        f = w & 63
        if f not in (0x08, 0x0C, 0x0D, 0x0F, 0x11, 0x13) and not 0x30 <= f <= 0x36:
            r = rd
    elif op == 0x1C:                                      # MMI
        r = rd
    elif op == 1:
        r = 31 if rt in (0x10, 0x11, 0x12, 0x13) else None
    elif op == 3:
        r = 31
    elif 0x08 <= op <= 0x0F or op in (0x18, 0x19) or op in LOADS_RT:
        r = rt
    elif op in (0x10, 0x11, 0x12) and rs in (0, 1, 2):    # mfc0/mfc1/cfc1/qmfc2/cfc2
        r = rt
    return r or None


def is_end(w: int) -> bool:
    """jr $ra, j, or b (beq $zero,$zero): no fall-through after the delay slot."""
    op = w >> 26
    return w == 0x03E00008 or op == 2 or (w >> 16) == 0x1000


def is_likely(w: int) -> bool:
    op = w >> 26
    return op in (0x14, 0x15, 0x16, 0x17) or (op == 1 and (w >> 16) & 31 in (0x02, 0x03, 0x12, 0x13)) or \
        (op in (0x11, 0x12) and (w >> 21) & 31 == 8 and (w >> 17) & 1)


def branch_target(w: int, pc: int):
    op = w >> 26
    rt = (w >> 16) & 31
    if op in (4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17) or (op == 1 and rt in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)):
        return pc + 4 + (sext16(w & 0xFFFF) << 2)
    if op in (0x11, 0x12) and (w >> 21) & 31 == 8:        # bc1x / bc2x
        return pc + 4 + (sext16(w & 0xFFFF) << 2)
    return None


# ---------------------------------------------------------------- the main link (an ELF from ee-ld)
class MainLink:
    def __init__(self, path: Path):
        d = path.read_bytes()
        shoff, = struct.unpack_from("<I", d, 0x20)
        shnum, shstr = struct.unpack_from("<HH", d, 0x30)
        hdrs = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
        so = hdrs[shstr][4]
        nm = lambda o: d[o:d.index(b"\0", o)].decode()
        self.secs = []                                    # (start, end, name, is_code)
        self.data = d
        self.offs = {}
        names = [nm(so + h[0]) for h in hdrs]
        for h, name in zip(hdrs, names):
            if h[2] & 2 and h[5]:                         # SHF_ALLOC
                self.secs.append((h[3], h[3] + h[5], name, bool(h[2] & 4)))
                if h[1] != 8:
                    self.offs[name] = (h[3], h[4])
        self.secs.sort()
        self.starts = [s[0] for s in self.secs]
        self.by_name = {s[2]: s for s in self.secs}
        # symbols: name -> value (only names that are unique among defined symbols)
        cnt, val, self.funcs, self.symvals = collections.Counter(), {}, set(), set()
        for h in hdrs:
            if h[1] != 2:
                continue
            st = hdrs[h[6]][4]
            for o in range(h[4] + 16, h[4] + h[5], 16):
                ni, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, o)
                if not shndx or info & 15 not in (0, 1, 2):
                    continue
                n = nm(st + ni)
                if not n or n.startswith(".") or "$" in n:
                    continue
                cnt[n] += 1
                val[n] = value
                self.symvals.add(value)
                if info & 15 == 2:
                    self.funcs.add(value)
        self.syms = {n: v for n, v in val.items() if cnt[n] == 1}
        self.gp = self.syms.get("_gp")
        # best name per address: prefer named (not func_/D_ numbers), then any
        self.addr_name = {}
        for n, v in sorted(self.syms.items()):
            cur = self.addr_name.get(v)
            if cur is None or (cur.startswith(("func_", "D_")) and not n.startswith(("func_", "D_"))):
                self.addr_name[v] = n
        self.sorted_named = sorted(self.addr_name)

    def where(self, a: int):
        """(section name, offset) of an address, innermost section first; None if outside all."""
        i = bisect.bisect_right(self.starts, a) - 1
        best = None
        for j in range(i, max(i - 8, -1), -1):
            s0, s1, name, _ = self.secs[j]
            if s0 <= a < s1 and (best is None or s1 - s0 < best[1] - best[0]):
                best = self.secs[j]
        if best is None:
            for s in self.secs:                           # big blocks (.kh2bss) that hold others
                if s[0] <= a < s[1]:
                    best = s
                    break
        return (best[2], a - best[0]) if best else None

    def is_code(self, a: int) -> bool:
        w = self.where(a)
        return bool(w) and self.by_name[w[0]][3]

    def sym_for(self, a: int):
        """(symbol name, addend) for an address: a symbol at or just before it in the same section."""
        w = self.where(a)
        if not w:
            return None
        i = bisect.bisect_right(self.sorted_named, a) - 1
        if i >= 0:
            v = self.sorted_named[i]
            wv = self.where(v)
            if wv and wv[0] == w[0]:
                return self.addr_name[v], a - v
        return None

    def word(self, a: int) -> int:
        w = self.where(a)
        s0, fo = self.offs[w[0]]
        return struct.unpack_from("<I", self.data, fo + a - s0)[0]


# ---------------------------------------------------------------- the reference finder
def find_code(words: list, base: int, size: int, extra_entries=(), limit=None):
    """Code ranges of an overlay by recursive descent from its entry points. Returns sorted
    [(start, end)] of functions (addresses)."""
    n = len(words)
    w_at = lambda a: words[(a - base) >> 2]
    inside = lambda a: base <= a < base + n * 4 and a % 4 == 0
    entries = [base + 0x1C] + list(extra_entries)
    hdr = words[5]
    if hdr >> 26 == 2:
        entries.append((hdr & 0x3FFFFFF) << 2)
    funcs = {}
    code = set()
    todo = list(entries)
    while todo:
        e = todo.pop()
        if e in funcs or not inside(e) or e in code:
            continue
        pc, far = e, e
        while inside(pc):
            w = w_at(pc)
            code.add(pc)
            t = branch_target(w, pc)
            if t is not None and t > far:
                far = t
            op = w >> 26
            if op == 3:
                t = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
                if inside(t):
                    todo.append(t)
            if is_end(w) and pc >= far:
                if op == 2:
                    t = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
                    if inside(t) and not (e <= t <= pc):
                        todo.append(t)
                code.add(pc + 4)
                pc += 8
                break
            pc += 4
        funcs[e] = pc
        # the next function: skip nop padding, then a stack-frame prologue starts one
        q = pc
        while inside(q) and w_at(q) == 0 and q - pc < 64:
            q += 4
        if inside(q) and q not in funcs and ((w_at(q) >> 16) == 0x27BD and w_at(q) & 0x8000
                                             or (limit is not None and q < limit and w_at(q))):
            todo.append(q)
    return sorted(funcs.items()), code


CALLER_SAVED = set(range(1, 16)) | {24, 25, 31}


def lo_uses(w_at, lui_pc: int, start: int, end: int):
    """The %lo uses of the value a lui puts in its register, following the control flow inside the
    function [start, end). A register stays 'tracked' through addu/daddu with another register (an
    indexed access: lui; addu; lw %lo) and is dropped when something else writes it, and (caller-saved
    ones) after a call. Returns [(site, value, mnemonic)] sorted by site."""
    w = w_at(lui_pc)
    r, imm = (w >> 16) & 31, w & 0xFFFF
    hi = imm << 16
    found = {}
    seen = set()

    def step(x, tracked):
        """Apply one instruction to the tracked set; record a lo use."""
        xo = x >> 26
        if xo in LO_USERS and (x >> 21) & 31 in tracked:
            found.setdefault(q_now[0], (hi + sext16(x & 0xFFFF), LO_MNEM[xo]))
        if (x >> 21) & 31 == 29 and xo in (0x2B, 0x3F, 0x23, 0x37):   # sw/sd/lw/ld on the stack
            slot = ("sp", sext16(x & 0xFFFF))
            rt = (x >> 16) & 31
            if xo in (0x2B, 0x3F):                          # a spill of the value, or another value
                return tracked | {slot} if rt in tracked else tracked - {slot}
            if slot in tracked:                             # reloaded from a spill slot
                return tracked | {rt}
        wr = gpr_written(x)
        if xo == 0x0F and wr in tracked and (x & 0xFFFF) == imm:
            return tracked                                  # the same lui again: same value
        if xo == 0 and (x & 63) in ADDS and ((x >> 21) & 31 in tracked or (x >> 16) & 31 in tracked):
            return tracked | {wr} if wr else tracked
        if wr in tracked:
            return tracked - {wr}
        return tracked

    q_now = [0]
    stack = [(lui_pc + 4, frozenset({r}))]
    if lui_pc - 4 >= start:                                 # the lui sits in a delay slot
        p = w_at(lui_pc - 4)
        po = p >> 26
        t = branch_target(p, lui_pc - 4)
        if po == 3 or (po == 0 and (p & 63) == 0x09):       # jal/jalr: back after the call
            stack = [(lui_pc + 4, frozenset({r} - CALLER_SAVED))]
        elif po == 0 and (p & 63) == 0x08:                  # jr: nothing follows here
            stack = []
        elif po == 2:
            stack = [((lui_pc & 0xF0000000) | (p & 0x3FFFFFF) << 2, frozenset({r}))]
        elif t is not None:
            stack = [] if (p >> 16) == 0x1000 or is_likely(p) else stack
            if start <= t < end:
                stack.append((t, frozenset({r})))
    while stack:
        pc, tracked = stack.pop()
        while start <= pc < end and tracked:
            if (pc, tracked) in seen:
                break
            seen.add((pc, tracked))
            x = w_at(pc)
            xo = x >> 26
            t = branch_target(x, pc)
            call = xo == 3 or (xo == 0 and (x & 63) == 0x09)
            jump = xo == 2
            ret = xo == 0 and (x & 63) == 0x08              # jr (any register)
            if t is None and not (call or jump or ret):
                q_now[0] = pc
                tracked = frozenset(step(x, tracked))
                pc += 4
                continue
            # a control transfer: the instruction itself, then its delay slot (a branch-likely runs
            # its delay slot only when it is taken)
            q_now[0] = pc
            tracked = frozenset(step(x, tracked))
            if t is not None and is_likely(x):
                q_now[0] = pc + 4
                tk = frozenset(step(w_at(pc + 4), tracked)) if pc + 4 < end else tracked
                if start <= t < end:
                    stack.append((t, tk))
                pc += 8
                continue
            if pc + 4 < end:
                q_now[0] = pc + 4
                tracked = frozenset(step(w_at(pc + 4), tracked))
            if call:
                tracked = frozenset(tracked - CALLER_SAVED)
                pc += 8
                continue
            if ret:
                break
            if jump:
                tj = (pc & 0xF0000000) | (x & 0x3FFFFFF) << 2
                pc = tj                                     # outside the function: the loop ends
                continue
            if start <= t < end:
                stack.append((t, tracked))
            if (x >> 16) == 0x1000:                         # b: no fall-through
                break
            pc += 8
    return sorted((q, v, m) for q, (v, m) in found.items())


def scan_refs(words: list, base: int, ranges, code: set, main: MainLink):
    """All references into the main ELF: [(kind, site, target, extra)].
    kind: 'j26' (jal/j), 'hi' (lui; extra = the lo sites), 'lo' (extra = (lui site, mnemonic)),
    'gprel', 'word' (a data word). Also returns notes (conflicts, odd cases)."""
    n = len(words)
    w_at = lambda a: words[(a - base) >> 2]
    refs, notes = [], []
    lo_claim = {}
    for start, end in ranges:
        for pc in range(start, end, 4):
            w = w_at(pc)
            op = w >> 26
            if op in (2, 3):
                t = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
                if MAIN_LO <= t < MAIN_HI:
                    refs.append(("j26", pc, t, None))
                continue
            if op in LO_USERS and (w >> 21) & 31 == 28 and main.gp:
                v = main.gp + sext16(w & 0xFFFF)
                if MAIN_LO <= v < MAIN_HI:
                    refs.append(("gprel", pc, v, None))
                continue
            if op != 0x0F:
                continue
            hi = (w & 0xFFFF) << 16
            los = lo_uses(w_at, pc, start, end)
            vals = [v for _, v, _ in los if MAIN_LO <= v < MAIN_HI and main.where(v)]
            if not vals:
                if MAIN_LO <= hi < MAIN_HI and los == [] and (w & 0xFFFF) >= 0x10:
                    notes.append(f"lui without a lo use at 0x{pc:08x} (value 0x{hi:08x})")
                continue
            bad = [(q, v) for q, v, _ in los if not (MAIN_LO <= v < MAIN_HI and main.where(v))]
            if bad:
                notes.append(f"lui 0x{pc:08x}: some lo uses are not main addresses: " +
                             ", ".join(f"0x{q:08x}=0x{v:08x}" for q, v in bad))
                los = [l for l in los if (l[0], l[1]) not in bad]
            refs.append(("hi", pc, los[0][1], [q for q, _, _ in los]))
            for q, v, m in los:
                if q in lo_claim and lo_claim[q][1] != v:
                    notes.append(f"lo 0x{q:08x} claimed by two lui with different values")
                    continue
                if q in lo_claim:
                    continue
                lo_claim[q] = (pc, v)
                refs.append(("lo", q, v, (pc, m)))
    # data words outside code
    for i in range(n):
        a = base + 4 * i
        if a in code:
            continue
        v = words[i]
        if MAIN_LO <= v < MAIN_HI:
            loc = main.where(v)
            if not loc:
                continue
            if main.is_code(v):
                if v in main.funcs:
                    refs.append(("word", a, v, None))
                else:
                    notes.append(f"data word 0x{a:08x} = 0x{v:08x}: inside main code, not a function start (left as a number)")
            elif v in main.symvals:
                refs.append(("word", a, v, None))
            else:
                refs.append(("word?", a, v, None))
    return refs, notes


# ---------------------------------------------------------------- extract / disc image
def h32(name: str) -> int:
    c = 0xFFFFFFFF
    for b in name.encode():
        c ^= b << 24
        for _ in range(8):
            c = ((c << 1) ^ 0x04C11DB7) & 0xFFFFFFFF if c & 0x80000000 else (c << 1) & 0xFFFFFFFF
    return c ^ 0xFFFFFFFF


def decompress(src: bytes) -> bytes:
    si = len(src) - 1
    while src[si] == 0:
        si -= 1
    key = src[si]; si -= 1
    size = 0
    for sh in (0, 8, 16, 24):
        size |= src[si] << sh; si -= 1
    dst = bytearray(size); di = size - 1
    while di >= 0 and si >= 0:
        d = src[si]; si -= 1
        if d == key and si >= 0:
            dist = src[si]; si -= 1
            if dist > 0 and si >= 0:
                ln = src[si] + 3; si -= 1
                for _ in range(ln):
                    if di < 0:
                        break
                    f = di + dist
                    dst[di] = dst[f] if f < size else 0
                    di -= 1
                continue
        dst[di] = d; di -= 1
    return bytes(dst)


def compress(data: bytes) -> bytes:
    """Inverse of decompress, with an optimal parse (shortest output). Uses the C helper if built."""
    helper = OVL_DIR / "bin" / "ovlcomp"
    src = ROOT / "tools" / "ovlcomp.c"
    if not helper.exists() or helper.stat().st_mtime < src.stat().st_mtime:
        helper.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(["cc", "-O2", "-o", str(helper), str(src)], check=True)
    out = subprocess.run([str(helper)], input=data, capture_output=True, check=True).stdout
    if decompress(out) != data:
        raise SystemExit("ovl: compressor round trip failed")
    return out


def read_idx(idx: bytes):
    ents = {}
    for i in range(struct.unpack_from("<I", idx)[0]):
        h, h16, bd, off, ln = struct.unpack_from("<IHHII", idx, 4 + 16 * i)
        ents[h] = (i, h16, bd, off, ln)
    return ents


def stored_size(bd: int, ln: int) -> int:
    return ((bd & 0x3FFF) + 1) * 2048 if bd & 0x4000 else ln


def iso_file(iso: Path, name: str):
    """(LBA, size) of a root-directory file of an ISO 9660 image."""
    with open(iso, "rb") as f:
        f.seek(16 * 2048)
        pvd = f.read(2048)
        root = pvd[156:156 + 34]
        lba, size = struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0]
        f.seek(lba * 2048)
        d = f.read(size)
    o = 0
    while o < len(d):
        ln = d[o]
        if ln == 0:
            o = (o // 2048 + 1) * 2048
            continue
        nl = d[o + 32]
        n = d[o + 33:o + 33 + nl].decode(errors="replace").split(";")[0]
        if n == name:
            return struct.unpack_from("<I", d, o + 2)[0], struct.unpack_from("<I", d, o + 10)[0]
        o += ln
    raise SystemExit(f"ovl: {name} not found on {iso}")


def cmd_extract(a):
    iso = Path(a.iso)
    out = OVL_DIR / "orig"
    out.mkdir(parents=True, exist_ok=True)
    il, isz = iso_file(iso, "OVL.IDX")
    img_lba, _ = iso_file(iso, "OVL.IMG")
    with open(iso, "rb") as f:
        f.seek(il * 2048)
        idx = f.read(isz)
        (out / "OVL.IDX").write_bytes(idx)
        ents = read_idx(idx)
        for n in NAMES:
            e = ents.get(h32(n + ".x"))
            if not e:
                raise SystemExit(f"ovl: {n}.x not in OVL.IDX")
            _, _, bd, off, ln = e
            f.seek((img_lba + off) * 2048)
            raw = f.read(stored_size(bd, ln))
            data = decompress(raw) if bd & 0x4000 else raw
            (out / f"{n}.x").write_bytes(data)
            print(f"{n}.x  {len(data)} bytes  (stored {len(raw)}, {'compressed' if bd & 0x4000 else 'plain'})")
    (out / "img_lba").write_text(str(img_lba))


# ---------------------------------------------------------------- split: the assembly sources
def load_words(path: Path):
    d = path.read_bytes()
    if len(d) % 4:
        raise SystemExit(f"ovl: {path} size is not a multiple of 4")
    return list(struct.unpack(f"<{len(d) // 4}I", d))


def analyse(name: str, main: MainLink):
    words = load_words(OVL_DIR / "orig" / f"{name}.x")
    # function pointers in the data (into the overlay) are entry points too: iterate
    extra = set()
    while True:
        ranges, code = find_code(words, BASE, len(words) * 4, extra)
        more = set()
        for i, v in enumerate(words):
            a = BASE + 4 * i
            if a not in code and BASE <= v < BASE + len(words) * 4 and v % 4 == 0 and v not in code:
                w = words[(v - BASE) >> 2]
                if w and (w >> 16) == 0x27BD and w & 0x8000:   # starts with a stack frame
                    more.add(v)
        if more <= extra:
            break
        extra |= more
    # the text is one block from the start to the end of the last function found: every function
    # after another one is code (leaf functions reached only through tables have no stack frame)
    limit = max(e for _, e in ranges)
    ranges, code = find_code(words, BASE, len(words) * 4, extra, limit)
    if max(e for _, e in ranges) != limit:
        raise SystemExit(f"ovl: {name}: the code end moved (0x{limit:08x} -> 0x{max(e for _, e in ranges):08x})")
    refs, notes = scan_refs(words, BASE, ranges, code, main)
    return words, ranges, code, refs, notes


def fmt_sym(main: MainLink, v: int, used: dict) -> str:
    s = main.sym_for(v)
    if s is None:
        w = main.where(v)
        name = "__ovl_sec" + w[0].replace(".", "_")
        used[name] = ("sec", w[0])
        return f"{name}+0x{w[1]:x}" if w[1] else name
    name, add = s
    used[name] = ("sym", name)
    return f"{name}+0x{add:x}" if add else name


def gpr(r: int) -> str:
    return f"${r}"


def cmd_split(a):
    main = MainLink(Path(a.linked))
    out = OVL_DIR / "src"
    out.mkdir(parents=True, exist_ok=True)
    total = collections.Counter()
    for name in NAMES:
        words, ranges, code, refs, notes = analyse(name, main)
        used = {}
        by_site = {}
        for kind, site, tgt, extra in refs:
            if kind == "word?" and not a.data_maybe:
                continue
            by_site[site] = (kind, tgt, extra)
        kinds = collections.Counter(k for k, *_ in refs)
        total.update(kinds)
        lines = [
            f"# {name}.x: generated by tools/ovl.py split from your own disc. Never commit or share it.",
            f"# Loaded at 0x{BASE:08x}. References into the main ELF are symbols; everything else is",
            "# the original words (.word). Built with tools/ovl.py link against a main-ELF link.",
            "\t.set noreorder", "\t.set noat", "\t.set nomacro", f'\t.section .text.{name},"ax",@progbits', f"\t.globl {name}_start", f"{name}_start:"]
        func_starts = {s for s, _ in ranges}
        for i, w in enumerate(words):
            pc = BASE + 4 * i
            if pc in func_starts:
                lines.append(f"ovl_{pc:08x}:")
            r = by_site.get(pc)
            if r is None:
                lines.append(f"\t.word 0x{w:08x}")
                continue
            kind, tgt, extra = r
            sym = fmt_sym(main, tgt, used)
            op = w >> 26
            if kind == "j26":
                lines.append(f"\t{'jal' if op == 3 else 'j'} {sym}")
            elif kind == "hi":
                lines.append(f"\tlui {gpr((w >> 16) & 31)}, %hi({sym})")
            elif kind == "lo":
                m = LO_MNEM[op]
                rt, rs = (w >> 16) & 31, (w >> 21) & 31
                rtn = f"$f{rt}" if op in FPR_OPS else f"$vf{rt}" if op in VU_OPS else gpr(rt)
                if op in (0x09, 0x19):
                    lines.append(f"\t{m} {rtn}, {gpr(rs)}, %lo({sym})")
                else:
                    lines.append(f"\t{m} {rtn}, %lo({sym})({gpr(rs)})")
            elif kind == "gprel":
                m = LO_MNEM[op]
                rt = (w >> 16) & 31
                rtn = f"$f{rt}" if op in FPR_OPS else f"$vf{rt}" if op in VU_OPS else gpr(rt)
                if op in (0x09, 0x19):
                    lines.append(f"\t{m} {rtn}, $28, %gp_rel({sym})")
                else:
                    lines.append(f"\t{m} {rtn}, %gp_rel({sym})($28)")
            else:
                lines.append(f"\t.word {sym}")
        (out / f"{name}.s").write_text("\n".join(lines) + "\n")
        (out / f"{name}.syms").write_text("".join(f"{k}\t{t}\t{v}\n" for k, (t, v) in sorted(used.items())))
        with open(out / f"{name}.refs.tsv", "w") as f:
            f.write("kind\tsite\ttarget\ttarget_where\textra\n")
            for kind, site, tgt, extra in refs:
                w = main.where(tgt)
                f.write(f"{kind}\t0x{site:08x}\t0x{tgt:08x}\t{w[0]}+0x{w[1]:x}\t{extra if extra is not None else ''}\n")
        (out / f"{name}.notes.txt").write_text("\n".join(notes) + ("\n" if notes else ""))
        code_end = max(e for _, e in ranges)
        print(f"{name}: {len(words) * 4} bytes, {len(ranges)} functions, code to 0x{code_end:08x}, refs "
              + " ".join(f"{k}={v}" for k, v in sorted(kinds.items())) + f", notes {len(notes)}")
    print("total " + " ".join(f"{k}={v}" for k, v in sorted(total.items())))


# ---------------------------------------------------------------- link
def syms_source(main: MainLink, used_files) -> str:
    want = {}
    for p in used_files:
        for line in Path(p).read_text().splitlines():
            k, t, v = line.split("\t")
            want[k] = (t, v)
    out = ["# Main-ELF addresses for the overlay link (generated by tools/ovl.py)."]
    for k, (t, v) in sorted(want.items()):
        if t == "sym":
            if v not in main.syms:
                raise SystemExit(f"ovl: symbol {v} is not in this main link")
            addr = main.syms[v]
        else:
            s = main.by_name.get(v)
            if s is None:
                raise SystemExit(f"ovl: section {v} is not in this main link")
            addr = s[0]
        out.append(f"\t{k} = 0x{addr:08x}\n\t.globl {k}")
    if main.gp is not None:
        out.append(f"\t_gp = 0x{main.gp:08x}\n\t.globl _gp")
    return "\n".join(out) + "\n"


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit(f"ovl: failed: {' '.join(cmd)}")
    return r


def cmd_link(a):
    main = MainLink(Path(a.linked))
    src = OVL_DIR / "src"
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    for name in NAMES:
        (out / f"{name}_syms.s").write_text(syms_source(main, [src / f"{name}.syms"]))
        run([f"{EE_BIN}/ee-as", "-G0", "-EL", "-mips3", "-o", str(out / f"{name}_syms.o"), str(out / f"{name}_syms.s")])
        run([f"{EE_BIN}/ee-as", "-G0", "-EL", "-o", str(out / f"{name}.o"), str(src / f"{name}.s")])
        (out / f"{name}.ld").write_text(
            f"ENTRY({name}_start)\nSECTIONS {{\n  . = 0x{BASE:x};\n  .text : {{ *(.text.{name}) }}\n"
            "  /DISCARD/ : { *(.text) *(.reginfo) *(.mdebug*) *(.data) *(.bss) *(.comment) }\n}\n")
        run([f"{EE_BIN}/ee-ld", "-G0", "-EL", "-T", str(out / f"{name}.ld"), "-o", str(out / f"{name}.elf"),
             str(out / f"{name}.o"), str(out / f"{name}_syms.o")])
        run([f"{EE_BIN}/ee-objcopy", "-O", "binary", "-j", ".text", str(out / f"{name}.elf"), str(out / f"{name}.x")])
        print(f"{name}.x  {(out / f'{name}.x').stat().st_size} bytes")


# ---------------------------------------------------------------- verify
def expected_value(main_old: MainLink, main_new: MainLink, v: int) -> int:
    w = main_old.where(v)
    s = main_new.by_name.get(w[0])
    if s is None:
        raise SystemExit(f"ovl: section {w[0]} missing in the new link")
    return s[0] + w[1]


def cmd_verify(a):
    old = MainLink(Path(a.base_linked))
    new = MainLink(Path(a.linked))
    built = Path(a.built)
    bad_total = 0
    for name in NAMES:
        orig = load_words(OVL_DIR / "orig" / f"{name}.x")
        got = load_words(built / f"{name}.x")
        if len(orig) != len(got):
            raise SystemExit(f"ovl: {name}: size {len(got) * 4} != {len(orig) * 4}")
        refsites = {}
        his = {}
        for line in (OVL_DIR / "src" / f"{name}.refs.tsv").read_text().splitlines()[1:]:
            kind, site, tgt, _, extra = line.split("\t")
            if kind == "word?" and not a.data_maybe:
                continue
            refsites[int(site, 16)] = (kind, int(tgt, 16))
            if kind == "hi":
                his[int(site, 16)] = int(tgt, 16)
        bad = []
        changed = 0
        lo_of = {}
        for s, (kind, tgt) in refsites.items():
            if kind == "lo":
                pass
        for i, (x, y) in enumerate(zip(orig, got)):
            pc = BASE + 4 * i
            r = refsites.get(pc)
            if r is None:
                if x != y:
                    bad.append(f"0x{pc:08x}: changed but is not a reference ({x:08x} -> {y:08x})")
                continue
            kind, tgt = r
            want = expected_value(old, new, tgt)
            if x != y:
                changed += 1
            if kind == "j26":
                got_t = (pc & 0xF0000000) | (y & 0x3FFFFFF) << 2
                if got_t != want or (x >> 26) != (y >> 26):
                    bad.append(f"0x{pc:08x}: jal/j to 0x{got_t:08x}, want 0x{want:08x}")
            elif kind in ("word", "word?"):
                if y != want:
                    bad.append(f"0x{pc:08x}: word 0x{y:08x}, want 0x{want:08x}")
            elif kind == "gprel":
                g = new.gp + sext16(y & 0xFFFF)
                if g != want:
                    bad.append(f"0x{pc:08x}: gp_rel to 0x{g:08x}, want 0x{want:08x}")
        # lui/lo pairs: check every lo with the value of its lui in the built file
        for line in (OVL_DIR / "src" / f"{name}.refs.tsv").read_text().splitlines()[1:]:
            kind, site, tgt, _, extra = line.split("\t")
            if kind != "lo":
                continue
            q, v = int(site, 16), int(tgt, 16)
            p = int(extra.strip("()").split(",")[0])
            hw, lw = got[(p - BASE) >> 2], got[(q - BASE) >> 2]
            g = ((hw & 0xFFFF) << 16) + sext16(lw & 0xFFFF)
            want = expected_value(old, new, v)
            if g != want:
                bad.append(f"0x{q:08x}: lui 0x{p:08x} + lo gives 0x{g:08x}, want 0x{want:08x}")
        bad_total += len(bad)
        print(f"{name}: {len(refsites)} references, {changed} words changed, {len(bad)} problems")
        for b in bad[:20]:
            print("   ", b)
    if bad_total:
        raise SystemExit(1)


# ---------------------------------------------------------------- selftest on the main ELF
def cmd_selftest(a):
    sys.path.insert(0, str(ROOT / "tools"))
    import refcheck
    main = MainLink(Path(a.linked))
    cache = {}
    truth = {}                     # absolute site -> reloc type
    text_ranges = []
    for outsec, insec, obj, addr, size in refcheck.parse_map(a.map):
        if not insec.startswith(".text") or outsec not in main.by_name or size < 4:
            continue
        rel = refcheck.object_relocs(obj, cache).get(insec, {})
        for o, (t, _) in rel.items():
            truth[addr + o] = t
        text_ranges.append((addr, addr + size))
    # run the finder per input .text section (functions are inside)
    found = {}
    rset = set()
    for s0, s1 in sorted(text_ranges):
        if s0 % 4 or s1 - s0 < 8:
            continue
        n = (s1 - s0) // 4
        try:
            words = [main.word(s0 + 4 * i) for i in range(n)]
        except Exception:
            continue
        code = set(range(s0, s1, 4))
        refs, _ = scan_refs(words, s0, [(s0, s1)], code, main)
        for kind, site, tgt, extra in refs:
            if kind in ("word", "word?"):
                continue
            found[site] = kind
        rset.update(range(s0, s1, 4))
    want = {s: t for s, t in truth.items() if s in rset and t in (4, 5, 6, 7)}
    # only references to main addresses count (the finder ignores others)
    tp = collections.Counter(); fp = collections.Counter(); fn = collections.Counter()
    kind_of = {4: "j26", 5: "hi", 6: "lo", 7: "gprel"}
    for s, k in found.items():
        t = want.get(s)
        if t is not None and kind_of[t] == k:
            tp[k] += 1
        else:
            fp[k] += 1
    for s, t in want.items():
        k = kind_of[t]
        if found.get(s) != k:
            fn[k] += 1
    for k in ("j26", "hi", "lo", "gprel"):
        print(f"{k:6} found right {tp[k]:7d}  extra {fp[k]:6d}  missed {fn[k]:6d}")


# ---------------------------------------------------------------- local test disc
def cmd_patch_iso(a):
    iso, out, built = Path(a.iso), Path(a.out), Path(a.built)
    img_lba, img_size = iso_file(iso, "OVL.IMG")
    il, isz = iso_file(iso, "OVL.IDX")
    with open(iso, "rb") as f:
        f.seek(il * 2048)
        idx = bytearray(f.read(isz))
    ents = read_idx(bytes(idx))
    if not out.exists() or a.fresh:
        print(f"copying {iso} -> {out} (local only, never share it)")
        shutil.copyfile(iso, out)
    with open(out, "r+b") as f:
        for n in NAMES:
            data = (built / f"{n}.x").read_bytes()
            i, h16, bd, off, ln = ents[h32(n + ".x")]
            room = stored_size(bd, ln)
            comp = compress(data)
            pad = (-len(comp)) % 2048
            if len(comp) + pad > room:
                raise SystemExit(f"ovl: {n}: compressed {len(comp)} bytes does not fit in {room}")
            f.seek((img_lba + off) * 2048)
            f.write(comp + b"\0" * (room - len(comp)))
            nbd = 0x4000 | (bd & 0x8000) | ((len(comp) + pad) // 2048 - 1)
            struct.pack_into("<IHHII", idx, 4 + 16 * i, h32(n + ".x"), h16, nbd, off, len(data))
            print(f"{n}.x  {len(data)} -> {len(comp)} bytes (room {room})")
        f.seek(il * 2048)
        f.write(bytes(idx))
    print(f"wrote {out}")


def main_cli():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = p.add_subparsers(dest="cmd", required=True)
    s = sp.add_parser("extract"); s.add_argument("--iso", required=True); s.set_defaults(f=cmd_extract)
    s = sp.add_parser("split"); s.add_argument("--linked", default=str(ROOT / "out/linked.tmp.elf"))
    s.add_argument("--data-maybe", action="store_true", help="also relocate data words that are not a symbol start")
    s.set_defaults(f=cmd_split)
    s = sp.add_parser("link"); s.add_argument("--linked", required=True); s.add_argument("--out", required=True)
    s.set_defaults(f=cmd_link)
    s = sp.add_parser("verify"); s.add_argument("--linked", required=True); s.add_argument("--built", required=True)
    s.add_argument("--base-linked", default=str(ROOT / "out/linked.tmp.elf"))
    s.add_argument("--data-maybe", action="store_true")
    s.set_defaults(f=cmd_verify)
    s = sp.add_parser("selftest"); s.add_argument("--linked", default=str(ROOT / "out/linked.tmp.elf"))
    s.add_argument("--map", required=True); s.set_defaults(f=cmd_selftest)
    s = sp.add_parser("patch-iso"); s.add_argument("--iso", required=True); s.add_argument("--built", required=True)
    s.add_argument("--out", required=True); s.add_argument("--fresh", action="store_true")
    s.set_defaults(f=cmd_patch_iso)
    a = p.parse_args()
    a.f(a)


if __name__ == "__main__":
    main_cli()
