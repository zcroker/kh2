#ifndef KN_MEMORYALLOCATOR_HPP
#define KN_MEMORYALLOCATOR_HPP

#include "../../common/types.h"

// kn::MemoryAllocator: a first-fit heap over [start, end). Blocks form a list from `head`
// (inside the allocator) up to `end`; each block's 16-byte header sits right before its data.

namespace kn {

struct MemoryAllocator;

// 0x10 bytes, placed just before each allocation.
struct MemBlock {
    MemBlock* next;           // 0x00: next block (or the heap end)
    MemBlock* prev;           // 0x04 previous block, 0 for the first
    u32 size;                 // 0x08: header + data, rounded up to 16
    MemoryAllocator* owner;   // 0x0c: allocator that gave out this block
};

// Vtable at 0x33cc18.
struct MemoryAllocatorVtbl {
    void* (*alloc)(MemoryAllocator*, u32, u32);   // 0x00: func_001061d0
    void (*free)(MemoryAllocator*, void*);        // 0x04: func_001062b8
    u32 (*heapSize)(MemoryAllocator*);            // 0x08: func_00106340
    u32 (*usedSize)(MemoryAllocator*);            // 0x0c: func_00106350
    void* slot_10;                                // 0x10 vtable slot at 0x10
    void* slot_14;                                // 0x14 vtable slot at 0x14
    void (*destroy)(MemoryAllocator*);            // 0x18
};

// 0x24 bytes.
struct MemoryAllocator {
    MemoryAllocatorVtbl* vt;  // 0x00 vtable (0x33cc18)
    u8* start;                // 0x04: heap buffer start
    u8* end;                  // 0x08: heap buffer end
    u32 used;                 // 0x0c: bytes in use
    MemBlock* last;           // 0x10: last block given out (first-fit hint)
    MemBlock head;            // 0x14: list head block
};

}  // namespace kn

#define KN_MA_OFS(T, f) ((u32)&((T*)0)->f)
typedef char kn_ma_check_start[(KN_MA_OFS(kn::MemoryAllocator, start) == 0x04) ? 1 : -1];
typedef char kn_ma_check_end[(KN_MA_OFS(kn::MemoryAllocator, end) == 0x08) ? 1 : -1];
typedef char kn_ma_check_used[(KN_MA_OFS(kn::MemoryAllocator, used) == 0x0c) ? 1 : -1];
typedef char kn_ma_check_last[(KN_MA_OFS(kn::MemoryAllocator, last) == 0x10) ? 1 : -1];
typedef char kn_ma_check_head[(KN_MA_OFS(kn::MemoryAllocator, head) == 0x14) ? 1 : -1];
typedef char kn_ma_check_size[(sizeof(kn::MemoryAllocator) == 0x24) ? 1 : -1];
typedef char kn_mb_check_size[(KN_MA_OFS(kn::MemBlock, size) == 0x08) ? 1 : -1];
typedef char kn_mb_check_owner[(KN_MA_OFS(kn::MemBlock, owner) == 0x0c) ? 1 : -1];
typedef char kn_mb_check_sizeof[(sizeof(kn::MemBlock) == 0x10) ? 1 : -1];
typedef char kn_mv_check_destroy[(KN_MA_OFS(kn::MemoryAllocatorVtbl, destroy) == 0x18) ? 1 : -1];

#endif
