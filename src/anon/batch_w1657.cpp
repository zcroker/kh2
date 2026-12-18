/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system (libgcc unwind-dw2-fde.c (gcc 3.2, SN/EE build): FDE sorting and
 *   lookup).
 * Not in the current build list (no object file is made from it), so it is probably kept as a
 *   record of the earlier split.
 */
#include "../common/types.h"
// libgcc unwind-dw2-fde.c (gcc 3.2, SN/EE build): FDE sorting and lookup.
extern "C" {
struct W1657Fde { u32 length; s32 CIE_delta; u32 pc_begin[1]; };
struct W1657FdeVec { void* orig_data; u32 count; W1657Fde* array[1]; };
struct W1657Obj {
    u32 pc_begin; u32 tbase; u32 dbase;
    union { W1657Fde* single; W1657Fde** array; W1657FdeVec* sort; } u;
    union { struct { unsigned long sorted:1; unsigned long from_array:1; unsigned long mixed_encoding:1; unsigned long encoding:8; unsigned long count:21; } b; u32 i; } s;
    W1657Obj* next;
};
struct W1657Accu { W1657FdeVec* linear; W1657FdeVec* erratic; };
typedef int (*W1657FdeCmp)(W1657Obj*, W1657Fde*, W1657Fde*);
u32 classify_object_over_fdes(W1657Obj*, W1657Fde*);  // classify_object_over_fdes
void add_fdes(W1657Obj*, W1657Accu*, W1657Fde*);  // add_fdes
void fde_split(W1657Obj*, W1657FdeCmp, W1657FdeVec*, W1657FdeVec*);  // fde_split
int func_00100a78(W1657Obj*, W1657Fde*, W1657Fde*);  // fde_unencoded_compare
int fde_single_encoding_compare(W1657Obj*, W1657Fde*, W1657Fde*);  // fde_single_encoding_compare
int fde_mixed_encoding_compare(W1657Obj*, W1657Fde*, W1657Fde*);  // fde_mixed_encoding_compare
void* malloc(u32);  // malloc
void free(void*);  // free
u32 base_from_object(u8, W1657Obj*);  // base_from_object
s32 get_cie_encoding(u8*);  // get_cie_encoding
u8* fde_read_encoded_value_with_base(u8, u32, void*, u32*);  // read_encoded_value_with_base
W1657Fde* linear_search_fdes(W1657Obj*, W1657Fde*, void*);  // linear_search_fdes
void init_object(W1657Obj*);  // init_object
__attribute__((noreturn)) void abort(void);  // abort

#define SWAP(x, y) do { W1657Fde* tmp = x; x = y; y = tmp; } while (0)
// frame_heapsort: heap-sort an FDE vector with the given compare function.
void frame_heapsort(W1657Obj* ob, W1657FdeCmp fde_compare, W1657FdeVec* erratic);  // 0x00100c40: definition moved into src/libgcc/unwind-dw2-fde.c
#undef SWAP

static inline __attribute__((always_inline)) W1657Fde* binary_search_unencoded_fdes(W1657Obj* ob, void* pc)
{
    W1657FdeVec* vec = ob->u.sort;
    u32 lo, hi;
    for (lo = 0, hi = vec->count; lo < hi;) {
        u32 i = (lo + hi) / 2;
        W1657Fde* f = vec->array[i];
        u32 pc_begin = f->pc_begin[0];
        u32 pc_range = f->pc_begin[1];
        if ((u32)pc < pc_begin) hi = i;
        else if ((u32)pc >= pc_begin + pc_range) lo = i + 1;
        else return f;
    }
    return 0;
}

static inline __attribute__((always_inline)) W1657Fde* binary_search_single_encoding_fdes(W1657Obj* ob, void* pc)
{
    W1657FdeVec* vec = ob->u.sort;
    int encoding = ob->s.b.encoding;
    u32 base = base_from_object(encoding, ob);
    u32 lo, hi;
    for (lo = 0, hi = vec->count; lo < hi;) {
        u32 i = (lo + hi) / 2;
        W1657Fde* f = vec->array[i];
        u32 pc_begin, pc_range;
        u8* p;
        p = fde_read_encoded_value_with_base(encoding, base, f->pc_begin, &pc_begin);
        fde_read_encoded_value_with_base(encoding & 0x0F, 0, p, &pc_range);
        if ((u32)pc < pc_begin) hi = i;
        else if ((u32)pc >= pc_begin + pc_range) lo = i + 1;
        else return f;
    }
    return 0;
}

static inline __attribute__((always_inline)) W1657Fde* binary_search_mixed_encoding_fdes(W1657Obj* ob, void* pc)
{
    W1657FdeVec* vec = ob->u.sort;
    u32 lo, hi;
    for (lo = 0, hi = vec->count; lo < hi;) {
        u32 i = (lo + hi) / 2;
        W1657Fde* f = vec->array[i];
        u32 pc_begin, pc_range;
        u8* p;
        int encoding;
        encoding = get_cie_encoding((u8*)&f->CIE_delta - f->CIE_delta);
        p = fde_read_encoded_value_with_base(encoding, base_from_object(encoding, ob), f->pc_begin, &pc_begin);
        fde_read_encoded_value_with_base(encoding & 0x0F, 0, p, &pc_range);
        if ((u32)pc < pc_begin) hi = i;
        else if ((u32)pc >= pc_begin + pc_range) lo = i + 1;
        else return f;
    }
    return 0;
}

// search_object: find the FDE of ob that covers pc (sorting the object first if possible).
W1657Fde* search_object(W1657Obj* ob, void* pc);  // 0x00101388: definition moved into src/libgcc/unwind-dw2-fde.c

static inline __attribute__((always_inline)) int start_fde_sort(W1657Accu* accu, u32 count)
{
    u32 size;
    if (!count) return 0;
    size = sizeof(void*) + sizeof(u32) + sizeof(W1657Fde*) * count;
    if ((accu->linear = (W1657FdeVec*)malloc(size))) {
        accu->linear->count = 0;
        if ((accu->erratic = (W1657FdeVec*)malloc(size))) accu->erratic->count = 0;
        return 1;
    } else
        return 0;
}

static inline __attribute__((always_inline)) void fde_merge(W1657Obj* ob, W1657FdeCmp fde_compare, W1657FdeVec* v1, W1657FdeVec* v2)
{
    u32 i1, i2;
    W1657Fde* fde2;
    i2 = v2->count;
    if (i2 > 0) {
        i1 = v1->count;
        do {
            i2--;
            fde2 = v2->array[i2];
            while (i1 > 0 && fde_compare(ob, v1->array[i1 - 1], fde2) > 0) {
                v1->array[i1 + i2] = v1->array[i1 - 1];
                i1--;
            }
            v1->array[i1 + i2] = fde2;
        } while (i2 > 0);
        v1->count += v2->count;
    }
}

static inline __attribute__((always_inline)) void end_fde_sort(W1657Obj* ob, W1657Accu* accu, u32 count)
{
    W1657FdeCmp fde_compare;
    if (accu->linear && accu->linear->count != count) abort();  // abort
    if ((int)ob->s.b.mixed_encoding) fde_compare = fde_mixed_encoding_compare;
    else if ((int)ob->s.b.encoding == 0) fde_compare = func_00100a78;
    else fde_compare = fde_single_encoding_compare;
    if (accu->erratic) {
        fde_split(ob, fde_compare, accu->linear, accu->erratic);  // fde_split
        if (accu->linear->count + accu->erratic->count != count) abort();  // abort
        frame_heapsort(ob, fde_compare, accu->erratic);  // frame_heapsort
        fde_merge(ob, fde_compare, accu->linear, accu->erratic);
        free(accu->erratic);  // free
    } else {
        frame_heapsort(ob, fde_compare, accu->linear);  // frame_heapsort
    }
}

// init_object: count, collect and sort the FDEs of an object.
void init_object(W1657Obj* ob);  // 0x00101848: definition moved into src/libgcc/unwind-dw2-fde.c
}
