/*
 * System overview: the Journal treasure page and the start of the battle records page
 *   (Tz::JmTreasure, Tz::JmBattle).
 * What it does in the game: in Jiminy's Journal, lists the treasures of the current world in a grid
 *   (up to 8 per row), moves the cursor over them and scrolls the list; JmBattle (only its init is
 *   here) is the battle records page.
 * Main functions:
 *   Tz__JmTreasure__CreateList/isExistList/LeaveList/isNoneTreasureWorld/CreateCursor/
 *   MoveCurcor/GetCurXMax/AdjustCurPos; Tz__JmBattle__Init.
 * Globals: jm_treasure_work, jm_treasure_list, jiminy_item_image, tz_menu_priority.
 * Connections: the other Journal pages and the treasure flags in the save data.
 * Struct layouts: src/anon/unit_002a40c8_structs.hpp.
 */
// Linked unit 0x002a3ba8-0x002a4e38.
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_002a99c8_structs.hpp"
#include "unit_002a40c8_structs.hpp"

// 002a3ba8: builds the 9-row list objects under jm_treasure_list, the optional header and the 9 x 8 icon grid
// (was whole asm in src/anon/asm_002a3ba8.s)
namespace n002a3ba8 {
u8* func_002766d0(void) asm("func_002766d0");
s32 func_00276c38(s32) asm("func_00276c38");
s32 func_00276c18(void) asm("func_00276c18");
s32 menu_mode_is_7_or_26(void) asm("menu_mode_is_7_or_26");
void memset(void*, s32, s32) asm("memset");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_0023aa18(u8*) asm("func_0023aa18");
s32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00139620(u8*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 YS__MESSAGE__Sprintf(u8*, const void*, ...) asm("YS__MESSAGE__Sprintf");
struct Obj { u8 pad[408]; u8* x198; u8 pad2[8]; u32 x1a4; u8 pad3[4]; s32 x1ac; s32 x1b0; };
extern TzJmTreasureWork* jm_treasure_work asm("jm_treasure_work");
extern u8* jm_treasure_list asm("jm_treasure_list");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_layout asm("jiminy_layout");
extern u32 str_d_slash_d_jm_treasure asm("str_d_slash_d_jm_treasure");
// Builds the Journal treasure list for the current world: one row per treasure
// with its name and found/not-found state.
/*TARGET 002a3ba8*/
void Tz__JmTreasure__CreateList(void) asm("Tz__JmTreasure__CreateList");
void Tz__JmTreasure__CreateList(void)
{
    s32 off = 0;
    s32 i;
    s32 j;
    s32 n;
    u8* seq;
    u32 fl;
    s32 n1;
    u8* o;
    s32 x;
    s32 y;
    s32 cr;
    seq = func_002766d0();
    n = tz_menu_priority;
    {
        o = jm_treasure_list + 0x77c0;
        func_0028d980(o, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, func_00276c38(0), -1, -1, 0);
        func_00139620(o);
        func_0028dcc0(o, seq);
        func_001395f8(o);
        u8* q = seq + 24;
        n1 = n + 1;
        x = func_0023aa18(q);
        y = func_0023aa38(q);
        func_00138c68(o, x, y);
        fl = 0x60000000;
        ((Obj*)o)->x1b0 = 2;
        i = 0;
        ((Obj*)o)->x198 = jm_treasure_list + 0x982c;
        fl |= 8;
        memset(jm_treasure_list + 0x982c, 0, 32);
    }
    for (; i < 9; i++) {
        u8* p = jm_treasure_list + off;
        o = p + 0x7974;
        func_0028d980(o, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 72, -1, -1, 0);
        func_00139620(o);
        func_0028dcc0(o, seq);
        u8* q = p + 0x798c;
        cr = func_0023aa78(q);
        x = func_0023aa18(q);
        s32 h = func_0023aa38(q);
        func_00138c68(o, 0, i * cr);
        ((Obj*)o)->x1ac = 3;
        ((Obj*)o)->x1a4 = fl;
        func_001395f8(o);
        func_00138c10(o, 2);
        s32 k = 0x88c8;
        o = jm_treasure_list + off + k;
        func_0028d980(o, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, -1, 0);
        func_00139620(o);
        func_0028dcc0(o, jm_treasure_list + off + 0x7974);
        func_00138c68(o, x, h);
        u8* f = seq + i * 408 + 0xa998;
        ((Obj*)o)->x1ac = 3;
        ((Obj*)o)->x1a4 = fl;
        func_0028d8c0(f, n1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 2, -1, 0);
        func_0028dcc0(f, jm_treasure_list + off + 0x7974);
        off += 436;
    }
    if (func_00276c18()) {
        u8* p = jm_treasure_list;
        o = p + 0x7458;
        func_0028d980(o, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 60, -1, -1, 0);
        func_00139620(o);
        func_0028dcc0(o, seq);
        u8* q = p + 0x7470;
        func_001395f8(o);
        ((Obj*)o)->x198 = (u8*) YS__MESSAGE__Get(menu_mode_is_7_or_26() ? 0x4a11 : 0x4a13);
        x = func_0023aa18(q);
        y = func_0023aa38(q);
        s32 col = func_00276c38(2);
        o = jm_treasure_list + 0x760c;
        func_0028d980(o, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, col, -1, -1, 0);
        func_00139620(o);
        func_0028dcc0(o, jm_treasure_list + 0x7458);
        func_00138c68(o, x, y);
        func_001395f8(o);
        ((Obj*)o)->x1b0 = 1;
        ((Obj*)o)->x198 = jm_treasure_list + 0x981c;
        memset(jm_treasure_list + 0x981c, 0, 16);
        YS__MESSAGE__Sprintf(jm_treasure_list + 0x981c, &str_d_slash_d_jm_treasure, jm_treasure_work->field_107c, jm_treasure_work->field_1078);
    }
    for (i = 0; i < 9; i++) {
        s32 o2 = i * 0xcc0;
        for (j = 0; j < 8; j++) {
            u8* p = (u8*)(o2 + (u32)jm_treasure_list);
            func_0028d8c0(p, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 74, -1, 0);
            u8* q = p + 24;
            func_00139620(p);
            func_0028dcc0(p, seq);
            cr = func_0023aa78(q);
            x = func_0023aa98(q) * j;
            y = cr * i;
            func_00138c68(p, x, y);
            func_00138c10(p, 2);
            o2 += 0x198;
        }
    }
}
}  // namespace n002a3ba8

// 002a40c8 (was src/anon/batch_w96.cpp)
namespace n002a40c8 {
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
extern u8* jm_treasure_list asm("jm_treasure_list");
/*TARGET 002a40c8*/
// 0028e190: moved to src/anon/unit_0028c878.cpp

// Returns nonzero if any of the screen's widgets is still busy.
s32 Tz__JmTreasure__isExistList(void) asm("Tz__JmTreasure__isExistList");
// 0028e190: moved to src/anon/unit_0028c878.cpp

// Returns nonzero if any of the screen's widgets is still busy.
s32 Tz__JmTreasure__isExistList(void) {
    s32 r;
    s32 i, j;
    if ((r = dk_obj2d_is_registered(jm_treasure_list + 29376)) != 0) return r;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 8; j++) {
            if ((r = dk_obj2d_is_registered(jm_treasure_list + i * 3264 + j * 408)) != 0) return r;
        }
    }
    if ((r = dk_obj2d_is_registered(jm_treasure_list + 29784)) != 0) return r;
    if ((r = dk_obj2d_is_registered(jm_treasure_list + 30220)) != 0) return r;
    if ((r = dk_obj2d_is_registered(jm_treasure_list + 30656)) != 0) return r;
    for (i = 0; i < 9; i++) {
        if ((r = dk_obj2d_is_registered(jm_treasure_list + i * 436 + 31092)) != 0) return r;
        if ((r = dk_obj2d_is_registered(jm_treasure_list + i * 436 + 0x88c8)) != 0) return r;
    }
    return r;
}
}  // namespace n002a40c8

