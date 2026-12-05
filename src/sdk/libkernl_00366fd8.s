# Third-party code notice: this file is a routine from Sony Computer Entertainment's PlayStation 2
# Runtime Library that the game links. It is kept as assembly; it is not covered by this project's MIT License.
# libkernl kernel-patch data and code, 0x366fd8-0x3672e8 (hand-written assembly: cop0/eret/tlb).
# Range 0x366fd8-0x366ff0: zero words. func_00366ff0 (in the D_00366970 blob, runs at 0x80076680): save ra/sp,
#   set EPC = a0, shift a1..t0 down to v1/a0..a2, set EXL|UM in Status and eret into user mode; the code
#   after it (0x367030) clears the mode bits again and restores ra/sp.
# Range 0x367058-0x3670b0: data (zeros and the 6-entry (number, value) table that func_00366970 reads).
# D_003670b0 (libkernl copies these 0x28 bytes to 0x82000): user-mode stub: set sp to 0x81fc0, jalr v1,
#   then syscall -8 (return to kernel). 0x3670c8-0x367140: data.
# D_00367140 (libkernl copies 0x330 bytes to 0x80075000, see src/sdk/libkernl_00311368.c):
#   func_00367140 table lookup (as func_00366970, table 0x80075300); func_00367178 PutTLBEntry
#   (checks the EntryLo0 cache mode, tlbwr, returns the index from tlbp); func_00367208 SetTLBEntry
#   (index < 48, tlbwi); func_00367248 GetTLBEntry (tlbr); func_00367298 ProbeTLBEntry (tlbp + tlbr).
# Transcribed from the retail disassembly; linked as its own unit (was an unwritten gap with no layout.tsv row).
	.set noreorder
	.set noat
	.set nomacro

	.section .text.D_00366fd8,"ax",@progbits
	.align 2
	.globl D_00366fd8
D_00366fd8:
	.word	0x00000000	# 366fd8
	.word	0x00000000	# 366fdc
	.word	0x00000000	# 366fe0
	.word	0x00000000	# 366fe4
	.word	0x00000000	# 366fe8
	.word	0x00000000	# 366fec
	.globl func_00366ff0
func_00366ff0:
	lui	$26,0x8007	# 366ff0
	sw	$31,27712($26)	# 366ff4
	lui	$26,0x8007	# 366ff8
	sw	$29,27728($26)	# 366ffc
	mtc0	$4,$14	# 367000
	sync.p	# 367004
	move	$3,$5	# 367008
	move	$4,$6	# 36700c
	move	$5,$7	# 367010
	move	$6,$8	# 367014
	mfc0	$26,$12	# 367018
	ori	$26,$26,0x12	# 36701c
	mtc0	$26,$12	# 367020
	sync.p	# 367024
	eret	# 367028
	nop	# 36702c
	mfc0	$1,$12	# 367030
	li	$26,-28	# 367034
	and	$1,$1,$26	# 367038
	mtc0	$1,$12	# 36703c
	sync.p	# 367040
	lui	$26,0x8007	# 367044
	lw	$31,27712($26)	# 367048
	lui	$26,0x8007	# 36704c
	jr	$31	# 367050
	lw	$29,27728($26)	# 367054
	.globl D_00367058
D_00367058:
	.word	0x00000000	# 367058
	.word	0x00000000	# 36705c
	.word	0x00000000	# 367060
	.word	0x00000000	# 367064
	.word	0x00000000	# 367068
	.word	0x00000000	# 36706c
	.word	0x00000000	# 367070
	.word	0x00000000	# 367074
	.word	0x00000000	# 367078
	.word	0x00000000	# 36707c
	.word	0x000000fc	# 367080
	.word	0x80076440	# 367084
	.word	0x000000fe	# 367088
	.word	0x80076440	# 36708c
	.word	0x000000fd	# 367090
	.word	0x800762a0	# 367094
	.word	0x000000ff	# 367098
	.word	0x800762a0	# 36709c
	.word	0x0000012c	# 3670a0
	.word	0x80076488	# 3670a4
	.word	0x00000008	# 3670a8
	.word	0x800766c0	# 3670ac
	.globl D_003670b0
D_003670b0:
	.globl func_003670b0
func_003670b0:
	lui	$29,0x8	# 3670b0
	jalr	$3	# 3670b4
	addiu	$29,$29,8128	# 3670b8
	li	$3,-8	# 3670bc
	syscall	# 3670c0
	nop	# 3670c4
	.globl D_003670c8
D_003670c8:
	.word	0x00000000	# 3670c8
	.word	0x00000000	# 3670cc
	.word	0x00000000	# 3670d0
	.word	0x00000000	# 3670d4
	.word	0x0000005a	# 3670d8
	.word	func_0030f500	# 3670dc (handler address, relocated)
	.word	0x0000005b	# 3670e0
	.word	0x80076000	# 3670e4
	.word	0x000000fc	# 3670e8
	.word	0x00000000	# 3670ec
	.word	0x000000fe	# 3670f0
	.word	0x00000000	# 3670f4
	.word	0x000000fd	# 3670f8
	.word	0x00000000	# 3670fc
	.word	0x000000ff	# 367100
	.word	0x00000000	# 367104
	.word	0x0000012c	# 367108
	.word	0x00000000	# 36710c
	.word	0x00000008	# 367110
	.word	0x00000000	# 367114
	.word	0x00000000	# 367118
	.word	0x00000000	# 36711c
	.word	0xffffffff	# 367120
	.word	0x00000001	# 367124
	.word	0x00000000	# 367128
	.word	0x00000000	# 36712c
	.word	0x00000000	# 367130
	.word	0xffffffff	# 367134
	.word	0x00000000	# 367138
	.word	0x00000000	# 36713c
	.globl D_00367140
