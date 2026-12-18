/*
 * System overview: out-of-line (linkonce) copies of small 2D object members that the linker placed
 *   after the toolchain libraries.
 * What it does in the game: builds and tears down the sprite objects used by the menus: layout
 *   sequences (Tz::LaySeq, Tz::LaySeqMess), the light cursor, the help picture and dk::Sprite.
 * Main functions: the Tz::LaySeq/LaySeqMess/LightCur/HelpGra and dk::Sprite destructors (plain and
 *   deleting, the deleting ones free into dk_obj2d_heap), and constructors of big sprite containers
 *   such as the item status widget and the character dictionary page (jm_dic_chara_info_ctor).
 * Globals: the vtable chain dk_obj2d_vtable -> dk_sprite_vtable -> dk_sprite_message_vtable.
 * Connections: the 2D object library (dk::Obj2D, dk::Sprite) and the camp menu (Tz) screens.
 * Struct layouts: src/anon/unit_00323978_structs.hpp.
 */
// Linked unit 0x00323978: linkonce (template) copies of game code that the linker gathered after the
// toolchain libraries. One namespace per old matched source.
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../global/misc.hpp"
#include "unit_00323978_structs.hpp"


// 00323978 (was src/anon/batch_w270.cpp)
namespace n00323978 {
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
void W270_ErrorRaise(void*) asm("_Z10ErrorRaisePv");
void func_00239700(void*) asm("func_00239700");
static inline void w270_init(u8* e) {
    *(void**)e = dk_obj2d_vtable;
    W270_ErrorRaise(e + 12);
    *(void**)e = dk_sprite_vtable;
    func_00239700(e + 24);
    *(void**)e = dk_sprite_message_vtable;
    ((DkSpriteMessage*)e)->text = 0;
}
/*TARGET 00323978*/
// 0x002d6600: definition moved into src/anon/unit_002d62d0.cpp
void func_00323978(u8* p) asm("func_00323978");
// 0x002d6600: definition moved into src/anon/unit_002d62d0.cpp
void func_00323978(u8* p) {
    w270_init(p);
    w270_init(p + 436);
    u8* q = p + 872;
    for (s32 n = 7; n != -1; n--) { w270_init(q); q += 436; }
    u8* r = p + 4360;
    for (s32 n = 7; n != -1; n--) { w270_init(r); r += 436; }
}
}  // namespace n00323978

// 00323ad0 (was src/anon/batch_w1669.cpp)
namespace n00323ad0 {
/*TARGET 00323ad0*/
// 00149f30: static initialiser, now made by gcc in src/harata/libdk/area.cpp
void zero_20_words(u32* p) asm("zero_20_words");
// 00149f30: static initialiser, now made by gcc in src/harata/libdk/area.cpp
void zero_20_words(u32* p) {
    s32 i = 19;
    do { *p = 0; i--;  p++; } while (i >= 0);
}
}  // namespace n00323ad0

// 00323af8 (was src/anon/batch_w26.cpp)
namespace n00323af8 {
// 16-byte vector copied with lq/sq.
struct W26Quad {
    u8 v[16] __attribute__((aligned(16)));
    W26Quad(const W26Quad& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
    }
};
struct W26Head {
    u64 a, b, c, d;
    W26Head(const W26Head& o) {
        u64 x0 = o.a, x1 = o.b, x2 = o.c, x3 = o.d;
        a = x0; b = x1; c = x2; d = x3;
    }
};
struct W26Blk {
    W26Head h;
    W26Quad q[2];
    f32 f;
    W26Blk(const W26Blk& o) : h(o.h), q(o.q), f(o.f) {}
};
inline void* operator new(unsigned int, void* p) { return p; }
/*TARGET 00323af8*/
// Copy-constructs a block in place.
void obj_copy_48_bytes(W26Blk* d, const W26Blk* s) asm("obj_copy_48_bytes");
// Copy-constructs a block in place.
void obj_copy_48_bytes(W26Blk* d, const W26Blk* s) {  // obj_copy_48_bytes
    new (d) W26Blk(*s);
}
}  // namespace n00323af8

