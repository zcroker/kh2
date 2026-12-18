/*
 * System overview: World map landing info window (dk::WM_LANDING_INFO), second part: D2/D1/D0 dtors
 *   to the end of the file. The first part (unit_002c6eb8.cpp).
 * Classes: dk::WM_LANDING_INFO (9).
 * Functions: dk::WM_LANDING_INFO::exit, dk::WM_LANDING_INFO::destroy, dk::WM_LANDING_INFO::dtor,
 *   dk::WM_LANDING_INFO::dtor_base, dk::WM_LANDING_INFO::dtor_delete,
 *   dk::WM_LANDING_INFO::leave_req, dk::WM_LANDING_INFO::setupKey, dk::WM_LANDING_INFO::start,
 *   dk::WM_LANDING_INFO::update, halfword_375540_b and 2 more.
 * Uses: worldmap::Key, YI::IMAGE_FREEZE, YI::LAYOUT, YI::IMAGE_CACHE, dk::Obj2D,
 *   dk_obj2d_is_registered, dk_obj2d_vtable, dk_sprite_set_parent, dk_sprite_vtable.
 * Struct layouts: src/anon/unit_002c7e68_structs.hpp.
 */
// Linked unit 0x2c7e68-0x2c87f8: world map landing info window (dk::WM_LANDING_INFO), second part:
// D2/D1/D0 dtors to the end of the file. The first part (unit_002c6eb8.cpp) needs -fno-strict-aliasing,
// this part needs strict aliasing (vptr store before the handle load in the dtors).
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_0014ecb8_structs.hpp"
#include "unit_002c7e68_structs.hpp"

// ---- 002c7e68 (from batch_w289.cpp)
namespace n002c7e68 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* dk_wm_landing_info_vtable[] asm("dk_wm_landing_info_vtable");
extern void* tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* dk_wm_landing_info_instance asm("dk_wm_landing_info_instance");
void func_00170950(void*) asm("func_00170950");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
// set_vtbl_36eac8_then_call
typedef void (*Dtor2c7e68)(u8*);
#define DestroyArr2c7e68(B, E, SZ) \
    if ((B) != 0) { \
        u8* e = (E); \
        u8* b = (B); \
        for (;;) { \
            if (b == e) break; \
            e -= (SZ); \
            (*(Dtor2c7e68**)e)[3](e); \
        } \
    }
static inline __attribute__((always_inline)) void Seq2c7e68(u8* q) {
    *(void***)q = dk_sprite_vtable;
    func_00239870(q + 24);
    *(void***)q = dk_obj2d_vtable;
}
static inline __attribute__((always_inline)) void Body2c7e68(u8* p) {
    *(void***)p = dk_wm_landing_info_vtable;
    func_00170950((void*)((WmLandingInfo*)p)->file_buf);
    dk_wm_landing_info_instance = (dk_wm_landing_info_instance == p) ? 0 : dk_wm_landing_info_instance;
    DestroyArr2c7e68(p + 5120, p + 5936, 408);
    Seq2c7e68(p + 4712);
    DestroyArr2c7e68(p + 3488, p + 4712, 408);
    DestroyArr2c7e68(p + 2672, p + 3488, 408);
    Seq2c7e68(p + 2264);
    Seq2c7e68(p + 1856);
    DestroyArr2c7e68(p + 632, p + 1856, 408);
    Seq2c7e68(p + 196);
    ((WmLandingInfo*)p)->sub_vt = tz_layout_vtable;
    YI__LAYOUT__dtor(p + 76);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(p + 52);  // set_vtbl_36eac8_then_call
    ((WmLandingInfo*)p)->sub_vt = dk_obj2d_vtable;
    *(void***)p = dk_obj2d_vtable;
}

void dk__WM_LANDING_INFO__dtor_base(u8* p) asm("dk__WM_LANDING_INFO__dtor_base");
void dk__WM_LANDING_INFO__dtor_base(u8* p) {
    Body2c7e68(p);
}
#undef DestroyArr2c7e68
}  // namespace n002c7e68

