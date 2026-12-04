#include "../common/types.h"

typedef unsigned int w264_u128 __attribute__((mode(TI)));
struct W264A52 { u32 w[13]; };
struct W264V192 { w264_u128 q[12]; };
struct W264D144 { u64 d[18]; } __attribute__((aligned(16)));
struct W264Blk {
    u32 vt;
    W264A52 a;
    u32 b;
    u32 c;
    W264V192 m;
    W264D144 n;
    u8 e;
    u32 f;
    u32 g;
};

union W264H { u16 h; u8 b; };
struct W264In8 { u32 id; s32 o; s8 c[4]; u8 k; };
struct W264In16 { u32 id; s32 o; s16 c[4]; u8 k; };

extern "C" {
extern u32 D_01d9ea9c;
extern u8* D_01d9e6e0;
extern u8 D_01d9e360;

// Colour/offset animation steps: four channel values from one curve, then per-channel deltas
// added onto the target (or a scratch sink). The memory barriers and pre-loaded next arguments
// reproduce the original's non-strict-aliasing ordering.

// Member-wise copy (skips the word at 0); the 16-byte rows copy as alias-set-0 block moves.
W264Blk* memcpy_unaligned(W264Blk* d, W264Blk* s);  // 0x0031a068: definition moved into src/anon/unit_003197d0.cpp

f32 ppp_srand_cv_vrand2(u8);
s8 ppp_srand_cv_scale(s8, f32);  // fix8_mul_sub
void pppSRandCV(u8* base, const W264In8* in, u8* desc);  // 0x001eec28: definition moved into src/anon/unit_001ec098.cpp

f32 ppp_srand_up_cv_vrand2(u8);
s8 ppp_srand_up_cv_scale(s8, f32);  // fix8_mul_b
void pppSRandUpCV(u8* base, const W264In8* in, u8* desc);  // 0x001eee30: definition moved into src/anon/unit_001ec098.cpp

f32 ppp_srand_hcv_vrand2(u8);
s16 ppp_srand_hcv_scale(s16, f32);  // fix16_mul_sub
void pppSRandHCV(u8* base, const W264In16* in, u8* desc);  // 0x001ef238: definition moved into src/anon/unit_001ec098.cpp

f32 ppp_srand_up_hcv_vrand2(u8);
s8 ppp_srand_up_hcv_scale(s16, f32);  // fix16_mul_b
void pppSRandUpHCV(u8* base, const W264In16* in, u8* desc);  // 0x001ef440: definition moved into src/anon/unit_001ec098.cpp

f32 ppp_srand_down_hcv_vrand2(u8);
s8 ppp_srand_down_hcv_scale(s16, f32);  // fix16_mul
void pppSRandDownHCV(u8* base, const W264In16* in, u8* desc);  // 0x001ef648: definition moved into src/anon/unit_001ec098.cpp

}
