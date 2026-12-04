# Whole-function assembly (last step of the README ladder, 2026-11-10, helper w3913).
# Both functions were long-standing near misses in C/C++ after several sessions; see attempts.tsv
# and the best/ADDR_w3913.* drafts. Replace with C/C++ after 100%.
#   kn__ModelBG__drawCommon: model part draw (single texture); scattered s-reg swaps, operand order and mask/shift forms
# Split out of batch_w3913.s on 2026-11-18 to link it as its own unit.
	.set noreorder
	.set noat
	.set nomacro

	.section .text.func_0011f7a8,"ax",@progbits
	.globl kn__ModelBG__drawCommon
	.type kn__ModelBG__drawCommon, @function
	.ent kn__ModelBG__drawCommon
kn__ModelBG__drawCommon:
	addiu	$29,$29,-208
	andi	$9,$9,0xff
	sd	$16,128($29)
	sd	$17,136($29)
	sd	$18,144($29)
	move	$16,$10
	sd	$19,152($29)
	move	$17,$5
	sd	$20,160($29)
	sd	$21,168($29)
	sd	$22,176($29)
	sd	$23,184($29)
	sd	$30,192($29)
	sd	$31,200($29)
	sw	$4,48($29)
	sw	$6,52($29)
	sw	$7,56($29)
	sw	$8,60($29)
	jal	kn__VU1Draw__getContext
	sw	$9,64($29)
	sw	$2,68($29)
	lui	$15,0x1
	sw	$0,80($29)
	move	$13,$0
	lw	$10,52($29)
	lw	$12,48($29)
	lw	$14,0($10)
	lw	$12,4($12)
	and	$14,$14,$15
	movn	$13,$16,$14
	sw	$12,72($29)
	sw	$0,84($29)
	bnez	$13,.L0011f844
	sw	$13,88($29)
	lw	$14,48($29)
	lw	$15,12($14)
	andi	$15,$15,0x2
	bnez	$15,.L0011f848
	sw	$16,92($29)
.L0011f844:
	sw	$0,92($29)
.L0011f848:
	lw	$10,72($29)
	lhu	$15,16($10)
	beqz	$15,.L0011f8e4
	sw	$0,76($29)
	lw	$13,72($29)
	move	$12,$15
	li	$11,0xffff
.L0011f864:
	lw	$15,56($29)
	lw	$10,76($29)
	addu	$14,$15,$10
	lbu	$15,0($14)
	andi	$15,$15,0xf
	beqz	$15,.L0011f8cc
	lw	$10,84($29)
	move	$14,$13
	lw	$15,40($13)
	addiu	$10,$10,1
	sltu	$15,$11,$15
	bnez	$15,.L0012050c
	sw	$10,84($29)
	lw	$15,64($29)
	bnezl	$15,.L0011f8d0
	lw	$14,76($29)
	lw	$15,88($29)
.L0011f8a8:
	beqzl	$15,.L0011f8c4
	lw	$10,80($29)
	lw	$15,44($14)
	andi	$15,$15,0x1
	bnez	$15,.L0011f8d0
	lw	$14,76($29)
	lw	$10,80($29)
.L0011f8c4:
	addiu	$10,$10,1
	sw	$10,80($29)
.L0011f8cc:
	lw	$14,76($29)
.L0011f8d0:
	addiu	$13,$13,16
	addiu	$14,$14,1
	slt	$15,$14,$12
	bnez	$15,.L0011f864
	sw	$14,76($29)
.L0011f8e4:
	lw	$15,84($29)
	lw	$10,80($29)
	beqz	$10,.L001202f8
	sltiu	$2,$15,1
	jal	_Z25kn__Vif1__getPacketBufferjjjj
	nop
	sw	$2,96($29)
	li	$5,1
	lw	$12,52($29)
	lw	$4,96($29)
	lw	$12,36($12)
	jal	draw_bind_texture
	sw	$12,100($29)
	lw	$4,52($29)
	jal	kn__DrawParam__setPacket
	lw	$5,96($29)
	addiu	$15,$2,80
	beq	$15,$17,.L0011f950
	move	$16,$2
	lq	$8,0($17)
	lq	$9,16($17)
	lq	$10,32($17)
	lq	$11,48($17)
	sq	$8,0($15)
	sq	$9,16($15)
	sq	$10,32($15)
	sq	$11,48($15)
