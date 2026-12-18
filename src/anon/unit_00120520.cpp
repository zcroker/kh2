/*
 * System overview: model helpers in libkn, kn::ModelSKL (skinned models) and kn::ModelBG (map
 * models).
 * What it does in the game: shows and hides model parts, sets display flags, textures and
 * texture fades, turns "stealth" (see-through) mode on and off, gives the bone hierarchy and DMA
 * tag buffer size, and draws a BG model on a shadow.
 * Main functions: kn::ModelSKL (showPart/hidePart, setDisplayFlag, setTexture, setTexfade,
 * setStealth/resetStealth, getHrc, getDMATagBufferSize/setDMATagBuffer, getShadowData),
 * kn::ModelBG (drawOnShadow, drawCommon), GS alpha/test setup per blend mode.
 * Connections: called by YS::OBJ drawing code; the rest of kn::Model is in the other libkn units.
 */
// Linked unit 0x00120520-0x00121cc8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "unit_00120520_structs.hpp"

// 00120520 (gap function, not written before)
namespace g00120520 {
u32 kn__ModelBG__drawCommon(u32, u32, u32, u32, u32, u8, u32) asm("kn__ModelBG__drawCommon");
u32 func_00120520(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u8 a6, u32 a7) asm("func_00120520");
struct NoTail { ~NoTail() {} };
u32 func_00120520(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u8 a6, u32 a7) {
    NoTail nt;
    return kn__ModelBG__drawCommon(a0, a1, a3, a4, a5, a6, a7);
}
}  // namespace g00120520

