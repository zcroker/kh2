# Conventions

This page explains how the source is laid out, how things are named and commented, and how to
change names without breaking the match. It describes what the repository does today. The other
files in `notes/` give the details.

## 1. Names

### Placeholders

- `func_XXXXXXXX`: a function with no name yet. `XXXXXXXX` is its address in the retail
  executable.
- `D_XXXXXXXX`: a data label (table, string, global) with no name yet, at that address. The build
  reads the address out of the name, so a placeholder needs no registry row.
- `field_XXX`: a struct member whose meaning is not known. `XXX` is its offset in hex
  (`field_38` sits at 0x38). Members whose use is known have real names.
- Anchor labels such as `D_00340000` are not real objects. Code uses them only as a base for
  large offsets.

### Functions

- Plain C names in snake_case describe what the body does (`memcpy16`, `table24_find_by_id`).
- C++ methods whose class is known are written `NS__Class__method`: the C++ `::` becomes `__` (`YS__PLAYER__ctor_b` for `YS::PLAYER::ctor_b`,
  `TASK_MANAGER__removeTask`). This flat spelling lets one symbol be declared from any file,
  without the class.
- Some files define real C++ classes (`void MUTEX::lock(s32 index)` in
  `src/yasui/libys/mutex.cpp`). Their symbols are mangled (`_ZN9GAME_MODE7disableEv`), and
  `functions.tsv` lists them under that name.
- `functions.tsv` (repo root) is the registry: one `symbol<TAB>addr` row per function.
  `notes/function_names.tsv` gives the evidence for each name. It also gives a confidence
  (`sure`, `likely`, `medium`, `low`, `confirmed`, `corrected`).

### Data

Named data labels are listed in `data_names.tsv` (`name<TAB>addr<TAB>evidence`). The build binds
each name to its address with `PROVIDE(name = addr)` in the generated linker script. All names are
snake_case. These are the patterns:

| pattern | meaning | example |
|---|---|---|
| `str_<content>` | a string in the executable, named after its text, with `_` for punctuation | `str_bgm_music118_vsb` = "bgm/music118.vsb" |
| `str_tag_<tag>` | a 4-character archive entry tag | `str_tag_stop` |
| `k_<role>` | a constant table (library maths tables: function and original array name) | `k_atanf_atanhi` |
| `jtbl_<function>` | a `switch` jump table whose case labels are all inside that function | `jtbl_drawShipoly` |
| `<class>_vtable` | a virtual table, named after the class whose destructor (or own methods) it holds | `dk_sprite_vtable`, `tz_layout_vtable` |
| `<system>_<role>` | any other global, named after the system that owns it and what it holds | `main_frame_counter`, `ys_window_list` |

Vtable rule (from `notes/data_names.md`): a table gets the name of the class whose destructor
it holds. If it holds no destructor, it gets the name of the one class whose own methods or
overrides it holds. Tables with only placeholder or base-class entries keep `D_XXXXXXXX`.

Every row in `data_names.tsv` gives its evidence. Labels whose role is a guess are left as
`D_XXXXXXXX`. `notes/data_names.md` lists them and says why.

### The `asm("label")` binding

Most declarations of outside symbols look like this:

```c
extern u8 ys_lmplayer_vtable asm("ys_lmplayer_vtable");
void YS__FIELD_COMMAND__set_minigame(u32, void*, u32) asm("YS__FIELD_COMMAND__set_minigame");
extern s32 D_0032ba14_i asm("D_0032ba14");
```

The string sets the object-file symbol exactly. It is there because:

- In a `.cpp` file, a plain declaration gets a C++ mangled name that depends on its parameter
  types. With the label, the symbol is always the registry name.
- Different files or functions can declare the same symbol with different types. All of them
  link to one address.
- A C-side name with a suffix (`D_0032ba14_i`) can be a second view of the same label.

When a symbol is renamed, the string changes with it (both rename tools do this).

## 2. File layout

### Folders

- `src/<name>/` folders (`yasui/libys`, `harata/libdk`, `naka/libkn`, `tozawa`, `ti`, `sasa`,
  ...) follow the original source tree, recovered from the debug symbols of a later build.
  Files in them have their original names (`player.cpp`, `bgm.cpp`).
- `src/anon/` is not an original folder. It holds code whose original file is not known yet.
- `src/common/` holds shared headers such as `types.h`, plus a few game files.
- `src/data/` holds data files and linker fragments.
- `src/sdk/`, `src/libkernl/`, `src/libgcc/`, `src/libsupc++/`, `src/newlib/` hold rebuilt
  library code (Sony's PS2 libraries, GCC's runtime, newlib). Each such file starts with a
  third-party notice. Some of it needs an older compiler (see `notes/linking.md`).
- `notes/SYSTEMS.md` lists the main game systems and the file of each.

### Files in `src/anon/`

- `unit_XXXXXXXX.cpp` (or `.c`): one original source file ("linked unit"). `XXXXXXXX` is the
  address of its first function. Inside, each function often has its own namespace
  (`namespace n001d14e0 { ... }`) with its own declarations. A
  `// ---- <address> from <older file>` line before it says where the code came from.
- `unit_XXXXXXXX_structs.hpp`: the struct views that unit uses.
- `unit_XXXXXXXX_obj.h`: the unit's view of a game object, usually built on a shared base
  header such as `src/yasui/libys/obj_obj.h`.
- `tiny*.cpp` and `batch_*.c/.cpp`: earlier collection files that grouped short functions by
  build options rather than by system. Their code now lives in the unit files. Their header says
  whether they are still built.
- `asm_XXXXXXXX.s`: one function kept as assembly (see section 5).

