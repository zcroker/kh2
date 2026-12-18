/*
 * System overview: the selector/list menu base and Jiminy puzzle checks.
 * What it does in the game: the shared base for list screens opened from the camp menu (lists,
 * list pictures and messages, slot checks, warning and confirm windows), small help message
 * objects, the Journal puzzle checks (number of pieces, whether a puzzle can be selected), and a
 * shop confirm window.
 * Main classes: Tz::CmSLBase (Init, InitSeqNumTbl, SetupSlotCheck, SetupWarningConfirm/
 * SetupWarningWin/LeaveWarningWin/LoopWarningWin, SetWarningMess, SetupList/SetupListGra,
 * SetListMess); Tz::SmHelpMsg (Create); Tz::JmPuzzle (isEnable/SelCheck/GameSelCheck,
 * JmPuzzle_CalcMaxPiece); OvlShop::ItemShop::SetupConfirm; Tz::CmSave.
 * Connections: the camp menu entry points (unit_002530c8.cpp), Tz::Select.
 */
// Linked unit (see linked_units.tsv); one namespace per old matched source.
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "unit_002b3ac8_structs.hpp"
#include "unit_001391c8_structs.hpp"   // Obj2DManager (dk_obj2d_heap)

// 002b3ac8 (was src/tozawa/jm_puzzle.cpp)
namespace n002b3ac8 {
extern s8 jm_puzzle_grid_layout_table[] asm("jm_puzzle_grid_layout_table");
/*TARGET 002b3ac8*/
// 0x002aeb28: definition moved into src/anon/unit_002aeb28.cpp

u32 JmPuzzle_CalcMaxPiece(s32 a0) asm("_ZN2Tz8JmPuzzle12CalcMaxPieceEi");
u32 JmPuzzle_CalcMaxPiece(s32 a0) {
    s8* p = (s8*)((u8*)&jm_puzzle_grid_layout_table + (a0 << 2));
    return (s32)p[0] * (s32)p[1];
}
}  // namespace n002b3ac8

// 002b3ae8 (was src/anon/batch_w38.cpp)
namespace n002b3ae8 {
void* YS__JIGSAW__Each(void*) asm("YS__JIGSAW__Each");
// record_range_check_or_first
s32 YS__JIGSAW__is_get(void*) asm("YS__JIGSAW__is_get");
s32 func_00276c18(void) asm("func_00276c18");
// Returns 1 when the Journal puzzle page is available (any puzzle piece owned or the
// cheat check passes).
/*TARGET 002b3ae8*/
s32 Tz__JmPuzzle__isEnable(void) asm("Tz__JmPuzzle__isEnable");
s32 Tz__JmPuzzle__isEnable(void) {
    void* p = 0;
    s32 found = 0;
    while ((p = YS__JIGSAW__Each(p)) != 0) {  // record_range_check_or_first
        if (YS__JIGSAW__is_get(p)) {
            found = 1;
            break;
        }
    }
    return found || func_00276c18();
}
}  // namespace n002b3ae8

// 002b3b60 (was src/anon/tiny.cpp)
namespace n002b3b60 {
extern u32 D_00374cb0 asm("D_00374cb0");
/*TARGET 002b3b60*/
// 0x0029ae30: definition moved into src/anon/unit_00299920.cpp

u32 halfword_table_374cb0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21halfword_table_374cb0jjjj");
// 0x0029ae30: definition moved into src/anon/unit_00299920.cpp

u32 halfword_table_374cb0(u32 a0, u32 a1, u32 a2, u32 a3) {  // halfword_table_374cb0
    (void)a1;
    (void)a2;
    (void)a3;
    return *(u16*)((u32)&D_00374cb0 + ((u32)a0 << 2) + (0));
}
}  // namespace n002b3b60

// 002b3b78 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n002b3b78 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// 0x0029ecf0: definition moved into src/anon/unit_0029d008.cpp

// --------------------
struct E2b3b78 { s32 flags; u8 pad[32]; };
extern E2b3b78* jm_puzzle_image_info asm("jm_puzzle_image_info");
s32 func_00287bc0() asm("func_00287bc0");
// Tests whether puzzle entry `a` may be chosen on the Journal puzzle page (its completed
// flag). Returns nonzero if it can be selected.
/*TARGET 002b3b78*/
s32 Tz__JmPuzzle__SelCheck(s32 a) asm("Tz__JmPuzzle__SelCheck");
s32 Tz__JmPuzzle__SelCheck(s32 a) {
    s32 r = 0;
    if (a < 0) return 1;
    switch (func_00287bc0()) {
    case 28: {
        E2b3b78* e = jm_puzzle_image_info;
        s32 j = 0;
        s32 i;
        for (i = 0; i < 10; i++, e++) {
            if (e->flags & 0x1000000) {
                if (j == a) {
                    r = (e->flags >> 25) & 1;
                    break;
                }
                j++;
            }
        }
        break;
    }
    case 27: case 30:
        r = 1;
        break;
    case 29: case 31: case 32: case 33:
        r = 0;
        break;
    }
    return r;
}
}  // namespace n002b3b78

// 002b3c38 (was src/anon/batch_w78.cpp)
namespace n002b3c38 {
// One 4-byte piece slot of the puzzle save area (func_002a9d68); 48 slots per puzzle image.
struct JmSlot3c38 { s8 c0; s8 c1; s8 c2; s8 c3; };
struct JmSav3c38 {
    u8 pad_0x0[0x1e8];
    JmSlot3c38 slot[1];     // 0x1e8 [image * 48 + grid index]
};
typedef char check_JmSav3c38_slot[(offsetof(JmSav3c38, slot) == 0x1e8) ? 1 : -1];
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vsub(W78Vec* d, const W78Vec* a, const W78Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline W78Vec operator-(const W78Vec& a, const W78Vec& b) { W78Vec r; vsub(&r, &a, &b); return r; }
u8* Tz__JmPuzzle__GetImageInfo(s32) asm("Tz__JmPuzzle__GetImageInfo");
// list_entry_by_index_checked
u8* w78_9d68(void) asm("func_002a9d68");
s32 jmpuzzle_grid_index(s16, s16) asm("jmpuzzle_grid_index");
extern u8* jm_puzzle_work asm("jm_puzzle_work");
// Puzzle selection check: when `mask` has any of bits 0xc0004 and work flag 0x800 is clear,
// returns whether the save slot of the cursor's grid cell in the current image is filled (>= 0);
// otherwise returns 1.
/*TARGET 002b3c38*/
s32 Tz__JmPuzzle__GameSelCheck(u32 mask) asm("Tz__JmPuzzle__GameSelCheck");
s32 Tz__JmPuzzle__GameSelCheck(u32 mask) {
    s32 r = 1;
    u8* a = Tz__JmPuzzle__GetImageInfo(-1);  // list_entry_by_index_checked
    u8* b = w78_9d68();
    u8* t = jm_puzzle_work;
    s32 k = (((JmPuzzleWork*)t)->flags >> 10) & 2;  // sel * 2
    JmPuzzleWork* tk = (JmPuzzleWork*)((u8*)k + (u32)t);
    s32 v = jmpuzzle_grid_index(tk->x[0], tk->y[0]);  // x[sel], y[sel]
    s8 x = ((JmSav3c38*)b)->slot[a[2] * 48 + v].c0;
    if ((mask & 0xc0004) && !(((JmPuzzleWork*)jm_puzzle_work)->flags & 0x800)) r = x >= 0;
    return r;
}
}  // namespace n002b3c38

// 002b3d00 (was src/anon/batch_w86.cpp)
namespace n002b3d00 {
struct Alloc;
typedef void* (*AFn)(Alloc*, s32, s32);
struct Alloc { AFn* vt; };
struct Sys { u8 p0[20]; Alloc* alloc; };
union SysP { Sys* p; u32 u; };
struct T { u32 vt; u8 p4[8]; u32 f12; u8 p16[60]; };
struct Obj { u32 a; u32 b; u32 c; };
extern SysP g_sys asm("dk_obj2d_heap");
extern u8 D_0035ebb8[] asm("D_0035ebb8");
static inline T* NewT(void* p)
{
    T* t = (T*)p;
    t->f12 = 0;
    t->vt = (u32)D_0035ebb8;
    return t;
}
// Help message constructor: allocates one part, an array of three parts and another part from the
// system allocator.
/*TARGET 002b3d00*/
void Tz__SmHelpMsg__SmHelpMsg_2(Obj* o) asm("Tz__SmHelpMsg__SmHelpMsg_2");
void Tz__SmHelpMsg__SmHelpMsg_2(Obj* o)
{
    o->a = 0;
    o->b = 0;
    o->c = 0;
    o->a = (u32)NewT(g_sys.p->alloc->vt[0](g_sys.p->alloc, 76, 0));
    u32* y = (u32*)g_sys.p->alloc->vt[0](g_sys.p->alloc, 232, 0);
    y[0] = 3;
    T* e = (T*)(y + 1);
    T* p = e;
    for (s32 k = 2; k != -1; k--, p++) NewT(p);
    o->b = (u32)e;
    o->c = (u32)NewT(g_sys.p->alloc->vt[0](g_sys.p->alloc, 76, 0));
}
}  // namespace n002b3d00

// 002b3df8 (was src/anon/batch_w87.cpp)
namespace n002b3df8 {
// 0x0029c880: definition moved into src/anon/unit_0029ba88.cpp

// ---- 0x2b3df8: allocates one object, an array of three, and one more ----
typedef void* (*AllocFn)(void*, s32, s32);
union GA { u8* p; u32 u; void* v; };
extern GA dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 D_0035ebb8[] asm("D_0035ebb8");
struct T76 { void* vt; u32 f4, f8, f12; u8 pad[60]; };
static inline void* alloc76(s32 n) {
    void* a = (void*)((Obj2DManager*)dk_obj2d_heap.p)->allocator;
    return (*(AllocFn*)(*(u8**)a))(a, n, 0);
}
// Constructor of the small help message: creates its three parts (one item, a 3-item
// array and one more item) with the base vtable.
/*TARGET 002b3df8*/
void Tz__SmHelpMsg__SmHelpMsg(GA* p) asm("Tz__SmHelpMsg__SmHelpMsg");
void Tz__SmHelpMsg__SmHelpMsg(GA* p) {
    p[0].u = 0;
    p[1].u = 0;
    p[2].u = 0;
    T76* o = (T76*)alloc76(76);
    o->f12 = 0;
    *(u32*)o = (u32)D_0035ebb8;
    p[0].v = o;
    u32* q = (u32*)alloc76(232);
    q[0] = 3;
    T76* e = (T76*)(q + 1);
    T76* it = e;
    for (s32 n = 2; n != -1; n--, it++) {
        it->f12 = 0;
        it->vt = D_0035ebb8;
    }
    p[1].v = e;
    o = (T76*)alloc76(76);
    o->f12 = 0;
    o->vt = D_0035ebb8;
    p[2].v = o;
}
}  // namespace n002b3df8

// 002b3ef0 (was src/anon/batch_w89.cpp)
namespace n002b3ef0 {
struct Heap { void (**vt)(Heap*, void*); };
struct HeapHolder { u8 pad[20]; Heap* heap; };
extern "C" HeapHolder* dk_obj2d_heap;
struct Elem76 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~Elem76();
    u8 pad[72];
    static void operator delete[](void* p) { dk_obj2d_heap->heap->vt[1](dk_obj2d_heap->heap, p); }
};
struct VB { void (**vt)(VB*); };
struct Res3 { VB* a; Elem76* arr; VB* c; };
/*TARGET 002b3ef0*/
// Releases the three owned resources.
void Tz__SmHelpMsg__dtor_2(Res3* r) asm("Tz__SmHelpMsg__dtor_2");
// Releases the three owned resources.
void Tz__SmHelpMsg__dtor_2(Res3* r) {
    if (r->a) { r->a->vt[4](r->a); r->a = 0; }
    if (r->arr) {
        delete[] r->arr;
        r->arr = 0;
    }
    if (r->c) { r->c->vt[4](r->c); r->c = 0; }
}
}  // namespace n002b3ef0

