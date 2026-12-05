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
    (0x1755a4) links 8 bytes longer than its slot and is cut short. (Step 9: now 11, and only
    0x13f9e0 is patched.)
  - Data 0x325bd0-0x37a4b4 comes from 20 data files and 532 unit data sections.
- Test: build the image 0x100000-0x37a800 from the link output alone, with no SLPM bytes. Only
  1,620 bytes differ from retail, and 2,232 bytes are not covered by any section. These are:
  - the gaps nobody wrote yet: 0x366450 (288 bytes), 0x366824 (420), 0x366dd0 (40),
    0x366fd8 (784), 3 zero gaps (20, 56 and 28 bytes), 29 zero pads of 4 bytes, and 0x100000-0x10001c
  - `.ctors`/`.dtors`: the linker's tables have 66 + 32 entries, retail has 139 + 70 (and a
    different order) (fixed since: see "Step 7")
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
   - `.ctors`/`.dtors`: 73 + 38 entries are missing, and the order is wrong. (Done: see "Step 7".)
   - 8 typeinfo sections (`:nocopy`). Their typeinfo objects land in `.cxx_rodata` at 0x401000.
   - The 15 function-path functions.
7. **`$gp` and crt0.** `_gp` is fixed at 0x37a800 in `kh2.ld`. 3 units are `-G8` (8 GPREL
   relocations). 14 instructions in 3 objects read `$28` with a fixed offset (5 in sifrpc, 9 in
   `unit_002b6678`). 8 C lines pin `$28`. The function path's `.sdata` sits at a fixed 0x382000.
8. **Data words: number or address?** Code pointers in data are already relocations (only about 3
   doubtful words). Data words that point to data: 70 broke in the test. Words that point into
   `.bss` were not tested.
9. **The ELF container** (step 9 done: `make pack-check`). The headers, the section named `main`, `.reginfo`, the empty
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
- `make shift-test` (`SHIFT_GROW=0x00100228:16`, `SHIFT_SYMS=rel|abs`) links into `out/shift/`
  (with `-Map`): ordered with nothing grown (must be 0 of 1,805 sections moved, 0 broken), then
  grown, and runs `tools/refcheck.py`. The normal build is not touched. `.ctors`/`.dtors` are pasted
  from `src/data/ctors_dtors.ld` with their fixed `. =` lines replaced by `__kh2_ordered_end` (the end
  of the ordered range, written by `link-sections --ordered`), so they follow the ordered sections.
  Before this (2026-12-04) the shift test did not paste them at all: ld placed them as orphans, which
  moved 2 sections and broke 1 reference in the ungrown run.
- `refcheck.py` decides by relocations: the `-Map` file gives each input section's place, the objects
  give the relocations. A place with a relocation must resolve to the same (section, offset) in both
  links, else `reloc-broken`. A place without a relocation is `hardcoded` when it holds an address the
  shift moved: `jal`/`j` in `.text`; `lui` + `addiu`/load/store (`lui` + `ori` is a number, e.g. the VU
  clip mask 0x0028514a); a data word equal to a relocation target or a function start. Data words
  equal only to some `D_` label go to `out/shift/refcheck_maybe.tsv` (mostly short pairs and round
  numbers); the rest are counted as numbers. `out/shift/refcheck.tsv` (hardcoded + reloc-broken, sorted
  by object) is the work list for step 5. `refcheck.py --values --ld X` is the old value heuristic.

shift-test, unit 0x100228 grown by 16 bytes (1,733 of 1,805 sections move), 2026-12-04:

| kind                   | old value heuristic | by relocations: hardcoded | reloc-broken | maybe | numbers (not listed) |
|------------------------|--------------------:|--------------------------:|-------------:|------:|---------------------:|
| `jal`                  | 41                  | 41                        | 0            | 0     | 3                    |
| `j`                    | 4                   | 4                         | 0            | 0     | 0                    |
| `lui` pairs            | 557 stale + 20 wrong | 366                      | 3            | 0     | 1,888                |
| data -> code           | 292                 | 12                        | 0            | 0     | 283                  |
| data -> data           | 70                  | 0                         | 0            | 63    | 7                    |
| total                  | 984 in 235 objects  | 423 + 3 in 137 objects    |              |       |                      |

103,744 relocations checked. The 3 `reloc-broken` are relocations against `D_0037a6e4` (crtend, end of
`.ctors`) and `D_0037a800` (end of `.dtors`; `unit_0014d298`, `libkernl_00306058`): `.ctors`/`.dtors`
are not placed sections for `write_symbols_link_ld`, so names inside them stay numbers. The
branch-likely delay-slot `lui`s (`unit_00141458` 0xc94, `unit_00224780` 0x2c68) and the 0x0028514a
constants (`unit_00213ea8`, `batch_w3905`) are no longer listed. Top objects: `sdk_asm_00311530` (16),
`batch_w3958` (15), `batch_w3960`, `asm_001f25d0` (14), `batch_w3957` (12), `unit_00292e60` (11).

Before (old heuristic, relative symbols after step 1): `jal` 81, `j` 4, `lui` 600 stale + 21 wrong,
data -> code 308, data -> data 70; 1,084 in 234 objects (`SHIFT_SYMS=abs`: 24,189 in 614 objects).

## Steps 3-4 (done 2026-12-04)

- **.bss is one block.** `link-sections` also writes `out/generated/bss_section.ld`: one NOLOAD output
  section `.kh2bss` of the retail size (0x37a880-0x1e4c868). The 61 units' `.bss` sections and 4 unit
  `.data` sections that retail keeps in .bss sit inside it at their offsets (`. = off; KEEP(...)`; ld stops
  on an overlap or if it gets too big). `kh2.ld` pastes it at `@BSS_SECTION@`, after `.dtors`. In the
  default build it is at 0x37a880; in ordered mode it follows `.dtors` (`. += 0x18` for the `.reginfo`
  slot, then `ALIGN(0x80)`; ee-ld refuses `ADDR()` or `& ~` in a section address). normalize skips unit
  sections inside it (not in the file image).
