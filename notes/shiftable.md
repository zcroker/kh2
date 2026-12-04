# Roadmap step 2: a shiftable build

Goal: the linker alone places all code and data, in order, from a linker script. Every address in
the game is a relocation. With no change, the output is still the retail ELF. If one function gets
one more instruction, everything after it moves and the game still works.

All numbers below were measured on 2026-12-04 in a built tree (`make` gives `MATCHED!`). The test
scripts are in `scratch/` of the work copy (not committed): `shift_exp.py`, `refcheck.py`,
`image_cmp.py`, `scan.py`.

## Where we are today

- `tools/build_elf.py normalize` starts from a copy of `SLPM_666.75`. It pastes in what the link
  made: each linked unit's text, each unit data section and each data chunk, at its fixed address.
- Almost everything is already built from source:
  - 904 linked units cover 11,494 of 11,509 functions (2,010,956 of 2,015,044 bytes). 128 of the
    units are whole-asm `.s` files (70,372 bytes).
  - 15 functions (4,088 bytes) are still placed one by one (`.kh2cxx_<addr>`). 5 of them still
    need `retarget_local_data_refs` to patch immediates (174 bytes differ without it). One of them
    (0x1755a4) links 8 bytes longer than its slot and is cut short.
  - Data 0x325bd0-0x37a4b4 comes from 20 data files and 532 unit data sections.
- Test: build the image 0x100000-0x37a800 from the link output alone, with no SLPM bytes. Only
  1,620 bytes differ from retail, and 2,232 bytes are not covered by any section. These are:
  - the gaps nobody wrote yet: 0x366450 (288 bytes), 0x366824 (420), 0x366dd0 (40),
    0x366fd8 (784), 3 zero gaps (20, 56 and 28 bytes), 29 zero pads of 4 bytes, and 0x100000-0x10001c
  - `.ctors`/`.dtors`: the linker's tables have 66 + 32 entries, retail has 139 + 70 (and a
    different order)
  - the 5 patched function-path functions and the 8 `:nocopy` typeinfo sections
- Every code and data section has its own fixed address in the linker script: 1,684 sections
  between 0x10001c and 0x37a4b4 (909 code, 775 data).

## The experiment

`shift_exp.py` rewrites `out/generated/kh2.temp.ld`. Only the first section gets an address. The
others follow in address order (`name . : { ... }`), with explicit padding where retail has a gap.
Then `ee-ld` runs with the same objects.

1. Ordered placement of all 1,684 sections, nothing changed: the image is the same as with the
   fixed addresses (1,626 bytes differ from retail, the same known leftovers). So ordered placement
   alone already reproduces the game.
2. The same, plus 8 extra bytes after the unit at 0x100228 (a fake "grown function"). Everything
   after it moves by 8. `refcheck.py` then checks every `jal`, every `lui`+`lo` pair and every data
   word: does it still point to the same section and offset as before the move?

| reference kind (total)   | broken with today's symbols.ld | broken with relative symbols.ld |
|--------------------------|-------------------------------:|--------------------------------:|
| `jal` calls (39,001)     | 20,763                         | 105                             |
| `lui` pairs (21,650)     | (not measured)                 | 627 stale + 41 moved wrong      |
| data words -> data (1,045) | -                            | 70                              |
| data words -> code (9,940) | -                            | about 3 real (the 315 hits are numbers that look like addresses) |

"Relative symbols.ld" means this. Take every `PROVIDE(name = 0xADDR)` inside a placed section.
Write it as `PROVIDE(name = ADDR(.kh2unit_X) + offset)`. This applies to 47,950 of 52,601 lines.
The INCLUDE must move to the end of the script. Otherwise ld says "ADDR forward reference". This
one change fixes 99.5% of the broken calls.

What still breaks after that, and why:
- Hardcoded addresses in code (668 `lui` pairs + 105 `jal` in 217 objects). Two sources:
  - C code that builds an address as a number to get the right registers, for example
    `u32 b = (0x0033u << 16); return *(u32*)(b - 17888);` (0x32ba20) in `unit_001031b0.cpp`.
  - `.s` files with numbers: 88 `jal`/`j 0x...` in 13 files (40 in `asm_0011f7a8.s`), and
    numeric `lui`/`la`. The crt0 (`sdk_asm_0010001c.s`) has `_gp`, `_fbss`, `_end`, heap and stack as
    numbers.
