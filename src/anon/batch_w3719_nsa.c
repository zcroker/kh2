/*
 * System overview: small file for func_00205798, func_00205d20 (builds the object's world matrix:
 *   zeroed scale matrix (scale from p->x34/x38, optional VU0 fade scale), optional Z rotation from
 *   the sine table, translation add, then one of four hand-written VU0 matrix products chosen (and
 *   more)), probably kept apart from its neighbours because it needs its own compile options (see
 *   the file name suffix).
 * 2 functions are built from this file.
 * Functions: func_00205798, func_00205d20.
 */
/* 00205798: builds the object's world matrix: zeroed scale matrix (scale from p->x34/x38, optional VU0 fade scale),
   optional Z rotation from the sine table, translation add, then one of four hand-written VU0 matrix products chosen by
   ent->mode. Compiled as C with -fno-strict-aliasing. Partial asm: the VU0 macro blocks (hand-written in the original),
   and one 'por' for the zero quadword so it stays live across the four sq stores (plain '= 0' rematerialised it). The
   zero shares its variable with the mfc1 temp of the fade block, which keeps it out of the pointer's register. */
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));
#define VU_CASE0(R0,R1,R2) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf5,0(%2)\n\t" \
    "lqc2 $vf6,16(%2)\n\t" \
    "lqc2 $vf7,32(%2)\n\t" \
    "lqc2 $vf8,48(%2)\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2) : "memory")
#define VU_CASE3(R0,R1,R2,R3) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf13,0(%2)\n\t" \
    "lqc2 $vf14,16(%2)\n\t" \
    "lqc2 $vf15,32(%2)\n\t" \
    "lqc2 $vf16,48(%2)\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf9x\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf9y\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf9z\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "vmaddw.wxyz $vf9,$vf16,$vf9w\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf10x\n\t" \
    "lqc2 $vf5,0(%3)\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf10y\n\t" \
    "lqc2 $vf6,16(%3)\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf10z\n\t" \
    "lqc2 $vf7,32(%3)\n\t" \
    "vmaddw.wxyz $vf10,$vf16,$vf10w\n\t" \
    "lqc2 $vf8,48(%3)\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf11x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf11y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf11z\n\t" \
    "vmaddw.wxyz $vf11,$vf16,$vf11w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf12x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf12y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf12z\n\t" \
    "vmaddw.wxyz $vf12,$vf16,$vf12w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2), "r"(R3) : "memory")
#define VU_CASE2(R0,R1,R2,R3,R4) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf13,0(%2)\n\t" \
    "lqc2 $vf14,16(%2)\n\t" \
    "lqc2 $vf15,32(%2)\n\t" \
    "lqc2 $vf16,48(%2)\n\t" \
    "lqc2 $vf17,0(%3)\n\t" \
    "lqc2 $vf18,16(%3)\n\t" \
    "lqc2 $vf19,32(%3)\n\t" \
    "lqc2 $vf20,48(%3)\n\t" \
    "lqc2 $vf5,0(%4)\n\t" \
    "lqc2 $vf6,16(%4)\n\t" \
    "lqc2 $vf7,32(%4)\n\t" \
    "lqc2 $vf8,48(%4)\n\t" \
    "vmulax.wxyz ACC,$vf17,$vf9x\n\t" \
    "vmadday.wxyz ACC,$vf18,$vf9y\n\t" \
    "vmaddaz.wxyz ACC,$vf19,$vf9z\n\t" \
    "vmaddw.wxyz $vf9,$vf20,$vf9w\n\t" \
    "vmulax.wxyz ACC,$vf17,$vf10x\n\t" \
    "vmadday.wxyz ACC,$vf18,$vf10y\n\t" \
    "vmaddaz.wxyz ACC,$vf19,$vf10z\n\t" \
    "vmaddw.wxyz $vf10,$vf20,$vf10w\n\t" \
    "vmulax.wxyz ACC,$vf17,$vf11x\n\t" \
    "vmadday.wxyz ACC,$vf18,$vf11y\n\t" \
    "vmaddaz.wxyz ACC,$vf19,$vf11z\n\t" \
    "vmaddw.wxyz $vf11,$vf20,$vf11w\n\t" \
    "vmulax.wxyz ACC,$vf17,$vf12x\n\t" \
    "vmadday.wxyz ACC,$vf18,$vf12y\n\t" \
    "vmaddaz.wxyz ACC,$vf19,$vf12z\n\t" \
    "vmaddw.wxyz $vf12,$vf20,$vf12w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf9x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf9y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf9z\n\t" \
    "vmaddw.wxyz $vf9,$vf16,$vf9w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf10x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf10y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf10z\n\t" \
    "vmaddw.wxyz $vf10,$vf16,$vf10w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf11x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf11y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf11z\n\t" \
    "vmaddw.wxyz $vf11,$vf16,$vf11w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf12x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf12y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf12z\n\t" \
    "vmaddw.wxyz $vf12,$vf16,$vf12w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2), "r"(R3), "r"(R4) : "memory")
