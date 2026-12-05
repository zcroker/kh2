#pragma once

#include "../../common/types.h"

namespace YS {

    class JUMPER {
    public:
        void clear();
        u32 is_jump();

        u32 field_00;     // 0x00: non-zero while jumping (is_jump)
        u8 pad_04[0x10];
        u32 field_14;     // 0x14: cleared to -1
        u32 field_18;     // 0x18
        u32 field_1c;     // 0x1c
        u32 field_20;     // 0x20
    };  // 0x24 bytes (embedded at +0x34 in unit_00198b88)
    typedef char check_jumper_size[(sizeof(JUMPER) == 0x24) ? 1 : -1];

}  // namespace YS