.L0011f950:
	lw	$13,88($29)
	beqz	$13,.L0011f9dc
	lui	$6,0x100
	lw	$4,96($29)
	lui	$7,0x6c04
	li	$5,4
	ori	$6,$6,0x101
	jal	_Z23forward_sub24_to_133848jjjj
	ori	$7,$7,0x400a
	lw	$14,88($29)
	beql	$2,$14,.L0011f9a4
	ld	$13,0($16)
	lq	$8,0($14)
	lq	$9,16($14)
	lq	$10,32($14)
	lq	$11,48($14)
	sq	$8,0($2)
	sq	$9,16($2)
	sq	$10,32($2)
	sq	$11,48($2)
	ld	$13,0($16)
.L0011f9a4:
	li	$14,2047
	dsll32	$14,$14,0xf
	lui	$12,0x303e
	dsrl32	$15,$13,0xf
	sw	$0,100($29)
	andi	$15,$15,0x7ff
	nor	$14,$0,$14
	ori	$15,$15,0x50
	and	$13,$13,$14
	dsll32	$15,$15,0xf
	ori	$12,$12,0xc000
	or	$13,$13,$15
	sd	$13,0($16)
	sw	$12,0($16)
.L0011f9dc:
	lw	$15,92($29)
	beqz	$15,.L0011fa7c
	lui	$6,0x100
	lw	$4,96($29)
	lui	$7,0x6c04
	li	$5,4
	ori	$6,$6,0x101
	jal	_Z23forward_sub24_to_133848jjjj
	ori	$7,$7,0x400a
	lui	$10,%hi(D_0036a950)
	addiu	$15,$29,16
	addiu	$10,$10,%lo(D_0036a950)
	lwc1	$f0,0($10)
	swc1	$f0,28($29)
	swc1	$f0,16($29)
	swc1	$f0,20($29)
	beq	$2,$15,.L0011fa2c
	swc1	$f0,24($29)
	lq	$8,0($15)
	sq	$8,0($2)
.L0011fa2c:
	lw	$12,92($29)
	addiu	$15,$2,16
	beq	$15,$12,.L0011fa48
	lw	$13,92($29)
	lq	$8,0($12)
	sq	$8,0($15)
	lw	$13,92($29)
.L0011fa48:
	addiu	$14,$2,32
	addiu	$15,$13,16
	beql	$14,$15,.L0011fa64
	lw	$14,92($29)
	lq	$8,0($15)
	sq	$8,0($14)
	lw	$14,92($29)
.L0011fa64:
	addiu	$2,$2,48
	addiu	$15,$14,32
	beql	$2,$15,.L0011fa80
	lw	$15,100($29)
	lq	$8,0($15)
	sq	$8,0($2)
.L0011fa7c:
	lw	$15,100($29)
.L0011fa80:
	beqz	$15,.L0011fc7c
	lw	$10,100($29)
	lw	$15,20($15)
	lw	$4,96($29)
	addu	$15,$10,$15
	sw	$15,104($29)
	jal	kn__VU1Draw__entryImage
	lw	$5,104($29)
	beqz	$2,.L0011fab4
	lw	$4,100($29)
	jal	gif_add_tex2_default
	lw	$4,96($29)
	lw	$4,100($29)
.L0011fab4:
	jal	entry_ptr_from_header
	sw	$0,76($29)
	lw	$12,72($29)
	lui	$15,%hi(D_003a99f0)
	addiu	$16,$15,%lo(D_003a99f0)
	lw	$4,60($29)
	lhu	$7,20($12)
	move	$8,$2
	move	$5,$16
	jal	kn__TEXAnmWork__getActiveTEXAnmWork_2
	li	$6,0xf000
	lw	$13,100($29)
	lw	$10,12($13)
	blez	$10,.L0011fc80
	lw	$14,48($29)
