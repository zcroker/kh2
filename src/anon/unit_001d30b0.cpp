/*
 * System overview: an event camera follower (YS::EVENT_CAMERA) and a small table registry.
 * What it does in the game: YS::EVENT_CAMERA::make_matrix builds an event camera matrix from its
 *   target object's position (when the object exists), with a command setter; the registry keeps up
 *   to three tables of 96-byte entries: find the slot holding a table, binary-search all three for
 *   a key, and step to the next entry across them.
 * Globals: D_003216a8, D_003216b8 (the registry slots).
 */
#include "../common/types.h"
#include <stddef.h>

// 0x1d30b0-0x1d35e0: a registry of up to three 96-byte-entry tables (searched by key), plus a
// camera-matrix follower and its command setter.

typedef unsigned int Q1d3148 __attribute__((mode(TI)));
struct V1d3148 {
    union { Q1d3148 q; f32 f[4]; };
    V1d3148& operator=(const V1d3148& o) {
        // 128-bit lq/sq copy: hand-written asm in the original
        if (this != &o) asm volatile("lq $8,0(%1)\n\tsq $8,0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};
struct M1d3148 {
    Q1d3148 r[3];
    V1d3148 t;
    M1d3148& operator=(const M1d3148& o) {
        // 128-bit lq/sq matrix copy: hand-written asm in the original
        if (this != &o) {
            asm volatile("lq $8,0(%1)\n\tlq $9,16(%1)\n\tlq $10,32(%1)\n\tlq $11,48(%1)\n\tsq $8,0(%0)\n\tsq $9,16(%0)\n\tsq $10,32(%0)\n\tsq $11,48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        }
        return *this;
    }
};
struct O1d3148 { s32 state; u8* obj; u8 pad[8]; M1d3148 m; };

// Head of an event table / 96-byte-entry table: the entries follow at +8.
struct Tbl1d30b0 { u32 field_0; s32 count; };
typedef char check_Tbl1d30b0_count[(offsetof(Tbl1d30b0, count) == 4) ? 1 : -1];

struct Registry {
    u8* slot[3];
    Registry();
};

extern "C" {
u8 func_002fd248_u8(u32, void*, u32, u32, void*) asm("bsearch");  // bsearch
u32 bsearch(u32, u8*, u32, u32, void*);
extern u32 D_003216a8;
extern u8 D_003216b8[];
extern u8* D_00350cc8;
extern u8* D_00350ccc;
s32 YS__OBJ__is_exist(u8*);
V1d3148* YS__OBJ__get_pos(u8*);
s32 func_001dc9e0(u8*);
V1d3148* func_001dc5f8(u8*);
}

static u8* sys_evtp __attribute__((aligned(4)));
static Registry D_01d5ba10 __attribute__((aligned(4)));

extern "C" {

void sys_table_set_evtp(u8* d) { sys_evtp = d; }

u8 event_table_bsearch(u32 a) {
    u8* d = sys_evtp;
    return func_002fd248_u8(a, d + 8, (u32)((Tbl1d30b0*)d)->count, 8, &D_003216a8);
}

void store_pair(u32* p, u32 a, u32 b) {
    p[0] = a;
    p[1] = b;
}

struct Cmd1d3108 { s32 type; u8 pad[12]; M1d3148 m; };
void func_001d3108(Cmd1d3108* c, const M1d3148* m) {
    c->type = 6;
    c->m = *m;
}

// Builds the matrix of an event camera from its target object's position (when the
// object exists).
void YS__EVENT_CAMERA__make_matrix(O1d3148* o) {
    switch (o->state) {
    case 2:
        if (YS__OBJ__is_exist(o->obj)) o->m = *(M1d3148*)(o->obj + 1712);
        o->state = 0;
        break;
    case 3:
        if (YS__OBJ__is_exist(o->obj)) o->m = *(M1d3148*)(o->obj + 64);
        o->state = 7;
    case 7:
        if (!YS__OBJ__is_exist(o->obj)) {
            o->state = 0;
            break;
        }
        (o->m.t = *YS__OBJ__get_pos(o->obj)).f[3] = 1.0f;
        break;
    case 4:
        if (YS__OBJ__is_exist(D_00350cc8)) o->m = *(M1d3148*)(D_00350cc8 + 64);
        o->state = 8;
    case 8:
        if (!D_00350ccc || !func_001dc9e0(D_00350ccc)) {
            o->state = 0;
            break;
        }
        (o->m.t = *func_001dc5f8(D_00350ccc)).f[3] = 1.0f;
        break;
    }
}

void YS__EVENT_CAMERA__replace(u8* a0, u32 a1, u32 a2) {
    if ((u32)((O1d3148*)a0)->obj == a1) ((O1d3148*)a0)->obj = (u8*)a2;
}

}

Registry::Registry() {
    u8** p = slot;
    s32 i = 2;
    do {
        *p = 0;
        i--;
        p++;
    } while (i >= 0);
}

extern "C" {

// Finds the slot holding a value among the 3 registry slots.
u8** registry96_find_slot(Registry* r, u8* v) {
    u8** p = r->slot;
    for (s32 i = 0; i < 3; i++) {
        if (*p == v) return p;
        p++;
    }
    return 0;
}

void func_001d3380(void*) {}
void registry96_on_add_nop(void*) {}

u8* registry96_add(u8* a) {
    u8** r = registry96_find_slot(&D_01d5ba10, 0);
    registry96_on_add_nop(a);
    *r = a;
    return a;
}

void registry96_remove(u8* a) {
    *registry96_find_slot(&D_01d5ba10, a) = 0;
}

// Searches the three 96-byte entry tables for `key` (binary search) and returns the
// first hit or 0.
u32 registry96_bsearch(u32 key) {
    u8** pp = D_01d5ba10.slot;
    for (s32 i = 0; i < 3; i++) {
        u8* e = *pp++;
        if (e) {
            u32 v = bsearch(key, e + 8, (u32)((Tbl1d30b0*)e)->count, 96, D_003216b8);
            if (v) return v;
        }
    }
    return 0;
}

// Steps through a table of 96-byte entries.
u8* table96_next(u8* p, u8* cur) {
    if (!cur) return p + 8;
    if (cur == p + 8 + (((Tbl1d30b0*)p)->count - 1) * 96) return 0;
    return cur + 96;
}

s32 table96_contains_ptr(u8* t, u8* p);

// Returns the entry after `p` in the three 96-byte entry tables (the first entry when
// `p` is 0), or 0.
u8* registry96_next_entry(u8* p) {
    u8** t = D_01d5ba10.slot;
    s32 i;
    for (i = 0; i < 3; i++, t++) {
        if (*t && (!p || table96_contains_ptr(*t, p))) {
            p = table96_next(*t, p);
            if (p) return p;
        }
    }
    return 0;
}

s32 table96_contains_ptr(u8* t, u8* p) {
    if (p < t + 8) return 0;
    return p < t + ((Tbl1d30b0*)t)->count * 96 + 8;
}

}
