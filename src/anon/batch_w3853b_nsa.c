// ryj_shipoly_build (w3853) + gap func_00202428 (trail update): C, -fno-strict-aliasing (_nsa). Builds the trail strip: spline-sampled key points
// into obj->out, optional fade, then the alpha/colour/vertex records. i is reused as the count passed to
// ryj_shipoly_spline_solve (gives i its s1 priority). One empty asm reader left (partial asm): it keeps the "step = c" register copy.
#include "../common/types.h"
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
extern Vq D_00354bc0;
extern char D_003702e0[];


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
            if (prm[21]) sceVu0SubVector(&tmp[i], &tmp[i], &D_00354bc0);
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
    if (prm[20]) {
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
        PolyHdr* rec = (PolyHdr*)((u8*)hd + hd[1]);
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
                puts(D_003702e0);
                return;
            case 4: {
                u8* e = (u8*)(rec + 1);
                for (i = 0; i < rec->count; i++, e += 24, c++) {
                    if (c >= m) {
                        e[3] = e[7] = e[11] = e[15] = 0;
                    } else {
                        s32 ai = (s32)a;
                        e[7] = ai;
                        e[3] = ai;
                        e[11] = e[15] = (f32)(u8)ai - da;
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
                u8* e = (u8*)(rec + 1);
                for (i = 0; i < rec->count; i++, e += 40, c++) {
                    s32 np;
                    if (c >= m) {
                        e[3] = e[7] = e[11] = e[15] = 0;
                    } else {
                        s32 ai = (s32)a;
                        e[7] = ai;
                        e[3] = ai;
                        e[11] = e[15] = (f32)(u8)ai - da;
                    }
                    np = pos + step;
                    *(s16*)(e + 24) = pos;
                    *(s16*)(e + 28) = pos;
                    a -= da;
                    e[2] = e[6] = e[10] = e[14] = 0xff;
                    e[1] = e[5] = e[9] = e[13] = 0xff;
                    e[0] = e[4] = e[8] = e[12] = 0xff;
                    *(s16*)(e + 36) = np - 1;
                    *(s16*)(e + 32) = np - 1;
                    pos = np;
                    *(s16*)(e + 26) = *(s16*)(e + 34) = h;
                    *(s16*)(e + 30) = *(s16*)(e + 38) = y;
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
    if (prm[13] == 0) {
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
typedef struct { s16 idx[4]; } RIdx;
typedef struct { u8 pad0[12]; s32* off; } Ctx;
extern s32 ppp_stop;
extern Dbg* ppp_part_mng;
extern Res* ppp_data_header;
void* pppAlloc(Res*, s32);
void ppp_assert_fail(char*, char*, s32);
s32 func_00202428(u8* base, u8* e, Ctx* c)
{
    TrSt* st = (TrSt*)(base + c->off[2] + 160);
    Set* set;
    PolyHdr* h;
    s32 i, j, k, size;
    u8* r;
    if (ppp_stop != 0 || ppp_part_mng->f.b1 || ppp_part_mng->f.b4) return;
    if (*(s32*)(e + 4) == 0xffff) return;
    set = (Set*)(ppp_data_header->sets + *(s32*)(e + 4) * 36);
    if (st->key == 0) {
        st->cnt = e[14];
        if (st->cnt < 4) st->cnt = 4;
        else if (st->cnt >= 32) st->cnt = 32;
        st->key = pppAlloc(ppp_data_header, st->cnt * 32);
        if (st->key == 0) ppp_assert_fail("NULL != pVal->pvecSmp", "ryjProg/pppRyjDrawShipoly.c", 548);
        for (i = 0; i < st->cnt; i++) ryj_shipoly_line_ends(e, st->key[i], &st->key[i][1]);
    }
    h = (PolyHdr*)(set->data + *(s32*)(set->data + 4));
    k = 0;
    while (h->type != -1) {
        size = 0;
        switch (h->type) {
        case 0: case 1: case 2: case 3: case 5: case 7:
            return puts(D_003702e0);
        case 4:
            r = (u8*)(h + 1);
            for (j = 0; j < h->count; j++, k++) {
                ((RIdx*)(r + 16))->idx[0] = k * 2;
                ((RIdx*)(r + 16))->idx[1] = k * 2 + 1;
                ((RIdx*)(r + 16))->idx[2] = k * 2 + 2;
                ((RIdx*)(r + 16))->idx[3] = k * 2 + 3;
                r += 24;
            }
            size = 24;
            break;
        case 6:
            r = (u8*)(h + 1);
            for (j = 0; j < h->count; j++, k++) {
                ((RIdx*)(r + 16))->idx[0] = k * 2;
                ((RIdx*)(r + 16))->idx[1] = k * 2 + 1;
                ((RIdx*)(r + 16))->idx[2] = k * 2 + 2;
                ((RIdx*)(r + 16))->idx[3] = k * 2 + 3;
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
extern s32 D_01d9eaa4;
extern u8 D_01d9eac0[];
extern u8 D_01d9e9c0[];
extern u8 D_01d9e980[];
extern u8 D_01d9e900[];

extern f32 ppp_view_matrix[4][4];
extern f32 D_01d9ea00[4][4];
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
    col = base + c->off[1] + 160;
    if ((p.c[3] = col[11]) == 0) return;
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
        sceVu0MulMatrix(m, ppp_view_matrix, (f32 (*)[4])(ppp_cur_pobj + 16));
    }
    ini(&p, md);
    p.f38 = *(s32*)(ppp_cur_pobj + 144);
    p.f3c = *(s32*)(ppp_cur_pobj + 148);
    p.tex = D_01d9eac0;
    if (d->b21) {
        sceVu0UnitMatrix((f32 (*)[4])(ppp_cur_pobj + 80));
        vec3_copy((f32*)(ppp_cur_pobj + 128), &D_00354bc0.x);
        sceVu0MulMatrix((f32 (*)[4])(ppp_cur_pobj + 80), D_01d9ea00, (f32 (*)[4])(ppp_cur_pobj + 80));
        p.mtx = ppp_cur_pobj + 80;
    } else {
        p.mtx = D_01d9e900;
    }
    clr(&p);
    p.c[0] = col[8];
    p.c[1] = col[9];
    p.c[2] = col[10];
    p.p24 = D_01d9e9c0;
    p.p28 = D_01d9e980;
    p.p2c = ppp_cur_pobj + 16;
    p.prev = D_01d9eaa4;
    p.b4c = d->b12;
    p.b4d = d->b25;
    D_01d9eaa4 = ppp_model_make_packet(md, &p, ent->f32);
}