#define VU_CASE1_0(R0,R1,R2,R3,R4) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf13,0(%3)\n\t" \
    "lqc2 $vf14,16(%3)\n\t" \
    "lqc2 $vf15,32(%3)\n\t" \
    "lqc2 $vf16,48(%3)\n\t" \
    "lqc2 $vf17,0(%2)\n\t" \
    "lqc2 $vf18,16(%2)\n\t" \
    "lqc2 $vf19,32(%2)\n\t" \
    "lqc2 $vf20,48(%2)\n\t" \
    "lqc2 $vf5,0(%4)\n\t" \
    "lqc2 $vf6,16(%4)\n\t" \
    "lqc2 $vf7,32(%4)\n\t" \
    "lqc2 $vf8,48(%4)\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf17z\n\t" \
    "vmaddw.wxyz $vf17,$vf12,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf18z\n\t" \
    "vmaddw.wxyz $vf18,$vf12,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf19z\n\t" \
    "vmaddw.wxyz $vf19,$vf12,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf20z\n\t" \
    "vmaddw.wxyz $vf20,$vf12,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf17z\n\t" \
    "vmaddw.wxyz $vf9,$vf16,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf18z\n\t" \
    "vmaddw.wxyz $vf10,$vf16,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf19z\n\t" \
    "vmaddw.wxyz $vf11,$vf16,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf20z\n\t" \
    "vmaddw.wxyz $vf12,$vf16,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2), "r"(R3), "r"(R4) : "memory")
#define VU_CASE1_1(R0,R1,R2,R3,R4) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf13,0(%4)\n\t" \
    "lqc2 $vf14,16(%4)\n\t" \
    "lqc2 $vf15,32(%4)\n\t" \
    "lqc2 $vf16,48(%4)\n\t" \
    "lqc2 $vf17,0(%2)\n\t" \
    "lqc2 $vf18,16(%2)\n\t" \
    "lqc2 $vf19,32(%2)\n\t" \
    "lqc2 $vf20,48(%2)\n\t" \
    "lqc2 $vf5,0(%3)\n\t" \
    "lqc2 $vf6,16(%3)\n\t" \
    "lqc2 $vf7,32(%3)\n\t" \
    "lqc2 $vf8,48(%3)\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf17z\n\t" \
    "vmaddw.wxyz $vf17,$vf12,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf18z\n\t" \
    "vmaddw.wxyz $vf18,$vf12,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf19z\n\t" \
    "vmaddw.wxyz $vf19,$vf12,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf20z\n\t" \
    "vmaddw.wxyz $vf20,$vf12,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf17z\n\t" \
    "vmaddw.wxyz $vf9,$vf16,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf18z\n\t" \
    "vmaddw.wxyz $vf10,$vf16,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf19z\n\t" \
    "vmaddw.wxyz $vf11,$vf16,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf20z\n\t" \
    "vmaddw.wxyz $vf12,$vf16,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2), "r"(R3), "r"(R4) : "memory")
