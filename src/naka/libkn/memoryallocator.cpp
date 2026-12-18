#include "../../common/types.h"
#include "memoryallocator.hpp"

// kn::MemoryAllocator (0x1060b8-0x106490): a first-fit heap in a caller-given buffer, the
// current allocator pointer (0x33cc08) and the operator new/delete helpers that use it.
// The vtable (0x33cc18) stays retail data; its methods are plain functions here.

u32 D_0033cc08_def asm("kn_memory_allocator_current") = 0;

// ---- 001060b8 (from src/anon/batch_w3684.cpp)
namespace n001060b8 {
extern u8 kn_memory_allocator_vtable[] asm("kn_memory_allocator_vtable");
void kn__MemoryAllocator__reset(void*) asm("kn__MemoryAllocator__reset");
// The first three members, as const members set by a constructor. The retail stores are
// unchanging memory (like the ra save slot), so the scheduler keeps them after `sd ra`.
struct Init {
    kn::MemoryAllocatorVtbl* const vt;
    u8* const start;
    u8* const end;
    Init(u8* a1, u8* a2) : vt((kn::MemoryAllocatorVtbl*)kn_memory_allocator_vtable), start(a1), end(a2) {}
    static void* operator new(unsigned int, void* where) { return where; }
};
typedef kn::MemoryAllocator S;
void kn__MemoryAllocator__MemoryAllocator_base(S* allocator, u32 start, u32 end) asm("kn__MemoryAllocator__MemoryAllocator_base");
void kn__MemoryAllocator__MemoryAllocator_base(S* allocator, u32 start, u32 end) {
    new (allocator) Init((u8*)start, (u8*)end);
    kn__MemoryAllocator__reset(allocator);
}
}  // namespace n001060b8


// ---- 001060e0 (from src/anon/batch_w3684.cpp)
namespace n001060e0 {
extern u8 kn_memory_allocator_vtable[] asm("kn_memory_allocator_vtable");
void kn__MemoryAllocator__reset(void*) asm("kn__MemoryAllocator__reset");
// The first three members, as const members set by a constructor. The retail stores are
// unchanging memory (like the ra save slot), so the scheduler keeps them after `sd ra`.
struct Init {
    kn::MemoryAllocatorVtbl* const vt;
    u8* const start;
    u8* const end;
    Init(u8* a1, u8* a2) : vt((kn::MemoryAllocatorVtbl*)kn_memory_allocator_vtable), start(a1), end(a2) {}
    static void* operator new(unsigned int, void* where) { return where; }
};
typedef kn::MemoryAllocator S;
void kn__MemoryAllocator__MemoryAllocator(S* allocator, u32 start, u32 end) asm("kn__MemoryAllocator__MemoryAllocator");
void kn__MemoryAllocator__MemoryAllocator(S* allocator, u32 start, u32 end) {
    new (allocator) Init((u8*)start, (u8*)end);
    kn__MemoryAllocator__reset(allocator);
}
}  // namespace n001060e0


// ---- 00106108 (from src/anon/tiny_auto80.cpp)
namespace n00106108 {
// Resets a memory allocator to one free block covering its whole area.
void kn__MemoryAllocator__reset(kn::MemoryAllocator* m) asm("kn__MemoryAllocator__reset");
void kn__MemoryAllocator__reset(kn::MemoryAllocator* m) {
    volatile kn::MemoryAllocator* vm = m;
    u8* start = vm->start;
    kn::MemBlock* head = &m->head;
    u8* end = vm->end;
    u32 size = (u32)(start - (u8*)head);
    vm->used = 0u;
    m->head.next = (kn::MemBlock*)end;
    vm->head.size = size;
    vm->head.prev = 0;
    vm->head.owner = m;
    vm->last = 0;
}
}  // namespace n00106108


// ---- 00106138 (gap: D2 destructor, only resets the vptr)
namespace n00106138 {
extern u8 kn_memory_allocator_vtable[] asm("kn_memory_allocator_vtable");
void func_00106138(kn::MemoryAllocator* p) asm("func_00106138");
void func_00106138(kn::MemoryAllocator* p) { p->vt = (kn::MemoryAllocatorVtbl*)kn_memory_allocator_vtable; }
}  // namespace n00106138

