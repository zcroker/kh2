/*
 * System overview: small file for func_00202428, func_00202708, ryj_shipoly_build
 *   (ryj_shipoly_build (w3853) + gap func_00202428 (trail update): C, -fno-strict-aliasing (_nsa).
 *   Builds the trail strip: spline-sampled key points into obj->out, optional fade, then the
 *   alpha/colour/vertex records), probably kept apart from its neighbours because it needs its own
 *   compile options (see the file name suffix).
 * 3 functions are built from this file.
 * Functions: func_00202428, func_00202708, ryj_shipoly_build.
 */
// ryj_shipoly_build (w3853) + gap func_00202428 (trail update): C, -fno-strict-aliasing (_nsa). Builds the trail strip: spline-sampled key points
// into obj->out, optional fade, then the alpha/colour/vertex records. i is reused as the count passed to
// ryj_shipoly_spline_solve (gives i its s1 priority). One empty asm reader left (partial asm): it keeps the "step = c" register copy.
#include "../common/types.h"
#include "batch_w3853b_nsa.h"
typedef struct { f32 x, y, z, w; } Vq __attribute__((aligned(16)));
typedef struct { u32 cur; u8 cnt; u8 on; u8 pad[2]; Vq (*key)[2]; } TrSt;
typedef struct { u8 pad[8]; s32 n; u8 pad2[8]; s16 (*out)[2][3]; u8 pad3[4]; s32* poly; } TrObj;
typedef struct { u8 pad0; s8 type; s16 count; u8 pad[12]; } PolyHdr;
void ryj_shipoly_line_ends(u8* prm, Vq* a, Vq* b);
void sceVu0CopyVector(Vq* d, Vq* s);
void sceVu0SubVector(Vq* d, Vq* a, Vq* b);
void ryj_shipoly_spline_solve(Vq* in, s32 n, Vq* out);
void ryj_shipoly_spline_eval(Vq* o, Vq* a, Vq* b, f32 t);
void sceVu0InterVector(Vq* d, Vq* a, Vq* b, f32 t);
void ryj_shipoly_uv_rect(u8* prm, s32* x, s32* w, s32* y, s32* h);
s32 puts(const char*);
extern Vq ppp_part_pos;
extern char str_no_support_poly_type_shipoly[];


