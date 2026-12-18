/*
 * Declarations collected for the auto80_199_queue collection file: externs and small struct views
 * for functions from many systems. Kept generated; included by many units.
 */
#pragma once
#include "../common/types.h"
#include "../kn/fvector.hpp"

// Auto-collected declarations for auto80_199_queue.cpp.
// Keep this file generated-only.

void abort(void) __attribute__((noreturn));

extern u8 crt_eh_frame_begin;

extern u8 crt_frame_object;

extern u8 crt_jcr_list;

void __register_frame_info(void*, u32);

void func_00000000(void*) __attribute__((weak));

typedef void (*Fn0)(void);

typedef void (*Fn2)(u32, u32);

extern u32 menu_game_mode;

u32 func_00102c80(void);

u32 func_00103070(void);

u32 func_00104190(void);

u32 func_001045f0(void);

void GAME_MODE__getExecMode(void*);

extern u8 gumi_battle_mode;

extern u32 gumi_battle_ovl_allocator;

extern u32 pause_param;

u32 func_003058a0(...);

u32 func_01f18014(u32, u32);

u32 func_00106420(...);

u32 func_00170320(...);

u32 func_00170c00(...);

void dk__JumpEffect__outByType(u32);

u32 func_00103b38(...);

u32 func_002ee530();

void YS__RECOV__Exec(u32);

void AREA__Exit();

void YS__CONTINUE__Load();

void area_start_thread(void*);

void AREA__ClearMapJumpExec();

u32 TASK__kill(...);

extern s8 area_last_arrived;

struct S00104e98 {
    u32 unk0;

s32 counter;

u8 flag8;

u8 pad9[3];

u32 ptrC;

u32 ptr10;

};

u32 func_00105ee8(u32);

u32 sprintf(...);

extern u8 D_003a0000;

extern u8 str_xaplcloop;

u32 YS__CA_SHIP__IsSkipArea(u32, u32);

u32 YS__EVENT_SKIP__IsSkip(u32, u32);

s32 func_00105c30();

void kn__MemoryAllocator__MemoryAllocator(u32, u32, u32);

u32 func_00106178(u32, u32);

extern u32 kn_memory_allocator_current;

u32 forward_sub24_to_133848(u32, u32, u32, u32);

void kn__Vif1__addGsDirectPacket(u32, u32, u32);

extern u8 D_003b0000;

void kn__Vif1__openGsRegisterPacket(void*);

void kn__Vif1__setGsRegisterPacket(u32, u64);

u32 kn__Vif1__releasePacketBuffer(...);

extern u32 kn_vu1draw_packet_buffer;

extern u32 kn_vu1draw_draw_queue_slots;

extern u32 kn_vu1draw_shadow_queue;

extern u32 kn_vu1draw_shadow_queue_count;

extern u32 kn_draw_bump_alloc_ptr;

void kn__Vif1__addFlushTag();

extern u8 kn_vu1draw_callback_list;

void YS__FRIEND___OVR__destroy(void*);

u32 func_00190878(...);

u32 kn__Friend__is_active_enemy_target(void*);

u32 func_001901c0(void*);

u32 count_div4_compare(u32);

u32 check_2924_lt14(void*);

u32 func_00111e20(void*);

extern u32 kn_friend_party_chara;

u32 kn_friend_can_attack_target(void*);

void func_00110618(void*);

void kn__Friend__followPlayer(void*);

void YS__PARTY___OVR_attack_callback(void*, u32, u32, u32);

u32 func_00190140(...);

u32 obj_exists_with_flag4(u32 a0);

u32 kn__Friend__is_active_enemy_obj(u32 a0);

void kn__Friend__strike(void* a0, u32 a1, u32 a2, u32 a3);

u32 kn__Friend__isContinueAction(u32 a0);

void kn__Friend__setActionTimer(f32 a0, f32 a1, u32 a2);

void func_00110630(u32 a0);

u32 get_bit3_of_field2940(u32 a0);

f32 kn__Friend__getActionTimer(u32 a0);

u32 kn_friend_choose_action(u32 a0);

u32 func_001883d8(u32 a0, u32 a1);

u32 func_00188170(...);

extern u32 str_faint;

u32 func_0010f648(u32 a0);

struct Pair00116938 {
    f32 x;

f32 y;

};

extern Pair00116938 D_00347688[];

struct Pair00116990 {
    f32 x;

f32 y;

};

extern Pair00116990 D_003476b8[];

f32 angle_wrap_pi(f32 a0);

u32 sceVu0RotMatrixX(u32 a0, u32 a1, f32 a2);

u32 sceVu0RotMatrixY(u32 a0, u32 a1, f32 a2);

u32 sceVu0RotMatrixZ(u32 a0, u32 a1, f32 a2);

u32 sceVu0RotMatrix(u32 a0, u32 a1, void* a2);

f32 kn__FMatrix__determinant33(void* a0);

extern u32 kn_model_obj_list;

u32 slist_remove_node(u32 a0, u32 a1);

u32 func_00132350(u32 a0);

void kn__TEXAnmWork__set(u32 a0, u32 a1);

typedef u32 (*Fn4)(u32, u32, u32, u32);

void kn__TEXAnmWork__setDefaultSequence(u32 a0, u32 a1);

void kn__TEXAnmWork__resetDefaultSequence(u32 a0);

void kn__ModelObj__removeProperty();

u32 memcpy(u32 a0, u32 a1, u32 a2);

typedef u32 (*FnAlloc)(u32, u32, u32);

struct VObj {
    u32* vtbl;

};

VObj* kn__ModelMulti__getModel(u32 a0, u32 a1);

typedef u32 (*VCall48)(VObj*);

struct Obj {
    u32* vtbl;

};

void func_00124840(u32 a0);

typedef void (*VCall4)(Obj*, u32);

u32 kn__MotionPrototype0__getCnsPos(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6);

u32 kn__Chunk__getTag(u32 a0);

u8* kn__TEXAnmWork__getChunkData(u32 a0, u32 a1);

s32 kn__TEXAnmWork__getSequenceNo(u32 a0, u32 a1, u32 a2);

u32 vif1_packet_buffer_get_current(u32 a0);

void forward_sub24_to_1338e8(u32 a0, u32 a1, u32 a2, u32 a3);

void kn__Vif1PacketBuffer__swapBuffer(u32 a0);

u32 sceGsSyncPath(...);

u32 vif1_dma_hw_reset(void);

void sceDmaSend(u32 a0, u32 a1);

void poll_timer_status(void);

extern u32 kn_vif1_reset_packet;

extern u32 kn_vif1_dma_chan;

extern u8 kn_vif1_busy;

extern u32 kn_vif1_dmac_handler_id;