// ---- 00106148 (gap: D1 destructor)
namespace n00106148 {
extern u8 kn_memory_allocator_vtable[] asm("kn_memory_allocator_vtable");
void func_00106148(kn::MemoryAllocator* p) asm("func_00106148");
void func_00106148(kn::MemoryAllocator* p) { p->vt = (kn::MemoryAllocatorVtbl*)kn_memory_allocator_vtable; }
}  // namespace n00106148

// ---- 00106158 (from src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n00106158 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_00106420");
extern u8 kn_memory_allocator_vtable asm("kn_memory_allocator_vtable");
u32 kn__MemoryAllocator__deletingDtor(u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("kn__MemoryAllocator__deletingDtor");
u32 kn__MemoryAllocator__deletingDtor(u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = self, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, vtable;
    vtable = (u32)&kn_memory_allocator_vtable;
    ((kn::MemoryAllocator*)r4)->vt = (kn::MemoryAllocatorVtbl*)vtable;
    return ((u32(*)())func_00106420)();
}
}  // namespace n00106158


// ---- 00106178 (from src/anon/auto80_199_queue.cpp)
namespace n00106178 {
void kn__MemoryAllocator__MemoryAllocator(u32, u32, u32) asm("kn__MemoryAllocator__MemoryAllocator");
// Places a memory allocator in the buffer at `base` (aligned to 16) if at least 80 bytes
// fit; returns the allocator address or 0 when the buffer is too small.
u32 func_00106178(u32 base, u32 size) asm("func_00106178");
u32 func_00106178(u32 base, u32 size) {
    u32 aligned = (base + 15u) & ~15u;
    u32 end = base + size;
    u32 allocator = aligned;
    u32 min_end = (aligned + 80u);
    u32 fits = (min_end < end);
    u32 result = 0;
    u32 heap_start = aligned + 48u;

    if (fits) {
        kn__MemoryAllocator__MemoryAllocator(allocator, heap_start, end);
        result = aligned;
    }

    return result;
}
}  // namespace n00106178


// ---- 001061d0 (gap: alloc, vtable slot 0)
namespace n001061d0 {
typedef kn::MemBlock Block;
typedef kn::MemoryAllocator Alloc;
// Allocates `size` bytes (rounded up to 16, plus a 16-byte block header) from allocator `m`: uses
// the gap after the last allocated block if it fits, else the first gap in the block list that
// does. Links the new block in and returns the memory after its header, or null.
void* func_001061d0(Alloc* m, u32 size) asm("func_001061d0");
void* func_001061d0(Alloc* m, u32 size) {
    Block* found = 0;
    u32 gap;
    size = ((size + 15) & ~15) + 16;
    Block* p = m->last;
    if (p) {
        u8* e = (u8*)p + p->size;
        gap = (u8*)p->next - e;
        if (gap >= size && e < m->end) found = p;
    }
    if (!found) {
        Block* endp = (Block*)m->end;
        for (p = &m->head; p != endp; p = p->next) {
            gap = (u8*)p->next - ((u8*)p + p->size);
            if (gap == size) { found = p; break; }
            if (size < gap) { found = p; break; }
        }
        if (!found) return 0;
    }
    Block* nb = (Block*)((u8*)found + found->size);
    nb->next = found->next;
    nb->prev = found;
    found->next = nb;
    nb->size = size;
    nb->owner = m;
    if (nb->next != (Block*)m->end) nb->next->prev = nb;
    m->last = nb;
    m->used += size;
    return nb + 1;
}
}  // namespace n001061d0

// ---- 001062b8 (gap: free, vtable slot 1)
namespace n001062b8 {
typedef kn::MemBlock Block;
typedef kn::MemoryAllocator Alloc;
void YS__FILE__walk_requests(void*, void*) asm("YS__FILE__walk_requests");
// Memory allocator: frees a block, unlinking it and lowering the used size.
void func_001062b8(Alloc* m, void* ptr) asm("func_001062b8");
void func_001062b8(Alloc* m, void* ptr) {
    Block* b = (Block*)ptr - 1;
    YS__FILE__walk_requests(b, (u8*)b + b->size);
    if (m->last == b) m->last = b->prev;
    m->used -= b->size;
    Block* n = ((Block*)ptr)[-1].next;
    if (n != (Block*)m->end) n->prev = b->prev;
    b->prev->next = n;
}
}  // namespace n001062b8

