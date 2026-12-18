/*
 * System overview (header): Structs for src/anon/unit_00320528.cpp (raw offsets turned into fields;
 *   bytes unchanged).
 * Used by: src/anon/unit_00320528.cpp.
 * Types: Mission38_320, MissionObj320, Obj34e8b8_320, Ent8_320, Table8_320, Half320, VObjP320.
 */
// Structs for src/anon/unit_00320528.cpp (raw offsets turned into fields; bytes unchanged).
#ifndef UNIT_00320528_STRUCTS_HPP
#define UNIT_00320528_STRUCTS_HPP
#include "../common/types.h"
#include "../yasui/libys/mission_obj.h"
#include <stddef.h>

#define CHECK_OFS_320(T, f, o) typedef char check320_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
#define CHECK_SIZE_320(T, s) typedef char check320_size_##T[(sizeof(T) == (s)) ? 1 : -1]

// YS::MISSION2D is YsMission2D and YS::MISSION_GAUGE is YsMissionGauge (src/yasui/libys/mission_obj.h).

// 0x38-byte element (final vtable ys_mission_count_vtable) with a word at +0x30.
struct Mission38_320 {
    YsMission2D base;  // YS::MISSION 2D counter base part
    u8 pad_0x2c[4];
    u32 field_30;
    u8 pad_0x34[4];
};
CHECK_OFS_320(Mission38_320, field_30, 0x30);
CHECK_SIZE_320(Mission38_320, 0x38);


// Static object constructed by __sti___11_mission_cpp_fcee223a.
struct MissionObj320 {
    u8 pad_0x0[4];
    u32 field_4;
    u8 pad_0x8[4];
    u8 sub_c[0x4c];             // built by func_001ddd10
    u32 field_58;
    void* field_5c;
    u8 pad_0x60[0x14];
    u32 field_74;
    void* field_78;
    u8 pad_0x7c[0x14];
    u32 field_90;
    void* field_94;
    u8 pad_0x98[0x14];
    u32 field_ac;
    void* field_b0;
    u8 pad_0xb4[8];
    YsMission2D sub_bc;        // final vtable ys_mission_timer_vtable
    Mission38_320 m_e8[3];
    YsMissionGauge m_190[3];
    YsMission2D sub_22c;       // final vtable ys_mission_watch_vtable
    u8 pad_0x258[8];
    u8 sub_260[0x70];           // built by obj_ctor_3525c8
    u32 field_2d0;
    u32 field_2d4;
    u8 pad_0x2d8[0xc];
    u8 sub_2e4[4];              // built by YS__MISSION_SCORE__MISSION_SCORE_base (size unknown)
};
CHECK_OFS_320(MissionObj320, field_4, 0x4);
CHECK_OFS_320(MissionObj320, sub_c, 0xc);
CHECK_OFS_320(MissionObj320, field_58, 0x58);
CHECK_OFS_320(MissionObj320, field_5c, 0x5c);
CHECK_OFS_320(MissionObj320, field_74, 0x74);
CHECK_OFS_320(MissionObj320, field_78, 0x78);
CHECK_OFS_320(MissionObj320, field_90, 0x90);
CHECK_OFS_320(MissionObj320, field_94, 0x94);
CHECK_OFS_320(MissionObj320, field_ac, 0xac);
CHECK_OFS_320(MissionObj320, field_b0, 0xb0);
CHECK_OFS_320(MissionObj320, sub_bc, 0xbc);
CHECK_OFS_320(MissionObj320, m_e8, 0xe8);
CHECK_OFS_320(MissionObj320, m_190, 0x190);
CHECK_OFS_320(MissionObj320, sub_22c, 0x22c);
CHECK_OFS_320(MissionObj320, sub_260, 0x260);
CHECK_OFS_320(MissionObj320, field_2d0, 0x2d0);
CHECK_OFS_320(MissionObj320, field_2d4, 0x2d4);
CHECK_OFS_320(MissionObj320, sub_2e4, 0x2e4);

// Object with vtable ys_party_vtable (derived from the ys_btlobj_vtable / ys_stdobj_vtable object): a second vtable
// word at +2824 (YS::VOICE base, freed by YS__VOICE__dtor_base), members at +2568 and +2640.
struct Obj34e8b8_320 {
    u32 vt;  // vtable word of the object
    u8 pad_0x4[2820];
    u32 sub_vt;                 // +0xb08 vtable word of the YS::VOICE member at 0xb08
};
CHECK_OFS_320(Obj34e8b8_320, sub_vt, 0xb08);

// Table searched by table_find_short: a count at +4, then 8-byte entries.
struct Ent8_320 { u16 id; u16 _2; u32 _4; };
struct Table8_320 {
    u32 field_0;
    s32 count;  // number of 8-byte entries
    Ent8_320 ents[1];  // 8-byte entries (count of them)
};
CHECK_OFS_320(Table8_320, count, 4);
CHECK_OFS_320(Table8_320, ents, 8);

// Node of an intrusive list whose "next" word sits at byte offset O (LIST<T>::Remove instances).
template <int O> struct Link320 {
    u8 pad[O];
    u32 next;  // next node address
};
typedef char check320_Link320_80_next[(offsetof(Link320<80>, next) == 80) ? 1 : -1];

// A halfword at +0 (cleared by zero_halfword).
struct Half320 {
    u16 value;  // the halfword, cleared to 0 by zero_halfword
};

// Any object whose vtable word at +0 is stored as a pointer.
struct VObjP320 {
    void* vt;  // vtable pointer
};

#endif
