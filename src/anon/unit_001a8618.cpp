/*
 * System overview: treasure chests (YS::TREASURE_BOX) and the party member list (YS::MEMBER).
 * What it does in the game: a chest looks up its treasure table entry for the current area, knows
 *   whether it was already opened and marks it opened; the member code reads the party members packed
 *   in the save data, finds, swaps and moves members in the party order, tells whether a member is
 *   fixed (cannot be swapped out) and maps body parts to member part groups.
 * Main functions: YS::TREASURE_BOX constructors, set_opened, _OVR_initialize; YS::MEMBER::MEMBER,
 *   find_index, swap, is_fix, PartToMemberPart, MEMBER_is_exist, party_move_member_to_last,
 *   YS::MEMBER::TABLE::InitArea.
 * Globals: area_current, sys_memt, sys_memt_part2 (the member tables).
 * Connections: the save data and the standard object base.
 */
// Linked unit 0x1a85b8-0x1a9110 (YS file 0x1a8618-0x1abad8, part).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "../yasui/libys/obj_obj.h"

// YS::TREASURE_BOX (derives from YS::STDOBJ; only the fields its constructor sets).
struct YsTreasureBox : YsObj {
    u8 pad_0x9b4[0x40];
    u8 has_camera;          // 0x9f4 YS__STDOBJ__get_camera_data found camera data
    u8 pad_0x9f5[3];
    u32 field_9f8;          // 0x9f8
};
YS_OBJ_CHECK(YsTreasureBox, has_camera, 0x9f4);
YS_OBJ_CHECK(YsTreasureBox, field_9f8, 0x9f8);

#ifndef QCOPY
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#endif

// 001a85b8: C2 constructor copy (same body as the C1 at 0x1a8618)
namespace n001a85b8 {
// Treasure box constructor: builds the standard object and sets the treasure box vtable.
void func_001a85b8(u32 treasureBox, u32 a1, u32 a2) asm("func_001a85b8");
void func_001a85b8(u32 treasureBox, u32 a1, u32 a2) {
    YS__STDOBJ__STDOBJ_base(treasureBox, a1, 8, a2);
    *(u32*)treasureBox = (u32)&ys_treasure_box_vtable;
    u32 ok = YS__STDOBJ__get_camera_data(treasureBox, D_003509b0);
    ((YsTreasureBox*)treasureBox)->has_camera = (ok != 0);
    ((YsTreasureBox*)treasureBox)->field_9f8 = 0;
    ((YsTreasureBox*)treasureBox)->flags_588 |= 0x200;
}
} // n001a85b8

// 001a8618 (from src/anon/auto80_199_queue.cpp)
namespace n001a8618 {
// Treasure box constructor: builds the standard object and sets the treasure box vtable.
void YS__TREASURE_BOX__TREASURE_BOX(u32 treasureBox, u32 a1, u32 a2) asm("YS__TREASURE_BOX__TREASURE_BOX");
void YS__TREASURE_BOX__TREASURE_BOX(u32 treasureBox, u32 a1, u32 a2) {
    YS__STDOBJ__STDOBJ_base(treasureBox, a1, 8, a2);
    *(u32*)treasureBox = (u32)&ys_treasure_box_vtable;
    u32 ok = YS__STDOBJ__get_camera_data(treasureBox, D_003509b0);
    ((YsTreasureBox*)treasureBox)->has_camera = (ok != 0);
    ((YsTreasureBox*)treasureBox)->field_9f8 = 0;
    ((YsTreasureBox*)treasureBox)->flags_588 |= 0x200;
}
} // n001a8618

// 001a8678 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n001a8678 {
u32 pair_flag_table_set_off(u32, u32, u32, u32) asm("pair_flag_table_set_off");
// Marks a treasure box as opened (clears its unopened flag and sets the opened bit).
u32 YS__TREASURE_BOX__set_opened(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__TREASURE_BOX__set_opened");
u32 YS__TREASURE_BOX__set_opened(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r5 = (u32)((s32)0u + (32));
    r6 = (u32)((s32)0u + (-1));
    r16 = r4;
    r4 = (u32)((s32)r4 + (1044));
    r2 = pair_flag_table_set_off(r4, r5, r6, r7);
    r15 = *(u32*)((u32)r16 + (s32)(264));
    r15 = (u32)(r15 | 0x0020u);
    *(u32*)((u32)r16 + (s32)(264)) = r15;
    return r2;
}
} // n001a8678

