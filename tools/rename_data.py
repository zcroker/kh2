#!/usr/bin/env python3
"""Give address-named data labels (D_xxxxxxxx) real names, everywhere at once.

usage: tools/rename_data.py [--check] [--no-validate] NAMES.tsv

NAMES.tsv rows: addr<TAB>new_name<TAB>evidence   (evidence is free text; '#' lines and a
header row starting with 'addr' are skipped).

For each row the label D_ADDR (8 lowercase hex digits) becomes new_name:

  * every file under src/ (.c .cpp .h .hpp .s .S .ld): D_ADDR is replaced on word boundaries:
    definitions, extern declarations, uses, asm("D_ADDR") alias strings, inline asm text
    (%hi(D_ADDR), D_ADDR+0x10), .s labels/.globl/.word and linker scripts, and comments.
    Suffixed C-side alias names (D_ADDR_i, D_ADDR_sel) do not match a word boundary and stay;
    their asm("D_ADDR") string is renamed, so they keep aliasing the same label.
  * functions.tsv: a row `D_ADDR<TAB>ADDR` (the registry also lists data aliases) gets the new
    name.
  * data_names.tsv (the data-name registry, name<TAB>addr<TAB>evidence): a row is added.
    tools/build_elf.py write_symbols_ld emits PROVIDE(name = addr) for every row, so a label
    that no object defines (bss, game data that stays in the user's SLPM_666.75, rodata inside
    a unit) keeps its address after the rename. A label an object does define is placed by the
    linker; PROVIDE never overrides it.

Refused: an address below 0x325bd0 (code), an address that functions.tsv gives another name, an
address already in data_names.tsv, a new name that is not a plain C identifier, a C/C++ keyword, a placeholder (D_/func_ prefix), a name already used as a word anywhere in src/,
functions.tsv or data_names.tsv, duplicate addresses or names in the input, and labels the
substitution cannot rename safely: D_ADDR in a section name (.text.D_ADDR ...) or inside a
mangled symbol (a digit right before it, e.g. a type name in _Z...10D_ADDR...).

--check only reports what would change. Without --no-validate, after writing it regenerates the
symbol table in memory (build_elf.write_symbols_ld into a temp file) and checks that every new
name is bound to its address and that every function resolves to the same source as before;
otherwise every file is restored. A full `make` and `cmp kh2.elf SLPM_666.75` confirm no byte
changed.
"""
from __future__ import annotations

import argparse
import re
import sys
import tempfile
from collections import Counter
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common  # noqa: E402

ROOT = common.ROOT
REGISTRY = common.REGISTRY_TSV
DATA_NAMES = ROOT / "data_names.tsv"
SRC = ROOT / "src"
SRC_SUFFIXES = {".c", ".cpp", ".h", ".hpp", ".s", ".S", ".ld"}
CODE_END = 0x325BD0
DATA_NAMES_HEADER = (
    "# Data-label names (tools/rename_data.py). build_elf.py binds each name to its address\n"
    "# with PROVIDE(name = addr) in out/generated/symbols.ld.\n"
    "name\taddr\tevidence\n"
)

IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
WORD_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
KEYWORDS = set("""
alignas alignof and and_eq asm auto bitand bitor bool break case catch char class compl const
constexpr const_cast continue decltype default delete do double dynamic_cast else enum explicit
export extern false float for friend goto if inline int long mutable namespace new noexcept not
not_eq nullptr operator or or_eq private protected public register reinterpret_cast return short
signed sizeof static static_assert static_cast struct switch template this throw true try typedef
typeid typename union unsigned using virtual void volatile wchar_t while xor xor_eq main
""".split())


@dataclass
class Row:
    lineno: int
    addr: int
    new: str
    evidence: str
    error: str = ""

    @property
    def label(self) -> str:
        return f"D_{self.addr:08x}"


def load_rows(path: Path) -> list[Row]:
    rows: list[Row] = []
    for lineno, line in enumerate(path.read_text().splitlines(), start=1):
        s = line.strip()
        if not s or s.startswith("#") or s.lower().startswith("addr\t"):
            continue
        parts = line.split("\t")
        if len(parts) < 2:
            rows.append(Row(lineno, -1, "", "", error="expected addr<TAB>new_name<TAB>evidence"))
            continue
        try:
            addr = common.parse_hex_addr(parts[0])
        except ValueError:
            rows.append(Row(lineno, -1, parts[1].strip(), "", error=f"bad address {parts[0]!r}"))
            continue
        rows.append(Row(lineno, addr, parts[1].strip(), "\t".join(parts[2:]).strip()))
    return rows


