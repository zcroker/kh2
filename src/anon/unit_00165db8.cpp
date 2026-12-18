/*
 * System overview: occlusion objects (dk::ObjOcc), shapes that block the view or a line of sight.
 * What it does in the game: dk::ObjOcc::intersectLine tests a line against the occluders and
 *   returns the hit point, its id and the object; probably used by the camera and targeting.
 * Main functions: intersectLine, each (steps to the next enabled occluder), and the static
 *   initialiser that clears the list.
 * Globals: dk_obj_occ_list (the list head of all occlusion objects).
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"


// 00165db8 (from src/anon/batch_w3681.cpp)
namespace n00165db8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct Ctx { u16 id; };
union PU { s32* p; u16 h; };
s32* dk__ObjOcc__each(s32*) asm("dk__ObjOcc__each");
s32 dk__OctCollFile__isSmallMatrix(s32) asm("dk__OctCollFile__isSmallMatrix");
void func_00141c18(s32, s32, s32, u32, s32) asm("func_00141c18");
s32 dk__OctCollFile__intersectLine(s32, QWord*, QWord*, Ctx*, s32) asm("dk__OctCollFile__intersectLine");
s32 dk__ObjOcc__intersectLine(QWord* a0, QWord* out, u16* outId, s32 a3, s32 t0, u8 t1, s32** outP, s32 t3, s32 skip) asm("dk__ObjOcc__intersectLine");
// a0 and found get no call-saved register (s0-s8 are all taken) and live in the frame next to c.
// The out-pointers are written through a union (alias set 0), and skip is const (its stack load does not
// depend on those stores): both set the order of the entry stores.
s32 dk__ObjOcc__intersectLine(QWord* a0, QWord* out, u16* outId, s32 a3, s32 t0, u8 t1, s32** outP, s32 t3, const s32 skip) {
    QWord tmp;
    Ctx c;
    s32 found;
    s32* p = 0;
    ((PU*)outP)->p = 0;
    ((PU*)outId)->h = 0xffff;
    c.id = 0xffff;
    found = 0;
    while ((p = dk__ObjOcc__each(p)) != 0) {
        if (p[0] == skip) continue;
        if (dk__OctCollFile__isSmallMatrix(p[1])) continue;
        func_00141c18(p[1], a3, t0, t1, 0);
        if (dk__OctCollFile__intersectLine(p[1], a0, &tmp, &c, t3)) {
            found = 1;
            *out = tmp;
            a0[1] = *out;
            ((PU*)outP)->p = p;
            *outId = c.id;
        }
    }
    return found;
}
} // n00165db8

// 00165ef0 (from src/anon/batch_w13.cpp)
namespace n00165ef0 {
struct ObjOccV { u32 f_0; u32 f_4; u32 f_8; };
extern u8* dk_obj_occ_list asm("dk_obj_occ_list");
// Steps to the next occlusion object that is not disabled.
u8* dk__ObjOcc__each(u8* p) asm("dk__ObjOcc__each");
u8* dk__ObjOcc__each(u8* p) {
    do {
        p = p ? *(u8**)(p + 12) : dk_obj_occ_list;
    } while (p && (((ObjOccV*)p)->f_8 & 2));
    return p;
}
} // n00165ef0

// 00165f28 (gap: static initialiser of the list head at 0x4f41c0, kept as a plain function)
namespace n00165f28 {
struct LIST2 { u32 head; u32 tail; void init() { head = 0; tail = 0; } };
extern LIST2 dk_obj_occ_list asm("dk_obj_occ_list");
// Static setup for occlusion objects: clears their list.
void dk__ObjOcc__static_init_and_destroy(u32 init, u32 prio) asm("_Z35dk__ObjOcc__static_init_and_destroyjjjj");
void dk__ObjOcc__static_init_and_destroy(u32 init, u32 prio) {
    if (prio == 0xffff && init == 1) {
        LIST2* l = &dk_obj_occ_list;
        l->tail = 0;
        dk_obj_occ_list.head = 0;
    }
}
} // n00165f28

// 00165f50 (from src/anon/tiny_wrappers_more.cpp)
namespace n00165f50 {
u32 dk__ObjOcc__static_init_and_destroy(u32, u32, u32, u32) asm("_Z35dk__ObjOcc__static_init_and_destroyjjjj");
u32 dk__ObjOcc__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__ObjOcc__static_init");
u32 dk__ObjOcc__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__ObjOcc__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
} // n00165f50
