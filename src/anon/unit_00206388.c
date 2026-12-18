/*
 * System overview: part of the "MegaPlace" particle program (plain C): item buffers, lamp entries
 *   and the shape and model render lists.
 * What it does in the game: allocates the three item buffers of a place effect, adds lamps (light
 *   id, colour, flicker) to the first free item, and draws the placed shapes and models with their
 *   animation frame, rotation, scale and offset.
 * Main functions: entry_megaplace_lamp, the buffer set-up, draw_shape, draw_model.
 * Globals: ppp_cur_pobj, ppp_data_header, ppp_part_mng, ppp_camera_matrix, ppp_proj_matrix.
 * Connections: the MegaPlace commands in unit_00206be8.cpp.
 */
// Linked unit 0x00206388-0x00206be8 (ryjProg/pppRyjMegaPlace.c part: item add, buffer set-up, two render lists; plain C).
#include "../common/types.h"

typedef union W327U { s32 i; f32 f; } W327U;
typedef union W327UF { f32 f; s16 h; s32 i; } W327UF;

s32 func_002061f0(s32) asm("_Z13func_002061f0xxxx");

typedef struct W327Item388 { f32 x, y, z, w; void* src; W327U h; s32 p18; u8 r, g; s16 q; u8 pad[16]; } W327Item388;
typedef struct W327Src388 { s32 a; s32 id; u8 pad[0x1c]; W327UF x, y, z; u8 pad2[0x10]; u8 r, g, b; } W327Src388;
typedef struct W327Mgr388 { s32 a, b; u32 n; s32 c, d; W327Item388* items; } W327Mgr388;

// Adds a lamp to the MegaPlace manager: fills the first free item from source `s` (light
// id, colour, falloff, position offset). Returns 0 if the manager has no items.
s32 entry_megaplace_lamp(W327Mgr388* m, W327Src388* s) {
    u32 i;
    if (m->items == 0) return 0;
    for (i = 0; i < m->n; i++) {
        W327Item388* it = &m->items[i];
        if (it->src == 0) {
            it->src = s;
            it->h.i = func_002061f0(s->id);
            it->r = s->r;
            it->g = s->g;
            it->q = 0x7fff / s->b;
            it->x += s->x.f; it->y += s->y.f; it->z += s->z.f; it->w = 1.0f;
            break;
        }
    }
    return 1;
}

/* 00206470: allocate the shape/model/lamp buffers of a pppRyjMegaPlace work area (written for the unit). */
typedef struct Buf470 { s32 n0, n1, n2; u8* p0; u8* p1; u8* p2; } Buf470;
extern u8* D_01d9e6e4_470 asm("ppp_data_header");
u8* pppAlloc(u8*, s32);
void memset(u8*, s32, s32);
void ppp_assert_fail(char*, char*, s32);
// Allocates the three item buffers of a particle place effect (32, 32 and 48 bytes per
// item) if not allocated yet, and clears them.
void func_00206470(u8* base, u8* d, u8* c)
{
    Buf470* s = (Buf470*)(base + (*(s32**)(c + 12))[0] + 160);
    if (s->p0 == 0 && s->n0 != 0) {
        if ((s->p0 = pppAlloc(D_01d9e6e4_470, s->n0 << 5)) == 0) ppp_assert_fail("NULL != pVal->pvShape", "ryjProg/pppRyjMegaPlace.c", 184);
        memset(s->p0, 0, s->n0 << 5);
    }
    if (s->p1 == 0 && s->n1 != 0) {
        if ((s->p1 = pppAlloc(D_01d9e6e4_470, s->n1 << 5)) == 0) ppp_assert_fail("NULL != pVal->pvModel", "ryjProg/pppRyjMegaPlace.c", 190);
        memset(s->p1, 0, s->n1 << 5);
    }
    if (s->p2 == 0 && s->n2 != 0) {
        if ((s->p2 = pppAlloc(D_01d9e6e4_470, s->n2 * 48)) == 0) ppp_assert_fail("NULL != pVal->pvLamp", "ryjProg/pppRyjMegaPlace.c", 196);
        memset(s->p2, 0, s->n2 * 48);
    }
}


