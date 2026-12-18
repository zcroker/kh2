/*
 * System overview: auto-generated collection file of small wrapper functions (each mostly forwards
 *   to one other function), grouped by build options.
 * Not in the current build list (no object file is made from it); 101 unit files note that code
 *   came from here, so it is probably kept as a record of the earlier split.
 * Functions: duplicate_unplaced_00276fd0.
 */
#include "../common/types.h"

u32 __register_frame_info_bases(u32, u32, u32, u32);
u32 __register_frame_info_table_bases(u32, u32, u32, u32);
u32 gamemode_static_init(u32, u32, u32, u32);
u32 TASK__kill(u32, u32, u32, u32);
u32 TASK_MANAGER__killTasks(u32, u32, u32, u32);
u32 TASK_MANAGER__execTasks(u32, u32, u32, u32);
u32 field_static_init_destruct(u32, u32, u32, u32);
u32 title_static_init(u32, u32, u32, u32);
u32 menu_static_init_destruct(u32, u32, u32, u32);
u32 gumibattle_static_init(u32, u32, u32, u32);
u32 gumimenu_static_init(u32, u32, u32, u32);
u32 swap_context_qregs(u32, u32, u32, u32);
u32 shop_static_init(u32, u32, u32, u32);
u32 vram_block_table_fill(u32, u32, u32, u32);
u32 func_0010e810(u32, u32, u32, u32);
extern "C" u32 kn_Friend_setLastAction(u32, u32, u32, u32) asm("_ZN2kn6Friend13setLastActionEPNS_12FriendActionEPv");
u32 kn__Friend__disableSystemWishDir(u32, u32, u32, u32);
u32 kn__Friend__disableInertia(u32, u32, u32, u32);
u32 kn__Friend__forceWarp(u32, u32, u32, u32);
u32 kn__Friend__getOtherPartyMember(u32, u32, u32, u32);
u32 func_001124e0(u32, u32, u32, u32);
u32 kn__Friend__setWarpLevel(u32, u32, u32, u32);
u32 kn__Friend__resetGlobals(u32, u32, u32, u32);
u32 kn__Friend__startLeave(u32, u32, u32, u32);
u32 kn__Friend__disableFollowEnemy(u32, u32, u32, u32);
u32 func_00117588(u32, u32, u32, u32);
u32 kn__Stitch__static_init_and_destroy(u32, u32, u32, u32);
u32 kn__ModelObj__showPart(u32, u32, u32, u32);
u32 kn__ModelObj__hidePart(u32, u32, u32, u32);
u32 kn__ModelObj__setAnimationSpeedRatio(u32, u32, u32, u32);
u32 kn__ModelObj__setTexanm(u32, u32, u32, u32);
u32 kn__ModelObj__setDefaultTexanm(u32, u32, u32, u32);
u32 kn__ModelObj__resetDefaultTexanm(u32, u32, u32, u32);
u32 kn__Model__destroyModelObj(u32, u32, u32, u32);
u32 kn_motion_construct_by_type(u32, u32, u32, u32);
u32 func_00127de0(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__releasePacketBuffer(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__addGsDirectPacket_2(u32, u32, u32, u32);
u32 kn_vif1_packet_add_direct(u32, u32, u32, u32);
u32 entry16_init_flag16(u32, u32, u32, u32);  // entry16_init_flag16
u32 entry16_init_flag96(u32, u32, u32, u32);  // entry16_init_flag96
u32 dmatag_add_end(u32, u32, u32, u32);
u32 dmatag_add_next(u32, u32, u32, u32);
u32 dmatag_add_call(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__addRefPacket_2(u32, u32, u32, u32);
u32 bgm_static_init(u32, u32, u32, u32);
extern "C" u32 dk_Obj2D_create(u32, u32, u32, u32) asm("_ZN2dk5Obj2D6createEii");
extern "C" u32 dk_Obj2D_hide(u32, u32, u32, u32) asm("_ZN2dk5Obj2D4hideEv");
extern "C" u32 dk_Obj2D_show(u32, u32, u32, u32) asm("_ZN2dk5Obj2D4showEv");
extern "C" u32 dk_Obj2D_localHide(u32, u32, u32, u32) asm("_ZN2dk5Obj2D9localHideEv");
u32 func_00139858(u32, u32, u32, u32);
u32 field2dd_static_init(u32, u32, u32, u32);
u32 func_0013dd28(u32, u32, u32, u32);
u32 unit_0013a8b8__static_init_and_destroy(u32, u32, u32, u32);
u32 dk__ObjCamera__loadPreset(u32, u32, u32, u32);
u32 dk__Octree__static_init_and_destroy(u32, u32, u32, u32);
u32 dk__Aabbox__set_3(u32, u32, u32, u32);
extern "C" u32 dk_Aabbox_set_vectors(u32, u32, u32, u32) asm("_ZN2dk6Aabbox3setERKN2kn7FVectorES4_");
u32 aabbox_transform_vertices(u32, u32, u32, u32);
u32 unit_0014c7f0__static_init_and_destroy(u32, u32, u32, u32);
u32 unit_0014d298__static_init_and_destroy(u32, u32, u32, u32);
u32 drawbuf_send(u32, u32, u32, u32);
u32 zero_global_byte(u32, u32, u32, u32);  // zero_global_byte
u32 func_0014e0d8(u32, u32, u32, u32);
u32 dk__FPSCamera__static_init_and_destroy(u32, u32, u32, u32);
u32 dk__TIMER__create(u32, u32, u32, u32);
extern "C" u32 dk_Camera_singleCrossFadeStart(u32, u32, u32, u32) asm("_ZN2dk6Camera20singleCrossFadeStartEf");
u32 dk__GAUGE_FRIEND__setDamage(u32, u32, u32, u32);
u32 dk__GAUGE_PLAYER__setSummonFace(u32, u32, u32, u32);
u32 dk__GAUGE_PLAYER__setDamage(u32, u32, u32, u32);
u32 dk__GAUGE_PLAYER__setCure(u32, u32, u32, u32);
u32 unit_00157688__static_init_and_destroy(u32, u32, u32, u32);
u32 unit_00158900__static_init_and_destroy(u32, u32, u32, u32);
u32 dk__BookCamera__static_init_and_destroy(u32, u32, u32, u32);
u32 unit_00159240__static_init_and_destroy(u32, u32, u32, u32);
u32 dk__BILLBOARD__init(u32, u32, u32, u32);
u32 dk__MapColor__static_init_and_destroy(u32, u32, u32, u32);
u32 unit_0015cdb0__static_init_and_destroy(u32, u32, u32, u32);
u32 unit_0015d440__static_init_and_destroy(u32, u32, u32, u32);
u32 unit_0015e070__static_init_and_destroy(u32, u32, u32, u32);
u32 dk__MapEffect__static_init_and_destroy(u32, u32, u32, u32);
u32 dk__BgObj__hideGroup(u32, u32, u32, u32);
u32 dk__BgObj__static_init_and_destroy(u32, u32, u32, u32);
u32 dk__Motion__initMotionTime(u32, u32, u32, u32);
u32 func_00161aa8(u32, u32, u32, u32);
u32 dk__ObjOcc__static_init_and_destroy(u32, u32, u32, u32);
u32 unit_001664c0__static_init_and_destroy(u32, u32, u32, u32);
u32 sif_load_module_from_path(u32, u32, u32, u32);
u32 YS__PAD__clear(u32, u32, u32, u32);
u32 pad_static_init_and_destroy(u32, u32, u32, u32);
u32 YS__FILE__static_init_destruct(u32, u32, u32, u32);
u32 YS__OBJ__exec_vm(u32, u32, u32, u32);
u32 YS__OBJ__set_xyzrot(u32, u32, u32, u32);
extern "C" u32 YS_OBJ_change_action(u32, u32, u32, u32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
extern "C" u32 YS_OBJ_get_unit_arg(u32, u32, u32, u32) asm("_ZN2YS3OBJ12get_unit_argEi");
u32 YS__OBJ__stop_end(u32, u32, u32, u32);
u32 YS__OBJ__StopAllByType(u32, u32, u32, u32);
u32 YS__OBJ__StopEndAll(u32, u32, u32, u32);
u32 bd_trap_table_set(u32, u32, u32, u32);
u32 YS__VM__static_init(u32, u32, u32, u32);
u32 YS__static_init_destruct(u32, u32, u32, u32);
u32 YS__OBJENTRY__ReadRequest(u32, u32, u32, u32);
u32 func_00170320(u32, u32, u32, u32);
u32 YS__CACHE_BUFF__RemoveByPriority(u32, u32, u32, u32);
u32 YS__CACHE_BUFF__ReadRequestSub(u32, u32, u32, u32);
extern "C" u32 YS_CACHE_BUFF_ReadRequest(u32, u32, u32, u32) asm("_ZN2YS10CACHE_BUFF11ReadRequestEPKcij");
u32 func_00170888(u32, u32, u32, u32);
u32 func_001708f8(u32, u32, u32, u32);
extern "C" u32 YS_CACHE_BUFF_Free(u32, u32, u32, u32) asm("_ZN2YS10CACHE_BUFF4FreeEPv");
u32 func_00170c00(u32, u32, u32, u32);
u32 YS__trap2_static_init_destruct(u32, u32, u32, u32);
u32 YS__PARTY__ChangeWeapon(u32, u32, u32, u32);
u32 func_00177460(u32, u32, u32, u32);
u32 YS__PLAYER___OVR_post_exec(u32, u32, u32, u32);
u32 func_00179dd0(u32, u32, u32, u32);
u32 YS__PLAYER__static_init_destruct(u32, u32, u32, u32);
u32 YS__ACTION__static_init_destruct(u32, u32, u32, u32);
u32 YS__ACTION_JUMP___land(u32, u32, u32, u32);
u32 YS__FRIEND__static_init_destruct(u32, u32, u32, u32);
u32 YS__MOTION__set_hook(u32, u32, u32, u32);
u32 YS__MOTION__hook(u32, u32, u32, u32);
u32 YS__MOTION__push_queue(u32, u32, u32, u32);
u32 YS__MOTION__get_first_motion_data(u32, u32, u32, u32);
u32 YS__MOTION__disable_effect_add(u32, u32, u32, u32);
u32 YS__AREADATA__static_init_destruct(u32, u32, u32, u32);
u32 YS__UNIT__static_init_destruct(u32, u32, u32, u32);
u32 func_00186888(u32, u32, u32, u32);
u32 YS__BTLOBJ__reset_tornado(u32, u32, u32, u32);
u32 func_00187f90(u32, u32, u32, u32);
u32 func_001880b0(u32, u32, u32, u32);
u32 func_00188170(u32, u32, u32, u32);
u32 YS__ACT__static_init_destruct(u32, u32, u32, u32);
u32 YS__NPC__set_option_flag(u32, u32, u32, u32);
u32 YS__NPC__set_time_param(u32, u32, u32, u32);
u32 YS__NPC__static_init_destruct(u32, u32, u32, u32);
u32 YS__DAMAGE__static_init_destruct(u32, u32, u32, u32);
extern "C" u32 YS_TARGET_set_obj(u32, u32, u32, u32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
u32 target_record_set(u32, u32, u32, u32);
u32 func_001913b8(u32, u32, u32, u32);
u32 YS__TARGET__static_init_destruct(u32, u32, u32, u32);
u32 YS__STATUS__Init(u32, u32, u32, u32);
u32 YS__STATUS__static_init_destruct(u32, u32, u32, u32);
u32 YS__MESSAGE__static_init_destruct(u32, u32, u32, u32);
u32 YS__OBJ__show_shadow(u32, u32, u32, u32);
extern "C" u32 YS_OBJ_attach_camera(u32, u32, u32, u32) asm("_ZN2YS3OBJ13attach_cameraEPN2kn7FMatrixE");
u32 YS__OBJ__detach_camera(u32, u32, u32, u32);
u32 YS__OBJ__static_init_destruct(u32, u32, u32, u32);
u32 idset256_init(u32, u32, u32, u32);
u32 idset256_add(u32, u32, u32, u32);
u32 idset256_remove(u32, u32, u32, u32);
u32 YS__UNITSCRIPT__damage_event6(u32, u32, u32, u32);
u32 YS__EVENT__static_init_destruct(u32, u32, u32, u32);
u32 YS__STDOBJ___OVR_post_exec(u32, u32, u32, u32);
extern "C" u32 YS_STDOBJ_set_special_command(u32, u32, u32, u32) asm("_ZN2YS6STDOBJ19set_special_commandEi");
u32 YS__STDOBJ__reset_special_command(u32, u32, u32, u32);
u32 event_slot_static_init_destruct(u32, u32, u32, u32);
u32 event_watch_static_init_destruct(u32, u32, u32, u32);
u32 YS__UNIT_GROUP__static_init_destruct(u32, u32, u32, u32);
u32 func_0019eb60(u32, u32, u32, u32);
u32 func_0019ec88(u32, u32, u32, u32);
u32 YS__BLUR__static_init_destruct(u32, u32, u32, u32);
u32 YS__OBJ_ATTACK__create_attack_obj(u32, u32, u32, u32);
u32 YS__OBJ_ATTACK__combo_start(u32, u32, u32, u32);
u32 YS__SHEET__save(u32, u32, u32, u32);
u32 YS__SHEET__static_init_destruct(u32, u32, u32, u32);
u32 func_001a3458(u32, u32, u32, u32);
u32 YS__EFFECT__static_init_destruct(u32, u32, u32, u32);
u32 YS__PRIZE__static_init_destruct(u32, u32, u32, u32);
u32 magic_static_init_destruct(u32, u32, u32, u32);
u32 teamwork_static_init_destruct(u32, u32, u32, u32);
u32 bg_static_init_destruct(u32, u32, u32, u32);
u32 YS__TREASURE__TABLE___get(u32, u32, u32, u32);
u32 treasure_table_static_init_destruct(u32, u32, u32, u32);
u32 YS__MESSAGEDRAW__draw(u32, u32, u32, u32);
u32 YS__MESSAGEDRAW__set_page(u32, u32, u32, u32);
u32 YS__FONT__static_init_destruct(u32, u32, u32, u32);
u32 YS__CURSOR__set_pos(u32, u32, u32, u32);
u32 YS__WINDOW_BASE__set_tail(u32, u32, u32, u32);
u32 ys_window_tutorial_part_set(u32, u32, u32, u32);
u32 window_static_init_destruct(u32, u32, u32, u32);
u32 idx_get_file_length(u32, u32, u32, u32);
u32 YS__VOICE_IOP__static_init_destruct(u32, u32, u32, u32);
u32 YS__LIGHT__static_init_destruct(u32, u32, u32, u32);
u32 YS__ITEMPIC__static_init_destruct(u32, u32, u32, u32);
u32 func_001b3208(u32, u32, u32, u32);
u32 func_001b3270(u32, u32, u32, u32);
u32 func_001b3330(u32, u32, u32, u32);
u32 YS__PIERROT__dup_sheet(u32, u32, u32, u32);
u32 YS__CHANGEFORM__exec(u32, u32, u32, u32);
u32 unit_001b6a50__static_init_destruct(u32, u32, u32, u32);
u32 libretto_static_init_destruct(u32, u32, u32, u32);
extern "C" u32 YS_OBJ_ControlOff(u32, u32, u32, u32) asm("_ZN2YS3OBJ10ControlOffEi");
extern "C" u32 YS_OBJ_ControlOn(u32, u32, u32, u32) asm("_ZN2YS3OBJ9ControlOnEi");
u32 objlist_static_init_destruct(u32, u32, u32, u32);
u32 item_effect_static_init_destruct(u32, u32, u32, u32);
u32 YS__MISSION__get_count_warning_se(u32, u32, u32, u32);
u32 YS__MISSION__static_init_destruct(u32, u32, u32, u32);
u32 unit_001bff88__static_init_destruct(u32, u32, u32, u32);
u32 func_001c0e60(u32, u32, u32, u32);
u32 unit_001c0638__static_init_destruct(u32, u32, u32, u32);
u32 unit_001c4050__static_init_destruct(u32, u32, u32, u32);
u32 unit_001c4dc8__static_init_destruct(u32, u32, u32, u32);
u32 unit_001c6c60__static_init_destruct(u32, u32, u32, u32);
u32 YS__PRIZEEFFECT__static_init_destruct(u32, u32, u32, u32);
u32 YS__SUMMON__static_init_destruct(u32, u32, u32, u32);
u32 mutex_static_init_destruct(u32, u32, u32, u32);
u32 unit_001cd548__static_init_destruct(u32, u32, u32, u32);
u32 unit_001cd660__static_init_destruct(u32, u32, u32, u32);
u32 YS__LIGHTCYCLE__request(u32, u32, u32, u32);
u32 func_001d14b0(u32, u32, u32, u32);
u32 YS__MISSION_COUNT__set(u32, u32, u32, u32);
u32 unit_001d2810__static_init_destruct(u32, u32, u32, u32);
u32 entry_registry_static_init_destruct(u32, u32, u32, u32);
u32 bghit_static_init_destruct(u32, u32, u32, u32);
u32 YS__LIMIT_TABLE__MakeMenu(u32, u32, u32, u32);
u32 YS__SPECIAL_COMMAND__set_entry_488(u32, u32, u32, u32);
u32 YS__EVENT_SKIP__ResetSkipFlag(u32, u32, u32, u32);
u32 unit_001d63a8__static_init_destruct(u32, u32, u32, u32);
u32 YS__STOP__end(u32, u32, u32, u32);
u32 YS__STOP__end_all(u32, u32, u32, u32);
u32 YS__MISSION__SetGaugeParam(u32, u32, u32, u32);
u32 YS__BATTLE_REPORT__get_result_picture_kind(u32, u32, u32, u32);
u32 unit_001d7458__static_init_destruct(u32, u32, u32, u32);
extern "C" u32 YS_JIGSAW_Get(u32, u32, u32, u32) asm("_ZN2YS6JIGSAW3GetEii");
u32 keyval_table_find(u32, u32, u32, u32);
u32 unit_001d9d00__static_init_and_destroy(u32, u32, u32, u32);
u32 crowdeffect_static_init_destruct(u32, u32, u32, u32);
u32 ryj__EFFECT_DATA__Setup(u32, u32, u32, u32);
u32 ryj__EFFECT_DATA__Shift(u32, u32, u32, u32);
u32 ryj_effect_static_init_destruct(u32, u32, u32, u32);
u32 ryj__PAX__init(u32, u32, u32, u32);
u32 func_001de508(u32, u32, u32, u32);
u32 unit_001deb58__static_init_destruct(u32, u32, u32, u32);
u32 shake_static_init_destruct(u32, u32, u32, u32);
u32 saveram_gumibattle_static_init_destruct(u32, u32, u32, u32);
u32 ryj__LAST_XEMNUS_LASER__sort_pos_list(u32, u32, u32, u32);
u32 pppSetDrawFirst(u32, u32, u32, u32);
u32 pppSetDrawLast(u32, u32, u32, u32);
u32 ppp_set_pause(u32, u32, u32, u32);
u32 pppSetFogColor(u32, u32, u32, u32);
u32 pppSetFogClamp(u32, u32, u32, u32);
u32 pppSetMonochrome(u32, u32, u32, u32);
u32 pppMemClear(u32, u32, u32, u32);
u32 pppMoveLoopCon(u32, u32, u32, u32);
u32 pppAngMoveLoopCon(u32, u32, u32, u32);
u32 pppSclMoveLoopCon(u32, u32, u32, u32);
u32 ppp_fog_set_range(u32, u32, u32, u32);
u32 ppp_fog_set_color(u32, u32, u32, u32);
u32 ppp_fog_set_clamp(u32, u32, u32, u32);
u32 ppp_data_relocate(u32, u32, u32, u32);
u32 ke_shp_anim_init(u32, u32, u32, u32);
u32 KeThResHd_Init(u32, u32, u32, u32);
u32 sa__EVENT__static_init_and_destroy(u32, u32, u32, u32);
u32 func_0022d2e0(u32, u32, u32, u32);
u32 YI__MCARD__queue_get_info(u32, u32, u32, u32);
u32 YI__MCARD__queue_format(u32, u32, u32, u32);
u32 YI__MCARD__queue_chdir(u32, u32, u32, u32);
u32 YI__MCARD__queue_mkdir(u32, u32, u32, u32);
u32 YI__MCARD__queue_delete(u32, u32, u32, u32);
u32 yi_image_freeze_entry_ptr(u32, u32, u32, u32);
u32 YI__SEQUENCE__SetNumber(u32, u32, u32, u32);
u32 YI__SEQUENCE__SetZRotate(u32, u32, u32, u32);
u32 yi_sequence_set_color(u32, u32, u32, u32);
u32 func_0023a9c0(u32, u32, u32, u32);
u32 YI__LAYOUT__Control(u32, u32, u32, u32);
u32 func_0023f070(u32, u32, u32, u32);
u32 func_00241f20(u32, u32, u32, u32);
u32 func_00254020(u32, u32, u32, u32);
u32 func_00258120(u32, u32, u32, u32);
extern "C" u32 Tz_CmParty_FadeOutList(u32, u32, u32, u32) asm("_ZN2Tz7CmParty11FadeOutListEv");
extern "C" u32 Tz_CmParty_LeaveList(u32, u32, u32, u32) asm("_ZN2Tz7CmParty9LeaveListEv");
u32 func_0026db60(u32, u32, u32, u32);
extern "C" u32 Tz_Jiminy_WMRead(u32, u32, u32, u32) asm("_ZN2Tz6Jiminy6WMReadEv");
u32 func_00276c50(u32, u32, u32, u32);
u32 partyinfo_setup(u32, u32, u32, u32);
u32 itempicdraw_reset_state(u32, u32, u32, u32);
u32 select_free_tables(u32, u32, u32, u32);
u32 lead_data_static_init_destruct(u32, u32, u32, u32);
u32 func_00290f78(u32, u32, u32, u32);
extern "C" u32 Tz_LoadData_Clear(u32, u32, u32, u32) asm("_ZN2Tz8LoadData5ClearEi");
u32 jmcomplete_get_percent(u32, u32, u32, u32);
u32 ssl_wave_transfer(u32, u32, u32, u32);
u32 ssl_bgm_stop(u32, u32, u32, u32);
u32 ssl_bgm_fade(u32, u32, u32, u32);
u32 ssl_se_stop(u32, u32, u32, u32);
u32 ssl_voice_stop(u32, u32, u32, u32);
u32 sound_system_init(u32, u32, u32, u32);
u32 func_002ba2e8(u32, u32, u32, u32);
u32 func_002ba8e8(u32, u32, u32, u32);
u32 sound_cpp_static_init(u32, u32, u32, u32);
u32 func_002bafb0(u32, u32, u32, u32);
u32 se3d_set_distance_scale(u32, u32, u32, u32);
u32 SOUND__createSe(u32, u32, u32, u32);
u32 SOUND__destroySe(u32, u32, u32, u32);
u32 SOUND__createIopVoice(u32, u32, u32, u32);
u32 se_cpp_static_init(u32, u32, u32, u32);
u32 sound_get_bgm_wave_filename(u32, u32, u32, u32);
u32 unit_002bebd0__static_init_body(u32, u32, u32, u32);
u32 func_002c21e0(u32, u32, u32, u32);
u32 dk__WM_LANDING__static_init_body(u32, u32, u32, u32);
u32 worldmap__CameraManager__static_init_body(u32, u32, u32, u32);
u32 worldmap__Camera__static_init_body(u32, u32, u32, u32);
u32 worldmap__CloseUpCamera__static_init_body(u32, u32, u32, u32);
u32 Ti__Path__forward_pointer(u32, u32, u32, u32);
u32 Ti__Path__calc_current_condition(u32, u32, u32, u32);
u32 Ti__Path__static_init_body(u32, u32, u32, u32);
u32 Ti__MiniGame__stop(u32, u32, u32, u32);
u32 Ti__MiniGame___prepare_zone(u32, u32, u32, u32);
u32 Ti__LFlag__set(u32, u32, u32, u32);
extern "C" u32 Ti_MGObj_OVR_initialize(u32, u32, u32, u32) asm("_ZN2Ti5MGObj15_OVR_initializeEv");
u32 Ti__MGObj__check_all_leave(u32, u32, u32, u32);
u32 Ti__MGOarashi__update(u32, u32, u32, u32);
u32 Ti__MGOarashi__set_flag88(u32, u32, u32, u32);
u32 Ti__MGHachimitsu__update_camera(u32, u32, u32, u32);
u32 Ti__MGJump__task_exec(u32, u32, u32, u32);
u32 Ti__MGJump__empty_task_body(u32, u32, u32, u32);
u32 mgjumpplayer_override_cmd565(u32, u32, u32, u32);
u32 Ti__MG_ALEscape__task_update_camera(u32, u32, u32, u32);
u32 Ti__MG_ALEscape__post_exec(u32, u32, u32, u32);
u32 Ti__MG_ALEscape__exec(u32, u32, u32, u32);
u32 Ti__MG_EHSidecar__exec(u32, u32, u32, u32);
u32 Ti__MG_EHSidecar__post_exec(u32, u32, u32, u32);
u32 Ti__MG_EHSidecar__update_camera(u32, u32, u32, u32);
u32 Ti__MG_EHSidecar__static_init_body(u32, u32, u32, u32);
u32 Ti__MGUnitSeq__find_pair_value(u32, u32, u32, u32);
u32 unit_002e2f08__static_init_body(u32, u32, u32, u32);
u32 Ti__IntervalVoice__stop(u32, u32, u32, u32);
u32 Ti__IntervalVoice__update_all(u32, u32, u32, u32);
u32 unit_002e5f70__static_init_body(u32, u32, u32, u32);
u32 unit_002e7658__static_init_body(u32, u32, u32, u32);
u32 Ts__static_init_body(u32, u32, u32, u32);
u32 unit_002e8b50__static_init_body(u32, u32, u32, u32);
u32 Ts__FLARE__Free(u32, u32, u32, u32);
u32 flare_static_init_body(u32, u32, u32, u32);
u32 Ts__TARGET_SEARCHER__add(u32, u32, u32, u32);
u32 Ts__TARGET_SEARCHER__reset(u32, u32, u32, u32);
u32 Ts__ACTION_DICE__jump(u32, u32, u32, u32);
u32 action_dice_static_init_destruct(u32, u32, u32, u32);
u32 action_card_static_init_destruct(u32, u32, u32, u32);
u32 skateboard_jump_toward(u32, u32, u32, u32);
u32 skateboard_edge_start_on_path(u32, u32, u32, u32);
u32 skateboard_static_init(u32, u32, u32, u32);
u32 Ts__ACTION_LIMIT_HOVER__SetSpec(u32, u32, u32, u32);
u32 Ts__TRINITY_SHOT_OBJ__Ensure(u32, u32, u32, u32);
u32 menu_window_list_static_init(u32, u32, u32, u32);
u32 menu_mode_static_init(u32, u32, u32, u32);
u32 menu__Motion__start(u32, u32, u32, u32);
u32 menu__Motion__push_or_queue(u32, u32, u32, u32);
u32 movie_static_init(u32, u32, u32, u32);
u32 save_header_kh2s_merge_words(u32, u32, u32, u32);
u32 friend_fly_jump_toward(u32, u32, u32, u32);
u32 trapfunctions_static_init(u32, u32, u32, u32);
u32 YS__SINGLETON_EFFECT__start_bind(u32, u32, u32, u32);
u32 YS__SINGLETON_EFFECT__loop_end(u32, u32, u32, u32);
u32 __ieee754_acosf(u32, u32, u32, u32);
u32 __ieee754_atan2f(u32, u32, u32, u32);
u32 __ieee754_expf(u32, u32, u32, u32);
u32 __ieee754_fmodf(u32, u32, u32, u32);
u32 __ieee754_logf(u32, u32, u32, u32);
u32 memset(u32, u32, u32, u32);
u32 srand(u32, u32, u32, u32);
u32 offset_table_get_u16(u32, u32, u32, u32);
u32 func_01f18014(u32, u32, u32, u32);

u32 __register_frame_info(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00100690: definition moved into src/libgcc/unwind-dw2-fde.c

u32 __register_frame_info_table(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00100770: definition moved into src/libgcc/unwind-dw2-fde.c

u32 func_00101d50(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00101d50: definition moved into src/global/unit_00101d50.cpp

u32 gamemode_global_ctors(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00102278: definition moved into src/global/unit_00101d50.cpp

// 00102448: Tz::TaskYield, moved to src/global/unit_001022c0.cpp

// 00102730: moved to src/global/unit_001022c0.cpp

// 001029e8: moved to src/global/unit_001022c0.cpp

// 00102cf0: moved to src/common/unit_00102a70.cpp

// 001030e0: _GLOBAL__I_ stub, now made by gcc in src/common/title.cpp

// 00103f48: moved to src/common/unit_001031b0.cpp

// 001042f8: _GLOBAL__I_ stub, now made by gcc in src/common/gumibattle.cpp

// 001048d0: _GLOBAL__I_ stub, now made by gcc in src/common/gumimenu.cpp

// 001048f0: _GLOBAL__D_ stub, now made by gcc in src/common/gumimenu.cpp

// 00105530: _GLOBAL__I_ stub, now made by gcc in src/common/area.cpp

// 00105ec8: _GLOBAL__I_ stub, now made by gcc in src/common/shop.cpp

// 00106490: moved to src/anon/unit_00106490.cpp

u32 kn_friend_reset_globals_thunk(u32 a0, u32 a1, u32 a2, u32 a3);  // 00108068: moved to src/anon/unit_00108068.cpp

u32 to_109450_zero(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109340: moved to src/anon/unit_001085a8.cpp

u32 vram_block_reserve_default(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109670: moved to src/anon/unit_001085a8.cpp

u32 kn__Stitch__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00119bb8: definition moved into src/anon/unit_001195a8.cpp

u32 func_0011b3e0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0011b3e0: definition moved into src/anon/unit_0011a660.cpp

u32 kn__ModelBG__destroyModelObj(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0011f6c0: definition moved into src/anon/unit_0011c128.cpp

u32 kn_motion_construct_by_type_thunk(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00127dc8: definition moved into src/anon/unit_00127a88.cpp

u32 kn__Motion__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00127e88: definition moved into src/anon/unit_00127a88.cpp

u32 kn__Vif1PacketBuffer__ctor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133570: definition moved into src/anon/unit_00131418.cpp

u32 kn__Vif1PacketBuffer__addGsDirectPacket(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133b88: definition moved into src/anon/unit_00131418.cpp

u32 forward_sub24_to_1337f0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133ba0: definition moved into src/anon/unit_00131418.cpp

u32 forward_sub24_to_133848(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133bb8: definition moved into src/anon/unit_00131418.cpp

u32 forward_sub24_to_133898(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133bd0: definition moved into src/anon/unit_00131418.cpp

u32 forward_sub24_to_1338e8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133be8: definition moved into src/anon/unit_00131418.cpp

u32 forward_sub24_to_133938(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133c00: definition moved into src/anon/unit_00131418.cpp

u32 forward_sub24_to_133980(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133c60: definition moved into src/anon/unit_00131418.cpp

u32 kn__Vif1PacketBuffer__addRefPacket(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133c78: definition moved into src/anon/unit_00131418.cpp

// 001374a8: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/bgm.cpp

u32 func_00138d30(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00138d30: definition moved into src/anon/unit_00138480.cpp

u32 func_00138d48(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00138d48: definition moved into src/anon/unit_00138480.cpp

// 0013a898: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/field2dd.cpp

u32 unit_0013a8b8__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013df98: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__ObjCamera__loadPreset1(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00140e00: definition moved into src/anon/unit_0013fca8.cpp

u32 dk__ObjCamera__loadPreset0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00140e18: definition moved into src/anon/unit_0013fca8.cpp

u32 dk__ObjCamera__reloadPreset(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00140ef8: definition moved into src/anon/unit_0013fca8.cpp

u32 dk__Octree__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00144410: definition moved into src/anon/unit_00142c90.cpp

u32 dk__Aabbox__Aabbox_4_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001445d0: definition moved into src/anon/unit_00144450.cpp

u32 dk__Aabbox__Aabbox_4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001445e8: definition moved into src/anon/unit_00144450.cpp

// 00149428: moved to src/harata/libdk/mapfile.cpp

// 00149bd0: moved to src/harata/libdk/mapfile.cpp

u32 unit_0014c7f0__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014d278: definition moved into src/anon/unit_0014c7f0.cpp

// 0014d640: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_0014d298.cpp

// 0014e620: moved to src/harata/libdk/fpscamera.cpp

// 0014ec98: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/fpscamera.cpp

u32 dk__LAYER_MAP__init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014f1c8: definition moved into src/anon/unit_0014ecb8.cpp

u32 func_00150dc0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00150dc0: definition moved into src/anon/unit_0014ecb8.cpp

// 00155460: moved to src/anon/unit_00153ea0.cpp
u32 dk__GAUGE_FRIEND__damageSmall(u32 a0, u32 a1, u32 a2, u32 a3);

// 00155478: moved to src/anon/unit_00153ea0.cpp
u32 dk__GAUGE_FRIEND__damageMiddle(u32 a0, u32 a1, u32 a2, u32 a3);

// 00155490: moved to src/anon/unit_00153ea0.cpp
u32 dk__GAUGE_FRIEND__damageLarge(u32 a0, u32 a1, u32 a2, u32 a3);

// 001565a8: moved to src/anon/unit_00153ea0.cpp
u32 gauge_player_hide_overlay_sprite(u32 a0, u32 a1, u32 a2, u32 a3);

// 001574d8: moved to src/anon/unit_00153ea0.cpp
u32 dk__GAUGE_PLAYER__resetSummonFace(u32 a0, u32 a1, u32 a2, u32 a3);

// 001576a0, 001576b8, 001576d0: moved to src/anon/unit_00157688.cpp
// 00158030: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_00157688.cpp

// 00158990: _GLOBAL__I_ stub, now made by gcc in src/yasui/libys/light.cpp

// 00159030: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/bookcamera.cpp

// 00159770: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_00159240.cpp

u32 dk__ObjEntry__hide(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0015c4a0: definition moved into src/anon/unit_0015bab8.cpp

u32 dk__MapColor__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0015cd90: definition moved into src/anon/unit_0015cb18.cpp

// 0015d400: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_0015cdb0.cpp

// 0015d7e8: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_0015d440.cpp

// 0015eb68: moved to src/anon/unit_0015e070.cpp

// 0015f7b0: moved to src/harata/libdk/map_effect.cpp

// 001604d8: moved to src/harata/libdk/bgobj.cpp

// 00160940: moved to src/harata/libdk/bgobj.cpp

// 00161488: moved to src/anon/unit_001611a8.cpp

u32 dk__ObjOcc__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00165f50: definition moved into src/anon/unit_00165db8.cpp

u32 unit_001664c0__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00167288: definition moved into src/anon/unit_001664c0.cpp

// 001681d8: moved to src/anon/unit_00167358.cpp

// 001688c8: moved to src/yasui/libys/file.cpp

// 00168a80: _GLOBAL__I_ stub, now made by gcc in src/yasui/libys/file.cpp

u32 ys_obj_get_first_motion_data(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016a140: definition moved into src/anon/unit_00169f98.cpp

u32 YS__OBJ___OVR_exec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016a9a0: definition moved into src/anon/unit_00169f98.cpp

u32 YS__OBJ__stop_end(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016c5a0: definition moved into src/anon/unit_00169f98.cpp

// 0016cb88: moved to src/anon/unit_0016c770.cpp

// 0016d0f0: moved to src/anon/unit_0016c770.cpp

// 0016d280: moved to src/anon/unit_0016c770.cpp

// 0016e8b8: moved to src/anon/unit_0016d2e0.cpp

u32 func_00170518(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00170518: definition moved into src/anon/unit_0016e8f8.cpp

u32 YS__trap2_static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00175550: definition moved into src/anon/unit_00171e58.cpp

// 001776f8: moved to src/yasui/libys/party.cpp

// 0017a8b8: _GLOBAL__I_ stub, now made by gcc in src/yasui/libys/player.cpp

u32 YS__ACTION__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0017bf00: definition moved into src/anon/unit_0017a8f8.cpp

// 0017e838: moved to src/yasui/libys/friend.cpp

// 0017ec80: moved to src/yasui/libys/motion.cpp

// 0017f5e0: moved to src/yasui/libys/motion.cpp

// 00182760: moved to src/yasui/libys/areadata.cpp

// 00183048: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_00182780.cpp

// 00186148: moved to src/anon/unit_00185d10.cpp
u32 func_00186148(u32 a0, u32 a1, u32 a2, u32 a3);

// 00187868: moved to src/anon/unit_00185d10.cpp
u32 btlobj_dead_stop_all(u32 a0, u32 a1, u32 a2, u32 a3);

// 00188828: moved to src/anon/unit_00188550.cpp
u32 YS__ACT__static_init(u32 a0, u32 a1, u32 a2, u32 a3);

u32 YS__NPC__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018c898: definition moved into src/yasui/libys/npc.cpp

// 0018d010: moved to src/yasui/libys/damage.cpp

u32 func_0018f1e0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018f1e0: definition moved into src/anon/unit_0018f140.cpp

u32 target_record_set_from_target(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00190908: definition moved into src/anon/unit_001900d0.cpp

u32 YS__TARGET__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00191738: definition moved into src/anon/unit_001900d0.cpp

// 00191990 YS::STATUS::CageOn: moved to src/yasui/libys/status.cpp

// 00191f00: _GLOBAL__I_ stub, now made by gcc in src/yasui/libys/status.cpp

// 00193018: moved to src/yasui/libys/message.cpp

u32 func_00194070(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00194070: definition moved into src/anon/unit_00193be8.cpp

u32 func_00194088(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00194088: definition moved into src/anon/unit_00193be8.cpp

u32 YS__OBJ__texanm_set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001940a0: definition moved into src/anon/unit_00193be8.cpp

u32 func_001940f0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001940f0: definition moved into src/anon/unit_00193be8.cpp

u32 func_00194108(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00194108: definition moved into src/anon/unit_00193be8.cpp

u32 YS__OBJ__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00194750: definition moved into src/anon/unit_00193be8.cpp

u32 YS__HISTORY__set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001956d0: definition moved into src/anon/unit_00194790.cpp

u32 idset_group_remove(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001956e8: definition moved into src/anon/unit_00194790.cpp

u32 idset_group_clear_current(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00195720: definition moved into src/anon/unit_00194790.cpp

u32 YS__EVENT__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00197f60: definition moved into src/anon/unit_00195d00.cpp

// 00199188: moved to src/anon/unit_00198e40.cpp

// 00199668: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_001991a8.cpp

u32 func_0019b4d0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019b4d0: definition moved into src/anon/unit_00199688.cpp

u32 YS__UNIT_GROUP__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019ba20: definition moved into src/anon/unit_00199688.cpp

u32 YS__BLUR__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019ee60: definition moved into src/anon/unit_0019ea10.cpp

u32 YS__ACTION_BLOW__end(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019fbc8: definition moved into src/anon/unit_0019fb70.cpp

u32 func_001a0470(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a0470: definition moved into src/anon/unit_0019fb70.cpp

u32 unit_0019fb70__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a2898: definition moved into src/anon/unit_0019fb70.cpp

// 001a28f8: moved to src/anon/unit_001a28f8.cpp

// 001a3e30: moved to src/anon/unit_001a3d70.cpp

// 001a5970: moved to src/anon/unit_001a4db0.cpp

// 001a5b38: moved to src/anon/unit_001a4db0.cpp

// 001a69d0: _GLOBAL__I_ stub, now made by gcc in src/yasui/libys/magic.cpp

// 001a7568: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_001a6a10.cpp

// 001a8058: _GLOBAL__I_ stub, now made by gcc in src/yasui/libys/bg.cpp

// 001a8438: moved to src/anon/unit_001a82f0.cpp

// 001a8598: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_001a82f0.cpp

u32 YS__MESSAGEDRAW__set_window(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001aa668: definition moved into src/anon/unit_001a9130.cpp

u32 YS__MESSAGEDRAW__set_line_space(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001aa6d0: definition moved into src/anon/unit_001a9130.cpp

u32 YS__FONT__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001aba98: definition moved into src/anon/unit_001ab598.cpp

// 001abb78: moved to src/anon/unit_001abb28.cpp

// 001ac6d0: moved to src/anon/unit_001abb28.cpp

// 001ad970: moved to src/anon/unit_001abb28.cpp

u32 YS__VOICE_IOP__play(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b0370: definition moved into src/anon/unit_001ada38.cpp

u32 unit_001ada38__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b0428: definition moved into src/anon/unit_001ada38.cpp

u32 YS__LIGHT__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b1d00: definition moved into src/anon/unit_001b14d8.cpp

// 001b2708: moved to src/anon/unit_001b1d20.cpp

u32 YS__ACTION_CARPETJUMP__land(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b2cf8: definition moved into src/anon/unit_001b2780.cpp

u32 to_1bbf80_field28(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b5c60: definition moved into src/anon/unit_001b2780.cpp

u32 func_001b6ca8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b6ca8: definition moved into src/anon/unit_001b6a50.cpp

u32 YS__ACTION_FLYJUMP__land(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b6f88: definition moved into src/anon/unit_001b6a50.cpp

u32 unit_001b6a50__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b82b8: definition moved into src/anon/unit_001b6a50.cpp

// 001b8780: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_001b82d8.cpp

u32 unit_001b87a0__global_ctors(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ba0f8: definition moved into src/anon/unit_001b9880.cpp

// 001ba7c0: _GLOBAL__I_ stub, now made by gcc in src/yasui/libys/itemeffect.cpp

u32 YS__MISSION__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001bc268: definition moved into src/yasui/libys/mission.cpp

u32 YS__FIELD_COMMAND__make_limit_menu(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001bed30: definition moved into src/anon/unit_001bc568.cpp

u32 YS__ATTACK_CHECK__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c0618: definition moved into src/anon/unit_001bff88.cpp

// 001c2b18: moved to src/anon/unit_001c0638.cpp
u32 unit_001c0638__static_init(u32 a0, u32 a1, u32 a2, u32 a3);

u32 unit_001c4050__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c40c0: definition moved into src/anon/unit_001c4050.cpp

u32 unit_001c4dc8__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c5128: definition moved into src/anon/unit_001c4dc8.cpp

u32 unit_001c6c60__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c6e18: definition moved into src/anon/unit_001c6c60.cpp

// 001c7b48: moved to src/anon/unit_001c7148.cpp (linked unit)

// 0x1c8d60: moved to src/yasui/libys/summon.cpp

// 001c8e60 _GLOBAL__I_ (static-init stub): moved to src/yasui/libys/mutex.cpp (linked unit).

// 001cd620: moved to src/anon/unit_001cd548.cpp

// 001ce6c8: moved to src/anon/unit_001cd660.cpp
u32 unit_001cd660__static_init(u32 a0, u32 a1, u32 a2, u32 a3);

u32 YS__ACTION_LKDASH_JUMP__land(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ce820: definition moved into src/anon/unit_001ce6e8.cpp

u32 YS__ACTION_LM_DOLPHIN__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d3090: definition moved into src/anon/unit_001d2810.cpp

// 001d35c0: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_001d30b0.cpp

// 001d3be8 (_GLOBAL__I_ stub): moved to src/anon/unit_001d35e0.cpp

u32 func_001d4fd0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d4fd0: definition moved into src/anon/unit_001d4f40.cpp

u32 YS__EVENT_SKIP__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d5a20: definition moved into src/anon/unit_001d4f40.cpp

u32 YS__CROWD_N_MU060__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d68c0: definition moved into src/anon/unit_001d63a8.cpp

u32 unit_001d7458__global_ctors(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d9ce0: definition moved into src/anon/unit_001d7458.cpp

u32 YS__JIGSAW__get(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d9d28: definition moved into src/anon/unit_001d9d00.cpp

u32 unit_001d9d00__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dbba0: definition moved into src/anon/unit_001d9d00.cpp

// 001dbf90: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_001dbbe0.cpp

u32 to_1e34e0_field28(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dcc00: definition moved into src/anon/unit_001dbfd8.cpp

u32 ryj__EFFECT__set_draw_first(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dcc18: definition moved into src/anon/unit_001dbfd8.cpp

u32 ryj__EFFECT__set_pause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dd198: definition moved into src/anon/unit_001dbfd8.cpp

u32 ryj__EFFECT__SetFogColor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dd1c8: definition moved into src/anon/unit_001dbfd8.cpp

u32 ryj__EFFECT__SetFogClamp(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dd1e8: definition moved into src/anon/unit_001dbfd8.cpp

u32 ryj__EFFECT__Monochrome(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dd208: definition moved into src/anon/unit_001dbfd8.cpp

u32 ryj_effect_static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ddcb0: definition moved into src/anon/unit_001dd920.cpp

u32 ryj__PAX__Setup(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001de750: definition moved into src/anon/unit_001ddcf0.cpp

u32 ryj__PAX__Shift(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001de770: definition moved into src/anon/unit_001ddcf0.cpp

u32 func_001e02a0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e02a0: definition moved into src/anon/unit_001deb58.cpp

u32 ryj__PAX__MANAGER__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e0378: definition moved into src/anon/unit_001deb58.cpp

// 001e07c8: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_001e0398.cpp

// 001e0b20: moved to src/rikeda/saveram_gumibattle.cpp

// 001e0c58: _GLOBAL__I_ stub, now made by gcc in src/rikeda/saveram_gumibattle.cpp

u32 ryj__LAST_XEMNUS_LASER__sort_pos_list_10(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e2620: definition moved into src/anon/unit_001e0cb8.cpp

u32 ryj__LAST_XEMNUS_LASER__sort_pos_list_200(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e2640: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppSetFogParam(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e7018: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppSetFogColor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e7030: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppSetFogClamp(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e7050: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001efb40: definition moved into src/anon/unit_001ef780.cpp

u32 pppAngMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001efc48: definition moved into src/anon/unit_001ef780.cpp

u32 pppSclMoveLoopCon2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001efd60: definition moved into src/anon/unit_001ef780.cpp

u32 pppKeThResCon(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001f4fe0: definition moved into src/anon/unit_001f45f8.cpp

u32 pppSnoScaleAllCon(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0020d178: definition moved into src/anon/unit_0020d178.cpp

u32 ppp_data_relocate_inplace(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0020efe8: definition moved into src/anon/unit_0020efe8.cpp

u32 KeLnsCrn_SetShp(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0021fe08: definition moved into src/anon/unit_0021e988.cpp

u32 sa__EVENT__setDeleteMarkTask(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00227a08: definition moved into src/anon/unit_00224780.cpp

u32 sa__EVENT__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00228450: definition moved into src/anon/unit_00224780.cpp

u32 sa__MUSICAL_SCORE_BASE__create(u32 a0, u32 a1, u32 a2, u32 a3);  // 00229430: moved to src/sasa/musical_score.cpp (linked unit)

u32 func_00229e28(u32 a0, u32 a1, u32 a2, u32 a3);  // 00229e28: moved to src/sasa/musical_combo.cpp (linked unit)

u32 func_00229e40(u32 a0, u32 a1, u32 a2, u32 a3);  // 00229e40: moved to src/sasa/musical_combo.cpp (linked unit)

u32 func_0022d318(u32 a0, u32 a1, u32 a2, u32 a3);  // 0022d318: moved to src/sasa/event_layout.cpp (linked unit)

u32 func_00234570(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00234570: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__EntryFormat(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002345f0: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__EntryChangedir(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00234630: definition moved into src/anon/unit_002335e8.cpp

u32 func_00234650(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00234650: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__EntryDelete(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002346a0: definition moved into src/anon/unit_002335e8.cpp

u32 YI__LAYOUT__GetImageUnit(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023c4d8: definition moved into src/anon/unit_0023bc58.cpp

u32 func_0023d808(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023d808: definition moved into src/anon/unit_0023d260.cpp

u32 func_0023fa70(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023fa70: definition moved into src/anon/unit_0023f5b8.cpp

u32 obj_save_header_merge_words(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002422a0: definition moved into src/anon/unit_00241fd0.cpp


u32 Tz__CmTop__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00258190: definition moved into src/anon/unit_00254020.cpp

u32 func_0025f7d8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0025f7d8: definition moved into src/anon/unit_0025f6b8.cpp


u32 duplicate_unplaced_00276fd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return jmcomplete_get_percent(a0, a1, a2, a3);
}

u32 func_00280eb0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00280eb0: definition moved into src/anon/unit_0027f2b0.cpp

u32 Tz__ItemInfo__SetItemInfo(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00281f48: definition moved into src/anon/unit_00281cf0.cpp

u32 item_info_clear_table(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00281f70: definition moved into src/anon/unit_00281cf0.cpp

u32 func_002854c0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002854c0: definition moved into src/anon/unit_002853b8.cpp

u32 func_00288b00(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00288b00: definition moved into src/anon/unit_00288b00.cpp

u32 Tz__MenuItem__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0028c838: definition moved into src/anon/unit_0028bfc0.cpp

u32 menufile_read_request(u32 a0, u32 a1, u32 a2, u32 a3);  // 002909f0: moved to src/anon/unit_0028f1e0.cpp

u32 loaddata_clear_13ec(u32 a0, u32 a1, u32 a2, u32 a3);  // 00292550: moved to src/anon/unit_00290f78.cpp

u32 Tz__ChgWeapon__LoadWeaponThread(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002933b8: definition moved into src/anon/unit_00292e60.cpp

extern "C" u32 func_00293da0(u32, u32, u32, u32) asm("_ZN2Tz6JMData7DestroyEi");

u32 jmworldsel_show_help_48cb(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002956a0: definition moved into src/anon/unit_00292e60.cpp

u32 jmstory_show_help_48d7(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002978d0: definition moved into src/anon/unit_00295d28.cpp

u32 jmsynthe_draw_help_mess(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002a7470: definition moved into src/anon/unit_002a7308.cpp

u32 jmminigame_draw_help_mess(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002a8748: definition moved into src/anon/unit_002a8748.cpp

u32 jmquest_draw_help_mess(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002a9888: definition moved into src/anon/unit_002a92a0.cpp

u32 sound_wave_transfer(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba188: definition moved into src/anon/unit_002b9ab8.cpp

u32 SOUND__bgmStop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba298: definition moved into src/anon/unit_002b9ab8.cpp

u32 SOUND__bgmFadeOut(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba2b0: definition moved into src/anon/unit_002b9ab8.cpp

u32 sound_system_se_stop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba310: definition moved into src/anon/unit_002b9ab8.cpp

u32 func_002baa48(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002baa48: definition moved into src/anon/unit_002b9ab8.cpp

u32 sound_cpp_global_ctor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bac58: definition moved into src/anon/unit_002b9ab8.cpp

// 002bb050: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_002bac78.cpp

u32 func_002bc458(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bc458: definition moved into src/anon/unit_002bb8b0.cpp

u32 se_cpp_global_ctor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bc938: definition moved into src/anon/unit_002bb8b0.cpp

u32 offset_table_get_u16_any(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bc990: definition moved into src/anon/unit_002bc978.cpp

u32 sound_get_bgm_wave_filename_from_header(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bd2f0: definition moved into src/anon/unit_002bc978.cpp

u32 unit_002bebd0__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c0820: definition moved into src/anon/unit_002bebd0.cpp

u32 worldmap__ActionDash__party_jump(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c1990: definition moved into src/anon/unit_002c10e0.cpp

// 0x002c21e8: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_002c1e80.cpp (file statics at 0x1e2bca0)

u32 func_002c23d8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c23d8: definition moved into src/anon/unit_002c2228.cpp

u32 dk__WM_LANDING__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c5388: definition moved into src/anon/unit_002c4ca8.cpp

u32 dk__WM_OBJ___OVR_post_exec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c55f0: definition moved into src/anon/unit_002c53c8.cpp

u32 func_002c5f48(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c5f48: definition moved into src/anon/unit_002c53c8.cpp

u32 func_002c5f60(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c5f60: definition moved into src/anon/unit_002c53c8.cpp

u32 func_002c5f78(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c5f78: definition moved into src/anon/unit_002c53c8.cpp

u32 worldmap__Player__endDash(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c5fa0: definition moved into src/anon/unit_002c53c8.cpp

u32 worldmap__CameraManager__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c6400: definition moved into src/worldmap/cameramanager.cpp

// 002c6e78: moved to src/anon/unit_002c6420.cpp (linked unit)

u32 func_002cac40(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x2cac40: moved to src/anon/unit_002ca0e0.cpp


u32 worldmap__CloseUpCamera__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x2cb1e0: moved to src/anon/unit_002cac58.cpp


u32 Ti__Path__forward_pointer_1c(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002cbcf0: definition moved into src/taito/path.cpp

u32 func_002cbd08(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002cbd08: definition moved into src/taito/path.cpp

u32 func_002cbec0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002cbec0: definition moved into src/taito/path.cpp

u32 Ti__Path__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ce938: definition moved into src/taito/path.cpp

u32 func_002cec08(u32 a0, u32 a1, u32 a2, u32 a3);  // 002cec08: moved to src/taito/minigame_base.cpp (linked unit)

u32 func_002cedb8(u32 a0, u32 a1, u32 a2, u32 a3);  // 002cedb8: moved to src/taito/minigame_base.cpp (linked unit)

u32 func_002cf248(u32 a0, u32 a1, u32 a2, u32 a3);  // 002cf248: moved to src/taito/minigame_base.cpp (linked unit)

u32 Ti__MGPlayer___OVR_post_exec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1228: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGOarashi__stop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1880: definition moved into src/anon/unit_002cf260.cpp

u32 func_002d1f68(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1f68: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGOarashi__task_set_flag88(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d2058: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGOarashi___prepare_zone(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d2140: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGHachimitsu__stop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d7408: definition moved into src/anon/unit_002d6f70.cpp

u32 Ti__MGHachimitsu__task_update_camera(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d8d08: definition moved into src/anon/unit_002d6f70.cpp

u32 func_002dba28(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dba28: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJump__stop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dc7d0: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJump__task_exec_thunk(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dd1b0: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJump__task_empty(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dd1d0: definition moved into src/anon/unit_002da040.cpp

u32 func_002ddbd8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ddbd8: definition moved into src/anon/unit_002dd650.cpp

u32 func_002e0858(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e0858: definition moved into src/anon/unit_002de3c8.cpp

u32 Ti__MG_ALEscape__task_update_camera_thunk(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e1770: definition moved into src/anon/unit_002de3c8.cpp

u32 Ti__MG_ALEscape__task_post_exec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e1788: definition moved into src/anon/unit_002de3c8.cpp

u32 Ti__MG_ALEscape__task_exec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e18b8: definition moved into src/anon/unit_002de3c8.cpp

// 002e2428: moved to src/anon/unit_002e1908.cpp

// 002e2c50: moved to src/anon/unit_002e1908.cpp

// 002e2c68: moved to src/anon/unit_002e1908.cpp

// 002e2c80: moved to src/anon/unit_002e1908.cpp

// 002e2e90: moved to src/anon/unit_002e2d18.cpp

// 002e33d8: moved to src/anon/unit_002e2f08.cpp

// 002e33f8: moved to src/anon/unit_002e2f08.cpp

// 002e3ca8: moved to src/anon/unit_002e2f08.cpp

// 002e3cc8: moved to src/anon/unit_002e2f08.cpp

// 002e3ef8: moved to src/anon/unit_002e2f08.cpp

u32 unit_002e5f70__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e7638: definition moved into src/anon/unit_002e5f70.cpp

// 002e7aa0: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_002e7658.cpp

u32 func_002e7c00(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e7c00: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e7cd0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e7cd0: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e7f38(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e7f38: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e80b0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e80b0: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e80e8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e80e8: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e8138(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e8138: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e8248(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e8248: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e82b8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e82b8: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e82d8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e82d8: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e8318(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e8318: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e8338(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e8338: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e8358(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e8358: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e83e8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e83e8: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e84c0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e84c0: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e86a0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e86a0: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e86f0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e86f0: definition moved into src/anon/unit_002e7b10.cpp

u32 func_002e8ae8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e8ae8: definition moved into src/anon/unit_002e7b10.cpp

u32 Ts__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e8b10: definition moved into src/anon/unit_002e7b10.cpp

// 002e8b68: moved to src/anon/unit_002e8b50.cpp

// 002e8c10: moved to src/anon/unit_002e8b50.cpp

// 002e8ff8: moved to src/anon/unit_002e8b50.cpp

// 002e9080: moved to src/anon/unit_002e8b50.cpp

// 002e90a8: moved to src/anon/unit_002e8b50.cpp

// 002e9208: moved to src/anon/unit_002e8b50.cpp

// 002e9988: _GLOBAL__I_ stub, now made by gcc in src/sugi/flare.cpp

u32 Ts__ACTION_DICE__jump_slot(u32 a0, u32 a1, u32 a2, u32 a3);  // 002eab70: moved to src/anon/unit_002eaa68.cpp

u32 Ts__ACTION_DICE__jump_wrap(u32 a0, u32 a1, u32 a2, u32 a3);  // 002eac98: moved to src/anon/unit_002eaa68.cpp

u32 Ts__ACTION_DICEJUMP__land(u32 a0, u32 a1, u32 a2, u32 a3);  // 002eacd0: moved to src/anon/unit_002eaa68.cpp

u32 Ts__ACTION_DICEBLOW__jump(u32 a0, u32 a1, u32 a2, u32 a3);  // 002eace8: moved to src/anon/unit_002eaa68.cpp

u32 Ts__ACTION_DICE__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 002ead78: moved to src/anon/unit_002eaa68.cpp

// 002eaf18: _GLOBAL__I_ stub, now made by gcc in src/anon/unit_002eae08.cpp

// 002ebc00: moved to src/anon/unit_002eaf38.cpp

// 002ec138: moved to src/anon/unit_002eaf38.cpp

// 002ec560: moved to src/anon/unit_002eaf38.cpp

// 002ecaa8: moved to src/anon/unit_002ec5f8.cpp

// 002ecd58: moved to src/anon/unit_002ec5f8.cpp

u32 unit_002ecdb0__static_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ee568: definition moved into src/anon/unit_002ecdb0.cpp

// 002ee888: _GLOBAL__I_ stub, now made by gcc in src/menu/tutorial_widget.cpp

// 002eedc0: moved to src/anon/unit_002ee8a8.cpp

// 002eedd8: moved to src/anon/unit_002ee8a8.cpp

// 002eeeb0: moved to src/anon/unit_002ee8a8.cpp

// 002ef328: moved to src/anon/unit_002ef1f8.cpp

// 002ef7a0: moved to src/anon/unit_002ef6b0.cpp

// 002ef8b0: moved to src/anon/unit_002ef6b0.cpp

// 002f06b0: moved to src/anon/unit_002efd68.cpp

// 002f06e8: moved to src/anon/unit_002efd68.cpp

// 002f0850: moved to src/naka/libkn/trapfunctions.cpp

// 002f0870: moved to src/naka/libkn/trapfunctions.cpp

// 002f0ce0: moved to src/naka/libkn/trapfunctions.cpp

// 002f0f30: moved to src/naka/libkn/trapfunctions.cpp

// 002f0f98: moved to src/naka/libkn/trapfunctions.cpp

// 002f1030: moved to src/naka/libkn/trapfunctions.cpp

// 002f1270: moved to src/naka/libkn/trapfunctions.cpp

u32 func_002f8aa0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002f8aa0: definition moved into src/newlib/libm/wf_acos.c

u32 func_002f8ad0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002f8ad0: definition moved into src/newlib/libm/wf_atan2.c

u32 to_2f97c8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002f8ae8: definition moved into src/newlib/libm/wf_exp.c

u32 to_2f9a38(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002f8b00: definition moved into src/newlib/libm/wf_fmod.c

u32 logf(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002f8b18: definition moved into src/newlib/libm/wf_log.c

u32 YS__PARTY__create_attack_obj(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031a030: definition moved into src/anon/unit_003197d0.cpp

u32 YS__STDOBJ__attack_combo_start(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031a048: definition moved into src/anon/unit_003197d0.cpp

u32 YS__WINDOW_BASE__set_select(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031fb60: definition moved into src/anon/unit_0031f2f8.cpp

u32 ys_window_set_tail(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031fb78: definition moved into src/anon/unit_0031f2f8.cpp

u32 ys_window_set_tutorial_part(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031fd60: definition moved into src/anon/unit_0031f2f8.cpp