#define VU_CASE1_2(R0,R1,R2,R3,R4) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf13,0(%2)\n\t" \
    "lqc2 $vf14,16(%2)\n\t" \
    "lqc2 $vf15,32(%2)\n\t" \
    "lqc2 $vf16,48(%2)\n\t" \
    "lqc2 $vf17,0(%3)\n\t" \
    "lqc2 $vf18,16(%3)\n\t" \
    "lqc2 $vf19,32(%3)\n\t" \
    "lqc2 $vf20,48(%3)\n\t" \
    "lqc2 $vf5,0(%4)\n\t" \
    "lqc2 $vf6,16(%4)\n\t" \
    "lqc2 $vf7,32(%4)\n\t" \
    "lqc2 $vf8,48(%4)\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf17z\n\t" \
    "vmaddw.wxyz $vf17,$vf12,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf18z\n\t" \
    "vmaddw.wxyz $vf18,$vf12,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf19z\n\t" \
    "vmaddw.wxyz $vf19,$vf12,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf20z\n\t" \
    "vmaddw.wxyz $vf20,$vf12,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf17z\n\t" \
    "vmaddw.wxyz $vf9,$vf16,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf18z\n\t" \
    "vmaddw.wxyz $vf10,$vf16,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf19z\n\t" \
    "vmaddw.wxyz $vf11,$vf16,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf20z\n\t" \
    "vmaddw.wxyz $vf12,$vf16,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2), "r"(R3), "r"(R4) : "memory")
#define VU_CASE1_3(R0,R1,R2,R3,R4) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf13,0(%2)\n\t" \
    "lqc2 $vf14,16(%2)\n\t" \
    "lqc2 $vf15,32(%2)\n\t" \
    "lqc2 $vf16,48(%2)\n\t" \
    "lqc2 $vf17,0(%4)\n\t" \
    "lqc2 $vf18,16(%4)\n\t" \
    "lqc2 $vf19,32(%4)\n\t" \
    "lqc2 $vf20,48(%4)\n\t" \
    "lqc2 $vf5,0(%3)\n\t" \
    "lqc2 $vf6,16(%3)\n\t" \
    "lqc2 $vf7,32(%3)\n\t" \
    "lqc2 $vf8,48(%3)\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf17z\n\t" \
    "vmaddw.wxyz $vf17,$vf12,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf18z\n\t" \
    "vmaddw.wxyz $vf18,$vf12,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf19z\n\t" \
    "vmaddw.wxyz $vf19,$vf12,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf20z\n\t" \
    "vmaddw.wxyz $vf20,$vf12,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf17z\n\t" \
    "vmaddw.wxyz $vf9,$vf16,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf18z\n\t" \
    "vmaddw.wxyz $vf10,$vf16,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf19z\n\t" \
    "vmaddw.wxyz $vf11,$vf16,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf20z\n\t" \
    "vmaddw.wxyz $vf12,$vf16,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2), "r"(R3), "r"(R4) : "memory")
#define VU_CASE1_4(R0,R1,R2,R3,R4) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf13,0(%4)\n\t" \
    "lqc2 $vf14,16(%4)\n\t" \
    "lqc2 $vf15,32(%4)\n\t" \
    "lqc2 $vf16,48(%4)\n\t" \
    "lqc2 $vf17,0(%3)\n\t" \
    "lqc2 $vf18,16(%3)\n\t" \
    "lqc2 $vf19,32(%3)\n\t" \
    "lqc2 $vf20,48(%3)\n\t" \
    "lqc2 $vf5,0(%2)\n\t" \
    "lqc2 $vf6,16(%2)\n\t" \
    "lqc2 $vf7,32(%2)\n\t" \
    "lqc2 $vf8,48(%2)\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf17z\n\t" \
    "vmaddw.wxyz $vf17,$vf12,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf18z\n\t" \
    "vmaddw.wxyz $vf18,$vf12,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf19z\n\t" \
    "vmaddw.wxyz $vf19,$vf12,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf20z\n\t" \
    "vmaddw.wxyz $vf20,$vf12,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf17z\n\t" \
    "vmaddw.wxyz $vf9,$vf16,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf18z\n\t" \
    "vmaddw.wxyz $vf10,$vf16,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf19z\n\t" \
    "vmaddw.wxyz $vf11,$vf16,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf20z\n\t" \
    "vmaddw.wxyz $vf12,$vf16,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2), "r"(R3), "r"(R4) : "memory")
