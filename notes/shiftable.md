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
- **Left:** `unit_002b6678.cpp` (9 fixed `$28` reads, 3 `register asm("$28")` pins: two globals at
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

## Plan

Rule for every step: `make` still prints `MATCHED!` and `cmp kh2.elf SLPM_666.75` is silent.

| # | Step | Effort | Parallel helpers? |
|---|------|--------|-------------------|
| 1 | **Done 2026-12-04.** `write_symbols_ld`: write every name inside a placed section as `ADDR(section) + offset`, INCLUDE at the end of the script. | 0.5 day | no (one tool) |
| 2 | **Done 2026-12-04.** Optional ordered mode in `link-sections` (as in `shift_exp.py`): the first section has an address, the rest follow, retail gaps as explicit pads. Add a `make shift-test` that grows one unit by 16 bytes and runs `refcheck`. | 1 day | no |
| 3 | **Done 2026-12-04** (one block; the split is open). `.bss` as one moving block: one NOLOAD output section of retail size after the data, names as `ADDR + offset`. Later split it into per-unit `.bss`. | 0.5 day, later split 3+ days | the split: yes, by address range |
| 4 | **Done 2026-12-04** except `unit_002b6678.cpp`. crt0 and `$gp`: `_gp`, `_fbss`, `_end`, stack and heap as linker symbols in `sdk_asm_0010001c.s`. Fix the 14 `$28` reads and 8 C pins. | 0.5-1 day | no |
| 5 | Remove hardcoded addresses: 423 hardcoded references in 137 objects (2026-12-04, by relocations). `out/shift/refcheck.tsv` gives the exact list per object. One object per job, it must still match. | 3-5 helper-days | yes, very well suited |
| 6 | Take the last bytes off SLPM: write the 4 gap functions as asm units, move the 15 function-path functions into units (end `retarget_local_data_refs`), fix the typeinfo `:nocopy` sections. | 1-2 days | yes, small jobs |
| 7 | `.ctors`/`.dtors`: add the 111 missing entries and keep retail order (list the objects in order in `kh2.ld`). | 1 day | no |
| 8 | Alignment: record the real alignment of every section. VU/DMA data and `lq` targets need 16. Make the ordered script honour it. Test shifts of 4, 8, 16 and 64 bytes at several places. Also fix the 70 data words that point to data. | 1-2 days | partly (checking ranges) |
| 9 | **Done 2026-12-04** except one function (see "Step 9" below). ELF packer: write `kh2.elf` from the link output alone (headers, `main`, `.reginfo`, overlay section, DVP sections with a rebuilt ovlytab). No SLPM bytes. Compare with `cmp`. | 1-2 days | no |
| 10 | Switch tools to names: `normalize` becomes "pack the link output", `fast-link` and objdiff use symbols from the link, `layout.tsv` becomes a report. Keep a "compare with retail" check that only reads SLPM. | 1-2 days | partly |
| 11 | Proof: grow a function in a real C file, rebuild, `refcheck` shows 0 broken references, and the game boots in an emulator (a person checks this). | 0.5 day + human test | no |

Rough total: about 2 weeks of single-agent work plus 3-5 helper-days of parallel work
(steps 3-split, 5 and 6). Steps 1-2 are cheap and already proven by the experiment, so do them first.