.L0011faf0:
	lw	$15,100($29)
	lw	$12,76($29)
	lw	$14,16($15)
	lw	$13,20($15)
	sll	$11,$12,0x3
	lui	$15,%hi(D_003a99f0)
	addiu	$15,$15,%lo(D_003a99f0)
	addu	$12,$11,$15
	lw	$15,100($29)
	lw	$30,0($12)
	addu	$14,$15,$14
	lw	$15,76($29)
	addu	$14,$14,$15
	lbu	$15,0($14)
	li	$14,144
	mult	$15,$15,$14
	addiu	$15,$15,144
	addu	$13,$13,$15
	lw	$15,100($29)
	addu	$13,$15,$13
	beqz	$30,.L00120504
	sw	$13,104($29)
	lw	$15,4($12)
	lui	$12,%hi(D_003a99f0)
	addiu	$12,$12,%lo(D_003a99f0)
	addu	$23,$15,$12
.L0011fb58:
	beqz	$23,.L0011fc6c
	lw	$13,76($29)
	blez	$30,.L0011fc6c
	lw	$14,76($29)
	li	$15,160
	lui	$13,%hi(D_003a99f0)
	mult	$14,$14,$15
	addiu	$13,$13,%lo(D_003a99f0)
	addu	$11,$11,$13
	sw	$11,112($29)
	sw	$14,108($29)
.L0011fb84:
	lw	$22,0($23)
	move	$5,$0
	jal	kn__TEXAnmWork__getPixelData
	move	$4,$22
	move	$4,$22
	beqz	$2,.L001204d8
	slti	$14,$30,2
	lw	$15,100($29)
	lw	$10,108($29)
	lw	$16,24($15)
	addu	$16,$16,$10
	jal	_Z16entry144_sub_ptrjjjjjjjj
	addu	$16,$15,$16
	move	$18,$2
	jal	_Z20kn__TEXAnmWork__getXjjjjjjjj
	move	$4,$22
	move	$17,$2
	jal	_Z20kn__TEXAnmWork__getYjjjjjjjj
	move	$4,$22
	move	$21,$2
	jal	_Z20kn__TEXAnmWork__getWjjjjjjjj
	move	$4,$22
	move	$20,$2
	jal	_Z20kn__TEXAnmWork__getHjjjjjjjj
	move	$4,$22
	move	$19,$2
	move	$4,$22
	jal	kn__TEXAnmWork__getPixelData
	move	$5,$0
	ld	$6,112($16)
	lui	$13,0x3f0
	lw	$12,104($29)
	lui	$14,0xf
	and	$11,$6,$13
	ori	$14,$14,0xc000
	ld	$5,32($12)
	li	$15,16383
	and	$6,$6,$14
	dsll32	$15,$15,0x0
	and	$5,$5,$15
	sw	$2,0($29)
	dsll	$6,$6,0x12
	dsll	$11,$11,0xc
	move	$4,$18
	move	$7,$17
	dsra32	$5,$5,0x0
	dsra32	$6,$6,0x0
	dsra32	$11,$11,0x0
	move	$8,$21
	move	$9,$20
	jal	kn__VU1Draw__makeSendImagePacket
	move	$10,$19
.L0011fc54:
	addiu	$30,$30,-1
	bgtz	$30,.L0011fb84
	addiu	$23,$23,4
	lw	$12,100($29)
	lw	$10,12($12)
	lw	$13,76($29)
.L0011fc6c:
	addiu	$13,$13,1
	slt	$15,$13,$10
	bnez	$15,.L0011faf0
	sw	$13,76($29)
.L0011fc7c:
	lw	$14,48($29)
