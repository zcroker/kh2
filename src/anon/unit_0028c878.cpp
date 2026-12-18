/*
 * System overview: menu cursors and small menu helpers.
 * What it does in the game: the hand/frame cursor used in menus and its glowing "light" cursor,
 * the menu heap, helpers to create layouts and build question strings, and MultiSeq, which draws
 * numbers made of several digit sequences (counts, prices).
 * Main classes: Tz::MenuCursor (Init/Create/SetType/SetParent/SetParentSeq/SetPri/GetPri/
 * GetSprite/isExist/DeleteAll); Tz::LightCur (Create/update/draw/setParent/FadeOut/Leave);
 * Tz::MenuUtil (CreateLay/SprtIsLoop/GetLaySeq/GetAlignType/MakeQuestionStr); Tz::MultiSeq
 * (create/setNum/setMultiNum/setParent/setOffsetPos/update).
 * Connections: used by most Tz menu screens (camp menu, Journal, shops).
 */
#include "../common/types.h"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tz/ui_accessors.hpp"
#include "../tozawa/light_cur.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_util.hpp"
#include "../kn/fvector.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/item_info.hpp"
#include "../tozawa/multi_seq.hpp"
#include "../tozawa/party_info.hpp"
#include "unit_0028c878_structs.hpp"
#include "unit_001391c8_structs.hpp"
#include "../naka/libkn/memoryallocator.hpp"

// 0028c878 (from src/anon/batch_w1900_nsa.cpp)
namespace n0028c878 {
struct Alloc878 { virtual void* Alloc(int, int); virtual void Free(void*); };
struct Heap878 { u8 pad[20]; Alloc878* a; };
extern "C" Heap878* dk_obj2d_heap;
extern "C" u8 dk_sprite_vtable[];
extern "C" void func_00239700(void*) asm("func_00239700");
struct MCObj878 : DkSprite {  // dk::Sprite constructed in place (was a local u8 view of the same 0x198 bytes)
    MCObj878() { flags = 0; vt = (u32*)dk_sprite_vtable; func_00239700(&seq); }
    ~MCObj878() {}
    static void* operator new[](unsigned int n) { return dk_obj2d_heap->a->Alloc(n, 0); }
};
union F878 { s32 i; void* p; MCObj878* o; s32* q; u8 c; };
struct MCSave878 { F878 a0, a4, a8, ac, a10, a14, a18; };
extern s32 menu_cursor_sel asm("menu_cursor_sel");
extern MCObj878* menu_cursor_objs asm("menu_cursor_objs");
extern "C" s32* menu_cursor_type_seqs;
extern "C" s32 menu_cursor_count;
extern "C" s32* menu_cursor_type;
union G40c { s32* p; s32 i; };
extern "C" G40c menu_cursor_prio;
extern "C" s32 menu_cursor_deleted_mask;
union G414 { MCSave878* p; s32 i; };
extern "C" G414 menu_cursor_saved;
void* func_001063c0(s32, s32) asm("func_001063c0");
s32* func_001063f0(s32, s32) asm("func_001063f0");
// Sets up menu cursors: saves the previous cursor state if one exists, then allocates
// `n` cursor objects and their type, sequence and priority tables (priorities -1) from
// heap `heap`.
void Tz__MenuCursor__Init(s32 heap, s32 n) asm("Tz__MenuCursor__Init");
void Tz__MenuCursor__Init(s32 heap, s32 n)
{
    if (menu_cursor_sel) {
        menu_cursor_saved.p = (MCSave878*)func_001063c0(28, heap);
        menu_cursor_saved.p->a10.i = ((F878*)&menu_cursor_sel)->i;
        menu_cursor_saved.p->a8.i = ((F878*)&menu_cursor_count)->i;
        menu_cursor_saved.p->a0.o = ((F878*)&menu_cursor_objs)->o;
        menu_cursor_saved.p->a4.q = ((F878*)&menu_cursor_type_seqs)->q;
        menu_cursor_saved.p->ac.q = ((F878*)&menu_cursor_type)->q;
        menu_cursor_saved.p->a14.q = ((F878*)&menu_cursor_prio)->q;
        menu_cursor_saved.p->a18.i = ((F878*)&menu_cursor_deleted_mask)->i;
    }
    menu_cursor_sel = heap;
    menu_cursor_count = n;
    menu_cursor_objs = new MCObj878[n];
    menu_cursor_type_seqs = func_001063f0(menu_cursor_count * 4, menu_cursor_sel);
    menu_cursor_type = func_001063f0(menu_cursor_count * 4, menu_cursor_sel);
    menu_cursor_prio.p = func_001063f0(menu_cursor_count * 4, menu_cursor_sel);
    for (s32 i = 0; i < menu_cursor_count; i++) menu_cursor_prio.p[i] = -1;
    menu_cursor_deleted_mask = 0;
}
}  // namespace n0028c878

// 0028ca78 (from src/anon/batch_w278.cpp)
namespace n0028ca78 {
struct Alloc278 { virtual void* Alloc(int, int); virtual void Free(void*); };
struct Heap278 { u8 pad[20]; Alloc278* a; };
extern "C" Heap278* dk_obj2d_heap;
struct MCObj278 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual ~MCObj278();
    static void operator delete[](void* p) { dk_obj2d_heap->a->Free(p); }
    u8 pad[404];
};
union F278 { s32 i; void* p; MCObj278* o; u8 c; };
struct MCSave278 { F278 a0, a4, a8, ac, a10, a14, a18; };
extern s32 menu_cursor_sel asm("menu_cursor_sel");
extern MCObj278* menu_cursor_objs asm("menu_cursor_objs");
extern void* menu_cursor_type_seqs asm("menu_cursor_type_seqs");
extern s32 menu_cursor_count asm("menu_cursor_count");
extern void* menu_cursor_type asm("menu_cursor_type");
extern void* menu_cursor_prio asm("menu_cursor_prio");
extern s32 menu_cursor_deleted_mask asm("menu_cursor_deleted_mask");
extern MCSave278* menu_cursor_saved asm("menu_cursor_saved");
void record408_alloc_init(s32) asm("record408_alloc_init");
// record408_alloc_init
void DelArr278(void*) asm("_ZdaPv");
void LoadDataFree278(...) asm("_ZdlPv");
// Exits a menu screen: frees its arrays and loaded data.
void Exit278() asm("_ZN2Tz10MenuCursor4ExitEv");
void Exit278() {
    s32 i;
    for (i = 0; i < menu_cursor_count; i++) record408_alloc_init(i);  // record408_alloc_init
    if (menu_cursor_objs) {
        delete[] menu_cursor_objs;
        menu_cursor_objs = 0;
    }
    if (menu_cursor_type_seqs) { DelArr278(menu_cursor_type_seqs); menu_cursor_type_seqs = 0; }
    if (menu_cursor_type) { DelArr278(menu_cursor_type); menu_cursor_type = 0; }
    if (menu_cursor_prio) { DelArr278(menu_cursor_prio); menu_cursor_prio = 0; }
    menu_cursor_sel = 0;
    menu_cursor_count = 0;
    if (menu_cursor_saved) {
        MCSave278* s = menu_cursor_saved;
        ((F278*)&menu_cursor_sel)->i = s->a10.i;
        ((F278*)&menu_cursor_count)->i = s->a8.i;
        ((F278*)&menu_cursor_objs)->o = s->a0.o;
        ((F278*)&menu_cursor_type_seqs)->p = s->a4.p;
        ((F278*)&menu_cursor_type)->p = s->ac.p;
        ((F278*)&menu_cursor_prio)->p = s->a14.p;
        ((F278*)&menu_cursor_deleted_mask)->i = s->a18.i;
        LoadDataFree278(s);
        menu_cursor_saved = 0;
    }
}
}  // namespace n0028ca78


// 0028cbf8 (from src/tozawa/cmenu_selector.cpp)
namespace Tz {
extern u32 D_0035f3fc_sel asm("menu_cursor_objs");
extern u32 D_0035f3f8_sel asm("menu_cursor_sel");
extern u32 D_0035f40c_sel asm("menu_cursor_prio");
void func_001396b0_sel(u32) asm("dk__Obj2D__DoubleSuicideOn");
bool MenuCursor::isInit() { return D_0035f3f8_sel != 0; }
}  // namespace Tz

// 0028cc08 (from src/anon/batch_w11.cpp)
namespace n0028cc08 {
typedef s32 (*VFn3)(void*, void*, void*);
extern void* menu_cursor_sel asm("menu_cursor_sel");
s32 menu_heap_alloc(void* a) asm("menu_heap_alloc");
s32 menu_heap_alloc(void* a) {
    void* o = menu_cursor_sel;
    return (*(VFn3*)(*(u8**)o))(o, a, __builtin_return_address(0));
}
}  // namespace n0028cc08

// 0028cc40 (from src/anon/batch_w12.cpp)
namespace n0028cc40 {
extern void** menu_cursor_sel asm("menu_cursor_sel");
// Frees memory from the menu cursor allocator (virtual slot 1).
void menu_heap_free(void* a) asm("menu_heap_free");
void menu_heap_free(void* a) {
    if (a) {
        void** o = menu_cursor_sel;
        (*(void (**)(void*, void*))((u8*)*o + 4))(o, a);
    }
}
}  // namespace n0028cc40

