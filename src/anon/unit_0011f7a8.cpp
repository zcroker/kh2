/*
 * System overview: background (map) model drawing (kn::ModelBG::drawCommon).
 * What it does in the game: draws a map model by walking its groups and parts and uploading their
 *   matrices, texture animations and geometry to VU1.
 * Main functions: kn::ModelBG::drawCommon.
 * Globals: dk_octdrawfile_slot_table.
 * Connections: kn::VU1Draw, kn::Vif1, kn::TEXAnmWork and kn::AnimationWork.
 */
// 0011f7a8 kn__ModelBG__drawCommon: matched in C++ (w4189 team). Unit flags -G0 -fno-strict-aliasing (threading on).
// Key: lastGrp first holds obj->mdl->w4 (copied into kk) before it becomes -1; this shortens its live length so
// global alloc gives lastGrp s5 before x0. The lq/sq operator= asm is the repo idiom for 128-bit copies.
#include "../common/types.h"
// 0011f7a8: model part draw, single-texture variant (per-part GS state, optional matrix/scissor packets).
extern "C" {
struct V11f7a8 {
    f32 x, y, z, w;
    V11f7a8() {}
    V11f7a8& operator=(const V11f7a8& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct M11f7a8 {
    V11f7a8 r[4];
    M11f7a8& operator=(const M11f7a8& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct St11f7a8 {
    u32 flags;
    s32 w4;
    s32 w8;
    s32 wc;
    St11f7a8() {}
    St11f7a8& operator=(const St11f7a8& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Part11f7a8 {
    s32 tag;
    u16 grp;
    u16 h6;
    u32 w8;
    u32 f0 : 1;
    u32 sub : 5;
    u32 f6b : 1;
    u32 f7 : 1;
    u32 : 24;
};
struct Mdl11f7a8 { u8 pad0[4]; s32 w4; u8 pad8[8]; u16 nPart; u8 pad12[2]; u16 nGrp; u8 pad16[10]; Part11f7a8 part[1]; };
struct Obj11f7a8 { u8 pad0[4]; Mdl11f7a8* mdl; u8 pad8[4]; u32 flags; };
struct Draw11f7a8 { u32 flags; u8 pad4[3]; u8 b7; u8 pad8[28]; u8* tex; };
struct Gif11f7a8 { u64 nloop : 15; u64 eop : 1; u64 : 30; u64 pre : 1; u64 prim : 11; u64 flg : 2; u64 nreg : 4; };
struct Pkt11f7a8 { union { Gif11f7a8 tag; u32 lo; }; u8 pad[72]; M11f7a8 m; };
// Texture container view (tx): counts and offsets of its sub-tables.
struct TexHdr11f7a8 { u8 pad0[0xc]; s32 nImg; s32 mapOfs; s32 imgOfs; s32 grpOfs; };
// 0x90-byte image packet (BITBLTBUF at 0x20) and 0xA0-byte group packet (TEX0 at 0x70, CLAMP at 0x80).
struct Img11f7a8 { u8 pad0[0x20]; u64 bitbltbuf; };
struct TGrp11f7a8 { u8 pad0[0x70]; u64 tex0; u8 pad78[8]; u64 clamp; };
#define TXH(t) ((TexHdr11f7a8*)(t))
struct Grp11f7a8 { s32 n; s32 off; };
extern Grp11f7a8 dk_octdrawfile_slot_table[] asm("dk_octdrawfile_slot_table");
s32 func_0010ae90(void) asm("kn__VU1Draw__getContext");
s32 func_001344f8(void) asm("_Z25kn__Vif1__getPacketBufferjjjj");
void func_00109360(s32, s32) asm("draw_bind_texture");
Pkt11f7a8* func_00108730(Draw11f7a8*, s32) asm("kn__DrawParam__setPacket");
s32 func_0010aba8(void) asm("get_global_34ed4");
u8* func_00133bb8(s32, s32, s32, s32) asm("_Z23forward_sub24_to_133848jjjj");
s64 func_00109788(s32, u8*) asm("kn__VU1Draw__entryImage");
void func_00109708(s32) asm("gif_add_tex2_default");
s32 func_00132018(u8*) asm("entry_ptr_from_header");
void func_00133078(s32, Grp11f7a8*, s32, u16, s32) asm("kn__TEXAnmWork__getActiveTEXAnmWork_2");
s32 func_00132d90(s32, s32) asm("kn__TEXAnmWork__getPixelData");
u8* func_00132c98(s32) asm("_Z16entry144_sub_ptrjjjjjjjj");
s32 func_00132cd0(s32) asm("_Z20kn__TEXAnmWork__getXjjjjjjjj");
s32 func_00132d00(s32) asm("_Z20kn__TEXAnmWork__getYjjjjjjjj");
s32 func_00132d30(s32) asm("_Z20kn__TEXAnmWork__getWjjjjjjjj");
s32 func_00132d60(s32) asm("_Z20kn__TEXAnmWork__getHjjjjjjjj");
void func_001097e8(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("kn__VU1Draw__makeSendImagePacket");
s64 func_00109f58(s32, s32, u8) asm("gs_alpha_for_blend_mode");
s32 func_00132390(s32, s32, s32, s32, s32) asm("kn__AnimationWork__findMatch");
u32 func_0010aed8(s32) asm("table_entry_word_34edc");
s32 func_001333f8(s32, s32, u32) asm("int_to_float_pair");
s32 func_001334a8(s32, s32, u32) asm("kn__UVScrollWork__calcOffset");
void func_001093c8(s32, u32, s32, s32, s32, s32) asm("kn__VU1Draw__setModePacket");
void func_00133c60(s32, void*, s32, s32, s32) asm("_Z23forward_sub24_to_133980jjjj");
void func_001094e0(u8*, u8*) asm("kn__VU1Draw__checkVRAM");
void func_00109690(s32) asm("gif_add_texflush");
void func_00108eb8(s32, s64) asm("kn__VU1DrawContext__setAlpha");
void func_00109008(s32) asm("kn__VU1DrawContext__flush");
static inline void set11f7a8(f32& d, f32 v) { d = v; }
// Draws a background (map) model: walks its groups and parts, uploads their
// textures, sets texture and clamp registers, and builds the draw packets with
// the given matrices. Returns a status or packet count.
s32 func_0011f7a8(Obj11f7a8* obj, M11f7a8* mtx, Draw11f7a8* d, u8* pflags, s32 a5, u8 mode, M11f7a8* proj) asm("kn__ModelBG__drawCommon");
s32 func_0011f7a8(Obj11f7a8* obj, M11f7a8* mtx, Draw11f7a8* d, u8* pflags, s32 a5, u8 mode, M11f7a8* proj)
{
    St11f7a8 st;
    St11f7a8 prev;
    s32 gs = func_0010ae90();
    Mdl11f7a8* m = obj->mdl;
    s32 i;
    s32 nalpha = 0;
    s32 nvis = 0;
    M11f7a8* pm = (d->flags & 0x10000) ? proj : 0;
    M11f7a8* sm;
    s32 dc;
    u8* tx;
    u8* tb;
    if (pm || !(obj->flags & 2)) sm = 0;
    else sm = proj;
    for (i = 0; i < m->nPart; i++) {
        if (pflags[i] & 0xf) {
            Part11f7a8* p = (Part11f7a8*)m + i;
            nvis++;
            if (((Part11f7a8*)m)[i + 2].w8 <= 0xffff ? mode == 0 : mode != 0) {
                if (!pm || !p[2].f0) nalpha++;
            }
        }
    }
    if (nalpha == 0) return nvis == 0;
    dc = func_001344f8();
    tx = d->tex;
    func_00109360(dc, 1);
    Pkt11f7a8* pk = func_00108730(d, dc);
    pk->m = *mtx;
    if (pm) {
        M11f7a8* q = (M11f7a8*)func_00133bb8(dc, 4, 0x01000101, 0x6C04400A);
        *q = *pm;
        tx = 0;
        pk->tag.prim |= 0x50;
        pk->lo = 0x303EC000;
    }
    if (sm) {
        M11f7a8* q = (M11f7a8*)func_00133bb8(dc, 4, 0x01000101, 0x6C04400A);
        V11f7a8* one = (V11f7a8*)&st;
        one->w = one->z = one->y = one->x = 2048.0f;
        q->r[0] = *one;
        q->r[1] = sm->r[0];
        q->r[2] = sm->r[1];
        q->r[3] = sm->r[2];
    }
    if (tx) {
        tb = tx + TXH(tx)->imgOfs;
        if (func_00109788(dc, tb)) func_00109708(dc);
        i = 0;
        func_00133078(a5, dk_octdrawfile_slot_table, 0xF000, m->nGrp, func_00132018(tx));
        for (; i < TXH(tx)->nImg; i++) {
            s32 isz = 0x90;
            s32 n = dk_octdrawfile_slot_table[i].n;
            { s32 k = (tx + TXH(tx)->mapOfs)[i] * isz; k += 0x90; tb = tx + (TXH(tx)->imgOfs + k); }
            s32* e = n ? (s32*)((u8*)dk_octdrawfile_slot_table + dk_octdrawfile_slot_table[i].off) : 0;
            if (e && n > 0) {
                s32 o = i * 0xA0;
                u64 mpsm = 0x3f00000ULL;
                Grp11f7a8* gp = &dk_octdrawfile_slot_table[i];
                do {
                    s32 h = *e;
                    if (func_00132d90(h, 0)) {
                        u8* r = tx + (TXH(tx)->grpOfs + o);
                        u8* r0 = func_00132c98(h);
                        s32 r1 = func_00132cd0(h);
                        s32 r2 = func_00132d00(h);
                        s32 r3 = func_00132d30(h);
                        s32 r4 = func_00132d60(h);
                        s32 r5 = func_00132d90(h, 0);
                        func_001097e8(r0, (s32)((((Img11f7a8*)tb)->bitbltbuf & 0x3fffULL << 32) >> 32), (s32)((((TGrp11f7a8*)r)->tex0 & 0xfc000ULL) >> 14), r1, r2, r3, r4, (s32)((((TGrp11f7a8*)r)->tex0 & mpsm) >> 20), r5);
                    } else {
                        gp->n--;
                        if (n >= 2) {
                            *e = e[n - 1];
                            e--;
                        }
                    }
                    n--;
                    e++;
                } while (n > 0);
            }
        }
    }
    s32 lastGrp = obj->mdl->w4;
    i = 0;
    s32 kk = lastGrp;
    lastGrp = -1;
    s64 tst = func_00109f58(func_0010aba8(), kk, d->b7);
    prev.flags = -1;
    for (; i < m->nPart; i++) {
        u8 pf = pflags[i] & 0xf;
        if (!pf) continue;
        Part11f7a8* pp = (Part11f7a8*)(i * sizeof(Part11f7a8) + (u32)m);
        if (pp[2].w8 <= 0xffff ? mode != 0 : mode == 0) continue;
        if (pm && pp[2].f0) continue;
        func_00133bb8(dc, 0, 0x11000000, 0x13000000);
        st.wc = 0;
        st.w8 = 0;
        st.w4 = 0;
        st.flags = pf != 1;
        if (pm) st.flags |= 0x4000;
        u16 hb; if (sm && (hb = pp[2].h6 & 1) != 0) st.flags |= 0x20;
        if (!(st.flags & 0x4000)) {
            Part11f7a8* p = &((Part11f7a8*)(i * sizeof(Part11f7a8) + (u32)m))[2];
            u8 sub = p->sub;
            s32 sc;
            if (sub && tx && (sc = func_00132390(a5, 0, 2, -1, sub - 1))) {
                u8* r = tx + (TXH(tx)->grpOfs + p->grp * 0xA0);
                u64 cm = ((TGrp11f7a8*)r)->clamp & 3;
                if (cm == 0 || cm == 3) {
                    st.flags |= 2;
                    st.w8 = func_001333f8(sc, (s32)((((TGrp11f7a8*)r)->clamp >> 4) & 0x3FF) + 1, func_0010aed8((s32)((((TGrp11f7a8*)r)->tex0 >> 26) & 0xF)));
                    st.wc = func_001334a8(sc, (s32)((((TGrp11f7a8*)r)->clamp >> 24) & 0x3FF) + 1, func_0010aed8((s32)((((TGrp11f7a8*)r)->tex0 >> 30) & 0xF)));
                }
            }
        }
        struct { u8 c; } changed;
        changed.c = 0;
        if (*(s64*)&st != *(s64*)&prev || *(s64*)&st.w8 != *(s64*)&prev.w8) changed.c = 1;
        if (changed.c || ((st.flags & 0x20) && tx && m->part[i].grp != lastGrp)) {
            func_001093c8(dc, st.flags, 0, st.w4, st.w8, st.wc);
            if ((st.flags & 0x20) && tx) {
                u8* r = tx + (TXH(tx)->grpOfs + m->part[i].grp * 0xA0);
                u32 tw = func_0010aed8((s32)((((TGrp11f7a8*)r)->tex0 >> 26) & 0xF));
                u32 th = func_0010aed8((s32)((((TGrp11f7a8*)r)->tex0 >> 30) & 0xF));
                u64 cl = ((TGrp11f7a8*)r)->clamp;
                u32 x0, y0, x1, y1;
                if ((cl & 3) == 0 || (cl & 3) == 3) {
                    x1 = (s32)((cl >> 4) & 0x3FF);
                    y1 = (s32)((cl >> 24) & 0x3FF);
                    x0 = 0;
                    y0 = 0;
                } else {
                    x0 = (s32)((cl >> 4) & 0x3FF);
                    y0 = (s32)((cl >> 24) & 0x3FF);
                    x1 = (s32)((cl >> 14) & 0x3FF);
                    y1 = (s32)((cl >> 34) & 0x3FF);
                }
                u32 w = x1 - x0 + 1;
                u32 h = y1 - y0 + 1;
                f32* q = (f32*)func_00133bb8(dc, 1, 0x01000101, 0x6C01400A);
                set11f7a8(q[0], (f32)w * 2048.0f / (f32)tw);
                set11f7a8(q[1], (f32)h * 2048.0f / (f32)th);
                set11f7a8(q[2], ((f32)x0 * 4096.0f + (f32)w * 2048.0f) / (f32)tw);
                set11f7a8(q[3], ((f32)y0 * 4096.0f + (f32)h * 2048.0f) / (f32)th);
            }
            prev = st;
        }
        if (tx) {
            Part11f7a8* p = &((Part11f7a8*)(i * sizeof(Part11f7a8) + (u32)m))[2];
            u8* tb2; { s32 k = ((tx + TXH(tx)->mapOfs)[p->grp] + 1) * 0x90; tb2 = tx + (TXH(tx)->imgOfs + k); }
            s64 c0 = func_00109788(dc, tb2) != 0; s32 chg = c0;
            Grp11f7a8* g = &dk_octdrawfile_slot_table[p->grp];
            s32 n = g->n;
            s32* e = n ? (s32*)((u8*)dk_octdrawfile_slot_table + g->off) : 0;
            if (e && n > 0) {
                chg = 1;
                do {
                    n--;
                    func_00133c60(dc, func_00132c98(*e), 0, 0, 0);
                    func_001094e0(tb2, func_00132c98(*e++));
                } while (n > 0);
            }
            Part11f7a8* p2 = &((Part11f7a8*)(i * sizeof(Part11f7a8) + (u32)m))[2];
            if (p2->grp != lastGrp) {
                func_00133c60(dc, tx + (TXH(tx)->grpOfs + p2->grp * 0xA0), 0, 0, 0);
                lastGrp = p2->grp;
            } else if (chg) {
                func_00109690(dc);
            }
        }
        if (mode) {
            if (m->part[i].f6b) func_00108eb8(gs, ((s64)1 << 39) | 0x48);
            else if (m->part[i].f7) func_00108eb8(gs, ((s64)1 << 39) | 0x42);
            else func_00108eb8(gs, tst);
            func_00109008(gs);
        }
        func_00133c60(dc, (u8*)m + m->part[i].tag, 0, 0, 0);
    }
    s32 lt = nalpha < nvis;
    return lt == 0;
}
}