Struct views of one class that several units share are merged into one header where that is
byte-safe (`notes/structs.md`, section 3).

### `linked_units.tsv`

Each row is one unit compiled as a whole object and linked at its original address. The columns
are:

- `source`: the file.
- `text_start`, `text_end`: its code range (end exclusive, padding included).
- `sections`: its other sections and their addresses (`.data@0032bb28,.bss@003a7b60`).
  `:nocopy` links a section without copying or checking its bytes.
- `flags`: compiler switches for this file only (`-G0`, `-fno-strict-aliasing`, `-O0`, ...).
  `cc=NAME` picks an older compiler from `tools/compilers/`, and `as=ee-as` assembles that
  compiler's output with the main assembler. Neither token is passed to the compiler.

How to convert a file into a unit: `notes/linking.md`.

## 3. Comments

- **System overview.** Every unit and system file starts with a block comment: `System overview:`
  (what part of the game it is), `What it does in the game:`, `Main classes:`, and
  `Connections:` (other systems it calls). Collection files say what they collect.
- **Function comments.** One or two lines above a function or its declarations say what it does
  in game terms, for example `// LM player base constructor: builds a player of kind 8 ...`.
- **Struct members.** Each member has a comment with its offset in hex and what it holds:
  `u32 figure;  // 0x34 digit count, from YS__MATH__GetFigure(max)`. A `typedef char check_...`
  line after the struct checks each offset at compile time.
- **Guesses.** Anything not proven by the code or data says `probably`
  (`(probably the windstorm game)`). Text without that word is backed by the code, the data, or a named
  caller.

### World codes

KH2 names worlds by two-letter codes, in file names (`al_14`, `mu060`), class names
(`YS::PRIZE_TR`, `Ti::MG_ALEscape`) and strings. The retail table is `world_short_names`
(`src/common/world.cpp`, .data 0x33cbb8, strings in .rodata from 0x369f60); the index is the
world id. Read a code with this table, not as an English word (`lk` is not "lock", `tr` is not
"treasure", `wi` is not "window").

| Id | Code | World |
|---:|------|-------|
| 0 | zz | none / debug |
| 1 | es | unused in the retail game |
| 2 | tt | Twilight Town |
| 3 | di | Destiny Islands |
| 4 | hb | Hollow Bastion |
| 5 | bb | Beast's Castle |
| 6 | he | Olympus Coliseum |
| 7 | al | Agrabah |
| 8 | mu | The Land of Dragons |
| 9 | po | 100 Acre Wood |
| 10 | lk | Pride Lands |
| 11 | lm | Atlantica |
| 12 | dc | Disney Castle |
| 13 | wi | Timeless River |
| 14 | nm | Halloween Town |
| 15 | wm | World Map |
| 16 | ca | Port Royal |
| 17 | tr | Space Paranoids |
| 18 | eh | The World That Never Was |

## 4. Renaming safely

Use the tools. Do not rename by hand: names appear in `functions.tsv`, `data_names.tsv`,
`asm("...")` strings, inline assembly, `.s` files, linker files and mangled references.

- `tools/rename_fn.py NAMES.tsv`: renames functions. Rows are `addr<TAB>new_name<TAB>evidence`.
  It updates `functions.tsv` and every file under `src/`. It refuses names that are not plain
  identifiers, keywords, placeholders, or already used.
- `tools/rename_data.py NAMES.tsv`: renames `D_XXXXXXXX` labels in the same way and adds rows to
  `data_names.tsv`. It refuses code addresses and names already in use.
- Both take `--check` to report without writing. After writing, both check that every function
  still resolves to the same source file and, for data, that every new name is bound to its
  address. On failure they undo the change.

**A rename can change the compiled bytes.** gcc's output depends on symbol names in a few
fragile functions: the name goes through the compiler's symbol hashing, and that can move stack
slots or registers. Two data labels needed different names for this reason (`camp_menu_lay`,
`menu_cursor_prio`). So every change, even a rename or a comment-only header edit, needs a full
build:

```sh
rm -f kh2.elf out/generated/objects.mk out/generated/layout_status.tsv
make -j6 2>&1 | tail -3     # must print MATCHED!
cmp kh2.elf SLPM_666.75     # must print nothing
```

The rule is byte-identical output. If it does not match, find the rename that broke it (revert
one at a time) and choose another name.

## 5. What is left

Most functions are plain C/C++. These constructs remain where no plain code gives the same
bytes (`notes/detrick.md`):

- **Register pins** (`register s32 i asm("$16");`): force a variable into one register. Mostly
  two variables that the compiler otherwise puts in each other's registers.
- **Empty asm barriers** (`asm("")`, `asm volatile("" ::: "memory")`): stop the compiler from
  reordering or merging code across that point.
- **`volatile`** on plain memory, to keep the original order of stores. `volatile` on hardware
  registers (`0x1000xxxx`, `0x1200xxxx`) is real and stays.
- **VU0 asm** (`lqc2`, `vmul`, `sqc2`, `lq`/`sq` copies): the original used inline vector-unit
  and 128-bit assembly. It is part of the game, not a trick.
- **Per-file switches** in `linked_units.tsv` that a few functions depend on.

Why some files are still `.s`:

- Sony library and newlib routines that were hand-written assembly in the original
  (`src/libkernl/`, `src/sdk/sdk_asm_*.s`, `newlib_*.s`).
- A few game functions (`src/anon/asm_*.s`, `batch_*.s`) that were never written as C, or whose
  C version does not match yet. Their header says which.
- Padding and section files (`text_pad_*.s`, `elf_sections.s`).
