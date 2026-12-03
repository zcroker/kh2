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
     data, remove the mark. 14 sections have the mark today (see "What is left").

2. **Data units.** A file that holds only data for one fixed address range (no functions). The list
   is `data_units.tsv` at the repo root:

   ```
   source                    start     end
   src/data/data_00352bd0.s  00352bd0  00354bd0
   ```

   The build compiles or assembles the file and links it at its address. Then it copies the linked
   bytes into `kh2.elf`. If a byte differs from the retail game, the build stops. Pointers in the data are real
   relocations (`.word func_00113a40`, `.word D_00330000`), so the linker fills them in. That is what
   will later let us move code and data.

Today `src/data/` has 20 files that cover every data byte of 0x325bd0-0x366390 and
0x367418-0x37a4b4 that no linked unit owns.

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
  units, and the rows already in `data_units.tsv`.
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

1. Delete its row from `data_units.tsv` and delete the file.
2. Run `python3 tools/gen_data.py <start>-<end> --add` with the old row's range. It leaves out the new
   unit's sections by itself.
3. `make`. It must print `MATCHED!`.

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
- The file goes in `data_units.tsv` like the `.s` (same `start`/`end`), with the `.c`/`.cpp` name.
  It is built with the normal `CFLAGS`/`CXXFLAGS` of the Makefile. Delete the `.s`.
- A plain-range C file (no section attributes) also works: its `.data`, `.rodata`, `.sdata`... are
  placed at `start` in file order. Then the `-G` size, `.bss` for zero values and the order of the
  sections all matter, so the section attribute way is easier.
- Moving data into a linked unit: define the variables in the unit's source, list the section in the
  unit's `sections` column, then remake the data file as above.

## What is left (still copied from SLPM_666.75)

Numbers are bytes of the file image 0x100000-0x37a800 (2,598,912 bytes).

- Functions (copied from the link as before): 2,254,156.
- Data from linked units' data sections: 130,829 (532 sections match. 4 more sit in the .bss area).
- Data from data units (`src/data`): 210,791.
- Still from SLPM: 3,136:
  - 496 bytes in the 14 `:nocopy` unit sections:
    - The typeinfo vtables of `src/libsupc++/tinfo.cpp`, `eh_personality.cpp` and `eh_exception.cpp`.
      They point to typeinfo objects that are linked in `.cxx_rodata`, not at their game address.
    - Floats that are one unit in the last place off: `unit_002eaf38.cpp`, `unit_00117778.cpp`.
    - Wrong initial values: `src/tozawa/crc.cpp` 0x35ecbc, `src/harata/libdk/talkcamera.cpp` 0x34aa10,
      `unit_002a8330.cpp` 0x374c18, `unit_002ef6b0.cpp` 0x376210.
  - 844 bytes: `.ctors` 0x37a4b4-0x37a6e8, `.dtors` 0x37a6e8-0x37a800. The linker's `.ctors`/`.dtors`
    tables (built from the units' entries) are not in the game's order and are shorter, so they are not
    copied yet.
  - About 1,800 bytes of small gaps between functions: 4-byte alignment padding (zeros) and a few
    unwritten gap functions (0x366450-0x366570, 0x366824-0x3669c8, 0x366dd0-0x366df8,
    0x366fd8-0x3672e8). These belong to code linking, not to data.
- The ELF header, program headers and section table also still come from SLPM.
