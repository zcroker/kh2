#pragma once
// Field layout of Tz::LaySeq (0x1b0 bytes, the stride of the LaySeq arrays in dk::WM_LANDING):
// a dk::Sprite whose sequence follows the number shown by a Tz::Layout (vtable tz_lay_seq_vtable).
// Users: unit_00288b00 (Tz::LaySeq methods), unit_002c2228 (dk::WM_LANDING members).

#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include <stddef.h>

struct TzLaySeq : DkSprite {
    // 0x18c parent / 0x190 parent_seq: the sequence found by YI__LAYOUT__SearchSequence.
    u32 layout;           // 0x198 Tz::Layout handle given to func_0023f1b0
    u8 pad_19c[4];
    s16 seqNum[3];        // 0x1a0 (SetSeqNum)
    s16 layNum[3];        // 0x1a6 (SetLayNum)
    s16 field_1ac;        // 0x1ac last value of the layout's field_4c
    u8 pad_1ae[2];
};
typedef char check_TzLaySeq_layout[(offsetof(TzLaySeq, layout) == 0x198) ? 1 : -1];
typedef char check_TzLaySeq_seqNum[(offsetof(TzLaySeq, seqNum) == 0x1a0) ? 1 : -1];
typedef char check_TzLaySeq_layNum[(offsetof(TzLaySeq, layNum) == 0x1a6) ? 1 : -1];
typedef char check_TzLaySeq_field_1ac[(offsetof(TzLaySeq, field_1ac) == 0x1ac) ? 1 : -1];
typedef char check_TzLaySeq_size[(sizeof(TzLaySeq) == 0x1b0) ? 1 : -1];
