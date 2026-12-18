/*
 * The event (cutscene) player core (sa::EVENT): the read-work entries that hold loaded event files
 * (file kind and load state), bgm command records and small helpers. Event command headers come
 * from unit_0022d358_structs.hpp. Used by unit_00224780.cpp and unit_0022d358.cpp.
 */
// Layouts used by unit_00224780.cpp (sa::EVENT file reads, bgm commands, small heap).
// Names are by use where clear, otherwise by offset.
#ifndef UNIT_00224780_STRUCTS_HPP
#define UNIT_00224780_STRUCTS_HPP
#include "../common/types.h"
#include "unit_0022d358_structs.hpp"  // EvCmd / EvCmdU (event bin command headers)

#define U224780_OFS(T, f) ((unsigned int)&((T*)0)->f)
#define U224780_CHECK(T, f, off) typedef char check_##T##_##f[(U224780_OFS(T, f) == (off)) ? 1 : -1]
#define U224780_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

// One read-work entry (sa__EVENT__get_free_read_wk). The table at sa_event_read_wk holds 128 of them.
struct ReadWk {
    s32 kind;           // 0x00, -1 when reset; file kind (5, 6, ...)
    u32 state;          // 0x04, 0 free, 2, 3 loaded, 4 delete mark
    u8 field_8;         // 0x08
    u8 pad_9[3];
    u32 owner;          // 0x0c, compared against the caller key
    u32 field_10;       // 0x10, -1 when reset
    u32 buf;            // 0x14, buffer address
    s32 id;             // 0x18, passed to event_heap_free
    u32 size;           // 0x1c, file size
    char field_20[16];  // 0x20
    char name[16];      // 0x30, file name
    u8 pad_40[0x14];
};
U224780_CHECK(ReadWk, state, 0x4);
U224780_CHECK(ReadWk, field_8, 0x8);
U224780_CHECK(ReadWk, owner, 0xc);
U224780_CHECK(ReadWk, field_10, 0x10);
U224780_CHECK(ReadWk, buf, 0x14);
U224780_CHECK(ReadWk, id, 0x18);
U224780_CHECK(ReadWk, size, 0x1c);
U224780_CHECK(ReadWk, name, 0x30);
U224780_SIZE(ReadWk, 0x54);

// Object read by func_00227118 (byte 9 returned); passed in as YsEvent::field_4 (unit_00196ca8).
struct EvState227118 {
    u8 pad_0[9];
    u8 field_9;     // 0x9
};
U224780_CHECK(EvState227118, field_9, 0x9);
// Block header in the small heap set up by func_00225e70.
struct HeapBlk {
    HeapBlk* next;  // 0x0 next block in address order, 0 at the end
    HeapBlk* prev;  // 0x4 previous block, 0 at the start
    u8 used;        // 0x8 nonzero while the block is allocated
    u8 pad_9[3];
    u32 size;       // 0xc block size in bytes
};
U224780_CHECK(HeapBlk, used, 0x8);
U224780_CHECK(HeapBlk, size, 0xc);

// Small heap descriptor (func_00225e70).
struct HeapDesc {
    u32 size;       // 0x0 total heap size in bytes
    u32 base;       // 0x4 heap start address
    HeapBlk* head;  // 0x8, first block (base aligned to 64)
};
U224780_CHECK(HeapDesc, base, 0x4);
U224780_CHECK(HeapDesc, head, 0x8);

// Command read by sa__EVENT__set_project_name: a size at 0x4 and a name at 0xa.
struct EvCmdName {
    u8 pad_0[4];
    u32 size;       // 0x4 command size in bytes
    u8 pad_8[2];
    char name[22];  // 0xa project name string
};
U224780_CHECK(EvCmdName, size, 0x4);
U224780_CHECK(EvCmdName, name, 0xa);

// 40-byte index entry (table at sa_event_entry_pool, 96 entries; data at sa_event_idx_data, 112 bytes each).
struct IdxEntry {
    s32 kind;       // 0x0, -1 when unused
    u32 key;        // 0x4, search key
    u8 pad_8[0x20];
};
U224780_CHECK(IdxEntry, key, 0x4);
U224780_SIZE(IdxEntry, 0x28);

// Musical / event globals (0x35dac0-0x35de2c). Named by address so each access keeps its own
// lui/lo pair, as the original code did (a struct base would be shared in a register).
extern u32 sa_stage asm("sa_musical_stage");  // musical stage
extern s32 sa_max_combo asm("sa_musical_max_combo");
extern s32 sa_combo asm("sa_musical_combo");
extern s32 sa_success_rest asm("sa_musical_success_rest");  // decremented by sa__MUSICAL__setSuccess
extern u32 sa_success_frame asm("sa_musical_success_frame");  // frame of the last success
extern u32 sa_combo_pending asm("musical_combo_pending_arg");
extern u32 sa_g_dae4 asm("sa_event_bgm_heap");  // freed with func_00106420
extern u32 sa_g_dae8 asm("D_0035dae8");  // freed with func_00170c00
extern s32 sa_g_daf0 asm("D_0035daf0");
extern u32 sa_g_db0c asm("D_0035db0c");
extern u32 sa_g_db10 asm("sa_event_state");
extern u8* sa_read_wk asm("sa_event_read_wk");  // ReadWk table
extern u8* sa_idx_tbl asm("D_0035dcfc");  // IdxEntry table
extern u8* sa_idx_data asm("sa_event_idx_data");  // data for the index entries
extern u8 sa_g_de08 asm("D_0035de08");
extern s32 sa_frame asm("sa_event_frame");  // current event frame
extern u8 sa_g_de27 asm("D_0035de27");
extern s32 sa_end_frame asm("sa_event_end_frame");  // -1 when none

// Task object fields used here (TASK__kill / func_00102788 results).
struct SaTask {
    u32 field_0;
    u32 work;                // 0x4, task work (a ReadWk* or a key)
    u8 pad_8[0x28];
    void* exec;              // 0x30, function pointer
};
U224780_CHECK(SaTask, work, 0x4);
U224780_CHECK(SaTask, exec, 0x30);

// Event command read with a signed halfword argument at 0x8 (sa__EVENT__set_bgm_send).
struct EvCmdS {
    u8 pad_0[8];
    s16 arg_8;      // 0x8, BGM id
};
U224780_CHECK(EvCmdS, arg_8, 0x8);

#endif