// ---- 002c8028 (from batch_w289.cpp)
namespace n002c8028 {
extern void* dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern void* dk_sprite_vtable[] asm("dk_sprite_vtable");
extern void* dk_wm_landing_info_vtable[] asm("dk_wm_landing_info_vtable");
extern void* tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* dk_wm_landing_info_instance asm("dk_wm_landing_info_instance");
void func_00170950(void*) asm("func_00170950");
void func_00239870(u8*) asm("func_00239870");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
// set_vtbl_36eac8_then_call
typedef void (*Dtor2c7e68)(u8*);
#define DestroyArr2c7e68(B, E, SZ) \
    if ((B) != 0) { \
        u8* e = (E); \
        u8* b = (B); \
        for (;;) { \
            if (b == e) break; \
            e -= (SZ); \
            (*(Dtor2c7e68**)e)[3](e); \
        } \
    }
static inline __attribute__((always_inline)) void Seq2c7e68(u8* q) {
    *(void***)q = dk_sprite_vtable;
    func_00239870(q + 24);
    *(void***)q = dk_obj2d_vtable;
}
static inline __attribute__((always_inline)) void Body2c7e68(u8* p) {
    *(void***)p = dk_wm_landing_info_vtable;
    func_00170950((void*)((WmLandingInfo*)p)->file_buf);
    dk_wm_landing_info_instance = (dk_wm_landing_info_instance == p) ? 0 : dk_wm_landing_info_instance;
    DestroyArr2c7e68(p + 5120, p + 5936, 408);
    Seq2c7e68(p + 4712);
    DestroyArr2c7e68(p + 3488, p + 4712, 408);
    DestroyArr2c7e68(p + 2672, p + 3488, 408);
    Seq2c7e68(p + 2264);
    Seq2c7e68(p + 1856);
    DestroyArr2c7e68(p + 632, p + 1856, 408);
    Seq2c7e68(p + 196);
    ((WmLandingInfo*)p)->sub_vt = tz_layout_vtable;
    YI__LAYOUT__dtor(p + 76);  // set_vtbl_36eae8_then_call
    YI__IMAGE_FREEZE__dtor(p + 52);  // set_vtbl_36eac8_then_call
    ((WmLandingInfo*)p)->sub_vt = dk_obj2d_vtable;
    *(void***)p = dk_obj2d_vtable;
}

void dk__WM_LANDING_INFO__dtor(u8* p) asm("dk__WM_LANDING_INFO__dtor");
void dk__WM_LANDING_INFO__dtor(u8* p) {
    Body2c7e68(p);
}
#undef DestroyArr2c7e68
}  // namespace n002c8028

