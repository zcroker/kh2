/*
 * System overview: Config menu and other camp menu screens.
 * What it does in the game: the Config screen of the camp menu (camera auto/invert, right stick
 * camera, vibration, summon effect, command menu style, navigation mode) and the HECO and HEFT
 * menu screens (Olympus Coliseum, world code "he"; selectors, scores and "new" marks).
 * Main classes: Tz::Config (Init, SetCameraAuto, SetCameraHRev/VRev, SetRightStickCamera,
 * SetVibration, SetSummonEffect/GetSummonEffect, SetCommandKH2, SetNaviMode), Tz::HECO and
 * Tz::HEFT (Init, Setup, Control, CtrlTop, CtrlSel, Draw, UpdateScore, Exit), Tz::MenuSound
 * (menu sound effects and pause), Tz::SmHelpMsg, Tz::SubMenu.
 * Connections: Tz menu helpers (Select, MenuCursor, MenuUtil, Layout, Munny), YI::VIBRATION,
 * YI::LAYOUT, YI::IMAGE_CACHE. The Config values are read by summon.cpp and field2dd.cpp.
 */
// Linked unit 0x00242478-0x00246f80 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_0023f5b8_mcard.hpp"
#include "unit_00242478_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/munny.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/config.hpp"
#include "../tozawa/sub_menu.hpp"
#include "../tozawa/smenu_he.hpp"
#include "../tozawa/smenu_heco.hpp"
// SOUND functions the MenuSound methods call (once misnamed as MenuSound members).
u32 SOUND__createSe() asm("SOUND__createSe");
u32 SOUND__isPlaySe(...) asm("SOUND__isPlaySe");
void SOUND__destroySe(...) asm("SOUND__destroySe");
u32 SOUND__popState10() asm("SOUND__popState10");

// 00242478 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00242478 {
u32 getSaveRam(u32, u32, u32, u32) asm("_Z10getSaveRamv");
/*TARGET 00242478*/
u32 Tz__Munny__Set(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14Tz__Munny__Setjjjj");
u32 Tz__Munny__Set(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = getSaveRam(r4, r5, r6, r7);
    ((McSaveBuf*)r2)->munny = r16;
    return r2;
}
}  // namespace n00242478

// 002424a0 (was src/tozawa/munny.cpp)
namespace Tz { // method 002424a0
u32 getSaveRam() asm("_Z10getSaveRamv");
/*TARGET 002424a0*/
u32 Munny::Get() {
    u32 p = getSaveRam();
    return ((McSaveBuf*)p)->munny;
}
}  // Tz

// 002424c0 (was src/anon/batch_w16.cpp)
namespace n002424c0 {
u8* func_001058e8(void) asm("func_001058e8");
/*TARGET 002424c0*/
// Whether adding a to the counter stays within 999999.
u32 Tz__Munny__CanAdd(u32 a) asm("Tz__Munny__CanAdd");
// Whether adding a to the counter stays within 999999.
u32 Tz__Munny__CanAdd(u32 a) {
    return ((McSaveBuf*)func_001058e8())->munny + a <= 999999;
}
}  // namespace n002424c0

// 00242500 (was src/anon/batch_w43.cpp)
namespace n00242500 {
s32 Tz__Munny__CanAdd(u32) asm("Tz__Munny__CanAdd");
u8* func_001058e8(void) asm("func_001058e8");
// Adds munny to the player, capped at 999999, and returns the new amount.
/*TARGET 00242500*/
u32 Munny_Add(u32 n) asm("_ZN2Tz5Munny3AddEj");
u32 Munny_Add(u32 n) {
    if (Tz__Munny__CanAdd(n)) ((McSaveBuf*)func_001058e8())->munny += n;
    else ((McSaveBuf*)func_001058e8())->munny = 999999;
    return ((McSaveBuf*)func_001058e8())->munny;
}
}  // namespace n00242500

