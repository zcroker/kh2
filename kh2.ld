_start = 0x0010001C;
ENTRY(_start);

SECTIONS {
  /* @CXX_SECTIONS@ */

  /* @CTORS_DTORS@ (src/data/ctors_dtors.ld: .ctors at __kh2_ordered_end, then .dtors; retail 0x37a4b4, 0x37a6e8) */

  /* The values crt0 (src/sdk/sdk_asm_0010001c.s) uses. They follow .dtors and .kh2bss, so they move
     when code or data grows. _gp: the game's gp, the 0x18-byte .reginfo slot right after .dtors
     (retail 0x37a800). _fbss/_end: the range crt0 clears (retail 0x37a818-0x1e4c868). _args: crt0's
     argument block, the first bytes of .bss (0x37a880). _stack/_heap: fixed areas at the top of RAM. */
  _gp = ADDR(.dtors) + SIZEOF(.dtors);
  _fbss = _gp + 0x18;

  /* @BSS_SECTION@ (out/generated/bss_section.ld: .kh2bss, the game's .bss, 0x37a880-0x1e4c868) */

  _args = ADDR(.kh2bss);
  _end = ADDR(.kh2bss) + SIZEOF(.kh2bss);
  _stack = 0x01FE0000;
  _stack_size = 0x00020000;
  _heap = 0x01FC0000;
  _heap_size = 0x00020000;
  _stack_end = _stack + _stack_size;
  _heap_end = _heap + _heap_size;

  . = 0x00400000;
  .cxx_text : {
    *(.text .text.* .gnu.linkonce.t*)
  }

  .cxx_rodata : {
    *(.rodata)
    *(.rodata.*)
    *(.gnu.linkonce.r*)
  }

  /* _gp (above, crt0 sets $gp to it): a linked unit built -G8 (a `-G8` token in its linked_units.tsv
     row) reads small-data globals gp-relative; with this _gp their GPREL16 relocations resolve to the
     original offsets. The function path's own .sdata (short literals) goes to .cxx_sdata (after
     .cxx_bss), inside gp's +-32 KB reach; build_elf.py retargets those immediates by content, not by
     link address. */
  .cxx_data : {
    *(.data)
    *(.data.*)
    *(.gnu.linkonce.d*)
  }

  .reginfo : { *(.reginfo) }

  _edata = .;

  .cxx_bss (NOLOAD) : {
    _cxx_fbss = .;
    *(.sbss)
    *(.sbss.*)
    *(.scommon)
    *(.bss)
    *(.bss.*)
    *(.gnu.linkonce.b*)
    *(COMMON)
    _cxx_end_bss = .;
  }

  /* After everything else: a fixed address here moves no other section. */
  .cxx_sdata 0x00382000 : {
    *(.sdata)
    *(.sdata.*)
    *(.gnu.linkonce.s*)
  }

  /DISCARD/ : {
    *(.MIPS.abiflags)
    *(.comment)
    *(.pdr)
    *(.mdebug*)
    *(.eh_frame)
    *(.gcc_except_table)
    *(.gnu.attributes)
  }
}

/* Names (tools/build_elf.py link-sections, from out/generated/symbols.ld). A name inside a placed
   section is ADDR(section) + offset, so it must come after SECTIONS (ld refuses ADDR forward
   references); the rest are numbers. */
INCLUDE out/generated/symbols_link.ld
