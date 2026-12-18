# Sections of the retail ELF that are not in the link: the DVP overlay sections, the empty
# 'overlay' and '.mdebug.eabi64' sections. `make pack-check` assembles this file; tools/pack_elf.py packs them.
# See notes/shiftable.md, step 9.
#
# The game has 7 VU microcode programs. Each one sits in main (in the data files) as VIF
# packets: an MPG header (VIF code), then up to 0x800 bytes of microcode (256 instructions), then the
# next header, and so on. Sony's dvp tools cut each program into 0x800-byte overlays, one section
# each, named .DVP.overlay..<vma or unknvma>.<hash>.<line>.<index>.
# - .DVP.ovlytab: one entry per overlay: the name (offset in .DVP.ovlystrtab), the address of
#   its microcode in main (LMA, a relocation: it follows the data if it moves) and the address in
#   VU micro memory (VMA, bytes).
# - .DVP.ovlystrtab: per program a 0 byte, then its overlay names.
# - .DVP.overlay..*: the overlay sections themselves. In the retail file they are all zero bytes;
#   only their sizes matter.
# - overlay: an empty NOBITS section at 0x01f18000, 0x98 bytes, with its own program header
#   (purpose unknown). __kh2_overlay_vma gives its address.
# - .mdebug.eabi64: empty, as in the retail file.

	.globl	__kh2_overlay_vma
__kh2_overlay_vma = 0x01f18000
	.section overlay, "ax", @nobits
	.align	2
	.space	0x98

	.section .mdebug.eabi64, "", @progbits

	.section .DVP.ovlytab, "w", @progbits
	.section .DVP.ovlystrtab, "w", @progbits
ovlystrtab:

# VU program 1: 3 overlay(s)
	.section .DVP.ovlystrtab
	.byte	0
ovly_name_1_0:	.asciz	".DVP.overlay..0x0.3554102140.7.0"
ovly_name_1_1:	.asciz	".DVP.overlay..unknvma.2121604776.30.1"
ovly_name_1_2:	.asciz	".DVP.overlay..unknvma.1739335321.312.2"
	.section .DVP.ovlytab
	.word	ovly_name_1_0 - ovlystrtab, D_00325c00 + 0x8, 0x0
	.word	ovly_name_1_1 - ovlystrtab, D_00325c00 + 0x810, 0x800
	.word	ovly_name_1_2 - ovlystrtab, D_00325c00 + 0x1018, 0x1000
	.section ".DVP.overlay..0x0.3554102140.7.0", "wx", @progbits
	.space	0x800
	.section ".DVP.overlay..unknvma.2121604776.30.1", "wx", @progbits
	.space	0x800
	.section ".DVP.overlay..unknvma.1739335321.312.2", "wx", @progbits
	.space	0x788

# VU program 2: 5 overlay(s)
	.section .DVP.ovlystrtab
	.byte	0
ovly_name_2_0:	.asciz	".DVP.overlay..0x0.1714750360.7.0"
ovly_name_2_1:	.asciz	".DVP.overlay..unknvma.3779483803.299.1"
ovly_name_2_2:	.asciz	".DVP.overlay..unknvma.891035233.46.2"
ovly_name_2_3:	.asciz	".DVP.overlay..unknvma.3104148915.140.3"
ovly_name_2_4:	.asciz	".DVP.overlay..unknvma.3104148915.491.4"
	.section .DVP.ovlytab
	.word	ovly_name_2_0 - ovlystrtab, D_00327400 + 0x8, 0x0
	.word	ovly_name_2_1 - ovlystrtab, D_00327400 + 0x810, 0x800
	.word	ovly_name_2_2 - ovlystrtab, D_00327400 + 0x1018, 0x1000
	.word	ovly_name_2_3 - ovlystrtab, D_00327400 + 0x1820, 0x1800
	.word	ovly_name_2_4 - ovlystrtab, D_00327400 + 0x2028, 0x2000
	.section ".DVP.overlay..0x0.1714750360.7.0", "wx", @progbits
	.space	0x800
	.section ".DVP.overlay..unknvma.3779483803.299.1", "wx", @progbits
	.space	0x800
	.section ".DVP.overlay..unknvma.891035233.46.2", "wx", @progbits
	.space	0x800
	.section ".DVP.overlay..unknvma.3104148915.140.3", "wx", @progbits
	.space	0x800
	.section ".DVP.overlay..unknvma.3104148915.491.4", "wx", @progbits
	.space	0x360

# VU program 3: 1 overlay(s)
	.section .DVP.ovlystrtab
	.byte	0
ovly_name_3_0:	.asciz	".DVP.overlay..0x0.2676314146.7.0"
	.section .DVP.ovlytab
	.word	ovly_name_3_0 - ovlystrtab, D_00329800 + 0x8, 0x0
	.section ".DVP.overlay..0x0.2676314146.7.0", "wx", @progbits
	.space	0x330

# VU program 4: 2 overlay(s)
	.section .DVP.ovlystrtab
	.byte	0
ovly_name_4_0:	.asciz	".DVP.overlay..0x0.743817772.7.0"
ovly_name_4_1:	.asciz	".DVP.overlay..unknvma.4015768367.308.1"
	.section .DVP.ovlytab
	.word	ovly_name_4_0 - ovlystrtab, D_00329b80 + 0x8, 0x0
	.word	ovly_name_4_1 - ovlystrtab, D_00329b80 + 0x810, 0x800
	.section ".DVP.overlay..0x0.743817772.7.0", "wx", @progbits
	.space	0x800
	.section ".DVP.overlay..unknvma.4015768367.308.1", "wx", @progbits
	.space	0x390

# VU program 5: 1 overlay(s)
	.section .DVP.ovlystrtab
	.byte	0
ovly_name_5_0:	.asciz	".DVP.overlay..0x0.2065756426.27.0"
	.section .DVP.ovlytab
	.word	ovly_name_5_0 - ovlystrtab, kn_vif1_reset_packet + 0x78, 0x0
	.section ".DVP.overlay..0x0.2065756426.27.0", "wx", @progbits
	.space	0x40

# VU program 6: 1 overlay(s)
	.section .DVP.ovlystrtab
	.byte	0
ovly_name_6_0:	.asciz	".DVP.overlay..0x0.3867744864.35.0"
	.section .DVP.ovlytab
	.word	ovly_name_6_0 - ovlystrtab, ppp_vif1_preset_packet0 + 0x28, 0x0
	.section ".DVP.overlay..0x0.3867744864.35.0", "wx", @progbits
	.space	0x5c8

# VU program 7: 1 overlay(s)
	.section .DVP.ovlystrtab
	.byte	0
ovly_name_7_0:	.asciz	".DVP.overlay..0x0.633986788.36.0"
	.section .DVP.ovlytab
	.word	ovly_name_7_0 - ovlystrtab, ppp_vif1_preset_packet1 + 0x28, 0x0
	.section ".DVP.overlay..0x0.633986788.36.0", "wx", @progbits
	.space	0x648