// ---- 002c81e8 (from batch_w290.cpp)
namespace n002c81e8 {
extern void* dk_wm_landing_info_vtable[] asm("dk_wm_landing_info_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u32 dk_wm_landing_info_instance asm("dk_wm_landing_info_instance");
void func_00170950(u32) asm("func_00170950");
void func_00239870(void*) asm("func_00239870");
void YI__LAYOUT__dtor(void*) asm("YI__LAYOUT__dtor");
// set_vtbl_36eae8_then_call
void YI__IMAGE_FREEZE__dtor(void*) asm("YI__IMAGE_FREEZE__dtor");
// set_vtbl_36eac8_then_call
void func_00105110(void*) asm("func_00105110");
struct W290VE { virtual void f0(); virtual void f1(); virtual void f2(); virtual ~W290VE(); u8 pad[404]; };
struct W290B0 { u32 vt; ~W290B0() { vt = (u32)dk_obj2d_vtable; } };
struct W290S24 { u8 d[384]; ~W290S24() { func_00239870(this); } };
struct W290E1 : W290B0 { u8 p[20]; W290S24 s; ~W290E1() { vt = (u32)dk_sprite_vtable; } };
struct W290S52 { u8 d[24]; ~W290S52() { YI__IMAGE_FREEZE__dtor(this); } };
struct W290S76 { u8 d[120]; ~W290S76() { YI__LAYOUT__dtor(this); } };
struct W290M28 : W290B0 { u8 p[20]; W290S52 a; W290S76 b; ~W290M28() { vt = (u32)tz_layout_vtable; } };
struct W290Big : W290B0 {
    u8 p4[24];
    W290M28 m28;
    W290E1 m196;
    u8 p604[28];
    W290VE a632[3];
    W290E1 m1856;
    W290E1 m2264;
    W290VE a2672[2];
    W290VE a3488[3];
    W290E1 m4712;
    W290VE a5120[2];
    ~W290Big() __attribute__((always_inline));
};
inline W290Big::~W290Big() {
        *(void***)this = dk_wm_landing_info_vtable;
        func_00170950(((WmLandingInfo*)this)->file_buf);
        u32 t = dk_wm_landing_info_instance;
        if (t == (u32)this) t = 0;
        dk_wm_landing_info_instance = t;
}


void dk__WM_LANDING_INFO__dtor_delete(W290Big* p) asm("dk__WM_LANDING_INFO__dtor_delete");
void dk__WM_LANDING_INFO__dtor_delete(W290Big* p) {
    p->~W290Big();
    func_00105110(p);
}
}  // namespace n002c81e8

// ---- 002c83a8 (from tiny.cpp)
namespace n002c83a8 {
extern u32 worldmap_total_info_base_num_table asm("worldmap_total_info_base_num_table");


u32 halfword_375540_b(u32 a0, u32 a1, u32 a2, u32 a3) asm("halfword_375540_b");
u32 halfword_375540_b(u32 a0, u32 a1, u32 a2, u32 a3) {  // halfword_375540_b
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(s32)(*(s16*)((u32)&worldmap_total_info_base_num_table + ((u32)a1 << 1) + (0)));
}
}  // namespace n002c83a8

// ---- 002c83c0 (from auto80_199_queue.cpp)
namespace n002c83c0 {


// Per-frame update of the world map landing info window: updates its sprites and clears
// the image cache when it closes.
void dk__WM_LANDING_INFO__update(u8* wmLandingInfo) asm("dk__WM_LANDING_INFO__update");
void dk__WM_LANDING_INFO__update(u8* wmLandingInfo) {
    u8* s1 = wmLandingInfo;
    u8* t6 = wmLandingInfo + 196;
    u8* s0;

    u32 flags = ((WmLandingInfo*)wmLandingInfo)->flags;
    flags = flags & 1;
    if (flags != 0) {
        u32* vt = *(u32**)wmLandingInfo;
        ((VCall20)vt[5])(wmLandingInfo);
        return;
    }

    if (func_00139538(t6) == 0) {
        goto L_fail;
    }
    if (func_00139538(s1 + 1856) == 0) {
        goto L_fail;
    }
    if (func_00139538(s1 + 2264) == 0) {
        goto L_fail;
    }

    s0 = s1 + 28;
    if (dk_obj2d_is_registered(s0) != 0) {
        func_00139510(s0);
    }

    flags = ((WmLandingInfo*)s1)->flags;
    flags = flags | 1;
    ((WmLandingInfo*)s1)->flags = flags;
    return;

L_fail:
    YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
}
}  // namespace n002c83c0

// ---- 002c8478: forwards the object's handle at +5936 (never written before)
namespace n002c8478 {
void to_236830(u32) asm("to_236830");
void func_002c8478(u8* p) asm("func_002c8478");
void func_002c8478(u8* p) { to_236830(((WmLandingInfo*)p)->image); }
}  // namespace n002c8478

// ---- 002c8490 (from auto80_199_queue.cpp)
namespace n002c8490 {


// Hides the world map landing info window's three sprites.
void dk__WM_LANDING_INFO__leave_req(u8* self) asm("dk__WM_LANDING_INFO__leave_req");
void dk__WM_LANDING_INFO__leave_req(u8* self) {
    u8* s0 = self + 196;
    u8* s1 = self + 1856;
    u8* s2 = self + 2264;

    if (dk_obj2d_is_registered(s0) != 0) {
        func_00139510(s0);
    }

    if (dk_obj2d_is_registered(s1) != 0) {
        func_00139510(s1);
    }

    if (dk_obj2d_is_registered(s2) != 0) {
        func_00139510(s2);
    }
}
}  // namespace n002c8490

// ---- 002c8520 (from tiny_auto80.cpp)
namespace n002c8520 {


// Destroys the landing info object through its vtable.
void dk__WM_LANDING_INFO__destroy(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__WM_LANDING_INFO__destroy");
void dk__WM_LANDING_INFO__destroy(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14, r15;
    if (r4 != 0u) {
        r15 = *(u32*)((u32)r4 + (s32)(0));
        r14 = *(u32*)((u32)r15 + (s32)(16));
        ((void(*)(u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7);
    }
}
}  // namespace n002c8520

// ---- 002c8550 (from auto80_199_queue.cpp)
namespace n002c8550 {


// Resets three sprites of the world map landing info window to sequences 154, 74 and 67
// with no sequence number.
void func_002c8550(u8* a0) asm("func_002c8550");
void func_002c8550(u8* a0) {
    u8* s0 = a0;
    u8* sprite = a0 + 196;
    s32 sqNum = -1;

    func_00138c10(sprite, 154);
    ((DkSprite*)sprite)->sq_num = sqNum;

    u8* s3 = s0 + 1856;
    func_00138c10(s3, 74);
    ((DkSprite*)s3)->sq_num = sqNum;

    s0 = s0 + 2264;
    func_00138c10(s0, 67);
    ((DkSprite*)s0)->sq_num = sqNum;
}
}  // namespace n002c8550

// ---- 002c85c8 (from batch_w56.cpp)
namespace n002c85c8 {
// 002c85c8
s32 dk__WM_LANDING__is_jump(u32) asm("dk__WM_LANDING__is_jump");
void dk__WM_LANDING_INFO__leave_req(u8*) asm("dk__WM_LANDING_INFO__leave_req");
void* func_001050d8(u32) asm("func_001050d8");
void dk__WM_LANDING_INFO__WM_LANDING_INFO(void*, u32) asm("dk__WM_LANDING_INFO__WM_LANDING_INFO");
extern u8* dk_wm_landing_info_instance asm("dk_wm_landing_info_instance");

// Opens the world map landing info window for world `a`, replacing the one already shown
// for another world.
void dk__WM_LANDING_INFO__start(u32 a) asm("dk__WM_LANDING_INFO__start");
void dk__WM_LANDING_INFO__start(u32 a)
{
    if (dk__WM_LANDING__is_jump(a)) return;
    u8* p = dk_wm_landing_info_instance;
    if (p) {
        if (((WmLandingInfo*)p)->id == a) return;
        dk__WM_LANDING_INFO__leave_req(p);
        dk_wm_landing_info_instance = 0;
    }
    dk__WM_LANDING_INFO__WM_LANDING_INFO(func_001050d8(5944), a);
}
}  // namespace n002c85c8

// ---- 002c8648: dk::WM_LANDING_INFO::exit (from src/worldmap/wm_landing_info.cpp)
namespace n002c8648 {
extern u32 dk_wm_landing_info_instance asm("dk_wm_landing_info_instance");
void WM_LANDING_INFO_fadeout(u32) asm("func_002c8550");
// Fades out and forgets the world map landing info window.
void WM_LANDING_INFO_exit() asm("_ZN2dk15WM_LANDING_INFO4exitEv");
void WM_LANDING_INFO_exit() {
    u32 ptr = dk_wm_landing_info_instance;
    if (ptr) {
        WM_LANDING_INFO_fadeout(ptr);
        dk_wm_landing_info_instance = 0;
    }
}
}  // namespace n002c8648

// ---- 002c8680 (from batch_w3708.cpp)
namespace n002c8680 {
struct Sub { u8 pad[0x18c]; void* p18c; s32 x190; u8 pad2[4]; };
struct Cnt { u8 pad[0x19c]; s32 x19c; s32 x1a0; };
struct Self {
    u8 pad0[0xc4];
    Cnt cnt;          // 0xc4 .. 0x264
    u8 pad1[0x278 - 0x268];
    Sub subs[1];      // 0x278 (overlaps 0x290)
};
s32 worldmap__Key__getOpenNum(s32) asm("worldmap__Key__getOpenNum");
s32 worldmap__Key__countBothFlagsSet(s32) asm("worldmap__Key__countBothFlagsSet");
void dk__Sprite__create(Sub*, s32, s32, s32, s32, s32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(Sub*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(Sub*, s32) asm("dk_sprite_set_parent");
void func_00139660(Sub*) asm("func_00139660");
void func_00139688(Sub*) asm("func_00139688");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa58(void*) asm("func_0023aa58");
void func_00138c68(Sub*, s32, s32) asm("func_00138c68");

void dk__WM_LANDING_INFO__setupKey(Self* self, s32 arg) asm("dk__WM_LANDING_INFO__setupKey");
// Every use goes through this accessor (no pointer variable in the loop): loop.c then makes the
// pointer a reduced giv whose start value is set after the hoisted 150, as in the original.
static inline Sub* SubAt(Self* self, s32 i) { return &self->subs[i]; }
// Sets up the key display in the world map landing info window: counts the opened keys
// (keyholes) and creates their sprites.
void dk__WM_LANDING_INFO__setupKey(Self* self, s32 arg) {
    s32 n = worldmap__Key__getOpenNum(arg);
    if (n != 0) {
        s32 i = 0;
        s32 m = worldmap__Key__countBothFlagsSet(arg);
        Cnt* c; u8* z;
        if (i < n) {
c = &self->cnt; z = (u8*)self + 0x290;
            do {
                dk__Sprite__create(SubAt(self, i), 0x7585, ((WmLandingInfo*)self)->unit, (s32)((WmLandingInfo*)self)->image, i < m ? 150 : 149, 201);
                SubAt(self, i)->p18c = c;
                dk__Obj2D__DoubleSuicideOn(SubAt(self, i));
                if (SubAt(self, i)->p18c) {
                    SubAt(self, i)->x190 = 0;
                    dk__Obj2D__DoubleSuicideOn(SubAt(self, i));
                    if (SubAt(self, i)->x190) dk_sprite_set_parent(SubAt(self, i), 0);
                }
                func_00139660(SubAt(self, i));
                func_00139688(SubAt(self, i));
                s32 a = func_0023aa18(z);
                func_00138c68(SubAt(self, i), a - func_0023aa58(z) * i, 0);
                dk__Obj2D__DoubleSuicideOn(SubAt(self, i));
                i++;
            } while (i < n);
        } else {
c = &self->cnt; z = (u8*)self + 0x290;
        }
        s32 v = -func_0023aa58(z);
        c->x1a0 = 0;
        c->x19c = v * n / 2;
    }
}
}  // namespace n002c8680