- `symbols_link.ld`: every `.bss` name is `ADDR(.kh2bss) + off` (973), `D_0037a6e4` (`__CTOR_END__`) is
  `ADDR(.ctors) + 0x230`, `D_0037a800` is `_gp`. 62 names stay numbers (overlay 0x1f18000, kernel,
  hardware, low 0x74xxx).
- shift-test pastes `out/shift/<v>.bss.ld` too. Because .bss is 128-byte aligned, a 16-byte grow does
  not move it; use `SHIFT_GROW=...:128` to move .bss.
- **crt0 and $gp.** `kh2.ld` defines `_gp = ADDR(.dtors) + SIZEOF(.dtors)` (was 0x37a800), `_fbss = _gp +
  0x18`, `_args = ADDR(.kh2bss)`, `_end = ADDR(.kh2bss) + SIZEOF(.kh2bss)`, and fixed `_stack`,
  `_stack_size`, `_stack_end`, `_heap`, `_heap_size`, `_heap_end` (top of RAM). `.cxx_bss`'s own markers are
  now `_cxx_fbss`/`_cxx_end_bss`. `sdk_asm_0010001c.s` has no number left: `%hi/%lo` of those symbols,
  `func_001002a8` (root thread), `func_00319788`/`func_003197ac` (_init/_fini), `jal`/`j` by name.
- sifrpc: `sifrpc_002f1b48.c` and `sifrpc_002f1da0.c` are now `-G8` rows like their two siblings; the
  semaphore is `extern int D_00378ae0` (5 GPREL16 relocations), the `register asm("$28")` variables and
  the `lw -7456($28)` inline asm are gone. Still matching.
- **Left (done 2026-12-05, see "Step 7"):** `unit_002b6678.cpp` (9 fixed `$28` reads, 3 `register asm("$28")` pins: two globals at
  gp-7464/gp-7460 and the two `.sdata` strings at gp-7480/gp-7472). A real fix needs the unit built `-G8`
  with its `.sdata` strings placed at 0x378ac8 (cut out of `data_00378a80`), `D_0032b920` declared as an
  unsized array so it stays `lui`-addressed, and the gas delay-slot problem noted in the file solved. The
  function path's `.cxx_sdata` stays at fixed 0x382000 (step 6).
- refcheck: targets in `.kh2bss` are the kinds `lui->bss` / `data->bss`; `.ctors`/`.dtors` input sections
  are scanned; an address at or just past a section end (`_gp`, `_fbss`, `_end`) counts as that section.
  The 3 `reloc-broken` of steps 1-2 (`D_0037a6e4`, `D_0037a800`) are gone.

shift-test after steps 3-4 (by relocations: hardcoded / reloc-broken; maybe and numbers as listed by
refcheck). Ordered with nothing grown: 0 of 1,741 sections moved, 0 broken, every time.

| kind       | 0x100228 +16 | 0x100228 +128 | 0x367418 (data) +16 | 0x367418 +128 |
|------------|-------------:|--------------:|--------------------:|--------------:|
| `jal`      | 29 / 0       | 29 / 0        | 0 / 0               | 0 / 0         |
| `j`        | 3 / 0        | 3 / 0         | 0 / 0               | 0 / 0         |
| `lui` pair | 233 / 0      | 233 / 0       | 63 / 0              | 63 / 0        |
| `lui->bss` | 0 / 0        | 139 / 0       | 0 / 0               | 139 / 0       |
| data->code | 11 / 0       | 11 / 0        | 0 / 0               | 0 / 0         |
| data->data | 0 / 0 (63 maybe) | 0 / 0 (63 maybe) | 0 / 0 (11 maybe) | 0 / 0 (11 maybe) |
| data->bss  | 0            | 0 (1,314 numbers) | 0               | 0 (1,314 numbers) |
| total      | 276 in 88 objects | 415 in 129 objects | 63 in 11 objects | 202 in 61 objects |

The +128 grows are the first test where .bss moves: 139 `lui` pairs into .bss are hardcoded (step 5
work, listed in `out/shift/refcheck.tsv`). The 1,314 data words that look like .bss addresses have no
relocation and are not relocation targets or symbols, so refcheck counts them as numbers; most are
probably real pointers in the gen_data `.word` files and need a check (step 8).

## Step 8 (done 2026-12-04)

**The table.** `section_align.tsv` (repo root) has one row per placed section (1,739 output sections of
the full link plus `.kh2bss`): retail address, the alignment it needs, the largest power of two that
divides the retail address, and the evidence. `make section-align` (`tools/section_align.py scan`)
rewrites it from the last full link. Evidence kinds (the alignment is the largest one found):

- `obj=N`: the objects' own section alignment (in the full link, an output section's `sh_addralign` is
  the largest of its inputs). gcc aligns functions to 8; `aligned(16)` VU vectors give 16; one `.bss`
  member has 64.
- `lq=16`: an `lq`/`sq`/`lqc2`/`sqc2` in the code reads or writes a constant address in the section
  (`lui` + `addiu`/load/store, also through a `move`; the scan does not follow branches, so only targets
  that are 16-aligned in retail count, and code sections are never targets). The EE ignores the low 4
  bits of a quadword address, so a misaligned target reads the wrong bytes without any error.
- `ld=8`: `ld`/`sd` on a constant address (address error when misaligned).
- `dma=16`: a constant address passed to `sceDmaSend`/`sceDma*`/`addRefPacket*`/`*Kick` (the argument
  set in the delay slot counts).
- `vu=16`: the VU microcode packets that `.DVP.ovlytab` points into (`src/elf/elf_sections.s`).
- `agg=8`: in a data chunk, an object of 8 bytes or more at an 8-aligned address. ee-gcc 3.2 aligns every
  array and struct of 8 bytes or more to 8 (checked: `int a[8]`, `char s[20]`, an 8-byte struct all get
  `.align 3`), so the original data objects were placed that way.
- `bss=128`: retail `.bss` starts on a 128-byte boundary (the block keeps its members at fixed offsets).