#define VU_CASE1_5(R0,R1,R2,R3,R4) asm volatile( \
    ".set noreorder\n\t" \
    "lqc2 $vf1,0(%0)\n\t" \
    "lqc2 $vf2,16(%0)\n\t" \
    "lqc2 $vf3,32(%0)\n\t" \
    "lqc2 $vf4,48(%0)\n\t" \
    "lqc2 $vf9,0(%1)\n\t" \
    "lqc2 $vf10,16(%1)\n\t" \
    "lqc2 $vf11,32(%1)\n\t" \
    "lqc2 $vf12,48(%1)\n\t" \
    "lqc2 $vf13,0(%3)\n\t" \
    "lqc2 $vf14,16(%3)\n\t" \
    "lqc2 $vf15,32(%3)\n\t" \
    "lqc2 $vf16,48(%3)\n\t" \
    "lqc2 $vf17,0(%4)\n\t" \
    "lqc2 $vf18,16(%4)\n\t" \
    "lqc2 $vf19,32(%4)\n\t" \
    "lqc2 $vf20,48(%4)\n\t" \
    "lqc2 $vf5,0(%2)\n\t" \
    "lqc2 $vf6,16(%2)\n\t" \
    "lqc2 $vf7,32(%2)\n\t" \
    "lqc2 $vf8,48(%2)\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf17z\n\t" \
    "vmaddw.wxyz $vf17,$vf12,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf18z\n\t" \
    "vmaddw.wxyz $vf18,$vf12,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf19z\n\t" \
    "vmaddw.wxyz $vf19,$vf12,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf20z\n\t" \
    "vmaddw.wxyz $vf20,$vf12,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf17x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf17y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf17z\n\t" \
    "vmaddw.wxyz $vf9,$vf16,$vf17w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf18x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf18y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf18z\n\t" \
    "vmaddw.wxyz $vf10,$vf16,$vf18w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf19x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf19y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf19z\n\t" \
    "vmaddw.wxyz $vf11,$vf16,$vf19w\n\t" \
    "vmulax.wxyz ACC,$vf13,$vf20x\n\t" \
    "vmadday.wxyz ACC,$vf14,$vf20y\n\t" \
    "vmaddaz.wxyz ACC,$vf15,$vf20z\n\t" \
    "vmaddw.wxyz $vf12,$vf16,$vf20w\n\t" \
    "vmulax.wxyz ACC,$vf9,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf10,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf11,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf12,$vf4w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf1x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf1y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf1z\n\t" \
    "vmaddw.wxyz $vf1,$vf8,$vf1w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf2x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf2y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf2z\n\t" \
    "vmaddw.wxyz $vf2,$vf8,$vf2w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf3x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf3y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf3z\n\t" \
    "vmaddw.wxyz $vf3,$vf8,$vf3w\n\t" \
    "vmulax.wxyz ACC,$vf5,$vf4x\n\t" \
    "vmadday.wxyz ACC,$vf6,$vf4y\n\t" \
    "vmaddaz.wxyz ACC,$vf7,$vf4z\n\t" \
    "vmaddw.wxyz $vf4,$vf8,$vf4w\n\t" \
    "sqc2 $vf1,0(%0)\n\t" \
    "sqc2 $vf2,16(%0)\n\t" \
    "sqc2 $vf3,32(%0)\n\t" \
    "sqc2 $vf4,48(%0)\n\t" \
    ".set reorder" \
    : : "r"(R0), "r"(R1), "r"(R2), "r"(R3), "r"(R4) : "memory")
typedef struct Vec4 Vec4; struct Vec4 { f32 x, y, z, w; };
typedef struct Mtx Mtx; struct Mtx { f32 m[4][4]; };
typedef struct PO PO; struct PO {
    u8 pad0[64]; Mtx m40; Mtx m80; Mtx mc0; Mtx m100; Mtx rot;
    u8 pad180[432 - 384]; f32 sx; f32 sz; u8 pad1b8[8]; Vec4 scl;
};
typedef struct PEnt PEnt; struct PEnt { u8 pad0[204]; u8 mode; };
typedef struct P96 P96; struct P96 {
    Vec4 pos; u8 pad10[46 - 16]; s16 rot; u8 pad30[52 - 48]; f32 x34; f32 x38; u8 pad3c[88 - 60]; f32 x58;
};
extern f32 ppp_sin_table[];