def load_data_names() -> list[tuple[str, int, str]]:
    out: list[tuple[str, int, str]] = []
    if not DATA_NAMES.exists():
        return out
    for line in DATA_NAMES.read_text().splitlines():
        if not line.strip() or line.startswith("#") or line.startswith("name\t"):
            continue
        parts = line.split("\t")
        out.append((parts[0].strip(), int(parts[1], 16), "\t".join(parts[2:]).strip()))
    return out


def write_data_names(rows: list[tuple[str, int, str]]) -> None:
    rows = sorted(rows, key=lambda r: (r[1], r[0]))
    DATA_NAMES.write_text(DATA_NAMES_HEADER + "".join(f"{n}\t{a:08x}\t{e}\n" for n, a, e in rows))


def src_files() -> list[Path]:
    return sorted(p for p in SRC.rglob("*") if p.is_file() and p.suffix in SRC_SUFFIXES)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", type=Path)
    ap.add_argument("--check", action="store_true", help="report only; write nothing")
    ap.add_argument("--no-validate", action="store_true", help="skip the post-write symbol/source check")
    args = ap.parse_args()

    rows = load_rows(args.names)
    files = src_files()
    texts = {p: p.read_text(errors="surrogateescape") for p in files}

    # Words in use (whole tree, comments included: a name must be new everywhere).
    used: set[str] = set()
    for t in texts.values():
        used.update(WORD_RE.findall(t))
    reg_text = REGISTRY.read_text()
    used.update(WORD_RE.findall(reg_text))
    # functions.tsv rows are name<TAB>addr. Rows named D_ADDR at data addresses are data aliases:
    # their name is renamed with the label. Any other name at the address means it is not ours.
    reg_addrs: dict[int, str] = {}
    for line in reg_text.splitlines():
        parts = line.split("\t")
        if len(parts) >= 2 and not line.startswith("#"):
            try:
                reg_addrs[common.parse_hex_addr(parts[1])] = parts[0].strip()
            except ValueError:
                pass
    # Contexts the word substitution must not touch: section names and mangled symbols.
    bad_ctx_hits: dict[str, str] = {}
    bad_ctx = re.compile(r"(?:\.(?:text|data|rodata|bss|sdata|sbss|linkonce\.\w)\.|[0-9])(D_[0-9a-f]{8})\b")
    for p, t in texts.items():
        for m in bad_ctx.finditer(t):
            bad_ctx_hits.setdefault(m.group(1), f"{p.relative_to(ROOT)}: {m.group(0)!r}")
    existing = load_data_names()
    ex_names = {n for n, _, _ in existing}
    ex_addrs = {a: n for n, a, _ in existing}

    seen_addr: dict[int, int] = {}
    seen_name: dict[str, int] = {}
    for r in rows:
        if r.error:
            continue
        lab = r.label
        if r.addr < CODE_END:
            r.error = f"0x{r.addr:08x} is a code address"
        elif r.addr in reg_addrs and reg_addrs[r.addr] != lab:
            r.error = f"functions.tsv names 0x{r.addr:08x} {reg_addrs[r.addr]!r}, not {lab}"
        elif r.addr in ex_addrs:
            r.error = f"already named {ex_addrs[r.addr]} in data_names.tsv"
        elif not IDENT_RE.match(r.new):
            r.error = f"{r.new!r} is not a plain C identifier"
        elif r.new in KEYWORDS:
            r.error = f"{r.new!r} is a keyword"
        elif re.match(r"^(D|func)_", r.new):
            r.error = f"{r.new!r} looks like a placeholder"
        elif r.new in used or r.new in ex_names:
            r.error = f"{r.new!r} is already used"
        elif r.addr in seen_addr:
            r.error = f"duplicate address (line {seen_addr[r.addr]})"
        elif r.new in seen_name:
            r.error = f"duplicate name (line {seen_name[r.new]})"
        elif lab in bad_ctx_hits:
            r.error = f"{lab} in a section name or mangled symbol ({bad_ctx_hits[lab]})"
        seen_addr.setdefault(r.addr, r.lineno)
        seen_name.setdefault(r.new, r.lineno)

    bad = [r for r in rows if r.error]
    for r in bad:
        print(f"line {r.lineno}: {r.label if r.addr >= 0 else '?'} -> {r.new}: {r.error}", file=sys.stderr)
    if bad:
        print(f"refused: {len(bad)} row(s); nothing written", file=sys.stderr)
        return 1

    subs = {r.label: r.new for r in rows}
    label_re = re.compile(r"\b(" + "|".join(re.escape(k) for k in subs) + r")\b") if subs else None
    new_texts: dict[Path, str] = {}
    per_row: dict[str, Counter] = {r.label: Counter() for r in rows}
    for p, t in texts.items():
        if label_re is None:
            break

        def rep(m: re.Match, p=p) -> str:
            per_row[m.group(1)][p.relative_to(ROOT).as_posix()] += 1
            return subs[m.group(1)]

        nt = label_re.sub(rep, t)
        if nt != t:
            new_texts[p] = nt

    reg_rows = {r.addr for r in rows if reg_addrs.get(r.addr) == r.label}
    new_reg_lines = []
    for line in reg_text.splitlines(keepends=True):
        parts = line.split("\t")
        if len(parts) >= 2 and not line.startswith("#"):
            try:
                a = common.parse_hex_addr(parts[1])
            except ValueError:
                a = -1
            if a in reg_rows and parts[0].strip() == f"D_{a:08x}":
                line = subs[parts[0].strip()] + line[len(parts[0]):]
        new_reg_lines.append(line)
    new_reg_text = "".join(new_reg_lines)

    for r in rows:
        c = per_row[r.label]
        extra = "; functions.tsv row" if r.addr in reg_rows else ""
        print(f"{r.label} -> {r.new}  [{sum(c.values())} occurrences in {len(c)} files{extra}]")
    print(f"{len(rows)} label(s), {len(new_texts)} file(s) under src/, {len(reg_rows)} functions.tsv row(s), "
          f"data_names.tsv +{len(rows)} rows")
    if args.check:
        return 0

    before_sources = None if args.no_validate else {a: e.source for a, e in common.load_registry(REGISTRY).items()}
    old_dn = DATA_NAMES.read_text() if DATA_NAMES.exists() else None
    for p, nt in new_texts.items():
        p.write_text(nt, errors="surrogateescape")
    if new_reg_text != reg_text:
        REGISTRY.write_text(new_reg_text)
    write_data_names(existing + [(r.new, r.addr, r.evidence) for r in rows])

    if args.no_validate:
        return 0
    problems: list[str] = []
    try:
        import build_elf  # noqa: E402
        with tempfile.TemporaryDirectory() as td:
            out = Path(td) / "symbols.ld"
            build_elf.write_symbols_ld(out)
            bound = dict(re.findall(r"PROVIDE\((\w+) = 0x([0-9a-f]{8})\);", out.read_text()))
        for r in rows:
            if bound.get(r.new) != f"{r.addr:08x}":
                problems.append(f"{r.new} bound to {bound.get(r.new)} instead of {r.addr:08x}")
            if r.label in bound:
                problems.append(f"{r.label} still bound (a use was not renamed)")
        after = {a: e.source for a, e in common.load_registry(REGISTRY).items()}
        if after != before_sources:
            problems.append("function source resolution changed")
    except Exception as e:  # noqa: BLE001
        problems.append(f"validation failed: {e}")
    if problems:
        for p in problems:
            print("error: " + p, file=sys.stderr)
        for p in new_texts:
            p.write_text(texts[p], errors="surrogateescape")
        REGISTRY.write_text(reg_text)
        if old_dn is None:
            DATA_NAMES.unlink(missing_ok=True)
        else:
            DATA_NAMES.write_text(old_dn)
        print("reverted every change", file=sys.stderr)
        return 1
    print("validated: every new name is bound to its address; function sources unchanged")
    return 0


if __name__ == "__main__":
    sys.exit(main())