// 00242560 (was src/anon/tiny_auto80_solver.cpp)
namespace n00242560 {
u32 func_001058e8(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_001058e8jjjjjjjj");
// crc_byte_update
u32 Tz__Munny__isEnough(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z19Tz__Munny__isEnoughjjjjjjjj");
/*TARGET 00242560*/
u32 Tz__Munny__isEnough(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z19Tz__Munny__isEnoughjjjjjjjj");
u32 Tz__Munny__isEnough(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((McSaveBuf*)r2)->munny;
    return !((u32)r2 < (u32)r16);
}
}  // namespace n00242560

// 00242590 (was src/anon/tiny_auto80_solver.cpp)
namespace n00242590 {
u8* func_001058e8(void) asm("func_001058e8");
s32 Tz__Munny__isEnough(u32) asm("_Z19Tz__Munny__isEnoughjjjjjjjj");
// Takes munny from the player and returns the new amount.
/*TARGET 00242590*/
u32 Tz__Munny__Sub(u32 n) asm("_Z14Tz__Munny__Subjjjjjjjj");
u32 Tz__Munny__Sub(u32 n) {
    Tz__Munny__isEnough(n);
    ((McSaveBuf*)func_001058e8())->munny -= n;
    return ((McSaveBuf*)func_001058e8())->munny;
}
}  // namespace n00242590

// 002425d0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002425d0 {
extern u16 menu_sound_common_se asm("menu_sound_common_se");
extern u8  menu_sound_common_se_sets asm("menu_sound_common_se_sets");
// Copies the six common menu sound effect ids for menu sound set `a0`.
/*TARGET 002425d0*/
void Tz__MenuSound__SetCommonSE(u32 a0) asm("_Z26Tz__MenuSound__SetCommonSEj");
void Tz__MenuSound__SetCommonSE(u32 a0) {
    a0 = a0 * 12;
    u16* t6 = &menu_sound_common_se;
    s32 t5 = 5;
    u16* t7 = (u16*)((u8*)&menu_sound_common_se_sets + a0);
    do {
        u16 v = *t7;
        t5 -= 1;
        *t6 = v;
        t7 += 1;
        t6 += 1;
    } while (t5 >= 0);
}
}  // namespace n002425d0

// 00242618 (was src/tozawa/menu_sound.cpp)
namespace Tz { // method 00242618
extern void SOUND_systemSePlay(s32, s32) asm("_ZN5SOUND12systemSePlayEii");
// Plays a menu sound effect when asked and returns its id.
/*TARGET 00242618*/
u32 MenuSound::PlaySE(s32 se, bool play) {
    u32 s0 = (u32)play & 0xFFu;
    u32 seId = GetSeId(se);
    if (s0 != 0u) {
        SOUND_systemSePlay((s32)seId, 0);
    }
    return seId;
}
}  // Tz

// 00242660 (was src/tozawa/menu_sound.cpp)
namespace Tz { // method 00242660
extern void SOUND_systemSePlay(s32, s32) asm("_ZN5SOUND12systemSePlayEii");
/*TARGET 00242660*/
void MenuSound::PlaySEDirect(s32 se) { SOUND_systemSePlay(se, 0); }
}  // Tz

// 00242678 (was src/tozawa/menu_sound.cpp)
namespace Tz { // method 00242678
extern u32 menu_sound_bg_se asm("menu_sound_bg_se");
/*TARGET 00242678*/
void MenuSound::PlayBgSE(s32) { menu_sound_bg_se = SOUND__createSe(); }
}  // Tz

// 002426a0 (was src/tozawa/menu_sound.cpp)
namespace Tz { // method 002426a0
extern u32 menu_sound_bg_se asm("menu_sound_bg_se");
// Stops a menu background sound: `which` 0 means the stored one; destroys it if playing
// and clears the stored id.
/*TARGET 002426a0*/
void MenuSound::StopBgSE(u32 which) {
    u32 s16 = which;
    u32 v0;
    if (s16 == 0) {
        s16 = menu_sound_bg_se;
        if (s16 == 0) {
            goto clear;
        }
    }
    v0 = SOUND__isPlaySe(s16);
    if (v0 != 0) {
        SOUND__destroySe(s16, 0);
    }
clear:
    menu_sound_bg_se = 0;
}
}  // Tz

// 00242708 (was src/anon/auto200_999.cpp)
namespace Tz { // method 00242708
extern s16 menu_sound_common_se asm("menu_sound_common_se");
extern s16 menu_sound_se_id_table asm("menu_sound_se_id_table");
// Returns the sound effect id of a menu sound, mapping the first six through a table.
/*TARGET 00242708*/
u32 MenuSound::GetSeId(s32 se) {
    if (se < 6) se = (&menu_sound_common_se)[se];
    s16* t = &menu_sound_se_id_table;
    return t[se - 6];
}
}  // Tz

// 00242740 (was src/anon/batch_w1589_g.cpp)
namespace n00242740 {
s32 func_00197920(void) asm("func_00197920");
void SOUND__pushState10(s32) asm("SOUND__pushState10");
s32 func_002ef7b8(void) asm("func_002ef7b8");
void Tz__MenuSound__SetPauseImpl(void) asm("Tz__MenuSound__SetPauseImpl");
// Pauses the menu sound state; a negative argument picks the state from the current
// mode.
/*TARGET 00242740*/
void Tz__MenuSound__SetPause(s32 a) asm("Tz__MenuSound__SetPause");
void Tz__MenuSound__SetPause(s32 a)
{
    if (a < 0) {
        a = func_00197920() ? 1 : 2;
    }
    SOUND__pushState10(a);
    if (func_002ef7b8()) Tz__MenuSound__SetPauseImpl();
}
}  // namespace n00242740

// 00242790 (was src/tozawa/menu_sound.cpp)
namespace Tz { // method 00242790
// Resets the pause sound state when the pause was active and pops the saved sound state.
/*TARGET 00242790*/
u32 MenuSound::ResetPause() {
    u32 r2 = isPauseActive();
    if (r2 != 0u) {
        r2 = ResetPauseImpl();
    }
    return SOUND__popState10();
}
}  // Tz

// 002427c0 (was src/tozawa/menu_sound.cpp)
namespace Tz { // method 002427c0
extern void SOUND_seVoicePcmStop(void) asm("_ZN5SOUND14seVoicePcmStopEv");
/*TARGET 002427c0*/
void MenuSound::AllStop() { SOUND_seVoicePcmStop(); }
}  // Tz

// 002427d8 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002427d8 {
u32 func_00242708(u32, u32, u32, u32) asm("_Z13func_00242708jjjj");
/*TARGET 002427d8*/
u32 Tz__MenuSound__is_current_se(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28Tz__MenuSound__is_current_sejjjj");
extern s16 menu_sound_current_se asm("menu_sound_current_se");
// Returns 1 when sound `a1` is the menu sound currently playing.
u32 Tz__MenuSound__is_current_se(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r16;
    r16 = r4;
    r4 = (u32)(s32)menu_sound_current_se;
    u32 (*fp_call4_00242708)(u32, u32, u32, u32) = func_00242708;
    r2 = fp_call4_00242708(r4, r5, r6, r7);
    r16 = (u32)(r16 ^ r2);
    r16 = ((u32)r16 < 0x00000001u);
    r2 = r16;
    return r2;
}
}  // namespace n002427d8

// 00242810 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00242810 {
u32 func_00242708(u32, u32, u32, u32) asm("_Z13func_00242708jjjj");
/*TARGET 00242810*/
u32 menusound_is_cur_se_id(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22menusound_is_cur_se_idjjjj");
extern s16 menu_sound_current_cursor_se asm("menu_sound_current_cursor_se");
// Returns 1 when `a0` equals func_00242708 applied to the current menu cursor sound (a1-a3 passed
// on).
u32 menusound_is_cur_se_id(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r16;
    r16 = r4;
    r4 = (u32)(s32)menu_sound_current_cursor_se;
    u32 (*fp_call4_00242708)(u32, u32, u32, u32) = func_00242708;
    r2 = fp_call4_00242708(r4, r5, r6, r7);
    r16 = (u32)(r16 ^ r2);
    r16 = ((u32)r16 < 0x00000001u);
    r2 = r16;
    return r2;
}
}  // namespace n00242810

// 00242848 (was src/tozawa/menu_sound.cpp)
namespace Tz { // method 00242848
/*TARGET 00242848*/
extern s16 menu_sound_beep_se asm("menu_sound_beep_se");
// Returns 1 when the given sound id is the menu beep sound.
u32 MenuSound::isBeep(s32 which) {
    u32 result = (u32)which;
    u32 r4 = (u32)(s32)menu_sound_beep_se;
    u32 seId = GetSeId(r4);
    result = (u32)(result ^ seId);
    result = ((u32)result < 0x00000001u);
    return result;
}
}  // Tz

// 00242880 (was src/anon/batch_w50.cpp)
namespace n00242880 {
struct Flags { u16 a; u16 b; u32 f0 : 1; u32 f1 : 2; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1; u32 f9 : 2; };
u8* func_001058e8(void) asm("func_001058e8");
void memset(void*, s32, s32) asm("memset");
extern u8 config_flags[] asm("config_flags");
// Resets the config options in the save data to their defaults and clears the config
// flags.
/*TARGET 00242880*/
void Tz__Config__Init(void) asm("Tz__Config__Init");
void Tz__Config__Init(void) {
    Flags* p = (Flags*)&((McSaveBuf*)func_001058e8())->config;
    p->a = 0;
    p->b = 0;
    p->f0 = 1;
    p->f1 = 1;
    p->f3 = 1;
    p->f4 = 0;
    p->f5 = 0;
    p->f6 = 0;
    p->f7 = 0;
    p->f8 = 0;
    p->f9 = 2;
    memset(config_flags, 0, 4);
}
}  // namespace n00242880

// 00242908 (was src/anon/batch_w1528.cpp)
namespace n00242908 {
s32 func_00242a00() asm("func_00242a00");
void YI__VIBRATION__Enable() asm("YI__VIBRATION__Enable");
void YI__VIBRATION__Disable() asm("YI__VIBRATION__Disable");
s32 config_get_sound_mode() asm("config_get_sound_mode");
void ssl_set_output_mode(s32) asm("ssl_set_output_mode");
/*TARGET 00242908*/
// 0x00288f60: definition moved into src/anon/unit_00288b00.cpp

void config_apply_vibration_sound() asm("config_apply_vibration_sound");
// 0x00288f60: definition moved into src/anon/unit_00288b00.cpp

void config_apply_vibration_sound() {
    if (func_00242a00()) YI__VIBRATION__Enable(); else YI__VIBRATION__Disable();
    s32 a;
    switch (config_get_sound_mode()) {
    case 0: a = 0; break;
    case 2: a = 2; break;
    case 1:
    default: a = 1; break;
    }
    ssl_set_output_mode(a);
}
}  // namespace n00242908

// 00242980 (was src/anon/batch_w20.cpp)
namespace n00242980 {
u8* func_001058e8(void) asm("func_001058e8");
// The pair is read as 16-bit bitfields: plain s16 loads get hoisted above the first store.
struct Pair16 { s32 x : 16; s32 y : 16; };
// Reads the screen offset (x, y) from the config save data.
/*TARGET 00242980*/
void config_get_screen_offset(s32* a, s32* b) asm("config_get_screen_offset");
void config_get_screen_offset(s32* a, s32* b) {
    Pair16* v = (Pair16*)&((McSaveBuf*)func_001058e8())->config;
    *a = v->x;
    *b = v->y;
}
}  // namespace n00242980

// 002429c0 (was src/anon/batch_w17.cpp)
namespace n002429c0 {
u8* func_001058e8(void) asm("func_001058e8");
struct Pair16 { s16 a, b; };
// Stores the screen offset (x, y) in the config save data.
/*TARGET 002429c0*/
void config_set_screen_offset(s32 a, s32 b) asm("config_set_screen_offset");
void config_set_screen_offset(s32 a, s32 b) {
    Pair16* s = (Pair16*)&((McSaveBuf*)func_001058e8())->config;
    s->a = a;
    s->b = b;
}
}  // namespace n002429c0

// 00242a00 (was src/tozawa/config.cpp)
namespace Tz { // method 00242a00
u32 getSaveRam() asm("_Z10getSaveRamv");
// Returns 1 when the vibration option is on (bit 0 of the config flags).
/*TARGET 00242a00*/
u32 Config::isVibration() {
    u32 saveRam = getSaveRam();
    saveRam = ((McSaveBuf*)saveRam)->config.flags;
    saveRam = (u32)(saveRam & 0x0001u);
    return saveRam;
}
}  // Tz

// 00242a28 (was src/anon/batch_w21.cpp)
namespace n00242a28 {
u8* func_001058e8(void) asm("func_001058e8");
struct Flags { u32 a; u32 on : 1; };
/*TARGET 00242a28*/
void Tz__Config__SetVibration(u8 on) asm("Tz__Config__SetVibration");
void Tz__Config__SetVibration(u8 on) {
    Flags* f = (Flags*)&((McSaveBuf*)func_001058e8())->config;
    f->on = on != 0;
}
}  // namespace n00242a28

// 00242a68 (was src/anon/tiny_jal_wrappers.cpp)
namespace n00242a68 {
u32 func_001058e8(u32, u32, u32, u32) asm("_Z13func_001058e8jjjj");
// Returns the sound mode setting from the config.
/*TARGET 00242a68*/
u32 config_get_sound_mode(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21config_get_sound_modejjjj");
u32 config_get_sound_mode(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_001058e8(r4, r5, r6, r7);
    r2 = ((McSaveBuf*)r2)->config.flags;
    r2 = (u32)(r2 >> 1);
    r2 = (u32)(r2 & 0x0003u);
    return r2;
}
}  // namespace n00242a68

// 00242a90 (was src/anon/batch_w24.cpp)
namespace n00242a90 {
// 0022cf18: moved to src/sasa/event_layout.cpp (linked unit)

struct Bits { u32 b0 : 1; u32 m : 2; u32 rest : 29; };
struct Blk { u32 _0; Bits f; };
u8* func_001058e8(void) asm("func_001058e8");
// Stores the sound mode option (stereo, mono or other) in the config save data.
/*TARGET 00242a90*/
void config_set_sound_mode(s32 a) asm("config_set_sound_mode");
void config_set_sound_mode(s32 a) {
    Blk* b = (Blk*)&((McSaveBuf*)func_001058e8())->config;
    s32 m = 0;
    if (a) m = a == 2 ? 2 : 1;
    b->f.m = m;
}
}  // namespace n00242a90

// 00242ae8 (was src/tozawa/config.cpp)
namespace Tz { // method 00242ae8
u32 getSaveRam() asm("_Z10getSaveRamv");
// Returns 1 when the navigation option is on (bit 3 of the config flags).
/*TARGET 00242ae8*/
u32 Config::isNaviOn() {
    u32 saveRam = getSaveRam();
    saveRam = ((McSaveBuf*)saveRam)->config.flags;
    saveRam = (u32)((s32)saveRam >> 3);
    saveRam = (u32)(saveRam & 0x0001u);
    return saveRam;
}
}  // Tz

// 00242b10 (was src/anon/batch_w208.cpp)
namespace n00242b10 {
struct S242 { u32 w0; u32 :3; u32 f:1; };
S242* func_001058e8(void) asm("func_001058e8");
/*TARGET 00242b10*/
void Tz__Config__SetNaviMode(u8 a) asm("Tz__Config__SetNaviMode");
void Tz__Config__SetNaviMode(u8 a) {
    S242* p = (S242*)&((McSaveBuf*)func_001058e8())->config;
    p->f = a != 0;
}
}  // namespace n00242b10

// 00242b58 (was src/tozawa/config.cpp)
namespace Tz { // method 00242b58
u32 getSaveRam() asm("_Z10getSaveRamv");
// Returns whether the camera is set to auto in the config.
/*TARGET 00242b58*/
u32 Config::isCameraAuto() {
    u32 saveRam = getSaveRam();
    saveRam = ((McSaveBuf*)saveRam)->config.flags;
    saveRam = (u32)((s32)saveRam >> 4);
    saveRam = (u32)(saveRam ^ 0x0001u);
    saveRam = (u32)(saveRam & 0x0001u);
    return saveRam;
}
}  // Tz

// 00242b88 (was src/anon/batch_w209.cpp)
namespace n00242b88 {
// --- 00242b88
extern u8* func_001058e8(void) asm("func_001058e8");
// Stores the automatic camera option (bit 4 of the config flags, set when off).
/*TARGET 00242b88*/
void Tz__Config__SetCameraAuto(u8 a) asm("Tz__Config__SetCameraAuto");
void Tz__Config__SetCameraAuto(u8 a) {
    McConfig* p = &((McSaveBuf*)func_001058e8())->config;
    u32 v = a == 0;
    p->flags = (p->flags & ~0x10u) | (v << 4);
}
}  // namespace n00242b88

// 00242bd0 (was src/tozawa/config.cpp)
namespace Tz { // method 00242bd0
u32 getSaveRam() asm("_Z10getSaveRamv");
// Returns 1 when the right stick camera option is on (bit 5 of the config flags clear).
/*TARGET 00242bd0*/
u32 Config::isRightStickCamera() {
    u32 saveRam = getSaveRam();
    saveRam = ((McSaveBuf*)saveRam)->config.flags;
    saveRam = (u32)((s32)saveRam >> 5);
    saveRam = (u32)(saveRam ^ 0x0001u);
    saveRam = (u32)(saveRam & 0x0001u);
    return saveRam;
}
}  // Tz

// 00242c00 (was src/anon/batch_w40.cpp)
namespace n00242c00 {
u8* func_001058e8(void) asm("func_001058e8");
s32 func_00242bd0(void) asm("func_00242bd0");
s32 func_00242b58(void) asm("func_00242b58");
void Tz__Config__SetCameraAuto(u32) asm("Tz__Config__SetCameraAuto");
struct F242 { u32 lo : 5; u32 b5 : 1; u32 rest : 26; };
// Stores the right stick camera option (bit 5 set when off); turns the automatic camera on when
// func_00242bd0 and func_00242b58 both return 0 (probably both manual camera options off).
/*TARGET 00242c00*/
void Tz__Config__SetRightStickCamera(u8 a) asm("Tz__Config__SetRightStickCamera");
void Tz__Config__SetRightStickCamera(u8 a) {
    McConfig* v = &((McSaveBuf*)func_001058e8())->config;
    ((F242*)&v->flags)->b5 = a == 0;
    if (!func_00242bd0() && !func_00242b58()) Tz__Config__SetCameraAuto(1);
}
}  // namespace n00242c00

// 00242c70 (was src/tozawa/config.cpp)
namespace Tz { // method 00242c70
u32 getSaveRam() asm("_Z10getSaveRamv");
// Returns whether the command style config is set to the KH2 style.
/*TARGET 00242c70*/
u32 Config::isCommandKH2() {
    u32 saveRam = getSaveRam();
    saveRam = ((McSaveBuf*)saveRam)->config.flags;
    saveRam = (u32)((s32)saveRam >> 6);
    saveRam = (u32)(saveRam ^ 0x0001u);
    saveRam = (u32)(saveRam & 0x0001u);
    return saveRam;
}
}  // Tz

// 00242ca0 (was src/anon/batch_w33.cpp)
namespace n00242ca0 {
struct Bits242 { u32 pad; u32 lo : 6; u32 off : 1; };
void* func_001058e8(void) asm("func_001058e8");
/*TARGET 00242ca0*/
void Tz__Config__SetCommandKH2(u8 on) asm("Tz__Config__SetCommandKH2");
void Tz__Config__SetCommandKH2(u8 on) {
    Bits242* b = (Bits242*)&((McSaveBuf*)func_001058e8())->config;
    b->off = on == 0;
}
}  // namespace n00242ca0

// 00242ce8 (was src/anon/tiny_jal_wrappers.cpp)
namespace n00242ce8 {
u32 func_001058e8(u32, u32, u32, u32) asm("_Z13func_001058e8jjjj");
// Returns whether the horizontal camera is set to inverted in the config.
/*TARGET 00242ce8*/
u32 Tz__Config__isCameraHRev(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24Tz__Config__isCameraHRevjjjj");
u32 Tz__Config__isCameraHRev(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_001058e8(r4, r5, r6, r7);
    r2 = ((McSaveBuf*)r2)->config.flags;
    r2 = (u32)((s32)r2 >> 7);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}
}  // namespace n00242ce8

// 00242d10 (was src/anon/batch_w34.cpp)
namespace n00242d10 {
u8* func_001058e8(void) asm("func_001058e8");
struct BitWord {
    u32 lo : 7;
    u32 flag : 1;
    u32 hi : 24;
};
/*TARGET 00242d10*/
void Tz__Config__SetCameraHRev(u8 on) asm("Tz__Config__SetCameraHRev");
void Tz__Config__SetCameraHRev(u8 on) {
    McConfig* p = &((McSaveBuf*)func_001058e8())->config;
    ((BitWord*)&p->flags)->flag = on != 0;
}
}  // namespace n00242d10

// 00242d58 (was src/anon/tiny_jal_wrappers.cpp)
namespace n00242d58 {
u32 func_001058e8(u32, u32, u32, u32) asm("_Z13func_001058e8jjjj");
// Returns whether the vertical camera is set to inverted in the config.
/*TARGET 00242d58*/
u32 Tz__Config__isCameraVRev(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24Tz__Config__isCameraVRevjjjj");
u32 Tz__Config__isCameraVRev(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_001058e8(r4, r5, r6, r7);
    r2 = ((McSaveBuf*)r2)->config.flags;
    r2 = (u32)((s32)r2 >> 8);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}
}  // namespace n00242d58

// 00242d80 (was src/anon/batch_w35.cpp)
namespace n00242d80 {
struct BF242 { u32 lo : 8; u32 f : 1; u32 hi : 23; };
struct X242 { u32 a; BF242 b; };
u8* func_001058e8(void) asm("func_001058e8");
/*TARGET 00242d80*/
void Tz__Config__SetCameraVRev(u8 f) asm("Tz__Config__SetCameraVRev");
void Tz__Config__SetCameraVRev(u8 f) {
    X242* x = (X242*)&((McSaveBuf*)func_001058e8())->config;
    x->b.f = f != 0;
}
}  // namespace n00242d80

// 00242dc8 (was src/anon/tiny_jal_wrappers.cpp)
namespace n00242dc8 {
u32 func_001058e8(u32, u32, u32, u32) asm("_Z13func_001058e8jjjj");
// Returns the summon effect setting from the config.
/*TARGET 00242dc8*/
u32 Tz__Config__GetSummonEffect(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27Tz__Config__GetSummonEffectjjjj");
u32 Tz__Config__GetSummonEffect(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_001058e8(r4, r5, r6, r7);
    r2 = ((McSaveBuf*)r2)->config.flags;
    r2 = (u32)(r2 >> 9);
    r2 = (u32)(r2 & 0x0003u);
    return r2;
}
}  // namespace n00242dc8

// 00242df0 (was src/anon/batch_w25.cpp)
namespace n00242df0 {
// Sets a 2-bit mode field (bits 9-10).
u8* func_001058e8(void) asm("func_001058e8");
// Stores the summon effect option (off, on or partial) into bits 9-10 of the config flags.
/*TARGET 00242df0*/
void Tz__Config__SetSummonEffect(s32 m) asm("Tz__Config__SetSummonEffect");
void Tz__Config__SetSummonEffect(s32 m) {
    McConfig* v = &((McSaveBuf*)func_001058e8())->config;
    s32 x;
    if (m == 0) x = 0;
    else x = m == 2 ? 2 : 1;
    v->flags = (v->flags & ~0x600) | (x << 9);
}
}  // namespace n00242df0

// 00242e48 (was src/anon/tiny_more.cpp)
namespace n00242e48 {
extern u32 config_flags asm("config_flags");
/*TARGET 00242e48*/
u32 get_voice_language_flag(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z23get_voice_language_flagjjjj");
u32 get_voice_language_flag(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; u32 v = config_flags; return v & 0x1u; }
}  // namespace n00242e48

// 00242e58 (was unwritten gap: Config bit setters)
namespace n00242e58 {
extern u32 config_flags asm("config_flags");
void func_00242e58(bool b) asm("func_00242e58");
void func_00242e58(bool b) { config_flags = (config_flags & ~1) | (b != 0); }
void func_00242e80(bool b) asm("func_00242e80");
void func_00242e80(bool b) { u32 t = b != 0; config_flags = (config_flags & ~2) | (t << 1); }
}  // namespace n00242e58

// 00242ea8 (was src/tozawa/config.cpp)
namespace Tz { // method 00242ea8
extern u32 config_flags asm("config_flags");
// Returns 1 when the event viewer option bit is set.
/*TARGET 00242ea8*/
u32 Config::isEventViewer() {
    u32 v = config_flags;
    v = (u32)((s32)v >> 1);
    return v & 0x1u;
}
}  // Tz

// 00242ec0 (was unwritten gap: Config bit setter)
namespace n00242ec0 {
extern u32 config_flags asm("config_flags");
void func_00242ec0(bool b) asm("func_00242ec0");
void func_00242ec0(bool b) { u32 t = b != 0; config_flags = (config_flags & ~4) | (t << 2); }
}  // namespace n00242ec0

// 00242ee8 (was src/tozawa/config.cpp)
namespace Tz { // method 00242ee8
extern u32 config_flags asm("config_flags");
// Returns 1 when the "all chapters" option bit is set.
/*TARGET 00242ee8*/
u32 Config::isChapterAll() {
    u32 v = config_flags;
    v = (u32)((s32)v >> 2);
    return v & 0x1u;
}
}  // Tz

// 00242f00 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct Alloc;
struct Holder;
struct AV;
struct AO;
struct AH;
struct DV;
struct DO;
struct Ent36;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct Alloc { void* (**vt)(Alloc*, u32, void*); };
struct Holder { u8 pad[0x14]; Alloc* al; };
struct AV { void* a; void (*free)(void*, void*); };
struct AO { AV* vt; };
struct AH { u8 pad[20]; AO* a; };
struct DV { void* a[4]; void (*del)(void*); };
struct DO { DV* vt; };
struct Ent36
{
  u8 pad0[8];
  u8 name[8];
  s8 f10;
  u8 pad11;
  u16 f12;
  u8 pad14[16];
};

namespace n00242f00 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// 001815d0: moved to src/yasui/libys/progress.cpp

// --------------------
extern s32 submenu_current_id asm("submenu_current_id");
extern s32 submenu_id_table[] asm("submenu_id_table");
void Tz__MenuCommon__SetOneInter(s32) asm("Tz__MenuCommon__SetOneInter");
void Tz__MenuSound__SetPause(s32) asm("Tz__MenuSound__SetPause");
void Tz__MenuBase__Init(s32, s32, s32) asm("Tz__MenuBase__Init");
s32 func_00103570() asm("func_00103570");
void Tz__MenuCursor__Init(s32, s32) asm("Tz__MenuCursor__Init");
void Tz__MenuSound__SetCommonSE(s32) asm("Tz__MenuSound__SetCommonSE");
void Tz__SubMenu__InitPriority() asm("Tz__SubMenu__InitPriority");
struct VT242f00 { void* a; void (*b)(); };
VT242f00* submenu_find_entry_by_id(s32) asm("submenu_find_entry_by_id");
// Sub menu start: sets up input, sound, the cursor and priorities, picks the default
// entry and calls its init function.
/*TARGET 00242f00*/
void Tz__SubMenu__Init(s32 n) asm("Tz__SubMenu__Init");
void Tz__SubMenu__Init(s32 n) {
    Tz__MenuCommon__SetOneInter(n);
    Tz__MenuSound__SetPause(-1);
    Tz__MenuBase__Init(n, 2, 0);
    Tz__MenuCursor__Init(func_00103570(), 2);
    Tz__MenuSound__SetCommonSE(2);
    Tz__SubMenu__InitPriority();
    if (submenu_current_id < 0) submenu_current_id = submenu_id_table[n];
    submenu_find_entry_by_id(n)->b();
}
}  // namespace n00242f00

// 00242fa0 (was src/anon/tiny_wrappers_imp.cpp)
namespace n00242fa0 {
u32 Tz__MenuCursor__SetPri(u32, u32, u32, u32) asm("_Z22Tz__MenuCursor__SetPrijjjj");
/*TARGET 00242fa0*/
// 0022b948: moved to src/sasa/musical_2d.cpp (linked unit)

// 0022b9b8: moved to src/sasa/musical_2d.cpp (linked unit)

// 0022b9e0: moved to src/sasa/musical_2d.cpp (linked unit)

u32 Tz__SubMenu__InitPriority(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25Tz__SubMenu__InitPriorityjjjj");
// 0022b948: moved to src/sasa/musical_2d.cpp (linked unit)

// 0022b9b8: moved to src/sasa/musical_2d.cpp (linked unit)

// 0022b9e0: moved to src/sasa/musical_2d.cpp (linked unit)

extern u32 tz_menu_priority asm("tz_menu_priority");
// Sets the starting draw priorities of the sub menus.
u32 Tz__SubMenu__InitPriority(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u;
    r14 = (u32)((s32)0u + (30012));
    tz_menu_priority = r14;
    r4 = (u32)((s32)0u + (30026));
    r5 = (u32)((s32)0u + (-1));
    return Tz__MenuCursor__SetPri(r4, r5, r6, r7);
}
}  // namespace n00242fa0

// 00242fc8 (was src/tozawa/sub_menu.cpp)
namespace Tz { // method 00242fc8
u32 submenu_find_entry_by_id(...) asm("submenu_find_entry_by_id");
u32 func_0028ca78(...) asm("func_0028ca78");
u32 layfile_free_data(...) asm("layfile_free_data");
u32 Tz__MenuBase__Exit(...) asm("Tz__MenuBase__Exit");
u32 func_00242790(...) asm("func_00242790");
u32 func_0023d368(...) asm("func_0023d368");
extern s32 submenu_current_id asm("submenu_current_id");
extern u8 lead_data_layfile asm("lead_data_layfile");
// Leaves a camp sub menu: runs its exit handler, frees its layout file and returns to
// the menu base.
/*TARGET 00242fc8*/
u32 SubMenu::Exit(s32) {
    submenu_current_id = -1;
    u32 subMenuEntry = submenu_find_entry_by_id();
    void (*fn)(void) = ((TzSubMenuEntry*)subMenuEntry)->exit;
    fn();
    func_0028ca78();
    layfile_free_data((void*)&lead_data_layfile);
    Tz__MenuBase__Exit();
    func_00242790();
    return func_0023d368();
}
}  // Tz

// 00243020 (was src/anon/batch_w51.cpp)
namespace n00243020 {
extern u8 area_running asm("area_running");
s32 func_00103b38(void) asm("func_00103b38");
u32 func_00103550(void) asm("func_00103550");
s32 MENU__isPauseMenu(u32) asm("MENU__isPauseMenu");
u8* submenu_find_entry_by_id(u32) asm("submenu_find_entry_by_id");
void menu_set_request_id(s16) asm("menu_set_request_id");
void func_00253538(s16) asm("func_00253538");
// Requests a sub menu by id, as a pause menu request when paused or directly otherwise;
// only while an area runs.
/*TARGET 00243020*/
void submenu_request_menu_by_id(u32 a0) asm("submenu_request_menu_by_id");
void submenu_request_menu_by_id(u32 a0) {
    if (!area_running) return;
    if (func_00103b38()) {
        if (MENU__isPauseMenu(func_00103550())) menu_set_request_id(((TzSubMenuEntry*)submenu_find_entry_by_id(a0))->request_id);
    } else {
        func_00253538(((TzSubMenuEntry*)submenu_find_entry_by_id(a0))->request_id);
    }
}
}  // namespace n00243020

// 002430b0 (was src/anon/batch_w1587.cpp)
namespace n002430b0 {
extern s32 submenu_current_id asm("submenu_current_id");
u32 submenu_find_index(s32) asm("submenu_find_index");
void submenu_request_menu_by_id(u32 a0) asm("submenu_request_menu_by_id");
// 0x00293500: definition moved into src/anon/unit_00292e60.cpp

void Tz_SubMenu_Start(s32 a) asm("_ZN2Tz7SubMenu5StartEi");
/*TARGET 002430b0*/
void Tz_SubMenu_Start(s32 a) asm("_ZN2Tz7SubMenu5StartEi");
void Tz_SubMenu_Start(s32 a) {
    submenu_current_id = a;
    submenu_request_menu_by_id(submenu_find_index(a));
}
}  // namespace n002430b0

// 002430d8 (was src/tozawa/sub_menu.cpp)
namespace Tz { // method 002430d8
u32 sprintf(...) asm("sprintf");
u32 func_0023fa90(...) asm("func_0023fa90");
u32 func_0023f900(...) asm("func_0023f900");
extern u32 region_data_language asm("region_data_language");
extern u8 submenu_lead_data_path_fmt asm("submenu_lead_data_path_fmt");
extern u8 lead_data_layfile asm("lead_data_layfile");
// Builds the language file name for a submenu lead data file and loads it.
/*TARGET 002430d8*/
void SubMenu::SetLeadData(const char* a0) {
    u8 spbuf[128];
    ((void (*)(void*, const void*, u32, const char*))(u32)&sprintf)(spbuf, &submenu_lead_data_path_fmt,
                                                                           region_data_language, a0);
    ((void (*)(void*, const void*))(u32)&func_0023fa90)(&lead_data_layfile, spbuf);
    ((void (*)(void*))(u32)&func_0023f900)(&lead_data_layfile);
}
}  // Tz

// 00243130 (was src/anon/tiny_auto80_queue.cpp)
namespace n00243130 {
u32 func_00170950(...) asm("func_00170950");
// Frees a cache buffer when it is set.
/*TARGET 00243130*/
void cache_buff_free_if_nonnull(u32 a0) asm("_Z26cache_buff_free_if_nonnullj");
void cache_buff_free_if_nonnull(u32 a0) {
    if (a0 != 0) {
        func_00170950(a0);
    }
}
}  // namespace n00243130

// 00243150 (was src/anon/batch_w22.cpp)
namespace n00243150 {
// --- 00243150
// Last table entry whose id matches (table ends with a negative id).
struct E243 { s16 id; s16 pad; u32 a, b; };
extern E243 submenu_table[] asm("submenu_table");
// Finds the camp submenu table entry with the given id (the last match if several); returns 0 when
// none matches.
/*TARGET 00243150*/
E243* submenu_find_entry_by_id(s32 id) asm("submenu_find_entry_by_id");
E243* submenu_find_entry_by_id(s32 id) {
    E243* r = 0;
    for (s32 i = 0; submenu_table[i].id >= 0; i++) {
        if (submenu_table[i].id == id) r = &submenu_table[i];
    }
    return r;
}
}  // namespace n00243150

// 00243190 (was src/anon/batch_w7.cpp)
namespace n00243190 {
extern u32 submenu_id_table[11] asm("submenu_id_table");
/*TARGET 00243190*/
// Index of v in an 11-entry table, or 11.
u32 submenu_find_index(u32 v) asm("submenu_find_index");
// Index of v in an 11-entry table, or 11.
u32 submenu_find_index(u32 v) {
    u32 i;
    for (i = 0; i < 11; i++)
        if (submenu_id_table[i] == v) break;
    return i;
}
}  // namespace n00243190

// 002431c0 (was src/anon/tiny.cpp)
namespace n002431c0 {
/*TARGET 002431c0*/
u32 submenu_get_current_id(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22submenu_get_current_idjjjj");
extern u32 submenu_current_id asm("submenu_current_id");
u32 submenu_get_current_id(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return submenu_current_id;
}
}  // namespace n002431c0

// 002431d0 (was src/anon/batch_w44.cpp)
namespace n002431d0 {
u8* func_001058e8(void) asm("func_001058e8");
/*TARGET 002431d0*/
// Bit test in the submenu "new" bit array (save buffer +0x49d8).
s32 Tz__SubMenu__isSetNew(s32 a, s32 b) asm("Tz__SubMenu__isSetNew");
// Bit test in the submenu "new" bit array (save buffer +0x49d8).
s32 Tz__SubMenu__isSetNew(s32 a, s32 b) {
    u8* v = func_001058e8();
    u32 i = a * 8 + b;
    v += (i >> 5) * 4;
    return (((McSaveBuf*)v)->submenu_new[0] & (1 << (i & 31))) != 0;
}
}  // namespace n002431d0

// 00243230 (was src/anon/batch_w45.cpp)
namespace n00243230 {
// list_contains_ptr
u8* func_001058e8(void) asm("func_001058e8");
/*TARGET 00243230*/
// set bit (a0 * 8 + a1) in a bit array
void Tz__SubMenu__SetNew(s32 a0, s32 a1) asm("Tz__SubMenu__SetNew");
// set bit (a0 * 8 + a1) in a bit array
void Tz__SubMenu__SetNew(s32 a0, s32 a1) {
    u32 base = (u32)((McSaveBuf*)func_001058e8())->submenu_new;
    u32 idx = a0 * 8 + a1;
    u32* p = (u32*)((idx >> 5) * 4 + base);
    u32 bit = 1 << (idx & 31);
    u32 v = *p;
    if (!(v & bit)) *p = v | bit;
}
}  // namespace n00243230

// 00243298 (was src/anon/batch_w3723_nsa.cpp)
namespace n00243298 {
extern Holder* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern u8 dk_sprite_message_vtable asm("dk_sprite_message_vtable");
extern u8 dk_obj2d_vtable asm("dk_obj2d_vtable");
extern s32 heft_top_sel asm("heft_top_sel");
extern s32 heft_sel asm("heft_sel");
extern s32 heft_layout asm("heft_layout");
extern s32 D_0035ecf4 asm("D_0035ecf4");
extern s32 heft_item_info_layout asm("heft_item_info_layout");
extern void* D_0035ecfc asm("D_0035ecfc");
extern void* heft_score_msg asm("heft_score_msg");
extern s32 heft_score_buf asm("heft_score_buf");
extern u8* heft_new_marks asm("heft_new_marks");
extern s8 heft_new_mark_bits asm("heft_new_mark_bits");
void func_00287b18(s32, s32) asm("func_00287b18");
s32 Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(s32, s32, s32) asm("select_init_with_tables");
void func_00288f48(s32, s32, s32, s32, s32) asm("func_00288f48");
void Tz__SmHelpMsg__SmHelpMsg(s32) asm("Tz__SmHelpMsg__SmHelpMsg");
s32 func_00103570(void) asm("func_00103570");
s32 func_001063f0(s32, s32) asm("func_001063f0");
void memset(s32, s32, s32) asm("memset");
void func_00239700(void*) asm("func_00239700");
void func_0031a838(void*) asm("func_0031a838");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
s32* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(s32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
void PauseThread_243(void*) asm("_ZN2Tz4HEFT11PauseThreadEP4TASK");
typedef void* (*AF)(s32, u32, void*);
extern s32 D_0032ba14_i asm("menu_allocator");
static inline void* Al(u32 n) { s32 a = D_0032ba14_i; return (*(AF*)*(s32*)a)(a, n, __builtin_return_address(0)); }
extern s32 heft_help_msg asm("heft_help_msg");
extern s8 D_0035ed0c asm("D_0035ed0c");
// Opens the HEFT screen: allocates its list, help message, sprites and texts,
// sets the cursor priority and starts the screen's own thread.
/*TARGET 00243298*/
void Tz__HEFT__Init(void) asm("Tz__HEFT__Init");
void Tz__HEFT__Init(void) {
    s32 v;
    s32& g1 = heft_help_msg;
    func_00287b18(2, 3);
    v = Tz__Select__Alloc(0x38);
    select_init_with_tables(v, 2, 1);
    heft_top_sel = v;
    v = Tz__Select__Alloc(0x38);
    select_init_with_tables(v, 2, 0);
    heft_sel = v;
    func_00288f48(v, 0x40, 0x80, 0, 0);
    heft_layout = 0;
    D_0035ecf4 = 0;
    heft_item_info_layout = 0;
    v = (s32)Al(12);
    Tz__SmHelpMsg__SmHelpMsg(v);
    g1 = v;
    D_0035ed0c = 0;
    {
        // Each object pointer is its own block-local variable and the vtable addresses are written at
        // each use (no shared locals, no register pin): local-alloc then gives the pointer s0 first and
        // the vtable addresses s1/s2, and the loop's hoisted vtable copy is born late, so it gets s5
        // and the hoisted -1 gets s6.
        Alloc* al = dk_obj2d_heap->al;
        u8* o = (u8*)(*al->vt)(al, 436, 0);
        *(void**)o = &dk_sprite_vtable;
        ((DkSpriteMessage*)o)->sprite.flags = 0;
        func_00239700(&((DkSprite*)o)->seq);
        ((DkSpriteMessage*)o)->text = 0;
        *(void**)o = &dk_sprite_message_vtable;
        D_0035ecfc = o;
    }
    {
        Alloc* al = dk_obj2d_heap->al;
        u8* o = (u8*)(*al->vt)(al, 436, 0);
        *(void**)o = &dk_obj2d_vtable;
        func_0031a838(o + 12);
        *(void**)o = &dk_sprite_vtable;
        func_00239700(&((DkSprite*)o)->seq);
        *(void**)o = &dk_sprite_message_vtable;
        ((DkSpriteMessage*)o)->text = 0;
        heft_score_msg = o;
    }
    v = func_001063f0(0x20, func_00103570());
    heft_score_buf = v;
    memset(v, 0, 0x20);
    {
        // Destination address taken before the allocation (as `heft_new_marks = new (...) T[2]` does):
        // its lui/addiu fill sched1 slots after memset, so the a2 load lands between the al and vt
        // loads (t7 reused, no local-alloc fake-lifetime clash) and the two tail stores get t7/t6.
        u8** dst = &heft_new_marks;
        Holder* hh = dk_obj2d_heap;
        Alloc* al = hh->al;
        s32* p = (s32*)(*al->vt)(al, 820, 0);
        u8* base = (u8*)(p + 1);
        u8* q = base;
        s32 i = 1;
        *p = 2;
        do {
            ((DkSprite*)q)->flags = 0;
            *(void**)q = &dk_sprite_vtable;
            i--;
            func_00239700(&((DkSprite*)q)->seq);
            q += 0x198;
        } while (i != -1);
        *dst = base;
        heft_new_mark_bits = 0;
        Tz__MenuCursor__SetPri(30026, -1);
    }
    TASK_MANAGER__create_thread(func_00103eb0()[1], 0, 2000, (void*)PauseThread_243, 0x1000);
}
}  // namespace n00243298

// 00243500 (was unwritten gap: HE globals cleanup, like 0x2450c8)
namespace n00243500 {
extern AH* dk_obj2d_heap asm("dk_obj2d_heap");
struct El2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~El2();
    u8 pad[404];
    static void operator delete[](void* p) { dk_obj2d_heap->a->vt->free(dk_obj2d_heap->a, p); }
};
extern void* heft_top_sel asm("heft_top_sel");
extern void* heft_sel asm("heft_sel");
extern DO* heft_layout asm("heft_layout");
extern DO* D_0035ecf4 asm("D_0035ecf4");
extern DO* heft_item_info_layout asm("heft_item_info_layout");
extern DO* D_0035ecfc asm("D_0035ecfc");
extern DO* heft_score_msg asm("heft_score_msg");
extern El2* heft_new_marks asm("heft_new_marks");
extern void* heft_help_msg asm("heft_help_msg");
extern void* heft_score_buf asm("heft_score_buf");
extern AO* menu_allocator asm("menu_allocator");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
void Tz__SmHelpMsg__dtor(void*) asm("Tz__SmHelpMsg__dtor");
void func_00106450(void*) asm("func_00106450");
// Frees the HEFT menu: its select lists, layouts, help message and other message
// objects.
void func_00243500(void) asm("func_00243500");
void func_00243500(void) {
    void* p;
    if ((p = heft_top_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); heft_top_sel = 0; }
    if ((p = heft_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); heft_sel = 0; }
    if (heft_layout) { heft_layout->vt->del(heft_layout); heft_layout = 0; }
    if (D_0035ecf4) { D_0035ecf4->vt->del(D_0035ecf4); D_0035ecf4 = 0; }
    if (heft_item_info_layout) { heft_item_info_layout->vt->del(heft_item_info_layout); heft_item_info_layout = 0; }
    if ((p = heft_help_msg) != 0) { Tz__SmHelpMsg__dtor(p); menu_allocator->vt->free(menu_allocator, p); heft_help_msg = 0; }
    if (D_0035ecfc) { D_0035ecfc->vt->del(D_0035ecfc); D_0035ecfc = 0; }
    if (heft_score_msg) { heft_score_msg->vt->del(heft_score_msg); heft_score_msg = 0; }
    if (heft_score_buf) { func_00106450(heft_score_buf); heft_score_buf = 0; }
    if (heft_new_marks) {
        delete[] heft_new_marks;
        heft_new_marks = 0;
    }
}
}  // namespace n00243500

// 002436d0 (was src/tozawa/smenu_he.cpp)
namespace Tz { // method 002436d0
extern u32 heft_lead_data_id asm("heft_lead_data_id");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__HEFT__Setup() asm("Tz__HEFT__Setup");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__HEFT__Control() asm("Tz__HEFT__Control");
void Tz__HEFT__Draw() asm("Tz__HEFT__Draw");
// HEFT menu pause thread: loads its data, sets it up, then runs control and draw every
// frame until the menu exits.
/*TARGET 002436d0*/
void HEFT::PauseThread(TASK* a0) {
    u32 task = (u32)a0;
    func_002430d8(heft_lead_data_id);
    func_00102448(task, 1);
    Tz__HEFT__Setup();
    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__HEFT__Control() != 0) {
            return;
        }
        Tz__HEFT__Draw();
        func_00102448(task, 0);
    }
}
}  // Tz

// 00243740 (was src/anon/batch_w3902.cpp)
namespace n00243740 {
struct VObj
{
  struct VT
  {
    u8 pad[24];
    void (*f18)(VObj *, s32, u32, s32, s32, s32, s32);
  } *vt;
};
u8 *menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(u8 *) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8 *) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8 *) asm("YI__LAYOUT__LAYOUT");
void Tz__MenuUtil__CreateLay(u8 *, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u8 *) asm("Tz__Layout__SetImageCache");
s32 func_00244938(s32) asm("func_00244938");
s32 Tz__SubMenu__isSetNew(s32, s32) asm("Tz__SubMenu__isSetNew");
void Tz__Select__SetItem(void *, s32, s32, s32, u8 *, s32, Ent36 *, u8 *) asm("Tz__Select__SetItem");
u8 *func_002891b8(void *, s32) asm("func_002891b8");
s32 func_0023aa98(u8 *) asm("func_0023aa98");
s32 func_0023aa78(u8 *) asm("func_0023aa78");
s32 Tz__MenuUtil__GetAlignType(s32) asm("Tz__MenuUtil__GetAlignType");
s32 func_0028ddd8(s32) asm("func_0028ddd8");
void func_001395f8(u8 *) asm("func_001395f8");
void func_00139620(u8 *) asm("func_00139620");
s32 func_002892f8(void *) asm("func_002892f8");
void func_00138c68(u8 *, s32, s32) asm("func_00138c68");
void Tz__Select__SetCurrent(void *, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void heft_pop_cursor(void) asm("heft_pop_cursor");
s32 func_002891e8(void *) asm("func_002891e8");
s32 func_00244ee8(s32) asm("func_00244ee8");
void Tz__SmHelpMsg__Create(void *, s32, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, s32, Ent36 *, s32, s32) asm("Tz__SmHelpMsg__Create");
s32 func_001a6d08(s32) asm("func_001a6d08");
s32 heft_is_cleared(void) asm("heft_is_cleared");
void func_0028af40(void *, s32) asm("func_0028af40");
void func_0028d980(u8 *, s32, s32, s32, u8 *, s32, s32, s32, s32) asm("func_0028d980");
void heft_create_score_cursor(void) asm("heft_create_score_cursor");
VObj *func_00287dc0(void) asm("func_00287dc0");
void func_0023d808(VObj *, s32) asm("func_0023d808");
void func_0023e858(VObj *, s32, f32) asm("func_0023e858");
void func_0023e8b8(VObj *, s32, f32) asm("func_0023e8b8");
void func_0023e8d8(VObj *, s32, f32) asm("func_0023e8d8");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
void func_0023e9b0(VObj *, s32, s32) asm("func_0023e9b0");
void func_0023e690(VObj *, s32, s32, s32) asm("func_0023e690");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_002887c8(void) asm("func_002887c8");
void Tz__HEFT__LoopAll(void) asm("Tz__HEFT__LoopAll");
void func_00288750(void (*)(void)) asm("func_00288750");
void func_00244058(void) asm("func_00244058");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035ed0c asm("D_0035ed0c");
extern u8 heft_new_mark_bits asm("heft_new_mark_bits");
extern u8 *heft_layout asm("heft_layout");
extern u8 *D_0035ecf4 asm("D_0035ecf4");
extern u8 *heft_item_info_layout asm("heft_item_info_layout");
extern u8 *D_0035ecfc asm("D_0035ecfc");
extern u8 *heft_help_msg asm("heft_help_msg");
extern void *heft_top_sel asm("heft_top_sel");
extern Ent36 D_003719a0[] asm("D_003719a0");
extern s16 D_00371968[][3] asm("D_00371968");
extern u8 D_00371960[] asm("D_00371960");
extern u8 D_00371978[] asm("D_00371978");
extern u8 D_00371980[] asm("D_00371980");
extern u8 D_00371988[] asm("D_00371988");
extern u8 D_00371990[] asm("D_00371990");
extern u8 D_00371998[] asm("D_00371998");
inline static u8 *NewLayout(void)
{
  u8 *o = menu_alloc_caller(160);
  *((u8 **) o) = dk_obj2d_vtable;
  func_0031a838(o + 12);
  *((u8 **) o) = tz_layout_vtable;
  YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
  YI__LAYOUT__LAYOUT(o + 48);
  return o;
}
static inline s32 inline_fn(s32 arg0)
{
  return arg0;
}
/*TARGET 00243740*/
// Builds the slot-select layout: two entries, a centred column, then the
// header/title objects (w3892/w3902, helper).
void Tz__HEFT__Setup(void) asm("Tz__HEFT__Setup");
// Builds the slot-select layout: two entries, a centred column, then the
// header/title objects (w3892/w3902, helper).
void Tz__HEFT__Setup(void)
{
  s32 i;
  s32 n;
  s32 sel;
  s32 w;
  s32 half;
  s32 k;
  u8 *o;
  VObj *p;
  sel = 0;
  k = 0;
  D_0035ed0c = 0;
  heft_layout = NewLayout();
  Tz__MenuUtil__CreateLay(heft_layout, 30002, 0, 0, 30, 32, 0, 0, 0);
  Tz__Layout__SetImageCache(heft_layout);
  for (i = 0; i < 2; i++)
  {
    if (func_00244938(i))
    {
      if (Tz__SubMenu__isSetNew(3, i) == 0)
      {
        heft_new_mark_bits |= 1 << i;
      }
      if (D_003719a0[i].f10)
      {
        sel = i;
      }
      Tz__Select__SetItem(heft_top_sel, k, 0, 0, heft_layout, D_003719a0[i].f12, &D_003719a0[i], D_003719a0[i].name);
      o = func_002891b8(heft_top_sel, k++);
      p = (VObj *) func_0023aa98((u8*)&((DkSprite*)o)->seq);
      ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType((s32) p);
      ((DkSpriteMessage*)o)->font_type = func_0028ddd8((s32) p);
      func_001395f8(o);
    }
  }

  n = func_002892f8(heft_top_sel);
  w = func_0023aa78((u8*)&((DkSprite*)func_002891b8(heft_top_sel, 0))->seq);
  half = (w * n) / 2;
  for (i = 0; i < n; i++)
  {
    func_00138c68(func_002891b8(heft_top_sel, i), 0, i * w - half);
  }

  Tz__Select__SetCurrent(heft_top_sel, sel, 0, -1, -1);
  heft_pop_cursor();
  sel = func_002891e8(heft_top_sel);
  Tz__Select__SetCurrent(heft_top_sel, sel, 1, 0, 2);
  half = func_00244ee8(sel);
  Tz__SmHelpMsg__Create(heft_help_msg, 30003, heft_layout, D_00371960, D_00371978, D_00371980, D_00371988, D_00371990, D_00371998, 0xcb96, &D_003719a0[half], 0, 0);
  heft_item_info_layout = NewLayout();
  Tz__MenuUtil__CreateLay(heft_item_info_layout, 30002, 0, 0, D_00371968[half][0], D_00371968[half][2], 0, 0, 0);
  Tz__Layout__SetImageCache(heft_item_info_layout);
  D_0035ecf4 = NewLayout();
  Tz__MenuUtil__CreateLay(D_0035ecf4, 30019, 0, 0, 33, 35, 0, 0, 0);
  Tz__Layout__SetImageCache(D_0035ecf4);
  if (func_001a6d08(10) && heft_is_cleared())
  {
    func_0028af40(heft_top_sel, 512);
    func_0028d980(D_0035ecfc, 30011, 0, 0, heft_layout, 31, 33, 3971, 0);
    func_00139620(D_0035ecfc);
    func_001395f8(D_0035ecfc);
    ((DkSprite *) D_0035ecfc)->field_195 = 1;
    {
      YiSequence *q = &((DkSprite *) D_0035ecfc)->seq;
      q->flags.w |= 8;
    }
  }
  heft_create_score_cursor();
  p = func_00287dc0();
  func_0023d808(p, 30008);
  p->vt->f18(p, 0, 0x2000044d, 134, 2, 155, 221);
  func_0023e858(p, 0, -457.0f);
  func_0023e8b8(p, 0, 0.0f);
  func_0023e8d8(p, 0, 30.0f);
  {
    TzSmHelpMsg*s = (TzSmHelpMsg*)(heft_help_msg);
    dk_obj2d_is_registered(s->lay_msg);
    func_0023e9b0(p, 0, inline_fn(s->lay_msg));
  }
  func_0023e690(p, 0, 135, -1);
  func_00287bd0(0, 0);
  func_00287cc0(0);
  n = func_002887c8();
  if (n)
  {
    Tz__HEFT__LoopAll();
    D_0035ed0c = 1;
    func_00288750(func_00244058);
  }
}
}  // namespace n00243740

// 00243cd8 (was src/anon/batch_w96.cpp)
namespace n00243cd8 {
u32 func_0023aa78(u32) asm("func_0023aa78");
s32 func_0023aa98(u32) asm("func_0023aa98");
struct Item36_w96 { u8 pad[8]; u8 name[8]; s8 sel; u8 pad17; u16 icon; u8 pad20[16]; };
extern Item36_w96 heft_sel_options[] asm("heft_sel_options");
extern u32 heft_sel asm("heft_sel");
extern u32 heft_layout asm("heft_layout");
extern u32 heft_help_msg asm("heft_help_msg");
void Tz__Select__SetItem(u32, s32, u32, u32, u32, u32, Item36_w96*, u8*) asm("Tz__Select__SetItem");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void Tz__Select__SetExOffset(u32, s32, s32, u32) asm("Tz__Select__SetExOffset");
u32 Tz__MenuUtil__GetAlignType(s32) asm("Tz__MenuUtil__GetAlignType");
// mod10_classify_012
u32 func_0028ddd8(s32) asm("func_0028ddd8");
void func_001395f8(u8*) asm("func_001395f8");
void Tz__Select__SetCurrent(u32, s32, u32, u32, u32) asm("Tz__Select__SetCurrent");
void func_002b4388(u32, Item36_w96*, u32) asm("func_002b4388");
/*TARGET 00243cd8*/
// 0x001dd568: definition moved into src/anon/unit_001dd2b8.cpp

// Quicksort keys (descending) in [lo, hi], permuting the parallel ids array alongside.

// Builds the two-entry choice list and focuses the preselected entry.
void Tz__HEFT__SetupSel(void) asm("Tz__HEFT__SetupSel");
// 0x001dd568: definition moved into src/anon/unit_001dd2b8.cpp

// Quicksort keys (descending) in [lo, hi], permuting the parallel ids array alongside.

// Builds the two-entry choice list and focuses the preselected entry.
void Tz__HEFT__SetupSel(void) {
    s32 i;
    s32 sel = 0;
    for (i = 0; i < 2; i++) {
        u8* w;
        s32 h;
        if (heft_sel_options[i].sel) sel = i;
        Tz__Select__SetItem(heft_sel, i, 0, 0, heft_layout, heft_sel_options[i].icon, &heft_sel_options[i], heft_sel_options[i].name);
        w = func_002891b8(heft_sel, i);
        Tz__Select__SetExOffset(heft_sel, i, func_0023aa78((u32)&((DkSprite*)w)->seq), 0);
        h = func_0023aa98((u32)&((DkSprite*)w)->seq);
        ((DkSpriteMessage*)w)->align_type = Tz__MenuUtil__GetAlignType(h);
        ((DkSpriteMessage*)w)->font_type = func_0028ddd8(h);
        func_001395f8(w);
    }
    Tz__Select__SetCurrent(heft_sel, sel, 1, 0, 2);
    func_002b4388(heft_help_msg, &heft_sel_options[sel], 0);
}
}  // namespace n00243cd8

// 00243e30 (was src/anon/batch_w94.cpp)
namespace n00243e30 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028ab20(void*) asm("func_0028ab20");
u32 func_002891e8(void*) asm("func_002891e8");
s32 func_00244ee8(u32) asm("func_00244ee8");
void func_0028da70(void*, s32) asm("func_0028da70");
extern void* heft_layout asm("heft_layout");
extern void* D_0035ecf4 asm("D_0035ecf4");
extern void* heft_item_info_layout asm("heft_item_info_layout");
extern void* D_0035ecfc asm("D_0035ecfc");
extern void* heft_score_msg asm("heft_score_msg");
extern void* heft_top_sel asm("heft_top_sel");
struct Ent243 { s16 a, b, mot; };
extern Ent243 D_00371968[] asm("D_00371968");
// Small menu loop: keeps its layouts on their loop animations and refreshes the info and
// score text for the cursor item.
/*TARGET 00243e30*/
void Tz__HEFT__LoopAll(void) asm("Tz__HEFT__LoopAll");
void Tz__HEFT__LoopAll(void) {
    if (dk_obj2d_is_registered(heft_layout) && func_0023f0c0(heft_layout) != 32) func_0023f070(heft_layout, 32, -1);
    if (func_0028acc8(heft_top_sel)) {
        func_0028ab20(heft_top_sel);
        s32 k = func_00244ee8(func_002891e8(heft_top_sel));
        if (dk_obj2d_is_registered(heft_item_info_layout) && func_0023f0c0(heft_item_info_layout) != D_00371968[k].mot)
            func_0023f070(heft_item_info_layout, D_00371968[k].mot, -1);
    }
    if (dk_obj2d_is_registered(D_0035ecf4) && func_0023f0c0(D_0035ecf4) != 35) func_0023f070(D_0035ecf4, 35, -1);
    func_0028da70(D_0035ecfc, 33);
    func_0028da70(heft_score_msg, 41);
}
}  // namespace n00243e30

// 00243f48 (was src/anon/batch_w94.cpp)
namespace n00243f48 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028abe0(void*) asm("func_0028abe0");
void heft_leave_new_marks(void) asm("heft_leave_new_marks");
void func_0028ce38(void) asm("func_0028ce38");
extern void* heft_layout asm("heft_layout");
extern void* D_0035ecf4 asm("D_0035ecf4");
extern void* heft_item_info_layout asm("heft_item_info_layout");
extern void* D_0035ecfc asm("D_0035ecfc");
extern void* heft_score_msg asm("heft_score_msg");
extern void* heft_top_sel asm("heft_top_sel");
extern void* heft_sel asm("heft_sel");
typedef void (*VFn243)(void*);
#define VCALL20(o) (*(VFn243*)(*(u8**)(o) + 20))(o)
// Coliseum (Hercules) menu: calls leave on its layouts and selections that are still on
// screen.
/*TARGET 00243f48*/
void Tz__HEFT__LeaveAll(void) asm("Tz__HEFT__LeaveAll");
void Tz__HEFT__LeaveAll(void) {
    if (dk_obj2d_is_registered(heft_layout)) VCALL20(heft_layout);
    if (dk_obj2d_is_registered(heft_item_info_layout)) VCALL20(heft_item_info_layout);
    if (dk_obj2d_is_registered(D_0035ecf4)) VCALL20(D_0035ecf4);
    if (func_0028acc8(heft_top_sel)) func_0028abe0(heft_top_sel);
    if (func_0028acc8(heft_sel)) func_0028abe0(heft_sel);
    if (dk_obj2d_is_registered(D_0035ecfc)) VCALL20(D_0035ecfc);
    if (dk_obj2d_is_registered(heft_score_msg)) VCALL20(heft_score_msg);
    heft_leave_new_marks();
    func_0028ce38();
}
}  // namespace n00243f48

// 00244058 (was unwritten gap: pause callback)
namespace n00244058 {
extern u8 D_0035ed0c asm("D_0035ed0c");
void func_00244058(void) asm("func_00244058");
void func_00244058(void) { D_0035ed0c = 0; }
}  // namespace n00244058

// 00244068 (was src/anon/batch_w80.cpp)
namespace n00244068 {
// ---- unit 9 (good244.cpp)
extern u32 heft_top_sel asm("heft_top_sel");
extern u32 heft_sel asm("heft_sel");
extern u32 D_0035ecf4 asm("D_0035ecf4");
extern u32 heft_item_info_layout asm("heft_item_info_layout");
extern u32 heft_layout asm("heft_layout");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
// copy_globals_3words
s32 func_00287db0(void) asm("func_00287db0");
s32 func_0028acc8(u32) asm("func_0028acc8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void Tz__HEFT__LeaveAll(void) asm("Tz__HEFT__LeaveAll");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void Tz__HEFT__CtrlTop(void) asm("Tz__HEFT__CtrlTop");
void heft_ctrl_config_page(void) asm("heft_ctrl_config_page");
// HEFT menu control: on exit request, once all lists and sprites are gone it hides the
// menu and leaves pause (returns 1); otherwise runs the top page or the select page.
/*TARGET 00244068*/
s32 Tz__HEFT__Control(void) asm("Tz__HEFT__Control");
s32 Tz__HEFT__Control(void) {
    s32 m = func_00287bc0();
    Tz__MenuBase__SaveMode();  // copy_globals_3words
    if (func_00287db0()) {
        if (func_0028acc8(heft_top_sel) || func_0028acc8(heft_sel) || dk_obj2d_is_registered((void*)heft_layout) || dk_obj2d_is_registered((void*)D_0035ecf4) || dk_obj2d_is_registered((void*)heft_item_info_layout)) return 0;
        Tz__HEFT__LeaveAll();
        MENU__pauseExit();
        return 1;
    }
    switch (m) {
    case 0: Tz__HEFT__CtrlTop(); break;
    case 1: heft_ctrl_config_page(); break;
    }
    return 0;
}
}  // namespace n00244068

// 00244148 (was src/anon/batch_wcx2.cpp)
namespace n00244148 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
extern u32 heft_top_sel asm("heft_top_sel");
// 0022cc38: moved to src/sasa/event_layout.cpp (linked unit)

// --------------------
extern u8 D_0035ed0c asm("D_0035ed0c");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x8667(s32) asm("select_update_input");
s32 func_00289310_x8668(s32) asm("func_00289310");
s32 func_0028ae28_x8669(s32, s32) asm("func_0028ae28");
void Tz__HEFT__LoopAll() asm("Tz__HEFT__LoopAll");
void func_00287c90(s32) asm("func_00287c90");
void Tz__HEFT__CreateNewMark() asm("Tz__HEFT__CreateNewMark");
void func_00287df0_x8673(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void heft_push_cursor() asm("heft_push_cursor");
void func_002535b0(s32) asm("func_002535b0");
void func_00288658(s32, s32) asm("func_00288658");
void Tz__HEFT__LeaveAll() asm("Tz__HEFT__LeaveAll");
void Tz__MenuBasic__StartFade(void (*)()) asm("Tz__MenuBasic__StartFade");
void func_00287da0() asm("func_00287da0");
void Tz__HEFT__SetupSel() asm("Tz__HEFT__SetupSel");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Top-level control of the HEFT menu: handles the cursor and selection, runs all its
// parts, creates the new marks and saves the cursor position.
/*TARGET 00244148*/
void Tz__HEFT__CtrlTop() asm("Tz__HEFT__CtrlTop");
void Tz__HEFT__CtrlTop() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x8667(heft_top_sel);
    if (D_0035ed0c) return;
    if (r != -1 || func_00289310_x8668(heft_top_sel)) {
        if (!func_0028ae28_x8669(heft_top_sel, 0)) Tz__HEFT__LoopAll();
    }
    if (!a && func_0028ae28_x8669(heft_top_sel, 0)) {
        func_00287c90(1);
        Tz__HEFT__CreateNewMark();
    }
    func_00287df0_x8673(r, func_00289310_x8668(heft_top_sel), 1, 0, 1);
    switch (r) {
    case -6:
        heft_push_cursor();
        func_002535b0(3);
        func_00288658(2, 100);
        Tz__MenuBasic__StartFade(Tz__HEFT__LeaveAll);
    case -4: case -2:
        func_00287da0();
        break;
    case 0: case 1:
        Tz__HEFT__SetupSel();
        func_00287bd0(1, 0);
        func_00287cc0(0);
        break;
    }
}
}  // namespace n00244148

// .rodata words read by other code (retail bytes, in place)
namespace r00371934 {
extern const u32 R_00371934[1] asm("D_00371934") __attribute__((aligned(4))) = { 0x0 };
extern const u32 R_00371938[1] asm("D_00371938") __attribute__((aligned(4))) = { 0x2f002e };
}  // namespace r00371934

// 002442b8 (was src/anon/batch_w1934_nsa.cpp)
namespace n002442b8 {
// w1934 retry batch (built with -fno-strict-aliasing).
struct W1934S36 { u8 b[36]; };
s32 func_00287cd0(void) asm("func_00287cd0");
s32 select_update_input(u32) asm("select_update_input");
s32 func_00289310(u32) asm("func_00289310");
s32 func_0028acc8(u32) asm("func_0028acc8");
void func_0028abe0(u32) asm("func_0028abe0");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_00244ee8(s32) asm("func_00244ee8");
void func_002b4388(u32, W1934S36*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_0028ae28(u32, s32) asm("func_0028ae28");
void func_0028ab20(u32) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(u32) asm("func_0028aa40");
void func_00287b08(s16) asm("func_00287b08");
void func_00287da0(void) asm("func_00287da0");
extern u32 heft_sel asm("heft_sel");
extern u32 heft_top_sel asm("heft_top_sel");
extern u32 heft_help_msg asm("heft_help_msg");
extern W1934S36 D_003719a0[] asm("D_003719a0");
extern s16 D_00371938[] asm("D_00371938");
// Control step of a Config menu page: reads the selector input, moves between options
// and changes or confirms a setting, opening or closing the sub-windows as needed.
/*TARGET 002442b8*/
void heft_ctrl_config_page(void) asm("heft_ctrl_config_page");
void heft_ctrl_config_page(void) {
    s32 i;
    s32 m = func_00287cd0();
    s32 r = select_update_input(heft_sel);
    if (m == 2) {
        if (func_0028acc8(heft_sel)) {
            if (r != -1 || func_00289310(heft_sel)) func_0028abe0(heft_sel);
        } else {
            i = func_00244ee8(func_002891e8(heft_top_sel));
            func_002b4388(heft_help_msg, &D_003719a0[i], 0);
            func_00287bd0(0, 0);
            func_00287cc0(1);
        }
        return;
    }
    if (r != -1 || func_00289310(heft_sel)) {
        if (!func_0028ae28(heft_sel, 0)) func_0028ab20(heft_sel);
    }
    if (m == 0) {
        if (func_0028ae28(heft_sel, 0)) func_00287c90(1);
    }
    Tz__MenuBase__PadSE(r, func_00289310(heft_sel), 0, 0, 1);
    switch (r) {
    case -4:
    case -3:
    case -1:
        break;
    case -2:
    case 1:
        func_0028aa40(heft_sel);
        func_00287c90(1);
        break;
    case 0:
        i = func_00244ee8(func_002891e8(heft_top_sel));
        func_00287b08(D_00371938[i]);
        func_00287da0();
        break;
    }
}
}  // namespace n002442b8

// 002444b8 (was src/anon/batch_w1579_g.cpp)
namespace n002444b8 {
struct T1968 { s16 a; s16 b; s16 c; };
extern T1968 D_00371968[] asm("D_00371968");
extern s32 heft_top_sel asm("heft_top_sel");
extern s32 heft_sel asm("heft_sel");
extern s32 heft_layout asm("heft_layout");
extern s32 D_0035ecf4 asm("D_0035ecf4");
extern s32 heft_item_info_layout asm("heft_item_info_layout");
extern s32 D_0035ecfc asm("D_0035ecfc");
extern s32 heft_score_msg asm("heft_score_msg");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287db0(void) asm("func_00287db0");
s32 func_002887c8(void) asm("func_002887c8");
void func_0028dae0(s32, s32) asm("func_0028dae0");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 func_0028acb8(s32) asm("func_0028acb8");
void func_0028aa40(s32) asm("func_0028aa40");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
s32 func_002891e8(s32) asm("func_002891e8");
s32 func_00244ee8(s32) asm("func_00244ee8");
void func_0028dac8(s32, s32) asm("func_0028dac8");
void func_0028ce38(void) asm("func_0028ce38");
void heft_leave_new_marks(void) asm("heft_leave_new_marks");
void heft_clear_select_items(void) asm("heft_clear_select_items");
s32 Tz__MenuCursor__isExist(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, s32, s32, s32) asm("Tz__MenuCursor__Create");
s32 func_002891d0(s32) asm("func_002891d0");
void Tz__MenuCursor__SetParent(s32, s32) asm("Tz__MenuCursor__SetParent");
void record408_alloc_init(s32) asm("record408_alloc_init");
s32 func_00287c50(void) asm("func_00287c50");
void Tz__MenuCursor__SetType(s32, s32) asm("Tz__MenuCursor__SetType");
void Tz__HEFT__DrawSelector(s32, s32, s32) asm("Tz__HEFT__DrawSelector");
struct NoTail4b8 { ~NoTail4b8() {} };
// Draws the HEFT menu: its layout, list and cursor.
/*TARGET 002444b8*/
void Tz__HEFT__Draw(void) asm("Tz__HEFT__Draw");
void Tz__HEFT__Draw(void) {
    NoTail4b8 nt;
    s32 mode = func_00287bc0();
    s32 sub = func_00287cd0();
    if (func_00287db0() != 0) {
        if (func_002887c8() == 0) {
            func_0028dae0(heft_layout, 31);
            if (func_0028acc8(heft_top_sel) != 0 && dk_obj2d_is_registered(heft_item_info_layout) != 0) {
                s32 i = func_00244ee8(func_002891e8(heft_top_sel));
                func_0028dae0(heft_item_info_layout, D_00371968[i].b);
            }
            func_0028dae0(D_0035ecf4, 34);
            if (func_0028acc8(heft_top_sel) != 0 && func_0028acb8(heft_top_sel) == 0) {
                func_0028aa40(heft_top_sel);
            }
            if (func_0028acc8(heft_sel) != 0 && func_0028acb8(heft_sel) == 0) {
                func_0028aa40(heft_sel);
            }
            func_0028dac8(D_0035ecfc, 32);
            func_0028dac8(heft_score_msg, 40);
        }
        func_0028ce38();
        heft_leave_new_marks();
    }
    heft_clear_select_items();
    if (func_00287db0() == 0) {
        s32 obj = mode == 0 ? heft_top_sel : heft_sel;
        s32 side = mode != 0;
        if (func_0028acc8(obj) != 0 && sub == 1) {
            if (Tz__MenuCursor__isExist(side) == 0) {
                Tz__MenuCursor__Create(side, 0, 0, heft_layout, 15, 14);
                Tz__MenuCursor__SetParent(side, func_002891d0(obj));
            }
        } else if (sub == 2 && Tz__MenuCursor__isExist(side) != 0) {
            record408_alloc_init(side);
        }
        if (func_00287c50() != 0 && Tz__MenuCursor__isExist(0) != 0) {
            Tz__MenuCursor__SetType(0, side);
        }
        Tz__HEFT__DrawSelector(obj, mode, side);
    }
}
}  // namespace n002444b8

// 00244708 (was src/anon/batch_w279.cpp)
namespace n00244708 {
// ---- Tz__HEFT__DrawSelector
s32 func_00287cd0(void*) asm("func_00287cd0");
s32 func_00289310(void*) asm("func_00289310");
s32 func_002891e8(void*) asm("func_002891e8");
void func_002890e0(void*, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(void*, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
s32 func_00244ee8(s32) asm("func_00244ee8");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 Tz__MenuCursor__isExist(void*) asm("Tz__MenuCursor__isExist");
s32 func_002891d0(void*) asm("func_002891d0");
void Tz__MenuCursor__SetParent(void*, s32) asm("Tz__MenuCursor__SetParent");
// record408_set_and_refresh
void func_002b4388(void*, void*, s32) asm("func_002b4388");
void Tz__HEFT__UpdateNewMark(void) asm("Tz__HEFT__UpdateNewMark");
void Tz__HEFT__UpdateScore(void) asm("Tz__HEFT__UpdateScore");
extern void* heft_item_info_layout asm("heft_item_info_layout");
extern void* heft_help_msg asm("heft_help_msg");
struct W279S6 { s16 a; s16 b; s16 c; };
extern W279S6 D_00371968[] asm("D_00371968");
struct W279S36 { u8 x[36]; };
extern W279S36 D_003719a0[] asm("D_003719a0");
extern W279S36 heft_sel_options[] asm("heft_sel_options");
// HEFT small menu: draws the selection after a choice: updates its animation, the item
// info layout (top level), the cursor, the help text and "new" marks, and the score.
/*TARGET 00244708*/
void Tz__HEFT__DrawSelector(void* a0, s32 a1, void* a2) asm("Tz__HEFT__DrawSelector");
void Tz__HEFT__DrawSelector(void* a0, s32 a1, void* a2) {
  if (func_00287cd0(a0) != 1) return;
  if (!func_00289310(a0)) return;
  s32 s3 = func_002891e8(a0);
  func_002890e0(a0, 1, 2, 0, -1);
  Tz__Select__SetSeqNum(a0, s3, 1, 1, 2, 0, -1);
  if (a1 == 0) {
    func_0023f070(heft_item_info_layout, D_00371968[func_00244ee8(s3)].c, -1);
  }
  if (Tz__MenuCursor__isExist(a2)) {
    Tz__MenuCursor__SetParent(a2, func_002891d0(a0));  // record408_set_and_refresh
  }
  if (a1 == 0) {
    func_002b4388(heft_help_msg, &D_003719a0[func_00244ee8(s3)], 0);
    Tz__HEFT__UpdateNewMark();
  } else {
    func_002b4388(heft_help_msg, &heft_sel_options[s3], 0);
  }
  Tz__HEFT__UpdateScore();
}
}  // namespace n00244708

// 00244888 (was src/anon/batch_wcx.cpp)
namespace n00244888 {
extern u8* heft_top_sel asm("heft_top_sel");
extern u8* heft_sel asm("heft_sel");
s32 func_002892f8(u8*) asm("func_002892f8");
s32 func_0028acc8(u8*) asm("func_0028acc8");
void select_clear_items(u8*) asm("select_clear_items");
// Clears the items of the Coliseum (Hercules) menu selections that are not active.
/*TARGET 00244888*/
void heft_clear_select_items(void) asm("heft_clear_select_items");
void heft_clear_select_items(void)
{
    if (heft_top_sel) {
        s32 a = func_002892f8(heft_top_sel);
        if (!func_0028acc8(heft_top_sel) && a) select_clear_items(heft_top_sel);
    }
    if (heft_sel) {
        s32 a = func_002892f8(heft_sel);
        if (!func_0028acc8(heft_sel) && a) select_clear_items(heft_sel);
    }
}
}  // namespace n00244888

// 00244938 (was src/anon/batch_w212.cpp)
namespace n00244938 {
// obj_get_attach_or_alt
extern s32 func_001a6d08(s32) asm("_ZN2YS8MENUFLAG5CheckEi");
/*TARGET 00244938*/
// 0x001bff88: definition moved into src/anon/unit_001bff88.cpp

u32 func_00244938(u32 x) asm("func_00244938");
// 0x001bff88: definition moved into src/anon/unit_001bff88.cpp

u32 func_00244938(u32 x) {
    u32 r = 1;
    if (x == 0) { if (func_001a6d08(1) != 0) r = func_001a6d08(118); }
    else r = func_001a6d08(1);
    return r;
}
}  // namespace n00244938

// 00244988 (was src/anon/tiny_auto80_queue.cpp)
namespace n00244988 {
extern u32 heft_top_sel asm("heft_top_sel");
void save_stack_push(...) asm("save_stack_push");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
u32 func_002891e8(...) asm("func_002891e8");
// Pushes the menu cursor position onto the save stack.
/*TARGET 00244988*/
void heft_push_cursor() asm("_Z16heft_push_cursorv");
void heft_push_cursor() {
    global_flag_nonzero();  // global_flag_nonzero
    u32 v0 = func_002891e8(heft_top_sel);
    save_stack_push(&v0, 4);
}
}  // namespace n00244988

// 002449c0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002449c0 {
extern u32 heft_top_sel asm("heft_top_sel");
void save_stack_pop(...) asm("save_stack_pop");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
void Tz__Select__SetCurrent(...) asm("Tz__Select__SetCurrent");
// Restores the saved list cursor position from the save stack, if one was pushed.
/*TARGET 002449c0*/
void heft_pop_cursor() asm("_Z15heft_pop_cursorv");
void heft_pop_cursor() {
    u32 sp0;
    if (global_flag_nonzero() != 0) {  // global_flag_nonzero
        save_stack_pop(&sp0);
        Tz__Select__SetCurrent(heft_top_sel, sp0, 0, (u32)-1, (u32)-1);
        global_flag_nonzero();  // global_flag_nonzero
    }
}
}  // namespace n002449c0

// 00244a10 (was src/anon/batch_w25.cpp)
namespace n00244a10 {
u8* func_001d56c8(u32) asm("func_001d56c8");
s32 func_00276c18(void) asm("func_00276c18");
// Returns 1 when minigame 8 has score 2 or more, or func_00276c18 returns nonzero.
/*TARGET 00244a10*/
s32 heft_is_cleared(void) asm("heft_is_cleared");
s32 heft_is_cleared(void) {
    s32 r = 0;
    if (*func_001d56c8(8) >= 2 || func_00276c18()) r = 1;
    return r;
}
}  // namespace n00244a10

// 00244a60 (was src/anon/batch_w80.cpp)
namespace n00244a60 {
// ---- unit 10 (good244a.cpp)
struct U10_CurSub { u8 pad[184]; u32 f184; };
struct U10_CurObj { u8 pad[24]; U10_CurSub sub; u8 pad2[392 - 212]; u32 f392; u8 pad3[405 - 396]; u8 f405; u8 pad4[2]; u8* f408; u8 pad5[428 - 412]; u32 f428; u32 f432; };
extern union { U10_CurObj* p; u32 u; } U10_D_0035ed00_u asm("heft_score_msg");
#define U10_D_0035ed00 (U10_D_0035ed00_u.p)
extern u32 heft_layout asm("heft_layout");
extern union { u8* p; u32 u; } U10_D_0035ed10_u asm("heft_score_buf");
#define U10_D_0035ed10 (U10_D_0035ed10_u.p)
s32 func_001a6d08(u32) asm("func_001a6d08");
void func_0028d980(...) asm("func_0028d980");
void func_00139620(U10_CurObj*) asm("func_00139620");
void func_001395f8(U10_CurObj*) asm("func_001395f8");
void memset(void*, s32, u32) asm("memset");
void Tz__HEFT__UpdateScore(void) asm("Tz__HEFT__UpdateScore");
static inline void U10_w80_cur_setflag(U10_CurSub* s, u32 f) { s->f184 |= f; }
// Creates the score cursor of the Hercules (Coliseum) menu once its unlock flag is set.
/*TARGET 00244a60*/
void heft_create_score_cursor(void) asm("heft_create_score_cursor");
void heft_create_score_cursor(void) {
    if (!func_001a6d08(10)) return;
    func_0028d980(U10_D_0035ed00, 30011, 0, 0, heft_layout, 39, 41, -1, 100);
    func_00139620(U10_D_0035ed00);
    func_001395f8(U10_D_0035ed00);
    U10_D_0035ed00->f432 = 2;
    U10_D_0035ed00->f405 = 1;
    U10_w80_cur_setflag(&U10_D_0035ed00->sub, 8);
    memset(U10_D_0035ed10, 0, 32);
    U10_D_0035ed00->f408 = U10_D_0035ed10;
    Tz__HEFT__UpdateScore();
}
}  // namespace n00244a60

// 00244b38 (was src/anon/batch_w79.cpp)
namespace n00244b38 {
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
extern u32 heft_score_msg asm("heft_score_msg");
extern u8* heft_score_buf asm("heft_score_buf");
extern u32 heft_top_sel asm("heft_top_sel");
void memset(void*, s32, u32) asm("memset");
u32 func_002891e8(u32) asm("func_002891e8");
s32 func_00244ee8(u32) asm("func_00244ee8");
void func_00139858(s32) asm("func_00139858");
void dk__Obj2D__hideGroup(s32) asm("dk__Obj2D__hideGroup");
u8* func_001d56c8(s32) asm("func_001d56c8");
u32 YS__MESSAGE__Sprintf(u8*, void*, u32) asm("YS__MESSAGE__Sprintf");
s32 func_00192b30(u32) asm("func_00192b30");
u32 YS__MESSAGE__Get(u16) asm("YS__MESSAGE__Get");
void func_00192c90(u32, u8*) asm("func_00192c90");
extern u8 str_d_heft_score[] asm("str_d_heft_score");
/*TARGET 00244b38*/
// 0x001ae4c0: definition moved into src/anon/unit_001ada38.cpp

void Tz__HEFT__UpdateScore(void) asm("Tz__HEFT__UpdateScore");
// 0x001ae4c0: definition moved into src/anon/unit_001ada38.cpp

void Tz__HEFT__UpdateScore(void) {
    u8* buf;
    u8* p;
    if (dk_obj2d_is_registered(heft_score_msg) == 0) return;
    memset(heft_score_buf, 0, 32);
    if (func_00244ee8(func_002891e8(heft_top_sel)) == 0) dk__Obj2D__hideGroup(100);
    else func_00139858(100);
    buf = heft_score_buf;
    p = func_001d56c8(8);
    if (((TzRec1d56c8*)p)->kind != 3) {
        func_00192c90(YS__MESSAGE__Get(0xcb9b), buf);
    } else {
        s32 n = func_00192b30(YS__MESSAGE__Sprintf(buf, str_d_heft_score, ((TzRec1d56c8*)p)->value));
        func_00192c90(YS__MESSAGE__Get(0xcb98), buf + n);
    }
}
}  // namespace n00244b38

// 00244c30 (was src/anon/batch_wcx2.cpp)
namespace n00244c30 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
extern s8 heft_new_mark_bits asm("heft_new_mark_bits");
extern u8* heft_new_marks asm("heft_new_marks");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 heft_top_sel asm("heft_top_sel");
extern u32 heft_layout asm("heft_layout");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_00244938(s32) asm("func_00244938");
u8* func_002891b8(u32, s32) asm("func_002891b8");
void func_0028d8c0_110390(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0_110390(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*) asm("func_00139648");
u32 func_0023aa18(u8*) asm("func_0023aa18");
u32 func_0023aa38(u8*) asm("func_0023aa38");
void func_00138c68(u8*, u32, u32) asm("func_00138c68");
void Tz__HEFT__UpdateNewMark(void) asm("Tz__HEFT__UpdateNewMark");
// HEFT small menu: creates the "new" marks on the top list rows whose new bit is set and
// places them on the rows, then updates them.
/*TARGET 00244c30*/
void Tz__HEFT__CreateNewMark(void) asm("Tz__HEFT__CreateNewMark");
void Tz__HEFT__CreateNewMark(void)
{
    if (!heft_new_mark_bits) return;
    if (dk_obj2d_is_registered(heft_new_marks)) return;
    s32 id = tz_menu_priority + 1;
    s32 k = 0;
    for (s32 i = 0; i < 2; i++) {
        if (!func_00244938(i)) continue;
        u8* o = func_002891b8(heft_top_sel, k);
        u8* a = o + 24;
        if ((u8)((heft_new_mark_bits >> i) & 1)) {
            func_0028d8c0_110390(heft_new_marks + k * 408, id, 0, 0, heft_layout, 38, -1, 0);
            func_0028dcc0_110390(heft_new_marks + k * 408, o);
            func_00139648(heft_new_marks + k * 408);
            u32 x = func_0023aa18(a);
            func_00138c68(heft_new_marks + k * 408, x, func_0023aa38(a));
        }
        k++;
    }
    Tz__HEFT__UpdateNewMark();
}
}  // namespace n00244c30

// 00244db8 (was src/anon/batch_w41.cpp)
namespace n00244db8 {
struct W41VO2 { void** vt; };
extern u8* heft_new_marks asm("heft_new_marks");
u32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
// HEFT menu: closes the two "new" mark sprites.
/*TARGET 00244db8*/
void heft_leave_new_marks(void) asm("heft_leave_new_marks");
void heft_leave_new_marks(void) {
    for (s32 i = 0; i < 2; i++) {
        u32 off = i * 408;
        if (dk_obj2d_is_registered(heft_new_marks + off)) {
            W41VO2* o = (W41VO2*)(off + (u32)heft_new_marks);
            ((void (*)(W41VO2*))o->vt[5])(o);
        }
    }
}
}  // namespace n00244db8

// 00244e28 (was src/anon/batch_w89.cpp)
namespace n00244e28 {
extern u32 heft_top_sel asm("heft_top_sel");
extern s8 heft_new_mark_bits asm("heft_new_mark_bits");
extern u8* heft_new_marks asm("heft_new_marks");
s32 func_002891e8(u32) asm("func_002891e8");
s32 func_00244ee8(s32) asm("func_00244ee8");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00138c10(u8*, s32) asm("func_00138c10");
void Tz__SubMenu__SetNew(s32, s32) asm("Tz__SubMenu__SetNew");
// Coliseum menu: when the selected entry's bit in heft_new_mark_bits is set, switches its new mark sprite
// to animation 37 and calls Tz__SubMenu__SetNew(3, entry).
/*TARGET 00244e28*/
void Tz__HEFT__UpdateNewMark(void) asm("Tz__HEFT__UpdateNewMark");
void Tz__HEFT__UpdateNewMark(void) {
    s32 i = func_002891e8(heft_top_sel);
    s32 b = func_00244ee8(i);
    u8 off = !((heft_new_mark_bits >> b) & 1);
    if (off) return;
    if (dk_obj2d_is_registered(heft_new_marks + i * 408)) {
        u8* e = heft_new_marks + i * 408;
        if (((DkSprite*)e)->anim != 37) func_00138c10(e, 37);
    }
    Tz__SubMenu__SetNew(3, b);
}
}  // namespace n00244e28

// 00244ee8 (was src/anon/tiny_auto80_harvest_force0.cpp)
namespace n00244ee8 {
u32 func_00244938(u32, u32, u32, u32) asm("_Z13func_00244938jjjj");
// Returns `a0` unchanged when it is nonzero; for 0 returns 1 when func_00244938() returns 0, else
// 0.
/*TARGET 00244ee8*/
u32 func_00244ee8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00244ee8jjjj");
u32 func_00244ee8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r2 = r4;
    if (r4 == 0u) {
    u32 (*fp_call0_00244938)() = (u32(*)())func_00244938;
        r2 = fp_call0_00244938();
        r2 = ((u32)r2 < 0x00000001u);
    }
    return r2;
}
}  // namespace n00244ee8

// 00244f10 (was src/anon/batch_w1576.cpp)
namespace n00244f10 {
extern Holder* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_sprite_vtable asm("dk_sprite_vtable");
extern s32 heco_top_sel asm("heco_top_sel");
extern s32 heco_sel asm("heco_sel");
extern s32 heco_layout asm("heco_layout");
extern s32 D_0035ed2c asm("D_0035ed2c");
extern s32 heco_item_info_layout asm("heco_item_info_layout");
extern void* heco_new_marks asm("heco_new_marks");
extern s32 heco_help_msg asm("heco_help_msg");
extern s8 D_0035ed3c asm("D_0035ed3c");
extern s32 heco_sel_info asm("heco_sel_info");
extern s8 heco_new_mark_bits asm("heco_new_mark_bits");
void func_00287b18(s32, s32) asm("func_00287b18");
s32 Tz__Select__Alloc(s32) asm("Tz__Select__Alloc");
void select_init_with_tables(s32, s32, s32) asm("select_init_with_tables");
void func_00288f48(s32, s32, s32, s32, s32) asm("func_00288f48");
void Tz__SmHelpMsg__SmHelpMsg(s32) asm("Tz__SmHelpMsg__SmHelpMsg");
s32 func_00103570(void) asm("func_00103570");
s32 func_001063c0(s32, s32) asm("func_001063c0");
void Tz__JmDic__Init(s32) asm("Tz__JmDic__Init");
void memset(s32, s32, s32) asm("memset");
void func_00239700(void*) asm("func_00239700");
s32* func_00103eb0(void) asm("func_00103eb0");
void TASK_MANAGER__create_thread(s32, s32, s32, void*, s32) asm("TASK_MANAGER__create_thread");
void PauseThread_(void*) asm("_ZN2Tz4HECO11PauseThreadEP4TASK");
typedef void* (*AF)(s32, u32, void*);
extern s32 D_0032ba14_i asm("menu_allocator");
static inline void* Al(u32 n) { s32 a = D_0032ba14_i; return (*(AF*)*(s32*)a)(a, n, __builtin_return_address(0)); }
// Initialises the HECO menu: allocates the select list and help text, clears the work
// and creates its thread.
/*TARGET 00244f10*/
void Tz__HECO__Init(void) asm("Tz__HECO__Init");
void Tz__HECO__Init(void) {
    s32 v;
    func_00287b18(4, 3);
    v = Tz__Select__Alloc(0x38);
    select_init_with_tables(v, 4, 1);
    heco_top_sel = v;
    v = Tz__Select__Alloc(0x38);
    select_init_with_tables(v, 2, 0);
    heco_sel = v;
    func_00288f48(v, 0x40, 0x80, 0, 0);
    heco_layout = 0;
    D_0035ed2c = 0;
    heco_item_info_layout = 0;
    v = (s32)Al(12);
    Tz__SmHelpMsg__SmHelpMsg(v);
    heco_help_msg = v;
    D_0035ed3c = 0;
    v = func_001063c0(0x394c, func_00103570());
    Tz__JmDic__Init(v);
    heco_sel_info = v;
    v = (s32)((TzHecoWork*)v)->field_3948;
    memset(v, 0, 4);
    {
        Alloc* al = dk_obj2d_heap->al;
        s32* p = (s32*)(*al->vt)(al, 0x664, 0);
        u8* base = (u8*)(p + 1);
        u8* q = base;
        s32 i = 3;
        *p = 4;
        do {
            ((DkSprite*)q)->flags = 0;
            *(void**)q = &dk_sprite_vtable;
            i--;
            func_00239700(&((DkSprite*)q)->seq);
            q += 0x198;
        } while (i != -1);
        heco_new_marks = base;
    }
    heco_new_mark_bits = 0;
    TASK_MANAGER__create_thread(func_00103eb0()[1], 0, 2000, (void*)PauseThread_, 0x1000);
}
}  // namespace n00244f10

// 002450c8 (was src/anon/batch_w1612.cpp)
namespace n002450c8 {
struct El {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~El();
    u8 pad[404];
};
struct Ek {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~Ek();
    u8 pad[432];
};
extern AH* dk_obj2d_heap asm("dk_obj2d_heap");
struct El2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~El2();
    u8 pad[404];
    static void operator delete[](void* p) { dk_obj2d_heap->a->vt->free(dk_obj2d_heap->a, p); }
};
void dk__Sprite__dtor_2(void*) asm("dk__Sprite__dtor_2");
void func_00239870(void*) asm("func_00239870");
void func_00106420(void*) asm("func_00106420");
void dk__Obj2D__dtor_base(void*) asm("dk__Obj2D__dtor_base");
struct B0 { ~B0() { dk__Obj2D__dtor_base(this); } };
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
struct M24 { ~M24() { func_00239870(this); } };
struct B : B0 { u8 pad[24]; M24 m; u8 pad2[411]; ~B() { *(u8**)this = dk_sprite_vtable; } };
struct M436 { u8 pad[436]; ~M436() { dk__Sprite__dtor_2(this); } };
struct Big {
    B b; M436 m; Ek a[4]; Ek b2[4]; Ek c[4]; Ek d[4]; El e[4]; El f[4]; El g[4]; El h[4];
    static void operator delete(void* p) { func_00106420(p); }
};
extern void* heco_top_sel asm("heco_top_sel");
extern void* heco_sel asm("heco_sel");
extern DO* heco_layout asm("heco_layout");
extern DO* D_0035ed2c asm("D_0035ed2c");
extern DO* heco_item_info_layout asm("heco_item_info_layout");
extern El2* heco_new_marks asm("heco_new_marks");
extern void* heco_help_msg asm("heco_help_msg");
extern Big* heco_sel_info asm("heco_sel_info");
extern AO* menu_allocator asm("menu_allocator");
void func_00288b00(void*) asm("func_00288b00");
void Tz__Select__Free(void*) asm("Tz__Select__Free");
void Tz__SmHelpMsg__dtor(void*) asm("Tz__SmHelpMsg__dtor");
/*TARGET 002450c8*/
// Frees the module's globals; the big object's destructor and the array delete are inlined.
void Tz__HECO__Exit(void) asm("Tz__HECO__Exit");
// Frees the module's globals; the big object's destructor and the array delete are inlined.
void Tz__HECO__Exit(void) {
    void* p;
    if ((p = heco_top_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); heco_top_sel = 0; }
    if ((p = heco_sel) != 0) { func_00288b00(p); Tz__Select__Free(p); heco_sel = 0; }
    if (heco_layout) { heco_layout->vt->del(heco_layout); heco_layout = 0; }
    if (D_0035ed2c) { D_0035ed2c->vt->del(D_0035ed2c); D_0035ed2c = 0; }
    if (heco_item_info_layout) { heco_item_info_layout->vt->del(heco_item_info_layout); heco_item_info_layout = 0; }
    if ((p = heco_help_msg) != 0) { Tz__SmHelpMsg__dtor(p); menu_allocator->vt->free(menu_allocator, p); heco_help_msg = 0; }
    if (heco_sel_info) {
        delete heco_sel_info;
        heco_sel_info = 0;
    }
    if (heco_new_marks) {
        delete[] heco_new_marks;
        heco_new_marks = 0;
    }
}
}  // namespace n002450c8

// 00245400 (was src/tozawa/smenu_heco.cpp)
namespace Tz { // method 00245400
extern u32 heco_layout_file_name asm("heco_layout_file_name");
extern u32 heco_layout2_file_name asm("heco_layout2_file_name");
u32 func_00246840(u32) asm("func_00246840");
void func_002430d8(u32) asm("func_002430d8");
void func_00102448(u32, u32) asm("func_00102448");
void Tz__HECO__Setup() asm("Tz__HECO__Setup");
void YI__IMAGE_CACHE__Clear() asm("YI__IMAGE_CACHE__Clear");
extern "C" u32 Tz__HECO__Control() asm("Tz__HECO__Control");
void Tz__HECO__Draw() asm("Tz__HECO__Draw");
// Pause thread of the HECO small menu: plays one of two sounds by the task state, waits
// a frame, sets up the menu and loops control and draw until it ends.
/*TARGET 00245400*/
void HECO::PauseThread(TASK* a0) {
    u32 task = (u32)a0;
    if (func_00246840((u32)a0) != 0) {
        func_002430d8(heco_layout2_file_name);
    } else {
        func_002430d8(heco_layout_file_name);
    }

    func_00102448(task, 1);
    Tz__HECO__Setup();

    while (1) {
        YI__IMAGE_CACHE__Clear();  // clear_64_entries_24
        if (Tz__HECO__Control() != 0) {
            return;
        }
        Tz__HECO__Draw();
        func_00102448(task, 0);
    }
}
}  // Tz

// 00245488 (was src/anon/batch_w3915.cpp)
namespace n00245488 {
void func_00139620(u8*) asm("func_00139620");
void func_001395f8(u8*) asm("func_001395f8");
void func_00287cc0(s32) asm("func_00287cc0");
u8* menu_alloc_caller(u32) asm("menu_alloc_caller");
void func_0031a838(u8*) asm("func_0031a838");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(u8*) asm("YI__LAYOUT__LAYOUT");
void Tz__MenuUtil__CreateLay(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("Tz__MenuUtil__CreateLay");
void Tz__Layout__SetImageCache(u8*) asm("Tz__Layout__SetImageCache");
Ent36* heco_get_pos_table(void) asm("heco_get_pos_table");
s32 func_00246968(s32) asm("func_00246968");
s32 func_00246840(void) asm("func_00246840");
s32 Tz__SubMenu__isSetNew(s32, s32) asm("Tz__SubMenu__isSetNew");
void func_00288d80_b(void*, s32, s32, s32, u8*, s32, Ent36*, u8*) asm("Tz__Select__SetItem");
u8* func_002891b8_b(void*, s32) asm("func_002891b8");
s32 func_0023aa98(u8*) asm("func_0023aa98");
s32 func_0023aa78(u8*) asm("func_0023aa78");
s32 Tz__MenuUtil__GetAlignType(s32) asm("Tz__MenuUtil__GetAlignType");
s32 func_0028ddd8(s32) asm("func_0028ddd8");
s32 func_002892f8(void*) asm("func_002892f8");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void Tz__Select__SetCurrent(void*, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void heco_pop_cursor_pos(void) asm("heco_pop_cursor_pos");
s32 func_002891e8(void*) asm("func_002891e8");
s32 heco_nth_enabled_index(s32) asm("heco_nth_enabled_index");
s16* heco_get_item_info(s32) asm("heco_get_item_info");
void Tz__SmHelpMsg__Create(void*, s32, u8*, u8*, u8*, u8*, u8*, u8*, u8*, s32, Ent36*, s32, s32) asm("Tz__SmHelpMsg__Create");
s32 heco_has_open_entry(void) asm("heco_has_open_entry");
void func_0028af40(void*, s32) asm("func_0028af40");
void func_0028d980_b(u8*, s32, s32, s32, u8*, s32, s32, s32, s32) asm("func_0028d980");
void Tz__HECO__CleateSelInfo(void) asm("Tz__HECO__CleateSelInfo");
void Tz__HECO__UpdateScore(void) asm("Tz__HECO__UpdateScore");
void Tz__HECO__UpdateMaker(s32) asm("Tz__HECO__UpdateMaker");
void Tz__HECO__CreateObj(void) asm("Tz__HECO__CreateObj");
void func_00287bd0(s32, s32) asm("func_00287bd0");
s32 func_002887c8(void) asm("func_002887c8");
void Tz__HECO__LoopAll(void) asm("Tz__HECO__LoopAll");
void func_00245dc0(void) asm("func_00245dc0");
void func_00288750(void (*)(void)) asm("func_00288750");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern void* heco_top_sel asm("heco_top_sel");
extern u8* heco_layout asm("heco_layout");
extern u8* D_0035ed2c asm("D_0035ed2c");
extern u8* heco_item_info_layout asm("heco_item_info_layout");
extern void* heco_help_msg asm("heco_help_msg");
extern u8 D_0035ed3c asm("D_0035ed3c");
extern u8* heco_sel_info asm("heco_sel_info");
extern u8 heco_new_mark_bits asm("heco_new_mark_bits");
extern u8 D_00371ad0[] asm("D_00371ad0");
extern u8 D_00371b08[] asm("D_00371b08");
extern u8 D_00371b10[] asm("D_00371b10");
extern u8 D_00371b18[] asm("D_00371b18");
extern u8 D_00371b20[] asm("D_00371b20");
extern u8 D_00371b28[] asm("D_00371b28");
static inline u8* NewLayout(void) {
    u8* o = menu_alloc_caller(160);
    *(u8**)o = dk_obj2d_vtable;
    func_0031a838(o + 12);
    *(u8**)o = tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(o + 24);
    YI__LAYOUT__LAYOUT(o + 48);
    return o;
}
/*TARGET 00245488*/
// 00245488: pure C++ (-O2). Loop 1 keeps the func_0023aa98 result in its own pointer p, and
// the tail block uses its own local, which gives the original register copies before loop 2.
void Tz__HECO__Setup(void) asm("Tz__HECO__Setup");
// 00245488: pure C++ (-O2). Loop 1 keeps the func_0023aa98 result in its own pointer p, and
// the tail block uses its own local, which gives the original register copies before loop 2.
void Tz__HECO__Setup(void) {
    s32 i;
    s32 n;
    s32 sel;
    s32 w;
    s32 half;
    s32 k;
    u8* o;
    u8* p;
    Ent36* tbl;

    sel = 0;
    k = 0;
    tbl = heco_get_pos_table();
    D_0035ed3c = 0;
    heco_layout = NewLayout();
    Tz__MenuUtil__CreateLay(heco_layout, 30002, 0, 0, 30, 32, 0, 0, 0);
    Tz__Layout__SetImageCache(heco_layout);
    for (i = 0; i < 4; i++) {
        if (func_00246968(i)) {
            if (Tz__SubMenu__isSetNew(4, func_00246840() ? i + 4 : i) == 0) heco_new_mark_bits |= 1 << i;
            if (tbl[i].f10) sel = i;
            func_00288d80_b(heco_top_sel, k, 0, 0, heco_layout, tbl[i].f12, &tbl[i], tbl[i].name);
            o = func_002891b8_b(heco_top_sel, k++);
            p = (u8*)func_0023aa98((u8*)&((DkSprite*)o)->seq);
            ((DkSpriteMessage*)o)->align_type = Tz__MenuUtil__GetAlignType((s32)p);
            ((DkSpriteMessage*)o)->font_type = func_0028ddd8((s32)p);
            func_001395f8(o);
        }
    }
    func_002892f8(heco_top_sel);
    n = func_002892f8(heco_top_sel);
    w = func_0023aa78((u8*)&((DkSprite*)func_002891b8_b(heco_top_sel, 0))->seq);
    half = (w * n) / 2;
    for (i = 0; i < n; i++) {
        func_00138c68(func_002891b8_b(heco_top_sel, i), 0, i * w - half);
    }
    Tz__Select__SetCurrent(heco_top_sel, sel, 0, -1, -1);
    heco_pop_cursor_pos();
    sel = func_002891e8(heco_top_sel);
    Tz__Select__SetCurrent(heco_top_sel, sel, 1, 0, 2);
    half = heco_nth_enabled_index(sel);
    Tz__SmHelpMsg__Create(heco_help_msg, 30003, heco_layout, D_00371ad0, D_00371b08, D_00371b10, D_00371b18, D_00371b20, D_00371b28, 0xcb96, &tbl[half], 0, 0);
    heco_item_info_layout = NewLayout();
    {
        s16* pp = heco_get_item_info(half);
        Tz__MenuUtil__CreateLay(heco_item_info_layout, 30002, 0, 0, pp[0], pp[2], 0, 0, 0);
    }
    Tz__Layout__SetImageCache(heco_item_info_layout);
    D_0035ed2c = NewLayout();
    Tz__MenuUtil__CreateLay(D_0035ed2c, 30019, 0, 0, 33, 35, 0, 0, 0);
    Tz__Layout__SetImageCache(D_0035ed2c);
    if (heco_has_open_entry()) {
        func_0028af40(heco_top_sel, 512);
        u8* t = heco_sel_info;
        func_0028d980_b(t, 30011, 0, 0, heco_layout, 77, 78, 3971, 0);
        func_00139620(t);
        func_001395f8(t);
        ((DkSprite*)t)->field_195 = 1;
        {
            YiSequence* q = &((DkSprite*)t)->seq;
            q->flags.w |= 8;
        }
    }
    Tz__HECO__CleateSelInfo();
    Tz__HECO__UpdateScore();
    Tz__HECO__UpdateMaker(1);
    Tz__HECO__CreateObj();
    func_00287bd0(0, 0);
    func_00287cc0(0);
    n = func_002887c8();
    if (n) {
        Tz__HECO__LoopAll();
        D_0035ed3c = 1;
        func_00288750(func_00245dc0);
    }
}
}  // namespace n00245488

// .rodata words read by other code (retail bytes, in place)
namespace r00371954 {
extern const u32 R_00371954[1] asm("D_00371954") __attribute__((aligned(4))) = { 0x0 };
extern const u32 R_00371958[2] asm("str_d_heft_score") __attribute__((aligned(4))) = { 0x6425, 0x0 };
extern const u32 R_00371960[2] asm("D_00371960") __attribute__((aligned(4))) = { 0x1f001e, 0x20 };
extern const u32 R_00371968[4] asm("D_00371968") __attribute__((aligned(4))) = { 0x20000, 0x30001, 0x40005, 0x0 };
extern const u32 R_00371978[2] asm("D_00371978") __attribute__((aligned(4))) = { 0x140013, 0x15 };
extern const u32 R_00371980[2] asm("D_00371980") __attribute__((aligned(4))) = { 0x3a0039, 0x3b };
extern const u32 R_00371988[2] asm("D_00371988") __attribute__((aligned(4))) = { 0x3d003c, 0x3e };
extern const u32 R_00371990[2] asm("D_00371990") __attribute__((aligned(4))) = { 0x40003f, 0x41 };
extern const u32 R_00371998[2] asm("D_00371998") __attribute__((aligned(4))) = { 0x230022, 0x24 };
extern const u32 R_003719a0[18] asm("D_003719a0") __attribute__((aligned(4))) = { 0x50004, 0xffff0006, 0x10000, 0x20003, 0xf840301, 0xf870f86, 0xf8e0f88, 0xffffffff, 0xffffffff, 0x50004, 0xffff0006, 0x10000, 0x20003, 0xf850300, 0xf8a0f89, 0xf8e0f8b, 0xffffff01, 0xffffffff };
extern const u32 R_003719e8[25] asm("heft_sel_options") __attribute__((aligned(4))) = { 0x340033, 0xffff0035, 0x310030, 0xffff0032, 0xf8c0200, 0x0, 0xf8f0000, 0xffffffff, 0xffffffff, 0x340033, 0xffff0035, 0x310030, 0xffff0032, 0xf8d0201, 0x0, 0xf8f0000, 0xffffffff, 0xffffffff, 0x635f6568, 0x6c322e6f, 0x64, 0x0, 0x635f6568, 0x322e326f, 0x646c };
}  // namespace r00371954

// 00245968 (was src/anon/batch_w3753_g.cpp)
namespace n00245968 {
struct VO;
typedef void (*VFn6)(VO*, s32, s32, s32, s32, s32, s32);
struct VO { void** vt; };
struct Hd { u8 pad[8]; u32 f8; };
s32 func_00246840(void) asm("func_00246840");
VO* func_00287dc0(void) asm("func_00287dc0");
void func_0023d808(VO*, s32) asm("func_0023d808");
void func_0023e858(VO*, s32, f32) asm("func_0023e858");
void func_0023e8b8(VO*, s32, f32) asm("func_0023e8b8");
void func_0023e8d8(VO*, s32, f32) asm("func_0023e8d8");
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_0023e9b0(VO*, s32, u32) asm("func_0023e9b0");
void func_0023e690(VO*, s32, s32, s32) asm("func_0023e690");
extern Hd* heco_help_msg asm("heco_help_msg");
static inline void SetXyz(VO* p, f32 a, f32 b, f32 c) {
    func_0023e858(p, 0, a);
    func_0023e8b8(p, 0, b);
    func_0023e8d8(p, 0, c);
}
// Creates the HECO pause menu 3D model object with one of two layouts (by a menu mode
// check) and links its help message.
/*TARGET 00245968*/
void Tz__HECO__CreateObj(void) asm("Tz__HECO__CreateObj");
void Tz__HECO__CreateObj(void) {
    s32 id, x, y;
    f32 f;
    if (func_00246840()) {
        id = 1106; f = -149.0f; x = 204; y = 386;
    } else {
        id = 1105; f = -626.0f; x = 177; y = 163;
    }
    VO* o = func_00287dc0();
    func_0023d808(o, 30008);
    ((VFn6)o->vt[6])(o, 0, id | 0x20000000, 134, 2, x, y);
    SetXyz(o, f, 0.0f, 22.0f);
    Hd* h = heco_help_msg;
    dk_obj2d_is_registered(h->f8);
    u32 v = h->f8;
    func_0023e9b0(o, 0, v);
    func_0023e690(o, 0, 135, -1);
}
}  // namespace n00245968

// 00245a90 (was src/anon/batch_w97.cpp)
namespace n00245a90 {
// ---- 00245a90
struct Ent245 { u8 f0[8]; u8 f8[8]; s8 active; u8 pad17; u16 f18; u8 pad20[16]; };
extern Ent245 heco_sel_options[] asm("heco_sel_options");
extern u32 heco_sel asm("heco_sel");
extern u32 heco_layout asm("heco_layout");
extern u32 heco_help_msg asm("heco_help_msg");
void Tz__Select__SetItem(u32, s32, s32, s32, u32, u16, Ent245*, u8*) asm("Tz__Select__SetItem");
u8* func_002891b8(u32, s32) asm("func_002891b8");
u32 func_0023aa78(u8*) asm("func_0023aa78");
void Tz__Select__SetExOffset(u32, s32, u32, s32) asm("Tz__Select__SetExOffset");
u32 func_0023aa98(u8*) asm("func_0023aa98");
u32 Tz__MenuUtil__GetAlignType(u32) asm("Tz__MenuUtil__GetAlignType");
// mod10_classify_012
u32 func_0028ddd8(u32) asm("func_0028ddd8");
void func_001395f8(u8*) asm("func_001395f8");
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32) asm("Tz__Select__SetCurrent");
void func_002b4388(u32, Ent245*, s32) asm("func_002b4388");
// Sets up the HECO option select list: sets up the two options with their layout text,
// offsets, alignment and font, selects the one marked as default and shows its help
// text.
/*TARGET 00245a90*/
void Tz__HECO__SetupSel(void) asm("Tz__HECO__SetupSel");
void Tz__HECO__SetupSel(void) {
    s32 sel = 0;
    u32 off = 0;
    for (s32 i = 0; i < 2; i++) {
        Ent245* e = (Ent245*)(off + (u32)heco_sel_options);
        if (e->active) sel = i;
        Tz__Select__SetItem(heco_sel, i, 0, 0, heco_layout, e->f18, e, (u8*)(off + (u32)heco_sel_options[0].f8));
        off += 36;
        u8* m = func_002891b8(heco_sel, i);
        Tz__Select__SetExOffset(heco_sel, i, func_0023aa78((u8*)&((DkSprite*)m)->seq), 0);
        u32 h = func_0023aa98((u8*)&((DkSprite*)m)->seq);
        ((DkSpriteMessage*)m)->align_type = Tz__MenuUtil__GetAlignType(h);
        ((DkSpriteMessage*)m)->font_type = func_0028ddd8(h);
        func_001395f8(m);
    }
    Tz__Select__SetCurrent(heco_sel, sel, 1, 0, 2);
    func_002b4388(heco_help_msg, &heco_sel_options[sel], 0);
}
}  // namespace n00245a90

// 00245be8 (was src/anon/batch_w86.cpp)
namespace n00245be8 {
struct Info { u8 p0[4]; s16 anim; };
extern void* heco_layout asm("heco_layout");
extern void* heco_top_sel asm("heco_top_sel");
extern void* heco_item_info_layout asm("heco_item_info_layout");
extern void* D_0035ed2c asm("D_0035ed2c");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0023f0c0(void*) asm("func_0023f0c0");
void func_0023f070(void*, s32, s32) asm("func_0023f070");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028ab20(void*) asm("func_0028ab20");
void* func_002891e8(void*) asm("func_002891e8");
void* heco_nth_enabled_index(void*) asm("heco_nth_enabled_index");
Info* heco_get_item_info(void*) asm("heco_get_item_info");
// HECO menu per frame update: runs the top list cursor and updates the item info window
// for the selected entry.
/*TARGET 00245be8*/
void Tz__HECO__LoopAll(void) asm("Tz__HECO__LoopAll");
void Tz__HECO__LoopAll(void)
{
    if (dk_obj2d_is_registered(heco_layout) && func_0023f0c0(heco_layout) != 32) func_0023f070(heco_layout, 32, -1);
    if (func_0028acc8(heco_top_sel)) {
        func_0028ab20(heco_top_sel);
        Info* in = heco_get_item_info(heco_nth_enabled_index(func_002891e8(heco_top_sel)));
        if (dk_obj2d_is_registered(heco_item_info_layout) && func_0023f0c0(heco_item_info_layout) != in->anim) func_0023f070(heco_item_info_layout, in->anim, -1);
    }
    if (dk_obj2d_is_registered(D_0035ed2c) && func_0023f0c0(D_0035ed2c) != 35) func_0023f070(D_0035ed2c, 35, -1);
}
}  // namespace n00245be8

// 00245ce8 (was src/anon/batch_w89.cpp)
namespace n00245ce8 {
struct VObj { void (**vt)(VObj*); };
extern VObj* heco_layout asm("heco_layout");
extern VObj* D_0035ed2c asm("D_0035ed2c");
extern VObj* heco_item_info_layout asm("heco_item_info_layout");
extern void* heco_top_sel asm("heco_top_sel");
extern void* heco_sel asm("heco_sel");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_0028acc8(void*) asm("func_0028acc8");
void func_0028abe0(void*) asm("func_0028abe0");
void heco_update_sprites(void) asm("heco_update_sprites");
u32 func_00287dc0(void) asm("func_00287dc0");
void Tz__MenuObj__DestroyObj(u32) asm("Tz__MenuObj__DestroyObj");
void heco_leave_new_marks(void) asm("heco_leave_new_marks");
// HECO menu: closes every layout and list of the menu that is still shown.
/*TARGET 00245ce8*/
void Tz__HECO__LeaveAll(void) asm("Tz__HECO__LeaveAll");
void Tz__HECO__LeaveAll(void) {
    if (dk_obj2d_is_registered(heco_layout)) heco_layout->vt[5](heco_layout);
    if (dk_obj2d_is_registered(heco_item_info_layout)) heco_item_info_layout->vt[5](heco_item_info_layout);
    if (dk_obj2d_is_registered(D_0035ed2c)) D_0035ed2c->vt[5](D_0035ed2c);
    if (func_0028acc8(heco_top_sel)) func_0028abe0(heco_top_sel);
    if (func_0028acc8(heco_sel)) func_0028abe0(heco_sel);
    heco_update_sprites();
    Tz__MenuObj__DestroyObj(func_00287dc0());
    heco_leave_new_marks();
}
}  // namespace n00245ce8

// 00245dc0 (was unwritten gap: pause callback)
namespace n00245dc0 {
extern u8 D_0035ed3c asm("D_0035ed3c");
void func_00245dc0(void) asm("func_00245dc0");
void func_00245dc0(void) { D_0035ed3c = 0; }
}  // namespace n00245dc0

// 00245dd0 (was src/anon/batch_w1579_g.cpp)
namespace n00245dd0 {
extern s32 heco_top_sel asm("heco_top_sel");
extern s32 heco_sel asm("heco_sel");
extern s32 heco_layout asm("heco_layout");
extern s32 D_0035ed2c asm("D_0035ed2c");
extern s32 heco_item_info_layout asm("heco_item_info_layout");
s32 func_00287bc0(void) asm("func_00287bc0");
void Tz__MenuBase__SaveMode(void) asm("Tz__MenuBase__SaveMode");
void heco_clear_select_items(void) asm("heco_clear_select_items");
s32 func_00287db0(void) asm("func_00287db0");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
void heco_update_sprites(void) asm("heco_update_sprites");
void MENU__pauseExit(void) asm("MENU__pauseExit");
void Tz__HECO__CtrlSel(void) asm("Tz__HECO__CtrlSel");
void Tz__HECO__CtrlTop(void) asm("Tz__HECO__CtrlTop");
// HECO pause menu control: runs the top or select page by mode; when closing, waits
// until all its parts are gone, then leaves the pause menu and returns 1.
/*TARGET 00245dd0*/
u32 Tz__HECO__Control(void) asm("Tz__HECO__Control");
u32 Tz__HECO__Control(void) {
    s32 mode = func_00287bc0();
    Tz__MenuBase__SaveMode();
    heco_clear_select_items();
    if (func_00287db0() != 0) {
        if (func_0028acc8(heco_top_sel) == 0 && func_0028acc8(heco_sel) == 0 && dk_obj2d_is_registered(heco_layout) == 0 && dk_obj2d_is_registered(D_0035ed2c) == 0 && dk_obj2d_is_registered(heco_item_info_layout) == 0) {
            heco_update_sprites();
            MENU__pauseExit();
            return 1;
        }
        return 0;
    }
    switch (mode) {
    case 0: Tz__HECO__CtrlTop(); break;
    case 1: Tz__HECO__CtrlSel(); break;
    }
    return 0;
}
}  // namespace n00245dd0

// 00245eb8 (was src/anon/batch_wcx2.cpp)
namespace n00245eb8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// --------------------
extern u32 heco_top_sel asm("heco_top_sel");
extern u8 D_0035ed3c asm("D_0035ed3c");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x9401(s32) asm("select_update_input");
s32 func_00289310_x9402(s32) asm("func_00289310");
s32 func_0028ae28_x9403(s32, s32) asm("func_0028ae28");
void Tz__HECO__LoopAll() asm("Tz__HECO__LoopAll");
void func_00287c90(s32) asm("func_00287c90");
void Tz__HECO__CreateNewMark() asm("Tz__HECO__CreateNewMark");
void func_00287df0_x9407(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 Tz__HECO__MoveMaker(s32) asm("Tz__HECO__MoveMaker");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__HECO__UpdateMaker(s32) asm("Tz__HECO__UpdateMaker");
void queue_push_word() asm("queue_push_word");
void func_002535b0(s32) asm("func_002535b0");
void func_00288658(s32, s32) asm("func_00288658");
void Tz__HECO__LeaveAll() asm("Tz__HECO__LeaveAll");
void Tz__MenuBasic__StartFade(void (*)()) asm("Tz__MenuBasic__StartFade");
void func_00287da0() asm("func_00287da0");
void Tz__HECO__SetupSel() asm("Tz__HECO__SetupSel");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
// Control step of the top page of the HECO (Hercules Colosseum) menu: moves the cursor,
// updates the new marks and opens the chosen entry.
/*TARGET 00245eb8*/
void Tz__HECO__CtrlTop() asm("Tz__HECO__CtrlTop");
void Tz__HECO__CtrlTop() {
    s32 a = func_00287cd0();
    s32 r = func_00289380_x9401(heco_top_sel);
    if (D_0035ed3c) return;
    if (r != -1 || func_00289310_x9402(heco_top_sel)) {
        if (!func_0028ae28_x9403(heco_top_sel, 0)) Tz__HECO__LoopAll();
    }
    if (!a && func_0028ae28_x9403(heco_top_sel, 0)) {
        func_00287c90(1);
        Tz__HECO__CreateNewMark();
    }
    if (r != -13 && r != -12) func_00287df0_x9407(r, func_00289310_x9402(heco_top_sel), 1, 0, 1);
    switch (r) {
    case -6:
        queue_push_word();
        func_002535b0(3);
        func_00288658(2, 101);
        Tz__MenuBasic__StartFade(Tz__HECO__LeaveAll);
    case -4: case -2:
        func_00287da0();
        break;
    case -13: case -12:
        if (Tz__HECO__MoveMaker(r == -12)) {
            func_00242618(7, 1);
            Tz__HECO__UpdateMaker(0);
        }
        break;
    case -11: case -10: case -9: case -8: case -7: case -5: case -3: case -1:
        break;
    case 0: case 1: case 2: case 3:
        Tz__HECO__SetupSel();
        func_00287bd0(1, 0);
        func_00287cc0(0);
        break;
    }
}
}  // namespace n00245eb8

// 00246070 (was src/anon/batch_wcx2.cpp)
namespace n00246070 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
// --------------------
struct S246070 { u8 b[26]; u16 h26; u8 c[8]; };
extern s32 D_0035ed24_246 asm("heco_sel");
extern s32 D_0035ed20_246 asm("heco_top_sel");
extern s32 D_0035ed38_246 asm("heco_help_msg");
extern u8* D_0035ed40_246 asm("heco_sel_info");
extern u8 heco_menu_flag_table0[] asm("heco_menu_flag_table0");
extern u8 heco_menu_flag_table1[] asm("heco_menu_flag_table1");
s32 func_00287cd0() asm("func_00287cd0");
s32 func_00289380_x10618(s32) asm("select_update_input");
s32 func_0028acc8_x10619(s32) asm("func_0028acc8");
s32 func_00289310_x10620(s32) asm("func_00289310");
void func_0028abe0_x10621(s32) asm("func_0028abe0");
u8* heco_get_pos_table() asm("heco_get_pos_table");
s32 func_002891e8_x10623(s32) asm("func_002891e8");
s32 heco_nth_enabled_index(s32) asm("heco_nth_enabled_index");
s32 heco_entry_is_complete(s32) asm("heco_entry_is_complete");
s32 func_00246840() asm("func_00246840");
void func_002b4388_x10627(s32, void*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32) asm("func_00287bd0");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_0028ae28_x10630(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10631(s32) asm("func_0028ab20");
void func_00287c90(s32) asm("func_00287c90");
void func_00287df0_x10633(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32) asm("func_0028aa40");
void func_002468e8(s32, s32) asm("func_002468e8");
void YS__HE_COLOSSEUM__Start() asm("YS__HE_COLOSSEUM__Start");
void func_00287da0() asm("func_00287da0");
// Control loop of the HECO menu selection: reads input, moves the cursor through the
// enabled entries and runs the chosen one.
/*TARGET 00246070*/
void Tz__HECO__CtrlSel() asm("Tz__HECO__CtrlSel");
void Tz__HECO__CtrlSel() {
    s32 n;
    s32 a = func_00287cd0();
    s32 r = func_00289380_x10618(D_0035ed24_246);
    if (a == 2) {
        if (func_0028acc8_x10619(D_0035ed24_246)) {
            if (r != -1 || func_00289310_x10620(D_0035ed24_246)) func_0028abe0_x10621(D_0035ed24_246);
            return;
        }
        u8* base = heco_get_pos_table();
        n = func_002891e8_x10623(D_0035ed20_246);
        S246070 tmp = *(S246070*)(heco_nth_enabled_index(n) * 36 + (u32)base);
        if (heco_entry_is_complete(n)) {
            s32 k = heco_nth_enabled_index(n);
            u8 v = (func_00246840() ? heco_menu_flag_table1 : heco_menu_flag_table0)[k];
            tmp.h26 = v == 7 ? 4044 : 4045;
        }
        func_002b4388_x10627(D_0035ed38_246, &tmp, 0);
        func_00287bd0(0, 0);
        func_00287cc0(1);
        return;
    }
    if (r != -1 || func_00289310_x10620(D_0035ed24_246)) {
        if (!func_0028ae28_x10630(D_0035ed24_246, 0)) func_0028ab20_x10631(D_0035ed24_246);
    }
    if (!a && func_0028ae28_x10630(D_0035ed24_246, 0)) func_00287c90(1);
    func_00287df0_x10633(r, func_00289310_x10620(D_0035ed24_246), 0, 0, 1);
    switch (r) {
    case -2: case 1:
        func_0028aa40(D_0035ed24_246);
        func_00287c90(1);
        break;
    case 0: {
        n = func_002891e8_x10623(D_0035ed20_246);
        func_002468e8(heco_nth_enabled_index(n), ((TzHecoWork*)((u32)n + (u32)D_0035ed40_246))->field_3948[0] + 1);
        YS__HE_COLOSSEUM__Start();
        func_00287da0();
        break;
    }
    case -4: case -3: case -1:
        break;
    }
}
}  // namespace n00246070

// 00246328 (was src/anon/batch_w8010.cpp)
namespace n00246328 {
// ---- 00246328
extern s32 heco_top_sel asm("heco_top_sel");
extern s32 heco_sel asm("heco_sel");
extern s32 heco_layout asm("heco_layout");
extern s32 D_0035ed2c asm("D_0035ed2c");
extern s32 heco_item_info_layout asm("heco_item_info_layout");
extern s32 heco_sel_info asm("heco_sel_info");
s32 func_00287bc0(void) asm("func_00287bc0");
s32 func_00287db0(void) asm("func_00287db0");
s32 func_002887c8(void) asm("func_002887c8");
void func_0028dae0(s32, s32) asm("func_0028dae0");
void func_0028dac8(s32, s32) asm("func_0028dac8");
s32 func_0028acc8(s32) asm("func_0028acc8");
s32 func_0028acb8(s32) asm("func_0028acb8");
void func_0028aa40(s32) asm("func_0028aa40");
s32 dk_obj2d_is_registered(s32) asm("dk_obj2d_is_registered");
s32 func_002891e8(s32) asm("func_002891e8");
s16* heco_get_item_info(s32) asm("heco_get_item_info");
void heco_leave_new_marks(void) asm("heco_leave_new_marks");
void heco_clear_select_items(void) asm("heco_clear_select_items");
void Tz__HECO__DrawSelector(s32, s32, s32) asm("Tz__HECO__DrawSelector");
struct NoTail246328 { ~NoTail246328() {} };
// Draws the HECO pause screen: its selector, items and info.
/*TARGET 00246328*/
void Tz__HECO__Draw(void) asm("Tz__HECO__Draw");
void Tz__HECO__Draw(void)
{
    NoTail246328 nt;
    s32 on = func_00287bc0();
    s32 t = func_00287db0();
    if (t) {
        if (!func_002887c8()) {
            func_0028dae0(heco_layout, 31);
            if (func_0028acc8(heco_top_sel) && dk_obj2d_is_registered(heco_item_info_layout))
                func_0028dae0(heco_item_info_layout, heco_get_item_info(func_002891e8(heco_top_sel))[1]);
            func_0028dae0(D_0035ed2c, 34);
            if (func_0028acc8(heco_top_sel) && !func_0028acb8(heco_top_sel)) func_0028aa40(heco_top_sel);
            if (func_0028acc8(heco_sel) && !func_0028acb8(heco_sel)) func_0028aa40(heco_sel);
        }
        func_0028dac8(heco_sel_info, 76);
        heco_leave_new_marks();
    }
    heco_clear_select_items();
    t = func_00287db0();
    if (!t) {
        s32 a = !on ? heco_top_sel : heco_sel;
        t = on != 0;
        Tz__HECO__DrawSelector(a, on, t);
    }
}
}  // namespace n00246328

// 00246490 (was src/anon/batch_w2406.cpp)
namespace n00246490 {
struct Msg246 { u8 pad[26]; s16 id; u8 pad2[8]; };
struct Ent246 { u8 pad[4]; s16 f4; };
extern s32 heco_item_info_layout asm("heco_item_info_layout");
extern s32 heco_help_msg asm("heco_help_msg");
extern Msg246 heco_sel_options[] asm("heco_sel_options");
extern u8 heco_menu_flag_table0[] asm("heco_menu_flag_table0");
extern u8 heco_menu_flag_table1[] asm("heco_menu_flag_table1");
s32 func_00287cd0(s32) asm("func_00287cd0");
s32 func_00289310(s32) asm("func_00289310");
s32 func_002891e8(s32) asm("func_002891e8");
void func_002890e0(s32, s32, s32, s32, s32) asm("func_002890e0");
void Tz__Select__SetSeqNum(s32, s32, s32, s32, s32, s32, s32) asm("Tz__Select__SetSeqNum");
s32 heco_nth_enabled_index(s32) asm("heco_nth_enabled_index");
Ent246* heco_get_item_info(s32) asm("heco_get_item_info");
void func_0023f070(s32, s32, s32) asm("func_0023f070");
void Tz__HECO__UpdateMaker(s32) asm("Tz__HECO__UpdateMaker");
void heco_mark_current_seen(void) asm("heco_mark_current_seen");
Msg246* heco_get_pos_table(void) asm("heco_get_pos_table");
s32 heco_entry_is_complete(s32) asm("heco_entry_is_complete");
s32 func_00246840(void) asm("func_00246840");
void func_002b4388(s32, void*, s32) asm("func_002b4388");
static inline u8 w2406_menuFlag(s32 k) { if (func_00246840()) return heco_menu_flag_table1[k]; return heco_menu_flag_table0[k]; }
// Draws the selector of the HECO (Hercules Colosseum) menu: sets each item's sequence
// number, its marker and the cursor.
/*TARGET 00246490*/
void Tz__HECO__DrawSelector(s32 a, s32 b) asm("Tz__HECO__DrawSelector");
void Tz__HECO__DrawSelector(s32 a, s32 b) {
    Msg246 m;
    s32 sel;
    if (func_00287cd0(a) != 1) return;
    if (func_00289310(a) == 0) return;
    sel = func_002891e8(a);
    func_002890e0(a, 1, 2, 0, -1);
    Tz__Select__SetSeqNum(a, sel, 1, 1, 2, 0, -1);
    s32 nb = b == 0;
    if (nb) {
        func_0023f070(heco_item_info_layout, heco_get_item_info(heco_nth_enabled_index(sel))->f4, -1);
        Tz__HECO__UpdateMaker(1);
        heco_mark_current_seen();
    }
    Msg246* l;
    s32 i;
    if (b == 0) {
        l = heco_get_pos_table();
        i = heco_nth_enabled_index(sel);
        m = l[i];
    } else {
        l = heco_sel_options;
        i = sel;
        m = l[i];
    }
    if (b == 0 && heco_entry_is_complete(sel)) {
        s32 k = heco_nth_enabled_index(sel);
        s32 c = w2406_menuFlag(k) != 7;
        m.id = c + 4044;
    }
    func_002b4388(heco_help_msg, &m, 0);
}
}  // namespace n00246490

// 00246708 (was src/anon/batch_wcx.cpp)
namespace n00246708 {
extern u8* heco_top_sel asm("heco_top_sel");
extern u8* heco_sel asm("heco_sel");
s32 func_002892f8(u8*) asm("func_002892f8");
s32 func_0028acc8(u8*) asm("func_0028acc8");
void select_clear_items(u8*) asm("select_clear_items");
// Clears the items of the HECO menu selections that are not active.
/*TARGET 00246708*/
void heco_clear_select_items(void) asm("heco_clear_select_items");
void heco_clear_select_items(void)
{
    if (heco_top_sel) {
        s32 a = func_002892f8(heco_top_sel);
        if (!func_0028acc8(heco_top_sel) && a) select_clear_items(heco_top_sel);
    }
    if (heco_sel) {
        s32 a = func_002892f8(heco_sel);
        if (!func_0028acc8(heco_sel) && a) select_clear_items(heco_sel);
    }
}
}  // namespace n00246708

// 002467b8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002467b8 {
extern u32 heco_top_sel asm("heco_top_sel");
void save_stack_push(...) asm("save_stack_push");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
u32 func_002891e8(...) asm("func_002891e8");
// Pushes the menu cursor position onto the save stack.
/*TARGET 002467b8*/
void queue_push_word() asm("_Z15queue_push_wordv");
void queue_push_word() {  // queue_push_word
    global_flag_nonzero();  // global_flag_nonzero
    u32 v0 = func_002891e8(heco_top_sel);
    save_stack_push(&v0, 4);
}
}  // namespace n002467b8

// 002467f0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002467f0 {
extern u32 heco_top_sel asm("heco_top_sel");
void save_stack_pop(...) asm("save_stack_pop");
u32 global_flag_nonzero(...) asm("global_flag_nonzero");
void Tz__Select__SetCurrent(...) asm("Tz__Select__SetCurrent");
// Restores the saved list cursor position from the save stack, if one was pushed.
/*TARGET 002467f0*/
void heco_pop_cursor_pos() asm("_Z19heco_pop_cursor_posv");
void heco_pop_cursor_pos() {
    u32 sp0;
    if (global_flag_nonzero() != 0) {  // global_flag_nonzero
        save_stack_pop(&sp0);
        Tz__Select__SetCurrent(heco_top_sel, sp0, 0, (u32)-1, (u32)-1);
        global_flag_nonzero();  // global_flag_nonzero
    }
}
}  // namespace n002467f0

// 00246840 (was src/tozawa/sub_menu.cpp)
namespace Tz { // method 00246840
u32 submenu_get_current_id(...) asm("submenu_get_current_id");
// Returns 1 when the submenu call signal is 0x16.
/*TARGET 00246840*/
u32 SubMenu::GetCallSignal() {
    u32 result = submenu_get_current_id();
    result = (u32)(result ^ 0x0016u);
    result = ((u32)result < 0x00000001u);
    return result;
}
}  // Tz

// 00246868 (was src/anon/tiny_auto80_queue.cpp)
namespace n00246868 {
u32 func_00246840(...) asm("func_00246840");
extern u8 heco_pos_table0 asm("heco_pos_table0");
extern u8 heco_pos_table1 asm("heco_pos_table1");
// HECO menu: returns the position table for the current page.
/*TARGET 00246868*/
u32 heco_get_pos_table(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z18heco_get_pos_tablejjjjjjjj");
u32 heco_get_pos_table(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00246840)();
    r15 = (u32)&heco_pos_table1;
    if (r2 == 0u) {
    r15 = (u32)&heco_pos_table0;
    }
    r2 = r15;
    return r2;
}
}  // namespace n00246868

// 002468a0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002468a0 {
extern u8  heco_item_info_table0 asm("heco_item_info_table0");
extern u8  heco_item_info_table1 asm("heco_item_info_table1");
u32 func_00246840(...) asm("func_00246840");
// Returns the item info record (6 bytes each) from one of two tables, chosen by a check on the item.
/*TARGET 002468a0*/
u32 heco_get_item_info(u32 a0) asm("_Z18heco_get_item_infoj");
u32 heco_get_item_info(u32 a0) {
    u32 s0 = a0;
    if (func_00246840(s0) != 0) {
        return (u32)((u8*)&heco_item_info_table1 + s0 * 6);
    }
    return (u32)((u8*)&heco_item_info_table0 + s0 * 6);
}
}  // namespace n002468a0

// 002468e8 (was src/anon/auto80_199_queue.cpp)
namespace n002468e8 {
// Jumps to the map for entry `a0` (picked from one of two tables) at entrance `a1`.
/*TARGET 002468e8*/
void func_002468e8(u32 a0, u32 a1) asm("_Z13func_002468e8jj");
void func_002468e8(u32 a0, u32 a1) {
    u8 sp_buf[16];
    u8 v;

    if (func_00246840(a0) == 0) {
        v = *((u8*)((u32)&D_00371c98 + a0));
    } else {
        v = *((u8*)((u32)&D_00371ca0 + a0));
    }

    area_jump_target_build(sp_buf, v, -1);
    sp_buf[2] = a1;
    AREA__MapJump(sp_buf, 1, 0, 0, 12);
}
}  // namespace n002468e8

// 00246968 (was src/anon/batch_w17.cpp)
namespace n00246968 {
u8* heco_get_pos_table(s32) asm("heco_get_pos_table");
u8 func_001a6d08(s32) asm("func_001a6d08");
u8 Cur2SelPos(s32 i) asm("_ZN2Tz4HECO10Cur2SelPosEi");
/*TARGET 00246968*/
u8 Cur2SelPos(s32 i) asm("_ZN2Tz4HECO10Cur2SelPosEi");
u8 Cur2SelPos(s32 i) {
    u8* v = heco_get_pos_table(i);
    return func_001a6d08(((TzHecoPos*)v)[i].sel_pos);
}
}  // namespace n00246968

// 002469a0 (was src/anon/auto80_199_queue.cpp)
namespace n002469a0 {
// Returns the index (0-3) of the `a0`-th enabled HECO entry.
/*TARGET 002469a0*/
u32 heco_nth_enabled_index(u32 a0) asm("_Z22heco_nth_enabled_indexj");
u32 heco_nth_enabled_index(u32 a0) {
    s32 result = 0;
    s32 s1 = 0;

    while (result < 4) {
        if (func_00246968(result) != 0) {
            if (s1 == a0) {
                s1 = s1 + 1;
                break;
            }
            s1 = s1 + 1;
        }
        result = result + 1;
    }

    return (u32)result;
}
}  // namespace n002469a0

// 00246a08 (was src/anon/auto80_199_queue.cpp)
namespace n00246a08 {
// Returns 1 if func_00276c18() is set or any of the 4 entries listed for the current world pause
// screen has state 2 or more; else 0.
/*TARGET 00246a08*/
u32 heco_has_open_entry(void) asm("_Z19heco_has_open_entryv");
u32 heco_has_open_entry(void) {
    if (func_00276c18() != 0) {
        return 1;
    }

    u32 result = 0;
    s32 s0 = 0;
    while (s0 < 4) {
        u32 a0;
        if (func_00246840() != 0) {
            a0 = *((u8*)((u32)&heco_menu_flag_table1 + s0));
        } else {
            a0 = *((u8*)((u32)&heco_menu_flag_table0 + s0));
        }

        u8* p = func_001d56c8(a0);
        if ((u32)p[0] >= 2) {
            result = 1;
            break;
        }
        s0 = s0 + 1;
    }
    return result;
}
}  // namespace n00246a08

// 00246ab8 (was src/anon/batch_w2466_nsa.cpp)
namespace n00246ab8 {
struct O6ab8 {
    u8 pad[24];
    u8 sub[384];
    u32 f198;
    u8 pad19c[20];
    s32 f1b0;
};
struct Q6ab8 { u8 d[408]; };
struct R6ab8 { u8 d[32]; };
struct M6ab8 {
    O6ab8 o[18];
    Q6ab8 q[16];
    R6ab8 r[9];
};
union U6ab8 { M6ab8* p; s32 i; u32 u; };
extern U6ab8 heco_sel_info asm("heco_sel_info");
extern void* heco_top_sel asm("heco_top_sel");
extern s32 heco_layout asm("heco_layout");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s16 D_00371cc8[] asm("D_00371cc8");
void memset(void*, s32, s32) asm("memset");
s32 func_00246968(s32) asm("func_00246968");
void* func_002891b8(void*, s32) asm("func_002891b8");
s32 func_002891e8(void*) asm("func_002891e8");
void func_0028d8c0(void*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
void func_00139620(void*) asm("func_00139620");
void func_001395f8(void*) asm("func_001395f8");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
s32 func_0023aa18(void*) asm("func_0023aa18");
s32 func_0023aa38(void*) asm("func_0023aa38");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
// Builds the info text rows for the HECO screen's selection list (probably the
// Olympus cups list).
/*TARGET 00246ab8*/
void Tz__HECO__CleateSelInfo(void) asm("Tz__HECO__CleateSelInfo");
void Tz__HECO__CleateSelInfo(void) {
    s32 i;
    s32 j;
    s32 a;
    s32 b;
    s32 r32;
    s16* hp;
    void* obj;
    O6ab8* o;
    Q6ab8* q;
    s32 x;
    s32 y;

    i = 0;
    j = 0;
    memset(&heco_sel_info.p->r[0], 0, 128);
    memset(&heco_sel_info.p->r[4], 0, 128);
    memset(&heco_sel_info.p->r[8], 0, 32);
    a = tz_menu_priority + 1;
    b = tz_menu_priority + 2;
    for (; i < 4; i++) {
        if (func_00246968(i)) {
            r32 = j * 32;
            obj = func_002891b8(heco_top_sel, j);
            q = &heco_sel_info.p->q[j];
            func_0028d8c0(q, a, 0, 0, heco_layout, 30, -1, 0);
            func_0028dcc0(q, obj);
            q = &heco_sel_info.p->q[4 + j];
            func_0028d8c0(q, b, 0, 0, heco_layout, D_00371cc8[i], -1, 0);
            func_0028dcc0(q, &heco_sel_info.p->q[j]);
            o = &heco_sel_info.p->o[2 + j];
            func_0028d980(o, a, 0, 0, heco_layout, 38, -1, -1, 0);
            func_0028dcc0(o, obj);
            func_00139620(o);
            func_001395f8(o);
            o->f198 = YS__MESSAGE__Get(0xcc0a);
            x = func_0023aa18(o->sub);
            y = func_0023aa38(o->sub);
            o = &heco_sel_info.p->o[6 + j];
            func_0028d980(o, a, 0, 0, heco_layout, 96, -1, -1, 0);
            func_0028dcc0(o, &heco_sel_info.p->o[2 + j]);
            func_00139620(o);
            func_001395f8(o);
            func_00138c68(o, x, y);
            o->f198 = (u32)((u8*)heco_sel_info.p + r32) + 14376;
            o->f1b0 = 1;
            o = &heco_sel_info.p->o[10 + j];
            func_0028d980(o, a, 0, 0, heco_layout, 39, -1, -1, 0);
            func_0028dcc0(o, obj);
            func_00139620(o);
            func_001395f8(o);
            o->f1b0 = 2;
            x = func_0023aa18(o->sub);
            y = func_0023aa38(o->sub);
            o = &heco_sel_info.p->o[14 + j];
            func_0028d980(o, a, 0, 0, heco_layout, 96, -1, -1, 0);
            func_0028dcc0(o, &heco_sel_info.p->o[10 + j]);
            func_00139620(o);
            func_001395f8(o);
            func_00138c68(o, x, y);
            o->f198 = (u32)((u8*)heco_sel_info.p + r32) + 14504;
            o->f1b0 = 2;
            q = &heco_sel_info.p->q[12 + j];
            func_0028d8c0(q, a, 0, 0, heco_layout, 96, -1, 0);
            func_0028dcc0(q, obj);
            q = &heco_sel_info.p->q[8 + j];
            func_0028d8c0(q, b, 0, 0, heco_layout, 31, -1, 0);
            func_0028dcc0(q, &heco_sel_info.p->q[j]);
            j++;
        }
    }
    o = &heco_sel_info.p->o[1];
    func_0028d980(o, a + 2, 0, 0, heco_layout, 96, -1, -1, 0);
    func_0028dcc0(o, &heco_sel_info.p->q[8 + func_002891e8(heco_top_sel)]);
    func_00139620(o);
    func_001395f8(o);
    o->f198 = (u32)&heco_sel_info.p->r[8];
    o->f1b0 = 2;
}
}  // namespace n00246ab8

