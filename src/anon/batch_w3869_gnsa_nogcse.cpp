/*
 * System overview: small file for pppSnoMdlDttNormDraw (draws one coloured render entry
 *   (soft-double scale of ppp_proj_matrix.f56)), probably kept apart from its neighbours because it
 *   needs its own compile options (see the file name suffix).
 * 1 function is built from this file.
 * Functions: pppSnoMdlDttNormDraw.
 */
/* 0020d1d0: draws one coloured render entry (soft-double scale of ppp_proj_matrix.f56). */
#include "../common/types.h"
/* soft-double libcalls bound to the game copies (symbol equates, no code) */
asm("dpsub = __subdf3");
asm("dptofp = __truncdfsf2");
typedef struct { s32 key; s32 id; f32 v[3]; u8 b20, b21, b22, b23; f32 f24; u8 b28; } Ent20d1d0;
typedef struct { u8 pad0[12]; s32* off; } Ctx20d1d0;
typedef struct { u8 pad0[56]; f32 f56; } Blk20d1d0;
typedef struct { u8 pad0[24]; s32 w24; u32* p28; u8 pad32[4]; } Tab20d1d0;
typedef struct { u8 pad0[16]; Tab20d1d0* tab; } Bank20d1d0;
typedef struct { u8 pad0[144]; s32 w144; } View20d1d0;
typedef struct { u8 pad0[12]; s32 f_c; } PObj20d1d0;
typedef struct {
    u64 q0;
    u64 q8;
    Blk20d1d0* p16;
    Blk20d1d0* p20;
    void* p24;
    u32* p28;
    f32 f32_;
    u32 w36;
    u64 q40;
    f32* p48;
    f32* p52;
    s32 w56;
    s32 w60;
    s32 w64;
    u32 w68;
    u8 b72;
} Req20d1d0;
extern s32 ppp_stop;
extern Bank20d1d0* ppp_data_header;
extern View20d1d0* ppp_cur_pobj;
extern Blk20d1d0 ppp_proj_matrix;
extern f32 ppp_part_scale[];
extern s32 D_00352be4, D_00352be8, D_00352bec, D_00352bf0, D_00352bf8, D_00352bfc;
extern u64 D_00352c18;
extern "C" {
void sceVu0ScaleVector(f32*, f32*, f32);
void* spr_alloc(s32);
void spr_free(s32);
void pppSnoMdlDttNormDrawPacket(Req20d1d0*, u8);

void pppSnoMdlDttNormDraw(u8* base, Ent20d1d0* e, Ctx20d1d0* c)
{
    Blk20d1d0* m = (Blk20d1d0*)(base + c->off[2] + 160);
    f32* pos = (f32*)(base + c->off[0] + 160);
    u8* col;
    f32 v[4];
    Req20d1d0 r;
    f32 save;
    struct { u8 v; } fl;
    s32 id;
    if (ppp_stop == 0) {
        f32 ax = pos[2];
        f32 vx = pos[1] + ax;
        f32 x = pos[0] + vx;
        pos[1] = vx;
        pos[0] = x;
        if (((PObj20d1d0*)base)->f_c == e->key) {
            pos[0] = x + e->v[0];
            pos[1] = vx + e->v[1];
            pos[2] = ax + e->v[2];
        }
    }
    if (e->id == 0xffff) return;
    c = (Ctx20d1d0*)(base + c->off[1] + 160);
    col = (u8*)c;
    { u8 a = col[11]; u8 r, g, bl;
      if (a == 0) return;
      r = col[8]; g = col[9]; bl = col[10];
      v[2] = bl; v[3] = a; v[0] = r; v[1] = g; }
    sceVu0ScaleVector(v, v, 0.0078125f);
    save = ppp_proj_matrix.f56;
    ppp_proj_matrix.f56 = save - e->f24 * 10000000.0 / m->f56;
    r.p16 = &ppp_proj_matrix;
    r.p20 = m;
    r.p48 = v;
    r.p52 = v;
    r.p24 = spr_alloc(448);
    id = e->id;
    r.p28 = ppp_data_header->tab[id].p28;
    fl.v = e->b22;
    if (fl.v) r.f32_ = pos[0] * ppp_part_scale[0];
    else r.f32_ = pos[0];
    r.w36 = e->b21;
    r.w56 = ppp_cur_pobj->w144;
    r.w60 = ppp_data_header->tab[id].w24;
    if (*r.p28 & 2) r.w64 = 0;
    else r.w64 = 1;
    r.w68 = fl.v;
    if (e->b20 == 0) {
        r.q8 = (D_00352bf8 << 5) | ((u64)(D_00352bec / 64) << 14) | ((u64)85 << 27);
        r.q0 = ((2048 - D_00352bec / 2) << 4) | ((u64)(2048 - D_00352bf0 / 2) << 36);
    } else {
        r.q8 = (D_00352bfc << 5) | ((u64)(D_00352be4 / 64) << 14) | ((u64)85 << 27);
        r.q0 = ((2048 - D_00352be4 / 2) << 4) | ((u64)(2048 - D_00352be8 / 2) << 36);
    }
    r.q40 = D_00352c18;
    r.b72 = e->b23;
    pppSnoMdlDttNormDrawPacket(&r, e->b28);
    ppp_proj_matrix.f56 = save;
    spr_free(448);
}


}
