#ifndef COMMON_SYSROOT_H
#define COMMON_SYSROOT_H
// The object the global dk_obj2d_heap (D_00347f80) points to, and the allocator at its +0x14.
// The one shared definition; replaces the views Sys00347f80 / Allocator00347f80 / Allocator00347f80Vt
// (unit_0031b9e0_structs.hpp), HeapRoot321 / AllocVt321 (unit_00321728_structs.hpp) and
// U2ca0e0Root / U2ca0e0Heap (unit_002ca0e0_structs.hpp). Only 0x14 is known (0x18 bytes seen).
#include "types.h"
#include <stddef.h>

struct SysAllocator;

// Allocator vtable: slot 0 allocates (alloc, size, flags), slot 1 frees (alloc, ptr).
struct SysAllocatorVt {
    void* fn_0;                               // 0x0 allocate
    void (*free)(SysAllocator*, void*);       // 0x4 free
};

struct SysAllocator {
    union {                                   // 0x0
        SysAllocatorVt* vt;
        void** vtbl;                          // old U2ca0e0Heap::vtbl
    };
};

struct SysRoot {
    u8 pad_0x0[0x14];
    union {                                   // 0x14
        SysAllocator* alloc;
        u32 alloc_u;                          // old HeapRoot321::alloc
    };
};
typedef char check_SysAllocatorVt_free[(offsetof(SysAllocatorVt, free) == 0x4) ? 1 : -1];
typedef char check_SysRoot_alloc[(offsetof(SysRoot, alloc) == 0x14) ? 1 : -1];
typedef char check_SysRoot_size[(sizeof(SysRoot) == 0x18) ? 1 : -1];

#endif