/* 002065b0: partMng-style render list (twin of 00206be8 in batch_w1674_nsa.cpp), plain C. */
typedef f32 FMTX65b[4][4] __attribute__((aligned(16)));
typedef struct Work65b Work65b;
struct Work65b { u8 pad0[0x10]; FMTX65b world; FMTX65b view; };
typedef struct State65b State65b;
struct State65b { u8 pad0[0xa8]; u64 flags; };
typedef struct Frame65b Frame65b;
struct Frame65b { s16 dataOfs; s16 duration; s8 flags; u8 pad5[3]; };
typedef struct Anim65b Anim65b;
struct Anim65b { u8 pad0[6]; s16 count; u8 pad8[8]; Frame65b frames[1]; };
typedef struct AnimRef65b AnimRef65b;
struct AnimRef65b { Anim65b* anim; s32 x4; };
typedef struct Bank65b Bank65b;
struct Bank65b { u8 pad0[0x14]; AnimRef65b* anims; };
typedef struct DrawParam65b DrawParam65b;
struct DrawParam65b {
    u16 x00;
    u16 flags;          // 0x02
    u8 rgba[4];         // 0x04
    u32 x08[2];            // 0x08
    f32 (*viewMtx)[4];  // 0x10
    u8* packet;         // 0x14
    s8 x18;             // 0x18
    u8 pad19[3];
    f32 (*localMtx)[4]; // 0x1c
    u8 pad20[0x10];
};
typedef struct Elem65b Elem65b;
struct Elem65b {
    u8 pad0[8];
    s32 anim;       // 0x08
    u16 speed;      // 0x0c
    u8 pad0e[2];
    u8 x10;         // 0x10
    u8 x11;         // 0x11
    u8 pad12;
    u8 hasOffset;   // 0x13
    f32 offset[3];  // 0x14
    u8 pad20[0xc];
    f32 scale[3];   // 0x2c
    u8 rgba[4];     // 0x38
    u8 x3c;         // 0x3c
};
typedef struct Slot65b Slot65b;
struct Slot65b {
    f32 pos[4];
    Elem65b* elem;     // 0x10
    u8 pad14[4];
    u16 time;           // 0x18
    u16 frame;          // 0x1a
    u8 timerA;          // 0x1c
    u8 timerB;          // 0x1d
    u16 decay;          // 0x1e
};
typedef struct List65b List65b;
struct List65b { u32 count; u8 pad4[8]; Slot65b* slots; };
extern Work65b* ppp_cur_pobj;
extern Bank65b* ppp_data_header;
extern State65b* ppp_part_mng;
extern s32 ppp_stop;
extern u8* ppp_model_packet_last;
extern FMTX65b ppp_camera_matrix;
extern FMTX65b ppp_proj_matrix;
void sceVu0ApplyMatrix(f32* out, f32 (*m)[4], f32* in);
void sceVu0MulMatrix(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4]);
void sceVu0CopyVector(f32* out, f32* in);
void sceVu0CopyMatrix(f32 (*out)[4], f32 (*in)[4]);
void sceVu0UnitMatrix(f32 (*m)[4]);
u8* func_0021d048(u8* data, DrawParam65b* p, s32 x);
// Draws the placed shape particles in `list`: for each entry works out its
// animation frame, matrix, scale and colour.
void draw_shape(List65b* list) {
    DrawParam65b p;
    FMTX65b local;
    u32 i;
    p.x18 = 0;
    p.viewMtx = ppp_cur_pobj->view;
    *(u64*)p.x08 = 0;
    for (i = 0; i < list->count; i++) {
        Slot65b* s = &list->slots[i];
        Elem65b* e = s->elem;
        if (e == 0) continue;
        if (e->rgba[3] == 0) continue;
        p.flags = 0;
        if (e->x3c == 1) p.flags = 0x10;
        if (e->x10) p.flags |= 0x800;
        if (e->x11) p.flags |= 0x400;
        u16 frame = s->frame;
        if (e->anim == 0xffff) continue;
        AnimRef65b* ref = &ppp_data_header->anims[e->anim];
        p.rgba[0] = e->rgba[0];
        p.rgba[1] = e->rgba[1];
        p.rgba[2] = e->rgba[2];
        p.rgba[3] = e->rgba[3];
        Anim65b* anim = ref->anim;
        Frame65b* fr = &anim->frames[frame];
        u8* data = (u8*)anim + fr->dataOfs;
        p.localMtx = 0;
        sceVu0UnitMatrix(ppp_cur_pobj->view);
        ppp_cur_pobj->view[0][0] = e->scale[0];
        ppp_cur_pobj->view[1][1] = e->scale[1];
        ppp_cur_pobj->view[2][2] = e->scale[2];
        sceVu0CopyMatrix(ppp_cur_pobj->world, ppp_cur_pobj->view);
        sceVu0CopyVector(ppp_cur_pobj->world[3], s->pos);
        { f32 (*m)[4] = ppp_camera_matrix; sceVu0ApplyMatrix(ppp_cur_pobj->view[3], m, s->pos); }
        if (e->hasOffset) {
            sceVu0CopyMatrix(local, ppp_cur_pobj->view);
            local[3][0] += e->offset[0];
            local[3][1] += e->offset[1];
            local[3][2] += e->offset[2];
            sceVu0MulMatrix(local, ppp_proj_matrix, local);
            p.localMtx = local;
        }
        sceVu0MulMatrix(ppp_cur_pobj->view, ppp_proj_matrix, ppp_cur_pobj->view);
        p.packet = ppp_model_packet_last;
        ppp_model_packet_last = func_0021d048(data, &p, ref->x4);
        if (ppp_stop != 0) continue;
        if (ppp_part_mng->flags & 0xff0000ff00ULL) continue;
        s->time += e->speed;
        if (s->time >= fr->duration) {
            s->time -= fr->duration;
            u16 old = s->frame;
            s->frame = old + 1;
            if ((u16)(old + 1) >= anim->count) {
                if (fr->flags & 0x80) {
                    s->frame = 0;
                    s->time = 0;
                } else {
                    s->frame = old;
                    s->time = 0;
                }
            }
        }
    }
}