void ryj_shipoly_build(TrObj* obj, u8* prm, TrSt* st)
{
    Vq tmp[32];
    Vq coef[32];
    Vq res;
    Vq v[2];
    s32 x, w, y, h;
    s32 cur = st->cur;
    Vq (*key)[2] = st->key;
    s32 n = obj->n;
    u32 cnt = st->cnt;
    s32 dup = 0;
    s16 (*out)[2][3];
    s32 i, k, off;
    ryj_shipoly_line_ends(prm, key[cur], &key[cur][1]);
    out = obj->out;
    for (k = 0, off = 0; k < 2; k++) {
        for (i = 0; i < cnt; i++) {
            s32 idx = cur - i;
            if (idx < 0) idx += cnt;
            sceVu0CopyVector(&tmp[i], &(*key)[idx * 2 + k]);
            if (((ShipolyPrm*)prm)->relative) sceVu0SubVector(&tmp[i], &tmp[i], &ppp_part_pos);
        }
        i = cnt;
        ryj_shipoly_spline_solve(tmp, i, coef);
        for (i = 0; i < n + 1; i++) {
            s16* o = (s16*)(off + (u32)out) + i * 6;
            ryj_shipoly_spline_eval(&res, tmp, coef, (f32)i / (f32)n * (f32)(cnt - 1));
            o[0] = res.x;
            o[1] = res.y;
            o[2] = res.z;
        }
        off += 6;
    }
    if (st->on) {
        s16 (*o)[2][3] = obj->out;
        for (i = n; i > 0; i--) {
            if (o[i][0][0] != o[i - 1][0][0]) break;
            if (o[i][0][1] != o[i - 1][0][1]) break;
            if (o[i][0][2] != o[i - 1][0][2]) break;
            dup++;
        }
    }
    if (((ShipolyPrm*)prm)->fade) {
        f32 a = 1.0f;
        f32 da = a;
        s16 (*o)[2][3] = obj->out;
        if (n - dup > 0) da = a / (f32)(dup > 0 ? n - dup : n);
        for (i = 0; i < n + 1; i++) {
            for (k = 0; k < 2; k++) {
                v[k].x = o[i][k][0];
                v[k].y = o[i][k][1];
                v[k].z = o[i][k][2];
            }
            sceVu0InterVector(&v[0], &v[0], &v[1], a);
            a -= da;
            o[i][0][0] = v[0].x;
            o[i][0][1] = v[0].y;
            o[i][0][2] = v[0].z;
            if (a <= 0.0f) a = 0.0f;
        }
    }
    if (st->on) {
        f32 a = 128.0f;
        f32 da = 0.0f;
        s32* hd = obj->poly;
        PolyHdr* rec = (PolyHdr*)((u8*)hd + ((ShipolyDataHdr*)hd)->rec_off);
        s32 m, pos, step, sz, c;
        ryj_shipoly_uv_rect(prm, &x, &w, &y, &h);
        m = n - dup;
        c = 0;
        if (m <= 0) {
            a = da;
            pos = 0;
            asm("" : "+r"(c));
            step = c;
        } else {
            pos = x;
            step = (w - x) / m;
            da = a / (f32)m;
        }
        while (rec->type != -1) {
            sz = 0;
            switch (rec->type) {
            case 0: case 1: case 2: case 3: case 5: case 7:
                puts(str_no_support_poly_type_shipoly);
                return;
            case 4: {
                ShipolyRec4* e = (ShipolyRec4*)(rec + 1);
                for (i = 0; i < rec->count; i++, e++, c++) {
                    if (c >= m) {
                        e->rgba[0][3] = e->rgba[1][3] = e->rgba[2][3] = e->rgba[3][3] = 0;
                    } else {
                        s32 ai = (s32)a;
                        e->rgba[1][3] = ai;
                        e->rgba[0][3] = ai;
                        e->rgba[2][3] = e->rgba[3][3] = (f32)(u8)ai - da;
                    }
                    a -= da;
                    pos += step;
                    if (w < pos) pos = w;
                    if (a < 0.0f) a = 0.0f;
                }
                sz = 24;
                break;
            }
            case 6: {
                ShipolyRec6* e = (ShipolyRec6*)(rec + 1);
                for (i = 0; i < rec->count; i++, e++, c++) {
                    s32 np;
                    if (c >= m) {
                        e->rgba[0][3] = e->rgba[1][3] = e->rgba[2][3] = e->rgba[3][3] = 0;
                    } else {
                        s32 ai = (s32)a;
                        e->rgba[1][3] = ai;
                        e->rgba[0][3] = ai;
                        e->rgba[2][3] = e->rgba[3][3] = (f32)(u8)ai - da;
                    }
                    np = pos + step;
                    e->uv[0][0] = pos;
                    e->uv[1][0] = pos;
                    a -= da;
                    e->rgba[0][2] = e->rgba[1][2] = e->rgba[2][2] = e->rgba[3][2] = 0xff;
                    e->rgba[0][1] = e->rgba[1][1] = e->rgba[2][1] = e->rgba[3][1] = 0xff;
                    e->rgba[0][0] = e->rgba[1][0] = e->rgba[2][0] = e->rgba[3][0] = 0xff;
                    e->uv[3][0] = np - 1;
                    e->uv[2][0] = np - 1;
                    pos = np;
                    e->uv[0][1] = e->uv[2][1] = h;
                    e->uv[1][1] = e->uv[3][1] = y;
                    if (w < pos) pos = w;
                    if (a < 0.0f) a = 0.0f;
                }
                sz = 40;
                break;
            }
            }
            rec = (PolyHdr*)((u8*)rec + sz * rec->count);
            rec++;
        }
    }
    if (((ShipolyPrm*)prm)->hold == 0) {
        if (++st->cur >= st->cnt) {
            st->on = 0;
            st->cur = 0;
        }
    }
}















