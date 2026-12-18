/*
 * System overview: small file for func_00203400, ryj_shipoly_bone_build (ryj_shipoly_bone_build:
 *   particle trail update (sibling of 00201d60 in batch_w3853b_nsa.c). C, -fno-strict-aliasing. i
 *   is reused as the count passed to ryj_shipoly_bone_spline_solve (gives i its s1 priority, as in
 *   the sibling)), probably kept apart from its neighbours because it needs its own compile options
 *   (see the file name suffix).
 * 2 functions are built from this file.
 * Functions: func_00203400, ryj_shipoly_bone_build.
 */
// ryj_shipoly_bone_build: particle trail update (sibling of 00201d60 in batch_w3853b_nsa.c). C, -fno-strict-aliasing.
// i is reused as the count passed to ryj_shipoly_bone_spline_solve (gives i its s1 priority, as in the sibling).
// Partial asm: "+r" on c keeps the step = c register copy, as in the sibling (pure C: 1 line, move t1,zero).
#include "../common/types.h"
typedef struct { f32 x, y, z, w; } Vq __attribute__((aligned(16)));
typedef struct { u32 cur; u8 cnt; u8 on; u8 pad[2]; Vq (*key)[2]; } TrSt;
typedef struct { u8 pad[8]; s32 n; u8 pad2[8]; s16 (*out)[2][3]; u8 pad3[4]; s32* poly; } TrObj;
typedef struct { u8 pad0; s8 type; s16 count; u8 pad[12]; } PolyHdr;
/* 40-byte record of a type 6 polygon: four colours, then four (x, y) points at 0x18. */
typedef struct { u8 rgba[16]; u8 pad[8]; s16 pt[4][2]; } Prim40;
typedef char check_Prim40_pt[(sizeof(Prim40) == 40) ? 1 : -1];
void sceVu0CopyVector(Vq* d, Vq* s);
void sceVu0SubVector(Vq* d, Vq* a, Vq* b);
void ryj_shipoly_bone_spline_solve(Vq* in, s32 n, Vq* out);
void ryj_shipoly_bone_spline_eval(Vq* o, Vq* a, Vq* b, f32 t);
void sceVu0InterVector(Vq* d, Vq* a, Vq* b, f32 t);
void ryj_shipoly_bone_uv_rect(u8* prm, s32* x, s32* w, s32* y, s32* h);
void puts(const char*);
extern Vq* D_00354680;
extern s32 ppp_stop;
typedef struct { u8 pad[168]; u64 flags; } PCam;
extern PCam* ppp_part_mng;
void ppp_assert_fail(const char*, const char*, s32);
extern char str_no_support_poly_type_shipoly_bone[];
extern char str_false_shipoly_bone[];
extern char str_ppp_ryj_draw_shipoly_bone_c[];

void ryj_shipoly_bone_build(TrObj* obj, u8* prm, TrSt* st)
{
    Vq tmp[128];
    Vq coef[128];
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
    Vq* p;
    sceVu0CopyVector(key[cur], D_00354680);
    sceVu0CopyVector(&key[cur][1], D_00354680 + 1);
    out = obj->out;
    for (k = 0, off = 0; k < 2; k++) {
        for (i = 0; i < cnt; ) {
            s32 idx = cur - i;
            if (idx < 0) idx += cnt;
            sceVu0SubVector(&tmp[i++], &(*key)[idx * 2 + k], D_00354680);
        }
        i = cnt;
        ryj_shipoly_bone_spline_solve(tmp, i, coef);
        for (i = 0; i < n + 1; i++) {
            s16* o = (s16*)(off + (u32)out) + i * 6;
            ryj_shipoly_bone_spline_eval(&res, tmp, coef, (f32)i / (f32)n * (f32)(cnt - 1));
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
    if (prm[15]) {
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
        ryj_shipoly_bone_uv_rect(prm, &x, &w, &y, &h);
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
                puts(str_no_support_poly_type_shipoly_bone);
                ppp_assert_fail(str_false_shipoly_bone, str_ppp_ryj_draw_shipoly_bone_c, 448);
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
                    ((Prim40*)e)->pt[0][0] = pos;
                    ((Prim40*)e)->pt[1][0] = pos;
                    a -= da;
                    e[2] = e[6] = e[10] = e[14] = 0xff;
                    e[1] = e[5] = e[9] = e[13] = 0xff;
                    e[0] = e[4] = e[8] = e[12] = 0xff;
                    ((Prim40*)e)->pt[3][0] = np - 1;
                    ((Prim40*)e)->pt[2][0] = np - 1;
                    pos = np;
                    ((Prim40*)e)->pt[0][1] = ((Prim40*)e)->pt[2][1] = h;
                    ((Prim40*)e)->pt[1][1] = ((Prim40*)e)->pt[3][1] = y;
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
        if (ppp_stop == 0 && !(ppp_part_mng->flags & 0xff0000ff00ULL)) {
            if (++st->cur >= st->cnt) {
                st->on = 0;
                st->cur = 0;
            }
        }
        sceVu0CopyVector((Vq*)ppp_part_mng, D_00354680);
    }
}

/* 0x00203400: empty gap function (written for the linked unit) */
void func_00203400(void) {}
