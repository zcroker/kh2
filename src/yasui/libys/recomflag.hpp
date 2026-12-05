#pragma once

#include "../../common/types.h"

namespace YS {

    // 12-byte entry of RECOM_FLAG (pair_flag_table_* fill it).
    struct RECOM_FLAG_ENTRY {
        u32 key0;    // 0x0: 0 = empty slot
        u32 key1;    // 0x4
        u8 on;       // 0x8: 1 = set on, 0 = set off
        u8 pad_09[3];
    };
    typedef char check_recom_entry_size[(sizeof(RECOM_FLAG_ENTRY) == 12) ? 1 : -1];

    class RECOM_FLAG {
    public:
        void clear();

        RECOM_FLAG_ENTRY entry[8];  // 0x00
    };  // 0x60 bytes

}  // namespace YS