/* 00202428 (was gap, written for the unit): trail update: allocate and fill the history samples,
   number the strip vertices of every record (types 4 and 6), then rebuild the strip. */
typedef struct { u64 b0 : 8; u64 b1 : 8; u64 b2 : 16; u64 b4 : 8; u64 b5 : 24; } DbgF;
typedef struct { u8 pad0[168]; DbgF f; } Dbg;
typedef struct { u8 pad0[16]; u8* sets; } Res;
typedef struct { s32 w0; u8 pad4[4]; s32 w8; u8 pad12[16]; u8* data; } Set;
typedef struct { u8 pad0[12]; s32* off; } Ctx;
extern s32 ppp_stop;
extern Dbg* ppp_part_mng;
extern Res* ppp_data_header;
void* pppAlloc(Res*, s32);
void ppp_assert_fail(char*, char*, s32);
s32 func_00202428(u8* base, u8* e, Ctx* c)
{
    TrSt* st = (TrSt*)(((PppPObjC*)base)->work + c->off[2]);
    Set* set;
    PolyHdr* h;
    s32 i, j, k, size;
    u8* r;
    if (ppp_stop != 0 || ppp_part_mng->f.b1 || ppp_part_mng->f.b4) return;
    if (((ShipolyPrm*)e)->set_id == 0xffff) return;
    set = (Set*)(ppp_data_header->sets + ((ShipolyPrm*)e)->set_id * 36);
    if (st->key == 0) {
        st->cnt = ((ShipolyPrm*)e)->samples;
        if (st->cnt < 4) st->cnt = 4;
        else if (st->cnt >= 32) st->cnt = 32;
        st->key = pppAlloc(ppp_data_header, st->cnt * 32);
        if (st->key == 0) ppp_assert_fail("NULL != pVal->pvecSmp", "ryjProg/pppRyjDrawShipoly.c", 548);
        for (i = 0; i < st->cnt; i++) ryj_shipoly_line_ends(e, st->key[i], &st->key[i][1]);
    }
    h = (PolyHdr*)(set->data + ((ShipolyDataHdr*)set->data)->rec_off);
    k = 0;
    while (h->type != -1) {
        size = 0;
        switch (h->type) {
        case 0: case 1: case 2: case 3: case 5: case 7:
            return puts(str_no_support_poly_type_shipoly);
        case 4:
            r = (u8*)(h + 1);
            for (j = 0; j < h->count; j++, k++) {
                ((ShipolyRec4*)r)->idx[0] = k * 2;
                ((ShipolyRec4*)r)->idx[1] = k * 2 + 1;
                ((ShipolyRec4*)r)->idx[2] = k * 2 + 2;
                ((ShipolyRec4*)r)->idx[3] = k * 2 + 3;
                r += 24;
            }
            size = 24;
            break;
        case 6:
            r = (u8*)(h + 1);
            for (j = 0; j < h->count; j++, k++) {
                ((ShipolyRec6*)r)->idx[0] = k * 2;
                ((ShipolyRec6*)r)->idx[1] = k * 2 + 1;
                ((ShipolyRec6*)r)->idx[2] = k * 2 + 2;
                ((ShipolyRec6*)r)->idx[3] = k * 2 + 3;
                r += 40;
            }
            size = 40;
            break;
        }
        h = (PolyHdr*)((u8*)h + size * h->count);
        h = h + 1;
    }
    if (set->w0 == set->w8 * 2 + 2) ryj_shipoly_build((TrObj*)set, e, st);
}

/* 00202708 (was whole asm): trail draw: fill the packet and hand it to the model drawer. The matrix pointer is stored in each
   branch (the two stores are merged after register allocation); the three zero stores go through an inline helper. */
