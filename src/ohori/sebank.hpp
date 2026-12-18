#pragma once

#include "../common/types.h"
#include <stddef.h>

// One 12-byte row of the SE_BANK slot table (27 rows, filled from the slot lists
// se_bank_field_slots / se_bank_gumi_slots by SE_BANK__clearField / SE_BANK__clearGumi).
struct SeBankEntry {
    s32 slot;     // 0x0 slot number (matched by find_entry12_set_field, se_bank_reset_entry)
    s32 data_id;  // 0x4 id of the bank data in the slot, -1 when empty
    u32 loaded;   // 0x8 1 after find_entry12_set_flag, 0 after func_002bcde0
};

class SE_BANK {
public:
    void setGumiMode();

    SeBankEntry entries[27];  // 0x000 (0x84..0x12c: the object rows used by SE_BANK__objectClear)
    u32 gumi_mode;            // 0x144 1 in setGumiMode, 0 in SE_BANK__setFieldMode
    s32 next_slot;            // 0x148 next free slot, reset to 30
    s32 bg_slot;              // 0x14c background slot, toggles between 20 and 21
    u8 field_150;             // 0x150
};
typedef char check_sebank_gumi[(offsetof(SE_BANK, gumi_mode) == 0x144) ? 1 : -1];
typedef char check_sebank_next[(offsetof(SE_BANK, next_slot) == 0x148) ? 1 : -1];
typedef char check_sebank_bg[(offsetof(SE_BANK, bg_slot) == 0x14c) ? 1 : -1];
typedef char check_sebank_150[(offsetof(SE_BANK, field_150) == 0x150) ? 1 : -1];

// Bank data header read by se_bank_data_get_id / se_bank_data_slot_count.
struct SeBankData {
    u8 pad_0[8];
    s16 id;          // 0x8
    u8 pad_a[6];
    u32 slot_count;  // 0x10 0 means 1
};
typedef char check_sebankdata_id[(offsetof(SeBankData, id) == 0x8) ? 1 : -1];
typedef char check_sebankdata_cnt[(offsetof(SeBankData, slot_count) == 0x10) ? 1 : -1];
