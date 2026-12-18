/*
 * System overview: command records, field layout only.
 * What it models: YS::COMMAND_ELEM, one row of the command table (YS__COMMAND_ELEM__Get): the
 * submenu it opens, the name message id and use-restriction flags; and YS::COMMAND_SLOT, one
 * entry of a command menu (linked flag, command id, usable state).
 * Main structs: YsCommandElem, YsCommandSlot. Connections: used by playercommand_obj.h.
 */
#pragma once
// YS::COMMAND_ELEM and YS::COMMAND_SLOT field layouts: the one shared definition of each record.
// Replaces the views CmdElem (unit_0013a8b8_structs.hpp), U1b87a0CommandElem (unit_001b87a0_obj.h),
// YsCmdElem / YsCmdSlot (unit_001bc568_obj.h) and YsCommandSlot (unit_0019ba60_obj.h).
#include "../../common/types.h"
#include <stddef.h>

// YS::COMMAND_ELEM: command table record returned by YS__COMMAND_ELEM__Get.
struct YsCommandElem {
    u16 field_0;            // 0x00 element id (passed to YS__COMMAND__set)
    u16 kind;               // 0x02 another element id (followed while it differs from field_0)
    s16 field_4;            // 0x04
    s8 submenu;             // 0x06 menu opened by this command (< 0: none)
    u8 field_7;             // 0x07
    u32 msg_id;             // 0x08 command name message id, passed to YS__MESSAGE__Get (message lookup)
    s32 flags;              // 0x0c use-restriction bits (YS__COMMAND_ELEM__can_use); bit 3 tested by the command row draw
    u8 pad_0x10[0x1c - 0x10];
    u8 field_1c;            // 0x1c copied to the PLAYER_COMMAND by decide_command
    u8 pad_0x1d[0x2c - 0x1d];
    u16 bits_2c;            // 0x2c bit set tested by func_001b91d0
};
typedef char check_yce_kind[(offsetof(YsCommandElem, kind) == 0x2) ? 1 : -1];
typedef char check_yce_submenu[(offsetof(YsCommandElem, submenu) == 0x6) ? 1 : -1];
typedef char check_yce_8[(offsetof(YsCommandElem, msg_id) == 0x8) ? 1 : -1];
typedef char check_yce_flags[(offsetof(YsCommandElem, flags) == 0xc) ? 1 : -1];
typedef char check_yce_1c[(offsetof(YsCommandElem, field_1c) == 0x1c) ? 1 : -1];
typedef char check_yce_2c[(offsetof(YsCommandElem, bits_2c) == 0x2c) ? 1 : -1];

// YS::COMMAND_SLOT, 12 bytes: an entry of a command menu (also embedded in RC_SEARCHER at 0x04 and RECOM at 0x24).
struct YsCommandSlot {
    u16 flags;              // 0x0 bit 0: linked
    u16 id;                 // 0x2 COMMAND_ELEM id
    u8 field_4;             // 0x4
    u8 state;               // 0x5 < 4: usable
    u8 field_6;             // 0x6
    u8 pad_7;
    u32 field_8;            // 0x8
};
typedef char check_ycs_id[(offsetof(YsCommandSlot, id) == 0x2) ? 1 : -1];
typedef char check_ycs_state[(offsetof(YsCommandSlot, state) == 0x5) ? 1 : -1];
typedef char check_ycs_8[(offsetof(YsCommandSlot, field_8) == 0x8) ? 1 : -1];
typedef char check_ycs_size[(sizeof(YsCommandSlot) == 0xc) ? 1 : -1];
