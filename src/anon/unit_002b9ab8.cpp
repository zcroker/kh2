/*
 * System overview: the game-side sound system (SOUND).
 * What it does in the game: loads and clears the sound effect banks per world, area, field and
 * Gummi Ship mode, plays and stops BGM (with fades), plays sound effects (including 3D and
 * alert sounds), transfers voice data to the IOP and resets after a soft reset.
 * Main functions: SOUND (worldInit/worldClear, areaInit, fieldInit, gumiInit, softResetInit,
 * bgmPlay/bgmStop/bgmFadeOut, setSe, setSeEventBank, sebTransfer, iopVoiceTransfer, calcSe3D),
 * SE_BANK (background, footstep, object and weapon banks), SE3D::init.
 * Connections: dk::BGM and dk::BGSE sit on top of it; the old source was ohori/sound.cpp.
 */
// Linked unit (see linked_units.tsv); one namespace per old matched source.
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>

// 002b9ab8 (was src/anon/tiny.cpp)
namespace n002b9ab8 {
void ssl_set_reverb_depth(void*) asm("_Z20ssl_set_reverb_depthPv");
/*TARGET 002b9ab8*/
// 00290708: moved to src/anon/unit_0028f1e0.cpp
void SslSetReverbDepth(BD_VALUE* bd) asm("_Z17SslSetReverbDepthP8BD_VALUE");
// 00290708: moved to src/anon/unit_0028f1e0.cpp
void SslSetReverbDepth(BD_VALUE* bd) { ssl_set_reverb_depth(bd); }
}  // namespace n002b9ab8

// 002b9ad0 (was src/anon/batch_wcx.cpp)
namespace n002b9ad0 {
// 0x002b2428: definition moved into src/anon/unit_002b1db8.cpp
extern u8 se_bank_table[] asm("se_bank_table");
extern u32 sound_state_stack_depth asm("sound_state_stack_depth");
extern u32 sound_state_stack[3] asm("sound_state_stack");
void ssl_cmd50(s32) asm("ssl_cmd50");
void ssl_set_output_mode(s32) asm("ssl_set_output_mode");
void SslSetReverbDepth(s32) asm("SslSetReverbDepth");
void SOUND__bgmStop(s32) asm("SOUND__bgmStop");
void func_002ba390(void) asm("func_002ba390");
void SE_BANK__setFieldMode(u8*) asm("SE_BANK__setFieldMode");
void SE_BANK__clearField(u8*) asm("SE_BANK__clearField");
void se_bank_reset_slots_2_3(void) asm("se_bank_reset_slots_2_3");
void sound_global_pair_clear(void) asm("sound_global_pair_clear");
void SOUND__resetState(void) asm("_Z17SOUND__resetStatev");
// Resets the sound state: sets output mode and reverb, stops both BGM tracks, puts the
// sound banks into field mode and clears them, and clears the global sound values.
/*TARGET 002b9ad0*/
void SOUND__resetState(void) asm("_Z17SOUND__resetStatev");
void SOUND__resetState(void)
{
    ssl_cmd50(0);
    ssl_set_output_mode(1);
    SslSetReverbDepth(20);
    SOUND__bgmStop(0);
    SOUND__bgmStop(1);
    func_002ba390();
    SE_BANK__setFieldMode(se_bank_table);
    SE_BANK__clearField(se_bank_table);
    se_bank_reset_slots_2_3();
    sound_global_pair_clear();
    sound_state_stack_depth = 0;
    u32* w = sound_state_stack;
    s32 i = 2;
    do {
        *w = 0;
        i--;
        w++;
    } while (i >= 0);
}
}  // namespace n002b9ad0

// 002b9b78 (was src/anon/batch_w24.cpp)
namespace n002b9b78 {
// 0x00280240: definition moved into src/anon/unit_0027f2b0.cpp

extern u8 se_bank_table asm("se_bank_table");
void find_entry12_set_field(void*, s32, s32) asm("find_entry12_set_field");
// find_entry12_set_field
void find_entry12_set_flag(void*, s32) asm("find_entry12_set_flag");
/*TARGET 002b9b78*/
// find_entry12_set_flag
void se_bank_reset_slots_2_3(void) asm("se_bank_reset_slots_2_3");
// find_entry12_set_flag
void se_bank_reset_slots_2_3(void) {
    void* o = &se_bank_table;
    find_entry12_set_field(o, 2, 0);  // find_entry12_set_field
    find_entry12_set_flag(o, 2);  // find_entry12_set_flag
    find_entry12_set_field(o, 3, 999);  // find_entry12_set_field
    find_entry12_set_flag(o, 3);  // find_entry12_set_flag
}
}  // namespace n002b9b78

// 002b9bd0 (was src/anon/batch_w41.cpp)
namespace n002b9bd0 {
void SslInit(u32) asm("SslInit");
void SE3D__init(void) asm("SE3D__init");
void TRANSFER__init(void) asm("TRANSFER__init");
void SOUND__resetState(void) asm("SOUND__resetState");
void SOUND__initCommonSe(void) asm("SOUND__initCommonSe");
void sound_iop_buffer_init(void) asm("sound_iop_buffer_init");
void func_00102788(u32, u32, u32, void (*)(void)) asm("func_00102788");
void func_002b9c60(void) asm("func_002b9c60");
extern u32 D_0032b91c asm("D_0032b91c");
// Sound system setup: starts the sound library, 3D sound, transfers and common sounds,
// and its task.
/*TARGET 002b9bd0*/
void sound_system_init(u32, u32, u32, u32) asm("_Z17sound_system_initjjjj");
void sound_system_init(u32, u32, u32, u32) {
    SslInit(0);
    SE3D__init();
    TRANSFER__init();
    SOUND__resetState();
    SOUND__initCommonSe();
    sound_iop_buffer_init();
    func_00102788(D_0032b91c, 0, 0x7a12a, func_002b9c60);
}
}  // namespace n002b9bd0

