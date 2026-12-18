/*
 * System overview: Menu::LayoutWidget (graphics/message resources at +40/+64) and a layout sequence
 *   player (YI::SEQUENCE at +468 with a 4-entry request queue at +812). Linked unit.
 * Classes: menu::LayoutWidget (4), menu::ImageWidget (1).
 * Functions: menu::LayoutWidget::initialize, layout_seq_player_get_color,
 *   layout_seq_player_get_pos, layout_seq_player_init, layout_seq_player_init_from_layout,
 *   layout_seq_player_play, layout_seq_player_set_number, menu::ImageWidget::clearCache,
 *   menu::LayoutWidget::draw, menu::LayoutWidget::setMessageRes and 4 more.
 * Uses: YI::SEQUENCE, YI::IMAGE, YI::LAYOUT, to_236830, yi_sequence_set_color.
 */
#include "../common/types.h"

// 0x2ef1f8-0x2ef6b0: menu::LayoutWidget (graphics/message resources at +40/+64) and a layout
// sequence player (YI::SEQUENCE at +468 with a 4-entry request queue at +812). Linked unit.

struct LayoutRes2ef258 {
    virtual void f();
    u32 a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14;
    f32 b, c, d, e;
    u32 g;
    u8 h;
    u32 i, j;
};
struct Pos2ef340 { u32 x, y; };
struct Rgba2ef340 { u8 r, g, b, a; };

extern "C" {
void func_00236a58(void*, void*, u32);
void func_0023c100(void*, void*, void*, u32);
void YI__LAYOUT__Control(void*, void*);
void YI__LAYOUT__Draw(void*);
void YI__IMAGE__Init(void*, u32);
void YI__SEQUENCE__Init(void*, u32, void*);
void* func_00236ca8(u32, u32);
u32 func_0023c4b8(void*, u32);
void YI__SEQUENCE__Control(void*);
s32 func_00239d10(void*);
void YI__IMAGE__InitLoadImage(void*);
void to_236830(void*);
void yi_sequence_set_color(void*, f32, f32, f32, f32);
void YI__SEQUENCE__Draw(void*);
void YI__SEQUENCE__SetNumber(void*, s32);
void func_0023a9c0(void*, s32*, s32*);
u32 func_0023a918(void*);
extern u32 D_00363898;
}

namespace menu {
struct LayoutWidget {
    u8 pad0[36];
    u32 id;          // +36
    u8 gra[24];      // +40
    u8 mes[4];       // +64
    void initialize(void* mes_res, void* gra_res);
};

void LayoutWidget::initialize(void* mes_res, void* gra_res) {
    func_00236a58(gra, gra_res, id);
    func_0023c100(mes, mes_res, gra, id);
}
}

extern "C" {

void menu__LayoutWidget__setMessageRes(u8* d, LayoutRes2ef258* s) {
    *(LayoutRes2ef258*)(d + 64) = *s;
}

void menu__LayoutWidget__update(u8* p, void* a) {
    YI__LAYOUT__Control(p + 64, a);
}

void menu__ImageWidget__clearCache(void);

void menu__LayoutWidget__draw(u8* t, Pos2ef340 a, Rgba2ef340 b) {
    YI__LAYOUT__Draw(t + 64);
    menu__ImageWidget__clearCache();
}

struct ReqQueue2ef370 {
    s32 w[6];            // write index, read index, 4 requests
    void clear() { w[0] = 0; w[1] = 0; }
    void push(s32 id) {
        s32 i = w[0];
        w[0] = (i + 1) % 4;
        w[2 + i] = id;
    }
    bool empty() { return w[1] == w[0]; }
    s32 pop() {
        s32 i = w[1];
        s32* e = (w + 2) + i;
        w[1] = (i + 1) % 4;
        return *e;
    }
};

struct SeqPlayer2ef370 {
    u32 pad0;
    u32 flags;           // +4
    u8 pad8[28];
    u32 f36;
    u32 f40;
    u8 pad44[4];
    u8 image[416];       // +48
    void* cur;           // +464
    u8 seq[328];         // +468
    Pos2ef340 pos;       // +796
    u8 pad804[8];
    ReqQueue2ef370 queue; // +812
};

// Sets up a layout sequence player: stores the image and sequence ids, then initialises the image and its sequence.
void layout_seq_player_init(SeqPlayer2ef370* s, u32* a) {
    u32 v = a[0];
    s->f36 = v;
    s->f40 = a[1];
    YI__IMAGE__Init(s->image, v);
    s->cur = s->image;
    YI__SEQUENCE__Init(s->seq, s->f40, s->image);
}

struct LayoutV { u8 p0[40]; u32 image_freeze; };
void layout_seq_player_init_from_layout(SeqPlayer2ef370* s, u8* layout, u32 img, u32 unit) {
    s->cur = func_00236ca8(((LayoutV*)layout)->image_freeze, img);
    YI__SEQUENCE__Init(s->seq, func_0023c4b8(layout, unit), s->cur);
}

void layout_seq_player_set_number(SeqPlayer2ef370* s, s32 id);

// Layout sequence player step: returns 0 once stopped (flag 4). Otherwise runs the sequence; when
// it ends, pops the next queued number and plays it (-1 sets the stop flag and returns 0). Returns
// 1 otherwise.
s32 seq_2ef438(SeqPlayer2ef370* s) {
    if (s->flags & 4) return 0;
    YI__SEQUENCE__Control(s->seq);
    if (func_00239d10(s->seq) == 0) {
        ReqQueue2ef370* q = &s->queue;
        if (!q->empty()) {
            s32 id = q->pop();
            if (id == -1) {
                s->flags |= 4;
                return 0;
            }
            layout_seq_player_set_number(s, id);
        }
    }
    return 1;
}

// Draws a layout sequence player at a position with a colour scaled from 0..128 to 0..1.
void seq_2ef4f8(SeqPlayer2ef370* s, Pos2ef340 pos, Rgba2ef340 c) {
    YI__IMAGE__InitLoadImage(s->cur);
    to_236830(s->cur);
    u8* q = s->seq;
    yi_sequence_set_color(q, c.r * 0.0078125f, c.g * 0.0078125f, c.b * 0.0078125f, c.a * 0.0078125f);
    *(Pos2ef340*)(q + 328) = pos;
    YI__SEQUENCE__Draw(q);
}

void layout_seq_player_play(SeqPlayer2ef370* s, s32 id) {
    s->queue.clear();
    layout_seq_player_set_number(s, id);
}

void layout_seq_player_set_number(SeqPlayer2ef370* s, s32 id) {
    YI__SEQUENCE__SetNumber(s->seq, id);
}

void seq_2ef5e0(SeqPlayer2ef370* s, s32 id) {
    s->queue.push(id);
}

void menu__ImageWidget__clearCache(void) {
    D_00363898 = 0;
}

struct XY2ef628 { s32 x, y; };

// Returns the x/y position of a layout sequence player.
XY2ef628 layout_seq_player_get_pos(SeqPlayer2ef370* s) {
    XY2ef628 r;
    func_0023a9c0(s->seq, &r.x, &r.y);
    return r;
}

// Layout sequence player: reads the current packed color of the sequence and splits it
// into r, g, b, a bytes.
Rgba2ef340 layout_seq_player_get_color(SeqPlayer2ef370* s) {
    Rgba2ef340 c;
    u32 v = func_0023a918(s->seq);
    c.r = v;
    c.g = v >> 8;
    c.b = v >> 16;
    c.a = v >> 24;
    return c;
}

}
