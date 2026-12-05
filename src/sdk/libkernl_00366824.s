# Third-party code notice: this file is a routine from Sony Computer Entertainment's PlayStation 2
# Runtime Library that the game links. It is kept as assembly; it is not covered by this project's MIT License.
# libkernl kernel-patch data and code, 0x366824-0x3669c8.
# Range 0x366824-0x366970: data words (zeros, then a table of kernel addresses 0x8000xxxx-0x8001xxxx and
#   (number, handler) pairs) at the end of the previous kernel blob.
# At 0x366970: start of the kernel blob D_00366970 that libkernl copies to 0x80076000 (0x740 bytes, see
#   src/sdk/libkernl_0030f548.c). func_00366970 (runs at 0x80076000): look up a0 in the 6-entry
#   (number, value) table at 0x80076710 and return the value, else 0. func_003669a8: return
#   a1 | 0x10000 if a1 < a0, else a1.
# Transcribed from the retail disassembly; linked as its own unit (was an unwritten gap with no layout.tsv row).
	.set noreorder
	.set noat
	.set nomacro

	.section .text.D_00366824,"ax",@progbits
	.align 2
	.globl D_00366824
D_00366824:
	.word	0x00000000	# 366824
	.word	0x00000000	# 366828
	.word	0x00000000	# 36682c
	.word	0x00000000	# 366830
	.word	0x00000000	# 366834
	.word	0x00000000	# 366838
	.word	0x00000000	# 36683c
	.word	0x00000000	# 366840
	.word	0x00000000	# 366844
	.word	0x00000000	# 366848
	.word	0x00000000	# 36684c
	.word	0x00000000	# 366850
	.word	0x00000000	# 366854
	.word	0x00000000	# 366858
	.word	0x00000000	# 36685c
	.word	0x00000000	# 366860
	.word	0x00000000	# 366864
	.word	0x00000000	# 366868
	.word	0x00000000	# 36686c
	.word	0x00000000	# 366870
	.word	0x00000000	# 366874
	.word	0x00000000	# 366878
	.word	0x00000000	# 36687c
	.word	0x00000000	# 366880
	.word	0x00000000	# 366884
	.word	0x00000000	# 366888
	.word	0x00000000	# 36688c
	.word	0x00000000	# 366890
	.word	0x00000000	# 366894
	.word	0x00000000	# 366898
	.word	0x00000000	# 36689c
	.word	0x00000000	# 3668a0
	.word	0x00000000	# 3668a4
	.word	0x00000040	# 3668a8
	.word	0x00000000	# 3668ac
	.word	0x00000000	# 3668b0
	.word	0x00000000	# 3668b4
	.word	0x00000000	# 3668b8
	.word	0x00000000	# 3668bc
	.word	0x00000000	# 3668c0
	.word	0x00000000	# 3668c4
	.word	0x00000000	# 3668c8
	.word	0x00000000	# 3668cc
	.word	0x800125ec	# 3668d0
	.word	0x800125f4	# 3668d4
	.word	0x80004970	# 3668d8
	.word	0x80004288	# 3668dc
	.word	0x800021b0	# 3668e0
	.word	0x80004e68	# 3668e4
	.word	0x80003f00	# 3668e8
	.word	0x80003e00	# 3668ec
	.word	0x80017400	# 3668f0
	.word	0x8000b8d0	# 3668f4
	.word	0x8000b900	# 3668f8
	.word	0x8000b7a8	# 3668fc
	.word	0x8000b840	# 366900
	.word	0x8000ad68	# 366904
	.word	0x8000aa60	# 366908
	.word	0x8000a060	# 36690c
	.word	0x80002a80	# 366910
	.word	0x80002ac0	# 366914
	.word	0x80005560	# 366918
	.word	0x80012600	# 36691c
	.word	0x80012608	# 366920
	.word	0x00000000	# 366924
	.word	0x0000004a	# 366928
	.word	0x80074138	# 36692c
	.word	0x0000004b	# 366930
	.word	0x80074088	# 366934
	.word	0x0000006e	# 366938
	.word	0x80074350	# 36693c
	.word	0x0000006f	# 366940
	.word	0x800742a8	# 366944
	.word	0xffffc402	# 366948
	.word	0x80074498	# 36694c
	.word	0x0000005a	# 366950
	.word	func_0030f0e0	# 366954 (handler address, relocated)
	.word	0x0000005b	# 366958
	.word	0x80074000	# 36695c
	.word	0xffffc402	# 366960
	.word	0x00000000	# 366964
	.word	0x0000005a	# 366968
	.word	func_0030f250	# 36696c (handler address, relocated)
	.globl D_00366970
D_00366970:
	.globl func_00366970
func_00366970:
	lui	$2,0x8007	# 366970
	move	$5,$0	# 366974
	addiu	$3,$2,26384	# 366978
	nop	# 36697c
L_366980:
	lw	$2,0($3)	# 366980
	bne	$4,$2,L_366994	# 366984
	addiu	$5,$5,1	# 366988
	jr	$31	# 36698c
	lw	$2,4($3)	# 366990
L_366994:
	sltiu	$2,$5,6	# 366994
	bnez	$2,L_366980	# 366998
	addiu	$3,$3,8	# 36699c
	jr	$31	# 3669a0
	move	$2,$0	# 3669a4
	.globl func_003669a8
func_003669a8:
	slt	$4,$5,$4	# 3669a8
	beqz	$4,L_3669bc	# 3669ac
	lui	$2,0x1	# 3669b0
	jr	$31	# 3669b4
	or	$2,$5,$2	# 3669b8
L_3669bc:
	jr	$31	# 3669bc
	move	$2,$5	# 3669c0
	nop	# 3669c4
