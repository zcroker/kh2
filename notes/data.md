# Game data: what is in the repository and what is not

The game's data (tables, strings, constants, microcode, images) is **not** part of this repository.
The build copies those bytes from your own `SLPM_666.75`, and it still checks that every byte of the
result matches. Data labels named by address (`D_xxxxxxxx`) get their addresses from the build
(`write_symbols_ld` in `tools/build_elf.py`).

## Local data: `make local-data`

`make local-data` makes the data files from your own `SLPM_666.75`:

1. It deletes the old local files (`src/data/data_*`, `data_units.local.tsv`).
2. If there is no built tree yet, it runs a normal build first (`tools/gen_data.py` needs
   `out/linked.tmp.elf` and `out/generated/symbols.ld`).
3. It runs `python3 tools/gen_data.py 325bd0-366390 367418-37a4b4 --add`. This writes 20
   `src/data/data_<addr>.s` files and lists them in `data_units.local.tsv`.
4. It builds again. Now the data comes from these files (the build still checks every byte).

The build reads `data_units.tsv` (tracked, only the two `text_pad` files) and also
`data_units.local.tsv` if it exists. Both the data files and `data_units.local.tsv` are git-ignored.
Never commit them, and never copy anything from them into a tracked file.

After `make local-data`, `make pack-check` prints `PACK MATCHED!`: the whole `kh2.elf` is built from
the link alone. Without local data the normal `make` still works (the data bytes come from your
`SLPM_666.75`), but `make pack-check` does not match.

With local data, the normal `make` also builds `kh2.elf` this way (since step 10 of notes/shiftable.md):
a full link, then `tools/pack_elf.py` writes the file from the link. `SLPM_666.75` is then only read by
the checks (`make verify`, `make retail-check`).

`make local-data-clean` deletes the local files and builds again without them.

`tools/gen_data.py ... --add` always writes its rows to `data_units.local.tsv`, never to
`data_units.tsv`.

The rest of this file describes how data units work when you generate them locally.

# Data units: building the game data from source

Before this change, every byte of `kh2.elf` that was not a function came straight from `SLPM_666.75`.
Now the initialized data comes from source files too. The build still checks that every byte is the
same as in the retail game.

## Two kinds of data source

1. **Data sections of linked units.** A row of `linked_units.tsv` lists the unit's data sections in the
   `sections` column (`.data@00351eb8,.rodata@0036a9ec`). The linker puts each one at its address, and
   `normalize` (in `tools/build_elf.py`) copies it into `kh2.elf`. If its bytes differ from the retail
   bytes, the build stops and prints the address and the first different bytes.
   - `.bss` / `.sbss` sections are never copied (they have no bytes in the file).
   - A section that sits in the game's `.bss` area (above 0x37a800) has no file bytes either. The
     build does not copy it. If it holds non-zero bytes, the build prints a warning.
   - `:nocopy` after the address (`.rodata@003760e0:nocopy`) links the section at its address but does
     not copy or check it. Use it only for a section whose bytes are still wrong. After you fix the
     data, remove the mark. No section has the mark today.
   - C++ typeinfo objects and type names (`.gnu.linkonce.d._ZTI...`, `.gnu.linkonce.r._ZTS...`) are
     listed like any other section. List each one in the row of the first unit in link order that
     defines it: the linker keeps only that copy of a linkonce section and drops the others. If it is
     not listed, it lands in `.cxx_data`/`.cxx_rodata` and the vtables that point at it differ.

2. **Data units.** A file that holds only data for one fixed address range (no functions). The list
   is `data_units.tsv` at the repo root (plus the git-ignored `data_units.local.tsv` for files made from your own copy):

   ```
   source                    start     end
   src/data/data_00352bd0.s  00352bd0  00354bd0
   ```

   The build compiles or assembles the file and links it at its address. Then it copies the linked
   bytes into `kh2.elf`. If a byte differs from the retail game, the build stops. Pointers in the data are real
   relocations (`.word func_00113a40`, `.word D_00330000`), so the linker fills them in. That is what
   will later let us move code and data.