Result: 116 sections need 1, 5 need 2, 479 need 4, 1,111 need 8, 28 need 16, `.kh2bss` 128. 63 sections
need more than their retail start gives them: their range starts with padding or in the middle of an
aligned run (for example `unit_001c557c.cpp`: the range starts 4 bytes before the 8-aligned function;
`.kh2data_00350e8c` starts 12 bytes past a 16-byte boundary and holds `lq` targets). No placed
section outside .bss needs 64 or 128 (the one 64 is a `.bss` member). The data files keep `ALIGN(4)`:
the chunks are not the original objects, and a bigger `aligned()` on a variable raises its chunk's
section alignment, which moves a chunk that starts off that boundary in the default build. So the
table is the record, not the sources.

**The ordered link.** `link-sections --ordered` gives each section align A = max(table, objects' alignment
in the full link) and starts it at its retail address modulo A: `. = ALIGN(A);` before it, or
`. = . + ((phase - .) & (A - 1));` when the retail address is not a multiple of A (ee-ld 2.12 takes `&`
in an assignment, not in a section address). So nothing inside a section ever moves against its start,
and the alignment padding inside a section (input sections aligned to 8 inside a unit range that starts
at 4 mod 8) stays the same. A retail gap that is exactly the padding up to the next section's phase is
no longer a fixed pad (it shrinks or grows with the shift); any other gap stays a fixed `. += N`. With
nothing grown the image is still the retail one (0 sections moved).
Before this step a grow of 4 at 0x100228 did not even link (ee-ld: "cannot move location counter
backwards (from 0x1002b8 to 0x1002b4)": an 8-aligned section started 4 bytes late), and a grow of 8 in the data broke 41 relocations in
`libgraph2.o` (its 16-aligned `.data` moved by 8 and gained padding inside).

`refcheck.py` now also prints `moved by:` (how many sections moved by how much) and `alignment: N
sections off their retail phase` (must be 0); `make shift-test` shows the alignment line for the
ungrown link too. `SHIFT_TAG=x` writes to `out/shift_x/`, so several tests can run at once.

shift-test after step 8 (`SHIFT_GROW=ADDR:N`; every cell: sections moved and by how much / hardcoded /
reloc-broken / sections off their alignment phase). The ungrown ordered link: 0 moved, 0 broken, 0 off
phase every time. `maybe` data->data: 54 in every test.

| grow at | +4 | +8 | +16 | +64 |
|---|---|---|---|---|
| 0x100228 (early text) | 1738 (+8: 938, +16: 800) / 5 / 0 / 0 | 1738 (+8: 938, +16: 800) / 5 / 0 / 0 | 1738 (+16: 1738) / 5 / 0 / 0 | 1738 (+64: 1738) / 5 / 0 / 0 |
| 0x30f500 (late text) | 889 (+4: 1, +8: 88, +16: 800) / 2 / 0 / 0 | 889 (+8: 89, +16: 800) / 2 / 0 / 0 | 889 (+16: 889) / 2 / 0 / 0 | 889 (+64: 889) / 2 / 0 / 0 |
| 0x325bd0 (data start) | 799 (+16: 799) / 2 / 0 / 0 | 799 (+16: 799) / 2 / 0 / 0 | 799 (+16: 799) / 2 / 0 / 0 | 799 (+64: 799) / 2 / 0 / 0 |
| 0x367418 (data middle) | 645 (+8: 361, +16: 284) / 1 / 0 / 0 | 645 (+8: 361, +16: 284) / 1 / 0 / 0 | 645 (+16: 645) / 1 / 0 / 0 | 645 (+64: 645) / 1 / 0 / 0 |

A grow of 4 moves later sections by 8 or 16: the next 8- or 16-aligned section takes up the rest,
as the original linker did. 16 and 64 move everything by the same amount.

Hardcoded rows left in every text grow (none is caused by alignment; they are step 5 work, one object
each, `out/shift_<tag>/refcheck.tsv`):
- `unit_002b2a18.cpp` +0x64: `lui 0x37` in inline asm + offset = 0x374cd8 (`.kh2data_00374c9c` + 0x3c),
  a real data address.
- `unit_002793b0.cpp` +0x18c: a `lui`/`addiu` pair to 0x35f230 (`.kh2data_0035ecc8` + 0x568).
- probably numbers that happen to equal a code address (check before changing): `unit_00128480.cpp`
  +0x503c `lui` pair = 0x200000, `unit_001a2a50.cpp` `.rodata` +0 word 0x1a0000, `data_00372140.c`
  chunk 0x372934 +0x314 word 0x252000.
A grow of 128 at 0x100228 (moves everything and `.kh2bss` by 128): 0 reloc-broken, alignment 0, 9
hardcoded: the 5 above plus 4 `lui->bss`: `unit_001b87a0.cpp` +0x12b0 = 0x1d48db0 (a real .bss address),
and three masks that fall in the .bss range (`unit_0019ba60.cpp` +0x2d30 = 0x1000000, `libdma.o` +0xc and
+0x8c = 0xffffff). Not done in this step: the 1,314 data words that look like `.bss` addresses (only a grow that moves
`.kh2bss`, i.e. one that crosses a 128-byte boundary at the end of the data, shows them).

**Data words that point to data** (the 61 `maybe` of `refcheck_maybe.tsv`): 7 were real pointers,
the names in the ppp function table of `data_00354bd0.c` (`(void *)0x0036f300` and 6 more, all string
starts in `data_00367418.c`). They are `D_0036f300`... now (relocations). The other 54 are numbers: VU
microcode words (0x3519d8, 0x3539c1, 0x3539d2, 0x3539d7, 0x344800 in the 3 microcode files), text
that looks like an address ("x64", "x16", "8x4", "dl2", "mi2", " 16", "666"), UTF-16 digit pairs
(0x00340033 = "34", 0x00370036, 0x00360034, 0x00340034, 0x0034000c/0x0035000d short pairs) and
0x0036ffff. refcheck still lists them as `maybe` (it cannot tell a string from a pointer); after this
step it lists 54. Also fixed: the same table (and `D_00354bb0` in `data_00352bd0.c`) pointed into the
middle of `asm_001f2f78.s` with `(void *)0x001f3ab8`; that is a second function (no `jal` reaches it).
It is `func_001f3ab8` now (a global label in the .s, no byte change) and both words are relocations.

## Step 9 (done 2026-12-04, one function left)

`make pack-check` builds the game ELF without reading `SLPM_666.75`, then compares:

- It runs after the normal build. It does its own full link (`out/pack/linked.elf`, same script and
  objects as the full link of `make`), assembles `src/elf/elf_sections.s`, and runs
  `tools/pack_elf.py pack`. Output: `out/pack/kh2.elf`. Then `pack_elf.py compare` lists the first
  differences (by section and address) and `cmp` must be silent (`PACK MATCHED!`).
- `tools/pack_elf.py` takes from the link: every allocated PROGBITS section from the lowest address
  up to `.ctors` (the `main` section; overlapping sections: the later one wins, with a warning if bytes
  differ; holes: a warning), `.ctors`, `.dtors`, `.reginfo` (placed at `_gp`; its gp value must be
  `_gp`), `.kh2bss` (written as `.bss`), the entry point and the ELF flags. The file layout is the
  retail one: headers, `main` at file offset 0x1000, `.reginfo` on the next page, then
  `.mdebug.eabi64`, `.DVP.*`, `.shstrtab` and the section table. Program headers: one LOAD for main
  (file bytes up to `_gp`, memory up to the end of .bss) and one for `overlay` (no file bytes).
  The only fixed numbers in the tool are `main`'s flags/alignment (WAX, 0x80) and `.bss` alignment 0x80.
- `src/elf/elf_sections.s` holds what is not in the link: the 14 `.DVP.overlay..*` sections (7 VU
  microcode programs cut into 0x800-byte overlays; in the retail file these sections are all zero, only
  the sizes matter), `.DVP.ovlystrtab` (per program a 0 byte and its overlay names), `.DVP.ovlytab`
  (per overlay: name offset, LMA, VMA), the empty `overlay` NOBITS section (0x98 bytes, address from
  `__kh2_overlay_vma` = 0x1f18000, purpose unknown) and the empty `.mdebug.eabi64`. ee-as already
  knows the DVP section types (0x7ffff420/0x7ffff421, entsize 12, link to the string table). The LMA
  words are relocations against the microcode's data symbol plus an offset (`D_00325c00 + 0x8 +
  0x808*k`, ...): `pack_elf.py` resolves them with the link's symbols, so the table follows the data.
- The packed ELF equals SLPM in everything (headers, section table, `.reginfo`, DVP sections,
  `.shstrtab`, .ctors/.dtors) except 9 bytes: the 3 `%hi/%lo` pairs of `func_0013f9e0`
  (`src/anon/batch_w3906.cpp`), the last function-path function that needs
  `retarget_local_data_refs`. Its float pool (1.0, 30.0, 5.0 at 0x36adc0) is in `data_00367418.c`;
  the C function gets its own pool at `.cxx_sdata`. To fix: make the file a linked unit `-G0` with
  `.rodata@0036adc0` and remove the 3 floats from the data file. Blocker: the inline asm that loads
  30.0 (`D_0036adc4`, for the `li` between `lui` and `addiu`) keeps 30.0 out of the pool. Tried
  (2026-12-04, about 130 variants): with `s = 30.0f;` in C the pool order is right (1.0, 30.0, 5.0).
  Pure C (`s = 30.0f; if (flag != 1) s = 5.0f;`) shares one `li 1` with block 2: 15 lines differ.
  Best: `s32 one = 1; asm("" : "+r"(one)); asm volatile(""); s = 30.0f; if (flag != one) s = 5.0f;`:
  1 line differs (`li t7,1` comes before `lui t6`, retail has it after). Unit flags
  (-fno-sched-interblock, -fno-schedule-insns/insns2) do not help. The permuter cannot take this
  function (inline asm in every vector helper and `operator=`, C++).
- Four of the five patched functions were fixed for this step (they are linked units now):
  - `func_001755a4` (memmove, hand-written asm in the original): `src/anon/asm_001755a4.s`. As C
    with inline asm it was aligned to 8 and linked 4 bytes late (normalize cut it).
  - `func_002b6550` (`vsb_dump_owner1025_O0.c`, `-O0 -G8`): its 3 format strings are its `.sdata` at
    0x378ab0.
  - `func_002b9404` (`vsb_owner1025_O0.cpp`, `-O0 -G8`): `.rodata@00374ec0` (3 strings) and
    `.sdata@00378ac8` (2 strings). The ESC[44m prefix string is shared with `unit_002b6678.cpp`'s
    .rodata (0x374dd8), so the function names it: `extern const char D_00374dd8[]`.
  - `func_0031b940` (`batch_w2436.c`, `-G0`): its switch table is its `.rodata@0036aefc`; the
    hand-written table `D_0036aefc` at the end of `unit_00141458.cpp` is gone.
  - The strings were cut out of `data_00372140.c` (chunk now starts at 0x374f30) and
    `data_00378a80.c` (new chunk at 0x378ad8).
- 11 functions are still placed one by one (`.kh2cxx_<addr>`); 10 of them link as they are.
- Next for step 10: make `pack_elf.py` the final step of `make` (`normalize` becomes the check
  against SLPM only), once `func_0013f9e0` is fixed.

## Last hardcoded addresses (2026-12-05)

**Code.** Three real hardcoded addresses were left after step 8. One is fixed, two are not:
- `unit_002b2a18.cpp` (`Tz__JmPuzzle__CreateCursor`): the inline `lui %0,0x37` plus `h + 19672` is
  now `lui %0,%%hi(D_00374cd8)` and `addiu %0,%1,%%lo(D_00374cd8)` (two asm lines, same count of asm
  as before). Both halves are relocations. Plain C (`s16* tbl = D_00374cd8;`) does not match: gcc then
  rebuilds the address inside the loop instead of keeping it in `$s8`.
- `unit_002793b0.cpp` +0x18c (lui to 0x35f230, `cm_ability_work`): **fixed 2026-12-05** (less-asm). The
  `lui` and the `lw` are two asm lines with `%hi(cm_ability_work)` / `%lo(cm_ability_work)`; the `lw` asm
  needs a `"memory"` clobber, which keeps it after the `x12` store (without it gcc moves the load up, 17
  diffs; `asm volatile` or an `"m"` input give 6-18 diffs). Plain C reloads give 69-71 diffs.
- `unit_001b87a0.cpp` +0x12b0 (lui to the `.bss` list `D_01d48db0`): **fixed 2026-12-05** with the
  workaround: `YS__OBJ__CalcMotion` is a top-level `asm()` in the unit with `%hi`/`%lo(D_01d48db0)` (the old
  C is kept under `#if 0`). Both `lui s5` (+0x125c in the delay slot and +0x12b0) and the two `lw` were
  numbers. Best C: plain `while ((h = D_01d48db0.head) != 0)` gives `lui t6` + `move s5,t6` (5 diffs);
  an asm `lui` is never moved into a delay slot (2 diffs). Note for asm functions in a C unit: do not
  write `.text` again in the asm (ee-as then pads the section with 20 bytes of zeros).
- Checked and left alone because they are numbers: `unit_00128480.cpp` 0x200000 (a flag bit),
  `unit_001a2a50.cpp` `.rodata` 0x1a0000 (a `u16` table: 0, 0x1a), the word 0x00252000 at 0x372c48
  (a table of `u16` flag + `u16` id pairs), `unit_0019ba60.cpp` 0x1000000 and `libdma.o` 0xffffff
  (masks), and the UTF-16 digit pairs in `unit_00242478.cpp` (0x00340033, 0x00310030).

**Data words that look like `.bss` addresses.** Since 2026-12-05 the game data is not in the
repository; the build copies it from your own `SLPM_666.75`. So the data only shows in a shift test
when you make the data files locally first:

    python3 tools/gen_data.py 325bd0-366390 367418-37a4b4 --add   # local only, never commit
    make -j8 && make shift-test SHIFT_GROW=0x100228:128 SHIFT_TAG=x
    # then put data_units.tsv back (git checkout data_units.tsv) and move src/data/data_*.s away

Without the data files the test cannot see references into the data (the data labels are fixed
numbers then), so it shows fewer rows (for example the 0x35f230 row above is missing).

Result of the check (with local data files, grow of 128 at 0x100228, which also moves `.kh2bss`):
of the about 1,380 data words with a value in the `.bss` range, 67 are real pointers (a table of 65
pointers to `D_01c60030`... at 0x34e9f8, `D_01c5c440`, and `D_01fc0000`, a fixed address above the
game's memory image) and `gen_data.py` already writes them as relocations. The other 1,314 are numbers:
VU microcode (about 900 words in the first three files, 0x325bd0-0x32b000), byte patterns
(0x01010101, 0x00535310), UTF-16 pairs, MIPS code bytes kept as data (0x00621825), masks. None
points into a named `.bss` object (only 4 are within 0x1000 bytes of one, and those are text and
short pairs).

`tools/gen_data.py` fixes (no byte changes; the build stays MATCHED):
- A pointer word is never cut into bytes. Before, a zero run (`.space`) took the first byte of a
  pointer like 0x001f5100, or a label at an odd address inside the word (made from a string that
  looks like an address, 0x0036343a = ":46", or a code constant, 0x347835) split it, so the word lost
  its relocation. Now pointer words are stops like labels, and a label at an odd address inside a
  pointer word is dropped. This fixed 6 data->code words (0x347834, 0x34d9c8, 0x354e4c, 0x3552cc,
  0x3554c4, 0x363438), and 13 of the 15 `maybe` rows went away (their targets were dropped labels).
- A `.bss` target must be 4-aligned, so the mask 0x00ffffff is a number again, not `.word D_00ffffff`.

shift-test, grow 128 at 0x100228, with local data files: 21 hardcoded before, 11 after (0
reloc-broken, 0 off phase). The 11: the two code rows above, and 9 numbers (the list above). The 2
`maybe` rows left are text (" 16" and "666"). Without local data files (the normal tree): 6 hardcoded
(the 001b87a0 row and 5 numbers), and 2,608 reloc-broken, because the data is not part of that link.

## Plan

Rule for every step: `make` still prints `MATCHED!` and `cmp kh2.elf SLPM_666.75` is silent.

| # | Step | Effort | Parallel helpers? |
|---|------|--------|-------------------|
| 1 | **Done 2026-12-04.** `write_symbols_ld`: write every name inside a placed section as `ADDR(section) + offset`, INCLUDE at the end of the script. | 0.5 day | no (one tool) |
| 2 | **Done 2026-12-04.** Optional ordered mode in `link-sections` (as in `shift_exp.py`): the first section has an address, the rest follow, retail gaps as explicit pads. Add a `make shift-test` that grows one unit by 16 bytes and runs `refcheck`. | 1 day | no |
| 3 | **Done 2026-12-04** (one block; the split is open). `.bss` as one moving block: one NOLOAD output section of retail size after the data, names as `ADDR + offset`. Later split it into per-unit `.bss`. | 0.5 day, later split 3+ days | the split: yes, by address range |
| 4 | **Done 2026-12-04** (`unit_002b6678.cpp` on 2026-12-05). crt0 and `$gp`: `_gp`, `_fbss`, `_end`, stack and heap as linker symbols in `sdk_asm_0010001c.s`. Fix the 14 `$28` reads and 8 C pins. | 0.5-1 day | no |
| 5 | Remove hardcoded addresses: 423 hardcoded references in 137 objects (2026-12-04, by relocations). `out/shift/refcheck.tsv` gives the exact list per object. One object per job, it must still match. | 3-5 helper-days | yes, very well suited |
| 6 | **Mostly done 2026-12-05** (see "Step 6"). Take the last bytes off SLPM: write the 4 gap functions as asm units, move the 15 function-path functions into units (end `retarget_local_data_refs`), fix the typeinfo `:nocopy` sections. | 1-2 days | yes, small jobs |
| 7 | **Done 2026-12-05** (see "Step 7"). `.ctors`/`.dtors`: add the 111 missing entries and keep retail order (list the objects in order in `kh2.ld`). | 1 day | no |
| 8 | **Done 2026-12-04** (see "Step 8"). Alignment: record the real alignment of every section. VU/DMA data and `lq` targets need 16. Make the ordered script honour it. Test shifts of 4, 8, 16 and 64 bytes at several places. Also fix the 70 data words that point to data. | 1-2 days | partly (checking ranges) |
| 9 | **Done 2026-12-04** except one function (see "Step 9" below). ELF packer: write `kh2.elf` from the link output alone (headers, `main`, `.reginfo`, overlay section, DVP sections with a rebuilt ovlytab). No SLPM bytes. Compare with `cmp`. | 1-2 days | no |
| 10 | **Done 2026-12-05** (see "Steps 10 and 11"). Switch tools to names: `normalize` becomes "pack the link output", `fast-link` and objdiff use symbols from the link, `layout.tsv` becomes a report. Keep a "compare with retail" check that only reads SLPM. | 1-2 days | partly |
| 11 | **Automated half done 2026-12-05** (`make shift-proof`, see "Steps 10 and 11"). Proof: grow a function in a real C file, rebuild, `refcheck` shows 0 broken references, and the game boots in an emulator. **Emulator test 2026-12-05: the grown ELF reaches the title screen and the load menu with the overlays rebuilt against it (notes/overlays.md); see "Emulator test" below.** | 0.5 day + human test | no |

Rough total: about 2 weeks of single-agent work plus 3-5 helper-days of parallel work
(steps 3-split, 5 and 6). Steps 1-2 are cheap and already proven by the experiment, so do them first.


## 0x13f9e0 fixed (2026-12-04)

`dk__ObjCamera__collision_2` is now a linked unit (`src/anon/batch_w3906.cpp`, `.rodata@0036adc0`), so its float addresses are relocations. `make pack-check` matches: kh2.elf can be built from the link alone. The function keeps one empty asm with a `$f0` clobber (in the style the file already used) to put the 30.0 load after `li 1`.


## Step 7 and the step 4 leftover (done 2026-12-05)

- **.ctors/.dtors.** `src/data/ctors_dtors.ld` already lists every entry in retail order (it was
  written for "all data from source"): 98 entries are the units' own `.ctors`/`.dtors` input sections
  (`KEEP(unit.o(.ctors))`), 109 are `LONG(ABSOLUTE(func))` for units whose source writes the static
  init/exit function as a plain function, plus the head and end words. So 141 + 70 words, the same as
  retail. What was left were the two fixed addresses. Now `.ctors` starts at `__kh2_ordered_end` and
  `.dtors` follows it directly. `link-sections` writes `__kh2_ordered_end`: in the normal build it is
  0x37a4b4 (every section there has its retail address anyway); in ordered mode it is the end of the
  last placed section. The Makefile no longer edits the file with `sed` for the shift test.
- Check: in `make shift-test` (grow 0x100228 by 16) `.ctors` moves from 0x37a4b4 to 0x37a4c4, and all
  207 entries point to the same function as in the ungrown link, 16 bytes later.
- **unit_002b6678.cpp** is now built `-O0 -G8` (row in `linked_units.tsv`) with no `$28` in the
  source. The two globals are `extern s32 D_00378ad8`, `D_00378adc` and the two short strings are
  `extern char D_00378ac8[6]`, `D_00378ad0[5]`, each with an `__asm__(".extern name, size")` line so the
  assembler knows they are small (as in `unit_002b823c.c`). That gives 9 GPREL16 relocations.
  `D_0032b920` is an unsized array so it stays `lui`-addressed. The strings stay in the data file, so
  no data had to be cut out. The delay-slot problem went away: gas does not move these gp loads into
  the `jal` slot either. Still matching.
- Note: in a tree without the local data files (`src/data/data_*`), the data names (for example
  `D_00378ad8`, the `.rodata` targets of many units) stay numbers, and `make shift-test` reports about
  2,029 `reloc-broken` `lui` pairs whose target did not move (base = grown target). That comes from the
  missing data, not from the code. With the local data they become `ADDR + offset` names.

## Step 6 (mostly done 2026-12-05)

- The 4 gap functions were already linked units (`src/sdk/libkernl_00366450.c`, `libkernl_00366824.s`,
  `libkernl_00366dd0.c`, `libkernl_00366fd8.s`, see notes/data.md).
- No section has the `:nocopy` mark any more (the typeinfo sections were fixed in the data commit).
- 7 of the last 10 function-path functions are now linked units (rows in `linked_units.tsv`, flags
  `-G0`, no data sections): `sdk_w2374.c` (0x366390), `sdk_w2377.c` (0x366570), `sdk_w2396.c`
  (0x366640), `sdk_w1330.c` (0x3669c8), `batch_w1.cpp` (0x366db0), `sdk_w2395.c` (0x366df8),
  `sdk_w2385.c` (0x3672e8). Each file held only that one function, so no source change was needed.
- `retarget_local_data_refs` is gone from `tools/build_elf.py`: no function needed it any more. A
  function-path function that links longer than its slot is now a build error (it used to be cut short).
- Left: 3 functions on the function path (`.kh2cxx_<addr>`). They are explicit template
  instantiations, so gcc puts them in `.gnu.linkonce.t.<name>` and not in `.text`, and other objects
  that come earlier in the link (for example `magic.cpp`, whose destructor calls it) have the same
  linkonce copy, which the linker keeps instead:
  `src/yasui/libys/magiclist.cpp` (0x31f298, `LIST<YS::MAGIC>::Remove`),
  `src/yasui/libys/itemeffectlist.cpp` (0x3204c8), `src/anon/attractlist.cpp` (0x3216c8).
  They link as they are (no patching). To make them units, `link-sections` would need to place
  `KEEP(*(.gnu.linkonce.t.<name>))` in the unit's section; that is the same thing the function path
  does today, so it was not done.
- Local data: `make local-data` (notes/data.md) makes the data files from your own copy, so
  `make pack-check` matches again on a fresh clone.
- `make shift-test` needs the local data too. Without it the data names are fixed addresses
  (`PROVIDE` in `symbols.ld`), so a grow shows about 2,000 `reloc-broken`. With local data (2026-12-05,
  default grow 0x100228:16): 1738 of 1744 sections moved, 0 reloc-broken, alignment 0, 14 hardcoded in
  9 objects, none in the 7 new units. The 14: `lui` pairs in `unit_00128480.cpp` (0x200000),
  `unit_002793b0.cpp` +0x18c (0x35f230, a real data address written as a number in the C code) and
  `unit_002b2a18.cpp` +0x64 (0x374cd8); data words that look like addresses in `unit_001a2a50.cpp` and
  `unit_00242478.cpp` (.rodata), and 6 words in the generated data files (0x114428, 0x16d700,
  0x1f5100, 0x1f5400, 0x1e9c00, 0x3256c0). Most look like numbers; the `lui` ones are step 5 work.
- Once, ee-ld crashed (segfault) inside `make shift-test` with 8 builds running on the machine; the
  same link run again by hand and a second `make shift-test` worked. If it happens, run it again.

## Steps 10 and 11 (2026-12-05)

**Step 10: the tools think in names.**
- With local data (`make local-data`), `make` now packs the link output: a full link, then
  `tools/pack_elf.py pack` writes `kh2.elf`. The build does not read `SLPM_666.75` at all. The fast
  link is not used in this mode (pack needs the whole link).
- Without local data (a fresh clone) nothing changed: fast link or full link, then `normalize` pastes
  the link output into a copy of `SLPM_666.75`. That is still needed, because the game data is not in
  the repository.
- The one check that reads `SLPM_666.75`: `make verify` (the default goal, prints `MATCHED!`) and the new
  `make retail-check` (`pack_elf.py compare` lists the first differences by section, then `cmp`; prints
  `RETAIL MATCHED!`).
- `tools/common.py load_link_addr_map()`: every placed section is named after its retail start
  (`.kh2unit_ADDR`, `.kh2cxx_ADDR`, `.kh2data_ADDR`), so a retail address maps to "where the link put
  it" = `ADDR(section) + offset`. objdiff now reads the built bytes there (the retail bytes still come
  from the retail address). In a matching build both are the same address.
- `fast-link` places each function of a changed object where the last full link put it (by the symbol
  name in `out/linked.tmp.elf`), not where `layout.tsv` says. A name that is not unique, a new function
  or a size change takes the full link. Two old bugs made the fast link dead: `link-sections` rewrote
  `cxx_sections.ld` on every build (fast link saw a new time stamp and gave up), and `normalize` wanted
  `.ctors` in the fast link's output. Both are fixed; touching `src/anon/attractlist.cpp` now takes the
  fast link and still gives `MATCHED!`.
- `layout.tsv` is a report now, not a placement input for the units: `make layout-report`
  (`build_elf.py layout-report`) writes `out/generated/layout_report.tsv`: for every retail function the
  link address, how far it moved, the function symbol at that address and its source. On the normal
  build: 0 moved. `layout.tsv` is still the list of retail functions (objdiff cuts the retail side with
  it, `gen_data.py` leaves function bytes out with it) and still gives the address of the 3
  function-path functions (`.kh2cxx_<addr>`) in the default link.

**Step 11: the proof (automated half).** `make shift-proof` (needs `make local-data` and a build;
the exact steps are in `tools/shift_proof.sh`):
1. Copies `src/anon/unit_0010f338.cpp` to `out/shift_proof/` and grows `kn__Friend__getEmergencyTarget`
   (0x10fb08, the last function of the unit) with a volatile store of the value it reads back into the
   same field. The unit's own compile command (`make -n`) builds the copy. The source is never changed.
   Result: the unit's `.text` is 8 bytes longer.
2. Links twice in ordered mode (`link-sections --ordered`): the normal objects, and with the grown
   object. The normal ordered link, packed, must be byte for byte `kh2.elf`.
3. `refcheck` (normal link vs grown link) and `layout-report` of the grown link. The script stops if a
   relocation broke.
4. Packs `out/shift_proof/kh2_grown.elf`.

Result (2026-12-05): 1,701 of 1,744 sections moved (901 by 8, 800 by 16: 16-aligned sections take 8 bytes
of padding), 0 off their alignment phase, 105,132 relocations checked, **0 reloc-broken**, 7 hardcoded,
all known:
- `unit_002793b0.cpp` +0x18c: `lui 0x36` + offset to `D_0035f230` (`cm_ability_work`, written as inline
  asm in `FUN_002793b0`). **A real wrong address in the grown ELF**: after the shift it reads 16 bytes
  before the table. The name suggests the camp menu ability list (so expect trouble there, see below).
  Fixed 2026-12-05 (relocations now); `make shift-proof` with local data then shows 6 hardcoded rows, all numbers.
- Numbers, not addresses: `unit_00128480.cpp` 0x200000 (a flag bit), `unit_001a2a50.cpp` .rodata
  0x1a0000 (a `u16` table), `unit_00242478.cpp` .rodata 0x00340033 / 0x00310030 (UTF-16 digit pairs, 4 rows).

**What a person must test** (the half a script cannot do):
1. `make local-data`, `make -j8`, `make shift-proof`.
2. Boot `out/shift_proof/kh2_grown.elf` in PCSX2 with your KH2 disc image (for example "Run ELF" with
   the ISO set as the CD, or put the ELF in a copy of the ISO as `SLPM_666.75`). Never share this file.
3. Check: the title screen, start or load a game, walk, fight, open a menu, a cutscene, a world change.
   Opening Camp menu -> Abilities may misbehave because of the `D_0035f230` row above (if it does, that
   confirms the row is real; fixing it is step 5 work).
4. For comparison boot `kh2.elf` (the normal build) the same way.
5. Write the result here (date, what worked, what broke).

**Emulator test, 2026-12-05 (PCSX2, Japan ISO, `-elf`): the grown ELF does not reach the title screen.**
Two causes, found in this order:
1. *Fixed.* The crash about 0.25 s after start (`Unknown R5900 SPECIAL: 01000001`, then a kernel TLB
   miss at 0x80081000) came from the libkernl kernel-patch tables. They are `(syscall, handler)` word
   pairs inside the hand-written `.s` blobs, in an `"ax"` (code) section, and their handler addresses
   were numbers: `src/sdk/libkernl_00366824.s` 0x366954 `0x0030f0e0` and 0x36696c `0x0030f250`,
   `src/sdk/libkernl_00366fd8.s` 0x3670dc `0x0030f500`. `_InitSys`/`InitOsd` hand them to the
   kernel (syscall 0x5a = kCopy), so after the shift the kernel copied 8 bytes into the wrong function
   and ran data. They are now `.word func_0030f0e0` / `func_0030f250` / `func_0030f500` (relocations;
   the normal build is unchanged). refcheck never saw them: it scans words only in non-`.text`
   sections. New refcheck kind `text->code`: a word in a `.text` section that is the start of a
   function (SPECIAL opcode range, not a sll/srl/sra with rs = 0, which are real code). Before the fix it
   lists exactly these 3 rows; after it, 0.
2. *Not fixed: a design limit, not a bug in the build.* With fix 1 the grown ELF runs about 3.4 s and
   then jumps to 0x2610f484 (`Jump to unmapped recLUT page`). The overlays are the cause. The game loads
   code files from the disc (`OVL.IDX`/`OVL.IMG`: `ovl_movie.x`, `ovl_title.x`, `ovl_gumibattle.x`,
   `ovl_gumimenu.x`, `ovl_shop.x`) to 0x1f18000 (`YS__FILE__ReadBackReserved`, mode 2, then
   `func_01f1801c`). They are already linked: plain code with absolute `jal`s and `lui` pairs into
   the main ELF, with no relocations. Calls into code after 0x10fb08: `ovl_movie.x` 152 (the opening
   movie, loaded at boot), `ovl_title.x` 654 (+55 lui pairs), `ovl_gumibattle.x` 1,425,
   `ovl_gumimenu.x` 915, `ovl_shop.x` 1,806. A check that grows the last function of
   `unit_002eaf38.cpp` (0x2eb7xx, so only the end of the code and the data move) crashes later, at
   pc=0x1f1a440, which is inside the overlay. So **any** shift of the main ELF breaks the overlays, and
   no grow point reaches the title screen. Ways forward (a decision for the owner): (a) relocate the
   overlays when they load (a table of old to new addresses made by the build, used by the loader only
   in shifted builds); (b) decompile/rebuild the overlays and link them against the new ELF (a local
   patched disc image is then needed); (c) keep every function and variable the overlays use at its
   retail address (pinned sections; the grow must then fit in slack).
Other numbers found while checking (not boot problems, still wrong after a shift; the generated data files
write them as numbers because they point into the middle of an object): `D_0032b914` = 0x37a6ec
(`.dtors` + 4, the crtstuff dtor cursor, used at exit), `D_0035ed18`/`D_0035ed1c` = 0x371a30/0x371a40
(the strings "he_co.2ld"/"he_co2.2ld" in `unit_00242478` .rodata). Unclear: `D_0036e640` = 0x32faf4.

**Emulator test, 2026-12-05, second run: the grown ELF reaches the title screen and the load menu.**
Three more fixes were needed:
1. The overlays. `tools/ovl.py` rebuilds the five disc overlays as source linked against the main ELF
   (notes/overlays.md). Against the normal link they are the retail bytes. Against the grown link,
   `verify` finds 0 problems. The test uses a locally patched copy of the disc.
2. The pad buffer alignment. With the overlays fixed, the grown ELF showed "no analog controller"
   instead of the title screen. `pad_ports` (0x34d3c0) holds the libpad2 socket buffers, and
   `scePad2CreateSocket` refuses a buffer that is not 64-byte aligned. The grown link moved it by 16.
   `section_align.py` now records a new kind, `cache=64`: a data object of 64 bytes or more at a
   64-aligned address keeps its 64-byte phase. Six sections got align 64 in section_align.tsv.
3. A wrong symbol in the source. `unit_00142c90.cpp` read `dk_octree_draw_file` and
   `dk_octree_coll_file` as `D_00350000 - 0x7800` and `- 0x77fc`. That worked only while both
   symbols moved by the same amount. After the alignment change they did not, and refcheck reported
   6 broken relocations. The source now uses the two real names.

The three data words from the first run are relocations now (`tools/gen_data.py`: a 4-aligned place
inside a linked unit's .rodata or inside .ctors/.dtors becomes `symbol+offset`). `D_0032b914` is
`__DTOR_LIST__+0x4` (`__CTOR_LIST__` and `__DTOR_LIST__` are new symbols in src/data/ctors_dtors.ld).
`D_0035ed18` and `D_0035ed1c` are `D_003719e8+0x48` and `+0x58`. `D_0036e640` (0x32faf4, inside
`save_data`) stays a number: it is not clear that it is an address.

**Emulator test, 2026-12-05, third run (scripted key presses, new game):** the grown ELF starts a new
game, plays the opening movie (ovl_movie) and goes on to the in-engine intro. Found and fixed: the
VU microcode in main (the 7 DVP programs, 14 overlays listed in src/elf/elf_sections.s) had words
that happen to equal function or label addresses, and gen_data.py wrote them as relocations, so a
grown build changed the microcode ("microVU1: Unknown Micro VU opcode called" at the intro, then
garbage). gen_data.py now never relocates inside those ranges (`vu_microcode_ranges()`).
Still open: pressing Start during the first event calls Tz__CampMenu__Start with an id that
campmenu_find_entry does not know (TLB miss at Tz__CampMenu__Start+0x68, null entry); the normal
ELF shows the event pause menu there. Cause not found yet. Fixed after that run: `D_0036e640` (0x32faf4 = save_data+0x3fc4, the battle report counters, read by
battle_report_counter_get) is a real pointer; gen_data.py relocates it (FORCED_PTR_WORDS), and
battle_report_counter_inc reads it by name instead of `D_00370000 - 6592`.

At the end run `make local-data-clean` (the local data files must never be committed).