// 0028cc78 (from src/anon/batch_w1599.cpp)
namespace n0028cc78 {
struct Sub { u8 pad[184]; u32 flags; };
struct Ent { u8 pad[24]; Sub sub; u8 pad2[408 - 24 - 188]; };
struct Pair { s16 a, b; };
union GP { Pair* p; s16 h; };
union GE { Ent* p; u32 w; s16 h; };
struct Obj { u8 pad[40]; s32 x28; };
extern GE menu_cursor_objs asm("menu_cursor_objs");
extern GP menu_cursor_type_seqs asm("menu_cursor_type_seqs");
union GW { u32* p; s16 h; };
extern GW menu_cursor_type asm("menu_cursor_type");
extern s32* menu_cursor_prio asm("menu_cursor_prio");
extern u32 menu_cursor_deleted_mask asm("menu_cursor_deleted_mask");
Obj* func_0023f1b0(u8*) asm("func_0023f1b0");
s32 func_0023c4b8(Obj*, s32) asm("func_0023c4b8");
u8* func_00236ca8(s32, s32) asm("func_00236ca8");
void dk__Sprite__create(Ent*, s32, s32, u8*, s32, s32) asm("dk__Sprite__create");
static inline void setf(Sub* s) { s->flags |= 8; }
// Creates menu cursor `idx` from a sprite and sequence of a layout.
void Tz__MenuCursor__Create(s32 idx, s32 spriteNo, s32 sequenceNo, u8* sprInfoId, s32 a4, s32 a5) asm("Tz__MenuCursor__Create");
void Tz__MenuCursor__Create(s32 idx, s32 spriteNo, s32 sequenceNo, u8* sprInfoId, s32 a4, s32 a5) {
    s32 sprite = func_0023c4b8(func_0023f1b0(sprInfoId), spriteNo);
    u8* sequence = func_00236ca8(func_0023f1b0(sprInfoId)->x28, sequenceNo);
    dk__Sprite__create(&menu_cursor_objs.p[idx], menu_cursor_prio[idx], sprite, sequence, a4, 0);
    menu_cursor_type_seqs.p[idx].a = a4;
    menu_cursor_type_seqs.p[idx].b = a5;
    menu_cursor_type.p[idx] = 0;
    menu_cursor_deleted_mask &= ~(1 << idx);
    if (sequence[400]) setf(&menu_cursor_objs.p[idx].sub);
}
}  // namespace n0028cc78

// 0028cdb8 (from src/anon/batch_w64.cpp)
namespace n0028cdb8 {
typedef void (*VFn)(void*);
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
extern u8* menu_cursor_objs asm("menu_cursor_objs");
extern u32 menu_cursor_deleted_mask asm("menu_cursor_deleted_mask");
// Removes a menu cursor object if it is registered and marks its bit in the cursor flag word.
void record408_alloc_init(s32 i) asm("record408_alloc_init");
void record408_alloc_init(s32 i) {  // record408_alloc_init
    if (dk_obj2d_is_registered(menu_cursor_objs + i * 408)) {
        u8* o = (u8*)(i * 408 + (u32)menu_cursor_objs);
        (*(VFn*)(*(u8**)o + 20))(o);
        menu_cursor_deleted_mask |= 1 << i;
    }
}
}  // namespace n0028cdb8

// 0028ce38 (from src/anon/batch_w41.cpp)
namespace n0028ce38 {
void DeleteAll(...) asm("_ZN2Tz10MenuCursor9DeleteAllEz");
extern s32 menu_cursor_count asm("menu_cursor_count");
extern u32 menu_cursor_deleted_mask asm("menu_cursor_deleted_mask");
void record408_alloc_init(s32) asm("record408_alloc_init");
// record408_alloc_init
void DeleteAll(...) {
    for (s32 i = 0; i < menu_cursor_count; i++) record408_alloc_init(i);  // record408_alloc_init
    menu_cursor_deleted_mask = 0;
}
}  // namespace n0028ce38


// 0028ce98 (from src/anon/batch_w45.cpp)
namespace n0028ce98 {
extern u32* menu_cursor_type asm("menu_cursor_type");
extern s16* menu_cursor_type_seqs asm("menu_cursor_type_seqs");
extern u8* menu_cursor_objs asm("menu_cursor_objs");
void func_00138c10(u8*, s32) asm("func_00138c10");
// Menu cursor: sets cursor `i` to type `v` and changes its sprite sequence.
void Tz__MenuCursor__SetType(s32 i, u32 v) asm("Tz__MenuCursor__SetType");
void Tz__MenuCursor__SetType(s32 i, u32 v) {  // slot_set_and_refresh
    u32* p = (u32*)(i * 4 + (u32)menu_cursor_type);
    if (*p == v) return;
    *p = v;
    s32 x;
    if (!v) x = menu_cursor_type_seqs[i * 2];
    else x = menu_cursor_type_seqs[i * 2 + 1];
    func_00138c10(menu_cursor_objs + i * 408, x);
}
}  // namespace n0028ce98

// 0028cf10 (from src/anon/tiny_leaf.cpp)
namespace n0028cf10 {
extern u8 menu_cursor_type asm("menu_cursor_type");
// Returns word a0 of the table that menu_cursor_type points to.
u32 get_table_entry(u32 a0, u32 a1, u32 a2, u32 a3) asm("get_table_entry");
u32 get_table_entry(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_table_entry
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u;
    r4 = (u32)(r4 << 2);
    r14 = *(u32*)((u32)&menu_cursor_type);
    r4 = (u32)(r4 + r14);
    r2 = *(u32*)((u32)r4 + (s32)(0));
    return r2;
}
}  // namespace n0028cf10

// 0028cf28 (from src/anon/batch_w42.cpp)
namespace n0028cf28 {
void select_begin_leave(void*) asm("dk__Obj2D__DoubleSuicideOn");
void select_set_flag(void*, s32) asm("dk_sprite_set_parent");
extern u8* menu_cursor_objs asm("menu_cursor_objs");
// Attaches menu cursor `i` to parent sprite `v` and refreshes its position.
void Tz__MenuCursor__SetParent(s32 i, s32 v) asm("Tz__MenuCursor__SetParent");
void Tz__MenuCursor__SetParent(s32 i, s32 v)
{
    DkSprite* e = (DkSprite*)(menu_cursor_objs + i * 408);
    e->parent = v;
    select_begin_leave(e);
    if ((s32)e->parent) {
        e->parent_seq = 0;
        select_begin_leave(e);
        if ((s32)e->parent_seq) select_set_flag(e, 0);
    }
}
}  // namespace n0028cf28

// 0028cf98 (from src/tozawa/cmenu_selector.cpp)
namespace Tz {
extern u32 D_0035f3fc_sel asm("menu_cursor_objs");
extern u32 D_0035f3f8_sel asm("menu_cursor_sel");
extern u32 D_0035f40c_sel asm("menu_cursor_prio");
void func_001396b0_sel(u32) asm("dk__Obj2D__DoubleSuicideOn");
// Attaches menu cursor `index` to a parent sequence and refreshes its position.
void MenuCursor::SetParentSeq(s32 index, YI::SEQUENCE* seq) {
    u32 p = D_0035f3fc_sel + (u32)index * 408;
    ((DkSprite*)p)->parent_seq = (u32)seq;
        func_001396b0_sel(p);
        if (((DkSprite*)p)->parent_seq != 0) {
            ((DkSprite*)p)->parent = 0;
            func_001396b0_sel(p);
            if (((DkSprite*)p)->parent != 0) {
                MenuCursor::SetFlag(p, 0);
            }
        }
}
}  // namespace Tz

// 0028d008 (from src/anon/batch_w42.cpp)
namespace n0028d008 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
extern u8* menu_cursor_objs asm("menu_cursor_objs");
extern s32 menu_cursor_deleted_mask asm("menu_cursor_deleted_mask");
// Returns 1 when menu cursor i is registered and not marked as removed.
u8 Tz__MenuCursor__isExist(s32 i) asm("Tz__MenuCursor__isExist");
u8 Tz__MenuCursor__isExist(s32 i)
{
    u8 r = menu_cursor_objs ? dk_obj2d_is_registered(menu_cursor_objs + i * 408) : 0;
    if (r && ((menu_cursor_deleted_mask >> i) & 1)) r = 0;
    return r;
}
}  // namespace n0028d008

// 0028d068 (from src/anon/batch_w47.cpp)
namespace n0028d068 {
void Tz__MenuCursor__SetPri(u32, u32, u32, u32) asm("_Z22Tz__MenuCursor__SetPrijjjj");
extern s32 menu_cursor_count asm("menu_cursor_count");
extern u32 menu_cursor_prio asm("menu_cursor_prio");
// Sets the draw priority of one menu cursor, or of all of them when the index is negative.
void Tz__MenuCursor__SetPri(u32 a, u32 b, u32, u32) asm("_Z22Tz__MenuCursor__SetPrijjjj");
void Tz__MenuCursor__SetPri(u32 a, u32 b, u32, u32) {
    if ((s32)b < 0) {
        for (s32 i = 0; i < menu_cursor_count; i++) ((u32*)menu_cursor_prio)[i] = a;
    } else ((u32*)menu_cursor_prio)[b] = a;
}
}  // namespace n0028d068

// 0028d0c8 (from src/tozawa/cmenu_selector.cpp)
namespace Tz {
extern u32 D_0035f3fc_sel asm("menu_cursor_objs");
extern u32 D_0035f3f8_sel asm("menu_cursor_sel");
extern u32 D_0035f40c_sel asm("menu_cursor_prio");
void func_001396b0_sel(u32) asm("dk__Obj2D__DoubleSuicideOn");
u32 MenuCursor::GetPri(s32 index) {
    return *(u32*)(D_0035f40c_sel + (u32)index * 4);
}
}  // namespace Tz

// 0028d0e0 (from src/tozawa/cmenu_selector.cpp)
namespace Tz {
extern u32 D_0035f3fc_sel asm("menu_cursor_objs");
extern u32 D_0035f3f8_sel asm("menu_cursor_sel");
extern u32 D_0035f40c_sel asm("menu_cursor_prio");
void func_001396b0_sel(u32) asm("dk__Obj2D__DoubleSuicideOn");
dk::Sprite* MenuCursor::GetSprite(s32 index) {
    u32 base = D_0035f3fc_sel;
    return reinterpret_cast<dk::Sprite*>(base + ((u32)index * 408));
}
}  // namespace Tz

// 0028d0f8 (from src/anon/batch_w28.cpp)
namespace n0028d0f8 {
void func_00239700(void*) asm("func_00239700");
void lightcur_init_fields(void*) asm("lightcur_init_fields");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 tz_light_cur_vtable[] asm("tz_light_cur_vtable");
// Menu light cursor constructor: builds the base sprite, sets its vtable and initialises its fields.
void Tz__LightCur__LightCur(u8* p) asm("Tz__LightCur__LightCur");
void Tz__LightCur__LightCur(u8* p) {
    ((DkSprite*)p)->flags = 0;
    *(void**)p = dk_sprite_vtable;
    func_00239700((u8*)&((DkSprite*)p)->seq);
    *(void**)p = tz_light_cur_vtable;
    lightcur_init_fields(p);
}
}  // namespace n0028d0f8