// 002b3fb0 (was src/anon/batch_w90.cpp)
namespace n002b3fb0 {
struct VObj { void** vt; };
// 0x00285760: definition moved into src/anon/unit_002853b8.cpp

// 00290098
union HeapRef { u8* p; u32 w; };
extern HeapRef dk_obj2d_heap asm("dk_obj2d_heap");
// 002b3fb0: release the three owned objects (the middle one is an array).
typedef void (*FreeFn)(void*, void*);
class W90Part {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual ~W90Part();
    u8 body[72];
    static void operator delete[](void* p) { VObj* al = (VObj*)((Obj2DManager*)dk_obj2d_heap.p)->allocator; ((FreeFn)al->vt[1])(al, p); }
};
class W90Res {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual ~W90Res();
};
struct W90Owner { W90Res* a; W90Part* parts; W90Res* c; };
// Help message destructor: deletes its three parts.
/*TARGET 002b3fb0*/
void Tz__SmHelpMsg__dtor(W90Owner* self) asm("Tz__SmHelpMsg__dtor");
void Tz__SmHelpMsg__dtor(W90Owner* self)
{
    if (self->a) { delete self->a; self->a = 0; }
    if (self->parts) { delete[] self->parts; self->parts = 0; }
    if (self->c) { delete self->c; self->c = 0; }
}
}  // namespace n002b3fb0

// 002b4070 (was src/anon/batch_w2418.cpp)
namespace n002b4070 {
struct W2418M2b4 { u8 pad[0x4c]; };
struct W2418O2b4 { W2418M2b4* a; W2418M2b4* b; W2418M2b4* c; };
struct W2418P2b4 { u8 pad[0x14]; u16 h[4]; };
void Tz__LayMsg__create(W2418M2b4*, s32, s32, s32, void*, s32, s32, s32) asm("Tz__LayMsg__create");
s32 func_0023f7d8(W2418M2b4*) asm("func_0023f7d8");
s32 func_0023aa98(s32) asm("func_0023aa98");
s32 Tz__MenuUtil__GetAlignType(s32) asm("Tz__MenuUtil__GetAlignType");
s32 func_0028ddd8(s32) asm("func_0028ddd8");
void laybase_set_field48(W2418M2b4*, s32) asm("laybase_set_field48");
void laybase_set_field28(W2418M2b4*, s32) asm("laybase_set_field28");
void func_001395f8(W2418M2b4*) asm("func_001395f8");
// Creates a help message window for a menu: sets up the layout message with up to five
// text entries, its position, alignment and colour.
/*TARGET 002b4070*/
void Tz__SmHelpMsg__Create(W2418O2b4* o, s32 a1, s32 a2, s32 a3, void* e0, void* e1, void* e2, void* e3, void* e4, s32 c0, W2418P2b4* p, s32 x, s32 y) asm("Tz__SmHelpMsg__Create");
void Tz__SmHelpMsg__Create(W2418O2b4* o, s32 a1, s32 a2, s32 a3, void* e0, void* e1, void* e2, void* e3, void* e4, s32 c0, W2418P2b4* p, s32 x, s32 y) {
    s32 v;
    if (e0) {
        Tz__LayMsg__create(o->a, a1, a2, a3, e0, c0, x, y);
        v = func_0023aa98(func_0023f7d8(o->a));
        laybase_set_field48(o->a, Tz__MenuUtil__GetAlignType(v));
        laybase_set_field28(o->a, func_0028ddd8(v));
        func_001395f8(o->a);
    }
    if (e1) {
        Tz__LayMsg__create(o->b, a1, a2, a3, e1, p->h[0], x, y);
        v = func_0023aa98(func_0023f7d8(o->b));
        laybase_set_field48(o->b, Tz__MenuUtil__GetAlignType(v));
        laybase_set_field28(o->b, func_0028ddd8(v));
        func_001395f8(o->b);
    }
    if (e2) {
        Tz__LayMsg__create(&o->b[1], a1, a2, a3, e2, p->h[1], x, y);
        v = func_0023aa98(func_0023f7d8(&o->b[1]));
        laybase_set_field48(&o->b[1], Tz__MenuUtil__GetAlignType(v));
        laybase_set_field28(&o->b[1], func_0028ddd8(v));
        func_001395f8(&o->b[1]);
    }
    if (e3) {
        Tz__LayMsg__create(&o->b[2], a1, a2, a3, e3, p->h[2], x, y);
        v = func_0023aa98(func_0023f7d8(&o->b[2]));
        laybase_set_field48(&o->b[2], Tz__MenuUtil__GetAlignType(v));
        laybase_set_field28(&o->b[2], func_0028ddd8(v));
        func_001395f8(&o->b[2]);
    }
    if (e4) {
        Tz__LayMsg__create(o->c, a1, a2, a3, e4, p->h[3], x, y);
        v = func_0023aa98(func_0023f7d8(o->c));
        laybase_set_field48(o->c, Tz__MenuUtil__GetAlignType(v));
        laybase_set_field28(o->c, func_0028ddd8(v));
        func_001395f8(o->c);
    }
}
}  // namespace n002b4070

// 002b4370 (was src/anon/tiny.cpp)
namespace n002b4370 {
void Tz__LayMsg__setMsg_2(s32) asm("_Z20Tz__LayMsg__setMsg_2i");
/*TARGET 002b4370*/
// 00290420: moved to src/anon/unit_0028f1e0.cpp
void bd_laymsg_set_msg(BD_VALUE* bd) asm("_Z17bd_laymsg_set_msgP8BD_VALUE");
// 00290420: moved to src/anon/unit_0028f1e0.cpp
void bd_laymsg_set_msg(BD_VALUE* bd) { Tz__LayMsg__setMsg_2(bd->i); }
}  // namespace n002b4370

// 002b4388 (was src/anon/auto80_199_queue.cpp)
namespace n002b4388 {
// 36-byte select option entry (ttpt_sel_options, hbte_sel_options ...).
struct SelOpt4388 {
    u8 pad_0x0[0x14];
    u16 msg[3];             // 0x14 messages for the three LayMsg slots (0 = none)
    u16 extra_msg;           // 0x1a message for a0->p8 (0 = none)
    u8 pad_0x1c[8];
};
typedef char check_SelOpt4388_msg[(offsetof(SelOpt4388, msg) == 0x14) ? 1 : -1];
typedef char check_SelOpt4388_size[(sizeof(SelOpt4388) == 36) ? 1 : -1];
/*TARGET 002b4388*/
// 0x002b2380: definition moved into src/anon/unit_002b1db8.cpp

void func_002b4388(Obj4388* a0, SelOpt4388* a1, u32 a2) asm("_Z13func_002b4388P7Obj4388Phj");
// 0x002b2380: definition moved into src/anon/unit_002b1db8.cpp

void func_002b4388(Obj4388* a0, SelOpt4388* a1, u32 a2) {
    u16* s0 = a1->msg;
    s32 s1 = 2;
    u32 s2 = 0;

    do {
        u32 t7 = *s0;
        s0++;
        if (t7 != 0) {
            Tz__LayMsg__setMsg_2((void*)(a0->p4 + s2), t7, a2);
        }
        s1 -= 1;
        s2 += 76;
    } while (s1 >= 0);

    u32 v = a1->extra_msg;
    if (v != 0) {
        Tz__LayMsg__setMsg_2((void*)a0->p8, v, a2);
    }
}
}  // namespace n002b4388