.L0011fc80:
	li	$21,-1
	lw	$15,4($14)
	sw	$0,76($29)
	jal	get_global_34ed4
	lw	$16,4($15)
	lw	$15,52($29)
	move	$4,$2
	move	$5,$16
	jal	gs_alpha_for_blend_mode
	lbu	$6,7($15)
	sw	$21,32($29)
	lw	$10,72($29)
	lhu	$13,16($10)
	andi	$15,$13,0xffff
	beqz	$15,.L001202e8
	move	$30,$2
.L0011fcc0:
	lw	$15,76($29)
	lw	$12,56($29)
	addu	$14,$12,$15
	lbu	$15,0($14)
	andi	$15,$15,0xf
	andi	$16,$15,0xff
	beqz	$16,.L001202d0
	li	$15,0xffff
	lw	$10,76($29)
	lw	$12,72($29)
	sll	$19,$10,0x4
	addu	$17,$19,$12
	lw	$14,40($17)
	sltu	$15,$15,$14
	bnezl	$15,.L001204c8
	lw	$15,64($29)
	lw	$14,64($29)
	bnezl	$14,.L001202d4
	lw	$14,76($29)
	lw	$10,88($29)
.L0011fd10:
	beqzl	$10,.L0011fd2c
	lw	$4,96($29)
	lw	$15,44($17)
	andi	$15,$15,0x1
	bnez	$15,.L001202d4
	lw	$14,76($29)
	lw	$4,96($29)
.L0011fd2c:
	move	$5,$0
	lui	$6,0x1100
	jal	_Z23forward_sub24_to_133848jjjj
	lui	$7,0x1300
	xori	$15,$16,0x1
	sw	$0,28($29)
	sltu	$15,$0,$15
	sw	$0,24($29)
	sw	$0,20($29)
	sw	$15,16($29)
	lw	$12,88($29)
	beqz	$12,.L0011fd64
	ori	$15,$15,0x4000
	sw	$15,16($29)
.L0011fd64:
	lw	$13,92($29)
	beqz	$13,.L0011fd90
	lw	$15,16($29)
	lhu	$15,38($17)
	andi	$15,$15,0x1
	andi	$15,$15,0xffff
	beqz	$15,.L0011fd8c
	lw	$15,16($29)
	ori	$15,$15,0x20
	sw	$15,16($29)
.L0011fd8c:
	lw	$15,16($29)
.L0011fd90:
	andi	$15,$15,0x4000
	bnez	$15,.L0011feac
	ld	$14,16($29)
	lw	$15,72($29)
	addu	$14,$19,$15
	addiu	$16,$14,32
	lw	$15,12($16)
	srl	$15,$15,0x1
	andi	$8,$15,0x1f
	beqz	$8,.L0011feac
	ld	$14,16($29)
	lw	$10,100($29)
	beqz	$10,.L0011feb0
	ld	$15,32($29)
	lw	$4,60($29)
	addiu	$8,$8,-1
	move	$5,$0
	li	$6,2
	jal	kn__AnimationWork__findMatch
	li	$7,-1
	beqz	$2,.L0011fea8
	move	$17,$2
	lhu	$15,4($16)
	li	$13,160
	lw	$12,100($29)
	mult	$15,$15,$13
	lw	$14,24($12)
	addu	$14,$14,$15
	addu	$16,$12,$14
	ld	$15,128($16)
	andi	$14,$15,0x3
	beqz	$14,.L0011fe1c
	li	$15,3
	bne	$14,$15,.L0011feac
	ld	$14,16($29)
.L0011fe1c:
	lw	$15,16($29)
	ori	$15,$15,0x2
	sw	$15,16($29)
	ld	$4,112($16)
	dsrl	$4,$4,0x1a
	andi	$4,$4,0xf
	dsll32	$4,$4,0x0
	jal	table_entry_word_34edc
	dsra32	$4,$4,0x0
	ld	$5,128($16)
	move	$6,$2
	move	$4,$17
	dsrl	$5,$5,0x4
	andi	$5,$5,0x3ff
	dsll32	$5,$5,0x0
	dsra32	$5,$5,0x0
	jal	int_to_float_pair
	addiu	$5,$5,1
	sw	$2,24($29)
	ld	$4,112($16)
	dsrl	$4,$4,0x1e
	andi	$4,$4,0xf
	dsll32	$4,$4,0x0
	jal	table_entry_word_34edc
	dsra32	$4,$4,0x0
	ld	$5,128($16)
	move	$6,$2
	move	$4,$17
	dsrl	$5,$5,0x18
	andi	$5,$5,0x3ff
	dsll32	$5,$5,0x0
	dsra32	$5,$5,0x0
	jal	kn__UVScrollWork__calcOffset
	addiu	$5,$5,1
	sw	$2,28($29)
