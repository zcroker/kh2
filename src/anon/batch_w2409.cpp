#include "../common/types.h"
extern "C" {
#define GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | ((u64)(th) << 30) | \
     ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | \
     ((u64)(csa) << 56) | ((u64)(cld) << 61))
struct Img2e6210 { u8 pad0[8]; s32 size; u8 pad1[7]; u8 format; u16 w; u16 h; };
struct Tex2e6210 {
    u8 pad0[272];
    u8 clutObj[548 - 272];
    Img2e6210* img;
    void* pixels;
    void* clut;
    u64 tex0 __attribute__((aligned(4)));
};
void kn__VU1Draw__makeSendImagePacket(void*, s32, s32, s32, s32, s32, s32, s32, void*);
void forward_sub24_to_133980(void*, void*, s32, s32, s32);

struct Clut2e6210 { u8 b[276]; };
static inline void ld1(void* co, void* pkt, s32 cbp, s32 h, void* data) { kn__VU1Draw__makeSendImagePacket(co, cbp, 64, 0, 0, 16, h, 0, data); forward_sub24_to_133980(pkt, co, 0, 0, 0); }
static inline void ld2(void* co, s32 cbp, s32 h, void* data) { kn__VU1Draw__makeSendImagePacket(co, cbp, 64, 0, 0, 16, h, 0, data); }
static inline void ld3(void* pkt, void* co) { forward_sub24_to_133980(pkt, co, 0, 0, 0); }
void Ti__Tim2__make_packet(Tex2e6210* t, void* pkt, s32 tbp);  // 0x002e6210: definition moved into src/anon/unit_002e5f70.cpp
}