// 00323b50 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n00323b50 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Layout sequence destructor: tears down the sequence and resets the vtables down to the
// 2D object base.
/*TARGET 00323b50*/
u32 Tz__LaySeq__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16Tz__LaySeq__dtorjjjj");
u32 Tz__LaySeq__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((U323978_VObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((U323978_VObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n00323b50

// 00323b90 (was src/anon/auto80_199_queue.cpp)
namespace n00323b90 {
// Layout sequence destructor (deleting): tears down its sequence and frees it from the
// 2D heap.
/*TARGET 00323b90*/
void Tz__LaySeq__dtor_delete(u32 self) asm("_Z23Tz__LaySeq__dtor_deletej");
void Tz__LaySeq__dtor_delete(u32 self) {
    u32 s0 = self;
    *(u32*)s0 = addr_D_00347e60();
    func_00239870(s0 + 24);
    *(u32*)s0 = addr_D_00347f98();

    U323978_AllocHolder* base = (U323978_AllocHolder*)dk_obj2d_heap;
    u32 p = base->allocator;
    FnMgr fn = (FnMgr)((U323978_AllocVt*)((U323978_VObj*)p)->vt)->free;
    fn(p, s0);
}
}  // namespace n00323b90

// 00323bf0 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n00323bf0 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Layout sequence message destructor: tears down the sequence and resets the vtables
// down to the 2D object base.
/*TARGET 00323bf0*/
u32 Tz__LaySeqMess__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20Tz__LaySeqMess__dtorjjjj");
u32 Tz__LaySeqMess__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((U323978_VObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((U323978_VObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n00323bf0

// 00323c30 (was src/anon/auto80_199_queue.cpp)
namespace n00323c30 {
// Layout sequence message destructor (deleting): tears down its sequence and frees it
// from the 2D heap.
/*TARGET 00323c30*/
void Tz__LaySeqMess__dtor_delete(u32 self) asm("_Z27Tz__LaySeqMess__dtor_deletej");
void Tz__LaySeqMess__dtor_delete(u32 self) {
    u32 s0 = self;
    *(u32*)s0 = addr_D_00347e60();
    func_00239870(s0 + 24);
    *(u32*)s0 = addr_D_00347f98();

    U323978_AllocHolder* base = (U323978_AllocHolder*)dk_obj2d_heap;
    u32 p = base->allocator;
    FnMgr fn = (FnMgr)((U323978_AllocVt*)((U323978_VObj*)p)->vt)->free;
    fn(p, s0);
}
}  // namespace n00323c30

// 00323c90 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n00323c90 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Sprite destructor (fourth copy): tears down the sequence and resets the vtables down
// to the 2D object base.
/*TARGET 00323c90*/
u32 dk__Sprite__dtor_4(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18dk__Sprite__dtor_4jjjj");
u32 dk__Sprite__dtor_4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((U323978_VObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((U323978_VObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n00323c90

// 00323cd0 (was src/anon/auto80_199_queue.cpp)
namespace n00323cd0 {
// Sprite destructor (deleting, third copy): tears down its sequence and frees it from
// the 2D heap.
/*TARGET 00323cd0*/
void dk__Sprite__dtor_delete_3(u32 self) asm("_Z25dk__Sprite__dtor_delete_3j");
void dk__Sprite__dtor_delete_3(u32 self) {
    u32 s0 = self;
    *(u32*)s0 = addr_D_00347e60();
    func_00239870(s0 + 24);
    *(u32*)s0 = addr_D_00347f98();

    U323978_AllocHolder* base = (U323978_AllocHolder*)dk_obj2d_heap;
    u32 p = base->allocator;
    FnMgr fn = (FnMgr)((U323978_AllocVt*)((U323978_VObj*)p)->vt)->free;
    fn(p, s0);
}
}  // namespace n00323cd0

// 00323d30 (was src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n00323d30 {
u32 func_00239870(u32, u32, u32, u32) asm("_Z13func_00239870jjjj");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
// Light cursor destructor: tears down its sequence and resets the vtables down to the 2D
// object base.
/*TARGET 00323d30*/
u32 Tz__LightCur__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18Tz__LightCur__dtorjjjj");
u32 Tz__LightCur__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    ((U323978_VObj*)r16)->vt = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = func_00239870(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    ((U323978_VObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n00323d30

// 00323d70 (was src/anon/auto80_199_queue.cpp)
namespace n00323d70 {
// Light cursor destructor (deleting): tears down its sequence and frees it from the 2D
// heap.
/*TARGET 00323d70*/
void Tz__LightCur__dtor_delete(u32 self) asm("_Z25Tz__LightCur__dtor_deletej");
void Tz__LightCur__dtor_delete(u32 self) {
    u32 s0 = self;
    *(u32*)s0 = addr_D_00347e60();
    func_00239870(s0 + 24);
    *(u32*)s0 = addr_D_00347f98();

    U323978_AllocHolder* base = (U323978_AllocHolder*)dk_obj2d_heap;
    u32 p = base->allocator;
    FnMgr fn = (FnMgr)((U323978_AllocVt*)((U323978_VObj*)p)->vt)->free;
    fn(p, s0);
}
}  // namespace n00323d70

// 00323dd0 (was src/anon/auto80_199_queue.cpp)
namespace n00323dd0 {
/*TARGET 00323dd0*/
void Tz__HelpGra__dtor(u32 self) asm("_Z17Tz__HelpGra__dtorj");
void Tz__HelpGra__dtor(u32 self) {
    u32 s0 = self;
    *(u32*)s0 = addr_D_0035f490();
    func_002361d0(s0 + 416);
    *(u32*)s0 = addr_D_00347e60();
    func_00239870(s0 + 24);
    *(u32*)s0 = addr_D_00347f98();
}
}  // namespace n00323dd0

// 00323e28 (was src/anon/auto80_199_queue.cpp)
namespace n00323e28 {
// Help picture deleting destructor: destroys its image and sprite and frees it from the
// 2D object heap.
/*TARGET 00323e28*/
void Tz__HelpGra__dtor_delete(u32 self) asm("_Z24Tz__HelpGra__dtor_deletej");
void Tz__HelpGra__dtor_delete(u32 self) {
    u32 s0 = self;
    *(u32*)s0 = addr_D_0035f490();
    func_002361d0(s0 + 416);
    *(u32*)s0 = addr_D_00347e60();
    func_00239870(s0 + 24);
    *(u32*)s0 = addr_D_00347f98();

    U323978_AllocHolder* base = (U323978_AllocHolder*)dk_obj2d_heap;
    u32 p = base->allocator;
    FnMgr fn = (FnMgr)((U323978_AllocVt*)((U323978_VObj*)p)->vt)->free;
    fn(p, s0);
}
}  // namespace n00323e28

// 00323e98 (was src/anon/batch_w97.cpp)
namespace n00323e98 {
// 0x00304ba8: definition moved into src/newlib/libc/reent.c

// ---- 00323e98
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
void func_0031a838(u8*) asm("func_0031a838");
void func_00239700(u8*) asm("func_00239700");
static inline void ctor_323(u8* e) {
    *(u32*)e = (u32)dk_obj2d_vtable;
    func_0031a838(e + 12);
    *(u32*)e = (u32)dk_sprite_vtable;
    func_00239700(e + 24);
    *(u32*)e = (u32)dk_sprite_message_vtable;
    ((DkSpriteMessage*)e)->text = 0;
}
// Constructs the three message sprite arrays of the item status widget (5, 5 and 15
// entries).
/*TARGET 00323e98*/
void itemstat_ctor_msg_arrays(u8* p) asm("itemstat_ctor_msg_arrays");
void itemstat_ctor_msg_arrays(u8* p) {
    {
        u8* e = p + 4;
        s32 i = 4;
        do { ctor_323(e); i--; e += 436; } while (i != -1);
    }
    {
        u8* e = p + 2184;
        s32 i = 4;
        do { ctor_323(e); i--; e += 436; } while (i != -1);
    }
    {
        u8* e = p + 4364;
        s32 i = 14;
        do { ctor_323(e); i--; e += 436; } while (i != -1);
    }
}
}  // namespace n00323e98

// 00323fd8 (was src/anon/batch_w110.cpp)
namespace n00323fd8 {
void func_0031a838(u8*) asm("func_0031a838");
void func_00239700(u8*) asm("func_00239700");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
static inline void CtorC(u8* q) {
    *(u32*)q = (u32)dk_obj2d_vtable;
    func_0031a838(q + 12);
    *(u32*)q = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
    ((DkSpriteMessage*)q)->text = 0;
    *(u32*)q = (u32)dk_sprite_message_vtable;
}
static inline void CtorB(u8* q) {
    ((DkSprite*)q)->flags = 0;
    *(u32*)q = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
}
static inline void CtorArr(u8* q) { for (s32 i = 4; i != -1; i--, q += 436) CtorC(q); }
static inline void CtorC2(u8* q) {
    *(u32*)q = (u32)dk_obj2d_vtable;
    func_0031a838(q + 12);
    *(u32*)q = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
    *(u32*)q = (u32)dk_sprite_message_vtable;
    ((DkSpriteMessage*)q)->text = 0;
}
/*TARGET 00323fd8*/
// Constructs the member objects (vtable chain A -> B -> C) of a 6.5 KB container.
void jm_dic_chara_info_ctor(u8* p) asm("jm_dic_chara_info_ctor");
// Constructs the member objects (vtable chain A -> B -> C) of a 6.5 KB container.
void jm_dic_chara_info_ctor(u8* p) {
    CtorC(p);
    CtorC(p + 436);
    CtorC(p + 872);
    CtorC(p + 1308);
    CtorArr(p + 1744);
    u8* q = p + 3924;
    for (s32 i = 4; i != -1; i--, q += 436) CtorC2(q);
    CtorB(p + 6104);
    CtorB(p + 6512);
}
}  // namespace n00323fd8

// 003241a0 (was src/anon/batch_w3901.s)
namespace n003241a0 {
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
void func_0031a838(u8*) asm("func_0031a838");
void func_00239700(u8*) asm("func_00239700");
// 408-byte element (vtable dk_sprite_vtable, sequence at +24).
static inline void CtorB(u8* q) {
    ((DkSprite*)q)->flags = 0;
    *(u32*)q = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
}
// 436-byte element (vtable chain dk_obj2d_vtable -> dk_sprite_vtable -> dk_sprite_message_vtable). One constructor for every
// use below. The last vtable's address is taken before the sequence constructor call, so it is
// already in a register when the first of the three single members is built.
static inline void CtorC(u8* q) {
    *(u32*)q = (u32)dk_obj2d_vtable;
    func_0031a838(q + 12);
    *(u32*)q = (u32)dk_sprite_vtable;
    u8* vt = dk_sprite_message_vtable;
    func_00239700(q + 24);
    *(void**)q = vt;
    ((DkSpriteMessage*)q)->text = 0;
}
/*TARGET 003241a0*/
// Constructor of a 38.9 KB container: A[9][8], A, three C, C[9], C[9] (A = 408 bytes, C = 436 bytes).
void func_003241a0(u8* p) asm("func_003241a0");
void func_003241a0(u8* p) {
    u8* r = p;
    for (s32 i = 8; i != -1; i--) {
        u8* e = r;
        for (s32 j = 7; j != -1; j--) { CtorB(e); e += 408; }
        r += 3264;
    }
    CtorB(p + 29376);
    CtorC(p + 29784);
    CtorC(p + 30220);
    CtorC(p + 30656);
    u8* x = p + 31092;
    s32 off = 35016;  // offset of the second C[9]
    for (s32 i = 8; i != -1; i--) { CtorC(x + (8 - i) * 436); }
    u8* y = p + off;
    for (s32 i = 8; i != -1; i--) { CtorC(y); y += 436; }
}
}  // namespace n003241a0