.L0011fea8:
	ld	$14,16($29)
.L0011feac:
	ld	$15,32($29)
.L0011feb0:
	bne	$14,$15,.L0011fec8
	move	$13,$0
	ld	$14,24($29)
	ld	$15,40($29)
	beq	$14,$15,.L0011fed0
	andi	$15,$13,0xff
.L0011fec8:
	li	$13,1
	andi	$15,$13,0xff
.L0011fed0:
	bnezl	$15,.L0011ff08
	lw	$5,16($29)
	lw	$15,16($29)
	andi	$15,$15,0x20
	beqz	$15,.L0012014c
	lw	$14,100($29)
	lw	$13,100($29)
	beqz	$13,.L00120264
	lw	$14,72($29)
	addu	$15,$19,$14
	lhu	$14,36($15)
	beq	$14,$21,.L0012014c
	lw	$14,100($29)
	lw	$5,16($29)
.L0011ff08:
	move	$6,$0
	lw	$4,96($29)
	lw	$7,20($29)
	lw	$8,24($29)
	jal	kn__VU1Draw__setModePacket
	lw	$9,28($29)
	lw	$15,16($29)
	andi	$15,$15,0x20
	beqz	$15,.L00120130
	lw	$15,100($29)
	beqz	$15,.L00120134
	addiu	$14,$29,32
	lw	$10,72($29)
	lw	$12,100($29)
	addu	$15,$19,$10
	lhu	$14,36($15)
	lw	$16,24($12)
	li	$15,160
	mult	$14,$14,$15
	addu	$16,$16,$14
	addu	$16,$12,$16
	ld	$4,112($16)
	dsrl	$4,$4,0x1a
	andi	$4,$4,0xf
	dsll32	$4,$4,0x0
	jal	table_entry_word_34edc
	dsra32	$4,$4,0x0
	ld	$4,112($16)
	move	$18,$2
	dsrl	$4,$4,0x1e
	andi	$4,$4,0xf
	dsll32	$4,$4,0x0
	jal	table_entry_word_34edc
	dsra32	$4,$4,0x0
	ld	$13,128($16)
	andi	$14,$13,0x3
	beqz	$14,.L0011ffac
	move	$20,$2
	li	$15,3
	bne	$14,$15,.L00120484
	dsrl32	$12,$13,0x2
.L0011ffac:
	dsrl	$14,$13,0x18
	dsrl	$15,$13,0x4
	andi	$15,$15,0x3ff
	andi	$14,$14,0x3ff
	dsll32	$13,$15,0x0
	dsll32	$12,$14,0x0
	dsra32	$13,$13,0x0
	dsra32	$12,$12,0x0
	move	$22,$0
	move	$23,$0
.L0011ffd4:
	subu	$15,$13,$22
	lw	$4,96($29)
	subu	$14,$12,$23
	lui	$6,0x100
	lui	$7,0x6c01
	addiu	$16,$15,1
	addiu	$17,$14,1
	li	$5,1
	ori	$6,$6,0x101
	jal	_Z23forward_sub24_to_133848jjjj
	ori	$7,$7,0x400a
	bltzl	$16,.L0012046c
	andi	$15,$16,0x1
	mtc1	$16,$f1
	cvt.s.w	$f1,$f1