void forward_sub24_to_133980(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

void kn__Vif1PacketBuffer__getFreeSize(u32 a0);

extern u32 kn_vif1_packet_buffer;

extern u32 kn_vif1_end_packet;

extern u32 D_0032a850;

void kn__ObjObserver__replaceEntry(u32 a0, u32 a1, u32 a2);

extern u32 D_00347cf0;

u32 sound_get_seb_filename(u32 a0);

u32 func_00136790(u32 a0, u32 a1);

void dk__BGSE__readFileThread(u32 a0, u32 a1, u32 a2);

void SOUND__setSe(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6);

void sound_wait_transfer(u32 a0);

void func_001367c8(u32 a0);

void SOUND__bgmFadeOut(u32 a0, u32 a1);

void SOUND__bgmPlay(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);

extern u32 dk_bgse_bgm_slots;

extern u32 D_00347d40;

extern u32 D_00347d50;

void bgm_slot_set_volume(u32 a0, u32 a1);

void func_00136a50(void);

void dk__BGSE__playBackGroundSe(void);

extern u8 D_00347d54;

extern u8 D_00347d55;

extern u8 D_00347d56;

u32 func_0023a9c0(...);

u32 dk__Sprite__create(...);

s32 func_0023aa58(u32 a0);

u32 func_001395e8(...);

u32 func_00139610(...);

void func_00139638(u32 a0);

u32 dk__Obj2D__get2DPos(u32 a0, u32 a1);

void dk__Sprite__update(u32 a0);

extern u32 dk_obj2d_heap;

u32 func_00102788(...);

void func_00139200(u32 a0);

u32 YS__AREAINFO__IsMonochrome(u32 a0, u32 a1);

void ryj__EFFECT__Monochrome(u32 a0);

extern u8 area_current;

extern u32 dk_monochrome_mode;

extern u8 dk_monochrome_initialized;

void dk_command_draw_set_player_cmd(u32 a0, u32 a1);

void obj2d_push_manager0_if_menu(void);

void dk__COMMAND_ONE__init(void);

void dk__COMMAND_DRAW__COMMAND_DRAW(u32 a0);

void dk__COMMAND_DRAW__setup(u32 a0, u32 a1);

void dk__COMMAND_DRAW__off(void);

void obj2d_pop_manager_if_menu(void);

extern u32 dk_command_draw_instance;

void dk__COMMAND_DRAW__create(u32 a0);

void dk__COMMAND_DRAW__createBGSprite_2(u32 a0);

void dk__COMMAND_DRAW__createObj(u32 a0);

void dk__COMMAND_DRAW__on(void);

void dk__COMMAND_DRAW__leaveAll(void);

void dk__COMMAND_ONE__exit(void);

void func_00139858(u32 a0);

void dk__Obj2D__resetPauseGroup(u32 a0);

extern u32 D_004573c0;

extern u32 D_003484a8;

extern u32 D_003484d0;

extern u32 D_003484f8;

u32 dk__COMMAND_DRAW__isCommandSkip(...);

u32 func_0013cb90(void) asm("_ZN2dk12COMMAND_DRAW15getShortCutTypeEv");

u32 func_00138c10(...);

extern u32 D_00348578;

void dk__COMMAND_DRAW__releaseSlotsFromStart(u32 a0);

void dk__COMMAND_DRAW__resetBGskip(void);

void dk__Obj2D__resetLocalPauseGroup(u32 a0);

extern u8 dk_gauge_draw_on;

u32 func_001391c8(...);

void func_0013ee38(u32 a0, u32 a1);

void func_0013edd0(u32 a0, f32 a1) asm("_ZN2dk7Ft4Base6setRotEf");

void func_0013ee18(u32 a0, u32 a1);

void func_0014b208(u32 a0, u32 a1, u32 a2);

void func_0013ede0(u32 a0, u32 a1, u32 a2) asm("_ZN2dk7Ft4Base11setCenterXYEii");

u32 dk_obj2d_is_registered(...);

u32 func_001395a8(...);

void dk__Obj2D__resetLocalPause(u32 a0);

u32 func_00139598(...);

void dk__Obj2D__setLocalPause(u32 a0);

extern u32 D_003486a0;

extern u32 dk_lockon_pool;

extern u32 dk_jump_effect_type;

u32 func_0014df88(u32);

u32 func_0014e0d8(u32);

u32 func_0014e098(void);


u32 dk__JumpEffect__out(void);

void dk__KeyHoleJumpEffect__out(void);

u32 dk__FadeBlackJumpEffect__out(void);

void dk__StopJumpEffect__out(void);

u32 dk__JumpEffect__outInit(void);

struct Obj_0014aba8 { u8 pad[252]; u32 v252; };
Obj_0014aba8* func_0014aba8(...);

u32 func_0014aa58(u32, u32, u32);

u32 dk__FadeBlackJumpEffect__jumpEffectOut_task(void);

u32 func_0013f030(void);

u32 dk__Fade__fadeIn(u32, u32, u32);

u32 dk_jump_effect_wait_fade_task(void);

u32 func_0013f2e0(void);

u32 dk__FadeBlackJumpEffect__jumpEffectIn_task(void);

u32 func_00140dc0(...);

u32 dk__ObjCamera__reloadPreset(u32);

u32 func_001069e8(void);

u32 kn__pushCameraNumber(u32);

extern u8 dk_obj_camera_instance[];

extern u32 dk_octree_draw_file;

extern u32 dk_octree_coll_file;

extern u32 dk_octree_och_file;

extern u32 dk_octree_ocl_file;

extern u32 dk_octree_owa_file;

extern u32 dk_octree_mon_file;

u32 dk__OctDrawFile__deactivateId(u32, u32);

u32 clear_records_by_index(u32, u32);

u32 array_find_byte(u32, u32);

u32 mark_records_by_index(u32, u32);

extern u32 dk_octree_model;

extern f32 dk_vsync_func_frame_time;

u32 dk__OctDrawFile__clearObjDrawList(u32);

u32 kn__ModelObj__calc(u32);

u32 kn__ModelObj__playAnimation(u32, f32);

u32 dk__OctCollFile__getNormal(u32, u32, u32);

u32 octdrawfile_draw_request_clear_flag4(u32, u32);

extern u32 dk_octdrawfile_slot_table[];

u32 dk__OctDrawFile__drawModelBase(u32, u32);

u32 dk__Aabbox__intersectInBox(u32, u32);

u32 dk_octdrawfile_draw_object_shadow(u32, u32);

u32 func_001058e8(...);

u32 dk__Clock__vCountToHMSMS(u32, u32, u32, u32, u32);

u32 gif_dma_send_sync(u32);

u32 dk__TIMER__ctor(u32);

u32 dk_timer_create_with_param(u32, u32, u32, u32, u32, u32);

extern char str_09d[];

u32 YS__MESSAGEDRAW__MESSAGEDRAW(...);

u32 func_0023aa18(u32);

u32 func_0023aa38(u32);

u32 YS__MESSAGEDRAW__draw(...);

void func_001390c0(u32);

u32 dk__LEVEL_UP__calcPos(u32, u32, u32, u32, u32, u32);

void levelup_info_draw_main_message(u32, u32, u32, u32);

void dk__LEVEL_UP_SUMMON__draw(u32, u32, u32, u32);

void levelup_info_draw_sub_message(u32, u32, u32, u32);

u32 func_0023f800(...);

u32 func_0023fa08(...);

u32 func_0023f948(...);

u32 func_0023f908(...);

u32 Tz__Layout__create(u32, u32, u32, u32, u32, u32);

u32 func_0023f848(...);

u32 func_001708f8(...);

void func_00153cc8(u32, u32, u32, u32, u32);

u32 YS__OBJ__get_face(...);

void dk_face_calc_image_buffer_addrs(u32, u32, u32);

u32 YI__IMAGE__Init(...);

void YI__IMAGE__SetTexBP(u32, u32);

void YI__IMAGE__SetClutBP(u32, u32);

void YI__IMAGE__InitLoadImage(u32);

u32 state_index_0_1_2(u32, u32);

void dk__GAUGE_ENEMY__start(u32);

void dk__GAUGE_ENEMY__cure(u32, u32);

void dk__INFO_BASE__update(u32);

void func_00138c40(u32, u32, u32) asm("_ZN2dk6Sprite6setPosEii");

u32 dk__GAUGE_ENEMY__initBars(u32);

u32 func_0013dda0(u32);

void dk__FACE__reload(u32, u32, u32);

void func_00155528(u32);

u32 dk__GAUGE_FRIEND__getBaseSqNum(u32);

void dk__FACE__setFaceType_2(u32, u32, u32);

void dk_gauge_party_process_events(u32);

void gauge_friend_wait_appear(u32);

void dk__GAUGE_FRIEND__upDown(u32);

void gauge_friend_update_hp_rings(u32);

void gauge_friend_update_mp_ring(u32);

u32 state_code_is_2(u32);

u32 state_code_is_3(u32);

u32 gauge_player_calc_drive_bar_fill(u32, u32, u32);

u32 gauge_player_sheet_mode_is_zero(u32);

u32 gauge_player_sheet_mode_is_4(u32);

u32 dk__Obj2D__DoubleSuicideOn(...);

u32 dk_sprite_set_parent(...);

u32 gauge_player_hide_overlay_sprite(...);

u32 dk__GAUGE_PLAYER__getDriveInSqNum(u32);

extern "C" u32 func_002ba358() asm("_ZN5SOUND13isSeAlertPlayEv");

u32 func_00166cc8(u32);

void dk__GAUGE_PLAYER__setFace(u32);

u32 func_001396c0(u32);

u32 dk__GAUGE_STATUS__isDead(u32);

void func_002ba390();

void sound_se_alert_play_on();

void dk__GAUGE_PLAYER__checkHPold(u32);

void dk__GAUGE_PLAYER__createCircle(u32, u32, u32);

void dk__GAUGE_PLAYER__createBar(u32, u32, u32);

u32 qwbuf_alloc(...);

void gif_packet_add_ad_regs(u32, u32, u32, u32, u32);

void gif_packet_close(u32);

void cache_buff_handle_release(u32);

void gauge_one_send_ztest_always();

void YI__SPRITE__SetDrawZ(u32, u32);

void dk__Sprite__draw(u32);

u32 func_00158290(u32);

void dk__Obj2D__localHideByOwner(u32);

void dk__Obj2D__localShowGroup(u32);

void dk__CannonCamera__control(u32);

void dk__ObjCamera__setTargetFromObj(u32);

void dk__ObjCamera__calcEyeTarget(u32, u32, u32);

void func_0013fca8(u32);

u32 func_00140df0();

void func_00140dd0(u32);

u32 func_00139538(...);

void YS__MESSAGEDRAW__Draw(u32, u32, u32, u32, u32, u32, u32);

u32 func_0013a7e8(u32);

u32 func_0013d7e0();

void func_00138d60(u32, u32, u32, u32, u32, u32, u32);

void YI__SEQUENCE__Control(u32);

void dk__Sprite3D__update(u32);

void func_00139170();

void YI__SEQUENCE__Draw(u32);

extern void dk__Octree__enableGroup(u32);

extern void pointlight_clear_flag_by_id(u32);

extern void dk__ObjEntry__show(u32);

extern void ryj__PAX__start_group(void*, u32, u32, u32, u32, u32);

extern u64 dk_map_group_mask;

extern u8 dk_map_pax_exist;

extern u8 dk_map_pax[];

extern void func_001ddd10(void*);

extern void func_001ddd88(void*);

extern void dk__BgObj__calcMotionBoundingBox(void*);

extern void dk__BgObj__draw(void*);

extern void dk__Octree__insertDrawObject(void*);

extern void dk_octree_request_draw_object(void*);

extern void dk__Motion__get_anim_matrix(u32, f32);

u32 YS__FILE__Init(u32);

u32 pad_system_init();

u32 databuff_attach();

u32 YS__OBJENTRY__Load();

u32 YS__PROGRESS__Read();

u32 YS__BATTLE__SysInit();

u32 YS__VMCOMMON__Init();

u32 YS__WORLDPOINT__SysInit();

u32 YS__SOUNDINFO__Init();

u32 YS__LOCALSET__SysInit();

u32 YS__MISSION_TABLE__Init();

u32 YS__FONT__Init();

u32 func_0019f790();

u32 YS__MESSAGE__SysInit();

u32 YS__JIGSAW__Init();

u32 databuff_detach();

u32 ys_trap_idset_groups_init();

u32 sys_table_vtbl_reset_slots();

u32 YS__WORLDWORK__Clear();

void func_00170a50();

extern u32 ys_area_loaded_id;

u32 bar_find_nth(...);

void YS__OBJ__start_vm(u32, u32);

extern u32 D_004f6284;

u32 func_0016d080(u32, u32);

u32 func_0016cce8(...);

void func_0016cbc8(u32, u32, u32, u32);

f32 func_0016afe0(u32);

u32 func_0016aeb8(...);

u32 YS__OBJ__get_pos(...);

u32 func_0016ad38(u32, u32);

u32 func_0019c400(...);

void func_0017d0e8(void*, f32);

u32 YS__OBJ__set_xyzrot(u32, u32);

f32 func_002f8ad0(f32, f32);

u32 YS__OBJ__search_collision(...);

f32 YS__OBJ__get_bone_matrix(u32, u32, u32);

void YS__ACT__end(void*);

void func_0016ce90(u32);

u32 motion_release(...);

void func_001826c8(f32);

u32 YS__COLLISION_DATA__next_elem(u32, u32, u32);

u32 YS__OBJ__is_enable_collision(...);

u32 func_0016bba8(...);

u32 YS__COLLISION_DATA__select(u32, u32, u32);

u32 func_00190128(...);

void YS__TARGET__get_pos(u32, void*);

u32 func_0016cb88(...);

u32 YS__VM__syscallback(u32, u32, u32, u32, u32);

u32 YS__VM__alloc(u32);

void YS__VM__ctor(u32, u32, u32, u32);

void stream_init_fields(u32, u32, u32, u32);

void list_unlink_off40_b(u32, u32);

u32 YS__VM__dtor(...);

u32 func_0016c7d8(...);

f32 func_0017ce10(f32);

void func_0016cff0(u32, u32, u32);

u32 obj_list_insert(u32, u32, u32, u32, u32);

extern u32 D_0034d8a0;

void YS__OBJENTRY__ReadRequestSub(u32, u32, u32, u32);

u32 YS__OBJENTRY__IsActor(...);

u32 YS__WEAPON_MSET__GetFilename(u32, u32, u32);

u32 func_00170518(...);

u32 strlen(...);

u32 strcpy(...);

void YS__CACHE_BUFF__WaitFlush(u32);

void YS__CACHE_BUFF__IsFlushingList();

u32 ys_cache_all_priority_high();

void YS__CACHE_BUFF__FlushCompaction();

extern u8 ys_cache_buff_flush_request;

u32 YS__CACHE_BUFF__SearchByName(...);

void func_00170e58();

void YS__CACHE_BUFF__remove_header(u32, u32);

extern u32 ys_cache_buff_list;

void func_0016bae8(u32, u32, u32, void*);

u32 YS__OBJ__get_target_pos(...);

u32 func_001a75d8(u32, u32, u32);

u32 func_001050d8(...);

void YS__WINDOW_BALLOON__ctor_dup(u32, u32, u32);

void func_001ac7c8(u32, u32);

u32 func_00102c18(...);

void YS__trap_bg_set_belt_conveyor_task();

u32 dk__Map__getModelObj();

void kn__ModelObj__setAnimationSpeedRatio(u32, u32, u32, u32, f32);

void YS__PLAYER_COMMAND__override_top(u32, u32, u32);

extern u32 ys_player;

u32 YS__MISSION__info_flag_bit4(u32);

void func_00180800(u32, u32);

void YS__PARTY__leave_weapon(u32);

u32 func_0016a020(...);

u32 func_0016bd60(...);

u32 YS__STDOBJ___OVR_initialize(...);

extern "C" u32 func_001917c0(...) asm("_ZN2YS6STATUS12IsBattleModeEv");

void YS__PARTY__update_star(u32);

void YS__PARTY__tick_handle_timer(u32);

void YS__PARTY__exec_mpdrive(u32);

u32 func_00187750(...);

u32 YS__MOTION__start_2(...);

u32 func_0017f5e0(...);

s32 find_slot_by_byte(u32);

u32 YS__VM__exec(u32, u32);

void func_00177498(u32);

u32 func_00177870(u32);

u32 func_00177860(...);

u32 YS__OBJ__is_jump(...);

u32 YS__OBJ___OVR_is_control();

u32 func_001ad938();

extern u32 ys_status_flags;

u32 YS__BTLOBJ__is_damage_motion(u32);

u32 YS__BTLOBJ___OVR_is_withstand(u32, u32);

void YS__PLAYER__make_movement_carpet(u32);

void player_make_movement_ctl_mode2(u32);

void player_make_movement_ctl_obj(u32);

void YS__PLAYER___OVR_make_movement(u32);

u32 YS__COMMAND_ELEM__can_use(u32, u32);

u32 YS__OBJ__can_decide(u32, u32);

s32 YS__COMMAND_SLOT__GetStatus(u32, u32, u32);

u32 YS__OBJ__is_exist(...);

void ys_trap_player_detach(u32);

extern u32 ys_player_saved;

void YS__PLAYER__reraise_attach(u32);

void YS__PLAYER__set_command_phase(u32, u32);

void YS__PLAYER__add_drive(u32, f32);

void YS__PARTY___OVR_add_hp(u32, u32, u32, u32);

u32 func_001778c0(u32, u32);

u32 YS__MAGIC__Cast(u32, u32, u32);

u32 YS__COMMAND_ELEM__Get(...);

u32 func_001a8bd0(...);

u32 get_bits5_at(...);

u32 sysdata_get_u16_entry(u32);

void YS__PARTY___OVR_exec_damage(u32, u32);

u32 YS__CHANGEIN__CanExec();

u32 YS__FRIEND__can_sacrifice(u32);

void YS__CHANGEIN__Start(u32);

void YS__PARTY___OVR__dead(u32);

void YS__WEAPON__force_destroy(u32);

void YS__OBJ__destroy(u32);

u32 func_0017e310(u32);

u32 func_0016a070(...);

u32 func_001a90a8(u32, u32);

u32 YS__FRIEND__can_sacrifice_leave(u32);

u32 func_0017df58(u32);

void YS__MOTION__clear_queue(u32);

void YS__MOTION__start_motion(u32, u32, f32, f32);

void YS__MOTION__start_by_id(u32, u32, f32, f32);

u32 YS__MOTION__is_change(u32, u32);

f32 YS__MOTION__walk_to_run(u32, u32, f32, f32);

u32 func_00180cd0(u32);

void func_001447e0(u32, u32, u32);

u32 func_001a97b8(u32, u32);

void YS__MOTION___Capture(u32, u32, u32, u32, u32, f32);

u32 YS__MOTION__id_to_num(...);

u32 YS__MOTION__start_id(u32 a0, u32 a1);

u32 ys_motion_get_motion_data(u32 a0, u32 a1);

struct Vtbl_00180510 {
    u8 pad0[8];

s32 (*fn8)(void *);

u8 padC[16];

float (*fn28)(void *);

};

struct Obj_00180510 {
    Vtbl_00180510 *vt;

};

u32 YS__MOTION__get_motion(u32 a0, u32 a1);

struct Vtbl_001806f8 {
    u8 pad0[8];

s32 (*fn8)(void*);

};

struct Obj_001806f8 {
    Vtbl_001806f8 *vt;

};

void func_00180c38(void);

void motion_unlink_effects(u32 a0);

u32 func_00181550(void);

u32 func_00181500(...);

void func_00181178(u32 a0);

u32 bar_find_named(u32 a0, u32 a1, u32 a2, u32 a3);

extern u32 ys_areadata_buffer;

u32 YS__AREADATA__SETINDEX__parse_code(u32 a0, u32 a1);

void unit_group_delete_objs(u32 a0);

void YS__UNIT_GROUP__operator_delete(u32 a0);

u32 YS__OBJ__is_moved_xz(u32 a0);

void YS__ENEMY__ENEMY(u32 a0, u32 a1, u32 a2, float a3);

u32 YS__OBJ_ATTACK__clear(...);

void func_001dc920(u32 a0);

void YS__OBJ___OVR_leave_req(u32 a0);

void YS__UNIT_GROUP__dead_enemy(u32 a0, u32 a1);

void btlobj_dead_stop_all(u32 a0);

u32 YS__ACT__TABLE__search(u32 a0, u32 a1);

void YS__ACT__queue_push(u32 a0, u32 a1);

void func_00187f90(u32 a0);

void YS__ACT__start(u32 a0, u32 a1);

void YS__ACT__push(u32 a0, u32 a1);

void func_001805e8(u32 a0);

void YS__COLLISION_FLAG__clear(u32 a0);

void func_0019f578(u32 a0);

u32 npc_find_obj_ahead(u32 a0, u32 a1);

u32 YS__NPC__check_friendship(u32 a0, u32 a1);

void npc_start_give_way(u32 a0, u32 a1);

void npc_rtn_action_reset(u32 a0);

u32 YS__NPC__RTN_ACTION__param_type_to_motion_id(u32 a0);

u32 npc_rtn_action_motion_reached(u32 a0, u32 a1);

void YS__NPC__rtn_action_set_reached(u32 a0, u32 a1);

void YS__DAMAGE__set_dir(u32 a0);

u32 YS__SHEET__calc_damage(u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_001de2e0(...);

void YS__ATTACK_WORK__draw_refmark(u32 a0, u32 a1, u32 a2, u32 a3);

void YS__ATTACK_MAGIC__ATTACK_MAGIC(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);

u32 YS__ATTACK__is_exist(u32 a0);

void YS__ATTACK_MAGIC__set_size(u32 a0, f32 a1, f32 a2);

void YS__ATTACK_MAGIC__set_effect(u32 a0, u32 a1);

void YS__ATTACK_MAGIC__set_time(u32 a0, f32 a1, f32 a2, f32 a3);

u32 func_00176b20(u32 a0);

u32 YS__MESSAGE__is_control_code(u32 a0, u32 a1);

u32 YS__MESSAGE__each(u32 a0);

u32 YS__FADE__exec(...);

void obj_set_effect_colors(u32 a0);

void YS__OBJ__exec_fade(u32 a0, f32 a1);

u32 func_001c0cd8(...);

u32 YS__CACHE_BUFF__IsFlushing(...);

u32 YS__EVENT__phase_wait_fade(u32);

u32 func_00197738();

extern "C" u32 func_002bc798(...) asm("_ZN5SOUND10SE3DEnableEv");

u32 sound_event_mode_on();

u32 YS__EVENT__set_phase(u32, u32, u32, f32);

u32 func_001805a8(u32, u32);

u32 YS__OBJ___OVR_initialize(u32);

u32 ryj__PAX__kill_all(u32);

u32 ryj__PAX__ensure(...);

u32 YS__OBJ___OVR__destroy(u32);

u32 YS__OBJ___OVR_check_leave(u32);

u32 to_1b0250_field(u32);

u32 YS__VOICE__is_play(u32);

u32 YS__STDOBJ__get_camera_data(...);

u32 YS__EVENT__EVENT(u32, u32, u32);

u32 YS__EVENT__set_camera_target(u32, u32);

u32 YS__EVENT__start(u32);

u32 YS__DATABUFF__ReadBar(u32 a0);

extern u8 D_01c60000[];

u32 byte48_ge100();

void unit_group_dec_count(u32 a0);

u32 YS__SIGNAL__Call(...);

u32 unit_group_sum_remaining();

u32 dk__Map__isOnGroup(...);

u32 func_0015ee90(...);

u32 func_0015ee10(...);

u32 func_0019c590(...);

u32 func_0019c768(...);

u32 func_002be5f8();

u32 func_001d7b80(u32);

void YS__LOCKON__release();

u32 lockon_set_target(...);

void func_002ba2e8(u32, u32);

void lockon_start_camera(u32);

extern "C" u32 func_0016bff0(...) asm("_ZN2YS3OBJ10get_serialEv");

void YS__LOCKON__libra(u32);

void YS__LOCKON__update_mark(u32);

void lockon_release_mark();

void lockon_release_libra(u32);

void func_0019d480(u32);

u32 func_00190680(u32);

u32 obj_first_target_is_active(u32);

void func_0019ca90(u32, u32, u32);

u32 dk__LockOn__change(u32);

u32 YS__BLUR__stop(...);

void func_0014a768(u32);

u32 find_entry12_pair(u32);

u32 find_empty_entry12(u32);

void func_0018f028(u32);

u32 YS__ACTION_BLOW__GetLandMotion(u32);

u32 bsearch(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);


extern u8 D_0031f158;

extern u8 ys_sheet_pool[];

extern u32 D_01c70000[];

u32 YS__SHEET__SHEET_C1(...);

extern u8 saveram_battle;

u32 YS__SHEET__AllocParty(u32 a0);

void* YS__SHEET__alloc();

void YS__SHEET__load(u32 a0, u32 a1);

u32 YS__SAVERAM_BATTLE__get_partram(u32 a0, u32 a1);

void YS__SHEET__add_hp(u32 a0, u32 a1, u32 a2, u32 a3);

void func_001a11b0(u32 a0, u32 a1);

u32 YS__SHEET__is_mpdrive(u32 a0);

void sheet_add_mpdrive_time(u32 a0, f32 a1);

extern u32 ys_pref_player;

void func_001a1a50(u32 a0, u32 a1);

u32 func_001a1c90(u32 a0, u32 a1, u32 a2);

void gauge_draw_on_set_flag();

u32 YS__ITEM_TABLE__Get(...);

extern u8 D_0032f1f0;

extern u8 save_data;

u32 func_001a8c10(...);

void YS__PARTRAM__recharge(u32 a0);

u32 YS__MESSAGE__Get(...);

u32 func_00192c90(u32 a0, u32 a1);

u32 ryj__PAX__start(...);

extern "C" u32 func_001dc9d0(u32 a0) asm("_ZN3ryj6EFFECT8is_aliveEv");

u32 YS__PRIZEEFFECT__can_get(...);

u32 YS__PRIZEEFFECT__get(...);

void YS__MISSION__AddGauge(u32 a0, f32 a1);

extern u32 D_01c6cb1c;

extern u8 D_0031f288;

extern u8 D_01c6cb20;

void func_0031f298(u32 a0, u32 a1);

extern u8 ys_magic_entries;

void YS__MAGIC__ClearAll(void);

u32 func_00170950(...);

u32 func_0016cf00(...);

void YS__MAGIC__MAGIC(u32 a0, u32 a1, u32 a2);

u32 func_001a67b0(u32 a0);

extern u32 magic_mp_drive_bits[];

u32 YS__SELECTOR__SetPauseMode(u32 a0);

void func_001b9c28(u32 a0);

void job_start_with_buffer(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

void func_001a6ef0(void);

void YS__TEST_LIBRETTO__Callback(void);

void func_001a7108(void);

void func_001a7440(void);

extern u8 ys_treasure_box_vtable;

extern u32 D_003509b0;

void YS__STDOBJ__STDOBJ_base(u32 a0, u32 a1, u32 a2, u32 a3);

u32 YS__OBJENTRY__make_mdlx_path(...);

s32 YS__OBJENTRY__AllocFriendPriority(u32 a0);

u32 YS__OBJENTRY__make_apdx_path(u32 a0, u32 a1);

u32 YS__OBJENTRY__make_mset_path(u32 a0, u32 a1, u32 a2);

void YS__OBJDATA__clear(void* a0);


extern u32 sys_ftst[3];

u32 func_001a97f8();

u32 func_001aae68(u32 a0);

void obj_init_float_const(void* a0);

void YS__MESSAGEDRAW__set_font_size(void* a0, u32 a1);

void sceGsSetDefLoadImage(void* a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

u32 sceGsExecLoadImage(...);

void func_001ac728(u32 a0);


extern u8 str_000gumi_idx[];

extern u8 D_001adc08[];

extern u8 D_01c94000[];

void YS__FILE__ReadBack(u32 a0, u32 a1, u32 a2, u32 a3);

u32 idx_table_find(u32 a0, u32 a1);

extern u8 D_00350000[];

u32 sceCdDiskReady(u32 a0);

u32 cdvd_search_file_layer0(u32 a0, u32 a1);

u32 sceCdGetError();

void bd_gs_sync_v();

void YS__ENEMY___OVR__dead(u32 a0);

u32 YS__OBJ__start_pax(...);

void func_001c8d98(u32 a0, u32 a1);

u32 func_001384a0(...);

void YS__GAMEOVER__GAMEOVER(u32 a0, u32 a1, u32 a2);

u32 YS__OBJENTRY__ReadRequest(...);

u32 func_00102448(...);

extern u8 D_01c90000[];

void voice_wait_acquire(u32 a0);

u32 YS__CACHE_BUFF__FixAlloc(...);

void YS__VOICE__ReadEntryId(u32 a0, u32 a1);

void YS__VOICE__ReadEnd();

s32 YS__VOICE__GetBank(u32 a0);

void func_0031cc28(u32 a0);

u32 YS__LOOKAT__is_exec(u32 a0);

void ys_obj_get_aim_pos(void* a0, u32 a1);

void YS__LOOKAT__set_pos_limit_can_look(u32 a0, void* a1);

u32 YS__ACTION_JUMP__start(...);

void YS__TARGET__search_by_kind(u32 a0, u32 a1, u32 a2);

void YS__SHEET__Free(u32 a0);

u32 YS__SHEET__AllocEnemy(u32 a0);

u32 enemy_sheet_find_or_alloc(u32 a0);

void YS__MISSION_COUNT__limit_deactivate(void* a0);

void func_001b5878(u32 a0);

u32 YS__MISSION_GAUGE__is_open(void* a0);

typedef void (*FnA0)(u32);

extern u32 ys_limit_instance;

u32 func_0017df70(u32 a0);

void YS__CHANGEIN__CHANGEIN(void* a0, u32 a1, u32 a2, u32 a3);

u32 YS__CHANGEIN__exec(void* a0, u32 a1);

typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);

void party_move_member_to_last(u32 a0, u32 a1);

extern u32 ys_changein_thread;

extern u32 ys_mutex_1;

u32 func_001b58a8();

u32 YS__MUTEX__is_lock(u32 a0, u32 a1);

void YS__LIGHT__destroy(u32 a0);

void YS__CHANGEFORM__dtor(u32 a0);

void YS__SACRIFICE__return_all();

extern u32 ys_blur_work;

extern u8 D_00351eb8;

extern u32 ys_changeform_instance;

u32 YS__SAVERAM_BATTLE__get_formram(u32 a0, u32 a1);

u32 func_001a1cc0(u32 a0, u32 a1, u32 a2);


f32 func_00184a90(u32 a0);

void YS__ACTION_JUMP__control(u32 a0);

typedef void (*VirtCall2)(u32 a0, u32 a1);

u32 YS__MISSION__IsNoExp();

u32 func_001a8b68(u32 a0);

u32 YS__ITEM__MakeMessage(...);

u32 message_format(...);

u32 func_001b77a8(u32 a0);

u32 arg123_to_index(u32 a0, u32 a1);

u32 dk__LEVELUP_INFO__openChara(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

u32 levelup_info_push_ring_request(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

u32 func_001a36e0(...);

u32 dk__LEVELUP_INFO__pushRequest(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

u32 func_0018a218(u32 a0, u32 a1);

void qwbuf_sync_reset();

extern u8 qwbuf_from_cache_buff;

void YS__LIBRETTO__make_filename(void* a0);

extern u32 ys_libretto_table_handle;

extern u32 ys_libretto_table_data;

extern u32 ys_libretto_pool;

extern u32 D_01d48d88;

u32 YS__LIBRETTO__init(u32 a0);

void index_pool_init8(u32 a0);

u32 table_entry_ptr_b(...);

void flag_entry_set_state(u32 a0, u32 a1);

u8* func_001c2b58(...);

u32 YS__WORLDFLAG__GetUpdateFlag(void* a0);

u32 YS__WORLDFLAG__Get(u32 a0);

void YS__WORLDFLAG__exec(u32 a0, u32 a1);

u32 func_001050c8();

u32 TASK_MANAGER__allocTask(u32 a0);

void kn__Friend__Init();

void YS__ACT__Init();

void YS__OBJOCC__Init();

extern u32 D_00351210;

extern u32 ys_control_off_bits;

extern u32 ys_task_manager;

extern u8 D_001b92d0;

extern u8 D_001b92f8;

extern u8 D_001b9670;

extern u8 D_001b9880;

extern u8 D_001b99b0;

void YS__OBJ__make_matrix(u32 a0);

void YS__MOTION__calc(u32 a0, u32 a1);

u32 func_0019c470(u32 a0);

void YS__OBJOCC__set_matrix(u32 a0, u32 a1);

void YS__OBJCLSN__set(u32 a0);


u32 YS__PARTY__GetByPart(u32 a0);

u32 func_001a3a78();

u32 func_00176e78(u32 a0, u32 a1, u32 a2);

void YS__ITEM_EFFECT__ITEM_EFFECT(u32 a0, u32 a1, u32 a2, u32 a3);

u32 YS__ITEM_EFFECT__exec(u32 a0);

void func_001ba310(u32 a0);

u32 func_00105110(...);

extern u32 D_01d48de0;

void YS__MISSION__OptionEnd(u32 a0);

void dk__Timer__end();

void YS__UNITSCRIPT__Stop(u32 a0);

u32 type_is_2_or_25(...);

u32 request_pool_block64(u32 a0);

void Tz__CampMenu__StartSelector(u32 a0, u32 a1);

void func_001bb468();

void mission_end_gameover();

u32 func_001bc090(u32 a0);

u32 YS__SIGNAL_HOOK__Search(u32 a0, u32 a1);

void YS__MISSION__complete(u32 a0, u32 a1, u32 a2);

extern u32 ys_mission_current;

void YS__STATUS__ResetMode();

void func_001d6c88();

void func_001bbac0();

extern u8 ys_mutex_2;

u32 func_001bb4a0(u32 a0);

u32 func_001bbcb0();

void YS__MISSION_SCORE__on_exec(u32 a0, u32 a1);

void YS__MISSION_SCORE__on_attack(u32 a0, u32 a1);

u32 YS__COMMAND_MENU__add(...);

void func_001bc778(u32 a0);

u32 YS__PLAYER_COMMAND__close_all(...);

u32 func_001818a0();

u32 YS__PLAYER_COMMAND__is_disable_item(u32 a0);

u32 YS__COMMAND_ELEM__can_decide(u32 a0, u32 a1);

void YS__COMMAND__set(u32 a0, u32 a1, u32 a2, u32 a3);

void YS__PLAYER_COMMAND__close(u32 a0, u32 a1);

void YS__PLAYER_COMMAND__open(u32 a0, u32 a1, u32 a2);

u32 table_find_short(u32, u32);

extern u32 progress_epsd;

extern u32 D_0032fcb8[];

u32 YS__CROWDEFFECT__is_culling();

u32 crowd_particle_hide(void*);

extern s32 D_01d498a4;

u32 YS__SIZEBLOCK__alloc(void*, u32, u32);

u32 YS__PRIZEEFFECT__phase_land(u32, u32, u32, u32, u32);

u32 YS__SHEET__add_drive_time(u32, f32);



u32 func_001d6d88(u32);

u32 YS__SUMMON_TABLE__read(void*);

u32 YS__LIMIT_TABLE__ReadById(u32);

u32 func_001c8d80(void*, u32);


u32 func_001c8ab0();

extern u32 ys_summon_objs;

u32 func_001a3570(...);

u32 id_in_201_204(u32, u32);

u32 is_field340_eq195(u32, u32);

u32 YS__MOTION__is_magic_exec(u32);

typedef u32 (*Fn001c9110)(u32);

u32 func_001c9780(u32, f32);

u32 func_001d86a0(...);

extern u32 D_0036e128[];

u32 func_002d1260(void*);

struct Arg {
    u8 pad[40];

u32 flags;

};

typedef u32 (*VirtFn)(Obj*, Arg*);

extern u32 ys_prize_ca_instance;

struct __attribute__((aligned(16))) V4 {
    u32 x;

u32 y;

u32 z;

u32 w;

};

u32 func_001cc128(u32, u32);

void YS__PRIZEEFFECT__vacuum_ca(u32, u32);

void Tz__Mg2DTron__CreateSeq(u32, u32, u32);

extern u32 ys_lightcycle_instance;

void YS__INDICATION__release_lockon(u32);

u32 func_001d14a0();

void YS__PARTY__exec_item(u32, u32, u32, u32);

void func_001d07e0(u32);

void YS__PLAYER___OVR_exec(u32);

u32 get_data_1c7cc10();

u32 YS__MISSION_GAUGE__is_past_warning();

typedef void (*Cb)(u32);

u32 func_001d16f8(...);

u32 YS__MATH__GetFigure(u32);

u32 dk__INFORMATION__openCounter(u32, u32, u32, u32, u32, u32, u32, u32);

void func_00150610(u32);

void YS__MISSION2D__send_signal(u32, u32);

void func_001d17b0(u32, u32);

void YS__MISSION_GAUGE__destroy(u32);

u32 dk__INFORMATION__openMissionGauge(u32, u32, u32, u32, u32, f32);

u32 YS__LIMIT_TABLE__get_filename(u32 a0);

void YS__CACHE_BUFF__ReadRequestApdx(u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_00170978(u32 a0);

u32 YS__OBJENTRY__GetCacheBuffStatus(u32 a0, u32 a1);

u32 YS__SPECIAL_COMMAND___check();

void YS__STDOBJ__reset_special_command(u32 a0);

u32 YS__OBJ__SearchByEntry(u32 a0);

void YS__SINGLETON_SE__stop();

u32 sound_create_se_at_pos(u32 a0, u32 a1);

void SOUND__setPosSe(u32 a0, u32 a1);

void YS__MENUFLAG__Set(u32 a0);

void YS__WORLDFLAG__Set(u32 a0);

u32 YS__LINK_FLAG__is_ok(u32 a0);

u32 YS__FORM_LEVEL__count_forms_plus2();

u32 YS__FORM_LEVEL__find_entry(u32 a0, u32 a1);

void YS__FORM_LEVEL__AddExp(u32 a0, u32 a1);

u32 YS__CROWDOBJ__Create(u32 a0, u32 a1, u32 a2);

void YS__CROWD_N_MU060__CROWD_N_MU060(u32 a0, u32 a1, u32 a2, u32 a3, f32 a4);

void recom_release_and_init(u32 a0);

void func_0013b348();

void func_001bdc48(u32 a0);

void func_001a26b8(u32 a0);

void YS__PLAYER_COMMAND__hide();

void YS__SHEET__hide(u32 a0);

void func_001b74b8(u32 a0);

void func_001b74c8(u32 a0, u32 a1);

u32 YS__ITEM__Get(...);

void func_001b7538(u32 a0, u32 a1);

void YS__LEVELUP__INFO__show_summon(u32 a0, u32 a1);

u32 func_001a1460(...);

void func_001d7778();


u32 func_001a6d08(...);

extern u8 D_0032f056[];

void YS__STOP__update_flags(u32 a0);


u32 dk__INFORMATION__openHiTimer(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

union U32U8_001d7c38 {
    u32 u;

u8 b;

};

void YS__MISSION__deactivate_2d(u32 a0);

void YS__MISSION__activate_2d(u32 a0);

u32 YS__MISSION__is_exec_flag4_clear(u32 a0);

typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);

union U32U8_001d8270 {
    u32 u;

    u8 b;
};

void YS__MISSION_TIMER__start(u32 a0, u32 a1);

typedef void (*Fn_001d8310)(u32 a0);

union U32U8_001d8310 {
    u32 u;

    u8 b;
};

u32 YS__MISSION_TIMER__get(u32 a0);

union U32U8_001d83c0 {
    u32 u;

    u8 b;
};

typedef void (*Fn_001d8470)(u32 a0);

union U32U8_001d8470 {
    u32 u;

    u8 b;
};

void YS__MISSION2D__disable(u32 a0);

union U32U8_001d84e0 {
    u32 u;

    u8 b;
};

typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);

union U32U8_001d8578 {
    u32 u;

    u8 b;
};

void YS__MISSION_COUNT__set(u32 a0, u32 a1);

union U32U8_001d8618 {
    u32 u;

    u8 b;
};

void YS__MISSION__AddCountForce(u32 a0, u32 a1);

union U32U8_001d86a0 {
    u32 u;

    u8 b;
};

union U32U8_001d8820 {
    u32 u;

    u8 b;
};

union U32U8_001d8908 {
    u32 u;

    u8 b;
};

union U32U8_001d8978 {
    u32 u;

    u8 b;
};

void YS__MISSION__init_mission2d(u32 a0, u32 a1, u32 a2);

void YS__MISSION_GAUGE__set(u32 a0, f32 a1);

static inline u32 add_left_u32(u32 left, u32 right) {
    return left + right;
}

static inline u32 func_001db610_add(u32 left, u32 right) {
    return left + right;
}

typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);

union U32U8_001d8bd0 {
    u32 u;

    u8 b;
};

union U32U8_001d8c70 {
    u32 u;

    u8 b;
};

void YS__MISSION__SetGauge(u32 a0, f32 a1);

union U32U8_001d8d08 {
    u32 u;

    u8 b;
};

union U32U8_001d8da0 {
    u32 u;

    u8 b;
};

union U32U8_001d8e38 {
    u32 u;

    u8 b;
};

union U32U8_001d8eb8 {
    u32 u;

    u8 b;
};

void mission2d_add_count(u32 a0, u32 a1, f32 a2);

union U32U8_001d9050 {
    u32 u;

    u8 b;
};

void YS__COMBOCOUNTER__reset(u32 a0);

union U32U8_001d90e0 {
    u32 u;

    u8 b;
};

void YS__MISSION2D__update_peak(u32 a0, u32 a1);

union U32U8_001d91a8 {
    u32 u;

    u8 b;
};

typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);

union U32U8_001d9288 {
    u32 u;

    u8 b;
};

union U32U8_001d9388 {
    u32 u;

    u8 b;
};

union U32U8_001d9418 {
    u32 u;

    u8 b;
};

union U32U8_001d9488 {
    u32 u;

    u8 b;
};


void stream_append_unaligned(u32 a0, u32 a1);

typedef u32 (*Func_001db610_cb)(u32, u32);

void func_001dc878(...);

void ppp_part_mng_free_checked(u32 a0);

void pppDeleteMng(u32 a0);

u32 ryj__EFFECT__operator_new(u32 a0);

void ryj__EFFECT__EFFECT(u32 a0, u32 a1, u32 a2);

u32 ryj__EFFECT__find_data(u32 a0, u32 a1, u32 a2, u32 a3);

u32 ryj__EFFECT__start(u32 a0, f32 a1);

u32 ryj__EFFECT__set_data(u32 a0, u32 a1, u32 a2, u32 a3);

void list_unlink_node(u32 a0, u32 a1);

void ryj__PAX__watch(u32 a0);

void SOUND__destroySe(u32 a0, u32 a1);

void ryj__PAX__free_buffer(u32 a0);

void pax_heap_free(u32 a0);

void saveram_gumibattle_add_initial(u32 a0);

void gumibattle_records_init_ids(u32 a0);

void YS__TARGET__make_collision(u32 a0, u32 a1);

void ryj_laser_set_matrix_pos(u32 a0, u32 a1);

void ryj_laser_set_matrix_dir(u32 a0, u32 a1);

void clear_entry_field60(u32 a0);

u32 ryj_xlaser_is_attacking(u32 a0);

void ryj_laser_set_state1(u32 a0);

void ryj__LAST_XEMNUS_LASER__exec_state(u32 a0);

void obj_clear_header(u32 a0);

void sceDmaSync(u32 a0, u32 a1, u32 a2);

void ppp_rot_matrix_z(void* a0, u32 a1);

void ppp_rot_matrix_y(void* a0, u32 a1);

void sceVu0MulMatrix(u32 a0, u32 a1, u32 a2);

void ppp_rot_matrix_x(void* a0, u32 a1);

struct B64_001e8fe0 {
    u8 b[64];

};

void ke_osc_set_init(u32 a0, u32 a1, u32 a2);

void ke_lns_arnd_update_shape(u32 a0, u32 a1, u32 a2);

void sceVu0Normalize(u32 a0, u32 a1);

void sceVu0ApplyMatrix(u32 a0, u32 a1, u32 a2);

void sceVu0CopyVector(u32 a0, u32 a1);

f32 vu0_rand01_a();

u32 ppp_entry_table_attach_src(u32 a0, u32 a1);

u32 ppp_entry_table_attach_src_b(u32 a0, u32 a1);

u32 entry_megaplace_lamp(u32 a0, u32 a1);

extern u8 D_01da0000;

void pppFree(u32 a0, u32 a1);

f32 vu0_rand01_c(u32 a0);

f32 vu0_rand01_b(u32 a0);

void megabirth_user_ctrl2_draw_models(u32 a0, u32 a1, u32 a2, u32 a3);

void megabirth_user_ctrl2_draw_shapes(u32 a0, u32 a1, u32 a2, u32 a3);

s32 sceOpen(u32 a0, u32 a1);

s32 sceLseek(s32 a0, u32 a1, u32 a2);

s32 sceRead(s32 a0, u32 a1, s32 a2);

void sceClose(s32 a0);

struct S64 { u8 b[64]; };

void KeThBP_Quit(u32 a0);

u32 func_00224e90(...);

void musical_end_flag_set();

void sa__MUSICAL_2D__leave();

void sa__MUSICAL_2D__free_layout();

u32 musical_end_flag_get();

void dk__Obj2D__destroyLoopExec();

void func_0022b968();

void func_0022b7b0();

u32 func_0014ce20(...);

u32 sa__EVENT__checkStart(...);

u32 musical_combo_pending_is_set();

s32 musical_combo_pending_value();

void musical_combo_pending_clear();

void sa__EVENT__setJumpMode(s32 a0);

extern u8 D_00360000;

u32 func_002ba620();

u32 func_0014ac08();

void event_bgm_volume_apply();

void event_end_begin();

namespace dk {
struct Fade {
    void fadeOut(u32, bool);
};
}

extern u32 sa_event_jump_list[];

extern u32 D_0035de60;

extern u32 D_0035de5c;

u32 sa__EVENT__movie_end();

u32 func_0022bbc8();

u32 func_00225e48(...);

u32 sa__EVENT__event_end_sub(u32);

u32 event_free_heap_buffers();

u32 sa__EVENT__last_countdown();

u32 dk__Map__changeColorEnable();

extern u32 sa_event_state;

extern u8 D_0035de27;

u32 sa__EVENT__padDisable();

u32 sa__EVENT__audio_free();

u32 SOUND__destroyEventSe();

extern "C" u32 func_00228378() asm("_ZN2sa5EVENT16isSceneEventExecEv");

u32 YI__VIBRATION__Stop(u32);

u32 sa__EVENT__getEventPriority();

void FIELD__CreateThread(u32, u32, u32, u32);

void event_end_finish();

extern s32 D_0035de10;

extern u32 sa_event_countdown_pending;

extern u8 D_0035de55;

extern u8 D_0035de08;

extern u32 D_0035de58;

extern u8 D_0035de0a;

extern u8 sa_event_bin_seq_start_camera;

extern u8 D_0035de26;

void SOUND__muteBgSeOn(u32);

void dk__Camera__crossFadeInit();

void sa__EVENT__reset_read_wait(u32);

void zero_global_block();

void clear_and_call();

void sa__EVENT__Init();

void sa__EVENT__initSecretMovie();

extern u8 sa_event_read_heap;

u32 func_00227818();

u32 sa__EVENT_ALLOC__alloc(u32, u32, u32);

u32 memset(...);

u32 sa__READ_WK__set_buffer(u32, u32, u32);

void sa__EVENT__ensureMessage();

void sa__EVENT__leaveAllEffect();

void read_wk_free_all_state2();

void func_00224e28();

void func_00224bd0();

void sa__EVENT__fixFree();

extern u32 sa_event_task_mgr;

extern u32 sa_event_file_thread;

extern u32 sa_event_ctrl_thread;

extern u32 D_0035de38;

u32 to_1025f8(...);

extern s32 sa_event_frame;

u32 func_00225b50(u32);

u32 func_0022b9e0(u32);

u32 func_0022b720();

extern u8 D_00340000;

extern u8 sa_musical_clear_vtable;

u32 func_00239700(...);

u32 sa__MUSICAL_CLEAR__create(u32, u32);

u32 func_002251c8(u32);

extern u8 dk_obj2d_vtable;

extern u8 dk_sprite_vtable;

u32 func_0031a838(...);

extern u8 sa_musical_score1_vtable;

u32 sa__MUSICAL_SCORE1__init(u32);

u32 sa__MUSICAL_COMBO__MUSICAL_COMBO(u32);

u32 sa__MUSICAL_COMBO__create(u32, u32);

u32 func_00139510(...);

inline void func_00229d90_call20(u32 a0) {
    u32 vt = *(u32*)(a0 + 0);
    u32 fp = *(u32*)(vt + 20);
    void (*fn)(u32) = (void (*)(u32))fp;
    fn(a0);
}

u32 fn(...);

u32 sa__MUSICAL_INPUT__ctor(u32);

u32 sa__MUSICAL_INPUT__create(u32, u32);

u32 musical_score_is_type4(u32);

void sa__MUSICAL_INPUT__createCircle(u32, u32, u32, u32, f32);

inline void func_0022acf8_call20(u32 a0) {
    u32 vt = *(u32*)(a0 + 0);
    u32 fp = *(u32*)(vt + 20);
    void (*fn)(u32) = (void (*)(u32))fp;
    fn(a0);
}

u32 sa__MUSICAL__clearCombo(u32);

s32 sa__MUSICAL_INPUT__BadScore(s32);

u32 sa__MUSICAL_INPUT__ExcellentPrint(u32);

u32 sa__MUSICAL_INPUT__BadPrint(u32);

u32 sa__MUSICAL_INPUT__scorePrint(s32, u32);

extern u8 sa_musical_target_vtable;

extern u32 sa_musical_target_image;

u32 sa__MUSICAL_TARGET__start(u32, u32, u32);

extern u8 dk_sprite_image_vtable;

u32 func_002361a0(...);

u32 sa__MUSICAL_2D__freeze_image();

u32 dk__SpriteImage__create(u32, u32, u32, u32);

extern u32 sa_musical_2d_work;

u32 YI__LAYOUT__LAYOUT(u32);

u32 YI__IMAGE_FREEZE__IMAGE_FREEZE(u32);

u32 musical_2d_file_name();

u32 func_0023fa70(u32, u32, s32);

u32 SOUND__silentBgSeOn(u32);

u32 func_0014a4b0();

u32 dk__Glow__off();

u32 MOVIE__init();

u32 movie_overlay_load();

u32 func_002ef7b8(...);

u32 func_0014a1f0();

extern "C" u32 func_0022d6d8() asm("_ZN2sa5EVENT7wide_onEv");

u32 ryj__EFFECT__StopTask();

void dk__Octree__setSkipAll();

u32 func_002ef7a0(...);

u32 gif_dma_send(u32);

u32 func_00167f18(...);

u32 func_00225e28();

u32 func_0014abd8();

u32 func_00197df8();

u32 yi_sequence_is_empty(u32, u32);

u32 sa__EVENT__isJumpMode(...);

u32 sa__EVENT__getLayoutFileName(u32);

void func_00153f08(u32, u32);

u32 func_00227ca8(u32);

void sa__EVENT__callTag(u32);

extern u32 D_0035de8c;

void YS__TREASURE__IsInfoEmpty();

void func_001382b8(u32) asm("_ZN2dk13TREASURE_INFO13openEventInfoEi");

u32 YI__VIBRATION__IsBusy(u32);

u32 value_approach_step_frame(u32);

void dk__MapColor__setFogFar(f32);

void YS__OBJ__Hide(u32);

void YS__OBJ__Show(u32);

f32 func_00227c78(u32);

void func_0014cde0(f32, f32, f32);

extern f32 D_0035de48;

void sa__EVENT__leaveAllActor();

void sa__EVENT__waitMessageOn();

void sa__EVENT__reloadActor(u32);

void func_00170888(u32);

void sa__EVENT__waitMessageOff();

u32 func_00227d10(s32);

void YS__OBJ__is_valid(u32);

void YS__OBJ__show_shadow(u32);

void YS__FADE__start(u32, f32, f32, f32);

u32 dk__Turn__exec(u32);

void kn__ModelObj__setDisplayFlag(u32, u32);

void func_00194070(u32, u32);

void func_00194088(u32, u32);

void dk__Camera__crossFadeStart(u32, f32);

struct DivEntry {
    s32 key;

s32 div;

};

extern DivEntry yi_image_psm_size_table[14];

void YI__IMAGE_CACHE__Load(void*);

u32 func_00106450(...);

u32 YI__SEQUENCE__GetAllFrame(void*, u32);

void YI__SEQUENCE__UpdateActive(void*);

u32 func_00239d30(...);

extern u8 D_0035eb50;

extern u32 D_0035eb54;

extern u8 D_00349e20;

extern u32 D_00349e1c;

void func_0014ce30(u32);

extern u32 tz_menu_obj_vtable;

void kn__Projection__Projection(void*);

void kn__Camera__Camera(void*);

void obj_ctor_parts(void*);

u32 rect_sprite_create_packet_2(...);

u32 Tz__MenuObj__Init(void*);

f32 rand_frames_10_to_29_sec(void*);

void kn__ModelObj__setDefaultTexanm(u32, u32);

u32 YS__OBJDATA__get_kna(u32, u32, u32);

void kn__ModelObj__hidePart(u32, s32);

u32 bar_count_type(...);

extern u32 save_stack_top;

extern u32 save_stack_count;

extern u32 save_stack_table;

extern u32 mcard_allocator;

void func_002422b8(u32 a0);

void Tz__MCard__CreateBuffer(void);

extern "C" void func_002400f8(u32 a0) asm("_ZN2Tz5MCard13SetSystemModeEi");
extern "C" u32 func_00241450(u32 a0) asm("_ZN2Tz5MCard6ChgDirEi");
extern "C" u32 func_002414c0(void) asm("_ZN2Tz5MCard7MakeDirEv");

extern "C" u32 func_00241ed8(u32 a0) asm("_ZN2Tz5MCard12ChgWorldNameEi");

extern u32 mcard_fname_buf;

extern u32 mcard_dir_path;

extern u32 m_card_info;

u32 strcat(...);

u32 YI__MCARD__EntryChangedir(s32 a0, u32 a1, u32 a2);

u32 func_00234650(s32 a0, u32 a1, u32 a2);

u32 Tz__MCard__GetSystemMode(void);

extern u16 D_003717a8[];

u32 dk__Clock__getPlayTime(void);

u32 Tz__McSys__isGameClearKH2(u32 a0);

void save_header_kh2s_update(u32 a0);

void Tz__McSys__randomize_tail(u32 a0);

void SysDataKH2__SetGameClear(u32 a0);

extern u32 tz_crc_table;

extern u32 menu_sound_bg_se;

u32 SOUND__isPlaySe(u32 a0);

extern s32 submenu_current_id;

extern u8 lead_data_layfile;

u32 submenu_find_entry_by_id(void);

void func_0028ca78(void);

u32 layfile_free_data(...);

void Tz__MenuBase__Exit(void);

extern "C" u32 func_00242790(void) asm("_ZN2Tz9MenuSound10ResetPauseEv");

void func_0023d368(void);

extern u32 region_data_language;

extern u8 submenu_lead_data_path_fmt;




extern u32 heft_lead_data_id;


void Tz__HEFT__Setup(void);

u32 YI__IMAGE_CACHE__Clear(...);

u32 Tz__HEFT__Control(void);

void Tz__HEFT__Draw(void);

extern u32 heco_layout2_file_name;

extern u32 heco_layout_file_name;

u32 func_00246840(...) asm("_ZN2Tz7SubMenu13GetCallSignalEv");

void Tz__HECO__Setup(void);

u32 Tz__HECO__Control(void);

void Tz__HECO__Draw(void);

extern u8 D_00371c98;

extern u8 D_00371ca0;

void area_jump_target_build(void* a0, u32 a1, s32 a2);

void AREA__MapJump(void* a0, u32 a1, u32 a2, u32 a3, u32 a4);

u32 func_00246968(u32 a0);

extern u8 heco_menu_flag_table1;

extern u8 heco_menu_flag_table0;

u32 func_00276c18(void);

u8* func_001d56c8(u32 a0);

u32 heco_nth_enabled_index(u32 a0);

extern u32 mumi_lead_data_id;

void Tz__MUMI__Setup(void);

u32 Tz__MUMI__Control(void);

void Tz__MUMI__Draw(void);

extern u32 trte_lead_data_id;

void Tz__TRTE__Setup(void);

void func_00242678(u32 a0);

u32 Tz__TRTE__Control(void);

void Tz__TRTE__Draw(void);

extern u32 hbte_lead_data_id;

void Tz__HBTE__Setup(void);

u32 Tz__HBTE__Control(void);

void Tz__HBTE__Draw(void);

extern u32 ttpt_lead_data_id;

void Tz__TTPT__Setup(void);

u32 Tz__TTPT__Control(void);

void Tz__TTPT__Draw(void);

extern u32 ttmy_lead_data_id;

void Tz__TTMY__Setup(void);

u32 Tz__TTMY__Control(void);

void Tz__TTMY__Draw(void);

extern u32 lmmu_lead_data_id;

void Tz__LMMU__Setup(void);

u32 Tz__LMMU__Control(void);

void Tz__LMMU__Draw(void);

extern u32 lmmu_top_sel;

extern u8 lmmu_item_menu_flags[];

u32 func_002891e8(...);

extern u32 cana_lead_data_id;

void Tz__CANA__Setup(void);

u32 Tz__CANA__Control(void);

void Tz__CANA__Draw(void);

extern u32 cana_main_parts;

extern u32 cana_sel;

u32 func_0028acc8(...);

u32 func_0028abe0(...);

extern u32 cana_msg_cursor;

extern u32 cana_layout;

u32 func_0028d980(...);

extern u8 cana_entry_flag_table[];

extern u32 D_0035ee6c;

extern u32 D_00372608;

extern u32 D_00372618;

u32 cana_entry_is_open(u32 a0);

void Tz__LaySeq__create(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8);

extern u32 alca_lay_list;

extern u32 D_0035eea8;

extern u32 alca_layout;

extern u32 cana_2ld_file_name;

void Tz__ALCA__PauseThread(void);

u32 alca_update_by_mode(void);

void func_00252f98(void);

struct Obj00253410 {
    u8 pad0[37];

u8 flag37;

};

u32 func_00258b00(void*, u32);

u32 campmenu_get_pause_sound_mode(s32);

u32 Tz__MenuSound__SetPause(u32);

u32 Tz__CampMenu__Start(s32, s32);

u32 func_001688b8(void);

extern u8 cmdata_entries;

extern u32 cmdata_used_size;

extern u32 cmdata_next_id;

extern u8 cm_data_back_read;

struct Entry00253818 {
    u32 a0;

u32 a1;

u32 a2;

u32 a3;

};

void cmdata_release_from_index(u32);

struct Entry00253978 {
    u32 v0;

u32 v4;

u32 v8;

u32 v12;

};

u32 round_up_64(u32);

u32 strcmp(...);

extern u32 D_0035eed4;

extern u32 region_language;

extern u8 str_file_s_s;

extern u8 str_menu_path_fmt;

struct Vtbl00254f08 {
    u32 pad0[5];

void (*fn20)(void*);

};

struct Obj00254f08 {
    Vtbl00254f08* vtbl;

};

u32 cmtop_part_exists(u32);

u32 func_00256b68(...);

u32 func_00287dc0(...);

u32 Tz__MenuObj__DestroyObj(...);

extern u32 D_0035f02c;

u32 func_0023f0c0(...);

u32 func_0023f070(...);

u32 func_0028ab20(...);

void munnydraw_restore_seq(u32);

void timedraw_restore_seq(u32);

extern u32 camp_menu_lay;

extern u32 camp_menu_list_sel;

extern u32 D_0035f044;

extern u32 cm_top_time_draw;

struct Vtbl00256aa0 {
    u32 pad0[5];

void (*fn20)(void*);

};

struct Obj00256aa0 {
    Vtbl00256aa0* vtbl;

};

u32 munnydraw_is_exist(u32);

void munnydraw_leave_parts(u32);

u32 timedraw_is_exist(u32);

void timedraw_leave_parts(u32);

void Tz__SelHist__LeaveAll(void);

extern u32 D_0035f040;

u32 func_00257770(...);

u32 func_0028d0c8(u32);

u32 func_0028dcc0(...);

extern u32 camp_menu_lay_unit_image;

extern u32 camp_menu_lay_unit_seq;

u32 func_0028dac8(...);

u32 func_0028acb8(...);

u32 func_0028aa40(...);

extern u8 camp_warning_window_pos0;

extern u8 camp_warning_window_pos1;

extern u32 cm_top_seq;

extern u32 camp_menu_confirm_sel;

struct Vtbl002575a8 {
    u32 pad0[5];

void (*fn20)(void*);

};

struct Obj002575a8 {
    Vtbl002575a8* vtbl;

};

u32 func_002576d0(u32);

u32 func_0028da70(...);

extern u32 cm_top_list_buffer;

u32 func_0028d8c0(...);

extern u32 pause_fade_sprite;

extern u32 pause_layout;

extern u32 pause_fade_end_cb;

u32 func_00258c48(void) asm("_ZN2Tz5Pause10isLoopFadeEv");

void multiseq_create_list(u32, u32, u32, u32, u32, u32, u32);

void Tz__MultiSeq__setParamXYToOffset(u32, u32);

void Tz__MultiSeq__setParent(u32, u32);

void func_00139660(u32);

void func_00139688(u32);

void func_0028ebf0(u32, s32);

void Tz__LayMsg__create(u32);

u32 func_0019f880(s32, s32);

void func_0023f618(u32, u32);

void func_001395f8(u32);

void laybase_set_field48(u32, s32);

void laybase_set_field28(u32, s32);

u32 Tz__CmComm__GetItemIcon(u32, u32);

u32 Tz__CmSLBase__InitLayUnit(...);

u32 Tz__CmSLBase__InitDummySeq(...);

u32 Tz__CmSLBase__InitSeqNumTbl(...);

u32 Tz__CmComm__InitConfirmMess(...);

u32 Tz__CmSLBase__Init(...);

u32 func_00103eb0(void);

u32 TASK_MANAGER__create_thread(...);

extern u8 D_00372f20;

extern u8 D_00372eb8;

extern u8 D_0035f0b0;

extern u8 D_0035f0b1;

extern u8 D_0035f0b2;

extern u8 D_002598b8;

struct Vtbl002597f0 {
    u32 pad0[5];

void (*fn20)(void*);

};

struct Obj002597f0 {
    Vtbl002597f0* vtbl;

};

u32 global_obj_teardown(...);

u32 Tz__CmSLBase__LeaveWarningWin(...);

u32 func_0028f7e8(...);

extern "C" u32 func_0028d620(...) asm("_ZN2Tz8LightCur5LeaveEv");

extern "C" u32 func_00263d28(...) asm("_ZN2Tz9CMenuHelp5LeaveEv");

u32 func_0028ce38(...);

u32 Tz__CmSLBase__DeleteSelectorItem(void);

extern u32 cm_sl_layout;

extern u32 cm_sl_list_sel;

extern u32 cm_sl_confirm_sel;

extern u32 cm_sl_light_cur;

extern u32 D_0035f66c;

extern u32 cm_sl_time_draw;

void Tz__CmComm__CreateConfirmSelector(u32, s32, u32, u32, u32, u32, u32);

void func_00288f48(u32, s32, s32, u32, u32);

void func_0028af28(u32, s32);

u32 func_00287cc0(...);

u32 cmsave_update_help_mess(void);

extern u8 D_00372e98;

u32 func_00103c80(...);

extern "C" void func_00287da0(void) asm("_ZN2Tz8MenuBase7SetExitEv");

u32 func_002597f0(void);

void func_00288658(s32, s32);

void Tz__Ending__SoundBufferFree(void);

struct Vtbl0025d4e8 {
    u32 pad0[5];

void (*fn20)(void*);

};

struct Obj0025d4e8 {
    Vtbl0025d4e8* vtbl;

};

extern u32 D_0035f668;

u32 func_0025d7f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

extern u8 D_0035f0b3;

extern u8 D_0035f0b4;

extern u8 cm_save_confirm_mess;

extern u8 cm_save_seq_num_table;




struct S_0025ee88 {
    u8 pad[252];

u32 v252;

};

u32 cmsave_destroy_windows(void);

u32 func_00287bc0(...);

u32 func_0028b040(...);

u32 hash_with_seed_choice(void* a0, u32 a1, u32 a2, u32 a3);

u32 Tz__CMenuHelp__Create_2(void* a0, u32 a1);

u32 func_00263a58(...);

extern void* cm_save_help_msg_buf;

void func_002620a0(void);

void func_002621a0(void);

void func_00262538(void);

void func_00262c40(void);

void func_00262fa0(void);

u32 func_00281b30(...);

u32 func_00287db0(...);

u32 func_00256e80(...);

void func_00262118(void);

void func_00262208(void);

void func_00262588(void);

void func_00262cb8(void);

void func_00262ff8(void);

u32 func_00281c50(...);

extern "C" u32 func_00256ea8(...) asm("_ZN2Tz5CmTop12LeavePadHelpEv");


u32 func_0028be58(...);

u32 func_0028bdb8(...);

extern void* camp_menu_scroll_bar;

struct Vtbl_00262208 {
    u32 unk0;

u32 unk4;

u32 unk8;

u32 unkC;

u32 unk10;

void (*fn14)(void*);

};

struct Obj_00262208 {
    Vtbl_00262208* vtbl;

};

extern "C" u32 func_0028be18(...) asm("_ZN2Tz9ScrollBar5LeaveEv");

struct S_00262300 {
    u8 pad[388];

u32 v388;

};

struct S_00262360 {
    u8 pad[388];

u32 v388;

};

void func_00138c78(u32 a0, u32 a1, u32 a2);

void func_00138c68(u32 a0, u32 a1, u32 a2) asm("_ZN2dk6Sprite12setOffsetPosEii");

extern s32 tz_menu_priority;




extern s8 D_0035f0b5;

void func_0027e6e0(void);

u32 func_00257130(...);

u8* func_00281f20(u32 a0);

u32 func_00281f18(u32 a0);

void Tz__CmItem__UpdateEquipList(void);

void Tz__CmItem__UpdateHelpMess(void);

u32 func_00289358(void);

void Tz__CmItem__UpdateListMess(void);

void Tz__CmItem__DrawUpdate(void);

void func_00262768(void);


u32 func_002570a0(u32 a0) asm("_ZN2Tz5CmTop12GetSelectPosEi");

u32 Tz__CmItem__isSoraOnly(u32 a0);

u32 func_002811b0(...);

u32 YS__ITEM__CanUse(u32 a0, u32 a1);

extern void* cm_top_party_info;

u32 func_00257070(...);

s32 func_00257088(s32 a0);

u32 func_00257050(...);

struct Vtbl_002639f8 {
    u32 pad0;

u32 pad4;

u32 pad8;

u32 padC;

void (*fn10)(void* self);

};

struct Obj_002639f8 {
    Vtbl_002639f8* vtbl;

};

extern s32 cmenu_help_image;

extern s32 cmenu_help_seq;

extern s32 cmenu_help_layout;

extern Obj_002639f8* cmenu_help_mess;

u32 Tz__CMenuHelp__isExist(void);

void Tz__LaySeqMess__SetLayNum(u32 a0, u32 a1);

void Tz__LaySeqMess__SetSeqNum(u32 a0, u32 a1);

extern u16 cmenu_help_lay_seq_a[3];

extern u16 cmenu_help_lay_seq_b[5];


void func_00263ea0(u32 a0);

void func_00263e10(void);

u32 Tz__ItemGet__PauseThread(void);

void func_00263e98(void);

extern void* camp_menu_sub_sel;

extern u16 D_00373470[4];

extern u32* cm_stat_work;

u32 mask_bit_rank(u32 a0);

u32 cmstat_mask_count_bits();

u32 cmstat_mask_nth_set_bit(u32 a0);

u32 Tz__CmStat__GetSelMsg(u32 a0);

u32 func_0028fb28(u32 a0, u32 a1);

u32 Tz__CmStat__UpdateTopNew();

struct Vtbl0 {
    u32 (*fn0)(void* self, u32 a1, void* a2);

};

struct Obj0 {
    Vtbl0* vtbl;

};

extern Obj0* menu_allocator;

extern u32 cm_equip_work;

u32 item_info_ctor_b(u32 a0);

u32 func_00281f40(u32 a0, void* a1);

struct Vtbl1 {
    void* fn0;

void (*fn1)(void* self, u32 a1);

};

struct Obj1 {
    Vtbl1* vtbl;

};


u32 item_info_dtor(u32 a0);

u32 Tz__CmEquip__FadeOutList();

u32 func_00256c40();

u32 Tz__CmEquip__LeaveList();

u16* func_002570e0(u32 a0);

u32 cmitem_setup_top(u32 a0);

u32 func_00281140(...);

u32 func_0028fb68(...);

u32 Tz__CmEquip__SetupTop();

u32 get_indexed_word(u32 a0, u32 a1);


u32 cmtop_leave_list_all(...);


u32 func_00281180(...);

u32 func_001a3458(u32 a0, u32 a1);

u32 Tz__ChgWeapon__Set(u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_002814b0(u32 a0);

u32 func_002814f0(u32 a0, u32 a1);

u32 func_002815b8() asm("_ZN2Tz9PartyInfo10GetNowFormEv");

u32 func_00281100(u32 a0);

extern u32 D_00373838;

extern u32 D_00373834;

u32 func_002892f8(...);

u32 select_clear_items(...);

extern u32 cm_party_member;

u32 func_00293bc0();

u32 Tz__CmTop__ResetCurPos();

u32 func_0026ec70(u32 a0);

u32 func_0026dda0();

u32 func_0026e5b8(u32 a0);

u32 func_0026e940();

struct VtblE340 {
    void* f0;

void* f1;

void* f2;

void* f3;

void* f4;

void (*f5)(void* self);

};

struct ObjE340 {
    VtblE340* vtbl;

};

extern ObjE340* selector_menu_obj;

static inline void call_f5(ObjE340* obj) {
    obj->vtbl->f5(obj);
}

extern u32 selector_help_gra;

u32 Tz__CmGra__GetData(u32 a0, u32 a1);

u32 func_00290738(...);

u32 func_00290668(u32 a0, u32 a1, u32 a2, u32 a3);

u32 func_00287bd0(...);

u32 func_00287cd0();

u32 func_00290740(...);

extern "C" u32 func_00242618(...) asm("_ZN2Tz9MenuSound6PlaySEEib");

extern u32 cm_custom_work;

u32 func_00103570(...);

u32 func_001063c0(...);

extern u32 jiminy_list_sel;

extern u32 jiminy_parent;

extern u32 jiminy_scroll_bar;

void Tz__Jiminy__LeaveSeqTbl();

extern u32 jiminy_wm_flags;

void jiminy_message_init_once();

u32 Tz__JmInfo__Init(...);

u32 Tz__JmInfo__SetLeadData(...);

void jm_diagram_get_enabled_bits(u32 a0);

extern u32 jiminy_item_seq;

extern u32 jiminy_item_image;

extern u32 jiminy_layout;

u32 Tz__MenuCursor__isExist(...);

void Tz__MenuCursor__Create(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);

void Tz__MenuCursor__SetParent(u32 a0, u32 a1);

extern u32 jiminy_light_cur;

extern u8 D_00373d80;

extern "C" u32 func_0028d6e8(...) asm("_ZN2Tz8LightCur7isExistEv");

void Tz__LightCur__Create(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6);

u32 Tz__LightCur__setParent(...);

extern u32 jiminy_main_frame;

void Tz__Jiminy__SetupMainFrameLR();

void Tz__Jiminy__LeaveMainFrameLR();

extern u32 jiminy_seq_tbl;

void Tz__CmAbility__FadeOutSelList();

void cmability_fade_out_list(u32 a0);

void Tz__CmAbility__FadeOutAbilityList();

void cmability_fade_out_sub_win();

void cmtop_leave_list_objs();

void cmability_leave_list_sub_win();

extern s16 cm_ability_type_table[];

u32 Tz__CmAbility__Cur2AbiltyType();

extern u32 cm_ability_work;

u32 Tz__CmAbility__GetTopSelMessage();

u32 cmtop_any_obj_exists(void);

extern s8* cm_config_work;

extern u8 cm_config_option_table;

u32 func_0028af88(u32);

void func_0028af18(u32, u32);

extern u32 D_0035f238;

extern u32 D_0035f23c;

extern u32 D_0035f240;

void dk__allFadeEnable(void);

void Tz__CmGra__Setup(void);

u32 cmgra_control(void);

void func_0027dbd8(void);


u32 Tz__HelpGra__HelpGra(u32);

void dk__allFadeDisable(void);

void Tz__CmGra__PauseThread(u32);

extern u32 simple_stat_sprite;

extern s8 simple_stat_index;

extern u8 simple_stat_table;

extern u32 gumi_game_over_layout;

void Tz__MenuUtil__CreateLay(u32, u32, u32, u32, u32, s32, u32, u32, u32);

void Tz__Layout__SetImageCache(u32);

void Tz__GumiPause__GetAdviceInfo(void);

void gumi_game_over_build_menu(void);

void MENU__pauseExit(void);

void Tz__CmComm__DataLoadWait(u32, u32);

void func_002806c8(void);

extern "C" void func_0027f370(void) asm("_ZN2Tz9GumiPause8SetupTopEv");

u32 Tz__GumiPause__Control(void);

void Tz__GumiPause__Draw(void);

extern u32 gumi_game_over_sel;

extern s8 D_00374168;

extern u32 gumi_pause_advice_work;

extern u32 gumi_pause_work;

extern u8 str_02d_gumi_pause;

u32 func_00192c40(u32, u32);

void YS__MESSAGE__Sprintf(u32, u32, s32);

void gumipause_fade_out_advice_gra(void);

u32 func_00253918(void);

u32 gumipause_is_exist_advice_gra(void);

void clear_global_call6(void);

void format_gumi_advice_path(void*, s32);

void Tz__CMData__BackRead(u32, void*);

void Tz__GumiGameOver__Setup(void);

u32 Tz__GumiGameOver__Control(void);

void Tz__GumiGameOver__Draw(void);

extern u32 party_info_entry_ids;

u32 party_member_has_item_stock(u32);

u32 func_00281388(u32);

u32 func_00281198(u32, u32);

u32 func_00281238(u32, u32) asm("_ZN2Tz9PartyInfo10GetEntryIdEi");

u32 get_entry20_field16(u32, u32);

u32 func_001a9758(u32, u32);

extern u8 D_0035f299;

extern u32 D_0035f274;

extern u32 cm_item_help_sprite;

extern s16 D_0035f2a2;

extern s16 help_mess_current_id;

extern u32 item_pic_draw_sprite;

extern s16 D_0035f2aa;

u32 func_00281c30(void);

extern u32 itempicdraw_load_wait;

extern u8 D_0035f298;

typedef void (*Fn1)(u32);

struct S00282ec0 {
    u16 a;

u16 b;

};

extern S00282ec0 D_00374230[];

extern u32 cm_tutorial_work;

extern u32 cm_tutorial_state;

u32 cmtutorial_make_gra_name(u32, s32);

u32 func_00253b30(...);

extern u32 D_0035f2b0;

u32 Tz__MenuFile__alloc(...);

u32 func_00290948(u32, u32);

extern u8 D_0035f2d0;

void ending_load_menu_file(void);

void ending_init_info_and_layout(void);

void Tz__Ending__Setup(void);

void Tz__Ending__SoundSetup(void);

u32 Tz__Ending__Control(void);

void Tz__Ending__Draw(void);

extern u32 ending_sound_buffer;

extern u8 str_vagstream_end_piano_vas;

u32 func_00103580(void);

void sound_stream_init(u32);

void sound_stream_start(u32, s32, u32, u32);

extern u32 ending_2ld_file_name;

extern u32 D_0035f2c4;

extern "C" u32 func_00293fb0(void) asm("_ZN2Tz6JmInfo6isInitEv");

void func_0023fa90(u32, u32);

extern u32 ending_win_msg;

extern u32 ending_sel;

extern u32 menu_base_signal;

extern u32 D_0035f2ec;

extern u32 menu_base_mode_max;

extern u32 menu_base_s_mode_max;

extern u32 D_0035f318;

extern u32 menu_base_menu_obj;

void func_0028c4f8(void);

void Tz__Layout__End(void);

void func_00288b78(void);

void menubase_restore_pad_map(void);

void clear_global_flag_return_m1(void);

void Tz__MenuBase__SavePadExit(void);

extern u32 menu_basic_layfile;

extern u32 menu_basic_image_freeze;

extern u32 menu_basic_layout;

u32 func_00236a58(...);

u32 func_0023c100(...);

extern u8 menu_basic_thread_running;

extern s16 menu_basic_menu_id;

void reset_globals_chain(void);

void Tz__MenuBasic__MenuThread(u32);

extern u32 menu_basic_fade_sprite;

extern u32 menu_basic_fade_end_cb;

u32 func_00258cd8(...);

extern "C" void func_00258bc0(u32) asm("_ZN2Tz5Pause7EndFadeEPFvvE");

u32 func_00258c18(void) asm("_ZN2Tz5Pause11isExistFadeEv");

u32 func_00288820(void);

extern u8 D_0035f348;

extern u32 menu_pad_owner;

extern u32 menu_pad_prev_owner;

void Tz__MenuBase__SavePadInit(u32);

struct Obj_002890e0 {
    u8 pad0[4];

s16 count;

};

u32 Tz__Select__SetSeqNum(...);

struct Obj_0028b8e0 {
    u8 pad0[4];

u32 field4;

u8 pad1[20];

u32 field28;

u32 field32;

};

struct Obj_0028ba20 {
    u32 field0;

};

struct Obj_0028ba80 {
    u32 field0;

};

struct Obj_0028bd60 {
    u32 field0;

u8 pad0[20];

s16 field24;

s16 field26;

};

u32 entry380_by_index(u32,u32);

void Tz__MultiSeq__setMultiNum(u32,u32,u32,s32);

struct Obj_0028bdb8 {
    u32 field0;

u8 pad0[12];

s16 field16;

};

extern s32 menu_cursor_count;

extern u32 menu_cursor_deleted_mask;

u32 record408_alloc_init(...);

extern u32 menu_cursor_objs;

u32 func_0031ac78(...);

struct Obj_0028d660 {
    u8 pad0[396];

u32 field396;

u32 field400;

u8 pad1[9];

u8 field413;

};

u32 func_002891b8(u32, u32);

void sprite_set_color_rate_reset_alpha(u32, f32, f32, f32, f32);

typedef s32 (*Cb_0028d730)(u32);

struct Obj_0028d8c0 {
    u8 pad0[392];

u32 field392;

};

u32 func_0023f1b0(u32);

u32 func_0023c4b8(...);

u32 func_00236ca8(...);

struct Obj_0028da70 {
    u8 pad0[388];

u32 field388;

s32 field392;

};

u32 func_0028ae28(...);

struct Obj_0028dcc0 {
    u8 pad0[396];

};

struct Obj_0028dd28 {
    u8 pad0[396];

u32 field396;

u32 field400;

};

void Tz__MultiSeq__DeleteSeqArray(u32);

extern u32 tz_multi_seq_vtable;


typedef void (*Fn_0028e080)(u32, u32);

static inline u32 addr_D_0035f440() {
    return (u32)&tz_multi_seq_vtable;

}
static inline u32 addr_D_00347f98() {
    return (u32)&dk_obj2d_vtable;
}

struct Obj_0028e350 {
    u8 pad0[56];

u32 field56;

};

void func_00239870(u32);

struct Obj_0028e3b8 {
    u8 pad0[56];

u32 field56;

};

u32 YI__SEQUENCE__Init(...);

void Tz__MultiSeq__setNum(u32, u32, u32, s32);

struct Obj_0028e8b8 {
    u8 pad0[56];

u32 field56;

};

struct Obj_0028e970 {
    u8 pad0[28];

u32 field28;

u32 field32;

u32 field36;

u32 field40;

};

struct Obj_0028e9d0 {
    u8 pad0[56];

u32 field56;

};

struct Obj_0028ea30 {
    u8 pad0[36];

u32 field36;

u32 field40;

u8 pad1[12];

u32 field56;

};

extern u32 sel_hist_entries;

u32 record884_type_index(u32);

struct Obj_0028fd68 {
    u32 p0;

u32 p1;

};

struct Obj_0028fdd0 {
    u32 p0;

u32 p1;

};

struct Obj_0028ff68 {
    u32 p0;

};

struct Obj_0028ffe8 {
    u32 field0;

u8 pad4[4];

s16 arr[6];

};

struct Obj_00290298 {
    u32 p0;

u32 p1;

};

struct Obj_00290300 {
    u32 p0;

u32 p1;

};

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

void func_00259020(u32, u32, u32, u32, u32, u32, u32, u32);

void func_00290420(u32);

struct Obj_00290488 {
    u32 p0;

};

struct Obj_00290508 {
    u32 field0;

u8 pad4[4];

s16 arr[8];

};


extern u32 tz_help_gra_vtable;

struct Obj_00290668 {
    u8 pad0[208];

u32 fieldD0;

u8 pad1[193];

u8 field405;

u8 pad2[2];

u32 field408;

};

extern u32 tz_menu_file_vtable;

u32 func_001063f0(u32, u32);

void wordarray_clear(u32);

void itemstat_ctor_msg_arrays(u32);

void Tz__ItemStat__CreateSeq(u32, u32);

void func_00290f78(u32);

u32 Tz__ItemStat__CheckParam(u32, u32);

void Tz__ItemStat__Update(u32, u32, u32, u32);

void itemstat_update_line(u32, u32, u32, u32, u32, u32);

void unitload_clear_table(void);

extern u32 unit_load_fname;

void Tz__ChgWeapon__ResetPause(void);

extern u32 chg_weapon_req_table;

extern u32 chg_weapon_org_table;

u32 TASK_MANAGER__hasTask(u32, u32);

extern u8 chg_member_load_exec;

extern u8 D_00293848;

void Tz__JMData__MakeFname(void*, u32, u32);

void func_00292568(void*, u32, u32);

u32 func_00292630(...);

u32 func_0016e920(u32);

void YS__CACHE_BUFF__remove_by_name(u32);

extern u8 tz_load_data_flushing;

u32 func_00290940(...);

void func_00290a60(u32);

extern u32 jm_info_init;

extern u32 jm_info_data_file;

extern u32 D_0035f578;

u32 func_0023f900(...);

extern "C" u32 func_00293d80(...) asm("_ZN2Tz6JMData5ClearEi");

extern u8 jm_world_sel_file_requested;

extern u32 jm_world_sel_layfile;

extern u8 jm_report_file_requested;

extern u32 jm_report_layfile;

u32 func_00296da8(u32);

void func_00276c50(u32, u32);

extern u16 jm_report_help_msg_ids[];

extern u32 jm_album_id_list;

extern u32 jm_album_layfile;

extern s8 D_0035f5a0;

extern s8 jm_album_load_index;

extern s8 jm_album_file_requested;

extern s8 jm_album_gra_load_requested;

void func_00298f90(void);



u8* func_002983d8(s32);

u32 func_00293de8(...);

u32 func_00293bd0(...);

void func_002925c0(void);


u32 Tz__JmWorldSel__GetId2Info(s32);

u32 func_00293db8(...);

extern u32 jm_collection_layfile;

extern u8 jm_collection_file_requested;

u32 func_002766d0(void);

u32 MENU__CreateTask(u32 a0, u32 a1, void* a2);

void Panel_createSecondActive(void);

extern u32 glow_menu_task;

extern u32 dk_glow_panel_allocator;

extern u32 dk_glow_panel_saved_allocator;

extern u8 D_0015de58;

void glow_destroy_panel(void);

extern u32 jm_diagram_layout;

void jmdiagram_file_free(void);

void Tz__JmDic__LeaveDicSeq(void);

extern u32 jm_diagram_layfile;

extern u8* jm_diagram_work;

extern u8 jm_diagram_file_requested;

extern u8 D_0035f5e1;

void Tz__JmTreasure__LeaveList(void);

extern "C" void func_0028d5d0(u32 a0) asm("_ZN2Tz8LightCur7FadeOutEv");

extern u32 jm_treasure_list;

u32 Tz__JmSynthe__isEnableRecipe(void);

u32 Tz__JmSynthe__isEnableMaterial(void);

extern void* jm_quest_work;

extern void* jm_quest_work_buffers;

void Tz__JmNewInfo__CheckChara(void);

void Tz__JmNewInfo__CheckAnsem(void);

void Tz__JmNewInfo__CheckAlbum(void);

void Tz__JmNewInfo__CheckBattle(void);

void Tz__JmNewInfo__CheckQuest(void);

void Tz__JmNewInfo__CheckMiniGame(void);

void Tz__JmNewInfo__CheckTreasure(void);

void Tz__JmNewInfo__CheckNavi(void);

void Tz__JmNewInfo__CheckSynthesis(void);

void Tz__JmNewInfo__CheckStory(void);

void Tz__JmNewInfo__CheckPuzzle(void);

extern "C" void func_00293eb0(void) asm("_ZN2Tz6JmInfo4ExitEv");

extern void* jm_complete_flags;

extern void* D_0035f624;

extern void* D_0035f61c;

extern s8 D_0035f614;

extern u32 D_0035f618;

u32 YS__JIGSAW__Each(u32 a0);

s32 Tz__Jiminy__AreaWorld2JmWorld(u32 a0);

u32 YS__JIGSAW__is_get(void* a0);

extern volatile u8* volatile jm_puzzle_work;

void Tz__JmPuzzle__LeaveAll();

u32 Tz__JmPuzzle__LeaveSeqTbl();

u32* Tz__JmPuzzle__GetImageInfo(s32 a0);

extern s8 jm_puzzle_grid_layout_table[];


void Tz__LayMsg__setMsg_2(void* a0, u32 a1, u32 a2);

struct Obj4388 {
    u32 pad0;

u8* p4;

u8* p8;

};

extern u8* cm_sl_seq_num_tbl;

extern void* cm_sl_warning_win;

extern u8 cm_sl_warning_win_wait;


extern u8* D_0035f658;

void func_0028bd60(void* a0);

extern void* D_0035f678;


void func_002b5a20();

void func_002b5af0(void);

extern void* cm_sl_list_sprites[];

void func_0028b788(void* a0);

u32 func_002537c8(u32 a0);

void func_0028b8e0(void* a0, u32 a1);

extern void* D_0035f674;

extern void* D_0035f6dc;

extern void* synthe_data_mix_data_fname;

void ssl_bgm_stop();

u32 ssl_bgm_play(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);

void ssl_bgm_fade(s32 a0, s32 a1, u32 a2);

void ssl_se_fade(s32 a0, s32 a1, u32 a2, u32 a3, u32 a4);

void func_002baa60();

u32 ssl_pcm_stop();

void next_global_id(u32 a0, u32 a1, u32 a2);

void se3d_node_set_pos(u32 a0, u32 a1);

void obj_init_with_temp_blocks(u32 a0, u32 a1);

u32 se3d_node_check_handle(u32 a0);

u32 dk__POLYGONSE__calc(u32 a0, u32 a1, u32 a2);

void se3d_calc_distance_volume(u32 a0);

u32 SOUND__allocSe();

void se3d_node_init_pos_se(u32 a0, u32 a1, u32 a2);

void se3d_node_init_bg_loop_se(u32 a0, u32 a1, u32 a2, u32 a3);

u32 se3d_find_node();

u32 sound_alloc_se_node();

void se3d_node_init_iop_voice(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4);

u32 se_bank_data_get_id(u32 a0);

s32 table_find_two_words(u32 a0, u32 a1, u32 a2);

void find_entry12_set_field(u32 a0, u32 a1, u32 a2);

void SE_BANK__objectClear(u32 a0);

void SE_BANK__objectDestroy(u32 a0);

void se_bank_clear_slots_11_to_24(u32 a0);

s32 table_find_word(u32 a0, u32 a1);

void worldmap__Libretto__leaveObj(u32 a0);

u32 func_002be5b8(u32 a0);

void dk__Map__noDrawAll();

void worldmap__ObjWidget__ObjWidget(u32 a0, u32 a1);

u32 func_002edfa8(u32 a0, u32 a1);

void menu__Widget__unlink(u32 a0, u32 a1);

void dk__Map__drawAll();

void YS__DARKNESS__Init();

void worldmap__Obj__applyStateAll();

typedef void (*VFn)(u32);

void menu__ObjWidget__pushMotion(u32 a0, u32 a1, f32 a2);

u32 func_002c6218();

u32 func_002c61c0(u32);

u32 func_002bf2f8();

void dk__WM_COMMON__exit();

extern u8 worldmap_manager_active;

void YI__LAYOUT__dtor(void*);

void YI__IMAGE_FREEZE__dtor(void*);

extern u8 worldmap_root_window_vtable;

extern u32 worldmap_root_window_instance;

extern u8 menu_layout_widget_vtable;

extern u8 menu_widget_vtable;

void worldmap__EventCamera__ctor(u32, u32, u32, f32);

u32 worldmap__CameraManager__append(...);

u32 worldmap__CameraManager__remove(...);

void worldmap__LockOnCamera__ctor(u32, u32, u32);

void worldmap__BG__hideObj(u32);

void worldmap__BG__hideGroup(u32);

void worldmap__BG__showObj(u32);

void worldmap__BG__showGroup(u32);

extern u8 D_00361ba8;

void MENU__CreateAllocator_2(u32, u32);

void func_00288b18(u32);

void Tz__MenuItem__init(u32);

void Tz__MenuCursor__Init(u32, u32);

extern "C" void func_00274ee8(u32) asm("_ZN2Tz6Jiminy6WMInitEP9ALLOCATOR");

extern u32 menu_allocator_buffer;

u32 func_002c3240(u32, u32);

u32 func_002c5120(void*);

u32 func_002c5130(void*);

extern "C" u32 func_00289310(u32) asm("_ZN2Tz6Select12isCursorMoveEv");

void func_002890e0(u32, u32, u32, u32, s32);

void func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");

u32 func_002891d0(u32);

void dk__WM_LANDING__drawList(void*);

void func_002c4240(void*);

void func_00138480(u32);

void func_0014f2d8();

void dk__WM_LANDING__WM_LANDING(u32);

u32 worldmap__Manager__get2ldFile();

void dk__WM_LANDING__create(u32, u32, u32);

void func_002cac40(u32);

extern u32 dk_wm_landing_instance;

u32 func_001b8958(u32);

void worldmap__Event__create(u32);

void worldmap__Player__ctor(f32, u32, u32, u32, u32);

void SINGLETON_TASK__start(u32, u32);

extern u32 field_task_manager;

void worldmap__ObjCamera__ctor_2(u32, u32, u32);

typedef void (*VCall20)(void*);

void func_002c5f60();

void dk__WM_EXIT__jumpGumiMenu(u32);

void pad_set_button_map(u32);

void func_00288b00(u32);

void Tz__Select__Free(u32);

void func_0014f2b0();

typedef void (*VCall16)(void*);

u32 func_002ca3d0(u32, u32);

void dk__WM_GLANDING_INFO__start(u32);

void dk__WM_GLANDING__select(u32);

void dk__WM_GLANDING__drawSelectDeparture(u32);

void dk__WM_GLANDING__WM_GLANDING(u32);

void dk__WM_GLANDING__create(u32, u32, u32);

extern u32 dk_wm_glanding_instance;

void func_002cb160(u32);

void worldmap__CloseUpCamera__CloseUpCamera(f32, u32, u32, u32);

void dk__WM_OBJ__hide_obj(u32);

void dk__WM_OBJ__show_obj(u32);

extern u8 dk_wm_gumi_part_table;

void Ti__Path__dtor_delete(u32);

extern u32 ti_path_list;

void ti_path_add_obj_pos(u32, u32);

void Ti__Path__clear_active_path(u32);

u32 Ti__Path__calc_curve_pos(u32, u32);

void hermite_interp(f32, u32, u32, u32, u32);

void hermite_derivative(f32, u32, u32, u32, u32);

f32 floorf(u32);

u32 Ti__Path__calc_curve_pos_2(u32, u32, s32, f32);

f32 kn__vrandf(f32);

u32 kn__vrand(...);

void ti_path_curve_lerp(void*, u32, s32, f32);

void func_0016ace0(u32, void*);

void obj_init_field1416_bit800(u32);

void Ti__LFlag__set(void*, u32, u32);

void func_002cf2b0(u32 a0, u32 a1);

void Ti__MGOarashiGimObj__start_tornado_attack(u32 a0);

u32 Ti__MGOarashiPlayer__is_attack_move(u32 a0);

u32 Ti__Afp__dtor(...);

u32 Ti__MiniGame__dtor_base(...);

extern u8 ti_mg_hachimitsu_vtable;

void dk__BgObj__initMotionTimeGroup(u32 a0);

void dk__MapColor__setDefaultFog(u32 a0, u32 a1, u32 a2, f32 a3, f32 a4, f32 a5, f32 a6);

void Ti__MGHachimitsu__reset_course(u32 a0, u32 a1, u32 a2);

void Ti__MGHachimitsuPod__set_run_effect(u32 a0);

void Ti__MGHachimitsuPo__set_run_effect(u32 a0, u32 a1);

void func_001dc818(u32 a0);

u32 YS__PLAYER_COMMAND__override(u32, u32, u32, void*, u32, u32);

u32 YS__OBJ__attach(u32, u32, u32, u32);

typedef u32 (*Method1)(u32);

static inline u32 call_vt_48(u32 obj) {
    u32 vt = *(u32*)obj;
    Method1 fn = *(Method1*)(vt + 48);
    return fn(obj);
}
static inline u32 call_vt_40(u32 obj) {
    u32 vt = *(u32*)obj;
    Method1 fn = *(Method1*)(vt + 40);
    return fn(obj);
}

u32 func_002dc7c8(u32);

u32 set_float24_scaled(u32, f32, f32);

u32 Ti__ACTION_PO_JUMP__start(u32, u32);

extern u32 ti_mini_game_current;

extern u8 ti_mg_al_escape_vtable;

extern u8 ti_mg_eh_sidecar_vtable;

u32 Ti__MapPathOpt__get_course_count(...);

u32 Ti__MG_EHSidecar__play_path(u32, s32, u32);

u32 func_002cb7a0(u32, u32, u32);

u32 Ti__Path__reverse_way(u32, u32);

u32 func_002cbec0(u32, u32);

u32 YS__UNIT_GROUP__Search(u32);

u32 YS__OBJ__set_path(u32, s32, u32);

f32 cosf(u32, u32);

f32 sinf(f32);

void Ti__IntervalVoice__reset_timer(u32 a0);

typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);

struct Obj73d8 {
    u32 vtbl;

};

u32 skateboard_nop(u32 a0);

void Ts__skateboard_motion_change(u32 a0, u32 a1, u32 a2, f32 a3);

extern u32 ts_skateboard_score_instance;

void Ts__ACTION_SKATEBOARD__TrickMotionPush(u32 a0, u32 a1, f32 a2);

void func_002edaf8(u32 a0);

extern u8 D_002edb90;

extern u8 D_002edbb0;

u32 Ts__SKATEBOARDSCORE__ctor(u32 a0);

void menu__Motion__push(u32 a0, u32 a1, float a2);

u32 func_0010c7e8(u32 a0);

u32 kn__Stitch__startEffect(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

u32 __ieee754_rem_pio2f(void* out2);

f32 __kernel_tanf(s32 a0, f32 a1, f32 a2);

s64 __muldi3(s64 a0, s64 a1);

u32 _malloc_r(u32 a0, u32 a1);

s32 glue_kill(u32 a0, u32 a1);

void findfp_std(u32 a0, u32 a1, u32 a2, u32 a3);

void _cleanup_r();

extern u32 D_00378ae4;

s32 glue_fstat(u32 a0, u32 a1);

s32 glue_lseek(u32 a0, u32 a1, u32 a2);

void build_thread_param();

void kernel_find_patch_table();

void InitAlarm();

void InitTimer(u32);

void StartTimerSystemTime();

void InitThread();

void InitOsd();

void InitTLBFunctions();

void gp_callback_table_reset();

u32 __cxa_get_globals();

void uw_update_context_1(u32);

void func_002361d0(u32);

extern u32 dk_billboard_place_vtable;

typedef void (*Fn_0031d8f8)(u32, u32);

static inline u32 addr_D_0034aad8() {
    return (u32)&dk_billboard_place_vtable;

}
static inline u32 addr_D_00347e60() {
    return (u32)&dk_sprite_vtable;
}

extern u32 dk_exp_vtable;

typedef void (*Fn_0031d9b8)(u32);

static inline u32 addr_D_0034ab80() {
    return (u32)&dk_exp_vtable;
}

void dk__RectScis__RectScis(u32);

void dk__Ft4__Ft4_2(u32);

void rect_ctor_base(u32);

void rect_sprite_create_packet_3(u32);

extern u32 dk_glow_panel_vtable;

static inline u32 addr_D_0034b250() {
    return (u32)&dk_glow_panel_vtable;
}

void YS__VOICE__dtor_base(u32);

void YS__ATTACK_CHECK__dtor(u32);

void YS__SINGLETON_SE__dtor(u32);

void YS__VOICE_EE__dtor(u32);

void YS__OBJ__dtor_base(u32);

extern u32 ys_voice_iop_vtable;

extern u32 ys_party_vtable;

extern u32 ys_btlobj_vtable;

extern u32 ys_stdobj_vtable;

void YS__VOICE_IOP__dtor(u32);

void big_obj_dtor(u32);

extern u32 ys_voice_ee_vtable;

extern u32 ys_window_obj2d_vtable;

typedef void (*Fn_0031f968)(u32);

typedef void (*Fn_0031f9c0)(u32);

extern u32 ys_trplayer_vtable;

extern u32 sa_musical_gauge4_vtable;

typedef void (*Fn_00321de8)(u32);

typedef void (*Fn_00321e60_dtor)(u32);

typedef void (*Fn_00321e60_mgr)(u32, u32);

extern u32 sa_musical_gauge3_vtable;

typedef void (*Fn_00321ef8)(u32);

typedef void (*Fn_00321f70_dtor)(u32);

typedef void (*Fn_00321f70_mgr)(u32, u32);


typedef void (*Fn_00322008)(u32);

typedef void (*Fn_00322080_dtor)(u32);

typedef void (*Fn_00322080_mgr)(u32, u32);

extern u32 sa_musical_score_vtable;

typedef void (*Fn_00322118_dtor)(u32);

typedef void (*Fn_00322118_mgr)(u32, u32);

typedef void (*Fn_003221b0)(u32);

typedef void (*Fn_00322908)(u32, u32);

extern u32 sa_round_number_vtable;

typedef void (*Fn_00322a98)(u32);


extern u32 sa_countdown_vtable;

typedef void (*Fn_00322a10)(u32, u32);

typedef void (*Fn_00322b10_dtor)(u32);

typedef void (*Fn_00322b10_mgr)(u32, u32);

typedef void (*FnMgr)(u32, u32);

extern u32 dk_sprite_message_vtable;

static inline u32 addr_D_0034e8b8() { return (u32)&ys_party_vtable; }

static inline u32 addr_D_00350e60() { return (u32)&ys_voice_iop_vtable; }

static inline u32 addr_D_0034ee08() { return (u32)&ys_btlobj_vtable; }

static inline u32 addr_D_003503e0() { return (u32)&ys_stdobj_vtable; }

static inline u32 addr_D_00350e48() { return (u32)&ys_voice_ee_vtable; }

static inline u32 addr_D_00350c30() { return (u32)&ys_window_obj2d_vtable; }

static inline u32 addr_D_003521e0() { return (u32)&ys_trplayer_vtable; }

static inline u32 addr_D_0035e028() { return (u32)&sa_musical_gauge4_vtable; }

static inline u32 addr_D_0035e050() { return (u32)&sa_musical_gauge3_vtable; }

static inline u32 addr_D_0035e168() { return (u32)&sa_musical_score1_vtable; }

static inline u32 addr_D_0035e190() { return (u32)&sa_musical_score_vtable; }

static inline u32 addr_D_0035e320() { return (u32)&sa_round_number_vtable; }

static inline u32 addr_D_0035e340() { return (u32)&sa_countdown_vtable; }

static inline u32 addr_D_00347e80() { return (u32)&dk_sprite_image_vtable; }

static inline u32 addr_D_0035f490() { return (u32)&tz_help_gra_vtable; }

static inline u32 addr_D_00347e40() { return (u32)&dk_sprite_message_vtable; }
void func_00242fc8(s32 a0) asm("_ZN2Tz7SubMenu4ExitEi");
void func_002430d8(const char* a0) asm("_ZN2Tz7SubMenu11SetLeadDataEPKc");