// 002b9c30 (was src/anon/tiny_auto80.cpp)
namespace n002b9c30 {
u32 SE3D__init() asm("_Z10SE3D__initv");
u32 func_002bbe30() asm("_Z13func_002bbe30v");
u32 SslInit(u32, u32, u32, u32) asm("_Z7SslInitjjjj");
u32 SOUND__resetState() asm("_Z17SOUND__resetStatev");
/*TARGET 002b9c30*/
// 0x00224b60: definition moved into src/anon/unit_00224780.cpp

u32 SOUND__softResetInit(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20SOUND__softResetInitjjjj");
// 0x00224b60: definition moved into src/anon/unit_00224780.cpp

u32 SOUND__softResetInit(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = (u32)((s32)0u + (1));
    r2 = SslInit(r4, r5, r6, r7);
    r2 = func_002bbe30();
    r2 = SE3D__init();
    return SOUND__resetState();
}
}  // namespace n002b9c30

// 002b9c60 (gap function, never written before)
namespace n002b9c60 {
void SOUND__calcSe3D(void) asm("SOUND__calcSe3D");
void func_002b6ab8(void) asm("func_002b6ab8");
void func_002b9c60(void) asm("func_002b9c60");
void func_002b9c60(void) { SOUND__calcSe3D(); func_002b6ab8(); }
}  // namespace n002b9c60

// 002b9c80 (was src/anon/perm_002b9c80.cpp)
namespace n002b9c80 {
typedef unsigned char u8;
typedef signed int s32;
s32 func_001688c8(void *) asm("func_001688c8");
s32 YS__CACHE_BUFF__FixAlloc(s32) asm("YS__CACHE_BUFF__FixAlloc");
void YS__FILE__Read(void *, s32) asm("YS__FILE__Read");
void SOUND__sebTransfer(s32, s32, s32) asm("SOUND__sebTransfer");
void sound_wave_transfer(s32, s32, s32) asm("sound_wave_transfer");
s32 ssl_transfer_pending_count(void) asm("ssl_transfer_pending_count");
void func_002b6ab8(void) asm("func_002b6ab8");
void func_00170c00(s32) asm("func_00170c00");
extern u8 str_se_se000_seb[] asm("str_se_se000_seb");
extern u8 str_se_se999_seb[] asm("str_se_se999_seb");
extern u8 str_se_wave0000_wd[] asm("str_se_wave0000_wd");
extern u8 str_se_wave0001_wd[] asm("str_se_wave0001_wd");
// Loads the common sound effect bank: allocates a fixed cache buffer, reads the bank
// file and transfers the effects and wave data to the sound chip.
/*TARGET 002b9c80*/
void SOUND__initCommonSe(void) asm("SOUND__initCommonSe");
void SOUND__initCommonSe(void)
{
  s32 new_var;
  s32 size;
  s32 buf;
  s32 p;
  size = func_001688c8(str_se_se000_seb);
  buf = YS__CACHE_BUFF__FixAlloc((size + 0x83f) & (~0x7ff));
  p = (buf + 0x3f) & (~0x3f);
  YS__FILE__Read(str_se_se000_seb, p);
  SOUND__sebTransfer(2, p, size);
  while (ssl_transfer_pending_count())
  {
    func_002b6ab8();
  }

  func_00170c00(buf);
  size = func_001688c8(str_se_se999_seb);
  buf = YS__CACHE_BUFF__FixAlloc((size + 0x83f) & (~0x7ff));
  p = (buf + 0x3f) & (~0x3f);
  YS__FILE__Read(str_se_se999_seb, p);
  SOUND__sebTransfer(3, p, size);
  while (ssl_transfer_pending_count())
  {
    func_002b6ab8();
  }

  func_00170c00(buf);
  size = func_001688c8(str_se_wave0000_wd);
  buf = YS__CACHE_BUFF__FixAlloc((size + 0x83f) & (~0x7ff));
  p = (buf + 0x3f) & (~0x3f);
  YS__FILE__Read(str_se_wave0000_wd, p);
  sound_wave_transfer(2, p, size);
  while (ssl_transfer_pending_count())
  {
    func_002b6ab8();
  }

  func_00170c00(buf);
  size = (new_var = func_001688c8(str_se_wave0001_wd));
  buf = YS__CACHE_BUFF__FixAlloc((size + 0x83f) & (~0x7ff));
  p = (buf + 0x3f) & (~0x3f);
  YS__FILE__Read(str_se_wave0001_wd, p);
  sound_wave_transfer(3, p, new_var);
  while (ssl_transfer_pending_count())
  {
    func_002b6ab8();
  }

  func_00170c00(buf);
}
}  // namespace n002b9c80

// 002b9e80 (was src/anon/batch_w30.cpp)
namespace n002b9e80 {
void ssl_cmd50(u32) asm("ssl_cmd50");
void SE_BANK__setFieldMode(void*) asm("SE_BANK__setFieldMode");
void SE_BANK__clearField(void*) asm("SE_BANK__clearField");
void se_bank_reset_slots_2_3(void) asm("se_bank_reset_slots_2_3");
void func_002ba390(void) asm("func_002ba390");
void SOUND__worldInit(void) asm("SOUND__worldInit");
extern u8 se_bank_table[] asm("se_bank_table");
/*TARGET 002b9e80*/
// 0x002aa048: definition moved into src/anon/unit_002a99c8.cpp

void SOUND__fieldInit(void) asm("SOUND__fieldInit");
// 0x002aa048: definition moved into src/anon/unit_002a99c8.cpp

void SOUND__fieldInit(void) {
    ssl_cmd50(0);
    SE_BANK__setFieldMode(se_bank_table);
    SE_BANK__clearField(se_bank_table);
    se_bank_reset_slots_2_3();
    func_002ba390();
    SOUND__worldInit();
}
}  // namespace n002b9e80

// 002b9ed0 (was src/anon/batch_w30.cpp)
namespace n002b9ed0 {
void SOUND__worldInit(void) asm("SOUND__worldInit");
extern u8 se_bank_table[] asm("se_bank_table");
void SOUND__worldClear(void) asm("SOUND__worldClear");
void SE_BANK__backGroundClear(void*) asm("SE_BANK__backGroundClear");
void SE_BANK__backGroundDestroy(void*) asm("SE_BANK__backGroundDestroy");
void SE_BANK__footStepClear(void*) asm("SE_BANK__footStepClear");
void SE_BANK__footStepDestroy(void*) asm("SE_BANK__footStepDestroy");
void SE_BANK__weaponClear(void*) asm("SE_BANK__weaponClear");
void SE_BANK__weaponDestroy(void*) asm("SE_BANK__weaponDestroy");
// Sound world init: clears the world sounds and the background, footstep and weapon
// sound banks.
/*TARGET 002b9ed0*/
void SOUND__worldInit(void) asm("SOUND__worldInit");
void SOUND__worldInit(void) {
    SOUND__worldClear();
    SE_BANK__backGroundClear(se_bank_table);
    SE_BANK__backGroundDestroy(se_bank_table);
    SE_BANK__footStepClear(se_bank_table);
    SE_BANK__footStepDestroy(se_bank_table);
    SE_BANK__weaponClear(se_bank_table);
    SE_BANK__weaponDestroy(se_bank_table);
}
}  // namespace n002b9ed0

// 002b9f28 (was src/anon/batch_w63.cpp)
namespace n002b9f28 {
void ssl_cmd50(s32) asm("ssl_cmd50");
void func_002bc798(void) asm("func_002bc798");
void SOUND__popState10(void) asm("SOUND__popState10");
void SOUND__destroySeBank(s32) asm("SOUND__destroySeBank");
void SE_BANK__objectClear(void*) asm("SE_BANK__objectClear");
void SE_BANK__objectDestroy(void*) asm("SE_BANK__objectDestroy");
void func_002baa60(void) asm("func_002baa60");
void SOUND__destroyIopVoiceBank(s32) asm("SOUND__destroyIopVoiceBank");
void SOUND__calcSe3D(void) asm("SOUND__calcSe3D");
extern u8 se_bank_table asm("se_bank_table");
/*TARGET 002b9f28*/
// 0x00298e48: definition moved into src/anon/unit_002982f0.cpp

void SOUND__areaInit(u8 a) asm("SOUND__areaInit");
// 0x00298e48: definition moved into src/anon/unit_002982f0.cpp

void SOUND__areaInit(u8 a) {
    if (a) ssl_cmd50(1);
    else ssl_cmd50(0);
    func_002bc798();
    SOUND__popState10();
    SOUND__destroySeBank(2);
    SOUND__destroySeBank(3);
    SE_BANK__objectClear(&se_bank_table);
    SE_BANK__objectDestroy(&se_bank_table);
    func_002baa60();
    SOUND__destroyIopVoiceBank(0);
    SOUND__destroyIopVoiceBank(1);
    SOUND__destroyIopVoiceBank(2);
    SOUND__calcSe3D();
}
}  // namespace n002b9f28

// 002b9fb0 (was src/anon/batch_w58.cpp)
namespace n002b9fb0 {
// 00290960: moved to src/anon/unit_0028f1e0.cpp

void ssl_cmd50(s32) asm("ssl_cmd50");
void func_002bced8(void*) asm("func_002bced8");
void SE_BANK__clearGumi(void*) asm("SE_BANK__clearGumi");
void se_bank_reset_slots_2_3(void) asm("se_bank_reset_slots_2_3");
void func_002ba390(void) asm("func_002ba390");
void func_002bc798(void) asm("func_002bc798");
void SOUND__popState10(void) asm("SOUND__popState10");
void SOUND__destroySeBank(s32) asm("SOUND__destroySeBank");
void func_002baa60(void) asm("func_002baa60");
void SOUND__destroyIopVoiceBank(s32) asm("SOUND__destroyIopVoiceBank");
void SOUND__calcSe3D(void) asm("SOUND__calcSe3D");
extern u8 se_bank_table[] asm("se_bank_table");
// Sound setup for the Gummi Ship: clears the gummi banks, resets slots, restores state
// and destroys the field effect and voice banks.
/*TARGET 002b9fb0*/
void SOUND__gumiInit(void) asm("SOUND__gumiInit");
void SOUND__gumiInit(void) {
    ssl_cmd50(1);
    func_002bced8(se_bank_table);
    SE_BANK__clearGumi(se_bank_table);
    se_bank_reset_slots_2_3();
    func_002ba390();
    func_002bc798();
    SOUND__popState10();
    SOUND__destroySeBank(2);
    SOUND__destroySeBank(3);
    func_002baa60();
    SOUND__destroyIopVoiceBank(0);
    SOUND__destroyIopVoiceBank(1);
    SOUND__destroyIopVoiceBank(2);
    SOUND__calcSe3D();
}
}  // namespace n002b9fb0

// 002ba040 (was src/anon/batch_w37.cpp)
namespace n002ba040 {
// 0x002b2d48: definition moved into src/anon/unit_002b2a18.cpp

extern u8 se_bank_table[] asm("se_bank_table");
void SE_BANK__backGroundClear(void*) asm("SE_BANK__backGroundClear");
void SE_BANK__backGroundDestroy(void*) asm("SE_BANK__backGroundDestroy");
void ssl_clear_bank(u32, s32) asm("ssl_clear_bank");
// Clears and destroys the background sound effect banks.
/*TARGET 002ba040*/
void SOUND__bgSeClear(void) asm("SOUND__bgSeClear");
void SOUND__bgSeClear(void) {
    SE_BANK__backGroundClear(se_bank_table);
    SE_BANK__backGroundDestroy(se_bank_table);
    for (s32 i = 0; i < 2; i++) {
        ssl_clear_bank(2, i + 20);
        ssl_clear_bank(0, i + 20);
    }
}
}  // namespace n002ba040

// 002ba0b0 (was src/anon/batch_w30.cpp)
namespace n002ba0b0 {
extern u8 sound_seb_filename_buf[] asm("sound_seb_filename_buf");
extern u8 sound_seb_filename_fmt[] asm("sound_seb_filename_fmt");
void sprintf(void*, void*, u32) asm("sprintf");
void strlen(void*) asm("strlen");
// Builds the sound effect bank file name for an id in a shared buffer and returns it.
/*TARGET 002ba0b0*/
void* sound_get_seb_filename(u32 a) asm("sound_get_seb_filename");
void* sound_get_seb_filename(u32 a) {
    sprintf(sound_seb_filename_buf, sound_seb_filename_fmt, a);
    strlen(sound_seb_filename_buf);  // strlen
    return sound_seb_filename_buf;
}
}  // namespace n002ba0b0

// 002ba0f8 (was src/anon/batch_w31.cpp)
namespace n002ba0f8 {
void sprintf(char*, const char*, ...) asm("sprintf");
void strlen(char*) asm("strlen");
extern char sound_wave_filename_buf[] asm("sound_wave_filename_buf");
extern char sound_wave_filename_fmt[] asm("sound_wave_filename_fmt");
/*TARGET 002ba0f8*/
// 0x002b1aa0: definition moved into src/anon/unit_002b0950.cpp

char* sound_get_wave_filename(u32 x) asm("sound_get_wave_filename");
// 0x002b1aa0: definition moved into src/anon/unit_002b0950.cpp

char* sound_get_wave_filename(u32 x) {
    sprintf(sound_wave_filename_buf, sound_wave_filename_fmt, x);
    strlen(sound_wave_filename_buf);  // strlen
    return sound_wave_filename_buf;
}
}  // namespace n002ba0f8

// 002ba140 (was src/anon/batch_w210.cpp)
namespace n002ba140 {
u32 SOUND__destroyIopVoiceBank(u32) asm("SOUND__destroyIopVoiceBank");
void ssl_iop_voice_transfer(u32, u32, u32) asm("ssl_iop_voice_transfer");
/*TARGET 002ba140*/
// 0x00271828: definition moved into src/anon/unit_002713c8.cpp

void SOUND__iopVoiceTransfer(u32 a, u32 b, u32 c) asm("SOUND__iopVoiceTransfer");
// 0x00271828: definition moved into src/anon/unit_002713c8.cpp

void SOUND__iopVoiceTransfer(u32 a, u32 b, u32 c) {
    SOUND__destroyIopVoiceBank(a);
    ssl_iop_voice_transfer(a, b, c);
}
}  // namespace n002ba140

// 002ba188 (was src/anon/tiny_wrappers_more.cpp)
namespace n002ba188 {
u32 ssl_wave_transfer(u32, u32, u32, u32) asm("_Z17ssl_wave_transferjjjj");
/*TARGET 002ba188*/
// 0x002a9888: definition moved into src/anon/unit_002a92a0.cpp

u32 sound_wave_transfer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19sound_wave_transferjjjj");
// 0x002a9888: definition moved into src/anon/unit_002a92a0.cpp

u32 sound_wave_transfer(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ssl_wave_transfer(a0, a1, a2, 0x00000000u);
}
}  // namespace n002ba188

// 002ba1a0 (was src/anon/tiny.cpp)
namespace n002ba1a0 {
void ssl_bgm_transfer(void*) asm("_Z16ssl_bgm_transferPv");
/*TARGET 002ba1a0*/
void sound_bgm_transfer(BD_VALUE* bd) asm("_Z18sound_bgm_transferP8BD_VALUE");
void sound_bgm_transfer(BD_VALUE* bd) { ssl_bgm_transfer(bd); }
}  // namespace n002ba1a0

// 002ba1b8 (was src/anon/batch_w57.cpp)
namespace n002ba1b8 {
extern void (**crt_dtors_ptr)() asm("crt_dtors_ptr");
// 0028d660: moved to src/anon/unit_0028c878.cpp

void SOUND__destroySeBank(u32) asm("SOUND__destroySeBank");
void ssl_se_transfer(u32, u32, u32) asm("ssl_se_transfer");
/*TARGET 002ba1b8*/
void SOUND__sebTransfer(u32 a, u32 b, u32 c) asm("SOUND__sebTransfer");
void SOUND__sebTransfer(u32 a, u32 b, u32 c) {
    SOUND__destroySeBank(a);
    ssl_se_transfer(a, b, c);
}
}  // namespace n002ba1b8

// 002ba200 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002ba200 {
u32 transfer_is_busy(u32, u32, u32, u32) asm("_Z16transfer_is_busyjjjj");
/*TARGET 002ba200*/
u32 func_002ba200(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002ba200jjjj");
u32 func_002ba200(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_002baf38)(u32, u32, u32, u32) = transfer_is_busy;
    r2 = fp_call4_002baf38(r4, r5, r6, r7);
    return r2;
}
}  // namespace n002ba200