.L00120010:
	lui	$13,%hi(D_0036a950)
	addiu	$13,$13,%lo(D_0036a950)
	lwc1	$f0,0($13)
	bltz	$18,.L00120450
	mul.s	$f1,$f1,$f0
	mtc1	$18,$f0
	cvt.s.w	$f0,$f0
.L0012002c:
	nop
	nop
	div.s	$f0,$f1,$f0
	addiu	$13,$2,4
	bltz	$17,.L00120434
	swc1	$f0,0($2)
	mtc1	$17,$f1
	cvt.s.w	$f1,$f1
.L0012004c:
	lui	$14,%hi(D_0036a950)
	addiu	$14,$14,%lo(D_0036a950)
	lwc1	$f0,0($14)
	bltz	$20,.L00120418
	mul.s	$f1,$f1,$f0
	mtc1	$20,$f0
	cvt.s.w	$f0,$f0
.L00120068:
	nop
	nop
	div.s	$f0,$f1,$f0
	addiu	$12,$2,8
	bltz	$22,.L001203fc
	swc1	$f0,0($13)
	mtc1	$22,$f1
	cvt.s.w	$f1,$f1
.L00120088:
	lui	$15,%hi(D_0036a954)
	addiu	$15,$15,%lo(D_0036a954)
	lwc1	$f0,0($15)
	bltz	$16,.L001203e0
	mul.s	$f2,$f1,$f0
	mtc1	$16,$f1
	cvt.s.w	$f1,$f1
.L001200a4:
	lui	$10,%hi(D_0036a950)
	addiu	$10,$10,%lo(D_0036a950)
	lwc1	$f0,0($10)
	mul.s	$f0,$f1,$f0
	bltz	$18,.L001203c4
	add.s	$f1,$f2,$f0
	mtc1	$18,$f0
	cvt.s.w	$f0,$f0
.L001200c4:
	nop
	nop
	div.s	$f0,$f1,$f0
	addiu	$2,$2,12
	bltz	$23,.L001203a8
	swc1	$f0,0($12)
	mtc1	$23,$f1
	cvt.s.w	$f1,$f1
.L001200e4:
	lui	$12,%hi(D_0036a954)
	addiu	$12,$12,%lo(D_0036a954)
	lwc1	$f0,0($12)
	bltz	$17,.L0012038c
	mul.s	$f2,$f1,$f0
	mtc1	$17,$f1
	cvt.s.w	$f1,$f1
.L00120100:
	lui	$13,%hi(D_0036a950)
	addiu	$13,$13,%lo(D_0036a950)
	lwc1	$f0,0($13)
	mul.s	$f0,$f1,$f0
	bltz	$20,.L00120370
	add.s	$f1,$f2,$f0
	mtc1	$20,$f0
	cvt.s.w	$f0,$f0
.L00120120:
	nop
	nop
	div.s	$f0,$f1,$f0
	swc1	$f0,0($2)
.L00120130:
	addiu	$14,$29,32
.L00120134:
	addiu	$15,$29,16
	beql	$14,$15,.L0012014c
	lw	$14,100($29)
	lq	$8,0($15)
	sq	$8,0($14)
	lw	$14,100($29)
.L0012014c:
	beqz	$14,.L00120264
	lw	$15,72($29)
	lw	$13,16($14)
	addu	$16,$19,$15
	lw	$10,100($29)
	addiu	$16,$16,32
	lw	$4,96($29)
	lhu	$14,4($16)
	addu	$13,$10,$13
	lw	$12,20($10)
	addu	$13,$13,$14
	lbu	$15,0($13)
	li	$14,144
	mult	$15,$15,$14
	addiu	$15,$15,144
	addu	$12,$12,$15
	addu	$18,$10,$12
	jal	kn__VU1Draw__entryImage
	move	$5,$18
	lhu	$14,4($16)
	lui	$15,%hi(D_003a99f0)
	addiu	$4,$15,%lo(D_003a99f0)
	sltu	$2,$0,$2
	sll	$14,$14,0x3
	dsll32	$20,$2,0x0
	addu	$14,$14,$4
	lw	$17,0($14)
	beqz	$17,.L00120368
	dsra32	$20,$20,0x0
	lw	$15,4($14)
	addu	$16,$15,$4
