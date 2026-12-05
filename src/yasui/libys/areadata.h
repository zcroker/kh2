#ifndef YASUI_LIBYS_AREADATA_H
#define YASUI_LIBYS_AREADATA_H

#include "../../common/types.h"
#include <stddef.h>

// Layouts used by areadata.cpp (the ard area data file).

#include "../../common/bar_entry.h"  // BarEntry

// Chunk header in a map/btl/evt chunk list: an id (-1 ends the list) and the chunk size in bytes
// (header included). The set codes follow the header.
struct AreaChunk {
    s16 id;        // 0x0
    s16 size;      // 0x2
};
typedef char check_AreaChunk_size[(offsetof(AreaChunk, size) == 0x2) ? 1 : -1];

// Header of one set code: an opcode and the number of 32-bit words that follow.
struct AreaCodeHead {
    u16 op;        // 0x0
    s16 n;         // 0x2 number of 32-bit argument words
};
typedef char check_AreaCodeHead_n[(offsetof(AreaCodeHead, n) == 0x2) ? 1 : -1];

// Set code 12 (unit set-up): header, two ids for signal_hook_get_or_add, then sub-codes.
struct AreaUnitSetCode {
    u16 op;        // 0x0
    s16 n;         // 0x2 number of 32-bit words after the header
    s16 id0;       // 0x4
    s16 id1;       // 0x6
};
typedef char check_AreaUnitSetCode_id1[(offsetof(AreaUnitSetCode, id1) == 0x6) ? 1 : -1];

// One sub-code of set code 12.
struct AreaUnitSubCode {
    u16 op;        // 0x0
    s16 arg;       // 0x2
    u32 word;      // 0x4 (op 0: value; op 1, 6: start of the operand data)
};
typedef char check_AreaUnitSubCode_word[(offsetof(AreaUnitSubCode, word) == 0x4) ? 1 : -1];

#endif
