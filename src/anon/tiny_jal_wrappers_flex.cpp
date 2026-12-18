/*
 * System overview: auto-generated collection file of small wrapper functions (each mostly forwards
 *   to one other function), grouped by build options.
 * Not in the current build list (no object file is made from it); 32 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 */
#include "../common/types.h"

extern "C" u32 getSaveRam(u32, u32, u32, u32) asm("_Z10getSaveRamv");
u32 kn__vrand(u32, u32, u32, u32);  // int_to_float_scaled
u32 kn__Friend__updateTarget(u32, u32, u32, u32);
u32 kn__Friend__equipedAbility(u32, u32, u32, u32);
extern "C" u32 kn_Friend_getToScript(u32, u32, u32, u32) asm("_ZN2kn6Friend11getToScriptEv");
u32 kn_friend_exchange_cf4(u32, u32, u32, u32);
u32 kn__ModelObj__destroyAnimationList(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__getUsedSize(u32, u32, u32, u32);
u32 dmatag_add_next(u32, u32, u32, u32);
u32 dk_obj2d_is_registered(u32, u32, u32, u32);
extern "C" u32 dk_ObjCamera_getInstance(u32, u32, u32, u32) asm("_ZN2dk9ObjCamera11getInstanceEv");
u32 dk__OctDrawFile__drawRequestOneObject(u32, u32, u32, u32);
u32 dk__INFO_BASE__update(u32, u32, u32, u32);
extern "C" u32 YS_OBJ_get_entry_id(u32, u32, u32, u32) asm("_ZN2YS3OBJ12get_entry_idEv");
extern "C" u32 YS_OBJ_get_part_num(u32, u32, u32, u32) asm("_ZN2YS3OBJ12get_part_numEv");
u32 YS__OBJ__exec_vm(u32, u32, u32, u32);
extern "C" u32 YS_OBJ_set_pos(u32, u32, u32, u32) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
extern "C" u32 YS_OBJ_change_action(u32, u32, u32, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
u32 YS__OBJ__get_target_pos(u32, u32, u32, u32);
extern "C" u32 func_0016bf20(u32, u32, u32, u32) asm("_ZN2YS3OBJ14get_appear_wayEv");
extern "C" u32 func_0016bff0(u32, u32, u32, u32) asm("_ZN2YS3OBJ10get_serialEv");
extern "C" u32 YS_OBJ_get_unit_arg(u32, u32, u32, u32) asm("_ZN2YS3OBJ12get_unit_argEi");
u32 YS__CACHE_BUFF__ReadRequestSub(u32, u32, u32, u32);
extern "C" u32 YS_PARTY_hand_to_bone(u32, u32, u32, u32) asm("_ZN2YS5PARTY12hand_to_boneEi");
u32 YS__PLAYER__PadToMovement(u32, u32, u32, u32);
u32 YS__ACTION__calc_movement(u32, u32, u32, u32);
u32 YS__MOTION__is_in_loop(u32, u32, u32, u32);
u32 YS__OBJ__set_path_by_id(u32, u32, u32, u32);
u32 YS__ENEMY__Each(u32, u32, u32, u32);
u32 YS__ENEMY__GetLastAttacker(u32, u32, u32, u32);
u32 YS__BTLOBJ__set_hitback(u32, u32, u32, u32);
u32 YS__BTLOBJ__is_damage_motion(u32, u32, u32, u32);
u32 YS__BTLOBJ__add_mp(u32, u32, u32, u32);
extern "C" u32 YS_NPC_check_option_flag(u32, u32, u32, u32) asm("_ZN2YS3NPC17check_option_flagEj");
extern "C" u32 YS_NPC_is_end_rtn_action(u32, u32, u32, u32) asm("_ZN2YS3NPC17is_end_rtn_actionEv");
u32 YS__NPC__get_start_rtn_action(u32, u32, u32, u32);
extern "C" u32 YS_NPC_is_rtn_change_dir(u32, u32, u32, u32) asm("_ZN2YS3NPC17is_rtn_change_dirEv");
u32 YS__ATTACK__is_strike(u32, u32, u32, u32);
extern "C" u32 YS_MESSAGE_copy(u32, u32, u32, u32) asm("_ZNK2YS7MESSAGE4copyEPc");
u32 func_00192c90(u32, u32, u32, u32);
u32 YS__OBJ__show_shadow(u32, u32, u32, u32);
extern "C" u32 YS_STDOBJ_show_picture(u32, u32, u32, u32) asm("_ZN2YS6STDOBJ12show_pictureEi");
u32 unit_group_sum_remaining(u32, u32, u32, u32);
u32 YS__OBJ__is_exist(u32, u32, u32, u32);
u32 YS__OBJ__is_hit_attack(u32, u32, u32, u32);
extern "C" u32 YS_OBJ_is_xyzrot(u32, u32, u32, u32) asm("_ZN2YS3OBJ9is_xyzrotEv");
u32 YS__OBJ__is_pirate_shade(u32, u32, u32, u32);
extern "C" u32 YS_OBJ_can_capture_control(u32, u32, u32, u32) asm("_ZN2YS3OBJ19can_capture_controlEv");
u32 YS__OBJ__is_stop(u32, u32, u32, u32);
u32 pair_flag_table_set_off(u32, u32, u32, u32);
extern "C" u32 YS_OBJ_is_hover(u32, u32, u32, u32) asm("_ZN2YS3OBJ8is_hoverEv");
u32 YS__SHEET__get_level(u32, u32, u32, u32);
extern "C" u32 YS_EFFECT_GetSystemPax(u32, u32, u32, u32) asm("_ZN2YS6EFFECT12GetSystemPaxEv");
u32 YS__MAGIC__Start(u32, u32, u32, u32);
u32 get_data_1c7cc10(u32, u32, u32, u32);  // get_data_1c7cc10
u32 func_001abe48(u32, u32, u32, u32);
u32 YS__OBJ__can_look_2(u32, u32, u32, u32);
u32 YS__OBJ__can_look(u32, u32, u32, u32);
extern "C" u32 YS_LIGHT_Create(u32, u32, u32, u32) asm("_ZN2YS5LIGHT6CreateEi");
u32 YS__OBJ__Each(u32, u32, u32, u32);
u32 func_001bb4a0(u32, u32, u32, u32);
extern "C" u32 YS_ATTACK_CHECK_NewComboGroup(u32, u32, u32, u32) asm("_ZN2YS12ATTACK_CHECK13NewComboGroupEv");
extern "C" u32 YS_OBJ_is_attach(u32, u32, u32, u32) asm("_ZN2YS3OBJ9is_attachEv");
u32 YS__ACTION_TORNADO__CalcMovement(u32, u32, u32, u32);
u32 YS__SUMMON__start_end_thread(u32, u32, u32, u32);
u32 YS__PRIZE_CA__Vacuum(u32, u32, u32, u32);
u32 YS__MISSION2D__init(u32, u32, u32, u32);  // obj_init_28bytes
u32 YS__MISSION2D__set_param(u32, u32, u32, u32);
u32 obj_set_clamped_index(u32, u32, u32, u32);
extern "C" u32 YS_MISSION_ResetComboCounter(u32, u32, u32, u32) asm("_ZN2YS7MISSION17ResetComboCounterEi");
u32 YS__MISSION__GetMaxComboCounter(u32, u32, u32, u32);
u32 YS__MISSION__GetComboCounter(u32, u32, u32, u32);
u32 dpd_setup(u32, u32, u32, u32);
u32 func_00239c38(u32, u32, u32, u32);
u32 YI__SEQUENCE__ChangeNumber(u32, u32, u32, u32);
extern "C" u32 YI_SEQUENCE_GetActiveXY(u32, u32, u32, u32) asm("_ZN2YI8SEQUENCE11GetActiveXYEPiS1_");
extern "C" u32 Tz_Layout_setNum(u32, u32, u32, u32) asm("_ZN2Tz6Layout6setNumEii");
u32 se3d_node_stop(u32, u32, u32, u32);
u32 Ti__MGHachimitsu__calc_player_matrix_2(u32, u32, u32, u32);
u32 Ti__Afp__calc_node_world_matrix(u32, u32, u32, u32);
u32 Ts__SUMMON_ENEMY__Get(u32, u32, u32, u32);
u32 Ts__XEMNAS__Get(u32, u32, u32, u32);
u32 _Balloc(u32, u32, u32, u32);

// 00106520: moved to src/anon/unit_00106490.cpp

u32 kn__ModelObj__replaceAnimationList(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0011e3c8: definition moved into src/anon/unit_0011c128.cpp

u32 kn__Vif1PacketBuffer__getFreeSize(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133768: definition moved into src/anon/unit_00131418.cpp

u32 kn__Vif1PacketBuffer__addNextPacketSkip(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133c18: definition moved into src/anon/unit_00131418.cpp

u32 func_00138c10(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00138c10: definition moved into src/anon/unit_00138480.cpp

u32 octdrawfile_draw_request_clear_flag4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001471d8: definition moved into src/anon/unit_00147140.cpp

u32 octdrawfile_draw_request_set_flag4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00147210: definition moved into src/anon/unit_00147140.cpp

// 00158a90 dk::BookCamera::create: moved to src/harata/libdk/bookcamera.cpp

u32 func_0015bc50(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0015bc50: definition moved into src/anon/unit_0015bab8.cpp

u32 func_0016ad38(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016ad38: definition moved into src/anon/unit_00169f98.cpp

u32 func_0016b0a0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016b0a0: definition moved into src/anon/unit_00169f98.cpp

u32 YS__OBJ___OVR_check_leave(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016b638: definition moved into src/anon/unit_00169f98.cpp

u32 YS__CACHE_BUFF__ReadRequestPack(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00170570: definition moved into src/anon/unit_0016e8f8.cpp

u32 func_00171090(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00171090: definition moved into src/anon/unit_00170f58.cpp

u32 func_001710d0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001710d0: definition moved into src/anon/unit_00170f58.cpp

u32 func_00171110(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00171110: definition moved into src/anon/unit_00170f58.cpp

u32 func_00171210(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00171210: definition moved into src/anon/unit_00170f58.cpp

u32 func_001713a8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001713a8: definition moved into src/anon/unit_00170f58.cpp

u32 func_001714d0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001714d0: definition moved into src/anon/unit_00170f58.cpp

u32 func_001715e0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001715e0: definition moved into src/anon/unit_00170f58.cpp

u32 func_00171610(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00171610: definition moved into src/anon/unit_00170f58.cpp

u32 func_001717b0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001717b0: definition moved into src/anon/unit_00170f58.cpp

u32 func_001717e0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001717e0: definition moved into src/anon/unit_00170f58.cpp

u32 func_00171898(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00171898: definition moved into src/anon/unit_00170f58.cpp

u32 func_001723a0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001723a0: definition moved into src/anon/unit_00171e58.cpp

u32 func_00172758(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00172758: definition moved into src/anon/unit_00171e58.cpp

u32 func_00172790(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00172790: definition moved into src/anon/unit_00171e58.cpp

u32 func_001729d8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001729d8: definition moved into src/anon/unit_00171e58.cpp

u32 func_00172da8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00172da8: definition moved into src/anon/unit_00171e58.cpp

u32 func_00173980(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00173980: definition moved into src/anon/unit_00171e58.cpp

u32 func_00174138(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00174138: definition moved into src/anon/unit_00171e58.cpp

u32 func_00174f88(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00174f88: definition moved into src/anon/unit_00171e58.cpp

u32 func_001751c0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001751c0: definition moved into src/anon/unit_00171e58.cpp

u32 func_001752a0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001752a0: definition moved into src/anon/unit_00171e58.cpp

// 00177998: moved to src/yasui/libys/party.cpp

// 001796e8: moved to src/yasui/libys/player.cpp

// 00186378: moved to src/anon/unit_00185d10.cpp
u32 ys_btlobj_set_hitback_mark(u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_0018f2f8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018f2f8: definition moved into src/anon/unit_0018f140.cpp

u32 func_0018f348(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018f348: definition moved into src/anon/unit_0018f140.cpp

u32 func_0018f380(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018f380: definition moved into src/anon/unit_0018f140.cpp

u32 func_0018f830(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018f830: definition moved into src/anon/unit_0018f140.cpp

u32 func_0018fb38(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018fb38: definition moved into src/anon/unit_0018f140.cpp

u32 func_0018fc80(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018fc80: definition moved into src/anon/unit_0018f140.cpp

// 00192c90: moved to src/yasui/libys/message.cpp

u32 YS__OBJ_ATTACK__combo_start(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019fb48: definition moved into src/anon/unit_0019ee80.cpp

u32 func_001a0558(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a0558: definition moved into src/anon/unit_0019fb70.cpp

u32 func_001a0588(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a0588: definition moved into src/anon/unit_0019fb70.cpp

u32 YS__TREASURE_BOX__set_opened(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a8678: definition moved into src/anon/unit_001a8618.cpp

u32 sysdata_get_u16_entry(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a8b38: definition moved into src/anon/unit_001a8618.cpp

// 001acd78: moved to src/anon/unit_001abb28.cpp

u32 func_001d1408(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d1408: definition moved into src/anon/unit_001d12e8.cpp

u32 YS__MISSION_COUNT__set_param(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d1a18: definition moved into src/anon/unit_001d14e0.cpp

u32 YS__MISSION_GAUGE__init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d1cd8: definition moved into src/anon/unit_001d14e0.cpp

u32 YS__COMBOCOUNTER__reset(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d2180: definition moved into src/anon/unit_001d14e0.cpp

u32 YS__MISSION_WATCH__set_param(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d7c00: definition moved into src/anon/unit_001d7458.cpp

u32 dpd_setup_and_set_current(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e51f0: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_00239c38(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00239c38: definition moved into src/anon/unit_00239988.cpp


u32 func_0023f108(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023f108: definition moved into src/anon/unit_0023e5d0.cpp

u32 Tz__Layout__isChgNext(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023f140: definition moved into src/anon/unit_0023e5d0.cpp


u32 func_0023f1b0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023f1b0: definition moved into src/anon/unit_0023e5d0.cpp

u32 laybase_get_field40(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023f660: definition moved into src/anon/unit_0023f5b8.cpp

u32 Tz__Munny__Set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00242478: definition moved into src/anon/unit_00242478.cpp

u32 pause_get_bg_layout(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00258ac0: definition moved into src/anon/unit_002588e8.cpp

u32 func_002595e8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002595e8: definition moved into src/anon/unit_002588e8.cpp

u32 multiseq_get_field18(u32 a0, u32 a1, u32 a2, u32 a3);  // 0028e650: moved to src/anon/unit_0028c878.cpp

u32 multiseq_get_base_pos(u32 a0, u32 a1, u32 a2, u32 a3);  // 0028e820: moved to src/anon/unit_0028c878.cpp

u32 Tz__MultiSeq__getOffsetPos(u32 a0, u32 a1, u32 a2, u32 a3);  // 0028e920: moved to src/anon/unit_0028c878.cpp

u32 se3d_node_destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bbf68: definition moved into src/anon/unit_002bb8b0.cpp

u32 Ti__MGHachimitsu__calc_player_matrix(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d8120: definition moved into src/anon/unit_002d6f70.cpp

u32 Ti__MGJump__reset_combo_count(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dd4f8: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MG_ALEscape__calc_afp_matrix_1(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e10d0: definition moved into src/anon/unit_002de3c8.cpp

u32 Ti__MG_ALEscape__calc_afp_matrix_2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e1108: definition moved into src/anon/unit_002de3c8.cpp

u32 Ti__MG_ALEscape__calc_afp_matrix_3(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e1140: definition moved into src/anon/unit_002de3c8.cpp

// 002e3510: moved to src/anon/unit_002e2f08.cpp

// 002e3810: moved to src/anon/unit_002e2f08.cpp

// 002e3ad8: moved to src/anon/unit_002e2f08.cpp

// 002e3c70: moved to src/anon/unit_002e2f08.cpp

// 002e3da8: moved to src/anon/unit_002e2f08.cpp

u32 func_002e7ca0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e7ca0: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e7cf0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e7cf0: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e8630(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e8630: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e86c0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e86c0: definition moved into src/anon/unit_002e7b10.cpp

// 002e8f58: moved to src/anon/unit_002e8b50.cpp

// 002e8f90: moved to src/anon/unit_002e8b50.cpp

// 002e8fc0: moved to src/anon/unit_002e8b50.cpp

// 002e9158: moved to src/anon/unit_002e8b50.cpp

u32 Ts__ACTION_TT_BALL_BLOW__land(u32 a0, u32 a1, u32 a2, u32 a3);  // 002eaa70: moved to src/anon/unit_002eaa68.cpp

// 002ef628: moved to src/anon/unit_002ef1f8.cpp

// 002f0c20: moved to src/naka/libkn/trapfunctions.cpp

u32 __i2b(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00303fc0: definition moved into src/newlib/libc/mprec.c

u32 SQEX__CDev__Engine__Sd__Driver__PS3__FilterPS3__UpdateParameters(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031e8e0: definition moved into src/anon/unit_0031e268.cpp

u32 obj_show_shadow_clear_flags(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031eb18: definition moved into src/anon/unit_0031e268.cpp

u32 YS__ACTION_FLYTORNADO__calc_movement(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00320938: definition moved into src/anon/unit_00320528.cpp

u32 YS__ACTION_NMGUN__calc_movement(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00321468: definition moved into src/anon/unit_00320528.cpp
