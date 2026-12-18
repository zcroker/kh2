/*
 * System overview: particle ("ppp") trail drawing with blend flags.
 * What it does in the game: the same trail walk as unit_001f87f0.cpp (one quad per step along the
 *   ring of past positions, colour and width fading from start to end) plus the 0x800/0x400 blend
 *   flags and an optional second position ring.
 * Notes: the VU0 helpers are inline VU0 code with no clobber list, as in the original, which the
 *   comments explain is needed for the register allocation to match.
 */
// Linked unit 0x001ff350-0x001ff928: ppp trail draw with blend flags (sibling of 0x1f9010, same body plus the 0x800/0x400
// flags and the optional second ring for f1c). Walks the position ring of the trail work (owner + ofs[0] + 160) from the newest
// entry and draws one sprite per step along the path, fading the colour from c0 to c1 and the size from w0 to w1.
// The VU0 helpers are the original's inline VU0 code (fixed vf26-vf31 and v0). vcopy/vsub/vadd have no clobber list, as in the
// original: an asm with no outputs and no clobbers makes cse forget its table, which keeps the loop's address pseudos apart.
#include "../common/types.h"
namespace n001ff350 {
struct V { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M { V r[4]; } __attribute__((aligned(16)));
struct K8 { s16 f0; u16 f2; s8 f4; u8 f5; u16 f6; };
struct T1 { u8 p[6]; s16 f6; u8 p2[8]; K8 k[1]; };
struct Ent { T1* t; s32 f4; };
struct G4 { u8 p[20]; u8* f20; };
struct G8 { u8 p[16]; M m; };
struct Ring { u8 n; u8 cur; u16 f2; u16 f4; u16 f6; u8 pad[8]; V arr[1]; };
struct Prm {
    u8 p0[4]; s32 id; u8 p8[4]; f32 w0; f32 w1; u8 c0[4]; u8 c1[4]; f32 len; u16 num;
    u8 draw; u8 f35; u8 f36; u8 f37; u8 world; u8 noadd; u8 f40;
};
struct Ctx { u8 p[12]; s32* ofs; };
struct Draw { u16 f0; u16 flags; u8 rgba[4]; u16 f8, fa, fc, fe; M* mtx; s32 f14; u8 f18; u8 p19[3]; s32 f1c; u8 pad[16]; };
extern G4* ppp_data_header asm("ppp_data_header");
extern G8* ppp_cur_pobj asm("ppp_cur_pobj");
extern M ppp_camera_matrix asm("ppp_camera_matrix");
extern M ppp_view_matrix asm("ppp_view_matrix");
extern M ppp_proj_matrix asm("ppp_proj_matrix");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
extern f32 ppp_part_scale[] asm("ppp_part_scale");
void sceVu0SubVector(V*, V*, V*) asm("sceVu0SubVector");
void sceVu0DivVector(V*, V*, f32) asm("sceVu0DivVector");
void sceVu0CopyMatrix(M*, M*) asm("sceVu0CopyMatrix");
void sceVu0UnitMatrix(M*) asm("sceVu0UnitMatrix");
void sceVu0CopyVector(V*, V*) asm("sceVu0CopyVector");
f32 vec3_length(V*) asm("vec3_length");
s32 func_0021d048(u8*, Draw*, s32) asm("func_0021d048");

static inline void vftoi_rgba(u8* d, V* s) {
    asm volatile(".set noreorder\n\tlqc2 $vf31,0(%1)\n\tvftoi0.xyzw $vf31,$vf31\n\tqmfc2 $2,$vf31\n\tsb $2,0(%0)\n\t"
                 "mtsab $0,4\n\tqfsrv $2,$2,$2\n\tsb $2,1(%0)\n\tqfsrv $2,$2,$2\n\tsb $2,2(%0)\n\t"
                 "qfsrv $2,$2,$2\n\tsb $2,3(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$2", "memory");
}
static inline void vscale_xyz(V* d, V* s, f32 k) {
    asm volatile(".set noreorder\n\tlqc2 $vf31,0(%1)\n\tlqc2 $vf29,0(%0)\n\tmfc1 $2,%2\n\tqmtc2 $2,$vf30\n\t"
                 "vmulx.xyz $vf29,$vf31,$vf30x\n\tsqc2 $vf29,0(%0)\n\t.set reorder" : : "r"(d), "r"(s), "f"(k) : "$2", "memory");
}
static inline void vapply(V* d, M* m, V* v) {
    asm volatile(".set noreorder\n\tlqc2 $vf27,0(%1)\n\tlqc2 $vf28,16(%1)\n\tlqc2 $vf29,32(%1)\n\tlqc2 $vf30,48(%1)\n\t"
                 "lqc2 $vf31,0(%2)\n\tvmulax.xyzw ACC,$vf27,$vf31x\n\tvmadday.xyzw ACC,$vf28,$vf31y\n\t"
                 "vmaddaz.xyzw ACC,$vf29,$vf31z\n\tvmaddw.xyzw $vf27,$vf30,$vf31w\n\tsqc2 $vf27,0(%0)\n\t.set reorder"
                 : : "r"(d), "r"(m), "r"(v) : "memory");
}
static inline void vmulmat(M* d, M* a, M* b) {
    asm volatile(".set noreorder\n\tlqc2 $vf27,0(%1)\n\tlqc2 $vf28,16(%1)\n\tlqc2 $vf29,32(%1)\n\tlqc2 $vf30,48(%1)\n\t"
                 "lqc2 $vf31,0(%2)\n\tvmulax.xyzw ACC,$vf27,$vf31x\n\tvmadday.xyzw ACC,$vf28,$vf31y\n\t"
                 "vmaddaz.xyzw ACC,$vf29,$vf31z\n\tvmaddw.xyzw $vf26,$vf30,$vf31w\n\tsqc2 $vf26,0(%0)\n\t"
                 "lqc2 $vf31,16(%2)\n\tvmulax.xyzw ACC,$vf27,$vf31x\n\tvmadday.xyzw ACC,$vf28,$vf31y\n\t"
                 "vmaddaz.xyzw ACC,$vf29,$vf31z\n\tvmaddw.xyzw $vf26,$vf30,$vf31w\n\tsqc2 $vf26,16(%0)\n\t"
                 "lqc2 $vf31,32(%2)\n\tvmulax.xyzw ACC,$vf27,$vf31x\n\tvmadday.xyzw ACC,$vf28,$vf31y\n\t"
                 "vmaddaz.xyzw ACC,$vf29,$vf31z\n\tvmaddw.xyzw $vf26,$vf30,$vf31w\n\tsqc2 $vf26,32(%0)\n\t"
                 "lqc2 $vf31,48(%2)\n\tvmulax.xyzw ACC,$vf27,$vf31x\n\tvmadday.xyzw ACC,$vf28,$vf31y\n\t"
                 "vmaddaz.xyzw ACC,$vf29,$vf31z\n\tvmaddw.xyzw $vf26,$vf30,$vf31w\n\tsqc2 $vf26,48(%0)\n\t.set reorder"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void vcopy(V* d, V* s) {
    asm volatile(".set noreorder\n\tlqc2 $vf31,0(%1)\n\tsqc2 $vf31,0(%0)\n\t.set reorder" : : "r"(d), "r"(s));
}
static inline void vsub(V* d, V* a, V* b) {
    asm volatile(".set noreorder\n\tlqc2 $vf31,0(%1)\n\tlqc2 $vf30,0(%2)\n\tvsub.xyzw $vf31,$vf31,$vf30\n\tsqc2 $vf31,0(%0)\n\t.set reorder"
                 : : "r"(d), "r"(a), "r"(b));
}
static inline void vadd(V* d, V* a, V* b) {
    asm volatile(".set noreorder\n\tlqc2 $vf31,0(%1)\n\tlqc2 $vf30,0(%2)\n\tvadd.xyzw $vf31,$vf31,$vf30\n\tsqc2 $vf31,0(%0)\n\t.set reorder"
                 : : "r"(d), "r"(a), "r"(b));
}
static inline void vscale(V* d, V* s, f32 k) {
    asm volatile(".set noreorder\n\tlqc2 $vf31,0(%1)\n\tmfc1 $2,%2\n\tqmtc2 $2,$vf30\n\tvmulx.xyzw $vf31,$vf31,$vf30x\n\t"
                 "sqc2 $vf31,0(%0)\n\t.set reorder" : : "r"(d), "r"(s), "f"(k) : "$2", "memory");
}
static inline f32 vlength(V* v) {
    f32 r;
    asm volatile(".set noreorder\n\tlqc2 $vf31,0(%1)\n\tvmul.xyz $vf31,$vf31,$vf31\n\tvaddy.x $vf31,$vf31,$vf31y\n\t"
                 "vaddz.x $vf31,$vf31,$vf31z\n\tvsqrt Q,$vf31x\n\tvwaitq\n\tvaddq.x $vf31,$vf0,Q\n\tqmfc2 $2,$vf31\n\t"
                 "mtc1 $2,%0\n\t.set reorder" : "=f"(r) : "r"(v) : "$2", "memory");
    return r;
}

void func_001ff350(u8* o, Prm* p, Ctx* c) asm("func_001ff350");
static inline void setcol(V* v, u8* c, f32 k) {
    v->x = c[0];
    v->y = c[1];
    v->z = c[2];
    v->w = c[3] * k;
}
// Draws a particle trail along its ring of past positions with blend flags:
// builds each segment's quad with colour and width fading along the trail.
void func_001ff350(u8* o, Prm* p, Ctx* c)
{
    M mc;
    M mw;
    V pos;
    V a;
    V d;
    V b;
    V col;
    V step;
    Draw dr;
    f32 w, dw, len, dl, seg, at, sum;
    Ring* r;
    V* arr;
    u8* spr;
    Ent* e;
    s32 last, i;
    s32 start;
    s32 cnt;
    M* pm;
    if (p->id == 0xffff) return;
    pm = &mw;
    len = (f32)o[c->ofs[1] + 171] / 128.0f;
    setcol(&col, p->c0, len);
    setcol(&pos, p->c1, len);
    cnt = p->num - 1;
    seg = cnt;
    sceVu0SubVector(&a, &col, &pos);
    sceVu0DivVector(&step, &a, seg);
    e = (Ent*)(ppp_data_header->f20 + p->id * 8);
    r = (Ring*)(o + c->ofs[0] + 160);
    dr.f8 = dr.fa = dr.fc = dr.fe = 0;
    dr.f18 = 0;
    dr.mtx = pm;
    if (!p->noadd) dr.flags = 128; else dr.flags = 0;
    if (p->f40 == 1) dr.flags |= 0x10;
    if (p->f35) dr.flags |= 0x800;
    if (p->f36) dr.flags |= 0x400;
    if (p->f37) dr.f1c = (s32)(o + c->ofs[3] + 160); else dr.f1c = 0;
    K8* kk = e->t->k; spr = (u8*)e->t + kk[r->f6].f0;
    sceVu0CopyMatrix(&mc, &ppp_cur_pobj->m);
    sceVu0UnitMatrix(pm);
    w = p->w0;
    dw = (w - p->w1) / seg;
    len = p->len;
    dl = len * (dw / w);
    if (len == 0.0f) cnt = -1;
    arr = r->arr;
    last = r->n - 1;
    i = r->cur;
    start = i;
    sceVu0CopyVector(&pos, &arr[i]);
    sceVu0CopyVector(&a, &pos);
    if (i++ == last) i = 0;
    sceVu0CopyVector(&b, &arr[i]);
    sceVu0SubVector(&d, &b, &a);
    at = len;
    seg = vec3_length(&d);
    sum = seg;
    if (!p->draw) goto next;
    for (;;) {
        vftoi_rgba(dr.rgba, &col);
        vscale_xyz(&pm->r[0], &mc.r[0], w * ppp_part_scale[0]);
        vscale_xyz(&mw.r[1], &mc.r[1], w * ppp_part_scale[1]);
        if (p->world) vapply(&mw.r[3], &ppp_camera_matrix, &pos); else vapply(&mw.r[3], &ppp_view_matrix, &pos);
        vmulmat(pm, &ppp_proj_matrix, pm);
        dr.f14 = ppp_model_packet_last;
        ppp_model_packet_last = func_0021d048(spr, &dr, e->f4);
    next:
        if (cnt == 0) return;
        vsub(&col, &col, &step);
        len -= dl;
        w -= dw;
        if (len <= 0.0f) return;
        for (;;) {
            if (len <= sum) {
                vscale(&pos, &d, at / seg);
                vadd(&pos, &a, &pos);
                at += len;
                sum -= len;
                cnt--;
                break;
            }
            if (i++ == last) i = 0;
            if (i == start) return;
            vcopy(&a, &b);
            vcopy(&b, &arr[i]);
            vsub(&d, &b, &a);
            at -= seg;
            seg = vlength(&d);
            sum += seg;
        }
    }
}
}  // namespace n001ff350
