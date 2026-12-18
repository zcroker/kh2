/*
 * System overview: auto-generated collection file of small wrapper functions (each mostly forwards
 *   to one other function), grouped by build options.
 * Not in the current build list (no object file is made from it); 23 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Functions: func_00294000.
 */
#include "../common/types.h"

u32 kn__ModelObj__setStealth(u32, u32, u32, u32);
u32 dk__Obj2D__DestroyLoop(u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__on(u32, u32, u32, u32);
u32 dk__GAUGE_DRAW__on(u32, u32, u32, u32);
u32 dk__Octree__showSky(u32, u32, u32, u32);
u32 dk__Octree__hideSky(u32, u32, u32, u32);
u32 dk_octdrawfile_request_draw_object(u32, u32, u32, u32);
u32 dk__OctDrawFile__showSky(u32, u32, u32, u32);
u32 dk__OctDrawFile__hideSky(u32, u32, u32, u32);
u32 vsync_update_frame_time(u32, u32, u32, u32);
u32 dk__GET_MUNNY__create(u32, u32, u32, u32);
u32 dk__NEXT_EXP__create(u32, u32, u32, u32);
u32 func_0016bd60(u32, u32, u32, u32);
u32 func_00170950(u32, u32, u32, u32);
u32 YS__PLAYER___OVR_leave_req(u32, u32, u32, u32);
extern "C" u32 func_0017fd30(u32, u32, u32, u32) asm("_ZN2YS6MOTION4syncEPS0_");
u32 YS__OBJ__create_active_path(u32, u32, u32, u32);
u32 sys_table_vtbl_reset_slots(u32, u32, u32, u32);
u32 YS__PIERROT__set_attacker(u32, u32, u32, u32);
u32 YS__FIELD_COMMAND__set_side(u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__mask_ab0_set(u32, u32, u32, u32);
u32 YS__SUMMON__get_tink_msg(u32, u32, u32, u32);
u32 YS__LIGHTCYCLE__exec(u32, u32, u32, u32);
u32 YS__EVENT_SKIP__SetSkipFlag(u32, u32, u32, u32);
u32 func_001d6ab0(u32, u32, u32, u32);
u32 YS__SUMMON_TABLE__Get(u32, u32, u32, u32);
u32 store_global_object(u32, u32, u32, u32);
u32 event_bgm_volume_reset(u32, u32, u32, u32);
u32 yi_image_freeze_entry_ptr(u32, u32, u32, u32);
u32 func_0023c4b8(u32, u32, u32, u32);
u32 layfile_free_data(u32, u32, u32, u32);
u32 Tz__CampMenu__Start(u32, u32, u32, u32);
u32 cmequip_alloc_item_info(u32, u32, u32, u32);
u32 func_002766b0(u32, u32, u32, u32);
u32 func_00287bd0(u32, u32, u32, u32);
u32 Tz__MenuCursor__SetPri(u32, u32, u32, u32);
u32 func_0028dac8(u32, u32, u32, u32);
u32 func_00290948(u32, u32, u32, u32);
u32 func_002ba2e8(u32, u32, u32, u32);
u32 sound_se_fade_bank2(u32, u32, u32, u32);
u32 worldmap__Libretto__exec(u32, u32, u32, u32);
u32 worldmap__Libretto__parse(u32, u32, u32, u32);
u32 Ti__MGJump__get_cord(u32, u32, u32, u32);
u32 Ti__MGJump__clamp_to_move_range(u32, u32, u32, u32);
u32 timer_countdown_signal151(u32, u32, u32, u32);
u32 sceVu0ApplyMatrix(u32, u32, u32, u32);
u32 _malloc_r(u32, u32, u32, u32);
u32 _puts_r(u32, u32, u32, u32);
u32 _init_signal_r(u32, u32, u32, u32);
u32 _raise_r(u32, u32, u32, u32);
u32 _free_r(u32, u32, u32, u32);
u32 _localeconv_r(u32, u32, u32, u32);

u32 dk__Obj2D__destroyLoopExec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013a218: definition moved into src/anon/unit_001393c8.cpp

u32 command_draw_global_on(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013b2f8: definition moved into src/anon/unit_0013a8b8.cpp

u32 gauge_draw_on_set_flag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013dab0: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__Octree__showSky(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001431e8: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Octree__hideSky(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143208: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Octree__forceHideSky(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143228: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Octree__releaseHideSky(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143248: definition moved into src/anon/unit_00142c90.cpp

u32 dk_octree_request_draw_object(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143328: definition moved into src/anon/unit_00142c90.cpp

u32 func_0014ce30(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ce30: definition moved into src/anon/unit_0014c7f0.cpp

u32 dk__INFORMATION__openNextExp(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014f648: definition moved into src/anon/unit_0014ecb8.cpp

u32 dk__INFORMATION__openGetMunny(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014f668: definition moved into src/anon/unit_0014ecb8.cpp

u32 func_001720d0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001720d0: definition moved into src/anon/unit_00171e58.cpp

u32 func_001724f8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001724f8: definition moved into src/anon/unit_00171e58.cpp

u32 func_00174400(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00174400: definition moved into src/anon/unit_00171e58.cpp

u32 func_00174420(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00174420: definition moved into src/anon/unit_00171e58.cpp

u32 func_001744b8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001744b8: definition moved into src/anon/unit_00171e58.cpp

u32 func_0018f478(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018f478: definition moved into src/anon/unit_0018f140.cpp

u32 sys_table_set_vtbl(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001afa30: definition moved into src/anon/unit_001ada38.cpp

// 001b83d0 YS::LIBRETTO::Ensure: moved to src/anon/unit_001b82d8.cpp

// 0x1c8cd8: moved to src/yasui/libys/summon.cpp

u32 YS__LIGHTCYCLE__Exec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001cec08: definition moved into src/anon/unit_001ce6e8.cpp

u32 func_001d0ce8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d0ce8: definition moved into src/anon/unit_001d0cb8.cpp

u32 func_001d6d88(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d6d88: definition moved into src/anon/unit_001d68e0.cpp

u32 global_object_pop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e0328: definition moved into src/anon/unit_001deb58.cpp

u32 pppParMatrix(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001eb000: definition moved into src/anon/unit_001e8ac8.cpp

u32 func_00225e28(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00225e28: definition moved into src/anon/unit_00224780.cpp

u32 clear_and_call(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00226fa8: definition moved into src/anon/unit_00224780.cpp

// 0022b948: moved to src/sasa/musical_2d.cpp (linked unit)

// 0022b9b8: moved to src/sasa/musical_2d.cpp (linked unit)

// 0022b9e0: moved to src/sasa/musical_2d.cpp (linked unit)

u32 Tz__SubMenu__InitPriority(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00242fa0: definition moved into src/anon/unit_00242478.cpp

u32 cana_main_lay_fade_out(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002519b0: definition moved into src/anon/unit_00250fb8.cpp

u32 cana_msg_cursor_fade_out(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00251fe0: definition moved into src/anon/unit_00250fb8.cpp

u32 Tz__CampMenu__InitPriority(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002530c8: definition moved into src/anon/unit_002530c8.cpp

u32 gumipause_fade_out_advice_gra(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00280678: definition moved into src/anon/unit_0027f2b0.cpp


u32 func_00294000(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = r4;
    r15 = (u32)(0x0036u << 16);
    r4 = *(u32*)((u32)r15 + (s32)(-2700));
    return func_00290948(r4, r5, r6, r7);
}

u32 sound_se_alert_play_on(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba368: definition moved into src/anon/unit_002b9ab8.cpp

u32 func_002ba390(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba390: definition moved into src/anon/unit_002b9ab8.cpp

u32 worldmap__Libretto__execThread(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002be3a8: definition moved into src/anon/unit_002be020.cpp

u32 func_002be408(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002be408: definition moved into src/anon/unit_002be020.cpp

u32 mgjump_current_get_cord(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002df140: definition moved into src/anon/unit_002de3c8.cpp

u32 mgjump_clamp_to_move_range_global(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002df1a8: definition moved into src/anon/unit_002de3c8.cpp

// 002e3890: moved to src/anon/unit_002e2f08.cpp

u32 func_002e7b48(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e7b48: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e7b68(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e7b68: definition moved into src/anon/unit_002e7b10.cpp

u32 Ts__SKATEBOARDSCORE__ExecTask(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002edb90: definition moved into src/anon/unit_002ecdb0.cpp

u32 malloc(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002fd3e8: definition moved into src/newlib/libc/malloc.c

u32 free(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002fd408: definition moved into src/newlib/libc/malloc.c

u32 puts(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002fe0a0: definition moved into src/newlib/libc/puts.c

u32 raise(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002fed10: definition moved into src/newlib/libc/signal.c

u32 _init_signal(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002fed58: definition moved into src/newlib/libc/signal.c

u32 localeconv(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x003037e8: definition moved into src/newlib/libc/locale.c