- Alignment (the 41 "moved wrong"): some data is 16-byte aligned inside its section. A shift by 8
  adds padding there, so the reference lands 8 bytes off. The PS2 needs 16-byte alignment for
  `lq`/`sq` and DMA, so a real build must know each section's true alignment.
- `.bss` did not move in the test, so its problems do not show here (see below).

## The blockers, biggest first

1. **symbols.ld gives fixed addresses.** Objects use 14,829 names. 5,560 of them are not defined
   by any object and get their address only from `symbols.ld`. 4,754 of these are a second name
   for a function that an object does define (`func_00100350` versus `_Z13func_00100350v`).
   The others: 630 `.bss` names and 52 other data names. 59 names point into the middle of a data
   array (`D_0032b040` inside `D_0032b000[52]`). 38 are truly fixed places: the 0x1f18000 overlay,
   the kernel 0x8007xxxx and 7 low 0x74xxx addresses. The fixed places can stay as numbers.
   Fix: relative symbols.ld (cheap, measured above). Later, use the real names in the sources.
2. **Hardcoded addresses in code**: about 770 instruction references in 217 objects (code and
   data), plus about 417 more into `.bss` (found by scanning objects for `lui` with no relocation).
   34 of them are plain C casts like `(u32*)0x00360000` in 15 files. Each must become a symbol
   reference, and the function must still match.
3. **`.bss` has no owner.** Retail `.bss` is 28,123,112 bytes (0x37a880-0x1e4c868). Units own
   only 61 `.bss` sections (880,680 bytes). 970 `.bss` addresses have a name only in `symbols.ld`.
   If code or data grows, `.bss` must move too, or the data overlaps it.
4. **Each section has a fixed address** (1,684 sections). The ordered linker script fixes this. The
   experiment shows it gives the same bytes.
5. **Alignment is not known.** `gen_data.py` chunks and many unit sections are placed at their
   retail address with no recorded alignment. A grown function must keep 16-byte data aligned.
6. **Bytes that still come from SLPM**:
   - 1,532 bytes of gap code and 104 bytes of zero gaps.
   - `.ctors`/`.dtors`: 73 + 38 entries are missing, and the order is wrong.
   - 8 typeinfo sections (`:nocopy`). Their typeinfo objects land in `.cxx_rodata` at 0x401000.
   - The 15 function-path functions.
7. **`$gp` and crt0.** `_gp` is fixed at 0x37a800 in `kh2.ld`. 3 units are `-G8` (8 GPREL
   relocations). 14 instructions in 3 objects read `$28` with a fixed offset (5 in sifrpc, 9 in
   `unit_002b6678`). 8 C lines pin `$28`. The function path's `.sdata` sits at a fixed 0x382000.
8. **Data words: number or address?** Code pointers in data are already relocations (only about 3
   doubtful words). Data words that point to data: 70 broke in the test. Words that point into
   `.bss` were not tested.
9. **The ELF container.** The headers, the section named `main`, `.reginfo`, the empty
   `overlay` NOBITS section at 0x1f18000, `.mdebug.eabi64` and the 14 `.DVP.overlay` sections
   with `.DVP.ovlytab` all come from SLPM. The ovlytab entries hold load addresses inside main
   (0x325c08-0x32b770, the VU microcode in the data files). If that data moves, the table must
   follow.
10. **Tools that think in addresses**: `layout.tsv`, `linked_units.tsv` ranges, `normalize`,
    `fast-link`, the objdiff config. They must work from names and link output, not from fixed
    ranges.

## Steps 1-2 (done 2026-12-04)

- `out/generated/symbols.ld` stays all numbers (`gen_data.py` and `fast-link` read it). `build_elf.py
  link-sections` now also writes `out/generated/symbols_link.ld`: every name inside a placed section
  (unit text, unit data sections incl. owned `.bss`, data units/chunks, `.kh2cxx_` functions; sizes from
  the objects) is `ADDR(<section>) + offset`, 51,920 of 52,605 names. The other 685 (`.bss` without
  owner, hardware/kernel addresses) stay numbers. `kh2.ld` INCLUDEs it after `SECTIONS`.
- `link-sections --ordered [--grow ADDR:BYTES] [--abs-symbols] --out X --symbols-out Y`: the sections
  starting in 0x10001c-0x37a4b4 follow each other (only the first has an address); retail gaps and
  the grow are `. += N` between the output sections (sizes from `out/linked.tmp.elf`, so it needs a
  full link first). Overlaps (crtend `.init` inside `gcc_crt_init.s`) keep the retail distance.