After `make local-data`, `src/data/` has `.s` files that cover every data byte of 0x325bd0-0x366390
and 0x367418-0x37a4b4 that no linked unit owns (before the data was removed from the repository,
these were 20 hand-made C files). Two tracked `.s` files (`text_pad_00100000.s`, `text_pad_00366acc.s`) hold the zero bytes between code
sections (alignment padding before units, and the 28 bytes before `_start`).

## .ctors and .dtors: src/data/ctors_dtors.ld

The tables at 0x37a4b4 (`.ctors`, 141 words) and 0x37a6e8 (`.dtors`, 70 words) are written by a
linker script fragment, `src/data/ctors_dtors.ld`. The Makefile pastes it into `kh2.ld` at the
`@CTORS_DTORS@` line. Each table is `0xFFFFFFFF`, the entries in address order, then `0`:

- `KEEP(out/build/<unit>.o(.ctors))`: the entry gcc wrote for a unit with static constructors. It
  points at a local `_GLOBAL__I_...` function, so only the unit's own section can refer to it (98
  entries in both tables).
- `LONG(ABSOLUTE(func_...))`: the unit source has the init/exit function as a plain function and no
  entry of its own (109 entries). ee-ld 2.12 writes a bare symbol in `LONG()` as its offset inside
  its section, so `ABSOLUTE()` is needed.
- The head and end words are crtbegin/crtend markers. No unit holds them, so they are `LONG`s.

`normalize` copies both tables after every link and stops if a byte differs. A unit that gains a
`.ctors`/`.dtors` entry must be added at its place (by address): the catch-all `KEEP(*(.ctors))`
puts it at the end, the table gets too long and the build stops. Changing `kh2.ld` or this file
makes the next build a full normalize.

## How a data unit is linked

- The file can put its bytes in sections named `.data.<address>` (8 hex digits, for example
  `.section .data.00352bd0, "aw"`). Each such section is linked at the address in its name. One file
  can have several of these "chunks". The holes between them belong to linked units. All chunks must
  be inside the row's range (from `start` to `end`). `tools/gen_data.py` always writes files like this.
- A file without `.data.<address>` sections is one plain range: all its `.data`, `.rodata`,
  `.sdata`, `.lit4`, `.lit8` sections (in file order) go at `start` and must be exactly `end - start`
  bytes.
- If a data chunk overlaps a unit's text, a unit's data section or another data chunk,
  `link-sections` stops with an error. (The linker runs with `--no-check-sections`, so it does not
  find overlaps.)
- A changed data unit always takes the full link (no fast link).

## Make or remake data files: tools/gen_data.py

Needs a built tree (`make` once). Then for example:

```bash
python3 tools/gen_data.py 352bd0-354bd0 --add      # writes src/data/data_00352bd0.s, adds the row
python3 tools/gen_data.py 325bcc-366390 367418-37a4b4 --dry-run   # only shows the split
make
```

What it does:
- Leaves out what others own: functions in `layout.tsv`, the text ranges and data sections of linked
  units, and the rows already in `data_units.tsv` and `data_units.local.tsv`.
- Cuts the rest into files of about 8 KB (`--split`), at labels.
- Puts a label at every address that something points at: `lui`+`addiu`/`lw`/`sw`... pairs and
  `$gp`-relative accesses (gp = 0x37a800) in the code, and words in the data. Labels are global and use
  the names in `out/generated/symbols.ld`, else `D_<address>`.
- Writes these items:
  - `.word name` for a word that points to a function or a label. For a place inside a function (for
    example a jump table entry) it writes `.word name+0x10`.
  - `.word 0x...` for other words.
  - `.asciz` or `.ascii` for text. Shift-JIS bytes are octal escapes, with the decoded text as a comment.
  - `.space N` for runs of zeros, and `.byte` for the rest.
- Some chunks start at an address that is not a multiple of 4. These chunks use `.4byte`, not `.word`.
  The reason: ee-as adds padding before a `.word` to align it. `.4byte` never adds padding.

