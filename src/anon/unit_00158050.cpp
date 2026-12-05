#include "../common/types.h"
#include "unit_00158050_structs.hpp"

// dk gauge parts (0x158050-0x158450): a gauge sprite with a sound handle (0x158050-0x158138) and
// dk::GAUGE_PARTY (0x158138-0x158450), the party member gauges. Their vtables are retail data
// (0x34a950 and the GAUGE_PARTY one). Each function keeps the declarations of the source it was
// matched in (namespace hN); every external symbol is bound by asm label.

// 158050 .. 1580e0
namespace h0 {
void dk__Sprite__create(u8*, u32, u32, u32, u32, u32) asm("dk__Sprite__create");

void dk__GAUGE_ONE__create(u8* p, u32 a1, u32 a2, u32 a3, u32 a4, u32 x, u32 y) asm("dk__GAUGE_ONE__create");
void dk__GAUGE_ONE__create(u8* p, u32 a1, u32 a2, u32 a3, u32 a4, u32 x, u32 y) {
    dk__Sprite__create(p, a1, a2, a3, a4, y);
    ((DkGaugeOneLayout*)p)->draw_z = x;
}

u32 qwbuf_alloc(...) asm("qwbuf_alloc");
void gif_packet_add_ad_regs(u32, u32, u32, u32, u32) asm("gif_packet_add_ad_regs");
void gif_packet_close(u32) asm("gif_packet_close");
void cache_buff_handle_release(u32) asm("cache_buff_handle_release");
void YI__SPRITE__SetDrawZ(u32, u32) asm("YI__SPRITE__SetDrawZ");
void dk__Sprite__draw(u32) asm("dk__Sprite__draw");

void gauge_one_send_ztest_always() asm("gauge_one_send_ztest_always");
void gauge_one_send_ztest_always() {
    u32 s[4];
    u32 p = (u32)s;

    s[2] = 0;
    s[1] = 0;
    qwbuf_alloc(p, (s[0] = 0, 16));
    gif_packet_add_ad_regs(p, 1, 71, 0x00070000, 0xffff);
    gif_packet_close(p);
    cache_buff_handle_release(p);
}

void dk__GAUGE_ONE__draw(u32 a0) asm("dk__GAUGE_ONE__draw");
void dk__GAUGE_ONE__draw(u32 a0) {
    u32 s0 = a0;
    if (((DkGaugeOneLayout*)a0)->draw_z != 0) {
        gauge_one_send_ztest_always();
        YiSequence* p = &((DkGaugeOneLayout*)s0)->sprite.seq;
        u32 m = 0xfffffffd;
        u32 x = p->draw_flags;
        p->draw_flags = x & m;
        YI__SPRITE__SetDrawZ((u32)p, ((DkGaugeOneLayout*)s0)->draw_z);
    }
    return dk__Sprite__draw(s0);
}
}  // namespace h0