// 001a86b8 (from src/anon/batch_w78.cpp)
namespace n001a86b8 {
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
extern u8 area_current[] asm("area_current");
void YS__STDOBJ___OVR_initialize(u8*) asm("YS__STDOBJ___OVR_initialize");
u32 func_0016c008(u8*, s32) asm("func_0016c008");
u8* YS__TREASURE__TABLE__Get(u8, u8, u32) asm("YS__TREASURE__TABLE__Get");
s32 YS__TREASURE__TABLE__IsTaken(u8*) asm("YS__TREASURE__TABLE__IsTaken");
void YS__MOTION__start_2(u8*, s32, f32, f32) asm("YS__MOTION__start_2");
void YS__TREASURE_BOX__set_opened(u8*) asm("YS__TREASURE_BOX__set_opened");
// Treasure chest set-up: finds its treasure table entry for the current area and its
// index; plays the closed motion (151), or the open motion (152) and marks it opened if
// already taken.
void YS__TREASURE_BOX___OVR_initialize(u8* o) asm("YS__TREASURE_BOX___OVR_initialize");
void YS__TREASURE_BOX___OVR_initialize(u8* o) {
    YS__STDOBJ___OVR_initialize(o);
    u8* d = area_current;
    u32 v = func_0016c008(o, 1);
    u8* r = YS__TREASURE__TABLE__Get(d[0], d[1], v);
    *(u8**)(o + 2552) = r;
    if (!r) {
        YS__MOTION__start_2(o + 320, 151, 0.0f, 0.0f);
        return;
    }
    if (YS__TREASURE__TABLE__IsTaken(r)) {
        YS__MOTION__start_2(o + 320, 152, 0.0f, 0.0f);
        YS__TREASURE_BOX__set_opened(o);
    } else {
        YS__MOTION__start_2(o + 320, 151, 0.0f, 0.0f);
    }
}
} // n001a86b8

// 001a8778 (from src/anon/batch_w1569.cpp)
namespace n001a8778 {
struct Ob1a8778 {
    u8 pad0[320];
    u8 sub[2548 - 320];
    u8 flag;
    u8 pad1[3];
    s32 p;
};
extern char D_0036d610[] asm("D_0036d610");
void YS__MOTION__start_2(void*, s32, f32, f32) asm("YS__MOTION__start_2");
void YS__MOTION__capture(void*, Ob1a8778*, s32, f32) asm("YS__MOTION__capture");
void func_0017f5e0(void*, s32, s32, f32, f32) asm("func_0017f5e0");
void wt_1c0d38(Ob1a8778*, Ob1a8778*, u32, u32) asm("_Z15YS__OBJ__attachjjjj");
void wt_1987a8(Ob1a8778*, char*, Ob1a8778*) asm("_Z24YS__STDOBJ__start_camerajjjj");
s32 YS__TREASURE__TABLE__Get(s32, s32, s32) asm("YS__TREASURE__TABLE__Get");
void func_001a8418(s32) asm("func_001a8418");
void YS__TREASURE_BOX__set_opened(Ob1a8778*) asm("YS__TREASURE_BOX__set_opened");
void YS__TREASURE__ShowInfo(void) asm("YS__TREASURE__ShowInfo");
// Opens a treasure chest: plays the open motion on the chest and the player (quick or
// full), gives the contents (or the default treasure) and marks it opened; shows the
// info for the full version.
void YS__TREASURE_BOX__open(Ob1a8778* a, Ob1a8778* b) asm("YS__TREASURE_BOX__open");
void YS__TREASURE_BOX__open(Ob1a8778* a, Ob1a8778* b) {
    if (a->flag) {
        YS__MOTION__start_2(a->sub, 153, 0.0f, 0.0f);
        YS__MOTION__capture(a->sub, b, 252, 0.0f);
        func_0017f5e0(b->sub, 0, 0, 0.0f, 0.0f);
        wt_1c0d38(b, a, 16386, 1);
        wt_1987a8(a, D_0036d610, a);
    } else {
        YS__MOTION__start_2(a->sub, 153, 8.0f, 0.0f);
        YS__MOTION__capture(a->sub, b, 252, 8.0f);
        func_0017f5e0(b->sub, 0, 0, 0.0f, 0.0f);
    }
    if (a->p) {
        func_001a8418(a->p);
        YS__TREASURE_BOX__set_opened(a);
    } else {
        func_001a8418(YS__TREASURE__TABLE__Get(8, 0, 0));
        func_0017f5e0(a->sub, 151, 0, 0.0f, 0.0f);
    }
    if (!a->flag) YS__TREASURE__ShowInfo();
}
} // n001a8778

