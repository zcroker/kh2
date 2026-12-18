/*
 * System overview: the treasure and prize info windows (dk::TREASURE_INFO and its box, event and
 *   prize variants).
 * What it does in the game: when Sora opens a chest, picks up a prize or gets an item from an
 *   event, a small window shows the item picture and name for a while; requests are queued (8 box
 *   entries, 16 prize messages) and shown one after another.
 * Main functions: dk__TREASURE_INFO_BASE__init/update, dk__TREASURE_BOX_INFO__update/destroy,
 *   dk__TREASURE_EVENT_INFO__init, dk__TREASURE_INFO__update/exit/off, openBoxInfo, openPrizeInfo,
 *   createEventInfo, dk_treasure_info_create_manager.
 * Globals: dk_obj2d_heap, dk_vsync_frame_time and the treasure info, dk::OBJ2D and sprite vtables.
 * Connections: YS::TREASURE (the chest objects) and the 2D object groups.
 */
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../harata/libdk/sprite.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../tozawa/help_gra.hpp"
#include "../harata/libdk/obj2d.hpp"
#include "treasure_info_obj.hpp"
#include "unit_001391c8_structs.hpp"

// ---- 001374c8 from src/anon/batch_w57.cpp
namespace n001374c8 {
u32 func_0013a7e8(u32) asm("func_0013a7e8");
u32 func_0013d7e0(void) asm("func_0013d7e0");
void func_00138d60(void*, u32, u32, u32, u32, u32, u32) asm("func_00138d60");
// Treasure info base init: makes its 2D object and sets its defaults.
void dk__TREASURE_INFO_BASE__init(u8* t, f32 f, u32 a, u32 b, u32 c) asm("dk__TREASURE_INFO_BASE__init");
void dk__TREASURE_INFO_BASE__init(u8* t, f32 f, u32 a, u32 b, u32 c) {
    u32 x = func_0013a7e8(1);
    u32 y = func_0013d7e0();
    func_00138d60(t, 11100, x, y, a, b, 13);
    ((TreasureObj*)t)->field_1a8 = 16;
    ((TreasureObj*)t)->timer = f;
    ((TreasureObj*)t)->item_id = c;
}
}  // namespace n001374c8

// ---- 00137560 from src/anon/batch_w64.cpp
namespace n00137560 {
void func_00139598(u8*) asm("func_00139598");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
void func_001395a8(u8*) asm("func_001395a8");
void dk__Sprite__update(u8*) asm("dk__Sprite__update");
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
// Treasure info window update: counts down its display time, then plays a sound once and
// starts hiding.
void dk__TREASURE_INFO_BASE__update(u8* p) asm("dk__TREASURE_INFO_BASE__update");
void dk__TREASURE_INFO_BASE__update(u8* p) {
    if (0.0f < ((TreasureObj*)p)->timer) {
        ((TreasureObj*)p)->timer = ((TreasureObj*)p)->timer - dk_vsync_frame_time;
        func_00139598(p);
        return;
    }
    f32 lim = -20000.0f;
    if (lim < ((TreasureObj*)p)->timer) {
        func_002ba2e8(10, 0);
        ((TreasureObj*)p)->timer = lim;
    }
    func_001395a8(p);
    dk__Sprite__update(p);
}
}  // namespace n00137560

// ---- 001375f0 from src/anon/batch_wlit.cpp
namespace n001375f0 {
void dk__TREASURE_INFO_BASE__init(u8* p, s32 n, u32 a, u32 b, f32 f) asm("dk__TREASURE_INFO_BASE__init");
void dk__TREASURE_BOX_INFO__init(u8* p, u32 a, u32 b) asm("dk__TREASURE_BOX_INFO__init");
void dk__TREASURE_BOX_INFO__init(u8* p, u32 a, u32 b) {
    dk__TREASURE_INFO_BASE__init(p, 79, a, b, 60.0f);
    ((TreasureObj*)p)->image_data = 0;
}
}  // namespace n001375f0

