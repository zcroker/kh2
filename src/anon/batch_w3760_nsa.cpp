#include "../common/types.h"
struct QV { f32 x, y, z, w; } __attribute__((aligned(16)));
struct QM { QV r[4]; } __attribute__((aligned(16)));
static inline void MulMat(QM* r, const QM* a, const QM* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tvmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\tvmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\tvmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\tsqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
                 : : "r"(r), "r"(a), "r"(b) : "memory");
}
struct Cam { u8 pad[16]; QM m; };
struct ONode { u8 pad[0x24]; ONode* next; };
struct LNode { u8 pad[4]; s32 v; LNode* next; };
struct LList { LNode* head; s32 n; };
struct Mgr { u8 pad[0xc]; ONode* head; u8 pad2[0x1c]; s32 cnt; s32 a30; s32 n34; };
static inline LNode* LNext(LList* l, LNode* q) { return !q ? l->head : q->next; }
static inline ONode* ONext(Mgr* g, ONode* q) { return !q ? g->head : q->next; }
extern "C" {
u8* func_001050d8(s32);
void func_00105110(u8*);
QM* kn__getProjection(s32);
Cam* kn__getCamera(s32);
s32 YS__MASSEFFECT__exec(ONode*);
void YS__MASSEFFECT__link_zsort_list(ONode*, LList*, u8*, QM*);
void func_001c1890(ONode*);
void YS__MASSEFFECT__make_reference(s32, s32*);
void func_001c16a0(Mgr*, s32);

// 001c14e0: moved to src/anon/unit_001c0638.cpp
void func_001c14e0(Mgr* g);
}

struct Ent { u16 id; s16 idx; s16 mul; s16 val; };
struct Hdr { s16 n; u16 m; s16 z; s16 pad; Ent e[64]; };
struct Src { s8 k; u8 pad[7]; u16 id; u16 pad2; };
struct SrcList { u8 pad[8]; s32 n; u8 pad2[4]; Src s[1]; };
struct Lim { u8 pad[0x14]; s32 v; };
extern "C" {
extern Hdr* D_0035f594;
s32 func_002766d0(void);
SrcList* func_00294000(s32);
void func_002fde18(void*, s32, s32);
s8* func_00276568(void);
s32 func_00294268(Src*);
u16 func_0023aa78(s32);
s32 func_0023aa58(s32);
Lim* func_001aae68(s32);
s32 func_00192048(u16);
s16 func_00192b80(s32);


void Tz__JmStory__GetStoryInfo(void);  // 0x00297478: definition moved into src/anon/unit_00295d28.cpp



}
