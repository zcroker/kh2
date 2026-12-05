# Third-party code notice: this file is a routine from Sony Computer Entertainment's PlayStation 2
# Runtime Library that the game links. It is kept as assembly; it is not covered by this project's MIT License.
# libvu0 (Sony PS2 Runtime Library 3.0.0), 0x2f4780-0x2f4820: VU0 macro-mode functions (whole-body __asm__ in Sony's C source).
# Gap function (never written before): 0x2f4780. 0x2f45f0 before it is C (libvu0_002f45f0.c).
	.set noreorder
	.set noat
	.set nomacro

# 0x2f4780: VU0 macro-mode loop (whole-body __asm__ in Sony's C source).
	.section .text.func_002f4780,"ax",@progbits
	.align 2
	.globl func_002f4780
	.type func_002f4780, @function
	.ent func_002f4780
func_002f4780:
	lqc2	$vf4,0($5)
	lqc2	$vf5,16($5)
	lqc2	$vf6,32($5)
	lqc2	$vf7,48($5)
.L002f4790:
	lqc2	$vf8,0($6)
	vmulax.wxyz	ACC,$vf4,$vf8x
	vmadday.wxyz	ACC,$vf5,$vf8y
	vmaddaz.wxyz	ACC,$vf6,$vf8z
	vmaddw.wxyz	$vf9,$vf7,$vf8w
	vdiv	Q,$vf0w,$vf9w
	vwaitq
	vmulq.xyz	$vf9,$vf9,Q
	beqz	$8,.L002f47bc
	vftoi4.wxyz	$vf10,$vf9
	vftoi0.wz	$vf10,$vf9
.L002f47bc:
	sqc2	$vf10,0($4)
	addi	$7,$7,-1
	addi	$6,$6,16
	bne	$0,$7,.L002f4790
	addi	$4,$4,16
	jr	$31
	nop
	.end func_002f4780
	.size func_002f4780, 88

	.section .text.func_002f47d8,"ax",@progbits
	.align 2
	.globl mat4_transform_perspective
	.type mat4_transform_perspective, @function
	.ent mat4_transform_perspective
mat4_transform_perspective:
	lqc2	$vf4,0($5)
	lqc2	$vf5,16($5)
	lqc2	$vf6,32($5)
	lqc2	$vf7,48($5)
	lqc2	$vf8,0($6)
	vmulax.wxyz	ACC,$vf4,$vf8x
	vmadday.wxyz	ACC,$vf5,$vf8y
	vmaddaz.wxyz	ACC,$vf6,$vf8z
	vmaddw.wxyz	$vf9,$vf7,$vf8w
	vdiv	Q,$vf0w,$vf9w
	vwaitq
	vmulq.xyz	$vf9,$vf9,Q
	beqz	$7,.L002f4814
	vftoi4.wxyz	$vf10,$vf9
	vftoi0.wz	$vf10,$vf9
.L002f4814:
	jr	$31
	sqc2	$vf10,0($4)
	nop
	.end mat4_transform_perspective
	.size mat4_transform_perspective, 68