// 002b4440 (was src/anon/batch_w3867_g.cpp)
namespace n002b4440 {
struct Heap { virtual void* Alloc(u32 n, void* ra); };
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
typedef void* (*AllocFn)(u32, u32, void*);
extern Heap* menu_allocator asm("menu_allocator");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_lay_seq_mess_vtable[] asm("tz_lay_seq_mess_vtable");
void func_0014a4b0(void) asm("func_0014a4b0");
s32 func_00103570(void) asm("func_00103570");
void func_0023fd40(s32) asm("func_0023fd40");
void func_00240b90(s32) asm("func_00240b90");
void YI__MCARD__Init(void) asm("YI__MCARD__Init");
void func_00287b18(s32, s32) asm("func_00287b18");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
void* Tz__Select__Alloc(u32) asm("Tz__Select__Alloc");
void select_init_with_tables(void*, s32, s32) asm("select_init_with_tables");
void func_00288f48(void*, s32, s32, s32, s32) asm("func_00288f48");
void func_00239700(void*) asm("func_00239700");
void* func_001063f0(s32, s32) asm("func_001063f0");
void Tz__ScrollBar__ctor(void*) asm("Tz__ScrollBar__ctor");
void func_0028d140(void*) asm("func_0028d140");
void func_0031a838(void*) asm("func_0031a838");
void* memset(void*, s32, s32) asm("memset");
struct List { u8 pad[56];
    List(s32 a, s32 b) { select_init_with_tables(this, a, b); }
    static void* operator new(unsigned int n) { return Tz__Select__Alloc(n); } };
struct HeapObj { static void* operator new(unsigned int n) { u32 h = ((Obj2DManager*)dk_obj2d_heap)->allocator; return (*(AllocFn*)*(u32*)h)(h, n, 0); } };
struct Work : HeapObj { u32 vt; u8 p4[8]; s32 f0c; u8 p10[8]; u8 m18[384];
    Work() { *(u32*)this = (u32)dk_sprite_vtable; f0c = 0; func_00239700(m18); } };
struct WorkEx : Work { s32 f198; u8 pad[24]; WorkEx() { f198 = 0; *(u32*)this = (u32)dk_sprite_message_vtable; } };
struct Obj52 { u8 pad[52]; Obj52() { Tz__ScrollBar__ctor(this); }
    static void* operator new(unsigned int n) { return menu_allocator->Alloc(n, __builtin_return_address(0)); } };
struct Obj444 : HeapObj { u8 pad[444]; Obj444() { func_0028d140(this); } };
struct Obj460 : HeapObj { u32 vt; u8 p4[8]; s32 f0c; u8 p10[8]; u8 m18[384]; s32 f198; u8 pad[48];
    Obj460() { *(u32*)this = (u32)dk_obj2d_vtable; func_0031a838(&f0c); *(u32*)this = (u32)dk_sprite_vtable; func_00239700(m18); f198 = 0; *(u32*)this = (u32)tz_lay_seq_mess_vtable; } };
extern List* cm_sl_list_sel asm("cm_sl_list_sel");
extern List* cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern s32 cm_sl_warning_win asm("cm_sl_warning_win");
extern s32 D_0035f658 asm("D_0035f658");
extern void* D_0035f65c asm("D_0035f65c");
extern void* D_0035f660 asm("D_0035f660");
extern s32 cm_sl_layout asm("cm_sl_layout");
extern s32 D_0035f668 asm("D_0035f668");
extern s32 D_0035f66c asm("D_0035f66c");
extern s32 cm_sl_time_draw asm("cm_sl_time_draw");
extern s32 D_0035f674 asm("D_0035f674");
extern s32 D_0035f678 asm("D_0035f678");
extern s32 cm_sl_light_cur asm("cm_sl_light_cur");
extern s32 cm_sl_list_item_sprites[4] asm("cm_sl_list_item_sprites");
extern s32 cm_sl_list_sprites[3][4] asm("cm_sl_list_sprites");
extern s32 D_0035f6c0 asm("D_0035f6c0");
extern void* cm_save_help_msg_buf asm("cm_save_help_msg_buf");
extern void* cm_sl_warning_mess_buf asm("cm_sl_warning_mess_buf");
extern u8 cm_sl_warning_win_wait asm("cm_sl_warning_win_wait");
extern s32 tz_menu_priority asm("tz_menu_priority");
// Initializes the shared base of the Save/Load menus: resets the memory card code, the
// cursor, the slot list and the work memory.
/*TARGET 002b4440*/
void Tz__CmSLBase__Init(void) asm("Tz__CmSLBase__Init");
void Tz__CmSLBase__Init(void)
{
    s32 i, j;
    func_0014a4b0();
    func_0023fd40(func_00103570());
    func_00240b90(0);
    YI__MCARD__Init();
    func_00287b18(25, 3);
    cm_sl_layout = 0;
    cm_sl_warning_win = 0;
    D_0035f668 = 0;
    D_0035f66c = 0;
    cm_sl_time_draw = 0;
    D_0035f674 = 0;
    D_0035f678 = 0;
    cm_sl_light_cur = 0;
    cm_sl_warning_win_wait = 0;
    Tz__MenuCursor__SetPri(30065, -1);
    for (i = 0; i < 4; i++) cm_sl_list_item_sprites[i] = 0;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++) cm_sl_list_sprites[i][j] = 0;
    cm_sl_list_sel = new List(4, 1);
    cm_sl_confirm_sel = new List(2, 0);
    func_00288f48(cm_sl_confirm_sel, 128, 64, 0, 0);
    cm_sl_warning_win = (s32)new WorkEx;
    D_0035f658 = (s32)new Work;
    D_0035f65c = func_001063f0(224, func_00103570());
    void** p660 = &D_0035f660;
    *p660 = func_001063f0(160, func_00103570());
    D_0035f678 = (s32)new Obj52;
    cm_sl_light_cur = (s32)new Obj444;
    D_0035f6c0 = (s32)new Obj460;
    cm_save_help_msg_buf = func_001063f0(512, func_00103570());
    cm_sl_warning_mess_buf = func_001063f0(512, func_00103570());
    memset(cm_save_help_msg_buf, 0, 512);
    memset(cm_sl_warning_mess_buf, 0, 512);
    tz_menu_priority = 30045;
}
}  // namespace n002b4440

// 002b47a0 (was src/anon/batch_wcx2.cpp)
namespace n002b47a0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// 0x002859f0: definition moved into src/anon/unit_002853b8.cpp

// ---- 002b47a0
struct VObj2b4 { void (**vt)(VObj2b4*); };
struct Heap2b4 { void (**vt)(Heap2b4*, void*); };
extern "C" s32 cm_sl_dummy_seq, cm_sl_lay_unit_seq, cm_sl_lay_unit_image;
extern u32 cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
extern void* cm_sl_list_sel asm("cm_sl_list_sel");
extern void* cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern VObj2b4* cm_sl_warning_win asm("cm_sl_warning_win");
extern VObj2b4* D_0035f658 asm("D_0035f658");
extern void* D_0035f65c asm("D_0035f65c");
extern void* D_0035f660 asm("D_0035f660");
extern u32 cm_sl_list_item_sprites[4] asm("cm_sl_list_item_sprites");
extern u32 cm_sl_list_sprites[3][4] asm("cm_sl_list_sprites");
extern VObj2b4* cm_sl_layout asm("cm_sl_layout");
extern VObj2b4* D_0035f668 asm("D_0035f668");
extern void* D_0035f66c asm("D_0035f66c");
extern void* cm_sl_time_draw asm("cm_sl_time_draw");
extern VObj2b4* D_0035f674 asm("D_0035f674");
extern void* D_0035f678 asm("D_0035f678");
extern VObj2b4* cm_sl_light_cur asm("cm_sl_light_cur");
extern VObj2b4* D_0035f6c0 asm("D_0035f6c0");
extern void* cm_save_help_msg_buf asm("cm_save_help_msg_buf");
extern void* cm_sl_warning_mess_buf asm("cm_sl_warning_mess_buf");
extern Heap2b4* D_0032ba14_47a0 asm("menu_allocator");
void SelectDtor2b4(void* p) asm("_ZN2Tz6SelectD1Ev");
void Tz__Select__Free(void* p) asm("Tz__Select__Free");
void DeleteArr2b4(void* p) asm("_ZdaPv");
void Tz__MunnyDraw__dtor(void* p) asm("Tz__MunnyDraw__dtor");
void obj_release_via_vtable(void* p) asm("obj_release_via_vtable");
void Tz__ScrollBar__dtor(void* p) asm("Tz__ScrollBar__dtor");
void Tz__CmComm__InitConfirmMess(s32 a) asm("Tz__CmComm__InitConfirmMess");
void Tz__SelHist__Exit(void) asm("Tz__SelHist__Exit");
void Tz__CMenuHelp__Exit(void) asm("Tz__CMenuHelp__Exit");
void mcard_shutdown(void) asm("mcard_shutdown");
void YI__MCARD__End(void) asm("YI__MCARD__End");
void dk__SoftReset__enable(void) asm("dk__SoftReset__enable");
void ttarget_2b47a0(void) asm("_Z17ttarget0_002b47a0v");
/*TARGET 002b47a0*/
// Tear down everything the memory-card menu created.
void ttarget_2b47a0(void) asm("_Z17ttarget0_002b47a0v");
// Tear down everything the memory-card menu created.
void ttarget_2b47a0(void) {
    cm_sl_lay_unit_seq = -1;
    cm_sl_lay_unit_image = -1;
    cm_sl_dummy_seq = -1;
    cm_sl_seq_num_tbl = 0;
    if (cm_sl_list_sel) {
        void* p = cm_sl_list_sel;
        SelectDtor2b4(p);
        Tz__Select__Free(p);
        cm_sl_list_sel = 0;
    }
    if (cm_sl_confirm_sel) {
        void* p = cm_sl_confirm_sel;
        SelectDtor2b4(p);
        Tz__Select__Free(p);
        cm_sl_confirm_sel = 0;
    }
    if (cm_sl_warning_win) {
        cm_sl_warning_win->vt[4](cm_sl_warning_win);
        cm_sl_warning_win = 0;
    }
    if (D_0035f658) {
        D_0035f658->vt[4](D_0035f658);
        D_0035f658 = 0;
    }
    if (D_0035f65c) {
        DeleteArr2b4(D_0035f65c);
        D_0035f65c = 0;
    }
    if (D_0035f660) {
        DeleteArr2b4(D_0035f660);
        D_0035f660 = 0;
    }
    s32 i, j;
    for (j = 0; j < 4; j++) cm_sl_list_item_sprites[j] = 0;
    for (j = 0; j < 3; j++)
        for (i = 0; i < 4; i++) cm_sl_list_sprites[j][i] = 0;
    if (cm_sl_layout) {
        cm_sl_layout->vt[4](cm_sl_layout);
        cm_sl_layout = 0;
    }
    if (D_0035f668) {
        D_0035f668->vt[4](D_0035f668);
        D_0035f668 = 0;
    }
    if (D_0035f66c) {
        void* p = D_0035f66c;
        Tz__MunnyDraw__dtor(p);
        D_0032ba14_47a0->vt[1](D_0032ba14_47a0, p);
        D_0035f66c = 0;
    }
    if (cm_sl_time_draw) {
        void* p = cm_sl_time_draw;
        obj_release_via_vtable(p);
        D_0032ba14_47a0->vt[1](D_0032ba14_47a0, p);
        cm_sl_time_draw = 0;
    }
    if (D_0035f674) {
        D_0035f674->vt[1](D_0035f674);
        D_0035f674 = 0;
    }
    if (D_0035f678) {
        void* p = D_0035f678;
        Tz__ScrollBar__dtor(p);
        D_0032ba14_47a0->vt[1](D_0032ba14_47a0, p);
        D_0035f678 = 0;
    }
    if (cm_sl_light_cur) {
        cm_sl_light_cur->vt[4](cm_sl_light_cur);
        cm_sl_light_cur = 0;
    }
    if (D_0035f6c0) {
        D_0035f6c0->vt[4](D_0035f6c0);
        D_0035f6c0 = 0;
    }
    if (cm_save_help_msg_buf) {
        DeleteArr2b4(cm_save_help_msg_buf);
        cm_save_help_msg_buf = 0;
    }
    if (cm_sl_warning_mess_buf) {
        DeleteArr2b4(cm_sl_warning_mess_buf);
        cm_sl_warning_mess_buf = 0;
    }
    Tz__CmComm__InitConfirmMess(0);
    Tz__SelHist__Exit();
    Tz__CMenuHelp__Exit();
    mcard_shutdown();
    YI__MCARD__End();
    dk__SoftReset__enable();
}
}  // namespace n002b47a0