// 0028d140 (from src/anon/batch_w29.cpp)
namespace n0028d140 {
void ItemStat_ctor(u32* p) asm("_ZN2Tz8ItemStatC1Ev");
void func_00239700(void*) asm("func_00239700");
void lightcur_init_fields(void*) asm("lightcur_init_fields");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 tz_light_cur_vtable[] asm("tz_light_cur_vtable");
// Item status sprite constructor: builds the base sprite, sets the light cursor vtable and initialises its fields.
void ItemStat_ctor(u32* p) {
    p[3] = 0;
    *(void**)p = dk_sprite_vtable;
    func_00239700(p + 6);
    *(void**)p = tz_light_cur_vtable;
    lightcur_init_fields(p);
}
}  // namespace n0028d140


// 0028d188 (from src/anon/batch_wlit.cpp)
namespace n0028d188 {
// 00159f90: moved to src/harata/libdk/targetcamera.cpp

void lightcur_init_fields(u8* p) asm("lightcur_init_fields");
void lightcur_init_fields(u8* p) {
    TzLightCur* o = (TzLightCur*)p;
    o->field_19c = 0;
    o->field_19d = 0;
    o->field_1a0 = 30.0f;
    o->field_1a4 = 0;
    o->field_1a8 = 0;
    o->field_1ac = 0;
    o->field_1b0 = 0;
    o->field_1b4 = 0;
    o->field_1b8 = 0;
}
}  // namespace n0028d188

// 0028d1c0 (from src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n0028d1c0 {
// 128-bit copies (lq/sq) are hand-written asm in the original.
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14;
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
u8* func_0023f1b0(u32) asm("func_0023f1b0");
u32 func_0023c4b8(u8* p, u32 a) asm("func_0023c4b8");
// --------------------
struct O28d1c0 { u8 pad[392]; s32 f392; u8 pad2[10]; s16 h[3]; };
void func_0028d6e8(O28d1c0*) asm("func_0028d6e8");
u32 func_0023c4b8(u8*, u32) asm("func_0023c4b8");
u8* func_00236ca8_28d1c0(u32, u32) asm("func_00236ca8");
void lightcur_init_fields(O28d1c0*) asm("lightcur_init_fields");
void func_001386e0_28d1c0(O28d1c0*, s32, u32, u8*, s32, s32) asm("dk__Sprite__create");
// Creates the glowing "light" cursor from a layout sprite and its sequence data.
void Tz__LightCur__Create(O28d1c0* o, s32 id, u32 a, u32 b, u32 bank, s16* src) asm("Tz__LightCur__Create");
void Tz__LightCur__Create(O28d1c0* o, s32 id, u32 a, u32 b, u32 bank, s16* src)
{
    func_0028d6e8(o);
    u32 h = func_0023c4b8(func_0023f1b0(bank), a);
    u8* w = func_00236ca8_28d1c0(((SprInfo878*)func_0023f1b0(bank))->image_freeze, b);
    lightcur_init_fields(o);
    for (s32 i = 0; i < 3; i++) o->h[i] = src[i];
    func_001386e0_28d1c0(o, id, h, w, o->h[0], 0);
    o->f392 = o->h[2];
}
}  // namespace n0028d1c0

// 0028d2a0 (from src/anon/batch_w62.cpp)
namespace n0028d2a0 {
void dk__Sprite__update(void) asm("dk__Sprite__update");
double fptodp(f32) asm("fptodp");
s32 dpcmp(double, double) asm("dpcmp");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
// Light cursor update: grows its glow timer up to 30 frames.
void Tz__LightCur__update(u8* p) asm("Tz__LightCur__update");
void Tz__LightCur__update(u8* p) {
    TzLightCur* o = (TzLightCur*)p;
    if (o->flags & 0x100) return;
    dk__Sprite__update();
    if (dpcmp(0.0, fptodp(o->field_1a0)) > 0) return;
    if (o->field_1a0 < 30.0f) {
        o->field_1a0 += dk_vsync_func_frame_time;
        if (30.0f < o->field_1a0) o->field_1a0 = 30.0f;
    }
}
}  // namespace n0028d2a0

// 0028d320 (from src/anon/batch_w2410_nsa.cpp)
namespace n0028d320 {
struct Sub28d { u8 p0[0x148]; s32 x; s32 y; };
struct Obj28d {
    u8 p0[0xc]; u32 flags; u8 p10[8];
    Sub28d sub;
    u8 p168[0x170 - 0x168];
    s32 x; s32 y; s32 ox; s32 oy;
    u8 p180[0x18c - 0x180];
    Obj28d* parent; Sub28d* other;
    u8 p194[0x19c - 0x194];
    u8 started; u8 trig; u8 p19e[2];
    f32 t; s32 sx; s32 sy; s32 dx; s32 dy; s32 lx; s32 ly;
};
extern f32 k_light_cur_hermite_keys[] asm("k_light_cur_hermite_keys");
s32 dk_obj2d_is_registered(Obj28d*) asm("dk_obj2d_is_registered");
s32 func_00239d20(Sub28d*) asm("func_00239d20");
void func_00138cd0(Obj28d*, s32*, s32*) asm("func_00138cd0");
void func_00138c50(Obj28d*, s32*, s32*) asm("func_00138c50");
s32 func_0023aa18(Sub28d*) asm("func_0023aa18");
s32 func_0023aa38(Sub28d*) asm("func_0023aa38");
void func_0023a9c0(Sub28d*, s32*, s32*) asm("func_0023a9c0");
double fptodp(f32) asm("fptodp");
s32 dpcmp(double, double) asm("dpcmp");
f32 hermite_key_interp(f32*, f32*, f32) asm("hermite_key_interp");
void YI__SEQUENCE__Draw(Sub28d*) asm("YI__SEQUENCE__Draw");
// Draws the glowing menu cursor: moves it smoothly (hermite curve) toward its
// target position and draws its sequence.
void Tz__LightCur__draw(Obj28d* o) asm("Tz__LightCur__draw");
void Tz__LightCur__draw(Obj28d* o)
{
    s32 dx, dy;
    if (o->flags & 0x800) {
        if (o->parent && !dk_obj2d_is_registered(o->parent)) return;
        if (o->other && !func_00239d20(o->other)) return;
    }
    if (o->parent) {
        func_00138cd0(o->parent, &dx, &dy);
        func_00138c50(o->parent, &o->x, &o->y);
        o->x += dx;
        o->y += dy;
        o->x += func_0023aa18(&o->parent->sub);
        o->y += func_0023aa38(&o->parent->sub);
    } else if (o->other) {
        func_0023a9c0(o->other, &dx, &dy);
        {
        Sub28d* ot = o->other;
        s32 nx = dx + ot->x;
        s32 ny = dy + ot->y;
        o->y = ny;
        o->x = nx;
        }
        o->x += func_0023aa18(o->other);
        o->y += func_0023aa38(o->other);
    }
    if (o->trig) {
        if (!o->started) {
            s32 x = o->x;
            s32 y = o->y;
            o->sx = x;
            o->sy = y;
            o->dx = x;
            o->dy = y;
            o->t = 30.0f;
            o->started = 1;
        } else {
            o->sx = o->lx;
            o->sy = o->ly;
            o->dx = o->x;
            o->dy = o->y;
            o->t = 0.0f;
        }
        o->trig = 0;
    }
    if (o->parent || o->other) {
        o->dx = o->x;
        o->dy = o->y;
    }
    {
        f32 t = o->t;
        f32 dur = 30.0f;
        if (dpcmp(0.0, fptodp(dur - t)) <= 0) {
            f32 ex = o->dx - o->sx;
            f32 ey = o->dy - o->sy;
            f32 f = hermite_key_interp(k_light_cur_hermite_keys, k_light_cur_hermite_keys + 4, t / dur);
            o->x = o->sx + (s32)(ex * f);
            o->y = o->sy + (s32)(ey * f);
        }
    }
    {
    Sub28d* s = &o->sub;
    s32 x = o->x, y = o->y;
    s32 b = y + o->oy, a = x + o->ox;
    o->ly = y;
    o->lx = x;
    s->x = a;
    s->y = b;

    YI__SEQUENCE__Draw(s);
    }
}
}  // namespace n0028d320

// 0028d5d0 (from src/tozawa/light_cur.cpp)
namespace Tz {
u32 func_00139d78_lc(...) asm("dk_obj2d_is_registered");
// Fades out the light cursor: when it exists and its animation differs from field_198, calls its
// leave method (vtable slot 5).
void LightCur::FadeOut() {
    u8* lightCur = (u8*)this;
    if (((LightCur*)lightCur)->isExist() != 0u) {
        s32 field198 = (s32)((TzLightCur*)lightCur)->field_198;
        s32 anim = ((TzLightCur*)lightCur)->anim;
        if (anim != field198) {
            u32 vtable = *(u32*)lightCur;
            ((void (*)(void*))(*(u32*)(vtable + 20u)))(lightCur);
        }
    }
}
}  // namespace Tz

// 0028d620 (from src/tozawa/light_cur.cpp)
namespace Tz {
u32 func_00139d78_lc(...) asm("dk_obj2d_is_registered");
// Removes the menu light cursor when it exists (virtual slot 5).
void LightCur::Leave() {
    u8* lightCur = (u8*)this;
    if (((LightCur*)lightCur)->isExist() != 0u) {
        u32 vtable = *(u32*)lightCur;
        ((void (*)(void*))(*(u32*)(vtable + 20u)))(lightCur);
    }
}
}  // namespace Tz