Running it twice over the same range gives the same file.

## When a new linked unit takes over some data

If a new row of `linked_units.tsv` lists a data section that a `src/data` file still holds, the build
stops with an "overlaps" error. Then remake that data file:

1. Run `make local-data` again. It makes all the files new and leaves out the new unit's sections
   by itself.
2. Or by hand: delete the file's row from `data_units.local.tsv` and the file, then run
   `python3 tools/gen_data.py <start>-<end> --add` with the old row's range, then `make`.

The same steps work after you rename things: `tools/rename_fn.py` already renames names inside
`src/**/*.s`, so data files follow function renames.

## Turning a .s data file into C

The bytes and the relocations must stay the same. Rules:

- Keep each chunk: put every variable of a chunk in that chunk's section, in address order:

  ```c
  #define AT(a) __attribute__((section(".data." #a)))
  extern void func_00113a40(void);
  int  D_00352bd0 AT(00352bd0) = 1;
  char D_00352bd4[3] AT(00352bd0) = "ab";
  void (*D_00352bd8)(void) AT(00352bd0) = func_00113a40;   /* a relocation, like .word func_00113a40 */
  ```

  With the section attribute, gcc keeps the variables in source order, and `-G8` / `.sdata` and
  "zero goes to .bss" do not matter. Do not mix `const` and non-`const` variables in one section (gcc
  stops with "section type conflict"). Leave out `const`, or use two chunks.
- Alignment: gcc pads between variables to their natural alignment. Sometimes it also gives the whole
  section a bigger alignment (for example 8). If the chunk's address is not a multiple of that, the
  linker pads in front of it. Both show up as an "is 0x.. bytes" or "differs" error. The usual fix: gcc
  raises arrays to 8-byte alignment, so add `__attribute__((aligned(4)))` (or the real alignment) to
  each array. Otherwise, do one of these:
  - Split the chunk at the right place.
  - Keep the odd bytes before the first aligned address in the `.s` file.
  - Use byte arrays.
- The file goes in `data_units.local.tsv` like the `.s` (same `start`/`end`), with the `.c`/`.cpp` name.
  It is built with the normal `CFLAGS`/`CXXFLAGS` of the Makefile. Delete the `.s`.
- A plain-range C file (no section attributes) also works: its `.data`, `.rodata`, `.sdata`... are
  placed at `start` in file order. Then the `-G` size, `.bss` for zero values and the order of the
  sections all matter, so the section attribute way is easier.
- Moving data into a linked unit: define the variables in the unit's source, list the section in the
  unit's `sections` column, then remake the data file as above.

## What is left (still copied from SLPM_666.75)

Numbers are bytes of the file image 0x100000-0x37a800 (2,598,912 bytes).

- Functions and other code sections (copied from the link as before): 2,255,712.
- Data from linked units' data sections: 131,621 (all match, none `:nocopy`. 4 more sit in the
  .bss area).
- Data from data units (`src/data`): 210,735 (including 248 zero padding bytes between code).
- `.ctors`/`.dtors` (`src/data/ctors_dtors.ld`): 844.
- The four gap ranges that were the last code bytes still from SLPM (1,532 bytes, no `layout.tsv` row)
  now come from linked units (libkernl kernel-patch code; checked by filling them with 0xa5 in the base
  image before `normalize`: the result still equals SLPM):
  `src/sdk/libkernl_00366450.c` (GetOsdConfigParam2/SetOsdConfigParam2, C),
  `src/sdk/libkernl_00366824.s` (data words + func_00366970/func_003669a8, asm),
  `src/sdk/libkernl_00366dd0.c` (func_00366dd0, T3 alarm timer start, C),
  `src/sdk/libkernl_00366fd8.s` (eret trampoline, user-mode stub, TLB routines, data words; asm).
- No code or data bytes of 0x100000-0x37a800 are copied from SLPM any more.
- The ELF header, program headers and section table also still come from SLPM in the default build.
  `make pack-check` (`tools/pack_elf.py`, notes/shiftable.md step 9) builds the whole file without SLPM.
