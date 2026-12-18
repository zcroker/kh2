// Tz::Crc: table-driven CRC-32 (poly 0x04c11db7) with its own allocator. Linked unit 0x2422b8-0x242478.
#include "../common/types.h"

struct ALLOCATOR;
struct ALLOCATOR_VT { void* (*alloc)(ALLOCATOR*, u32, void*); void (*free)(ALLOCATOR*, void*); };
struct ALLOCATOR { ALLOCATOR_VT* vt; };

extern "C" {
u32* func_001063f0(u32, ALLOCATOR*);
void func_00106450(u32*);
}

ALLOCATOR* tz_heap_allocator;
u32* tz_crc_table;
u32 tz_crc_value = 0xffffffff;

void Tz__Crc__MakeTable(void);
void set_global_crc_m1(void);

namespace Tz { struct Crc { static void Init(ALLOCATOR*); }; }

void Tz::Crc::Init(ALLOCATOR* a) {
    tz_heap_allocator = a;
    tz_crc_table = func_001063f0(1024, a);
    Tz__Crc__MakeTable();
    set_global_crc_m1();
}

void func_002422f0_impl(void) asm("_Z13Tz__Crc__Termv");
void func_002422f0_impl(void) {
    tz_heap_allocator = 0;
    u32* t = tz_crc_table;
    if (t != 0) {
        func_00106450(t);
        tz_crc_table = 0;
    }
}

void* tz_heap_alloc_caller(u32 size) {
    return tz_heap_allocator->vt->alloc(tz_heap_allocator, size, __builtin_return_address(0));
}

void tz_heap_free_if_set(void* p) {
    if (p) {
        tz_heap_allocator->vt->free(tz_heap_allocator, p);
    }
}

// Builds the CRC lookup table (polynomial 0x04C11DB7) used by the save data checksum.
void Tz__Crc__MakeTable(void) {
    u32 t2 = 0x04C10000u;
    u32 t1 = 0;
    u32 t3 = 0x80000000u;
    t2 = t2 | 0x1DB7u;
    do {
        u32 t4 = t1 << 24;
        u32 t6 = 0;
        do {
            u32 t7 = t4 & t3;
            if (t7 != 0) {
                t7 = t4 << 1;
                t4 = t7 ^ t2;
            } else {
                t4 = t4 << 1;
            }
            t6 += 1;
        } while (t6 < 255);
        u32 t15 = (u32)tz_crc_table;
        u32 t14 = t1 << 2;
        t1 += 1;
        t14 = t14 + t15;
        *(u32*)t14 = t4;
    } while (t1 < 256);
}

void set_global_crc_m1(void) { tz_crc_value = (u32)-1; }

u32 crc_byte_update(u8* p, s32 n)
{
    while (--n >= 0) {
        tz_crc_value = (tz_crc_value << 8) ^ tz_crc_table[(tz_crc_value >> 24) ^ *p++];
    }
    return ~tz_crc_value;
}
