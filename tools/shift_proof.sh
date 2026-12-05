#!/usr/bin/env bash
# Shiftable step 11, the automated half (notes/shiftable.md): grow one real function, link everything
# in ordered mode, check every reference with refcheck, and pack a bootable ELF for a person to test.
#
# Run it with `make shift-proof` (inside the PS2 docker image, after `make local-data` and a build).
# The source tree is never changed: the grown copy of the source and its object live in out/shift_proof/.
#
# The grown function: kn__Friend__getEmergencyTarget (0x10fb08, the last function of
# src/anon/unit_0010f338.cpp; it is the last one so nothing else inside the unit moves). It gets a
# volatile store of the value it reads back into the same field (harmless; a few more instructions).
# 0x10fb08 is early in the code, so almost all code, all data, .ctors/.dtors and .bss move.
set -euo pipefail
cd "$(dirname "$0")/.."

SRC=${SHIFT_PROOF_SRC:-src/anon/unit_0010f338.cpp}
OLD=${SHIFT_PROOF_OLD:-'u32 kn__Friend__getEmergencyTarget(u8* p) { return ((FrObj*)p)->emergency_target; }'}
NEW=${SHIFT_PROOF_NEW:-'u32 kn__Friend__getEmergencyTarget(u8* p) { u32 v = ((FrObj*)p)->emergency_target; *(volatile u32*)&((FrObj*)p)->emergency_target = v; return v; }'}
DIR=out/shift_proof
OBJ=out/build/${SRC%.*}.o
GSRC=$DIR/$(basename "$SRC")
GOBJ=$DIR/$(basename "$OBJ")
LD=/opt/ps2/gcc/bin/ee-ld
LIBS="-L/opt/ps2/gcc/lib/gcc-lib/ee/3.2-ee-040921 -lgcc"
ELF_SECTIONS_OBJ=out/build/src/elf/elf_sections.o

test -f data_units.local.tsv || { echo "error: needs local data first: make local-data" >&2; exit 1; }
test -f out/linked.tmp.elf -a -f out/link.rsp -a -f "$OBJ" -a -f "$ELF_SECTIONS_OBJ" \
    || { echo "error: build first (make -j8, with local data)" >&2; exit 1; }
mkdir -p "$DIR"

# 1. The grown copy of the source, and its object with the unit's own compile command.
python3 - "$SRC" "$GSRC" "$OLD" "$NEW" <<'EOF'
import sys
src, out, old, new = sys.argv[1:]
text = open(src).read()
if text.count(old) != 1:
    sys.exit(f"shift-proof: the line to grow is not (exactly once) in {src}: {old}")
open(out, "w").write(text.replace(old, new))
EOF
cmd=$(/usr/bin/make --no-print-directory -n -W "$SRC" "$OBJ" | grep -E 'ee-g(\+\+|cc)' | tail -1)
test -n "$cmd" || { echo "error: no compile command for $OBJ" >&2; exit 1; }
cmd=${cmd/ -o $OBJ $SRC/ -I$(dirname "$SRC") -o $GOBJ $GSRC}
eval "$cmd"
old_size=$(python3 -c "import sys; sys.path.insert(0, 'tools'); from build_elf import load_alloc_sections as l; from pathlib import Path; print(sum(s.size for s in l(Path('$OBJ')) if s.name == '.text'))")
new_size=$(python3 -c "import sys; sys.path.insert(0, 'tools'); from build_elf import load_alloc_sections as l; from pathlib import Path; print(sum(s.size for s in l(Path('$GOBJ')) if s.name == '.text'))")
echo "== grown: $SRC .text $old_size -> $new_size bytes (+$((new_size - old_size)))"
test "$new_size" -gt "$old_size" || { echo "error: the grown object is not bigger" >&2; exit 1; }

# 2. Ordered links: the same objects (must give the retail image), and with the grown object.
python3 tools/build_elf.py link-sections --ordered --out $DIR/sections.ld --symbols-out $DIR/symbols.ld --bss-out $DIR/bss.ld
sed -e "/\/\* @CXX_SECTIONS@ \*\//r $DIR/sections.ld" -e '/\/\* @CXX_SECTIONS@ \*\//d' \
    -e '/\/\* @CTORS_DTORS@/r src/data/ctors_dtors.ld' -e '/\/\* @CTORS_DTORS@/d' \
    -e "/\/\* @BSS_SECTION@/r $DIR/bss.ld" -e '/\/\* @BSS_SECTION@/d' \
    -e "s|^INCLUDE out/generated/symbols_link.ld|INCLUDE $DIR/symbols.ld|" kh2.ld > $DIR/ordered.ld
sed -e "s|$OBJ|$GOBJ|g" $DIR/ordered.ld > $DIR/grown.ld
sed -e "s|$OBJ|$GOBJ|g" out/link.rsp > $DIR/grown.rsp
grep -q "$GOBJ" $DIR/grown.ld && grep -q "$GOBJ" $DIR/grown.rsp || { echo "error: $OBJ not in the link" >&2; exit 1; }
$LD --no-check-sections -T $DIR/ordered.ld -T out/link.rsp -o $DIR/ordered.elf -Map $DIR/ordered.map $LIBS
$LD --no-check-sections -T $DIR/grown.ld -T $DIR/grown.rsp -o $DIR/grown.elf -Map $DIR/grown.map $LIBS

# 3. Pack both. The ordered one must be the retail file byte for byte.
python3 tools/pack_elf.py pack --linked-elf $DIR/ordered.elf --sections-obj $ELF_SECTIONS_OBJ --out $DIR/kh2_ordered.elf
python3 tools/pack_elf.py pack --linked-elf $DIR/grown.elf --sections-obj $ELF_SECTIONS_OBJ --out $DIR/kh2_grown.elf
if cmp -s $DIR/kh2_ordered.elf kh2.elf; then echo "== ordered link, nothing grown: same bytes as kh2.elf"; \
else echo "error: the ordered link does not give kh2.elf" >&2; exit 1; fi

# 4. Every reference of the grown link against the normal link.
echo "== refcheck: normal link vs grown link"
python3 tools/refcheck.py out/linked.tmp.elf $DIR/grown.elf --map $DIR/grown.map --list $DIR/refcheck.tsv --top 20 | tee $DIR/refcheck.txt
python3 tools/build_elf.py layout-report --elf $DIR/grown.elf --out $DIR/layout_report.tsv
broken=$(sed -n 's/^broken: [0-9]* hardcoded + \([0-9]*\) reloc-broken.*/\1/p' $DIR/refcheck.txt)
test "$broken" = 0 || { echo "error: $broken relocations broke" >&2; exit 1; }
echo "== hardcoded rows (each must be a known one, notes/shiftable.md): $DIR/refcheck.tsv"
tail -n +2 $DIR/refcheck.tsv | cut -f1,3,5,6 | sort -u
echo "== grown ELF for the emulator test: $DIR/kh2_grown.elf ($(wc -c < $DIR/kh2_grown.elf) bytes; retail 2629364)"