// ---- 00137630 from src/anon/batch_w65.cpp
namespace n00137630 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
void YS__ITEMPIC__FreeImageData(u32) asm("YS__ITEMPIC__FreeImageData");
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
// Treasure box info teardown: removes its two sprites, frees the item picture and sends signal 36.
void dk__TREASURE_BOX_INFO__destroy(u8* p) asm("dk__TREASURE_BOX_INFO__destroy");
void dk__TREASURE_BOX_INFO__destroy(u8* p) {
    if (((TreasureObj*)p)->image_data) {
        if (dk_obj2d_is_registered(p + 448)) func_00139510(p + 448);
        if (dk_obj2d_is_registered(p + 896)) func_00139510(p + 896);
        YS__ITEMPIC__FreeImageData(((TreasureObj*)p)->image_data);
    }
    YS__SIGNAL__Call(36, 0);
}
}  // namespace n00137630

// ---- 001376b8 from src/anon/batch_wcx2.cpp
namespace n001376b8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct VB30 {
    f32 x, y, z, w;
    VB30& operator=(const VB30& s) { if (this != &s) QCOPY(this, &s); return *this; }
    VB30 operator-(const VB30& b) const
    {
        VB30 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                     : : "r"(this), "r"(&b), "r"(&r) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct Sub4 { u8 pad[396]; void* owner; s32 f400; };
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
void func_00139598(u8*) asm("func_00139598");
s32 YS__ITEMPIC__CanGetImageData(s32) asm("YS__ITEMPIC__CanGetImageData");
u32 YS__ITEMPIC__GetImageData(s32) asm("YS__ITEMPIC__GetImageData");
u32 func_001b1e70(void) asm("func_001b1e70");
void dk__SpriteImage__create(u8*, s32, u32, s32) asm("dk__SpriteImage__create");
void dk__Sprite__create(Sub4*, s32, u32, u8*, s32, s32) asm("dk__Sprite__create");
void YI__IMAGE__SetTexBP(u8*, s32) asm("YI__IMAGE__SetTexBP");
void YI__IMAGE__SetClutBP(u8*, s32) asm("YI__IMAGE__SetClutBP");
void YI__IMAGE__InitLoadImage(u8*) asm("YI__IMAGE__InitLoadImage");
void dk__Obj2D__DoubleSuicideOn(Sub4*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(Sub4*, s32) asm("dk_sprite_set_parent");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
void func_001395a8(u8*) asm("func_001395a8");
void func_00138840__43679(u8*) asm("dk__Sprite__update");
// Per-frame update of the treasure chest info window: loads the item picture when ready,
// creates its sprite and counts down the display timer.
void dk__TREASURE_BOX_INFO__update(u8* p) asm("dk__TREASURE_BOX_INFO__update");
void dk__TREASURE_BOX_INFO__update(u8* p)
{
    if (0.0f < ((TreasureObj*)p)->timer) {
        ((TreasureObj*)p)->timer -= dk_vsync_frame_time;
        func_00139598(p);
        return;
    }
    if (((TreasureObj*)p)->item_id != -1 && !((TreasureObj*)p)->image_data) {
        if (!YS__ITEMPIC__CanGetImageData(((TreasureObj*)p)->item_id)) {
            func_00139598(p);
            return;
        }
        u8* w = p + 480;
        ((TreasureObj*)p)->image_data = YS__ITEMPIC__GetImageData(((TreasureObj*)p)->item_id);
        u32 h = func_001b1e70();
        dk__SpriteImage__create(p + 448, 11100, ((TreasureObj*)p)->image_data, 0);
        dk__Sprite__create((Sub4*)(p + 896), 11100, h, w, 6, 0);
        YI__IMAGE__SetTexBP(w, 14080);
        YI__IMAGE__SetClutBP(w, 10752);
        YI__IMAGE__InitLoadImage(w);
        Sub4* s = (Sub4*)(p + 896);
        s->owner = p;
        dk__Obj2D__DoubleSuicideOn(s);
        if (s->owner) {
            s->f400 = 0;
            dk__Obj2D__DoubleSuicideOn(s);
            if (s->f400) dk_sprite_set_parent(s, 0);
        }
    }
    if (-20000.0f < ((TreasureObj*)p)->timer) {
        func_002ba2e8(10, 0);
        ((TreasureObj*)p)->timer = -20000.0f;
    }
    func_001395a8(p);
    func_00138840__43679(p);
}
}  // namespace n001376b8

// ---- 00137840 from src/anon/tiny_auto80_queue.cpp
namespace n00137840 {
void dk__TREASURE_INFO_BASE__init(...) asm("dk__TREASURE_INFO_BASE__init");
u32 func_0023aa98(...) asm("func_0023aa98");
// Treasure box info HUD: sets it up and picks its mode from the sequence.
void dk_treasure_box_info_init(u32 a0, u32 a1) asm("_Z25dk_treasure_box_info_initjj");
void dk_treasure_box_info_init(u32 a0, u32 a1) {
    u32 treasureObj = a0;
    f32 f12 = 0.0f;
    ((void(*)(u32, u32, u32, u32, f32))dk__TREASURE_INFO_BASE__init)(a0, 76, a1, 0xFFFFFFFFu, f12);
    u32 v0 = func_0023aa98(treasureObj + 24);
    if (v0 == 1) {
        ((TreasureObj*)treasureObj)->field_1b0 = 2;
    }
}
}  // namespace n00137840

// ---- 00137890 from src/anon/batch_w68.cpp
namespace n00137890 {
extern u8* D_00347d5c asm("D_00347d5c");
u32 func_0013a7e8(u32) asm("func_0013a7e8");
void func_00138d60(void*, u32, u32, void*, u32, u32, u32) asm("func_00138d60");
// Sets up the treasure event info window with its item and message ids.
void dk__TREASURE_EVENT_INFO__init(u8* p, u32 a1, u32 itemId, u32 msgId) asm("dk__TREASURE_EVENT_INFO__init");
void dk__TREASURE_EVENT_INFO__init(u8* p, u32 a1, u32 itemId, u32 msgId) {
    u8* base = D_00347d5c + 32;
    u32 r = func_0013a7e8(1);
    func_00138d60(p, 11100, r, base, 77, a1, 0);
    ((TreasureObj*)p)->msg_id = msgId;
    ((TreasureObj*)p)->item_id = itemId;
    ((TreasureObj*)p)->field_1a8 = 16;
    ((TreasureObj*)p)->field_1b0 = 2;
    ((TreasureObj*)p)->image_data = 0;
    ((TreasureObj*)p)->timer_bits = 0;
}
}  // namespace n00137890

// ---- 00137930 from src/anon/batch_w66.cpp
namespace n00137930 {
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00139510(u8*) asm("func_00139510");
struct VObj { void (**vt)(VObj*); };
extern VObj* D_00347d5c asm("D_00347d5c");
extern s32 D_00347d58 asm("D_00347d58");
extern u32 D_00347d60 asm("D_00347d60");
void YS__ITEMPIC__FreeImageData(u32) asm("YS__ITEMPIC__FreeImageData");
// Treasure event info destroy: hides its two sprites and frees the item image.
void dk__TREASURE_EVENT_INFO__destroy(u8* p) asm("dk__TREASURE_EVENT_INFO__destroy");
void dk__TREASURE_EVENT_INFO__destroy(u8* p) {
    u8* b = p + 896;
    u8* a = p + 448;
    if (((TreasureObj*)p)->image_data) {
        if (dk_obj2d_is_registered(a)) func_00139510(a);
        if (dk_obj2d_is_registered(b)) func_00139510(b);
        (*(void (**)(VObj*))((u8*)D_00347d5c->vt + 20))(D_00347d5c);
        YS__ITEMPIC__FreeImageData(((TreasureObj*)p)->image_data);
    }
    D_00347d58--;
    D_00347d60 = 0;
}
}  // namespace n00137930

// ---- 001379e0 from src/anon/batch_w114.cpp
namespace n001379e0 {
static inline void settle(u8* m) {
    dk__Obj2D__DoubleSuicideOn(m);
    if (((DkSprite*)m)->parent) {
        ((DkSprite*)m)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(m);
        if (((DkSprite*)m)->parent_seq) dk_sprite_set_parent(m, 0);
    }
}
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
void dk__Obj2D__DoubleSuicideOn(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u8*, s32) asm("dk_sprite_set_parent");
s32 YS__ITEMPIC__CanGetImageData(s32) asm("YS__ITEMPIC__CanGetImageData");
u32 YS__ITEMPIC__GetImageData(s32) asm("YS__ITEMPIC__GetImageData");
u32 func_001b1e70(void) asm("func_001b1e70");
void dk__SpriteImage__create(u8*, s32, u32, s32) asm("dk__SpriteImage__create");
void dk__Sprite__create(u8*, s32, u32, u8*, s32, s32) asm("dk__Sprite__create");
void YI__IMAGE__SetTexBP(u8*, s32) asm("YI__IMAGE__SetTexBP");
void YI__IMAGE__SetClutBP(u8*, s32) asm("YI__IMAGE__SetClutBP");
void YI__IMAGE__InitLoadImage(u8*) asm("YI__IMAGE__InitLoadImage");
void func_00139598(u8*) asm("func_00139598");
void func_001395a8(u8*) asm("func_001395a8");
void dk__Sprite__update(u8*) asm("dk__Sprite__update");
// Pad state returned by func_00167f18.
struct PadState { u8 pad_0x0[8]; u64 trig; };
PadState* func_00167f18(s32) asm("func_00167f18");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
void func_00138c10(u8*, u32) asm("func_00138c10");
void dk__TREASURE_EVENT_INFO__update(u8* p) asm("dk__TREASURE_EVENT_INFO__update");
// Per-frame update of the window shown when an event gives an item: loads the item
// picture when ready, creates its sprite and counts down the display timer.
void dk__TREASURE_EVENT_INFO__update(u8* p) asm("dk__TREASURE_EVENT_INFO__update");
void dk__TREASURE_EVENT_INFO__update(u8* p) {
    if (((TreasureObj*)p)->item_id != -1) {
        if (((TreasureObj*)p)->image_data == 0) {
            if (YS__ITEMPIC__CanGetImageData(((TreasureObj*)p)->item_id) == 0) {
                func_00139598(p);
                return;
            }
            u8* m = p + 480;
            ((TreasureObj*)p)->image_data = YS__ITEMPIC__GetImageData(((TreasureObj*)p)->item_id);
            u32 t = func_001b1e70();
            dk__SpriteImage__create(p + 448, 11100, ((TreasureObj*)p)->image_data, 0);
            u8* q = p + 896;
            dk__Sprite__create(q, 11100, t, m, 2, 0);
            YI__IMAGE__SetTexBP(m, 14080);
            YI__IMAGE__SetClutBP(m, 10752);
            YI__IMAGE__InitLoadImage(m);
            ((DkSprite*)q)->parent = p;
            settle(q);
        } else {
            f32 f = ((TreasureObj*)p)->timer;
            if (0.0f < f) {
                ((TreasureObj*)p)->timer = f - dk_vsync_frame_time;
            } else {
                PadState* v = func_00167f18(0);
                if (((TreasureObj*)p)->sp.anim != 78 && (v->trig & 0x40c)) {
                    func_002ba2e8(24, 0);
                    func_001395a8(p);
                    func_00138c10(p, 78);
                    func_00138c10(p + 896, 3);
                }
            }
        }
    }
    func_001395a8(p);
    dk__Sprite__update(p);
}
}  // namespace n001379e0

// ---- 00137b88 gap: draw slot of the vtable at 0x347d88
namespace n00137b88 {
struct Printer137 { u8 b[96]; };
void dk__Sprite__draw(u8*) asm("dk__Sprite__draw");
u32 dk__SpriteMessage__drawMessage(u8*) asm("dk__SpriteMessage__drawMessage");
void getSeqActiveXY137(u8*, s32*, s32*) asm("_ZN2dk6Sprite14getSeqActiveXYERiS1_");
s32 GetParamX137(u8*) asm("_ZN2YI8SEQUENCE9GetParamXEv");
s32 GetParamY137(u8*) asm("_ZN2YI8SEQUENCE9GetParamYEv");
s32 GetParamEx137(u8*) asm("_ZN2YI8SEQUENCE10GetParamExEv");
void func_001a98e8_137(Printer137*, s32, u32, s32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void print137(Printer137*, s32, s32, u32) asm("_Z21YS__MESSAGEDRAW__drawjjjj");
// Treasure info window draw: draws the sprite and message, then prints the item name
// text at its position.
void func_00137b88(u8* p) asm("func_00137b88");
void func_00137b88(u8* p) {
    u8* seq = p + 24;
    dk__Sprite__draw(p);
    u32 color = dk__SpriteMessage__drawMessage(p);
    s32 x = 0, y = 0;
    getSeqActiveXY137(p, &x, &y);
    x += GetParamX137(seq);
    y += GetParamY137(seq);
    y += GetParamEx137(seq);
    Printer137 pr;
    func_001a98e8_137(&pr, 0, ((TreasureObj*)p)->msg_id, 16, 2);
    print137(&pr, x, y, color);
}
}  // namespace n00137b88

// ---- 00137c50 from src/anon/batch_w14.cpp
namespace n00137c50 {
void func_001391c8(void*, s32, s32) asm("func_001391c8");
// Treasure info HUD manager setup: clears its prize list and creates its 2D object.
void dk__TREASURE_INFO__create(u8* p) asm("dk__TREASURE_INFO__create");
void dk__TREASURE_INFO__create(u8* p) {
    ((TreasureInfoMgr*)p)->prize_tail = 0;
    ((TreasureInfoMgr*)p)->field_20 = 1;
    ((TreasureInfoMgr*)p)->field_30 = 0;
    ((TreasureInfoMgr*)p)->field_34 = 0;
    ((TreasureInfoMgr*)p)->prize_head = 0;
    ((TreasureInfoMgr*)p)->field_29c0 = 1;
    func_001391c8(p, 11100, 0);
}
}  // namespace n00137c50

// ---- 00137c88 from src/anon/sweep_00137c88_nsa.cpp
namespace n00137c88 {
struct W1622Base0 { virtual void w1622k(); u32 a[3]; };
struct W1622Base : W1622Base0 { u32 x, y; };
struct W1622A : W1622Base {
    u8 sub[344];
    u32 f170[4];
    f32 f180;
    u32 f184[4];
    u8 p, q;
    W1622A& operator=(const W1622A&) asm("treasure_record_operator_assign");
};
struct W1622Sub : W1622Base0 { u32 x, y; } __attribute__((aligned(8)));
struct W1622Blk { u32 vt; u8 body[412]; W1622Blk& operator=(const W1622Blk&) asm("memcpy_unaligned"); } __attribute__((aligned(16)));
struct W1622Req0 : W1622A {
    u32 f198, f19c, f1a0, f1a4, f1a8, f1ac, f1b0;
};
struct W1622Req : W1622Req0 {
    f32 rate;
    u32 f1b8;
};
struct W1622Item1Base : W1622Req {
    W1622Sub b;
    W1622Blk blk;
    W1622A a2;
    u32 f518;
};
struct W1622Item1 : W1622Item1Base {
    u32 f520 __attribute__((aligned(8)));
    u32 f524;
};
struct W1622Item2 : W1622Req {
    u32 tail[8];
};
template <class T, int N> struct W1622Ring {
    s32 head;
    s32 tail;
    T item[N];
    bool empty() { return tail == head; }
    T& front() { return item[tail]; }
    T& pop() { T& r = item[tail]; tail = (tail + 1) % N; return r; }
};
struct W1622Flags {
    u32 bits;
    bool busy() { return bits & 1; }
    bool more() { u32 m = bits & 2; return m != 0; }
    void setBusy() { bits |= 1; }
    void clearBusy() { bits &= ~1; }
    void setMore(bool b) { if (b) bits |= 2; else bits &= ~2; }
};
struct W1622Mgr {
    void* vt;
    u8 pad4[28];
    W1622Flags f1;
    u8 pad24[12];
    W1622Ring<W1622Item1, 8> q1;
    W1622Flags f2;
    W1622Ring<W1622Item2, 16> q2;
};
void dk__TREASURE_BOX_INFO__init(W1622Item1*, u32, u32) asm("dk__TREASURE_BOX_INFO__init");
void dk_treasure_box_info_init(W1622Item2*, u32*) asm("dk_treasure_box_info_init");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// Per-frame update of the treasure info display: pops the next queued treasure box info
// and shows it.
void dk__TREASURE_INFO__update(W1622Mgr* m) asm("dk__TREASURE_INFO__update");
void dk__TREASURE_INFO__update(W1622Mgr* m) {
    if (!m->q1.empty()) {
        W1622Item1* cur = &m->q1.front();
        if (m->f1.busy() == true) {
            dk__TREASURE_BOX_INFO__init(cur, cur->f520, cur->f524);
            m->f1.clearBusy();
            if (m->f1.more() == true) cur->rate = 0;
        } else if (!dk_obj2d_is_registered(cur)) {
            *cur = m->q1.pop();
            m->f1.setBusy();
            m->f1.setMore(!m->q1.empty());
        }
    }
    if (!m->q2.empty()) {
        W1622Item2* cur = &m->q2.front();
        if (m->f2.busy() == true) {
            dk_treasure_box_info_init(cur, cur->tail);
            m->f2.clearBusy();
            if (m->f2.more() == true) cur->rate = 0;
        } else if (!dk_obj2d_is_registered(cur)) {
            *cur = m->q2.pop();
            m->f2.setBusy();
            m->f2.setMore(!m->q2.empty());
        }
    }
}
}  // namespace n00137c88

// ---- 00137fb8 from src/anon/batch_w94.cpp
namespace n00137fb8 {
void zero_one_word(void*) asm("zero_one_word");
void func_0031a838(void*) asm("func_0031a838");
void dk__TREASURE_BOX_INFO__ctor(void*) asm("dk__TREASURE_BOX_INFO__ctor");
void func_00239700(void*) asm("func_00239700");
void dk__TREASURE_INFO__create(void*) asm("dk__TREASURE_INFO__create");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
extern u32 dk_treasure_info_vtable[] asm("dk_treasure_info_vtable");
extern u32 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u32 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u32 dk_treasure_prize_info_vtable[] asm("dk_treasure_prize_info_vtable");
extern u8* volatile dk_treasure_info_manager asm("dk_treasure_info_manager");
typedef u8* (*AllocFn)(void*, u32, u32);
// Creates the treasure info manager: builds the treasure box info windows and the prize
// list.
void dk_treasure_info_create_manager(void) asm("_Z31dk_treasure_info_create_managerv");
void dk_treasure_info_create_manager(void) {
    void** a = *(void***)(dk_obj2d_heap + 20);
    u8* p = (*(AllocFn*)*a)(a, 18320, 0);
    ((TreasureInfoMgr*)p)->field_c = 0;
    ((TreasureInfoMgr*)p)->vtable = dk_treasure_info_vtable;
    u32* r = (u32*)&((TreasureInfoMgr*)p)->field_30;
    zero_one_word(&((TreasureInfoMgr*)p)->field_20);
    u8* q = (u8*)((TreasureInfoMgr*)p)->box_infos;
    for (s32 i = 7; i != -1; i--) {
        dk__TREASURE_BOX_INFO__ctor(q);
        q += 1328;
    }
    r[0] = 0;
    r[1] = 0;
    u8** prizeHead = (u8**)&((TreasureInfoMgr*)p)->prize_head;
    zero_one_word(&((TreasureInfoMgr*)p)->field_29c0);
    q = (u8*)((TreasureInfoMgr*)p)->prizes;
    for (s32 i = 15; i != -1; i--) {
        *(u32**)q = dk_obj2d_vtable;
        func_0031a838(q + 12);
        *(u32**)q = dk_sprite_vtable;
        func_00239700(q + 24);
        ((TreasurePrizeEntry*)q)->field_198 = 0;
        *(u32**)q = dk_treasure_prize_info_vtable;
        q += 476;
    }
    prizeHead[0] = 0;
    prizeHead[1] = 0;
    dk_treasure_info_manager = p;
    dk__TREASURE_INFO__create(dk_treasure_info_manager);
}
}  // namespace n00137fb8

// ---- 001380e8 from src/anon/tiny_auto80_queue.cpp
namespace n001380e8 {
void dk__TREASURE_INFO__exit(void) asm("_Z23dk__TREASURE_INFO__exitv");
extern u32 D_00347d64_380e8 asm("dk_treasure_info_manager");
// Treasure info HUD: destroys it if it exists.
void dk__TREASURE_INFO__exit(void) {
    u32 t7 = D_00347d64_380e8;
    if (t7 != 0u) {
        u32 t6 = *(u32*)((u32)t7 + (s32)(0));
        u32 fp = *(u32*)((u32)t6 + (s32)(16));
        ((void(*)(u32))fp)(t7);
        D_00347d64_380e8 = 0u;
    }
}
}  // namespace n001380e8

// ---- 00138128 from src/anon/tiny.cpp
namespace n00138128 {
void func_00139858(s32) asm("_Z13func_00139858i");
void dk__TREASURE_INFO__on(BD_VALUE* bd) asm("_Z21dk__TREASURE_INFO__onP8BD_VALUE");
void dk__TREASURE_INFO__on(BD_VALUE* bd) { func_00139858(13); }
}  // namespace n00138128

// ---- 00138140 from src/anon/batch_w28.cpp
namespace n00138140 {
void dk__Obj2D__hideGroup(u32) asm("dk__Obj2D__hideGroup");
void dk__Obj2D__leaveGroup(u32) asm("dk__Obj2D__leaveGroup");
struct G347 { u8 pad[0x20]; u32 f20; u8 p2[0xc]; u32 f30; u32 f34; u8 p3[0x29c0 - 0x38]; u32 f29c0; u32 f29c4; u32 f29c8; };
union G347Ptr { G347* p; u32 w; };
extern G347Ptr dk_treasure_info_manager asm("dk_treasure_info_manager");
// Hides the treasure info display (2D group 13) and resets its two display states.
void dk__TREASURE_INFO__off(void) asm("dk__TREASURE_INFO__off");
void dk__TREASURE_INFO__off(void) {
    dk__Obj2D__hideGroup(13);
    dk__Obj2D__leaveGroup(13);
    G347* p = dk_treasure_info_manager.p;
    p->f20 = 1;
    p->f30 = 0;
    p->f34 = 0;
    G347* q = dk_treasure_info_manager.p;
    q->f29c0 = 1;
    q->f29c4 = 0;
    q->f29c8 = 0;
}
}  // namespace n00138140

// ---- 00138190 from src/anon/perm_00138190.cpp
namespace n00138190 {
typedef unsigned char u8;
typedef signed int s32;
typedef struct Item
{
  u8 pad[0x520];
  s32 a;
  s32 b;
  u8 p2[8];
} Item;
typedef struct Ring
{
  s32 head;
  s32 tail;
  u8 pad[8];
  Item e[8];
} Ring;
typedef struct Q
{
  u8 pad[0x30];
  Ring r;
} Q;
extern Q *dk_treasure_info_manager asm("dk_treasure_info_manager");
inline int inline_fn(s32 arg0, Ring *arg1)
{
  return ((arg0 - arg1->tail) + 8) % 8;
}
// Queues a treasure box info window (item `a`, `b`) in the 8-entry ring if there is
// room.
void dk__TREASURE_INFO__openBoxInfo(s32 a, s32 b) asm("dk__TREASURE_INFO__openBoxInfo");
void dk__TREASURE_INFO__openBoxInfo(s32 a, s32 b)
{
  Q *q = dk_treasure_info_manager;
  Ring *r = &q->r;
  s32 h = q->r.head;
  s32 n;
  if (inline_fn(h, r) < 7)
  {
    Item *it;
    q->r.head = (h + 1) % 8;
    it = &r->e[h];
    it->a = a;
    it->b = b;
  }
}
}  // namespace n00138190

// ---- 00138210 from src/anon/batch_w233.cpp
namespace n00138210 {
extern u8* dk_treasure_info_manager asm("dk_treasure_info_manager");
void func_00192c90(u32, void*) asm("func_00192c90");
void func_00192b30(u32) asm("func_00192b30");
// Queues a prize info message (16-entry ring) to show in the treasure info display.
void dk__TREASURE_INFO__openPrizeInfo(u32 a) asm("dk__TREASURE_INFO__openPrizeInfo");
void dk__TREASURE_INFO__openPrizeInfo(u32 a) {
    u8* q = (u8*)&((TreasureInfoMgr*)dk_treasure_info_manager)->prize_head;
    s32 h = *(s32*)q;
    s32 d = h - ((s32*)q)[1];  // prize_tail, the word after prize_head
    s32 r = (d + 16) % 16;
    if (r < 15) {
        *(s32*)q = (h + 1) % 16;
        func_00192c90(a, q + h * 476 + 452);
        func_00192b30(a);
    }
}
}  // namespace n00138210

// ---- 001382b8 from src/harata/libdk/treasure_info.cpp
namespace n001382b8 {
extern u32 D_00347d58 asm("D_00347d58");
u32 Tz__CampMenu__Start(u32, u32) asm("Tz__CampMenu__Start");
}  // namespace n001382b8
namespace dk {
u32 TREASURE_INFO::openEventInfo(s32 a0) { using namespace ::n001382b8; using ::n001382b8::D_00347d58; using ::n001382b8::Tz__CampMenu__Start;
    u32 r4 = (u32)a0, r5 = (u32)-1;
    *(u32*)((u32)&D_00347d58 + (s32)(0)) = r4;
    r4 = 7u;
    return Tz__CampMenu__Start(r4, r5);
}
}  // namespace dk

// ---- 001382e0 from src/anon/batch_w99.cpp
namespace n001382e0 {
struct Alloc1382 { struct VT { u8* (*alloc)(void*, u32, u32); }* vt; };
struct Mgr1382 { u8 pad[20]; Alloc1382* heap; };
extern Mgr1382* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_image_vtable[] asm("dk_sprite_image_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_treasure_event_info_vtable[] asm("dk_treasure_event_info_vtable");
extern u8* D_00347d5c asm("D_00347d5c");
extern u8* D_00347d60 asm("D_00347d60");
u8** YS__TREASURE__GetInfo(void) asm("YS__TREASURE__GetInfo");
void YS__ITEMPIC__ReadImage(u8*) asm("YS__ITEMPIC__ReadImage");
void func_002361a0(u8*) asm("func_002361a0");
u32 func_0013a7d0(s32) asm("func_0013a7d0");
void dk__SpriteImage__create(u8*, s32, u32, s32) asm("dk__SpriteImage__create");
void func_0031a838(u8*) asm("func_0031a838");
void func_00239700(u8*) asm("func_00239700");
void dk__TREASURE_EVENT_INFO__init(u8*, u8*, u8*, u8*) asm("dk__TREASURE_EVENT_INFO__init");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");

static inline u8* Alloc1382n(u32 n) { Alloc1382* h = dk_obj2d_heap->heap; return h->vt->alloc(h, n, 0); }

// Creates the window shown when an event gives an item: reads the item picture and
// creates its sprites.
void dk__TREASURE_INFO__createEventInfo(void) asm("dk__TREASURE_INFO__createEventInfo");
void dk__TREASURE_INFO__createEventInfo(void)
{
    u8** cfg = YS__TREASURE__GetInfo();
    YS__ITEMPIC__ReadImage(cfg[2]);
    u8* a = Alloc1382n(448);
    *(u8**)a = dk_obj2d_vtable;
    ((Obj2DData*)a)->flags = 0;
    *(u8**)a = dk_sprite_image_vtable;
    func_002361a0(a + 32);
    D_00347d5c = a;
    dk__SpriteImage__create(D_00347d5c, 6000, func_0013a7d0(1), 0);
    u8* b = Alloc1382n(1312);
    ((TreasureObj*)b)->sp.vt = (u32*)dk_obj2d_vtable;
    func_0031a838(b + 12);
    ((TreasureObj*)b)->sp.vt = (u32*)dk_sprite_vtable;
    func_00239700(b + 24);
    ((TreasureObj*)b)->sub_image.vtable = dk_obj2d_vtable;
    ((TreasureObj*)b)->field_198 = 0;
    ((TreasureObj*)b)->sp.vt = (u32*)dk_treasure_event_info_vtable;
    func_0031a838(b + 460);
    ((TreasureObj*)b)->sub_image.vtable = dk_sprite_image_vtable;
    func_002361a0(b + 480);
    ((TreasureObj*)b)->sprite2.vt = (u32*)dk_obj2d_vtable;
    func_0031a838(b + 908);
    ((TreasureObj*)b)->sprite2.vt = (u32*)dk_sprite_vtable;
    func_00239700(b + 920);
    D_00347d60 = b;
    dk__TREASURE_EVENT_INFO__init(b, cfg[0], cfg[2], cfg[1]);
    func_002ba2e8(10, 0);
}
}  // namespace n001382e0

// ---- 00138440 from src/harata/libdk/treasure_info.cpp
namespace n00138440 {
extern u32 D_00347d60 asm("D_00347d60");
extern "C" u32 dk_treasure_info_open_event_info(u32) asm("_Z22dk_obj2d_is_registeredjjjj");
}  // namespace n00138440
namespace dk {
u32 TREASURE_INFO::isEventInfoExist() { using namespace ::n00138440; using ::n00138440::D_00347d60; using ::n00138440::dk_treasure_info_open_event_info;
    u32 r14 = D_00347d60;
    u32 r2 = 0u;
    if (r14 != 0u) {
        r2 = dk_treasure_info_open_event_info(r14);
    }
    return r2;
}
}  // namespace dk

// ---- 00138470 from src/harata/libdk/treasure_info.cpp
namespace n00138470 {
extern u32 D_00347d58 asm("D_00347d58");
}  // namespace n00138470
namespace dk {
u32 TREASURE_INFO::isEventInfoAllEnd() { using namespace ::n00138470; using ::n00138470::D_00347d58;
    u32 v = D_00347d58;
    return (v < 1u);
}
}  // namespace dk