// 00120550 (was src/anon/tiny_auto80_solver.cpp)
namespace n00120550 {
u32 kn__ModelBG__drawCommon(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z23kn__ModelBG__drawCommonjjjjjjjj");
// Draws a background model onto the shadow buffer.
/*TARGET 00120550*/
u32 kn__ModelBG__drawOnShadow(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z25kn__ModelBG__drawOnShadowjjjjjjjj");
u32 kn__ModelBG__drawOnShadow(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r6 = r7;
    r7 = r8;
    r9 = (u32)(r9 & 0x00ffu);
    r8 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelBG__drawCommon)(r4, r5, r6, r7, r8, r9, r10, r11);
    if (r2 != 0) {
        return r2;
    }
    return r2;
}
}  // namespace n00120550

// 00120578 (gap function, not written before)
namespace g00120578 {
struct E { u32 a; u16 b; u16 fl; u32 c; u16 d; u16 e; };
struct H { u8 pad[16]; u16 cnt; u8 pad2[6]; u32 f24; u8 pad3[4]; E e[1]; };
struct O { void* vt; H* h; };
// Sum of the part sizes of the visible parts.
u32 func_00120578(O* o, s8* vis) asm("func_00120578");
u32 func_00120578(O* o, s8* vis) {
    H* h = o->h;
    u32 r = 0;
    for (s32 i = 0; i < h->cnt; i++)
        if (vis[i]) r += h->e[i].e;
    return r;
}
}  // namespace g00120578


// 001205c0 (gap function, not written before)
namespace g001205c0 {
struct E { u32 a; u16 b; u16 fl; u32 c; u32 g; };
struct H { u8 pad[24]; u32 f24; u8 pad2[4]; struct E e[1]; };
struct O { void* vt; struct H* h; };
// Adds up a count (the high halfword of each entry's flags) over all non-hidden entries
// of the model groups listed in `list` (ended by -1). Returns the total, probably a
// vertex or packet count.
u32 func_001205c0(struct O* o, s16* list) asm("func_001205c0");
u32 func_001205c0(struct O* o, s16* list) {
    struct H* h = o->h;
    u32 r = 0;
    short k;
    if (*list != -1) {
        u32* tbl = (u32*)((u8*)h + h->f24);
        while ((k = *list++) != -1) {
            s16* p;
            for (p = (s16*)((u8*)h + tbl[k & 0x7fff]); *p >= 0; p++) {
                s32 j = *p; struct E* e = (struct E*)((u32)(j << 4) + (u32)h + 32);
                u32 t = e->g & 1;
                if (t) continue;
                r += ((u16*)&e->g)[1];
            }
        }
    }
    return r;
}
}  // namespace g001205c0

// 00120648 (was src/anon/batch_w64.cpp)
namespace n00120648 {
// 0x0010f6f8: definition moved into src/anon/unit_0010f338.cpp

// ---------------------------------------------------------------------------
void kn__Model__ctor(void*) asm("kn__Model__ctor");
// obj_ctor_347940
extern char kn_model_skl_vtable[] asm("kn_model_skl_vtable");
struct Entry20648 { u32 b0 : 1; u32 m : 28; u32 b29 : 1; u32 hi : 2; u32 pad[7]; };
struct Hdr20648 { u8 pad[0x1c]; s32 n; Entry20648 e[1]; };
/*TARGET 00120648*/
// Constructor: base ctor, vtable, then collect flag bits from the entry list.
void kn__ModelSKL__ctor_base(u8* self) asm("kn__ModelSKL__ctor_base");
// Constructor: base ctor, vtable, then collect flag bits from the entry list.
void kn__ModelSKL__ctor_base(u8* self) {
    kn__Model__ctor(self);  // obj_ctor_347940
    Hdr20648* h = (Hdr20648*)((KnModelSKL*)self)->data;
    *(u32*)self = (u32)kn_model_skl_vtable;
    for (s32 i = 0; i < h->n; i++) {
        if (h->e[i].b0) ((KnModelSKL*)self)->flags |= 1;
        if (h->e[i].b29) ((KnModelSKL*)self)->flags |= 2;
    }
}
}  // namespace n00120648

// 001206e0 (was src/anon/batch_w65.cpp)
namespace n001206e0 {
// Constructor: base init, vtable, then collect flag bits 0 / 29 of each 32-byte entry.
struct FlagEnt { u32 f; u32 x[7]; };
struct FlagHdr { u8 pad[28]; s32 n; FlagEnt e[1]; };
void kn__Model__ctor(void*) asm("kn__Model__ctor");
// obj_ctor_347940
extern u8 kn_model_skl_vtable[] asm("kn_model_skl_vtable");
// Skeleton model constructor: builds the base model, sets its vtable and collects two
// flags from its bone flag table.
/*TARGET 001206e0*/
void kn__ModelSKL__ctor(u32* p) asm("kn__ModelSKL__ctor");
void kn__ModelSKL__ctor(u32* p) {
    kn__Model__ctor(p);  // obj_ctor_347940
    p[0] = (u32)kn_model_skl_vtable;
    FlagHdr* d = (FlagHdr*)p[1];
    s32 i;
    for (i = 0; i < d->n; i++) {
        u32 m = d->e[i].f & 1;
        if (m) p[3] |= 1;
        m = d->e[i].f >> 29 & 1;
        if (m) p[3] |= 2;
    }
}
}  // namespace n001206e0

// 00120778 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00120778 {
u32 kn__Model__dtor_base(u32, u32, u32, u32) asm("_Z20kn__Model__dtor_basejjjj");
extern u8 kn_model_skl_vtable asm("kn_model_skl_vtable");
// Skeleton model destructor (base variant): restores its vtable and runs the model destructor.
/*TARGET 00120778*/
u32 kn__ModelSKL__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23kn__ModelSKL__dtor_basejjjj");
u32 kn__ModelSKL__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_model_skl_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_0011ee58)(u32, u32, u32, u32) = kn__Model__dtor_base;
    r2 = fp_call4_0011ee58(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00120778

// 001207a0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n001207a0 {
u32 kn__Model__dtor_base(u32, u32, u32, u32) asm("_Z20kn__Model__dtor_basejjjj");
extern u8 kn_model_skl_vtable asm("kn_model_skl_vtable");
// Skeleton model destructor: restores its vtable and runs the model destructor.
/*TARGET 001207a0*/
u32 kn__ModelSKL__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18kn__ModelSKL__dtorjjjj");
u32 kn__ModelSKL__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&kn_model_skl_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_0011ee58)(u32, u32, u32, u32) = kn__Model__dtor_base;
    r2 = fp_call4_0011ee58(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001207a0

// 001207c8 (was src/anon/batch_w13.cpp)
namespace n001207c8 {
void kn__Model__dtor_base(void*) asm("kn__Model__dtor_base");
// set_vtbl_347940
void func_00106420(void*) asm("func_00106420");
extern u8 kn_model_skl_vtable asm("kn_model_skl_vtable");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
// Skeleton model destructor.
/*TARGET 001207c8*/
void kn__ModelSKL__dtor_delete(void** p) asm("kn__ModelSKL__dtor_delete");
void kn__ModelSKL__dtor_delete(void** p) {
    *p = &kn_model_skl_vtable;
    kn__Model__dtor_base(p);  // set_vtbl_347940
    func_00106420(p);
}
}  // namespace n001207c8

// 00120800 (was src/anon/tiny_leaf_more.cpp)
namespace n00120800 {
/*TARGET 00120800*/
// 0x00112720: definition moved into src/anon/unit_001117d8.cpp

u32 kn__ModelSKL__getShadowData(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27kn__ModelSKL__getShadowDatajjjj");
// 0x00112720: definition moved into src/anon/unit_001117d8.cpp

u32 kn__ModelSKL__getShadowData(u32 a0, u32 a1, u32 a2, u32 a3) {  // obj_get_sub_ptr_by12
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r2 = (u32)((KnModelSKL*)r4)->data;
    r15 = ((KnSklData*)r2)->shadow_ofs;
    r2 = (u32)(r2 + r15);
    if (r15 == 0u) r2 = 0u;
    return r2;
}
}  // namespace n00120800

// 00120818 (gap function, not written before)
namespace g00120818 {
struct V {
    f32 x, y, z, w;
    V& operator=(const V& s) { if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
struct Ext { u8 pad[16]; V a; V b; };
typedef KnSklData H;
struct O { void* vt; H* h; };
static inline u8* Ext(O* o) { return (u8*)o->h + o->h->ext_ofs; }
f32 func_00120818(O* o) asm("func_00120818");
struct ExtF { u8 pad_00[0x110]; f32 field_110; };
f32 func_00120818(O* o) { return ((ExtF*)Ext(o))->field_110; }
// Copies the model's two stored vectors (probably its bounding box) out.
void func_00120830(O* o, V* a, V* b) asm("func_00120830");
void func_00120830(O* o, V* a, V* b) {
    V* s = (V*)Ext(o);
    if (a != s) *a = *s;
    s++;
    if (b != s) *b = *s;
}
f32 func_00120868(O* o, s32 i) asm("func_00120868");
f32 func_00120868(O* o, s32 i) { H* h = o->h; f32* f = (f32*)((u8*)h + h->ext_ofs + 32); return f[i]; }
u32 func_00120888(O* o, s32 i) asm("func_00120888");
u32 func_00120888(O* o, s32 i) { return ((u32*)(Ext(o) + 48))[i]; }
u32 func_001208a8(O* o) asm("func_001208a8");
u32 func_001208a8(O* o) { return o->h->field_10; }
}  // namespace g00120818

// 001208b8 (was src/anon/tiny_auto80_queue.cpp)
namespace n001208b8 {
// Returns the bone hierarchy data of a skeleton model, or 0 when it has none.
/*TARGET 001208b8*/
u32 kn__ModelSKL__getHrc(u8* a0) asm("_Z20kn__ModelSKL__getHrcPh");
u32 kn__ModelSKL__getHrc(u8* a0) {
    u32 t6 = *(u32*)a0;
    u32 (*fn)(u8*) = *(u32 (**)(u8*))(t6 + 0x1c);
    u32 s0 = (u32)((KnModelSKL*)a0)->data;
    u32 v0 = fn(a0);
    u32 t7 = 0;
    if (v0 != 0) {
        u32 t8 = ((KnSklData*)s0)->hrc_ofs;
        t7 = s0;
        t7 += t8;
    }
    return t7;
}
}  // namespace n001208b8

// 001208f8 (was src/anon/batch_w2384.cpp)
namespace n001208f8 {
s32 kn__ModelSKL__getShadowData(void*) asm("kn__ModelSKL__getShadowData");
// Size of one packed table: header count at +0x1c, 32-byte entries from +0x34,
// each pointing at a list whose negative entries take two slots.
static inline __attribute__((always_inline)) s32 tableSize(u8* p) {
    s32 n = ((KnSklData*)p)->n;
    s32 c = 0;
    s32 i;
    for (i = 0; i < n; i++) {
        s32* q = (s32*)(p + ((KnSklData*)p)->e[i].list_ofs);
        s32 m = *q;
        c++;
        if (m > 0) {
            s32 k = c;
            s32* e = q + 1;
            s32 j = m;
            do {
                if (*e < 0) k += 2; else k += 1;
                e++;
            } while (--j);
            c = k;
        }
        c += 2;
    }
    return c * 16 + ((n * 4 + 15) & ~15);
}
/*TARGET 001208f8*/
// Total size of the object's main table plus its optional second table.
s32 kn__ModelSKL__getDMATagBufferSize(void* a0) asm("kn__ModelSKL__getDMATagBufferSize");
// Total size of the object's main table plus its optional second table.
s32 kn__ModelSKL__getDMATagBufferSize(void* modelSKL) {
    u8* s = (u8*)((KnModelSKL*)modelSKL)->data;
    s32 o = kn__ModelSKL__getShadowData(modelSKL);
    s32 r = tableSize(s);
    if (o) r += tableSize((u8*)o);
    return r;
}
}  // namespace n001208f8

// 00120a20 (was src/anon/batch_w3801_nsamam.cpp)
namespace n00120a20 {
struct Pk120a20 { u32 addr; };
struct Ent120a20 { u16 qwc; u8 pad[2]; s32 off; s32 a; s32 b; };
struct Lst120a20 { s32 n; s32 ids[1]; };
struct Grp120a20 { u8 pad[16]; s32 ent; s32 lst; u8 pad2[8]; };
struct Mdl120a20 { u8 pad[28]; s32 count; Grp120a20 grp[1]; };
struct Obj120a20 { u8 pad[4]; Mdl120a20* mdl; };
struct Tx120a20 { u8 pad[44]; u32 addr[1]; };
Mdl120a20* kn__ModelSKL__getShadowData(Obj120a20*) asm("kn__ModelSKL__getShadowData");
void kn__Vif1PacketBuffer__addRefPacket_2(Pk120a20*, u32, s32, s32, s32) asm("kn__Vif1PacketBuffer__addRefPacket_2");
void entry16_init_flag16(Pk120a20*, s32, u32, s32) asm("entry16_init_flag16");
void entry16_init_flag96(Pk120a20*, s32, u32, s32) asm("entry16_init_flag96");
/*TARGET 00120a20*/
/* Builds the DMA packet for a model and its second model group list. */
u32 kn__ModelSKL__setDMATagBuffer(Obj120a20* o, Tx120a20* tx, u32* outs, u32 addr, s32 n) asm("kn__ModelSKL__setDMATagBuffer");
/* Builds the DMA packet for a model and its second model group list. */
u32 kn__ModelSKL__setDMATagBuffer(Obj120a20* o, Tx120a20* tx, u32* outs, u32 addr, s32 n)
{
    Mdl120a20* m = o->mdl;
    Mdl120a20* m2 = kn__ModelSKL__getShadowData(o);
    Pk120a20 p;
    s32 i, j;
    p.addr = addr;
    for (i = 0; i < m->count; i++) {
        outs[i] = p.addr;
        Ent120a20* e = (Ent120a20*)((u8*)m + m->grp[i].ent);
        Lst120a20* l = (Lst120a20*)((u8*)m + m->grp[i].lst);
        kn__Vif1PacketBuffer__addRefPacket_2(&p, (u32)m + e->off, e->qwc, e->a, e->b);
        e++;
        for (j = 0; j < l->n; j++) {
            s32 t = l->ids[j];
            if (t < 0) {
                entry16_init_flag16(&p, 0, 0x17000000, 0);
                e++;
                kn__Vif1PacketBuffer__addRefPacket_2(&p, (u32)m + e->off, e->qwc, e->a, e->b);
                e++;
            } else {
                kn__Vif1PacketBuffer__addRefPacket_2(&p, tx->addr[n] + t * 64, 4, e->a, e->b);
                e++;
            }
        }
        entry16_init_flag96(&p, 0, 0x17000000, 0);
    }
    if (m2) {
        for (i = 0; i < m2->count; i++) {
            outs[m->count + i] = p.addr;
            Ent120a20* e = (Ent120a20*)((u8*)m2 + m2->grp[i].ent);
            Lst120a20* l = (Lst120a20*)((u8*)m2 + m2->grp[i].lst);
            kn__Vif1PacketBuffer__addRefPacket_2(&p, (u32)m2 + e->off, e->qwc, e->a, e->b);
            e++;
            for (j = 0; j < l->n; j++) {
                s32 t = l->ids[j];
                if (t < 0) {
                    entry16_init_flag16(&p, 0, 0x17000000, 0);
                    e++;
                    kn__Vif1PacketBuffer__addRefPacket_2(&p, (u32)m2 + e->off, e->qwc, e->a, e->b);
                    e++;
                } else {
                    kn__Vif1PacketBuffer__addRefPacket_2(&p, tx->addr[n] + t * 64, 4, e->a, e->b);
                    e++;
                }
            }
            entry16_init_flag96(&p, 0, 0x17000000, 0);
        }
    }
    return p.addr;
}
}  // namespace n00120a20

// 00120cf0 (was src/anon/perm_00120cf0.cpp)
namespace n00120cf0 {
typedef struct B120cf0 B120cf0;
typedef struct S120cf0 S120cf0;
typedef struct VT120cf0 VT120cf0;
typedef struct S120cf0 S120cf0;
typedef struct VT120cf0 VT120cf0;
typedef struct B120cf0 B120cf0;
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
struct VT120cf0
{
  void *f[12];
  s32 (*count)(S120cf0 *);
};
struct S120cf0
{
  VT120cf0 *vt;
};
union U120cf0
{
  u32 u;
  VT120cf0 *v;
};
struct B120cf0
{
  u8 pad[0x108];
  U120cf0 base;
  U120cf0 mid;
};
u32 kn__ModelSKL__setDMATagBuffer(S120cf0 *, B120cf0 *, u32, u32, s32) asm("kn__ModelSKL__setDMATagBuffer");
// Skeleton model: lays out the DMA tag buffers for the model's bones in the given
// memory.
/*TARGET 00120cf0*/
void kn_modelskl_setup_dma_tag_buffers(S120cf0 *s, B120cf0 *b, u32 base) asm("kn_modelskl_setup_dma_tag_buffers");
void kn_modelskl_setup_dma_tag_buffers(S120cf0 *s, B120cf0 *b, u32 base)
{
  U120cf0 new_var2;
  u32 end;
  b->base.u = base;
  b->mid.u = b->base.u + (s->vt->count(s) * 4);
  end = ((b->mid.u + (s->vt->count(s) * 4)) + 15) & (~15);
  base = kn__ModelSKL__setDMATagBuffer(s, b, b->base.u, end, 0);
  kn__ModelSKL__setDMATagBuffer(s, b, (new_var2 = b->mid).u, base, 1);
}
}  // namespace n00120cf0

// 00120d90 (gap function, not written before)
namespace g00120d90 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V {
    f32 x, y, z, w;
    V& operator=(const V& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
struct Alloc {
    virtual u8* alloc(u32 size, void* ra);
};
struct Part { u8 pad[16]; V a; V b; V c; };
struct Hdr { u8 pad[16]; u16 cnt; u8 pad2[2]; u32 parts; };
struct Mdl {
    virtual void f0(); virtual void f1(); virtual s32 f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual s32 size();
    Hdr* hdr;
};
struct Obj {
    u8 pad0[16];
    Alloc* al;
    u8 pad1[8];
    V* p28;
    V* p32;
    V* p36;
    u8* p40;
    u8* p44;
    u8* p48;
    u8 pad2[260 - 52];
    u8* vis;
};
void obj_clear_16_onwards(Obj*) asm("obj_clear_16_onwards");
void kn_modelskl_setup_dma_tag_buffers(Mdl*, Obj*, u8*) asm("kn_modelskl_setup_dma_tag_buffers");
void obj_init_and_call(Mdl*, Obj*) asm("obj_init_and_call");
// Creates the model object of a skinned model: allocates it with `al`, sets up the parts
// and the DMA tag buffers. Returns the new object.
Obj* func_00120d90(Mdl* mdl, Alloc* al) asm("func_00120d90");
Obj* func_00120d90(Mdl* mdl, Alloc* al)
{
    s32 i = 0;
    Hdr* h = mdl->hdr;
    u32 off = (mdl->size() + 15) & ~15;
    u32 sz = off + mdl->f2() * 2;
    void* ra = __builtin_return_address(0);
    Obj* o = (Obj*)al->alloc(sz + h->cnt * 48 + 304, ra);
    obj_clear_16_onwards(o);
    o->vis = (u8*)o + 304;
    for (i = 0; i < mdl->size(); i++) o->vis[i] = 1;
    V* p = (V*)(o->vis + off);
    o->p28 = p;
    p += h->cnt;
    o->p32 = p;
    p += h->cnt;
    o->p36 = p;
    Part* e = (Part*)((u8*)h + h->parts);
    for (i = 0; i < h->cnt; i++) {
        o->p28[i] = e[i].a;
        o->p32[i] = e[i].b;
        o->p36[i] = e[i].c;
    }
    u8* q = al->alloc(h->cnt * 192, __builtin_return_address(0));
    o->p40 = q;
    q += h->cnt * 64;
    o->p44 = q;
    q += h->cnt * 64;
    o->al = al;
    o->p48 = q;
    kn_modelskl_setup_dma_tag_buffers(mdl, o, (u8*)(o->p36 + h->cnt));
    obj_init_and_call(mdl, o);
    return o;
}
#undef QCOPY
}  // namespace g00120d90

// 00120fd0 (gap function, not written before)
namespace g00120fd0 {
u32 kn__Model__destroyModelObj(u32, u32, u32) asm("kn__Model__destroyModelObj");
u32 func_00120fd0(u32 a0, u32 a1, u32 a2) asm("func_00120fd0");
u32 func_00120fd0(u32 a0, u32 a1, u32 a2) {
    return kn__Model__destroyModelObj(a0, a1, a2);
}
}  // namespace g00120fd0

// 00120fe8 (gap function, not written before)
namespace g00120fe8 {
typedef unsigned int u128 __attribute__((mode(TI)));
struct Vq { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Mtx {
    Vq r[4];
    Mtx& operator=(const Mtx& s) {
        if (this != &s)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&s) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Pose { u8 pad[4]; s16 parent; u8 pad2[10]; Vq scale; Vq rot; Vq trans; };
struct Mdl {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual s32 count(); virtual Pose* poses();
};
struct Obj { u8 pad[40]; Mtx* local; Mtx* world; };
void fmatrix_set_identity(Mtx*) asm("fmatrix_set_identity");
void func_0011b7b0(Mtx*, const Vq*) asm("func_0011b7b0");
static inline void Scale(Mtx* m, const Vq* s) {
    asm volatile("lqc2 $vf4, 0(%1)\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\t"
                 "vmulx.xyzw $vf1, $vf1, $vf4x\n\tvmuly.xyzw $vf2, $vf2, $vf4y\n\tvmulz.xyzw $vf3, $vf3, $vf4z\n\t"
                 "sqc2 $vf1, 0(%0)\n\tsqc2 $vf2, 16(%0)\n\tsqc2 $vf3, 32(%0)" : : "r"(m), "r"(s) : "memory");
}
static inline void Translate(Mtx* m, const Vq* t) {
    asm volatile("lqc2 $vf1, 48(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 48(%0)"
                 : : "r"(m), "r"(t) : "memory");
}
static inline void Mul(Mtx* d, const Mtx* a, const Mtx* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
                 "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
// Builds every part's local matrix (scale, rotation, translation) and its world matrix.
void func_00120fe8(Mdl* mdl, Obj* o) asm("func_00120fe8");
void func_00120fe8(Mdl* mdl, Obj* o)
{
    Pose* ps = mdl->poses();
    s32 n = mdl->count();
    for (s32 i = 0; i < n; i++) {
        Pose* p = &ps[i];
        fmatrix_set_identity(&o->local[i]);
        Scale(&o->local[i], &p->scale);
        func_0011b7b0(&o->local[i], &p->rot);
        Translate(&o->local[i], &p->trans);
        if (p->parent < 0) {
            o->world[i] = o->local[i];
        } else {
            Mtx* d = &o->world[i];
            Mtx t;
            Mul(&t, &o->world[p->parent], &o->local[i]);
            *d = t;
        }
    }
}
}  // namespace g00120fe8

// 001211e0 (gap function, not written before)
namespace g001211e0 {
struct H { u8 pad[28]; u32 n; };
struct O { void* vt; H* h; };
H* kn__ModelSKL__getShadowData(O*) asm("kn__ModelSKL__getShadowData");
// Returns the number of skeleton parts, plus the shadow model parts if it has one.
u32 func_001211e0(O* o) asm("func_001211e0");
u32 func_001211e0(O* o) {
    H* a = o->h;
    H* b = kn__ModelSKL__getShadowData(o);
    u32 r = a->n;
    if (b) r += b->n;
    return r;
}
}  // namespace g001211e0

// 00121218 (was src/anon/batch_w273.cpp)
namespace n00121218 {
struct SE273 { u32 w; u8 pad[28]; };
struct Sub273 { u8 pad[28]; s32 n; SE273 e[1]; };
struct Own273 { u8 pad[4]; Sub273* sub; };
// 0x001affe0: definition moved into src/anon/unit_001ada38.cpp

Sub273* kn__ModelSKL__getShadowData(Own273*) asm("kn__ModelSKL__getShadowData");
// obj_get_sub_ptr_by12
void kn__Model__clearDisplayFlag(Own273*, u8*) asm("kn__Model__clearDisplayFlag");
// Sets the display flags of a skeleton model from a part list (ended by -1): matching
// mesh parts and shadow parts get flag 1, or 2 when the high bit of the list entry is
// set.
/*TARGET 00121218*/
void kn__ModelSKL__setDisplayFlag(Own273* o, u8* fl, u16* list) asm("kn__ModelSKL__setDisplayFlag");
void kn__ModelSKL__setDisplayFlag(Own273* o, u8* fl, u16* list) {
  Sub273* a = o->sub;
  Sub273* b = kn__ModelSKL__getShadowData(o);  // obj_get_sub_ptr_by12
  s32 i;
  kn__Model__clearDisplayFlag(o, fl);
  while ((s16)*list != -1) {
    s16 m = *list & 0x8000;
    u8 bit = m ? 2 : 1;
    for (i = 0; i < a->n; i++)
      if (((a->e[i].w >> 6) & 0x1f) == (u32)(*list & 0x7fff)) fl[i] |= bit;
    if (b)
      for (i = 0; i < b->n; i++)
        if ((b->e[i].w & 0x1f) == (u32)(*list & 0x7fff)) fl[a->n + i] |= bit;
    list++;
  }
}
}  // namespace n00121218

// 00121380 (gap function, not written before)
namespace g00121380 {
struct SE { u32 w; u8 pad[28]; };
struct Sub { u8 pad[28]; s32 n; SE e[1]; };
struct O { void* vt; Sub* sub; };
// Returns a bit mask of the groups used by all the model's parts.
u32 func_00121380(O* o) asm("func_00121380");
u32 func_00121380(O* o) {
    Sub* s = o->sub;
    u32 r = 0;
    for (s32 i = 0; i < s->n; i++) r |= 1 << ((s->e[i].w >> 6) & 0x1f);
    return r;
}
}  // namespace g00121380

// 001213c0 (was src/anon/batch_w88.cpp)
namespace n001213c0 {
struct F1213c0 { u8 st : 2; u8 rest : 6; };
struct EA1213c0 { u32 lo : 6; u32 kind : 5; u32 hi : 21; u8 pad[28]; };
struct EB1213c0 { u32 kind : 5; u32 hi : 27; u8 pad[28]; };
struct TA1213c0 { u8 pad[28]; s32 n; EA1213c0 e[1]; };
struct TB1213c0 { u8 pad[28]; s32 n; EB1213c0 e[1]; };
TB1213c0* kn__ModelSKL__getShadowData(u8*) asm("kn__ModelSKL__getShadowData");
/*TARGET 001213c0*/
// obj_get_sub_ptr_by12
// Mark every entry of the given kind (-1 = all) in both tables as state 1.
void kn__ModelSKL__showPart(u8* p, F1213c0* fl, s32 kind) asm("kn__ModelSKL__showPart");
// obj_get_sub_ptr_by12
// Mark every entry of the given kind (-1 = all) in both tables as state 1.
void kn__ModelSKL__showPart(u8* p, F1213c0* fl, s32 kind) {
    TA1213c0* t = (TA1213c0*)((KnModelSKL*)p)->data;
    TB1213c0* b = kn__ModelSKL__getShadowData(p);  // obj_get_sub_ptr_by12
    for (s32 i = 0; i < t->n; i++) {
        if (kind == -1 || t->e[i].kind == kind) fl[i].st = 1;
    }
    if (b) {
        for (s32 i = 0; i < b->n; i++) {
            if (kind == -1 || b->e[i].kind == kind) fl[t->n + i].st = 1;
        }
    }
}
}  // namespace n001213c0

// 001214c0 (was src/anon/batch_w80.cpp)
namespace n001214c0 {
// ---- unit 0 (final.cpp)
struct U0_Ent { u32 w; u8 pad[28]; };
struct U0_Hdr { u8 pad[28]; s32 n; U0_Ent e[1]; };
struct U0_Obj { u32 f0; U0_Hdr* h; };
U0_Hdr* kn__ModelSKL__getShadowData(U0_Obj*) asm("kn__ModelSKL__getShadowData");
/*TARGET 001214c0*/
// clear the low two flag bits of every entry matching id (-1 = all)
void kn__ModelSKL__hidePart(U0_Obj* p, u8* flags, s32 id) asm("kn__ModelSKL__hidePart");
// clear the low two flag bits of every entry matching id (-1 = all)
void kn__ModelSKL__hidePart(U0_Obj* p, u8* flags, s32 id) {
    U0_Hdr* h = p->h;
    U0_Hdr* h2 = kn__ModelSKL__getShadowData(p);  // obj_get_sub_ptr_by12
    s32 i;
    for (i = 0; i < h->n; i++) {
        if (id == -1 || ((h->e[i].w >> 6) & 0x1f) == (u32)id) flags[i] &= ~3;
    }
    if (h2) {
        for (i = 0; i < h2->n; i++) {
            if (id == -1 || (h2->e[i].w & 0x1f) == (u32)id) flags[h->n + i] &= ~3;
        }
    }
}
}  // namespace n001214c0

// 001215b8 (was src/anon/batch_w91.cpp)
namespace n001215b8 {
// 0x0010c9f8: definition moved into src/anon/unit_0010b978.cpp

// --- 001215b8
// Flags (|= 4) every entry of both tables whose id field matches (or all when id == -1).
u8* kn__ModelSKL__getShadowData(u8*) asm("kn__ModelSKL__getShadowData");
/*TARGET 001215b8*/
// obj_get_sub_ptr_by12
void kn__ModelSKL__setStealth(u8* p, u8* flags, s32 id) asm("kn__ModelSKL__setStealth");
// obj_get_sub_ptr_by12
void kn__ModelSKL__setStealth(u8* p, u8* flags, s32 id) {
    KnSklData* q = ((KnModelSKL*)p)->data;
    KnSklData* r = (KnSklData*)kn__ModelSKL__getShadowData(p);  // obj_get_sub_ptr_by12
    s32 i;
    for (i = 0; i < q->n; i++) {
        if (id == -1 || ((q->e[i].bits >> 6) & 0x1f) == id) flags[i] |= 4;
    }
    if (r) {
        for (i = 0; i < r->n; i++) {
            if (id == -1 || (r->e[i].bits & 0x1f) == id) flags[q->n + i] |= 4;
        }
    }
}
}  // namespace n001215b8

// 001216a8 (was src/anon/batch_w81.cpp)
namespace n001216a8 {
// --- 001216a8: clear bit 2 of the flag byte of every entry (both tables) whose id matches (-1 = all)
struct Ent216 { u32 lo : 5; u32 : 1; u32 hi : 5; u32 : 21; u8 pad[28]; };
struct Tbl216 { u8 pad[28]; s32 n; Ent216 e[1]; };
struct Own216 { u32 a; Tbl216* t; };
Tbl216* kn__ModelSKL__getShadowData(Own216*) asm("kn__ModelSKL__getShadowData");
/*TARGET 001216a8*/
// obj_get_sub_ptr_by12
void kn__ModelSKL__resetStealth(Own216* o, u8* flags, s32 id) asm("kn__ModelSKL__resetStealth");
// obj_get_sub_ptr_by12
void kn__ModelSKL__resetStealth(Own216* o, u8* flags, s32 id) {
    Tbl216* t = o->t;
    Tbl216* shadowData = kn__ModelSKL__getShadowData(o);  // obj_get_sub_ptr_by12
    s32 i;
    for (i = 0; i < t->n; i++) {
        if (id == -1 || t->e[i].hi == id) flags[i] &= ~4;
    }
    if (shadowData) {
        for (i = 0; i < shadowData->n; i++) {
            if (id == -1 || shadowData->e[i].lo == id) flags[t->n + i] &= ~4;
        }
    }
}
}  // namespace n001216a8

// 001217a0 (was src/anon/batch_w2024.cpp)
namespace n001217a0 {
struct W2024a_Hdr { u8 pad[0x10]; s32 off10; s32 off14; s32 off18; };
struct W2024a_Ent { u8 pad[0x24]; s32 idx; u8 pad2[0x18]; };
struct W2024a_Obj { s32 f0; u8* ents; };
struct W2024a_Bb { u8 pad[0x20]; u64 bitblt; };
struct W2024a_Tx { u8 pad[0x70]; u64 tex0; };
extern s32 dk_octdrawfile_slot_table[] asm("dk_octdrawfile_slot_table");
void kn__VU1Draw__entryImage(void*, void*) asm("kn__VU1Draw__entryImage");
void gif_add_tex2_default(void*) asm("gif_add_tex2_default");
s32 entry_ptr_from_header(W2024a_Hdr*) asm("entry_ptr_from_header");
s32 kn__TEXAnmWork__getActiveTEXAnmWork(void*, s32, s32*, s32, s32) asm("kn__TEXAnmWork__getActiveTEXAnmWork");
s32 kn__TEXAnmWork__getPixelData(s32, s32) asm("kn__TEXAnmWork__getPixelData");
s32 entry144_sub_ptr(s32) asm("entry144_sub_ptr");
s32 kn__TEXAnmWork__getX(s32) asm("kn__TEXAnmWork__getX");
s32 kn__TEXAnmWork__getY(s32) asm("kn__TEXAnmWork__getY");
s32 kn__TEXAnmWork__getW(s32) asm("kn__TEXAnmWork__getW");
s32 kn__TEXAnmWork__getH(s32) asm("kn__TEXAnmWork__getH");
void kn__VU1Draw__makeSendImagePacket(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("kn__VU1Draw__makeSendImagePacket");
void forward_sub24_to_133980(void*, void*, s32, s32, s32) asm("forward_sub24_to_133980");
void kn__VU1Draw__checkVRAM(void*, s32) asm("kn__VU1Draw__checkVRAM");
// Sets up the textures of a skinned model for drawing: registers each texture image with
// VU1 draw and applies texture animation frames.
/*TARGET 001217a0*/
void kn__ModelSKL__setTexture(W2024a_Obj* o, void* ctx, s32 n, void* a3, W2024a_Hdr* h) asm("kn__ModelSKL__setTexture");
void kn__ModelSKL__setTexture(W2024a_Obj* o, void* ctx, s32 n, void* a3, W2024a_Hdr* h) {
    W2024a_Ent* e = (W2024a_Ent*)(n * 32 + (u32)o->ents);
    s32 k = e->idx;
    u8* base = (u8*)h;
    W2024a_Bb* bb;
    W2024a_Tx* tx;
    s32 cnt;
    s32* p;
    tx = (W2024a_Tx*)((u32)h + (h->off18 + k * 0xa0));
    s32 x = (base + h->off10)[k] * 0x90;
    x += 0x90;
    bb = (W2024a_Bb*)((u32)h + (h->off14 + x));
    kn__VU1Draw__entryImage(ctx, base + h->off14);
    gif_add_tex2_default(ctx);
    kn__VU1Draw__entryImage(ctx, bb);
    cnt = kn__TEXAnmWork__getActiveTEXAnmWork(a3, e->idx, dk_octdrawfile_slot_table, 0x3c00, entry_ptr_from_header(h));
    if (cnt > 0) {
        p = dk_octdrawfile_slot_table;
        s32 c = cnt;
        do {
            s32 s = *p++;
            if (kn__TEXAnmWork__getPixelData(s, 0) != 0) {
                s32 r0 = entry144_sub_ptr(s);
                s32 r1 = kn__TEXAnmWork__getX(s);
                s32 r2 = kn__TEXAnmWork__getY(s);
                s32 r3 = kn__TEXAnmWork__getW(s);
                s32 r4 = kn__TEXAnmWork__getH(s);
                s32 r5 = kn__TEXAnmWork__getPixelData(s, 0);
                kn__VU1Draw__makeSendImagePacket(r0, (s32)((bb->bitblt & 0x3fffULL << 32) >> 32), (s32)((tx->tex0 & 0xfc000ULL) >> 14), r1, r2, r3, r4, (s32)((tx->tex0 & 0x3f00000ULL) >> 20), r5);
                forward_sub24_to_133980(ctx, (void*)r0, 0, 0, 0);
                kn__VU1Draw__checkVRAM(bb, r0);
            }
        } while (--c != 0);
    }
    forward_sub24_to_133980(ctx, tx, 0, 0, 0);
}
}  // namespace n001217a0

// 001219b8 (was src/anon/batch_wcx2.cpp)
namespace n001219b8 {
// ---- 001219b8
void kn__ModelSKL__setTexture(u8*, u32, u32, u32, u32) asm("kn__ModelSKL__setTexture");
void kn__Vif1__openGsRegisterPacket(void) asm("kn__Vif1__openGsRegisterPacket");
void kn__Vif1__setGsRegisterPacket(s32, u64) asm("kn__Vif1__setGsRegisterPacket");
void kn__Vif1__closeGsRegisterPacket(s32) asm("kn__Vif1__closeGsRegisterPacket");
u32 gs_alpha_for_blend_mode(s32, u32, u8) asm("gs_alpha_for_blend_mode");
u32 gs_test_for_blend_mode(s32, u32, u8) asm("gs_test_for_blend_mode");
u32 kn__VU1Draw__getContext(void) asm("kn__VU1Draw__getContext");
// get_table_34ed8
void kn__VU1DrawContext__setPacketForce(u32, s32, u64, u64, u32, u32, s32, s32) asm("kn__VU1DrawContext__setPacketForce");
void vram_block_reserve_default(void) asm("vram_block_reserve_default");
// Sets a texture fade on a skinned model: sets the texture, then writes the GS alpha and
// test registers for the blend mode.
/*TARGET 001219b8*/
void kn__ModelSKL__setTexfade(u8* p, u32 a1, u32 a2, u8* q, u32 a4, u8 flag, u32 a6, u32 a7) asm("kn__ModelSKL__setTexfade");
void kn__ModelSKL__setTexfade(u8* p, u32 a1, u32 a2, u8* q, u32 a4, u8 flag, u32 a6, u32 a7)
{
    kn__ModelSKL__setTexture(p, a1, a2, a4, a6);
    kn__Vif1__openGsRegisterPacket();
    kn__Vif1__setGsRegisterPacket(76, 0x40140);
    kn__Vif1__setGsRegisterPacket(78, ((KnTexfadeParam*)q)->gs_zbuf | (1ull << 32));
    kn__Vif1__setGsRegisterPacket(71, 0x30003);
    kn__Vif1__setGsRegisterPacket(8, 5);
    kn__Vif1__setGsRegisterPacket(24, (15ull << 43) | 0x7800);
    kn__Vif1__setGsRegisterPacket(64, 0xff000000ff0000ull);
    kn__Vif1__setGsRegisterPacket(66, (1ull << 39) | 0x44);
    kn__Vif1__setGsRegisterPacket(0, 86);
    kn__Vif1__setGsRegisterPacket(1, 0x3f80000080808080ull);
    kn__Vif1__setGsRegisterPacket(2, 0);
    kn__Vif1__setGsRegisterPacket(5, 0x78007800);
    kn__Vif1__setGsRegisterPacket(2, 0x3f8000003f800000ull);
    kn__Vif1__setGsRegisterPacket(5, (17ull << 27) | 0x8800);
    kn__Vif1__closeGsRegisterPacket(1);
    kn__ModelSKL__setTexture(p, a1, a2, a4, a7);
    kn__Vif1__openGsRegisterPacket();
    kn__Vif1__setGsRegisterPacket(76, 0xff00000000040140ull);
    kn__Vif1__setGsRegisterPacket(8, 5);
    kn__Vif1__setGsRegisterPacket(0, 86);
    kn__Vif1__setGsRegisterPacket(1, ((u64)((((KnTexfadeParam*)q)->alpha >> 1) & 0xff) << 24) | 0x3f80000000808080ull);
    kn__Vif1__setGsRegisterPacket(2, 0);
    kn__Vif1__setGsRegisterPacket(5, 0x78007800);
    kn__Vif1__setGsRegisterPacket(2, 0x3f8000003f800000ull);
    kn__Vif1__setGsRegisterPacket(5, (17ull << 27) | 0x8800);
    kn__Vif1__setGsRegisterPacket(24, (115ull << 40) | 0x7000);
    kn__Vif1__setGsRegisterPacket(64, 0x19f000001ff0000ull);
    kn__Vif1__setGsRegisterPacket(6, 0x2000000620012800ull);
    kn__Vif1__closeGsRegisterPacket(1);
    if (!flag) {
        u32 x = gs_alpha_for_blend_mode(7, ((KnModelSKL*)p)->data->blend_mode, ((KnTexfadeParam*)q)->blend_mode);
        u32 y = gs_test_for_blend_mode(7, ((KnModelSKL*)p)->data->blend_mode, ((KnTexfadeParam*)q)->blend_mode);
        kn__VU1DrawContext__setPacketForce(kn__VU1Draw__getContext(), 15, ((KnTexfadeParam*)q)->gs_frame, ((KnTexfadeParam*)q)->gs_zbuf & ~(1ull << 32), y, x, 0, 0);
    } else {
        u32 x = gs_alpha_for_blend_mode(11, ((KnModelSKL*)p)->data->blend_mode, ((KnTexfadeParam*)q)->blend_mode);
        u32 y = gs_test_for_blend_mode(11, ((KnModelSKL*)p)->data->blend_mode, ((KnTexfadeParam*)q)->blend_mode);
        kn__VU1DrawContext__setPacketForce(kn__VU1Draw__getContext(), 15, ((KnTexfadeParam*)q)->gs_frame | (0xffull << 56), ((KnTexfadeParam*)q)->gs_zbuf | (1ull << 32), y, x, 0, 0);
    }
    vram_block_reserve_default();
}
}  // namespace n001219b8