// 002a41f0 (was src/anon/batch_wcx2.cpp)
namespace n002a41f0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
struct ObA51 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    u8 pad[404];
};
struct ObB51 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    u8 pad[432];
};
struct Mgr51 {
    ObA51 grp[9][8];
    ObA51 a;
    ObB51 b, c, d;
    ObB51 e[9];
    ObB51 f[9];
};
extern Mgr51* jm_treasure_list asm("jm_treasure_list");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510__82352(void*) asm("func_00139510");
// Journal treasure page leave: hides the frame, the 9x8 treasure icons, the other frames
// and the 9 world labels.
/*TARGET 002a41f0*/
void Tz__JmTreasure__LeaveList(void) asm("Tz__JmTreasure__LeaveList");
void Tz__JmTreasure__LeaveList(void)
{
    if (dk_obj2d_is_registered(&jm_treasure_list->a)) func_00139510__82352(&jm_treasure_list->a);
    s32 j;
    for (j = 0; j < 9; j++) {
        for (s32 i = 0; i < 8; i++) {
            if (dk_obj2d_is_registered(&jm_treasure_list->grp[j][i])) jm_treasure_list->grp[j][i].v5();
        }
    }
    if (dk_obj2d_is_registered(&jm_treasure_list->b)) func_00139510__82352(&jm_treasure_list->b);
    if (dk_obj2d_is_registered(&jm_treasure_list->c)) func_00139510__82352(&jm_treasure_list->c);
    if (dk_obj2d_is_registered(&jm_treasure_list->d)) func_00139510__82352(&jm_treasure_list->d);
    for (j = 0; j < 9; j++) {
        if (dk_obj2d_is_registered(&jm_treasure_list->e[j])) jm_treasure_list->e[j].v5();
        if (dk_obj2d_is_registered(&jm_treasure_list->f[j])) jm_treasure_list->f[j].v5();
    }
}
}  // namespace n002a41f0