// 0028d660 (from src/anon/batch_w57.cpp)
namespace n0028d660 {
extern void (**crt_dtors_ptr)() asm("void");
void func_0028d6e8(void*) asm("func_0028d6e8");
void dk__Obj2D__DoubleSuicideOn(void*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(void*, u32) asm("dk_sprite_set_parent");
struct T28d { u8 p[396]; u32 f396; u32 f400; u8 p2[9]; u8 b413; };
// Attaches the light cursor to a new parent sprite and refreshes it when the parent
// changes.
void Tz__LightCur__setParent(T28d* t, u32 v) asm("Tz__LightCur__setParent");
void Tz__LightCur__setParent(T28d* t, u32 v) {  // record_set_value_refresh
    func_0028d6e8(t);
    if (t->f396 != v) {
        t->f396 = v;
        t->b413 = 1;
        dk__Obj2D__DoubleSuicideOn(t);
        if (t->f396) {
            t->f400 = 0;
            dk__Obj2D__DoubleSuicideOn(t);
            if (t->f400) dk_sprite_set_parent(t, 0);
        }
    }
}
}  // namespace n0028d660

// 0028d6e8 (from src/tozawa/light_cur.cpp)
namespace Tz {
u32 func_00139d78_lc(...) asm("dk_obj2d_is_registered");
u32 LightCur::isExist() {
    u32 (*fp_call0_00139d78)() = (u32(*)())func_00139d78_lc;
    return fp_call0_00139d78();
}
}  // namespace Tz

// 0028d708 (from src/anon/batch_w9.cpp)
namespace n0028d708 {
void func_00138d48(void*) asm("func_00138d48");
void func_001395f8(void*) asm("func_001395f8");
void sprite_set_color_rate_reset_alpha(void* p) asm("sprite_set_color_rate_reset_alpha");
void sprite_set_color_rate_reset_alpha(void* p) {
    func_00138d48(p);
    func_001395f8(p);
}
}  // namespace n0028d708

// 0028d730 (from src/anon/auto80_199_queue.cpp)
namespace n0028d730 {
u32 func_002892f8(...) asm("func_002892f8");
u32 func_002891b8(u32, u32) asm("func_002891b8");
void sprite_set_color_rate_reset_alpha(u32, f32, f32, f32, f32) asm("sprite_set_color_rate_reset_alpha");
typedef s32 (*Cb_0028d730)(u32);
// Sets the color rate of every list item that the callback does not filter out.
void select_set_items_color_rate_filtered(u32 self, Cb_0028d730 cb, f32 red, f32 green, f32 blue, f32 alpha) asm("select_set_items_color_rate_filtered");
void select_set_items_color_rate_filtered(u32 self, Cb_0028d730 cb, f32 red, f32 green, f32 blue, f32 alpha) {
    s32 count = (s32)func_002892f8(self);
    s32 i = 0;
    if (count <= 0) {
        return;
    }
    do {
        if (cb((u32)i) == 0) {
            u32 obj = func_002891b8(self, (u32)i);
            sprite_set_color_rate_reset_alpha(obj, red, green, blue, alpha);
        }
        i += 1;
    } while (i < count);
}
}  // namespace n0028d730

// 0028d7f0 (from src/anon/batch_w78.cpp)
namespace n0028d7f0 {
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
extern u8 lead_data_layfile asm("lead_data_layfile");
u32 func_0023f948(void*, u32) asm("func_0023f948");
u32 func_0023f908(void*, u32) asm("func_0023f908");
void Tz__Layout__create(u32, u32, u32, u32, u32, u32) asm("Tz__Layout__create");
void Tz__Layout__setNextNum(u32, u32) asm("Tz__Layout__setNextNum");
// Creates a menu layout, loading the sprite and sequence from the lead data file when not given.
void Tz__MenuUtil__CreateLay(u32 layout, u32 a1, u32 spriteNo, u32 sequenceNo, u32 t0, u32 nextNum, u32 x, u32 y, u32 z) asm("Tz__MenuUtil__CreateLay");
void Tz__MenuUtil__CreateLay(u32 layout, u32 a1, u32 spriteNo, u32 sequenceNo, u32 t0, u32 nextNum, u32 x, u32 y, u32 z) {
    if (!x) x = func_0023f948(&lead_data_layfile, spriteNo);
    if (!y) y = func_0023f908(&lead_data_layfile, sequenceNo);
    Tz__Layout__create(layout, a1, x, y, t0, z);
    Tz__Layout__setNextNum(layout, nextNum);
}
}  // namespace n0028d7f0

// 0028d8c0 (from src/anon/batch_w83.cpp)
namespace n0028d8c0 {
void* func_0023f1b0(s32) asm("func_0023f1b0");
void* func_0023c4b8(void*, s32) asm("func_0023c4b8");
u8* func_00236ca8(void*, s32) asm("func_00236ca8");
void dk__Sprite__create(void*, s32, void*, void*, s32, s32) asm("dk__Sprite__create");
// Tz Pause CreateFadeObject
void CreateFadeObject(u8*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void CreateFadeObject(u8* p, s32 id, s32 spriteNo, s32 sequenceNo, s32 sprInfoId, s32 t1, s32 sq_num, s32 t3) {
    void* h = func_0023c4b8(func_0023f1b0(sprInfoId), spriteNo);
    u8* v = func_00236ca8((void*)((SprInfo878*)func_0023f1b0(sprInfoId))->image_freeze, sequenceNo);
    dk__Sprite__create(p, id, h, v, t1, t3);
    ((DkSprite*)p)->sq_num = sq_num;
}
}  // namespace n0028d8c0


// 0028d980 (from src/anon/batch_w80.cpp)
namespace n0028d980 {
// ---- unit 11 (h.cpp)
struct U11_CurObj { u8 pad[24]; u8 sub[184]; u32 f208; u8 pad2[392 - 212]; u32 f392; u8 pad3[405 - 396]; u8 f405; u8 pad4[2]; u8* f408; u8 pad5[428 - 412]; u32 f428; u32 f432; };
struct U11_SprInfo { u8 pad[40]; u32 f40; };
U11_SprInfo* func_0023f1b0(u32) asm("func_0023f1b0");
u32 func_0023c4b8(U11_SprInfo*, u32) asm("func_0023c4b8");
u32 func_00236ca8(u32, u32) asm("func_00236ca8");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void func_00138d60(U11_CurObj*, u32, u32, u32, u32, u32, u32) asm("func_00138d60");
void w80_MenuCursor_Create(U11_CurObj* c, u32 a1, u32 a2, u32 a3, u32 sprA, u32 t1, u32 t2, s32 t3, u32 st) asm("_ZN2Tz10MenuCursor6CreateEz");
// Tz::MenuCursor::Create
void w80_MenuCursor_Create(U11_CurObj* c, u32 a1, u32 spriteNo, u32 sequenceNo, u32 sprA, u32 t1, u32 t2, s32 msgId, u32 st) asm("_ZN2Tz10MenuCursor6CreateEz");
void w80_MenuCursor_Create(U11_CurObj* c, u32 a1, u32 spriteNo, u32 sequenceNo, u32 sprA, u32 t1, u32 t2, s32 msgId, u32 st) {
    u32 x = func_0023c4b8(func_0023f1b0(sprA), spriteNo);
    u32 y = func_00236ca8(func_0023f1b0(sprA)->f40, sequenceNo);
    u32 z = 0;
    if (msgId >= 0) z = YS__MESSAGE__Get(msgId);
    func_00138d60(c, a1, x, y, t1, z, st);
    c->f392 = t2;
    c->f428 = 1;
}
}  // namespace n0028d980


// 0028da70 (from src/anon/batch_w65.cpp)
namespace n0028da70 {
void Sel_SetSequence(u8* p, s32 a) asm("_ZN2Tz6Select11SetSequenceEz");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00138c10(void*, s32) asm("func_00138c10");
// Sets the sprite's animation when it is registered and the animation changed.
void Sel_SetSequence(u8* p, s32 a) {
    if (!dk_obj2d_is_registered(p)) return;
    if (((DkSprite*)p)->anim != a) {
        func_00138c10(p, a);
        ((DkSprite*)p)->sq_num = -1;
    }
}
}  // namespace n0028da70


// 0028dac8 (from src/anon/tiny.cpp)
namespace n0028dac8 {
void func_0028da70(void*) asm("func_0028da70");
void func_0028dac8(BD_VALUE* bd) asm("func_0028dac8");
void func_0028dac8(BD_VALUE* bd) { func_0028da70(bd); }
}  // namespace n0028dac8

// 0028dae0 (from src/anon/auto80_199_queue.cpp)
namespace n0028dae0 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 func_0023f0c0(...) asm("func_0023f0c0");
u32 func_0023f070(...) asm("func_0023f070");
// Menu layout: switches it to state `value` if it is in another state.
void func_0028dae0(u32 self, u32 value) asm("_ZN2Tz8MenuUtil10LayFadeOutEPNS_6LayoutEi");
void func_0028dae0(u32 self, u32 value) {
    if (dk_obj2d_is_registered(self) != 0) {
        u32 cur = func_0023f0c0(self);
        if (cur != value) {
            func_0023f070(self, value, -1);
            return;
        }
    }
}
}  // namespace n0028dae0

// 0028db48 (from src/anon/auto80_199_queue.cpp)
namespace n0028db48 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 func_00239d30(...) asm("func_00239d30");
// Returns 1 when a menu sprite's animation is looping.
u32 Tz__MenuUtil__SprtIsLoop(u32 self) asm("Tz__MenuUtil__SprtIsLoop");
u32 Tz__MenuUtil__SprtIsLoop(u32 self) {
    u32 ret = 0;
    if (self != 0) {
        if (dk_obj2d_is_registered(self) != 0) {
            u32 p = self + 24;
            u32 v = func_00239d30(p, ((Seq878*)p)->cur_number);
            ret = ((v & 0xff) != 0);
        }
    }
    return ret;
}
}  // namespace n0028db48

// 0028dba0 (from src/anon/auto80_199_queue.cpp)
namespace n0028dba0 {
u32 func_0028acc8(...) asm("func_0028acc8");
u32 func_0028ae28(...) asm("func_0028ae28");
// Menu list: returns true if it exists and its sequence is done.
u32 select_is_created_and_seq_done(u32 self) asm("select_is_created_and_seq_done");
u32 select_is_created_and_seq_done(u32 self) {
    u32 ret = 0;
    if (self != 0) {
        if (func_0028acc8(self) != 0) {
            ret = (func_0028ae28(self, 0) != 0);
        }
    }
    return ret;
}
}  // namespace n0028dba0

