/*
 * System overview: a crowd enemy group spawner (YS::CROWD_M_EX760::Create).
 * What it does in the game: spawns a group of crowd enemies at a position in an area: picks three
 *   free slots with a random number (an LCG), puts each member on the ground, creates its effect
 *   and returns the new group.
 * Globals: rand_state and the crowd tables around 0x1d497c0-0x1d498b0.
 * Build: -G0 -falign-functions=4. Connections: the EX660 crowd in unit_001c4dc8.cpp.
 */
// YS__CROWD_M_EX760__Create: spawner. Picks 3 distinct slots with the 0x10dcd LCG, then spawns one node per point.
// Notes: loop 1 uses the global seed directly (the libcall division lets loop.c keep it in a register);
// the in-loop locals (one, mul, inv, spread, base, e) are what loop.c hoists; lo is set before the
// unsigned-to-float branch so it stays in the loop.
// Unit flags: -G0 -falign-functions=4 (the next function starts on a 4-byte boundary, so no pad word here).
#include "../common/types.h"
extern "C" {
struct V1c51d8 {
    f32 x, y, z, w;
    V1c51d8& operator=(const V1c51d8& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    void zero() { asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this) : "memory"); }
} __attribute__((aligned(16)));
struct Iter1c51d8 { u8 data[80]; };
struct Bits1c51d8 {
    u32 w[1];
    Bits1c51d8() { w[0] = 0; }
    u32 test(s32 i) { s32 one = 1; return w[(u32)i >> 5] & (one << (i & 31)); }
    void set(s32 i) { w[(u32)i >> 5] |= 1 << (i & 31); }
};
struct Slot1c51d8 { V1c51d8 pos; s32 count; s32 f20; s32 f24; s32 f28; };
struct Node1c51d8 { u8 pad[82]; u8 slot; };
struct Grp1c51d8;
void* f1c51d8_alloc(u32) asm("func_001050d8");
void f1c51d8_ctor(Grp1c51d8*, void*) asm("YS__CROWD_M_EX760__CROWD_M_EX760");
struct Grp1c51d8 {
    u8 pad[2548];
    u8* pool;
    u8 pad2[2560 - 2552];
    static void* operator new(unsigned int n) { return f1c51d8_alloc(n); }
    Grp1c51d8(void* area) { f1c51d8_ctor(this, area); }
};
extern s32 D_01d498a4;
extern s32 D_01d498b0;
extern s32 D_00351cc0;
extern s32 D_00351670;
extern s32 D_00351674;
extern Slot1c51d8 D_00351680[];
extern u32 rand_state;
extern u8 D_01d497c0[];
extern u8 D_01d497d0[];
extern u8 D_01d497e0[];
void copy_2quads_and_ratio(Iter1c51d8*, V1c51d8*, u8*, s32);
Grp1c51d8* YS__CROWDOBJ__Search(void*);
s32 YS__MASSOBJ__APPEAR_ITER__exec(Iter1c51d8*, V1c51d8*, s32);
void YS__BG__GetGroundPos(V1c51d8*, V1c51d8*, s32, f32, f32);
f32 func_002f8870(f32);
Node1c51d8* YS__SIZEBLOCK__alloc(u8*, s32, void*);
void YS__CROWDEFFECT__CROWDEFFECT(Node1c51d8*, u8*, V1c51d8*, u8*);
void spawner_node_set_state_fn(Node1c51d8*);
// Spawns a group of crowd enemies at `pos` in `area`: picks free slots with a
// random number, puts them on the ground and creates their effect. Returns
// the new group.
Grp1c51d8* YS__CROWD_M_EX760__Create(void* area, V1c51d8* pos)
{
    Iter1c51d8 it;
    copy_2quads_and_ratio(&it, pos, D_01d497c0, 30);
    Bits1c51d8 used;
    Bits1c51d8* ub = &used;
    Grp1c51d8* g;
    g = YS__CROWDOBJ__Search(area);
    if (!g) {
        g = new Grp1c51d8(area);
        D_01d498a4 = 0;
        D_01d498b0 = 0;
        D_00351cc0 = 0;
        D_00351670 = 0;
        D_00351674 = 0;
    }
    Slot1c51d8* sl = &D_00351680[D_00351cc0];
    sl->f28 = 0;
    sl->count = 0;
    sl->f20 = 0;
    sl->pos.zero();
    D_00351680[D_00351cc0].pos = *pos;
    s32 k;
    for (s32 i = 0; i < 3; i++) {
        do {
            rand_state *= 0x10dcd;
            u64 s64 = rand_state;
            k = (s32)(s64 / 0x8888889);
        } while (ub->test(k));
        ub->set(k);
    }
    f32 range = 10.0f;
    u8* pool = g->pool;
    V1c51d8 out;
    for (k = 0; YS__MASSOBJ__APPEAR_ITER__exec(&it, &out, 1); k++) {
        YS__BG__GetGroundPos(&out, &out, 4, 1000.0f, 200.0f);
        if (func_002f8870(pos->y - out.y) <= range) {
            u8* tbl;
            if (ub->test(k)) {
                f32 lo = 50.0f;
                u32 mul = 0x10dcd;
                rand_state *= mul;
                f32 r = (f32)rand_state;
                f32 inv = 2.3283064e-10f;
                f32 spread = 150.0f;
                f32 base = 115.2f;
                r = r * inv * spread;
                u8* e = D_01d497e0;
                out.y -= lo + r + base;
                tbl = e;
            } else {
                out.y -= 115.2f;
                tbl = D_01d497d0;
            }
            Node1c51d8* n = YS__SIZEBLOCK__alloc(pool + 20, 96, __builtin_return_address(0));
            YS__CROWDEFFECT__CROWDEFFECT(n, pool, &out, tbl);
            n->slot = D_00351cc0;
            D_01d498a4++;
            D_00351680[D_00351cc0].count++;
            spawner_node_set_state_fn(n);
        }
    }
    D_00351cc0++;
    return g;
}


}
