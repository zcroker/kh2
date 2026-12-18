/*
 * System overview: auto-generated collection file of small wrapper functions (each mostly forwards
 *   to one other function), grouped by build options.
 * Not in the current build list (no object file is made from it); 25 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 */
#include "../common/types.h"

u32 func_001058e8(u32, u32, u32, u32);
u32 func_00112570(u32, u32, u32, u32);
u32 kn_ability_info_ability2index(u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__off(u32, u32, u32, u32);
u32 dk_command_draw_top_menu_is_14(u32, u32, u32, u32);
u32 dk__GAUGE_DRAW__off(u32, u32, u32, u32);
u32 dk__Octree__getAttr(u32, u32, u32, u32);
u32 dk__Glow__destroy(u32, u32, u32, u32);
u32 func_0016a020(u32, u32, u32, u32);
u32 func_0016a070(u32, u32, u32, u32);
u32 YS__VM__list_delete_all(u32, u32, u32, u32);
u32 YS__OBJENTRY__GetCacheBuffStatus(u32, u32, u32, u32);
u32 YS__CACHE_BUFF__SearchByName(u32, u32, u32, u32);
u32 YS__CACHE_BUFF__SearchByAddr(u32, u32, u32, u32);
u32 YS__MOTION__push_queue(u32, u32, u32, u32);
u32 func_00181500(u32, u32, u32, u32);
extern "C" u32 func_001849b8(u32, u32, u32, u32) asm("_ZN2YS3OBJ10get_groundEv");
u32 YS__BTLOBJ___OVR__destroy(u32, u32, u32, u32);
u32 YS__ACT__TABLE__search(u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__get_kill_count_pt(u32, u32, u32, u32);
u32 YS__AREAINFO__Get(u32, u32, u32, u32);
u32 idset256_find(u32, u32, u32, u32);
u32 YS__SIGNAL_HOOK__Search(u32, u32, u32, u32);
u32 YS__UNIT_GROUP__Search(u32, u32, u32, u32);
u32 YS__ITEM__WhereGet(u32, u32, u32, u32);
u32 func_001a3570(u32, u32, u32, u32);
u32 get_data_1c7cc10(u32, u32, u32, u32);  // get_data_1c7cc10
u32 YS__MEMBER__find_index(u32, u32, u32, u32);
u32 YS__LIBRETTO__init(u32, u32, u32, u32);  // to_2fd248_block8
u32 func_001bd570(u32, u32, u32, u32);
u32 entry12_by_index(u32, u32, u32, u32);
u32 YS__CA_SHIP__lookup_area(u32, u32, u32, u32);
u32 prize_colosseum_phase_move(u32, u32, u32, u32);
u32 submenu_get_current_id(u32, u32, u32, u32);
u32 func_00257770(u32, u32, u32, u32);
u32 Tz__CmItem__isSoraOnly(u32, u32, u32, u32);
u32 Tz__CmCustom__Exit(u32, u32, u32, u32);
u32 Tz__Jiminy__isExistParent(u32, u32, u32, u32);
u32 cmability_get_item_entry(u32, u32, u32, u32);
u32 ssl_voice_pending_count(u32, u32, u32, u32);
u32 ssl_get_1e2a3c0(u32, u32, u32, u32);
u32 SOUND__createSe(u32, u32, u32, u32);
u32 func_002cec08(u32, u32, u32, u32);
u32 func_002ef7a0(u32, u32, u32, u32);
u32 sceDmaGetChan(u32, u32, u32, u32);
u32 sceCdDiskReady(u32, u32, u32, u32);
u32 func_003058a0(u32, u32, u32, u32);

u32 kn__Friend__getSaveRamByte0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001125b8: definition moved into src/anon/unit_001117d8.cpp

u32 kn_friend_save_ram_ability2index(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00114600: definition moved into src/anon/unit_001142a0.cpp

u32 command_draw_global_off(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013b320: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__GAUGE_DRAW__drawEnd(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013dad0: definition moved into src/anon/unit_0013a8b8.cpp

u32 func_00143f28(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143f28: definition moved into src/anon/unit_00142c90.cpp

// 00149db8: moved to src/harata/libdk/area.cpp

u32 softreset_should_pause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a268: moved to src/anon/unit_00149fa8.cpp

u32 cd_disk_is_ready(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a2c8: moved to src/anon/unit_00149fa8.cpp

u32 dk__Clock__getPlayTime(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014cba0: definition moved into src/anon/unit_0014c7f0.cpp

u32 clock_get_saved_play_time(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014cbc0: definition moved into src/anon/unit_0014c7f0.cpp

// 0014d8a8: moved to src/anon/unit_0014d680.cpp

// 0016c770: moved to src/anon/unit_0016c770.cpp

u32 func_00170950(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00170950: definition moved into src/anon/unit_0016e8f8.cpp

u32 obj_get_payload(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00170d18: definition moved into src/anon/unit_0016e8f8.cpp

u32 YS__CACHE_BUFF__GetPriority(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00170db0: definition moved into src/anon/unit_0016e8f8.cpp

// 0017f5f8: moved to src/yasui/libys/motion.cpp

// 001883d8: moved to src/anon/unit_00185d10.cpp
u32 func_001883d8(u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_00189108(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00189108: definition moved into src/anon/unit_00188848.cpp

u32 ys_areainfo_current_byte52(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00194a08: definition moved into src/anon/unit_00194790.cpp

u32 idset256_contains(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00195530: definition moved into src/anon/unit_00194790.cpp

// 00198d00: moved to src/anon/unit_00198b88.cpp

u32 func_0019c470(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019c470: definition moved into src/anon/unit_0019ba60.cpp

// 001a3168: moved to src/anon/unit_001a2a50.cpp

extern "C" u32 func_001a9080(u32, u32, u32, u32) asm("_ZNK2YS6MEMBER8is_existEi");

u32 func_001a9758(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a9758: definition moved into src/anon/unit_001a9130.cpp

// 001b8420: moved to src/anon/unit_001b82d8.cpp

u32 is_result_0x883(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001bfca0: definition moved into src/anon/unit_001bc568.cpp

// 001c0ca0: moved to src/anon/unit_001c0638.cpp
u32 entry12_by_index_cached(u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_001d01e0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d01e0: definition moved into src/anon/unit_001cf0b0.cpp

u32 YS__CA_SHIP__has_area(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d52a0: definition moved into src/anon/unit_001d4f40.cpp

u32 prize_colosseum_phase_move_step(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d76c8: definition moved into src/anon/unit_001d7458.cpp

u32 gif_dma_chan_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0020de08: definition moved into src/anon/unit_0020dde8.cpp

u32 config_get_sound_mode(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00242a68: definition moved into src/anon/unit_00242478.cpp

u32 Tz__Config__isCameraHRev(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00242ce8: definition moved into src/anon/unit_00242478.cpp

u32 Tz__Config__isCameraVRev(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00242d58: definition moved into src/anon/unit_00242478.cpp

u32 Tz__Config__GetSummonEffect(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00242dc8: definition moved into src/anon/unit_00242478.cpp

u32 is_field796_eq300(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00263160: definition moved into src/anon/unit_0025f6b8.cpp

u32 is_halfword14_set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00263660: definition moved into src/anon/unit_002632d0.cpp

u32 cmcustom_exit_and_reset(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0026ed20: definition moved into src/anon/unit_0026c450.cpp

u32 state_is_150(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00276398: definition moved into src/anon/unit_002748a0.cpp

u32 worldmap__Player___OVR_post_exec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c60f8: definition moved into src/anon/unit_002c53c8.cpp

u32 Ti__MGObj___OVR__destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d0070: definition moved into src/anon/unit_002cf260.cpp

// 002e7850: moved to src/anon/unit_002e7658.cpp

// 002ef778: moved to src/anon/unit_002ef6b0.cpp
u32 func_002cef58(u32 a0, u32 a1, u32 a2, u32 a3);  // 002cef58: moved to src/taito/minigame_base.cpp (linked unit)
u32 func_0022bb38(u32 a0, u32 a1, u32 a2, u32 a3);  // 0022bb38: moved to src/sasa/event_movie.cpp (linked unit)
u32 func_001bd590(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001bd590: definition moved into src/anon/unit_001bc568.cpp
u32 func_002baa20(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002baa20: definition moved into src/anon/unit_002b9ab8.cpp