// 001a8908 (from src/anon/tiny_auto80_solver.cpp)
namespace n001a8908 {
void sys_table_set_memt(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("sys_table_set_memt");
extern u8 sys_memt asm("sys_memt");
extern u8 sys_memt_part2 asm("sys_memt_part2");
// Sets the system memory table pointers from a table header.
void sys_table_set_memt(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    *(u32*)((u32)&sys_memt) = r4;
    r15 = *(u32*)((u32)r4 + (s32)(4));
    r14 = (u32)((s32)0u + (52));
    r15 = (u32)(r15 * r14);
    r4 = (u32)(r4 + r15);
    r4 = (u32)((s32)r4 + (8));
    *(u32*)((u32)&sys_memt_part2) = r4;
}
} // n001a8908

// 001a8930 (from src/anon/batch_w85.cpp)
namespace n001a8930 {
s32 func_00181500(u32) asm("func_00181500");
u8* YS__AREAINFO__Get(u32, u32) asm("YS__AREAINFO__Get");
struct Cond1a8 { u16 id, need, without; u8 lv; };
// Returns 1 when a party member table entry applies to the area (id, required and
// blocking story flags, level).
s32 YS__MEMBER__TABLE__InitArea(Cond1a8* c, u32 id, u32 a2) asm("YS__MEMBER__TABLE__InitArea");
s32 YS__MEMBER__TABLE__InitArea(Cond1a8* c, u32 id, u32 a2) {
    s32 r = 0;
    if (c->id == 0 || c->id == id) {
        if (c->need == 0 || func_00181500(c->need)) {
            if (c->without == 0 || !func_00181500(c->without)) {
                if (c->lv == 0 || YS__AREAINFO__Get(a2, id)[52] == c->lv - 1) r = 1;
            }
        }
    }
    return r;
}
} // n001a8930

// 001a89f0 (from src/anon/batch_w442.cpp)
namespace n001a89f0 {
struct E1a8 { u32 w0, w4; s32 w8; s32 w12; u16 h[18]; };
struct T1a8 { u32 w0; s32 n; E1a8 e[1]; };
struct G1a8 { u8 pad[16]; u16 h[18]; };
extern T1a8* sys_memt asm("sys_memt");
extern G1a8 D_01c6cc10 asm("D_01c6cc10");
extern u8 area_current[] asm("area_current");
s32 YS__MEMBER__TABLE__InitArea(E1a8*, u8, u8) asm("YS__MEMBER__TABLE__InitArea");
void YS__CACHE_BUFF__SetPlayerBlockSize(s32, s32) asm("YS__CACHE_BUFF__SetPlayerBlockSize");
// Member table area set-up: clears the 18 member slots, then for each table entry
// matching the current world and area copies its member ids and player block sizes, and
// sets the cache's player block size.
void YS__MEMBER__TABLE__InitArea_2(void) asm("YS__MEMBER__TABLE__InitArea_2");
void YS__MEMBER__TABLE__InitArea_2(void) {
    u8* p = area_current;
    s32 a = 0, b = 0;
    u8 k0 = p[0];
    s32 i;
    E1a8* e;
    for (i = 0; i < 18; i++) D_01c6cc10.h[i] = 0;
    e = sys_memt->e;
    for (i = 0; i < sys_memt->n; i++, e++) {
        if (YS__MEMBER__TABLE__InitArea(e, k0, p[1])) {
            s32 j;
            if (e->w8 > 0) a = e->w8;
            if (e->w12 > 0) b = e->w12;
            for (j = 0; j < 18; j++) {
                if (e->h[j] != 0) D_01c6cc10.h[j] = e->h[j];
            }
        }
    }
    YS__CACHE_BUFF__SetPlayerBlockSize(a, b);
}
} // n001a89f0

// 001a8b28 (from src/anon/tiny.cpp)
namespace n001a8b28 {
extern u32 D_01c6cc10 asm("D_01c6cc10");
u32 get_data_1c7cc10(u32 a0, u32 a1, u32 a2, u32 a3) asm("get_data_1c7cc10");
u32 get_data_1c7cc10(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&D_01c6cc10;
}
} // n001a8b28

// 001a8b38 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n001a8b38 {
u32 get_data_1c7cc10(u32, u32, u32, u32) asm("get_data_1c7cc10");
// Returns entry `a0` of a 16-bit table in the system data.
u32 sysdata_get_u16_entry(u32 a0, u32 a1, u32 a2, u32 a3) asm("sysdata_get_u16_entry");
u32 sysdata_get_u16_entry(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = get_data_1c7cc10(r4, r5, r6, r7);
    r16 = (u32)(r16 << 1);
    r16 = (u32)(r16 + r2);
    r2 = (u32)(*(u16*)((u32)r16 + (s32)(16)));
    return r2;
}
} // n001a8b38