.L001201c8:
	beqz	$16,.L00120224
	lw	$12,72($29)
	blez	$17,.L00120228
	addu	$15,$19,$12
	li	$20,1
	lw	$4,0($16)
.L001201e0:
	jal	_Z16entry144_sub_ptrjjjjjjjj
	addiu	$17,$17,-1
	lw	$4,96($29)
	move	$5,$2
	move	$6,$0
	move	$7,$0
	jal	_Z23forward_sub24_to_133980jjjj
	move	$8,$0
	jal	_Z16entry144_sub_ptrjjjjjjjj
	lw	$4,0($16)
	addiu	$16,$16,4
	move	$5,$2
	jal	kn__VU1Draw__checkVRAM
	move	$4,$18
	bgtzl	$17,.L001201e0
	lw	$4,0($16)
	lw	$12,72($29)
.L00120224:
	addu	$15,$19,$12
.L00120228:
	addiu	$16,$15,32
	lhu	$14,4($16)
	beq	$14,$21,.L00120350
	li	$15,160
	lw	$13,100($29)
	mult	$15,$14,$15
	lw	$4,96($29)
	lw	$5,24($13)
	move	$6,$0
	move	$7,$0
	move	$8,$0
	addu	$5,$5,$15
	jal	_Z23forward_sub24_to_133980jjjj
	addu	$5,$13,$5
	lhu	$21,4($16)
.L00120264:
	lw	$14,64($29)
.L00120268:
	beqz	$14,.L001202a4
	lw	$15,72($29)
	addu	$14,$19,$15
	lw	$14,44($14)
	srl	$15,$14,0x6
	andi	$15,$15,0x1
	beqz	$15,.L00120328
	li	$5,1
	lw	$4,68($29)
	dsll32	$5,$5,0x7
	ori	$5,$5,0x48
.L00120294:
	jal	kn__VU1DrawContext__setAlpha
	nop
	jal	kn__VU1DrawContext__flush
	lw	$4,68($29)
.L001202a4:
	lw	$10,72($29)
	move	$6,$0
	lw	$4,96($29)
	move	$7,$0
	addu	$15,$19,$10
	move	$8,$0
	lw	$5,32($15)
	jal	_Z23forward_sub24_to_133980jjjj
	addu	$5,$10,$5
	lw	$12,72($29)
	lhu	$13,16($12)
.L001202d0:
	lw	$14,76($29)
.L001202d4:
	andi	$15,$13,0xffff
	addiu	$14,$14,1
	slt	$15,$14,$15
	bnez	$15,.L0011fcc0
	sw	$14,76($29)
.L001202e8:
	lw	$10,80($29)
	lw	$12,84($29)
	slt	$15,$10,$12
	sltiu	$2,$15,1
.L001202f8:
	ld	$16,128($29)
	ld	$17,136($29)
	ld	$18,144($29)
	ld	$19,152($29)
	ld	$20,160($29)
	ld	$21,168($29)
	ld	$22,176($29)
	ld	$23,184($29)
	ld	$30,192($29)
	ld	$31,200($29)
	jr	$31
	addiu	$29,$29,208
.L00120328:
	srl	$15,$14,0x7
	andi	$15,$15,0x1
	beqz	$15,.L00120348
	lw	$4,68($29)
	li	$5,1
	dsll32	$5,$5,0x7
	b	.L00120294
	ori	$5,$5,0x42
.L00120348:
	b	.L00120294
	move	$5,$30
.L00120350:
	beqzl	$20,.L00120268
	lw	$14,64($29)
	jal	gif_add_texflush
	lw	$4,96($29)
	b	.L00120268
	lw	$14,64($29)
.L00120368:
	b	.L001201c8
	move	$16,$0
.L00120370:
	srl	$14,$20,0x1
	andi	$15,$20,0x1
	or	$15,$15,$14
	mtc1	$15,$f0
	cvt.s.w	$f0,$f0
	b	.L00120120
	add.s	$f0,$f0,$f0
