/*
 * The script virtual machine object (YS::VM, 64 bytes). Each running script (object AI, events,
 * area scripts) gets one: the script info, its heap buffers for stack and work, and a reference
 * count. Used by unit_0016c770.cpp and unit_00195d00_structs.hpp.
 */
#ifndef UNIT_0016C770_VM_HPP
#define UNIT_0016C770_VM_HPP

#include "../common/types.h"
#include <stddef.h>

// YS::VM script VM object (64 bytes: YS__VM__alloc(64) + YS__VM__ctor).
// Fields are u32 because the matched code handles them as raw words.
struct YsVm {
    u32 info;       // 0x00 script info (n at +0x10, buffer sizes at +0x14/+0x18)
    u32 field_4;    // 0x04
    u32 field_8;    // 0x08 = buf_14 at ctor
    u32 field_c;    // 0x0c = buf_18 at ctor
    u32 field_10;   // 0x10 vm_refcount_retain(ref_34)
    u32 buf_14;     // 0x14 heap buffer, freed in the dtor
    u32 buf_18;     // 0x18 heap buffer, freed in the dtor
    u32 flags;      // 0x1c bit0 set by func_0016cf00, bit1 = stopped
    u32 tag;   // 0x20 tested against a mask in func_0016cff0
    u32 exit_stream;   // 0x24
    u32 next;       // 0x28 next VM in a list
    u32 kids_head;  // 0x2c child VM list
    u32 kids_tail;  // 0x30
    u32 ref_34;     // 0x34 refcount block, released in the dtor
    u32 owner;      // 0x38 YsVmOwner*, its refs is decremented on stop
    u32 field_3c;   // 0x3c
};
typedef char check_YsVm_flags[(offsetof(YsVm, flags) == 0x1c) ? 1 : -1];
typedef char check_YsVm_next[(offsetof(YsVm, next) == 0x28) ? 1 : -1];
typedef char check_YsVm_kids[(offsetof(YsVm, kids_head) == 0x2c) ? 1 : -1];
typedef char check_YsVm_owner[(offsetof(YsVm, owner) == 0x38) ? 1 : -1];
typedef char check_YsVm_size[(sizeof(YsVm) == 0x40) ? 1 : -1];

// Head/tail pair (ys_vm_list and YsVm::kids_head).
struct YsVmList {
    u32 head;  // 0x0
    u32 tail;  // 0x4
};

struct YsVmOwner {
    u8 pad_0x0[0x488];
    u32 refs;  // 0x488
};
typedef char check_YsVmOwner_refs[(offsetof(YsVmOwner, refs) == 0x488) ? 1 : -1];

// vm_refcount_alloc block: count word, payload at +0x10.
struct YsRefBlock {
    u32 refs;          // 0x0
    u8 pad_0x4[0xc];
    u8 data[1];        // 0x10 (pointer handed out by retain)
};
typedef char check_YsRefBlock_data[(offsetof(YsRefBlock, data) == 0x10) ? 1 : -1];

// The heap object at ys_vm_allocator: vtable slot 0 = alloc, slot 1 = free.
struct YsHeapVt {
    u32 alloc;  // 0x0
    u32 free;   // 0x4
};
struct YsHeap {
    YsHeapVt* vt;  // 0x0
};

#endif