// 001a8b68 (from src/anon/tiny_auto80_queue.cpp)
namespace n001a8b68 {
u32 sysdata_get_u16_entry(...) asm("sysdata_get_u16_entry");
u32 func_0016e920(...) asm("func_0016e920");
// Returns a value from the current entry's data (probably its id), or 0 when there is
// none.
u32 func_001a8b68(u32 a0) asm("func_001a8b68");
u32 func_001a8b68(u32 a0) {
    u32 r4 = a0, r2, r15;
    r2 = ((u32(*)())sysdata_get_u16_entry)();
    r4 = r2;
    r15 = 0u;
    if (r2 != 0u) {
        r2 = ((u32(*)(u32))func_0016e920)(r4);
        r15 = (u32)(*(u16*)((u32)r2 + (s32)(76)));
    }
    r2 = r15;
    return r2;
}
} // n001a8b68

// 001a8ba0 (gap: twin of 0x001a8bb8)
namespace n001a8ba0 {
// Resets a 4-byte record: byte 0 to 0 and bytes 1-3 to 18 (18 looks like the empty-slot value).
void func_001a8ba0(u8* p) asm("func_001a8ba0");
void func_001a8ba0(u8* p) {
    p[0] = 0;
    p[1] = 18;
    p[2] = 18;
    p[3] = 18;
}
} // n001a8ba0

// 001a8bb8 (from src/anon/batch_w3.cpp)
namespace n001a8bb8 {
// Party member list constructor: Sora in slot 0, the other slots empty (18).
void YS__MEMBER__MEMBER(u8* p) asm("YS__MEMBER__MEMBER");
void YS__MEMBER__MEMBER(u8* p) {
    p[0] = 0;
    p[1] = 18;
    p[2] = 18;
    p[3] = 18;
}
} // n001a8bb8

// 001a8bd0 (from src/yasui/libys/member.cpp, YS::MEMBER::Get)
namespace n001a8bd0 {
extern u8 area_current asm("area_current");
extern u8 ys_member_table asm("ys_member_table");
// Returns the party member table entry for an index (the current area's entry if the index is negative).
u32 MEMBER_Get(s32 index) asm("_ZN2YS6MEMBER3GetEi");
u32 MEMBER_Get(s32 index) {
    if (index < 0) {
        index = (s32)(u32)area_current;
    }
    return (u32)((u32)index << 2) + (u32)&ys_member_table;
}
} // n001a8bd0

// 001a8bf8 (from src/anon/batch_w5.cpp)
namespace n001a8bf8 {
u8 get_bits5_at(u8* p, s32 i) asm("get_bits5_at");
u8 get_bits5_at(u8* p, s32 i) {
    return p[i] & 0x1f;
}
} // n001a8bf8

// 001a8c10 (from src/anon/tiny_auto80_queue.cpp)
namespace n001a8c10 {
u32 func_0016e920(...) asm("func_0016e920");
u32 get_data_1c7cc10(...) asm("get_data_1c7cc10");
u32 get_bits5_at(...) asm("get_bits5_at");
// Looks up a 16-bit value (offset 76) from the object entry of the current item, unless
// the current slot type is 18, in which case it returns 0. Probably the model or file id
// of the equipped item.
u32 func_001a8c10(u32 a0) asm("func_001a8c10");
u32 func_001a8c10(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r2 = ((u32(*)())get_bits5_at)();
    r16 = r2;
    r15 = (u32)((s32)0u + (18));
    r2 = 0u;
    if (r16 != r15) {
        r2 = ((u32(*)())get_data_1c7cc10)();
        r15 = (u32)(r16 << 1);
        r15 = (u32)(r15 + r2);
        r4 = (u32)(*(u16*)((u32)r15 + (s32)(16)));
        r2 = ((u32(*)(u32))func_0016e920)(r4);
        r2 = (u32)(*(u16*)((u32)r2 + (s32)(76)));
    }
    return r2;
}
} // n001a8c10