// 0028dbf8 (from src/anon/batch_w76.cpp)
namespace n0028dbf8 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
u8* func_0023f1b0(void*) asm("func_0023f1b0");
u32 YI__LAYOUT__SearchSequence(u8*, s32, s32) asm("YI__LAYOUT__SearchSequence");
// Returns the layout sequence that maps from the sprite's current sequence through the
// key/value tables, or 0.
u32 Tz__MenuUtil__GetLaySeq(void* a, s16* keys, s16* vals) asm("Tz__MenuUtil__GetLaySeq");
u32 Tz__MenuUtil__GetLaySeq(void* a, s16* keys, s16* vals)
{
    if (!dk_obj2d_is_registered(a)) return 0;
    s32 idx = -1;
    s32 cur = ((SprInfo878*)func_0023f1b0(a))->cur_seq;
    for (s32 i = 0; i < 3; i++) {
        if (cur == keys[i]) { idx = vals[i]; break; }
    }
    if (idx < 0) return 0;
    return YI__LAYOUT__SearchSequence(func_0023f1b0(a), idx, 0);
}
}  // namespace n0028dbf8

// 0028dcc0 (from src/anon/batch_w38.cpp)
namespace n0028dcc0 {
void MenuCursor_AttachSprite(u8*, u32) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
void dk__Obj2D__DoubleSuicideOn(void*) asm("dk__Obj2D__DoubleSuicideOn");
void func_00139660(void*) asm("func_00139660");
void func_00139688(void*) asm("func_00139688");
void dk_sprite_set_parent(void*, s32) asm("dk_sprite_set_parent");
// Attaches a menu cursor sprite to parent sprite `s` and refreshes its position.
void MenuCursor_AttachSprite(u8* p, u32 s) {
    ((DkSprite*)p)->parent = s;
    dk__Obj2D__DoubleSuicideOn(p);
    if (((DkSprite*)p)->parent) {
        ((DkSprite*)p)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(p);
        if (((DkSprite*)p)->parent_seq) dk_sprite_set_parent(p, 0);
    }
    func_00139660(p);
    func_00139688(p);
    dk__Obj2D__DoubleSuicideOn(p);
}
}  // namespace n0028dcc0


// 0028dd28 (from src/anon/auto80_199_queue.cpp)
namespace n0028dd28 {
u32 dk__Obj2D__DoubleSuicideOn(...) asm("dk__Obj2D__DoubleSuicideOn");
void func_00139660(u32) asm("func_00139660");
void func_00139688(u32) asm("func_00139688");
u32 func_0031ac78(...) asm("func_0031ac78");
struct Obj_0028dd28 {
    u8 pad0[396];

u32 field396;

u32 field400;

};
// Sets the sprite's parent sequence (field 400; unlinks it again if the parent goes away), then
// refreshes the sprite.
void func_0028dd28(Obj_0028dd28* self, u32 value) asm("_ZN2Tz8MenuUtil16SetSprtParentSeqEPN2dk6SpriteEPN2YI8SEQUENCEE");
void func_0028dd28(Obj_0028dd28* self, u32 value) {
    self->field400 = value;
    dk__Obj2D__DoubleSuicideOn((u32)self);
    if (self->field400 != 0) {
        self->field396 = 0;
        dk__Obj2D__DoubleSuicideOn((u32)self);
        if (self->field396 != 0) {
            func_0031ac78((u32)self, 0);
        }
    }
    func_00139660((u32)self);
    func_00139688((u32)self);
    dk__Obj2D__DoubleSuicideOn((u32)self);
}
}  // namespace n0028dd28

// 0028dd90 (from src/anon/batch_w26.cpp)
namespace n0028dd90 {
// Returns the text alignment for a value from its last digit (0 left, 1 right, 2 center,
// probably).
s32 Tz__MenuUtil__GetAlignType(s32 x) asm("Tz__MenuUtil__GetAlignType");
s32 Tz__MenuUtil__GetAlignType(s32 x) {  // mod10_classify_012
    s32 r = 0;
    s32 m = x % 10;
    switch (m) {
    case 0: break;
    case 1: r = 2; break;
    case 2: r = 1; break;
    }
    return r;
}
}  // namespace n0028dd90

// 0028ddd8 (from src/tozawa/menu_util.cpp)
namespace Tz {
// Returns 1 if the tens digit of `value` (mod 100) is 1 (a font type check).
u32 MenuUtil::GetFontType(s32 value) {
    s32 t6 = 100;
    s32 t7 = 10;
    s32 v0 = value % t6;
    s32 t6h = v0 % t7;
    v0 = v0 - t6h;
    v0 = v0 ^ 10;
    return (u32)(v0 == 0);
}
}  // namespace Tz

// 0028de08 (from src/anon/batch_w76.cpp)
namespace n0028de08 {
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 YS__MESSAGE__get_line_length(u32) asm("YS__MESSAGE__get_line_length");
s32 func_00105c30(void) asm("func_00105c30");
extern char str_menu_question_mark[] asm("str_menu_question_mark");
u32 YS__MESSAGE__Sprintf(char*, const char*) asm("YS__MESSAGE__Sprintf");
s32 func_00192b30(u32) asm("func_00192b30");
void memcpy(u8*, char*, s32) asm("memcpy");
// Builds the question mark placeholder string ("???") into `buf`, repeated to the length
// of message `id` in Japanese builds or 5 times otherwise. Returns `buf`.
u8* Tz__MenuUtil__MakeQuestionStr(u32 id, u8* buf) asm("Tz__MenuUtil__MakeQuestionStr");
u8* Tz__MenuUtil__MakeQuestionStr(u32 id, u8* buf)
{
    char tmp[32];
    s32 flag = 0;
    u8* p = buf;
    s32 n = YS__MESSAGE__get_line_length(YS__MESSAGE__Get(id));
    if (func_00105c30() == 1 || func_00105c30() == 8) flag = 1;
    if (!flag) n = 5;
    s32 len = func_00192b30(YS__MESSAGE__Sprintf(tmp, str_menu_question_mark));
    for (s32 i = 0; i < n; i++) {
        if (i + 1 >= n) len++;
        memcpy(p, tmp, len);
        p += len;
    }
    return buf;
}
}  // namespace n0028de08

// 0028def0 (from src/anon/batch_w88.cpp)
namespace n0028def0 {
void memcpy(void*, u32, u32) asm("memcpy");
extern char str_menu_question_mark[] asm("str_menu_question_mark");
u8* YS__MESSAGE__Sprintf(u8*, const char*) asm("YS__MESSAGE__Sprintf");
s32 func_00192b30(u8*) asm("func_00192b30");
s32 func_00105c30(void) asm("func_00105c30");
// Fill dst with n copies of a formatted string (5 unless mode 1/8); the last copy keeps its NUL.
u8* Tz__MenuUtil__MakeQuestionStr_2(u8* dst, s32 n) asm("Tz__MenuUtil__MakeQuestionStr_2");
u8* Tz__MenuUtil__MakeQuestionStr_2(u8* dst, s32 n) {
    u8 buf[16];
    u8* q = dst;
    s32 ok = 0;
    s32 len = func_00192b30(YS__MESSAGE__Sprintf(buf, str_menu_question_mark));
    if (func_00105c30() == 1 || func_00105c30() == 8) ok = 1;
    if (!ok) n = 5;
    for (s32 i = 0; i < n; i++) {
        if (i + 1 >= n) len++;
        memcpy(q, (u32)buf, len);
        q += len;
    }
    return dst;
}
}  // namespace n0028def0

// 0028dfd0 (gap: C2 copy of the ctor at 0x28dfe8)
namespace n0028dfd0 {
extern u8 tz_multi_seq_vtable[] asm("tz_multi_seq_vtable");
// Multi-sequence constructor (second copy): clears its fields and sets its vtable.
void func_0028dfd0(u32* p) {
    p[14] = 0;
    p[3] = 0;
    p[0] = (u32)tz_multi_seq_vtable;
}
}  // namespace n0028dfd0

// 0028dfe8 (from src/anon/batch_w2.cpp)
namespace n0028dfe8 {
extern u8 tz_multi_seq_vtable[] asm("tz_multi_seq_vtable");
// Multi-sequence constructor: clears its fields and sets its vtable.
void Tz__MultiSeq__MultiSeq(u32* p) asm("Tz__MultiSeq__MultiSeq");
void Tz__MultiSeq__MultiSeq(u32* p) {  // obj_ctor_36f440
    p[14] = 0;
    p[3] = 0;
    p[0] = (u32)tz_multi_seq_vtable;
}
}  // namespace n0028dfe8

// 0028e000 (from src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0028e000 {
u32 Tz__MultiSeq__DeleteSeqArray(u32, u32, u32, u32) asm("Tz__MultiSeq__DeleteSeqArray");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
extern u8 tz_multi_seq_vtable asm("tz_multi_seq_vtable");
// Multi-sequence menu part destructor: frees its sequence array.
u32 Tz__MultiSeq__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("Tz__MultiSeq__dtor_base");
u32 Tz__MultiSeq__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&tz_multi_seq_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = Tz__MultiSeq__DeleteSeqArray(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n0028e000

// 0028e040 (from src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n0028e040 {
u32 Tz__MultiSeq__DeleteSeqArray(u32, u32, u32, u32) asm("Tz__MultiSeq__DeleteSeqArray");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
extern u8 tz_multi_seq_vtable asm("tz_multi_seq_vtable");
// Multi-sequence menu part destructor: frees its sequence array and resets the vtable to the 2D
// object one; it does not free the object itself.
u32 Tz__MultiSeq__dtor_complete(u32 a0, u32 a1, u32 a2, u32 a3) asm("Tz__MultiSeq__dtor_complete");
u32 Tz__MultiSeq__dtor_complete(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r15 = (u32)&tz_multi_seq_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = Tz__MultiSeq__DeleteSeqArray(r4, r5, r6, r7);
    r15 = (u32)&dk_obj2d_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}
}  // namespace n0028e040