- `make shift-test` (`SHIFT_GROW=0x00100228:16`, `SHIFT_SYMS=rel|abs`) links into `out/shift/`:
  ordered with nothing grown (0 of 1,756 sections moved, 0 broken references), then grown, and runs
  `tools/refcheck.py`. The full list (kind, object, section, offset, target) is
  `out/shift/refcheck.tsv`; it is the work list for steps 3-8. The normal build is not touched.

shift-test, unit 0x100228 grown by 16 bytes (1,682 sections move):

| kind (refs)            | `SHIFT_SYMS=abs` (before step 1) | relative symbols (after step 1) |
|------------------------|---------------------------------:|--------------------------------:|
| `jal` (39,001)         | 20,763                           | 81                              |
| `j` (4,226)            | 1,994                            | 4                               |
| `lui` pairs (21,650)   | 991 stale + 21 wrong             | 600 stale + 21 wrong            |
| data -> code (9,819)   | 343                              | 308 (mostly numbers that look like addresses) |
| data -> data (1,038)   | 77                               | 70                              |
| total                  | 24,189 in 614 objects            | 1,084 in 234 objects            |

Top objects after step 1: the data files `data_00372140` (94), `data_00367418` (77), `data_00327400`
(46), `data_00325bd0` (45), then `asm_0011f7a8.s` (47) and `unit_00224780` (25).

## Plan

Rule for every step: `make` still prints `MATCHED!` and `cmp kh2.elf SLPM_666.75` is silent.

| # | Step | Effort | Parallel helpers? |
|---|------|--------|-------------------|
| 1 | **Done 2026-12-04.** `write_symbols_ld`: write every name inside a placed section as `ADDR(section) + offset`, INCLUDE at the end of the script. | 0.5 day | no (one tool) |
| 2 | **Done 2026-12-04.** Optional ordered mode in `link-sections` (as in `shift_exp.py`): the first section has an address, the rest follow, retail gaps as explicit pads. Add a `make shift-test` that grows one unit by 16 bytes and runs `refcheck`. | 1 day | no |
| 3 | `.bss` as one moving block: one NOLOAD output section of retail size after the data, names as `ADDR + offset`. Later split it into per-unit `.bss`. | 0.5 day, later split 3+ days | the split: yes, by address range |
| 4 | crt0 and `$gp`: `_gp`, `_fbss`, `_end`, stack and heap as linker symbols in `sdk_asm_0010001c.s`. Fix the 14 `$28` reads and 8 C pins. | 0.5-1 day | no |
| 5 | Remove hardcoded addresses: about 1,200 references in 217 objects. `refcheck` gives the exact list per object. One object per job, it must still match. | 3-5 helper-days | yes, very well suited |
| 6 | Take the last bytes off SLPM: write the 4 gap functions as asm units, move the 15 function-path functions into units (end `retarget_local_data_refs`), fix the typeinfo `:nocopy` sections. | 1-2 days | yes, small jobs |
| 7 | `.ctors`/`.dtors`: add the 111 missing entries and keep retail order (list the objects in order in `kh2.ld`). | 1 day | no |
| 8 | Alignment: record the real alignment of every section. VU/DMA data and `lq` targets need 16. Make the ordered script honour it. Test shifts of 4, 8, 16 and 64 bytes at several places. Also fix the 70 data words that point to data. | 1-2 days | partly (checking ranges) |
| 9 | ELF packer: write `kh2.elf` from the link output alone (headers, `main`, `.reginfo`, overlay section, DVP sections with a rebuilt ovlytab). No SLPM bytes. Compare with `cmp`. | 1-2 days | no |
| 10 | Switch tools to names: `normalize` becomes "pack the link output", `fast-link` and objdiff use symbols from the link, `layout.tsv` becomes a report. Keep a "compare with retail" check that only reads SLPM. | 1-2 days | partly |
| 11 | Proof: grow a function in a real C file, rebuild, `refcheck` shows 0 broken references, and the game boots in an emulator (a person checks this). | 0.5 day + human test | no |

Rough total: about 2 weeks of single-agent work plus 3-5 helper-days of parallel work
(steps 3-split, 5 and 6). Steps 1-2 are cheap and already proven by the experiment, so do them first.
