/*
 * System overview: Dk::GAUGE_PLAYER, last part (0x157688-0x158050): the drive/alert updates of the
 *   player gauge and the file's static initialiser (the gauge turn step, 4.5 degrees). The first
 *   part of the file is src/anon/unit_00153ea0.cpp.
 * Classes: dk::GAUGE_PLAYER (10), dk::GAUGE_PARTY (1).
 * Functions: dk::GAUGE_PLAYER::checkAlertOff, dk::GAUGE_PARTY::updateAction,
 *   dk::GAUGE_PLAYER::checkHPold, dk::GAUGE_PLAYER::cure, dk::GAUGE_PLAYER::damageLarge,
 *   dk::GAUGE_PLAYER::damageMiddle, dk::GAUGE_PLAYER::setFace, dk::GAUGE_PLAYER::skip,
 *   dk::GAUGE_PLAYER::skip_2, dk::GAUGE_PLAYER::updateDrive and 5 more.
 * Uses: dk::GAUGE_PLAYER, YS::SHEET, dk::Obj2D, dk::COMMAND_DRAW, dk::GAUGE_STATUS,
 *   dk_obj2d_is_registered, dk_gauge_party_process_events, dk_sprite_set_parent,
 */
#include "../common/types.h"
#include "unit_00153ea0.h"

// dk::GAUGE_PLAYER, last part (0x157688-0x158050): the drive/alert updates of the player gauge and
// the file's static initialiser (the gauge turn step, 4.5 degrees). The first part of the file is
// src/anon/unit_00153ea0.cpp. Each function keeps the declarations of the source it was matched in
// (namespace gN); every external symbol is bound by asm label.

static inline f32 Radians(f32 deg) { return deg * 0.0174532925f; }

static f32 dk_gauge_player_turn_step __attribute__((aligned(4))) = Radians(4.5f);  // gauge turn step

