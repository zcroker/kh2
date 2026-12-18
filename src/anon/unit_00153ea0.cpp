/*
 * System overview: the battle HUD gauges and face icons.
 * What it does in the game: draws the HP/MP circle and bars and the Drive gauge for Sora (bottom
 * right), the smaller HP/MP rings for allies, the enemy and boss HP bars with their stacked bar
 * colours, and the character face icons (including the summon face).
 * Main classes: dk::GAUGE_PLAYER (create, createCircle/createBar/createHP/createMP, createDrive/
 * createDriveCircle/createDriveTimeCircle, setDamage/setCure, summonStart, returnNormal, reload);
 * dk::GAUGE_FRIEND (create, setDamage, cure, damageSmall/Middle/Large, upDown, update);
 * dk::GAUGE_ENEMY (create, start/end, setHP/updateHP, initBars, getBarIndex, damage/cure);
 * dk::FACE (create/createSummon/reload/update/draw/setFaceType).
 * Connections: dk::GAUGE_ONE and dk::CIRCLE_MASK for the parts, dk::Sprite/dk::Obj2D, YI::IMAGE
 * and YI::SEQUENCE, YS::OBJ::get_face; the gauge list is in unit_0013a8b8.cpp.
 */
#include "../common/types.h"
#include "unit_00153ea0.h"

// dk gauges (0x153ea0-0x157688), part of the 0x14ecb8 segment: assembled from the matched
// per-function sources. Each source's declarations stay in their own namespace (srcN) and every
// external symbol is bound by asm label.

// ==== from src/anon/auto80_199_queue.cpp
namespace dk {

class Sprite {
public:
    u32 getSeqActiveXY(s32&, s32&);
    void getSeqActiveXYAddOffset(s32&, s32&);
    void setPos(s32, s32);
    void getPos(s32&, s32&);
    void setOffsetPos(s32, s32);
    void getOffsetPos(s32&, s32&);
}; }
namespace src0 {
u32 dk__Sprite__create(...) asm("dk__Sprite__create");
u32 dk__COMMAND_DRAW__isCommandSkip(...) asm("dk__COMMAND_DRAW__isCommandSkip");
u32 func_00138c10(...) asm("func_00138c10");
u32 func_001395a8(...) asm("func_001395a8");
u32 func_00139598(...) asm("func_00139598");
u32 func_0023f800(...) asm("func_0023f800");
u32 func_0023fa08(...) asm("func_0023fa08");
u32 func_0023f948(...) asm("func_0023f948");
u32 func_0023f908(...) asm("func_0023f908");
u32 Tz__Layout__create(u32, u32, u32, u32, u32, u32) asm("Tz__Layout__create");
u32 func_0023f848(...) asm("func_0023f848");
u32 func_001708f8(...) asm("func_001708f8");
void func_00153cc8(u32, u32, u32, u32, u32) asm("func_00153cc8");
u32 YS__OBJ__get_face(...) asm("YS__OBJ__get_face");
void dk_face_calc_image_buffer_addrs(u32, u32, u32) asm("dk_face_calc_image_buffer_addrs");
u32 YI__IMAGE__Init(...) asm("YI__IMAGE__Init");
void YI__IMAGE__SetTexBP(u32, u32) asm("YI__IMAGE__SetTexBP");
void YI__IMAGE__SetClutBP(u32, u32) asm("YI__IMAGE__SetClutBP");
void YI__IMAGE__InitLoadImage(u32) asm("YI__IMAGE__InitLoadImage");
u32 state_index_0_1_2(u32, u32) asm("state_index_0_1_2");
void dk__GAUGE_ENEMY__start(u32) asm("dk__GAUGE_ENEMY__start");
void dk__GAUGE_ENEMY__cure(u32, u32) asm("dk__GAUGE_ENEMY__cure");
void dk__INFO_BASE__update(u32) asm("dk__INFO_BASE__update");
u32 dk__GAUGE_ENEMY__initBars(u32) asm("dk__GAUGE_ENEMY__initBars");
u32 func_0013dda0(u32) asm("func_0013dda0");
void dk__FACE__reload(u32, u32, u32) asm("dk__FACE__reload");
void func_00155528(u32) asm("func_00155528");
u32 dk__GAUGE_FRIEND__getBaseSqNum(u32) asm("dk__GAUGE_FRIEND__getBaseSqNum");
void dk__FACE__setFaceType_2(u32, u32, u32) asm("dk__FACE__setFaceType_2");
void dk_gauge_party_process_events(u32) asm("dk_gauge_party_process_events");
void gauge_friend_wait_appear(u32) asm("gauge_friend_wait_appear");
void dk__GAUGE_FRIEND__upDown(u32) asm("dk__GAUGE_FRIEND__upDown");
void gauge_friend_update_hp_rings(u32) asm("gauge_friend_update_hp_rings");
void gauge_friend_update_mp_ring(u32) asm("gauge_friend_update_mp_ring");
u32 state_code_is_2(u32) asm("state_code_is_2");
u32 state_code_is_3(u32) asm("state_code_is_3");
u32 gauge_player_calc_drive_bar_fill(u32, u32, u32) asm("gauge_player_calc_drive_bar_fill");
u32 gauge_player_sheet_mode_is_zero(u32) asm("gauge_player_sheet_mode_is_zero");
u32 gauge_player_sheet_mode_is_4(u32) asm("gauge_player_sheet_mode_is_4");
u32 dk__Obj2D__DoubleSuicideOn(...) asm("dk__Obj2D__DoubleSuicideOn");
u32 dk_sprite_set_parent(...) asm("dk_sprite_set_parent");
u32 gauge_player_hide_overlay_sprite(...) asm("gauge_player_hide_overlay_sprite");
u32 dk__GAUGE_PLAYER__getDriveInSqNum(u32) asm("dk__GAUGE_PLAYER__getDriveInSqNum");


u32 fn(...);
void func_00153cc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("func_00153cc8");
void cachebufflayout_create_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("cachebufflayout_create_by_index");
u32 func_001541d8(u32 a0, u32 a1, u32 a2) asm("func_001541d8");
void dk__FACE__setFaceType_2(u32 a0, u32 a1, u32 a2) asm("dk__FACE__setFaceType_2");
u32 dk__GAUGE_ENEMY__setHP(u32 a0, u32 a1, u32 a2) asm("dk__GAUGE_ENEMY__setHP");
void dk__GAUGE_ENEMY__update(u32 a0) asm("dk__GAUGE_ENEMY__update");
void gauge_friend_bind_owner(u32 a0) asm("gauge_friend_bind_owner");
void dk__GAUGE_FRIEND__setDamage(u32 a0, u32 a1) asm("dk__GAUGE_FRIEND__setDamage");
void gauge_friend_wait_appear(u32 a0) asm("gauge_friend_wait_appear");
void dk__GAUGE_FRIEND__update(u32 a0) asm("dk__GAUGE_FRIEND__update");
u32 func_00155d80(u32 a0) asm("func_00155d80");
void func_00156408(u32 a0) asm("func_00156408");
u32 gauge_player_create_overlay_sprite(u32 a0, u32 a1, u32 a2, u32 a3) asm("gauge_player_create_overlay_sprite");

}

// 153ea0
namespace src0 {
// HUD gauge: looks up a layout by index and builds the cached layout buffer from it.
void cachebufflayout_create_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("cachebufflayout_create_by_index");
void cachebufflayout_create_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 s0 = a0;
    u32 s1 = a2;
    u32 s2 = a3;
    u32 s3 = a4;

    u32 v = func_001708f8(a1, 0xFFFFFFFFu);
    func_00153cc8(s0, v, s1, s2, s3);
}
}

