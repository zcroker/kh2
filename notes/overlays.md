# Disc overlays (OVL.IMG) as source linked against the main ELF

The game loads five code files from the disc to 0x1f18000 (`YS__FILE__ReadBackReserved`, mode 2):
`ovl_movie.x` (the opening movie, loaded at boot), `ovl_title.x`, `ovl_gumibattle.x`, `ovl_gumimenu.x`
and `ovl_shop.x`. They live in `OVL.IMG`, and `OVL.IDX` lists them. An `OVL.IDX` row has 16 bytes:
name hash, a 16-bit value, flags and stored sectors, sector offset, size. The files use the game's
backward LZ compression.

Each file is a flat binary that was already linked. It calls and reads the main ELF at fixed
addresses: about 6,100 `jal`/`j`, 270 `lui`, 380 `%lo` uses and a few data words. When the main ELF
moves, those addresses must move with it. `tools/ovl.py` turns each overlay into assembly source.
In that source, every reference into the main ELF is a symbol. The tool then links the source against
a main-ELF link.

Everything this tool reads or writes comes from your own disc and stays in `out/ovl/` (git-ignored).
Do not commit or share it. Do not share a patched disc image.

## Commands

Run `make local-data` and a build first. The overlay sources use the names of the full link.

```
python3 tools/ovl.py extract --iso "<your Japan disc image>"        # -> out/ovl/orig/*.x, OVL.IDX
python3 tools/ovl.py split                                            # -> out/ovl/src/*.s, *.refs.tsv, *.notes.txt
python3 tools/ovl.py link --linked out/linked.tmp.elf --out out/ovl/build_base   # in the PS2 docker image
cmp out/ovl/build_base/ovl_title.x out/ovl/orig/ovl_title.x           # all five: the retail bytes
```

For the shift test, run `make shift-proof` first:

```
python3 tools/ovl.py link --linked out/shift_proof/grown.elf --out out/ovl/build_grown   # docker
python3 tools/ovl.py verify --linked out/shift_proof/grown.elf --built out/ovl/build_grown
python3 tools/ovl.py patch-iso --iso "<disc>" --built out/ovl/build_grown --out <local copy>.iso
```

The `link` command runs ee-as and ee-ld, so run it in the PS2 docker image:
`docker run ... kh2-local/ps2-compiler:... python3 tools/ovl.py link ...`.

The `patch-iso` command copies the disc one time. On APFS, run `cp -c` first to save space. It
compresses each overlay with `tools/ovlcomp.c`, an optimal parse that it builds on first use. It
writes each overlay back at its own place in `OVL.IMG`. The five entries are packed back to back, so
each one must fit in its old sectors. They fit, with 500 to 3,000 bytes to spare.

## How the tool finds the references

- Code. The tool starts at the entry points: the `j` at +0x14, the function at +0x1c, `jal` targets
  and overlay function pointers in the data. It follows calls and branches from there. Then it adds
  every function after the last one found, up to the end of the text block. This finds leaf functions
  that only tables reach. Everything from +0x1c to that end is code. The rest is data.
- `jal` and `j` with a target below 0x1f18000.
- `lui`. The tool follows the control flow inside the function to find the `%lo` uses of the value.
  It follows both paths of a branch and the delay slots. A branch-likely delay slot counts only on the
  taken path. A call drops the caller-saved registers. An addu, daddu or move keeps the value. A spill
  to the stack and its reload keep the value. A `lui` in a delay slot starts on the correct paths. Only
  uses whose value is inside a main-ELF section count. An `ori` makes a number, not an address.
- `$gp`-relative accesses. The overlays have none, but the tool supports `%gp_rel` against `_gp`.
- Data words. A word that is equal to a main-ELF function start or symbol address is a reference.
  Other words only look like addresses, for example pairs of 16-bit numbers or text. They stay numbers
  (`word?` in refs.tsv). The `--data-maybe` option relocates them too.

The `selftest` command runs the same finder on the main ELF's own code. It compares the result with
the real relocations of the objects. Results on 2026-12-05:

| Kind | Right | Extra | Missed |
|---|---|---|---|
| jal/j | 43,218 | 0 | 21 (all outside the main ELF) |
| lui | 22,981 | 14 | 59 |
| %lo | 27,923 | 21 | 89 |

Nearly all misses and extras are in hand-written SDK and kernel assembly. They point to kernel
addresses (0x8007xxxx) or to the 0x1f18000 area.

The `verify` command checks every reference of the built overlays against the main link. A reference
is a section and an offset in the base link, and it must point to the same place in the new link. The
command also makes sure that no other word changed.

## Result (2026-12-05)

- All five overlays rebuild byte-identical from the generated source against the normal link.
- Against the grown link (+8 bytes at 0x10fb08), 5,671 words change and `verify` finds 0 problems.
- PCSX2 runs the grown ELF with a locally patched disc to the title screen and the load menu. Before,
  it crashed at 3.4 s in the opening movie overlay. See notes/shiftable.md "Emulator test".