// 157688 .. 1576d0: vtable entries that forward to the shared handlers with a message number
namespace g0 {
u32 dk__GAUGE_PLAYER__setDamage(u32, u32, u32, u32) asm("dk__GAUGE_PLAYER__setDamage");
u32 dk__GAUGE_PLAYER__setCure(u32, u32, u32, u32) asm("dk__GAUGE_PLAYER__setCure");

u32 func_00157688(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00157688");
u32 func_00157688(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE_PLAYER__setDamage(a0, 0x00000087u, a2, a3);
}

u32 dk__GAUGE_PLAYER__damageMiddle(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_PLAYER__damageMiddle");
u32 dk__GAUGE_PLAYER__damageMiddle(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE_PLAYER__setDamage(a0, 0x00000086u, a2, a3);
}

u32 dk__GAUGE_PLAYER__damageLarge(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_PLAYER__damageLarge");
u32 dk__GAUGE_PLAYER__damageLarge(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE_PLAYER__setDamage(a0, 0x00000085u, a2, a3);
}

u32 dk__GAUGE_PLAYER__cure(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_PLAYER__cure");
u32 dk__GAUGE_PLAYER__cure(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE_PLAYER__setCure(a0, a1, a2, a3);
}
}  // namespace g0

// 1576e8
namespace g1 {
u32 table_word_indexed_by_3(u8*, int) asm("table_word_indexed_by_3");  // table_word_indexed_by_3
void func_00138c10(u8*, u32) asm("func_00138c10");
void func_00154408(u8*, u32) asm("func_00154408");

// Sets the player gauge face pictures.
void dk__GAUGE_PLAYER__setFace(u8* p) asm("dk__GAUGE_PLAYER__setFace");
void dk__GAUGE_PLAYER__setFace(u8* p) {
    func_00138c10(p + 6704, table_word_indexed_by_3(p, 0));
    func_00138c10(p + 7116, table_word_indexed_by_3(p, 1));
    func_00138c10(p + 8352, table_word_indexed_by_3(p, 2));
    func_00154408(p + 64, ((DkGaugeParty*)p)->face_type);
}
}  // namespace g1

// 157758 .. 157880
namespace g2 {
u32 func_002ba358(void) asm("func_002ba358");
void sound_se_alert_play_on(void) asm("sound_se_alert_play_on");
void func_002ba390(void) asm("func_002ba390");
u32 func_00166cc8(u32) asm("func_00166cc8");
u32 dk__GAUGE_STATUS__isDead(u32) asm("dk__GAUGE_STATUS__isDead");
u32 func_001396c0(u32) asm("func_001396c0");
void dk__GAUGE_PLAYER__setFace(u32) asm("dk__GAUGE_PLAYER__setFace");

// Party gauge action update: when the owner exists, sets the face icon if the owner's
// state check matches the current game state (one branch for each result of
// func_002ba358).
void dk__GAUGE_PARTY__updateAction(u32 gaugeParty) asm("dk__GAUGE_PARTY__updateAction");
void dk__GAUGE_PARTY__updateAction(u32 gaugeParty) {
    u32 s0 = gaugeParty;
    u32 p = (u32)((DkGaugeParty*)gaugeParty)->owner;
    if (p == 0) {
        return;
    }

    if (func_002ba358() == 0) {
        if (func_00166cc8((u32)((DkGaugeParty*)s0)->owner) == 0) {
            return;
        }
        return dk__GAUGE_PLAYER__setFace(s0);
    }

    if (func_00166cc8((u32)((DkGaugeParty*)s0)->owner) != 0) {
        return;
    }
    return dk__GAUGE_PLAYER__setFace(s0);
}

// Plays or stops the low-HP alert sound for the HUD player gauge, depending on whether
// the party member is in danger or dead, and sets the gauge face to match.
void gauge_player_update_alert_se(u32 gaugePartyArg) asm("gauge_player_update_alert_se");
void gauge_player_update_alert_se(u32 gaugePartyArg) {
    u32 gaugeParty = gaugePartyArg;
    u32 p;
    if (func_001396c0(gaugeParty) != 0) {
        goto L_800;
    }

    p = (u32)((DkGaugeParty*)gaugeParty)->owner;
    if (p == 0) {
        return;
    }
    if (dk__GAUGE_STATUS__isDead(p) == 0) {
        goto L_828;
    }

L_800:
    if (func_002ba358() == 0) {
        return;
    }
    return func_002ba390();

L_828:
    if (func_002ba358() != 0) {
        goto L_854;
    }
    if (func_00166cc8((u32)((DkGaugeParty*)gaugeParty)->owner) == 0) {
        return;
    }
    return sound_se_alert_play_on();

L_854:
    if (func_00166cc8((u32)((DkGaugeParty*)gaugeParty)->owner) != 0) {
        return;
    }
    func_002ba390();
    return dk__GAUGE_PLAYER__setFace(gaugeParty);
}

// Plays the party HUD warning sound when allowed and the owner is not in a state that
// blocks it.
void func_00157880(u32 gaugeParty) asm("_ZN2dk12GAUGE_PLAYER13checkAlertOffEv");
void func_00157880(u32 gaugeParty) {
    DkGaugeParty* s0 = (DkGaugeParty*)gaugeParty;
    if (((DkGaugeParty*)gaugeParty)->owner == 0) {
        return;
    }
    if (func_002ba358() == 0) {
        return;
    }
    if (func_00166cc8((u32)s0->owner) != 0) {
        return;
    }
    return func_002ba390();
}
}  // namespace g2

// 1578d8
namespace g3 {
s32 dk__COMMAND_DRAW__isCommandSkip(void) asm("dk__COMMAND_DRAW__isCommandSkip");
s32 table_word_indexed_by_3(u8*, s32) asm("table_word_indexed_by_3");  // table_word_indexed_by_3
s32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8*) asm("dk__GAUGE_PLAYER__getDriveLoopSqNum");
s32 gauge_player_get_panel_sq_num(u8*) asm("gauge_player_get_panel_sq_num");
void dk__GAUGE_PLAYER__skip(u8*) asm("dk__GAUGE_PLAYER__skip");
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32) asm("func_00138c10");

// Skips Sora's HUD gauge animations to their end state when command skip is active (or
// once the gauge is ready), done only once.
void dk__GAUGE_PLAYER__skip_2(u8* p) asm("dk__GAUGE_PLAYER__skip_2");
void dk__GAUGE_PLAYER__skip_2(u8* p)
{
    if (p[32]) return;
    if (dk__COMMAND_DRAW__isCommandSkip()) {
        u8* s = p + 12060;
        func_00138c10(p + 6704, table_word_indexed_by_3(p, 0));
        func_00138c10(p + 11648, dk__GAUGE_PLAYER__getDriveLoopSqNum(p));
        if (dk_obj2d_is_registered(s)) func_00138c10(s, gauge_player_get_panel_sq_num(p));
        dk__GAUGE_PLAYER__skip(p);
        p[32] = 1;
    } else if (p[12052]) {
        p[32] = 1;
    }
}
}  // namespace g3

// 157990
namespace g4 {
struct P {
    u8 pad[0x24];
    s32 x24;
    s32 x28;
    s32 pad2[2];
    s32** x34;
};
void func_00138c10(u8*, s32) asm("func_00138c10");

// Player HP gauge: when the stored HP differs from the sheet's HP, remembers the
// previous value and plays the HP change animations (126 and 127).
void dk__GAUGE_PLAYER__checkHPold(P* p) asm("dk__GAUGE_PLAYER__checkHPold");
void dk__GAUGE_PLAYER__checkHPold(P* p)
{
  s32 b = *p->x34[0x48c / 4];
  int new_var;
  s32 a = p->x28;
  if (a == b)
  {
    return;
  }
  if (a < b)
  {
    p->x24 = b;
  }
  else
  {
    p->x24 = a;
    new_var = 8764;
  }
  p->x28 = b;
  func_00138c10(((u8 *) p) + 7528, 126);
  func_00138c10(((u8 *) p) + new_var, 127);
}
}  // namespace g4

// 157a00
namespace g5 {
void dk__GAUGE_PLAYER__checkHPold(u32) asm("dk__GAUGE_PLAYER__checkHPold");
void dk__GAUGE_PLAYER__createCircle(u32, u32, u32) asm("dk__GAUGE_PLAYER__createCircle");  // entry592_process
void dk__GAUGE_PLAYER__createBar(u32, u32, u32) asm("dk__GAUGE_PLAYER__createBar");

// Rebuilds the player HP circle and bars: checks the old HP, then creates the circle and
// bar parts for max HP, the draining (displayed) HP and the current HP.
void gauge_player_update_hp_bars(u32 gaugePartyArg) asm("gauge_player_update_hp_bars");
void gauge_player_update_hp_bars(u32 gaugePartyArg) {
    u32 gaugeParty = gaugePartyArg;
    u32 maxHp;
    u32 s2;
    u32 p;

    dk__GAUGE_PLAYER__checkHPold(gaugeParty);
    p = ((DkGaugeParty*)gaugeParty)->owner->sheet;
    maxHp = ((YsSheet*)p)->max_hp;
    s2 = ((YsSheet*)p)->hp;

    dk__GAUGE_PLAYER__createCircle(gaugeParty, maxHp, 1);  // entry592_process
    dk__GAUGE_PLAYER__createBar(gaugeParty, maxHp, 4);
    dk__GAUGE_PLAYER__createCircle(gaugeParty, ((DkGaugeParty*)gaugeParty)->disp_hp, 2);  // entry592_process
    dk__GAUGE_PLAYER__createBar(gaugeParty, ((DkGaugeParty*)gaugeParty)->disp_hp, 5);
    dk__GAUGE_PLAYER__createCircle(gaugeParty, s2, 3);  // entry592_process
    return dk__GAUGE_PLAYER__createBar(gaugeParty, s2, 6);
}
}  // namespace g5

// 157aa0
namespace g6 {
s32 YS__SHEET__is_mpdrive(void*) asm("_Z21YS__SHEET__is_mpdrivejjjj");
void func_00138c10(void*, s32) asm("func_00138c10");

void dk__GAUGE_PLAYER__skip(u8* p) asm("dk__GAUGE_PLAYER__skip");
void dk__GAUGE_PLAYER__skip(u8* p) {
    if (!YS__SHEET__is_mpdrive((void*)((DkGaugeParty*)p)->owner->sheet)) func_00138c10(p + 10000, 117);
    else func_00138c10(p + 10000, 111);
}
}  // namespace g6

// 157ae0
namespace g7 {
s32 YS__SHEET__is_mpdrive(YsSheet*) asm("_Z21YS__SHEET__is_mpdrivejjjj");
f32 YS__SHEET__mpdrive_ratio(YsSheet*) asm("YS__SHEET__mpdrive_ratio");
s32 func_00158250(u8*) asm("func_00158250");
s32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8*) asm("dk__GAUGE_PLAYER__getDriveLoopSqNum");
void func_00138c10(u8*, s32) asm("func_00138c10");
void gauge_player_hide_overlay_sprite(u8*) asm("gauge_player_hide_overlay_sprite");
void gauge_player_show_overlay_sprite(u8*) asm("gauge_player_show_overlay_sprite");
void gauge_player_set_bar_scale(u8*, u32, u32) asm("gauge_player_set_bar_scale");
void gauge_player_set_bar_scale_f(u8*, u32, f32) asm("gauge_player_set_bar_scale_f");
void func_001395a8(u8*) asm("func_001395a8");

// Updates the MP bar of the HUD player gauge: bar scale, MP charge and drive loop
// animation.
void dk__GAUGE_PLAYER__updateMP(u8* o) asm("dk__GAUGE_PLAYER__updateMP");
void dk__GAUGE_PLAYER__updateMP(u8* o) {
    if (YS__SHEET__is_mpdrive(DKG_SHEET(((DkGaugeParty*)o)->owner)) == 0) {
        YsSheet* c;
        u32 b;
        if (func_00158250(o)) {
            func_00138c10(o + 11648, dk__GAUGE_PLAYER__getDriveLoopSqNum(o));
            u8* s = o + 10000;
            func_00138c10(s, 116);
            func_00138c10(o + 10412, 119);
            func_00138c10(o + 10824, 115);
            func_00138c10(o + 11236, 120);
            ((DkSprite*)s)->sq_num = 117;
            gauge_player_hide_overlay_sprite(o);
        }
        c = DKG_SHEET(((DkGaugeParty*)o)->owner);
        u32 a = c->max_mp;
        b = c->mp;
        gauge_player_set_bar_scale(o, a, 9);
        gauge_player_set_bar_scale(o, b, 10);
    } else {
        f32 v;
        if (func_00158250(o)) {
            func_00138c10(o + 11648, dk__GAUGE_PLAYER__getDriveLoopSqNum(o));
            u8* s = o + 10000;
            func_00138c10(s, 110);
            func_00138c10(o + 10412, 113);
            func_00138c10(o + 10824, 109);
            func_00138c10(o + 11236, 114);
            ((DkSprite*)s)->sq_num = 111;
            gauge_player_show_overlay_sprite(o);
        } else if (dk__GAUGE_PLAYER__getDriveLoopSqNum(o) == 26) func_001395a8(o + 1324);
        v = YS__SHEET__mpdrive_ratio(DKG_SHEET(((DkGaugeParty*)o)->owner));
        gauge_player_set_bar_scale_f(o, 9, 1.0f);
        gauge_player_set_bar_scale_f(o, 10, v);
    }
}
}  // namespace g7

// 157c88
namespace g8 {
struct Sub4 { u8 pad[396]; void* owner; s32 f400; };
void func_00156408(u8*) asm("func_00156408");
s32 gauge_player_sheet_mode_is_zero(u8*) asm("gauge_player_sheet_mode_is_zero");
s32 gauge_player_sheet_mode_is_4(u8*) asm("gauge_player_sheet_mode_is_4");
s32 state_code_is_2(u8*) asm("state_code_is_2");  // state_code_is_2
s32 state_code_is_3(u8*) asm("state_code_is_3");  // state_code_is_3
void func_00155d80(u8*) asm("func_00155d80");
void gauge_player_calc_drive_bar_fill(u8*, s32*, s32*) asm("gauge_player_calc_drive_bar_fill");
void dk__GAUGE_PLAYER__createDriveTimeCircle(u8*, s32, s32) asm("dk__GAUGE_PLAYER__createDriveTimeCircle");
s32 dk__GAUGE_PLAYER__getDriveCounter(u8*) asm("dk__GAUGE_PLAYER__getDriveCounter");
void func_00138c10(u8*, s32) asm("func_00138c10");
void func_00139598(u8*) asm("func_00139598");
void dk__GAUGE_PLAYER__createDriveCircle(u8*, u8) asm("dk__GAUGE_PLAYER__createDriveCircle");
s32 func_00105300(void) asm("func_00105300");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
void func_001395a8(u8*) asm("func_001395a8");
u32 func_00158290(u8*) asm("func_00158290");
u32 func_0013a7e8(s32) asm("func_0013a7e8");
u32 func_0013d7e0(void) asm("func_0013d7e0");
s32 dk__Obj2D__checkDoubleCreate(u8*) asm("dk__Obj2D__checkDoubleCreate");
s32 dk_obj2d_is_registered(Sub4*) asm("dk_obj2d_is_registered");
void dk__Sprite__create(Sub4*, s32, u32, u32, s32, u32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(Sub4*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(Sub4*, s32) asm("dk_sprite_set_parent");

// Updates the Drive part of Sora's HUD gauge: works out the Drive bar fill from the
// drive count and max, and creates the drive time circle when in a form.
void dk__GAUGE_PLAYER__updateDrive(u8* p) asm("dk__GAUGE_PLAYER__updateDrive");
void dk__GAUGE_PLAYER__updateDrive(u8* p)
{
    func_00156408(p);
    if (gauge_player_sheet_mode_is_zero(p)) return;
    if (!gauge_player_sheet_mode_is_4(p)) {
        if (state_code_is_2(p) || state_code_is_3(p)) {  // state_code_is_2
            s32 a = 0;
            s32 b = 0;
            func_00155d80(p);
            gauge_player_calc_drive_bar_fill(p, &a, &b);
            dk__GAUGE_PLAYER__createDriveTimeCircle(p, a, b);
            if (p[15607] == 1) {
                p[15607] = 0;
                func_00138c10(p + 12472, dk__GAUGE_PLAYER__getDriveCounter(p));
            }
        } else {
            dk__GAUGE_PLAYER__createDriveCircle(p, DKG_SHEET(((DkGaugeParty*)p)->owner)->drive_gauge);
            func_00155d80(p);
            YsSheet* q = DKG_SHEET(((DkGaugeParty*)p)->owner);
            bool full = q->drive_count >= q->drive_count_max;
            if (full) {
                if (!p[15609]) {
                    if (p[15608] == 1 && !func_00105300()) func_002ba2e8(33, 0);
                    func_00138c10(p + 916, 20);
                    p[15609] = 1;
                }
                func_001395a8(p + 916);
            } else {
                p[15609] = 0;
                func_00139598(p + 916);
            }
            u8 f = p[15606];
            if (f != 1) return;
            p[15606] = 0;
            func_00138c10(p + 12472, dk__GAUGE_PLAYER__getDriveCounter(p));
            if (p[15608] != f) return;
            if (!p[15609]) func_002ba2e8(32, 0);
            u32 c = func_00158290(p);
            u32 h = func_0013a7e8(1);
            u32 w = func_0013d7e0();
            Sub4* s = (Sub4*)(p + dk__Obj2D__checkDoubleCreate(p + 2548) * 408 + 2548);
            if (!dk_obj2d_is_registered(s)) {
                dk__Sprite__create(s, 7000, h, w, 22, c);
                s->owner = p + 11648;
                dk__Obj2D__DoubleSuicideOn(s);
                if (s->owner) {
                    s->f400 = 0;
                    dk__Obj2D__DoubleSuicideOn(s);
                    if (s->f400) dk_sprite_set_parent(s, 0);
                }
            }
            p[15608] = 0;
            return;
        }
    }
    func_00139598(p + 916);
}
}  // namespace g8

// 157f08: GAUGE_PLAYER update
namespace g9 {
void dk_gauge_party_process_events(void*) asm("dk_gauge_party_process_events");
void dk__GAUGE_PARTY__updateAction(void*) asm("dk__GAUGE_PARTY__updateAction");
void gauge_player_update_alert_se(void*) asm("gauge_player_update_alert_se");
void dk__GAUGE_PLAYER__skip_2(void*) asm("dk__GAUGE_PLAYER__skip_2");
void gauge_player_update_hp_bars(void*) asm("gauge_player_update_hp_bars");
void dk__GAUGE_PLAYER__updateMP(void*) asm("dk__GAUGE_PLAYER__updateMP");
s32 gauge_player_mode_entered_3(void*) asm("gauge_player_mode_entered_3");
void dk__GAUGE_PLAYER__summonStart(void*) asm("dk__GAUGE_PLAYER__summonStart");
s32 gauge_player_mode_left_3(void*) asm("gauge_player_mode_left_3");
void dk__GAUGE_PLAYER__resetSummonFace(void*) asm("dk__GAUGE_PLAYER__resetSummonFace");
void dk__GAUGE_PLAYER__returnNormal(void*) asm("dk__GAUGE_PLAYER__returnNormal");
s32 gauge_player_mode_entered_4(void*) asm("gauge_player_mode_entered_4");
void func_00157068(void*) asm("func_00157068");
s32 gauge_player_mode_left_4(void*) asm("gauge_player_mode_left_4");
void dk__GAUGE_PLAYER__updateDrive(void*) asm("dk__GAUGE_PLAYER__updateDrive");

// Player HP gauge update: processes events and alerts, then unless hidden updates HP and
// MP bars and the drive gauge, switching the face when a summon or form mode starts or
// ends, and stores the drive form.
void gauge_player_update_body(u8* p) asm("gauge_player_update_body");
void gauge_player_update_body(u8* p) {
    dk_gauge_party_process_events(p);
    dk__GAUGE_PARTY__updateAction(p);
    gauge_player_update_alert_se(p);
    if (((DkGaugeParty*)p)->owner == 0) return;
    if (((DkGaugeParty*)p)->flags & 0x100) return;
    dk__GAUGE_PLAYER__skip_2(p);
    gauge_player_update_hp_bars(p);
    dk__GAUGE_PLAYER__updateMP(p);
    if (gauge_player_mode_entered_3(p)) {
        dk__GAUGE_PLAYER__summonStart(p);
    } else if (gauge_player_mode_left_3(p)) {
        dk__GAUGE_PLAYER__resetSummonFace(p);
        dk__GAUGE_PLAYER__returnNormal(p);
    } else if (gauge_player_mode_entered_4(p)) {
        func_00157068(p);
    } else if (gauge_player_mode_left_4(p)) {
        dk__GAUGE_PLAYER__returnNormal(p);
    } else {
        dk__GAUGE_PLAYER__updateDrive(p);
    }
    ((DkGaugePlayer*)p)->state = DKG_SHEET(((DkGaugeParty*)p)->owner)->drive_form;
}
}  // namespace g9