D_00367140:
	.globl func_00367140
func_00367140:
	lui	$2,0x8007	# 367140
	move	$5,$0	# 367144
	addiu	$3,$2,21248	# 367148
	nop	# 36714c
L_367150:
	lw	$2,0($3)	# 367150
	bne	$4,$2,L_367164	# 367154
	addiu	$5,$5,1	# 367158
	jr	$31	# 36715c
	lw	$2,4($3)	# 367160
L_367164:
	sltiu	$2,$5,6	# 367164
	bnez	$2,L_367150	# 367168
	addiu	$3,$3,8	# 36716c
	jr	$31	# 367170
	move	$2,$0	# 367174
	.globl func_00367178
func_00367178:
	srl	$2,$5,0x18	# 367178
	andi	$3,$2,0xf0	# 36717c
	li	$2,48	# 367180
	beq	$3,$2,L_3671d8	# 367184
	sltiu	$2,$3,49	# 367188
	beqz	$2,L_3671b4	# 36718c
	li	$2,16	# 367190
	beq	$3,$2,L_3671d0	# 367194
	sltiu	$2,$3,17	# 367198
	beqz	$2,L_3671c8	# 36719c
	li	$2,32	# 3671a0
	beqz	$3,L_3671d8	# 3671a4
	li	$2,-1	# 3671a8
	b	L_367200	# 3671ac
	nop	# 3671b0
L_3671b4:
	li	$2,80	# 3671b4
	beq	$3,$2,L_3671d0	# 3671b8
	sltiu	$2,$3,81	# 3671bc
	beqz	$2,L_3671d0	# 3671c0
	li	$2,64	# 3671c4
L_3671c8:
	beq	$3,$2,L_3671d8	# 3671c8
	nop	# 3671cc
L_3671d0:
	jr	$31	# 3671d0
	li	$2,-1	# 3671d4
L_3671d8:
	mtc0	$4,$5	# 3671d8
	mtc0	$5,$10	# 3671dc
	mtc0	$6,$2	# 3671e0
	mtc0	$7,$3	# 3671e4
	sync.p	# 3671e8
	tlbwr	# 3671ec
	sync.p	# 3671f0
	tlbp	# 3671f4
	sync.p	# 3671f8
	mfc0	$2,$0	# 3671fc
L_367200:
	jr	$31	# 367200
	nop	# 367204
	.globl func_00367208
func_00367208:
	sltiu	$2,$4,48	# 367208
	beqz	$2,L_36723c	# 36720c
	li	$2,-1	# 367210
	mtc0	$4,$0	# 367214
	mtc0	$5,$5	# 367218
	mtc0	$6,$10	# 36721c
	mtc0	$7,$2	# 367220
	mtc0	$8,$3	# 367224
	sync.p	# 367228
	tlbwi	# 36722c
	sync.p	# 367230
	jr	$31	# 367234
	move	$2,$4	# 367238
L_36723c:
	jr	$31	# 36723c
	nop	# 367240
	nop	# 367244
	.globl func_00367248
func_00367248:
	sltiu	$2,$4,48	# 367248
	bnez	$2,L_36725c	# 36724c
	nop	# 367250
	jr	$31	# 367254
	li	$2,-1	# 367258
L_36725c:
	mtc0	$4,$0	# 36725c
	sync.p	# 367260
	tlbr	# 367264
	sync.p	# 367268
	mfc0	$2,$5	# 36726c
	sw	$2,0($5)	# 367270
	mfc0	$3,$10	# 367274
	sw	$3,0($6)	# 367278
	mfc0	$2,$2	# 36727c
	sw	$2,0($7)	# 367280
	mfc0	$3,$3	# 367284
	sw	$3,0($8)	# 367288
	jr	$31	# 36728c
	move	$2,$4	# 367290
	nop	# 367294
	.globl func_00367298
func_00367298:
	mtc0	$4,$10	# 367298
	sync.p	# 36729c
	tlbp	# 3672a0
	sync.p	# 3672a4
	mfc0	$4,$0	# 3672a8
	bgez	$4,L_3672bc	# 3672ac
	nop	# 3672b0
	b	L_3672dc	# 3672b4
	li	$4,-1	# 3672b8
L_3672bc:
	tlbr	# 3672bc
	sync.p	# 3672c0
	mfc0	$2,$5	# 3672c4
	sw	$2,0($5)	# 3672c8
	mfc0	$3,$2	# 3672cc
	sw	$3,0($6)	# 3672d0
	mfc0	$2,$3	# 3672d4
	sw	$2,0($7)	# 3672d8
L_3672dc:
	jr	$31	# 3672dc
	move	$2,$4	# 3672e0
	nop	# 3672e4