// 0028e080 (from src/anon/auto80_199_queue.cpp)
namespace n0028e080 {
extern u32 dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
u32 fn(...) asm("fn");
void Tz__MultiSeq__DeleteSeqArray(u32) asm("Tz__MultiSeq__DeleteSeqArray");
extern u32 tz_multi_seq_vtable asm("tz_multi_seq_vtable");
typedef void (*Fn_0028e080)(u32, u32);
static inline u32 addr_D_0035f440() {
    return (u32)&tz_multi_seq_vtable;

}
static inline u32 addr_D_00347f98() {
    return (u32)&dk_obj2d_vtable;
}
// Multi-sequence menu part destructor: frees its sequence array and the object.
void Tz__MultiSeq__dtor_delete(u32 self) asm("Tz__MultiSeq__dtor_delete");
void Tz__MultiSeq__dtor_delete(u32 self) {
    *(u32*)self = addr_D_0035f440();
    Tz__MultiSeq__DeleteSeqArray(self);
    *(u32*)self = addr_D_00347f98();
    Obj2DManager* t = (Obj2DManager*)dk_obj2d_heap;
    kn::MemoryAllocator* obj = (kn::MemoryAllocator*)t->allocator;
    Fn_0028e080 fn = (Fn_0028e080)obj->vt->free;
    fn((u32)obj, self);
}
}  // namespace n0028e080

// 0028e0d8 (from src/anon/batch_wcx.cpp)
namespace n0028e0d8 {
void func_001391c8(u8*, u32) asm("func_001391c8");
void func_001391c8(u8*, u32, u32) asm("func_001391c8");
void func_001391c8(u8*, u32, u32) asm("func_001391c8");
void Tz__MultiSeq__create(u8*, s32) asm("Tz__MultiSeq__create");
void multiseq_init(u8*, s32) asm("multiseq_init");
void func_0028e3b8(u8*, s32, u32, u32, s16) asm("func_0028e3b8");
// Creates a multi-sequence sprite list and adds one entry per id in the given list.
void multiseq_create_list(u8* p, u32 a1, u32 a2, u32 a3, s16* list, s32 n, u32 t2) asm("multiseq_create_list");
void multiseq_create_list(u8* p, u32 a1, u32 a2, u32 a3, s16* list, s32 n, u32 t2)
{
    func_001391c8(p, a1, t2);
    Tz__MultiSeq__create(p, n);
    multiseq_init(p, n);
    for (s32 i = 0; i < n; i++) func_0028e3b8(p, i, a2, a3, list[i]);
}
}  // namespace n0028e0d8

// .rodata 0x374448-0x374478: tables of this file that the code reads by address
extern "C" const s32 D_00374444 = 0;
extern "C" const u32 k_light_cur_hermite_keys[8] __attribute__((aligned(4))) = { 0, 0, 0x402ffce3, 0x402ffce3, 0x3f800000, 0x3f800000, 0, 0 };
extern "C" const s32 D_00374468[2] __attribute__((aligned(4))) = { 10, 10 };
extern "C" const char str_menu_question_mark[8] __attribute__((aligned(4))) = "?";

// 0028e190 (from src/anon/batch_w96.cpp)
namespace n0028e190 {
void Tz__MultiSeq__setParent(u8*, u32) asm("Tz__MultiSeq__setParent");
void func_0028ebf0(u8*, u32) asm("func_0028ebf0");
void multiseq_set_seq_field178(u8*, s32, u32) asm("multiseq_set_seq_field178");
struct Ch_w96 {
    u8 pad[344];
    s32 a;
    s32 b;
    u8 c;
    u8 pad2[3];
    f32 d;
    s32 e;
    s32 f;
    f32 g;
    f32 h;
    u8 pad3[4];
};
union ChU_w96 { Ch_w96* p; u32 u; u16 h; };
// Resets the channel table: n channels back to defaults.
void multiseq_init(u8* self, s32 n) asm("multiseq_init");
void multiseq_init(u8* self, s32 n) {
    s32 i;
    ((MultiSeq878*)self)->field_1c = 0;
    ((MultiSeq878*)self)->field_20 = 0;
    ((MultiSeq878*)self)->offset_x = 0;
    ((MultiSeq878*)self)->offset_y = 0;
    ((MultiSeq878*)self)->field_2c = 1.0f;
    Tz__MultiSeq__setParent(self, 0);
    func_0028ebf0(self, 0);
    for (i = 0; i < n; i++) {
        ChU_w96* arr = (ChU_w96*)&((MultiSeq878*)self)->seqs;
        arr->p[i].a = -1;
        arr->p[i].b = -1;
        arr->p[i].c = 0;
        arr->p[i].d = 1.0f;
        arr->p[i].e = 0;
        arr->p[i].f = 0;
        arr->p[i].g = 1.0f;
        arr->p[i].h = 1.0f;
        multiseq_set_seq_field178(self, i, 0);
    }
}
}  // namespace n0028e190

// 0028e2a8 (from src/anon/batch_wcx2.cpp)
namespace n0028e2a8 {
// 128-bit copies (lq/sq) are hand-written asm in the original.
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct HeapE;
void* operator new[](unsigned int, HeapE*) asm("func_001063f0");
struct VA14;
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
HeapE* func_0013a1d8() asm("func_0013a1d8");
void func_00239700_e2a8(void*) asm("func_00239700");
struct T380_0028e2a8 { T380_0028e2a8() { func_00239700_e2a8(this); } ~T380_0028e2a8() {} u8 pad[380]; };
// Creates the entries of a multi-sequence once and stores its count.
void Tz__MultiSeq__create(u8* p, s32 n) asm("Tz__MultiSeq__create");
void Tz__MultiSeq__create(u8* p, s32 n) {
    MultiSeq878* m = (MultiSeq878*)p;
    if (!m->seqs) m->seqs = (Seq878*)new (func_0013a1d8()) T380_0028e2a8[n];
    m->num = n;
}
}  // namespace n0028e2a8

// 0028e350 (from src/anon/batch_w46.cpp)
namespace n0028e350 {
void func_00239870(void*) asm("func_00239870");
// 380-byte element destroyed by func_00239870 (array new/delete with a 4-byte count cookie).
struct Elem28e {
    u8 d[380];
    ~Elem28e() { func_00239870(this); }
};
void operator delete[](void*) asm("func_00106450");
void Tz__MultiSeq__DeleteSeqArray(u8* p, u32, u32, u32) asm("_Z28Tz__MultiSeq__DeleteSeqArrayjjjj");
// ---- 0028e350
void Tz__MultiSeq__DeleteSeqArray(u8* p, u32, u32, u32) asm("_Z28Tz__MultiSeq__DeleteSeqArrayjjjj");
void Tz__MultiSeq__DeleteSeqArray(u8* p, u32, u32, u32) {
    MultiSeq878* m = (MultiSeq878*)p;
    if (m->seqs) {
        delete[] (Elem28e*)m->seqs;
        m->seqs = 0;
    }
}
}  // namespace n0028e350

// 0028e3b8 (from src/anon/auto80_199_queue.cpp)
namespace n0028e3b8 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
struct Obj_0028e3b8 {
    u8 pad0[56];

u32 field56;

};
u32 YI__SEQUENCE__Init(...) asm("YI__SEQUENCE__Init");
void Tz__MultiSeq__setNum(u32, u32, u32, s32) asm("Tz__MultiSeq__setNum");
// Initialises one multi-sequence entry with a sequence and sets its number.
void func_0028e3b8(Obj_0028e3b8* self, u32 idx, u32 a2, u32 a3, u32 num) asm("_ZN2Tz8MultiSeq7InitSqdEiPvPN2YI5IMAGEEi");
void func_0028e3b8(Obj_0028e3b8* self, u32 idx, u32 a2, u32 a3, u32 num) {
    dk_obj2d_is_registered((u32)self);
    YI__SEQUENCE__Init(self->field56 + idx * 380, a2, a3);
    Tz__MultiSeq__setNum((u32)self, idx, num, -1);
}
}  // namespace n0028e3b8

// 0028e438 (from src/anon/batch_w53.cpp)
namespace n0028e438 {
u32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void YI__SEQUENCE__SetNumber(u32, u32) asm("YI__SEQUENCE__SetNumber");
// Sets the number shown by sequence `i` of a multi-sequence sprite (only when it
// changes).
void Tz__MultiSeq__setNum(u8* p, s32 i, u32 v, u32 w) asm("Tz__MultiSeq__setNum");
void Tz__MultiSeq__setNum(u8* p, s32 i, u32 v, u32 w) {
    dk_obj2d_is_registered(p);
    u32 off = i * 380;
    Seq878* e = (Seq878*)(off + (u32)((MultiSeq878*)p)->seqs);
    if (e->number != v) {
        e->number = v;
        YI__SEQUENCE__SetNumber((u32)((MultiSeq878*)p)->seqs + off, v);
    }
    ((Seq878*)(off + (u32)((MultiSeq878*)p)->seqs))->field_15c = w;
    ((Seq878*)(off + (u32)((MultiSeq878*)p)->seqs))->field_160 = 0;
}
}  // namespace n0028e438

// 0028e4c8 (from src/anon/tiny_auto80_solver.cpp)
namespace n0028e4c8 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Returns a value of sequence `a1` in a multi-sequence sprite (field at 344).
u32 entry380_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("entry380_by_index");
u32 entry380_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (380));
    r16 = (u32)(r16 * r15);
    r14 = *(u32*)((u32)r17 + (s32)(56));
    r16 = (u32)(r16 + r14);
    r2 = *(u32*)((u32)r16 + (s32)(344));
    return r2;
}
}  // namespace n0028e4c8

// 0028e510 (from src/anon/tiny_auto80_solver.cpp)
namespace n0028e510 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Sets a value of sequence `a1` in a multi-sequence sprite (field at 348).
u32 entry_ptr_large(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("entry_ptr_large");
u32 entry_ptr_large(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // entry_ptr_large
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17, r18;
    r16 = r5;
    r17 = r4;
    r18 = r6;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (380));
    r16 = (u32)(r16 * r15);
    r14 = *(u32*)((u32)r17 + (s32)(56));
    r16 = (u32)(r16 + r14);
    *(u32*)((u32)r16 + (s32)(348)) = r18;
    return r2;
}
}  // namespace n0028e510