// 002b4ac8 (was src/anon/tiny_more2.cpp)
namespace n002b4ac8 {
extern u32 cm_sl_lay_unit_seq asm("cm_sl_lay_unit_seq");
extern u32 cm_sl_lay_unit_image asm("cm_sl_lay_unit_image");
/*TARGET 002b4ac8*/
// 0x0028af78: definition moved into src/anon/unit_00288b00.cpp

void Tz__CmSLBase__InitLayUnit(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z25Tz__CmSLBase__InitLayUnitjjjj");
// 0x0028af78: definition moved into src/anon/unit_00288b00.cpp

void Tz__CmSLBase__InitLayUnit(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; cm_sl_lay_unit_seq = a0; cm_sl_lay_unit_image = a1; }
}  // namespace n002b4ac8

// 002b4ae0 (was src/anon/tiny.cpp)
namespace n002b4ae0 {
/*TARGET 002b4ae0*/
// 0x00296f90: definition moved into src/anon/unit_00295d28.cpp

void Tz__CmSLBase__InitDummySeq(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26Tz__CmSLBase__InitDummySeqjjjj");
// 0x00296f90: definition moved into src/anon/unit_00295d28.cpp

extern u32 cm_sl_dummy_seq asm("cm_sl_dummy_seq");
void Tz__CmSLBase__InitDummySeq(u32 a0, u32 a1, u32 a2, u32 a3) {  // store_global_word_b
    cm_sl_dummy_seq = (u32)a0;
}
}  // namespace n002b4ae0

// 002b4af0 (was src/anon/tiny.cpp)
namespace n002b4af0 {
/*TARGET 002b4af0*/
void Tz__CmSLBase__InitSeqNumTbl(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27Tz__CmSLBase__InitSeqNumTbljjjj");
extern u32 cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
void Tz__CmSLBase__InitSeqNumTbl(u32 a0, u32 a1, u32 a2, u32 a3) {  // store_global_word
    cm_sl_seq_num_tbl = (u32)a0;
}
}  // namespace n002b4af0

// 002b4b00 (was src/anon/batch_w98.cpp)
namespace n002b4b00 {
u8* func_002891b8(u8*, s32) asm("func_002891b8");
// 0x002633a8: definition moved into src/anon/unit_002632d0.cpp

struct E248 { u8 pad[8]; u8 name[8]; s8 on; u8 pad2; u16 id; u8 pad3[16]; };
void Tz__Select__SetItem(u8*, s32, s32, s32, u32, u16, E248*, u8*) asm("Tz__Select__SetItem");
void Tz__Select__SetExOffset(u8*, s32, u32, s32) asm("Tz__Select__SetExOffset");
void func_001395f8(u8*) asm("func_001395f8");
void Tz__Select__SetCurrent(u8*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
// 0x002be800: definition moved into src/anon/unit_002be020.cpp

extern E248** cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
extern u8* cm_sl_list_sel asm("cm_sl_list_sel");
extern u32 cm_sl_lay_unit_image asm("cm_sl_lay_unit_image");
extern u32 cm_sl_lay_unit_seq asm("cm_sl_lay_unit_seq");
extern u32 cm_sl_layout asm("cm_sl_layout");
void func_00139620(u8*) asm("func_00139620");
s32 func_00240ba0(void) asm("func_00240ba0");
void func_00287cc0(s32) asm("func_00287cc0");
/*TARGET 002b4b00*/
// Builds the two-entry list from the current table and focuses the default entry.
void OvlShop__ItemShop__SetupConfirm(void) asm("OvlShop__ItemShop__SetupConfirm");
// Builds the two-entry list from the current table and focuses the default entry.
void OvlShop__ItemShop__SetupConfirm(void) {
    for (s32 i = 0; i < 2; i++) {
        Tz__Select__SetItem(cm_sl_list_sel, i, cm_sl_lay_unit_image, cm_sl_lay_unit_seq, cm_sl_layout, (*cm_sl_seq_num_tbl)[i].id, &(*cm_sl_seq_num_tbl)[i], (*cm_sl_seq_num_tbl)[i].name);
        Tz__Select__SetExOffset(cm_sl_list_sel, i, 0, -1);
        func_00139620(func_002891b8(cm_sl_list_sel, i));
        func_001395f8(func_002891b8(cm_sl_list_sel, i));
    }
    Tz__Select__SetCurrent(cm_sl_list_sel, func_00240ba0(), 1, 0, 2);
    func_00287cc0(0);
}
}  // namespace n002b4b00

// 002b4c10 (was src/anon/debug_g.cpp)
namespace n002b4c10 {
struct E36 { u8 pad[18]; u16 id; u8 pad2[16]; };
struct Tbl { E36* e; };
extern Tbl* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
s32 func_00240ba0(void) asm("func_00240ba0");
void Tz__CmSLBase__SetupWarningWin(s32) asm("Tz__CmSLBase__SetupWarningWin");
void Tz__CmSLBase__SetWarningMess(s32, s32) asm("Tz__CmSLBase__SetWarningMess");
void Tz__SelHist__Create(s32, u32, s32) asm("Tz__SelHist__Create");
void func_00287d20(s32) asm("func_00287d20");
void func_00234570(s32, s32) asm("func_00234570");
// Camp list screen: shows a warning window for the selected slot and its selection
// history.
/*TARGET 002b4c10*/
void Tz__CmSLBase__SetupSlotCheck(void) asm("Tz__CmSLBase__SetupSlotCheck");
void Tz__CmSLBase__SetupSlotCheck(void) {
    s32 i = func_00240ba0();
    Tz__CmSLBase__SetupWarningWin(-1);
    Tz__CmSLBase__SetWarningMess(0x8a89, i);
    Tz__SelHist__Create(1, cm_sl_seq_num_tbl->e[i].id, 0);
    func_00287d20(0);
    func_00234570(i, 0);
}
}  // namespace n002b4c10

// 002b4c88 (was src/anon/batch_w267.cpp)
namespace n002b4c88 {
extern u32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern u32 cm_sl_warning_win asm("cm_sl_warning_win");
extern u32 cm_sl_lay_unit_image asm("cm_sl_lay_unit_image");
extern u32 cm_sl_lay_unit_seq asm("cm_sl_lay_unit_seq");
extern u32 cm_sl_layout asm("cm_sl_layout");
extern u32* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
void Tz__CmSLBase__DeleteSelectorItem(void*) asm("Tz__CmSLBase__DeleteSelectorItem");
void Tz__CmComm__CreateConfirmSelector(u32, s32, u32, u32, u32, void*, u32) asm("Tz__CmComm__CreateConfirmSelector");
void func_00288f48(u32, s32, s32, s32, s32) asm("func_00288f48");
void func_0028af28(u32, s32) asm("func_0028af28");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
s32 func_002892f8(u32) asm("func_002892f8");
u32 func_002891b8(u32, s32) asm("func_002891b8");
void func_0028dcc0(u32, u32) asm("func_0028dcc0");
void func_00138c78(u32, s32*, s32*) asm("func_00138c78");
s32 func_0023aa18(u32) asm("func_0023aa18");
s32 func_0023aa38(u32) asm("func_0023aa38");
void func_00138c68(u32, s32, s32) asm("func_00138c68");
// Save/load list: replaces the list selector with the confirm selector (layer 30064) and
// moves its options onto the warning window.
/*TARGET 002b4c88*/
void Tz__CmSLBase__SetupWarningConfirm(void* p) asm("Tz__CmSLBase__SetupWarningConfirm");
void Tz__CmSLBase__SetupWarningConfirm(void* p) {
  s32 pos[2];
  Tz__CmSLBase__DeleteSelectorItem(p);
  Tz__CmComm__CreateConfirmSelector(cm_sl_confirm_sel, 30064, cm_sl_lay_unit_image, cm_sl_lay_unit_seq, cm_sl_layout, p, cm_sl_seq_num_tbl[4]);
  func_00288f48(cm_sl_confirm_sel, 128, 64, 0, 0);
  func_0028af28(cm_sl_confirm_sel, 64);
  if (dk_obj2d_is_registered(cm_sl_warning_win)) {
    s32 i = 0;
    while (i < func_002892f8(cm_sl_confirm_sel)) {
      func_0028dcc0(func_002891b8(cm_sl_confirm_sel, i), cm_sl_warning_win);
      func_00138c78(func_002891b8(cm_sl_confirm_sel, i), &pos[0], &pos[1]);
      pos[0] += func_0023aa18(cm_sl_warning_win + 24);
      pos[1] += func_0023aa38(cm_sl_warning_win + 24);
      func_00138c68(func_002891b8(cm_sl_confirm_sel, i), pos[0], pos[1]);
      i++;
    }
  }
}
}  // namespace n002b4c88

// 002b4dd0 (was src/anon/batch_wcx2.cpp)
namespace n002b4dd0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct Obj3;
void func_00138c10(Obj3*, s32) asm("func_00138c10");
void func_0028d980(u8*, s32, s32, s32, u32, s32, s32, s32, s32) asm("func_0028d980");
// mod10_classify_012
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void Tz__CmSLBase__SetupWarningWin(s32 a) asm("Tz__CmSLBase__SetupWarningWin");
// 0x002aa4a8: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct T2b4dd0 { s16 h0; s16 h2; s16 h4; };
struct C2b4dd0 { u8 pad[20]; T2b4dd0* t; };
union G2b4dd0 { u8* p; u32 u; };
extern G2b4dd0 D_0035f654_2b4dd0 asm("cm_sl_warning_win");
extern C2b4dd0* D_0035f6cc_2b4dd0 asm("cm_sl_seq_num_tbl");
extern s32 D_0035f640_2b4dd0 asm("cm_sl_lay_unit_seq");
extern s32 D_0035f644_2b4dd0 asm("cm_sl_lay_unit_image");
extern u32 D_0035f664_2b4dd0 asm("cm_sl_layout");
union B2b4dd0 { u8 b; u32 u; };
extern B2b4dd0 D_0035f6d0_2b4dd0 asm("cm_sl_warning_win_wait");
void func_00139620(u8*) asm("func_00139620");
// Save/load menu: shows the warning window with message `code`: creates the message
// sprite if needed (or restarts its open animation), centers the text and marks the
// window open.
/*TARGET 002b4dd0*/
void Tz__CmSLBase__SetupWarningWin(s32 code) asm("Tz__CmSLBase__SetupWarningWin");
void Tz__CmSLBase__SetupWarningWin(s32 code)
{
    if (!dk_obj2d_is_registered(D_0035f654_2b4dd0.p)) {
        T2b4dd0* t = D_0035f6cc_2b4dd0->t;
        func_0028d980(D_0035f654_2b4dd0.p, 30061, D_0035f644_2b4dd0, D_0035f640_2b4dd0, D_0035f664_2b4dd0, t->h0, t->h4, code, 0);
    } else {
        u8* o = D_0035f654_2b4dd0.p;
        T2b4dd0* t = D_0035f6cc_2b4dd0->t;
        if (((DkSprite*)o)->anim == t->h2) {
            func_00138c10((Obj3*)o, t->h0);
            ((DkSprite*)D_0035f654_2b4dd0.p)->sq_num = D_0035f6cc_2b4dd0->t->h4;
        }
        u8* p = D_0035f654_2b4dd0.p;
        ((DkSpriteMessage*)p)->text = YS__MESSAGE__Get(code);
    }
    func_00139620(D_0035f654_2b4dd0.p);
    ((DkSpriteMessage*)D_0035f654_2b4dd0.p)->align_type = 2;
    YiSequence* sb = &((DkSprite*)D_0035f654_2b4dd0.p)->seq;
    sb->flags.w |= 8;
    D_0035f6d0_2b4dd0.b = 1;
}
}  // namespace n002b4dd0

// 002b4ee0 (was src/tozawa/cmenu_slbase.cpp)
namespace n002b4ee0 {
extern u32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern u8* cm_sl_warning_win asm("cm_sl_warning_win");
extern u8* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
extern u8 cm_sl_warning_win_wait asm("cm_sl_warning_win_wait");
u32 func_0028acc8(u32) asm("func_0028acc8");
u32 func_0028acb8(...) asm("func_0028acb8");
void func_0028aa40(u32) asm("func_0028aa40");
void func_0028dac8(u8*, s32) asm("func_0028dac8");
/*TARGET 002b4ee0*/
// 0x00287c50: definition moved into src/anon/unit_00286d28.cpp

// 0x00288040: definition moved into src/anon/unit_00286d28.cpp

// 0x00288370: definition moved into src/anon/unit_002880b8.cpp

// 0x00288750: definition moved into src/anon/unit_002880b8.cpp

// 0x002887c8: definition moved into src/anon/unit_002880b8.cpp

// 0x00288820: definition moved into src/anon/unit_002880b8.cpp

// 0x002888c8: definition moved into src/anon/unit_002880b8.cpp

void CmSLBase_FadeOutWarningWin() asm("_ZN2Tz8CmSLBase17FadeOutWarningWinEv");
void CmSLBase_FadeOutWarningWin() {
    u8* slWork = cm_sl_seq_num_tbl;
    TzSLAnimSet* warn_anim = ((TzSLWork*)slWork)->warn_anim;
    func_0028dac8(cm_sl_warning_win, (s32)warn_anim->close_anim);

    if (func_0028acc8(cm_sl_confirm_sel) != 0) {
        if (func_0028acb8(cm_sl_confirm_sel) == 0) {
            func_0028aa40(cm_sl_confirm_sel);
        }
    }

    cm_sl_warning_win_wait = 0;
}
}  // namespace n002b4ee0

// 002b4f50 (was src/anon/batch_w49.cpp)
namespace n002b4f50 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x002a6308: definition moved into src/anon/unit_002a5a90.cpp

extern u8* cm_sl_warning_win asm("cm_sl_warning_win");
extern u32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern u8 cm_sl_warning_win_wait asm("cm_sl_warning_win_wait");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
typedef void (*Fn2b4f50)(u8*);
// Removes the save/load warning window and its confirm cursor.
/*TARGET 002b4f50*/
void Tz__CmSLBase__LeaveWarningWin(void) asm("Tz__CmSLBase__LeaveWarningWin");
void Tz__CmSLBase__LeaveWarningWin(void) {
    if (dk_obj2d_is_registered(cm_sl_warning_win)) (*(Fn2b4f50**)cm_sl_warning_win)[5](cm_sl_warning_win);
    if (func_0028acc8(cm_sl_confirm_sel)) func_0028abe0(cm_sl_confirm_sel);
    cm_sl_warning_win_wait = 0;
}
}  // namespace n002b4f50

// 002b4fb8 (was src/anon/batch_w19.cpp)
namespace n002b4fb8 {
u8 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
u8 func_0028acc8(u32) asm("func_0028acc8");
extern void* cm_sl_warning_win asm("cm_sl_warning_win");
extern u32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
/*TARGET 002b4fb8*/
// 0x002a6368: definition moved into src/anon/unit_002a5a90.cpp

u32 Tz__CmSLBase__isExistWarningWin(void) asm("Tz__CmSLBase__isExistWarningWin");
// 0x002a6368: definition moved into src/anon/unit_002a5a90.cpp

u32 Tz__CmSLBase__isExistWarningWin(void) {
    void* o = cm_sl_warning_win;
    u32 v = 0;
    if (o) v = dk_obj2d_is_registered(o);
    if (v) v = func_0028acc8(cm_sl_confirm_sel);
    return v;
}
}  // namespace n002b4fb8

// 002b4ff8 (was src/tozawa/cmenu_slbase.cpp)
namespace n002b4ff8 {
extern u32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
extern u8* cm_sl_warning_win asm("cm_sl_warning_win");
extern u8* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
u32 func_0028acc8(u32) asm("func_0028acc8");
u32 func_0028ae28(u32, u32) asm("func_0028ae28");
// Returns nonzero when the save/load warning window is in its loop animation and (if a
// confirm selector exists) its first option is ready.
/*TARGET 002b4ff8*/
u32 CmSLBase_isLoopWarningWin() asm("_ZN2Tz8CmSLBase16isLoopWarningWinEv");
u32 CmSLBase_isLoopWarningWin() {
    dk_obj2d_is_registered((void*)cm_sl_warning_win);

    u8* sprite = cm_sl_warning_win;
    u8* slWork = cm_sl_seq_num_tbl;
    u32 anim = ((DkSprite*)sprite)->anim;
    TzSLAnimSet* warn_anim = ((TzSLWork*)slWork)->warn_anim;
    s32 t7 = (s32)warn_anim->loop_anim;

    u32 result = ((anim ^ (u32)t7) < 1u);
    if (func_0028acc8(cm_sl_confirm_sel) != 0) {
        if (result != 0) {
            result = func_0028ae28(cm_sl_confirm_sel, 0);
        }
    }

    return result;
}
}  // namespace n002b4ff8

// 002b5078 (was src/anon/batch_w49.cpp)
namespace n002b5078 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0028da70(u32, s32) asm("func_0028da70");
// 0x002a6308: definition moved into src/anon/unit_002a5a90.cpp

extern u8* cm_sl_warning_win asm("cm_sl_warning_win");
extern u32 cm_sl_confirm_sel asm("cm_sl_confirm_sel");
s32 func_0028acc8(u32) asm("func_0028acc8");
extern u8* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
void func_0028ab20(u32) asm("func_0028ab20");
// Steps the save/load warning window animation and its confirm cursor.
/*TARGET 002b5078*/
void Tz__CmSLBase__LoopWarningWin(void) asm("Tz__CmSLBase__LoopWarningWin");
void Tz__CmSLBase__LoopWarningWin(void) {
    dk_obj2d_is_registered(cm_sl_warning_win);
    func_0028da70((u32)cm_sl_warning_win, ((TzSLWork*)cm_sl_seq_num_tbl)->warn_anim->loop_anim);
    if (func_0028acc8(cm_sl_confirm_sel)) func_0028ab20(cm_sl_confirm_sel);
}
}  // namespace n002b5078

// 002b50e8 (was src/anon/tiny_more3.cpp)
namespace n002b50e8 {
extern u32 cm_sl_warning_win_wait asm("cm_sl_warning_win_wait");
/*TARGET 002b50e8*/
u32 Tz__CmSLBase__isWarningWinWait(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z30Tz__CmSLBase__isWarningWinWaitjjjj");
u32 Tz__CmSLBase__isWarningWinWait(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; s32 v=*(s8*)&cm_sl_warning_win_wait; return (v!=0); }
}  // namespace n002b50e8

// 002b50f8 (was src/anon/tiny.cpp)
namespace n002b50f8 {
/*TARGET 002b50f8*/
void Tz__CmSLBase__ResetWarningWinWait(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z33Tz__CmSLBase__ResetWarningWinWaitjjjj");
extern u8 cm_sl_warning_win_wait asm("cm_sl_warning_win_wait");
void Tz__CmSLBase__ResetWarningWinWait(u32 a0, u32 a1, u32 a2, u32 a3) {  // zero_global_byte_c
    cm_sl_warning_win_wait = (u8)0;
}
}  // namespace n002b50f8

// 002b5108 (was src/anon/batch_w3736.cpp)
namespace n002b5108 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0x002a1d38: definition moved into src/anon/unit_002a1d38.cpp

struct S1b5108 { u8 pad[0x198]; void* x198; };
extern S1b5108* cm_sl_warning_win asm("cm_sl_warning_win");
extern void* cm_sl_warning_mess_buf asm("cm_sl_warning_mess_buf");
char* YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void hash_with_seed_choice(void*, s32, s32, s32) asm("hash_with_seed_choice");
/*TARGET 002b5108*/
// Sets the current message: a non-negative b loads it into cm_sl_warning_mess_buf, otherwise a message string by id.
void Tz__CmSLBase__SetWarningMess(s32 a, s32 b) asm("Tz__CmSLBase__SetWarningMess");
// Sets the current message: a non-negative b loads it into cm_sl_warning_mess_buf, otherwise a message string by id.
void Tz__CmSLBase__SetWarningMess(s32 a, s32 b) {
    dk_obj2d_is_registered(cm_sl_warning_win);
    if (b >= 0) {
        hash_with_seed_choice(cm_sl_warning_mess_buf, 0x200, a, b);
        cm_sl_warning_win->x198 = cm_sl_warning_mess_buf;
    } else {
        cm_sl_warning_win->x198 = YS__MESSAGE__Get(a);
    }
}
}  // namespace n002b5108

// 002b5188 (was src/anon/batch_wcx2_nsa.cpp)
namespace n002b5188 {
// 0x001e1988: definition moved into src/anon/unit_001e0cb8.cpp

struct P2b5 { s16 x; s16 p2; s16 y; };
struct Q2b5 { u8 pad[8]; s32 a; s32 b; u8 pad2[8]; P2b5* p; };
struct F2b5 { u32 b0:3; u32 b3:1; u32 hi:28; };
struct Sub2b5 { u8 pad[0xb8]; F2b5 f; };
struct O2b5 { u8 pad[0x18]; Sub2b5 sub; u8 pad2[0x1b4 - 0xd4]; void* cb; };
extern Q2b5* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
extern O2b5* D_0035f658 asm("D_0035f658");
extern s32 cm_sl_lay_unit_image asm("cm_sl_lay_unit_image");
extern s32 cm_sl_lay_unit_seq asm("cm_sl_lay_unit_seq");
extern s32 cm_sl_layout asm("cm_sl_layout");
extern s32 cm_sl_dummy_seq asm("cm_sl_dummy_seq");
extern s32 cm_sl_list_sel asm("cm_sl_list_sel");
extern s32 D_0035f678 asm("D_0035f678");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern O2b5* cm_sl_list_item_sprites[4] asm("cm_sl_list_item_sprites");
void Tz__CmSLBase__DrawListMess() asm("Tz__CmSLBase__DrawListMess");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
s32* func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023c4b8(s32*, s32) asm("func_0023c4b8");
s32 func_00236ca8(s32, s32) asm("func_00236ca8");
void Tz__ScrollBar__Create(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__ScrollBar__Create");
void Tz__Select__SetItem(s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetItem");
void* func_002891b8(s32, s32) asm("func_002891b8");
void func_001395f8(void*) asm("func_001395f8");
void func_00139620(void*) asm("func_00139620");
void Tz__Select__SetExOffset(s32, s32, s32, s32) asm("Tz__Select__SetExOffset");
void Tz__CmSLBase__SetupListGra(void) asm("Tz__CmSLBase__SetupListGra");
O2b5* Tz__MenuItem__start(s32, s32, s32, s32, s32, s32) asm("Tz__MenuItem__start");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
void Tz__Select__SetSelectMax(s32, s32) asm("Tz__Select__SetSelectMax");
s32 Tz__MenuCommon__GetLastAccessSlot(s32*) asm("Tz__MenuCommon__GetLastAccessSlot");
s32 func_00240ba0(void) asm("func_00240ba0");
void Tz__MenuCommon__GetLastAccessData(s32*) asm("Tz__MenuCommon__GetLastAccessData");
s32 mcard_find_newest_save(void) asm("mcard_find_newest_save");
void Tz__Select__SetCurrent(s32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void Tz__CmSLBase__UpdateListMess(s32) asm("Tz__CmSLBase__UpdateListMess");
s32 func_00233e60(void) asm("func_00233e60");
void func_00234570(s32, s32) asm("func_00234570");
void Tz__Select__SetPageMode(s32, s32) asm("Tz__Select__SetPageMode");
void set_field28_half(s32, s32) asm("set_field28_half");
void func_00287cc0(s32) asm("func_00287cc0");
// Sets up the list of the selector/list menu base: creates the images, scroll bar and
// items with offsets. `arg0`/`arg1` are probably the item count and the first shown row.
/*TARGET 002b5188*/
void Tz__CmSLBase__SetupList(s32 arg0, s32 arg1) asm("Tz__CmSLBase__SetupList");
void Tz__CmSLBase__SetupList(s32 arg0, s32 arg1) {
    s32 i;
    s32 a, b;
    func_0028d8c0(D_0035f658, 0x755f, cm_sl_lay_unit_image, cm_sl_lay_unit_seq, cm_sl_layout, cm_sl_seq_num_tbl->p->x, cm_sl_seq_num_tbl->p->y, 0);
    { Sub2b5* sb = &D_0035f658->sub; sb->f.b3 = 1; }
    s32 u = func_0023c4b8(func_0023f1b0(cm_sl_layout), cm_sl_lay_unit_image);
    s32* q = func_0023f1b0(cm_sl_layout);
    s32 bb = cm_sl_lay_unit_seq;
    s32 im = func_00236ca8(q[10], bb);
    s32 saved = tz_menu_priority;
    tz_menu_priority = 0x755f;
    Tz__ScrollBar__Create(D_0035f678, 0x755f, u, im, arg0, 99, 4, 0, 0);
    for (i = 0; i < 4; i++) {
        Tz__Select__SetItem(cm_sl_list_sel, i, cm_sl_lay_unit_image, cm_sl_lay_unit_seq, cm_sl_layout, -1, cm_sl_seq_num_tbl->a, cm_sl_seq_num_tbl->b);
        func_001395f8(func_002891b8(cm_sl_list_sel, i));
        Tz__Select__SetExOffset(cm_sl_list_sel, i, 0, -1);
        func_00139620(func_002891b8(cm_sl_list_sel, i));
    }
    Tz__CmSLBase__SetupListGra();
    tz_menu_priority = 0x7560;
    for (i = 0; i < 4; i++) {
        O2b5* r = Tz__MenuItem__start(cm_sl_dummy_seq, cm_sl_lay_unit_image, cm_sl_lay_unit_seq, cm_sl_layout, -1, 0);
        cm_sl_list_item_sprites[i] = r;
        func_0028dcc0(cm_sl_list_item_sprites[i], func_002891b8(cm_sl_list_sel, i));
        func_001395f8(cm_sl_list_item_sprites[i]);
        func_00139620(cm_sl_list_item_sprites[i]);
        cm_sl_list_item_sprites[i]->cb = (void*)Tz__CmSLBase__DrawListMess;
    }
    tz_menu_priority = saved;
    Tz__Select__SetSelectMax(cm_sl_list_sel, 99);
    if (Tz__MenuCommon__GetLastAccessSlot(&a) && a == func_00240ba0()) Tz__MenuCommon__GetLastAccessData(&b);
    else b = mcard_find_newest_save();
    Tz__Select__SetCurrent(cm_sl_list_sel, b, 1, 0, 2);
    Tz__CmSLBase__UpdateListMess(arg1);
    if (func_00233e60()) func_00234570(func_00240ba0(), 0);
    Tz__Select__SetPageMode(cm_sl_list_sel, 1);
    set_field28_half(cm_sl_list_sel, 4);
    func_00287cc0(0);
}
}  // namespace n002b5188

// 002b5490 (was src/tozawa/cmenu_slbase.cpp)
namespace n002b5490 {
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8* D_0035f658 asm("D_0035f658");
extern u8* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
u32 func_0028ae28(u32, u32) asm("func_0028ae28");
// Returns nonzero when the save/load list frame is in its loop animation and the list
// selector's first entry is ready.
/*TARGET 002b5490*/
u32 CmSLBase_isLoopList() asm("_ZN2Tz8CmSLBase10isLoopListEv");
u32 CmSLBase_isLoopList() {
    u8* t7 = D_0035f658;
    if (t7 != 0) {
        dk_obj2d_is_registered((void*)t7);
        t7 = D_0035f658;
    }

    u32 anim = ((DkSprite*)t7)->anim;
    u8* slWork = cm_sl_seq_num_tbl;
    TzSLAnimSet* list_anim = ((TzSLWork*)slWork)->list_anim;
    s32 t7i = (s32)list_anim->loop_anim;

    u32 result = ((anim ^ (u32)t7i) < 1u);
    if (result != 0) {
        result = func_0028ae28(cm_sl_list_sel, 0);
    }
    return result;
}
}  // namespace n002b5490

// 002b54f8 (was src/tozawa/cmenu_slbase.cpp)
namespace n002b54f8 {
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8* D_0035f658 asm("D_0035f658");
extern u32 D_0035f678 asm("D_0035f678");
extern u8* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_00138c10(u32, u32) asm("func_00138c10");
void func_0028ab20(u32) asm("func_0028ab20");
void func_0028bd60(u32) asm("func_0028bd60");
// List screen loop: keeps the list frame on its loop animation and updates the list and
// scroll bar.
/*TARGET 002b54f8*/
void CmSLBase_LoopList() asm("_ZN2Tz8CmSLBase8LoopListEv");
void CmSLBase_LoopList() {
    u8* t7 = D_0035f658;
    if (t7 != 0) {
        dk_obj2d_is_registered((void*)t7);
    }

    u8* slWork = cm_sl_seq_num_tbl;
    TzSLAnimSet* list_anim = ((TzSLWork*)slWork)->list_anim;
    func_00138c10((void*)D_0035f658, (s32)list_anim->loop_anim);

    func_0028ab20(cm_sl_list_sel);
    func_0028bd60(D_0035f678);
}
}  // namespace n002b54f8

// 002b5558 (was src/tozawa/cmenu_slbase.cpp)
namespace n002b5558 {
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8* D_0035f658 asm("D_0035f658");
extern u32 D_0035f678 asm("D_0035f678");
extern u8* cm_sl_seq_num_tbl asm("cm_sl_seq_num_tbl");
u32 func_0028acc8(u32) asm("func_0028acc8");
u32 func_0028acb8(...) asm("func_0028acb8");
void func_0028aa40(u32) asm("func_0028aa40");
void func_0028dac8(u8*, s32) asm("func_0028dac8");
u32 func_0028be58(u32) asm("func_0028be58");
void func_0028bdb8(u32) asm("func_0028bdb8");
// Fades out the list of a camp menu list screen: plays the close animation, closes the
// list and hides the scroll bar.
/*TARGET 002b5558*/
void CmSLBase_FadeOutList() asm("_ZN2Tz8CmSLBase11FadeOutListEv");
void CmSLBase_FadeOutList() {
    u8* slWork = cm_sl_seq_num_tbl;
    TzSLAnimSet* list_anim = ((TzSLWork*)slWork)->list_anim;
    func_0028dac8(D_0035f658, (s32)list_anim->close_anim);

    if (func_0028acc8(cm_sl_list_sel) != 0) {
        if (func_0028acb8(cm_sl_list_sel) == 0) {
            func_0028aa40(cm_sl_list_sel);
        }
    }

    if (func_0028be58(D_0035f678) != 0) {
        func_0028bdb8(D_0035f678);
    }
}
}  // namespace n002b5558

// 002b55e0 (was src/tozawa/cmenu_slbase.cpp)
namespace n002b55e0 {
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
extern u8* D_0035f658 asm("D_0035f658");
extern u32 D_0035f678 asm("D_0035f678");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
u32 func_0028acc8(u32) asm("func_0028acc8");
u32 func_0028be58(u32) asm("func_0028be58");
void func_002b5a20() asm("func_002b5a20");
// When the save/load list layout, its selector and the confirm object are all gone, calls
// func_002b5a20 (probably to finish leaving the list). Returns nothing.
/*TARGET 002b55e0*/
void CmSLBase_isExistList() asm("_ZN2Tz8CmSLBase11isExistListEv");
void CmSLBase_isExistList() {
    u32 v0 = 0;

    if (D_0035f658 != 0) {
        v0 = dk_obj2d_is_registered(D_0035f658);
    }
    if (v0 != 0) {
        return;
    }

    if (cm_sl_list_sel != 0) {
        v0 = func_0028acc8(cm_sl_list_sel);
    }
    if (v0 != 0) {
        return;
    }

    v0 = func_0028be58(D_0035f678);
    if (v0 != 0) {
        return;
    }

    func_002b5a20();
    v0 = 0;
}
}  // namespace n002b55e0

// 002b5658 (was src/anon/batch_w60.cpp)
namespace n002b5658 {
extern u8* D_0035f658 asm("D_0035f658");
extern void* cm_sl_list_sel asm("cm_sl_list_sel");
extern void* D_0035f678 asm("D_0035f678");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028abe0(void*) asm("func_0028abe0");
s32 func_0028be58(void*) asm("func_0028be58");
void func_0028be18(void*) asm("func_0028be18");
void func_002b5af0(void) asm("func_002b5af0");
/*TARGET 002b5658*/
// 0x002937c0: definition moved into src/anon/unit_00292e60.cpp

void global_obj_teardown(void) asm("global_obj_teardown");
// 0x002937c0: definition moved into src/anon/unit_00292e60.cpp

void global_obj_teardown(void) {
    if (D_0035f658 && dk_obj2d_is_registered(D_0035f658)) {
        u8* o = D_0035f658;
        (*(void (**)(void*))(*(u8**)o + 20))(o);
    }
    if (cm_sl_list_sel && func_0028acc8(cm_sl_list_sel)) func_0028abe0(cm_sl_list_sel);
    if (func_0028be58(D_0035f678)) func_0028be18(D_0035f678);
    func_002b5af0();
}
}  // namespace n002b5658

// 002b56e8 (was src/anon/batch_w52.cpp)
namespace n002b56e8 {
u32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
// 0x002ad338: definition moved into src/anon/unit_002a99c8.cpp

extern u8* cm_sl_list_item_sprites[4] asm("cm_sl_list_item_sprites");
// Returns 1 when any of the four list item sprites of the camp list screen is still on
// screen.
/*TARGET 002b56e8*/
u32 cmsl_any_obj_exists(void) asm("cmsl_any_obj_exists");
u32 cmsl_any_obj_exists(void) {
    s32 i;
    u32 r = 0;
    for (i = 0; i < 4; i++) {
        u8* o = cm_sl_list_item_sprites[i];
        if (o && dk_obj2d_is_registered(o)) {
            r = 1;
            break;
        }
    }
    return r;
}
}  // namespace n002b56e8

// 002b5768 (was src/anon/batch_w39.cpp)
namespace n002b5768 {
// 0028eb88: moved to src/anon/unit_0028c878.cpp

// --- 002b5768
struct VObj { void** vt; u8 pad[432]; VObj* f436; };
extern VObj* cm_sl_list_item_sprites[4] asm("cm_sl_list_item_sprites");
int func_00139d78_2b5(VObj*) asm("dk_obj2d_is_registered");
void LeaveListItemImpl_impl(void) asm("_ZN2Tz8CmSLBase17LeaveListItemImplEv");
// Camp list screen: calls leave on the four list item sprites still on screen.
/*TARGET 002b5768*/
void LeaveListItemImpl_impl(void) asm("_ZN2Tz8CmSLBase17LeaveListItemImplEv");
void LeaveListItemImpl_impl(void) {
    for (int i = 0; i < 4; i++) {
        if (cm_sl_list_item_sprites[i]) {
            if (func_00139d78_2b5(cm_sl_list_item_sprites[i])) {
                cm_sl_list_item_sprites[i]->f436 = 0;
                (*(void (**)(VObj*))((*(u8**)cm_sl_list_item_sprites[i]) + 20))(cm_sl_list_item_sprites[i]);
            }
            cm_sl_list_item_sprites[i] = 0;
        }
    }
}
}  // namespace n002b5768

// 002b57e0 (was src/anon/perm_002b57e0.cpp)
namespace n002b57e0 {
typedef unsigned char u8;
typedef signed int s32;
struct Obj
{
  u8 pad[0x18c];
  s32 a18c;
  s32 a190;
};
Obj *Tz__MenuItem__start(s32, s32, s32, s32, s32, s32) asm("Tz__MenuItem__start");
s32 func_002891b8(s32, s32) asm("_ZN2Tz6Select10GetItemPtrEi");
void dk__Obj2D__DoubleSuicideOn(Obj *) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(Obj *, s32) asm("dk_sprite_set_parent");
void func_00139620(Obj *) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void func_00139660(Obj *) asm("_ZN2dk5Obj2D19getParentSeqColorOnEv");
void func_00139688(Obj *) asm("_ZN2dk5Obj2D21getParentSeqAlphaOnlyEv");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 cm_sl_lay_unit_seq asm("cm_sl_lay_unit_seq");
extern s32 cm_sl_lay_unit_image asm("cm_sl_lay_unit_image");
extern s32 cm_sl_dummy_seq asm("cm_sl_dummy_seq");
extern s32 cm_sl_list_sel asm("cm_sl_list_sel");
extern s32 cm_sl_layout asm("cm_sl_layout");
extern Obj *cm_sl_list_sprites[][4] asm("cm_sl_list_sprites");
// Sets up the graphics of the save/load slot list: starts the list items and
// links their sprites to the list.
/*TARGET 002b57e0*/
void Tz__CmSLBase__SetupListGra(void) asm("Tz__CmSLBase__SetupListGra");
void Tz__CmSLBase__SetupListGra(void)
{
  int new_var;
  s32 i;
  s32 a;
  int new_var2;
  s32 saved = tz_menu_priority;
  for (i = 0; i < 3; i++)
  {
    new_var = 1;
    a = 0;
    s32 b = new_var;
    s32 c = 1;
    switch (i)
    {
      case 1:
        break;

      case 0:
        c = 2;
        b = 2;
        break;

      case 2:

      default:
        tz_menu_priority = 0x7561;
        c = cm_sl_lay_unit_image;
        b = cm_sl_lay_unit_seq;
        a = cm_sl_dummy_seq;
        break;

    }

    new_var2 = 0;
    s32 j;
    for (j = new_var2; j < 4; j++)
    {
      Obj *o = Tz__MenuItem__start(a, c, b, cm_sl_layout, -1, new_var2);
      cm_sl_list_sprites[i][j] = o;
      (*o).a18c = func_002891b8(cm_sl_list_sel, j);
      dk__Obj2D__DoubleSuicideOn(o);
      if (o->a18c != new_var2)
      {
        o->a190 = new_var2;
        dk__Obj2D__DoubleSuicideOn(o);
        if (o->a190 != (new_var2 * new_var2))
        {
          dk_sprite_set_parent(o, new_var2);
 do { } while (new_var2);
        }
      }
      func_00139620(cm_sl_list_sprites[i][j]);
      func_00139660(cm_sl_list_sprites[i][j]);
      func_00139688(cm_sl_list_sprites[i][j]);
    }

    if (i == 2)
    {
      tz_menu_priority = saved;
    }
  }

}
}  // namespace n002b57e0

// 002b5978 (was src/anon/auto80_199_queue.cpp)
namespace n002b5978 {
// Sets the message text for the save/load list rows. Returns the result.
/*TARGET 002b5978*/
u32 Tz__CmSLBase__SetListMess(void) asm("_Z25Tz__CmSLBase__SetListMessv");
u32 Tz__CmSLBase__SetListMess(void) {
    u32 s2 = 0;
    u32 result = 0;

    while (1) {
        u32 s1 = 0;
        u32 off = s2 << 2;
        void** s0 = &cm_sl_list_sprites[off];

        while (1) {
            void* t7 = *s0;
            s0 = s0 + 1;

            if (t7 != 0) {
                if (dk_obj2d_is_registered(t7) != 0) {
                    result = 1;
                    break;
                }
            }

            s1 = s1 + 1;
            if ((s32)s1 < 4) {
                continue;
            }
            break;
        }

        s2 = s2 + 1;
        if ((s32)s2 < 3) {
            continue;
        }
        return result;
    }
}
}  // namespace n002b5978

// 002b5a20 (was src/anon/tiny_auto80_queue.cpp)
namespace n002b5a20 {
u32 cmsl_any_obj_exists(...) asm("cmsl_any_obj_exists");
u32 Tz__CmSLBase__SetListMess(...) asm("Tz__CmSLBase__SetListMess");
// Returns whether any camp list screen object exists; when none does, returns the result of
// Tz__CmSLBase__SetListMess instead.
/*TARGET 002b5a20*/
u32 func_002b5a20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_002b5a20jjjjjjjj");
u32 func_002b5a20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())cmsl_any_obj_exists)();
    if (r2 == 0u) {
        r2 = ((u32(*)())Tz__CmSLBase__SetListMess)();
    }
    return r2;
}
}  // namespace n002b5a20

// 002b5a50 (was src/anon/batch_wcx.cpp)
namespace n002b5a50 {
typedef void (*VFn)(void*);
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
// 0x002a9b88: definition moved into src/anon/unit_002a99c8.cpp

// Tz::CmSLBase::GetCurrentListItem: release every live item in the 3x4 slot grid
extern u8* cm_sl_list_sprites[3][4] asm("cm_sl_list_sprites");
void CmSLBase_GetCurrentListItem(void) asm("_ZN2Tz8CmSLBase18GetCurrentListItemEv");
// Removes the list sprites of the camp list screen (3 lists of 4), calling their leave
// method first if still on screen.
/*TARGET 002b5a50*/
void CmSLBase_GetCurrentListItem(void) asm("_ZN2Tz8CmSLBase18GetCurrentListItemEv");
void CmSLBase_GetCurrentListItem(void)
{
    for (s32 i = 0; i < 3; i++) {
        u8** p = cm_sl_list_sprites[i];
        for (s32 j = 3; j >= 0; j--, p++) {
            if (*p) {
                if (dk_obj2d_is_registered(*p)) (*(VFn**)*p)[5](*p);
                *p = 0;
            }
        }
    }
}
}  // namespace n002b5a50

// 002b5af0 (was src/tozawa/cmenu_slbase.cpp)
namespace n002b5af0 {
u32 func_002b5a50() asm("func_002b5a50");
u32 func_002b5768() asm("func_002b5768");
// Removes the camp save/load list items and their sprites.
/*TARGET 002b5af0*/
void CmSLBase_LeaveListItem() asm("_ZN2Tz8CmSLBase13LeaveListItemEv");
void CmSLBase_LeaveListItem() {
    u32 r2 = 0u;
    r2 = func_002b5a50();
    (void)r2;
    func_002b5768();
}
}  // namespace n002b5af0

// 002b5b10 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002b5b10 {
extern u8 D_00374d80 asm("D_00374d80");
/*TARGET 002b5b10*/
// 0x002a43d0: definition moved into src/anon/unit_002a40c8.cpp

u32 entry_get_short(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15entry_get_shortjjjj");
// 0x002a43d0: definition moved into src/anon/unit_002a40c8.cpp

u32 entry_get_short(u32 a0, u32 a1, u32 a2, u32 a3) {  // entry_get_short
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r4 = (u32)(r4 << 1);
    r2 = (u32)((s32)0u + (9));
    if (r5 == 0u) {
        r15 = (u32)&D_00374d80;
        r15 = (u32)(r4 + r15);
        r2 = (u32)(s32)(*(s16*)((u32)r15 + (s32)(0)));
    }
    return r2;
}
}  // namespace n002b5b10

// 002b5b38 (was src/anon/batch_w88.cpp)
namespace n002b5b38 {
u32 func_002891e8(u32) asm("func_002891e8");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00289310(u32) asm("func_00289310");
void func_002890e0(u32, u32, u32, u32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(u32, u32, u32, u32, u32, u32, s32) asm("Tz__Select__SetSeqNum");
s32 func_00289358(u32) asm("func_00289358");
void Tz__CmSLBase__UpdateListMess(u32) asm("Tz__CmSLBase__UpdateListMess");
s32 Tz__MenuCursor__isExist(u32) asm("Tz__MenuCursor__isExist");
u32 func_002891d0(u32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(u32, u32) asm("Tz__MenuCursor__SetParent");
extern u32 cm_sl_list_sel asm("cm_sl_list_sel");
/*TARGET 002b5b38*/
// 00291110: moved to src/anon/unit_00290f78.cpp

void Tz__CmSave__DrawSelector(u32 a, s32 b, u32 c) asm("Tz__CmSave__DrawSelector");
// 00291110: moved to src/anon/unit_00290f78.cpp

void Tz__CmSave__DrawSelector(u32 a, s32 b, u32 c) {
    if (func_00287cd0() != 1) return;
    if (!func_00289310(a)) return;
    func_002890e0(a, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(a, func_002891e8(a), 1, 1, 2, 0, -1);
    if (b == 12 && func_00289358(cm_sl_list_sel)) Tz__CmSLBase__UpdateListMess(0);
    if (Tz__MenuCursor__isExist(c)) Tz__MenuCursor__SetParent(c, func_002891d0(a));
}
}  // namespace n002b5b38


// 002b5c30 (was src/anon/batch_w3943.s, whole asm)
namespace n002b5c30 {
struct Info { u32 flags; s32 fC; s32 f10; s32 f14; s8 f18; s8 f19; s8 f1a; s8 f1b; s8 f1c; u8 pad[3]; };
struct Rec { s32 f0; s32 f4; Info info; };
struct Line { char f0[8]; char f8[8]; char f10[8]; char f18[32]; };
s32 func_00105c30(void) asm("func_00105c30");
void func_00138c10(void*, s32) asm("func_00138c10");
void dk__Clock__vCountToHMSMS(s32, s32*, s32*, s32*, s32*) asm("dk__Clock__vCountToHMSMS");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_00192b30(s32) asm("func_00192b30");
s32 func_00192c40(s32, char*) asm("func_00192c40");
s32 YS__MESSAGE__Sprintf(char*, const char*, ...) asm("YS__MESSAGE__Sprintf");
Rec* func_00241f10(void) asm("func_00241f10");
void func_002595e8(char*, s32) asm("func_002595e8");
u8* func_002891b8(void*, s32) asm("func_002891b8");
s32 func_002892f8(void*) asm("func_002892f8");
s32 func_0028afa8(void*) asm("func_0028afa8");
s32 func_0028b038(void*) asm("func_0028b038");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
s32 entry_get_short(s32, s32) asm("entry_get_short");
void slot8_store_pair(s32, s32, s32, s32) asm("slot8_store_pair");
extern s32 cm_sl_dummy_seq asm("cm_sl_dummy_seq");
extern void* cm_sl_list_sel asm("cm_sl_list_sel");
extern Line* D_0035f65c asm("D_0035f65c");
extern s32 D_0035f678 asm("D_0035f678");
extern void* cm_sl_list_sprites[3][4] asm("cm_sl_list_sprites");
extern const char str_02d_cm_sl[] asm("str_02d_cm_sl");
extern const char str_space_2d[] asm("str_space_2d");
extern const char str_8d_space[] asm("str_8d_space");
extern const char str_3d_colon_02d[] asm("str_3d_colon_02d");
extern const s16 D_00374da8[] asm("D_00374da8");
extern const s32 D_00374db8[] asm("D_00374db8");
static inline u8 IsLang(s32 a) { u8 r = 0; if (func_00105c30() == a || func_00105c30() == 8) r = 1; return r; }
static inline s32 Print2(char* d, const char* f, s32 a, s32 b) { return YS__MESSAGE__Sprintf(d, f, a, b); }
static inline s32 Print(char* d, const char* f, s32 v) { return YS__MESSAGE__Sprintf(d, f, v); }
// Refreshes the text of the save/load slot rows: slot number, play time,
// location and level, or "no data", plus the scroll bar.
void Tz__CmSLBase__UpdateListMess(s32 arg0) asm("Tz__CmSLBase__UpdateListMess");
void Tz__CmSLBase__UpdateListMess(s32 arg0)
{
    s32 i; s32 j; s32 start; Rec* recs; s32 cnt;
    void* (*tbl)[4] = cm_sl_list_sprites;
    recs = func_00241f10();
    for (i = 0; i < 4; i++)
        for (j = 0; j < 5; j++)
            slot8_store_pair(i, j, -1, 0);
    start = func_0028b038(cm_sl_list_sel);
    cnt = func_0028afa8(cm_sl_list_sel);
    Tz__ScrollBar__SetPos(D_0035f678, start);
    s32 one = 1;
    for (i = 0; i < func_002892f8(cm_sl_list_sel); i++) {
        s32 idx = (start + i) % cnt;
        Line* ln = &D_0035f65c[i];
        u8* ent = func_002891b8(cm_sl_list_sel, i);
        ((DkSpriteMessage*)ent)->text = Print(ln->f0, str_02d_cm_sl, idx + 1);
        Rec* r = &recs[idx];
        s32 n = r->info.flags;
        Info* info = &r->info;
        if (n == 0) {
            slot8_store_pair(i, 0, 5, YS__MESSAGE__Get(arg0 ? 0x8a9f : 0x8a9d));
        } else if (n & 0x10) {
            s32 a, b, c, d;
            j = 2;
            s32 len = func_00192c40(YS__MESSAGE__Get(0xcd96), D_0035f65c[i].f8);
            Print(D_0035f65c[i].f8 + len, str_space_2d, r->info.f19);
            slot8_store_pair(i, 0, 0, (s32)D_0035f65c[i].f8);
            len = func_00192b30(YS__MESSAGE__Sprintf(D_0035f65c[i].f18, str_8d_space, r->info.f14));
            func_002595e8(D_0035f65c[i].f18 + len, YS__MESSAGE__Get(0xb7db));
            slot8_store_pair(i, 1, 1, (s32)D_0035f65c[i].f18);
            if (IsLang(one)) {
                n = D_00374db8[recs[idx].info.f18];
                if (n > 0) {
                    j = 3;
                    slot8_store_pair(i, 2, 2, YS__MESSAGE__Get(n));
                }
            }
            if (recs[idx].info.fC) slot8_store_pair(i, j++, 3, recs[idx].info.fC);
            dk__Clock__vCountToHMSMS(recs[idx].info.f10, &a, &b, &c, &d);
            s32 ty = IsLang(one) ? 4 : 2;
            slot8_store_pair(i, j++, ty, Print2(D_0035f65c[i].f10, str_3d_colon_02d, a, b));
        } else if (n & 0x40) {
            slot8_store_pair(i, 0, 5, YS__MESSAGE__Get(arg0 ? 0x8a9f : 0x8a9e));
        } else {
            slot8_store_pair(i, 0, 5, YS__MESSAGE__Get(0x8a9a));
        }
        if (info->flags & 0x10) {
            s32 v;
            n = info->f1a;
            if (n >= 0) v = entry_get_short(n, info->f1c); else v = 0;
            func_00138c10(cm_sl_list_sprites[0][i], v);
            n = info->f1b;
            func_00138c10(cm_sl_list_sprites[1][i], D_00374da8[n]);
            n = (info->flags & 0x10000000) ? 20 : cm_sl_dummy_seq;
            func_00138c10(tbl[2][i], n);
        } else {
            func_00138c10(cm_sl_list_sprites[0][i], 0);
            func_00138c10(cm_sl_list_sprites[1][i], 0);
            func_00138c10(cm_sl_list_sprites[2][i], cm_sl_dummy_seq);
        }
    }
}
}  // namespace n002b5c30