// 001a8c60 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001a8c60 {
// Stores a byte at base plus offset with bits 5 and 6 cleared.
void masked_byte_store(u32 a0, u32 a1, u32 a2, u32 a3) asm("masked_byte_store");
void masked_byte_store(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15;
    r15 = (u32)((s32)0u + (-97));
    r4 = (u32)(r4 + r5);
    r6 = (u32)(r6 & r15);
    *(u8*)((u32)r4 + (s32)(0)) = (u8)r6;
}
} // n001a8c60

// 001a8c78 (from src/anon/batch_w34.cpp)
namespace n001a8c78 {
s32 YS__SACRIFICE__IsSacrifice(u32) asm("YS__SACRIFICE__IsSacrifice");
// Returns whether a party slot is fixed (slot 0, locked, or its member is sent away).
s32 YS__MEMBER__is_fix(u8* p, s32 n) asm("YS__MEMBER__is_fix");
s32 YS__MEMBER__is_fix(u8* p, s32 n) {
    s32 r = 0;
    u8* q = p + n;
    if (n == 0 || (*q & 0x80) || YS__SACRIFICE__IsSacrifice(*q & 0x1f)) r = 1;
    return r;
}
} // n001a8c78

// 001a8cd0 (from src/anon/batch_w42.cpp)
namespace n001a8cd0 {
s32 get_bits5_at(u32, s32) asm("get_bits5_at");
// Returns the slot (0-3) whose 5-bit value equals `a1`, or -1 (value 18 never matches).
s32 bits5_find_slot(u32 a0, u32 a1) asm("bits5_find_slot");
s32 bits5_find_slot(u32 a0, u32 a1)
{
    s32 k = a1 & 0x1f;
    if (k == 18) return -1;
    for (s32 i = 0; i < 4; i++) {
        if (get_bits5_at(a0, i) == k) return i;
    }
    return -1;
}
} // n001a8cd0

// 001a8d40 (from src/anon/batch_w3703.cpp)
namespace n001a8d40 {
struct T4 { u8 b[4]; };
extern T4* sys_memt_part2 asm("sys_memt_part2");
void YS__MEMBER__MEMBER(T4*) asm("YS__MEMBER__MEMBER");
s32 get_bits5_at(T4*, s32) asm("get_bits5_at");
void masked_byte_store(T4*, s32, s32) asm("masked_byte_store");
s32 bits5_find_slot(T4*, s32) asm("bits5_find_slot");
// Fills `out` with the party member info for slot `idx`, from the 5-bit fields packed in
// the save data.
void party_slot_get_member_info(T4* out, s32 idx) asm("party_slot_get_member_info");
void party_slot_get_member_info(T4* out, s32 idx)
{
    T4 a, b;
    s32 i, j;
    YS__MEMBER__MEMBER(&a);
    YS__MEMBER__MEMBER(&b);
    a = sys_memt_part2[idx];
    masked_byte_store(&b, 0, get_bits5_at(&a, 0));
    j = 1;
    for (i = 1; i < 4; i++) {
        if (a.b[i] & 0xc0) {
            masked_byte_store(&b, j, a.b[i]);
            j++;
            a.b[i] = 18;
        }
    }
    for (i = 1; i < 4; i++) {
        s32 k = bits5_find_slot(&a, get_bits5_at(out, i));
        if (k >= 0) {
            masked_byte_store(&b, j, get_bits5_at(out, i));
            j++;
            a.b[k] = 18;
        }
    }
    for (i = 1; i < 4; i++) {
        if (get_bits5_at(&a, i) != 18) {
            masked_byte_store(&b, j, a.b[i]);
            j++;
        }
    }
    for (; j < 4; j++) masked_byte_store(&b, j, 18);
    *out = b;
}
} // n001a8d40

// 001a8f10 (from src/anon/batch_w35.cpp)
namespace n001a8f10 {
// Maps a body part number to one of the four party member part groups.
s32 YS__MEMBER__PartToMemberPart(s32 x) asm("YS__MEMBER__PartToMemberPart");
s32 YS__MEMBER__PartToMemberPart(s32 x) {
    switch (x) {
    case 1: case 14: return 0;
    case 2: return 1;
    case 3: return 2;
    }
    return 3;
}
} // n001a8f10