// ==== from src/anon/batch_w63.cpp
namespace src1 {
void* menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(void*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
void cachebufflayout_create_by_index(void*, u32, s32, u32, s32) asm("cachebufflayout_create_by_index");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 dk_cache_buff_layout_vtable[] asm("dk_cache_buff_layout_vtable");


void* cam_sxfs(u32, u32) asm("_ZN2dk6Camera20singleCrossFadeStartEf");
}

// 153f08
namespace src1 {
// Creates a HUD layout object (image freeze and layout parts) and loads its layout.
void* cam_sxfs(u32, u32) asm("_ZN2dk6Camera20singleCrossFadeStartEf");
void* cam_sxfs(u32 a0, u32 a1) {
    u8* p = (u8*)menu_alloc_caller(164);
    *(void**)p = dk_obj2d_vtable;
    func_0031a838(p + 12);
    *(void**)p = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(p + 24);  // obj_ctor_36eac8
    YI__LAYOUT__LAYOUT(p + 48);  // obj_ctor_36eae8
    *(void**)p = dk_cache_buff_layout_vtable;
    cachebufflayout_create_by_index(p, a0, 4800, a1, 0);
    return p;
}
}

// ==== from src/anon/batch_wcx.cpp
namespace src2 {
void dk__Obj2D__DoubleSuicideOn(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u8*, s32) asm("dk_sprite_set_parent");
void func_0031ac78(u8*, s32) asm("func_0031ac78");
void dk__Sprite__initWork(u8* p) asm("dk__Sprite__initWork");

u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");f32 func_0017ce10(f32) asm("func_0017ce10");
void YI__SEQUENCE__SetScaleY(u8*, f32) asm("YI__SEQUENCE__SetScaleY");
void YI__SEQUENCE__SetScaleY(u8*, f32) asm("YI__SEQUENCE__SetScaleY");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void dk__Sprite__create(u8*, s32, u32, u32, s32, s32) asm("dk__Sprite__create");
void YI__IMAGE__Init(u8*, u32) asm("YI__IMAGE__Init");
void YI__IMAGE__InitLoadImage(u8*) asm("YI__IMAGE__InitLoadImage");
s32 func_001541d8(u8*, u32*, u32) asm("func_001541d8");
u32 state_index_0_1_2(u8*, u32, u32) asm("state_index_0_1_2");
void dk__Sprite__create(u8*, u32, u32, u8*, u32, u32) asm("dk__Sprite__create");
void func_001391c8(u8*, u32) asm("func_001391c8");
void dk__Sprite__initWork(u8*) asm("dk__Sprite__initWork");
f32 func_0017ce10(f32) asm("func_0017ce10");
void func_0013edd0(u8*, f32) asm("func_0013edd0");
void func_0014b1e0(u8*, s32, s32) asm("func_0014b1e0");
void func_001391c8(u8*, u32, u32) asm("func_001391c8");
void func_001395a8(u8*) asm("func_001395a8");
void func_00139598(u8*) asm("func_00139598");
f32 func_0017ce10(f32) asm("func_0017ce10");
void func_001391c8(u8*, u32, u32) asm("func_001391c8");
f32 func_0017ce10(f32) asm("func_0017ce10");
void func_0014b1e0(u8*, s32, s32) asm("func_0014b1e0");
s32 func_0013a9d0(void) asm("func_0013a9d0");
f32 func_0017ce10(f32) asm("func_0017ce10");
void YI__IMAGE__Init(u8*, u32) asm("YI__IMAGE__Init");
s32 func_0013a9d0(void) asm("func_0013a9d0");
void YI__IMAGE__ClutGray(u8*, f32) asm("YI__IMAGE__ClutGray");
void YI__IMAGE__InitLoadImage(u8*) asm("YI__IMAGE__InitLoadImage");
void dk__Sprite__create(u8*, u32, u32, u8*, u32, u32) asm("dk__Sprite__create");
void func_001395a8(u8*) asm("func_001395a8");
void func_00139598(u8*) asm("func_00139598");

}

// 153fa0
namespace src2 {
// Creates a face picture sprite on the HUD, falling back to an empty sprite when the
// image is missing.
void dk__FACE__create(u8* p, u32 a, u32 b, u32 c, u32 d, u32 e) asm("dk__FACE__create");
void dk__FACE__create(u8* p, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    ((DkFace*)p)->image_count = b;
    u32 v = 0;
    if (func_001541d8(p, &v, c) == 1) {
        dk__Sprite__create(p, a, v, p + 416, state_index_0_1_2(p, d, e), e);
    } else {
        func_001391c8(p, a);
        dk__Sprite__initWork(p);
    }
}
}

// 154048
namespace src2 {
// Face icon for a summon: loads the image (grey when the summon cannot be used) and
// creates the sprite.
void dk__FACE__createSummon(u8* p, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1) asm("dk__FACE__createSummon");
void dk__FACE__createSummon(u8* p, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1)
{
    ((DkFace*)p)->image_count = 0;
    u8* q = p + 416;
    YI__IMAGE__Init(q, a3);
    if (func_0013a9d0()) YI__IMAGE__ClutGray(q, 1.0f);
    YI__IMAGE__InitLoadImage(q);  // obj_dispatch_bitfield64
    dk__Sprite__create(p, a1, a2, q, t0, t1);
    ((DkFace*)p)->has_image = 1;
}
}

// ==== from src/anon/batch_w84.cpp
namespace src3 {
extern s32 dk_face_tex_size_table[] asm("dk_face_tex_size_table");
extern s32 dk_face_clut_size_table[] asm("dk_face_clut_size_table");
u32 func_0013d7e0(void*) asm("func_0013d7e0");
s32 YI__IMAGE__GetTexSize(u32) asm("YI__IMAGE__GetTexSize");
s32 YI__IMAGE__GetClutSize(u32) asm("YI__IMAGE__GetClutSize");

}

// 154100
namespace src3 {
// Works out the image buffer addresses (two banks) for a face picture from its image
// count and texture size.
void dk_face_calc_image_buffer_addrs(u8* p, s32* a, s32* b) asm("dk_face_calc_image_buffer_addrs");
void dk_face_calc_image_buffer_addrs(u8* p, s32* a, s32* b) {
    *a = 0;
    *b = 0;
    for (s32 i = 0; i < ((DkFace*)p)->image_count; i++) {
        *a += dk_face_tex_size_table[i];
        *b += dk_face_clut_size_table[i];
    }
    u32 o = func_0013d7e0(p);
    *a += YI__IMAGE__GetTexSize(o) + 13568;
    *b += YI__IMAGE__GetClutSize(o) + 10240;
}
}

// 1541d8
namespace src0 {
// Loads the face icon image for HUD face `face` into its image buffers (texture and
// palette addresses). Returns nonzero if the face has an image.
u32 func_001541d8(u32 a0, u32 a1, u32 a2) asm("func_001541d8");
u32 func_001541d8(u32 face, u32 a1, u32 a2) {
    ((DkFace*)face)->has_image = 0;

    u32 faceObj = face;
    u32 p = a1;
    u32 kind = a2;

    u32 imageData;
    u32 texBp;
    u32 clutBp;

    if (kind != 0) {
        u32 faceStatus = YS__OBJ__get_face(kind, (u32)&imageData, p);
        u32 texBpOut = (u32)&texBp;
        u32 clutBpOut = (u32)&clutBp;
        if (faceStatus == 1) {
            u32 image = faceObj + 416;
            dk_face_calc_image_buffer_addrs(faceObj, texBpOut, clutBpOut);
            YI__IMAGE__Init(image, imageData);
            YI__IMAGE__SetTexBP(image, texBp);  // obj_set4_then_call
            YI__IMAGE__SetClutBP(image, clutBp);  // obj_set32_then_call
            YI__IMAGE__InitLoadImage(image);  // obj_dispatch_bitfield64
            ((DkFace*)faceObj)->has_image = (u8)faceStatus;
            return 1;
        }
    }

    return 0;
}
}

// ==== from src/anon/batch_w21.cpp
namespace src4 {

}

// 154288
namespace src4 {
// Maps a gauge state (0, 1, 2) to a picture frame number.
s32 state_index_0_1_2(u32, s32 a) asm("state_index_0_1_2");
s32 state_index_0_1_2(u32, s32 a) {  // state_index_0_1_2
    switch (a) {
    case 0: return 3;
    case 1: return 0;
    case 2: return 2;
    }
    return 3;
}
}

// ==== from src/anon/batch_w36.cpp
namespace src5 {
s32 func_001541d8(u8*, u32*, u32) asm("func_001541d8");
u32 state_index_0_1_2(u8*, u32) asm("state_index_0_1_2");
void dk__Sprite__initSqd(u8*, u32, u8*, u32) asm("dk__Sprite__initSqd");

}

// 1542c8
namespace src5 {
// Reloads a face sprite with the new face picture for the given state.
void dk__FACE__reload(u8* p, u32 a, u32 b) asm("dk__FACE__reload");
void dk__FACE__reload(u8* p, u32 a, u32 b) {
    u32 v = 0;
    if (func_001541d8(p, &v, a) == 1) {
        dk__Sprite__initSqd(p, v, p + 416, state_index_0_1_2(p, b));
    }
}
}

// ==== from src/anon/tiny_auto80_queue.cpp
namespace src6 {
 u32 func_00138c10(...) asm("func_00138c10");
 u32 dk__Sprite__draw(...) asm("dk__Sprite__draw");
 u32 dk__Sprite__draw(...) asm("dk__Sprite__draw");
 u32 dk__Sprite__draw(...) asm("dk__Sprite__draw");
 u32 dk__Sprite__update(...) asm("dk__Sprite__update");
 u32 func_00138c10(...) asm("func_00138c10");
u32 gauge_player_sheet_mode_is_4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("gauge_player_sheet_mode_is_4");
u32 state_code_is_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("state_code_is_2");
u32 state_code_is_3(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("state_code_is_3");
 u32 dk__Sprite__update(...) asm("dk__Sprite__update");
void dk__FACE__update(u32 a0) asm("dk__FACE__update");
 u32 dk__Sprite__draw(...) asm("dk__Sprite__draw");
 u32 to_236830(...) asm("to_236830");
void dk__FACE__draw(u32 a0) asm("dk__FACE__draw");
 u32 state_index_0_1_2(...) asm("state_index_0_1_2");
void func_00154408(u32 a0, u32 a1) asm("func_00154408");
u32 dk__GAUGE_ENEMY__getBarIndex(u32 a0) asm("dk__GAUGE_ENEMY__getBarIndex");
u32 dk__GAUGE_ENEMY__getDispBarIndex(u32 a0) asm("dk__GAUGE_ENEMY__getDispBarIndex");
u32 gauge_player_sheet_mode_is_zero(u32 a0) asm("gauge_player_sheet_mode_is_zero");
 u32 dk__GAUGE_PLAYER__setSummonFace(...) asm("dk__GAUGE_PLAYER__setSummonFace");
void dk__GAUGE_PLAYER__checkSummonFaceTask(u32 a0) asm("dk__GAUGE_PLAYER__checkSummonFaceTask");
u32 gauge_player_mode_left_4(u8* a0) asm("gauge_player_mode_left_4");
u32 gauge_player_mode_entered_3(u8* a0) asm("gauge_player_mode_entered_3");

}

// 154330
namespace src6 {
// Face sprite update: updates the sprite if it has a picture.
void dk__FACE__update(u32 a0) asm("dk__FACE__update");
void dk__FACE__update(u32 face) {
    if (((DkFace*)face)->has_image != 0u) {
        dk__Sprite__update(face);
        return;
    }
}
}

// 154358
namespace src6 {
// Draws the face picture if it has an image.
void dk__FACE__draw(u32 a0) asm("dk__FACE__draw");
void dk__FACE__draw(u32 a0) {
    u32 face = a0;
    if (((DkFace*)face)->has_image != 0u) {
        to_236830((u32)((s32)a0 + (416)));  // to_236830
        dk__Sprite__draw(face);
        return;
    }
}
}

// 1543a0
namespace src0 {
// Sets the face picture type, picking the face frame for state 1.
void dk__FACE__setFaceType_2(u32 a0, u32 a1, u32 a2) asm("dk__FACE__setFaceType_2");
void dk__FACE__setFaceType_2(u32 a0, u32 a1, u32 a2) {
    u32 face = a0;
    u32 s1 = a2;

    if (((DkFace*)a0)->has_image != 0) {
        if (a1 == 1) {
            func_00138c10(a0, a1);
            ((DkFace*)face)->spr.sq_num = state_index_0_1_2(face, s1);
            return;
        }
        func_00138c10(a0, a1);
    }
}
}

// 154408
namespace src6 {
// Sets the face picture frame from its state, if the face has an image.
void func_00154408(u32 a0, u32 a1) asm("func_00154408");
void func_00154408(u32 face, u32 a1) {
    u32 s0 = face;
    if (((DkFace*)face)->has_image != 0u) {
        u32 v0 = state_index_0_1_2(face, a1);  // state_index_0_1_2
        func_00138c10(s0, v0);
        return;
    }
}
}

// 154450
namespace src0 {
struct GaugeVtbl { u32 f_0; u32 f_4; };
// Sets the enemy HP gauge to `hpArg` of `maxHp` (all HP values the same), starts it,
// plays the cure fill and calls its refresh slot. Returns the gauge.
u32 dk__GAUGE_ENEMY__setHP(u32 a0, u32 a1, u32 a2) asm("dk__GAUGE_ENEMY__setHP");
u32 dk__GAUGE_ENEMY__setHP(u32 gaugeEnemy, u32 hpArg, u32 maxHp) {
    ((DkGaugeEnemy*)gaugeEnemy)->max_hp = maxHp;

    u32 enemyGauge = gaugeEnemy;
    ((DkGaugeEnemy*)enemyGauge)->hp = hpArg;
    u32 hp = hpArg;
    ((DkGaugeEnemy*)enemyGauge)->disp_hp = hpArg;
    ((DkGaugeEnemy*)enemyGauge)->last_hp = hpArg;

    dk__GAUGE_ENEMY__start(enemyGauge);
    dk__GAUGE_ENEMY__cure(enemyGauge, hp);

    GaugeVtbl* vtbl = (GaugeVtbl*)(*(u32*)enemyGauge);
    u32 fn = vtbl->f_4;
    ((void (*)(u32))fn)(enemyGauge);

    return enemyGauge;
}
}

// 1544b0
namespace src2 {
// Resets the visibility of every enemy gauge bar (16 gauges) and shows the ones in use.
void gauge_enemy_reset_bar_visibility(u8* p) asm("gauge_enemy_reset_bar_visibility");
void gauge_enemy_reset_bar_visibility(u8* p)
{
    u8* q = p;
    u8* end = p + 13056;
    do {
        for (s32 j = 0; j < 2; j++) func_00139598(q + 2496 + j * 408);
        q += 816;
    } while ((s32)q < (s32)end);
    for (s32 i = 0; i < ((DkGaugeEnemy*)p)->bar_count; i++)
        if (i < 16) func_001395a8(p + 2496 + i * 816);
}
}

// ==== from src/anon/batch_w2407.cpp
// shared by the functions below (was copied into each namespace)
struct W1632Seq;
struct W1632Sprite;
struct W1633Owner2;
struct W1632Seq { u8 pad[344]; };
struct W1632Sprite {
    u8 pad0[24];
    W1632Seq seq;       // 24
    u8 pad1[28];
    void* parent;       // 396
    s32 flag;           // 400
    u8 pad2[4];
};
struct W1633Owner2
{
  u8 pad[0x250];
  u32 flags;
};

namespace src7 {



struct W1632Menu {
    u8 pad0[32];
    s32 x;                      // 32
    u8 pad1[12];
    W1632Sprite parts[6];       // 48
    W1632Sprite grid[16][2];    // 2496
};
void dk__GAUGE_ENEMY__end(W1632Menu*) asm("dk__GAUGE_ENEMY__end");
void dk__INFO_BASE__create(W1632Menu*, u32, s32, u32, u32, s32) asm("dk__INFO_BASE__create");
u32 func_0013a7e8(s32) asm("func_0013a7e8");
u32 func_0013d7e0(void) asm("func_0013d7e0");
void dk__Sprite__create(W1632Sprite*, u32, u32, u32, u32, u32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(W1632Sprite*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(W1632Sprite*, u32) asm("dk_sprite_set_parent");
void func_00138c68(W1632Sprite*, s32, s32) asm("func_00138c68");
s32 func_0023aa98(W1632Seq*) asm("func_0023aa98");
void dk__Obj2D__localHideByOwner(s32) asm("dk__Obj2D__localHideByOwner");


static inline void W1632_setParent(W1632Sprite* obj, W1632Sprite* parent) {
    obj->parent = parent;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (obj->parent != 0) {
        obj->flag = 0;
        dk__Obj2D__DoubleSuicideOn(obj);
        if (obj->flag != 0) {
            dk_sprite_set_parent(obj, 0);
        }
    }
}
}

// 154558
namespace src7 {
// Creates the HUD enemy gauge (the boss HP bar): its sprites and grid parts.
void dk__GAUGE_ENEMY__create(W1632Menu* self) asm("dk__GAUGE_ENEMY__create");
void dk__GAUGE_ENEMY__create(W1632Menu* self) {
    u32 tex, img;
    s32 i, row, pos;
    dk__GAUGE_ENEMY__end(self);
    dk__INFO_BASE__create(self, 18, 0, 7000, 6, 1);
    self->x = 0;
    tex = func_0013a7e8(1);
    img = func_0013d7e0();
    dk__Sprite__create(&self->parts[0], 7000, tex, img, 38, 6);
    dk__Sprite__create(&self->parts[1], 7000, tex, img, 42, 6);
    dk__Sprite__create(&self->parts[2], 7000, tex, img, 39, 6);
    dk__Sprite__create(&self->parts[3], 7000, tex, img, 40, 6);
    dk__Sprite__create(&self->parts[4], 7000, tex, img, 41, 6);
    dk__Sprite__create(&self->parts[5], 7000, tex, img, 43, 6);
    for (i = 0; i < 6; i++) {
        W1632_setParent(&self->parts[i], &self->parts[0]);
    }
    W1632_setParent(&self->parts[0], 0);
    pos = 0;
    for (row = 0; row < 16; row++) {
        for (s32 j = 0; j < 2; j++) {
            W1632Sprite* p = &self->grid[row][j];
            dk__Sprite__create(p, 7000, tex, img, j == 0 ? 45 : 44, 6);
            W1632_setParent(p, &self->parts[0]);
            func_00138c68(p, pos, 0);
        }
        pos -= func_0023aa98(&self->grid[row][0].seq);
    }
    dk__Obj2D__localHideByOwner(6);
}
}

// ==== from src/anon/batch_w76.cpp
namespace src8 {
void YI__SEQUENCE__SetScaleY(u8*, f32) asm("YI__SEQUENCE__SetScaleY");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");

}

// 1547e0
namespace src8 {
// Updates an enemy HP gauge bar: scales it to the HP percentage and moves its end.
void dk__GAUGE_ENEMY__updateHP(u8* a, s32 b, s32 c) asm("dk__GAUGE_ENEMY__updateHP");
void dk__GAUGE_ENEMY__updateHP(u8* a, s32 b, s32 c)
{
    f32 v = b;
    YI__SEQUENCE__SetScaleY(a + c * 408 + 72, v / 100.0f);  // obj_set_float312_and_flags
    s32 n = (s32)-v;
    func_00138c68(a + c * 408 + 48, n, 0);
    if (c == 2) func_00138c68(a + 1272, n, 0);
}
}

// ==== from src/anon/batch_w37.cpp
namespace src9 {
void func_001395a8(void*) asm("func_001395a8");

}

// 1548a8
namespace src9 {
// Shows the first n bars of an enemy's HP gauge (up to 16).
void gauge_enemy_show_bars(u8* p, s32 n) asm("gauge_enemy_show_bars");
void gauge_enemy_show_bars(u8* p, s32 n) {
    if (((DkGaugeEnemy*)p)->bar_count) {
        for (s32 i = 0; i < n; i++) {
            if (i < 16) func_001395a8(p + 2904 + i * 816);
        }
    }
}
}

// 154910
namespace src6 {
// Returns the enemy HP bar row for the real HP (200 HP per bar).
u32 dk__GAUGE_ENEMY__getBarIndex(u32 a0) asm("dk__GAUGE_ENEMY__getBarIndex");
u32 dk__GAUGE_ENEMY__getBarIndex(u32 gaugeEnemy) {
    u32 v0 = ((DkGaugeEnemy*)gaugeEnemy)->hp;
    v0 = (u32)((s32)v0 + (-1));
    return (u32)((s32)v0 / (s32)200);
}
}

// 154930
namespace src6 {
// Returns the enemy HP bar row being shown (200 HP per bar).
u32 dk__GAUGE_ENEMY__getDispBarIndex(u32 a0) asm("dk__GAUGE_ENEMY__getDispBarIndex");
u32 dk__GAUGE_ENEMY__getDispBarIndex(u32 gaugeEnemy) {
    u32 v0 = ((DkGaugeEnemy*)gaugeEnemy)->disp_hp;
    v0 = (u32)((s32)v0 + (-1));
    return (u32)((s32)v0 / (s32)200);
}
}

// ==== from src/anon/batch_wcx2.cpp
namespace src10 {
void dk__GAUGE_ONE__create(u8*, s32, u32, u32, s32, s32, u32) asm("dk__GAUGE_ONE__create");
void func_00139598(u8*) asm("func_00139598");
void dk__GAUGE_PLAYER__createMP(u8* p, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_PLAYER__createMP");


void dk__Obj2D__localShowGroup(s32) asm("dk__Obj2D__localShowGroup");
s32 dk__GAUGE_ENEMY__getBarIndex(DkGaugeEnemy*) asm("dk__GAUGE_ENEMY__getBarIndex");
s32 dk__GAUGE_ENEMY__getDispBarIndex(DkGaugeEnemy*) asm("dk__GAUGE_ENEMY__getDispBarIndex");
void func_00139598(u8*) asm("func_00139598");
void gauge_enemy_reset_bar_visibility(DkGaugeEnemy*) asm("gauge_enemy_reset_bar_visibility");
void dk__GAUGE_ENEMY__updateHP(DkGaugeEnemy*, s32, s32) asm("dk__GAUGE_ENEMY__updateHP");
void gauge_enemy_show_bars(DkGaugeEnemy*, s32) asm("gauge_enemy_show_bars");
void dk__GAUGE_ENEMY__initBars(DkGaugeEnemy* p) asm("dk__GAUGE_ENEMY__initBars");
void func_00139598(u8*) asm("func_00139598");


// fdlibm/newlib __ieee754_acosf (sqrtf is __ieee754_sqrtf).
static const f32 one = 1.0f, pi = 3.1415925f, pio2_hi = 1.57079625f, pio2_lo = 7.54978942e-08f,
    pS0 = 0.166666657f, pS1 = -0.325565785f, pS2 = 0.201212525f, pS3 = -0.0400555357f,
    pS4 = 0.000791535014f, pS5 = 3.47933092e-05f, qS1 = -2.4033947f, qS2 = 2.02094555f,
    qS3 = -0.68828392f, qS4 = 0.0770381466f;
void func_00155d80(u8*) asm("func_00155d80");
s32 dk__GAUGE_PLAYER__getDriveCounter(u8*) asm("dk__GAUGE_PLAYER__getDriveCounter");
void func_00139598(u8*) asm("func_00139598");


// --------------------
s32 func_00155d80_r(u8*) asm("func_00155d80");extern s32 dk_gauge_drive_counter_form2[] asm("dk_gauge_drive_counter_form2");
extern s32 dk_gauge_drive_counter_form3[] asm("dk_gauge_drive_counter_form3");
extern s32 dk_gauge_drive_counter_default[] asm("dk_gauge_drive_counter_default");
s32 dk__GAUGE_PLAYER__getDriveCounter(u8* p) asm("dk__GAUGE_PLAYER__getDriveCounter");
s32 gauge_player_get_panel_sq_num(u8* p) asm("gauge_player_get_panel_sq_num");

}

// 154950
namespace src10 {
// Sets up the enemy HP gauge bars: splits max HP into 200-point bars, works out the HP
// in the top, current and shown bar, hides or shows the bars and updates the three bar
// layers.
void dk__GAUGE_ENEMY__initBars(DkGaugeEnemy* p) asm("dk__GAUGE_ENEMY__initBars");
void dk__GAUGE_ENEMY__initBars(DkGaugeEnemy* p)
{
    dk__Obj2D__localShowGroup(6);
    s32 c = p->max_hp;
    p->bar_count = (c - 1) / 200;
    p->top_bar_hp = c - p->bar_count * 200;
    s32 a = dk__GAUGE_ENEMY__getBarIndex(p);
    p->cur_bar_hp = p->hp - a * 200;
    s32 b = dk__GAUGE_ENEMY__getDispBarIndex(p);
    p->disp_bar_hp = p->disp_hp - b * 200;
    if (p->cur_bar_hp > p->top_bar_hp) p->top_bar_hp = 200;
    if (p->bar_count != a) p->top_bar_hp = 200;
    if (b != a) p->disp_bar_hp = 200;
    p->on_last_bar = 0;
    if (a == p->bar_count && a != 0) p->on_last_bar = 1;
    if (!p->on_last_bar) func_00139598((u8*)p + 456);
    gauge_enemy_reset_bar_visibility(p);
    dk__GAUGE_ENEMY__updateHP(p, p->top_bar_hp, 2);
    dk__GAUGE_ENEMY__updateHP(p, p->disp_bar_hp, 4);
    dk__GAUGE_ENEMY__updateHP(p, p->cur_bar_hp, 5);
    gauge_enemy_show_bars(p, b);
}
}

// 154a88
namespace src0 {
// Enemy HP gauge update: updates the info base and its sprite position while the gauge
// is shown.
void dk__GAUGE_ENEMY__update(u32 a0) asm("dk__GAUGE_ENEMY__update");
void dk__GAUGE_ENEMY__update(u32 gaugeEnemy) {
    u32 s0 = gaugeEnemy;

    if (((DkGaugeEnemy*)gaugeEnemy)->started != 0) {
        if ((((DkGaugeEnemy*)gaugeEnemy)->flags & 0x100) == 0) {
            dk__INFO_BASE__update(gaugeEnemy);
            ((dk::Sprite*)(u32)(s0 + 48))->setPos(((DkGaugeEnemy*)s0)->pos_x, ((DkGaugeEnemy*)s0)->pos_y);
            dk__GAUGE_ENEMY__initBars(s0);
        }
    }
}
}

// ==== from src/anon/batch_w3.cpp
namespace src11 {
void dk__Obj2D__localShowGroup(s32) asm("dk__Obj2D__localShowGroup");
void dk__Obj2D__resetLocalPauseGroup(s32) asm("dk__Obj2D__resetLocalPauseGroup");

}

// 154af0
namespace src11 {
// Shows the enemy HP gauge and unpauses its 2D objects.
void dk__GAUGE_ENEMY__start(u8* p) asm("dk__GAUGE_ENEMY__start");
void dk__GAUGE_ENEMY__start(u8* p) {
    ((DkGaugeEnemy*)p)->started = 1;
    dk__Obj2D__localShowGroup(6);
    dk__Obj2D__resetLocalPauseGroup(6);
}
}

// ==== from src/anon/batch_w1.cpp
namespace src12 {
void dk__Obj2D__localHideByOwner(s32) asm("dk__Obj2D__localHideByOwner");
void dk__Obj2D__setLocalPauseGroup(s32) asm("dk__Obj2D__setLocalPauseGroup");

}

// 154b18
namespace src12 {
// Hides the enemy HP gauge and pauses its 2D objects.
void dk__GAUGE_ENEMY__end(u8* p) asm("dk__GAUGE_ENEMY__end");
void dk__GAUGE_ENEMY__end(u8* p) {
    p[0x3ce0] = 0;
    dk__Obj2D__localHideByOwner(6);
    dk__Obj2D__setLocalPauseGroup(6);
}
}

// ==== from src/anon/batch_w22.cpp
namespace src13 {
u32 gauge_draw_get_global_3485f8(void) asm("gauge_draw_get_global_3485f8");
void dk__GAUGE_ENEMY__setHP(u32, u32, u32) asm("dk__GAUGE_ENEMY__setHP");
void gauge_enemy_set_hp(u32 a, u32 b) asm("gauge_enemy_set_hp");
u32 dk__GAUGE_PLAYER__getDriveLoopSqNum(void*) asm("dk__GAUGE_PLAYER__getDriveLoopSqNum");
void func_00138c10(void*, u32) asm("func_00138c10");
void func_00156408(void*) asm("func_00156408");

void GAUGE_PLAYER_update(u8*) asm("_ZN2dk12GAUGE_PLAYER6updateEv");
}

// 154b40
namespace src13 {
void gauge_enemy_set_hp(u32 a, u32 b) asm("gauge_enemy_set_hp");
void gauge_enemy_set_hp(u32 a, u32 b) {
    dk__GAUGE_ENEMY__setHP(gauge_draw_get_global_3485f8(), a, b);
}
}

// ==== from src/anon/tiny.cpp
namespace src14 {
void dk__GAUGE_ENEMY__end(void*) asm("dk__GAUGE_ENEMY__end");
void dk__GAUGE_FRIEND__cure(void*) asm("dk__GAUGE_FRIEND__cure");
void gauge_enemy_end_thunk(BD_VALUE* bd) asm("gauge_enemy_end_thunk");

}

// 154b80
namespace src14 {
void gauge_enemy_end_thunk(BD_VALUE* bd) asm("gauge_enemy_end_thunk");
void gauge_enemy_end_thunk(BD_VALUE* bd) { dk__GAUGE_ENEMY__end(bd); }
}

// ==== from src/anon/batch_w49.cpp
namespace src15 {
void func_00138c10(u8*, s32) asm("func_00138c10");

}

// 154b98
namespace src15 {
// Enemy HP gauge: sets the HP to `n` (capped) and updates the extra HP bar icons.
void dk__GAUGE_ENEMY__cure(u8* p, s32 n) asm("dk__GAUGE_ENEMY__cure");
void dk__GAUGE_ENEMY__cure(u8* p, s32 n) {
    s32 m = ((DkGaugeEnemy*)p)->max_hp;
    if (m < n) n = m;
    ((DkGaugeEnemy*)p)->hp = n;
    ((DkGaugeEnemy*)p)->last_hp = n;
    ((DkGaugeEnemy*)p)->disp_hp = n;
    s32 k = (n - 1) / 200;
    for (s32 i = 0; i < k; i++) func_00138c10(p + 2904 + i * 816, 44);
}
}

// ==== from src/anon/batch_w87.cpp
namespace src16 {
void func_00138c10(void*, s32) asm("func_00138c10");
s32 dk__GAUGE_ENEMY__getBarIndex(void*) asm("dk__GAUGE_ENEMY__getBarIndex");
s32 dk__GAUGE_ENEMY__getDispBarIndex(void*) asm("dk__GAUGE_ENEMY__getDispBarIndex");



}

// 154c10
namespace src16 {
// Enemy HP gauge damage: sets HP to `n` (not below 0), remembers the previous value for
// the drain animation, flashes the gauge and sets each HP bar to full or empty frame.
void dk__GAUGE_ENEMY__damage(u8* p, s32 n) asm("dk__GAUGE_ENEMY__damage");
void dk__GAUGE_ENEMY__damage(u8* p, s32 n) {
    s32 i = 0;
    if (n < 0) n = 0;
    DkGaugeEnemy* s = (DkGaugeEnemy*)p;
    s->hp = n;
    s->disp_hp = s->last_hp;
    s->last_hp = n;
    func_00138c10(p + 1680, 41);
    s32 a = dk__GAUGE_ENEMY__getBarIndex(p);
    s32 cnt = dk__GAUGE_ENEMY__getDispBarIndex(p);
    if (cnt > 0) {
        p += 2904;
        do {
            func_00138c10(p, i < a ? 44 : 46);
            i++;
            p += 816;
        } while (i < cnt);
    }
}
}

// ==== from src/anon/batch_w97.cpp
namespace src17 {
f32 func_0017ce10(f32) asm("func_0017ce10");
void func_0013edd0(u8*, f32) asm("func_0013edd0");
void func_0014b1e0(u8*, s16, s16) asm("func_0014b1e0");
void func_0014b208(u8*, u16, u16) asm("func_0014b208");

u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");extern f32 D_0034a838 asm("D_0034a838");

}

// 154cd0
namespace src17 {
// Sets party member HUD ring `i` to fill amount `t` (angle and clip rectangle).
void gauge_friend_set_hp_ring(u8* p, s32 i, f32 t) asm("gauge_friend_set_hp_ring");
void gauge_friend_set_hp_ring(u8* p, s32 i, f32 t) {
    s32 w, h, x, y;
    if (t < D_0034a838) { w = 64; h = 64; x = -64; y = -64; }
    else { w = 0; h = 0; x = 0; y = 0; }

    f32 s = t * 3.1415925f + -1.5707963f;
    s = func_0017ce10(s);
    dk_obj2d_is_registered(p + i*592 + 2576);
    func_0013edd0(p + i*592 + 2608, s);
    dk_obj2d_is_registered(p + i*592 + 2576);
    func_0014b1e0(p + i*592 + 2896, x, y);
    func_0014b208(p + i*592 + 2896, w, h);
}
}

// ==== from src/anon/batch_w91.cpp
namespace src18 {


u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");f32 func_0017ce10(f32) asm("func_0017ce10");
void func_0013edd0(u8*, f32) asm("func_0013edd0");
void func_0014b1e0(u8*, s16, s16) asm("func_0014b1e0");
void func_0014b208(u8*, u16, u16) asm("func_0014b208");
extern f32 D_0034a838 asm("D_0034a838");

}

// 154de8
namespace src18 {
// Sets the MP ring of a party member's gauge to fraction `t`, switching its sprite set
// below the threshold.
void gauge_friend_set_mp_ring(u8* p, f32 t) asm("gauge_friend_set_mp_ring");
void gauge_friend_set_mp_ring(u8* p, f32 t) {
    s32 w, h, x, y;
    if (t < D_0034a838) { w = 64; h = 64; x = 0; y = -64; }
    else { w = 1; h = 1; x = -64; y = 0; }
    f32 s = (1.0f - t) * 3.1415925f;
    s = func_0017ce10(s);
    dk_obj2d_is_registered(p + 4944);
    func_0013edd0(p + 4976, s);
    dk_obj2d_is_registered(p + 4944);
    func_0014b1e0(p + 5264, x, y);
    func_0014b208(p + 5264, w, h);
}
}

// ==== from src/anon/batch_w29.cpp
namespace src19 {

}

// 154ee8
namespace src19 {
// Returns the base animation sequence number for an ally's gauge face, depending on its face type.
u32 dk__GAUGE_FRIEND__getBaseSqNum(u8* p) asm("dk__GAUGE_FRIEND__getBaseSqNum");
u32 dk__GAUGE_FRIEND__getBaseSqNum(u8* p) {  // field24_state_code
    switch (((DkGaugeParty*)p)->face_type) {
    case 1: return 67;
    case 0: case 2: return 72;
    default: return 72;
    }
}
}

// ==== from src/anon/batch_w1632.cpp
namespace src20 {


struct W1632Rect { u8 pad[256]; };

struct W1632Sprite2 {
    u8 pad0[24];
    W1632Seq seq;       // 24
    u8 pad1[24];
    s32 f392;           // 392
    void* parent;       // 396
    s32 flag;           // 400
    u8 pad2[8];
};

struct W1632Gauge {
    u8 pad0[32];
    W1632Rect r1;       // 32
    u8 pad1[32];
    W1632Rect r2;       // 320
    void* owner;        // 576
    u8 pad2[12];
};

struct W1632Party {
    u8 pad0[24];
    s32 f24;                    // 24
    u8 pad1[20];
    s32 f48;                    // 48
    s32 f52;                    // 52
    u8 pad2[8];
    W1632Sprite2 head;          // 64
    u8 pad3[916 - 64 - 412];
    W1632Sprite2 spr[4];        // 916
    u8 pad4[2576 - 916 - 4 * 412];
    W1632Gauge g[5];            // 2576
    u8 b[3];                    // 5536
};
void func_00158138(W1632Party*, u32, u32, s32) asm("func_00158138");
u32 func_0013a7e8(s32) asm("func_0013a7e8");
u32 func_0013d7e0(void) asm("func_0013d7e0");
u32 func_00158290(W1632Party*) asm("func_00158290");
void dk__GAUGE_ONE__create(W1632Sprite2*, u32, u32, u32, u32, u32, u32) asm("dk__GAUGE_ONE__create");
void dk__CIRCLE_MASK__create(W1632Gauge*, u32, u32, u32) asm("dk__CIRCLE_MASK__create");
void func_001581f8(W1632Party*) asm("func_001581f8");
void dk__FACE__create(W1632Sprite2*, u32, s32, s32, s32, u32) asm("dk__FACE__create");
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0014b208(W1632Rect*, u32, u32) asm("func_0014b208");
void func_0014b200(W1632Rect*, u32) asm("func_0014b200");
void dk__Obj2D__DoubleSuicideOn(void*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(void*, u32) asm("dk_sprite_set_parent");
void func_001395e8(void*) asm("func_001395e8");
void func_00139610(void*) asm("func_00139610");
s32 dk__GAUGE_FRIEND__getBaseSqNum(W1632Party*) asm("dk__GAUGE_FRIEND__getBaseSqNum");
s32 func_0023aa98(W1632Seq*) asm("func_0023aa98");
void func_00138c40(void*, s32, s32) asm("func_00138c40");
void func_001582a8(W1632Party*) asm("func_001582a8");


static inline void W1632_setParent2(W1632Sprite2* obj, W1632Sprite2* parent) {
    obj->parent = parent;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (obj->parent != 0) {
        obj->flag = 0;
        dk__Obj2D__DoubleSuicideOn(obj);
        if (obj->flag != 0) {
            dk_sprite_set_parent(obj, 0);
        }
    }
}

union W1632ParentWord {
    void* p;
    u32 w;
};

static inline void W1632_setParent2b(W1632Sprite2* obj, W1632Sprite2* parent) {
    ((W1632ParentWord*)&obj->parent)->p = parent;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (obj->parent != 0) {
        obj->flag = 0;
        dk__Obj2D__DoubleSuicideOn(obj);
        if (obj->flag != 0) {
            dk_sprite_set_parent(obj, 0);
        }
    }
}void dk__GAUGE_FRIEND__create(W1632Party* self, u32 a1, u32 a2) asm("dk__GAUGE_FRIEND__create");



struct W1632Bar {
    u8 pad0[32];
    W1632Rect r;        // 32
    u8 pad1[32];
    void* owner;        // 320
};

struct W1632Panel {
    u8 pad0[916];
    W1632Sprite icon;           // 916
    u8 pad1[6704 - 916 - 408];
    W1632Sprite2 frame;         // 6704
    u8 pad2[11648 - 6704 - 412];
    W1632Sprite2 spr[3];        // 11648
    u8 pad3[12896 - 11648 - 3 * 412];
    W1632Bar bar;               // 12896
};
u32 dk__GAUGE_PLAYER__getDriveInSqNum(W1632Panel*) asm("dk__GAUGE_PLAYER__getDriveInSqNum");
u32 gauge_player_get_panel_sq_num(W1632Panel*) asm("gauge_player_get_panel_sq_num");
u32 dk__GAUGE_PLAYER__getDriveCounter(W1632Panel*) asm("dk__GAUGE_PLAYER__getDriveCounter");
s32 dk__GAUGE_PLAYER__getDriveLoopSqNum(W1632Panel*) asm("dk__GAUGE_PLAYER__getDriveLoopSqNum");
s32 gauge_player_sheet_mode_is_4(W1632Panel*) asm("gauge_player_sheet_mode_is_4");
void func_00156408(W1632Panel*) asm("func_00156408");
void dk__GAUGE_ONE__create(W1632Sprite2*, u32, u32, u32, u32, u32, u32) asm("dk__GAUGE_ONE__create");
void func_0013dfb8(W1632Bar*, u32, u32) asm("func_0013dfb8");
void dk__Sprite__create(W1632Sprite*, u32, u32, u32, u32, u32) asm("dk__Sprite__create");
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0014b200(W1632Rect*, u32) asm("func_0014b200");
void dk__Obj2D__DoubleSuicideOn(void*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(void*, u32) asm("dk_sprite_set_parent");
void func_001395e8(void*) asm("func_001395e8");
void func_00139610(void*) asm("func_00139610");
void func_00139598(void*) asm("func_00139598");
s32 func_0023aa18(W1632Seq*) asm("func_0023aa18");
s32 func_0023aa38(W1632Seq*) asm("func_0023aa38");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
void func_00138c10(void*, s32) asm("func_00138c10");


static inline void W1632_link2(W1632Sprite2* obj, void* parent) {
    obj->parent = parent;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (obj->parent != 0) {
        obj->flag = 0;
        dk__Obj2D__DoubleSuicideOn(obj);
        if (obj->flag != 0) {
            dk_sprite_set_parent(obj, 0);
        }
    }
}

static inline void W1632_link(W1632Sprite* obj, void* parent) {
    obj->parent = parent;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (obj->parent != 0) {
        obj->flag = 0;
        dk__Obj2D__DoubleSuicideOn(obj);
        if (obj->flag != 0) {
            dk_sprite_set_parent(obj, 0);
        }
    }
}
}

// 154f30
namespace src20 {
// Builds the HUD gauge for one party member (Donald, Goofy or a guest): creates the HP
// bar, the circle mask, the face icon and their sprites and links them to the owner.
// `a1`/`a2` probably pick the slot and member.
void dk__GAUGE_FRIEND__create(W1632Party* self, u32 a1, u32 a2) asm("dk__GAUGE_FRIEND__create");
void dk__GAUGE_FRIEND__create(W1632Party* self, u32 a1, u32 a2) {
    u32 tex, img, grp;
    s32 i, j;
    W1632Sprite2* root = &self->spr[0];
    W1632Gauge* g;
    func_00158138(self, a1, a2, 1);
    tex = func_0013a7e8(1);
    img = func_0013d7e0();
    grp = func_00158290(self);
    self->b[0] = 0;
    self->b[1] = 0;
    self->b[2] = 0;
    dk__GAUGE_ONE__create(&self->spr[0], 7000, tex, img, 71, 0, grp);
    dk__CIRCLE_MASK__create(&self->g[0], 7000, 0, grp);
    dk__CIRCLE_MASK__create(&self->g[1], 7000, 1, grp);
    dk__GAUGE_ONE__create(&self->spr[1], 7000, tex, img, 64, 100, grp);
    dk__CIRCLE_MASK__create(&self->g[2], 7000, 1, grp);
    dk__GAUGE_ONE__create(&self->spr[2], 7000, tex, img, 65, 1000, grp);
    dk__CIRCLE_MASK__create(&self->g[3], 7000, 0, grp);
    dk__CIRCLE_MASK__create(&self->g[4], 7000, 1, grp);
    dk__GAUGE_ONE__create(&self->spr[3], 7000, tex, img, 66, 10000, grp);
    func_001581f8(self);
    {
        s32 c = self->f24;
        dk__FACE__create(&self->head, 7000, self->f48 + 1, self->f52, c, grp);
    }
    dk_obj2d_is_registered(&self->g[0]);
    func_0014b208(&self->g[0].r1, 64, 64);
    dk_obj2d_is_registered(&self->g[3]);
    func_0014b208(&self->g[3].r1, 64, 64);
    dk_obj2d_is_registered(&self->g[0]);
    func_0014b200(&self->g[0].r1, 0);
    func_0014b200(&self->g[0].r2, 0);
    dk_obj2d_is_registered(&self->g[3]);
    func_0014b200(&self->g[3].r1, 0);
    func_0014b200(&self->g[3].r2, 0);
    dk_obj2d_is_registered(&self->g[1]);
    func_0014b200(&self->g[1].r1, 200);
    func_0014b200(&self->g[1].r2, 200);
    dk_obj2d_is_registered(&self->g[2]);
    func_0014b200(&self->g[2].r1, 2000);
    func_0014b200(&self->g[2].r2, 2000);
    dk_obj2d_is_registered(&self->g[4]);
    func_0014b200(&self->g[4].r1, 20000);
    func_0014b200(&self->g[4].r2, 20000);
    for (i = 0; i < 4; i++) {
        W1632_setParent2(&self->spr[i], root);
        func_001395e8(&self->spr[i]);
        func_00139610(&self->spr[i]);
    }
    for (j = 0; j < 5; j++) {
        g = &self->g[j];
        dk_obj2d_is_registered(g);
        g->owner = root;
    }
    W1632_setParent2b(&self->head, root);
    W1632_setParent2(root, 0);
    root->f392 = dk__GAUGE_FRIEND__getBaseSqNum(self);
    func_00138c40(root, 0, func_0023aa98(&self->spr[0].seq) * self->f48);
    func_001582a8(self);
}
}

// 155300
namespace src0 {
// Binds a party member gauge to its owner: reloads the face and sets the HP values.
void gauge_friend_bind_owner(u32 a0) asm("gauge_friend_bind_owner");
void gauge_friend_bind_owner(u32 gaugeFriendArg) {
    u32 gaugeFriend = gaugeFriendArg;
    u32 owner = func_0013dda0(((DkGaugeFriend*)gaugeFriend)->field_30 + 1);
    u32 p;
    ((DkGaugeFriend*)gaugeFriend)->owner = (DkGaugeOwner*)owner;

    if (((DkGaugeFriend*)gaugeFriend)->owner_bound != 0) {
        goto L_call_55528;
    }
    ((DkGaugeFriend*)gaugeFriend)->owner_bound = 1;
L_after_flag:
    dk__FACE__reload(gaugeFriend + 64, owner, ((DkGaugeFriend*)gaugeFriend)->face_type);
    ((DkGaugeFriend*)gaugeFriend)->field_15a0 = 1;

    p = (u32)((DkGaugeFriend*)gaugeFriend)->owner;
    if (p != 0) {
        u32 v = DKG_SHEET((DkGaugeOwner*)p)->hp;
        ((DkGaugeFriend*)gaugeFriend)->last_hp = v;
        ((DkGaugeFriend*)gaugeFriend)->disp_hp = v;
    }
    return;

L_call_55528:
    func_00155528(gaugeFriend);
    goto L_after_flag;
}
}

// 155390
namespace src0 {
// Party member HUD gauge damage: updates the shown HP, plays the damage animation and
// changes the face.
void dk__GAUGE_FRIEND__setDamage(u32 a0, u32 a1) asm("dk__GAUGE_FRIEND__setDamage");
void dk__GAUGE_FRIEND__setDamage(u32 a0, u32 a1) {
    u32 gaugeFriend = a0;
    u32 sprite = gaugeFriend + 916;
    u32 s2 = a1;

    ((DkGaugeFriend*)gaugeFriend)->disp_hp = ((DkGaugeFriend*)a0)->last_hp;
    ((DkGaugeFriend*)gaugeFriend)->last_hp = DKG_SHEET(((DkGaugeFriend*)gaugeFriend)->owner)->hp;

    func_00138c10(a0 + 1328, 64);
    func_00138c10(sprite, s2);
    ((DkSprite*)sprite)->sq_num = dk__GAUGE_FRIEND__getBaseSqNum(gaugeFriend);
    dk__FACE__setFaceType_2(gaugeFriend + 64, 1, ((DkGaugeFriend*)gaugeFriend)->face_type);
}
}

// ==== from src/anon/batch_w31.cpp
namespace src21 {
u32 dk__GAUGE_FRIEND__getBaseSqNum(void*) asm("dk__GAUGE_FRIEND__getBaseSqNum");
void func_00138c10(void*, u32) asm("func_00138c10");
void func_00154408(void*, u32) asm("func_00154408");

}

// 155410
namespace src21 {
// Ally gauge cure: snaps the shown HP to the current HP and restarts its face animation.
void dk__GAUGE_FRIEND__cure(u8* p) asm("dk__GAUGE_FRIEND__cure");
void dk__GAUGE_FRIEND__cure(u8* p) {
    u32 v = DKG_SHEET(((DkGaugeParty*)p)->owner)->hp;
    ((DkGaugeParty*)p)->last_hp = v;
    ((DkGaugeParty*)p)->disp_hp = v;
    func_00138c10(p + 916, dk__GAUGE_FRIEND__getBaseSqNum(p));
    func_00154408(p + 64, ((DkGaugeFriend*)p)->face_type);
}
}

// ==== from src/anon/tiny_wrappers_more.cpp
namespace src22 {

extern "C" u32 dk_Obj2D_localHide(u32, u32, u32, u32) asm("_ZN2dk5Obj2D9localHideEv");u32 dk__GAUGE_FRIEND__setDamage(u32, u32, u32, u32) asm("dk__GAUGE_FRIEND__setDamage");
u32 dk__GAUGE_PLAYER__setSummonFace(u32, u32, u32, u32) asm("dk__GAUGE_PLAYER__setSummonFace");
u32 dk__GAUGE_FRIEND__damageSmall(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_FRIEND__damageSmall");
u32 dk__GAUGE_FRIEND__damageMiddle(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_FRIEND__damageMiddle");
u32 dk__GAUGE_FRIEND__damageLarge(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_FRIEND__damageLarge");
u32 gauge_player_hide_overlay_sprite(u32 a0, u32 a1, u32 a2, u32 a3) asm("gauge_player_hide_overlay_sprite");

}

// 155460
namespace src22 {
u32 dk__GAUGE_FRIEND__damageSmall(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_FRIEND__damageSmall");
u32 dk__GAUGE_FRIEND__damageSmall(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE_FRIEND__setDamage(a0, 0x00000046u, a2, a3);
}
}

// 155478
namespace src22 {
u32 dk__GAUGE_FRIEND__damageMiddle(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_FRIEND__damageMiddle");
u32 dk__GAUGE_FRIEND__damageMiddle(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE_FRIEND__setDamage(a0, 0x00000045u, a2, a3);
}
}

// 155490
namespace src22 {
u32 dk__GAUGE_FRIEND__damageLarge(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_FRIEND__damageLarge");
u32 dk__GAUGE_FRIEND__damageLarge(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__GAUGE_FRIEND__setDamage(a0, 0x00000044u, a2, a3);
}
}

// 1554a8
namespace src14 {
void gauge_friend_cure_thunk(BD_VALUE* bd) asm("gauge_friend_cure_thunk");
void gauge_friend_cure_thunk(BD_VALUE* bd) { dk__GAUGE_FRIEND__cure(bd); }
}

// 1554c0
namespace src0 {
// Party member gauge appear wait: when the command menu is skipped it jumps the gauge to
// its base sequence; otherwise it waits for the appear animation to end. Sets the ready
// flag either way.
void gauge_friend_wait_appear(u32 a0) asm("gauge_friend_wait_appear");
void gauge_friend_wait_appear(u32 gaugeFriendArg) {
    u32 gaugeFriend = gaugeFriendArg;
    if (((DkGaugeFriend*)gaugeFriend)->ready != 0) {
        return;
    }

    if (dk__COMMAND_DRAW__isCommandSkip() != 0) {
        func_00138c10(gaugeFriend + 916, dk__GAUGE_FRIEND__getBaseSqNum(gaugeFriend));
        ((DkGaugeFriend*)gaugeFriend)->ready = 1;
        return;
    }

    if (((DkGaugeFriend*)gaugeFriend)->spr_394.field_194 != 0) {
        ((DkGaugeFriend*)gaugeFriend)->ready = 1;
    }
}
}

// ==== from src/anon/batch_w11.cpp
namespace src23 {
void func_00138c10(void*, s32) asm("func_00138c10");
void func_001581f8(void*) asm("func_001581f8");
s32 dk__GAUGE_FRIEND__getBaseSqNum(void*) asm("dk__GAUGE_FRIEND__getBaseSqNum");
  // field24_state_code
void GAUGE_FRIEND_reload(u8*) asm("_ZN2dk12GAUGE_FRIEND6reloadEv");
}

// 155528
namespace src23 {
void GAUGE_FRIEND_reload(u8*) asm("_ZN2dk12GAUGE_FRIEND6reloadEv");
void GAUGE_FRIEND_reload(u8* self) {
    func_001581f8(self);
    func_00138c10(self + 916, dk__GAUGE_FRIEND__getBaseSqNum(self));
}
}

// ==== from src/anon/batch_w77.cpp
namespace src24 {
u8* func_0013d7f0(void) asm("func_0013d7f0");
s32 func_0013dda0(s32) asm("func_0013dda0");
void func_00138c10(u8*, s32) asm("func_00138c10");
u32 dk__GAUGE_FRIEND__getBaseSqNum(u8*) asm("dk__GAUGE_FRIEND__getBaseSqNum");
u32 func_0023aa98(u8*) asm("func_0023aa98");
void func_00138c40(u8*, s32, u32) asm("func_00138c40");
void func_00139598(u8*) asm("func_00139598");
void func_001395a8(u8*) asm("func_001395a8");
s32 gauge_player_calc_bar_params(u32, f32*, f32*, f32*) asm("gauge_player_calc_bar_params");
void YI__SEQUENCE__SetScaleY(u8*, f32) asm("YI__SEQUENCE__SetScaleY");
void func_00138d30(u8*, f32) asm("func_00138d30");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");

}

// 155568
namespace src24 {
// Moves a party member gauge up or down (face up/down) by changing its sequence number.
void dk__GAUGE_FRIEND__upDown(u8* p) asm("dk__GAUGE_FRIEND__upDown");
void dk__GAUGE_FRIEND__upDown(u8* p)
{
    if (!p[32]) return;
    s32 s = ((DkGaugeFriend*)p)->field_30;
    if (s != 1) return;
    u8* g = func_0013d7f0();
    if (!g[5536]) return;
    g[5536] = 0;
    if (!func_0013dda0(1)) {
        if (((DkGaugeFriend*)p)->face_up) return;
        u8* q = p + 916;
        func_00138c10(q, 73);
        ((DkSprite*)q)->sq_num = dk__GAUGE_FRIEND__getBaseSqNum(p);
        func_0023aa98(p + 940);
        func_00138c40(q, 0, 0);
        ((DkGaugeFriend*)p)->face_up = s;
    } else {
        if (((DkGaugeFriend*)p)->face_up != s) return;
        u8* q = p + 916;
        func_00138c10(q, 74);
        ((DkSprite*)q)->sq_num = dk__GAUGE_FRIEND__getBaseSqNum(p);
        func_00138c40(q, 0, func_0023aa98(p + 940));
        ((DkGaugeFriend*)p)->face_up = 0;
    }
}
}

// ==== from src/anon/batch_w38.cpp
namespace src25 {
f32 dk__GAUGE_STATUS__getHpRate(void*) asm("dk__GAUGE_STATUS__getHpRate");
f32 int_div_float(void*, u32) asm("int_div_float");
void gauge_friend_set_hp_ring(void*, s32, f32) asm("gauge_friend_set_hp_ring");


}

// 155658
namespace src25 {
// Updates an ally's HP ring display toward the current HP.
void gauge_friend_update_hp_rings(DkGaugeFriend* p) asm("gauge_friend_update_hp_rings");
void gauge_friend_update_hp_rings(DkGaugeFriend* p) {
    f32 a = dk__GAUGE_STATUS__getHpRate(p->owner);
    DkGaugeOwner* o = p->owner;
    void* q = (void*)p->disp_hp;
    f32 b = int_div_float(q, DKG_SHEET(o)->max_hp);
    gauge_friend_set_hp_ring(p, 1, b);
    gauge_friend_set_hp_ring(p, 2, a);
}
}

// ==== from src/anon/batch_w1669.cpp
namespace src26 {
f32 dk__GAUGE_STATUS__getMpRate(u32) asm("dk__GAUGE_STATUS__getMpRate");
void gauge_friend_set_mp_ring(u8*, f32) asm("gauge_friend_set_mp_ring");

}

// 1556c0
namespace src26 {
void gauge_friend_update_mp_ring(u8* p) asm("gauge_friend_update_mp_ring");
void gauge_friend_update_mp_ring(u8* p) {
    gauge_friend_set_mp_ring(p, dk__GAUGE_STATUS__getMpRate((u32)((DkGaugeFriend*)p)->owner));
}
}

// 1556f0
namespace src0 {
// Party member HUD gauge update: handles events, appear/move animation and the HP and MP
// rings.
void dk__GAUGE_FRIEND__update(u32 a0) asm("dk__GAUGE_FRIEND__update");
void dk__GAUGE_FRIEND__update(u32 gaugeFriendArg) {
    u32 gaugeFriend = gaugeFriendArg;
    dk_gauge_party_process_events(gaugeFriend);
    if (((DkGaugeFriend*)gaugeFriend)->owner == 0) {
        return;
    }
    if ((((DkGaugeFriend*)gaugeFriend)->flags & 0x100) != 0) {
        return;
    }
    gauge_friend_wait_appear(gaugeFriend);
    dk__GAUGE_FRIEND__upDown(gaugeFriend);
    gauge_friend_update_hp_rings(gaugeFriend);
    return gauge_friend_update_mp_ring(gaugeFriend);
}
}

// ==== from src/anon/batch_w78.cpp
namespace src27 {
f32 func_0017ce10(f32) asm("func_0017ce10");
u32 table_word_indexed_by_3(u32, s32) asm("table_word_indexed_by_3");
void func_00138c10(u32, u32) asm("func_00138c10");
void func_00154408(u32, u32) asm("func_00154408");
s32 func_001581d0(u32) asm("func_001581d0");
s32 func_002ba358(void) asm("func_002ba358");
void func_002ba390(void) asm("func_002ba390");
extern f32 dk_gauge_player_turn_step asm("dk_gauge_player_turn_step");
s32 gauge_player_calc_ring_params(s32 n, f32* a, s32* b, s32* c, s32* d, f32* ang) asm("gauge_player_calc_ring_params");


void dk__GAUGE_PLAYER__setCure(u8* p) asm("_Z25dk__GAUGE_PLAYER__setCurejjjj");
}

// 155758
namespace src27 {
// HUD gauge ring: for segment `n` (0-59) works out its angle and colour values by
// thirds; returns 1 when `n` is past the end.
s32 gauge_player_calc_ring_params(s32 n, f32* a, s32* b, s32* c, s32* d, f32* ang) asm("gauge_player_calc_ring_params");
s32 gauge_player_calc_ring_params(s32 n, f32* a, s32* b, s32* c, s32* d, f32* ang) {
    if (n >= 60) return 1;
    *a = 0.0f;
    *ang = (f32)n * dk_gauge_player_turn_step;
    *ang = func_0017ce10(*ang);
    if (n < 20) { *c = 64; *d = 100; *b = -50; }
    else if (n < 40) { *c = 64; *d = 50; *b = 0; }
    else { *c = 0; *d = 0; *b = 50; }
    return 0;
}
}

// ==== from src/anon/batch_w64.cpp
namespace src28 {
f32 func_0017ce10(f32) asm("func_0017ce10");
s32 gauge_player_calc_bar_params(s32 a0, f32* a1, f32* a2, f32* a3) asm("gauge_player_calc_bar_params");
void YI__SEQUENCE__SetScaleY(u8*) asm("YI__SEQUENCE__SetScaleY");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");

}

// 155830
namespace src28 {
// HUD gauge bar: works out the bar length for segments past 60.
s32 gauge_player_calc_bar_params(s32 a0, f32* a1, f32* a2, f32* a3) asm("gauge_player_calc_bar_params");
s32 gauge_player_calc_bar_params(s32 a0, f32* a1, f32* a2, f32* a3) {
    if (a0 < 60) return 1;
    f32 t = (f32)(a0 - 60) * 3.0f;
    *a2 = t;
    *a1 = t / 100.0f;
    *a3 = -4.71238852f;
    *a3 = func_0017ce10(-4.71238852f);
    return 0;
}
}

// ==== from src/anon/batch_w96.cpp
namespace src29 {
void func_00139598(u32) asm("func_00139598");
s32 gauge_player_calc_ring_params(u32, s32*, s32*, s32*, s32*, f32*) asm("gauge_player_calc_ring_params");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_0013edd0(u32, f32) asm("func_0013edd0");
void func_0014b1e0(u32, s16, s16) asm("func_0014b1e0");
void func_0014b208(u32, u32, u32) asm("func_0014b208");
void func_001395a8(u32) asm("func_001395a8");
void func_00138d30(u32, f32) asm("func_00138d30");

}

// 1558b8
namespace src29 {
// Creates one ring piece `idx` of the player's HP/MP circle gauge from the ring
// parameters.
void dk__GAUGE_PLAYER__createCircle(u32 self, u32 a1, s32 idx) asm("dk__GAUGE_PLAYER__createCircle");
void dk__GAUGE_PLAYER__createCircle(u32 self, u32 a1, s32 idx) {  // entry592_process
    u32 e = self + idx * 592;
    u32 obj = e + 13232;
    u32 s7 = e + 13552;
    s32 x, y, w, h;
    f32 f;
    func_00139598(obj);
    if (gauge_player_calc_ring_params(a1, &x, &y, &w, &h, &f) == 0) {
        f32 scale = f;
        s32 sx, sy, sw, sh;
        dk_obj2d_is_registered((u8*)obj);
        func_0013edd0(e + 13264, scale);
        sx = x;
        sy = y;
        sw = w;
        sh = h;
        dk_obj2d_is_registered((u8*)obj);
        func_0014b1e0(s7, sx, sy);
        func_0014b208(s7, (u16)sw, (u16)sh);
        func_001395a8(obj);
        if (idx == 1) {
            func_00138d30(self + 9588, -f);
        }
    }
}
}

// 1559e8
namespace src24 {
// Sizes and places HUD bar `idx` (scale and offset from its value); hides it when there
// is nothing to show.
void dk__GAUGE_PLAYER__createBar(u8* p, u32 a, s32 idx) asm("dk__GAUGE_PLAYER__createBar");
void dk__GAUGE_PLAYER__createBar(u8* p, u32 a, s32 idx)
{
    u8* e = p + idx * 412;
    f32 x, y, z;
    func_00139598(e + 6704);
    if (gauge_player_calc_bar_params(a, &x, &y, &z)) return;
    YI__SEQUENCE__SetScaleY(e + 6728, x);  // obj_set_float312_and_flags
    func_001395a8(e + 6704);
    if (idx == 4) {
        func_00138d30(p + 9588, z);
        func_00138c68(p + 9588, (s32)-y, 0);
    }
}
}

// 155ab0
namespace src2 {
// Sets the scale of a player gauge bar from a percentage.
void gauge_player_set_bar_scale(u8* p, s32 v, s32 i) asm("gauge_player_set_bar_scale");
void gauge_player_set_bar_scale(u8* p, s32 v, s32 i)
{
    f32 f = (f32)v;
    YI__SEQUENCE__SetScaleY(p + i * 412 + 6728, f / 100.0f);  // obj_set_float312_and_flags
    if (i == 9) func_00138c68(p + 11236, (s32)-f, 0);
}
}

// 155b58
namespace src28 {
void gauge_player_set_bar_scale_f(u8* p, s32 idx, f32 f) asm("gauge_player_set_bar_scale_f");
void gauge_player_set_bar_scale_f(u8* p, s32 idx, f32 f) {
    YI__SEQUENCE__SetScaleY(p + idx * 412 + 6728);  // obj_set_float312_and_flags
    if (idx == 9) func_00138c68(p + 11236, -(s32)(f * 100.0f), 0);
}
}

// ==== from src/anon/batch_w1792.cpp
namespace src30 {
extern s8 dk_gauge_drive_circle_scale_guard asm("dk_gauge_drive_circle_scale_guard");
extern f32 dk_gauge_drive_circle_scale asm("dk_gauge_drive_circle_scale");
f32 func_0017ce10(f32) asm("func_0017ce10");

u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");void func_0013edd0(u8*, f32) asm("func_0013edd0");
void func_0014b1e0(u8*, s32, s32) asm("func_0014b1e0");

}

// An int constant that sits here in .rodata; no code in this range loads it.
extern "C" const s32 D_0036b29c = 100;

// 155bf0
namespace src30 {
// Sets the Drive gauge circle from drive value `a` (100 is drawn as 200, probably a full ring),
// then calls func_0014b1e0 on it with 50 and 100.
void dk__GAUGE_PLAYER__createDriveCircle(u8* p, s32 a) asm("dk__GAUGE_PLAYER__createDriveCircle");
void dk__GAUGE_PLAYER__createDriveCircle(u8* p, s32 a)
{
    if (dk_gauge_drive_circle_scale_guard == 0) {
        dk_gauge_drive_circle_scale_guard = 1;
        dk_gauge_drive_circle_scale = 0.00401425688f;
    }
    f32 x;
    if (a == 100) x = 200.0f * dk_gauge_drive_circle_scale;
    else x = (f32)a * dk_gauge_drive_circle_scale;
    x = func_0017ce10(x);
    dk_obj2d_is_registered(p + 12896);
    func_0013edd0(p + 12928, x);
    dk_obj2d_is_registered(p + 12896);
    func_0014b1e0(p + 12928, 50, 100);
}
}

// 155cb0
namespace src2 {
// HUD: sets the Drive time circle angle from the time left.
void dk__GAUGE_PLAYER__createDriveTimeCircle(u8* p, s32 a, s32 b) asm("dk__GAUGE_PLAYER__createDriveTimeCircle");
void dk__GAUGE_PLAYER__createDriveTimeCircle(u8* p, s32 a, s32 b)
{
    f32 x = (f32)a * (23.0f / (f32)b * 0.01745329238474369f);
    x = func_0017ce10(x);
    dk_obj2d_is_registered(p + 12896);
    func_0013edd0(p + 12928, x);
    dk_obj2d_is_registered(p + 12896);
    func_0014b1e0(p + 12928, 50, 100);
}
}

// ==== from src/anon/tiny_auto80_solver.cpp
namespace src31 {
extern u8 D_0034a878 asm("D_0034a878");

}

// 155d58
namespace src31 {
// Returns a word from the player gauge's table, indexed by face type and slot (three per
// type).
u32 table_word_indexed_by_3(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("table_word_indexed_by_3");
u32 table_word_indexed_by_3(u32 gaugePlayerArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // table_word_indexed_by_3
    u32 gaugePlayer = gaugePlayerArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = ((DkGaugePlayer*)gaugePlayer)->face_type;
    r15 = (u32)(r5 << 1);
    r15 = (u32)(r15 + r5);
    r15 = (u32)(r15 + r14);
    r14 = (u32)&D_0034a878;
    r15 = (u32)(r15 << 2);    r15 = (u32)(r15 + r14);
    r2 = *(u32*)((u32)r15 + (s32)(0));
    return r2;
}
}

// 155d80
namespace src0 {
// Works out the Drive gauge state for Sora's HUD from the stats sheet: returns the bar
// fill value, using the state code (normal or form).
u32 func_00155d80(u32 a0) asm("func_00155d80");
u32 func_00155d80(u32 gaugePlayerArg) {
    u32 gaugePlayer = gaugePlayerArg;
    u32 sp0;
    u32 sp4;
    u32 result;
    u32 p;
    u32 cur;
    u32 old;
    if (state_code_is_2(gaugePlayer) != 0) {  // state_code_is_2
        sp0 = 0;
        goto L_common;
    }
    if (state_code_is_3(gaugePlayer) == 0) {  // state_code_is_3
        goto L_path2;
    }
    sp0 = 0;

L_common:
    sp4 = 0;
    result = gauge_player_calc_drive_bar_fill(gaugePlayer, (u32)&sp0, (u32)&sp4);
    old = (u32)((DkGaugePlayer*)gaugePlayer)->drive_fill;
    if (old != result) {
        if (old < result) {
            ((DkGaugePlayer*)gaugePlayer)->drive_rose = 1;
        }
        ((DkGaugePlayer*)gaugePlayer)->drive_fill = (u8)result;
        ((DkGaugePlayer*)gaugePlayer)->drive_fill_dirty = 1;
    }
    goto L_end;

L_path2:
    p = (u32)((DkGaugePlayer*)gaugePlayer)->owner;
    if (p == 0) {
        result = 0;
        goto L_end;
    }
    result = (u32)DKG_SHEET((DkGaugeOwner*)p)->drive_count;
    cur = (u32)((DkGaugePlayer*)gaugePlayer)->drive_count;
    if (cur != result) {
        if (cur < result) {
            ((DkGaugePlayer*)gaugePlayer)->drive_rose = 1;
        }
        ((DkGaugePlayer*)gaugePlayer)->drive_count = (u8)result;
        ((DkGaugePlayer*)gaugePlayer)->drive_count_dirty = 1;
    }

L_end:
    return result;
}
}

// 155e30
namespace src10 {
// Returns the Drive gauge counter for the player's current drive form: form 2 and form 3
// use their own tables, others the default table, indexed by the current drive level.
s32 dk__GAUGE_PLAYER__getDriveCounter(u8* p) asm("dk__GAUGE_PLAYER__getDriveCounter");
s32 dk__GAUGE_PLAYER__getDriveCounter(u8* p) {
    DkGaugeOwner* o = ((DkGaugePlayer*)p)->owner;
    if (o != 0) {
        switch (DKG_SHEET(o)->drive_form) {
        case 2:
            func_00155d80_r(p);
            return dk_gauge_drive_counter_form2[func_00155d80_r(p)];
        case 0: case 1: case 4:
            break;
        case 3:
            func_00155d80_r(p);
            return dk_gauge_drive_counter_form3[func_00155d80_r(p)];
        }
    }
    func_00155d80_r(p);
    return dk_gauge_drive_counter_default[func_00155d80_r(p)];
}
}

// 155ee8
namespace src10 {
// Returns the animation number for the "drive in" HUD effect for Sora's current Drive
// form.
s32 dk__GAUGE_PLAYER__getDriveInSqNum(u8* p) asm("dk__GAUGE_PLAYER__getDriveInSqNum");
s32 dk__GAUGE_PLAYER__getDriveInSqNum(u8* p) {
    DkGaugeOwner* o = ((DkGaugePlayer*)p)->owner;
    if (!o) goto def;
    switch (DKG_SHEET(o)->drive_form) {
    case 4: return 18;
    case 0: case 1:
    def:
        return 21;
    case 2: return 50;
    case 3: return 140;
    }
    return 21;
}
}

// ==== from src/anon/batch_w1766.cpp
namespace src32 {
s32 YS__SHEET__is_mpdrive(void*) asm("YS__SHEET__is_mpdrive");

}

// 155f40
namespace src32 {
// Returns the looping sequence number for the Drive gauge: 0x13 for form 4, 0x33 for
// form 2, 0x8d for form 3, 0x1a when the player is in MP drive (forms 0/1), else 0x17.
s32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8* p) asm("dk__GAUGE_PLAYER__getDriveLoopSqNum");
s32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8* p) {
    DkGaugeOwner* q = ((DkGaugePlayer*)p)->owner;
    s32 r;
    if (q) {
        switch (DKG_SHEET(q)->drive_form) {
        case 4: r = 0x13; break;
        default:
        case 0: case 1:
            if (YS__SHEET__is_mpdrive((void*)q->sheet)) { r = 0x1a; break; }
            goto none;
        case 2: r = 0x33; break;
        case 3: r = 0x8d; break;
        }
    } else {
    none:
        r = 0x17;
    }
    return r;
}
}

// 155fc0
namespace src10 {
// Returns the HUD panel sequence number for the current drive form: 49 for form 2, 139 for form 3
// (probably Valor and Wisdom), else 25.
s32 gauge_player_get_panel_sq_num(u8* p) asm("gauge_player_get_panel_sq_num");
s32 gauge_player_get_panel_sq_num(u8* p) {
    DkGaugeOwner* o = ((DkGaugePlayer*)p)->owner;
    if (o) {
        switch (DKG_SHEET(o)->drive_form) {
        case 2: return 49;
        case 3: return 139;
        case 0: case 1: case 4: break;
        }
    }
    return 25;
}
}

// 156010
namespace src6 {
// Returns 1 when the player gauge owner's status sheet is in drive mode 0 (no drive
// form).
u32 gauge_player_sheet_mode_is_zero(u32 a0) asm("gauge_player_sheet_mode_is_zero");
u32 gauge_player_sheet_mode_is_zero(u32 gaugePlayer) {
    u32 gaugeOwner = (u32)((DkGaugePlayer*)gaugePlayer)->owner;
    u32 result = 0u;
    if (gaugeOwner != 0u) {
        YsSheet* p = (YsSheet*)((DkGaugeOwner*)gaugeOwner)->sheet;
        u32 drive_form = (u32)p->drive_form;
        result = (u32)(drive_form < 1u);
    }
    return result;
}
}

// 156030
namespace src6 {
// Returns 1 if Sora is in Drive form 4, else 0.
u32 gauge_player_sheet_mode_is_4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("gauge_player_sheet_mode_is_4");
u32 gauge_player_sheet_mode_is_4(u32 gaugePlayerArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 gaugePlayer = gaugePlayerArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)((DkGaugePlayer*)gaugePlayer)->owner;
    r2 = 0u;
    if (r14 != 0u) {
        r14 = ((DkGaugeOwner*)r14)->sheet;
        r15 = (u32)((YsSheet*)r14)->drive_form;
        r15 = (u32)(r15 ^ 0x0004u);
        r2 = ((u32)r15 < 0x00000001u);
    }
    return r2;
}
}

// 156058
namespace src6 {
// Returns 1 if Sora is in Drive form 2, else 0.
u32 state_code_is_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("state_code_is_2");
u32 state_code_is_2(u32 gaugePlayerArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // state_code_is_2
    u32 gaugePlayer = gaugePlayerArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)((DkGaugePlayer*)gaugePlayer)->owner;
    r2 = 0u;
    if (r14 != 0u) {
        r14 = ((DkGaugeOwner*)r14)->sheet;
        r15 = (u32)((YsSheet*)r14)->drive_form;
        r15 = (u32)(r15 ^ 0x0002u);
        r2 = ((u32)r15 < 0x00000001u);
    }
    return r2;
}
}

// 156080
namespace src6 {
// Returns 1 if Sora is in Drive form 3, else 0.
u32 state_code_is_3(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("state_code_is_3");
u32 state_code_is_3(u32 gaugePlayerArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // state_code_is_3
    u32 gaugePlayer = gaugePlayerArg, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)((DkGaugePlayer*)gaugePlayer)->owner;
    r2 = 0u;
    if (r14 != 0u) {
        r14 = ((DkGaugeOwner*)r14)->sheet;
        r15 = (u32)((YsSheet*)r14)->drive_form;
        r15 = (u32)(r15 ^ 0x0003u);
        r2 = ((u32)r15 < 0x00000001u);
    }
    return r2;
}
}

// ==== from src/anon/batch_w53.cpp
namespace src33 {

}

// 1560a8
namespace src33 {
// Works out the Drive form time bar fill: splits the max drive time into `drive_bars`
// equal bars and returns the index of the current bar; `outA` gets the fill within it
// and `outB` the size of one bar.
u8 gauge_player_calc_drive_bar_fill(u8* o, s32* outA, s32* outB) asm("gauge_player_calc_drive_bar_fill");
u8 gauge_player_calc_drive_bar_fill(u8* o, s32* outA, s32* outB) {
    YsSheet* x = DKG_SHEET(((DkGaugePlayer*)o)->owner);
    u8 n = x->drive_bars;
    s32 per = (s32)(x->drive_time_max / n);
    s32 cur = (s32)x->drive_time;
    *outB = per;
    if (per == 0) {
        *outA = 0;
        return 0;
    }
    s32 q = cur / per;
    if (q == n) {
        *outA = per;
        q--;
    } else {
        *outA = cur % per;
    }
    return q;
}
}

// 156130
namespace src20 {
// Creates the Drive part of the HUD player gauge: the drive gauge bar, the counter icon
// and frame sprites.
void dk__GAUGE_PLAYER__createDrive(W1632Panel* self, u32 tex, u32 img, u32 grp) asm("dk__GAUGE_PLAYER__createDrive");
void dk__GAUGE_PLAYER__createDrive(W1632Panel* self, u32 tex, u32 img, u32 grp) {
    s32 i;
    s32 x, y;
    W1632Sprite2* head;
    W1632Bar* bar;
    dk__GAUGE_ONE__create(head = &self->spr[0], 7000, tex, img, dk__GAUGE_PLAYER__getDriveInSqNum(self), 0, grp);
    bar = &self->bar;
    func_0013dfb8(bar, 7000, grp);
    dk__GAUGE_ONE__create(&self->spr[1], 7000, tex, img, gauge_player_get_panel_sq_num(self), 5000, grp);
    dk__GAUGE_ONE__create(&self->spr[2], 7000, tex, img, dk__GAUGE_PLAYER__getDriveCounter(self), 0, grp);
    dk__Sprite__create(&self->icon, 7010, tex, img, 20, grp);
    dk_obj2d_is_registered(bar);
    func_0014b200(&bar->r, 6000);
    for (i = 0; i < 3; i++) {
        W1632_link2(&self->spr[i], &self->frame);
        func_001395e8(&self->spr[i]);
        func_00139610(&self->spr[i]);
    }
    W1632_link2(&self->spr[1], head);
    W1632_link2(&self->spr[2], head);
    dk_obj2d_is_registered(bar);
    bar->owner = head;
    W1632_link(&self->icon, head);
    func_00139598(&self->icon);
    x = func_0023aa18(&self->spr[0].seq);
    y = func_0023aa38(&self->spr[0].seq);
    func_00138c68(&self->spr[2], x, y);
    head->f392 = dk__GAUGE_PLAYER__getDriveLoopSqNum(self);
    if (gauge_player_sheet_mode_is_4(self)) {
        func_00138c10(head, 18);
        head->f392 = dk__GAUGE_PLAYER__getDriveLoopSqNum(self);
    }
    func_00156408(self);
}
}

// 156408
namespace src0 {
// Shows or hides parts of Sora's HUD gauge depending on the stats sheet mode (normal,
// form or limit).
void func_00156408(u32 a0) asm("func_00156408");
void func_00156408(u32 gaugePlayer) {
    u32 cursor = gaugePlayer;
    s32 index;

    if (gauge_player_sheet_mode_is_zero(cursor) != 0) {
        index = 12;
        cursor = cursor + 11648;
        do {
            func_00139598(cursor);
            index = index + 1;
            if (index < 15) {
                cursor = cursor + 412;
            } else {
                break;
            }
        } while (1);
        return;
    }

    if (gauge_player_sheet_mode_is_4(cursor) == 0) {
        goto L_after_56030;
    }
    cursor = cursor + 12060;
    {
        index = 13;
        do {
            func_00139598(cursor);
            index = index + 1;
            if (index < 15) {
                cursor = cursor + 412;
            } else {
                break;
            }
        } while (1);
        return;
    }

L_after_56030:
    cursor = cursor + 12060;
    index = 1;
    do {
        func_001395a8(cursor);
        index = index - 1;
        if (index >= 0) {
            cursor = cursor + 412;
        } else {
            break;
        }
    } while (1);
}
}

// 1564b0
namespace src0 {
// Creates the player gauge overlay sprite (layer 7005, sequence 27), parents it to the
// gauge frame, then hides it. Returns the hide result.
u32 gauge_player_create_overlay_sprite(u32 a0, u32 a1, u32 a2, u32 a3) asm("gauge_player_create_overlay_sprite");
u32 gauge_player_create_overlay_sprite(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 sprite = a0 + 1324;
    u32 s17 = a0;

    dk__Sprite__create(sprite, 7005, a1, a2, 27, a3);
    ((DkSprite*)sprite)->parent = (void*)(s17 + 6704);
    dk__Obj2D__DoubleSuicideOn(sprite);

    if (((DkSprite*)sprite)->parent != 0) {
        ((DkSprite*)sprite)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(sprite);
        if (((DkSprite*)sprite)->parent_seq != 0) {
            dk_sprite_set_parent(sprite, 0);
        }
    }

    return gauge_player_hide_overlay_sprite(s17);
}
}

// 156540
namespace src0 {
// Restarts the gauge overlay sprite (hides it, then sets animation 27). Returns the drive-in
// sequence number, or func_001395a8 on the sprite when that number is 21.
u32 gauge_player_show_overlay_sprite(u32 a0) asm("gauge_player_show_overlay_sprite");
u32 gauge_player_show_overlay_sprite(u32 a0) {
    u32 s0 = a0;
    u32 s1;
    gauge_player_hide_overlay_sprite(s0);
    s1 = s0 + 1324;
    func_00138c10(s1, 27);
    u32 driveInSqNum = dk__GAUGE_PLAYER__getDriveInSqNum(s0);  // state_dispatch_0_4
    if (driveInSqNum == 21) {
        return func_001395a8(s1);
    }
    return driveInSqNum;
}
}

// 1565a8
namespace src22 {
u32 gauge_player_hide_overlay_sprite(u32 a0, u32 a1, u32 a2, u32 a3) asm("gauge_player_hide_overlay_sprite");
u32 gauge_player_hide_overlay_sprite(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk_Obj2D_localHide(((u32)(a0) + 1324u), a1, a2, a3);
}
}

// ==== from src/anon/batch_w1633.cpp
namespace src34 {

struct W1633Sprite {
    u8 pad0[0x188];
    s32 id;             // 0x188
    W1633Sprite* parent;// 0x18c
    s32 flag;           // 0x190
    u8 pad1[8];
};

struct W1633Gauge {
    u8 pad0[0x20];
    u8 barA[0x120];     // 0x20
    u8 barB[0x100];     // 0x140
    W1633Sprite* parent;// 0x240
    u8 pad1[0xc];
};


struct W1633Owner { u8 pad[0x48c]; W1633Owner2* sub; };

struct W1633Hud {
    u8 pad0[0x18];
    u32 f18;                    // 0x18
    u8 pad1[0x34 - 0x1c];
    W1633Owner* owner;          // 0x34
    u8 pad2[8];
    W1633Sprite header;         // 0x40
    u8 pad3[0x1a30 - 0x1dc];
    W1633Sprite spr[12];        // 0x1a30
    u8 pad4[0x33b0 - 0x2d80];
    W1633Gauge gauge[4];        // 0x33b0
    u8 pad5[0x3cf0 - 0x3cf0];
    s32 f3cf0;                  // 0x3cf0
    s8 b3cf4, b3cf5, b3cf6, b3cf7, b3cf8, b3cf9, b3cfa, b3cfb;
};
void dk__CIRCLE_MASK__create(W1633Gauge*, u32, u32, u32) asm("dk__CIRCLE_MASK__create");
void dk__GAUGE_ONE__create(W1633Sprite*, u32, u32, u32, u32, u32, u32) asm("dk__GAUGE_ONE__create");
void dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_0014b200(void*, u32) asm("func_0014b200");
void func_00139598(void*) asm("func_00139598");

}

// 1565c0
namespace src34 {
// Creates the HP part of the HUD player gauge: the circle mask and the HP gauge bar
// sprites.
void dk__GAUGE_PLAYER__createHP(W1633Hud* self, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_PLAYER__createHP");
void dk__GAUGE_PLAYER__createHP(W1633Hud* self, u32 a1, u32 a2, u32 a3) {
    dk__CIRCLE_MASK__create(&self->gauge[1], 7000, 1, a3);
    dk__GAUGE_ONE__create(&self->spr[1], 7000, a1, a2, 121, 100, a3);
    dk__CIRCLE_MASK__create(&self->gauge[2], 7000, 1, a3);
    dk__GAUGE_ONE__create(&self->spr[2], 7000, a1, a2, 121, 500, a3);
    dk__CIRCLE_MASK__create(&self->gauge[3], 7000, 1, a3);
    dk__GAUGE_ONE__create(&self->spr[3], 7000, a1, a2, 128, 1000, a3);
    dk__GAUGE_ONE__create(&self->spr[4], 7000, a1, a2, 124, 0, a3);
    dk__GAUGE_ONE__create(&self->spr[5], 7000, a1, a2, 127, 0, a3);
    dk__GAUGE_ONE__create(&self->spr[6], 7000, a1, a2, 129, 0, a3);
    dk__GAUGE_ONE__create(&self->spr[7], 7000, a1, a2, 123, 0, a3);
    dk_obj2d_is_registered(&self->gauge[1]);
    func_0014b200(self->gauge[1].barA, 200);
    func_0014b200(self->gauge[1].barB, 200);
    dk_obj2d_is_registered(&self->gauge[2]);
    func_0014b200(self->gauge[2].barA, 600);
    func_0014b200(self->gauge[2].barB, 600);
    dk_obj2d_is_registered(&self->gauge[3]);
    func_0014b200(self->gauge[3].barA, 2000);
    func_0014b200(self->gauge[3].barB, 2000);
    if (self->owner != 0 && (self->owner->sub->flags & 2)) {
        func_00139598(&self->gauge[0]);
        func_00139598(&self->gauge[1]);
        func_00139598(&self->spr[1]);
        func_00139598(&self->gauge[2]);
        func_00139598(&self->spr[2]);
        func_00139598(&self->gauge[3]);
        func_00139598(&self->spr[3]);
        func_00139598(&self->spr[4]);
        func_00139598(&self->spr[5]);
        func_00139598(&self->spr[6]);
        func_00139598(&self->spr[7]);
    }
}
}

// 156880
namespace src10 {
// Creates the four MP gauge parts of Sora's HUD and hides them when the owner's sheet
// flag says MP is not shown.
void dk__GAUGE_PLAYER__createMP(u8* p, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_PLAYER__createMP");
void dk__GAUGE_PLAYER__createMP(u8* p, u32 a1, u32 a2, u32 a3)
{
    dk__GAUGE_ONE__create(p + 10000, 7000, a1, a2, 116, 0, a3);
    dk__GAUGE_ONE__create(p + 10412, 7000, a1, a2, 119, 0, a3);
    dk__GAUGE_ONE__create(p + 10824, 7000, a1, a2, 115, 0, a3);
    dk__GAUGE_ONE__create(p + 11236, 7000, a1, a2, 120, 0, a3);
    DkGaugeOwner* o = ((DkGaugePlayer*)p)->owner;
    if (o && (DKG_SHEET(o)->flags & 4)) {
        func_00139598(p + 10000);
        func_00139598(p + 10412);
        func_00139598(p + 10824);
        func_00139598(p + 11236);
    }
}
}

// ==== from src/anon/perm_001569d8.cpp
namespace src35 {



typedef struct W1633Gauge W1633Gauge;

typedef struct W1633Hud W1633Hud;

typedef struct W1633Owner W1633Owner;

typedef struct W1633Owner2 W1633Owner2;

typedef struct W1633Sprite W1633Sprite;

typedef struct W1633Sprite W1633Sprite;

struct W1633Sprite
{
  u8 pad0[0x188];
  s32 id;
  W1633Sprite *parent;
  s32 flag;
  u8 pad1[8];
};

typedef struct W1633Gauge W1633Gauge;

struct W1633Gauge
{
  u8 pad0[0x20];
  u8 barA[0x120];
  u8 barB[0x100];
  W1633Sprite *parent;
  u8 pad1[0xc];
};

typedef struct W1633Owner2 W1633Owner2;


typedef struct W1633Owner W1633Owner;

struct W1633Owner
{
  u8 pad[0x48c];
  W1633Owner2 *sub;
};

typedef struct W1633Hud W1633Hud;

struct W1633Hud
{
  u8 pad0[0x18];
  u32 f18;
  u8 pad1[0x34 - 0x1c];
  W1633Owner *owner;
  u8 pad2[8];
  W1633Sprite header;
  u8 pad3[0x1a30 - 0x1dc];
  W1633Sprite spr[12];
  u8 pad4[0x33b0 - 0x2d80];
  W1633Gauge gauge[4];
  u8 pad5[0x3cf0 - 0x3cf0];
  s32 f3cf0;
  s8 b3cf4;
  s8 b3cf5;
  s8 b3cf6;
  s8 b3cf7;
  s8 b3cf8;
  s8 b3cf9;
  s8 b3cfa;
  s8 b3cfb;
};
void func_00158138(W1633Hud *, W1633Owner *, u32, u32) asm("func_00158138");
u32 func_0013a7e8(u32) asm("func_0013a7e8");
u32 func_0013d7e0(void) asm("func_0013d7e0");
u32 func_00158290(W1633Hud *) asm("func_00158290");
unsigned char dk__GAUGE_ONE__create(W1633Sprite *, u32, u32, u32, u32, u32, u32) asm("dk__GAUGE_ONE__create");
void dk__CIRCLE_MASK__create(W1633Gauge *, u32, u32, u32) asm("dk__CIRCLE_MASK__create");
void dk_obj2d_is_registered(void *) asm("dk_obj2d_is_registered");
void func_0014b200(void *, u32) asm("func_0014b200");
void func_001581f8(W1633Hud *) asm("func_001581f8");
void dk__GAUGE_PLAYER__createHP(W1633Hud *, u32, u32, u32) asm("dk__GAUGE_PLAYER__createHP");
void dk__FACE__create(W1633Sprite *, u32, u32, W1633Owner *, u32, u32) asm("dk__FACE__create");
void dk__GAUGE_PLAYER__createMP(W1633Hud *, u32, u32, u32) asm("dk__GAUGE_PLAYER__createMP");
void dk__GAUGE_PLAYER__createDrive(W1633Hud *, u32, u32, u32) asm("dk__GAUGE_PLAYER__createDrive");
void gauge_player_create_overlay_sprite(W1633Hud *, u32, u32, u32) asm("gauge_player_create_overlay_sprite");
void func_001582a8(W1633Hud *) asm("func_001582a8");
s32 table_word_indexed_by_3(W1633Hud *, u32) asm("table_word_indexed_by_3");
void dk__Obj2D__DoubleSuicideOn(W1633Sprite *) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(W1633Sprite *, u32) asm("dk_sprite_set_parent");
void func_001395e8(W1633Sprite *) asm("func_001395e8");
void func_00139610(W1633Sprite *) asm("func_00139610");

inline static void W1633_setParent(W1633Sprite *obj, W1633Sprite *parent)
{
  obj->parent = parent;
  dk__Obj2D__DoubleSuicideOn(obj);
  if (obj->parent != 0)
  {
    obj->flag = 0;
    dk__Obj2D__DoubleSuicideOn(obj);
    if (obj->flag != 0)
    {
      dk_sprite_set_parent(obj, 0);
    }
  }
}
}

// 1569d8
namespace src35 {
// Builds Sora's HUD gauge: creates the HP circle, the HP and MP bars, the face icon and
// their masks and sprites, and links them to the owner.
void dk__GAUGE_PLAYER__create(W1633Hud *self, W1633Owner *owner) asm("dk__GAUGE_PLAYER__create");
void dk__GAUGE_PLAYER__create(W1633Hud *self, W1633Owner *owner)
{
  u32 a;
  u32 b;
  u32 c;
  s32 j;
  W1633Sprite *top = &self->spr[0];
  W1633Sprite *sub;
  W1633Gauge *g;
  func_00158138(self, owner, 0, 0);
  a = func_0013a7e8(1);
  b = func_0013d7e0();
  c = func_00158290(self);
  self->b3cf6 = 0;
  self->b3cf4 = -1;
  self->b3cf5 = -1;
  self->b3cf7 = 0;
  self->b3cf8 = 0;
  self->b3cf9 = 0;
  self->f3cf0 = 0;
  self->b3cfa = 0;
  self->b3cfb = 0;
  dk__GAUGE_ONE__create(top, 7000, a, b, 136, 0, c);
  dk__CIRCLE_MASK__create(&self->gauge[0], 7000, 0, c);
  dk_obj2d_is_registered(&self->gauge[0]);
  func_0014b200(self->gauge[0].barA, 0);
  func_0014b200(self->gauge[0].barB, 0);
  func_001581f8(self);
  dk__GAUGE_PLAYER__createHP(self, a, b, c);
  dk__FACE__create(&self->header, 7000, 0, self->owner, self->f18, c);
  dk__GAUGE_PLAYER__createMP(self, a, b, c);
  for (s32 i = 0; i < 12; i++)
  {
    W1633_setParent(&self->spr[i], top);
    func_001395e8(&self->spr[i]);
    func_00139610(&self->spr[i]);
  }

  for (j = 0; j < 4; j++)
  {
    g = &self->gauge[j];
    dk_obj2d_is_registered(g);
    g->parent = top;
  }

  W1633_setParent(&self->header, top);
  sub = &self->spr[8];
  W1633_setParent(&self->spr[9], sub);
  W1633_setParent(&self->spr[10], sub);
  W1633_setParent(&self->spr[11], sub);
  W1633_setParent(top, 0);
  top->id = table_word_indexed_by_3(self, 0);
  sub->id = 117;
  dk__GAUGE_PLAYER__createDrive(self, a, b, c);
  gauge_player_create_overlay_sprite(self, a, b, c);
  func_001582a8(self);
}
}

// ==== from src/anon/batch_w94.cpp
namespace src36 {
u32 func_00158290(u8*) asm("func_00158290");
u32 func_0013a7e8(s32) asm("func_0013a7e8");
u32 func_0013d7e0(void) asm("func_0013d7e0");
u32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8*) asm("dk__GAUGE_PLAYER__getDriveLoopSqNum");
u32 gauge_player_get_panel_sq_num(u8*) asm("gauge_player_get_panel_sq_num");
void func_00138c10(u8*, u32) asm("func_00138c10");
s32 dk__Obj2D__checkDoubleCreate(u8*) asm("dk__Obj2D__checkDoubleCreate");
void dk__Sprite__create(u8*, s32, u32, u32, s32, u32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u8*, s32) asm("dk_sprite_set_parent");

}

// 156d20
namespace src36 {
// Returns the player HP gauge to normal after a form or summon: restores the drive loop
// and panel animations and, when needed, creates the drive face sprite again.
void dk__GAUGE_PLAYER__returnNormal(u8* p) asm("dk__GAUGE_PLAYER__returnNormal");
void dk__GAUGE_PLAYER__returnNormal(u8* p) {
    u8* q = p + 11648;
    u32 a = func_00158290(p);
    u32 b = func_0013a7e8(1);
    u32 c = func_0013d7e0();
    func_00138c10(q, dk__GAUGE_PLAYER__getDriveLoopSqNum(p));
    func_00138c10(p + 12060, gauge_player_get_panel_sq_num(p));
    ((DkGaugePlayer*)p)->drive_count_dirty = 1;
    if (((DkGaugePlayer*)p)->field_3cfb == 1) {
        u8* e = p + dk__Obj2D__checkDoubleCreate(p + 4180) * 408 + 4180;
        dk__Sprite__create(e, 7000, b, c, 53, a);
        ((DkSprite*)e)->parent = q;
        dk__Obj2D__DoubleSuicideOn(e);
        if (((DkSprite*)e)->parent) {
            ((DkSprite*)e)->parent_seq = 0;
            dk__Obj2D__DoubleSuicideOn(e);
            if (((DkSprite*)e)->parent_seq) dk_sprite_set_parent(e, 0);
        }
    }
}
}

// ==== from src/anon/batch_w318.cpp
namespace src37 {


s32 func_0013dda0(int) asm("func_0013dda0");
s32 func_00158290(void*) asm("func_00158290");
s32 func_0013a7e8(int) asm("func_0013a7e8");
s32 func_0013d7e0(void) asm("func_0013d7e0");
int gauge_player_sheet_mode_is_4(void*) asm("gauge_player_sheet_mode_is_4");
s32 dk__GAUGE_PLAYER__getDriveLoopSqNum(void*) asm("dk__GAUGE_PLAYER__getDriveLoopSqNum");
s32 dk__GAUGE_PLAYER__getDriveInSqNum(void*) asm("dk__GAUGE_PLAYER__getDriveInSqNum");
s32 gauge_player_get_panel_sq_num(void*) asm("gauge_player_get_panel_sq_num");
int dk__Obj2D__checkDoubleCreate(void*) asm("dk__Obj2D__checkDoubleCreate");
void dk__Sprite__create(void*, int, s32, s32, int, s32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(void*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(void*, int) asm("dk_sprite_set_parent");
int func_001396c0(void*) asm("func_001396c0");
void func_00139570(void*) asm("func_00139570");
int state_code_is_2(void*) asm("state_code_is_2");
int state_code_is_3(void*) asm("state_code_is_3");
void func_00138c10(void*, s32) asm("func_00138c10");
void dk__GAUGE_PLAYER__returnNormal(void*) asm("dk__GAUGE_PLAYER__returnNormal");
void func_00156408(void*) asm("func_00156408");
void func_001581f8(void*) asm("func_001581f8");
void dk__FACE__reload(void*, s32, s32) asm("dk__FACE__reload");
void dk__GAUGE_PLAYER__setCure(void*) asm("dk__GAUGE_PLAYER__setCure");

}

// 156e48
namespace src37 {
// Reloads Sora's HUD gauge parts after a change (such as a Drive form): recreates the
// sprites and sequences for the current mode.
void dk__GAUGE_PLAYER__reload(u8* p) asm("dk__GAUGE_PLAYER__reload");
void dk__GAUGE_PLAYER__reload(u8* p) {
    DkSprite* t;
    s32 a = func_0013dda0(0);
    s32 b = func_00158290(p);
    s32 c = func_0013a7e8(1);
    s32 d = func_0013d7e0();
    DkSprite* k;
    if (gauge_player_sheet_mode_is_4(p)) goto out;
    k = (DkSprite*)(p + 11648);
    {
    s32 anim = k->anim;
    if (anim == dk__GAUGE_PLAYER__getDriveLoopSqNum(p)) goto out;
    }
    {
    s32 v2 = k->anim;
    if (v2 == dk__GAUGE_PLAYER__getDriveInSqNum(p)) goto out;
    }
    {
        if (((DkGaugePlayer*)p)->field_3cfb == 1) {
            int i = dk__Obj2D__checkDoubleCreate(p + 3364);
            void* q = p + 6704;
            t = &((DkSprite*)(p + 3364))[i];
            dk__Sprite__create(t, 7000, c, d, 130, b);
            t->parent = q;
            dk__Obj2D__DoubleSuicideOn(t);
            if (t->parent) {
                t->parent_seq = 0;
                dk__Obj2D__DoubleSuicideOn(t);
                if (t->parent_seq) dk_sprite_set_parent(t, 0);
            }
            if (func_001396c0(q)) func_00139570(&((DkSprite*)(p + 3364))[i]);
        }
        if (state_code_is_2(p) || state_code_is_3(p)) {  // state_code_is_2
            func_00138c10(k, dk__GAUGE_PLAYER__getDriveLoopSqNum(p));
            func_00138c10(p + 12060, gauge_player_get_panel_sq_num(p));
            ((DkGaugePlayer*)p)->drive_fill_dirty = 1;
        } else {
            dk__GAUGE_PLAYER__returnNormal(p);
        }
    }
out:
    func_00156408(p);
    ((DkGaugePlayer*)p)->owner = (DkGaugeOwner*)a;
    func_001581f8(p);
    dk__FACE__reload(p + 64, a, ((DkGaugePlayer*)p)->face_type);
    if (((DkGaugePlayer*)p)->owner) dk__GAUGE_PLAYER__setCure(p);
}
}

// 157068
namespace src13 {
void GAUGE_PLAYER_update(u8*) asm("_ZN2dk12GAUGE_PLAYER6updateEv");
void GAUGE_PLAYER_update(u8* self) {
    func_00138c10(self + 11648, dk__GAUGE_PLAYER__getDriveLoopSqNum(self));
    func_00156408(self);
}
}

// ==== from src/anon/auto200_999.cpp
namespace src38 {

}

// 1570a0
namespace src38 {
// Returns 1 when Sora has just changed into Drive form 4 (the HUD is not yet in state
// 4), else 0.
u32 gauge_player_mode_entered_4(u8 *a0) asm("gauge_player_mode_entered_4");
u32 gauge_player_mode_entered_4(u8 *gaugePlayer) {
    u32 state = ((DkGaugePlayer *)gaugePlayer)->state;
    u32 result = 0;
    if (state != 4) {
        DkGaugeOwner* gaugeOwner = (DkGaugeOwner*)((DkGaugePlayer *)gaugePlayer)->owner;
        u32 sheet = gaugeOwner->sheet;
        if (((YsSheet *)sheet)->drive_form == 4) {
            return 1;
        }
        result = 0;
    }
    return result;
}
}

// 1570d0
namespace src6 {
// Returns 1 when Sora has just left Drive form 4 (the HUD is still in state 4), else 0.
u32 gauge_player_mode_left_4(u8* a0) asm("gauge_player_mode_left_4");
u32 gauge_player_mode_left_4(u8* gaugePlayer) {
    u32 state = ((DkGaugePlayer*)gaugePlayer)->state;
    u32 result = 0;
    if (state == 4) {
        DkGaugeOwner* gaugeOwner = (DkGaugeOwner*)((DkGaugePlayer*)gaugePlayer)->owner;
        u32 sheet = gaugeOwner->sheet;
        if (((YsSheet*)sheet)->drive_form != state) {
            return 1;
        }
        result = 0;
    }
    return result;
}
}

// 157100
namespace src6 {
// Returns 1 when Sora has just changed into Drive form 3 (the HUD is not yet in state
// 3), else 0.
u32 gauge_player_mode_entered_3(u8* a0) asm("gauge_player_mode_entered_3");
u32 gauge_player_mode_entered_3(u8* gaugePlayer) {
    u32 state = ((DkGaugePlayer*)gaugePlayer)->state;
    u32 result = 0;
    if (state != 3) {
        DkGaugeOwner* gaugeOwner = (DkGaugeOwner*)((DkGaugePlayer*)gaugePlayer)->owner;
        u32 sheet = gaugeOwner->sheet;
        if (((YsSheet*)sheet)->drive_form == 3) {
            return 1;
        }
        result = 0;
    }
    return result;
}
}

// 157130
namespace src6 {
// Returns 1 when Sora has just left Drive form 3 (the HUD is still in state 3), else 0.
u32 gauge_player_mode_left_3(u8* a0) asm("gauge_player_mode_left_3");
u32 gauge_player_mode_left_3(u8* gaugePlayer) {
    u32 state = ((DkGaugePlayer*)gaugePlayer)->state;
    u32 result = 0;
    if (state == 3) {
        DkGaugeOwner* gaugeOwner = (DkGaugeOwner*)((DkGaugePlayer*)gaugePlayer)->owner;
        u32 sheet = gaugeOwner->sheet;
        if (((YsSheet*)sheet)->drive_form != state) {
            return 1;
        }
        result = 0;
    }
    return result;
}
}

// ==== from src/anon/batch_w59.cpp
namespace src39 {
u8* func_0017df58(u32) asm("func_0017df58");
void dk__GAUGE_PLAYER__checkSummonFaceTask(u32) asm("dk__GAUGE_PLAYER__checkSummonFaceTask");
void TASK__kill(u8*) asm("TASK__kill");

}

// 157160
namespace src39 {
// Waits until the player is in a summon and then sets the summon face on the gauge.
void gauge_player_summon_face_task(u8* p) asm("gauge_player_summon_face_task");
void gauge_player_summon_face_task(u8* p) {
    u8* o = func_0017df58(0);
    if (o && (((DkGaugeOwner*)o)->flags_588 & 0x400000)) {
        dk__GAUGE_PLAYER__checkSummonFaceTask(((DkGaugeTask*)p)->gauge);
        TASK__kill(p);
    }
}
}

// ==== from src/anon/batch_w92.cpp
namespace src40 {


struct R157 { u32 f0; void* f4; };
R157* func_00102c18(s32, u32, void (*)(void*)) asm("func_00102c18");
void gauge_player_summon_face_task(void*) asm("gauge_player_summon_face_task");
s32 gauge_player_sheet_mode_is_4(u8*) asm("gauge_player_sheet_mode_is_4");
u32 func_00158290(u8*) asm("func_00158290");
u32 func_0013a7e8(s32) asm("func_0013a7e8");
u32 func_0013d7e0(void) asm("func_0013d7e0");
s32 dk__Obj2D__checkDoubleCreate(u8*) asm("dk__Obj2D__checkDoubleCreate");
void dk__Sprite__create(DkSprite*, s32, u32, u32, s32, u32) asm("dk__Sprite__create");
void dk__Obj2D__DoubleSuicideOn(DkSprite*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(DkSprite*, s32) asm("dk_sprite_set_parent");
u32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8*) asm("dk__GAUGE_PLAYER__getDriveLoopSqNum");
u32 gauge_player_get_panel_sq_num(u8*) asm("gauge_player_get_panel_sq_num");
void func_00138c10(void*, s32) asm("func_00138c10");

}

// 1571c0
namespace src40 {
// Summon start on the player gauge: starts the summon face task, and unless the gauge is
// in mode 4 creates the summon icon sprite (sequence 130) under the gauge frame and
// switches the Drive gauge to its loop and panel sequences.
void dk__GAUGE_PLAYER__summonStart(u8* p) asm("dk__GAUGE_PLAYER__summonStart");
void dk__GAUGE_PLAYER__summonStart(u8* p) {
    func_00102c18(1, 0x19258, gauge_player_summon_face_task)->f4 = p;
    if (gauge_player_sheet_mode_is_4(p)) return;
    u32 c = func_00158290(p);
    u32 a = func_0013a7e8(1);
    u32 b = func_0013d7e0();
    DkSprite* q = (DkSprite*)(p + 3364) + dk__Obj2D__checkDoubleCreate(p + 3364);
    dk__Sprite__create(q, 7000, a, b, 130, c);
    q->parent = p + 6704;
    dk__Obj2D__DoubleSuicideOn(q);
    if (q->parent) {
        q->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(q);
        if (q->parent_seq) dk_sprite_set_parent(q, 0);
    }
    func_00138c10(p + 11648, dk__GAUGE_PLAYER__getDriveLoopSqNum(p));
    func_00138c10(p + 12060, gauge_player_get_panel_sq_num(p));
    ((DkGaugePlayer*)p)->drive_fill_dirty = 1;
}
}

// ==== from src/anon/batch_w117.cpp
namespace src41 {
void dk__Obj2D__DoubleSuicideOn(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk_sprite_set_parent(u8*, s32) asm("dk_sprite_set_parent");
void func_00139660(u8*) asm("func_00139660");
void func_00139688(u8*) asm("func_00139688");
u32 func_00158290(u8*) asm("func_00158290");
u32 func_0013a7e8(s32) asm("func_0013a7e8");
u32 func_0013d7e0(void) asm("func_0013d7e0");
s32 dk__Obj2D__checkDoubleCreate(u8*) asm("dk__Obj2D__checkDoubleCreate");
void dk__Sprite__create(u8*, s32, u32, u32, u32, u32) asm("dk__Sprite__create");
void dk__FACE__createSummon(u8*, s32, s32, s32, s32, u32) asm("dk__FACE__createSummon");
u32 func_0017df58(s32) asm("func_0017df58");
s32 YS__OBJ__get_face(u32, s32*, s32*) asm("YS__OBJ__get_face");

static inline void settle(u8* m) {
    dk__Obj2D__DoubleSuicideOn(m);
    if (((DkSprite*)m)->parent) {
        ((DkSprite*)m)->parent_seq = 0;
        dk__Obj2D__DoubleSuicideOn(m);
        if (((DkSprite*)m)->parent_seq) dk_sprite_set_parent(m, 0);
    }
}
void wt_001572e8(u8* p, u32 a, u32 b, u32) asm("_Z31dk__GAUGE_PLAYER__setSummonFacejjjj");
}

// 1572e8
namespace src41 {
// Creates the summon gauge face on the HUD: sprite, face and sequence number.
void wt_001572e8(u8* p, u32 a, u32 b, u32) asm("_Z31dk__GAUGE_PLAYER__setSummonFacejjjj");
void wt_001572e8(u8* p, u32 a, u32 b, u32) {
    u32 h = func_00158290(p);
    u32 x = func_0013a7e8(1);
    u32 y = func_0013d7e0();
    s32 i = dk__Obj2D__checkDoubleCreate(p + 1732);
    u8* m = p + i * 408 + 1732;
    dk__Sprite__create(m, 7000, x, y, a, h);
    ((DkSprite*)m)->sq_num = b;
    ((DkSprite*)m)->parent = p + 6704;
    settle(m);
    s32 s0, s4;
    s4 = 0;
    s0 = 0;
    if (YS__OBJ__get_face(func_0017df58(0), &s0, &s4)) {
        s32 j = dk__Obj2D__checkDoubleCreate(p + 5008);
        u8* n = p + j * 848 + 5008;
        dk__FACE__createSummon(n, 13000, s4, s0, 3, h);
        ((DkSprite*)n)->parent = p + i * 408 + 1732;
        settle(n);
        u8* q = p + j * 848 + 5008;
        func_00139660(q);
        func_00139688(q);
    }
}
}

// 1574a0
namespace src6 {
// Summon gauge face: sets the summon face on the player gauge the first time it is asked.
void dk__GAUGE_PLAYER__checkSummonFaceTask(u32 a0) asm("dk__GAUGE_PLAYER__checkSummonFaceTask");
void dk__GAUGE_PLAYER__checkSummonFaceTask(u32 gaugePlayer) {
    if (((DkGaugePlayer*)gaugePlayer)->summon_face_set != 1u) {
        ((DkGaugePlayer*)gaugePlayer)->summon_face_set = (u8)1u;
        dk__GAUGE_PLAYER__setSummonFace(gaugePlayer, 154u, 155u);
        return;
    }
}
}

// 1574d8
namespace src22 {
u32 dk__GAUGE_PLAYER__resetSummonFace(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__GAUGE_PLAYER__resetSummonFace");
u32 dk__GAUGE_PLAYER__resetSummonFace(u32 gaugePlayer, u32 a1, u32 a2, u32 a3) {
    ((DkGaugePlayer*)gaugePlayer)->summon_face_set = (u8)(0x00000000u);
    return dk__GAUGE_PLAYER__setSummonFace(gaugePlayer, 0x0000009cu, 0xffffffffu, a3);
}
}

// ==== from src/anon/batch_w79.cpp
namespace src42 {
void dk__GAUGE_PLAYER__checkHPold(u32) asm("dk__GAUGE_PLAYER__checkHPold");
void func_00138c10(u32, u32) asm("func_00138c10");
u32 table_word_indexed_by_3(u32, s32) asm("table_word_indexed_by_3");
void dk__FACE__setFaceType_2(u32, s32, u32) asm("dk__FACE__setFaceType_2");
s32 func_001581a8(u32) asm("func_001581a8");
s32 func_002ba358(void) asm("func_002ba358");
void sound_se_alert_play_on(void) asm("sound_se_alert_play_on");

}

// 1574f8
namespace src42 {
// Plays the HP damage animation on the player gauge, with sequences picked by face type.
void dk__GAUGE_PLAYER__setDamage(u32 a, u32 b, u32, u32) asm("_Z27dk__GAUGE_PLAYER__setDamagejjjj");
void dk__GAUGE_PLAYER__setDamage(u32 a, u32 b, u32, u32) {
    u32 o;
    dk__GAUGE_PLAYER__checkHPold(a);
    o = a + 6704;
    func_00138c10(o, b);
    ((DkSprite*)o)->sq_num = table_word_indexed_by_3(a, 0);
    func_00138c10(a + 7116, table_word_indexed_by_3(a, 1));
    func_00138c10(a + 8352, table_word_indexed_by_3(a, 2));
    dk__FACE__setFaceType_2(a + 64, 1, ((DkGaugePlayer*)a)->face_type);
    if (func_001581a8(a) != 0 && func_002ba358() == 0) sound_se_alert_play_on();
}
}

// 1575c0
namespace src27 {
// Sora HUD heal: sets the shown HP to the current HP, plays the heal animations and the
// face, and stops the warning sound if healed.
void dk__GAUGE_PLAYER__setCure(u8* p) asm("_Z25dk__GAUGE_PLAYER__setCurejjjj");
void dk__GAUGE_PLAYER__setCure(u8* p) {
    u32 v = DKG_SHEET(((DkGaugeParty*)p)->owner)->hp;
    u8 c = ((DkGaugePlayer*)p)->field_3cfb;
    ((DkGaugeParty*)p)->last_hp = v;
    ((DkGaugeParty*)p)->disp_hp = v;
    if (c == 0) ((DkGaugePlayer*)p)->field_3cfb = 1;
    else func_00138c10((u32)(p + 6704), table_word_indexed_by_3((u32)p, 0));
    func_00138c10((u32)(p + 7116), table_word_indexed_by_3((u32)p, 1));
    func_00138c10((u32)(p + 8352), table_word_indexed_by_3((u32)p, 2));
    func_00154408((u32)(p + 64), ((DkGaugePlayer*)p)->face_type);
    if (func_001581d0((u32)p) && func_002ba358()) func_002ba390();
}
}

