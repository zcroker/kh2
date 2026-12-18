/*
 * System overview: shared camp menu widgets.
 * What it does in the game: small parts used by many menu screens: the munny counter and play
 * time display, the selection history (SelHist), help pictures (HelpGra), menu file loading, and
 * the Journal story page cleanup.
 * Main classes: Tz::MunnyDraw (Create/Leave), Tz::TimeDraw (Create/Leave), Tz::SelHist (Create,
 * SetSeqList2, FadeOut, LeaveAll, Exit), Tz::HelpGra (ctor, update), Tz::MenuFile (alloc,
 * buildData, read request), Tz::JmInfo::IsLoaded.
 * Globals: the menu widget work at 0x35f468-0x35f480.
 * Connections: Tz::CmComm::SetDrawMunnies/SetDrawTime, Tz::MultiSeq, Tz::LightCur, dk::Obj2D
 * sprites.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tz/ui_accessors.hpp"
#include "../tozawa/jm_info.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/item_stat.hpp"
#include "../harata/libdk/obj2d.hpp"
#include "../tozawa/load_data.hpp"
#include "unit_0028f1e0.hpp"

// Any object called through its vtable in this file (slot n = vt[n]).
struct TzVtObj { u32* vt; };

// The Tz::ItemStat fields that ItemStatData (unit_0028f1e0.hpp) does not name.
struct ItemStatView {
    u8 pad_0x0[4];
    u8 items_4[5][436];   // 0x0004 three arrays of 436-byte objects, destroyed through vtable slot 3
    u8 items_888[5][436]; // 0x0888
    u8 items_110c[15][436]; // 0x110c
    u8 field_2a98[120];   // 0x2a98 (cleared by Init)
    u8 pad_0x2b10[0x10];  // 0x2b10 ItemStatData::layout .. field_2b1c
    u16 field_2b20[7];    // 0x2b20 (copied from Init argument 6)
    u16 field_2b2e[7];    // 0x2b2e (copied from Init argument 5)
    u8 field_2b3c[8];     // 0x2b3c (constructors clear 16 bytes from here)
    u8 field_2b44[7];     // 0x2b44 (constructors fill with 100)
};
typedef char check_ItemStatView_items_888[(offsetof(ItemStatView, items_888) == 0x888) ? 1 : -1];
typedef char check_ItemStatView_items_110c[(offsetof(ItemStatView, items_110c) == 0x110c) ? 1 : -1];
typedef char check_ItemStatView_2a98[(offsetof(ItemStatView, field_2a98) == 0x2a98) ? 1 : -1];
typedef char check_ItemStatView_2b20[(offsetof(ItemStatView, field_2b20) == 0x2b20) ? 1 : -1];
typedef char check_ItemStatView_2b2e[(offsetof(ItemStatView, field_2b2e) == 0x2b2e) ? 1 : -1];
typedef char check_ItemStatView_2b44[(offsetof(ItemStatView, field_2b44) == 0x2b44) ? 1 : -1];

// 0028f1e0 (from src/anon/batch_wcx.cpp)
namespace n0028f1e0 {
// Hermite interpolation between two animation keys at time `x`, using each key's value
// and tangents.
f32 hermite_key_interp(f32* a, f32* b, f32 x) asm("hermite_key_interp");
f32 hermite_key_interp(f32* a, f32* b, f32 x)
{
    f32 dx = b[0] - a[0];
    f32 t = (x - a[0]) / dx;
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 h00 = t3 + t3 - t2 * 3.0f + 1.0f;
    f32 h01 = t3 * -2.0f + t2 * 3.0f;
    f32 h10 = t3 - (t2 + t2) + t;
    f32 h11 = t3 - t2;
    return h00 * a[1] + h01 * b[1] + (h10 * a[3] + h11 * b[2]) * dx;
}
}  // namespace n0028f1e0

// 0028f280 (from src/anon/batch_w1601.cpp)
namespace n0028f280 {
// ---- c4.cpp
union UG_0028f280 { u8* p; u32 i; };
extern UG_0028f280 sel_hist_entries asm("sel_hist_entries");
extern u32 sel_hist_image asm("sel_hist_image");
extern u32 sel_hist_seq asm("sel_hist_seq");
extern u32 sel_hist_layout asm("sel_hist_layout");
extern u16 D_0035f468[] asm("D_0035f468");
extern u16 sel_hist_seq_list2[] asm("sel_hist_seq_list2");
extern u16 D_0035f478[] asm("D_0035f478");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
u32 func_00103570(void) asm("func_00103570");
void* func_001063f0(u32, u32) asm("func_001063f0");
void func_00239700(u8*) asm("func_00239700");
void func_0028d140(u8*) asm("func_0028d140");
struct Rec0028f280 {
    u8 a[436];
    u8 b[444];
    u32 f880;
    void* operator new[](unsigned int sz, u32 h) { return func_001063f0(sz, h); }
    inline Rec0028f280() __attribute__((always_inline));
    ~Rec0028f280() {}
};
inline Rec0028f280::Rec0028f280() {
        ((DkSpriteMessage*)a)->sprite.flags = 0;
        ((DkSpriteMessage*)a)->sprite.vt = (u32)dk_sprite_vtable;
        func_00239700((u8*)&((DkSpriteMessage*)a)->sprite.seq);
        ((DkSpriteMessage*)a)->sprite.vt = (u32)dk_sprite_message_vtable;
        ((DkSpriteMessage*)a)->text = 0;
        func_0028d140(b);
}
// Selection history init: stores the image, sequence and layout ids, allocates 4 entries
// and copies the layout and sequence numbers.
void Tz__SelHist__Init(u32 a, u32 b, u32 c, u16* d, u16* e) asm("Tz__SelHist__Init");
void Tz__SelHist__Init(u32 a, u32 b, u32 c, u16* d, u16* e)
{
    s32 k;
    sel_hist_image = a;
    sel_hist_seq = b;
    sel_hist_layout = c;
    sel_hist_entries.p = (u8*)new (func_00103570()) Rec0028f280[4];
    for (k = 0; k < 4; k++) ((Rec0028f280*)sel_hist_entries.p)[k].f880 = 0;
    for (k = 0; k < 3; k++) {
        D_0035f468[k] = d[k];
        sel_hist_seq_list2[k] = d[k];
        D_0035f478[k] = e[k];
    }
}
}  // namespace n0028f280

// 0028f3e8 (from src/anon/batch_w8023.cpp)
namespace n0028f3e8 {
extern s32 sel_hist_image asm("sel_hist_image");
extern s32 sel_hist_seq asm("sel_hist_seq");
extern s32 sel_hist_layout asm("sel_hist_layout");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
void Tz__LightCur__dtor(void*) asm("Tz__LightCur__dtor");
void yi_sequence_dtor_28f3e8(void*) asm("_ZN2YI8SEQUENCED1Ev");
struct A0_28f3e8 { ~A0_28f3e8() { dk__Obj2D__dtor_base(this); } };
struct M18_28f3e8 { u8 d[0x1b4 - 0x18]; ~M18_28f3e8() { yi_sequence_dtor_28f3e8(this); } };
struct B0_28f3e8 : A0_28f3e8 { void* vt; u8 pad[20]; M18_28f3e8 m; ~B0_28f3e8() { vt = dk_sprite_vtable; } };
struct M1b4_28f3e8 { u8 d[884 - 436]; ~M1b4_28f3e8() { Tz__LightCur__dtor(this); } };
struct C0_28f3e8 : B0_28f3e8 { M1b4_28f3e8 m2; ~C0_28f3e8() {} };
extern "C" C0_28f3e8* sel_hist_entries;
extern C0_28f3e8* D_0035f480_b asm("sel_hist_entries");
// Shuts down the selection history: clears its ids and destroys the entry array.
void Tz__SelHist__Exit(void) asm("Tz__SelHist__Exit");
void Tz__SelHist__Exit(void) {
    sel_hist_image = -1;
    sel_hist_seq = -1;
    sel_hist_layout = 0;
    if (sel_hist_entries) {
        C0_28f3e8* p = sel_hist_entries + ((s32*)sel_hist_entries)[-1];
        for (;;) {
            if (sel_hist_entries == p) break;
            --p;
            p->~C0_28f3e8();
        }
        operator delete[]((s32*)D_0035f480_b - 1);
        D_0035f480_b = 0;
    }
}
}  // namespace n0028f3e8

// 0028f4a0 (from src/anon/batch_w15.cpp)
namespace n0028f4a0 {
extern u16 sel_hist_seq_list2[3] asm("sel_hist_seq_list2");
void Tz__SelHist__SetSeqList2(u16* src) asm("Tz__SelHist__SetSeqList2");
void Tz__SelHist__SetSeqList2(u16* src) {
    for (int i = 0; i < 3; i++) sel_hist_seq_list2[i] = src[i];
}
}  // namespace n0028f4a0

// 0028f4d8 (from src/anon/batch_w288.cpp)
namespace n0028f4d8 {
// --- 0028f4d8
struct Lay { u8 p[40]; void* f28; };
extern u32 sel_hist_entries asm("sel_hist_entries");
#define BASE ((u8*)sel_hist_entries)
extern u32 sel_hist_layout asm("sel_hist_layout");
extern s32 sel_hist_seq asm("sel_hist_seq");
extern s32 sel_hist_image asm("sel_hist_image");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s16 sel_hist_seq_list2[] asm("sel_hist_seq_list2");
extern s16 D_0035f468[] asm("D_0035f468");
extern u8 D_0035f478[] asm("D_0035f478");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
Lay* tz_getLayout(void*) asm("_ZN2Tz6Layout9getLayoutEv");
void* yi_GetSequenceUnit(void*, s32) asm("_ZN2YI6LAYOUT15GetSequenceUnitEi");
void* yi_GetImage(void*, s32) asm("_ZN2YI12IMAGE_FREEZE8GetImageEi");
void dk_SpriteMessage_create(void*, s32, void*, void*, s32, void*, s32) asm("_ZN2dk13SpriteMessage6createEiPvPN2YI5IMAGEEiPKN2YS7MESSAGEEii");
s32 yi_GetParamEx(void*) asm("_ZN2YI8SEQUENCE10GetParamExEv");
void dk_setOffsetPos(void*, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
void dk_getSeqPraramXYOff(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void tz_SetMsgId(s32, s32) asm("_ZN2Tz7SelHist8SetMsgIdEii");
void Tz__LightCur__Create(void*, s32, s32, s32, void*, void*, s32) asm("Tz__LightCur__Create");
void Tz__LightCur__setParent(void*, void*) asm("Tz__LightCur__setParent");
// record_set_value_refresh
void Tz__SelHist__Create(s32 idx, s32 msg, u8 sel) asm("Tz__SelHist__Create");
void Tz__SelHist__Create(s32 idx, s32 msg, u8 sel) {
    u8* e = BASE + idx * 884;
    if (dk_obj2d_is_registered(e)) return;
    void* unit = yi_GetSequenceUnit(tz_getLayout((void*)sel_hist_layout), sel_hist_seq);
    void* img = yi_GetImage(tz_getLayout((void*)sel_hist_layout)->f28, sel_hist_image);
    s32 id = tz_menu_priority;
    s16* t = sel ? sel_hist_seq_list2 : D_0035f468;
    dk_SpriteMessage_create(e, id, unit, img, t[0], 0, 0);
    ((SelHistEntry*)e)->spr.sprite.sq_num = t[2];
    dk_setOffsetPos(e, yi_GetParamEx((u8*)&((SelHistEntry*)e)->spr.sprite.seq) * idx, 0);
    dk_getSeqPraramXYOff(e);
    ((SelHistEntry*)e)->spr.font_type = 1;
    if (msg >= 0) tz_SetMsgId(idx, msg);
    s32 off = idx * 884;
    *(u32*)&((SelHistEntry*)e)->spr.text = ((SelHistEntry*)sel_hist_entries)[idx].msg;
    Tz__LightCur__Create(BASE + off + 436, tz_menu_priority + 1, sel_hist_seq, sel_hist_image, (void*)sel_hist_layout, D_0035f478, 0);
    Tz__LightCur__setParent(BASE + off + 436, e);  // record_set_value_refresh
}
}  // namespace n0028f4d8

// 0028f690 (from src/anon/batch_w43.cpp)
namespace n0028f690 {
extern u8* sel_hist_entries asm("sel_hist_entries");
struct Ent8 { s16 ids[3]; s16 pad; };
extern Ent8 D_0035f468[] asm("D_0035f468");
// 0028e5e0: moved to src/anon/unit_0028c878.cpp

Ent8* record884_type_index(s32 i) asm("record884_type_index");
Ent8* record884_type_index(s32 i) {  // record884_type_index
    u8* q = sel_hist_entries;
    q += i * 884;
    s32 v = ((SelHistEntry*)q)->spr.sprite.anim;
    Ent8* r = 0;
    for (s32 k = 0; k < 3; k++)
        if (v == D_0035f468[0].ids[k]) r = &D_0035f468[0];
    if (!r) r = &D_0035f468[1];
    return r;
}
}  // namespace n0028f690

// 0028f6f0 (from src/anon/batch_wcx2.cpp)
namespace n0028f6f0 {
union UG_0028f6f0 { u8* p; u32 i; };
extern UG_0028f6f0 sel_hist_entries asm("sel_hist_entries");
s32 func_00139d78_f6f0(u8*) asm("dk_obj2d_is_registered");
s16* record884_type_index(s32) asm("record884_type_index");
void func_00138c10_f6f0(u8*, s32) asm("func_00138c10");
void func_0028d5d0(u8*) asm("func_0028d5d0");
// Fades out the selection history entry `i` when it is on screen.
void Tz__SelHist__FadeOut(s32 i) asm("Tz__SelHist__FadeOut");
void Tz__SelHist__FadeOut(s32 i) {  // record884_refresh_by_index
    if (!sel_hist_entries.p) return;
    s32 off = i * 884;
    if (!func_00139d78_f6f0(sel_hist_entries.p + off)) return;
    s16* v = record884_type_index(i);  // record884_type_index
    if (((SelHistEntry*)(sel_hist_entries.p + off))->spr.sprite.anim == v[1]) return;
    func_00138c10_f6f0(sel_hist_entries.p + off, v[1]);
    ((SelHistEntry*)(sel_hist_entries.p + off))->spr.sprite.sq_num = -1;
    func_0028d5d0(((SelHistEntry*)(sel_hist_entries.p + off))->light_cur);
}
}  // namespace n0028f6f0

// 0028f7a0 (from src/anon/tiny_auto80_queue.cpp)
namespace n0028f7a0 {
extern "C" void Tz__SelHist__FadeOut(...) asm("Tz__SelHist__FadeOut");
// 0028eb38: moved to src/anon/unit_0028c878.cpp

void func_0028f7a0() asm("_ZN2Tz7SelHist10FadeOutAllEv");
extern s32 D_0035f480_g asm("sel_hist_entries");
// Fades out the four menu selection-history entries when the history is active.
void func_0028f7a0() {
    s32 s0 = 0;
    if (D_0035f480_g != 0) {

        do {
            Tz__SelHist__FadeOut((u32)s0);  // record884_refresh_by_index
            s0 = s0 + 1;
        } while (s0 < 4);
    }
}
}  // namespace n0028f7a0

// 0028f7e8 (from src/anon/batch_w54.cpp)
namespace n0028f7e8 {
extern void (*menu_pause_exit_callback)(void) asm("void");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
extern u8* sel_hist_entries asm("sel_hist_entries");
void func_00139510(void*) asm("func_00139510");
s32 func_0028d6e8(void*) asm("func_0028d6e8");
// Tz::JmStory::LeaveAllPost(...)
void JmStory_LeaveAllPost(s32 i) asm("_ZN2Tz7JmStory12LeaveAllPostEz");
void JmStory_LeaveAllPost(s32 i) {
    if (!sel_hist_entries) return;
    s32 off = i * 884;
    if (dk_obj2d_is_registered(sel_hist_entries + off)) func_00139510(sel_hist_entries + off);
    if (func_0028d6e8(((SelHistEntry*)(sel_hist_entries + off))->light_cur)) func_00139510(((SelHistEntry*)(sel_hist_entries + off))->light_cur);
}
}  // namespace n0028f7e8


// 0028f878 (from src/anon/batch_w8004.cpp)
namespace n0028f878 {
extern "C" u8* sel_hist_entries;
union GPi_w8004 { u8* p; s32 i; };
extern GPi_w8004 D_0035f480u_w8004 asm("sel_hist_entries");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
s32 func_0028d6e8(void*) asm("func_0028d6e8");
// The exit test inside a for(;;) with break keeps the loop counting up (slti 4).
void Tz__SelHist__LeaveAll(void*) asm("Tz__SelHist__LeaveAll");
void Tz__SelHist__LeaveAll(void*) {
    s32 i;
    if (sel_hist_entries) {
        for (i = 0;;) {
            if (dk_obj2d_is_registered(sel_hist_entries + i * 884)) func_00139510(sel_hist_entries + i * 884);
            ((SelHistEntry*)sel_hist_entries)[i].msg = 0;
            if (func_0028d6e8(D_0035f480u_w8004.p + i * 884 + 436)) func_00139510(D_0035f480u_w8004.p + i * 884 + 436);
            i++;
            if (i >= 4) break;
        }
    }
}
}  // namespace n0028f878

// 0028f930 (from src/anon/batch_wcx.cpp)
namespace n0028f930 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
extern u8* sel_hist_entries asm("sel_hist_entries");
s32 func_0028d6e8(u8*) asm("func_0028d6e8");
// Selection history: returns true if any (or the given) history entry is still shown.
s32 Tz__SelHist__isExist(s32 k) asm("Tz__SelHist__isExist");
s32 Tz__SelHist__isExist(s32 k)
{
    s32 r = 0;
    for (s32 i = 0; i < 4; i++) {
        if (k >= 0 && k != i) continue;
        if (dk_obj2d_is_registered(sel_hist_entries + i * 884) || func_0028d6e8(sel_hist_entries + i * 884 + 436)) { r = 1; break; }
    }
    return r;
}
}  // namespace n0028f930

// 0028f9d8 (gap: unwritten in the old code)
namespace n0028f9d8 {
extern u8* sel_hist_entries asm("sel_hist_entries");
s32 f_139d78(u8*) asm("dk_obj2d_is_registered");
u8* f_28f690(s32) asm("record884_type_index");
u32 f_28d6e8(u8*) asm("_ZN2Tz8LightCur7isExistEv");
// Returns 1 if the selection history entry `idx` (or all four when negative) is on its
// final animation, refreshing the light cursor.
s32 func_0028f9d8(s32 idx) {
    s32 r = 1;
    s32 off = 0;
    for (s32 i = 0; i < 4; i++, off += 884) {
        if (idx >= 0 && idx != i) continue;
        if (!f_139d78(sel_hist_entries + off)) continue;
        u8* e = f_28f690(i);
        SelHistEntry* o = (SelHistEntry*)(sel_hist_entries + off);
        if (o->spr.sprite.anim != ((TzSelType*)e)->ids[2]) { r = 0; break; }
        f_28d6e8(o->light_cur);
    }
    return r;
}
}  // namespace n0028f9d8

// 0028fa98 (from src/anon/auto80_199_queue.cpp)
namespace n0028fa98 {
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 func_0028da70(...) asm("func_0028da70");
extern u32 sel_hist_entries asm("sel_hist_entries");
u32 record884_type_index(u32) asm("record884_type_index");
// 0028ea30: moved to src/anon/unit_0028c878.cpp

void func_0028fa98(s32 which) asm("_ZN2Tz5CmTop12LeaveListAllEv");
void func_0028fa98(s32 which) {
    u32 i = 0;
    u32 off = 0;
    do {
        if (which < 0 || which == (s32)i) {
            if (dk_obj2d_is_registered(sel_hist_entries + off) != 0) {
                u32 p = record884_type_index(i);  // record884_type_index
                func_0028da70(sel_hist_entries + off, (u32)((TzSelType*)p)->ids[2]);
            }
        }
        i += 1;
        off += 884;
    } while ((s32)i < 4);
}
}  // namespace n0028fa98

// 0028fb28 (from src/anon/batch_w15.cpp)
namespace n0028fb28 {
void SetMsgId_impl(void* self, int id, int) asm("_ZN2Tz7SelHist8SetMsgIdEii");
u32 get_msg_00192048(int) asm("_Z16YS__MESSAGE__Getjjjj");
void set_msg_0028fb68(void*, u32) asm("_ZN2Tz7SelHist6SetMsgEiPKN2YS7MESSAGEE");
// Sets a selection history message by id, or empty for a negative id.
void SetMsgId_impl(void* self, int id, int) {
    u32 m = 0;
    if (id >= 0) m = get_msg_00192048(id);
    set_msg_0028fb68(self, m);
}
}  // namespace n0028fb28


// 0028fb68 (from src/anon/tiny_auto80_solver.cpp)
namespace n0028fb68 {
void func_0028fb68(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_0028fb68");
extern u32 sel_hist_entries asm("sel_hist_entries");
// Stores the message id for a selection history entry.
void func_0028fb68(u32 a0, u32 msg, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_ZN2Tz7SelHist6SetMsgEiPKN2YS7MESSAGEE");
void func_0028fb68(u32 a0, u32 msg, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 stride = 884u;
    u32 base = sel_hist_entries;
    u32 p = (u32)(a0 * stride + base);
    ((SelHistEntry*)p)->msg = msg;
}
}  // namespace n0028fb68

// 0028fb88 (from src/anon/batch_w81.cpp)
namespace n0028fb88 {
// --- 0028fb88: allocate the two sub-objects through the global allocator
typedef u8* (*VFnP81)(...);
struct VObjP81 { VFnP81* vt; };
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239700(u8*) asm("func_00239700");
void Tz__MultiSeq__MultiSeq(u8*) asm("Tz__MultiSeq__MultiSeq");
void set_short_pair(u32, u32) asm("set_short_pair");
// Builds the munny counter parts: allocates a sprite and a multi-sequence from the 2D
// object heap, stores the three sprite ids and the position, then sets the position
// pair.
void munnydraw_construct_parts(u8** o, u32 a, u32 b, u16* c) asm("munnydraw_construct_parts");
void munnydraw_construct_parts(u8** o, u32 a, u32 b, u16* c) {
    VObjP81* al = (VObjP81*)((TzHeapHolder*)dk_obj2d_heap)->heap;
    u8* p = al->vt[0](al, 408, 0);
    ((DkSprite*)p)->flags = 0;
    ((DkSprite*)p)->vt = (u32)dk_sprite_vtable;
    func_00239700((u8*)&((DkSprite*)p)->seq);
    o[0] = p;
    al = (VObjP81*)((TzHeapHolder*)dk_obj2d_heap)->heap;
    u8* q = al->vt[0](al, 60, 0);
    Tz__MultiSeq__MultiSeq(q);  // obj_ctor_36f440
    o[1] = q;
    s32 i;
    TzDrawParts* d = (TzDrawParts*)o;
    for (i = 0; i < 3; i++) d->ids[i] = c[i];
    d->field_10 = a;
    set_short_pair(a, b);
}
}  // namespace n0028fb88

// 0028fc78 (from src/anon/batch_w82.cpp)
namespace n0028fc78 {
struct Alloc0014 { struct VT { void* (*alloc)(void*, u32, u32); }* vt; };
struct Mgr0014 { u8 pad[20]; Alloc0014* heap; };
extern Mgr0014* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239700(u8*) asm("func_00239700");
void Tz__MultiSeq__MultiSeq(void*) asm("Tz__MultiSeq__MultiSeq");
void set_short_pair(u32, u32) asm("set_short_pair");
static inline void* Alloc82(u32 n) { Alloc0014* h = dk_obj2d_heap->heap; return h->vt->alloc(h, n, 0); }
// Munny counter constructor: allocates the sprite and the multi-sequence from the 2D
// heap, stores the three sprite ids and the position, then sets the position pair.
void Tz__MunnyDraw__MunnyDraw(Mgr0014** a0, u32 a1, u32 a2, u16* a3) asm("Tz__MunnyDraw__MunnyDraw");
void Tz__MunnyDraw__MunnyDraw(Mgr0014** a0, u32 a1, u32 a2, u16* a3)
{
    u8* o = (u8*)Alloc82(408);
    s32 i;
    ((DkSprite*)o)->flags = 0;
    ((DkSprite*)o)->vt = (u32)dk_sprite_vtable;
    func_00239700((u8*)&((DkSprite*)o)->seq);
    a0[0] = (Mgr0014*)o;
    o = (u8*)Alloc82(60);
    Tz__MultiSeq__MultiSeq(o);  // obj_ctor_36f440
    a0[1] = (Mgr0014*)o;
    for (i = 0; i < 3; i++) ((TzDrawParts*)a0)->ids[i] = a3[i];
    ((TzDrawParts*)a0)->field_10 = a1;
    set_short_pair(a1, a2);
}
}  // namespace n0028fc78

// 0028fd68 (from src/anon/auto80_199_queue.cpp)
namespace n0028fd68 {
void munnydraw_leave_parts(u32) asm("munnydraw_leave_parts");
struct Obj_0028fd68 {
    u32 p0;

u32 p1;

};
// Removes the munny counter's parts and deletes its two objects.
void Tz__MunnyDraw__Leave(Obj_0028fd68* self) asm("Tz__MunnyDraw__Leave");
void Tz__MunnyDraw__Leave(Obj_0028fd68* self) {
    munnydraw_leave_parts((u32)self);
    if (self->p0 != 0) {
        u32 p = self->p0;
        ((void(*)(u32))(((TzVtObj*)p)->vt[4]))(p);
        self->p0 = 0;
    }
    if (self->p1 != 0) {
        u32 p = self->p1;
        ((void(*)(u32))(((TzVtObj*)p)->vt[4]))(p);
        self->p1 = 0;
    }
}
}  // namespace n0028fd68

// 0028fdd0 (from src/anon/auto80_199_queue.cpp)
namespace n0028fdd0 {
void munnydraw_leave_parts(u32) asm("munnydraw_leave_parts");
struct Obj_0028fdd0 {
    u32 p0;

u32 p1;

};
// Munny counter destructor: removes its parts and deletes its two objects.
void Tz__MunnyDraw__dtor(Obj_0028fdd0* self) asm("Tz__MunnyDraw__dtor");
void Tz__MunnyDraw__dtor(Obj_0028fdd0* self) {
    munnydraw_leave_parts((u32)self);
    if (self->p0 != 0) {
        u32 p = self->p0;
        ((void(*)(u32))(((TzVtObj*)p)->vt[4]))(p);
        self->p0 = 0;
    }
    if (self->p1 != 0) {
        u32 p = self->p1;
        ((void(*)(u32))(((TzVtObj*)p)->vt[4]))(p);
        self->p1 = 0;
    }
}
}  // namespace n0028fdd0

// 0028fe38 (from src/anon/batch_wcx2.cpp)
namespace n0028fe38 {
// 128-bit copies (lq/sq) are hand-written asm in the original.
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
void munnydraw_is_exist(u8*, u32, u32, u32) asm("munnydraw_is_exist");
void func_001386e0_fe38(u32, u32, u32, u32, s32, u32) asm("dk__Sprite__create");
void func_00259020(u32, u32, u32, u32, u32, u16*, u32, u32) asm("func_00259020");
void func_0028ff00(u8*) asm("func_0028ff00");
union UH28f { u16 h; s32 i; };
// Munny counter draw: sets its sprites and prints the digits of the value.
void func_0028fe38_fe38(u8* p, u32 a1, u32 a2, u32 a3) asm("Tz__MunnyDraw__Create");
void func_0028fe38_fe38(u8* p, u32 a1, u32 a2, u32 a3) {
    munnydraw_is_exist(p, a1, a2, a3);
    TzDrawParts* m = (TzDrawParts*)p;
    func_001386e0_fe38((u32)m->obj2d, a1, a2, a3, m->ids[0], 0);
    ((DkSprite*)m->obj2d)->sq_num = m->ids[2];
    u16 buf[6];
    u16* d = buf;
    for (s32 i = 5; i >= 0; i--) *d++ = ((UH28f*)&m->field_10)->h;
    func_00259020((u32)m->multiseq, (u32)m->obj2d, a1, a2, a3, buf, 6, 0);
    func_0028ff00(p);
}
}  // namespace n0028fe38


// 0028ff00 (from src/anon/tiny.cpp)
namespace n0028ff00 {
void Tz__CmComm__SetDrawMunnies(s32) asm("Tz__CmComm__SetDrawMunnies");
void func_0028ff00(BD_VALUE* bd) asm("_ZN2Tz9MunnyDraw6UpdateEv");
void func_0028ff00(BD_VALUE* bd) { Tz__CmComm__SetDrawMunnies(bd[1].i); }
}  // namespace n0028ff00

// 0028ff18 (from src/anon/batch_w51.cpp)
namespace n0028ff18 {
void munnydraw_is_exist(void*) asm("munnydraw_is_exist");
void func_00138c10(void*, s32) asm("func_00138c10");
struct SprRef { u8* o; u32 pad[2]; s16 h12; };
// Puts the munny counter sprite back to its saved animation when it changed.
void munnydraw_restore_seq(SprRef* p) asm("munnydraw_restore_seq");
void munnydraw_restore_seq(SprRef* p) {
    munnydraw_is_exist(p);
    if (((DkSprite*)p->o)->anim != p->h12) {
        func_00138c10(p->o, p->h12);
        ((DkSprite*)p->o)->sq_num = -1;
    }
}
}  // namespace n0028ff18

// 0028ff68 (from src/anon/batch_w64.cpp)
namespace n0028ff68 {
typedef void (*VFn)(void*);
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0028cdb8: moved to src/anon/unit_0028c878.cpp

// ---------------------------------------------------------------------------
void munnydraw_leave_parts(u8** p) asm("munnydraw_leave_parts");
void munnydraw_leave_parts(u8** p) {
    if (p[0] && dk_obj2d_is_registered(p[0])) ((VFn)((TzVtObj*)p[0])->vt[5])(p[0]);
    if (p[1] && dk_obj2d_is_registered(p[1])) ((VFn)((TzVtObj*)p[1])->vt[5])(p[1]);
}
}  // namespace n0028ff68

// 0028ffe8 (from src/anon/auto80_199_queue.cpp)
namespace n0028ffe8 {
u32 func_00138c10(...) asm("func_00138c10");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 munnydraw_is_exist(u32) asm("munnydraw_is_exist");
struct Obj_0028ffe8 {
    u32 field0;

u8 pad4[4];

s16 arr[6];

};
// Changes the munny counter sprite to animation `idx` if it is shown and not already
// playing it.
void obj_process_field0(Obj_0028ffe8* self, u32 idx) asm("obj_process_field0");
void obj_process_field0(Obj_0028ffe8* self, u32 idx) {
    if (munnydraw_is_exist((u32)self) == 0) {
        return;
    }
    if (dk_obj2d_is_registered(self->field0) != 0) {
        s32 value = (s32)self->arr[idx];
        u32 base = self->field0;
        if (((DkSprite*)base)->anim != value) {
            func_00138c10(base, (u32)value);
            ((DkSprite*)self->field0)->sq_num = -1;
        }
    }
}
}  // namespace n0028ffe8

// 00290060 (from src/anon/tiny_auto80_queue.cpp)
namespace n00290060 {
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Returns whether the munny display or its sequence is still registered.
u32 munnydraw_is_exist(void* a0) asm("munnydraw_is_exist");
u32 munnydraw_is_exist(void* a0) {
    TzDrawParts* s0 = (TzDrawParts*)a0;
    u32 result = dk_obj2d_is_registered(s0->obj2d);
    if (result == 0u) {
        result = dk_obj2d_is_registered(s0->multiseq);
    }
    return result;
}
}  // namespace n00290060

// 00290098 (from src/anon/batch_w90.cpp)
// shared by the functions below (was copied into each namespace)
struct VObj;
struct VObj { void** vt; };

namespace n00290098 {
// 00290098
union HeapRef { u8* p; u32 w; };
extern HeapRef dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239700(void*) asm("func_00239700");
void Tz__MultiSeq__MultiSeq(void*) asm("Tz__MultiSeq__MultiSeq");
void timedraw_set_values(u32, u32, u32) asm("timedraw_set_values");
typedef u8* (*AllocFn)(void*, u32, u32);
static inline u8* HeapAlloc(u32 n) { VObj* al = (VObj*)((TzHeapHolder*)dk_obj2d_heap.p)->heap; return ((AllocFn)al->vt[0])(al, n, 0); }
struct Pair290 { u8* a; u8* b; u16 v[3]; u16 pad; u32 x; };
// Builds the play time counter parts (a sprite and a multi-sequence), copies the three ids from
// src, stores a1 and calls timedraw_set_values(a1, a2, a3).
void timedraw_construct_parts(Pair290* self, u32 a1, u32 a2, u32 a3, u16* src) asm("timedraw_construct_parts");
void timedraw_construct_parts(Pair290* self, u32 a1, u32 a2, u32 a3, u16* src)
{
    u8* a = HeapAlloc(408);
    ((DkSprite*)a)->flags = 0;
    *(void**)a = dk_sprite_vtable;
    func_00239700((u8*)&((DkSprite*)a)->seq);
    self->a = a;
    u8* b = HeapAlloc(60);
    Tz__MultiSeq__MultiSeq(b);  // obj_ctor_36f440
    self->b = b;
    for (s32 i = 0; i < 3; i++) self->v[i] = src[i];
    self->x = a1;
    timedraw_set_values(a1, a2, a3);
}
}  // namespace n00290098

// 00290198 (from src/anon/batch_w91.cpp)
namespace n00290198 {
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
void func_00239700(u8*) asm("func_00239700");
void Tz__MultiSeq__MultiSeq(u8*) asm("Tz__MultiSeq__MultiSeq");
void timedraw_set_values(u32, u32, u32) asm("timedraw_set_values");
typedef u8* (*AllocFn91)(u8*, u32, u32);
// Time display constructor: allocates the sprite and the multi-sequence from the 2D
// heap, stores the three sprite ids and the position, and sets the shown time values.
void Tz__TimeDraw__TimeDraw(u8* self, u32 a, u32 b, u32 c, u16* arr) asm("Tz__TimeDraw__TimeDraw");
void Tz__TimeDraw__TimeDraw(u8* self, u32 a, u32 b, u32 c, u16* arr) {
    TzDrawParts* d = (TzDrawParts*)self;
    u8* h = ((TzHeapHolder*)dk_obj2d_heap)->heap;
    u8* o = (**(AllocFn91**)h)(h, 408, 0);
    ((DkSprite*)o)->flags = 0;
    *(u8**)o = dk_sprite_vtable;
    func_00239700((u8*)&((DkSprite*)o)->seq);
    d->obj2d = o;
    u8* h2 = ((TzHeapHolder*)dk_obj2d_heap)->heap;
    u8* o2 = (**(AllocFn91**)h2)(h2, 60, 0);
    Tz__MultiSeq__MultiSeq(o2);  // obj_ctor_36f440
    d->multiseq = o2;
    for (s32 i = 0; i < 3; i++) d->ids[i] = arr[i];
    d->field_10 = a;
    timedraw_set_values(a, b, c);
}
}  // namespace n00290198

// 00290298 (from src/anon/auto80_199_queue.cpp)
namespace n00290298 {
void timedraw_leave_parts(u32) asm("timedraw_leave_parts");
struct Obj_00290298 {
    u32 p0;

u32 p1;

};
// Removes the play time counter's parts and deletes its two objects.
void Tz__TimeDraw__Leave(Obj_00290298* self) asm("Tz__TimeDraw__Leave");
void Tz__TimeDraw__Leave(Obj_00290298* self) {
    timedraw_leave_parts((u32)self);
    if (self->p0 != 0) {
        u32 p = self->p0;
        ((void(*)(u32))(((TzVtObj*)p)->vt[4]))(p);
        self->p0 = 0;
    }
    if (self->p1 != 0) {
        u32 p = self->p1;
        ((void(*)(u32))(((TzVtObj*)p)->vt[4]))(p);
        self->p1 = 0;
    }
}
}  // namespace n00290298

// 00290300 (from src/anon/auto80_199_queue.cpp)
namespace n00290300 {
void timedraw_leave_parts(u32) asm("timedraw_leave_parts");
struct Obj_00290300 {
    u32 p0;

u32 p1;

};
// Play time counter destructor: removes its parts and deletes its two objects.
void obj_release_via_vtable(Obj_00290300* self) asm("obj_release_via_vtable");
void obj_release_via_vtable(Obj_00290300* self) {
    timedraw_leave_parts((u32)self);
    if (self->p0 != 0) {
        u32 p = self->p0;
        ((void(*)(u32))(((TzVtObj*)p)->vt[4]))(p);
        self->p0 = 0;
    }
    if (self->p1 != 0) {
        u32 p = self->p1;
        ((void(*)(u32))(((TzVtObj*)p)->vt[4]))(p);
        self->p1 = 0;
    }
}
}  // namespace n00290300

// 00290368 (from src/anon/auto80_199_queue.cpp)
namespace n00290368 {
u32 dk__Sprite__create(...) asm("dk__Sprite__create");
u32 func_001395e8(...) asm("func_001395e8");
u32 func_00139610(...) asm("func_00139610");
u32 dk__Obj2D__DoubleSuicideOn(...) asm("dk__Obj2D__DoubleSuicideOn");
void multiseq_create_list(u32, u32, u32, u32, u32, u32, u32) asm("multiseq_create_list");
void Tz__MultiSeq__setParamXYToOffset(u32, u32) asm("Tz__MultiSeq__setParamXYToOffset");
void Tz__MultiSeq__setParent(u32, u32) asm("Tz__MultiSeq__setParent");
void func_00139660(u32) asm("func_00139660");
void func_00139688(u32) asm("func_00139688");
void func_0028ebf0(u32, s32) asm("func_0028ebf0");
struct Obj_00290368 {
    u32 field0;

u32 field4;

s16 field8;

s16 padA;

s16 field12;

u8 field14;

u8 field15;

u8 field16;

};
void func_00259020(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_00259020");
void func_00290420(u32) asm("func_00290420");
void func_00259020(
    u32 a0,
    u32 a1,
    u32 a2,
    u32 a3,
    u32 a4,
    u32 a5,
    u32 a6,
    u32 a7
) asm("func_00259020");
// Creates the play time counter sprite and its digit sequence parts, then draws the
// value.
void Tz__TimeDraw__Create(Obj_00290368* self, u32 a1, u32 a2, u32 a3) asm("Tz__TimeDraw__Create");
void Tz__TimeDraw__Create(Obj_00290368* self, u32 a1, u32 a2, u32 a3) {
    dk__Sprite__create(self->field0, a1, a2, a3, (u32)(s32)self->field8, 0);
    ((DkSprite*)self->field0)->sq_num = (s32)self->field12;

    u16 tmp[9];
    u16 v = self->field16;
    for (s32 i = 0; i < 9; i += 1) {
        tmp[i] = v;
    }

    func_00259020(self->field4, self->field0, a1, a2, a3, (u32)tmp, 9, 0);
    func_00290420((u32)self);
}
}  // namespace n00290368

// 00290420 (from src/anon/tiny.cpp)
namespace n00290420 {
void Tz__CmComm__SetDrawTime(s32) asm("Tz__CmComm__SetDrawTime");
void func_00290420(BD_VALUE* bd) asm("_ZN2Tz8TimeDraw6UpdateEv");
void func_00290420(BD_VALUE* bd) { Tz__CmComm__SetDrawTime(bd[1].i); }
}  // namespace n00290420

// 00290438 (from src/anon/batch_w52.cpp)
namespace n00290438 {
void timedraw_is_exist(u8*) asm("timedraw_is_exist");
void func_00138c10(u8*, s16) asm("func_00138c10");
// Play time HUD: restores its sprite sequence.
void timedraw_restore_seq(u8* p) asm("timedraw_restore_seq");
void timedraw_restore_seq(u8* p) {
    timedraw_is_exist(p);
    u8* o = *(u8**)p;
    s16 k = ((TzDrawParts*)p)->ids[2];
    if (((DkSprite*)o)->anim != k) {
        func_00138c10(o, k);
        (*(DkSprite**)p)->sq_num = -1;
    }
}
}  // namespace n00290438

// 00290488 (from src/anon/batch_w65.cpp)
namespace n00290488 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// 0028da70: moved to src/anon/unit_0028c878.cpp

void timedraw_leave_parts(VObj** p) asm("timedraw_leave_parts");
void timedraw_leave_parts(VObj** p) {
    if (p[0] && dk_obj2d_is_registered(p[0])) ((void (*)(VObj*))p[0]->vt[5])(p[0]);
    if (p[1] && dk_obj2d_is_registered(p[1])) ((void (*)(VObj*))p[1]->vt[5])(p[1]);
}
}  // namespace n00290488

// 00290508 (from src/anon/auto80_199_queue.cpp)
namespace n00290508 {
u32 func_00138c10(...) asm("func_00138c10");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 timedraw_is_exist(u32) asm("timedraw_is_exist");
struct Obj_00290508 {
    u32 field0;

u8 pad4[4];

s16 arr[8];

};
// Changes the play time counter sprite to animation `idx` if it is shown and not already
// playing it.
void obj_process_arg(Obj_00290508* self, u32 idx) asm("obj_process_arg");
void obj_process_arg(Obj_00290508* self, u32 idx) {
    if (timedraw_is_exist((u32)self) == 0) {
        return;
    }
    if (dk_obj2d_is_registered(self->field0) != 0) {
        s32 value = (s32)self->arr[idx];
        u32 base = self->field0;
        if (((DkSprite*)base)->anim != value) {
            func_00138c10(base, (u32)value);
            ((DkSprite*)self->field0)->sq_num = -1;
        }
    }
}
}  // namespace n00290508

// 00290580 (from src/anon/tiny_auto80_queue.cpp)
namespace n00290580 {
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
// Returns whether the play time display or its sequence is still registered.
u32 timedraw_is_exist(void* a0) asm("timedraw_is_exist");
u32 timedraw_is_exist(void* a0) {
    TzDrawParts* s0 = (TzDrawParts*)a0;
    u32 result = dk_obj2d_is_registered(s0->obj2d);
    if (result == 0u) {
        result = dk_obj2d_is_registered(s0->multiseq);
    }
    return result;
}
}  // namespace n00290580

// 002905b8 (from src/anon/auto80_199_queue.cpp)
namespace n002905b8 {
u32 func_00239700(...) asm("func_00239700");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
u32 func_002361a0(...) asm("func_002361a0");
u32 func_00290738(...) asm("func_00290738");
extern u32 tz_help_gra_vtable asm("tz_help_gra_vtable");
// Help picture sprite constructor copy: sets vtables, its image and sequence.
void Tz__HelpGra__HelpGra_2(u32 self) asm("Tz__HelpGra__HelpGra_2");
void Tz__HelpGra__HelpGra_2(u32 self) {
    TzHelpGraData* h = (TzHelpGraData*)self;
    h->obj.flags = 0;
    h->obj.vt = (u32)&dk_sprite_vtable;
    func_00239700(h->obj.seq);
    h->obj.vt = (u32)&tz_help_gra_vtable;
    func_002361a0(h->image);
    func_00290738(self, 30022);
}
}  // namespace n002905b8

// 00290610 (from src/anon/auto200_999.cpp)
namespace n00290610 {
void func_002361a0(...) asm("func_002361a0");
u32 func_00239700(...) asm("func_00239700");
u32 func_00290738(...) asm("func_00290738");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u32 tz_help_gra_vtable asm("tz_help_gra_vtable");
// Help picture sprite constructor: sets vtables, its image and sequence.
void Tz__HelpGra__HelpGra(u32 self) asm("Tz__HelpGra__HelpGra");
void Tz__HelpGra__HelpGra(u32 self) {
    TzHelpGraData* h = (TzHelpGraData*)self;
    h->obj.flags = 0;
    h->obj.vt = (u32)&dk_sprite_vtable;
    func_00239700(h->obj.seq);
    h->obj.vt = (u32)&tz_help_gra_vtable;
    func_002361a0(h->image);
    func_00290738(self, 30022);
}
}  // namespace n00290610

// 00290668 (from src/anon/batch_w228.cpp)
namespace n00290668 {
void func_00290740(u8*) asm("func_00290740");
void YI__IMAGE__Init(u8*, u32) asm("YI__IMAGE__Init");
void YI__IMAGE__InitLoadImage(u8*) asm("YI__IMAGE__InitLoadImage");
void dk__Sprite__create(u8*, u32, u32, u8*, u32, u32) asm("dk__Sprite__create");
// 001843d8: moved to src/anon/unit_00183088.cpp

void Selector_CreateHelpGra(u8* t, u32 a1, u32 a2, u32 a3) asm("_ZN2Tz8Selector13CreateHelpGraEz");
void Selector_CreateHelpGra(u8* t, u32 a1, u32 a2, u32 a3) {
    func_00290740(t);
    u8* image = ((TzHelpGraData*)t)->image;
    YI__IMAGE__Init(image, a2);
    YI__IMAGE__InitLoadImage(image);  // obj_dispatch_bitfield64
    dk__Sprite__create(t, ((TzHelpGraData*)t)->field_198, a1, image, a3, 0);
    u32* q = (u32*)&((TzHelpGraData*)t)->obj.seq;
    q[46] |= 8;
    t[405] = 1;
}
}  // namespace n00290668


// 00290708 (from src/anon/tiny.cpp)
namespace n00290708 {
void dk__Sprite__update(void*) asm("dk__Sprite__update");
// 0028dac8: moved to src/anon/unit_0028c878.cpp
void Tz__HelpGra__update(BD_VALUE* bd) asm("Tz__HelpGra__update");
void Tz__HelpGra__update(BD_VALUE* bd) { dk__Sprite__update(bd); }
}  // namespace n00290708

// 00290720 (gap: unwritten in the old code)
namespace n00290720 {
void f_138988() asm("dk__Sprite__draw");
void func_00290720() { f_138988(); }
}  // namespace n00290720

// 00290738 (from src/tozawa/cmenu_selector.cpp)
namespace Tz {
void Selector::SetHelpGraMsg(u32 a0, s32 v) {
    reinterpret_cast<HelpGraLayout*>(a0)->pri = v;
}
}  // namespace Tz

// 00290740 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n00290740 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("dk_obj2d_is_registered");
u32 func_00290740(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00290740");
u32 func_00290740(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00139d78)(u32, u32, u32, u32) = dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00290740

// 00290760 (from src/anon/auto80_199_queue.cpp)
namespace n00290760 {
u32 func_00103570(...) asm("func_00103570");
extern u32 tz_menu_file_vtable asm("tz_menu_file_vtable");
u32 func_001063f0(u32, u32) asm("func_001063f0");
void wordarray_clear(u32) asm("wordarray_clear");
// Menu file word array constructor: allocates `count` words and clears them.
void wordarray_construct(u32 self, u32 base, u32 count) asm("wordarray_construct");
void wordarray_construct(u32 self, u32 base, u32 count) {
    *(u32*)self = (u32)&tz_menu_file_vtable;
    if (base == 0) {
        base = func_00103570();
    }
    ((TzMenuFile*)self)->capacity = count;
    ((TzMenuFile*)self)->words = (u32*)func_001063f0(count << 2, base);
    wordarray_clear(self);
}
}  // namespace n00290760

// 002907c0 (from src/anon/auto80_199_queue.cpp)
namespace n002907c0 {
u32 func_00103570(...) asm("func_00103570");
extern u32 tz_menu_file_vtable asm("tz_menu_file_vtable");
u32 func_001063f0(u32, u32) asm("func_001063f0");
void wordarray_clear(u32) asm("wordarray_clear");
// Menu file word array constructor: allocates `count` words and clears them.
void func_002907c0(u32 self, u32 base, u32 count) asm("_ZN2Tz8MenuFileC1EP9ALLOCATORi");
void func_002907c0(u32 self, u32 base, u32 count) {
    *(u32*)self = (u32)&tz_menu_file_vtable;
    if (base == 0) {
        base = func_00103570();
    }
    ((TzMenuFile*)self)->capacity = count;
    ((TzMenuFile*)self)->words = (u32*)func_001063f0(count << 2, base);
    wordarray_clear(self);
}
}  // namespace n002907c0

// 00290820 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n00290820 {
u32 Tz__MenuFile__free(u32, u32, u32, u32) asm("Tz__MenuFile__free");
extern u8 tz_menu_file_vtable asm("tz_menu_file_vtable");
// Menu file destructor body: puts back its vtable and releases the file.
u32 wordarray_destruct(u32 a0, u32 a1, u32 a2, u32 a3) asm("wordarray_destruct");
u32 wordarray_destruct(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&tz_menu_file_vtable;
    ((TzMenuFile*)r4)->vtbl = r15;
    u32 (*fp_call4_002908f0)(u32, u32, u32, u32) = Tz__MenuFile__free;
    r2 = fp_call4_002908f0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00290820

// 00290848 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n00290848 {
u32 Tz__MenuFile__free(u32, u32, u32, u32) asm("Tz__MenuFile__free");
extern u8 tz_menu_file_vtable asm("tz_menu_file_vtable");
// Menu file destructor body: puts back its vtable and releases the file.
u32 Tz__MenuFile__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("Tz__MenuFile__dtor");
u32 Tz__MenuFile__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&tz_menu_file_vtable;
    ((TzMenuFile*)r4)->vtbl = r15;
    u32 (*fp_call4_002908f0)(u32, u32, u32, u32) = Tz__MenuFile__free;
    r2 = fp_call4_002908f0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00290848

// 00290870 (from src/anon/batch_w16.cpp)
namespace n00290870 {
u8 func_00106420(void*) asm("func_00106420");
void Tz__MenuFile__free(void*) asm("Tz__MenuFile__free");
extern u8 tz_menu_file_vtable asm("tz_menu_file_vtable");
// Menu file deleting destructor: frees its data and the memory.
void Tz__MenuFile__dtor_delete(void* p) asm("Tz__MenuFile__dtor_delete");
void Tz__MenuFile__dtor_delete(void* p) {
    *(void**)p = &tz_menu_file_vtable;
    Tz__MenuFile__free(p);
    func_00106420(p);
}
}  // namespace n00290870

// 002908a8 (from src/anon/batch_w28.cpp)
namespace n002908a8 {
// 0028d0f8: moved to src/anon/unit_0028c878.cpp

void wordarray_clear(u8* p) asm("wordarray_clear");
void wordarray_clear(u8* p) {
    s32* q = (s32*)p;
    q[1] = 0;
    p[16] = 0;
    q[2] = 0;
    for (s32 i = 0; i < q[3]; i++) ((s32*)q[5])[i] = 0;
}
}  // namespace n002908a8

// 002908f0 (from src/anon/batch_w27.cpp)
namespace n002908f0 {
void Tz__MenuFile__free(u32, u32, u32, u32) asm("_Z18Tz__MenuFile__freejjjj");
void func_00290a60(void*) asm("func_00290a60");
void func_00106450(void*) asm("func_00106450");
// Frees a menu file: releases its data and its word table.
void Tz__MenuFile__free(u32 a, u32, u32, u32) asm("_Z18Tz__MenuFile__freejjjj");
void Tz__MenuFile__free(u32 a, u32, u32, u32) {
    u8* p = (u8*)a;
    TzMenuFile* m = (TzMenuFile*)p;
    if (m->loaded) func_00290a60(p);
    m->data = 0;
    if (m->words) {
        func_00106450(m->words);
        m->words = 0;
    }
}
}  // namespace n002908f0

// 00290940 (from src/tozawa/jm_info.cpp)
namespace Tz {
u32 JmInfo::IsLoaded(u32 data) {
    return reinterpret_cast<const FileAddressLayout*>(data)->fileAddress;
}
}  // namespace Tz

// 00290948 (from src/anon/tiny_leaf.cpp)
namespace n00290948 {
// 0028cf10: moved to src/anon/unit_0028c878.cpp

u32 func_00290948(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00290948");
u32 func_00290948(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r15 = (u32)((TzMenuFile*)r4)->words;
    r5 = (u32)(r5 << 2);
    r5 = (u32)(r5 + r15);
    r2 = *(u32*)((u32)r5 + (s32)(0));
    return r2;
}
}  // namespace n00290948

// 00290960 (from src/anon/batch_w58.cpp)
namespace n00290960 {
s32 bar_count_type(u32, u32) asm("bar_count_type");
u8* bar_find_nth(u32, u32, s32) asm("bar_find_nth");
// entry_array_find_nth
void Tz__MenuFile__buildData(u8* p, u32 a, u32 b) asm("Tz__MenuFile__buildData");
void Tz__MenuFile__buildData(u8* p, u32 a, u32 b) {
    TzMenuFile* m = (TzMenuFile*)p;
    m->data = a;
    m->count = bar_count_type(a, b);
    for (s32 i = 0; i < m->count; i++)
        m->words[i] = ((u32*)bar_find_nth(m->data, b, i))[2];  // entry_array_find_nth
}
}  // namespace n00290960

// 002909f0 (from src/anon/tiny_wrappers_more.cpp)
namespace n002909f0 {
extern "C" u32 YS_CACHE_BUFF_ReadRequest(u32, u32, u32, u32) asm("_ZN2YS10CACHE_BUFF11ReadRequestEPKcij");
u32 menufile_read_request(u32 a0, u32 a1, u32 a2, u32 a3) asm("menufile_read_request");
u32 menufile_read_request(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_CACHE_BUFF_ReadRequest(a1, a2, 0x00000000u, a3);
}
}  // namespace n002909f0

// 00290a10 (from src/anon/batch_w53.cpp)
namespace n00290a10 {
u32 func_001708f8(u32, s32) asm("func_001708f8");
void Tz__MenuFile__buildData(u8*, u32, u32) asm("Tz__MenuFile__buildData");
// 0028e438: moved to src/anon/unit_0028c878.cpp

void Tz__MenuFile__alloc(u8* p, u32 a, u32 b) asm("Tz__MenuFile__alloc");
void Tz__MenuFile__alloc(u8* p, u32 a, u32 b) {
    Tz__MenuFile__buildData(p, func_001708f8(a, -1), b);
    ((TzMenuFile*)p)->loaded = 1;
}
}  // namespace n00290a10

// 00290a60 (from src/anon/batch_w9.cpp)
namespace n00290a60 {
void func_00170950(u32) asm("func_00170950");
void jm_unload(u8* j) asm("_ZN2Tz6JmInfo6UnloadEz");
// 0028d708: moved to src/anon/unit_0028c878.cpp

void jm_unload(u8* j) {
    TzMenuFile* m = (TzMenuFile*)j;
    func_00170950(m->data);
    m->data = 0;
    m->loaded = 0;
}
}  // namespace n00290a60


// 00290a90 (from src/anon/auto80_199_queue.cpp)
namespace n00290a90 {
u32 memset(...) asm("memset");
void itemstat_ctor_msg_arrays(u32) asm("itemstat_ctor_msg_arrays");
// Item status widget constructor: base init, clears the layout and ids (to -1), clears
// 16 bytes and fills 7 bytes with 100.
void itemstat_ctor_a(u32 self) asm("itemstat_ctor_a");
void itemstat_ctor_a(u32 self) {
    itemstat_ctor_msg_arrays(self);
    s32 neg1 = -1;
    ((ItemStatData*)self)->layout = 0;
    ((ItemStatData*)self)->field_2b14 = neg1;
    u32 p = (u32)((ItemStatView*)self)->field_2b3c;
    ((ItemStatData*)self)->field_2b18 = neg1;
    u32 z = 0;
    ((ItemStatData*)self)->field_2b1c = neg1;
    memset(p, z, 16);

    self = (u32)((ItemStatView*)self)->field_2b44;
    u32 fill = 100;
    s32 n = 6;
    do {
        *(u8*)self = (u8)fill;
        n -= 1;
        self += 1;
    } while (n >= 0);
}
}  // namespace n00290a90

// 00290b00 (from src/anon/auto80_199_queue.cpp)
namespace n00290b00 {
u32 memset(...) asm("memset");
void itemstat_ctor_msg_arrays(u32) asm("itemstat_ctor_msg_arrays");
// Second copy of the item stat display constructor: builds the base, clears the layout
// and ids, clears its 16-byte work and sets its 7 stat percentages to 100.
void itemstat_ctor_b(u32 self) asm("itemstat_ctor_b");
void itemstat_ctor_b(u32 self) {
    itemstat_ctor_msg_arrays(self);
    s32 neg1 = -1;
    ((ItemStatData*)self)->layout = 0;
    ((ItemStatData*)self)->field_2b14 = neg1;
    u32 p = (u32)((ItemStatView*)self)->field_2b3c;
    ((ItemStatData*)self)->field_2b18 = neg1;
    u32 z = 0;
    ((ItemStatData*)self)->field_2b1c = neg1;
    memset(p, z, 16);

    self = (u32)((ItemStatView*)self)->field_2b44;
    u32 fill = 100;
    s32 n = 6;
    do {
        *(u8*)self = (u8)fill;
        n -= 1;
        self += 1;
    } while (n >= 0);
}
}  // namespace n00290b00

// 00290b70 (from src/anon/auto80_199_queue.cpp)
namespace n00290b70 {
// Destructor of the item stat view (the other gcc copy): destroys its sprites and 2D
// objects.
void itemstat_dtor_a(u32 self) asm("itemstat_dtor_a");
void itemstat_dtor_a(u32 self) {
    u32 itemStatView = self;
    u32 s16;
    u32 s17;

    if (itemStatView != (u32)-4364) {
        s16 = (u32)((ItemStatView*)itemStatView)->field_2a98;
        s17 = (u32)((ItemStatView*)itemStatView)->items_110c;
        for (;;) {
            if (s17 == s16) {
                break;
            }
            s16 -= 436;
            ((void (*)(u32))(((TzVtObj*)s16)->vt[3]))(s16);
        }
    }

    if (itemStatView != (u32)-2184) {
        s16 = (u32)((ItemStatView*)itemStatView)->items_110c;
        s17 = (u32)((ItemStatView*)itemStatView)->items_888;
        for (;;) {
            if (s17 == s16) {
                break;
            }
            s16 -= 436;
            ((void (*)(u32))(((TzVtObj*)s16)->vt[3]))(s16);
        }
    }

    if (itemStatView != (u32)-4) {
        s16 = (u32)((ItemStatView*)itemStatView)->items_888;
        s17 = (u32)((ItemStatView*)itemStatView)->items_4;
        for (;;) {
            if (s17 == s16) {
                break;
            }
            s16 -= 436;
            ((void (*)(u32))(((TzVtObj*)s16)->vt[3]))(s16);
        }
    }
}
}  // namespace n00290b70

// 00290c30 (from src/anon/auto80_199_queue.cpp)
namespace n00290c30 {
// Destructor of the item stat view (one of two gcc copies): destroys its sprites and 2D
// objects.
void itemstat_dtor_b(u32 self) asm("itemstat_dtor_b");
void itemstat_dtor_b(u32 self) {
    u32 itemStatView = self;
    u32 s16;
    u32 s17;

    if (itemStatView != (u32)-4364) {
        s16 = (u32)((ItemStatView*)itemStatView)->field_2a98;
        s17 = (u32)((ItemStatView*)itemStatView)->items_110c;
        for (;;) {
            if (s17 == s16) {
                break;
            }
            s16 -= 436;
            ((void (*)(u32))(((TzVtObj*)s16)->vt[3]))(s16);
        }
    }

    if (itemStatView != (u32)-2184) {
        s16 = (u32)((ItemStatView*)itemStatView)->items_110c;
        s17 = (u32)((ItemStatView*)itemStatView)->items_888;
        for (;;) {
            if (s17 == s16) {
                break;
            }
            s16 -= 436;
            ((void (*)(u32))(((TzVtObj*)s16)->vt[3]))(s16);
        }
    }

    if (itemStatView != (u32)-4) {
        s16 = (u32)((ItemStatView*)itemStatView)->items_888;
        s17 = (u32)((ItemStatView*)itemStatView)->items_4;
        for (;;) {
            if (s17 == s16) {
                break;
            }
            s16 -= 436;
            ((void (*)(u32))(((TzVtObj*)s16)->vt[3]))(s16);
        }
    }
}
}  // namespace n00290c30

// 00290cf0 (from src/anon/auto80_199_queue.cpp)
namespace n00290cf0 {
u32 memset(...) asm("memset");
// Sets up a shared camp menu widget (probably the munny or play time display) on
// `layout` with the given values.
void func_00290cf0(u32 self, u32 layout, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) asm("_ZN2Tz8ItemStat4InitEPNS_6LayoutEiiiPKsS4_");
void func_00290cf0(u32 self, u32 layout, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    s32 i;
    u32 dst;

    ((ItemStatData*)self)->layout = layout;
    i = 0;
    ((ItemStatData*)self)->field_2b14 = a2;
    dst = (u32)((ItemStatView*)self)->field_2b2e;
    ((ItemStatData*)self)->field_2b18 = a3;
    ((ItemStatData*)self)->field_2b1c = a4;

    for (;;) {
        *(u16*)dst = *(u16*)a5;
        i = i + 1;
        a5 += 2;
        dst += 2;
        if (i >= 7) {
            break;
        }
    }

    i = 0;
    for (;;) {
        u32 off = (u32)(i << 1);
        *(u16*)(off + self + offsetof(ItemStatView, field_2b20)) = *(u16*)(off + a6);
        i = i + 1;
        if (i >= 7) {
            break;
        }
    }

    memset(((ItemStatView*)self)->field_2a98, 0, 120);
}
}  // namespace n00290cf0