.L0012038c:
	srl	$14,$17,0x1
	andi	$15,$17,0x1
	or	$15,$15,$14
	mtc1	$15,$f1
	cvt.s.w	$f1,$f1
	b	.L00120100
	add.s	$f1,$f1,$f1
.L001203a8:
	srl	$14,$23,0x1
	andi	$15,$23,0x1
	or	$15,$15,$14
	mtc1	$15,$f1
	cvt.s.w	$f1,$f1
	b	.L001200e4
	add.s	$f1,$f1,$f1
.L001203c4:
	srl	$14,$18,0x1
	andi	$15,$18,0x1
	or	$15,$15,$14
	mtc1	$15,$f0
	cvt.s.w	$f0,$f0
	b	.L001200c4
	add.s	$f0,$f0,$f0
.L001203e0:
	srl	$14,$16,0x1
	andi	$15,$16,0x1
	or	$15,$15,$14
	mtc1	$15,$f1
	cvt.s.w	$f1,$f1
	b	.L001200a4
	add.s	$f1,$f1,$f1
.L001203fc:
	srl	$14,$22,0x1
	andi	$15,$22,0x1
	or	$15,$15,$14
	mtc1	$15,$f1
	cvt.s.w	$f1,$f1
	b	.L00120088
	add.s	$f1,$f1,$f1
.L00120418:
	andi	$15,$20,0x1
	srl	$14,$20,0x1
	or	$15,$15,$14
	mtc1	$15,$f0
	cvt.s.w	$f0,$f0
	b	.L00120068
	add.s	$f0,$f0,$f0
.L00120434:
	andi	$15,$17,0x1
	srl	$14,$17,0x1
	or	$15,$15,$14
	mtc1	$15,$f1
	cvt.s.w	$f1,$f1
	b	.L0012004c
	add.s	$f1,$f1,$f1
.L00120450:
	andi	$15,$18,0x1
	srl	$14,$18,0x1
	or	$15,$15,$14
	mtc1	$15,$f0
	cvt.s.w	$f0,$f0
	b	.L0012002c
	add.s	$f0,$f0,$f0
.L0012046c:
	srl	$14,$16,0x1
	or	$15,$15,$14
	mtc1	$15,$f1
	cvt.s.w	$f1,$f1
	b	.L00120010
	add.s	$f1,$f1,$f1
.L00120484:
	dsrl	$15,$13,0x4
	dsrl	$14,$13,0x18
	andi	$15,$15,0x3ff
	dsrl	$13,$13,0xe
	andi	$14,$14,0x3ff
	andi	$13,$13,0x3ff
	andi	$12,$12,0x3ff
	dsll32	$22,$15,0x0
	dsll32	$23,$14,0x0
	dsll32	$13,$13,0x0
	dsll32	$12,$12,0x0
	dsra32	$22,$22,0x0
	dsra32	$23,$23,0x0
	dsra32	$13,$13,0x0
	b	.L0011ffd4
	dsra32	$12,$12,0x0
	nop
.L001204c8:
	beqzl	$15,.L001202d4
	lw	$14,76($29)
	b	.L0011fd10
	lw	$10,88($29)
.L001204d8:
	lw	$10,112($29)
	lw	$15,0($10)
	addiu	$15,$15,-1
	bnez	$14,.L0011fc54
	sw	$15,0($10)
	sll	$15,$30,0x2
	addu	$15,$23,$15
	lw	$14,-4($15)
	sw	$14,0($23)
	b	.L0011fc54
	addiu	$23,$23,-4
.L00120504:
	b	.L0011fb58
	move	$23,$0
.L0012050c:
	lw	$10,64($29)
	beqz	$10,.L0011f8cc
	lw	$15,88($29)
	b	.L0011f8a8
	nop
	.end kn__ModelBG__drawCommon
	.size kn__ModelBG__drawCommon, .-kn__ModelBG__drawCommon