/* 002068d0: model render list, plain C. */
typedef f32 FMTX206[4][4] __attribute__((aligned(16)));
typedef struct Work206 Work206; struct Work206 { u8 pad0[0x10]; FMTX206 world; FMTX206 view; s32 x90; s32 x94; };
typedef struct DrawParam206 DrawParam206; struct DrawParam206 {
    s32 flags;          // 0x00
    void* tex;          // 0x04
    u16 x08;            // 0x08
    s8 x0a;             // 0x0a
    u8 pad0b;
    s32 x0c;            // 0x0c
    s64 x10;            // 0x10
    u8 rgba[4];         // 0x18
    s32 x1c;            // 0x1c
    f32 (*viewMtx)[4];  // 0x20
    s32 x24;            // 0x24
    s32 x28;            // 0x28
    s32 x2c;            // 0x2c
    u8 pad30[4];
    u8* packet;         // 0x34
    s32 x38;            // 0x38
    s32 x3c;            // 0x3c
    s32 x40;            // 0x40
    f32 (*localMtx)[4]; // 0x44
    u8 pad48[4];
    u8 x4c;             // 0x4c
    u8 x4d;             // 0x4d
    u8 pad4e[2];
    u8 pad50[16];
};
typedef struct Model206 Model206; struct Model206 { s32 flags; u8 pad4[0x12]; u16 x16; };
typedef struct ModelEnt206 ModelEnt206; struct ModelEnt206 { u8 pad0[0x1c]; Model206* model; s32 x20; };
typedef struct ModelTab206 ModelTab206; struct ModelTab206 { u8 pad0[0x10]; ModelEnt206* ents; };
typedef struct Elem206 Elem206; struct Elem206 {
    u8 pad0[8];
    s32 model;      // 0x08
    u8 flags;       // 0x0c
    u8 x0d;         // 0x0d
    u8 pad0e;
    u8 x0f;         // 0x0f
    u8 x10;         // 0x10
    u8 hasOffset;   // 0x11
    u8 pad12[2];
    f32 offset[3];  // 0x14
    u8 pad20[0xc];
    f32 rot[3];     // 0x2c
    f32 scale[3];   // 0x38
    u8 rgba[4];     // 0x44
    u8 x48;         // 0x48
};
typedef struct Slot206 Slot206; struct Slot206 { f32 pos[4]; Elem206* elem; u8 pad14[0xc]; };
typedef struct List206 List206; struct List206 { u32 pad0; u32 count; u8 pad8[8]; Slot206* slots; };
static inline void scaleRow206(f32* row, f32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(row), "r"(s) : "memory");
}
extern Work206* D_e6e8_206 asm("ppp_cur_pobj");
extern ModelTab206* D_e6e4_206 asm("ppp_data_header");
extern u8* ppp_model_packet_last;
extern u8 D_01d9eac0[];
extern FMTX206 ppp_camera_matrix;
extern FMTX206 ppp_proj_matrix;
extern FMTX206 ppp_proj_camera_matrix;
void pppGetRotMatrixXYZ(f32 (*m)[4], f32* rot);
void sceVu0MulMatrix(f32 (*out)[4], f32 (*a)[4], f32 (*b)[4]); // sceVu0MulMatrix
void sceVu0CopyVector(f32* out, f32* in);                  // sceVu0CopyVector
u8* ppp_model_make_packet(Model206* m, DrawParam206* p, s32 x);