void func_00205798(u8* base, PO* o, Mtx* mtx, PEnt* ent, Mtx* s, P96* p, Mtx* m)
{
    u128* q = (u128*)mtx;
    f32 z, c;
    u128 t;
    asm("por %0,$0,$0" : "=r"(t)); q[2] = t; q[1] = t; q[0] = t; q[3] = t;
    o->scl.x = p->x34 * o->sx;
    o->scl.z = p->x38 * o->sz;
    if (p->x58 < 1.0f) {
        Vec4* v = &o->scl;
        asm volatile("mfc1 %0, %1" : "=r"(t) : "f"(p->x58));
        asm volatile("qmtc2 %0, $vf9\n\tlqc2 $vf10, 0(%1)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%1)" : : "r"(t), "r"(v) : "memory");
    }
    mtx->m[3][3] = 1.0f;
    mtx->m[0][0] = o->scl.x;
    mtx->m[2][2] = o->scl.x;
    mtx->m[1][1] = o->scl.z;
    if ((f32)p->rot != 0.0f) {
        f32 sn = ppp_sin_table[((u32)p->rot >> 4) & 0xfff];
        o->rot.m[0][1] = sn;
        c = ppp_sin_table[((u32)(p->rot + 0x4000) >> 4) & 0xfff];
        o->rot.m[1][0] = -sn;
        o->rot.m[1][1] = c;
        o->rot.m[0][0] = c;
        o->rot.m[1][3] = o->rot.m[1][2] = o->rot.m[0][3] = o->rot.m[0][2] = 0.0f;
        asm volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,16(%1)\n\tlqc2 $vf3,32(%1)\n\tlqc2 $vf4,48(%1)\n\t"
                     "lqc2 $vf5,0(%0)\n\tlqc2 $vf6,16(%0)\n\tlqc2 $vf7,32(%0)\n\tlqc2 $vf8,48(%0)\n\t"
                     "vmulax.wxyz ACC,$vf5,$vf1x\n\tvmaddy.wxyz $vf1,$vf6,$vf1y\n\t"
                     "vmulax.wxyz ACC,$vf5,$vf2x\n\tvmaddy.wxyz $vf2,$vf6,$vf2y\n\t"
                     "sqc2 $vf1,0(%0)\n\tsqc2 $vf2,16(%0)\n\tsqc2 $vf7,32(%0)\n\tsqc2 $vf8,48(%0)"
                     : : "r"(mtx), "r"(&o->rot) : "memory");
    }
    {
        Vec4* t = (Vec4*)mtx->m[3];
        asm volatile("lqc2 $vf10,0(%0)\n\tlqc2 $vf11,0(%1)\n\tvadd.wxyz $vf10,$vf10,$vf11\n\tsqc2 $vf10,0(%0)" : : "r"(t), "r"(&p->pos) : "memory");
    }
    switch (ent->mode) {
    case 0: VU_CASE0(mtx, &o->m40, &o->mc0); break;
    case 3: VU_CASE3(mtx, m, &o->m80, &o->mc0); break;
    case 2: VU_CASE2(mtx, m, &o->m80, s, &o->mc0); break;
    case 1: VU_CASE1_3(mtx, m, &o->m80, &o->mc0, &o->m100); break;
    }
}

/* 00205d20: copy an entry's three colour bytes into the system state when its owner id matches (written for the linked unit). */
extern u8* D_01d9e6e0_d20 asm("ppp_part_mng");
typedef struct { u8 pad0[12]; s32 f_c; } PObj5d20;
void func_00205d20(u8* a, u8* b)
{
    if (*(s32*)b == ((PObj5d20*)a)->f_c) {
        D_01d9e6e0_d20[170] = b[4];
        D_01d9e6e0_d20[169] = b[5];
        D_01d9e6e0_d20[168] = b[6];
    }
}
