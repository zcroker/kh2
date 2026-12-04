#include "../common/types.h"

// Built with -fno-strict-aliasing (_nsa): only then does the flag-word update schedule like the original.

// Progress-flag script record: opcode, argument count, then the arguments.
struct W3721FlagCmd {
    u8 op;
    u8 n;
    u16 arg[1];
};
// Script table: halfword offsets of each flag's record (shares the flag words' alias set).
union W3721FlagTbl {
    u16 off[1];
    u32 w;
};
// 6-byte per-world entry handed to area_ids_merge by opcode 1.
struct W3721WorldEnt {
    u16 v[3];
};

extern "C" {
extern u32 D_0032d7c0[][8];          // progress flag bits, 32 bytes per world
extern W3721FlagTbl* D_0034ec70[];   // per-world flag script tables
extern W3721WorldEnt D_0032bb40[][64];

s32 W3721_CheckFlag(s32) asm("_ZN2YS8PROGRESS9CheckFlagEi");
void W3721_SetFlag(s32) asm("_ZN2YS8PROGRESS7SetFlagEi");
void W3721_MenuFlagReset(s32) asm("_ZN2YS8MENUFLAG5ResetEi");
void W3721_ColosseumCheck(void) asm("_ZN2YS12HE_COLOSSEUM5CheckEv");
void area_ids_merge(W3721WorldEnt*, u16*);
void func_00196670(u32, u32, u32);
void func_00196698(u32);
void func_001966b0(u32);
void func_00196710(u32);
void func_001a9140(s32, u32);
void func_001814b8(u32);
void YS__MENUFLAG__Set(u32);
u8* table_entry_ptr_b(s32);
void YS__PROGRESS__CheckPooh(s32);
void YS__PROGRESS__CheckLM(void);
void func_001817f0(s32);
void func_00181778(void);
void YS__LINK_FLAG__Check(void);
void YS__CA_SHIP__ProgressCallback(s32);
void YS__WORLDFLAG__ProgressCallback(s32);
void func_001c0ba0(s32);
void func_0019ef30(void);
void YS__WORLDPOINT__ProgressCallback(s32);
// Sets progress flag `flag` (world = flag >> 10) and runs the flag's script.
// 00181178: moved to src/yasui/libys/progress.cpp
}
typedef unsigned int W3721bu128 __attribute__((mode(TI)));
struct W3721bTex { u8 pad[3]; u8 vis; };
struct W3721bPart { u32 w0; u8 pad[28]; };
struct W3721bMdl { u8 pad[28]; s32 count; W3721bPart parts[1]; };
struct W3721bObj { u8 pad[4]; W3721bMdl* mdl; };
struct W3721bDesc { u8 pad[4]; u8 r, g, b, a; };
// 64-byte matrix, copied with 128-bit loads/stores (hand-written asm in the original's operator=).
struct W3721bMtx {
    W3721bu128 row[4];
    W3721bMtx& operator=(const W3721bMtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W3721bHdr {
    W3721bu128 tag;      // 0
    u8 pad[40];
    f32 depth;          // 56
    u8 pad1[20];
    W3721bMtx mtx;       // 80
};
extern "C" {
extern W3721bu128 D_00347a10;
s32 kn__VU1Draw__getContext(void);
W3721bMdl* kn__ModelSKL__getShadowData(W3721bObj*);
W3721bTex* kn__DrawParam__getPartsColor(W3721bDesc*, s32);
s32 kn__Vif1__getPacketBuffer(void);
void draw_bind_texture(s32, s32);
W3721bHdr* kn__DrawParam__setPacket(W3721bDesc*, s32);
void forward_sub24_to_133848(s32, s32, u32, u32);
void kn__VU1DrawContext__setRgbaq(s32, u64);
void kn__VU1DrawContext__flush(s32);
void forward_sub24_to_133980(s32, s32, s32, s32, s32);

// Needs -fno-strict-aliasing (_nsa). Register pin (w3721): in three of the four part loops the texture
// pointer is pinned to t5 ($13); without it gcc swaps t5/t6 for the pointer and its vis byte (closest C: 8 diffs).
// Draws the visible parts of an object's model (or of its sub-model) with a per-part mask.
s32 kn__ModelSKL__drawSilhouette(W3721bObj* o, W3721bMtx* mtx, s32* ids, W3721bDesc* d, u8* mask);  // 0x00123228: definition moved into src/anon/unit_00123138.cpp
}
