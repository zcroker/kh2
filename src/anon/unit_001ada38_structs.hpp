// Structs for src/anon/unit_001ada38.cpp (YS game-over flow).
#ifndef UNIT_001ADA38_STRUCTS_HPP
#define UNIT_001ADA38_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// 28-byte sub-record of YsGameOver (two copies, at 0x14 and 0x30).
struct YsGameOverSub {
    s32 a;   // 0x00
    s32 b;   // 0x04
    u8 c;    // 0x08
    s32 d;   // 0x0c
    s32 e;   // 0x10
    s32 f;   // 0x14
    void* g; // 0x18 (callback set by YS__GAMEOVER__setup)
};

// Object made by func_00102c18 (field_4c of YsGameOver); 0x30 gets a callback.
struct YsGameOverTask {
    u8 pad_0x00[0x30];
    void* field_30;  // 0x30
};

// Game-over manager, 0x50 bytes (allocated by gameover_create), current one at D_00350df0.
struct YsGameOver {
    s32 mode;               // 0x00 (0..3, set by YS__GAMEOVER__GAMEOVER)
    s32 field_04;           // 0x04
    s32 field_08;           // 0x08 (state; set to 7/8 by the event callback)
    u8 field_0c;            // 0x0c
    u8 pad_0x0d[3];
    s32 field_10;           // 0x10
    YsGameOverSub s1;       // 0x14
    YsGameOverSub s2;       // 0x30
    YsGameOverTask* field_4c;  // 0x4c
};

typedef char check_YsGameOverSub_size[(sizeof(YsGameOverSub) == 0x1c) ? 1 : -1];
typedef char check_YsGameOver_field_08[(offsetof(YsGameOver, field_08) == 0x8) ? 1 : -1];
typedef char check_YsGameOver_field_10[(offsetof(YsGameOver, field_10) == 0x10) ? 1 : -1];
typedef char check_YsGameOver_s1[(offsetof(YsGameOver, s1) == 0x14) ? 1 : -1];
typedef char check_YsGameOver_s2[(offsetof(YsGameOver, s2) == 0x30) ? 1 : -1];
typedef char check_YsGameOver_field_4c[(offsetof(YsGameOver, field_4c) == 0x4c) ? 1 : -1];
typedef char check_YsGameOver_size[(sizeof(YsGameOver) == 0x50) ? 1 : -1];
typedef char check_YsGameOverTask_field_30[(offsetof(YsGameOverTask, field_30) == 0x30) ? 1 : -1];

// 16-byte IDX entry returned by idx_find_entry (lookup by key); sector is the CD LBN read with sceCdRead.
struct U1ada38IdxEntry {
    u32 field_00;  // 0x00
    u32 field_04;  // 0x04
    u32 sector;    // 0x08
    u32 field_0c;  // 0x0c
};

// Open CD file handle (idx_read_sync reads from it, idx_stream_close closes it).
struct U1ada38CdFile {
    u32 pos;                 // 0x00 bytes read so far
    u32 field_04;            // 0x04
    U1ada38IdxEntry* entry;  // 0x08
};

// Wait object kept in ys_voice_read_end while a voice file loads; pending is cleared by the load-done callback.
struct U1ada38VoiceWait {
    u32 field_00;  // 0x00
    u32 pending;   // 0x04
};

// YS::VOICE fields seen in YS__VOICE__request.
struct U1ada38Voice {
    u8 pad_0x00[0x8];
    s32 field_08;  // 0x08 (request id, < 0 when idle)
    s32 field_0c;  // 0x0c (request priority)
    s32 field_10;  // 0x10
    s32 field_14;  // 0x14
    s32 field_18;  // 0x18
};

// Parameter block behind the ys_pref_player pointer (fields seen in this unit).
struct U1ada38Param {
    u8 pad_0x00[0xd8];
    f32 field_d8;  // 0xd8
    f32 field_dc;  // 0xdc
};

// Sub-block of U1ada38Obj at 0x670.
struct U1ada38ObjSub670 {
    u8 pad_0x00[0x104];
    f32 field_104;  // 0x104
    u32 field_108;  // 0x108
};

// YS::OBJ fields seen in this unit (enemy set up by func_001aea00, player tested by YS__GAMEOVER__setup).
struct U1ada38Obj {
    u32 vt;                       // 0x000 vtable
    u8 pad_0x004[0x588 - 0x4];
    u32 flags_588;                // 0x588
    u8 pad_0x58c[0x670 - 0x58c];
    U1ada38ObjSub670 field_670;   // 0x670
    u8 pad_0x77c[0xabc - 0x77c];
    u32 flags_abc;                // 0xabc
    u8 pad_0xac0[0xb50 - 0xac0];
    s32 field_b50;                // 0xb50
};

typedef char check_U1ada38IdxEntry_sector[(offsetof(U1ada38IdxEntry, sector) == 0x8) ? 1 : -1];
typedef char check_U1ada38CdFile_entry[(offsetof(U1ada38CdFile, entry) == 0x8) ? 1 : -1];
typedef char check_U1ada38VoiceWait_pending[(offsetof(U1ada38VoiceWait, pending) == 0x4) ? 1 : -1];
typedef char check_U1ada38Voice_field_08[(offsetof(U1ada38Voice, field_08) == 0x8) ? 1 : -1];
typedef char check_U1ada38Voice_field_18[(offsetof(U1ada38Voice, field_18) == 0x18) ? 1 : -1];
typedef char check_U1ada38Param_field_d8[(offsetof(U1ada38Param, field_d8) == 0xd8) ? 1 : -1];
typedef char check_U1ada38Param_field_dc[(offsetof(U1ada38Param, field_dc) == 0xdc) ? 1 : -1];
typedef char check_U1ada38ObjSub670_field_104[(offsetof(U1ada38ObjSub670, field_104) == 0x104) ? 1 : -1];
typedef char check_U1ada38ObjSub670_field_108[(offsetof(U1ada38ObjSub670, field_108) == 0x108) ? 1 : -1];
typedef char check_U1ada38Obj_flags_588[(offsetof(U1ada38Obj, flags_588) == 0x588) ? 1 : -1];
typedef char check_U1ada38Obj_field_670[(offsetof(U1ada38Obj, field_670) == 0x670) ? 1 : -1];
typedef char check_U1ada38Obj_flags_abc[(offsetof(U1ada38Obj, flags_abc) == 0xabc) ? 1 : -1];
typedef char check_U1ada38Obj_field_b50[(offsetof(U1ada38Obj, field_b50) == 0xb50) ? 1 : -1];

#endif
