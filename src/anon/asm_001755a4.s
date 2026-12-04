# func_001755a4: frameless memmove in 128-byte blocks (lq/sq), forward or backward depending on
# the overlap. Hand-written assembly in the original. Moved here from src/anon/batch_w81.cpp (inline
# asm in a C function) to link it as its own unit: the C function's 8-byte alignment put it at
# 0x1755a8 instead of 0x1755a4 (notes/shiftable.md, step 9).
	.set noreorder
	.set noat
	.set nomacro

	.section .text.func_001755a4,"ax",@progbits
	.align 2
	.globl func_001755a4
	.type func_001755a4, @function
	.ent func_001755a4
func_001755a4:
	.globl _Z13func_001755a4PvPKvi	# the C++ name its callers use
_Z13func_001755a4PvPKvi:
	sub	$2,$4,$5
	beqz	$2,2f
	nop
	bgtz	$2,3f
	nop
1:
	lq	$8,0($5)
	lq	$9,16($5)
	lq	$10,32($5)
	lq	$11,48($5)
	lq	$12,64($5)
	lq	$13,80($5)
	lq	$14,96($5)
	lq	$15,112($5)
	sq	$8,0($4)
	sq	$9,16($4)
	sq	$10,32($4)
	sq	$11,48($4)
	sq	$12,64($4)
	sq	$13,80($4)
	sq	$14,96($4)
	sq	$15,112($4)
	addiu	$6,$6,-128
	addiu	$4,$4,128
	bgtz	$6,1b
	addiu	$5,$5,128
2:
	jr	$31
	nop
3:
	addu	$4,$4,$6
	addu	$5,$5,$6
4:
	lq	$8,-16($5)
	lq	$9,-32($5)
	lq	$10,-48($5)
	lq	$11,-64($5)
	lq	$12,-80($5)
	lq	$13,-96($5)
	lq	$14,-112($5)
	lq	$15,-128($5)
	sq	$8,-16($4)
	sq	$9,-32($4)
	sq	$10,-48($4)
	sq	$11,-64($4)
	sq	$12,-80($4)
	sq	$13,-96($4)
	sq	$14,-112($4)
	sq	$15,-128($4)
	addiu	$6,$6,-128
	addiu	$4,$4,-128
	bgtz	$6,4b
	addiu	$5,$5,-128
	jr	$31
	nop
	.end func_001755a4
	.size func_001755a4, .-func_001755a4