// 002ba220 (was src/anon/batch_w42.cpp)
namespace n002ba220 {
void ssl_bgm_stop(void) asm("_Z12ssl_bgm_stopjjjj");
// 0x00296b08: definition moved into src/anon/unit_00295d28.cpp

// 002ba220
s32 ssl_bgm_play(u32, u32, u32, u32, u32, u32) asm("ssl_bgm_play");
// Stops the current music and plays new music.
/*TARGET 002ba220*/
s32 SOUND__bgmPlay(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) asm("SOUND__bgmPlay");
s32 SOUND__bgmPlay(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    ssl_bgm_stop();
    return ssl_bgm_play(a, b, c, d, e, f);
}
}  // namespace n002ba220

// 002ba298 (was src/anon/tiny_wrappers_more.cpp)
namespace n002ba298 {
u32 ssl_bgm_stop(u32, u32, u32, u32) asm("_Z12ssl_bgm_stopjjjj");
/*TARGET 002ba298*/
u32 SOUND__bgmStop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14SOUND__bgmStopjjjj");
u32 SOUND__bgmStop(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ssl_bgm_stop(a0, a1, a2, a3);
}
}  // namespace n002ba298

// 002ba2b0 (was src/anon/tiny_wrappers_more.cpp)
namespace n002ba2b0 {
u32 ssl_bgm_fade(u32, u32, u32, u32) asm("_Z12ssl_bgm_fadejjjj");
/*TARGET 002ba2b0*/
u32 SOUND__bgmFadeOut(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17SOUND__bgmFadeOutjjjj");
u32 SOUND__bgmFadeOut(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ssl_bgm_fade(a1, 0x00000000u, a0, a3);
}
}  // namespace n002ba2b0

// 002ba2d0 (was src/anon/tiny.cpp)
namespace n002ba2d0 {
void ssl_bgm_cmd18(void*) asm("_Z13ssl_bgm_cmd18Pv");
/*TARGET 002ba2d0*/
void bd_ssl_bgm_cmd18(BD_VALUE* bd) asm("_Z16bd_ssl_bgm_cmd18P8BD_VALUE");
void bd_ssl_bgm_cmd18(BD_VALUE* bd) { ssl_bgm_cmd18(bd); }
}  // namespace n002ba2d0

// 002ba2e8 (was src/anon/batch_w8.cpp)
namespace n002ba2e8 {
// 0x0028c170: definition moved into src/anon/unit_0028bfc0.cpp

void ssl_se_play(u32, s32, s32, u32, u32) asm("ssl_se_play");
void sound_system_se_play(s32 a, s32 b) asm("_ZN5SOUND12systemSePlayEii");
/*TARGET 002ba2e8*/
void sound_system_se_play(s32 a, s32 b) asm("_ZN5SOUND12systemSePlayEii");
void sound_system_se_play(s32 a, s32 b) {
    ssl_se_play(2, a, b, 16383, 64);
}
}  // namespace n002ba2e8

// 002ba310 (was src/anon/tiny_wrappers_more.cpp)
namespace n002ba310 {
u32 ssl_se_stop(u32, u32, u32, u32) asm("_Z11ssl_se_stopjjjj");
/*TARGET 002ba310*/
u32 sound_system_se_stop(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20sound_system_se_stopjjjj");
u32 sound_system_se_stop(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ssl_se_stop(0x00000002u, a0, a1, a3);
}
}  // namespace n002ba310

// 002ba330 (was src/anon/batch_w2.cpp)
namespace n002ba330 {
void ssl_se_fade(u32, u32, u32, u32, u32) asm("ssl_se_fade");
/*TARGET 002ba330*/
// 0x0029df98: definition moved into src/anon/unit_0029d008.cpp

void sound_se_fade_bank2(u32 a0, u32 a1, u32 a2) asm("sound_se_fade_bank2");
// 0x0029df98: definition moved into src/anon/unit_0029d008.cpp

void sound_se_fade_bank2(u32 a0, u32 a1, u32 a2) {
    ssl_se_fade(2, a0, a2, (u32)-1, a1);
}
}  // namespace n002ba330

// 002ba358 (was src/ohori/sound.cpp)
namespace n002ba358 {
u32 isSeAlertPlay() asm("_ZN5SOUND13isSeAlertPlayEv");
/*TARGET 002ba358*/
u32 isSeAlertPlay() asm("_ZN5SOUND13isSeAlertPlayEv");
extern u8 se_alert_play asm("se_alert_play");
u32 isSeAlertPlay() {
    return (u32)se_alert_play;
}
}  // namespace n002ba358

// 002ba368 (was src/anon/tiny_wrappers_imp.cpp)
namespace n002ba368 {
u32 func_002ba2e8(u32, u32, u32, u32) asm("_Z13func_002ba2e8jjjj");
/*TARGET 002ba368*/
u32 sound_se_alert_play_on(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22sound_se_alert_play_onjjjj");
extern u8 D_003616e4_a asm("se_alert_play");
// Turns on the alert sound flag and plays from sound bank 9.
u32 sound_se_alert_play_on(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = (u32)((s32)0u + (1));
    D_003616e4_a = (u8)r14;
    r4 = (u32)((s32)0u + (9));
    r5 = 0u;
    return func_002ba2e8(r4, r5, r6, r7);
}
}  // namespace n002ba368

// 002ba390 (was src/anon/tiny_wrappers_imp.cpp)
namespace n002ba390 {
u32 sound_se_fade_bank2(u32, u32, u32, u32) asm("_Z19sound_se_fade_bank2jjjj");
/*TARGET 002ba390*/
u32 func_002ba390(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002ba390jjjj");
extern u8 D_003616e4_b asm("se_alert_play");
// Fades out sound effect bank 9 over 60 frames and clears its loaded flag.
u32 func_002ba390(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    r4 = (u32)((s32)0u + (9));
    D_003616e4_b = 0;
    r5 = (u32)((s32)0u + (60));
    r6 = 0u;
    return sound_se_fade_bank2(r4, r5, r6, r7);
}
}  // namespace n002ba390

// 002ba3b8 (was src/anon/batch_w7.cpp)
namespace n002ba3b8 {
void sound_set_se_impl(u32, u32, u32, u32, u32, s32*, u32, u32) asm("sound_set_se_impl");
/*TARGET 002ba3b8*/
// 0x00288610: definition moved into src/anon/unit_002880b8.cpp

void SOUND__setSe(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2) asm("SOUND__setSe");
// 0x00288610: definition moved into src/anon/unit_002880b8.cpp

void SOUND__setSe(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2) {
    s32 x = -1;
    sound_set_se_impl(a0, a1, a2, a3, t0, &x, t1, t2);
}
}  // namespace n002ba3b8

// 002ba3e8 (was src/anon/batch_w112.cpp)
namespace n002ba3e8 {
extern u8 se_bank_table[] asm("se_bank_table");
s32 func_002ba620(void) asm("func_002ba620");
s32 SE_BANK__getBackGroundBank(u8*, u32, u32, s32*, s32*) asm("SE_BANK__getBackGroundBank");
s32 se_bank_alloc_slots(u8*, u32, u32, s32*, s32*) asm("se_bank_alloc_slots");
s32 se_bank_assign_slot_pair_key(u8*, s32, u32, u32, s32*, s32*) asm("se_bank_assign_slot_pair_key");
void transfer_request(s32, u32, u32, u32, void (*)(u32), u32) asm("transfer_request");
void find_entry12_set_flag(u8*, s32) asm("find_entry12_set_flag");
/*TARGET 002ba3e8*/
// Issues a request of the given kind, then registers the transfer(s) and callback on success.
s32 sound_set_se_impl(s32 cmd, u32 a, u32 b, u32 c, u32 d, s32* out, void (*cb)(u32), u32 arg) asm("sound_set_se_impl");
// Issues a request of the given kind, then registers the transfer(s) and callback on success.
s32 sound_set_se_impl(s32 cmd, u32 a, u32 b, u32 c, u32 d, s32* out, void (*cb)(u32), u32 arg) {
    s32 ok = 1;
    s32 res;
    *out = -1;
    res = -1;
    switch (cmd) {
    case 2:
    case 3:
        break;
    case 20:
        SE_BANK__getBackGroundBank(se_bank_table, a, c, out, &res);
        break;
    case 30:
        if (func_002ba620()) ok = 0;
        else if (!se_bank_alloc_slots(se_bank_table, a, c, out, &res)) ok = 0;
        break;
    default:
        ok = 0;
        if (!func_002ba620()) ok = se_bank_assign_slot_pair_key(se_bank_table, cmd, a, c, out, &res) != 0;
        break;
    }
    if (res < 0 || !ok) {
        if (cb) cb(arg);
        return res;
    }
    if (c) {
        transfer_request(*out, 0, a, b, 0, 0);
        transfer_request(*out, 1, c, d, cb, arg);
    } else transfer_request(*out, 0, a, b, cb, arg);
    find_entry12_set_flag(se_bank_table, *out);  // find_entry12_set_flag
    return res;
}
}  // namespace n002ba3e8

// 002ba5d0 (was src/anon/batch_w8.cpp)
namespace n002ba5d0 {
void transfer_request(u32, u32, u32, u32, u32, u32) asm("transfer_request");
/*TARGET 002ba5d0*/
void transfer_request_ch10(u32 a, u32 b) asm("transfer_request_ch10");
void transfer_request_ch10(u32 a, u32 b) {
    transfer_request(10, 1, a, b, 0, 0);
}
}  // namespace n002ba5d0

// 002ba600 (was src/anon/tiny.cpp)
namespace n002ba600 {
extern u32 D_01e2a560 asm("D_01e2a560");
/*TARGET 002ba600*/
void sound_event_mode_on(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19sound_event_mode_onjjjj");
void sound_event_mode_on(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&D_01e2a560 = (u8)v;
}
}  // namespace n002ba600

// 002ba610 (was src/anon/tiny.cpp)
namespace n002ba610 {
extern u8 D_01e2a560 asm("D_01e2a560");
/*TARGET 002ba610*/
void sound_event_mode_off(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20sound_event_mode_offjjjj");
void sound_event_mode_off(u32 a0, u32 a1, u32 a2, u32 a3) {  // zero_global_byte_1e3
    D_01e2a560 = (u8)0;
}
}  // namespace n002ba610

// 002ba620 (was src/anon/tiny.cpp)
namespace n002ba620 {
extern u8 D_01e2a560 asm("D_01e2a560");
/*TARGET 002ba620*/
u32 func_002ba620(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002ba620jjjj");
u32 func_002ba620(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(D_01e2a560);
}
}  // namespace n002ba620

// 002ba630 (was src/anon/batch_w91.cpp)
namespace n002ba630 {
// 0x002ac800: definition moved into src/anon/unit_002a99c8.cpp

// --- 002ba630
extern u8 se_bank_table[] asm("se_bank_table");
void se_bank_reset_objects_to_slot30(u8*, u32, u32, s32*, s32*) asm("se_bank_reset_objects_to_slot30");
void transfer_request(s32, s32, u32, u32, u32, u32) asm("transfer_request");
void find_entry12_set_flag(u8*, s32) asm("find_entry12_set_flag");
/*TARGET 002ba630*/
// find_entry12_set_flag
s32 SOUND__setSeEventBank(u32 a, u32 b, u32 c, u32 d) asm("SOUND__setSeEventBank");
// find_entry12_set_flag
s32 SOUND__setSeEventBank(u32 a, u32 b, u32 c, u32 d) {
    s32 h[2];
    h[0] = -1;
    h[1] = -1;
    se_bank_reset_objects_to_slot30(se_bank_table, a, c, &h[0], &h[1]);
    transfer_request(h[0], 0, a, b, 0, 0);
    if (c) transfer_request(h[0], 1, c, d, 0, 0);
    find_entry12_set_flag(se_bank_table, h[0]);  // find_entry12_set_flag
    return h[1];
}
}  // namespace n002ba630

// 002ba6f0 (was src/anon/batch_w91.cpp)
namespace n002ba6f0 {
// 0x002ac800: definition moved into src/anon/unit_002a99c8.cpp

// --- 002ba630
extern u8 se_bank_table[] asm("se_bank_table");
u32 se_bank_assign_slot(u8*, u32, u32, u32, s32*, s32*) asm("se_bank_assign_slot");
void transfer_request(s32, s32, u32, u32, u32, u32) asm("transfer_request");
void find_entry12_set_flag(u8*, s32) asm("find_entry12_set_flag");
/*TARGET 002ba6f0*/
// --- 002ba6f0
s32 SOUND__setGumiSe(u32 a, u32 b, u32 c, u32 d, u32 e, s32* out) asm("SOUND__setGumiSe");
// --- 002ba6f0
s32 SOUND__setGumiSe(u32 a, u32 b, u32 c, u32 d, u32 e, s32* out) {
    *out = -1;
    s32 r = -1;
    if (se_bank_assign_slot(se_bank_table, a, b, d, out, &r)) {
        transfer_request(*out, 0, b, c, 0, 0);
        if (d) transfer_request(*out, 1, d, e, 0, 0);
        find_entry12_set_flag(se_bank_table, *out);  // find_entry12_set_flag
    }
    return r;
}
}  // namespace n002ba6f0

// 002ba7c8 (was src/anon/batch_w24.cpp)
namespace n002ba7c8 {
u8 func_002ba200(void) asm("func_002ba200");
void func_00102448(u32, s32) asm("func_00102448");
/*TARGET 002ba7c8*/
void sound_wait_transfer(u32 a) asm("sound_wait_transfer");
void sound_wait_transfer(u32 a) {
    while (func_002ba200()) func_00102448(a, 0);
}
}  // namespace n002ba7c8

// 002ba810 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n002ba810 {
u32 se_bank_lookup_loaded(u32, u32, u32, u32) asm("_Z21se_bank_lookup_loadedjjjj");
extern u8 se_bank_table asm("se_bank_table");
/*TARGET 002ba810*/
// 0x00280420: definition moved into src/anon/unit_0027f2b0.cpp

u32 se_bank_lookup_loaded_default(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29se_bank_lookup_loaded_defaultjjjj");
// 0x00280420: definition moved into src/anon/unit_0027f2b0.cpp

u32 se_bank_lookup_loaded_default(u32 a0, u32 a1, u32 a2, u32 a3) {
    return se_bank_lookup_loaded((u32)&se_bank_table, a0, a2, a3);
}
}  // namespace n002ba810

// 002ba830 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002ba830 {
u32 ssl_bgm_fade(u32, u32, u32, u32) asm("_Z12ssl_bgm_fadejjjj");
// Fades the music, with the time in frames scaled by 8.
/*TARGET 002ba830*/
u32 func_002ba830(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002ba830jjjj");
u32 func_002ba830(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    r6 = (u32)(r6 << 3);
    return ssl_bgm_fade(r4, r5, r6, r7);
}
}  // namespace n002ba830

// 002ba848 (was src/anon/auto80_199_queue.cpp)
namespace n002ba848 {
// Fades out both BGM tracks and all sound effects over `a0` frames, runs the sound
// cleanup and stops the streamed PCM sound.
/*TARGET 002ba848*/
u32 func_002ba848(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_002ba848jjjjjjjj");
u32 func_002ba848(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 s0 = a0;
    ssl_bgm_fade(0, 0, s0);
    ssl_bgm_fade(1, 0, s0);
    ssl_se_fade(-100, -1, 0, 0, s0);
    func_002baa60();
    return ssl_pcm_stop();
}
}  // namespace n002ba848

// 002ba8a8 (was src/anon/batch_w22.cpp)
namespace n002ba8a8 {
// 0x0028b750: definition moved into src/anon/unit_00288b00.cpp

// --- 002ba8a8
void ssl_bgm_stop(u32) asm("ssl_bgm_stop");
void ssl_se_stop(s32, s32, u32) asm("ssl_se_stop");
void func_002baa60(void) asm("func_002baa60");
void ssl_pcm_stop(void) asm("ssl_pcm_stop");
// Stops all sound: both music tracks, all sound effects, the streams and PCM.
/*TARGET 002ba8a8*/
void sound_stop_all(void) asm("sound_stop_all");
void sound_stop_all(void) {
    ssl_bgm_stop(0);
    ssl_bgm_stop(1);
    ssl_se_stop(-100, -1, 0);
    func_002baa60();
    ssl_pcm_stop();
}
}  // namespace n002ba8a8

// 002ba8e8 (was src/ohori/sound.cpp)
namespace n002ba8e8 {
void seVoicePcmStop() asm("_ZN5SOUND14seVoicePcmStopEv");
void ssl_se_stop(s32, s32, u32) asm("ssl_se_stop");
void func_002baa60(void) asm("func_002baa60");
u32 ssl_pcm_stop(void) asm("ssl_pcm_stop");
/*TARGET 002ba8e8*/
// 0x002bc788 SE3DDisable, 0x002bc798 SE3DEnable: definitions moved into src/anon/unit_002bb8b0.cpp

void seVoicePcmStop() asm("_ZN5SOUND14seVoicePcmStopEv");
// 0x002bc788 SE3DDisable, 0x002bc798 SE3DEnable: definitions moved into src/anon/unit_002bb8b0.cpp

void seVoicePcmStop() {
    ssl_se_stop(-100, -1, 0u);
    func_002baa60();
    ssl_pcm_stop();
}
}  // namespace n002ba8e8

// 002ba918 (gap function, never written before)
namespace n002ba918 {
void ssl_bgm_fade(u32, u32, u32) asm("_Z12ssl_bgm_fadejjjj");
void func_002ba918(void) asm("func_002ba918");
void func_002ba918(void) { ssl_bgm_fade(0, 6144, 240); ssl_bgm_fade(1, 6144, 240); }
}  // namespace n002ba918

// 002ba948 (was src/anon/batch_w7.cpp)
namespace n002ba948 {
void ssl_bgm_fade(u32, u32, u32) asm("ssl_bgm_fade");
/*TARGET 002ba948*/
void sound_bgm_fade_down_both(void) asm("sound_bgm_fade_down_both");
void sound_bgm_fade_down_both(void) {
    ssl_bgm_fade(0, 0x3000, 240);
    ssl_bgm_fade(1, 0x3000, 240);
}
}  // namespace n002ba948

// 002ba978 (was src/anon/tiny_auto80_solver.cpp)
namespace n002ba978 {
u32 ssl_cmd10(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z9ssl_cmd10jjjjjjjj");
extern u8 sound_state_stack asm("sound_state_stack");
/*TARGET 002ba978*/
u32 SOUND__pushState10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z18SOUND__pushState10jjjjjjjj");
extern u32 D_003616e0_z asm("sound_state_stack_depth");
// Sends sound command 10 and pushes its argument on the sound state stack.
u32 SOUND__pushState10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {

    u32 base = (u32)&sound_state_stack;
    u32 idx = D_003616e0_z;
    idx <<= 2;
    u32 ptr = idx + base;
    *(u32*)ptr = a0;
    u32 result = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_cmd10)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 count = D_003616e0_z;
    count++;
    D_003616e0_z = count;
    return result;
}
}  // namespace n002ba978

// 002ba9c0 (was src/anon/batch_w1588.cpp)
namespace n002ba9c0 {
u32 ssl_cmd10(u32) asm("ssl_cmd10");
extern s32 sound_state_stack_depth asm("sound_state_stack_depth");
extern u32 sound_state_stack[] asm("sound_state_stack");
// 0x00285d18: definition moved into src/anon/unit_002853b8.cpp

u32 ResetVoiceState() asm("SOUND__popState10");
/*TARGET 002ba9c0*/
u32 ResetVoiceState() asm("SOUND__popState10");
u32 ResetVoiceState() {
    s32 t = sound_state_stack_depth;
    u32 a = 0;
    if (t) {
        s32 n = t - 1;
        sound_state_stack_depth = n;
        if (n > 0) {
            u32 k = t - 2;
            a = sound_state_stack[k];
        }
    }
    return ssl_cmd10(a);
}
}  // namespace n002ba9c0

// 002baa08 (was src/anon/tiny.cpp)
namespace n002baa08 {
void ssl_voice_play(void*) asm("_Z14ssl_voice_playPv");
/*TARGET 002baa08*/
void SOUND__voicePlay(BD_VALUE* bd) asm("_Z16SOUND__voicePlayP8BD_VALUE");
void SOUND__voicePlay(BD_VALUE* bd) { ssl_voice_play(bd); }
}  // namespace n002baa08

// 002baa20 (was src/anon/tiny_jal_wrappers.cpp)
namespace n002baa20 {
u32 ssl_voice_pending_count(u32, u32, u32, u32) asm("_Z23ssl_voice_pending_countjjjj");
/*TARGET 002baa20*/
// 0x001bd590: definition moved into src/anon/unit_001bc568.cpp
u32 func_002baa20(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002baa20jjjj");
// 0x001bd590: definition moved into src/anon/unit_001bc568.cpp
u32 func_002baa20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r6 = r4;
    r5 = 0u;
    r4 = 0u;
    r2 = ssl_voice_pending_count(r4, r5, r6, r7);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}  // namespace n002baa20

// 002baa48 (was src/anon/tiny_wrappers_more.cpp)
namespace n002baa48 {
u32 ssl_voice_stop(u32, u32, u32, u32) asm("_Z14ssl_voice_stopjjjj");
/*TARGET 002baa48*/
u32 func_002baa48(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002baa48jjjj");
u32 func_002baa48(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ssl_voice_stop(a0, a1, a2, a3);
}
}  // namespace n002baa48

// 002baa60 (was src/anon/tiny.cpp)
namespace n002baa60 {
void ssl_all_voice_stop(void*) asm("_Z18ssl_all_voice_stopPv");
/*TARGET 002baa60*/
void func_002baa60(BD_VALUE* bd) asm("_Z13func_002baa60P8BD_VALUE");
void func_002baa60(BD_VALUE* bd) { ssl_all_voice_stop(bd); }
}  // namespace n002baa60

// 002baa78 (was src/anon/batch_w96.cpp)
namespace n002baa78 {
void ssl_clear_bank(u32, u32) asm("ssl_clear_bank");
/*TARGET 002baa78*/
// 0x002b3318: definition moved into src/anon/unit_002b2a18.cpp

void SOUND__worldClear(void) asm("SOUND__worldClear");
// 0x002b3318: definition moved into src/anon/unit_002b2a18.cpp

void SOUND__worldClear(void) {
    s32 i;
    ssl_clear_bank(2, 4);
    ssl_clear_bank(0, 4);
    ssl_clear_bank(2, 5);
    ssl_clear_bank(0, 5);
    ssl_clear_bank(2, 6);
    ssl_clear_bank(0, 6);
    ssl_clear_bank(2, 7);
    ssl_clear_bank(0, 7);
    ssl_clear_bank(0, 10);
    ssl_clear_bank(2, 10);
    ssl_clear_bank(2, 11);
    ssl_clear_bank(2, 12);
    ssl_clear_bank(2, 13);
    ssl_clear_bank(2, 14);
    for (i = 0; i < 14; i++) {
        ssl_clear_bank(2, i + 30);
        ssl_clear_bank(0, i + 30);
    }
    for (i = 0; i < 2; i++) {
        ssl_clear_bank(2, i + 20);
        ssl_clear_bank(0, i + 20);
    }
}
}  // namespace n002baa78

// 002baba8 (was src/anon/tiny.cpp)
namespace n002baba8 {
void ssl_cmd41(void*) asm("_Z9ssl_cmd41Pv");
/*TARGET 002baba8*/
void bd_ssl_cmd41(BD_VALUE* bd) asm("_Z12bd_ssl_cmd41P8BD_VALUE");
void bd_ssl_cmd41(BD_VALUE* bd) { ssl_cmd41(bd); }
}  // namespace n002baba8

// 002babc0, 002babf0 (gap functions, never written before)
namespace n002babc0 {
void ssl_clear_bank(s32, s32) asm("ssl_clear_bank");
void ssl_cmd42(void) asm("ssl_cmd42");
void ssl_cmd54(void) asm("ssl_cmd54");
void func_002babc0(void) asm("func_002babc0");
void func_002babc0(void) { ssl_clear_bank(2, 50); ssl_clear_bank(0, 50); ssl_cmd42(); }
void func_002babf0(void) asm("func_002babf0");
void func_002babf0(void) { ssl_cmd54(); }
}  // namespace n002babc0

// 002bac08 (was src/anon/tiny_auto80_queue.cpp)
namespace n002bac08 {
// One 12-byte slot of the SE_BANK object se_bank_table (27 slots, reset by the static init).
struct SeBankSlot {
    s32 field_0;  // 0x0 (-1 = empty)
    s32 field_4;  // 0x4 (-1 = empty)
    u32 field_8;  // 0x8
};
typedef char check_SeBankSlot_size[(sizeof(SeBankSlot) == 12) ? 1 : -1];
extern u8 se_bank_table asm("se_bank_table");
// Static constructor for the sound bank table: marks all 27 slots empty.
/*TARGET 002bac08*/
void sound_cpp_static_init(u32 a0, u32 a1) asm("_Z21sound_cpp_static_initjj");
void sound_cpp_static_init(u32 a0, u32 a1) {
    if (a1 == 0xffffu && a0 == 1u) {
        SeBankSlot* p = (SeBankSlot*)&se_bank_table;
        s32 i = 26;
        do {
            p->field_0 = -1;
            p->field_4 = -1;
            p->field_8 = 0;
            i -= 1;
            p++;
        } while (i != -1);
    }
}
}  // namespace n002bac08

// 002bac58 (was src/anon/tiny_wrappers_more.cpp)
namespace n002bac58 {
u32 sound_cpp_static_init(u32, u32, u32, u32) asm("_Z21sound_cpp_static_initjjjj");
/*TARGET 002bac58*/
u32 sound_cpp_global_ctor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21sound_cpp_global_ctorjjjj");
u32 sound_cpp_global_ctor(u32 a0, u32 a1, u32 a2, u32 a3) {
    return sound_cpp_static_init(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n002bac58