// 158138 .. 158300: dk::GAUGE_PARTY
namespace h1 {
u32 func_001391c8(...) asm("func_001391c8");
u32 func_00158290(u32) asm("_ZN2dk11GAUGE_PARTY8getGroupEv");
u32 func_00166cc8(u32) asm("func_00166cc8");
u32 dk__GAUGE_STATUS__isDead(u32) asm("dk__GAUGE_STATUS__isDead");
s32 YS__SHEET__is_mpdrive(u32) asm("_Z21YS__SHEET__is_mpdrivejjjj");
void dk__Obj2D__localHideByOwner(u32) asm("dk__Obj2D__localHideByOwner");
void dk__Obj2D__localShowGroup(u32) asm("dk__Obj2D__localShowGroup");

u32 func_00158138(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2dk11GAUGE_PARTY6createEPN2YS3OBJEii");
u32 func_00158138(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s0 = a0;
    DkGaugePartyLayout* g = (DkGaugePartyLayout*)a0;
    u32 v;

    g->group_base = a3;
    g->slot = a2;
    *(u32*)&g->obj = a1;
    g->prev_hp_status = 0;
    g->hp_status = 0;
    g->field_20 = 0;
    g->mp_drive = 0;

    if (a1 != 0) {
        u32 t6 = *(u32*)*(u32*)&((YsBtlObj*)a1)->sheet_p;
        g->field_28 = t6;
        g->field_24 = t6;
    } else {
        g->field_28 = 0;
        g->field_24 = 0;
    }

    v = func_00158290(s0);
    return func_001391c8(s0, 7000, v);
}

u32 isAlertStart(u8* p) asm("_ZN2dk11GAUGE_PARTY12isAlertStartEv");
u32 isAlertStart(u8* p) {
    u32 t4 = ((DkGaugePartyLayout*)p)->prev_hp_status;
    u32 v0 = 0;
    if (t4 != 1) {
        if (((DkGaugePartyLayout*)p)->hp_status == 1) {
            return 1;
        }
        v0 = 0;
    }
    return v0;
}

u32 isAlertEnd(u8* p) asm("_ZN2dk11GAUGE_PARTY10isAlertEndEv");
u32 isAlertEnd(u8* p) {
    u32 t4 = ((DkGaugePartyLayout*)p)->prev_hp_status;
    u32 v0 = 0;
    if (t4 == 1) {
        if (((DkGaugePartyLayout*)p)->hp_status != t4) {
            return 1;
        }
        v0 = 0;
    }
    return v0;
}

void func_001581f8(u32 a0) asm("_ZN2dk11GAUGE_PARTY12calcHPStatusEv");
void func_001581f8(u32 a0) {
    DkGaugePartyLayout* s0 = (DkGaugePartyLayout*)a0;
    u32 p = (u32)((DkGaugePartyLayout*)a0)->obj;
    s0->prev_hp_status = s0->hp_status;
    if (dk__GAUGE_STATUS__isDead(p) != 0) {
        s0->hp_status = 2;
        return;
    }
    if (func_00166cc8((u32)s0->obj) != 0) {
        s0->hp_status = 1;
        return;
    }
    s0->hp_status = 0;
}

u32 checkMpDrawTrigger(u8* p) asm("_ZN2dk11GAUGE_PARTY18checkMpDrawTriggerEv");
u32 checkMpDrawTrigger(u8* p) {
    DkGaugePartyLayout* g = (DkGaugePartyLayout*)p;
    s32 v = YS__SHEET__is_mpdrive((u32)g->obj->sheet_p);
    u8 old = g->mp_drive;
    g->mp_drive = v;
    return old != (u32)v;
}

u32 getGroup(u8* p) asm("_ZN2dk11GAUGE_PARTY8getGroupEv");
u32 getGroup(u8* p) {
    u32 v = ((DkGaugePartyLayout*)p)->group_base + ((DkGaugePartyLayout*)p)->slot;
    return (u32)((s32)v + 3);
}

void func_001582a8(u32 a0) asm("_ZN2dk11GAUGE_PARTY8checkObjEv");
void func_001582a8(u32 a0) {
    u32 s0 = a0;
    u32 v = func_00158290(s0);
    if (((DkGaugePartyLayout*)s0)->obj == 0) {
        return dk__Obj2D__localHideByOwner(v);
    }
    if (v != 3) {
        return dk__Obj2D__localShowGroup(v);
    }
}
}  // namespace h1

// 158300: GAUGE_PARTY update (pad-driven sub-gauge calls)
namespace h2 {
struct Menu158;
typedef void (*Menu158Fn)(Menu158*);
struct Menu158 { Menu158Fn* vt; u8 pad[40]; u32 f44; u32 f48; u32 f52; };
void func_001581f8(Menu158*) asm("_ZN2dk11GAUGE_PARTY12calcHPStatusEv");
void func_001582a8(Menu158*) asm("_ZN2dk11GAUGE_PARTY8checkObjEv");
s32 gauge_global_check_flag(u32, s32) asm("gauge_global_check_flag");
void gauge_global_reset_flag(u32, s32) asm("gauge_global_reset_flag");

void dk_gauge_party_process_events(Menu158* m) asm("dk_gauge_party_process_events");
void dk_gauge_party_process_events(Menu158* m) {
    u32 in = m->f44 + m->f48;
    func_001581f8(m);
    if (gauge_global_check_flag(in, 0)) {
        gauge_global_reset_flag(in, 0);
        m->vt[6](m);
        func_001582a8(m);
    }
    if (gauge_global_check_flag(in, 1)) {
        gauge_global_reset_flag(in, 1);
        if (!m->f52) return;
        m->vt[7](m);
    }
    if (gauge_global_check_flag(in, 2)) {
        gauge_global_reset_flag(in, 2);
        if (!m->f52) return;
        m->vt[8](m);
    }
    if (gauge_global_check_flag(in, 3)) {
        gauge_global_reset_flag(in, 3);
        if (!m->f52) return;
        m->vt[9](m);
    }
    if (gauge_global_check_flag(in, 4)) {
        gauge_global_reset_flag(in, 4);
        if (!m->f52) return;
        m->vt[10](m);
    }
}
}  // namespace h2