// Draws the placed model particles in `list`: for each entry builds its
// rotation, scale and offset matrix and makes the model packet.
void draw_model(List206* list) {
    FMTX206 local;
    DrawParam206 p;
    u32 i = 0;
    f32 (*m8)[4];
    p.x2c = 0;
    p.x28 = 0;
    p.x24 = 0;
    p.x0a = 0;
    p.x1c = 0;
    p.x38 = D_e6e8_206->x90;
    p.x3c = D_e6e8_206->x94;
    p.x0c = 0;
    p.tex = D_01d9eac0;
    p.viewMtx = D_e6e8_206->view;
    p.x10 = 0;
    p.x40 = 0;
    for (; i < list->count; i++) {
        Slot206* slot = &list->slots[i];
        Elem206* e = slot->elem;
        if (e == 0 || e->rgba[3] == 0 || e->model == 0xffff) continue;
        pppGetRotMatrixXYZ(D_e6e8_206->world, e->rot);
        scaleRow206(D_e6e8_206->world[0], e->scale[0]);
        scaleRow206(D_e6e8_206->world[1], e->scale[1]);
        scaleRow206(D_e6e8_206->world[2], e->scale[2]);
        sceVu0CopyVector(D_e6e8_206->world[3], slot->pos);
        if (e->hasOffset) {
            sceVu0MulMatrix(local, ppp_camera_matrix, D_e6e8_206->world);
            m8 = ppp_proj_matrix;
            local[3][0] += e->offset[0];
            local[3][1] += e->offset[1];
            local[3][2] += e->offset[2];
            sceVu0MulMatrix(local, m8, local);
            p.localMtx = local;
        } else {
            p.localMtx = 0;
        }
        sceVu0MulMatrix(D_e6e8_206->view, ppp_proj_camera_matrix, D_e6e8_206->world);
        ModelEnt206* me = &D_e6e4_206->ents[e->model];
        Model206* mdl = me->model;
        p.flags = 0;
        if (e->flags & 2) {
            p.flags = 4;
            if (!(mdl->flags & 1)) p.flags |= 8;
        } else {
            if (e->flags & 1) p.flags = 0x80;
            if (!(mdl->flags & 1)) p.flags |= 8;
        }
        if (!(mdl->flags & 2)) p.flags |= 0x10;
        if (e->x0d) p.flags |= 0x200;
        if (e->x0f) p.flags |= 0x100;
        p.x08 = mdl->x16;
        p.rgba[0] = e->rgba[0];
        p.rgba[1] = e->rgba[1];
        p.rgba[2] = e->rgba[2];
        p.rgba[3] = e->rgba[3];
        p.x4c = e->x10;
        p.x4d = e->x48;
        p.packet = ppp_model_packet_last;
        ppp_model_packet_last = ppp_model_make_packet(mdl, &p, me->x20);
    }
}
