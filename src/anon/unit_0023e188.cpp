/*
 * System overview: the draw function of the menus' 4-slot model viewer (the manager is in
 *   unit_0023d260.cpp).
 * What it does in the game: sorts the active slots by kind, drops dead handles, then draws each
 *   slot's model with its screen offset, camera matrix, effect list and colour.
 * Notes: the VU0 matrix multiply is inline asm; one empty asm statement is kept for register
 *   allocation (see the note in the file). Flags -G0 -fno-strict-aliasing.
 */
// Linked unit 0x23e188-0x23e580: draw of the 4-slot model viewer (Mgr23da00 in unit_0023d260): sorts the active slots by kind, drops dead
// handles, then draws each slot (screen offset, camera matrix, effect list, colour). L130 2026-11-19: matched with two empty asm reads.
// O16 2026-11-20: one left (less-asm, see asm_review.tsv): `asm("" :: "r"(idx))` before the screen-offset adds gives idx one more
// ref in a hot block so global-alloc ranks it above the loop counter i (retail idx s3, i s4). The effect pointer needs no asm:
// `u8* e = o->m192;` before the test makes the call block {a0 = e, giv = o+220, li k}, so li k stays after the jal.
// Handles b[]/c[] are s32 as in 0x23de00 (handleB at 0x14c0). VU0 matrix multiply is inline asm (mulmat).
// Flags -G0 -fno-strict-aliasing like the neighbours; no rodata.
#include "../common/types.h"
namespace n0023e188 {
struct M { f32 m[4][4]; } __attribute__((aligned(16)));
struct Mot;
struct Obj {
    u8 p0[48];
    s32 w48;
    u8 p34[4];
    u8 f56[16];
    u64 f72;
    u64 f80;
    u8 p58[112 - 88];
    void* mdl;
    Mot* mot;
    u8 p78[8];
    M mtx;
    u8 m192[28];
    s32 w220[16];
    s32 a2;
    s32 a3;
    s32 t0;
    u8 p128[312 - 296];
    u8 col[4];
    u8 active;
    u8 p13d[3];
    void fx();
};
struct Sub { u8 p[16]; M m; };
struct Cam { M m; u8 p40[192]; Sub sub; u8 p150[400 - 256 - sizeof(Sub)]; };
struct Mgr {
    u8 p0[32];
    Cam cam[4];
    Obj obj[4];
    u8 kind[4];
    u8 slot[4];
    s32 count;
    s32 count2;
    s16 sx[4];
    s16 sy[4];
    u8 gs0[784];
    u8 gs1[784];
    u8 gs2[784];
    void* a[4];
    s32 b[4];
    s32 c[4];
    u8 flag[3];
};
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
void Tz__MenuObj__SyncAlpha(Mgr*) asm("Tz__MenuObj__SyncAlpha");
void func_00138c50(s32, s32*, s32*) asm("func_00138c50");
void func_00138cb8(s32, s32*, s32*) asm("func_00138cb8");
void rect_sprite_draw_packet_2(u8*) asm("rect_sprite_draw_packet_2");
void kn__ModelObj__drawImmediate(s32, M*, M*, u8*, s32) asm("kn__ModelObj__drawImmediate");
void ryj__PAX__MANAGER__update_all(u8*) asm("ryj__PAX__MANAGER__update_all");
void ryj__EFFECT__set_color(s32, u8*) asm("ryj__EFFECT__set_color");
void func_0014b1e0(u8*, s32, s32) asm("func_0014b1e0");
void func_0014b200(u8*, u32) asm("func_0014b200");
void func_0014b220(u8*, s32, s32, s32, s32) asm("func_0014b220");
void ryj__EFFECT__Calc(Cam*, Sub*, s32) asm("ryj__EFFECT__Calc");
void ryj__EFFECT__DrawTask(s32) asm("ryj__EFFECT__DrawTask");
void YI__IMAGE_CACHE__Clear(void) asm("YI__IMAGE_CACHE__Clear");
Mot* YS__OBJDATA__get_kna(void*, s32, s32) asm("YS__OBJDATA__get_kna");

static inline void mulmat(M* d, M* a, M* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
                 "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}

inline void Obj::fx()
{
    if (*(s32*)m192 == 0) return;
    ryj__PAX__MANAGER__update_all(m192);
    for (s32 k = 15; k >= 0; k--) {
        if (w220[15 - k]) ryj__EFFECT__set_color(w220[15 - k], col);
    }
}
// Draws the 4-slot model viewer used by the menus: sorts the active slots,
// draws each model with its camera and matrix, and its effects.
void func_0023e188(Mgr* m) asm("func_0023e188");
void func_0023e188(Mgr* m)
{
    s32 order[4];
    M mtx;
    s32 x, y, w, h;
    s32 i, j, k, idx;
    s32* p; s32* q;
    Obj* o;
    Cam* cam;
    s32 n = 0;
    for (i = 0; i < 4; i++) {
        if (m->obj[m->slot[i]].active) order[n++] = i;
    }
    for (i = 0; i < m->count; i++) {
        for (j = i + 1; j < m->count; j++) {
            s32 a = order[j];
            s32 b = order[i];
            if (m->kind[a] < m->kind[b]) {
                order[j] = b;
                order[i] = a;
            }
        }
    }
    for (i = 0; i < m->count2; i++) {
        if (m->c[i]) {
            if (!dk_obj2d_is_registered(m->c[i])) m->c[i] = 0;
        }
    }
    Tz__MenuObj__SyncAlpha(m);
    cam = 0;
    for (i = 0; i < m->count; i++) {
        idx = order[i];
        o = &m->obj[m->slot[idx]];
        x = 0;
        y = 0;
        if (o->active) {
            if (m->flag[1] && m->b[idx]) {
                func_00138c50(m->b[idx], &x, &y);
                func_00138cb8(m->b[idx], &w, &h);
                x = x + w - 256;
                y = y + h - 208;
            }
            rect_sprite_draw_packet_2(m->gs0);
            if (m->flag[2]) rect_sprite_draw_packet_2(m->gs1);
            if (o->w48) {
                o->f80 = 0x31000070;
                o->f72 = 0x80140;
                cam = &m->cam[idx];
                {
                    Sub* sb = &cam->sub;
                    mulmat(&mtx, &cam->m, sb ? &sb->m : 0);
                }
                kn__ModelObj__drawImmediate(o->w48, &mtx, &o->mtx, o->f56, 0);
            }
        }
        u8* e = o->m192;
        if (*(s32*)e) { ryj__PAX__MANAGER__update_all(e);
            for (s32 k = 0; k < 16; k++) { if (o->w220[k]) ryj__EFFECT__set_color(o->w220[k], o->col); } }
        asm("" :: "r"(idx));
        x += m->sx[idx];
        y += m->sy[idx];
        if (o->active) {
            func_0014b1e0(m->gs2, (s16)x, (s16)y);
            func_0014b200(m->gs2, 0xffffff);
            func_0014b220(m->gs2, o->col[0], o->col[1], o->col[2], o->col[3]);
            rect_sprite_draw_packet_2(m->gs2);
        }
    }
    if (cam) {
        ryj__EFFECT__Calc(cam, &cam->sub, 0);
        ryj__EFFECT__DrawTask(0);
    }
    func_0014b1e0(m->gs2, 0, 0);
    if (m->count) YI__IMAGE_CACHE__Clear();
}

}  // namespace n0023e188