// 002a4380 (was src/anon/misc_2.cpp)
namespace n002a4380 {
// Returns 1 when the Journal world index is 8, probably the world with no treasures.
/*TARGET 002a4380*/
s64 Tz__JmTreasure__isNoneTreasureWorld(s64 param0, s64 param1, s64 param2, s64 param3) asm("_Z35Tz__JmTreasure__isNoneTreasureWorldxxxx");
s64 Tz__JmTreasure__isNoneTreasureWorld(s64 param0, s64 param1, s64 param2, s64 param3) {
    s64 result = 0, arg0 = param0, arg1 = param1, arg2 = param2, arg3 = param3, returnAddr = 0;
    arg0 = (s64)((u64)arg0 ^ 0x0008);
    arg0 = ((u64)arg0 < (u64)((s64)1)) ? 1 : 0;
    result = arg0 + 0;
    return result;
}
}  // namespace n002a4380

// 002a4390 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002a4390 {
u32 YS__TREASURE__TABLE__IsTaken(u32, u32, u32, u32) asm("_Z28YS__TREASURE__TABLE__IsTakenjjjj");
/*TARGET 002a4390*/
// 00290848: moved to src/anon/unit_0028f1e0.cpp


u32 func_002a4390(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002a4390jjjj");
// 00290848: moved to src/anon/unit_0028f1e0.cpp


u32 func_002a4390(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_001a8450)(u32, u32, u32, u32) = YS__TREASURE__TABLE__IsTaken;
    r2 = fp_call4_001a8450(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002a4390

// 002a43b0 (was src/tozawa/jm_treasure.cpp)
namespace n002a43b0 {
u32 func_001a3570(...) asm("func_001a3570");
/*TARGET 002a43b0*/
// Tz::JmTreasure::isEnableNavi (static), plain function bound by asm label
u32 JmTreasure_isEnableNavi(const void* entry) asm("_ZN2Tz10JmTreasure12isEnableNaviEPKN2YS8TREASURE5TABLEE");
u32 JmTreasure_isEnableNavi(const void* entry) {
    u32 r4 = (u32)(((const TreasureEnt*)entry)->item);
    u32 result = func_001a3570(r4);
    result = ((s32)0u < (s32)result);
    return result;
}
}  // namespace n002a43b0

// 002a43d0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002a43d0 {
u32 YS__JIGSAW__is_get(u32, u32, u32, u32) asm("_Z18YS__JIGSAW__is_getjjjj");
/*TARGET 002a43d0*/
u32 jmtreasure_is_jigsaw_get(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24jmtreasure_is_jigsaw_getjjjj");
u32 jmtreasure_is_jigsaw_get(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_001d9d48)(u32, u32, u32, u32) = YS__JIGSAW__is_get;
    r2 = fp_call4_001d9d48(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002a43d0

// 002a43f0 (was src/anon/batch_w21.cpp)
namespace n002a43f0 {
s32 func_00287bc0(void) asm("func_00287bc0");
/*TARGET 002a43f0*/
// 0x00288c20: definition moved into src/anon/unit_00288b00.cpp

s32 menu_mode_is_7_or_26(void) asm("menu_mode_is_7_or_26");
// 0x00288c20: definition moved into src/anon/unit_00288b00.cpp

s32 menu_mode_is_7_or_26(void) {
    s32 v = func_00287bc0();
    s32 r = 0;
    if (v == 7 || v == 26) r = 1;
    return r;
}
}  // namespace n002a43f0

// 002a4430 (was src/anon/tiny_auto80_queue.cpp)
namespace n002a4430 {
u32 menu_mode_is_8_or_33() asm("menu_mode_is_8_or_33");
u32 func_00287bc0(...) asm("func_00287bc0");
/*TARGET 002a4430*/
u32 menu_mode_is_8_or_33() asm("menu_mode_is_8_or_33");
u32 menu_mode_is_8_or_33() {
    u32 v0 = func_00287bc0();
    return (v0 == 8 || v0 == 33) ? 1u : 0u;
}
}  // namespace n002a4430

// 002a4470 (was src/anon/batch_w94.cpp)
namespace n002a4470 {
u8* func_002766d0(void) asm("func_002766d0");
void func_00138c78(u8*, u32*, u32*) asm("func_00138c78");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620(u8*) asm("func_00139620");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void Tz__Jiminy__CreateCursor(s32, u8*) asm("Tz__Jiminy__CreateCursor");
void func_002759e8(u8*) asm("func_002759e8");
s32 Tz__JmTreasure__Cur2WorldId(s32) asm("Tz__JmTreasure__Cur2WorldId");
void func_00138c10(u8*, u32) asm("func_00138c10");
extern TzJmTreasureWork* jm_treasure_work asm("jm_treasure_work");
extern u8* jm_treasure_list asm("jm_treasure_list");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_layout asm("jiminy_layout");
// Journal treasure page: creates the cursor sprite at the selected treasure's position
// and, when that world has no treasures yet, switches it to sequence 66.
/*TARGET 002a4470*/
void Tz__JmTreasure__CreateCursor(void) asm("Tz__JmTreasure__CreateCursor");
void Tz__JmTreasure__CreateCursor(void) {
    u8* x = func_002766d0();
    s32 n = jm_treasure_work->cursor;
    s32 r = n % 8;
    u8* o = jm_treasure_list + (n / 8) * 3264 + r * 408;
    u32 t0, t1;
    func_00138c78(o, &t0, &t1);
    o = jm_treasure_list + 29376;
    func_0028d8c0(o, tz_menu_priority + 1, jiminy_item_seq, jiminy_item_image, jiminy_layout, 65, -1, 0);
    func_00139620(o);
    func_0028dcc0(o, x);
    func_00138c68(o, t0, t1);
    Tz__Jiminy__CreateCursor(0, o);
    func_002759e8(o);
    TzJmTreasureWork* g = jm_treasure_work;
    if (!g->world[Tz__JmTreasure__Cur2WorldId(-1)].flags) func_00138c10(o, 66);
}
}  // namespace n002a4470

// 002a45a0 (was src/anon/auto80_199_queue.cpp)
namespace n002a45a0 {
/*TARGET 002a45a0*/
// 0x002a07f0: definition moved into src/anon/unit_0029f938.cpp

void jmtreasure_leave_cursor(void) asm("_Z23jmtreasure_leave_cursorv");
// 0x002a07f0: definition moved into src/anon/unit_0029f938.cpp

void jmtreasure_leave_cursor(void) {
    u32* s0 = &jm_treasure_list;
    if (dk_obj2d_is_registered(*s0 + 29376) != 0) {
        func_00139510(*s0 + 29376);
    }

    if (Tz__MenuCursor__isExist(0) != 0) {
        record408_alloc_init(0);  // record408_alloc_init
    }

    s0 = &jiminy_light_cur;
    if (func_0028d6e8(*s0) != 0) {
        func_0028d5d0(*s0);
    }
}
}  // namespace n002a45a0

// 002a4620 (was src/anon/batch_w2423_nsa.cpp)
namespace n002a4620 {
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void func_00138c78(u8*, u32*, u32*) asm("func_00138c78");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__JmTreasure__UpdateNewMark(void) asm("Tz__JmTreasure__UpdateNewMark");
s32 Tz__JmTreasure__Cur2WorldId(s32) asm("Tz__JmTreasure__Cur2WorldId");
s32 Tz__JmTreasure__GetCurXMax(s32) asm("Tz__JmTreasure__GetCurXMax");
extern TzJmTreasureWork* jm_treasure_work asm("jm_treasure_work");
extern u8* jm_treasure_list asm("jm_treasure_list");
struct Pad2a { u8 p0[8]; u64 trig; u8 p1[8]; u64 rep; };
// Moves the cursor on the Journal treasure grid from the pad input (with
// repeat), scrolls rows and updates the world and "new" mark shown.
/*TARGET 002a4620*/
void Tz__JmTreasure__MoveCurcor(Pad2a* pad) asm("Tz__JmTreasure__MoveCurcor");
void Tz__JmTreasure__MoveCurcor(Pad2a* pad) {
    s32 sel = jm_treasure_work->cursor;
    s32 top = jm_treasure_work->top_row;
    s32 total = jm_treasure_work->total_rows;
    s32 vis = total;
    s32 col = sel % 8;
    s32 row = sel / 8;
    s32 idx = row + top;
    s32 n = Tz__JmTreasure__GetCurXMax(idx);
    if (vis >= 10) vis = 9;
    if (pad->rep & 0x10) {
        if (row != 0) { row--; goto calc; }
        if (top != 0) { top--; idx = top; goto recount; }
        if (pad->trig & 0x10) { top = total - vis; row = vis - 1; goto calc; }
        goto recount;
    } else if (pad->rep & 0x20) {
        if (row < vis - 1) { row++; goto calc; }
        if (top + 9 < total) { top++; goto calc; }
        if (pad->trig & 0x20) { top = 0; row = 0; idx = 0; }
        goto recount;
    } else if (pad->rep & 0x8000) {
        if (vis < top) { top -= vis; goto calc; }
        if (top != 0) { top = 0; row = 0; idx = 0; goto recount; }
        if (col != 0) { col = 0; goto recount; }
        if (pad->trig & 0x8000) {
            top = total - vis; row = vis - 1; idx = row + top;
            col = Tz__JmTreasure__GetCurXMax(idx) - 1;
        }
        goto recount;
    calc:
        idx = row + top;
    recount:
        n = Tz__JmTreasure__GetCurXMax(idx);
        if (col >= n) col = n - 1;
    } else if (pad->rep & 0x4000) {
        s32 lim = total - vis;
        s32 nt = top + vis;
        if (nt < lim) { top = nt; goto calc2; }
        if (top < lim) { top = lim; row = vis - 1; goto calc2; }
        if (col < n - 1) { top = lim; col = n - 1; goto calc2; }
        if (pad->trig & 0x4000) { top = 0; row = 0; col = 0; idx = 0; }
        goto recount2;
    calc2:
        idx = row + top;
    recount2:
        n = Tz__JmTreasure__GetCurXMax(idx);
        if (col >= n) col = n - 1;
    }
    if (pad->rep & 0x40) col = col == 0 ? n - 1 : col - 1;
    else if (pad->rep & 0x80) col = col < n - 1 ? col + 1 : 0;
    sel = row * 8 + col;
    if (top != jm_treasure_work->top_row || sel != jm_treasure_work->cursor) {
        func_00242618(1, 1);
        u8* o = jm_treasure_list + row * 3264 + col * 408;
        u32 t0, t1;
        func_00138c78(o, &t0, &t1);
        o = jm_treasure_list + 29376;
        func_00138c68(o, t0, t1);
        s32 k = Tz__JmTreasure__Cur2WorldId(idx);
        if (!jm_treasure_work->world[k].flags && ((DkSprite*)o)->anim != 66) func_00138c10(o, 66);
        else if (jm_treasure_work->world[k].flags && ((DkSprite*)o)->anim == 66) func_00138c10(o, 65);
        jm_treasure_work->top_row = top;
        jm_treasure_work->cursor = sel;
        Tz__JmTreasure__UpdateNewMark();
    }
}
}  // namespace n002a4620

// 002a4990 (was src/anon/batch_w45.cpp)
namespace n002a4990 {
extern TzJmTreasureWork* jm_treasure_work asm("jm_treasure_work");
/*TARGET 002a4990*/
// 00292a90: moved to src/anon/unit_00292998.cpp

s32 Tz__JmTreasure__Cur2WorldId(s32 a0) asm("Tz__JmTreasure__Cur2WorldId");
// 00292a90: moved to src/anon/unit_00292998.cpp

s32 Tz__JmTreasure__Cur2WorldId(s32 row) {
    if (row < 0) row = jm_treasure_work->top_row + jm_treasure_work->cursor / 8;
    s32 sum = 0;
    s32 i;
    for (i = 0; i < 15; i++) {
        u8 c = jm_treasure_work->world[i].rows;
        if (c) {
            sum += c;
            if (row < sum) break;
        }
    }
    return i;
}
}  // namespace n002a4990

// 002a4a00 (was src/anon/batch_w89.cpp)
namespace n002a4a00 {
extern TzJmTreasureWork* jm_treasure_work asm("jm_treasure_work");
s32 Tz__JmTreasure__Cur2WorldId(s32) asm("Tz__JmTreasure__Cur2WorldId");
// Returns how many columns the current Journal treasure row has (8, or fewer on the last
// row of a world).
/*TARGET 002a4a00*/
s32 Tz__JmTreasure__GetCurXMax(s32 i) asm("Tz__JmTreasure__GetCurXMax");
s32 Tz__JmTreasure__GetCurXMax(s32 i) {
    if (i < 0) i = jm_treasure_work->top_row + jm_treasure_work->cursor / 8;
    s32 n = Tz__JmTreasure__Cur2WorldId(i);
    s32 sum = 0;
    for (s32 j = 0; j < n; j++) sum += jm_treasure_work->world[j].rows;
    TzJmTreasureWorld* e = (TzJmTreasureWorld*)((u32)n * 8 + (u32)jm_treasure_work + 4096);
    s32 r = 8;
    if (!(i - sum < e->rows - 1)) {
        u8 b = e->flags;
        r = b & 7;
        if (!r) r = b ? 8 : 1;
    }
    return r;
}
}  // namespace n002a4a00

// 002a4ad8 (was src/anon/batch_wcx.cpp)
namespace n002a4ad8 {
extern TzJmTreasureWork* jm_treasure_work asm("jm_treasure_work");
s32 Tz__JmTreasure__Cur2WorldId(u8*) asm("Tz__JmTreasure__Cur2WorldId");
// Journal treasure page: turns cursor index `a` (the current cursor when < 0) into the
// position within its world's list, by subtracting the rows of the worlds before it.
/*TARGET 002a4ad8*/
s32 jm_treasure_cursor_to_world_pos(s32 a) asm("jm_treasure_cursor_to_world_pos");
s32 jm_treasure_cursor_to_world_pos(s32 a)
{
    if (a < 0) a = jm_treasure_work->cursor;
    s32 n = Tz__JmTreasure__Cur2WorldId((u8*)jm_treasure_work->top_row + a / 8);
    s32 sum = 0;
    if (n > 0) {
        u8* q = &jm_treasure_work->world[0].rows;
        do {
            sum += *q;
            n--;
            // R5900 short-loop padding

            q += 8;
        } while (n);
    }
    return a - (sum - jm_treasure_work->top_row) * 8;
}
}  // namespace n002a4ad8

// 002a4b78 (was src/anon/batch_w76.cpp)
namespace n002a4b78 {
s32 func_00287bc0(void) asm("func_00287bc0");
// 0x00296da8: definition moved into src/anon/unit_00295d28.cpp
union GP { TzJmTreasureWork* p; s32 i; };
extern GP jm_treasure_work asm("jm_treasure_work");
s8* func_00276568(void) asm("func_00276568");
// Jiminy's Journal treasure page: sets the list scroll row and cursor so the current
// world's first row is shown (reset to the top in some menu modes).
/*TARGET 002a4b78*/
void Tz__JmTreasure__AdjustCurPos(void) asm("Tz__JmTreasure__AdjustCurPos");
void Tz__JmTreasure__AdjustCurPos(void)
{
    s32 m = func_00287bc0();
    if (m == 26 || m == 34 || m == 33) {
        jm_treasure_work.p->top_row = 0;
        jm_treasure_work.p->cursor = 0;
        return;
    }
    s32 lim = jm_treasure_work.p->total_rows;
    if (lim >= 10) lim = 9;
    s32 n = *func_00276568();
    s32 sum = 0;
    for (s32 i = 0; i < n; i++) sum += jm_treasure_work.p->world[i].rows;
    s32 d = jm_treasure_work.p->total_rows - lim;
    if (d >= sum) {
        jm_treasure_work.p->top_row = sum;
        jm_treasure_work.p->cursor = 0;
    } else {
        jm_treasure_work.p->top_row = d;
        jm_treasure_work.p->cursor = (sum - jm_treasure_work.p->top_row) * 8;
    }
}
}  // namespace n002a4b78

// 002a4c68 (was src/anon/batch_w3689.cpp)
namespace n002a4c68 {
s32 func_00103570() asm("func_00103570");
void* func_001063c0(s32, s32) asm("func_001063c0");
void memset(void*, s32, s32) asm("memset");
void func_00239700(void*) asm("func_00239700");
struct Heap2a4c;
struct Heap2a4cVt { void* (*alloc)(Heap2a4c*, s32, s32); };
struct Heap2a4c { Heap2a4cVt* vt; };
struct Sys2a4c { u8 pad[20]; Heap2a4c* heap; };
extern Sys2a4c* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern void* jm_battle_work asm("jm_battle_work");
extern void* D_0035f5f0 asm("D_0035f5f0");
struct Obj2a4c {
    void* vt; s32 f4, f8, f12; u8 pad[8]; u8 m24[384]; s32 f408; u8 pad2[24];
};
/*TARGET 002a4c68*/
void Tz__JmBattle__Init(void) asm("Tz__JmBattle__Init");
// Allocates a 192-byte buffer, then a counted array of 10 objects. This is g++'s own
// `new (heap) T[10]` (count cookie, n = 9 .. -1 loop) with an inlined constructor:
// base vtable, member init, derived vtable. The chained `jm_battle_work = p = ...` fixes
// sched1's slots so the loop bound -1 gets s4 and the array pointer s5, as in the original.
void Tz__JmBattle__Init(void) {
    s32 n;
    Obj2a4c* q;
    void* p;
    jm_battle_work = p = func_001063c0(192, func_00103570());
    memset(p, 0, 192);
    Heap2a4c* h = dk_obj2d_heap->heap;
    s32* c = (s32*)h->vt->alloc(h, 4364, 0);
    c[0] = 10;
    Obj2a4c* a = (Obj2a4c*)(c + 1);
    n = 9;
    q = a;
    while (n != -1) {
        q->f12 = 0;
        q->vt = dk_sprite_vtable;
        func_00239700(q->m24);
        q->vt = dk_sprite_message_vtable;
        q->f408 = 0;
        n--;
        q++;
    }
    D_0035f5f0 = a;
}
}  // namespace n002a4c68

// 002a4d48 (was src/anon/batch_w1592.cpp)
namespace n002a4d48 {
struct Heap { void (**vt)(Heap*, void*); };
struct HeapHolder { u8 pad[20]; Heap* heap; };
extern "C" HeapHolder* dk_obj2d_heap;
struct El {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~El();
    u8 pad[432];
    static void operator delete[](void* p) { dk_obj2d_heap->heap->vt[1](dk_obj2d_heap->heap, p); }
};
extern void* jm_battle_work asm("jm_battle_work");
extern El* D_0035f5f0 asm("D_0035f5f0");
void func_00106420(void*) asm("func_00106420");
/*TARGET 002a4d48*/
void Tz__JmBattle__Exit(void) asm("Tz__JmBattle__Exit");
void Tz__JmBattle__Exit(void) {
    if (jm_battle_work) { func_00106420(jm_battle_work); jm_battle_work = 0; }
    if (D_0035f5f0) { delete[] D_0035f5f0; D_0035f5f0 = 0; }
}
}  // namespace n002a4d48

// 002a4df0 (was src/anon/misc_2.cpp)
namespace n002a4df0 {
/*TARGET 002a4df0*/
void Tz__JmBattle__FadeOutAll(void* self) asm("_Z24Tz__JmBattle__FadeOutAllPv");
void Tz__JmBattle__FadeOutAll(void* self) {}
}  // namespace n002a4df0

// 002a4df8 (was src/tozawa/jm_battle.cpp)
namespace n002a4df8 {
void func_00274ac8() asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
s32 MenuBase_GetMode() asm("_ZN2Tz8MenuBase7GetModeEv");
void JmBattle_LeaveAllInner() asm("_ZN2Tz8JmBattle13LeaveAllInnerEv");
/*TARGET 002a4df8*/
// Tz::JmBattle::LeaveAll (static), plain function bound by asm label
void JmBattle_LeaveAll() asm("_ZN2Tz8JmBattle8LeaveAllEv");
void JmBattle_LeaveAll() {
    if ((u32)(MenuBase_GetMode() - 37u) < 2u) {
        JmBattle_LeaveAllInner();
        func_00274ac8();
    }
}
}  // namespace n002a4df8

