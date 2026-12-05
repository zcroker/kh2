#pragma once

#include "../common/types.h"

namespace Ti {

// One record in an AFP block; records follow each other, each one says its own size.
struct AfpEntry {
    u8 id0;          // 0x00
    u8 id1;          // 0x01
    u8 _pad2[10];
    s32 size;        // 0x0c byte size of this record (offset to the next one)
};

struct AfpLayout {
    char _pad0[12];
    s32 count;       // 0x0c number of records
    AfpEntry first;  // 0x10 first record
};

typedef char check_AfpEntry_size[(sizeof(AfpEntry) == 0x10) ? 1 : -1];

    class Afp {
    public:
        s32 getCount(void* p);
    };

}  // namespace Ti
