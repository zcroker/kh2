/*
 * System overview (header): Memory card work area pointed to by m_card_info (allocated with 0xc68
 *   bytes in Tz::MCard init).
 * Used by: src/anon/unit_0023f5b8.cpp.
 * Types: McFileRec, McWork, LayFileObj, LayBaseObj, McLocalRec, McLocalList, McIconSys, McBlk84,
 *   McConfig, McSaveBuf.
 */
// Memory card work area pointed to by m_card_info (allocated with 0xc68 bytes in Tz::MCard init).
#ifndef UNIT_0023F5B8_MCARD_HPP
#define UNIT_0023F5B8_MCARD_HPP
#include "../common/types.h"
#include <stddef.h>

// One 32-byte file record (99 of them).
struct McFileRec {
    u32 flags;        // 0x00: bit 0x10 file in use, bit 0x20 broken data
    u8 pad_04[0x14];  // 0x04
    u8 name[8];       // 0x18: copied from the directory entry name
};

struct McWork {
    s8 slot;          // 0x00: card slot (MCard::SetSlot/GetSlot)
    s8 pos;           // 0x01: current file index (MCard::SetPos/GetPos)
    u16 free_size;    // 0x02: Tz__MCard__SetFreeSize
    s8 field_04;      // 0x04
    s8 find_system;   // 0x05: Set/ResetFindSystem, isFindSystem
    u8 pad_06[2];     // 0x06
    McFileRec file[99]; // 0x08
};

typedef char check_McFileRec_size[(sizeof(McFileRec) == 0x20) ? 1 : -1];
typedef char check_McFileRec_name[(offsetof(McFileRec, name) == 0x18) ? 1 : -1];
typedef char check_McWork_free_size[(offsetof(McWork, free_size) == 0x2) ? 1 : -1];
typedef char check_McWork_field_04[(offsetof(McWork, field_04) == 0x4) ? 1 : -1];
typedef char check_McWork_find_system[(offsetof(McWork, find_system) == 0x5) ? 1 : -1];
typedef char check_McWork_file[(offsetof(McWork, file) == 0x8) ? 1 : -1];
typedef char check_McWork_size[(sizeof(McWork) == 0xc68) ? 1 : -1];

// Tz::LayFile object (vtable tz_lay_file_vtable). The data pointer is released with func_00170950.
struct LayFileObj {
    u32 vtbl;         // 0x00: &tz_lay_file_vtable
    u32 data;         // 0x04: file data (set by LeadDataSetText, cleared on free)
    u32 count_28;     // 0x08: bar_count_type(data, 28)
    u32 count_25;     // 0x0c: bar_count_type(data, 25)
    u32 count_29;     // 0x10: bar_count_type(data, 29)
    u32 count_24;     // 0x14: bar_count_type(data, 24)
    u8 loaded;        // 0x18: set by LayFile::alloc, cleared on free
    u8 pad_19[3];
};
typedef char check_LayFileObj_count_24[(offsetof(LayFileObj, count_24) == 0x14) ? 1 : -1];
typedef char check_LayFileObj_loaded[(offsetof(LayFileObj, loaded) == 0x18) ? 1 : -1];

// Objects whose setters first call dk_obj2d_is_registered (a shared base method) and then store one field.
// Only the offsets seen in this unit are named; they may belong to several derived classes.
struct LayBaseObj {
    u8 pad_00[0x1c];
    u32 field_1c;     // 0x1c
    u32 field_20;     // 0x20
    s32 field_24;     // 0x24
    u32 field_28;     // 0x28
    u8 pad_2c[0x14];
    u32 field_40;     // 0x40
    u32 field_44;     // 0x44
    u32 field_48;     // 0x48
};
typedef char check_LayBaseObj_field_1c[(offsetof(LayBaseObj, field_1c) == 0x1c) ? 1 : -1];
typedef char check_LayBaseObj_field_28[(offsetof(LayBaseObj, field_28) == 0x28) ? 1 : -1];
typedef char check_LayBaseObj_field_40[(offsetof(LayBaseObj, field_40) == 0x40) ? 1 : -1];
typedef char check_LayBaseObj_field_48[(offsetof(LayBaseObj, field_48) == 0x48) ? 1 : -1];

// Local save list pointed to by mcard_local_save_list (allocated with 0xf80 bytes).
struct McLocalRec {
    u32 type;         // 0x00
    u32 size;         // 0x04
    char name[32];    // 0x08
};
struct McLocalList {
    s32 count;        // 0x00
    s32 cur;          // 0x04: current record (Tz__MCard__ClrLocalInfo)
    McLocalRec rec[99]; // 0x08
};
typedef char check_McLocalRec_size[(sizeof(McLocalRec) == 40) ? 1 : -1];
typedef char check_McLocalList_size[(sizeof(McLocalList) == 0xf80) ? 1 : -1];