// 0028e560 (from src/anon/batch_w63.cpp)
namespace n0028e560 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void Tz__MultiSeq__setNum(void*, s32, s32, u32) asm("Tz__MultiSeq__setNum");
void Tz__MultiSeq__setMultiNum(void* p, s16* a, s32 n, u32 a3) asm("Tz__MultiSeq__setMultiNum");
void Tz__MultiSeq__setMultiNum(void* p, s16* a, s32 n, u32 a3) {
    dk_obj2d_is_registered(p);
    for (s32 i = 0; i < n; i++) Tz__MultiSeq__setNum(p, i, *a++, a3);
}
}  // namespace n0028e560

// 0028e5e0 (from src/anon/batch_w43.cpp)
namespace n0028e5e0 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void entry_ptr_large(void*, s32, s32) asm("entry_ptr_large");
void Tz__MultiSeq__setMultiNextNum(void* a, s16* l, s32 n) asm("Tz__MultiSeq__setMultiNextNum");
void Tz__MultiSeq__setMultiNextNum(void* a, s16* l, s32 n) {
    dk_obj2d_is_registered(a);
    for (s32 i = 0; i < n; i++) entry_ptr_large(a, i, l[i]);
}
}  // namespace n0028e5e0

// 0028e650 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0028e650 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("dk_obj2d_is_registered");
u32 multiseq_get_field18(u32 a0, u32 a1, u32 a2, u32 a3) asm("multiseq_get_field18");
u32 multiseq_get_field18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = dk_obj2d_is_registered(r4, r5, r6, r7);
    r2 = *(u32*)((u32)r16 + (s32)(24));
    return r2;
}
}  // namespace n0028e650

// 0028e678 (from src/anon/tiny_auto80_solver.cpp)
namespace n0028e678 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Returns the byte at offset 0x160 of sequence `a1` of a multi-sequence sprite.
u32 multiseq_get_seq_byte160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("multiseq_get_seq_byte160");
u32 multiseq_get_seq_byte160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (380));
    r16 = (u32)(r16 * r15);
    r14 = *(u32*)((u32)r17 + (s32)(56));
    r16 = (u32)(r16 + r14);
    return *(u8*)((u32)r16 + (s32)(352));
}
}  // namespace n0028e678

// 0028e6c0 (from src/anon/batch_w26.cpp)
namespace n0028e6c0 {
// set_bit_in_array_b
bool dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 seq_get_loop_mode(void*, s32) asm("_ZN2YI8SEQUENCE11GetLoopModeEi");
extern void (*yi_mcard_cmd_callback)(u32) asm("void");
// Returns the loop mode of one multi-sequence entry.
u8 multiseq_get_seq_loop_mode(u8* o, s32 i) asm("multiseq_get_seq_loop_mode");
u8 multiseq_get_seq_loop_mode(u8* o, s32 i) {
    dk_obj2d_is_registered(o);
    Seq878* s = &((MultiSeq878*)o)->seqs[i];
    return seq_get_loop_mode(s, s->cur_number);
}
}  // namespace n0028e6c0

// 0028e710 (from src/anon/batch_w14.cpp)
namespace n0028e710 {
void dk_obj2d_is_registered(u32) asm("_Z22dk_obj2d_is_registeredjjjj");
void Tz__MultiSeq__setParent(u32 p, u32 a) asm("Tz__MultiSeq__setParent");
void Tz__MultiSeq__setParent(u32 p, u32 a) {
    dk_obj2d_is_registered(p);
    ((MultiSeq878*)p)->parent = a;
}
}  // namespace n0028e710

// 0028e748 (from src/anon/tiny_auto80_solver.cpp)
namespace n0028e748 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Stores a2 in the word at +376 of sequence a1 of a multi-sequence sprite (written even when it is
// not registered); returns whether it is registered.
u32 multiseq_set_seq_field178(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("multiseq_set_seq_field178");
u32 multiseq_set_seq_field178(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17, r18;
    r16 = r5;
    r17 = r4;
    r18 = r6;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (380));
    r16 = (u32)(r16 * r15);
    r14 = *(u32*)((u32)r17 + (s32)(56));
    r16 = (u32)(r16 + r14);
    *(u32*)((u32)r16 + (s32)(376)) = r18;
    return r2;
}
}  // namespace n0028e748

// 0028e798 (from src/anon/tiny_auto80_solver.cpp)
namespace n0028e798 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Returns sequence `a1` of a multi-sequence sprite.
u32 multiseq_get_seq(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("multiseq_get_seq");
u32 multiseq_get_seq(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (380));
    r16 = (u32)(r16 * r15);
    r2 = *(u32*)((u32)r17 + (s32)(56));
    r2 = (u32)(r2 + r16);
    return r2;
}
}  // namespace n0028e798

// 0028e7d8 (from src/anon/tiny_auto80_solver.cpp)
namespace n0028e7d8 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Multi-sequence menu part: stores an x and y position.
u32 multiseq_set_pos(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("multiseq_set_pos");
u32 multiseq_set_pos(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r16 = r4;
    r17 = r6;
    r18 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(u32*)((u32)r16 + (s32)(28)) = r18;
    *(u32*)((u32)r16 + (s32)(32)) = r17;
    return r2;
}
}  // namespace n0028e7d8

// 0028e820 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0028e820 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Copies the base position of a multi-sequence sprite into the output.
u32 multiseq_get_base_pos(u32 a0, u32 a1, u32 a2, u32 a3) asm("multiseq_get_base_pos");
u32 multiseq_get_base_pos(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u, r17 = 0u, r18 = 0u;
    r16 = r4;
    r17 = r5;
    r18 = r6;
    r2 = dk_obj2d_is_registered(r4, r5, r6, r7);
    r15 = *(u32*)((u32)r16 + (s32)(28));
    *(u32*)((u32)r17 + (s32)(0)) = r15;
    r14 = *(u32*)((u32)r16 + (s32)(32));
    *(u32*)((u32)r18 + (s32)(0)) = r14;
    return r2;
}
}  // namespace n0028e820

// 0028e870 (from src/anon/tiny_auto80_solver.cpp)
namespace n0028e870 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Multi-sequence menu part: stores an x and y offset.
u32 Tz__MultiSeq__setOffsetPos(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("Tz__MultiSeq__setOffsetPos");
u32 Tz__MultiSeq__setOffsetPos(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r16 = r4;
    r17 = r6;
    r18 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(u32*)((u32)r16 + (s32)(36)) = r18;
    *(u32*)((u32)r16 + (s32)(40)) = r17;
    return r2;
}
}  // namespace n0028e870

// 0028e8b8 (from src/anon/auto80_199_queue.cpp)
namespace n0028e8b8 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
struct Obj_0028e8b8 {
    u8 pad0[56];

u32 field56;

};
// Multi-sequence menu part: sets two values of item `idx`.
void multiseq_set_item_pair(Obj_0028e8b8* self, u32 idx, u32 v2, u32 v3) asm("multiseq_set_item_pair");
void multiseq_set_item_pair(Obj_0028e8b8* self, u32 idx, u32 v2, u32 v3) {
    dk_obj2d_is_registered((u32)self);
    u32 stride = 380;
    u32 off = idx * stride;
    u32 base = self->field56;
    ((Seq878*)(off + base))->field_168 = v2;
    u32 base2 = self->field56;
    ((Seq878*)(off + base2))->field_16c = v3;
}
}  // namespace n0028e8b8

// 0028e920 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0028e920 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("dk_obj2d_is_registered");
// Copies the offset position of a multi-sequence sprite into the output.
u32 Tz__MultiSeq__getOffsetPos(u32 a0, u32 a1, u32 a2, u32 a3) asm("Tz__MultiSeq__getOffsetPos");
u32 Tz__MultiSeq__getOffsetPos(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u, r17 = 0u, r18 = 0u;
    r16 = r4;
    r17 = r5;
    r18 = r6;
    r2 = dk_obj2d_is_registered(r4, r5, r6, r7);
    r15 = *(u32*)((u32)r16 + (s32)(36));
    *(u32*)((u32)r17 + (s32)(0)) = r15;
    r14 = *(u32*)((u32)r16 + (s32)(40));
    *(u32*)((u32)r18 + (s32)(0)) = r14;
    return r2;
}
}  // namespace n0028e920

// 0028e970 (from src/anon/auto80_199_queue.cpp)
namespace n0028e970 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
struct Obj_0028e970 {
    u8 pad0[28];

u32 field28;

u32 field32;

u32 field36;

u32 field40;

};
// Returns the multi-sequence position with its offset added.
void multiseq_get_pos(Obj_0028e970* self, u32* out1, u32* out2) asm("multiseq_get_pos");
void multiseq_get_pos(Obj_0028e970* self, u32* out1, u32* out2) {
    dk_obj2d_is_registered((u32)self);
    *out1 = self->field28 + self->field36;
    *out2 = self->field32 + self->field40;
}
}  // namespace n0028e970

// 0028e9d0 (from src/anon/auto80_199_queue.cpp)
namespace n0028e9d0 {
u32 func_0023a9c0(...) asm("func_0023a9c0");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
struct Obj_0028e9d0 {
    u8 pad0[56];

u32 field56;

};
void multiseq_get_seq_active_xy(Obj_0028e9d0* self, u32 idx, u32 a2, u32 a3) asm("multiseq_get_seq_active_xy");
void multiseq_get_seq_active_xy(Obj_0028e9d0* self, u32 idx, u32 a2, u32 a3) {
    dk_obj2d_is_registered((u32)self);
    func_0023a9c0(self->field56 + idx * 380, a2, a3);
}
}  // namespace n0028e9d0

// 0028ea30 (from src/anon/auto80_199_queue.cpp)
namespace n0028ea30 {
u32 func_0023a9c0(...) asm("func_0023a9c0");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
struct Obj_0028ea30 {
    u8 pad0[36];

u32 field36;

u32 field40;

u8 pad1[12];

u32 field56;

};
// Gets the x/y position of one multi-sequence entry, offset by the multi-sequence position.
void multiseq_get_seq_active_xy_ofs(Obj_0028ea30* self, u32 idx, u32* outX, u32* outY) asm("multiseq_get_seq_active_xy_ofs");
void multiseq_get_seq_active_xy_ofs(Obj_0028ea30* self, u32 idx, u32* outX, u32* outY) {
    dk_obj2d_is_registered((u32)self);
    func_0023a9c0(self->field56 + idx * 380, (u32)outX, (u32)outY);
    *outX += self->field36;
    *outY += self->field40;
}
}  // namespace n0028ea30