// 001a8f68 (from src/anon/batch_w54.cpp)
namespace n001a8f68 {
s32 YS__MEMBER__PartToMemberPart(void*) asm("YS__MEMBER__PartToMemberPart");
s32 get_bits5_at(void*, s32) asm("get_bits5_at");
void masked_byte_store(void*, s32, s32) asm("masked_byte_store");
// Moves a party member to the last slot of the party order (swapping it with the one
// there).
void party_move_member_to_last(void* a0, void* a1) asm("party_move_member_to_last");
void party_move_member_to_last(void* a0, void* a1) {
    s32 v = YS__MEMBER__PartToMemberPart(a1);
    s32 i;
    for (i = 1; i < 3; i++) {
        if (get_bits5_at(a0, i) == v) {
            masked_byte_store(a0, i, get_bits5_at(a0, 3));
            break;
        }
    }
    masked_byte_store(a0, 3, v);
}
} // n001a8f68

// 001a8ff8 (from src/anon/auto200_999.cpp)
namespace n001a8ff8 {
// Swaps two bytes of the party member list.
void YS__MEMBER__swap(u32 a0, u32 a1, u32 a2) asm("YS__MEMBER__swap");
void YS__MEMBER__swap(u32 a0, u32 a1, u32 a2) {
    u8 *p1 = (u8 *)(a0 + a1);
    u8 *p2 = (u8 *)(a0 + a2);
    u8 v1 = *p1;
    u8 v2 = *p2;
    *p1 = v2;
    *p2 = v1;
}
} // n001a8ff8

// 001a9018 (from src/anon/auto80_199_queue.cpp)
namespace n001a9018 {
// Returns the party slot (0-3) that holds member `a1`, or -1 if not in the party.
s32 YS__MEMBER__find_index(u32 a0, s32 a1) asm("YS__MEMBER__find_index");
s32 YS__MEMBER__find_index(u32 a0, s32 a1) {
    s32 i = 0;
    do {
        if (func_001a8c10(a0, i) == a1) {
            return i;
        }
        i = i + 1;
    } while (i < 4);
    return -1;
}
} // n001a9018

// 001a9080 (from src/yasui/libys/member.cpp, YS::MEMBER::is_exist)
namespace n001a9080 {
u32 YS__MEMBER__find_index(u32, u32) asm("YS__MEMBER__find_index");
// Returns 1 if a party member with this index exists.
u32 MEMBER_is_exist(const void* self, s32 index) asm("_ZNK2YS6MEMBER8is_existEi");
u32 MEMBER_is_exist(const void* self, s32 index) {
    u32 result = YS__MEMBER__find_index((u32)self, (u32)index);
    result = (u32)(~(0u | result));
    result = (u32)(result >> 31);
    return result;
}
} // n001a9080

// 001a90a8 (from src/anon/tiny_auto80_queue.cpp)
namespace n001a90a8 {
u32 YS__MEMBER__is_fix(...) asm("YS__MEMBER__is_fix");
u32 YS__MEMBER__find_index(...) asm("YS__MEMBER__find_index");
// Returns 1 if member `a1` is in the party and fixed (cannot be swapped out), otherwise
// 0.
u32 func_001a90a8(u32 a0, u32 a1) asm("func_001a90a8");
u32 func_001a90a8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__MEMBER__find_index)(r4, r5);
    r4 = r16;
    r5 = r2;
    r15 = 0u;
    if ((s32)r2 >= 0) {
        r2 = ((u32(*)(u32,u32))YS__MEMBER__is_fix)(r4, r5);
        r15 = ((u32)0u < (u32)r2);
    }
    r2 = r15;
    return r2;
}
} // n001a90a8

// 001a90f0 (from src/anon/batch_w3.cpp)
namespace n001a90f0 {
u32 YS__MEMBER__PartToMemberPart() asm("YS__MEMBER__PartToMemberPart");
void sysdata_get_u16_entry(u32) asm("sysdata_get_u16_entry");
void sysdata_get_member_part_entry() asm("sysdata_get_member_part_entry");
void sysdata_get_member_part_entry() { sysdata_get_u16_entry(YS__MEMBER__PartToMemberPart()); }
} // n001a90f0