// PS2 memory card icon.sys file (964 bytes), built by Tz__MCard__MakeIconsys.
struct McIconSys {
    char magic[4];          // 0x000: "PS2D"
    u16 pad_04;             // 0x004
    u16 title_line_offset;  // 0x006
    u32 pad_08;             // 0x008
    u32 bg_alpha;           // 0x00c
    u32 bg_color[4][4];     // 0x010
    f32 light_dir[3][4];    // 0x050
    f32 light_color[3][4];  // 0x080
    f32 ambient[4];         // 0x0b0
    u8 title[68];           // 0x0c0
    char icon_file[64];     // 0x104
    char copy_icon_file[64];   // 0x144
    char delete_icon_file[64]; // 0x184
    u8 pad_1c4[512];        // 0x1c4
};
typedef char check_McIconSys_title[(offsetof(McIconSys, title) == 192) ? 1 : -1];
typedef char check_McIconSys_icon_file[(offsetof(McIconSys, icon_file) == 260) ? 1 : -1];
typedef char check_McIconSys_delete[(offsetof(McIconSys, delete_icon_file) == 388) ? 1 : -1];
typedef char check_McIconSys_size[(sizeof(McIconSys) == 964) ? 1 : -1];

// 84-byte block copied into the save buffer at 0x2444 (from D_0035ec30).
struct McBlk84 { u32 w[21]; };

// Tz::Config block of the save buffer (0x41a0). The setters write the flag bits through
// differently shaped bitfield views; the getters read flags as a whole word.
struct McConfig {
    s16 screen_x;           // 0x0: config_set_screen_offset
    s16 screen_y;           // 0x2
    u32 flags;              // 0x4: bit 0 vibration, bits 1-2 sound mode, bit 3 navi, bit 4 camera manual,
                            //      bit 5 right stick camera off, bit 6 command KH2 off, bit 7 camera H reverse,
                            //      bit 8 camera V reverse, bits 9-10 summon effect
};
typedef char check_McConfig_size[(sizeof(McConfig) == 8) ? 1 : -1];

// Save data buffer (0x10fc0 bytes, copied from func_001058e8()).
struct McSaveBuf {
    u8 pad_00[8];
    u32 crc;           // 0x0008: savedata_calc_crc(buffer)
    u8 field_0c;            // 0x000c: passed to func_00241ed8
    u8 pad_0d[0x2440 - 0xd];
    u32 munny;              // 0x2440: Tz::Munny (capped at 999999)
    McBlk84 field_2444;     // 0x2444
    u8 pad_2498[0x3db2 - 0x2498];
    u16 field_3db2;         // 0x3db2: printed by Tz::Ending (ending info line 4)
    u8 pad_3db4[0x4198 - 0x3db4];
    u32 field_4198;         // 0x4198
    union { u32 w; u8 b; } field_419c; // 0x419c: low byte from mcard_pick_random_available_entry, bit 8 from func_00241ed8
    McConfig config;        // 0x41a0: Tz::Config
    u8 pad_41a8[0x49d8 - 0x41a8];
    u32 submenu_new[1];     // 0x49d8: Tz::SubMenu "new" bit array, bit (menu * 8 + item); length not known
    u8 pad_49dc[0x4a28 - 0x49dc];
    u32 recipe_flags;         // 0x4a28: bit 0 read by Tz::JmSynthe::isEnableRecipe
    u8 pad_4a2c[0x10fc0 - 0x4a2c];
};
typedef char check_McSaveBuf_munny[(offsetof(McSaveBuf, munny) == 0x2440) ? 1 : -1];
typedef char check_McSaveBuf_config[(offsetof(McSaveBuf, config) == 0x41a0) ? 1 : -1];
typedef char check_McSaveBuf_submenu_new[(offsetof(McSaveBuf, submenu_new) == 0x49d8) ? 1 : -1];
typedef char check_McSaveBuf_field_2444[(offsetof(McSaveBuf, field_2444) == 0x2444) ? 1 : -1];
typedef char check_McSaveBuf_field_4a28[(offsetof(McSaveBuf, recipe_flags) == 0x4a28) ? 1 : -1];
typedef char check_McSaveBuf_field_4198[(offsetof(McSaveBuf, field_4198) == 0x4198) ? 1 : -1];
typedef char check_McSaveBuf_field_419c[(offsetof(McSaveBuf, field_419c) == 0x419c) ? 1 : -1];
typedef char check_McSaveBuf_field_3db2[(offsetof(McSaveBuf, field_3db2) == 0x3db2) ? 1 : -1];
typedef char check_McSaveBuf_size[(sizeof(McSaveBuf) == 0x10fc0) ? 1 : -1];

#endif