typedef struct {
    u32 flags; void* tex; u16 h08; u8 b0a; u8 pad0b; s32 f0c; s64 pos; u8 c[4]; s32 f1c;
    void* mtx; void* p24; void* p28; void* p2c; void* p30; s32 prev; s32 f38; s32 f3c; s32 f40;
    void* p44; u8 pad48[4]; u8 b4c; u8 b4d; u8 pad4e[0x12];
} Pk;
typedef f32 Mtx[4][4] __attribute__((aligned(16)));
typedef struct { u32 w0; u8 pad4[18]; u16 h22; } Model;
typedef struct { u8 pad0[28]; Model* model; s32 f32; } Ent;
typedef struct { u8 pad0[16]; Ent* ents; } Bank;
typedef struct { u8 pad0[4]; s32 id; u8 b8, b9, b10, b11, b12; u8 pad13[8]; u8 b21; u8 pad22[3]; u8 b25; } Par;
extern u8* ppp_cur_pobj;
extern s32 ppp_model_packet_last;
extern u8 D_01d9eac0[];
extern u8 D_01d9e9c0[];
extern u8 D_01d9e980[];
extern u8 D_01d9e900[];

extern f32 ppp_view_matrix[4][4];
extern f32 ppp_proj_camera_matrix[4][4];
void sceVu0MulMatrix(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
void sceVu0UnitMatrix(f32 (*)[4]);
s32 ppp_model_make_packet(Model*, Pk*, s32);
void vec3_copy(f32* d, f32* s);
static inline void ini(Pk* q, Model* md) { q->p44 = 0; q->h08 = md->h22; q->f1c = 0; q->b0a = 0; }
static inline void clr(Pk* q) { q->f0c = 0; q->pos = 0; q->f40 = 0; }
void func_00202708(u8* base, Par* d, Ctx* c)
{
    Pk p;
    Mtx m;
    u8* col;
    Ent* ent;
    Model* md;
    if (d->id == 0xffff) return;
    col = ((PppPObjC*)base)->work + c->off[1];
    if ((p.c[3] = ((ShipolyColWork*)col)->rgba[3]) == 0) return;
    ent = &((Bank*)ppp_data_header)->ents[d->id];
    md = ent->model;
    p.flags = 0;
    if (d->b8 & 2) {
        p.flags = 4;
        if ((md->w0 & 1) == 0) p.flags |= 8;
    } else {
        if (d->b8 & 1) p.flags = 128;
        if ((md->w0 & 1) == 0) p.flags |= 8;
    }
    if ((md->w0 & 2) == 0) p.flags |= 0x10;
    if (d->b9) p.flags |= 0x200;
    if (d->b11) p.flags |= 0x100;
    if (d->b10) {
        p.flags |= 0x2000;
        p.p30 = m;
        sceVu0MulMatrix(m, ppp_view_matrix, ((PppPObjC*)ppp_cur_pobj)->mtx_10);
    }
    ini(&p, md);
    p.f38 = ((PppPObjC*)ppp_cur_pobj)->field_90;
    p.f3c = ((PppPObjC*)ppp_cur_pobj)->field_94;
    p.tex = D_01d9eac0;
    if (d->b21) {
        sceVu0UnitMatrix(((PppPObjC*)ppp_cur_pobj)->mtx_50);
        vec3_copy(((PppPObjC*)ppp_cur_pobj)->mtx_50[3], &ppp_part_pos.x);
        sceVu0MulMatrix(((PppPObjC*)ppp_cur_pobj)->mtx_50, ppp_proj_camera_matrix, ((PppPObjC*)ppp_cur_pobj)->mtx_50);
        p.mtx = ((PppPObjC*)ppp_cur_pobj)->mtx_50;
    } else {
        p.mtx = D_01d9e900;
    }
    clr(&p);
    p.c[0] = ((ShipolyColWork*)col)->rgba[0];
    p.c[1] = ((ShipolyColWork*)col)->rgba[1];
    p.c[2] = ((ShipolyColWork*)col)->rgba[2];
    p.p24 = D_01d9e9c0;
    p.p28 = D_01d9e980;
    p.p2c = ((PppPObjC*)ppp_cur_pobj)->mtx_10;
    p.prev = ppp_model_packet_last;
    p.b4c = d->b12;
    p.b4d = d->b25;
    ppp_model_packet_last = ppp_model_make_packet(md, &p, ent->f32);
}