// 0028eab8 (from src/anon/batch_w27.cpp)
namespace n0028eab8 {
u32 func_0023aa18(void*) asm("func_0023aa18");
u32 func_0023aa38(void*) asm("func_0023aa38");
// Copies the x/y position of a sprite sequence into a multi-sequence offset.
void Tz__MultiSeq__setParamXYToOffset(u8* d, u8* s) asm("Tz__MultiSeq__setParamXYToOffset");
void Tz__MultiSeq__setParamXYToOffset(u8* d, u8* s) {
    u8* q = s + 24;
    ((MultiSeq878*)d)->offset_x = func_0023aa18(q);
    ((MultiSeq878*)d)->offset_y = func_0023aa38(q);
}
}  // namespace n0028eab8

// 0028eb00 (from src/anon/tiny_auto80_queue.cpp)
namespace n0028eb00 {
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
void multiseq_set_field2c(void* multiSeqArg, f32 valueArg) asm("multiseq_set_field2c");
void multiseq_set_field2c(void* multiSeqArg, f32 valueArg) {
    u8* multiSeq = (u8*)multiSeqArg;
    f32 value = valueArg;
    dk_obj2d_is_registered(multiSeq);
    ((MultiSeq878*)multiSeq)->field_2c = value;
}
}  // namespace n0028eb00

// 0028eb38 (from src/anon/tiny_auto80_queue.cpp)
namespace n0028eb38 {
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Multi-sequence menu part: sets a float value of sequence `index`.
void multiseq_set_seq_field164(void* multiSeqArg, s32 index, f32 valueArg) asm("multiseq_set_seq_field164");
void multiseq_set_seq_field164(void* multiSeqArg, s32 index, f32 valueArg) {
    u8* multiSeq = (u8*)multiSeqArg;
    s32 seq = index;
    f32 value = valueArg;
    dk_obj2d_is_registered(multiSeq);
    seq = seq * 380;
    seq = seq + (s32)((MultiSeq878*)multiSeq)->seqs;
    ((Seq878*)seq)->field_164 = value;
}
}  // namespace n0028eb38

// 0028eb88 (from src/anon/batch_w39.cpp)
namespace n0028eb88 {
// Word accessed through a union: gcc treats it as aliasing everything, which
// reproduces the reloads / ordering the original shows at these sites.
union Word { f32 f; u32 u; };
// --- 0028eb88
struct I28e { u8 pad[368]; Word x, y; u8 pad2[4]; };
struct S28e { u8 pad[56]; I28e* items; };
void func_00139d78_28e(S28e*, int) asm("dk_obj2d_is_registered");
// Stores the x and y floats of one multi-sequence entry.
void obj_set_floats_pair(S28e* p, int i, f32 a, f32 b) asm("obj_set_floats_pair");
void obj_set_floats_pair(S28e* p, int i, f32 a, f32 b) {
    func_00139d78_28e(p, i);
    p->items[i].x.f = a;
    p->items[i].y.f = b;
}
}  // namespace n0028eb88

// 0028ebf0 (from src/tz/ui_accessors.cpp)
namespace Tz {
void MultiSeq::setExMode(s32 v) { reinterpret_cast<MultiSeqLayout*>(this)->exMode = v; }
}  // namespace Tz

// 0028ebf8 (from src/anon/batch_w1604.cpp)
namespace n0028ebf8 {
struct Ent { u8 p0[276]; s32 f114; u8 p118[68]; s32 f15c; u8 f160; u8 p161[3]; f32 f164; u8 p168[8]; f32 f170; f32 f174; s32 f178; };
struct Obj;
typedef void (*VFn)(Obj*);
struct Obj { VFn* vt; u8 p4[8]; u32 flags; u8 p10[8]; s32 n; u8 p1c[16]; f32 f2c; void* sub; u8 p34[4]; Ent* ents; };
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00239d10(s32) asm("func_00239d10");
void func_00139570(Obj*) asm("func_00139570");
void YI__SEQUENCE__SetScaleY(f32, Ent*) asm("YI__SEQUENCE__SetScaleY");
void YI__SEQUENCE__SetScaleZ(f32, Ent*) asm("YI__SEQUENCE__SetScaleZ");
void YI__SEQUENCE__SetScaleX(f32, Ent*) asm("YI__SEQUENCE__SetScaleX");
void YI__SEQUENCE__Control(Ent*) asm("YI__SEQUENCE__Control");
s32 func_00239d30(Ent*, s32) asm("func_00239d30");
s32 func_00239d10e(Ent*) asm("func_00239d10");
void Tz__MultiSeq__setNum(Obj*, s32, s32, s32) asm("Tz__MultiSeq__setNum");
// Per-frame update of a multi-sequence menu object: runs each sequence and applies its
// X, Y and Z scale.
void Tz__MultiSeq__update(Obj* o) asm("Tz__MultiSeq__update");
void Tz__MultiSeq__update(Obj* o)
{
    if (o->flags & 0x100) return;
    if (o->sub && !dk_obj2d_is_registered(o->sub)) {
        o->vt[5](o);
        return;
    }
    for (s32 i = 0; i < o->n; i++) {
        if (!dk_obj2d_is_registered(o)) return;
        if (o->ents[i].f178 && !func_00239d10(o->ents[i].f178)) {
            if (o->flags & 0x80) func_00139570(o);
            else o->vt[5](o);
            return;
        }
        { Ent* e = &o->ents[i]; YI__SEQUENCE__SetScaleY(e->f170, e); }
        { Ent* e = &o->ents[i]; YI__SEQUENCE__SetScaleZ(e->f174, e); }
        { Ent* e = &o->ents[i]; YI__SEQUENCE__SetScaleX(e->f164 * o->f2c, e); }
        YI__SEQUENCE__Control(&o->ents[i]);
        if (o->ents[i].f160) o->ents[i].f160 = 0;
        if (!(u8)func_00239d30(&o->ents[i], o->ents[i].f114) && !func_00239d10e(&o->ents[i])) {
            if (o->ents[i].f15c != -1) {
                Tz__MultiSeq__setNum(o, i, o->ents[i].f15c, -1);
                YI__SEQUENCE__Control(&o->ents[i]);
                o->ents[i].f160 = 1;
            } else {
                if (o->flags & 0x80) func_00139570(o);
                else o->vt[5](o);
            }
        }
    }
}
}  // namespace n0028ebf8


// 0028edf0 (was gap, written for the unit): Tz::MultiSeq draw pass: positions and colours of each sequence
namespace n0028edf0 {
// gcc's soft-float libcalls bound to the game's copies
asm("dptofp = __truncdfsf2");
struct Seq { u8 p0[280]; f32 r; f32 g; f32 b; u8 p124[36]; s32 x; s32 y; u8 p150[24]; s32 ox; s32 oy; u8 p170[8]; Seq* parent; };
struct Obj { void* vt; u8 p4[8]; u32 flags; u8 p10[8]; s32 n; s32 x; s32 y; s32 ox; s32 oy; u8 p2c[4]; u8* sub; s32 align; Seq* ents; };
s32 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void getSeqActiveXYAddOffset(void*, s32*, s32*) asm("_ZN2dk6Sprite23getSeqActiveXYAddOffsetERiS1_");
void getPos(void*, s32*, s32*) asm("_ZN2dk6Sprite6getPosERiS1_");
s32 GetPlayMode(Seq*) asm("_ZN2YI8SEQUENCE11GetPlayModeEv");
void GetActiveXY(Seq*, s32*, s32*) asm("_ZN2YI8SEQUENCE11GetActiveXYEPiS1_");
u32 GetActiveRGBA(void*) asm("_ZN2YI8SEQUENCE13GetActiveRGBAEv");
void SetRGBA(Seq*, f32, f32, f32, f32) asm("_Z21yi_sequence_set_colorjjjj");
void YI__SEQUENCE__Draw(Seq*) asm("YI__SEQUENCE__Draw");
s32 GetParamEx(Seq*) asm("_ZN2YI8SEQUENCE10GetParamExEv");
// Draws a menu sequence object: works out its position and colour from the play mode,
// active offset and alignment, then draws it.
void func_0028edf0(Obj* o) asm("func_0028edf0");
void func_0028edf0(Obj* o)
{
    s32 ax, ay, bx, by;
    s32 i;
    s32 x, y;
    if (o->sub && !dk_obj2d_is_registered(o->sub)) return;
    if (o->sub) {
        getSeqActiveXYAddOffset(o->sub, &ax, &ay);
        getPos(o->sub, &bx, &by);
        o->x = bx + ax;
        o->y = by + ay;
    }
    x = o->x + o->ox;
    y = o->y + o->oy;
    for (i = 0; i < o->n; i++) {
        s32 px = x;
        s32 py = y;
        if (o->ents[i].parent) {
            if (!GetPlayMode(o->ents[i].parent)) return;
            GetActiveXY(o->ents[i].parent, &ax, &ay);
            Seq* p = o->ents[i].parent;
            bx = p->x;
            px = ax + bx;
            by = p->y;
            py = ay + by;
        }
        if ((o->sub || o->ents[i].parent) && (o->flags & 0x200)) {
            void* q = o->sub;
            if (q) q = (u8*)q + 24; else q = o->ents[i].parent;
            u32 c = GetActiveRGBA(q);
            Seq* e = &o->ents[i];
            f32 r = e->r;
            f32 g = e->g;
            f32 b = e->b;
            f32 a = (f32)(c >> 24) / 128.0;
            if (!(o->flags & 0x400)) {
                r = (f32)(c & 0xff) / 128.0;
                g = (f32)((c & 0xff00) >> 8) / 128.0;
                b = (f32)((c & 0xff0000) >> 16) / 128.0;
            }
            SetRGBA(&o->ents[i], r, g, b, a);
        }
        {
            Seq* e = &o->ents[i];
            e->x = px + e->ox;
            e->y = py + e->oy;
            YI__SEQUENCE__Draw(e);
        }
        s32 d = GetParamEx(&o->ents[i]);
        switch (o->align) {
        case 1: x += d; break;
        case 2: y += d; break;
        case 3: x -= d; break;
        case 4: y -= d; break;
        }
    }
}
}  // namespace n0028edf0