// ---- 00106340 (gap: heap size, vtable slot 2)
namespace n00106340 {
typedef kn::MemoryAllocator Alloc;
u32 func_00106340(Alloc* m) asm("func_00106340");
u32 func_00106340(Alloc* m) { return m->end - m->start; }
}  // namespace n00106340

// ---- 00106350 (gap: used size, vtable slot 3)
namespace n00106350 {
typedef kn::MemoryAllocator Alloc;
u32 func_00106350(Alloc* m) asm("func_00106350");
u32 func_00106350(Alloc* m) { return m->used; }
}  // namespace n00106350

// ---- 00106358 (from src/anon/auto80_199_queue.cpp)
namespace n00106358 {
extern u32 kn_memory_allocator_current asm("kn_memory_allocator_current");
u32 func_00106178(u32 a0, u32 a1) asm("func_00106178");
// Replaces the global memory allocator with a new one at `base`/`size`, destroying the
// old one.
u32 kn_memory_allocator_recreate_global(u32 base, u32 size) asm("kn_memory_allocator_recreate_global");
u32 kn_memory_allocator_recreate_global(u32 base, u32 size) {
    u32 old = kn_memory_allocator_current;
    u32 base_copy = base;
    u32 size_copy = size;

    if (old != 0) {
        kn::MemoryAllocator* m = (kn::MemoryAllocator*)old;
        m->vt->destroy(m);
    }

    u32 allocator = func_00106178(base_copy, size_copy);
    kn_memory_allocator_current = allocator;
    return allocator;
}
}  // namespace n00106358


// ---- 001063c0 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001063c0 {
u32 func_001063c0(u32 size, u32 allocator, u32 a2, u32 a3) asm("func_001063c0");
u32 func_001063c0(u32 size, u32 allocator, u32 a2, u32 a3) {
    kn::MemoryAllocator* m = (kn::MemoryAllocator*)allocator;
    return ((u32 (*)(kn::MemoryAllocator*, u32, u32, u32))m->vt->alloc)(m, size, 0u, a3);
}
}  // namespace n001063c0


// ---- 001063f0 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001063f0 {
u32 func_001063f0(u32 size, u32 allocator, u32 a2, u32 a3) asm("func_001063f0");
u32 func_001063f0(u32 size, u32 allocator, u32 a2, u32 a3) {
    kn::MemoryAllocator* m = (kn::MemoryAllocator*)allocator;
    return ((u32 (*)(kn::MemoryAllocator*, u32, u32, u32))m->vt->alloc)(m, size, 0u, a3);
}
}  // namespace n001063f0


// ---- 00106420 (from src/anon/tiny_auto80.cpp)
namespace n00106420 {
void func_00106420(u32, u32, u32, u32) asm("func_00106420");
// Frees a memory block back to the allocator that owns it.
void func_00106420(u32 ptr, u32 a1, u32 a2, u32 a3) asm("func_00106420");
void func_00106420(u32 ptr, u32 a1, u32 a2, u32 a3) {
    if (ptr != 0u) {
        kn::MemoryAllocator* m = ((kn::MemBlock*)ptr)[-1].owner;
        ((void (*)(kn::MemoryAllocator*, u32, u32, u32))m->vt->free)(m, ptr, a2, a3);
    }
}
}  // namespace n00106420


// ---- 00106450 (from src/anon/tiny_auto80_harvest_activity.cpp)
namespace n00106450 {
// Frees a memory block back to the allocator that owns it (second copy).
void func_00106450(u32 ptr, u32 a1, u32 a2, u32 a3) asm("func_00106450");
void func_00106450(u32 ptr, u32 a1, u32 a2, u32 a3) {
    if (ptr != 0u) {
        kn::MemoryAllocator* m = ((kn::MemBlock*)ptr)[-1].owner;
        ((void (*)(kn::MemoryAllocator*, u32, u32, u32))m->vt->free)(m, ptr, a2, a3);
    }
}
}  // namespace n00106450


// ---- 00106480 (gap: returns -1)
namespace n00106480 {
s32 func_00106480(void) asm("func_00106480");
s32 func_00106480(void) { return -1; }
}  // namespace n00106480

// ---- 00106488 (gap: returns -1)
namespace n00106488 {
s32 func_00106488(void) asm("func_00106488");
s32 func_00106488(void) { return -1; }
}  // namespace n00106488
