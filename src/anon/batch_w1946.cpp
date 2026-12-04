#include "../common/types.h"
struct A19 { u8 p0[0x140]; s32 f140; u8 p1[0x1c]; s32 f160; s32 p164; s32 f168; u8 p2[0x50c - 0x16c]; s32 f50c; u8 p3[0x9b0 - 0x510]; f32 f9b0; };
struct B19 { u16 h0; u16 p2[5]; s32 f0c; u8 p10[0x12]; u16 h22; };
extern "C" {
struct BBSrc { union { f32* v[4]; u8 c; }; s32 n; };
void dk__Aabbox__set_3(f32* out, BBSrc* s) asm("_Z17dk__Aabbox__set_3jjjj");
#define AI(p) (*(f32*)((u32)(p) + (i << 2)))
#define AT(p) (*(f32*)((u8*)(p) + o))
#define UPDK(j) \
    if (AT(s->v[j]) < mn[k]) mn[k] = AT(s->v[j]); \
    else if (mx[k] < AT(s->v[j])) mx[k] = AT(s->v[j]);
#define UPDI(j) \
    if (AT(s->v[j]) < AI(mn)) AI(mn) = AT(s->v[j]); \
    else if (AI(mx) < AT(s->v[j])) AI(mx) = AT(s->v[j]);
#define UPD(j) \
    if (AT(s->v[j]) < AT(mn)) AT(mn) = AT(s->v[j]); \
    else if (AT(mx) < AT(s->v[j])) AT(mx) = AT(s->v[j]);
void dk__Aabbox__set_3(f32* out, BBSrc* s);  // 0x00144630: definition moved into src/anon/unit_00144450.cpp
s32 Tz__JmComplete__isCharaComp(s32);
s32 Tz__JmComplete__isAnsemComp(void);
s32 Tz__JmComplete__isAlbumComp(void);
s32 Tz__JmComplete__isBattleComp(void);
s32 Tz__JmComplete__isQuestComp(s32);
s32 Tz__JmComplete__isMiniGameComp(s32);
s32 Tz__JmComplete__isTreasureComp(s32);
s32 Tz__JmComplete__isNaviComp(s32);
s32 Tz__JmComplete__isSynthesisComp(s32);
s32 Tz__JmComplete__isStoryComp(s32);
s32 Tz__JmComplete__isDiagramComp(s32, s32);
s32 Tz__JmComplete__isPuzzlePieceComp(s32);
s32 Tz__JmComplete__isPuzzleGameComp(s32);
s32 func_002ae890(s32);
static inline __attribute__((always_inline)) s32 h_002ae908(s32 x) {
    if (x == 15) {
        if (!Tz__JmComplete__isCharaComp(-1)) return 0;
        if (!Tz__JmComplete__isAnsemComp()) return 0;
        if (!Tz__JmComplete__isBattleComp()) return 0;
        if (!Tz__JmComplete__isQuestComp(-1)) return 0;
        if (!Tz__JmComplete__isMiniGameComp(-1)) return 0;
        if (!Tz__JmComplete__isTreasureComp(-1)) return 0;
        if (!Tz__JmComplete__isNaviComp(-1)) return 0;
        if (!Tz__JmComplete__isSynthesisComp(-1)) return 0;
        if (!Tz__JmComplete__isPuzzlePieceComp(-1)) return 0;
        if (!Tz__JmComplete__isPuzzleGameComp(-1)) return 0;
        if (!func_002ae890(-1)) return 0;
        if (!Tz__JmComplete__isDiagramComp(1, x)) return 0;
    } else {
        if (!Tz__JmComplete__isAlbumComp()) return 0;
        if (!Tz__JmComplete__isQuestComp(x)) return 0;
        if (!Tz__JmComplete__isMiniGameComp(x)) return 0;
        if (!Tz__JmComplete__isTreasureComp(x)) return 0;
        if (!Tz__JmComplete__isNaviComp(x)) return 0;
        if (!Tz__JmComplete__isStoryComp(x)) return 0;
        if (!Tz__JmComplete__isDiagramComp(0, x)) return 0;
        if (!Tz__JmComplete__isDiagramComp(1, x)) return 0;
        if (!func_002ae890(x)) return 0;
    }
    return 1;
}
s32 Tz__JmComplete__isWorldComp(s32 x);  // 0x002ae908: definition moved into src/anon/unit_002a99c8.cpp
s32 YS__OBJ__is_jump(A19*, B19*);
s32 func_001917c0(void);
static inline __attribute__((always_inline)) bool anyf_0019c218(s32 f) {
    bool v = 0;
    if (f & 4) goto s;
    if (f & 8) goto s;
    if (!(f & 0x10)) goto e;
s:
    v = 1;
e:
    return v;
}
static inline __attribute__((always_inline)) s32 h2_0019c218(A19* a, B19* b) {
    s32 r = 0;
    if (a->f9b0 <= 0.0f) {
        if (a->f140 == 0) goto one;
        if (anyf_0019c218(a->f160)) goto one;
        if ((u8)((b->f0c >> 7) & 1)) goto t4;
        if (a->f160 & 0x400) goto one;
        if (a->f168 & 0x20) goto one;
    t4:
        if (b->f0c & 4) {
        one:
            r = 1;
        }
    }
    return r;
}
static inline __attribute__((always_inline)) s32 h1_0019c218(A19* a, B19* b) {
    if ((b->f0c & 2) && YS__OBJ__is_jump(a, b)) return 0;
    if ((a->f160 & 0x20000) && a->f50c == b->h0) return 1;
    if (b->h22 != 0 && (a->f160 & 0x200000) && a->f50c == b->h22) return 1;
    if (a->f160 & 0x40000000) return 0;
    if ((u8)((b->f0c >> 4) & 1)) {
    } else if (func_001917c0()) return 0;
    if ((u8)((b->f0c >> 8) & 1) && (a->f160 & 0x80000)) return 1;
    return h2_0019c218(a, b);
}
s32 YS__OBJ__can_decide(A19* a, B19* b);  // 0x0019c218: definition moved into src/anon/unit_0019ba60.cpp
}
