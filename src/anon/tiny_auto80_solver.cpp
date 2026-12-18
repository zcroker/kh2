/*
 * System overview: auto-generated collection file of short functions from different systems,
 *   grouped by build options rather than by system.
 * Not in the current build list (no object file is made from it); 88 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Classes touched: dk::GAUGE (1), dk::Timer (1), sa::EVENT (1).
 */
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"

u32 PROC__start(u32, u32, u32, u32, u32, u32, u32, u32);
u32 GAME_MODE__getCurrent(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00102448(u32, u32, u32, u32, u32, u32, u32, u32);
u32 TASK__kill(u32, u32, u32, u32, u32, u32, u32, u32);
u32 TASK_MANAGER__allocTask(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00102508(u32, u32, u32, u32, u32, u32, u32, u32);
u32 TASK_MANAGER__killTasks(u32, u32, u32, u32, u32, u32, u32, u32);
u32 TASK_MANAGER__killAllTasks(u32, u32, u32, u32, u32, u32, u32, u32);
u32 TASK_MANAGER__destroy(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00102788(u32, u32, u32, u32, u32, u32, u32, u32);
u32 TASK_MANAGER__create_thread(u32, u32, u32, u32, u32, u32, u32, u32);
u32 TASK_MANAGER__execAllTasks(u32, u32, u32, u32, u32, u32, u32, u32);
u32 TASK_MANAGER__hasTask(u32, u32, u32, u32, u32, u32, u32, u32);  // list_contains_id
u32 field_request_cache_destroy(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00102c18(u32, u32, u32, u32, u32, u32, u32, u32);
u32 FIELD__CreateThread(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00102c80(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001031b0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 menu_set_request_id(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00103570(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00103580(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00103748(u32, u32, u32, u32, u32, u32, u32, u32);
u32 MENU__startPauseTask(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00103bb0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00103eb0(u32, u32, u32, u32, u32, u32, u32, u32);
void func_00104018(void);
u32 getGumiBattleStageNo(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001050c8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001050d8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00105110(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00105140(u32, u32, u32, u32, u32, u32, u32, u32);
u32 AREA__setCurrent(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001058e8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00105ee8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__MemoryAllocator__reset(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00106178(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001063c0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001063f0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32);
void kn__pushCameraNumber(u32, u32, u32, u32, u32, u32, u32, u32);  // swap_global_word
u32 kn__getCamera(u32, u32, u32, u32, u32, u32, u32, u32);  // buffer_get_by_index
u32 kn__Camera__getReference(u32, u32, u32, u32, u32, u32, u32, u32);  // vec_copy_at96_if_diff
u32 clear_quads_set_flags(u32, u32, u32, u32, u32, u32, u32, u32);  // clear_quads_set_flags
u32 kn__DrawParam__DrawParam(u32, u32, u32, u32, u32, u32, u32, u32);
u32 draw_buffers_alloc(u32, u32, u32, u32, u32, u32, u32, u32);
u32 draw_buffers_free(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Friend__getEffectObserver(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0010c7e8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0010eed8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Friend__disableSystemWishDir(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Friend__forceWarp(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Friend__setWarpLevel(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00112570(u32);
u32 kn__Friend__setFlag(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Friend__getFlag(u32, u32, u32, u32, u32, u32, u32, u32);  // get_field2940
u32 kn_friend_exchange_cf4(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Friend__notify_player(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Friend__startLeave(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Friend__disableFollowEnemy(u32, u32, u32, u32, u32, u32, u32, u32);
u32 friend_obj_set_warp_point(u32, u32, u32, u32, u32, u32, u32, u32);
void kn__FriendPersonality__FriendPersonality_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00113990(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__FriendPersonality__execScriptAction(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__FriendPersonality__getActionParam(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Stitch__set_screen_position(u32, u32, u32, u32, u32, u32, u32, u32);
u32 entry64_set_bit30(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Stitch__move_request(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Stitch__shotEffect(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Genie__changeForm(u32, u32, u32, u32, u32, u32, u32, u32);
u32 friend_state_timer_expired(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0011a408(u32);
u32 kn__ChickenLittle__set_shoot_target(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ModelObj__release_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ModelObj__showPart(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ModelObj__hidePart(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ModelObj__drawImmediate(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0011d440(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ModelObj__destroyAnimationList(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ModelObj__addAnimation(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ModelObj__setDefaultTexanm(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Model__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_347940
u32 kn__Model__initModelObj(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Model__destroyModelObj(u32, u32, u32);
u32 kn__ModelBG__drawCommon(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ModelMulti__getModel(u32, u32, u32, u32, u32, u32, u32, u32);  // list_nth_node_rel
void kn__Motion__ctor(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_ctor_347b88
u32 kn__Motion__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_347b88
u32 kn__Chunk__getSize(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Chunk__isChunkData(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__AnimationWork__ctor(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_ctor_347c00
u32 kn__AnimationWork__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_347c00
u32 kn__Vif1PacketBuffer__releasePacketBuffer(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__saveCurrent(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__restoreCurrent(u32, u32, u32, u32, u32, u32, u32, u32);
u32 vif1_packet_buffer_get_current(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__getCurrent(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__getUsedSize(u32);
u32 kn__Vif1PacketBuffer__addGsDirectPacket_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 entry16_init_flag16(u32, u32, u32, u32, u32, u32, u32, u32);  // entry16_init_flag16
u32 entry16_init_flag96(u32, u32, u32, u32, u32, u32, u32, u32);  // entry16_init_flag96
u32 dmatag_add_end(u32, u32, u32, u32, u32, u32, u32, u32);
void kn__Vif1PacketBuffer__setGsRegisterPacket(u32, u64, u64, u32, u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__restoreTop(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__addGsDirectPacket(u32, u32, u32, u32, u32, u32, u32, u32);
u32 forward_sub24_to_133848(u32, u32, u32, u32, u32, u32, u32, u32);  // forward_sub24_to_133848
u32 forward_sub24_to_133938(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__addNextPacketSkip(u32, u32, u32, u32, u32, u32, u32, u32);
u32 forward_sub24_to_133980(u32, u32, u32, u32, u32, u32, u32, u32);  // forward_sub24_to_133980
u32 kn__Vif1PacketBuffer__addRefPacket(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1__saveCurrent(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1__getCurrent(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1__addGsDirectPacket(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1__openGsRegisterPacket(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1__setGsRegisterPacket(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__Vif1__closeGsRegisterPacket(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ObjObserver__ObjObserver(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00135aa0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ObjObserver__update(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__ObjObserver__replaceEntry(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__EffectObserver__EffectObserver(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__EffectObserver__clear(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kn__EffectObserver__addEntry(u32, u32, u32, u32, u32, u32, u32, u32);
void dk__BGSE__resetBankIds(u32, u32, u32, u32, u32, u32, u32, u32);
void dk__BGSE__fieldInit(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__BGSE__terminate(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00136a50(u32, u32, u32, u32, u32, u32, u32, u32);
void dk__BGM__resetFlags(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__TREASURE_INFO__openBoxInfo(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001382b8(u32, u32, u32, u32, u32, u32, u32, u32);
void func_00138480(u32, u32, u32, u32, u32, u32, u32, u32);
void func_001384a0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Sprite__draw(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00138c10(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00138d48(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__SpriteMessage__drawMessage(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Sprite3D__update(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001391c8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__DestroyTask(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00139510(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00139570(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00139580(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00139598(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001395f8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00139768(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__leaveGroup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00139858(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__hideGroup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__localShowGroup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__localHideByOwner(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__setPauseGroup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__resetPauseGroup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__setLocalPauseGroup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__resetLocalPauseGroup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk_obj2d_is_registered(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Obj2D__destroyLoopExec(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Field2DD__readCommand(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Field2DD__read(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Field2DD__initField(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Monochrome__setEffectCommonRead(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__clearSlots(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__createObj(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__create(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk_command_draw_set_player_cmd(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__off(void);
u32 obj2d_push_manager0_if_menu(u32, u32, u32, u32, u32, u32, u32, u32);
u32 obj2d_pop_manager_if_menu(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__createBGSprite(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__resetSpecialCommandImage(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__setBGskip(u32, u32, u32, u32, u32, u32, u32, u32);
u32 gauge_draw_get_global_3485f8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__GAUGE_DRAW__off(void);
u32 dk__GAUGE__setObj(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__GAUGE__clearObj(u32, u32, u32, u32, u32, u32, u32, u32);
void dk__GAUGE__resetFlag(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__GAUGE__checkFlag(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__GAUGE__getObjAt(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0013dd28(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Ft4Base__Ft4Base(u32);
u32 dk__Ft4Base__createPacket(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__JumpEffect__outInit(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0013f030(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0013f048(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__ObjCamera__reset(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__ObjCamera__collision_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__ObjCamera__destroy(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00140dd0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00140df0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__ObjCamera__loadPreset(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00140f10(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__ObjCamera__setHome(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__OctCollFile__isExistPolygon(u32, u32, u32, u32, u32, u32, u32, u32);
u32 vtable_get12(u32, u32, u32, u32, u32, u32, u32, u32);  // vtable_get12
u32 dk__OctCollFile__getPlane(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__OctCollFile__getBoundingBox(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Octree__showSky(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Octree__hideSky(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00144450(u32, u32, u32, u32, u32, u32, u32, u32);
u32 aabbox_dequantize(u32, u32, u32, u32, u32, u32, u32, u32);
void dk__OctDrawFile__drawRequestOneObject(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00149370(u32, u32);
u32 dk__MapFile__setMapFile_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__MapFile__setMapFile(u32, u32);
u32 dk__MapFile__readRequest(u32, u32, u32, u32, u32, u32, u32, u32);
u32 zero_global_byte_b(u32, u32, u32, u32, u32, u32, u32, u32);  // zero_global_byte_b
u32 func_0014a4b0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__SoftReset__enable(u32, u32, u32, u32, u32, u32, u32, u32);
u32 clear_fields_244_260(u32, u32, u32, u32, u32, u32, u32, u32);  // clear_fields_244_260
u32 dk__Fade__fadeSetup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0014aa58(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Fade__fadeIn(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0014aba8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 get_data_359840(u32, u32, u32, u32, u32, u32, u32, u32);  // get_data_359840
u32 get_data_359950(u32, u32, u32, u32, u32, u32, u32, u32);  // get_data_359950
u32 dk__allFadeEnable(u32, u32, u32, u32, u32, u32, u32, u32);
u32 fade_reset_all_screen(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__createFieldFadeTask(u32, u32, u32, u32, u32, u32, u32, u32);
void obj_init_fields_14b150(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_init_fields_14b150
u32 func_0014b208(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0014b248(u32, u32, u32, u32, u32, u32, u32, u32);
void func_0014b5e8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 rect_ctor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 gif_send_2qw(u32, u32, u32, u32, u32, u32, u32, u32);
void timer_clear_all(u32, u32, u32, u32, u32, u32, u32, u32);
void func_0014c9d8(u32, u32, u32, u32, u32, u32, u32, u32);
void func_0014c9f0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0014ce20(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0014ce30(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Vsync__initGameSpeed(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0014cf80(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Vsync__update_frame_time(u32, u32, u32, u32, u32, u32, u32, u32);
void worker_clear_slot(u32, u32, u32, u32, u32, u32, u32, u32);
u32 worker_start(u32, u32, u32, u32, u32, u32, u32, u32);
u32 gif_dma_send_sync(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dbuf_load_frame_fields(u32, u32, u32, u32, u32, u32, u32, u32);
u32 gs_store_image_sync(u32, u32, u32, u32, u32, u32, u32, u32);
u32 zero_global_byte(u32, u32, u32, u32, u32, u32, u32, u32);  // zero_global_byte
u32 dbuf_get_instance(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0014e098(u32);
u32 func_0014e0d8(void);
u32 dbuf_send_copy_packet(u32);
u32 ptr_add752(u32, u32, u32, u32, u32, u32, u32, u32);  // ptr_add752
u32 fpscamera_calc_look_angles(u32, u32, u32, u32, u32, u32, u32, u32);
u32 obj_set_lerp_params(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_set_lerp_params
u32 dk__INFORMATION__openCounter(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__TIMER__init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00150dc0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__GET_MUNNY__initNumber(u32, u32, u32, u32, u32, u32, u32, u32);
u32 levelup_info_create_message(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__LEVELUP_INFO__openSummon(u32, u32, u32, u32, u32, u32, u32, u32);
u32 rgba_to_vec4_normalized(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Layout__create(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00154408(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__GAUGE_ENEMY__setHP(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__GAUGE_FRIEND__getBaseSqNum(u32, u32, u32, u32, u32, u32, u32, u32);  // field24_state_code
u32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00156408(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001581f8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__RadarRect__createRect(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__RadarRect__updateRect(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__EventCamera__resetEventInterpolation(u32, u32, u32, u32, u32, u32, u32, u32);  // zero_global_byte_g
u32 dk__BgObj__dtor_a(u32, u32, u32, u32, u32, u32, u32, u32);
u32 fmatrix_identity_thunk(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__ObjOcc__init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 zero_fields_0_4_6_8(u32, u32, u32, u32, u32, u32, u32, u32);  // zero_fields_0_4_6_8
void vec3_set_shorts(u32, u32, u32, u32, u32, u32, u32, u32);
u32 screen_set_display_env(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PAD__clear(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pad_read_port(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pad_remap_port(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pad_update_logical(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pad_lock(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pad_unlock(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00167f18(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pad_set_button_map(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__FILE__ReadBack(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__FILE__ReadBackReserved(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001688c8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 bar_find_nth(u32, u32, u32, u32, u32, u32, u32, u32);  // entry_array_find_nth
u32 func_0016a020(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0016a070(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0016a080(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__destroy(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ___OVR_exec(u32, u32, u32, u32, u32, u32, u32, u32);  // to_16a950
u32 YS__OBJ__start_pax(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__start_effect_at(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ___OVR_leave_req(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ___OVR_leave(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__SearchByEntry(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__SearchBySerial(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__SearchByPart(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0016bd10(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0016bd60(u32, u32);
extern "C" u32 func_0016bff0(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2YS3OBJ10get_serialEv");
u32 func_0016c008(u32, u32, u32, u32, u32, u32, u32, u32);
u32 obj_release_part_8b0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__collect_collisions18(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__stop_end(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__StopAllByType(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__StopEndAll(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0016cb88(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__VM__call_pc(u32, u32, u32, u32, u32, u32, u32, u32);
u32 obj_list_insert(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0016e920(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJENTRY__ReadRequest(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0016f6a0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 set_table_word(u32, u32, u32, u32, u32, u32, u32, u32);  // set_table_word
u32 func_00170320(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__CACHE_BUFF__ReadRequestSub(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00170518(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00170888(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001708f8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00170950(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__CACHE_BUFF__FixAlloc(u32, u32, u32, u32, u32, u32, u32, u32);  // alloc_align128
void func_00170c00(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001758b0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00175af8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001762c0(u32, u32);
u32 YS__PARTY___OVR_exec_damage(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PARTY___OVR__dead(u32);
u32 func_00177460(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00177498(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PARTY___OVR_menu_in(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PLAYER__ctor_b(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001780d8(u32);
u32 YS__PLAYER__start_player_camera(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PLAYER__attach(u32);
u32 YS__PLAYER___OVR_leave_req(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00179dd0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00179f10(u32);
u32 YS__PLAYER__CheckCrown(u32, u32, u32, u32, u32, u32, u32, u32);
u32 table_word_get(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__prepare_jump_height(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__FRIEND___OVR_initialize(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__FRIEND__exec_stun(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0017e668(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MOTION__id_to_num(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MOTION__start_id(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MOTION__dtor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ys_motion_get_motion_data(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MOTION__get_motion(u32, u32, u32, u32, u32, u32, u32, u32);
u32 motion_release(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00181178(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pool_alloc(u32, u32, u32, u32, u32, u32, u32, u32);
void YS__UNIT__UNIT(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__UNIT__SetPlayer(u32, u32, u32, u32, u32, u32, u32, u32);  // store_global_35ed04
u32 YS__OBJ__set_ground_pos(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__BTLOBJ__ctor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 btlobj_dir_opposes(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__BTLOBJ___OVR__dead(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ACT__TABLE__add(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ACT__callback(u32, u32, u32, u32, u32, u32, u32, u32);
u32 u16pair_store(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PARTRAM__set_item_max(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00188b68(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__get_partram(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__set_partram(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001891b8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__get_formram(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ANMATR__each_range(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ANMATR__each_trigger(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0018ac80(u32, u32, u32, u32, u32, u32, u32, u32);
void YS__NPC__set_option_flag(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0018b1b8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ATTACK__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ATTACK__set_team(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ATTACK__SetHitmarkPos(u32, u32, u32, u32, u32, u32, u32, u32);
void func_00190128(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00190878(u32, u32, u32, u32, u32, u32, u32, u32);
u32 target_record_set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__TARGET__search_by_kind(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001913b8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MESSAGE__Set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MESSAGE__Get(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MESSAGE__GetFilename(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MESSAGE__Exit(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00192b30(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00192c40(u32, u32);
u32 func_00192c90(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001940f0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00194108(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00194648(u32, u32, u32, u32, u32, u32, u32, u32);
void YS__OBJ__detach_camera(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__AREAINFO__Get(u32, u32, u32, u32, u32, u32, u32, u32);
u32 idset256_contains(u32, u32, u32, u32, u32, u32, u32, u32);
u32 idset_group_init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__HISTORY__set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 idset_group_contains(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00195858(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00197780(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00197be8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00197c90(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__EVENT__LayerOn(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__STDOBJ__STDOBJ_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__STDOBJ___OVR_initialize(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__STDOBJ___OVR_voice(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00198828(u32, u32);
u32 YS__STDOBJ__reset_special_command(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SIGNAL__Call(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__UNIT_GROUP__Search(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__is_exist(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__can_decide(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0019c400(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0019c4e8(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" u32 func_0019c898(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2YS3OBJ8IsKinokoEi");
u32 func_0019ca20(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__LOCKON__release(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__RECOM__init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 recom_end_effect(u32, u32, u32, u32, u32, u32, u32, u32);
void func_0019ec88(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__BLUR__stop(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__JUMPER__get_jump_area(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ_ATTACK__clear(u32, u32, u32, u32, u32, u32, u32, u32);  // array8_free_slots
u32 YS__OBJ_ATTACK__combo_start(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a0798(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SHEET__alloc(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SHEET__set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SHEET__load(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a15d0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SHEET__Free(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SHEET__save(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SHEET___add_hp(u32, u32, u32, u32, u32, u32, u32, u32);  // entry12_add_clamped
u32 func_001a1a50(u32, u32, u32, u32, u32, u32, u32, u32);
void YS__SHEET__max_drive(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SHEET__set_element_rate(u32, u32, u32, u32, u32, u32, u32, u32);
u32 count_div4_compare(u32, u32, u32, u32, u32, u32, u32, u32);  // count_div4_compare
u32 func_001a3168(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ITEM__Get(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ITEM__GetNum(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a36e0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 id_in_range_5_7_131(u32, u32, u32, u32, u32, u32, u32, u32);  // id_in_range_5_7_131
u32 func_001a3a78(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__EFFECT__Exec(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a4550(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ATTACK_MAGIC__set_pos(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ATTACK_MAGIC__set_line(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZE__ctor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a4e30(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZE__get_common(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZE__Appear(u32, u32, u32, u32, u32, u32, u32, u32);
u32 prize_appear_scattered_n(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MAGIC__ClearAll(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a6598(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__TEAMWORK__Alloc(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a6d08(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__BG__GetCrossPos(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ITEM_TABLE__Get(u32, u32, u32, u32, u32, u32, u32, u32);  // table24_find_by_id
u32 YS__TREASURE__TABLE__GetEvent(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__TREASURE__TABLE___get(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a8418(void);
u32 YS__TREASURE__GetInfo(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__TREASURE__GetInfoNum(u32, u32, u32, u32, u32, u32, u32, u32);  // mod8_of_difference
u32 get_data_1c7cc10(u32, u32, u32, u32, u32, u32, u32, u32);  // get_data_1c7cc10
u32 sysdata_get_u16_entry(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a8b68(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MEMBER__PartToMemberPart(u32, u32, u32, u32, u32, u32, u32, u32);  // arg_map_0_1_2
u32 ys_area_bgm_set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJDATA___set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001a9350(u32, u32, u32, u32, u32, u32, u32, u32);
u32 get_flag_bit0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 font_put_cell24(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001ab800(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__FONT__GetSequence(u32, u32, u32, u32, u32, u32, u32, u32);  // get_global_1c7cec0
u32 ys_window_tutorial_part_draw(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__WINDOW__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__WINDOW_BASE__page_end(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__WINDOW_BASE___draw(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__WINDOW_TUTORIAL__ctor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__RECOV__Exec(u32, u32, u32, u32, u32, u32, u32, u32);
u32 idx_read_file(u32, u32, u32, u32, u32, u32, u32, u32);
u32 idx_read_sectors(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__GAMEOVER__GAMEOVER(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__GAMEOVER__get_motion(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001afaf0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__VOICE__GetPartyNum(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__VOICE__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__VOICE__stop(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__DATABUFF__Read(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__LIGHT__fadein(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ZAKO__ZAKO_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ITEMPIC__ReadImage(u32, u32, u32, u32, u32, u32, u32, u32);
u32 path_buffer_free_all(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001b3b70(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__LIMIT__start_effect(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__CHANGEFORM__begin(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__CHANGEFORM__Capture(u32, u32, u32, u32, u32, u32, u32, u32);
u32 table_entry_ptr_b(u32, u32, u32, u32, u32, u32, u32, u32);  // table_entry_ptr_b
u32 func_001b77a8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJPART__GetMessageId(u32, u32, u32, u32, u32, u32, u32, u32);
u32 qwbuf_sync_reset(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001b83d0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__LIBRETTO__init(u32, u32, u32, u32, u32, u32, u32, u32);  // to_2fd248_block8
u32 YS__COMMAND_ELEM__Get(u32, u32, u32, u32, u32, u32, u32, u32);
void func_001b9c28(u32, u32, u32, u32, u32, u32, u32, u32);
void func_001b9c58(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__LeaveAll(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__is_valid(u32, u32, u32, u32, u32, u32, u32, u32);  // list_contains_ptr
u32 func_001ba158(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ITEM_EFFECT__end(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001ba740(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001badd8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001bb468(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001bb4a0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MISSION__PostEnd(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MISSION__set_flags528(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MISSION__clear_flags528(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void func_001bc688(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2YS12COMMAND_SLOT5clearEv");
u32 func_001bc778(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__COMMAND_MENU__make(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001bd2d0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001bd570(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__open(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__close_all(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__decide_command(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__close_submenu(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001bdc18(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__FIELD_COMMAND__init_area(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__FIELD_COMMAND__set_side(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__mask_ab0_set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ATTACK_CHECK__dtor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 entry12_by_index(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001c0cd8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__OBJ__attach(u32, u32, u32, u32, u32, u32, u32, u32);
u32 request_pool_block64(u32, u32, u32, u32, u32, u32, u32, u32);  // request_pool_block64
u32 YS__SELECTOR__SetPauseMode(u32, u32, u32, u32, u32, u32, u32, u32);  // copy_record_block_to_table
u32 func_001c11a8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MASSEFFECT__MANAGER__exec(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MASSEFFECT__MANAGER__exec_zsort(u32, u32, u32, u32, u32, u32, u32, u32);
u32 obj_init_from_src(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_init_from_src
u32 YS__BTLOBJ__tornado(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001c2b58(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sklt_find(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZEOBJ__PRIZEOBJ(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZEEFFECT__PRIZEEFFECT(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZEEFFECT__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZEEFFECT__call_owner_slot22(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZEEFFECT__get(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SUMMON__get_tink_msg(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SUMMON__get_current_tink_msg(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001c8d80(u32, u32, u32, u32, u32, u32, u32, u32);
void func_001c8d98(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001c9770(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__CROWD_EVENT__CROWD_EVENT_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d01e0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d14a0(u32, u32, u32, u32, u32, u32, u32, u32);
void YS__MISSION2D__init(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_init_28bytes
u32 func_001d16f8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MISSION_COUNT__set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MISSION_GAUGE__destroy(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d20a8(u32, u32, u32, u32, u32, u32, u32, u32);
void obj_set_clamped_index(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__COMBOCOUNTER__reset(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d2210(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sys_table_set_item_stat(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__INTERVAL_INFO__push(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d2710(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__PRIZE_TR__Scatter(u32, u32, u32, u32, u32, u32, u32, u32);
u32 registry96_find_slot(u32, u32, u32, u32, u32, u32, u32, u32);
u32 registry96_on_add_nop(u32, u32, u32, u32, u32, u32, u32, u32);
u32 registry96_add(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d3f80(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d44d8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d4550(u32, u32, u32, u32, u32, u32, u32, u32);
u32 is_halfword42_zero(u32, u32, u32, u32, u32, u32, u32, u32);  // is_halfword42_zero
u32 YS__SPECIAL_COMMAND__reset(u32, u32, u32, u32, u32, u32, u32, u32);
void YS__SPECIAL_COMMAND__set_entry_488(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MISSION_COUNT__add_decayed(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d56c8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__LINK_FLAG__Check(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__EVENT_SKIP__SetSkipFlag(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__EVENT_SKIP__ResetSkipFlag(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SCORE__update(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__INDICATION__init_area(u32);
u32 YS__INDICATION__start(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__INDICATION__end(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001d6a28(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__INDICATION__release_lockon(u32);
u32 func_001d6ab0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ENEMYBASE__ENEMYBASE_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MISSION__init_mission2d(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__MISSION__WarningGauge(u32, u32, u32, u32, u32, u32, u32, u32);
u32 battle_report_counter_inc(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__JIGSAW__is_get(u32, u32, u32, u32, u32, u32, u32, u32);
void func_001d9e78(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__ENEMYPARAM__Get(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__SIZEBLOCK__dtor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 index_pool_free(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__CROWDOBJ__dec_child(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001dc878(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001dc920(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001dc9e0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj__EFFECT__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj__EFFECT__release_all(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001ddd10(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj__PAX__ensure(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj__PAX__start(u32, u32, u32, u32, u32, u32, u32, u32);  // scan_list_by_half
u32 ryj__PAX__kill_all(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj__PAX__ExecTask(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj__PAX__Setup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj__PAX__TaskStart(u32, u32, u32, u32, u32, u32, u32, u32);
u32 store_global_object(u32, u32, u32, u32, u32, u32, u32, u32);
u32 entry64_by_field32(u32, u32, u32, u32, u32, u32, u32, u32);  // entry64_by_field32
u32 ryj__LAST_XEMNUS_LASER__init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj__LAST_XEMNUS_LASER__setup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ryj_xlaser_parts_add(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_001e2c78(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppLoopEnd(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ppp_counted_list_items(u32, u32, u32, u32, u32, u32, u32, u32);  // ptr_add4
u32 ppp_counted_list_skip(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dpd_set_monochrome_clut_data(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dpd_set_monochrome_model_data(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dpd_set_monochrome_rsd_data(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ppp_dec_all_timers(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ppp_vram_restore(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ppp_send_fogcol(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppPartMngGetPos(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppPartMngGetScl(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppPartMngGetAng(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppPartMngGetCol(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppPartMngIsWaiting(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ppp_set_pause(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppSetFogColor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppSetFogClamp(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppSetMonochrome(u32, u32, u32, u32, u32, u32, u32, u32);
u32 pppFree(u32, u32, u32, u32, u32, u32, u32, u32);
void pppAngMoveLoopCon(u32, u32, u32, u32, u32, u32, u32, u32);
void ppp_fog_set_color(u32, u32, u32, u32, u32, u32, u32, u32);
u32 shape_init_giftag_templates(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ke_shp_anim_init(u32, u32, u32, u32, u32, u32, u32, u32);
void KeLnsClm_Init(u32, u32, u32, u32, u32, u32, u32, u32);
void KeLnsArnd_Init(u32, u32, u32, u32, u32, u32, u32, u32);
void KeLnsCrn_Init(u32, u32, u32, u32, u32, u32, u32, u32);
void KeLnsFls_Init(u32, u32, u32, u32, u32, u32, u32, u32);
void event_bgm_volume_reset(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sa__EVENT_ALLOC__alloc(u32, u32, u32, u32, u32, u32, u32, u32);
u32 event_heap_free(u32, u32, u32, u32, u32, u32, u32, u32);
u32 read_wk_loaded_cb(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sa__EVENT__request_end(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00227818(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sa__READ_WK__set_buffer(u32, u32, u32, u32, u32, u32, u32, u32);
void read_wk_clear(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00227d10(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sa__MUSICAL_GAUGE4__update(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sa__MUSICAL_GAUGE3__calcCursorPos(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sa__MUSICAL_COMBO__updateGauge(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sa__MUSICAL_INPUT__updateGauge(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sa__EVENT__getLayoutFileName(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__MCARD__EntryInfoRoot(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__MCARD__EntryMakeFile(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__MCARD__EntryDelete(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002361d0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__IMAGE__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__IMAGE__InitLoadImage(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_dispatch_bitfield64
u32 YI__IMAGE_FREEZE__dtor(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_36eac8_then_call
u32 YI__IMAGE_FREEZE__free_images(u32, u32, u32, u32, u32, u32, u32, u32);
u32 yi_image_freeze_entry_ptr(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00237238(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00239700(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__SEQUENCE__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_36eb28_then_call
u32 func_00239870(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__SEQUENCE__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__SEQUENCE__SetNumber(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00239c38(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00239d30(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023a918(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023aa18(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023aa38(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023aa98(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__SEQUENCE__Control(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__SEQUENCE__Draw(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__LAYOUT__dtor(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_36eae8_then_call
u32 YI__LAYOUT__free_sequences(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023c4b8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023c598(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__LAYOUT__ChangeNumber(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__LAYOUT__Draw(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YI__VIBRATION__Create(u32, u32, u32, u32, u32, u32, u32, u32);
u32 menucommon_boot_reset_ids(u32, u32, u32, u32, u32, u32, u32, u32);
u32 newgame_clear_save_area(void);
u32 Tz__MenuObj__DestroyObj(u32, u32, u32, u32, u32, u32, u32, u32);
u32 menu_set_allocator(u32, u32, u32, u32, u32, u32, u32, u32);
void menu_free_if_set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023f070(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Layout__setNextNum(u32, u32, u32, u32, u32, u32, u32, u32);
u32 layfile_construct(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__LayFile__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023f848(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__LayFile__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 layfile_release(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0023fa08(u32, u32, u32, u32, u32, u32, u32, u32);
u32 layfile_free_data(u32, u32, u32, u32, u32, u32, u32, u32);
u32 global_heap_alloc_caller(u32, u32, u32, u32, u32, u32, u32, u32);
void global_heap_free_if_set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 save_stack_alloc(void);
u32 save_stack_free(void);
u32 Tz__MCard__MakeFname(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00240be0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__MCard__SetFileInfo(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__McSys__randomize_buffer(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Crc__MakeTable(u32, u32, u32, u32, u32, u32, u32, u32);
u32 set_global_crc_m1(u32, u32, u32, u32, u32, u32, u32, u32);  // set_global_crc_m1
u32 crc_byte_update(u32, u32, u32, u32, u32, u32, u32, u32);  // crc_byte_update
u32 Tz__Munny__isEnough(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Config__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00242b58(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2Tz6Config12isCameraAutoEv");
u32 Tz__Config__isCameraHRev(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Config__isCameraVRev(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00242ea8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 submenu_request_menu_by_id(u32, u32, u32, u32, u32, u32, u32, u32);
u32 submenu_find_index(u32, u32, u32, u32, u32, u32, u32, u32);
u32 submenu_get_current_id(u32, u32, u32, u32, u32, u32, u32, u32);
u32 heco_get_pos_table(u32, u32, u32, u32, u32, u32, u32, u32);
u32 cana_sel_to_item_index(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CampMenu__Start(u32, u32, u32, u32, u32, u32, u32, u32);
u32 campmenu_find_entry(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CMData__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002537c8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmTop__ResetCurPos(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00257070(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00257088(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmTop__SetupWarningConfirm(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmTop__SetupWarningWin(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00257708(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00257770(u32, u32, u32, u32, u32, u32, u32, u32);
u32 nth_set_bit_index(u32, u32, u32, u32, u32, u32, u32, u32);  // nth_set_bit_index
u32 func_00258af0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00258b00(u32, u32, u32, u32, u32, u32, u32, u32);
u32 set_short_pair(u32, u32, u32, u32, u32, u32, u32, u32);
void timedraw_set_values(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmComm__GetItemIcon(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002595b8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002595e8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmItem__isSoraOnly(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00263a58(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CMenuHelp__Create_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 cmequip_pack_item_slots(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmEquip__SortEquip(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmEquip__SortItem(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmParty__Setup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 cmparty_setup_member_change_confirm(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0026d808(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Selector__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 jiminy_message_exit(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00274ea0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00274f50(void);
u32 Tz__Jiminy__FadeOutMainFrameLR(void);
u32 func_00276608(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00276620(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002766b0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002766d0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00276c18(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00276c50(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Jiminy__CreateHelp(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmConfig__UpdateList(u32, u32, u32, u32, u32, u32, u32, u32);
u32 cmconfig_update_help_mess(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmConfig__UpdateActive(u32, u32, u32, u32, u32, u32, u32, u32);
u32 cmconfig_update_enable_button(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" u32 func_002800d0(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2Tz9GumiPause12UpdateAdviceEv");
u32 Tz__GumiPause__CreateAdvice(u32, u32, u32, u32, u32, u32, u32, u32);
u32 partyinfo_setup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__PartyInfo__dtor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00281238(u32, u32, u32, u32, u32, u32, u32, u32);
void itempicdraw_reset_state(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00281f40(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__ItemInfo__SetItemInfo(u32, u32, u32, u32, u32, u32, u32, u32);  // memset_1920
u32 item_info_clear_table(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__ItemInfo__ItemInfo(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmTutorial__CreateList(u32, u32, u32, u32, u32, u32, u32, u32);
u32 cmtutorial_fade_out_page(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmTutorial__GetDrawList(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__CmTutorial__Setup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Mg2DTron__Mg2DTron(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Mg2DTron__dtor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Mg2DTron__Leave(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00287bc0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00287bd0(u32, u32);
u32 clear_global_flag_return_m1(u32, u32, u32, u32, u32, u32, u32, u32);  // clear_global_flag_return_m1
void store_global_m1_pair(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00287cc0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00287dc0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 menubasic_set_menu_id(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00288b78(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__Select__Alloc(u32, u32, u32, u32, u32, u32, u32, u32);
void Tz__Select__Free(u32, u32, u32, u32, u32, u32, u32, u32);
u32 select_free_tables(u32);
u32 func_002891e8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0028af18(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0028b040(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0028b1b0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__SaveFile__Init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__SaveFile__free(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0028c4f8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0028ca78(u32, u32, u32, u32, u32, u32, u32, u32);
u32 lightcur_init_fields(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0028da70(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0028dac8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__MenuUtil__GetLaySeq(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__SelHist__Create(u32, u32, u32, u32, u32, u32, u32, u32);
void func_0028fb68(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__MenuFile__free(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00290940(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00290948(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__MenuFile__buildData(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00290a60(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002925c0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00292630(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" u32 func_00292690(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2Tz8LoadData5ClearEi");
u32 unitload_reset_requests(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00293c40(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00293d80(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00293db8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00293eb0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00294000(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" u32 func_002941a8(...) asm("_ZN2Tz6JmInfo11isWorldOpenEPKNS_15JmWorldDataInfoE");
u32 Tz__JmWorldSel__GetCur2Idx(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__JmWorldSel__GetId2Info(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__JmCollection__Cur2SelNum(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__JmDic__CrearCharaObj(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__JmNewInfo__SetPuzzlePieceFlg(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Tz__JmPuzzle__GetImageInfo(u32, u32, u32, u32, u32, u32, u32, u32);  // list_entry_by_index_checked
u32 OvlShop__ItemShop__SetupConfirm(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002b6ab8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_clear_bank(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_cmd10(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_se_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_iop_voice_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_bgm_stop(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_bgm_fade(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_se_stop(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_cmd50(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_get_iop_buffer(u32, u32, u32, u32, u32, u32, u32, u32);
u32 ssl_pcm_stop(u32, u32, u32, u32, u32, u32, u32, u32);
u32 voice_stream_reset(u32, u32, u32, u32, u32, u32, u32, u32);
u32 voice_stream_setup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 se_bank_reset_slots_2_3(u32, u32, u32, u32, u32, u32, u32, u32);
u32 SOUND__worldInit(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002ba2e8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sound_se_fade_bank2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002ba390(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002ba848(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002ba8e8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 SOUND__voicePlay(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002baa60(u32, u32, u32, u32, u32, u32, u32, u32);
u32 transfer_is_busy(u32, u32, u32, u32, u32, u32, u32, u32);
void se3d_set_distance_scale(u32, u32, u32, u32, u32, u32, u32, u32);
u32 se3d_node_check_handle(u32, u32, u32, u32, u32, u32, u32, u32);
u32 next_global_id(u32, u32, u32, u32, u32, u32, u32, u32);  // next_global_id
u32 obj_init_with_temp_blocks(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_init_with_temp_blocks
u32 SOUND__destroySeBank(u32, u32, u32, u32, u32, u32, u32, u32);
u32 SOUND__destroyIopVoiceBank(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" u32 func_002bc798(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN5SOUND10SE3DEnableEv");
u32 SE_BANK__setFieldMode(u32, u32, u32, u32, u32, u32, u32, u32);
u32 SE_BANK__clearField(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sound_get_bgm_wave_filename(u32);
u32 sound_stream_fade(u32, u32, u32, u32, u32, u32, u32, u32);
u32 global_cleanup(u32, u32, u32, u32, u32, u32, u32, u32);
u32 worldmap__Obj__ctor_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 worldmap__Manager__readPackEnable(u32, u32, u32, u32, u32, u32, u32, u32);
u32 worldmap__Symbol__setState(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002c1b48(u32, u32, u32, u32, u32, u32, u32, u32);
u32 worldmap__Gumi__setState(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002c23d8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__WM_OBJ__WM_OBJ_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 worldmap__CameraManager__initialize(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002c6218(u32, u32, u32, u32, u32, u32, u32, u32);
u32 worldmap__CameraManager__remove(u32, u32, u32, u32, u32, u32, u32, u32);
u32 worldmap__ObjCamera__create(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MiniGame__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002cec08(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002cf268(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__LFlag__set(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002cf2d0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGObj__release_work(u32, u32, u32, u32, u32, u32, u32, u32);
u32 obj_init_field1416_bit800(u32);  // obj_init_field1416_bit800
u32 Ti__MGObj__clear_fields(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002d00a0(u32);
u32 Ti__MGPlayer__MGPlayer_2(u32, u32, u32, u32);
u32 func_002d0f38(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGOarashi__MGOarashi(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGOarashi__set_flag88(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002d2948(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGOarashiGimObj__dtor_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGHachimitsuYukidama__dtor_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGHachimitsuPod__set_run_effect(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGJump__MGJump(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MGJump__get_cord(u32, u32, u32, u32, u32, u32, u32, u32);
u32 set_vtbl_362d20(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_362d20
u32 Ti__MG_ALEscape__MG_ALEscape(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ti__MG_EHSidecar__MG_EHSidecar(u32, u32, u32, u32, u32, u32, u32, u32);
u32 in_even_range(u32, u32, u32, u32, u32, u32, u32, u32);  // in_even_range
u32 Ti__IntervalVoice__IntervalVoice(u32, u32, u32, u32, u32, u32, u32, u32);
u32 to_2e7458(u32, u32, u32, u32, u32, u32, u32, u32);  // to_2e7458
u32 editsave_flag_ctor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 editsave_flag_init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 editsave_state_ctor_b(u32, u32, u32, u32, u32, u32, u32, u32);
u32 editsave_state_init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ts__EDITSAVE__init(u32);
void Ts__FLARE__Free(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ts__TARGET_SEARCHER__init(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ts__TARGET_SEARCHER__add(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002e9cb8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ts__TARGET_SEARCHER__reset(u32, u32, u32, u32, u32, u32, u32, u32);
void Ts__TARGET_SEARCHER__set_check_hide_from_friend(u32, u32, u32, u32, u32, u32, u32, u32);
u32 Ts__TRINITY_SHOT_OBJ__ctor_2(u32, u32, u32, u32, u32, u32, u32, u32);
void menu__Widget__ctor(u32, u32, u32, u32, u32, u32, u32, u32);  // obj_ctor_3637e0
u32 menu__Mode__get(u32, u32, u32, u32, u32, u32, u32, u32);  // get_data_1e2c088
u32 func_002eec58(u32, u32, u32, u32, u32, u32, u32, u32);
u32 menu__Motion__start(u32, u32, u32, u32, u32, u32, u32, u32);
u32 menu__ImageWidget__clearCache(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_002ef7a0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 qwbuf_select_by_pause(u32, u32, u32, u32, u32, u32, u32, u32);
u32 SysDataKH2__Init(u32);
u32 get_region_code(u32, u32, u32, u32, u32, u32, u32, u32);
u32 SysDataKH2__MergeProgress(u32, u32, u32, u32, u32, u32, u32, u32);
u32 SysDataKH2__Update(u32, u32, u32, u32, u32, u32, u32, u32);
u32 YS__LANDING__ReadRequest(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceGsSyncPath(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceGsExecLoadImage(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dma_wait_channel_stop(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceDmaGetChan(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceDmaSend(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceVu0CopyVector(u32, u32, u32, u32, u32, u32, u32, u32);  // memcpy16
u32 sceCdSync(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceCdDiskReady(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceCdBreak(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceMcOpen(u32, u32, u32, u32, u32, u32, u32, u32);
u32 bsearch(u32, u32, u32, u32, u32, u32, u32, u32);
u32 memcpy(u32, u32, u32, u32, u32, u32, u32, u32);
u32 memset(u32, u32, u32, u32, u32, u32, u32, u32);
void srand(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sprintf(u32, u32, u32, u32, u32, u32, u32, u32);
u32 strcpy(u32, u32, u32, u32, u32, u32, u32, u32);
u32 strlen(u32, u32, u32, u32, u32, u32, u32, u32);  // strlen
u32 strtol(u32, u32, u32, u32, u32, u32, u32, u32);
u32 _localeconv_r(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305240(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305260(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305350(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_003054b0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305510(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305620(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305640(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305660(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_003058a0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305a30(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_00305a40(u32, u32, u32, u32, u32, u32, u32, u32);
u32 DisableDmac(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kprintf_deci2_putc(u32, u32, u32, u32, u32, u32, u32, u32);
u32 kprintf_sio_putc(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sceSifExitCmd(u32, u32, u32, u32, u32, u32, u32, u32);
u32 sif_send_cmd_common(u32, u32, u32, u32, u32, u32, u32, u32);
u32 isceSifSendCmd(u32, u32, u32, u32, u32, u32, u32, u32);
u32 fileio_init_sema(u32, u32, u32, u32, u32, u32, u32, u32);
u32 loadfile_load_module(u32, u32, u32, u32, u32, u32, u32, u32);
u32 exec_copy_args(u32, u32, u32, u32, u32, u32, u32, u32);
u32 exec_init_tlb(u32, u32, u32, u32, u32, u32, u32, u32);
u32 thread_exit(u32, u32, u32, u32, u32, u32, u32, u32);
u32 SetT2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 InitTLB(u32, u32, u32, u32, u32, u32, u32, u32);
u32 std__type_info__base_dtor(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_367878
u32 __class_type_info__base_dtor(u32, u32, u32, u32, u32, u32, u32, u32);
u32 std__exception__base_dtor(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_367910
u32 eh_globals_gthread_key_create(u32, u32, u32, u32, u32, u32, u32, u32);
u32 __errno(u32, u32, u32, u32, u32, u32, u32, u32);  // get_global_365c48
u32 clear_fixed_blocks(u32, u32, u32, u32, u32, u32, u32, u32);  // clear_fixed_blocks
u32 big_obj_dtor(u32, u32, u32, u32, u32, u32, u32, u32);  // big_obj_dtor
u32 dk__Obj2D__dtor_base(u32, u32, u32, u32, u32, u32, u32, u32);
u32 dk__Sprite__dtor_2(u32, u32, u32, u32, u32, u32, u32, u32);
u32 set_vtbl_3486a8_b(u32, u32, u32, u32, u32, u32, u32, u32);  // set_vtbl_3486a8_b
u32 dk__Sprite__dtor_3(u32, u32, u32, u32, u32, u32, u32, u32);
u32 list_unlink_off124(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0031fec0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_0031ffc0(u32, u32, u32, u32, u32, u32, u32, u32);
u32 list_unlink_off24(u32, u32, u32, u32, u32, u32, u32, u32);
u32 func_003204c8(u32, u32, u32, u32, u32, u32, u32, u32);
u32 list_unlink_off36(u32, u32, u32, u32, u32, u32, u32, u32);
u32 table_find_or_add(u32, u32, u32, u32, u32, u32, u32, u32);
u32 list_remove_by_ptr(u32, u32, u32, u32, u32, u32, u32, u32);
u32 list_unlink_off32(u32, u32, u32, u32, u32, u32, u32, u32);

extern u8 D_00321790;
extern u8 D_00360000;
extern u8 D_00102d10;
extern u8 D_00102dc0;
extern u8 D_00103f68;
extern u8 D_001043e8;
extern u8 D_001044f0;
extern u8 D_00105c68;
extern u8 D_00105d08;
extern u8 D_001892d8;
extern u8 D_00189740;
extern u8 D_00197cf0;
extern u8 D_001ba6b0;
extern u8 title_mode;
extern u8 D_0032b9d0;
extern u32 title_flags;
extern u8 gumi_battle_mode;
extern u8 gumimenu_mode;
extern u8 u32_stack_index;
extern u8 D_003168d8;
extern u8 ys_area_flag_bits;
extern u8 jigsaw_bits;
extern u8 u32_stack_buf;
extern u8 shop_mode;
extern u8 D_002ef778;
extern u8 D_00340000;
extern u8 kn_chicken_little_vtable;
extern u8 kn_motion_vtable;
extern u8 dk_rect_param_base_vtable;
extern u8 dk_ft4_base_vtable;
extern u8 dk_timer_frames;
extern u8 dk_timer_pause_flags;
extern u8 dk_timer_count;
extern u8 dk_timer_state;
extern u8 worker_sema;
extern u8 dk_info_obj_height_table;
extern u8 D_0034a878;
extern u32 D_0034dca8;
extern u32 ys_cache_buff_end;
extern u8 ys_unit_group_state;
extern u8 D_00350f28;
extern u8 ttmy_layout;
extern u8 yi_image_vtable;
extern u8 heft_score_msg;
extern u8 cmdata_entries;
extern u8 cm_top_cur_pos;
extern u8 jiminy_cur_pos;
extern u8 ti_mg_obj_vtable;
extern u8 str_map_path_fmt;
extern u8 D_00372348;
extern u8 jm_puzzle_grid_layout_table;
extern u8 str_ovl_movie_x;
extern u8 dk_bgse_loaded_info;
extern u8 D_004573c0;
extern u8 dk_dbuf_buffer;
extern u8 dk_map_color_loaded;
extern u8 D_01c5c440;
extern u8 D_01c61970;
extern u8 ys_deadrequest_list;
extern u8 ys_special_command_table;
extern u8 ke_lns_default_head;
extern u32 menu_base_s_mode;
extern u32 menu_base_chg_s_mode;
extern u8 dma_pri_list16;
extern u8 yi_mcard_slot_info;
extern u8 cmdata_buffer;
extern u8 D_01e4c7a0;
extern u8 D_01c94100;
extern u8 area_current;
extern u8 save_data;
extern u8 D_0032da20;
extern u8 menuflag_bits;
extern u8 saveflag_bits;
extern u8 saveram_battle;
extern u8 ys_bonuslevel_flag_bits;
extern u8 magic_mp_drive_bits;
extern u8 ys_mission_flag_bits;
extern u8 ys_worldflag_bits;
extern u8 gumibattle_advice_flag_bits;
extern u8 region_product_codes;
extern u8 kn_memory_allocator_vtable;
extern u8 D_00340000;
extern u8 kn_friend_personality_vtable;
extern u8 kn_donald_action_table;
extern u8 kn_donald_vtable;
extern u8 kn_goofy_action_table;
extern u8 kn_goofy_vtable;
extern u8 kn_auron_action_table;
extern u8 kn_auron_vtable;
extern u8 kn_pin_action_table;
extern u8 kn_pin_vtable;
extern u8 kn_mulan_action_table;
extern u8 kn_mulan_vtable;
extern u8 kn_aladdin_action_table;
extern u8 kn_aladdin_vtable;
extern u8 kn_sparrow_action_table;
extern u8 kn_sparrow_vtable;
extern u8 kn_beast_action_table;
extern u8 kn_beast_vtable;
extern u8 kn_jack_action_table;
extern u8 kn_jack_vtable;
extern u8 kn_simba_action_table;
extern u8 kn_simba_vtable;
extern u8 kn_tron_action_table;
extern u8 kn_tron_vtable;
extern u8 kn_riku_action_table;
extern u8 kn_riku_vtable;
extern u8 D_00347728;
extern u8 kn_genie_vtable;
extern u8 kn_peterpan_action_table;
extern u8 kn_peterpan_vtable;
extern u8 kn_tink_vtable;
extern u8 kn_chicken_little_action_table;
extern u8 kn_model_bg_vtable;
extern u8 kn_model_skl_vtable;
extern u8 kn_motion_prototype0_vtable;
extern u8 kn_motion_raw_vtable;
extern u8 kn_tex_anm_work_vtable;
extern u8 kn_uv_scroll_work_vtable;
extern u8 kn_vif1_packet_buffer;
extern u8 D_00347d00;
extern u8 D_00347d18;
extern u8 dk_sprite_message_vtable;
extern u8 dk_sprite_vtable;
extern u8 dk_sprite_image_vtable;
extern u8 dk_obj2d_managers;
extern u8 dk_obj2d_vtable;
extern u8 D_00348000;
extern u8 dk_gauge_work;
extern u8 dk_ft4_vtable;
extern u8 dk_obj_camera_instance;
extern u8 D_00348d68;
extern u8 dk_blur_ft4;
extern u8 dk_fade_all;
extern u8 dk_rect_vtable;
extern u8 D_00349d90;
extern u8 worker_pool;
extern u8 dk_dbuf_instance;
extern u8 D_0034b268;
extern u8 dk_sky_vtable;
extern u8 pad_ports;
extern u8 pad_ports_logical;
extern u8 yi_win_seq_vtable;
extern u8 ys_btlobj_vtable;
extern u8 ys_unit_group_table;
extern u8 fieldobj_mark_history;
extern u8 D_00350388;
extern u8 ys_blur_work;
extern u8 ys_attack_magic_vtable;
extern u8 D_003507a0;
extern u8 ys_window_credit_vtable;
extern u8 ys_window_vtable;
extern u8 ys_voice_ee_vtable;
extern u8 ys_voice_iop_vtable;
extern u8 ys_voice_vtable;
extern u8 ys_pierrot_vtable;
extern u8 ys_player_command_vtable;
extern u8 D_00351248;
extern u8 ys_prizebox_vtable;
extern u8 ys_largezako_vtable;
extern u8 ys_prize_mu_vtable;
extern u8 ys_prize_kind7_vtable;
extern u8 ys_prize_po_vtable;
extern u8 ys_prize_ca_vtable;
extern u8 ys_prize_tt_vtable;
extern u8 ys_mission_gauge_vtable;
extern u8 ys_combocounter_vtable;
extern u8 ys_prize_tr_vtable;
extern u8 ys_prize_colosseum_vtable;
extern u8 ys_enemybase_vtable;
extern u8 ys_prize_kind16_vtable;
extern u8 D_00352a20;
extern u8 ys_sizeblock_vtable;
extern u8 ppp_part_pos;
extern u8 yi_image_freeze_vtable;
extern u8 yi_sequence_vtable;
extern u8 yi_layout_vtable;
extern u8 tz_layout_vtable;
extern u8 tz_lay_file_vtable;
extern u8 tz_save_file_vtable;
extern u8 tz_light_cur_vtable;
extern u32 sel_hist_entries;
extern u8 tz_menu_file_vtable;
extern u32 D_0035f660;
extern u8 worldmap_message_widget_vtable;
extern u8 worldmap_gumi_vtable;
extern u8 worldmap_obj_widget_vtable;
extern u8 dk_wm_exit_vtable;
extern u8 dk_wm_obj_vtable;
extern u8 worldmap_camera_vtable;
extern u8 ti_mini_game_vtable;
extern u8 ti_mg_player_vtable;
extern u8 ti_mg_oarashi_vtable;
extern u8 ti_mg_oarashi_piglet_vtable;
extern u8 ti_mg_oarashi_gim_obj_vtable;
extern u8 ti_mg_oarashi_player_vtable;
extern u8 ti_mg_oarashi_balloon_vtable;
extern u8 ti_mg_oarashi_po_vtable;
extern u8 ti_mg_hachimitsu_pod_vtable;
extern u8 ti_mg_hachimitsu_yukidama_vtable;
extern u8 ti_mg_hachimitsu_gopher_vtable;
extern u8 ti_mg_hachimitsu_gim_obj_vtable;
extern u8 ti_mg_hachimitsu_po_vtable;
extern u8 ti_mg_jump_vtable;
extern u8 ti_mg_jump_player_vtable;
extern u8 ti_mg_jump_pooh_vtable;
extern u8 ti_mg_jump_gim_obj_vtable;
extern u8 ti_action_po_jump_player_vtable;
extern u8 ti_action_po_jump_roo_vtable;
extern u8 ti_action_po_jump_tigger_vtable;
extern u8 menu_widget_vtable;
extern u8 menu_window_vtable;
extern u8 menu_layout_widget_vtable;
extern u8 tz_cm_tutorial_vtable;
extern u8 landing_bar_file_name;
extern u8 vmi_class_type_info_vtable;
extern u8 si_class_type_info_vtable;
extern u8 class_type_info_vtable;
extern u8 std_bad_typeid_vtable;
extern u8 std_bad_cast_vtable;
extern u8 std_bad_exception_vtable;
extern u8 std_exception_vtable;
extern u8 D_0036a070;
extern u8 str_mg_lm_mu_2ld_fmt;
extern u8 D_00360000;
extern u8 D_00372380;
extern u8 D_00372650;
extern u8 cm_top_sel_seq_table;
extern u8 cm_custom_message_ids;
extern u8 simple_stat_table;
extern u8 D_00374928;
extern u8 D_00374d30;
extern u8 sound_seb_filename_fmt;
extern u8 sound_wave_filename_fmt;
extern u8 bgm_music_path_fmt;
extern u8 bgm_wave_path_fmt;
extern u8 wm_ws_path_fmt;
extern u8 D_003757e0;
extern u8 dk_vsync_game_speed_lerp;
extern u8 pad_button_map_stack;
extern u8 D_00ffffff;
extern u8 ys_player_res;
extern u8 ys_unit_pool;
extern u8 D_01c60bf0;
extern u8 ys_unit_group_pool;
extern u8 D_01c6cae0;
extern u8 D_01c6cd20;
extern u8 ys_path_buffer_list;
extern u8 ys_control_off_bits;
extern u8 D_01d48de0;
extern u8 ys_attack_check_slot_bits;
extern u8 ys_selector_entries;
extern u8 D_01d5ba10;
extern u8 sound_state_stack;
extern u8 sound_seb_filename_buf;
extern u8 sound_wave_filename_buf;
extern u8 bgm_music_path_buf;
extern u8 sound_bgm_wave_filename_buf;
extern u8 D_01e38e68;

u32 duplicate_unplaced_001002a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())thread_exit)();
}

void duplicate_unplaced_00100338(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
}

void duplicate_unplaced_001003b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
}

void duplicate_unplaced_00101d38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
}

u32 duplicate_unplaced_00102508(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00106178)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__allocTask)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00102750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__killAllTasks)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(0));
    r4 = r16;
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r5 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00102bd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x0033u << 16);
    r15 = (u32)(0x0010u << 16);
    r13 = (u32)((s32)r13 + (-18072));
    r15 = (u32)((s32)r15 + (11152));
    r14 = (u32)(0x0010u << 16);
    *(volatile u32*)((u32)r13 + (s32)(36)) = r15;
    r14 = (u32)((s32)r14 + (10864));
    r15 = (u32)(0x0033u << 16);
    *(volatile u32*)((u32)r13 + (s32)(32)) = r14;
    *(volatile u32*)((u32)r15 + (s32)(-18028)) = 0u;
    return ((u32(*)())field_request_cache_destroy)();
}

u32 duplicate_unplaced_00102c48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = r4;
    r15 = (u32)(0x0033u << 16);
    r13 = r5;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18068));
    r12 = r6;
    r8 = r7;
    r5 = r14;
    r6 = r13;
    r7 = r12;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00102e18: moved to src/common/title.cpp

// 00102e40: moved to src/common/title.cpp

u32 duplicate_unplaced_00102ed8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r5 = r4;
    r15 = (u32)(0x0033u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-17972));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00102f38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = r4;
    r15 = (u32)(0x0033u << 16);
    r13 = r5;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18012));
    r12 = r6;
    r8 = r7;
    r5 = r14;
    r6 = r13;
    r7 = r12;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001031b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(0x003au << 16);
    r5 = (u32)(0u | 0x8000u);
    r4 = (u32)((s32)r4 + (-5552));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102508)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001037b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0033u << 16);
    r6 = (u32)(0x0005u << 16);
    r7 = (u32)(0x0010u << 16);
    r5 = 0u;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18148));
    r7 = (u32)((s32)r7 + (14328));
    r6 = (u32)(r6 | 0x0910u);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0033u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-17880)) = (u8)r14;
    return r2;
}

u32 duplicate_unplaced_00103b78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = r4;
    r15 = (u32)(0x0033u << 16);
    r13 = r5;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-17940));
    r12 = r6;
    r8 = r7;
    r5 = r14;
    r6 = r13;
    r7 = r12;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00104080: moved to src/common/gumibattle.cpp

// 00104560: moved to src/common/gumimenu.cpp

u32 duplicate_unplaced_001045b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = r4;
    r15 = (u32)(0x0033u << 16);
    r13 = r5;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-17772));
    r12 = r6;
    r8 = r7;
    r5 = r14;
    r6 = r13;
    r7 = r12;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00104da0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x003au << 16);
    *(volatile u8*)((u32)r15 + (s32)(31488)) = (u8)0u;
    r2 = ((u32(*)())AREA__setCurrent)();
    r15 = (u32)(0x0033u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18068));
    r7 = (u32)(0x0010u << 16);
    r7 = (u32)((s32)r7 + (19016));
    r5 = (u32)((s32)0u + (1));
    r6 = (u32)((s32)0u + (5000));
    r8 = (u32)((s32)0u + (8192));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00105110: moved to src/common/area.cpp

u32 duplicate_unplaced_00105370(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__CACHE_BUFF__FixAlloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106178)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0033u << 16);
    r6 = r17;
    *(volatile u32*)((u32)r15 + (s32)(-17636)) = r2;
    r4 = r2;
    r5 = (u32)((s32)0u + (256));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))draw_buffers_alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001053c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)(0x0033u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-17636));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))draw_buffers_free)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-17636));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170c00)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170320)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(-17636)) = 0u;
    return r2;
}

void duplicate_unplaced_001056e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r12 = (u32)(0x0033u << 16);
    r15 = (u32)(0x003au << 16);
    r14 = *(volatile u32*)((u32)r12 + (s32)(-17624));
    r15 = (u32)((s32)r15 + (31584));
    r14 = (u32)((s32)r14 + (-1));
    r13 = (u32)(r14 << 2);
    *(volatile u32*)((u32)r12 + (s32)(-17624)) = r14;
    r13 = (u32)(r13 + r15);
    *(volatile u32*)((u32)r13 + (s32)(0)) = r4;
}

// 00105728: moved to src/anon/unit_001056e8.cpp

// 00105c48: moved to src/common/region.cpp

// 00105d50: moved to src/common/shop.cpp

u32 duplicate_unplaced_00105da8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = r4;
    r15 = (u32)(0x0034u << 16);
    r13 = r5;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-13436));
    r12 = r6;
    r8 = r7;
    r5 = r14;
    r6 = r13;
    r7 = r12;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00105f98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())getGumiBattleStageNo)();
    r15 = (u32)&D_0036a070;
    r2 = (u32)(r2 << 2);
    r2 = (u32)(r2 + r15);
    r2 = *(volatile u32*)((u32)r2 + (s32)(0));
    return r2;
}

u32 duplicate_unplaced_001060b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&kn_memory_allocator_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(8)) = r6;
    *(volatile u32*)((u32)r4 + (s32)(4)) = r5;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__MemoryAllocator__reset)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001060e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&kn_memory_allocator_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(8)) = r6;
    *(volatile u32*)((u32)r4 + (s32)(4)) = r5;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__MemoryAllocator__reset)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00106490(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())srand)();
}

void duplicate_unplaced_001069b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x0034u << 16);
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r13 + (s32)(-13256));
    *(volatile u32*)((u32)r13 + (s32)(-13256)) = r4;
    *(volatile u32*)((u32)r15 + (s32)(-13252)) = r14;
}

u32 duplicate_unplaced_00109040(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(*(volatile u64*)((u32)r4 + (s32)(0)));
    return r2;
}

u32 duplicate_unplaced_00109048(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(*(volatile u64*)((u32)r4 + (s32)(8)));
    return r2;
}

u32 duplicate_unplaced_00109050(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(*(volatile u64*)((u32)r4 + (s32)(16)));
    return r2;
}

u32 duplicate_unplaced_00109058(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(*(volatile u64*)((u32)r4 + (s32)(24)));
    return r2;
}

u32 duplicate_unplaced_00109060(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(*(volatile u64*)((u32)r4 + (s32)(32)));
    return r2;
}

u32 duplicate_unplaced_00109068(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(*(volatile u64*)((u32)r4 + (s32)(40)));
    return r2;
}

u32 duplicate_unplaced_0010a5f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(0x0034u << 16);
    r5 = (u32)((s32)0u + (10));
    r6 = (u32)(0x1300u << 16);
    r4 = (u32)((s32)r4 + (3888));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1__addGsDirectPacket)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0010a7d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)(0x0034u << 16);
    r4 = (u32)(r4 & 0x00ffu);
    *(volatile u8*)((u32)r14 + (s32)(3792)) = (u8)r4;
    r15 = (u32)((s32)r14 + (3792));
    r5 = (u32)(r5 & 0x00ffu);
    r6 = (u32)(r6 & 0x00ffu);
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)r6;
    *(volatile u8*)((u32)r15 + (s32)(1)) = (u8)r5;
}

void duplicate_unplaced_0010a800(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x0034u << 16);
    r14 = (u32)(*(volatile u8*)((u32)r13 + (s32)(3792)));
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)r14;
    r13 = (u32)((s32)r13 + (3792));
    r15 = (u32)(*(volatile u8*)((u32)r13 + (s32)(1)));
    *(volatile u8*)((u32)r5 + (s32)(0)) = (u8)r15;
    r14 = (u32)(*(volatile u8*)((u32)r13 + (s32)(2)));
    *(volatile u8*)((u32)r6 + (s32)(0)) = (u8)r14;
}

u32 duplicate_unplaced_0010ab80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(0x003bu << 16);
    r5 = (u32)((s32)0u + (23));
    r6 = (u32)(0x1300u << 16);
    r4 = (u32)((s32)r4 + (-28976));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1__addGsDirectPacket)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0010abc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r13 = (u32)(0x0034u << 16);
    r14 = (u32)((s32)0u + (-4));
    r15 = *(volatile u32*)((u32)r13 + (s32)(3752));
    r4 = (u32)((s32)r4 + (3));
    r4 = (u32)(r4 & r14);
    r2 = r15;
    r15 = (u32)(r15 + r4);
    *(volatile u32*)((u32)r13 + (s32)(3752)) = r15;
    return r2;
}

void duplicate_unplaced_0010b550(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)((s32)0u + (-1));
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)0u;
    *(volatile u32*)((u32)r4 + (s32)(4)) = r15;
    *(volatile u8*)((u32)r4 + (s32)(1)) = (u8)0u;
}

u32 duplicate_unplaced_0010c7f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__FRIEND___OVR_initialize)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(2912));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(20));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0010c828(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2912));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

void duplicate_unplaced_0010dee8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(0));
    *(volatile u32*)((u32)r6 + (s32)(0)) = r15;
    r14 = *(volatile u32*)((u32)r5 + (s32)(4));
    *(volatile u32*)((u32)r6 + (s32)(4)) = r14;
    r15 = *(volatile u32*)((u32)r5 + (s32)(8));
    *(volatile u32*)((u32)r6 + (s32)(8)) = r15;
    r14 = *(volatile u32*)((u32)r5 + (s32)(12));
    *(volatile u32*)((u32)r6 + (s32)(12)) = r14;
    r15 = *(volatile u32*)((u32)r5 + (s32)(16));
    *(volatile u32*)((u32)r6 + (s32)(16)) = r15;
}

void duplicate_unplaced_0010ef28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)((s32)r4 + (8));
    r15 = *(volatile u32*)((u32)r14 + (s32)(3152));
    *(volatile u32*)((u32)r14 + (s32)(3156)) = r15;
    r14 = (u32)((s32)r4 + (4));
    r15 = *(volatile u32*)((u32)r14 + (s32)(3152));
    *(volatile u32*)((u32)r14 + (s32)(3156)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(3156)) = r5;
}

u32 func_00112570(u32 a0);  // 0x00112570: definition moved into src/anon/unit_001117d8.cpp

u32 duplicate_unplaced_001125b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00112570)();
    r2 = (u32)(*(volatile u8*)((u32)r2 + (s32)(0)));
    return r2;
}

void kn__FriendPersonality__FriendPersonality_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00113628: definition moved into src/anon/unit_00113628.cpp

void kn__FriendPersonality__FriendPersonality(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00113648: definition moved into src/anon/unit_00113628.cpp

u32 duplicate_unplaced_00113688(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&kn_friend_personality_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Donald__Donald_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114770: definition moved into src/anon/unit_001142a0.cpp

u32 kn__Donald__Donald(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001147b8: definition moved into src/anon/unit_001142a0.cpp

u32 duplicate_unplaced_00114800(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_donald_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114828(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_donald_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114850(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_donald_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Goofy__Goofy(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001148d0: definition moved into src/anon/unit_001142a0.cpp

u32 duplicate_unplaced_00114918(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_goofy_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114940(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_goofy_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114968(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_goofy_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Auron__Auron(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114ab0: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Auron__Auron_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114af8: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00114b40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_auron_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114b68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_auron_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114b90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_auron_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Pin__Pin(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114be8: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Pin__Pin_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114c30: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00114c78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_pin_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114ca0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_pin_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114cc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_pin_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Mulan__Mulan(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114d48: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00114d90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_mulan_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114db8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_mulan_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114de0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_mulan_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Mulan__actFlametongue(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114e38: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Aladdin__Aladdin(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114e58: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Aladdin__Aladdin_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114ea0: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00114ee8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_aladdin_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114f10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_aladdin_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00114f38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_aladdin_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Aladdin__scriptAction_b(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114f90: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Sparrow__Sparrow(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114fb0: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Sparrow__Sparrow_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00114ff8: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00115040(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_sparrow_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00115068(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_sparrow_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00115090(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_sparrow_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Sparrow__scriptAction_b(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001150e8: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Sparrow__scriptAction_c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115108: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Beast__Beast(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001151b0: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Beast__Beast_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001151f8: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00115240(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_beast_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00115268(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_beast_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00115290(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_beast_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Beast__scriptAction_b(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001152e8: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Jack__Jack(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115308: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Jack__Jack_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115350: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00115398(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_jack_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001153c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_jack_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001153e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_jack_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Jack__scriptAction_b(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115440: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Jack__scriptAction_c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115460: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Simba__Simba(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115480: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Simba__Simba_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001154c8: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00115510(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_simba_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00115538(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_simba_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00115560(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_simba_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Simba__scriptAction_b(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001155b8: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Tron__Tron(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001155d8: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Tron__Tron_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115620: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00115668(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_tron_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00115690(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_tron_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001156b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_tron_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Riku__Riku(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115738: definition moved into src/anon/unit_00114a90.cpp

u32 duplicate_unplaced_00115780(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_riku_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001157a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_riku_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001157d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_riku_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Riku__scriptAction_b(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00115828: definition moved into src/anon/unit_00114a90.cpp

u32 kn__Genie__Genie(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00119c40: definition moved into src/anon/unit_00119bf8.cpp

u32 duplicate_unplaced_00119c88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SUMMON__get_current_tink_msg)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Genie__changeForm)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00119ce0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_genie_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00119d08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_genie_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Peterpan__Peterpan(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0011a2a8: definition moved into src/anon/unit_0011a260.cpp

u32 duplicate_unplaced_0011a2f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_peterpan_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011a318(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_peterpan_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011a340(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_peterpan_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_0011a408(u32 a0);  // 0x0011a408: definition moved into src/anon/unit_0011a260.cpp

u32 duplicate_unplaced_0011a430(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__getFlag)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(4));
    r5 = (u32)(r2 | 0x0200u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__setFlag)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0011a460(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&kn_tink_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0011a490(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__FriendPersonality_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&kn_tink_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0011a4c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_tink_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011a4e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_tink_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011a510(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_tink_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__ChickenLittle__ChickenLittle(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0011a6b0: definition moved into src/anon/unit_0011a660.cpp

void duplicate_unplaced_0011c210(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(*(volatile u64*)((u32)r4 + (s32)(16)));
    r14 = (u32)((s32)0u + (1));
    r14 = (u32)((u64)r14 << 53);
    r15 = (u32)(r15 | r14);
    *(volatile u64*)((u32)r4 + (s32)(16)) = (u64)r15;
}

u32 duplicate_unplaced_0011c230(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(*(volatile u64*)((u32)r4 + (s32)(16)));
    r2 = (u32)((u64)r2 >> 53);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_0011c4b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0011d440)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(20));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(44));
    r5 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011c798(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r6 = r5;
    r13 = *(volatile u32*)((u32)r4 + (s32)(20));
    r5 = *(volatile u32*)((u32)r4 + (s32)(260));
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(52));
    r4 = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011c7c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r6 = r5;
    r13 = *(volatile u32*)((u32)r4 + (s32)(20));
    r5 = *(volatile u32*)((u32)r4 + (s32)(260));
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(60));
    r4 = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011c7f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r6 = r5;
    r13 = *(volatile u32*)((u32)r4 + (s32)(20));
    r5 = *(volatile u32*)((u32)r4 + (s32)(260));
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(64));
    r4 = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011e410(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r5;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r4 + (s32)(56));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelObj__destroyAnimationList)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(56)) = 0u;
    r4 = r16;
    r5 = r17;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelObj__addAnimation)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0011ee18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0034u << 16);
    *(volatile u32*)((u32)r4 + (s32)(4)) = r5;
    r15 = (u32)((s32)r15 + (31040));
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(8)) = 0u;
}

u32 duplicate_unplaced_0011eef8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    *(volatile u32*)((u32)r5 + (s32)(8)) = 0u;
    r15 = r5;
    *(volatile u32*)((u32)r15 + (s32)(20)) = r4;
    *(volatile u32*)((u32)r5 + (s32)(12)) = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Model__initModelObj)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 kn__Model__destroyModelObj(u32 a0, u32 a1, u32 a2);  // 0x0011ef20: definition moved into src/anon/unit_0011c128.cpp

u32 duplicate_unplaced_0011f238(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r16 = r5;
    r2 = *(volatile u32*)((u32)r15 + (s32)(32));
    r16 = (u32)(r16 << 6);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)(r16 + r2);
    r2 = (u32)(s32)(*(volatile s16*)((u32)r16 + (s32)(4)));
    return r2;
}

u32 duplicate_unplaced_0011f3b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r13 = *(volatile u32*)((u32)r14 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r13)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011f550(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_model_bg_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Model__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011f578(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_model_bg_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Model__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0011f5a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_model_bg_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Model__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0011f6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())kn__Model__destroyModelObj)();
}

u32 kn__ModelBG__drawOnShadow(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00120550: definition moved into src/anon/unit_00120520.cpp

u32 duplicate_unplaced_00120778(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_model_skl_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Model__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001207a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_model_skl_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Model__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001207c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_model_skl_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Model__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00123d10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelMulti__getModel)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(12));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00123d40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r16 = r5;
    r17 = r6;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelMulti__getModel)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r5 = r16;
    r6 = r17;
    r15 = *(volatile u32*)((u32)r14 + (s32)(16));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00123d90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r5;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelMulti__getModel)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r2 + (s32)(0));
    r4 = r2;
    r2 = *(volatile u32*)((u32)r15 + (s32)(24));
    r5 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00123dd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelMulti__getModel)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r2 + (s32)(0));
    r4 = r2;
    r2 = *(volatile u32*)((u32)r15 + (s32)(28));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00123e00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelMulti__getModel)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r2 + (s32)(0));
    r4 = r2;
    r2 = *(volatile u32*)((u32)r15 + (s32)(32));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00124100(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r5;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelMulti__getModel)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r5 = r16;
    r15 = *(volatile u32*)((u32)r14 + (s32)(44));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

void kn__Motion__ctor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00124bb8: definition moved into src/anon/unit_00123990.cpp

u32 duplicate_unplaced_00127da0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r13 = *(volatile u32*)((u32)r14 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r13)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00127fb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_motion_prototype0_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Motion__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00127fe0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_motion_prototype0_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Motion__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00128008(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_motion_prototype0_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Motion__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001316c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Motion__ctor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&kn_motion_raw_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_001316f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Motion__ctor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&kn_motion_raw_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_00131720(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_motion_raw_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Motion__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00131748(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_motion_raw_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Motion__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00131770(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_motion_raw_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Motion__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00132130(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Chunk__getSize)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)((s32)r2 + (8));
    r16 = (u32)(r16 + r2);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Chunk__isChunkData)(r4, r5, r6, r7, r8, r9, r10, r11);
    if (r2 == 0u) r16 = 0u;
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_00132540(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_tex_anm_work_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__AnimationWork__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00132568(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_tex_anm_work_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__AnimationWork__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00132590(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_tex_anm_work_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__AnimationWork__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 entry144_sub_ptr(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00132c98: definition moved into src/anon/unit_00131418.cpp

u32 kn__UVScrollWork__ctor_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00133158: definition moved into src/anon/unit_00131418.cpp

u32 kn__UVScrollWork__ctor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00133198: definition moved into src/anon/unit_00131418.cpp

u32 duplicate_unplaced_001331d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_uv_scroll_work_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__AnimationWork__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00133200(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&kn_uv_scroll_work_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__AnimationWork__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00133228(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&kn_uv_scroll_work_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__AnimationWork__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00133570(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())kn__Vif1PacketBuffer__releasePacketBuffer)();
}

u32 duplicate_unplaced_00133718(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = *(volatile u32*)((u32)r4 + (s32)(24));
    return r2;
}

u32 kn__Vif1PacketBuffer__getUsedSize(u32 a0);  // 0x00133720: definition moved into src/anon/unit_00131418.cpp

u32 duplicate_unplaced_00133768(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__getUsedSize)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = r2;
    r2 = *(volatile u32*)((u32)r16 + (s32)(16));
    r2 = (u32)(r2 - r15);
    return r2;
}

u32 kn__Vif1PacketBuffer__addGsDirectPacket_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001337a0: definition moved into src/anon/unit_00131418.cpp

u32 entry16_init_flag16(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00133848: definition moved into src/anon/unit_00131418.cpp

u32 entry16_init_flag96(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00133898: definition moved into src/anon/unit_00131418.cpp

u32 dmatag_add_end(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001338e8: definition moved into src/anon/unit_00131418.cpp

u32 duplicate_unplaced_00133938(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u32*)((u32)r15 + (s32)(8)) = r7;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = (u32)((s32)0u + (32));
    *(volatile u32*)((u32)r14 + (s32)(12)) = r8;
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u8*)((u32)r13 + (s32)(3)) = (u8)r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u32*)((u32)r14 + (s32)(4)) = r5;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u16*)((u32)r15 + (s32)(0)) = (u16)r6;
    r2 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u32*)((u32)r4 + (s32)(0)) = r5;
    r2 = (u32)((s32)r2 + (16));
    return r2;
}

u32 duplicate_unplaced_00133980(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r12 = (u32)(r6 << 4);
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u32*)((u32)r15 + (s32)(8)) = r7;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = (u32)((s32)0u + (80));
    *(volatile u32*)((u32)r14 + (s32)(12)) = r8;
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u8*)((u32)r13 + (s32)(3)) = (u8)r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u32*)((u32)r14 + (s32)(4)) = r5;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u16*)((u32)r15 + (s32)(0)) = (u16)r6;
    r2 = *(volatile u32*)((u32)r4 + (s32)(0));
    r12 = (u32)(r2 + r12);
    r12 = (u32)((s32)r12 + (16));
    r2 = (u32)((s32)r2 + (16));
    *(volatile u32*)((u32)r4 + (s32)(0)) = r12;
    return r2;
}

u32 duplicate_unplaced_001339d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = r5;
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u32*)((u32)r15 + (s32)(8)) = r7;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = (u32)((s32)0u + (48));
    *(volatile u32*)((u32)r14 + (s32)(12)) = r8;
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u8*)((u32)r13 + (s32)(3)) = (u8)r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u32*)((u32)r14 + (s32)(4)) = r5;
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    *(volatile u16*)((u32)r13 + (s32)(0)) = (u16)r6;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = (u32)((s32)r15 + (16));
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return r2;
}

void kn__Vif1PacketBuffer__setGsRegisterPacket(u32 a0, u64 a1, u64 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00133ac8: definition moved into src/anon/unit_00131418.cpp

u32 duplicate_unplaced_00133b88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (24));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__addGsDirectPacket_2)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00133bb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (24));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))entry16_init_flag16)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00133bd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (24));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))entry16_init_flag96)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00133be8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (24));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dmatag_add_end)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00133d18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)&kn_vif1_packet_buffer;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__releasePacketBuffer)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00133f20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)&kn_vif1_packet_buffer;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__saveCurrent)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00133f40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)&kn_vif1_packet_buffer;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__restoreCurrent)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00133f60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)&kn_vif1_packet_buffer;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__getUsedSize)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00134278(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = ((u32(*)())kn__Vif1__getCurrent)();
    r16 = r2;
    r2 = ((u32(*)())kn__Vif1__saveCurrent)();
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_001342c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r5;
    r5 = r4;
    r7 = r6;
    r4 = (u32)&kn_vif1_packet_buffer;
    r6 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__addGsDirectPacket)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00134320(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = r4;
    r4 = (u32)&kn_vif1_packet_buffer;
    r6 = 0u;
    r7 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))forward_sub24_to_133848)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 vif1_add_next_tag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00134348: definition moved into src/anon/unit_00133cf0.cpp

u32 vif1_add_next_tag_skip(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00134378: definition moved into src/anon/unit_00133cf0.cpp

u32 vif1_add_call_tag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001343a8: definition moved into src/anon/unit_00133cf0.cpp

u32 kn__Vif1__addRefPacket(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001343d8: definition moved into src/anon/unit_00133cf0.cpp

u32 duplicate_unplaced_00134428(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r6 = r5;
    r4 = (u32)(0x0034u << 16);
    r5 = r15;
    r4 = (u32)((s32)r4 + (31880));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__setGsRegisterPacket)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00134470(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)&kn_vif1_packet_buffer;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Vif1PacketBuffer__restoreTop)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00134490(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(0x0034u << 16);
    r5 = 0u;
    r6 = (u32)(0x1100u << 16);
    r4 = (u32)((s32)r4 + (31880));
    r7 = (u32)(0x1300u << 16);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))forward_sub24_to_133848)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001344b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)(0x0300u << 16);
    r7 = (u32)((s32)0u + (1024));
    r7 = (u32)(r7 - r4);
    r6 = (u32)(r4 | r14);
    r15 = (u32)(0x0200u << 16);
    r7 = (u32)(r7 >> 1);
    r4 = (u32)(0x0034u << 16);
    r7 = (u32)(r7 | r15);
    r4 = (u32)((s32)r4 + (31880));
    r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))forward_sub24_to_133848)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00135878: moved to src/naka/libkn/obj_observer.cpp

u32 duplicate_unplaced_001358c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&D_00347d00;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00135aa0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)(0x0034u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(31984));
    *(volatile u32*)((u32)r16 + (s32)(8)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(31984)) = r16;
    return r2;
}

u32 duplicate_unplaced_00135900(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&D_00347d00;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00135aa0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)(0x0034u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(31984));
    *(volatile u32*)((u32)r16 + (s32)(8)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(31984)) = r16;
    return r2;
}

u32 duplicate_unplaced_00135c50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r6 = 0u;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ObjObserver__replaceEntry)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ObjObserver__update)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00135dc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r4;
    r4 = (u32)((s32)0u + (272));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = r2;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__EffectObserver__EffectObserver)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(4)) = r17;
    *(volatile u32*)((u32)r17 + (s32)(0)) = r16;
    return r2;
}

u32 duplicate_unplaced_00135e10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&D_00347d18;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__EffectObserver__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)(0x0034u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(32008));
    *(volatile u32*)((u32)r16 + (s32)(8)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(32008)) = r16;
    return r2;
}

// 00135e50: moved to src/naka/libkn/effect_observer.cpp

// 00136778: moved to src/harata/libdk/bgse.cpp

u32 duplicate_unplaced_00136790(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001688c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    r4 = (u32)((s32)r2 + (2047));
    r15 = (u32)((s32)0u + (-2048));
    r4 = (u32)(r4 & r15);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__CACHE_BUFF__FixAlloc)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001367c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())func_00170c00)();
}

u32 duplicate_unplaced_00136968(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r2 = ((u32(*)())dk__BGSE__resetBankIds)();
    r2 = ((u32(*)())dk__BGSE__fieldInit)();
    r13 = (u32)((s32)0u + (-1));
    r15 = (u32)(0x0034u << 16);
    r11 = (u32)(0x003cu << 16);
    *(volatile u32*)((u32)r15 + (s32)(32032)) = r13;
    r12 = (u32)((s32)r11 + (-29920));
    r14 = (u32)(0x003cu << 16);
    *(volatile u16*)((u32)r12 + (s32)(2)) = (u16)r13;
    r15 = (u32)(0x0034u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-29896)) = r13;
    *(volatile u16*)((u32)r11 + (s32)(-29920)) = (u16)r13;
    *(volatile u32*)((u32)r15 + (s32)(32036)) = r13;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00136a50)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001369d0: moved to src/harata/libdk/bgse.cpp

// 001369f0: moved to src/harata/libdk/bgse.cpp

void duplicate_unplaced_00136a98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0034u << 16);
    r14 = (u32)(0x0034u << 16);
    *(volatile u32*)((u32)r15 + (s32)(32080)) = 0u;
    *(volatile u8*)((u32)r14 + (s32)(32084)) = (u8)0u;
    r15 = (u32)(0x0034u << 16);
    *(volatile u8*)((u32)r15 + (s32)(32085)) = (u8)0u;
}

u32 duplicate_unplaced_00136ab8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x0034u << 16);
    *(volatile u32*)((u32)r15 + (s32)(32048)) = 0u;
    r14 = (u32)((s32)r15 + (32048));
    r13 = (u32)((s32)r14 + (16));
    r15 = (u32)(0x0034u << 16);
    *(volatile u32*)((u32)r13 + (s32)(8)) = 0u;
    *(volatile u32*)((u32)r15 + (s32)(32064)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(28)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(12)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(8)) = 0u;
    *(volatile u32*)((u32)r13 + (s32)(4)) = 0u;
    return ((u32(*)())dk__BGM__resetFlags)();
}

u32 duplicate_unplaced_00136fa8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)(0x0004u << 16);
    r6 = (u32)(0x0013u << 16);
    r4 = (u32)((s32)0u + (1));
    r6 = (u32)((s32)r6 + (29264));
    r5 = (u32)(r5 | 0x93e0u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102c18)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001373a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)(0x0034u << 16);
    r14 = (u32)(0x0034u << 16);
    *(volatile u8*)((u32)r15 + (s32)(32085)) = (u8)0u;
    r13 = (u32)(*(volatile u8*)((u32)r14 + (s32)(32084)));
    r4 = (u32)((s32)0u + (960));
    r15 = (u32)(0x0034u << 16);
    *(volatile u8*)((u32)r15 + (s32)(32086)) = (u8)r13;
    *(volatile u8*)((u32)r14 + (s32)(32084)) = (u8)0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002ba848)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())dk__BGSE__terminate)();
}

u32 duplicate_unplaced_00137c50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14;
    *(volatile u32*)((u32)r4 + (s32)(10696)) = 0u;
    r14 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r4 + (s32)(10688)) = r14;
    r5 = (u32)((s32)0u + (11100));
    *(volatile u32*)((u32)r4 + (s32)(32)) = r14;
    r6 = 0u;
    *(volatile u32*)((u32)r4 + (s32)(48)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(52)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(10692)) = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001391c8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00138140(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r4 = (u32)((s32)0u + (13));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__hideGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (13));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__leaveGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r13 = (u32)(0x0034u << 16);
    r15 = *(volatile u32*)((u32)r13 + (s32)(32100));
    r12 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r15 + (s32)(52)) = 0u;
    *(volatile u32*)((u32)r15 + (s32)(32)) = r12;
    *(volatile u32*)((u32)r15 + (s32)(48)) = 0u;
    r14 = *(volatile u32*)((u32)r13 + (s32)(32100));
    *(volatile u32*)((u32)r14 + (s32)(10688)) = r12;
    *(volatile u32*)((u32)r14 + (s32)(10696)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(10692)) = 0u;
    return r2;
}

void duplicate_unplaced_00138480(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x0034u << 16);
    r15 = (u32)((s32)0u + (1));
    r14 = *(volatile u32*)((u32)r13 + (s32)(32264));
    r15 = (u32)(r15 << r4);
    r14 = (u32)(r14 | r15);
    *(volatile u32*)((u32)r13 + (s32)(32264)) = r14;
}

void func_001384a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001384a0: definition moved into src/anon/unit_00138480.cpp

u32 duplicate_unplaced_001385c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0034u << 16);
    r5 = (u32)(0x0004u << 16);
    *(volatile u32*)((u32)r15 + (s32)(32264)) = 0u;
    r6 = (u32)(0x0014u << 16);
    r6 = (u32)((s32)r6 + (-31536));
    r4 = (u32)((s32)0u + (1));
    r5 = (u32)(r5 | 0xbaf0u);
    r7 = (u32)((s32)0u + (4096));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))FIELD__CreateThread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00138650(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r6;
    r6 = r7;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001391c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (32));
    r5 = r17;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE__InitLoadImage)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00138698(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)((s32)r4 + (32));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE__InitLoadImage)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001387f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r4;
    r17 = r7;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r16 + (s32)(392)) = r15;
    return r2;
}

u32 duplicate_unplaced_00138c10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(388)) = r5;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239c38)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u8*)((u32)r16 + (s32)(404)) = (u8)0u;
    return r2;
}

u32 duplicate_unplaced_001390c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__draw)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__SpriteMessage__drawMessage)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001394d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139768)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__DestroyTask)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__destroy)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void dk__Obj2D__selectManager(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00139dc0: definition moved into src/anon/unit_001393c8.cpp

void duplicate_unplaced_0013a200(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x0034u << 16);
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r13 + (s32)(32644));
    *(volatile u32*)((u32)r13 + (s32)(32644)) = 0u;
    *(volatile u32*)((u32)r15 + (s32)(32640)) = r14;
}

u32 duplicate_unplaced_0013b1a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (5302));
    r6 = (u32)((s32)0u + (1));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001391c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__COMMAND_DRAW__clearSlots)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013b260(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_command_draw_set_player_cmd)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__COMMAND_DRAW__create)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__COMMAND_DRAW__createBGSprite)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__COMMAND_DRAW__createObj)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013b320(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())dk__COMMAND_DRAW__off)();
    r15 = (u32)(0x0035u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-31584));
    *(volatile u8*)((u32)r14 + (s32)(680)) = (u8)0u;
    return r2;
}

u32 dk__COMMAND_DRAW__off(void);  // 0x0013b508: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__COMMAND_DRAW__leaveAll(void);  // 0x0013b538: definition moved into src/anon/unit_0013a8b8.cpp

u32 entry168_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0013b808: definition moved into src/anon/unit_0013a8b8.cpp

u32 duplicate_unplaced_0013d750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__COMMAND_DRAW__resetSpecialCommandImage)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-31584));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__COMMAND_DRAW__clearSlots)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(-31584));
    *(volatile u32*)((u32)r15 + (s32)(676)) = 0u;
    r2 = ((u32(*)())dk__COMMAND_DRAW__setBGskip)();
    r4 = r17;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK__kill)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013d798(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)(0x0001u << 16);
    r6 = (u32)(0x0014u << 16);
    r4 = (u32)((s32)0u + (1));
    r6 = (u32)((s32)r6 + (-10416));
    r5 = (u32)(r5 | 0x86a0u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102c18)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013dad0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())dk__GAUGE_DRAW__off)();
    r15 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-31236)) = (u8)0u;
    return r2;
}

u32 dk__GAUGE_DRAW__off(void);  // 0x0013db60: definition moved into src/anon/unit_0013a8b8.cpp

void dk__GAUGE__setFlag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = (u32)(r5 << 2);
    r15 = (u32)(r6 >> 5);
    r4 = (u32)(r4 + r5);
    r15 = (u32)(r15 << 2);
    r4 = (u32)((s32)r4 + (12));
    r6 = (u32)(r6 & 0x001fu);
    r4 = (u32)(r4 + r15);
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r6 & 31));
    r14 = (u32)(r14 | r15);
    *(volatile u32*)((u32)r4 + (s32)(0)) = r14;
}

void dk__GAUGE__resetFlag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0013dcb0: definition moved into src/anon/unit_0013a8b8.cpp

u32 gauge_global_check_flag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0013dd48: definition moved into src/anon/unit_0013a8b8.cpp

u32 duplicate_unplaced_0013dd78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r6 = r5;
    r4 = (u32)(0x0035u << 16);
    r5 = r15;
    r4 = (u32)((s32)r4 + (-31176));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE__resetFlag)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013dda0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = r4;
    r4 = (u32)&dk_gauge_work;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE__getObjAt)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013ddc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r6 = r5;
    r4 = (u32)(0x0035u << 16);
    r5 = r15;
    r4 = (u32)((s32)r4 + (-31176));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE__setObj)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013dde8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = r4;
    r4 = (u32)&dk_gauge_work;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE__clearObj)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 dk__Ft4Base__Ft4Base(u32 a0);  // 0x0013e8c0: definition moved into src/anon/unit_0013dfb8.cpp

u32 duplicate_unplaced_0013e900(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_fields_14b150)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(272)) = 0u;
    r15 = (u32)((s32)r15 + (-30992));
    *(volatile u32*)((u32)r16 + (s32)(276)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(280)) = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Ft4Base__createPacket)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void func_0013ee18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    *(volatile u64*)((u32)r4 + (s32)(128)) = (u64)r5;
}

void duplicate_unplaced_0013ee40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    *(volatile u64*)((u32)r4 + (s32)(208)) = (u64)r5;
    *(volatile u64*)((u32)r4 + (s32)(256)) = (u64)r8;
    *(volatile u64*)((u32)r4 + (s32)(224)) = (u64)r6;
    *(volatile u64*)((u32)r4 + (s32)(240)) = (u64)r7;
}

u32 duplicate_unplaced_0013ee58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Ft4Base__Ft4Base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_ft4_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0013ee88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Ft4Base__Ft4Base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_ft4_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0013efe8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0033u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-30976)) = (u8)0u;
    r6 = (u32)(0x0004u << 16);
    r4 = *(volatile u32*)((u32)r14 + (s32)(-18068));
    r7 = (u32)(0x0014u << 16);
    r7 = (u32)((s32)r7 + (-4208));
    r5 = 0u;
    r6 = (u32)(r6 | 0x93e0u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013f030(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())zero_global_byte)();
}

u32 duplicate_unplaced_0013f160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0013f030)();
    r2 = ((u32(*)())func_0013f048)();
    r2 = ((u32(*)())func_0014aba8)();
    r4 = r2;
    r5 = (u32)((s32)0u + (1));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Fade__fadeIn)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013f450(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (216));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014e098)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102448)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (216));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014e098)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102448)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())func_0013f048)();
}

u32 duplicate_unplaced_0013f498(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())dk__JumpEffect__outInit)();
    r2 = ((u32(*)())func_00102c80)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r6 = (u32)(0x0004u << 16);
    r7 = (u32)(0x0014u << 16);
    r7 = (u32)((s32)r7 + (-3032));
    r5 = 0u;
    r6 = (u32)(r6 | 0x93e0u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0013f4d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0013f030)();
    r2 = ((u32(*)())func_00102c80)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r6 = (u32)(0x0004u << 16);
    r7 = (u32)(0x0014u << 16);
    r7 = (u32)((s32)r7 + (-2992));
    r5 = (u32)((s32)0u + (1));
    r6 = (u32)(r6 | 0x93e0u);
    r8 = (u32)((s32)0u + (4096));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_0013fca8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0013fca8: definition moved into src/anon/unit_0013fca8.cpp

u32 duplicate_unplaced_00140ce8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())dk__EventCamera__resetEventInterpolation)();
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__pushCameraNumber)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)&dk_obj_camera_instance;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__ObjCamera__reset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())func_00102c80)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r7 = (u32)(0x0014u << 16);
    r5 = (u32)((s32)0u + (1));
    r7 = (u32)((s32)r7 + (3272));
    r6 = (u32)((s32)0u + (26000));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void func_00141c18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00141c18: definition moved into src/anon/unit_00141458.cpp

u32 duplicate_unplaced_00142900(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r6;
    r16 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))vtable_get12)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (16));
    r4 = r16;
    r6 = r17;
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))aabbox_dequantize)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00143228(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-30691)) = (u8)r14;
    return ((u32(*)())dk__Octree__hideSky)();
}

u32 duplicate_unplaced_00143248(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-30691)) = (u8)0u;
    return ((u32(*)())dk__Octree__showSky)();
}

void dk__Octree__setColor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001432f0: definition moved into src/anon/unit_00142c90.cpp

u32 duplicate_unplaced_00143448(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = (u32)(r4 & 0xffffu);
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-30716));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__OctCollFile__isExistPolygon)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001434d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r6 = r4;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-30716));
    r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__OctCollFile__getBoundingBox)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00143ec8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = (u32)(r4 & 0xffffu);
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-30716));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__OctCollFile__getPlane)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void dk_octdrawfile_push_draw_entry(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(*(volatile u16*)((u32)r4 + (s32)(21344)));
    *(volatile u16*)((u32)r5 + (s32)(284)) = (u16)r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(21344));
    r15 = (u32)(r14 << 3);
    r15 = (u32)(r15 + r4);
    r14 = (u32)((s32)r14 + (1));
    *(volatile u32*)((u32)r15 + (s32)(17248)) = r5;
    *(volatile u32*)((u32)r4 + (s32)(21344)) = r14;
    r13 = *(volatile u32*)((u32)r4 + (s32)(4));
    r15 = (u32)(*(volatile u16*)((u32)r5 + (s32)(280)));
    r14 = (u32)((s32)0u + (48));
    r13 = (u32)(r15 + r13);
    r14 = *(volatile u32*)((u32)r13 + (s32)(44));
    *(volatile u32*)((u32)r5 + (s32)(272)) = r14;
    *(volatile u32*)((u32)r13 + (s32)(44)) = r5;
}

u32 duplicate_unplaced_001471d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__OctDrawFile__drawRequestOneObject)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(8));
    r14 = (u32)((s32)0u + (-5));
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r16 + (s32)(8)) = r15;
    return r2;
}

u32 duplicate_unplaced_00147210(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__OctDrawFile__drawRequestOneObject)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(8));
    r15 = (u32)(r15 | 0x0004u);
    *(volatile u32*)((u32)r16 + (s32)(8)) = r15;
    return r2;
}

void duplicate_unplaced_00147c78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = (u32)(*(volatile u8*)((u32)r5 + (s32)(232)));
    r13 = (u32)(*(volatile u8*)((u32)r5 + (s32)(233)));
    r12 = (u32)(*(volatile u8*)((u32)r5 + (s32)(234)));
    r15 = (u32)(*(volatile u8*)((u32)r5 + (s32)(235)));
    *(volatile u8*)((u32)r5 + (s32)(12)) = (u8)r14;
    *(volatile u8*)((u32)r5 + (s32)(15)) = (u8)r15;
    *(volatile u8*)((u32)r5 + (s32)(13)) = (u8)r13;
    *(volatile u8*)((u32)r5 + (s32)(14)) = (u8)r12;
}

u32 dk__set_default_screen_offset(void);  // 0x00147ed0: definition moved into src/anon/unit_00147140.cpp

void dk__OctDrawFile__drawRequestOneObject(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00148a08: definition moved into src/anon/unit_00147140.cpp

u32 duplicate_unplaced_00149350(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)&area_current;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00149370)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00149370: moved to src/harata/libdk/mapfile.cpp

// 001493e8: moved to src/harata/libdk/mapfile.cpp

u32 duplicate_unplaced_00149428(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)((s32)0u + (1070));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170518)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00149bd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(32));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170950)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00149be8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = r4;
    r4 = (u32)&D_00348d68;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__MapFile__setMapFile)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00149c08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)(0x0035u << 16);
    r2 = ((u32(*)())dk__Field2DD__read)();
    r16 = (u32)((s32)r16 + (-29336));
    r2 = ((u32(*)())dk__Field2DD__readCommand)();
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__MapFile__setMapFile_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__MapFile__readRequest)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00149ca0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())func_0013dd28)();
}

u32 duplicate_unplaced_0014a138(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0033u << 16);
    r6 = (u32)(0x0004u << 16);
    r7 = (u32)(0x0015u << 16);
    r16 = r4;
    r7 = (u32)((s32)r7 + (-24416));
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18068));
    r5 = 0u;
    r6 = (u32)(r6 | 0x93e0u);
    r8 = (u32)((s32)0u + (4096));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)(r16 & 0x00ffu);
    *(volatile u8*)((u32)r2 + (s32)(4)) = (u8)r16;
    return r2;
}

u32 duplicate_unplaced_0014a188(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())dk__Field2DD__initField)();
    r5 = (u32)(0x0001u << 16);
    r6 = (u32)(0x0015u << 16);
    r6 = (u32)((s32)r6 + (-22480));
    r5 = (u32)(r5 | 0x24f8u);
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102c18)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u8*)((u32)r2 + (s32)(4)) = (u8)0u;
    r2 = ((u32(*)())dk__createFieldFadeTask)();
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Monochrome__setEffectCommonRead)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())worldmap__Manager__readPackEnable)();
}

u32 duplicate_unplaced_0014a470(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-28054)) = (u8)0u;
    r2 = ((u32(*)())zero_global_byte_b)();
    r15 = (u32)(0x0033u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18148));
    r6 = (u32)(0x0001u << 16);
    r7 = (u32)(0x0015u << 16);
    r5 = 0u;
    r7 = (u32)((s32)r7 + (-23792));
    r6 = (u32)(r6 | 0xc908u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014a768(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)(r4 & 0x00ffu);
    r4 = (u32)&dk_blur_ft4;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014b248)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_0014a788(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0014a788: moved to src/anon/unit_00149fa8.cpp

u32 duplicate_unplaced_0014a950(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))rect_ctor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_rect_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))clear_fields_244_260)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014aa58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r6 = (u32)(r6 & 0x00ffu);
    r15 = (u32)((s32)0u + (3));
    *(volatile u32*)((u32)r4 + (s32)(252)) = r15;
    *(volatile u8*)((u32)r4 + (s32)(244)) = (u8)r6;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Fade__fadeSetup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014aa80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14;
    r14 = (u32)((s32)0u + (1));
    r6 = (u32)(r6 & 0x00ffu);
    *(volatile u32*)((u32)r4 + (s32)(248)) = r14;
    *(volatile u8*)((u32)r4 + (s32)(244)) = (u8)r6;
    *(volatile u32*)((u32)r4 + (s32)(252)) = r14;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Fade__fadeSetup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014acf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())dk__allFadeEnable)();
    r4 = (u32)&dk_fade_all;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))clear_fields_244_260)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014ad20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())fade_reset_all_screen)();
    r15 = (u32)(0x0033u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18148));
    r6 = (u32)(0x0005u << 16);
    r7 = (u32)(0x0015u << 16);
    r5 = 0u;
    r7 = (u32)((s32)r7 + (-21480));
    r6 = (u32)(r6 | 0x0910u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 0014b150: moved to src/anon/unit_0014b150.cpp

void duplicate_unplaced_0014b220(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)(r5 & 0x00ffu);
    r6 = (u32)(r6 & 0x00ffu);
    r7 = (u32)(r7 & 0x00ffu);
    *(volatile u8*)((u32)r4 + (s32)(16)) = (u8)r5;
    r8 = (u32)(r8 & 0x00ffu);
    *(volatile u8*)((u32)r4 + (s32)(17)) = (u8)r6;
    *(volatile u8*)((u32)r4 + (s32)(19)) = (u8)r8;
    *(volatile u8*)((u32)r4 + (s32)(18)) = (u8)r7;
}

u32 duplicate_unplaced_0014b468(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r6 = (u32)(r6 & 0xffffu);
    r15 = (u32)(r5 & 0xffffu);
    r6 = (u32)(r6 << 4);
    r15 = (u32)(r15 << 4);
    r6 = (u32)((s32)r6 + (8));
    r15 = (u32)((s32)r15 + (8));
    r6 = r6;
    r6 = (u32)((u64)r6 << 16);
    r15 = r15;
    r15 = (u32)(r15 | r6);
    r5 = (u32)(0x0008u << 16);
    r5 = (u32)(r5 | 0x0008u);
    r6 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014b5e8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0014b5e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    *(volatile u64*)((u32)r4 + (s32)(208)) = (u64)r5;
    *(volatile u64*)((u32)r4 + (s32)(224)) = (u64)r6;
}

void duplicate_unplaced_0014b920(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)((s32)0u + (64));
    r14 = (u32)((s32)0u + (1));
    *(volatile u64*)((u32)r4 + (s32)(24)) = (u64)r15;
    r14 = (u32)((u64)r14 << 60);
    r14 = (u32)(r14 | 0x8001u);
    r15 = (u32)((s32)0u + (14));
    *(volatile u64*)((u32)r4 + (s32)(0)) = (u64)r14;
    *(volatile u64*)((u32)r4 + (s32)(8)) = (u64)r15;
    r14 = (u32)(0x0037u << 16);
    r15 = (u32)(*(volatile u64*)((u32)r14 + (s32)(-20272)));
    *(volatile u64*)((u32)r4 + (s32)(16)) = (u64)r15;
}

void duplicate_unplaced_0014bb00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)(r5 << 16);
    r6 = (u32)(r6 << 16);
    r5 = (u32)((s32)r5 >> 16);
    r6 = (u32)((s32)r6 >> 16);
    r7 = (u32)(r7 & 0xffffu);
    *(volatile u16*)((u32)r4 + (s32)(320)) = (u16)r5;
    r8 = (u32)(r8 & 0xffffu);
    *(volatile u16*)((u32)r4 + (s32)(322)) = (u16)r6;
    *(volatile u16*)((u32)r4 + (s32)(326)) = (u16)r8;
    *(volatile u16*)((u32)r4 + (s32)(324)) = (u16)r7;
}

void timer_clear_all(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0014c8e0: definition moved into src/anon/unit_0014c7f0.cpp

u32 duplicate_unplaced_0014c908(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())timer_clear_all)();
    r15 = (u32)(0x0033u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18148));
    r7 = (u32)(0x0015u << 16);
    r7 = (u32)((s32)r7 + (-14352));
    r5 = 0u;
    r6 = (u32)((s32)0u + (1));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0014c940(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)((s32)0u + (60));
    r14 = (u32)(0x0035u << 16);
    r13 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-25100)) = r4;
    *(volatile u8*)((u32)r15 + (s32)(-25088)) = (u8)r13;
    r14 = (u32)(0x0035u << 16);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-25096)) = r4;
    *(volatile u32*)((u32)r15 + (s32)(-25092)) = 0u;
}

void dk__Timer__setCountUp(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)((s32)0u + (60));
    r14 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r14 + (s32)(-25088)) = (u8)0u;
    r14 = (u32)(0x0035u << 16);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-25100)) = r4;
    *(volatile u32*)((u32)r15 + (s32)(-25092)) = 0u;
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-25096)) = 0u;
}

void func_0014c9b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    r13 = *(volatile u32*)((u32)r15 + (s32)(-25112));
    r12 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-25104)) = r13;
    *(volatile u32*)((u32)r15 + (s32)(-25092)) = r12;
}

void duplicate_unplaced_0014c9d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)(0x0035u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(-25108));
    r15 = (u32)(r15 | r4);
    *(volatile u32*)((u32)r14 + (s32)(-25108)) = r15;
}

void duplicate_unplaced_0014c9f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r4 = (u32)(~(0u | r4));
    r14 = *(volatile u32*)((u32)r15 + (s32)(-25108));
    r14 = (u32)(r14 & r4);
    *(volatile u32*)((u32)r15 + (s32)(-25108)) = r14;
}

u32 duplicate_unplaced_0014ca20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    r2 = *(volatile u32*)((u32)r15 + (s32)(-25096));
    *(volatile u32*)((u32)r14 + (s32)(-25092)) = 0u;
    return r2;
}

u32 duplicate_unplaced_0014cba0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(9284));
    return r2;
}

u32 duplicate_unplaced_0014cbc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(9288));
    return r2;
}

u32 duplicate_unplaced_0014cde0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r4 = (u32)&dk_vsync_game_speed_lerp;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_set_lerp_params)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0033u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18148));
    r6 = (u32)(0x000cu << 16);
    r7 = (u32)(0x0015u << 16);
    r5 = 0u;
    r7 = (u32)((s32)r7 + (-12904));
    r6 = (u32)(r6 | 0x3500u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014cf88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0014cf80)();
    r2 = ((u32(*)())qwbuf_sync_reset)();
    r2 = ((u32(*)())qwbuf_select_by_pause)();
    r2 = ((u32(*)())dk__Vsync__update_frame_time)();
    r2 = ((u32(*)())dbuf_get_instance)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dbuf_send_copy_packet)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014cfc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014ce20)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014ce30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())dk__Vsync__initGameSpeed)();
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-25084)) = 0u;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-25080)) = 0u;
    return r2;
}

// 0014d2e8: moved to src/anon/unit_0014d298.cpp

// 0014d308: moved to src/anon/unit_0014d298.cpp

u32 duplicate_unplaced_0014d8d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_003058a0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceGsSyncPath)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-24840));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceDmaSend)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014d910(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r5 = 0u;
    r16 = r4;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceGsSyncPath)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-24840));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceDmaSend)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014db78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r5 = (u32)(r5 & 0xffffu);
    r7 = (u32)(r7 & 0xffffu);
    r8 = (u32)(r8 & 0xffffu);
    r16 = r4;
    r17 = (u32)(r9 & 0xffffu);
    r18 = r10;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))vec3_set_shorts)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(464)) = r18;
    *(volatile u16*)((u32)r16 + (s32)(468)) = (u16)r17;
    return r2;
}

u32 duplicate_unplaced_0014dbc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))zero_fields_0_4_6_8)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u8*)((u32)r16 + (s32)(473)) = (u8)0u;
    *(volatile u32*)((u32)r16 + (s32)(464)) = 0u;
    *(volatile u16*)((u32)r16 + (s32)(468)) = (u16)0u;
    *(volatile u8*)((u32)r16 + (s32)(470)) = (u8)0u;
    *(volatile u8*)((u32)r16 + (s32)(471)) = (u8)0u;
    *(volatile u8*)((u32)r16 + (s32)(472)) = (u8)0u;
    return r2;
}

u32 duplicate_unplaced_0014dc08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))zero_fields_0_4_6_8)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u8*)((u32)r16 + (s32)(473)) = (u8)0u;
    *(volatile u32*)((u32)r16 + (s32)(464)) = 0u;
    *(volatile u16*)((u32)r16 + (s32)(468)) = (u16)0u;
    *(volatile u8*)((u32)r16 + (s32)(470)) = (u8)0u;
    *(volatile u8*)((u32)r16 + (s32)(471)) = (u8)0u;
    *(volatile u8*)((u32)r16 + (s32)(472)) = (u8)0u;
    return r2;
}

void duplicate_unplaced_0014dd60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)(r5 & 0x00ffu);
    r6 = (u32)(r6 & 0x00ffu);
    r7 = (u32)(r7 & 0x00ffu);
    *(volatile u8*)((u32)r4 + (s32)(470)) = (u8)r5;
    *(volatile u8*)((u32)r4 + (s32)(472)) = (u8)r7;
    *(volatile u8*)((u32)r4 + (s32)(471)) = (u8)r6;
}

// 0014e098: moved to src/anon/unit_0014d680.cpp

// 0014e0d8: moved to src/anon/unit_0014d680.cpp

// 0014e5f0: moved to src/harata/libdk/fpscamera.cpp

u32 duplicate_unplaced_0014ec20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00140df0)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))fpscamera_calc_look_angles)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014f4d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (7));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139858)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139858)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139858)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (10));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139858)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (7));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__resetPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__resetPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__resetPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (10));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__resetPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014f528(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (7));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__hideGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__hideGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__hideGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (10));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__hideGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (7));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__setPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__setPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__setPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (10));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__setPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0014f688(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = r4;
    r15 = (u32)(0x0035u << 16);
    r13 = r5;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-23512));
    r12 = r6;
    r11 = r7;
    r9 = r8;
    r5 = r14;
    r6 = r13;
    r7 = r12;
    r8 = r11;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00150dc0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void dk__INFO_BASE__destroy(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0014fdd0: definition moved into src/anon/unit_0014ecb8.cpp

u32 duplicate_unplaced_00150578(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (840));
    r16 = (u32)((s32)r16 + (1248));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00150610(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (1));
    r16 = r4;
    r4 = (u32)((s32)r4 + (840));
    r16 = (u32)((s32)r16 + (1248));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (7));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00151100(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = (u32)((s32)r4 + (928));
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023aa98)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = ((u32)0u < (u32)r16);
    r2 = (u32)(r2 ^ 0x0001u);
    if (r2 != 0u) r16 = 0u;
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_001514b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (496));
    r16 = (u32)((s32)r16 + (904));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001514e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (3));
    r16 = r4;
    r4 = (u32)((s32)r4 + (496));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (904));
    r5 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__TIMER__init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00151b40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (840));
    r16 = (u32)((s32)r16 + (2472));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001520c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r14 = r5;
    r5 = (u32)((s32)0u + (17));
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(2892));
    r15 = (u32)(r15 + r14);
    r4 = (u32)((s32)r4 + (48));
    *(volatile u32*)((u32)r16 + (s32)(2892)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GET_MUNNY__initNumber)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00152ab8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    *(volatile u32*)((u32)r4 + (s32)(440)) = r8;
    r15 = r4;
    *(volatile u32*)((u32)r4 + (s32)(448)) = r10;
    r8 = r11;
    *(volatile u32*)((u32)r4 + (s32)(444)) = r9;
    r5 = (u32)((s32)0u + (108));
    *(volatile u32*)((u32)r15 + (s32)(436)) = r6;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))levelup_info_create_message)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001535b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)((s32)0u + (24));
    r14 = (u32)(0x0035u << 16);
    r4 = (u32)((s32)r4 + (32));
    r15 = *(volatile u32*)((u32)r14 + (s32)(-22664));
    r5 = (u32)(r5 + r15);
    r8 = (u32)(*(volatile u8*)((u32)r5 + (s32)(23)));
    r15 = (u32)(*(volatile u8*)((u32)r5 + (s32)(20)));
    r6 = (u32)(*(volatile u8*)((u32)r5 + (s32)(21)));
    r7 = (u32)(*(volatile u8*)((u32)r5 + (s32)(22)));
    r5 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))rgba_to_vec4_normalized)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00153c60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001050c8)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))menu_set_allocator)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00154af0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r4 + (s32)(15584)) = (u8)r15;
    r4 = (u32)((s32)0u + (6));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__localShowGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__resetLocalPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00154b18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    *(volatile u8*)((u32)r4 + (s32)(15584)) = (u8)0u;
    r4 = (u32)((s32)0u + (6));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__localHideByOwner)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__setLocalPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00154b40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))gauge_draw_get_global_3485f8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r6 = r17;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE_ENEMY__setHP)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00155410(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(52));
    r16 = r4;
    r14 = *(volatile u32*)((u32)r15 + (s32)(1164));
    r13 = *(volatile u32*)((u32)r14 + (s32)(0));
    *(volatile u32*)((u32)r4 + (s32)(36)) = r13;
    *(volatile u32*)((u32)r4 + (s32)(40)) = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE_FRIEND__getBaseSqNum)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r2;
    r4 = (u32)((s32)r16 + (916));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(24));
    r16 = (u32)((s32)r16 + (64));
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00154408)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00155528(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001581f8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r17 = (u32)((s32)r16 + (916));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE_FRIEND__getBaseSqNum)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00155d58: moved to src/anon/unit_00153ea0.cpp
u32 table_word_indexed_by_3(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

u32 duplicate_unplaced_001565a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (1324));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139598)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00157068(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__GAUGE_PLAYER__getDriveLoopSqNum)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (11648));
    r5 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00156408)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00158450(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Config__isCameraVRev)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(r2 << 3);
    r15 = (u32)((s32)r15 + (-22160));
    r14 = (u32)(r14 + r15);
    r2 = (u32)(*(volatile u64*)((u32)r16 + (s32)(0)));
    r13 = (u32)(*(volatile u64*)((u32)r14 + (s32)(0)));
    r2 = (u32)(r2 & r13);
    r2 = ((u32)0u < (u32)r2);
    r2 = (u32)((u64)r2 << 32);
    r2 = (u32)((s64)(u64)r2 >> 32);
    return r2;
}

u32 duplicate_unplaced_001584f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Config__isCameraHRev)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(r2 << 3);
    r15 = (u32)((s32)r15 + (-22160));
    r14 = (u32)(r14 + r15);
    r2 = (u32)(*(volatile u64*)((u32)r16 + (s32)(0)));
    r13 = (u32)(*(volatile u64*)((u32)r14 + (s32)(16)));
    r2 = (u32)(r2 & r13);
    r2 = ((u32)0u < (u32)r2);
    r2 = (u32)((u64)r2 << 32);
    r2 = (u32)((s64)(u64)r2 >> 32);
    return r2;
}

u32 duplicate_unplaced_001585a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)(*(volatile u64*)((u32)r4 + (s32)(0)));
    r14 = (u32)((s32)0u + (1));
    r14 = (u32)((u64)r14 << 32);
    r15 = (u32)(r15 & r14);
    r16 = (u32)((s32)0u + (1));
    if (r15 == 0u) r16 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00242b58)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = ((u32)r16 < 0x00000001u);
    if (r2 == 0u) r16 = r15;
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_001586b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00140df0)();
    r15 = (u32)((s32)0u + (8));
    *(volatile u32*)((u32)r2 + (s32)(64)) = r15;
    r4 = r2;
    r5 = (u32)((s32)0u + (3));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__ObjCamera__loadPreset)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00158a90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00140df0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (10));
    *(volatile u32*)((u32)r2 + (s32)(64)) = r15;
    r14 = (u32)(0x004fu << 16);
    *(volatile u32*)((u32)r14 + (s32)(13728)) = r16;
    return r2;
}

u32 duplicate_unplaced_00159700(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-22008)) = 0u;
    r2 = ((u32(*)())func_00140df0)();
    r15 = (u32)((s32)0u + (5));
    *(volatile u32*)((u32)r2 + (s32)(64)) = r15;
    return r2;
}

u32 duplicate_unplaced_00159be0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00140df0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00140f10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())func_00140df0)();
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00140dd0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK__kill)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0015a6c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r14 = (u32)(0x0035u << 16);
    r12 = (u32)((s32)r14 + (-21904));
    *(volatile u32*)((u32)r14 + (s32)(-21904)) = r13;
    r15 = *(volatile u32*)((u32)r4 + (s32)(4));
    *(volatile u32*)((u32)r12 + (s32)(4)) = r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(8));
    *(volatile u32*)((u32)r12 + (s32)(8)) = r14;
    r15 = *(volatile u32*)((u32)r4 + (s32)(12));
    r14 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r12 + (s32)(12)) = r15;
    r13 = *(volatile u32*)((u32)r4 + (s32)(16));
    r15 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-21952)) = (u8)r14;
    *(volatile u32*)((u32)r12 + (s32)(16)) = r13;
}

u32 duplicate_unplaced_0015a810(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_001050c8)();
    r15 = *(volatile u32*)((u32)r2 + (s32)(0));
    r4 = r2;
    r5 = (u32)((s32)0u + (2048));
    r2 = *(volatile u32*)((u32)r15 + (s32)(0));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-21872)) = r2;
    return r2;
}

u32 duplicate_unplaced_0015a8a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (64));
    r4 = *(volatile u32*)((u32)r15 + (s32)(-21872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__collect_collisions18)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-21868)) = r2;
    return r2;
}

u32 duplicate_unplaced_0015b4c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r5 = r16;
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0015b780(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (15));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139858)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (15));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__resetPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0015b7a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (15));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__hideGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (15));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__setPauseGroup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0015b7c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    *(volatile u32*)((u32)r4 + (s32)(2928)) = r5;
    r15 = (u32)((s32)0u + (16));
    *(volatile u32*)((u32)r4 + (s32)(2932)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__RadarRect__createRect)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__RadarRect__updateRect)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0015cb18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x004fu << 16);
    r15 = (u32)(*(volatile u8*)((u32)r13 + (s32)(13992)));
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)r15;
    r13 = (u32)((s32)r13 + (13992));
    r15 = (u32)(*(volatile u8*)((u32)r13 + (s32)(1)));
    *(volatile u8*)((u32)r5 + (s32)(0)) = (u8)r15;
    r14 = (u32)(*(volatile u8*)((u32)r13 + (s32)(2)));
    *(volatile u8*)((u32)r6 + (s32)(0)) = (u8)r14;
    r15 = (u32)(*(volatile u8*)((u32)r13 + (s32)(3)));
    *(volatile u8*)((u32)r7 + (s32)(0)) = (u8)r15;
}

void mapcolor_get_current_rgba(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0015cb48: definition moved into src/anon/unit_0015cb18.cpp

void duplicate_unplaced_0015cb78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x004fu << 16);
    r5 = (u32)(r5 << 2);
    r15 = (u32)((s32)r15 + (14080));
    r5 = (u32)(r5 + r15);
    r15 = (u32)(*(volatile u8*)((u32)r5 + (s32)(4)));
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)r15;
    r14 = (u32)(*(volatile u8*)((u32)r5 + (s32)(5)));
    r4 = (u32)((s32)r4 + (1));
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)r14;
    r13 = (u32)(*(volatile u8*)((u32)r5 + (s32)(6)));
    r4 = (u32)((s32)r4 + (1));
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)r13;
    r15 = (u32)(*(volatile u8*)((u32)r5 + (s32)(7)));
    *(volatile u8*)((u32)r4 + (s32)(1)) = (u8)r15;
}

void duplicate_unplaced_0015cbb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)(0x004fu << 16);
    r4 = (u32)(r4 & 0x00ffu);
    r15 = (u32)((s32)r14 + (14080));
    *(volatile u8*)((u32)r14 + (s32)(14080)) = (u8)r4;
    r5 = (u32)(r5 & 0x00ffu);
    r6 = (u32)(r6 & 0x00ffu);
    r7 = (u32)(r7 & 0x00ffu);
    *(volatile u8*)((u32)r15 + (s32)(1)) = (u8)r5;
    *(volatile u8*)((u32)r15 + (s32)(3)) = (u8)r7;
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)r6;
}

void duplicate_unplaced_0015cc18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x004fu << 16);
    r4 = (u32)(r4 << 2);
    r15 = (u32)((s32)r15 + (14084));
    r5 = (u32)(r5 & 0x00ffu);
    r4 = (u32)(r4 + r15);
    r6 = (u32)(r6 & 0x00ffu);
    r7 = (u32)(r7 & 0x00ffu);
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)r5;
    r8 = (u32)(r8 & 0x00ffu);
    *(volatile u8*)((u32)r4 + (s32)(1)) = (u8)r6;
    *(volatile u8*)((u32)r4 + (s32)(3)) = (u8)r8;
    *(volatile u8*)((u32)r4 + (s32)(2)) = (u8)r7;
}

u32 duplicate_unplaced_00160ac0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x004fu << 16);
    r6 = r5;
    r7 = (u32)(0x0016u << 16);
    r16 = r4;
    r7 = (u32)((s32)r7 + (2528));
    r4 = *(volatile u32*)((u32)r15 + (s32)(15152));
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r16;
    r15 = (u32)(0x0016u << 16);
    r15 = (u32)((s32)r15 + (2704));
    *(volatile u32*)((u32)r2 + (s32)(48)) = r15;
    return r2;
}

u32 duplicate_unplaced_001614e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    *(volatile u32*)((u32)r4 + (s32)(68)) = r5;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(64)) = 0u;
    r4 = (u32)((s32)r4 + (84));
    *(volatile u32*)((u32)r16 + (s32)(72)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(76)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(80)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00144450)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))fmatrix_identity_thunk)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001617e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (216));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014e098)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK__kill)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001618b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = (u32)(0x0001u << 16);
    r6 = (u32)(0x001eu << 16);
    r4 = (u32)((s32)0u + (1));
    r6 = (u32)((s32)r6 + (-9608));
    r5 = (u32)(r5 | 0x6b48u);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102c18)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x001eu << 16);
    r15 = (u32)((s32)r15 + (-9424));
    *(volatile u32*)((u32)r2 + (s32)(48)) = r15;
    return r2;
}

u32 duplicate_unplaced_001619e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00102c80)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r5 = (u32)((s32)0u + (3));
    r6 = (u32)((s32)0u + (3));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__killTasks)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00161a40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())func_0014e0d8)();
}

void duplicate_unplaced_00161ee8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-14480)) = (u8)0u;
    *(volatile u8*)((u32)r14 + (s32)(-14479)) = (u8)0u;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-14476)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(-14472)) = 0u;
}

u32 duplicate_unplaced_00161f10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014e0d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK__kill)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001623b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00102c80)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r5 = (u32)((s32)0u + (5));
    r6 = (u32)((s32)0u + (5));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__killTasks)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001665d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r13 = (u32)((s32)r4 + (16));
    r15 = (u32)(*(volatile u16*)((u32)r13 + (s32)(20)));
    *(volatile u32*)((u32)r5 + (s32)(0)) = r15;
    r15 = (u32)(*(volatile u16*)((u32)r13 + (s32)(22)));
    *(volatile u32*)((u32)r6 + (s32)(0)) = r15;
    r14 = *(volatile u32*)((u32)r13 + (s32)(24));
    *(volatile u32*)((u32)r7 + (s32)(0)) = r14;
    r15 = *(volatile u32*)((u32)r13 + (s32)(32));
    *(volatile u32*)((u32)r8 + (s32)(0)) = r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(16));
    *(volatile u32*)((u32)r9 + (s32)(0)) = r14;
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    *(volatile u32*)((u32)r10 + (s32)(0)) = r15;
    r2 = *(volatile u32*)((u32)r13 + (s32)(40));
    return r2;
}

void vec3_set_shorts(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001666d0: definition moved into src/anon/unit_001664c0.cpp

void obj_store_masked(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001666f0: definition moved into src/anon/unit_001664c0.cpp

u32 duplicate_unplaced_001668f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))zero_fields_0_4_6_8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (1));
    *(volatile u16*)((u32)r16 + (s32)(10)) = (u16)0u;
    *(volatile u8*)((u32)r16 + (s32)(14)) = (u8)r15;
    *(volatile u16*)((u32)r16 + (s32)(12)) = (u16)0u;
    return r2;
}

u32 duplicate_unplaced_00166930(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))zero_fields_0_4_6_8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (1));
    *(volatile u16*)((u32)r16 + (s32)(10)) = (u16)0u;
    *(volatile u8*)((u32)r16 + (s32)(14)) = (u8)r15;
    *(volatile u16*)((u32)r16 + (s32)(12)) = (u16)0u;
    return r2;
}

void duplicate_unplaced_00166c80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r4 = (u32)(r4 << 16);
    r5 = (u32)(r5 << 16);
    r4 = (u32)((s32)r4 >> 16);
    r5 = (u32)((s32)r5 >> 16);
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    *(volatile u16*)((u32)r15 + (s32)(-14220)) = (u16)r4;
    *(volatile u16*)((u32)r14 + (s32)(-14218)) = (u16)r5;
}

u32 func_00166cc8(u32 a0);  // 0x00166cc8: definition moved into src/anon/unit_001664c0.cpp

void duplicate_unplaced_001671e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r15 = (u32)((s32)0u + (15000));
    r13 = ((s32)r4 < (15000));
    r12 = (u32)(0x004fu << 16);
    if (r13 != 0u) r4 = r15;
    r14 = (u32)((s32)r12 + (16960));
    r5 = (u32)(r5 & 0x00ffu);
    r15 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r14 + (s32)(1)) = (u8)r5;
    *(volatile u8*)((u32)r12 + (s32)(16960)) = (u8)r15;
    *(volatile u32*)((u32)r14 + (s32)(4)) = r4;
}

u32 duplicate_unplaced_00167b60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)&pad_ports;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_read_port)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (384));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_read_port)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

// 00167bf0: moved to src/anon/unit_00167358.cpp

u32 duplicate_unplaced_00167e28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r14 = (u32)((s32)0u + (-2));
    r5 = 0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(72));
    r16 = r4;
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r4 + (s32)(72)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PAD__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_remap_port)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u64*)((u32)r16 + (s32)(0)) = (u64)r2;
    return r2;
}

u32 duplicate_unplaced_00167e70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)&pad_ports_logical;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_update_logical)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (96));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_update_logical)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00167ea8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)&pad_ports_logical;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_lock)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (96));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_lock)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00167ee0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)&pad_ports_logical;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_unlock)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (96));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_unlock)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

// 00167f18: moved to src/anon/unit_00167358.cpp

u32 duplicate_unplaced_00167fc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r15 = (u32)(0x004fu << 16);
    r11 = (u32)(0x0035u << 16);
    r12 = *(volatile u32*)((u32)r15 + (s32)(21072));
    r13 = *(volatile u32*)((u32)r11 + (s32)(-10368));
    r15 = (u32)(0x004fu << 16);
    r14 = (u32)(r13 << 2);
    r15 = (u32)((s32)r15 + (21080));
    r14 = (u32)(r14 + r15);
    r13 = (u32)((s32)r13 + (1));
    *(volatile u32*)((u32)r14 + (s32)(0)) = r12;
    *(volatile u32*)((u32)r11 + (s32)(-10368)) = r13;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_set_button_map)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00168008(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r12 = (u32)(0x0035u << 16);
    r14 = *(volatile u32*)((u32)r12 + (s32)(-10368));
    r15 = (u32)&pad_button_map_stack;
    r14 = (u32)((s32)r14 + (-1));
    r13 = (u32)(r14 << 2);
    *(volatile u32*)((u32)r12 + (s32)(-10368)) = r14;
    r13 = (u32)(r13 + r15);
    r4 = *(volatile u32*)((u32)r13 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pad_set_button_map)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001682b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = ((u32(*)())idx_read_file)();
    r16 = r2;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_003058a0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

// 001682f0: moved to src/yasui/libys/file.cpp

u32 duplicate_unplaced_00169148(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170888)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())func_001badd8)();
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001afaf0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00169308(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())YS__MAGIC__ClearAll)();
    r2 = ((u32(*)())func_001ba740)();
    r2 = ((u32(*)())path_buffer_free_all)();
    r2 = ((u32(*)())func_001bb468)();
    r4 = (u32)((s32)0u + (2));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MESSAGE__Exit)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())func_001b83d0)();
    return ((u32(*)())func_00197be8)();
}

u32 duplicate_unplaced_0016a328(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (1952));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a9350)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_release_part_8b0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016b0a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0019c400)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (1360));
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_0016bd10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r17 = r4;
    r4 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))table_word_get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r16 = r2;
    r5 = r17;
    r15 = *(volatile u32*)((u32)r14 + (s32)(0));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(12)) = r16;
    return r2;
}

u32 func_0016bd60(u32 a0, u32 a1);  // 0x0016bd60: definition moved into src/anon/unit_00169f98.cpp

u32 duplicate_unplaced_0016c028(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c0cd8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)r16 + (1344));
    r16 = (u32)((s32)r16 + (112));
    if (r2 == 0u) r16 = r15;
    r2 = r16;
    return r2;
}

void duplicate_unplaced_0016c750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x004fu << 16);
    r15 = (u32)(0x004fu << 16);
    r14 = (u32)((s32)r13 + (25232));
    *(volatile u32*)((u32)r15 + (s32)(25224)) = r4;
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r13 + (s32)(25232)) = 0u;
}

// 0016c7d8: moved to src/anon/unit_0016c770.cpp

u32 duplicate_unplaced_0016cbc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r16 = r4;
    r17 = r6;
    r18 = r7;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016cb88)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r6 = r17;
    r7 = r18;
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__VM__call_pc)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016ded8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0019ec88)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016e0c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r7 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r15 + (s32)(4));
    r4 = (u32)&saveram_battle;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SAVERAM_BATTLE__set_partram)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016e130(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = (u32)&saveram_battle;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SAVERAM_BATTLE__get_formram)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001891b8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016e688(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PARTRAM__set_item_max)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016e718(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r6 = ((u32)0u < (u32)r6);
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00188b68)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 0016e800: moved to src/anon/unit_0016d2e0.cpp

u32 duplicate_unplaced_0016e8f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-9176));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__DATABUFF__Read)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))registry96_add)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016eb18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016e920)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016f6a0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016f470(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r6 = (u32)((s32)r4 + (8));
    r16 = r5;
    if (r5 == 0u) {
        r15 = (u32)(0x004fu << 16);
        r16 = (u32)((s32)r15 + (25520));
    }
    r5 = (u32)(0x0037u << 16);
    r4 = r16;
    r5 = (u32)((s32)r5 + (-15296));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

void duplicate_unplaced_0016f7b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x004fu << 16);
    r14 = (u32)(0x004fu << 16);
    *(volatile u32*)((u32)r15 + (s32)(25512)) = 0u;
    r13 = (u32)((s32)r15 + (25512));
    *(volatile u32*)((u32)r14 + (s32)(25504)) = 0u;
    *(volatile u32*)((u32)r13 + (s32)(4)) = 0u;
}

u32 duplicate_unplaced_0016fa58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(0x01c6u << 16);
    r6 = (u32)(0x0017u << 16);
    r4 = (u32)((s32)r4 + (-15264));
    r6 = (u32)((s32)r6 + (-1560));
    r5 = (u32)((s32)0u + (12288));
    r7 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worker_start)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0016fb00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r5 = r4;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-9064));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00170530(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r6;
    r6 = r7;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__CACHE_BUFF__ReadRequestSub)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u16*)((u32)r2 + (s32)(56)) = (u16)r16;
    r15 = (u32)((s32)0u + (-1));
    r14 = (u32)((s32)0u + (1));
    *(volatile u16*)((u32)r2 + (s32)(58)) = (u16)r15;
    *(volatile u8*)((u32)r2 + (s32)(0)) = (u8)r14;
    return r2;
}

void func_00170c00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00170c00: definition moved into src/anon/unit_0016e8f8.cpp

u32 duplicate_unplaced_00171348(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(68));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00171378(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(72));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001714d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c0cd8)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001715e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016a070)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_00171610(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016a020)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001717e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0019c4e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_00171810(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r13 = *(volatile u32*)((u32)r14 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(84));
    r4 = r14;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00171898(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00198828)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_00171c30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b9c28)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00171c48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b9c58)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00171e58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(32));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00171e88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = (u32)((s32)0u + (23));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00172008(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = 0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00177460)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001721d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r4 + (s32)(4));
    r5 = *(volatile u32*)((u32)r15 + (s32)(4));
    r4 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001723a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a0798)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001723d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__is_valid)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(0));
    r5 = 0u;
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_00172648(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00172648: definition moved into src/anon/unit_00171e58.cpp

u32 func_00172688(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00172688: definition moved into src/anon/unit_00171e58.cpp

u32 func_001726c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001726c8: definition moved into src/anon/unit_00171e58.cpp

u32 duplicate_unplaced_001729d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016c008)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_00172ae0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r7 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r7 = ((u32)0u < (u32)r7);
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = *(volatile u32*)((u32)r15 + (s32)(120));
    r6 = *(volatile u32*)((u32)r16 + (s32)(8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_00172ba8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = r4;
    r16 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__SearchByEntry)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(4)) = r2;
    return r2;
}

u32 duplicate_unplaced_00172bd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = r4;
    r16 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__SearchBySerial)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(4)) = r2;
    return r2;
}

u32 duplicate_unplaced_00172c08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = r4;
    r16 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__SearchByPart)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(4)) = r2;
    return r2;
}

u32 duplicate_unplaced_00172e48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__is_exist)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(0));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r13 = *(volatile u32*)((u32)r14 + (s32)(2760));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r13;
    return r2;
}

u32 duplicate_unplaced_00172f00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r8 = (u32)((s32)r4 + (16));
    r7 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = *(volatile u32*)((u32)r15 + (s32)(4));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r15 + (s32)(8));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ACT__TABLE__add)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00173270(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(32));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001732c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r7 = *(volatile u32*)((u32)r16 + (s32)(12));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__BG__GetCrossPos)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001741e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d14a0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(0));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__CHANGEFORM__Capture)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00174258(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00179dd0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00174400(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-5816));
    r4 = *(volatile u32*)((u32)r14 + (s32)(2876));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d6ab0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001744b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-5816));
    r5 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r14 + (s32)(2884));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER_COMMAND__mask_ab0_set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00174640(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r6 = 0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00190878)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00174688(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())func_001913b8)();
}

u32 duplicate_unplaced_00174858(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = (u32)((s32)0u + (1));
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r6 = *(volatile u32*)((u32)r16 + (s32)(12));
    r8 = *(volatile u32*)((u32)r16 + (s32)(16));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r9 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__PAX__start)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001748a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001bb4a0)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_00174ba8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00140df0)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00140f10)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00174bc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00140df0)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__ObjCamera__setHome)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00174d98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r4;
    r4 = (u32)((s32)0u + (1));
    r16 = (u32)(0x01c6u << 16);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__getCamera)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (-2944));
    r5 = r16;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Camera__getReference)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(0)) = r16;
    return r2;
}

u32 duplicate_unplaced_00175108(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SHEET__set_element_rate)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001751c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001762c0)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001751f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE_TR__Scatter)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00175328(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))prize_appear_scattered_n)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00175460(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r6 = (u32)((s32)0u + (-1));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023f070)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001754d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__TREASURE__TABLE__GetEvent)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a8418)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())YS__TREASURE__GetInfoNum)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001382b8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001762c0: moved to src/yasui/libys/party.cpp

u32 duplicate_unplaced_00176d68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016a070)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__VOICE__GetPartyNum)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r5 = r2;
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__STDOBJ___OVR_voice)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00176ec8: moved to src/yasui/libys/party.cpp

u32 duplicate_unplaced_00177460(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00177498)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(2796)) = r17;
    return r2;
}

u32 duplicate_unplaced_001775f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (2));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001940f0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001940f0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (22));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001940f0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00177638(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (2));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00194108)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00194108)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (22));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00194108)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001780d8: moved to src/yasui/libys/player.cpp

// 001781a8: moved to src/yasui/libys/player.cpp

u32 duplicate_unplaced_001781e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__ObjCamera__destroy)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__UNIT__SetPlayer)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(2876));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__INDICATION__end)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(2876)) = 0u;
    return r2;
}

u32 duplicate_unplaced_00179be8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)&ys_player_res;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__INDICATION__init_area)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00179e18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2876));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__INDICATION__release_lockon)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(2888)) = 0u;
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PARTY___OVR__dead)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00179f10: moved to src/yasui/libys/player.cpp

u32 duplicate_unplaced_00179f58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00179f10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER__attach)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00179f80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00179f10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(2876));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d6ab0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(1164));
    r4 = r16;
    r14 = *(volatile u32*)((u32)r16 + (s32)(0));
    r6 = 0u;
    r5 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = *(volatile u32*)((u32)r14 + (s32)(120));
    r7 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0017a1c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r14 = (u32)((s32)0u + (-3));
    r16 = r5;
    r15 = *(volatile u32*)((u32)r4 + (s32)(268));
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r4 + (s32)(268)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PARTY___OVR_exec_damage)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__notify_player)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0017a230(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2884));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER_COMMAND__close_submenu)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PARTY___OVR_menu_in)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0017a938(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = r5;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__prepare_jump_height)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (1));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0017c400(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = *(volatile u32*)((u32)r4 + (s32)(268));
    r15 = (u32)((s32)0u + (-2));
    r14 = (u32)((s32)0u + (-1));
    *(volatile u8*)((u32)r4 + (s32)(1300)) = (u8)r5;
    r13 = (u32)(r13 & r15);
    *(volatile u32*)((u32)r4 + (s32)(256)) = r14;
    r15 = (u32)((s32)0u + (5));
    *(volatile u32*)((u32)r4 + (s32)(268)) = r13;
    *(volatile u32*)((u32)r4 + (s32)(260)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(204)) = 0u;
}

u32 duplicate_unplaced_0017dc98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__FRIEND__exec_stun)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00175af8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0017dec0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x01c6u << 16);
    r14 = (u32)((s32)r15 + (1320));
    *(volatile u32*)((u32)r15 + (s32)(1320)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
    return ((u32(*)())func_001c9770)();
}

u32 duplicate_unplaced_0017eb68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))motion_release)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MOTION__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0017eb98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))motion_release)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MOTION__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0017ebc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))get_flag_bit0)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001805a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MOTION__id_to_num)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MOTION__start_id)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ys_motion_get_motion_data)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

void duplicate_unplaced_001805e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(36));
    r15 = (u32)((s32)0u + (-2));
    r13 = *(volatile u32*)((u32)r4 + (s32)(32));
    r14 = (u32)(r14 & r15);
    *(volatile u32*)((u32)r4 + (s32)(40)) = 0u;
    r15 = (u32)((s32)0u + (-3));
    r13 = (u32)(r13 & 0x7183u);
    r14 = (u32)(r14 & r15);
    *(volatile u32*)((u32)r4 + (s32)(32)) = r13;
    *(volatile u32*)((u32)r4 + (s32)(36)) = r14;
}

void duplicate_unplaced_001814b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)((s32)r4 >> 10);
    r15 = (u32)(0x0033u << 16);
    r4 = (u32)(r4 & 0x03ffu);
    r15 = (u32)((s32)r15 + (-10304));
    r14 = (u32)(r4 >> 5);
    r13 = (u32)(r13 << 5);
    r13 = (u32)(r13 + r15);
    r14 = (u32)(r14 << 2);
    r13 = (u32)(r13 + r14);
    r4 = (u32)(r4 & 0x001fu);
    r15 = (u32)((s32)0u + (1));
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = (u32)(r15 << (r4 & 31));
    r15 = (u32)(~(0u | r15));
    r14 = (u32)(r14 & r15);
    *(volatile u32*)((u32)r13 + (s32)(0)) = r14;
}

u32 duplicate_unplaced_00181a90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r4 = (u32)((s32)0u + (18504));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00181178)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (18505));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00181178)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)&save_data;
    r15 = (u32)((s32)0u + (18));
    r13 = (u32)((s32)0u + (99));
    *(volatile u8*)((u32)r14 + (s32)(13)) = (u8)r15;
    *(volatile u8*)((u32)r14 + (s32)(14)) = (u8)r13;
    *(volatile u8*)((u32)r14 + (s32)(12)) = (u8)r15;
    return r2;
}

// 00182780 YS::UNIT::operator new: moved to src/anon/unit_00182780.cpp

void duplicate_unplaced_00182838(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r4 + (s32)(0)) = r5;
    *(volatile u32*)((u32)r4 + (s32)(4)) = r15;
    r7 = (u32)(r7 & 0x00ffu);
    *(volatile u32*)((u32)r4 + (s32)(8)) = r6;
    if (r7 != 0u) {
        r15 = (u32)((s32)0u + (3));
        *(volatile u32*)((u32)r4 + (s32)(4)) = r15;
    }
}

u32 duplicate_unplaced_00182a78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pool_alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    r6 = r16;
    r4 = r2;
    r5 = 0u;
    r7 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__UNIT__UNIT)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00185a28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r14 = *(volatile u32*)((u32)r15 + (s32)(68));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7, r8, r9, r10, r11);
    r13 = *(volatile u32*)((u32)r16 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(40));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__destroy)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00185a68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r7 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2548));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(80));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00185a98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2548));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(76));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00186948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))btlobj_dir_opposes)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(28));
    r4 = r17;
    r6 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__BTLOBJ__tornado)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001883f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = (u32)(0x01c6u << 16);
    r12 = r5;
    r15 = (u32)((s32)r14 + (3016));
    r5 = (u32)((s32)0u + (3));
    r13 = *(volatile u32*)((u32)r4 + (s32)(136));
    r6 = r15;
    r7 = (u32)((s32)0u + (2));
    *(volatile u32*)((u32)r14 + (s32)(3016)) = r13;
    *(volatile u32*)((u32)r15 + (s32)(4)) = r12;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ACT__callback)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00188430(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r14 = (u32)(0x01c6u << 16);
    r15 = (u32)((s32)r14 + (3024));
    r12 = r6;
    r7 = (u32)((s32)0u + (3));
    r13 = *(volatile u32*)((u32)r4 + (s32)(136));
    r6 = r15;
    *(volatile u32*)((u32)r14 + (s32)(3024)) = r13;
    *(volatile u32*)((u32)r15 + (s32)(4)) = r5;
    *(volatile u32*)((u32)r15 + (s32)(8)) = r12;
    r5 = (u32)((s32)0u + (7));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ACT__callback)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void YS__PARTRAM__pop_weapon(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00188c10: definition moved into src/anon/unit_00188848.cpp

u32 duplicate_unplaced_00189028(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r6;
    r17 = r7;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SAVERAM_BATTLE__get_partram)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r6 = r17;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))u16pair_store)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 YS__ANMATR__each_range_event(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001892b8: definition moved into src/anon/unit_00188848.cpp

u32 YS__ANMATR__each_trigger_event(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00189d18: definition moved into src/anon/unit_00188848.cpp

void YS__NPC__set_option_flag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0018aca8: definition moved into src/yasui/libys/npc.cpp

u32 duplicate_unplaced_0018c8b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r13 = (u32)&D_01c60bf0;
    r15 = *(volatile u32*)((u32)r13 + (s32)(208));
    r15 = (u32)((s32)r15 + (-1));
    r14 = (u32)(r15 << 2);
    *(volatile u32*)((u32)r13 + (s32)(208)) = r15;
    r14 = (u32)(r14 + r13);
    r2 = *(volatile u32*)((u32)r14 + (s32)(192));
    r15 = (u32)((s32)0u + (48));
    r2 = (u32)(r2 + r13);
    *(volatile u32*)((u32)r2 + (s32)(24)) = 0u;
    return r2;
}

void duplicate_unplaced_0018ca10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r12 = (u32)(0x01c6u << 16);
    r13 = (u32)(0xaaaau << 16);
    r12 = (u32)((s32)r12 + (3056));
    r13 = (u32)(r13 | 0xaaabu);
    r4 = (u32)(r4 - r12);
    r15 = *(volatile u32*)((u32)r12 + (s32)(208));
    r4 = (u32)((s32)r4 >> 4);
    r14 = (u32)(r15 << 2);
    r15 = (u32)((s32)r15 + (1));
    r14 = (u32)(r14 + r12);
    *(volatile u32*)((u32)r12 + (s32)(208)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(192)) = r4;
}

u32 duplicate_unplaced_0018cae0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(32));
    r2 = (u32)(*(volatile u8*)((u32)r15 + (s32)(18)));
    r2 = (u32)(r2 >> 5);
    r2 = (u32)(r2 & 0x0001u);
    r2 = (u32)(r2 & 0x00ffu);
    return r2;
}

u32 duplicate_unplaced_0018f010(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(40));
    r2 = (u32)(*(volatile u8*)((u32)r15 + (s32)(4)));
    r2 = (u32)((s32)r2 + (-2));
    r2 = ((u32)r2 < 0x00000002u);
    r2 = (u32)(r2 & 0x00ffu);
    return r2;
}

u32 duplicate_unplaced_0018f218(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(104));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0018f770(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_MAGIC__set_pos)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0018f830(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a3a78)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(36)) = r2;
    return r2;
}

u32 duplicate_unplaced_0018f858(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4550)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_0018f8a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK__set_team)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0018fb70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_MAGIC__set_line)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0018fc20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK__SetHitmarkPos)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0018fd10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__TEAMWORK__Alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_0018fe48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r7 = 0u;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r6 = *(volatile u32*)((u32)r16 + (s32)(8));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__LIMIT__start_effect)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_0018fee8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r6 = *(volatile u32*)((u32)r16 + (s32)(12));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r7 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__LIMIT__start_effect)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

void duplicate_unplaced_00190128(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(12)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(8)) = 0u;
}

void duplicate_unplaced_00190840(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r12 = (u32)(0x01c6u << 16);
    r13 = (u32)(0xccccu << 16);
    r12 = (u32)((s32)r12 + (3408));
    r13 = (u32)(r13 | 0xcccdu);
    r4 = (u32)(r4 - r12);
    r15 = *(volatile u32*)((u32)r12 + (s32)(3072));
    r4 = (u32)((s32)r4 >> 2);
    r14 = (u32)(r15 << 2);
    r15 = (u32)((s32)r15 + (1));
    r14 = (u32)(r14 + r12);
    *(volatile u32*)((u32)r12 + (s32)(3072)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(2560)) = r4;
}

u32 func_00190878(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00190878: definition moved into src/anon/unit_001900d0.cpp

u32 target_record_set(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001908c0: definition moved into src/anon/unit_001900d0.cpp

u32 duplicate_unplaced_00190908(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r6 = *(volatile u32*)((u32)r5 + (s32)(12));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))target_record_set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 00192028: moved to src/yasui/libys/message.cpp

u32 duplicate_unplaced_00192260(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MESSAGE__GetFilename)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170518)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00192290(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MESSAGE__GetFilename)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r5 = (u32)((s32)0u + (-1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001708f8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MESSAGE__Set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00192498(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(r5 + r4);
    r4 = (u32)(r4 + r5);
    r15 = (u32)(*(volatile u8*)((u32)r14 + (s32)(1)));
    r2 = (u32)(*(volatile u8*)((u32)r4 + (s32)(0)));
    r15 = (u32)(r15 << 8);
    r2 = (u32)(r2 | r15);
    r2 = (u32)(r2 << 16);
    r2 = (u32)((s32)r2 >> 16);
    return r2;
}

// 00192c40: moved to src/yasui/libys/message.cpp

u32 duplicate_unplaced_00192c90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00192c40)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)(r16 + r2);
    *(volatile u8*)((u32)r16 + (s32)(0)) = (u8)0u;
    r2 = (u32)((s32)r2 + (1));
    return r2;
}

u32 duplicate_unplaced_001940f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(1648));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelObj__showPart)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00194108(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(1648));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelObj__hidePart)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_00194668(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(268));
    r15 = (u32)((s32)0u + (-65));
    r13 = *(volatile u32*)((u32)r4 + (s32)(1896));
    r14 = (u32)(r14 & r15);
    *(volatile u32*)((u32)r4 + (s32)(1936)) = 0u;
    r15 = (u32)((s32)0u + (-4097));
    *(volatile u32*)((u32)r4 + (s32)(268)) = r14;
    r13 = (u32)(r13 & r15);
    *(volatile u32*)((u32)r4 + (s32)(1896)) = r13;
}

u32 duplicate_unplaced_001946f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(1416));
    r13 = (u32)((s32)r4 + (1880));
    r15 = (u32)(0x2000u << 16);
    r14 = (u32)(r14 & r15);
    r4 = (u32)((s32)r4 + (2236));
    if (r14 == 0u) r4 = r13;
    r2 = r4;
    return r2;
}

u32 duplicate_unplaced_00194930(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r16 = (u32)(0x0033u << 16);
    r15 = (u32)((s32)r16 + (-17696));
    r5 = (u32)(*(volatile u8*)((u32)r16 + (s32)(-17696)));
    r4 = (u32)(*(volatile u8*)((u32)r15 + (s32)(1)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__AREAINFO__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r13 = (u32)(*(volatile u8*)((u32)r16 + (s32)(-17696)));
    r15 = (u32)&save_data;
    r13 = (u32)(r13 + r15);
    r14 = (u32)(*(volatile u8*)((u32)r13 + (s32)(9196)));
    r14 = (u32)(r14 << 2);
    r4 = (u32)(r2 + r14);
    r4 = (u32)((s32)r4 + (16));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ys_area_bgm_set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00195700(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2080));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))idset256_contains)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00195750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)&ys_unit_group_table;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))idset_group_init)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)&fieldobj_mark_history;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))idset_group_init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00195f88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2548));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc878)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ___OVR_leave)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00196170(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(816));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__DATABUFF__Read)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01c6u << 16);
    *(volatile u32*)((u32)r15 + (s32)(6912)) = r2;
    return r2;
}

u32 duplicate_unplaced_00196300(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(820));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__DATABUFF__Read)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01c6u << 16);
    *(volatile u32*)((u32)r15 + (s32)(6916)) = r2;
    return r2;
}

void duplicate_unplaced_001963c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(r4 >> 5);
    r15 = (u32)&D_0032da20;
    r13 = (u32)(r13 << 2);
    r13 = (u32)(r13 + r15);
    r4 = (u32)(r4 & 0x001fu);
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r14 = (u32)(r14 | r15);
    *(volatile u32*)((u32)r13 + (s32)(0)) = r14;
}

void worldpoint_clear_flag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001963f8: definition moved into src/anon/unit_00195d00.cpp

void save_data_set_area_pair(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00196670: definition moved into src/anon/unit_00195d00.cpp

void clear_table_entry_u16(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00196698: definition moved into src/anon/unit_00195d00.cpp

u32 duplicate_unplaced_00197738(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (2000));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__LeaveAll)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())func_00197c90)();
    r4 = (u32)((s32)0u + (11));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__RECOV__Exec)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00197760(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b9c28)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b9c28)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00197780(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b9c58)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b9c58)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001979d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = r4;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(892));
    r4 = (u32)((s32)r4 + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__JUMPER__get_jump_area)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 YS__EVENT__StartLayerOnTask(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00197d18: definition moved into src/anon/unit_00195d00.cpp

// 00198828: moved to src/anon/unit_00197fe0.cpp

void duplicate_unplaced_00198e70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(s32)(*(volatile s16*)((u32)r4 + (s32)(46)));
    r5 = (u32)(r5 & 0x1fffu);
    r5 = (u32)(r5 << 2);
    r14 = r15;
    r15 = (u32)((s32)r15 + (1));
    r14 = (u32)(r14 << 1);
    *(volatile u16*)((u32)r4 + (s32)(46)) = (u16)r15;
    r4 = (u32)(r4 + r14);
    r15 = (u32)(*(volatile u16*)((u32)r4 + (s32)(32)));
    r15 = (u32)(r15 & 0x8000u);
    r15 = (u32)(r15 | r5);
    *(volatile u16*)((u32)r4 + (s32)(32)) = (u16)r15;
}

void duplicate_unplaced_00198ea8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(s32)(*(volatile s16*)((u32)r4 + (s32)(46)));
    r5 = (u32)(r5 & 0x1fffu);
    r5 = (u32)(r5 << 2);
    r14 = r15;
    r15 = (u32)((s32)r15 + (1));
    r14 = (u32)(r14 << 1);
    *(volatile u16*)((u32)r4 + (s32)(46)) = (u16)r15;
    r4 = (u32)(r4 + r14);
    r15 = (u32)(*(volatile u16*)((u32)r4 + (s32)(32)));
    r15 = (u32)(r15 & 0xfffcu);
    r15 = (u32)(r15 | 0x0001u);
    r15 = (u32)(r15 & 0x8001u);
    r15 = (u32)(r15 | r5);
    *(volatile u16*)((u32)r4 + (s32)(32)) = (u16)r15;
}

u32 YS__UNIT_GROUP__operator_new(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00199970: definition moved into src/anon/unit_00199688.cpp

u32 duplicate_unplaced_0019af98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(*(volatile u16*)((u32)r15 + (s32)(2)));
    r4 = *(volatile u32*)((u32)r15 + (s32)(28));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SIGNAL__Call)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(4));
    r15 = (u32)(r15 | 0x0001u);
    *(volatile u32*)((u32)r16 + (s32)(4)) = r15;
    return r2;
}

u32 duplicate_unplaced_0019b2d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())YS__UNIT_GROUP__Search)();
    r15 = *(volatile u32*)((u32)r2 + (s32)(4));
    r14 = (u32)((s32)0u + (-2));
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r15;
    return r2;
}

u32 duplicate_unplaced_0019c470(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0016a070)();
    r2 = (u32)(r2 ^ 0x0065u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_0019c8a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0016a070)();
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0019c898)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0019c8d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00190128)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(24)) = 0u;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(32)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(44)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0019ca20)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)(0x0035u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(1092));
    if (r15 == 0u) r15 = r16;
    *(volatile u32*)((u32)r14 + (s32)(1092)) = r15;
    return r2;
}

u32 duplicate_unplaced_0019c920(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00190128)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(24)) = 0u;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(32)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(44)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0019ca20)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)(0x0035u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(1092));
    if (r15 == 0u) r15 = r16;
    *(volatile u32*)((u32)r14 + (s32)(1092)) = r15;
    return r2;
}

u32 duplicate_unplaced_0019c970(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__LOCKON__release)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)(0x0035u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(1092));
    r16 = (u32)(r15 ^ r16);
    if (r16 == 0u) r15 = 0u;
    *(volatile u32*)((u32)r14 + (s32)(1092)) = r15;
    return r2;
}

u32 duplicate_unplaced_0019c9a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__LOCKON__release)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)(0x0035u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(1092));
    r16 = (u32)(r15 ^ r16);
    if (r16 == 0u) r15 = 0u;
    *(volatile u32*)((u32)r14 + (s32)(1092)) = r15;
    return r2;
}

u32 duplicate_unplaced_0019d720(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))recom_end_effect)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__RECOM__init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0019da20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r5;
    r16 = r4;
    *(volatile u16*)((u32)r16 + (s32)(4)) = (u16)0u;
    r4 = (u32)((s32)r4 + (4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001bc688)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (16));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00190128)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r16 + (s32)(80)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(36)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(60)) = 0u;
    return r2;
}

u32 duplicate_unplaced_0019ec20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)&ys_blur_work;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0019ec88)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__BLUR__stop)(r4, r5, r6, r7, r8, r9, r10, r11);
    r6 = (u32)(0x001au << 16);
    r4 = (u32)((s32)0u + (1));
    r5 = (u32)(0u | 0xa410u);
    r6 = (u32)((s32)r6 + (-5016));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102c18)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void func_0019ec88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0019ec88: definition moved into src/anon/unit_0019ea10.cpp

void set_bit_in_table(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0019ee80: definition moved into src/anon/unit_0019ee80.cpp

void func_0019ef70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r4 + (s32)(32)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(20)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(24)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(28)) = 0u;
}

void duplicate_unplaced_0019f490(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(r5 >> 5);
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << 2);
    r5 = (u32)(r5 & 0x001fu);
    r4 = (u32)(r4 + r15);
    r14 = (u32)(r14 << (r5 & 31));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = (u32)(r15 | r14);
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
}

void duplicate_unplaced_0019f4b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(r5 >> 5);
    r4 = (u32)((s32)r4 + (4));
    r15 = (u32)(r15 << 2);
    r5 = (u32)(r5 & 0x001fu);
    r4 = (u32)(r4 + r15);
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r5 & 31));
    r14 = (u32)(r14 | r15);
    *(volatile u32*)((u32)r4 + (s32)(0)) = r14;
}

u32 duplicate_unplaced_0019f528(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(r5 >> 5);
    r15 = (u32)((s32)0u + (1));
    r14 = (u32)(r14 << 2);
    r5 = (u32)(r5 & 0x001fu);
    r14 = (u32)(r14 + r4);
    r15 = (u32)(r15 << (r5 & 31));
    r2 = *(volatile u32*)((u32)r14 + (s32)(0));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 duplicate_unplaced_0019fd88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r13 = *(volatile u32*)((u32)r14 + (s32)(36));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r13)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001a04f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r15 + (s32)(4));
    r4 = ((u32)0u < (u32)r4);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION__WarningGauge)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001a0678(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r6 = *(volatile u32*)((u32)r16 + (s32)(8));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SCORE__update)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001a06e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))battle_report_counter_inc)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001a07b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r17 = r4;
    r16 = r6;
    r4 = (u32)((s32)0u + (5));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))table_word_get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r5 = r2;
    r6 = r16;
    r15 = *(volatile u32*)((u32)r14 + (s32)(28));
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r17;
    return r2;
}

u32 duplicate_unplaced_001a1018(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SHEET__alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    r17 = r2;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ENEMYPARAM__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r2;
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SHEET__set)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r17;
    return r2;
}

u32 duplicate_unplaced_001a1460(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SHEET__save)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SHEET__load)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_001a1c70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)(*(volatile u8*)((u32)r4 + (s32)(434)));
    r15 = (u32)((s32)0u + (100));
    *(volatile u8*)((u32)r4 + (s32)(432)) = (u8)r15;
    *(volatile u8*)((u32)r4 + (s32)(433)) = (u8)r14;
    *(volatile u32*)((u32)r4 + (s32)(440)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(436)) = 0u;
}

u32 count_div4_compare(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a2478: definition moved into src/anon/unit_0019fb70.cpp

u32 duplicate_unplaced_001a3868(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())YS__ITEM_TABLE__Get)();
    r4 = (u32)(*(volatile u16*)((u32)r2 + (s32)(16)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__COMMAND_ELEM__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001a3a50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (1000));
    r4 = *(volatile u32*)((u32)r15 + (s32)(1864));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170518)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001a3b08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = (u32)&D_01c6cae0;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__PAX__kill_all)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__PAX__ensure)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01c7u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-13572));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170950)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001a4db0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZEOBJ__PRIZEOBJ)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)&D_003507a0;
    r13 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r14;
    r15 = *(volatile u32*)((u32)r13 + (s32)(1936));
    if (r15 == 0u) r15 = r16;
    *(volatile u32*)((u32)r13 + (s32)(1936)) = r15;
    return r2;
}

u32 duplicate_unplaced_001a4df0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZEOBJ__PRIZEOBJ)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)&D_003507a0;
    r13 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r14;
    r15 = *(volatile u32*)((u32)r13 + (s32)(1936));
    if (r15 == 0u) r15 = r16;
    *(volatile u32*)((u32)r13 + (s32)(1936)) = r15;
    return r2;
}

u32 duplicate_unplaced_001a5380(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r17 = r4;
    r16 = r6;
    r4 = r6;
    r18 = r5;
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZEEFFECT__get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r5 = r18;
    r6 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__get_common)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001a53d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r17 = r4;
    r16 = r6;
    r4 = r6;
    r18 = r5;
    r6 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZEEFFECT__get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r5 = r18;
    r6 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__get_common)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001a5928(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = ((u32(*)())YS__PRIZEEFFECT__Init)();
    r4 = (u32)((s32)0u + (2560));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = r2;
    r4 = (u32)((s32)0u + (1475));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016e920)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__ctor)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001a6510: moved to src/yasui/libys/magic.cpp

// 001a6548: moved to src/yasui/libys/magic.cpp

u32 duplicate_unplaced_001a6c38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0016bff0)();
    r4 = (u32)(0x0035u << 16);
    r5 = r2;
    r4 = (u32)((s32)r4 + (-1416));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__HISTORY__set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001a6c60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0016bff0)();
    r4 = (u32)(0x0035u << 16);
    r5 = r2;
    r4 = (u32)((s32)r4 + (-1416));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))idset_group_contains)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001a6c90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(r4 >> 5);
    r15 = (u32)&menuflag_bits;
    r13 = (u32)(r13 << 2);
    r13 = (u32)(r13 + r15);
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r4 = (u32)(r4 & 0x001fu);
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r14 = (u32)(r14 | r15);
    *(volatile u32*)((u32)r13 + (s32)(0)) = r14;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__LINK_FLAG__Check)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001a6cd0: moved to src/anon/unit_001a6a10.cpp

// 001a6d08: moved to src/anon/unit_001a6a10.cpp

u32 duplicate_unplaced_001a74f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())YS__COMMAND_ELEM__Get)();
    r14 = (u32)(0x01c7u << 16);
    r5 = r2;
    r15 = *(volatile u32*)((u32)r14 + (s32)(-13448));
    *(volatile u32*)((u32)r15 + (s32)(2480)) = 0u;
    r4 = *(volatile u32*)((u32)r14 + (s32)(-13448));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__can_decide)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

// 001a8098: moved to src/anon/unit_001a8098.cpp

// 001a8418: moved to src/anon/unit_001a82f0.cpp

void duplicate_unplaced_001a8498(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x01c7u << 16);
    r14 = (u32)((s32)r15 + (-13408));
    *(volatile u32*)((u32)r15 + (s32)(-13408)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
}

u32 duplicate_unplaced_001a84b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r12 = (u32)(0x01c7u << 16);
    r2 = (u32)((s32)0u + (12));
    r12 = (u32)((s32)r12 + (-13408));
    r15 = *(volatile u32*)((u32)r12 + (s32)(4));
    r13 = (u32)((s32)r15 + (1));
    r14 = ((s32)r13 < (0));
    r15 = (u32)((s32)r15 + (8));
    r2 = (u32)(r2 + r12);
    if (r14 == 0u) r15 = r13;
    r2 = (u32)((s32)r2 + (8));
    r15 = (u32)((s32)r15 >> 3);
    r15 = (u32)(r15 << 3);
    r13 = (u32)(r13 - r15);
    *(volatile u32*)((u32)r12 + (s32)(4)) = r13;
    return r2;
}

u32 duplicate_unplaced_001a84f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)(0x01c7u << 16);
    r14 = (u32)((s32)r15 + (-13408));
    r13 = *(volatile u32*)((u32)r15 + (s32)(-13408));
    r2 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = (u32)(r2 ^ r13);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_001a8510(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r13 = (u32)(0x01c7u << 16);
    r12 = (u32)((s32)r13 + (-13408));
    r15 = *(volatile u32*)((u32)r13 + (s32)(-13408));
    r14 = *(volatile u32*)((u32)r12 + (s32)(4));
    r15 = (u32)(r15 - r14);
    r13 = (u32)((s32)r15 + (8));
    r14 = ((s32)r13 < (0));
    r15 = (u32)((s32)r15 + (15));
    if (r14 == 0u) r15 = r13;
    r2 = (u32)((s32)r15 >> 3);
    r14 = (u32)(r2 << 3);
    r2 = (u32)(r13 - r14);
    return r2;
}

u32 duplicate_unplaced_001a8548(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())YS__TREASURE__GetInfo)();
    r5 = *(volatile u32*)((u32)r2 + (s32)(8));
    r4 = *(volatile u32*)((u32)r2 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__TREASURE_INFO__openBoxInfo)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void sys_table_set_memt(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a8908: definition moved into src/anon/unit_001a8618.cpp

u32 duplicate_unplaced_001a8b38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))get_data_1c7cc10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)(r16 << 1);
    r16 = (u32)(r16 + r2);
    r2 = (u32)(*(volatile u16*)((u32)r16 + (s32)(16)));
    return r2;
}

void duplicate_unplaced_001a8bb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)((s32)0u + (18));
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)0u;
    *(volatile u8*)((u32)r4 + (s32)(3)) = (u8)r15;
    *(volatile u8*)((u32)r4 + (s32)(1)) = (u8)r15;
    *(volatile u8*)((u32)r4 + (s32)(2)) = (u8)r15;
}

u32 duplicate_unplaced_001a8bf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)(r4 + r5);
    r2 = (u32)(*(volatile u8*)((u32)r4 + (s32)(0)));
    r2 = (u32)(r2 & 0x001fu);
    r2 = (u32)(r2 & 0x00ffu);
    return r2;
}

void duplicate_unplaced_001a8ff8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = (u32)(r4 + r5);
    r4 = (u32)(r4 + r6);
    r14 = (u32)(*(volatile u8*)((u32)r5 + (s32)(0)));
    r15 = (u32)(*(volatile u8*)((u32)r4 + (s32)(0)));
    *(volatile u8*)((u32)r5 + (s32)(0)) = (u8)r15;
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)r14;
}

u32 duplicate_unplaced_001a90f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())YS__MEMBER__PartToMemberPart)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sysdata_get_u16_entry)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void save_set_world_bgm_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a9140: definition moved into src/anon/unit_001a9130.cpp

void func_001a9190(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a9190: definition moved into src/anon/unit_001a9130.cpp

u32 duplicate_unplaced_001a91c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(r4 >> 5);
    r15 = (u32)&saveflag_bits;
    r14 = (u32)(r14 << 2);
    r14 = (u32)(r14 + r15);
    r4 = (u32)(r4 & 0x001fu);
    r2 = *(volatile u32*)((u32)r14 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

void duplicate_unplaced_001a91f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r4 + (s32)(20)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(16)) = 0u;
}

u32 duplicate_unplaced_001a93b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a9350)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r17;
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJDATA___set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001aa6f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r13 = (u32)(*(volatile u8*)((u32)r4 + (s32)(63)));
    r15 = (u32)(r5 >> 24);
    r14 = (u32)&D_00ffffff;
    r5 = (u32)(r5 & r14);
    r14 = (u32)((s32)0u + (255));
    r15 = (u32)(r15 >> 7);
    r13 = ((u32)r15 < 0x00000100u);
    if (r13 == 0u) r15 = r14;
    r15 = (u32)(r15 << 24);
    r5 = (u32)(r5 | r15);
    r2 = r5;
    return r2;
}

u32 duplicate_unplaced_001aa940(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r14 = r6;
    r15 = r4;
    r13 = r7;
    r9 = r8;
    r15 = (u32)((s32)r15 + (64));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = r5;
    r7 = r14;
    r5 = r15;
    r8 = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))font_put_cell24)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001aadb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = r4;
    r16 = (u32)&D_01c6cd20;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE__InitLoadImage)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001abb28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    r17 = (u32)((s32)r4 + (20));
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239700)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())YS__FONT__GetSequence)();
    r16 = r2;
    r2 = ((u32(*)())func_001ab800)();
    r4 = r17;
    r5 = r16;
    r6 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001abba8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r16 = (u32)((s32)r4 + (20));
    r17 = r4;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__Control)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r17 + (s32)(16));
    r4 = r16;
    r15 = *(volatile u32*)((u32)r17 + (s32)(12));
    *(volatile u32*)((u32)r16 + (s32)(332)) = r14;
    *(volatile u32*)((u32)r16 + (s32)(328)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__Draw)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001abfd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)0u;
    r17 = (u32)((s32)r4 + (4));
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239700)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())YS__FONT__GetSequence)();
    r16 = r2;
    r2 = ((u32(*)())func_001ab800)();
    r4 = r17;
    r5 = r16;
    r6 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ac028(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    *(volatile u8*)((u32)r4 + (s32)(0)) = (u8)0u;
    r17 = (u32)((s32)r4 + (4));
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239700)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())YS__FONT__GetSequence)();
    r16 = r2;
    r2 = ((u32(*)())func_001ab800)();
    r4 = r17;
    r5 = r16;
    r6 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ac208(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    r17 = (u32)((s32)r4 + (12));
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239700)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())YS__FONT__GetSequence)();
    r16 = r2;
    r2 = ((u32(*)())func_001ab800)();
    r4 = r17;
    r5 = r16;
    r6 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ac258(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    r17 = (u32)((s32)r4 + (12));
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239700)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())YS__FONT__GetSequence)();
    r16 = r2;
    r2 = ((u32(*)())func_001ab800)();
    r4 = r17;
    r5 = r16;
    r6 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ac660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_window_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r4 = (u32)(0x01c7u << 16);
    r5 = r16;
    r4 = (u32)((s32)r4 + (-12592));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))list_unlink_off124)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ac700(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)((s32)0u + (4));
    r14 = r4;
    *(volatile u32*)((u32)r4 + (s32)(112)) = r15;
    r5 = *(volatile u32*)((u32)r14 + (s32)(128));
    r4 = (u32)((s32)0u + (34));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SIGNAL__Call)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_001ac778(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x01c7u << 16);
    r14 = (u32)((s32)r15 + (-12592));
    *(volatile u32*)((u32)r15 + (s32)(-12592)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
}

u32 duplicate_unplaced_001ad3e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r9 = (u32)((s32)0u + (432));
    r16 = r4;
    r7 = *(volatile u32*)((u32)r4 + (s32)(92));
    r16 = (u32)((s32)r16 + (2924));
    r8 = *(volatile u32*)((u32)r4 + (s32)(96));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r7 = (u32)(r7 >> 1);
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r8 = (u32)(r8 >> 1);
    r7 = (u32)(r5 + r7);
    r8 = (u32)(r6 + r8);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__WINDOW_BASE___draw)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ys_window_tutorial_part_draw)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ad5a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__WINDOW_TUTORIAL__ctor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)((s32)r15 + (2672));
    r4 = (u32)((s32)0u + (12));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r15 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(2646)) = (u8)r14;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SELECTOR__SetPauseMode)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (8));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014c9d8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ad5f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__WINDOW_TUTORIAL__ctor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)((s32)r15 + (2672));
    r4 = (u32)((s32)0u + (12));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r15 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(2646)) = (u8)r14;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SELECTOR__SetPauseMode)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (8));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014c9d8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001adb80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = r5;
    r16 = r5;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a1a50)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r16;
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SHEET___add_hp)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001adbc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&save_data;
    r5 = (u32)((s32)0u + (-1));
    *(volatile u8*)((u32)r15 + (s32)(13605)) = (u8)0u;
    r4 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r15 + (s32)(13604)) = (u8)0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a15d0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = r2;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SHEET__max_drive)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SHEET__Free)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ae650(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())sceCdBreak)();
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceCdSync)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceCdDiskReady)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_001aeae0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(3272)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(3280)) = 0u;
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(3276)) = 0u;
}

u32 duplicate_unplaced_001af328(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (80));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    r6 = (u32)((s32)0u + (2));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__GAMEOVER__GAMEOVER)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001af360(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (80));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    r6 = (u32)((s32)0u + (3));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__GAMEOVER__GAMEOVER)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001af778(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (-1));
    r16 = r4;
    r4 = *(volatile u32*)((u32)r15 + (s32)(3564));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001708f8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(48));
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(4)) = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__GAMEOVER__get_motion)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(52)) = r2;
    return r2;
}

u32 duplicate_unplaced_001b01d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_voice_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__VOICE__stop)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001b13d8: moved to src/yasui/libys/databuff.cpp

u32 duplicate_unplaced_001b1bb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    *(volatile u8*)((u32)r4 + (s32)(20)) = (u8)r5;
    r15 = (u32)((s32)r4 + (20));
    *(volatile u8*)((u32)r15 + (s32)(3)) = (u8)r8;
    *(volatile u8*)((u32)r15 + (s32)(1)) = (u8)r6;
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)r7;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__LIGHT__fadein)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001b2050: moved to src/anon/unit_001b1d20.cpp

// 001b20a0: moved to src/anon/unit_001b1d20.cpp

u32 duplicate_unplaced_001b2488(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(20));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = (u32)&ys_path_buffer_list;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))list_unlink_off24)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b27c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = r5;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__prepare_jump_height)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (20));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b2c18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = r5;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__prepare_jump_height)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (20));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b2f10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)((s32)0u + (1));
    r14 = (u32)(0x01d5u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-29552)) = r15;
    r2 = ((u32(*)())func_001050c8)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__ObjOcc__init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_001b3b70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001b3b70: definition moved into src/anon/unit_001b2780.cpp

u32 duplicate_unplaced_001b3bb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__BTLOBJ__ctor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(1420));
    r15 = (u32)&ys_pierrot_vtable;
    *(volatile u32*)((u32)r16 + (s32)(2788)) = 0u;
    r14 = (u32)(r14 | 0x0002u);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(1420)) = r14;
    *(volatile u32*)((u32)r16 + (s32)(2796)) = 0u;
    return r2;
}

u32 duplicate_unplaced_001b4300(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d5u << 16);
    r6 = (u32)(0x001bu << 16);
    *(volatile u32*)((u32)r15 + (s32)(-29520)) = 0u;
    r6 = (u32)((s32)r6 + (17216));
    r4 = (u32)((s32)0u + (1));
    r5 = (u32)((s32)0u + (20600));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102c18)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x001bu << 16);
    r15 = (u32)((s32)r15 + (17376));
    *(volatile u32*)((u32)r2 + (s32)(48)) = r15;
    return r2;
}

u32 duplicate_unplaced_001b5858(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d3f80)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001b58b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x01d5u << 16);
    r13 = r4;
    r14 = *(volatile u32*)((u32)r15 + (s32)(-29520));
    r7 = r5;
    r8 = r6;
    r4 = *(volatile u32*)((u32)r14 + (s32)(52));
    r6 = r13;
    r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_list_insert)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b5c78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = (u32)((s32)r4 + (104));
    r4 = r16;
    r17 = *(volatile u32*)((u32)r16 + (s32)(44));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__COMBOCOUNTER__reset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d20a8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r17;
    return r2;
}

u32 duplicate_unplaced_001b5cb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))is_halfword42_zero)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001b6c60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2488));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__VOICE__stop)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0033u << 16);
    r4 = (u32)((s32)0u + (32));
    *(volatile u8*)((u32)r15 + (s32)(-4012)) = (u8)0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    r6 = 0u;
    r7 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__CHANGEFORM__begin)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b7428(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a3a78)(r4, r5, r6, r7, r8, r9, r10, r11);
    r9 = r16;
    r4 = r2;
    r5 = (u32)((s32)0u + (15));
    r6 = (u32)((s32)0u + (1));
    r7 = (u32)((s32)0u + (1));
    r8 = (u32)((s32)0u + (10005));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__PAX__start)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b7468(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a3a78)(r4, r5, r6, r7, r8, r9, r10, r11);
    r9 = r16;
    r4 = r2;
    r5 = (u32)((s32)0u + (16));
    r6 = (u32)((s32)0u + (1));
    r7 = (u32)((s32)0u + (1));
    r8 = (u32)((s32)0u + (10005));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__PAX__start)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b74c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r14 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(8));
    r16 = (u32)(r15 << 2);
    r4 = r5;
    r15 = (u32)((s32)r15 + (1));
    r16 = (u32)(r16 + r14);
    *(volatile u32*)((u32)r14 + (s32)(8)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MESSAGE__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_001b7768(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b77a8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(0));
    r6 = r17;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__LEVELUP_INFO__openSummon)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b7ff8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(r5 << 4);
    r5 = (u32)(r2 + r5);
    *(volatile u32*)((u32)r4 + (s32)(8)) = r5;
    return r2;
}

u32 duplicate_unplaced_001b81e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())qwbuf_sync_reset)();
    r15 = (u32)(0x0035u << 16);
    r2 = *(volatile u32*)((u32)r15 + (s32)(4536));
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0035u << 16);
    *(volatile u8*)((u32)r15 + (s32)(4545)) = (u8)r14;
    return r2;
}

void duplicate_unplaced_001b8228(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r13 = (u32)(0x003bu << 16);
    r15 = (u32)(0x0035u << 16);
    r13 = (u32)((s32)r13 + (-26128));
    r14 = (u32)(0x01d5u << 16);
    r12 = (u32)((s32)r13 + (16384));
    *(volatile u32*)((u32)r14 + (s32)(-29512)) = r13;
    *(volatile u32*)((u32)r15 + (s32)(4540)) = r12;
    r14 = (u32)(0x0035u << 16);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r14 + (s32)(4536)) = r13;
    *(volatile u8*)((u32)r15 + (s32)(4546)) = (u8)0u;
}

void duplicate_unplaced_001b8258(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r13 = (u32)(0x7000u << 16);
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    r13 = (u32)(r13 | 0x4000u);
    r12 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r14 + (s32)(4540)) = r13;
    *(volatile u8*)((u32)r15 + (s32)(4546)) = (u8)r12;
    r11 = (u32)(0x7000u << 16);
    r14 = (u32)(0x0035u << 16);
    r15 = (u32)(0x01d5u << 16);
    *(volatile u32*)((u32)r14 + (s32)(4536)) = r11;
    *(volatile u32*)((u32)r15 + (s32)(-29512)) = r11;
}

u32 duplicate_unplaced_001b82d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0033u << 16);
    r16 = r4;
    r4 = (u32)(*(volatile u8*)((u32)r15 + (s32)(-17696)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105ee8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r15 = (u32)(0x0035u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(4548));
    r6 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b83d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x01d5u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-29504));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170950)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b83f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x01d5u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-29500));
    r8 = (u32)((s32)r8 + (1032));
    r7 = (u32)((s32)0u + (8));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b8420(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())YS__LIBRETTO__init)();
    r14 = *(volatile u32*)((u32)r2 + (s32)(4));
    r15 = (u32)(0x01d5u << 16);
    r2 = *(volatile u32*)((u32)r15 + (s32)(-29500));
    r2 = (u32)(r2 + r14);
    return r2;
}

void duplicate_unplaced_001b86e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r12 = (u32)(0x01d5u << 16);
    r13 = (u32)(0xccccu << 16);
    r12 = (u32)((s32)r12 + (-29496));
    r13 = (u32)(r13 | 0xcccdu);
    r4 = (u32)(r4 - r12);
    r15 = *(volatile u32*)((u32)r12 + (s32)(192));
    r4 = (u32)((s32)r4 >> 2);
    r14 = (u32)(r15 << 2);
    r15 = (u32)((s32)r15 + (1));
    r14 = (u32)(r14 + r12);
    *(volatile u32*)((u32)r12 + (s32)(192)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(160)) = r4;
}

u32 duplicate_unplaced_001b8800(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d5u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-29296));
    r8 = (u32)((s32)r8 + (1096));
    r7 = (u32)((s32)0u + (16));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001b8958(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(r4 >> 5);
    r15 = (u32)&ys_worldflag_bits;
    r14 = (u32)(r14 << 2);
    r14 = (u32)(r14 + r15);
    r4 = (u32)(r4 & 0x001fu);
    r2 = *(volatile u32*)((u32)r14 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 duplicate_unplaced_001b90c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001a36e0)();
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ITEM_TABLE__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)(*(volatile u16*)((u32)r2 + (s32)(16)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__COMMAND_ELEM__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001b92d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())YS__EFFECT__Exec)();
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(4628));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__execAllTasks)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

void duplicate_unplaced_001b9c28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(r4 >> 5);
    r15 = (u32)&ys_control_off_bits;
    r13 = (u32)(r13 << 2);
    r13 = (u32)(r13 + r15);
    r4 = (u32)(r4 & 0x001fu);
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r14 = (u32)(r14 | r15);
    *(volatile u32*)((u32)r13 + (s32)(0)) = r14;
}

void func_001b9c58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001b9c58: definition moved into src/anon/unit_001b9880.cpp

u32 duplicate_unplaced_001ba310(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ITEM_EFFECT__end)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = (u32)&D_01d48de0;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_003204c8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001ba718: moved to src/yasui/libys/itemeffect.cpp

u32 duplicate_unplaced_001bb858(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION__PostEnd)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())func_001bb468)();
    r5 = r16;
    r4 = (u32)((s32)0u + (15));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SIGNAL__Call)(r4, r5, r6, r7, r8, r9, r10, r11);
}

extern "C" void func_001bc688(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2YS12COMMAND_SLOT5clearEv");

u32 func_001bd570(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001bd570: definition moved into src/anon/unit_001bc568.cpp

u32 duplicate_unplaced_001bd590(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r5 = (u32)((s32)0u + (3));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001bd570)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 duplicate_unplaced_001bd8c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r14 = *(volatile u32*)((u32)r4 + (s32)(2240));
    r16 = r4;
    r13 = *(volatile u32*)((u32)r14 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(108));
    r14 = (u32)((s32)0u + (12));
    r13 = (u32)(r13 + r15);
    r4 = (u32)(*(volatile u16*)((u32)r13 + (s32)(14)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__COMMAND_ELEM__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER_COMMAND__decide_command)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001bdc18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (2496));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SPECIAL_COMMAND__reset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER_COMMAND__close_all)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001bde58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001bc688)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (12));
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00190128)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001bdf38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001bd2d0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(2724));
    r4 = r16;
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER_COMMAND__open)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001be4b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14;
    r5 = (u32)((s32)0u + (6));
    r14 = *(volatile u32*)((u32)r4 + (s32)(2724));
    if (r14 != 0u) r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__FIELD_COMMAND__set_side)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (20));
    r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002ba2e8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001be900(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = (u32)((s32)r4 + (152));
    r16 = (u32)((s32)r16 + (2628));
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001bc778)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r5 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__COMMAND_MENU__make)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001befa8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001bdc18)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(2724));
    r4 = r16;
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER_COMMAND__open)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001befd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    *(volatile u32*)((u32)r4 + (s32)(2728)) = r5;
    *(volatile u32*)((u32)r4 + (s32)(2732)) = r6;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER_COMMAND__close_all)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (10));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER_COMMAND__open)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001bf0c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)((s32)r4 + (1428));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001bc778)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)&D_00351248;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__COMMAND_MENU__make)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001bf140(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = 0u;
    if (r5 != 0u) {
        r14 = *(volatile u32*)((u32)r4 + (s32)(2736));
        r15 = (u32)((s32)0u + (1));
        r15 = (u32)(r15 << (r5 & 31));
        r14 = (u32)(r14 & r15);
        r2 = ((u32)0u < (u32)r14);
    }
    return r2;
}

u32 duplicate_unplaced_001bfbd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (952));
    r5 = (u32)((s32)0u + (-1));
    r6 = (u32)((s32)0u + (30));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJENTRY__ReadRequest)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (953));
    r5 = (u32)((s32)0u + (-1));
    r6 = (u32)((s32)0u + (30));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJENTRY__ReadRequest)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (954));
    r5 = (u32)((s32)0u + (-1));
    r6 = (u32)((s32)0u + (30));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJENTRY__ReadRequest)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (955));
    r5 = (u32)((s32)0u + (-1));
    r6 = (u32)((s32)0u + (30));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJENTRY__ReadRequest)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001bfca0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0016a020)();
    r2 = (u32)(r2 ^ 0x0883u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

void YS__ATTACK_CHECK__FreeAttackId(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001c0058: definition moved into src/anon/unit_001bff88.cpp

u32 duplicate_unplaced_001c0268(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(28));
    r14 = (u32)((s32)0u + (1));
    r13 = (u32)(r15 >> 5);
    r13 = (u32)(r13 << 2);
    r15 = (u32)(r15 & 0x001fu);
    r4 = (u32)(r4 + r13);
    r14 = (u32)(r14 << (r15 & 31));
    r2 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = (u32)(r2 & r14);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

void duplicate_unplaced_001c0458(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(28));
    r4 = (u32)((s32)r4 + (4));
    r14 = (u32)((s32)0u + (1));
    r13 = (u32)(r15 >> 5);
    r15 = (u32)(r15 & 0x001fu);
    r13 = (u32)(r13 << 2);
    r14 = (u32)(r14 << (r15 & 31));
    r4 = (u32)(r4 + r13);
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r14 = (u32)(~(0u | r14));
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
}

u32 duplicate_unplaced_001c09c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(r4 >> 5);
    r15 = (u32)&ys_bonuslevel_flag_bits;
    r14 = (u32)(r14 << 2);
    r14 = (u32)(r14 + r15);
    r4 = (u32)(r4 & 0x001fu);
    r2 = *(volatile u32*)((u32)r14 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 duplicate_unplaced_001c0c38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d5u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-27808));
    r8 = (u32)((s32)r8 + (2184));
    r7 = (u32)((s32)0u + (32));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

// 001c0c80: moved to src/anon/unit_001c0638.cpp
u32 entry12_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

u32 duplicate_unplaced_001c0ca0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())entry12_by_index)();
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(4924)) = r2;
    return r2;
}

u32 duplicate_unplaced_001c1020(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c0cd8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r6 = (u32)(*(volatile u16*)((u32)r16 + (s32)(1396)));
    r4 = r16;
    r7 = (u32)(*(volatile u16*)((u32)r16 + (s32)(1398)));
    r5 = r17;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__attach)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001c10f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d5u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-27384));
    r8 = (u32)((s32)r8 + (2200));
    r7 = (u32)((s32)0u + (64));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001c11a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())request_pool_block64)();
    r14 = (u32)(*(volatile u8*)((u32)r2 + (s32)(36)));
    r15 = (u32)&ys_selector_entries;
    r14 = (u32)(r14 << 6);
    r14 = (u32)(r14 + r15);
    *(volatile u16*)((u32)r14 + (s32)(0)) = (u16)0u;
    return r2;
}

u32 duplicate_unplaced_001c13a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc920)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(48));
    r16 = (u32)((s32)r16 + (20));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SIZEBLOCK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001c13e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc920)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(48));
    r16 = (u32)((s32)r16 + (20));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SIZEBLOCK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001c1890(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(28));
    r5 = r16;
    r4 = (u32)((s32)r4 + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))list_unlink_off36)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    r5 = r16;
    r4 = (u32)((s32)r4 + (20));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))index_pool_free)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001c2578(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ___OVR_exec)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(2548));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MASSEFFECT__MANAGER__exec)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001c2c98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ENEMYBASE__ENEMYBASE_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r13 = *(volatile u32*)((u32)r16 + (s32)(1416));
    r15 = (u32)(0x0020u << 16);
    r14 = *(volatile u32*)((u32)r16 + (s32)(2748));
    r13 = (u32)(r13 | r15);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(1416)) = r13;
    r14 = (u32)(r14 | 0x0004u);
    r15 = (u32)((s32)r15 + (5224));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(2748)) = r14;
    return r2;
}

u32 duplicate_unplaced_001c2ce8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ENEMYBASE__ENEMYBASE_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r13 = *(volatile u32*)((u32)r16 + (s32)(1416));
    r15 = (u32)(0x0020u << 16);
    r14 = *(volatile u32*)((u32)r16 + (s32)(2748));
    r13 = (u32)(r13 | r15);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(1416)) = r13;
    r14 = (u32)(r14 | 0x0004u);
    r15 = (u32)((s32)r15 + (5224));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(2748)) = r14;
    return r2;
}

u32 duplicate_unplaced_001c2d48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x01d5u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-27304));
    r8 = (u32)((s32)r8 + (3080));
    r7 = (u32)((s32)0u + (8));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001c4120(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ZAKO__ZAKO_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(2748));
    r15 = (u32)&ys_largezako_vtable;
    r14 = (u32)(r14 | 0x0080u);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(2748)) = r14;
    return r2;
}

u32 duplicate_unplaced_001c4170(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    r2 = *(volatile u32*)((u32)r15 + (s32)(5636));
    r15 = *(volatile u32*)((u32)r14 + (s32)(5640));
    r2 = (u32)(r2 - r15);
    return r2;
}

void YS__DEADREQUEST__Clear(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001c42a0: definition moved into src/anon/unit_001c4120.cpp

void duplicate_unplaced_001c6748(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x001cu << 16);
    r14 = (u32)((s32)0u + (2));
    r15 = (u32)((s32)r15 + (25696));
    *(volatile u8*)((u32)r4 + (s32)(80)) = (u8)r14;
    *(volatile u32*)((u32)r4 + (s32)(84)) = r15;
}

void duplicate_unplaced_001c6c60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x001cu << 16);
    *(volatile u8*)((u32)r4 + (s32)(21)) = (u8)0u;
    r15 = (u32)((s32)r15 + (27176));
    *(volatile u32*)((u32)r4 + (s32)(84)) = r15;
}

u32 duplicate_unplaced_001c6ee8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ___OVR_exec)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(2548));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MASSEFFECT__MANAGER__exec_zsort)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001c7900: moved to src/anon/unit_001c7148.cpp (linked unit)

u32 duplicate_unplaced_001c7930(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())YS__PRIZEEFFECT__call_owner_slot22)();
    return r2;
}

u32 duplicate_unplaced_001c7bc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_mu_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(7576)) = r16;
    return r2;
}

u32 duplicate_unplaced_001c7c68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_mu_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(7576)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4e30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001c8710(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (3));
    r4 = (u32)((s32)r4 + (7872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c8d80)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (16));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014c9d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION__set_flags528)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = (u32)(0xfff7u << 16);
    r4 = (u32)((s32)0u + (2));
    r5 = (u32)(r5 | 0xffdcu);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__StopAllByType)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001c8750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (3));
    r4 = (u32)((s32)r4 + (7872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c8d98)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (16));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014c9f0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION__clear_flags528)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (2));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__StopEndAll)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_001c8a90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x01d5u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-26272)) = 0u;
    r14 = (u32)((s32)r15 + (-26272));
    r15 = (u32)(0x01d5u << 16);
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r15 + (s32)(-26264)) = 0u;
}

u32 duplicate_unplaced_001c8cd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0033u << 16);
    r4 = (u32)(*(volatile u8*)((u32)r15 + (s32)(-4009)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SUMMON__get_tink_msg)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 001c8d98 YS::MUTEX::unlock: moved to src/yasui/libys/mutex.cpp (linked unit).

void duplicate_unplaced_001c8de0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(7864)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(7872)) = 0u;
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r15 + (s32)(7880)) = 0u;
}

u32 duplicate_unplaced_001c90c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = r5;
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__prepare_jump_height)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (20));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001c9d88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001a8b68)();
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0017e668)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_001ca678(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_kind7_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(8040)) = r16;
    return r2;
}

u32 duplicate_unplaced_001ca718(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_kind7_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(8040)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4e30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ca950(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r9;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZEEFFECT__PRIZEEFFECT)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(84)) = r17;
    *(volatile u32*)((u32)r16 + (s32)(88)) = 0u;
    return r2;
}

u32 duplicate_unplaced_001ca988(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r9;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZEEFFECT__PRIZEEFFECT)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(84)) = r17;
    *(volatile u32*)((u32)r16 + (s32)(88)) = 0u;
    return r2;
}

u32 duplicate_unplaced_001cbb18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (1280));
    r7 = (u32)((s32)0u + (192));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_po_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(8164)) = r16;
    return r2;
}

u32 duplicate_unplaced_001cbb58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (1280));
    r7 = (u32)((s32)0u + (192));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_po_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(8164)) = r16;
    return r2;
}

u32 duplicate_unplaced_001cbbf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_po_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(8164)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4e30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001cc048(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_ca_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(8272)) = r16;
    return r2;
}

u32 duplicate_unplaced_001cc0e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_ca_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(8272)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4e30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ccdf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_tt_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(8384)) = r16;
    return r2;
}

u32 duplicate_unplaced_001cce38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_tt_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(8384)) = r16;
    return r2;
}

u32 duplicate_unplaced_001cced8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_tt_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(8384)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4e30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001ce458(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2548));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__CROWDOBJ__dec_child)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ___OVR_leave_req)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 YS__LIGHTCYCLE__LIGHTCYCLE_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001ce880: definition moved into src/anon/unit_001ce6e8.cpp

u32 YS__LIGHTCYCLE__LIGHTCYCLE(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001ce8b8: definition moved into src/anon/unit_001ce6e8.cpp

u32 duplicate_unplaced_001ce8f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)r4 + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Mg2DTron__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001ce910(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)r4 + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Mg2DTron__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001d0068(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = ((u32(*)())func_001d01e0)();
    r16 = r2;
    r4 = (u32)((s32)0u + (5000));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170320)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (5000));
    r6 = (u32)((s32)0u + (7));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJENTRY__ReadRequest)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d01e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())get_data_1c7cc10)();
    r2 = (u32)(*(volatile u16*)((u32)r2 + (s32)(36)));
    return r2;
}

u32 duplicate_unplaced_001d0200(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__STDOBJ__reset_special_command)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER___OVR_leave_req)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d07e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (2932));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d2710)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(2880));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__LOCKON__release)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(268));
    r14 = (u32)(0x0020u << 16);
    r15 = (u32)(r15 | r14);
    *(volatile u32*)((u32)r16 + (s32)(268)) = r15;
    return r2;
}

void duplicate_unplaced_001d1678(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r4 + (s32)(16)) = r5;
    *(volatile u32*)((u32)r4 + (s32)(12)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(40)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(24)) = 0u;
}

u32 func_001d19e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d19e8: definition moved into src/anon/unit_001d14e0.cpp

u32 duplicate_unplaced_001d1cd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION2D__init)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(48)) = 0u;
    return r2;
}

u32 duplicate_unplaced_001d2070(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_combocounter_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d2210)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_001d2110(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = *(volatile u32*)((u32)r4 + (s32)(24));
    r14 = ((s32)0u < (s32)r5);
    r15 = ((s32)r5 < (s32)r13);
    if (r14 == 0u) r5 = 0u;
    r15 = (u32)(r15 ^ 0x0000u);
    if (r15 == 0u) r5 = r13;
    *(volatile u32*)((u32)r4 + (s32)(44)) = r5;
}

u32 duplicate_unplaced_001d2180(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r5 = 0u;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_set_clamped_index)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(12));
    r14 = (u32)((s32)0u + (-9));
    *(volatile u32*)((u32)r16 + (s32)(60)) = 0u;
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r16 + (s32)(12)) = r15;
    return r2;
}

u32 duplicate_unplaced_001d22a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d6u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-17920));
    r8 = (u32)((s32)r8 + (5768));
    r7 = (u32)((s32)0u + (16));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001d23e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d6u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-17916));
    r8 = (u32)((s32)r8 + (5784));
    r7 = (u32)((s32)0u + (12));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001d2648(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    *(volatile u32*)((u32)r4 + (s32)(32)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(4)) = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__INTERVAL_INFO__push)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d2810(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (100));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_tr_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(9832)) = r16;
    return r2;
}

u32 duplicate_unplaced_001d2850(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (100));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_tr_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(9832)) = r16;
    return r2;
}

u32 duplicate_unplaced_001d28f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_tr_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(9832)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4e30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d30c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d6u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-17908));
    r8 = (u32)((s32)r8 + (5800));
    r7 = (u32)((s32)0u + (8));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001d3390(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r5 = 0u;
    r16 = r4;
    r4 = (u32)&D_01d5ba10;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))registry96_find_slot)(r4, r5, r6, r7, r8, r9, r10, r11);
    r17 = r2;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))registry96_on_add_nop)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(0)) = r16;
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_001d3498(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r2 = (u32)((s32)r4 + (8));
    r13 = (u32)((s32)r5 + (96));
    if (r5 != 0u) {
        r15 = *(volatile u32*)((u32)r4 + (s32)(4));
        r14 = (u32)((s32)0u + (96));
        r2 = 0u;
        r15 = (u32)(r4 + r15);
        r15 = (u32)((s32)r15 + (-88));
        r15 = (u32)(r5 ^ r15);
        if (r15 != 0u) r2 = r13;
    }
    return r2;
}

u32 duplicate_unplaced_001d3f98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0034u << 16);
    r7 = (u32)((s32)r4 + (4));
    r5 = (u32)(0x0037u << 16);
    r16 = (u32)(0x01d6u << 16);
    r6 = *(volatile u32*)((u32)r15 + (s32)(-13584));
    r16 = (u32)((s32)r16 + (-17872));
    r5 = (u32)((s32)r5 + (-7096));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_001d4528(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r5 = (u32)(*(volatile u8*)((u32)r4 + (s32)(1)));
    r4 = (u32)(*(volatile u16*)((u32)r4 + (s32)(42)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ITEM__GetNum)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((s32)0u < (s32)r2);
    return r2;
}

void YS__SPECIAL_COMMAND__set_entry_488(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d4bb8: definition moved into src/anon/unit_001d3c08.cpp

u32 duplicate_unplaced_001d4dc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14;
    r14 = (u32)((s32)0u + (9999));
    *(volatile u32*)((u32)r4 + (s32)(568)) = r5;
    *(volatile u32*)((u32)r4 + (s32)(24)) = r14;
    *(volatile u32*)((u32)r4 + (s32)(572)) = r6;
    *(volatile u32*)((u32)r4 + (s32)(576)) = r7;
    *(volatile u32*)((u32)r4 + (s32)(44)) = 0u;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r13 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r13)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 func_001d4e00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d4e00: definition moved into src/anon/unit_001d3c08.cpp

u32 duplicate_unplaced_001d4ef0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r4 = (u32)((s32)r4 + (56));
    r6 = (u32)(*(volatile u8*)((u32)r5 + (s32)(0)));
    r5 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))table_find_or_add)(r4, r5, r6, r7, r8, r9, r10, r11);
    r6 = (u32)(*(volatile u8*)((u32)r2 + (s32)(1)));
    r4 = r16;
    r15 = (u32)((s32)r6 + (1));
    *(volatile u8*)((u32)r2 + (s32)(1)) = (u8)r15;
    r5 = (u32)(*(volatile u16*)((u32)r17 + (s32)(66)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION_COUNT__add_decayed)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 YS__MISSION_COUNT__set_steps(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d4fa8: definition moved into src/anon/unit_001d4f40.cpp

u32 duplicate_unplaced_001d5030(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (2));
    *(volatile u32*)((u32)r15 + (s32)(10088)) = r4;
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(8));
    r15 = (u32)(0x01d6u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-17816)) = r14;
    return r2;
}

u32 duplicate_unplaced_001d5068(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d6u << 16);
    r8 = (u32)&D_00321790;
    r7 = (u32)((s32)0u + (2));
    r5 = *(volatile u32*)((u32)r15 + (s32)(-17816));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r6 = (u32)(*(volatile u8*)((u32)r2 + (s32)(1)));
    r4 = *(volatile u32*)((u32)r15 + (s32)(10088));
    r5 = (u32)((s32)0u + (47));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r2 + (s32)(8));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__VIBRATION__Create)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d5668(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(r4 >> 5);
    r15 = (u32)&ys_mission_flag_bits;
    r14 = (u32)(r14 << 2);
    r14 = (u32)(r14 + r15);
    r4 = (u32)(r4 & 0x001fu);
    r2 = *(volatile u32*)((u32)r14 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

void duplicate_unplaced_001d5698(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(r4 >> 5);
    r15 = (u32)&ys_mission_flag_bits;
    r13 = (u32)(r13 << 2);
    r13 = (u32)(r13 + r15);
    r4 = (u32)(r4 & 0x001fu);
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r14 = (u32)(r14 | r15);
    *(volatile u32*)((u32)r13 + (s32)(0)) = r14;
}

u32 duplicate_unplaced_001d5a20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())YS__EVENT_SKIP__ResetSkipFlag)();
}

u32 duplicate_unplaced_001d5b78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x01d6u << 16);
    r4 = (u32)(r4 << 4);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-17808));
    r4 = (u32)(r4 | r5);
    r8 = (u32)(0x0032u << 16);
    r7 = (u32)((s32)0u + (8));
    r6 = *(volatile u32*)((u32)r14 + (s32)(4));
    r8 = (u32)((s32)r8 + (6048));
    r14 = (u32)((s32)r14 + (8));
    r5 = r14;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001d6538(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__CROWD_EVENT__CROWD_EVENT_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01d6u << 16);
    r14 = (u32)(0x0035u << 16);
    r15 = (u32)((s32)r15 + (-17800));
    r14 = (u32)((s32)r14 + (10112));
    *(volatile u32*)((u32)r16 + (s32)(2552)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r14;
    return r2;
}

u32 YS__INDICATION__init_area(u32 a0);  // 0x001d68f8: definition moved into src/anon/unit_001d68e0.cpp

u32 YS__INDICATION__release_lockon(u32 a0);  // 0x001d6a80: definition moved into src/anon/unit_001d68e0.cpp

u32 duplicate_unplaced_001d7458(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_colosseum_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(10212)) = r16;
    return r2;
}

u32 duplicate_unplaced_001d74f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_colosseum_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(10212)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4e30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d7940(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001ba158)();
    *(volatile u32*)((u32)r2 + (s32)(24)) = 0u;
    r4 = (u32)((s32)0u + (12));
    *(volatile u32*)((u32)r2 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r2 + (s32)(12)) = 0u;
    *(volatile u32*)((u32)r2 + (s32)(20)) = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__RECOV__Exec)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d7980(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01d6u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-17764));
    r8 = (u32)((s32)r8 + (6328));
    r7 = (u32)((s32)0u + (4));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 YS__MISSION_WATCH__init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d7bd0: definition moved into src/anon/unit_001d7458.cpp

u32 duplicate_unplaced_001d7e00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (2));
    r16 = r4;
    r6 = r16;
    r4 = (u32)((s32)r4 + (2548));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__TARGET__search_by_kind)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__STDOBJ___OVR_initialize)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d7f10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(r4 << 2);
    r13 = *(volatile u32*)((u32)r15 + (s32)(10488));
    r2 = 0u;
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r4 = ((s32)r4 < (s32)r15);
    r14 = (u32)(r14 + r13);
    if (r4 != 0u) {
        r15 = *(volatile u32*)((u32)r14 + (s32)(8));
        r2 = ((u32)0u < (u32)r15);
    }
    return r2;
}

u32 YS__MISSION__start_timer(u32 a0, u32 a1);  // 0x001d8248: definition moved into src/anon/unit_001d7458.cpp

u32 mission_init_count_part(u32 a0, u32 a1);  // 0x001d8550: definition moved into src/anon/unit_001d7458.cpp

u32 YS__MISSION__start_watch(u32 a0, u32 a1);  // 0x001d93f0: definition moved into src/anon/unit_001d7458.cpp

u32 duplicate_unplaced_001d9d00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(10492));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__DATABUFF__Read)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01d6u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-17752)) = r2;
    return r2;
}

u32 duplicate_unplaced_001d9d28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)(*(volatile u8*)((u32)r4 + (s32)(1)));
    r4 = (u32)(*(volatile u8*)((u32)r4 + (s32)(0)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001d9e78)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001d9d48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r11 = (u32)(*(volatile u8*)((u32)r4 + (s32)(1)));
    r15 = (u32)(0x0033u << 16);
    r13 = (u32)(*(volatile u8*)((u32)r4 + (s32)(0)));
    r15 = (u32)((s32)r15 + (-8240));
    r12 = (u32)(r11 >> 5);
    r14 = (u32)((s32)0u + (1));
    r13 = (u32)(r13 << 3);
    r12 = (u32)(r12 << 2);
    r13 = (u32)(r13 + r15);
    r11 = (u32)(r11 & 0x001fu);
    r12 = (u32)(r12 + r13);
    r14 = (u32)(r14 << (r11 & 31));
    r2 = *(volatile u32*)((u32)r12 + (s32)(0));
    r2 = (u32)(r2 & r14);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

void func_001d9e78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d9e78: definition moved into src/anon/unit_001d9d00.cpp

u32 duplicate_unplaced_001d9eb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (10));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__STDOBJ__STDOBJ_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(2552)) = 0u;
    r15 = (u32)((s32)r15 + (10504));
    *(volatile u32*)((u32)r16 + (s32)(2548)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_001d9ef0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (10));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__STDOBJ__STDOBJ_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(2552)) = 0u;
    r15 = (u32)((s32)r15 + (10504));
    *(volatile u32*)((u32)r16 + (s32)(2548)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_001da1d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__PRIZE)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ys_prize_kind16_vtable;
    r14 = (u32)(0x0035u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(10592)) = r16;
    return r2;
}

u32 duplicate_unplaced_001da278(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_kind16_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(10592)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a4e30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001db7d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)&ys_sizeblock_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r13 = *(volatile u32*)((u32)r4 + (s32)(4));
    r5 = *(volatile u32*)((u32)r4 + (s32)(12));
    r15 = *(volatile u32*)((u32)r13 + (s32)(0));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r4 = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001db808(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r15 = (u32)&ys_sizeblock_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r13 = *(volatile u32*)((u32)r4 + (s32)(4));
    r5 = *(volatile u32*)((u32)r4 + (s32)(12));
    r15 = *(volatile u32*)((u32)r13 + (s32)(0));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r4 = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001db888(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(8));
    r14 = *(volatile u32*)((u32)r4 + (s32)(16));
    r15 = (u32)((s32)r15 + (-1));
    r13 = *(volatile u32*)((u32)r4 + (s32)(20));
    *(volatile u32*)((u32)r4 + (s32)(8)) = r15;
    r2 = *(volatile u32*)((u32)r4 + (s32)(12));
    r15 = (u32)(r15 << 2);
    r15 = (u32)(r15 + r14);
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r2 = (u32)(r2 + r13);
    return r2;
}

u32 duplicate_unplaced_001dc488(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = r4;
    r15 = (u32)(0x01d6u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-17664));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = *(volatile u32*)((u32)r15 + (s32)(0));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001dc4b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r5 = r4;
    r15 = (u32)(0x01d6u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-17664));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001dc5f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc9e0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppPartMngGetPos)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001dc620(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc9e0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppPartMngGetScl)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001dc648(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc9e0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppPartMngGetAng)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001dc670(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc9e0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppPartMngGetCol)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001dc7e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc9e0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001e2c78)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 func_001dc818(u32 a0);  // 0x001dc818: definition moved into src/anon/unit_001dbfd8.cpp

u32 func_001dc840(u32 a0);  // 0x001dc840: definition moved into src/anon/unit_001dbfd8.cpp

u32 duplicate_unplaced_001dc9f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001dc9e0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppPartMngIsWaiting)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 duplicate_unplaced_001dcd88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0035u << 16);
    r5 = (u32)(0x01d6u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(10988));
    r6 = (u32)(0x001eu << 16);
    r5 = (u32)((s32)r5 + (-17600));
    r6 = (u32)((s32)r6 + (-12952));
    r7 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__FILE__ReadBack)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001dd198(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(r4 & 0x00ffu);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ppp_set_pause)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001dd1c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(r4 & 0x00ffu);
    r5 = (u32)(r5 & 0x00ffu);
    r6 = (u32)(r6 & 0x00ffu);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppSetFogColor)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001dd1e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(r4 & 0x00ffu);
    r5 = (u32)(r5 & 0x00ffu);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppSetFogClamp)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001dd208(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(r4 & 0x00ffu);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppSetMonochrome)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001de7d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x01dau << 16);
    *(volatile u32*)((u32)r15 + (s32)(-7360)) = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__EFFECT__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01dau << 16);
    r14 = (u32)((s32)r15 + (-7352));
    *(volatile u32*)((u32)r15 + (s32)(-7352)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
    return ((u32(*)())ryj__PAX__TaskStart)();
}

u32 duplicate_unplaced_001de910(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__PAX__ExecTask)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01dau << 16);
    r14 = (u32)((s32)r15 + (-7352));
    *(volatile u32*)((u32)r15 + (s32)(-7352)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
    return ((u32(*)())ryj__EFFECT__release_all)();
}

u32 duplicate_unplaced_001de948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = r4;
    r15 = (u32)(0x01dau << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7360));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = *(volatile u32*)((u32)r15 + (s32)(0));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001de978(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r5 = r4;
    r15 = (u32)(0x01dau << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7360));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001e0128(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = r4;
    r15 = (u32)(0x01dau << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7360));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = *(volatile u32*)((u32)r15 + (s32)(0));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001e0158(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r5 = r4;
    r15 = (u32)(0x01dau << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7360));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001e0188(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = r4;
    r15 = (u32)(0x01dau << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7360));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = *(volatile u32*)((u32)r15 + (s32)(0));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001e01b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r5 = r4;
    r15 = (u32)(0x01dau << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7360));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001e0328(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(11092));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))store_global_object)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_001e0dc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r14 = (u32)(0x0035u << 16);
    r15 = *(volatile u32*)((u32)r4 + (s32)(32));
    r13 = *(volatile u32*)((u32)r14 + (s32)(11216));
    r15 = (u32)(r15 << 6);
    r14 = *(volatile u32*)((u32)r13 + (s32)(3524));
    r14 = (u32)(r14 + r15);
    *(volatile u32*)((u32)r14 + (s32)(60)) = 0u;
}

u32 duplicate_unplaced_001e0f90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))entry64_by_field32)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r5 = r2;
    r4 = *(volatile u32*)((u32)r15 + (s32)(11216));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj_xlaser_parts_add)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (5));
    *(volatile u32*)((u32)r16 + (s32)(40)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(36)) = r15;
    return r2;
}

u32 duplicate_unplaced_001e1ce0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__LAST_XEMNUS_LASER__setup)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(3532));
    r15 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r16 + (s32)(3520)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(3564)) = r14;
    *(volatile u32*)((u32)r16 + (s32)(3556)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(3560)) = 0u;
    return r2;
}

u32 duplicate_unplaced_001e2788(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14;
    *(volatile u32*)((u32)r4 + (s32)(3520)) = 0u;
    r14 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r4 + (s32)(3584)) = r14;
    *(volatile u32*)((u32)r4 + (s32)(3524)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(3532)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(3536)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(3556)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(3564)) = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__LAST_XEMNUS_LASER__init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001e27c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14;
    *(volatile u32*)((u32)r4 + (s32)(3520)) = 0u;
    r14 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r4 + (s32)(3584)) = r14;
    *(volatile u32*)((u32)r4 + (s32)(3524)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(3532)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(3536)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(3556)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(3564)) = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__LAST_XEMNUS_LASER__init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001e4f00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())ppp_counted_list_items)();
    r5 = (u32)((s32)0u + (1));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ppp_counted_list_skip)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dpd_set_monochrome_clut_data)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dpd_set_monochrome_rsd_data)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dpd_set_monochrome_model_data)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_001e5970(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)((s32)0u + (-1));
    *(volatile u8*)((u32)r4 + (s32)(18)) = (u8)0u;
    *(volatile u8*)((u32)r4 + (s32)(16)) = (u8)r15;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    *(volatile u64*)((u32)r4 + (s32)(8)) = (u64)0u;
    *(volatile u8*)((u32)r4 + (s32)(17)) = (u8)0u;
}

void duplicate_unplaced_001e5fd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x1000u << 16);
    r13 = (u32)(0x1000u << 16);
    r15 = (u32)(r15 | 0x0010u);
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r14 = (u32)(r14 | 0x0083u);
    *(volatile u32*)((u32)r15 + (s32)(0)) = r14;
    *(volatile u32*)((u32)r13 + (s32)(0)) = 0u;
}

u32 duplicate_unplaced_001e6250(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r2 = ((u32(*)())ppp_dec_all_timers)();
    r15 = (u32)(0x0035u << 16);
    r13 = (u32)((s32)r15 + (18064));
    *(volatile u32*)((u32)r15 + (s32)(18064)) = 0u;
    r14 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r13 + (s32)(4)) = r14;
    return r2;
}

u32 duplicate_unplaced_001e6648(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())ppp_vram_restore)();
    r2 = ((u32(*)())ppp_send_fogcol)();
    r2 = ((u32(*)())shape_init_giftag_templates)();
    r15 = (u32)(0x01dau << 16);
    r14 = (u32)(0x01dau << 16);
    *(volatile u32*)((u32)r15 + (s32)(-6476)) = 0u;
    *(volatile u8*)((u32)r14 + (s32)(-6480)) = (u8)0u;
    return r2;
}

u32 duplicate_unplaced_001e6c00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r6 = (u32)((s32)0u + (336));
    r5 = (u32)((s32)0u + (171));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))memset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01dau << 16);
    r5 = r16;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-6428));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))pppFree)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_001e7030(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(r4 & 0x00ffu);
    r5 = (u32)(r5 & 0x00ffu);
    r6 = (u32)(r6 & 0x00ffu);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ppp_fog_set_color)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_001e7650(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r6 = (u32)(r5 + r6);
    *(volatile u32*)((u32)r4 + (s32)(4)) = r5;
    r6 = (u32)((s32)r6 + (-16));
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(8)) = r6;
    *(volatile u32*)((u32)r5 + (s32)(4)) = 0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(8));
    *(volatile u32*)((u32)r5 + (s32)(8)) = 0u;
    *(volatile u32*)((u32)r5 + (s32)(0)) = r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(8));
    r15 = (u32)((s32)0u + (1));
    r13 = *(volatile u32*)((u32)r4 + (s32)(4));
    *(volatile u32*)((u32)r14 + (s32)(8)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(4)) = r13;
    *(volatile u32*)((u32)r14 + (s32)(0)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
}

void duplicate_unplaced_001efc28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r4 = (u32)(r4 + r14);
    r15 = (u32)((s32)r4 + (160));
    *(volatile u32*)((u32)r4 + (s32)(160)) = 0u;
    *(volatile u32*)((u32)r15 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r15 + (s32)(8)) = 0u;
}

u32 duplicate_unplaced_001efc48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())pppAngMoveLoopCon)();
}

u32 duplicate_unplaced_001fa928(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = (u32)(r4 + r14);
    r4 = (u32)((s32)r4 + (160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))KeLnsArnd_Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001fab08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r16 = (u32)(r4 + r14);
    r16 = (u32)((s32)r16 + (160));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))KeLnsClm_Init)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (4));
    *(volatile u8*)((u32)r16 + (s32)(8)) = (u8)r15;
    return r2;
}

u32 duplicate_unplaced_001facd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = (u32)(r4 + r14);
    r4 = (u32)((s32)r4 + (160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))KeLnsCrn_Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001fae80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = (u32)(r4 + r14);
    r4 = (u32)((s32)r4 + (160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))KeLnsFls_Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001fb698(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = (u32)(r4 + r14);
    r4 = (u32)((s32)r4 + (160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))KeLnsArnd_Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001fb870(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r16 = (u32)(r4 + r14);
    r16 = (u32)((s32)r16 + (160));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))KeLnsClm_Init)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (4));
    *(volatile u8*)((u32)r16 + (s32)(8)) = (u8)r15;
    return r2;
}

u32 duplicate_unplaced_001fba88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = (u32)(r4 + r14);
    r4 = (u32)((s32)r4 + (160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))KeLnsCrn_Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_001fbc78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = (u32)(r4 + r14);
    r4 = (u32)((s32)r4 + (160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))KeLnsFls_Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002006b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r5 = (u32)&ppp_part_pos;
    r16 = (u32)(r4 + r14);
    r4 = (u32)((s32)r16 + (160));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceVu0CopyVector)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (176));
    r5 = (u32)(0x0035u << 16);
    r4 = r16;
    r5 = (u32)((s32)r5 + (19424));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceVu0CopyVector)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002007e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r5 = (u32)&ppp_part_pos;
    r16 = (u32)(r4 + r14);
    r4 = (u32)((s32)r16 + (160));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceVu0CopyVector)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (176));
    r5 = (u32)(0x0035u << 16);
    r4 = r16;
    r5 = (u32)((s32)r5 + (19424));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceVu0CopyVector)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00209e80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r5 + (s32)(12));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r5 = (u32)&ppp_part_pos;
    r16 = (u32)(r4 + r14);
    r4 = (u32)((s32)r16 + (224));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceVu0CopyVector)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (240));
    r5 = (u32)(0x0035u << 16);
    r4 = r16;
    r5 = (u32)((s32)r5 + (19424));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceVu0CopyVector)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 dma_pri_list_send(void);  // 0x0020e758: definition moved into src/anon/unit_0020e758.cpp

void duplicate_unplaced_0020ea48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)(0x0036u << 16);
    r4 = (u32)(r4 & 0x00ffu);
    *(volatile u8*)((u32)r14 + (s32)(-28336)) = (u8)r4;
    r15 = (u32)((s32)r14 + (-28336));
    r5 = (u32)(r5 & 0x00ffu);
    r6 = (u32)(r6 & 0x00ffu);
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)r6;
    *(volatile u8*)((u32)r15 + (s32)(1)) = (u8)r5;
}

void duplicate_unplaced_0020eac0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r13 = (u32)(0x7000u << 16);
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    r13 = (u32)(r13 | 0x4000u);
    r12 = (u32)(0x7000u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-26608)) = r13;
    *(volatile u32*)((u32)r15 + (s32)(-26744)) = r12;
    r14 = (u32)(0x0036u << 16);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-26616)) = 0u;
    *(volatile u32*)((u32)r15 + (s32)(-26752)) = 0u;
}

u32 duplicate_unplaced_0020f118(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r4 = 0u;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceGsSyncPath)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r5 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-28216));
    r5 = (u32)((s32)r5 + (-26400));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceDmaSend)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0020f150(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r4 = 0u;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceGsSyncPath)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r5 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-28216));
    r5 = (u32)((s32)r5 + (-26352));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceDmaSend)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

void KeLnsClm_Init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0021fa10: definition moved into src/anon/unit_0021e988.cpp

void KeLnsArnd_Init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0021fbc0: definition moved into src/anon/unit_0021e988.cpp

u32 duplicate_unplaced_0021fe08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    *(volatile u32*)((u32)r4 + (s32)(4)) = r5;
    r4 = (u32)((s32)r4 + (8));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ke_shp_anim_init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void KeLnsCrn_Init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0021fe28: definition moved into src/anon/unit_0021e988.cpp

void KeLnsFls_Init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00220070: definition moved into src/anon/unit_0021e988.cpp

void duplicate_unplaced_00224950(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-9508)) = (u8)r13;
    *(volatile u32*)((u32)r14 + (s32)(-9504)) = r4;
}

u32 duplicate_unplaced_00225260(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00242ea8)();
    return r2;
}

void duplicate_unplaced_00225298(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x01dbu << 16);
    r14 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r15 + (s32)(-9968)) = r14;
    r13 = (u32)((s32)r15 + (-9968));
    *(volatile u32*)((u32)r13 + (s32)(4)) = r14;
}

u32 duplicate_unplaced_00225640(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r6;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00227818)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r6 = r16;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-9500));
    r5 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sa__EVENT_ALLOC__alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r17;
    r6 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sa__READ_WK__set_buffer)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00225690(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0036u << 16);
    r16 = r4;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-9500));
    r5 = *(volatile u32*)((u32)r16 + (s32)(24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))event_heap_free)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))read_wk_clear)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00225e28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-8696)) = (u8)r14;
    return ((u32(*)())YS__EVENT_SKIP__SetSkipFlag)();
}

void func_00225e70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00225e70: definition moved into src/anon/unit_00224780.cpp

void duplicate_unplaced_00226a78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-9456)) = 0u;
    *(volatile u8*)((u32)r14 + (s32)(-8665)) = (u8)0u;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-8656)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(-8652)) = 0u;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-8648)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(-8644)) = 0u;
}

u32 duplicate_unplaced_00226d88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0014a4b0)();
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138480)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_00226da8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00226da8: definition moved into src/anon/unit_00224780.cpp

void duplicate_unplaced_00226f78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r15 + (s32)(-8612)) = r4;
    r15 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-8620)) = (u8)r14;
}

u32 duplicate_unplaced_00226fa8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-8695)) = (u8)0u;
    return ((u32(*)())event_bgm_volume_reset)();
}

u32 func_00227818(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00227818: definition moved into src/anon/unit_00224780.cpp

void read_wk_clear(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00227930: definition moved into src/anon/unit_00224780.cpp

u32 duplicate_unplaced_002282d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r2 = (u32)((s32)0u + (25000));
    r14 = *(volatile u32*)((u32)r15 + (s32)(-9448));
    r15 = (u32)((s32)0u + (15000));
    if (r14 != 0u) r2 = r15;
    return r2;
}

u32 duplicate_unplaced_002289c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r14 = *(volatile u32*)((u32)r15 + (s32)(28));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sa__MUSICAL_GAUGE4__update)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00228e28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r14 = *(volatile u32*)((u32)r15 + (s32)(28));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sa__MUSICAL_GAUGE3__calcCursorPos)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00229d68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sa__MUSICAL_COMBO__updateGauge)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite3D__update)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00229e28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (2560));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139580)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00229e40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (2560));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139570)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0022acd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sa__MUSICAL_INPUT__updateGauge)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite3D__update)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0022b7f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0034u << 16);
    r5 = (u32)&str_mg_lm_mu_2ld_fmt;
    r16 = (u32)(0x01dbu << 16);
    r6 = *(volatile u32*)((u32)r15 + (s32)(-13580));
    r16 = (u32)((s32)r16 + (-9928));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))strlen)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_0022b948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7448));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))layfile_free_data)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0022b9b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    r5 = 0u;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7448));
    r4 = (u32)((s32)r4 + (120));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))yi_image_freeze_entry_ptr)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0022b9e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    r5 = 0u;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-7448));
    r4 = (u32)((s32)r4 + (28));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023c4b8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0022bb38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (5));
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002ef7a0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)(r2 ^ 0x0005u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_0022be28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sa__EVENT__request_end)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK__kill)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0022c4b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0034u << 16);
    r7 = r4;
    r5 = (u32)(0x0037u << 16);
    r16 = (u32)(0x01dbu << 16);
    r6 = *(volatile u32*)((u32)r15 + (s32)(-13580));
    r16 = (u32)((s32)r16 + (-9888));
    r5 = (u32)((s32)r5 + (4496));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))strlen)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_0022c508(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())sa__EVENT__getLayoutFileName)();
    r4 = r2;
    r5 = (u32)((s32)0u + (-200));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170518)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 sa__EVENT__set_bin_wide_mask(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())get_data_359840)();
    r4 = r2;
    r5 = (u32)((s32)0u + (1));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Fade__fadeIn)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())get_data_359950)();
    r4 = r2;
    r5 = (u32)((s32)0u + (1));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Fade__fadeIn)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-7336)) = (u8)0u;
    return r2;
}

extern "C" u32 func_0022d6d8(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2sa5EVENT7wide_onEv");

u32 duplicate_unplaced_0022e160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r6;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))read_wk_loaded_cb)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(20));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ryj__PAX__Setup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0022f5a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x4000u << 16);
    r5 = (u32)(r5 | r15);
    r4 = r5;
    r16 = r6;
    r5 = (u32)((s32)0u + (-1));
    r6 = (u32)((s32)0u + (30));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJENTRY__ReadRequest)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00227d10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r2 + (s32)(22)) = (u8)r15;
    return r2;
}

void duplicate_unplaced_00232718(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-8660));
    r14 = (u32)((s32)r14 + (-1));
    r13 = ((s32)r14 < (0));
    if (r13 != 0u) r14 = 0u;
    *(volatile u32*)((u32)r15 + (s32)(-8660)) = r14;
}

u32 YI__MCARD__GetCardType(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00234848: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__GetFormat(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00234868: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__GetFreeCluster(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00234888: definition moved into src/anon/unit_002335e8.cpp

u32 duplicate_unplaced_00236148(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-7312));
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(r14 << 2);
    r15 = (u32)((s32)r15 + (-7296));
    r14 = (u32)(r14 + r15);
    r13 = *(volatile u32*)((u32)r14 + (s32)(0));
    r2 = ((u32(*)())(u32)r13)();
    return r2;
}

void func_002361a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002361a0: definition moved into src/anon/unit_00236180.cpp

u32 duplicate_unplaced_002367a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (2));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceDmaGetChan)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = (u32)(0x0036u << 16);
    r4 = r2;
    r5 = (u32)((s32)r5 + (-7184));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceDmaSend)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002368b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r4 + (s32)(56));
    r4 = (u32)((s32)r4 + (64));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceGsExecLoadImage)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(60));
    r16 = (u32)((s32)r16 + (160));
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceGsExecLoadImage)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void YI__IMAGE_FREEZE__IMAGE_FREEZE(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002369a0: definition moved into src/anon/unit_00236180.cpp

u32 duplicate_unplaced_00236a18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&yi_image_freeze_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE_FREEZE__free_images)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_00236ca8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00236ca8: definition moved into src/anon/unit_00236180.cpp

void duplicate_unplaced_00237458(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = (u32)(r5 << 2);
    r14 = (u32)((s32)0u + (20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(r5 + r15);
    r15 = (u32)(*(volatile u16*)((u32)r5 + (s32)(0)));
    r15 = (u32)(r15 + r6);
    r13 = (u32)(r13 + r15);
    r14 = *(volatile u32*)((u32)r13 + (s32)(8));
    r15 = *(volatile u32*)((u32)r13 + (s32)(0));
    r14 = (u32)(r7 + r14);
    r14 = (u32)(r14 - r15);
    *(volatile u32*)((u32)r13 + (s32)(0)) = r7;
    *(volatile u32*)((u32)r13 + (s32)(8)) = r14;
}

void duplicate_unplaced_002374c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = (u32)(r5 << 2);
    r14 = (u32)((s32)0u + (20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(r5 + r15);
    r15 = (u32)(*(volatile u16*)((u32)r5 + (s32)(0)));
    r15 = (u32)(r15 + r6);
    r13 = (u32)(r13 + r15);
    r14 = *(volatile u32*)((u32)r13 + (s32)(12));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r14 = (u32)(r7 + r14);
    r14 = (u32)(r14 - r15);
    *(volatile u32*)((u32)r13 + (s32)(4)) = r7;
    *(volatile u32*)((u32)r13 + (s32)(12)) = r14;
}

u32 duplicate_unplaced_00237508(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = (u32)(r5 << 2);
    r14 = (u32)((s32)0u + (20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(r5 + r15);
    r15 = (u32)(*(volatile u16*)((u32)r5 + (s32)(0)));
    r15 = (u32)(r15 + r6);
    r13 = (u32)(r13 + r15);
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r2 = *(volatile u32*)((u32)r13 + (s32)(8));
    r2 = (u32)(r2 - r14);
    return r2;
}

void duplicate_unplaced_00237540(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = (u32)(r5 << 2);
    r13 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(r5 + r15);
    r14 = (u32)(*(volatile u16*)((u32)r5 + (s32)(0)));
    r15 = (u32)((s32)0u + (20));
    r14 = (u32)(r14 + r6);
    r13 = (u32)(r13 + r14);
    r15 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = (u32)(r15 + r7);
    *(volatile u32*)((u32)r13 + (s32)(8)) = r15;
}

u32 duplicate_unplaced_00237578(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = (u32)(r5 << 2);
    r14 = (u32)((s32)0u + (20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(r5 + r15);
    r15 = (u32)(*(volatile u16*)((u32)r5 + (s32)(0)));
    r15 = (u32)(r15 + r6);
    r13 = (u32)(r13 + r15);
    r14 = *(volatile u32*)((u32)r13 + (s32)(4));
    r2 = *(volatile u32*)((u32)r13 + (s32)(12));
    r2 = (u32)(r2 - r14);
    return r2;
}

void duplicate_unplaced_002375b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = (u32)(r5 << 2);
    r13 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(r5 + r15);
    r14 = (u32)(*(volatile u16*)((u32)r5 + (s32)(0)));
    r15 = (u32)((s32)0u + (20));
    r14 = (u32)(r14 + r6);
    r13 = (u32)(r13 + r14);
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r15 = (u32)(r15 + r7);
    *(volatile u32*)((u32)r13 + (s32)(12)) = r15;
}

void duplicate_unplaced_00237640(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(12));
    r5 = (u32)(r5 << 2);
    r14 = (u32)((s32)0u + (20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(8));
    r5 = (u32)(r5 + r15);
    r15 = (u32)(*(volatile u16*)((u32)r5 + (s32)(0)));
    r15 = (u32)(r15 + r6);
    r13 = (u32)(r13 + r15);
    r14 = *(volatile u32*)((u32)r13 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r14 = (u32)(r14 + r7);
    r15 = (u32)(r15 + r8);
    *(volatile u32*)((u32)r13 + (s32)(8)) = r14;
    *(volatile u32*)((u32)r13 + (s32)(12)) = r15;
}

u32 duplicate_unplaced_00239848(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&yi_sequence_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00237238)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00239870(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&yi_sequence_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00237238)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00239898(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&yi_sequence_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00237238)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00239cf0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(276));
    r14 = (u32)((s32)0u + (36));
    r13 = *(volatile u32*)((u32)r4 + (s32)(180));
    r15 = (u32)(r15 + r13);
    r2 = (u32)(*(volatile u16*)((u32)r15 + (s32)(2)));
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 func_00239d30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00239d30: definition moved into src/anon/unit_00239988.cpp

u32 func_0023aa18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023aa18: definition moved into src/anon/unit_00239988.cpp

u32 func_0023aa38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023aa38: definition moved into src/anon/unit_00239988.cpp

u32 func_0023aa58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023aa58: definition moved into src/anon/unit_00239988.cpp

u32 func_0023aa78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023aa78: definition moved into src/anon/unit_00239988.cpp

u32 func_0023aa98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023aa98: definition moved into src/anon/unit_00239988.cpp

u32 duplicate_unplaced_0023c0c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&yi_layout_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__free_sequences)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0023c4d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(40));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))yi_image_freeze_entry_ptr)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0023c6f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__ChangeNumber)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r16 + (s32)(56)) = r15;
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023c598)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 yi_layout_get_anim_field(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023ca30: definition moved into src/anon/unit_0023c968.cpp

void duplicate_unplaced_0023cdb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r13 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r15 + (s32)(-5324)) = r13;
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-5336)) = 0u;
    r15 = (u32)(0x01dbu << 16);
    *(volatile u32*)((u32)r15 + (s32)(-6528)) = 0u;
}

u32 duplicate_unplaced_0023d260(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r2 = ((u32(*)())menucommon_boot_reset_ids)();
    r2 = ((u32(*)())Tz__CMData__Init)();
    r2 = ((u32(*)())Tz__CmTop__ResetCurPos)();
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0035u << 16);
    r13 = (u32)(*(volatile u8*)((u32)r15 + (s32)(-25056)));
    r12 = *(volatile u32*)((u32)r14 + (s32)(-25060));
    r13 = ((u32)r13 < 0x00000001u);
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-5296)) = (u8)r13;
    *(volatile u32*)((u32)r14 + (s32)(-5292)) = r12;
    return r2;
}

u32 duplicate_unplaced_0023d2e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-5304));
    r2 = (u32)(~(0u | r14));
    r2 = ((u32)r2 < 0x00000001u);
    if (r2 != 0u) r14 = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r14;
    r2 = (u32)(r2 ^ 0x0001u);
    return r2;
}

u32 duplicate_unplaced_0023d300(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-5300));
    r2 = (u32)(~(0u | r14));
    r2 = ((u32)r2 < 0x00000001u);
    if (r2 != 0u) r14 = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r14;
    r2 = (u32)(r2 ^ 0x0001u);
    return r2;
}

u32 duplicate_unplaced_0023d3d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r4 = (u32)((s32)r2 + (16796));
    r5 = 0u;
    r6 = (u32)((s32)0u + (5124));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))memset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())Tz__Config__Init)();
    r2 = ((u32(*)())newgame_clear_save_area)();
    return ((u32(*)())Tz__CmTop__ResetCurPos)();
}

u32 newgame_clear_save_area(void);  // 0x0023d410: definition moved into src/anon/unit_0023d260.cpp

u32 func_0023e660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023e660: definition moved into src/anon/unit_0023e5d0.cpp

void duplicate_unplaced_0023e738(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = (u32)(r5 << 1);
    r6 = (u32)(r6 << 16);
    r5 = (u32)(r5 + r4);
    r7 = (u32)(r7 << 16);
    r6 = (u32)((s32)r6 >> 16);
    r7 = (u32)((s32)r7 >> 16);
    r15 = (u32)((s32)r5 + (2928));
    *(volatile u16*)((u32)r5 + (s32)(2928)) = (u16)r6;
    *(volatile u16*)((u32)r15 + (s32)(8)) = (u16)r7;
}

void Tz__MenuObj__SetColor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023e958: definition moved into src/anon/unit_0023e5d0.cpp

void menuobj_set_slot_alpha(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023e990: definition moved into src/anon/unit_0023e5d0.cpp

u32 Tz__MenuObj__isActive(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023ec18: definition moved into src/anon/unit_0023e5d0.cpp

void menu_free_if_set(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023ee68: definition moved into src/anon/unit_0023e5d0.cpp

u32 duplicate_unplaced_0023f070(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r16 = r5;
    r17 = r4;
    r18 = r6;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(152)) = r16;
    r4 = r17;
    *(volatile u32*)((u32)r17 + (s32)(140)) = r16;
    r5 = r18;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Layout__setNextNum)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0023f0c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(144)) = r17;
    return r2;
}

u32 duplicate_unplaced_0023f108(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r6 = (u32)((s32)0u + (-1));
    r16 = r4;
    r5 = *(volatile u32*)((u32)r4 + (s32)(144));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023f070)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r16 + (s32)(148)) = (u8)r15;
    return r2;
}

u32 duplicate_unplaced_0023f628(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(64)) = r17;
    return r2;
}

u32 duplicate_unplaced_0023f688(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(40)) = r17;
    return r2;
}

u32 duplicate_unplaced_0023f6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(72)) = r17;
    return r2;
}

u32 duplicate_unplaced_0023f740(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(68)) = r17;
    return r2;
}

u32 duplicate_unplaced_0023f7e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&tz_lay_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__LayFile__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0023f800(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&tz_lay_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__LayFile__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0023f870(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_lay_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))layfile_release)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0023fa70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = r5;
    r5 = r6;
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170518)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0023fa90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r4 = r5;
    r5 = (u32)((s32)0u + (-1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001708f8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023fa08)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r16 + (s32)(24)) = (u8)r15;
    return r2;
}

u32 layfile_free_data(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023fad0: definition moved into src/anon/unit_0023f5b8.cpp

u32 duplicate_unplaced_0023fb00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-5152)) = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))save_stack_alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-5140)) = 0u;
    return r2;
}

u32 duplicate_unplaced_0023fb28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())save_stack_free)();
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-5152)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(-5140)) = 0u;
    return r2;
}

void duplicate_unplaced_0023fb90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = r4;
    if (r4 != 0u) {
        r15 = (u32)(0x0036u << 16);
        r4 = *(volatile u32*)((u32)r15 + (s32)(-5152));
        r14 = *(volatile u32*)((u32)r4 + (s32)(0));
        r15 = *(volatile u32*)((u32)r14 + (s32)(4));
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
}

u32 save_stack_alloc(void);  // 0x0023fbc8: definition moved into src/anon/unit_0023f5b8.cpp

u32 save_stack_free(void);  // 0x0023fc08: definition moved into src/anon/unit_0023f5b8.cpp

void duplicate_unplaced_0023fe28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = r4;
    if (r4 != 0u) {
        r15 = (u32)(0x0036u << 16);
        r4 = *(volatile u32*)((u32)r15 + (s32)(-4988));
        r14 = *(volatile u32*)((u32)r4 + (s32)(0));
        r15 = *(volatile u32*)((u32)r14 + (s32)(4));
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
}

u32 duplicate_unplaced_002409b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    if (r4 == 0u) {
        r15 = (u32)(0x0036u << 16);
        r16 = *(volatile u32*)((u32)r15 + (s32)(-4976));
    }
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))set_global_crc_m1)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))crc_byte_update)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (12));
    r5 = (u32)(0x0001u << 16);
    r5 = (u32)(r5 | 0x0fb4u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))crc_byte_update)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00240b48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    if (r4 == 0u) {
        r15 = (u32)(0x0036u << 16);
        r16 = *(volatile u32*)((u32)r15 + (s32)(-4976));
    }
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r6 = (u32)(0x0001u << 16);
    r4 = r2;
    r6 = (u32)(r6 | 0x0fc0u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))memcpy)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00240e10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r2 = ((u32(*)())Tz__MCard__MakeFname)();
    r15 = (u32)(0x0036u << 16);
    r13 = *(volatile u32*)((u32)r15 + (s32)(-4972));
    r14 = (u32)(0x0036u << 16);
    r5 = *(volatile u32*)((u32)r14 + (s32)(-4964));
    r6 = (u32)((s32)0u + (99));
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)(s32)(*(volatile s8*)((u32)r13 + (s32)(0)));
    r7 = *(volatile u32*)((u32)r15 + (s32)(-4984));
    r8 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__MCARD__EntryInfoRoot)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_00240fd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x0036u << 16);
    if ((s32)r4 < 0) {
        r15 = *(volatile u32*)((u32)r13 + (s32)(-4972));
        r4 = (u32)(s32)(*(volatile s8*)((u32)r15 + (s32)(1)));
    }
    r13 = *(volatile u32*)((u32)r13 + (s32)(-4972));
    r14 = (u32)(r4 << 5);
    r14 = (u32)(r14 + r13);
    r15 = *(volatile u32*)((u32)r14 + (s32)(8));
    r15 = (u32)(r15 | r5);
    *(volatile u32*)((u32)r14 + (s32)(8)) = r15;
}

u32 duplicate_unplaced_00241320(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)((s32)0u + (40));
    r5 = 0u;
    r6 = (u32)((s32)0u + (40));
    r4 = *(volatile u32*)((u32)r15 + (s32)(-4968));
    r15 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = (u32)(r4 + r15);
    r4 = (u32)((s32)r4 + (8));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))memset)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00241528(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-4984));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))strlen)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r5 = *(volatile u32*)((u32)r16 + (s32)(-4984));
    r14 = *(volatile u32*)((u32)r15 + (s32)(-4972));
    r6 = 0u;
    r4 = (u32)(s32)(*(volatile s8*)((u32)r14 + (s32)(0)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__MCARD__EntryDelete)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00241568(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r6 = 0u;
    r7 = 0u;
    r8 = 0u;
    r14 = *(volatile u32*)((u32)r15 + (s32)(-4972));
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)(s32)(*(volatile s8*)((u32)r14 + (s32)(0)));
    r5 = *(volatile u32*)((u32)r15 + (s32)(-4984));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__MCARD__EntryMakeFile)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00241740(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    if ((s32)r4 < 0) {
        r15 = (u32)(0x0036u << 16);
        r14 = *(volatile u32*)((u32)r15 + (s32)(-4972));
        r4 = (u32)(s32)(*(volatile s8*)((u32)r14 + (s32)(1)));
    }
    r5 = 0u;
    r6 = (u32)((s32)0u + (19));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__MCard__SetFileInfo)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00241770(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r13 = (u32)(0x0036u << 16);
    if ((s32)r4 < 0) {
        r15 = *(volatile u32*)((u32)r13 + (s32)(-4972));
        r4 = (u32)(s32)(*(volatile s8*)((u32)r15 + (s32)(1)));
    }
    r15 = *(volatile u32*)((u32)r13 + (s32)(-4972));
    r14 = (u32)(r4 << 5);
    r14 = (u32)(r14 + r15);
    r2 = *(volatile u32*)((u32)r14 + (s32)(8));
    r2 = (u32)((s32)r2 >> 4);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_00241fd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r5;
    r4 = (u32)((s32)0u + (1024));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001063f0)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(4)) = r2;
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__McSys__randomize_buffer)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002421c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__McSys__randomize_buffer)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SysDataKH2__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_002422b8(u32 a0);  // 002422b8: moved to src/tozawa/crc.cpp (linked unit)

void duplicate_unplaced_00242368(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = r4;
    if (r4 != 0u) {
        r15 = (u32)(0x0036u << 16);
        r4 = *(volatile u32*)((u32)r15 + (s32)(-4932));
        r14 = *(volatile u32*)((u32)r4 + (s32)(0));
        r15 = *(volatile u32*)((u32)r14 + (s32)(4));
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
}

u32 duplicate_unplaced_00242478(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r2 + (s32)(9280)) = r16;
    return r2;
}

u32 duplicate_unplaced_002424a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(9280));
    return r2;
}

u32 duplicate_unplaced_002424c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r2 + (s32)(9280));
    r2 = (u32)(0x000fu << 16);
    r15 = (u32)(r15 + r16);
    r2 = (u32)(r2 | 0x423fu);
    r2 = ((u32)r2 < (u32)r15);
    r2 = (u32)(r2 ^ 0x0001u);
    return r2;
}

u32 Tz__Munny__isEnough(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00242560: definition moved into src/anon/unit_00242478.cpp

u32 Tz__Munny__Sub(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00242590: definition moved into src/anon/unit_00242478.cpp

u32 duplicate_unplaced_00242660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002ba2e8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002427c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())func_002ba8e8)();
}

u32 duplicate_unplaced_00242980(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(s32)(*(volatile s16*)((u32)r2 + (s32)(16800)));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r14 = (u32)(s32)(*(volatile s16*)((u32)r2 + (s32)(16802)));
    *(volatile u32*)((u32)r17 + (s32)(0)) = r14;
    return r2;
}

u32 duplicate_unplaced_002429c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)r2 + (16800));
    *(volatile u16*)((u32)r2 + (s32)(16800)) = (u16)r16;
    *(volatile u16*)((u32)r15 + (s32)(2)) = (u16)r17;
    return r2;
}

u32 duplicate_unplaced_00242a00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_00242a28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(r4 & 0x00ffu);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = ((u32)0u < (u32)r16);
    r2 = (u32)((s32)r2 + (16800));
    r15 = *(volatile u32*)((u32)r2 + (s32)(4));
    r14 = (u32)((s32)0u + (-2));
    r15 = (u32)(r15 & r14);
    r15 = (u32)(r15 | r16);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r15;
    return r2;
}

u32 duplicate_unplaced_00242a68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)(r2 >> 1);
    r2 = (u32)(r2 & 0x0003u);
    return r2;
}

u32 duplicate_unplaced_00242ae8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)((s32)r2 >> 3);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_00242b10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(r4 & 0x00ffu);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = ((u32)0u < (u32)r16);
    r2 = (u32)((s32)r2 + (16800));
    r15 = *(volatile u32*)((u32)r2 + (s32)(4));
    r14 = (u32)((s32)0u + (-9));
    r16 = (u32)(r16 << 3);
    r15 = (u32)(r15 & r14);
    r15 = (u32)(r15 | r16);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r15;
    return r2;
}

u32 duplicate_unplaced_00242b58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)((s32)r2 >> 4);
    r2 = (u32)(r2 ^ 0x0001u);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_00242b88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(r4 & 0x00ffu);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = ((u32)r16 < 0x00000001u);
    r2 = (u32)((s32)r2 + (16800));
    r15 = *(volatile u32*)((u32)r2 + (s32)(4));
    r14 = (u32)((s32)0u + (-17));
    r16 = (u32)(r16 << 4);
    r15 = (u32)(r15 & r14);
    r15 = (u32)(r15 | r16);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r15;
    return r2;
}

u32 duplicate_unplaced_00242bd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)((s32)r2 >> 5);
    r2 = (u32)(r2 ^ 0x0001u);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_00242c70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)((s32)r2 >> 6);
    r2 = (u32)(r2 ^ 0x0001u);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_00242ca0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(r4 & 0x00ffu);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = ((u32)r16 < 0x00000001u);
    r2 = (u32)((s32)r2 + (16800));
    r15 = *(volatile u32*)((u32)r2 + (s32)(4));
    r14 = (u32)((s32)0u + (-65));
    r16 = (u32)(r16 << 6);
    r15 = (u32)(r15 & r14);
    r15 = (u32)(r15 | r16);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r15;
    return r2;
}

u32 duplicate_unplaced_00242ce8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)((s32)r2 >> 7);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_00242d10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(r4 & 0x00ffu);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = ((u32)0u < (u32)r16);
    r2 = (u32)((s32)r2 + (16800));
    r15 = *(volatile u32*)((u32)r2 + (s32)(4));
    r14 = (u32)((s32)0u + (-129));
    r16 = (u32)(r16 << 7);
    r15 = (u32)(r15 & r14);
    r15 = (u32)(r15 | r16);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r15;
    return r2;
}

u32 duplicate_unplaced_00242d58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)((s32)r2 >> 8);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}

u32 duplicate_unplaced_00242d80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(r4 & 0x00ffu);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001058e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = ((u32)0u < (u32)r16);
    r2 = (u32)((s32)r2 + (16800));
    r15 = *(volatile u32*)((u32)r2 + (s32)(4));
    r14 = (u32)((s32)0u + (-257));
    r16 = (u32)(r16 << 8);
    r15 = (u32)(r15 & r14);
    r15 = (u32)(r15 | r16);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r15;
    return r2;
}

u32 duplicate_unplaced_00242dc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(16804));
    r2 = (u32)(r2 >> 9);
    r2 = (u32)(r2 & 0x0003u);
    return r2;
}

u32 duplicate_unplaced_002430b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14;
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-4896)) = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))submenu_find_index)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))submenu_request_menu_by_id)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00246840(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())submenu_get_current_id)();
    r2 = (u32)(r2 ^ 0x0016u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_00246968(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))heco_get_pos_table)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (36));
    r16 = (u32)(r16 + r2);
    r4 = (u32)(s32)(*(volatile s8*)((u32)r16 + (s32)(28)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a6d08)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 to_28dbf8_entry6(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0024efc0: definition moved into src/anon/unit_0024e7e8.cpp

u32 duplicate_unplaced_00251e90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r6 = (u32)(r4 << 3);
    r14 = (u32)(0x0036u << 16);
    r15 = (u32)(0x0037u << 16);
    r4 = *(volatile u32*)((u32)r14 + (s32)(-4512));
    r15 = (u32)((s32)r15 + (9744));
    r5 = (u32)(0x0037u << 16);
    r6 = (u32)(r6 + r15);
    r5 = (u32)((s32)r5 + (9736));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__MenuUtil__GetLaySeq)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00252618(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-4520));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002891e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))cana_sel_to_item_index)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (6));
    r14 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r14 + (s32)(-4484));
    r15 = (u32)&D_00372650;
    r2 = (u32)(r2 + r15);
    r5 = (u32)(s32)(*(volatile s16*)((u32)r2 + (s32)(2)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002533e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0026d808)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CampMenu__Start)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00253480(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00258b00)();
    r4 = (u32)((s32)0u + (9));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00258af0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00253538(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())menubasic_set_menu_id)();
    r4 = (u32)((s32)0u + (10));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))campmenu_find_entry)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)(s32)(*(volatile s16*)((u32)r2 + (s32)(2)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))menu_set_request_id)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())MENU__startPauseTask)();
}

u32 duplicate_unplaced_002538f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)(r4 << 4);
    r15 = (u32)((s32)r15 + (-4384));
    r4 = (u32)(r4 + r15);
    r2 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = (u32)(r2 & 0x0001u);
    r2 = (u32)(r2 & 0x00ffu);
    return r2;
}

u32 entry16_get_bit1(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00253928: definition moved into src/anon/unit_002530c8.cpp

u32 get_global_ptr_1dae6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00253b00: definition moved into src/anon/unit_002530c8.cpp

u32 duplicate_unplaced_00256a58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-4068));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028b040)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))nth_set_bit_index)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = (u32)((s32)0u + (36));
    r15 = (u32)&cm_top_sel_seq_table;
    r5 = (u32)((s32)0u + (1));
    r2 = (u32)(r2 + r15);
    r4 = (u32)(*(volatile u16*)((u32)r2 + (s32)(20)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00263a58)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00256b40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (2));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002537c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)(0x0036u << 16);
    r5 = r2;
    r4 = (u32)((s32)r4 + (-3160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023fa08)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00256e80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = (u32)((s32)r2 + (2940));
    r5 = (u32)((s32)0u + (239));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00256ef0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = (u32)((s32)r2 + (2940));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

void func_00257050(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00257050: definition moved into src/anon/unit_00254020.cpp

u32 duplicate_unplaced_002570a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00257070)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r16 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00257088)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)(r16 + r2);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_00258048(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = (u32)((s32)r2 + (16808));
    return r2;
}

u32 duplicate_unplaced_00258068(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0036u << 16);
    r2 = (u32)(*(volatile u16*)((u32)r15 + (s32)(-4240)));
    r2 = (u32)((s32)r2 >> (r4 & 31));
    r2 = (u32)(r2 & 0x0001u);
    r2 = (u32)(r2 & 0x00ffu);
    return r2;
}

u32 duplicate_unplaced_00258158(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (436));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00258a88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002537c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-3980));
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023fa08)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00258b00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-3968)) = r4;
    r15 = (u32)(0x0036u << 16);
    r4 = 0u;
    *(volatile u32*)((u32)r15 + (s32)(-3964)) = r5;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138480)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_00258d58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u16*)((u32)r15 + (s32)(-3952)) = (u16)r4;
    *(volatile u16*)((u32)r14 + (s32)(-3950)) = (u16)r5;
    r15 = (u32)(0x0036u << 16);
    *(volatile u16*)((u32)r15 + (s32)(-3946)) = (u16)r6;
}

u32 duplicate_unplaced_00258d78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r18 = r5;
    r5 = r6;
    r17 = r7;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))set_short_pair)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r18;
    r6 = r17;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))timedraw_set_values)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_00258dc8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)((s32)0u + (-1));
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u16*)((u32)r15 + (s32)(-3952)) = (u16)r13;
    *(volatile u16*)((u32)r14 + (s32)(-3946)) = (u16)r13;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u16*)((u32)r15 + (s32)(-3950)) = (u16)r13;
    *(volatile u16*)((u32)r14 + (s32)(-3948)) = (u16)r13;
}

u32 duplicate_unplaced_00259570(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r6 = (u32)(r6 & 0x00ffu);
    r17 = r5;
    r16 = (u32)(r7 & 0x00ffu);
    r5 = r6;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmComm__GetItemIcon)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r17;
    r6 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002595b8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002595e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = r5;
    r5 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00192c90)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_0025a1d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())OvlShop__ItemShop__SetupConfirm)();
    r15 = (u32)(0x0037u << 16);
    r4 = 0u;
    r5 = (u32)(*(volatile u16*)((u32)r15 + (s32)(12010)));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__SelHist__Create)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())func_00240be0)();
}

u32 duplicate_unplaced_0025ccc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0014aba8)();
    r4 = r2;
    r5 = (u32)((s32)0u + (15));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014aa58)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00287cc0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0025cd40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_0014aba8)();
    r4 = r2;
    r5 = (u32)((s32)0u + (15));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0014aa58)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (60));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sound_stream_fade)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00287cc0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0025dba8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())OvlShop__ItemShop__SetupConfirm)();
    r2 = ((u32(*)())func_00240be0)();
    r4 = 0u;
    r5 = (u32)(0u | 0x8a7fu);
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__SelHist__Create)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0025f7d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())itempicdraw_reset_state)();
}

u32 duplicate_unplaced_00262730(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = ((u32(*)())func_00257770)();
    r16 = (u32)((s32)r2 + (2504));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (242));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00262f58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r2 = ((u32(*)())func_00257770)();
    r16 = r2;
    r4 = r2;
    r5 = (u32)((s32)0u + (297));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0u | 0xb350u);
    r16 = (u32)(r16 + r15);
    r5 = (u32)((s32)0u + (306));
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00263160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00257770)();
    r2 = *(volatile u32*)((u32)r2 + (s32)(796));
    r2 = (u32)(r2 ^ 0x012cu);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_00263188(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = (u32)((s32)r2 + (408));
    r5 = (u32)((s32)0u + (300));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002631b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00257770)();
    r15 = (u32)(0u | 0xb350u);
    r5 = (u32)((s32)0u + (307));
    r4 = (u32)(r2 + r15);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00263688(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())Tz__CmItem__isSoraOnly)();
    r4 = (u32)(*(volatile u16*)((u32)r2 + (s32)(0)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))id_in_range_5_7_131)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00263a58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = 0u;
    r16 = (u32)(r5 & 0x00ffu);
    if ((s32)r4 >= 0) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MESSAGE__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CMenuHelp__Create_2)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00263d70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00103eb0)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r7 = (u32)(0x0026u << 16);
    r5 = 0u;
    r7 = (u32)((s32)r7 + (15792));
    r6 = (u32)((s32)0u + (2000));
    r8 = (u32)((s32)0u + (4096));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00265740(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = ((u32(*)())func_00257770)();
    r16 = r2;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = *(volatile u32*)((u32)r16 + (s32)(388));
    r2 = (u32)(r2 ^ 0x008du);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_00265780(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = r2;
    r5 = (u32)((s32)0u + (141));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00265c10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = ((u32(*)())func_00257770)();
    r16 = r2;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = *(volatile u32*)((u32)r16 + (s32)(388));
    r2 = (u32)(r2 ^ 0x0141u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_00265c50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = r2;
    r5 = (u32)((s32)0u + (321));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002691c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r5 = 0u;
    r4 = (u32)(0u | 0x846au);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmTop__SetupWarningWin)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmTop__SetupWarningConfirm)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00287cc0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00269378(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r5 = 0u;
    r4 = (u32)(0u | 0xc22eu);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmTop__SetupWarningWin)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmTop__SetupWarningConfirm)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00287cc0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0026aaf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r5 = (u32)((s32)0u + (100));
    r6 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001a3168)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0026b448(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())cmequip_pack_item_slots)();
    r2 = ((u32(*)())Tz__CmEquip__SortEquip)();
    r4 = (u32)((s32)0u + (-1));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmEquip__SortItem)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0026c450(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00287dc0)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__MenuObj__DestroyObj)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0026c9c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())Tz__CmParty__Setup)();
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00257708)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())cmparty_setup_member_change_confirm)();
}

u32 duplicate_unplaced_0026dcb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())Tz__Selector__Init)();
    r4 = 0u;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00287bd0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())func_00103eb0)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r7 = (u32)(0x0027u << 16);
    r5 = 0u;
    r7 = (u32)((s32)r7 + (-8896));
    r6 = (u32)((s32)0u + (2000));
    r8 = (u32)((s32)0u + (4096));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0026dd18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-3816)) = r4;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-3812)) = r5;
    if ((s32)r6 >= 0) {
        r15 = (u32)(0x0036u << 16);
        *(volatile u8*)((u32)r15 + (s32)(-3808)) = (u8)r6;
    }
}

u32 duplicate_unplaced_0026ec70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002537c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)(0x0036u << 16);
    r5 = r2;
    r4 = (u32)((s32)r4 + (-3160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023fa08)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0026ff30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-3792)) = (u8)r2;
    r5 = 0u;
    *(volatile u8*)((u32)r14 + (s32)(-3800)) = (u8)0u;
    r4 = (u32)(0u | 0x846au);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmTop__SetupWarningWin)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmTop__SetupWarningConfirm)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00287cc0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00271828(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&cm_custom_message_ids;
    r4 = (u32)(r4 << 2);
    r4 = (u32)(r4 + r15);
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MESSAGE__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002595e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}


u32 duplicate_unplaced_00275c78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (55));
    r16 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3572));
    r4 = (u32)((s32)r4 + (872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3572));
    r5 = (u32)((s32)0u + (46));
    r4 = (u32)((s32)r4 + (1308));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())Tz__Jiminy__FadeOutMainFrameLR)();
}

u32 Tz__Jiminy__FadeOutMainFrameLR(void);  // 0x00275dd0: definition moved into src/anon/unit_002748a0.cpp

u32 duplicate_unplaced_00275ec8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = (u32)(0x0036u << 16);
    r17 = r4;
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3572));
    r4 = (u32)((s32)r4 + (872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(-3572));
    *(volatile u32*)((u32)r15 + (s32)(1280)) = r17;
    return r2;
}

u32 duplicate_unplaced_00276410(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (3));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002537c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)(0x0036u << 16);
    r5 = r2;
    r4 = (u32)((s32)r4 + (-3160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023fa08)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00276638(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00276608)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r16 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00276620)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)(r16 + r2);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_00276690(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r4 = (u32)(r4 & 0x00ffu);
    r15 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(-3552)) = (u8)r4;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002766b0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00276c50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = 0u;
    r16 = (u32)(r5 & 0x00ffu);
    if ((s32)r4 >= 0) {
        r2 = ((u32(*)())YS__MESSAGE__Get)();
    }
    r5 = r16;
    r4 = r2;
    return ((u32(*)())Tz__Jiminy__CreateHelp)();
}

u32 duplicate_unplaced_00276f38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-3556));
    r4 = (u32)((s32)r4 + (408));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0027aa78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = (u32)(*(volatile u8*)((u32)r2 + (s32)(12)));
    r2 = (u32)(r2 ^ 0x000au);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

u32 duplicate_unplaced_0027b4e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00257770)();
    r15 = (u32)(0u | 0xb350u);
    r5 = (u32)((s32)0u + (274));
    r4 = (u32)(r2 + r15);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0027bf20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)(r4 << 3);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-3536));
    r2 = (u32)((s32)0u + (1));
    r12 = (u32)(s32)(*(volatile s16*)((u32)r14 + (s32)(2)));
    r4 = (u32)(r4 + r14);
    r13 = (u32)(s32)(*(volatile s16*)((u32)r14 + (s32)(4)));
    r11 = (u32)(s32)(*(volatile s8*)((u32)r4 + (s32)(14)));
    r12 = (u32)(r12 - r13);
    r15 = ((s32)r12 < (0));
    if (r15 != 0u) r12 = 0u;
    if (r11 == 0u) {
        r15 = (u32)(s32)(*(volatile s8*)((u32)r4 + (s32)(17)));
        r15 = ((s32)r12 < (s32)r15);
        r2 = (u32)(r15 ^ 0x0001u);
    }
    return r2;
}

u32 duplicate_unplaced_0027d450(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = ((u32(*)())func_00257770)();
    r16 = r2;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (234));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0027d598(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmConfig__UpdateList)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())cmconfig_update_help_mess)();
    r2 = ((u32(*)())Tz__CmConfig__UpdateActive)();
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028b040)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))cmconfig_update_enable_button)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0027dc20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-3520));
    *(volatile u32*)((u32)r4 + (s32)(0)) = r14;
    r15 = (u32)(0x0036u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-3524));
    *(volatile u32*)((u32)r5 + (s32)(0)) = r14;
}

u32 duplicate_unplaced_0027ead0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)((s32)0u + (6));
    r13 = (u32)(0x0036u << 16);
    r12 = (u32)(s32)(*(volatile s8*)((u32)r15 + (s32)(-3508)));
    r4 = *(volatile u32*)((u32)r13 + (s32)(-3516));
    r15 = (u32)&simple_stat_table;
    r12 = (u32)(r12 + r15);
    r5 = (u32)(s32)(*(volatile s16*)((u32)r12 + (s32)(4)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0027f9b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())Tz__GumiPause__CreateAdvice)();
    r2 = ((u32(*)())func_002800d0)();
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00287cc0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00280240(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (9));
    r16 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r5 = (u32)((s32)0u + (12));
    r4 = (u32)((s32)r4 + (460));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r5 = (u32)((s32)0u + (3));
    r4 = (u32)((s32)r4 + (896));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002803e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = (u32)((s32)0u + (8));
    r16 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r5 = (u32)((s32)0u + (11));
    r4 = (u32)((s32)r4 + (460));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002806a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-3484));
    r4 = (u32)((s32)r4 + (896));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002806c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (5));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002537c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)(0x0036u << 16);
    r5 = r2;
    r4 = (u32)((s32)r4 + (-3160));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023fa08)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002810c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__PartyInfo__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r17;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))partyinfo_setup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00281108(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00281238)();
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016e920)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 Tz__PartyInfo__GetNameId(u32 a0, u32 a1);  // 0x00281158: definition moved into src/anon/unit_0027f2b0.cpp

void itempicdraw_reset_state(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002817b8: definition moved into src/anon/unit_0027f2b0.cpp

void duplicate_unplaced_00281e70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-3444)) = r4;
    *(volatile u8*)((u32)r14 + (s32)(-3431)) = (u8)0u;
}

u32 duplicate_unplaced_00281e88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = 0u;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00281f40)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__ItemInfo__SetItemInfo)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))item_info_clear_table)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__ItemInfo__ItemInfo)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00281ec8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r5 = 0u;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00281f40)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__ItemInfo__SetItemInfo)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))item_info_clear_table)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__ItemInfo__ItemInfo)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00282228(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r5 & 31));
    r6 = (u32)(r6 & r15);
    r6 = ((u32)0u < (u32)r6);
    r2 = r6;
    return r2;
}

u32 duplicate_unplaced_002831e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00257708)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r4 = r16;
    r14 = *(volatile u32*)((u32)r15 + (s32)(-3404));
    *(volatile u32*)((u32)r14 + (s32)(0)) = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__CmTutorial__GetDrawList)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())Tz__CmTutorial__Setup)();
    return ((u32(*)())Tz__CmTutorial__CreateList)();
}

u32 cmtutorial_fade_out_list(void);  // 0x002835a8: definition moved into src/anon/unit_00282c68.cpp

u32 duplicate_unplaced_00284ea8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(0x0036u << 16);
    r2 = ((u32(*)())global_cleanup)();
    r2 = ((u32(*)())func_00103580)();
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r4 = r2;
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r5 = *(volatile u32*)((u32)r16 + (s32)(-3392));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(-3392)) = 0u;
    return r2;
}

u32 duplicate_unplaced_002859a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = (u32)((s32)r2 + (16808));
    return r2;
}

u32 duplicate_unplaced_00287720(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Mg2DTron__Leave)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(0));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(20));
    r16 = (u32)((s32)r16 + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023f848)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00287760(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Mg2DTron__Leave)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(0));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(20));
    r16 = (u32)((s32)r16 + (12));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023f848)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00287b30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r15 + (s32)(-3344)) = 0u;
    r4 = 0u;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-3332)) = r14;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-3340)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(-3336)) = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))store_global_m1_pair)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00287b98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(0x0036u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(-3336));
    r15 = (u32)((s32)r15 + (-1));
    *(volatile u32*)((u32)r14 + (s32)(-3336)) = r15;
    r2 = ((u32(*)())store_global_m1_pair)();
    return ((u32(*)())clear_global_flag_return_m1)();
}

u32 duplicate_unplaced_00287c30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    r5 = 0u;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-3328));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00287bd0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void store_global_m1_pair(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00287c78: definition moved into src/anon/unit_00286d28.cpp

void duplicate_unplaced_00287d08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r15 + (s32)(-3316)) = 0u;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-3312)) = r14;
}

void duplicate_unplaced_00287d68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    r13 = *(volatile u32*)((u32)r15 + (s32)(-3336));
    r12 = *(volatile u32*)((u32)r14 + (s32)(-3324));
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    r11 = *(volatile u32*)((u32)r15 + (s32)(-3316));
    *(volatile u32*)((u32)r14 + (s32)(-3332)) = r13;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-3320)) = r12;
    *(volatile u32*)((u32)r14 + (s32)(-3312)) = r11;
}

void duplicate_unplaced_00288018(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r13 = (u32)(0x0036u << 16);
    r15 = *(volatile u32*)((u32)r13 + (s32)(-3292));
    *(volatile u64*)((u32)r15 + (s32)(0)) = (u64)0u;
    r14 = *(volatile u32*)((u32)r13 + (s32)(-3292));
    *(volatile u64*)((u32)r14 + (s32)(8)) = (u64)0u;
    r15 = *(volatile u32*)((u32)r13 + (s32)(-3292));
    *(volatile u64*)((u32)r15 + (s32)(16)) = (u64)0u;
    r14 = *(volatile u32*)((u32)r13 + (s32)(-3292));
    *(volatile u64*)((u32)r14 + (s32)(24)) = (u64)0u;
}

u32 duplicate_unplaced_00288088(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00167f18)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)(*(volatile u64*)((u32)r2 + (s32)(8)));
    r2 = ((u32)0u < (u32)r2);
    r2 = (u32)((u64)r2 << 32);
    r2 = (u32)((s64)(u64)r2 >> 32);
    return r2;
}

u32 duplicate_unplaced_00288610(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002537c8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-3276));
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023fa08)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00288b00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())select_free_tables)();
}

void duplicate_unplaced_00288c20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = r4;
    if (r4 != 0u) {
        r15 = (u32)(0x0036u << 16);
        r4 = *(volatile u32*)((u32)r15 + (s32)(-3252));
        r14 = *(volatile u32*)((u32)r4 + (s32)(0));
        r15 = *(volatile u32*)((u32)r14 + (s32)(4));
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
}

u32 duplicate_unplaced_00288c58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r4;
    r16 = (u32)(r5 << 3);
    r4 = (u32)(r5 << 2);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Select__Alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(40)) = r2;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Select__Alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(44)) = r2;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__Select__Alloc)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(48)) = r2;
    return r2;
}

u32 select_free_tables(u32 a0);  // 0x00288ca8: definition moved into src/anon/unit_00288b00.cpp

void duplicate_unplaced_0028af90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r5;
    if ((s32)r5 < 0) {
        r15 = (u32)(*(volatile u16*)((u32)r4 + (s32)(4)));
    }
    *(volatile u16*)((u32)r4 + (s32)(22)) = (u16)r15;
}

u32 duplicate_unplaced_0028b0e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    *(volatile u8*)((u32)r4 + (s32)(37)) = (u8)0u;
    r5 = (u32)((s32)0u + (115));
    *(volatile u8*)((u32)r4 + (s32)(38)) = (u8)0u;
    r16 = r4;
    *(volatile u16*)((u32)r4 + (s32)(24)) = (u16)0u;
    *(volatile u16*)((u32)r4 + (s32)(26)) = (u16)0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028af18)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028b1b0)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0028b750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))layfile_construct)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&tz_save_file_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__SaveFile__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0028b788(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))layfile_construct)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&tz_save_file_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__SaveFile__Init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0028b7f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_save_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__SaveFile__free)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__LayFile__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0028b830(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_save_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__SaveFile__free)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__LayFile__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 Tz__SaveFile__Init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0028b870: definition moved into src/anon/unit_00288b00.cpp

u32 Tz__SaveFile__free(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0028b8a0: definition moved into src/anon/unit_00288b00.cpp

u32 duplicate_unplaced_0028c170(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139510)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0028cc40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = r4;
    if (r4 != 0u) {
        r15 = (u32)(0x0036u << 16);
        r4 = *(volatile u32*)((u32)r15 + (s32)(-3080));
        r14 = *(volatile u32*)((u32)r4 + (s32)(0));
        r15 = *(volatile u32*)((u32)r14 + (s32)(4));
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
}

u32 duplicate_unplaced_0028d0f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
    r15 = (u32)&dk_sprite_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239700)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&tz_light_cur_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))lightcur_init_fields)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0028d140(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
    r15 = (u32)&dk_sprite_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239700)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&tz_light_cur_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))lightcur_init_fields)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0028d708(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138d48)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001395f8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_0028dfe8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r4 + (s32)(56)) = 0u;
    r15 = (u32)((s32)r15 + (-3008));
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
}

u32 entry380_by_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0028e4c8: moved to src/anon/unit_0028c878.cpp

u32 entry_ptr_large(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0028e510: moved to src/anon/unit_0028c878.cpp

u32 multiseq_get_seq_byte160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0028e678: moved to src/anon/unit_0028c878.cpp

u32 duplicate_unplaced_0028e6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (380));
    r4 = *(volatile u32*)((u32)r17 + (s32)(56));
    r4 = (u32)(r4 + r16);
    r5 = *(volatile u32*)((u32)r4 + (s32)(276));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239d30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)(r2 & 0x00ffu);
    return r2;
}

u32 duplicate_unplaced_0028e710(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(48)) = r17;
    return r2;
}

u32 multiseq_set_seq_field178(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0028e748: moved to src/anon/unit_0028c878.cpp

u32 multiseq_get_seq(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0028e798: moved to src/anon/unit_0028c878.cpp

u32 multiseq_set_pos(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0028e7d8: moved to src/anon/unit_0028c878.cpp

u32 Tz__MultiSeq__setOffsetPos(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0028e870: moved to src/anon/unit_0028c878.cpp

u32 duplicate_unplaced_0028eab8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = (u32)((s32)r5 + (24));
    r17 = r4;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023aa18)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(36)) = r2;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023aa38)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r17 + (s32)(40)) = r2;
    return r2;
}

u32 duplicate_unplaced_0028fb28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r2 = 0u;
    r16 = r4;
    r4 = r5;
    if ((s32)r5 >= 0) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MESSAGE__Get)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028fb68)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void func_0028fb68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0028fb68: moved to src/anon/unit_0028f1e0.cpp

u32 duplicate_unplaced_00290870(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_menu_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__MenuFile__free)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002909f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = r5;
    r5 = r6;
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170518)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00290a10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r17 = r4;
    r4 = r5;
    r16 = r6;
    r5 = (u32)((s32)0u + (-1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001708f8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r6 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__MenuFile__buildData)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r17 + (s32)(16)) = (u8)r15;
    return r2;
}

u32 duplicate_unplaced_00290a60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170950)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u8*)((u32)r16 + (s32)(16)) = (u8)0u;
    *(volatile u32*)((u32)r16 + (s32)(4)) = 0u;
    return r2;
}

u32 duplicate_unplaced_00292550(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)0u + (5100));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00292690)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002925c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00103eb0)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r6 = (u32)(0x0002u << 16);
    r7 = (u32)(0x0029u << 16);
    r5 = 0u;
    r7 = (u32)((s32)r7 + (9736));
    r6 = (u32)(r6 | 0x22e0u);
    r8 = (u32)((s32)0u + (4096));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__create_thread)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0029u << 16);
    r15 = (u32)((s32)r15 + (9760));
    *(volatile u32*)((u32)r2 + (s32)(48)) = r15;
    return r2;
}

u32 duplicate_unplaced_00292a58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u16*)((u32)r14 + (s32)(-2856)) = (u16)0u;
    r5 = 0u;
    r6 = *(volatile u32*)((u32)r15 + (s32)(-2884));
    r15 = (u32)(0x0036u << 16);
    r6 = (u32)(r6 << 4);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-2860));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))memset)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())unitload_reset_requests)();
}

u32 duplicate_unplaced_00293b70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_00103eb0)();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r5 = (u32)(0x0029u << 16);
    r5 = (u32)((s32)r5 + (15112));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))TASK_MANAGER__hasTask)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00293d80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = r4;
    r4 = (u32)((s32)0u + (5100));
    if (r15 != 0u) r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00292690)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_00293f78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = r4;
    if (r4 != 0u) {
        r15 = (u32)(0x0036u << 16);
        r4 = *(volatile u32*)((u32)r15 + (s32)(-2704));
        r14 = *(volatile u32*)((u32)r4 + (s32)(0));
        r15 = *(volatile u32*)((u32)r14 + (s32)(4));
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
}

u32 duplicate_unplaced_00293fc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-2700));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00290940)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00293db8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-2700));
    r5 = r2;
    r6 = (u32)((s32)0u + (43));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__MenuFile__buildData)(r4, r5, r6, r7, r8, r9, r10, r11);
}


u32 duplicate_unplaced_002943b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r13 = (u32)(*(volatile u16*)((u32)r4 + (s32)(4)));
    r15 = (u32)(0x0036u << 16);
    r12 = *(volatile u32*)((u32)r15 + (s32)(-2696));
    r14 = (u32)(r13 >> 5);
    r14 = (u32)(r14 << 2);
    r13 = (u32)(r13 & 0x001fu);
    r14 = (u32)(r14 + r12);
    r15 = (u32)((s32)0u + (1));
    r2 = *(volatile u32*)((u32)r14 + (s32)(0));
    r15 = (u32)(r15 << (r13 & 31));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}


u32 duplicate_unplaced_00295228(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r4;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r2 + (16));
    r4 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__JmWorldSel__GetCur2Idx)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)(r2 << 4);
    r2 = (u32)(r2 + r16);
    r2 = (u32)(s32)(*(volatile s8*)((u32)r2 + (s32)(0)));
    return r2;
}

u32 duplicate_unplaced_002954e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())Tz__JmWorldSel__GetId2Info)();
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002941a8)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002956c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r4;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r16 = (u32)((s32)r2 + (16));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__JmWorldSel__GetCur2Idx)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)(r2 << 4);
    r16 = (u32)(r16 + r2);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002941a8)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00296fa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00103570)();
    r5 = r2;
    r4 = (u32)((s32)0u + (520));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001063c0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-2668)) = r2;
    return r2;
}

u32 func_002983d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002983d8: definition moved into src/anon/unit_002982f0.cpp

u32 duplicate_unplaced_00299238(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (17304));
    r5 = (u32)((s32)0u + (3));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00299260(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r2 = (u32)(r2 ^ 0x0004u);
    r15 = (u32)((s32)0u + (18649));
    r4 = (u32)((s32)0u + (18648));
    r5 = 0u;
    if (r2 != 0u) r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00276c50)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 jmdic_info3_entry(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0029da68: definition moved into src/anon/unit_0029d008.cpp

u32 duplicate_unplaced_0029df98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (17304));
    r5 = (u32)((s32)0u + (3));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0029e050(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (18528));
    r5 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0029e0d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (18528));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0029e148(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (18528));
    r5 = (u32)((s32)0u + (5));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0029e258(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002766d0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (1));
    r15 = (u32)((s32)0u + (408));
    r5 = (u32)((s32)0u + (9));
    r4 = (u32)(r2 + r16);
    r4 = (u32)((s32)r4 + (17304));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028dac8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0029e2f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002766d0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (1));
    r15 = (u32)((s32)0u + (408));
    r4 = (u32)(r2 + r16);
    r4 = (u32)((s32)r4 + (17304));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk_obj2d_is_registered)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0029e3a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002766d0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (1));
    r15 = (u32)((s32)0u + (408));
    r5 = (u32)((s32)0u + (8));
    r4 = (u32)(r2 + r16);
    r4 = (u32)((s32)r4 + (17304));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0028da70)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0029e3e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00292630)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())Tz__JmDic__CrearCharaObj)();
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)(r16 << 16);
    r5 = (u32)(s32)(*(volatile s8*)((u32)r15 + (s32)(-3544)));
    r4 = (u32)((s32)r4 >> 16);
    r15 = (u32)(0x0036u << 16);
    r5 = (u32)(r5 ^ 0x0001u);
    *(volatile u16*)((u32)r15 + (s32)(-2634)) = (u16)r16;
    r5 = ((u32)r5 < 0x00000001u);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00293c40)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())func_002925c0)();
}

u32 duplicate_unplaced_002a01c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (4));
    r16 = (u32)(r16 << 3);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)((s32)r2 + (16));
    r2 = (u32)(r2 + r16);
    return r2;
}

u32 duplicate_unplaced_002a0360(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)(0x0036u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-2608));
    r16 = (u32)(s32)(*(volatile s8*)((u32)r14 + (s32)(0)));
    r2 = ((u32(*)())func_00276c18)();
    r16 = ((u32)0u < (u32)r16);
    r15 = r2;
    r2 = (u32)((s32)0u + (1));
    if (r15 == 0u) r2 = r16;
    return r2;
}

u32 duplicate_unplaced_002a03a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r2 = (u32)(r2 ^ 0x0018u);
    r15 = (u32)((s32)0u + (18669));
    r4 = (u32)((s32)0u + (18668));
    r5 = 0u;
    if (r2 != 0u) r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00276c50)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 jmdiagram_info3_entry(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002a1bc0: definition moved into src/anon/unit_002a0908.cpp

u32 duplicate_unplaced_002a43d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())YS__JIGSAW__is_get)();
    return r2;
}

u32 duplicate_unplaced_002a6368(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (6));
    r16 = (u32)(r16 << 3);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)((s32)r2 + (16));
    r2 = (u32)(r2 + r16);
    return r2;
}

u32 duplicate_unplaced_002a65a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r2 = (u32)(r2 ^ 0x0025u);
    r15 = (u32)((s32)0u + (19200));
    r4 = (u32)((s32)0u + (18680));
    r5 = 0u;
    if (r2 != 0u) r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00276c50)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002a7f20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (7));
    r16 = (u32)(r16 << 3);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)((s32)r2 + (16));
    r2 = (u32)(r2 + r16);
    return r2;
}

u32 duplicate_unplaced_002a8920(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001d56c8)();
    r2 = (u32)(*(volatile u8*)((u32)r2 + (s32)(0)));
    r2 = ((u32)r2 < 0x00000002u);
    r2 = (u32)(r2 ^ 0x0001u);
    return r2;
}

u32 duplicate_unplaced_002a92a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (8));
    r16 = (u32)(r16 << 4);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)((s32)r2 + (16));
    r2 = (u32)(r2 + r16);
    return r2;
}

u32 duplicate_unplaced_002a9ce8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r2 = ((u32(*)())func_00103570)();
    r5 = r2;
    r4 = (u32)((s32)0u + (2408));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001063c0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = r2;
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))clear_fixed_blocks)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-2544)) = r16;
    return r2;
}

u32 duplicate_unplaced_002a9d68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = (u32)((s32)r2 + (19512));
    return r2;
}

u32 duplicate_unplaced_002b3420(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())Tz__JmPuzzle__GetImageInfo)();
    r4 = (u32)(*(volatile u8*)((u32)r2 + (s32)(2)));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Tz__JmNewInfo__SetPuzzlePieceFlg)(r4, r5, r6, r7, r8, r9, r10, r11);
}


void slot8_store_pair(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002b60e8: definition moved into src/anon/unit_002b60e8.cpp

u32 entry_ptr_12(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002b6118: definition moved into src/anon/unit_002b60e8.cpp

u32 duplicate_unplaced_002b6530(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    if (r4 == 0u) {
        r15 = (u32)(0x0036u << 16);
        r4 = *(volatile u32*)((u32)r15 + (s32)(-2340));
    }
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00290a60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002b9e80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = 0u;
    r16 = (u32)(0x01e3u << 16);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_cmd50)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (-23536));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SE_BANK__setFieldMode)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SE_BANK__clearField)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())se_bank_reset_slots_2_3)();
    r2 = ((u32(*)())func_002ba390)();
    return ((u32(*)())SOUND__worldInit)();
}

u32 duplicate_unplaced_002ba0b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r6 = r4;
    r5 = (u32)&sound_seb_filename_fmt;
    r16 = (u32)&sound_seb_filename_buf;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))strlen)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_002ba0f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r6 = r4;
    r5 = (u32)&sound_wave_filename_fmt;
    r16 = (u32)&sound_wave_filename_buf;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))strlen)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_002ba140(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r16 = r5;
    r17 = r4;
    r18 = r6;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SOUND__destroyIopVoiceBank)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r5 = r16;
    r6 = r18;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_iop_voice_transfer)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ba1b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17, r18;
    r16 = r5;
    r17 = r4;
    r18 = r6;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SOUND__destroySeBank)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r17;
    r5 = r16;
    r6 = r18;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_se_transfer)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ba200(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())transfer_is_busy)();
    return r2;
}

u32 duplicate_unplaced_002ba368(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(5860)) = (u8)r14;
    r4 = (u32)((s32)0u + (9));
    r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002ba2e8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ba390(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)((s32)0u + (9));
    *(volatile u8*)((u32)r15 + (s32)(5860)) = (u8)0u;
    r5 = (u32)((s32)0u + (60));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sound_se_fade_bank2)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ba8a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_bgm_stop)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_bgm_stop)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (-100));
    r5 = (u32)((s32)0u + (-1));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_se_stop)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())func_002baa60)();
    return ((u32(*)())ssl_pcm_stop)();
}

u32 duplicate_unplaced_002ba948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = 0u;
    r5 = (u32)((s32)0u + (12288));
    r6 = (u32)((s32)0u + (240));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_bgm_fade)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)0u + (1));
    r5 = (u32)((s32)0u + (12288));
    r6 = (u32)((s32)0u + (240));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_bgm_fade)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 SOUND__pushState10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002ba978: definition moved into src/anon/unit_002b9ab8.cpp

void se3d_set_distance_scale(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002bb0c8: definition moved into src/anon/unit_002bb070.cpp

u32 se3d_node_init_se(u32 a0, u32 a1);  // 0x002bb228: definition moved into src/anon/unit_002bb070.cpp

u32 se3d_node_init_event_se(u32 a0, u32 a1);  // 0x002bb270: definition moved into src/anon/unit_002bb070.cpp

u32 duplicate_unplaced_002bbde0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(5876)) = 0u;
    r14 = (u32)((s32)0u + (1));
    r4 = (u32)((s32)0u + (100));
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(5864)) = r14;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))se3d_set_distance_scale)(r4, r5, r6, r7, r8, r9, r10, r11);
    r13 = (u32)(0x01e3u << 16);
    r15 = (u32)((s32)r13 + (-21888));
    *(volatile u32*)((u32)r13 + (s32)(-21888)) = 0u;
    r12 = (u32)(0x01e3u << 16);
    *(volatile u32*)((u32)r15 + (s32)(4)) = 0u;
    r14 = (u32)((s32)r12 + (-21880));
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r12 + (s32)(-21880)) = 0u;
    return ((u32(*)())func_002bc798)();
}

u32 duplicate_unplaced_002bc458(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())se3d_set_distance_scale)();
}

u32 duplicate_unplaced_002bd188(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = (u32)((s32)0u + (2));
    r16 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_clear_bank)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))ssl_clear_bank)(r4, r5, r6, r7, r8, r9, r10, r11);
    return ((u32(*)())func_002b6ab8)();
}

u32 duplicate_unplaced_002bd230(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0036u << 16);
    r2 = *(volatile u32*)((u32)r15 + (s32)(6104));
    *(volatile u32*)((u32)r15 + (s32)(6104)) = r4;
    r2 = (u32)(r2 ^ r4);
    r2 = ((u32)r2 < 0x00000001u);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(6108)) = r5;
    return r2;
}

u32 duplicate_unplaced_002bd260(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r6 = r4;
    r5 = (u32)&bgm_music_path_fmt;
    r16 = (u32)&bgm_music_path_buf;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))strlen)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

u32 sound_get_bgm_wave_filename(u32 a0);  // 0x002bd2a8: definition moved into src/anon/unit_002bc978.cpp

u32 duplicate_unplaced_002bd2f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)(*(volatile u16*)((u32)r4 + (s32)(6)));
    *(volatile u32*)((u32)r5 + (s32)(0)) = r4;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sound_get_bgm_wave_filename)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002bd538(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(6116)) = 0u;
    r2 = ((u32(*)())ssl_get_iop_buffer)();
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(6112)) = r2;
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(6120)) = (u8)r14;
    return r2;
}

u32 duplicate_unplaced_002bd730(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(6128)) = r4;
    r8 = r7;
    r7 = r6;
    r15 = (u32)(0x0036u << 16);
    r6 = (u32)((s32)0u + (64));
    r4 = *(volatile u32*)((u32)r15 + (s32)(6124));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))voice_stream_setup)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002bd788(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(0x0036u << 16);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r14 + (s32)(6124)) = r4;
    *(volatile u8*)((u32)r15 + (s32)(6136)) = (u8)0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))voice_stream_reset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0033u << 16);
    r6 = (u32)(0x0005u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18148));
    r7 = (u32)(0x002cu << 16);
    r7 = (u32)((s32)r7 + (-10128));
    r5 = 0u;
    r6 = (u32)(r6 | 0xcc60u);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(6132)) = r2;
    return r2;
}

u32 duplicate_unplaced_002be568(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002baa60)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = *(volatile u32*)((u32)r17 + (s32)(104));
    r6 = r16;
    r5 = (u32)((s32)0u + (-1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r2 + (s32)(12));
    r6 = (u32)((s32)0u + (16383));
    r4 = *(volatile u32*)((u32)r2 + (s32)(8));
    r7 = (u32)((s32)0u + (64));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SOUND__voicePlay)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002be770(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (4));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__BTLOBJ__ctor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r13 = *(volatile u32*)((u32)r16 + (s32)(1416));
    r14 = (u32)(0x4000u << 16);
    r15 = (u32)(0x0036u << 16);
    r13 = (u32)(r13 | r14);
    r15 = (u32)((s32)r15 + (6160));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(1416)) = r13;
    return r2;
}

u32 duplicate_unplaced_002be7b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (4));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__BTLOBJ__ctor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r13 = *(volatile u32*)((u32)r16 + (s32)(1416));
    r14 = (u32)(0x4000u << 16);
    r15 = (u32)(0x0036u << 16);
    r13 = (u32)(r13 | r14);
    r15 = (u32)((s32)r15 + (6160));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(1416)) = r13;
    return r2;
}

u32 worldmap__Manager__read(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002bea60: definition moved into src/anon/unit_002be020.cpp

u32 duplicate_unplaced_002beb90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0034u << 16);
    r5 = (u32)&wm_ws_path_fmt;
    r16 = (u32)(0x01e3u << 16);
    r6 = *(volatile u32*)((u32)r15 + (s32)(-13580));
    r16 = (u32)((s32)r16 + (-17344));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sprintf)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_002bee58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r15 = (u32)&worldmap_message_widget_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r13 = *(volatile u32*)((u32)r4 + (s32)(36));
    r15 = *(volatile u32*)((u32)r13 + (s32)(0));
    r14 = *(volatile u32*)((u32)r15 + (s32)(12));
    r4 = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&menu_widget_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002beea8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r15 = (u32)&worldmap_message_widget_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r13 = *(volatile u32*)((u32)r4 + (s32)(36));
    r15 = *(volatile u32*)((u32)r13 + (s32)(0));
    r14 = *(volatile u32*)((u32)r15 + (s32)(12));
    r4 = r13;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r14)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&menu_widget_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002bef78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    u64 stk_p0 = 0, stk_p16 = 0;
    stk_p0 = (u64)r5;
    stk_p16 = (u64)r6;
    r4 = *(volatile u32*)((u32)r4 + (s32)(36));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(16));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002bf618(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(2808));
    r4 = (u32)(*(volatile u8*)((u32)r15 + (s32)(4)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))table_entry_ptr_b)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worldmap__Symbol__setState)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002bfaf0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)((s32)0u + (12));
    *(volatile u32*)((u32)r15 + (s32)(6736)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c11a8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-5816));
    r13 = *(volatile u32*)((u32)r14 + (s32)(2880));
    r15 = *(volatile u32*)((u32)r13 + (s32)(44));
    r14 = (u32)((s32)0u + (-2));
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r13 + (s32)(44)) = r15;
    r2 = ((u32(*)())func_00197780)();
    r2 = ((u32(*)())YS__EVENT__LayerOn)();
    r4 = (u32)((s32)0u + (201));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139858)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002bfb40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)((s32)0u + (12));
    *(volatile u32*)((u32)r15 + (s32)(6736)) = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c11a8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(-5816));
    r13 = *(volatile u32*)((u32)r14 + (s32)(2880));
    r15 = *(volatile u32*)((u32)r13 + (s32)(44));
    r14 = (u32)((s32)0u + (-2));
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r13 + (s32)(44)) = r15;
    r2 = ((u32(*)())func_00197780)();
    r2 = ((u32(*)())YS__EVENT__LayerOn)();
    r4 = (u32)((s32)0u + (201));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00139858)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c0448(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(6768)) = 0u;
    r15 = (u32)&worldmap_camera_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c0700(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_002c6218)();
    r4 = r2;
    r5 = (u32)((s32)0u + (1));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worldmap__CameraManager__remove)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c1990(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = r5;
    r5 = (u32)((s32)0u + (59));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c1a58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worldmap__Obj__ctor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(1420));
    r15 = (u32)&worldmap_gumi_vtable;
    *(volatile u32*)((u32)r16 + (s32)(2788)) = 0u;
    r14 = (u32)(r14 | 0x0001u);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(1420)) = r14;
    *(volatile u8*)((u32)r16 + (s32)(2792)) = (u8)0u;
    return r2;
}

u32 duplicate_unplaced_002c1aa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worldmap__Obj__ctor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(1420));
    r15 = (u32)&worldmap_gumi_vtable;
    *(volatile u32*)((u32)r16 + (s32)(2788)) = 0u;
    r14 = (u32)(r14 | 0x0001u);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(1420)) = r14;
    *(volatile u8*)((u32)r16 + (s32)(2792)) = (u8)0u;
    return r2;
}

u32 duplicate_unplaced_002c1b48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = (u32)((s32)0u + (1));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016c008)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c1c50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002c1b48)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001c2b58)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worldmap__Gumi__setState)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c22b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01e3u << 16);
    r8 = (u32)(0x0032u << 16);
    r5 = *(volatile u32*)((u32)r15 + (s32)(-17152));
    r8 = (u32)((s32)r8 + (19376));
    r7 = (u32)((s32)0u + (16));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = (u32)((s32)r5 + (8));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bsearch)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002c23d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())func_00274ea0)();
}

u32 func_002c2458(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = (u32)(0x0036u << 16);
    r2 = ((u32(*)())func_00274f50)();
    r2 = ((u32(*)())func_0028ca78)();
    r2 = ((u32(*)())func_0028c4f8)();
    r2 = ((u32(*)())func_00288b78)();
    r2 = ((u32(*)())func_00103748)();
    r4 = *(volatile u32*)((u32)r16 + (s32)(7176));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170c00)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(7176)) = 0u;
    return r2;
}

u32 duplicate_unplaced_002c5418(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)(0x0033u << 16);
    r6 = (u32)(0x0004u << 16);
    r7 = (u32)(0x002cu << 16);
    r16 = r4;
    r7 = (u32)((s32)r7 + (21448));
    r4 = *(volatile u32*)((u32)r15 + (s32)(-18068));
    r5 = 0u;
    r6 = (u32)(r6 | 0x93e0u);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00102788)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r2 + (s32)(4)) = r16;
    return r2;
}

u32 dk__WM_EXIT__WM_EXIT(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002c54c8: definition moved into src/anon/unit_002c53c8.cpp

u32 dk__WM_OBJ__WM_OBJ_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002c5508: definition moved into src/anon/unit_002c53c8.cpp

u32 dk__WM_OBJ__WM_OBJ(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002c5558: definition moved into src/anon/unit_002c53c8.cpp

void duplicate_unplaced_002c5628(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r13 = *(volatile u32*)((u32)r4 + (s32)(264));
    r15 = (u32)((s32)0u + (-3));
    r12 = *(volatile u32*)((u32)r4 + (s32)(268));
    r14 = (u32)((s32)0u + (-65));
    r13 = (u32)(r13 & r15);
    r15 = (u32)((s32)0u + (-257));
    r13 = (u32)(r13 & r14);
    r12 = (u32)(r12 & r15);
    *(volatile u32*)((u32)r4 + (s32)(264)) = r13;
    *(volatile u32*)((u32)r4 + (s32)(268)) = r12;
}

u32 duplicate_unplaced_002c58c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001780d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (47));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(2872));
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worldmap__ObjCamera__create)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c5f48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b9c28)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c5f60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b9c58)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c6158(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)((s32)0u + (26000));
    r15 = (u32)(0x002cu << 16);
    *(volatile u32*)((u32)r4 + (s32)(4)) = r14;
    r15 = (u32)((s32)r15 + (25472));
    *(volatile u32*)((u32)r4 + (s32)(8)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worldmap__CameraManager__initialize)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002c9ed8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&D_003757e0;
    r16 = (u32)((s32)r4 + (188));
    r14 = *(volatile u32*)((u32)r4 + (s32)(9612));
    r14 = (u32)(r14 << 1);
    r4 = r16;
    r14 = (u32)(r14 + r15);
    r5 = (u32)(s32)(*(volatile s16*)((u32)r14 + (s32)(0)));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00138c10)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (-1));
    *(volatile u32*)((u32)r16 + (s32)(392)) = r15;
    return r2;
}

u32 duplicate_unplaced_002cb0c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(7760)) = 0u;
    r15 = (u32)&worldmap_camera_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002cb160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_002c6218)();
    r4 = r2;
    r5 = (u32)((s32)0u + (2));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))worldmap__CameraManager__remove)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002cb708(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(128));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)(0x01e3u << 16);
    r5 = r16;
    r4 = (u32)((s32)r4 + (-16872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))list_remove_by_ptr)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002ceaa8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mini_game_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__release_work)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(8032)) = 0u;
    r4 = r16;
    *(volatile u8*)((u32)r16 + (s32)(88)) = (u8)0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002cef58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(8032));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002cec08)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 obj_init_field1416_bit800(u32 a0);  // 0x002cfeb0: definition moved into src/anon/unit_002cf260.cpp

u32 duplicate_unplaced_002cff00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001b3b70)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r4 = (u32)((s32)r16 + (2800));
    r15 = (u32)((s32)r15 + (8136));
    r5 = 0u;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002cf268)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(1416));
    r14 = (u32)(0x0800u << 16);
    r4 = r16;
    r15 = (u32)(r15 | r14);
    *(volatile u32*)((u32)r16 + (s32)(1416)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__clear_fields)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002cff50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (2800));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002cf2d0)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(2828)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(2804)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(2808)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(2812)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(2816)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(2820)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(2824)) = 0u;
    return r2;
}

u32 duplicate_unplaced_002cff98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002cffe0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d0028(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 func_002d00a0(u32 a0);  // 0x002d00a0: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGPlayer__MGPlayer_2(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d0ea8: definition moved into src/anon/unit_002cf260.cpp

u32 duplicate_unplaced_002d0ef0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r8 = r7;
    r7 = r6;
    r6 = (u32)((s32)0u + (11));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PLAYER__ctor_b)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_player_vtable;
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = r16;
    *(volatile u32*)((u32)r14 + (s32)(8272)) = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__UNIT__SetPlayer)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d1270(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r4 = (u32)((s32)0u + (336));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r6 = r17;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGOarashi__MGOarashi)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d17f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_oarashi_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MiniGame__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d1818(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_oarashi_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MiniGame__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d1840(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MiniGame__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d2058(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGOarashi__set_flag88)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d2a08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_oarashi_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d2a30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_oarashi_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d2a58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d4200(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (1));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002d2948)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_oarashi_piglet_vtable;
    r4 = (u32)((s32)r16 + (3208));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__IntervalVoice__IntervalVoice)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d47a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_piglet_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (3208));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))to_2e7458)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGOarashiGimObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d47e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_piglet_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (3208));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))to_2e7458)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGOarashiGimObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d4828(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_piglet_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (3208));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))to_2e7458)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGOarashiGimObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d5d10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (1));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_oarashi_po_vtable;
    r4 = (u32)((s32)r16 + (2872));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__IntervalVoice__IntervalVoice)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d5d50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (1));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_oarashi_po_vtable;
    r4 = (u32)((s32)r16 + (2872));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__IntervalVoice__IntervalVoice)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d5dd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))to_2e7458)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d5e10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2872));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))to_2e7458)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002d6990(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (1));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_oarashi_balloon_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002d69c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (1));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_oarashi_balloon_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002d6aa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_oarashi_balloon_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d6ac8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_oarashi_balloon_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002d6af0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_balloon_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002daa50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (3));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_hachimitsu_gim_obj_vtable;
    r4 = (u32)((s32)r16 + (2800));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r5 = (u32)((s32)0u + (1));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__LFlag__set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002daa98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (3));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_hachimitsu_gim_obj_vtable;
    r4 = (u32)((s32)r16 + (2800));
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r5 = (u32)((s32)0u + (1));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__LFlag__set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002dab08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002dab30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002dac50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (3));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r16 + (s32)(2836)) = 0u;
    r15 = (u32)((s32)r15 + (10184));
    *(volatile u8*)((u32)r16 + (s32)(2840)) = (u8)0u;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r16 + (2800));
    *(volatile u32*)((u32)r16 + (s32)(2844)) = 0u;
    r5 = (u32)((s32)0u + (1));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__LFlag__set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002daca0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (3));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r16 + (s32)(2836)) = 0u;
    r15 = (u32)((s32)r15 + (10184));
    *(volatile u8*)((u32)r16 + (s32)(2840)) = (u8)0u;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r16 + (2800));
    *(volatile u32*)((u32)r16 + (s32)(2844)) = 0u;
    r5 = (u32)((s32)0u + (1));
    r6 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__LFlag__set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002dacf0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_gopher_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002dad18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_gopher_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002dad40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_gopher_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002db4b0: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGHachimitsuPod__MGHachimitsuPod(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002db4f0: definition moved into src/anon/unit_002da040.cpp

u32 duplicate_unplaced_002db530(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_yukidama_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002db558(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_yukidama_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002db580(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_yukidama_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002db680(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGHachimitsuYukidama__MGHachimitsuYukidama)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002db6b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGHachimitsuYukidama__MGHachimitsuYukidama)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002db6e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGHachimitsuYukidama__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002db708(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGHachimitsuYukidama__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002db730(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGHachimitsuYukidama__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002db7d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ___OVR_exec)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(*(volatile u8*)((u32)r16 + (s32)(568)));
    r4 = r16;
    r5 = (u32)((s32)0u + (-1));
    r15 = (u32)(r15 & 0x0001u);
    if (r15 != 0u) r5 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGHachimitsuPod__set_run_effect)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002db808(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (3));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)((s32)0u + (-1));
    r15 = (u32)((s32)r15 + (10504));
    *(volatile u32*)((u32)r16 + (s32)(2836)) = r14;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r16 = (u32)((s32)r16 + (2976));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__IntervalVoice__IntervalVoice)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002db858(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (3));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)((s32)0u + (-1));
    r15 = (u32)((s32)r15 + (10504));
    *(volatile u32*)((u32)r16 + (s32)(2836)) = r14;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r16 = (u32)((s32)r16 + (2976));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__IntervalVoice__IntervalVoice)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002db8a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2976));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))to_2e7458)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002db8e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2976));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))to_2e7458)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002db928(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2976));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))to_2e7458)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002dc278(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r4 = (u32)(0u | 0x80a0u);
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r6 = r17;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGJump__MGJump)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002dc708(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (256));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))in_even_range)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MiniGame__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002dc748(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (256));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))in_even_range)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MiniGame__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002dc788(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (256));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))in_even_range)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MiniGame__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002dd6d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGPlayer__MGPlayer_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_jump_player_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002dd700(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGPlayer__MGPlayer_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_jump_player_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002ddb58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_jump_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002ddb80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ddbd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())func_002d00a0)();
}

u32 duplicate_unplaced_002de750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = 0u;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002de788(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = 0u;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_field1416_bit800)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_002de7c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002de7e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002de810(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGObj__dtor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002df140(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(8032));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MGJump__get_cord)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e0bb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (240));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MG_ALEscape__MG_ALEscape)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e1f40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (320));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ti__MG_EHSidecar__MG_EHSidecar)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e3ad8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0018b1b8)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_002e3c70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0018ac80)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_002e3ca8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__NPC__set_option_flag)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e5f70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (16));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))clear_quads_set_flags)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (288));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))clear_quads_set_flags)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u64*)((u32)r16 + (s32)(560)) = (u64)0u;
    *(volatile u32*)((u32)r16 + (s32)(544)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(548)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(552)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(556)) = 0u;
    return r2;
}

void duplicate_unplaced_002e7500(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x01e3u << 16);
    r14 = (u32)((s32)r15 + (-16640));
    *(volatile u32*)((u32)r15 + (s32)(-16640)) = 0u;
    *(volatile u32*)((u32)r14 + (s32)(4)) = 0u;
}

u32 duplicate_unplaced_002e7738(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))editsave_flag_ctor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))editsave_state_ctor_b)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ts__EDITSAVE__init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e7768(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))editsave_flag_ctor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))editsave_state_ctor_b)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ts__EDITSAVE__init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

// 002e77a8: moved to src/anon/unit_002e7658.cpp

u32 duplicate_unplaced_002e7850(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())func_001058e8)();
    r2 = (u32)((s32)r2 + (21920));
    return r2;
}

u32 duplicate_unplaced_002e7b10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__PRIZE__Appear)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e7b48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (43));
    r4 = *(volatile u32*)((u32)r15 + (s32)(-5816));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e7b68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (46));
    r4 = *(volatile u32*)((u32)r15 + (s32)(-5816));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e7be0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ts__TARGET_SEARCHER__init)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e7c00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ts__TARGET_SEARCHER__reset)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e7cd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__stop_end)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e8070(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002e9cb8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e80b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r4 + (s32)(4));
    r5 = *(volatile u32*)((u32)r15 + (s32)(0));
    r4 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00190878)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e80e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__forceWarp)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e8138(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__setWarpLevel)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e82b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = 0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00194648)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e82d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__detach_camera)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e8318(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = (u32)((s32)0u + (50));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e8338(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = (u32)((s32)0u + (52));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e8358(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = (u32)((s32)0u + (57));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e83e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SPECIAL_COMMAND__set_entry_488)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e86a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = (u32)((s32)0u + (19));
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e8c10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ts__FLARE__Free)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002e8f58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn_friend_exchange_cf4)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_002e90a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__disableSystemWishDir)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_002e98b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r12, r13, r14, r15;
    r12 = (u32)(0x01e3u << 16);
    r15 = (u32)(0x01e3u << 16);
    r14 = *(volatile u32*)((u32)r12 + (s32)(-16476));
    r13 = *(volatile u32*)((u32)r15 + (s32)(-16480));
    r14 = (u32)((s32)r14 + (-1));
    *(volatile u32*)((u32)r12 + (s32)(-16476)) = r14;
    r4 = (u32)(r4 - r13);
    r4 = (u32)((s32)r4 >> 6);
    r15 = *(volatile u32*)((u32)r13 + (s32)(2040));
    r14 = (u32)(r15 << 2);
    r15 = (u32)((s32)r15 + (1));
    r14 = (u32)(r14 + r13);
    *(volatile u32*)((u32)r13 + (s32)(2040)) = r15;
    *(volatile u32*)((u32)r14 + (s32)(1920)) = r4;
}

u32 duplicate_unplaced_002e9c98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r5 + (s32)(0));
    r6 = *(volatile u32*)((u32)r5 + (s32)(4));
    r5 = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ts__TARGET_SEARCHER__add)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_002e9fb8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r14 = *(volatile u32*)((u32)r4 + (s32)(4));
    r5 = (u32)(r5 & 0x00ffu);
    r15 = (u32)(0xfffeu << 16);
    r5 = ((u32)0u < (u32)r5);
    r15 = (u32)(r15 | 0xffffu);
    r5 = (u32)(r5 << 16);
    r14 = (u32)(r14 & r15);
    r14 = (u32)(r14 | r5);
    *(volatile u32*)((u32)r4 + (s32)(4)) = r14;
}

void duplicate_unplaced_002ea2d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)((s32)0u + (1));
    r15 = (u32)((s32)r15 + (13328));
    *(volatile u32*)((u32)r4 + (s32)(4)) = r14;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r15 = (u32)((s32)0u + (385));
    *(volatile u32*)((u32)r4 + (s32)(8)) = r15;
}

u32 duplicate_unplaced_002eaa70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r4 = r5;
    r16 = r5;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = *(volatile u32*)((u32)r16 + (s32)(264));
    r14 = (u32)(0x0800u << 16);
    r15 = (u32)(r15 | r14);
    *(volatile u32*)((u32)r16 + (s32)(264)) = r15;
    return r2;
}

u32 duplicate_unplaced_002eaaf0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__prepare_jump_height)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (44));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ead20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r13 = *(volatile u32*)((u32)r14 + (s32)(36));
    r6 = (u32)((s32)0u + (43));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r13)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002eb4b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__prepare_jump_height)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (256));
    *(volatile u32*)((u32)r16 + (s32)(256)) = r15;
    r4 = r16;
    r5 = (u32)((s32)0u + (49));
    r15 = (u32)((s32)0u + (257));
    *(volatile u32*)((u32)r16 + (s32)(260)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ecdb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r13 = *(volatile u32*)((u32)r14 + (s32)(36));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r13)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002ecdf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r4 = (u32)((s32)r5 + (272));
    r5 = (u32)((s32)0u + (60));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00195858)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(0));
    r4 = r16;
    r15 = *(volatile u32*)((u32)r14 + (s32)(36));
    r5 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002ece48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r4 = (u32)((s32)r5 + (272));
    r5 = (u32)((s32)0u + (63));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00195858)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(0));
    r4 = r16;
    r15 = *(volatile u32*)((u32)r14 + (s32)(36));
    r5 = r17;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002ed438(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r4 = (u32)((s32)0u + (2560));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001050d8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = r2;
    r4 = (u32)((s32)0u + (1475));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016e920)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = r2;
    r6 = (u32)((s32)0u + (256));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ts__TRINITY_SHOT_OBJ__ctor_2)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ed508(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r6;
    r6 = r7;
    r5 = *(volatile u32*)((u32)r5 + (s32)(2548));
    r16 = r4;
    r7 = r8;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_from_src)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(80)) = r17;
    r4 = (u32)((s32)r16 + (100));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00190128)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(120)) = 0u;
    return r2;
}

u32 duplicate_unplaced_002ed558(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r6;
    r6 = r7;
    r5 = *(volatile u32*)((u32)r5 + (s32)(2548));
    r16 = r4;
    r7 = r8;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))obj_init_from_src)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(80)) = r17;
    r4 = (u32)((s32)r16 + (100));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00190128)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(120)) = 0u;
    return r2;
}

void duplicate_unplaced_002edf28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r4 + (s32)(4)) = 0u;
    r15 = (u32)((s32)r15 + (14304));
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)((s32)0u + (128));
    *(volatile u32*)((u32)r4 + (s32)(8)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(16)) = 0u;
    r15 = (u32)((s32)r4 + (24));
    *(volatile u32*)((u32)r4 + (s32)(20)) = 0u;
    *(volatile u8*)((u32)r4 + (s32)(24)) = (u8)r14;
    *(volatile u8*)((u32)r15 + (s32)(3)) = (u8)r14;
    *(volatile u8*)((u32)r15 + (s32)(1)) = (u8)r14;
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)r14;
    *(volatile u32*)((u32)r4 + (s32)(28)) = 0u;
}

void duplicate_unplaced_002edf68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r4 + (s32)(4)) = 0u;
    r15 = (u32)((s32)r15 + (14304));
    *(volatile u32*)((u32)r4 + (s32)(12)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)((s32)0u + (128));
    *(volatile u32*)((u32)r4 + (s32)(8)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(16)) = 0u;
    r15 = (u32)((s32)r4 + (24));
    *(volatile u32*)((u32)r4 + (s32)(20)) = 0u;
    *(volatile u8*)((u32)r4 + (s32)(24)) = (u8)r14;
    *(volatile u8*)((u32)r15 + (s32)(3)) = (u8)r14;
    *(volatile u8*)((u32)r15 + (s32)(1)) = (u8)r14;
    *(volatile u8*)((u32)r15 + (s32)(2)) = (u8)r14;
    *(volatile u32*)((u32)r4 + (s32)(28)) = 0u;
}

u32 duplicate_unplaced_002ee448(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&menu_window_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r4 = (u32)(0x01e3u << 16);
    r5 = r16;
    r4 = (u32)((s32)r4 + (-16256));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))list_unlink_off32)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&menu_widget_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002ee5d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))menu__Widget__ctor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r16 + (s32)(40)) = r17;
    r15 = (u32)((s32)r15 + (14376));
    *(volatile u32*)((u32)r16 + (s32)(36)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r16 + (44));
    r5 = r17;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL)(r4, r5, r6, r7, r8, r9, r10, r11);
}

void duplicate_unplaced_002ee730(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14, r15;
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r4 + (s32)(4)) = 0u;
    r15 = (u32)((s32)r15 + (14408));
    *(volatile u32*)((u32)r4 + (s32)(28)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r13 = (u32)(0x0002u << 16);
    r13 = (u32)(r13 | 0x22e0u);
    *(volatile u32*)((u32)r4 + (s32)(32)) = 0u;
    r15 = (u32)((s32)0u + (2));
    *(volatile u32*)((u32)r4 + (s32)(24)) = r13;
    *(volatile u32*)((u32)r4 + (s32)(20)) = r15;
    r14 = (u32)((s32)0u + (77));
    *(volatile u8*)((u32)r4 + (s32)(8)) = (u8)r14;
    r15 = (u32)((s32)0u + (4096));
    *(volatile u32*)((u32)r4 + (s32)(36)) = 0u;
    *(volatile u32*)((u32)r4 + (s32)(40)) = r15;
}

u32 duplicate_unplaced_002ee778(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))GAME_MODE__getCurrent)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(44)) = r2;
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))PROC__start)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())menu__Mode__get)();
    r16 = r2;
    r2 = ((u32(*)())func_001031b0)();
    *(volatile u32*)((u32)r16 + (s32)(4)) = r2;
    return r2;
}

u32 duplicate_unplaced_002eedc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (456));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))menu__Motion__start)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002eee68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    u64 stk_p0 = 0, stk_p16 = 0;
    r7 = r4;
    stk_p0 = (u64)r5;
    r8 = 0u;
    stk_p16 = (u64)r6;
    r5 = (u32)((s32)r4 + (80));
    r6 = (u32)((s32)r7 + (336));
    r4 = *(volatile u32*)((u32)r4 + (s32)(68));
    r7 = (u32)((s32)r7 + (400));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ModelObj__drawImmediate)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = 0u;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceGsSyncPath)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002ef340(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    u64 stk_p0 = 0, stk_p16 = 0;
    r4 = (u32)((s32)r4 + (64));
    stk_p0 = (u64)r5;
    stk_p16 = (u64)r6;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__Draw)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())menu__ImageWidget__clearCache)();
    return r2;
}

u32 duplicate_unplaced_002ef660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15, r16;
    r5 = (u32)((s32)r5 + (468));
    r16 = r4;
    r4 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0023a918)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = r2;
    r12 = (u32)(r2 >> 24);
    *(volatile u8*)((u32)r16 + (s32)(0)) = (u8)r15;
    r14 = (u32)(r2 >> 8);
    *(volatile u8*)((u32)r16 + (s32)(3)) = (u8)r12;
    r13 = (u32)(r2 >> 16);
    *(volatile u8*)((u32)r16 + (s32)(1)) = (u8)r14;
    *(volatile u8*)((u32)r16 + (s32)(2)) = (u8)r13;
    r2 = r16;
    return r2;
}

u32 duplicate_unplaced_002ef708(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = (u32)(0x0036u << 16);
    r2 = ((u32(*)())func_00103748)();
    r4 = *(volatile u32*)((u32)r16 + (s32)(14532));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170c00)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(14532)) = 0u;
    r4 = (u32)((s32)0u + (-1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00103bb0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u8*)((u32)r15 + (s32)(14528)) = (u8)0u;
    *(volatile u8*)((u32)r14 + (s32)(14536)) = (u8)0u;
    return r2;
}

// 002ef750: moved to src/anon/unit_002ef6b0.cpp

// 002ef938: moved to src/anon/unit_002ef938.cpp

u32 duplicate_unplaced_002efb60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SysDataKH2__Update)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SysDataKH2__MergeProgress)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f05d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__prepare_jump_height)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r5 = (u32)((s32)0u + (63));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0016bd60)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f0708(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Stitch__set_screen_position)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f0798(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(40));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002f07c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(44));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_002f08d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Genie__changeForm)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f09d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Stitch__shotEffect)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f0a68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))entry64_set_bit30)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f0c58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r16 = r4;
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0011a408)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_002f0da8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Stitch__move_request)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f0e60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r16 = r4;
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__FriendPersonality__getActionParam)(r4, r5, r6, r7, r8, r9, r10, r11);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

u32 duplicate_unplaced_002f0f30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = 0u;
    r6 = 0u;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010eed8)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f0f98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__startLeave)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f1030(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__disableFollowEnemy)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f1130(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__Friend__getEffectObserver)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__EffectObserver__addEntry)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f11b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r5 = ((u32)0u < (u32)r5);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))Ts__TARGET_SEARCHER__set_check_hide_from_friend)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f1208(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r6 = *(volatile u32*)((u32)r4 + (s32)(8));
    r14 = *(volatile u32*)((u32)r15 + (s32)(4));
    r5 = *(volatile u32*)((u32)r4 + (s32)(4));
    r4 = r14;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))friend_obj_set_warp_point)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f1230(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0010c7e8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__ChickenLittle__set_shoot_target)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 YS__LANDING__ReadRequest(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002f17e0: definition moved into src/anon/unit_002f17e0.cpp

u32 duplicate_unplaced_002f1808(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r5 = (u32)((s32)0u + (-1));
    r4 = *(volatile u32*)((u32)r15 + (s32)(15392));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001708f8)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x01e3u << 16);
    r4 = r2;
    *(volatile u32*)((u32)r15 + (s32)(-16176)) = r2;
    r5 = (u32)((s32)0u + (2));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r2 + (s32)(8));
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(15396)) = r14;
    return r2;
}

u32 duplicate_unplaced_002f1898(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)(0x01e3u << 16);
    r5 = (u32)((s32)0u + (25));
    r4 = *(volatile u32*)((u32)r15 + (s32)(-16176));
    r6 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = *(volatile u32*)((u32)r2 + (s32)(8));
    return r2;
}

u32 duplicate_unplaced_002f1a80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r15 = (u32)(0x0036u << 16);
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(15404)) = 0u;
    r5 = (u32)(0x01e3u << 16);
    r4 = *(volatile u32*)((u32)r14 + (s32)(15400));
    r6 = (u32)(0x002fu << 16);
    r5 = (u32)((s32)r5 + (-16128));
    r6 = (u32)((s32)r6 + (6760));
    r7 = 0u;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__FILE__ReadBack)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_002f1ae0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)(r4 >> 5);
    r15 = (u32)&gumibattle_advice_flag_bits;
    r14 = (u32)(r14 << 2);
    r14 = (u32)(r14 + r15);
    r4 = (u32)(r4 & 0x001fu);
    r2 = *(volatile u32*)((u32)r14 + (s32)(0));
    r15 = (u32)((s32)0u + (1));
    r15 = (u32)(r15 << (r4 & 31));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 duplicate_unplaced_002f3a70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dma_wait_channel_stop)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = *(volatile u32*)((u32)r16 + (s32)(0));
    r3 = (u32)((s32)0u + (-13));
    r4 = (u32)((s32)0u + (-2));
    *(volatile u32*)((u32)r16 + (s32)(32)) = 0u;
    r2 = (u32)(r2 & r3);
    r2 = (u32)(r2 | 0x0004u);
    r2 = (u32)(r2 & r4);
    r2 = (u32)(r2 | 0x0100u);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

void duplicate_unplaced_002f5c48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    u64 stk_p72 = 0, stk_p80 = 0, stk_p88 = 0, stk_p96 = 0, stk_p104 = 0, stk_p112 = 0, stk_p120 = 0;
    stk_p72 = (u64)r5;
    stk_p80 = (u64)r6;
    stk_p88 = (u64)r7;
    stk_p96 = (u64)r8;
    stk_p104 = (u64)r9;
    stk_p112 = (u64)r10;
    stk_p120 = (u64)r11;
}

u32 duplicate_unplaced_002f83f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)(0x7fffu << 16);
    r14 = (u32)((s64)(u64)r4 >> 32);
    r15 = (u32)(r15 | 0xffffu);
    r13 = (u32)((u64)r4 << 32);
    r14 = (u32)(r14 & r15);
    r13 = (u32)((u64)r13 >> 32);
    r14 = (u32)((u64)r14 << 32);
    r14 = (u32)((u64)r14 >> 32);
    r14 = (u32)((u64)r14 << 32);
    r2 = (u32)(r13 | r14);
    return r2;
}

u32 duplicate_unplaced_002fbe60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r7 = (u32)((s32)0u + (64));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sceMcOpen)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r2;
    if (r4 == 0u) {
        r3 = (u32)(0x0036u << 16);
        r2 = (u32)((s32)0u + (11));
        *(volatile u32*)((u32)r3 + (s32)(22856)) = r2;
    }
    r2 = r4;
    return r2;
}

u32 duplicate_unplaced_002fd220(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r5 = 0u;
    r6 = (u32)((s32)0u + (10));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))strtol)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = (u32)((u64)r2 << 32);
    r2 = (u32)((s64)(u64)r2 >> 32);
    return r2;
}

void srand(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002fea00: definition moved into src/newlib/libc/rand.c

u32 duplicate_unplaced_002ffbe0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)(0x0037u << 16);
    r13 = (u32)((s32)r4 + (-32));
    r15 = (u32)((s32)r15 + (31592));
    r15 = (u32)(r4 + r15);
    r14 = (u32)(*(volatile u8*)((u32)r15 + (s32)(0)));
    r14 = (u32)(r14 & 0x0002u);
    if (r14 != 0u) r4 = r13;
    r2 = r4;
    return r2;
}

u32 duplicate_unplaced_003037e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(23624));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))_localeconv_r)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00304d68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r12, r13, r14, r15;
    r14 = (u32)((u64)r4 << 32);
    r13 = (u32)(0x7fffu << 16);
    r14 = (u32)((s64)(u64)r14 >> 32);
    r13 = (u32)(r13 | 0xffffu);
    r12 = (u32)(0u - r14);
    r15 = (u32)((s64)(u64)r4 >> 32);
    r14 = (u32)(r14 | r12);
    r15 = (u32)(r15 & r13);
    r14 = (u32)(r14 >> 31);
    r13 = (u32)(0x7ff0u << 16);
    r15 = (u32)(r15 | r14);
    r2 = (u32)((s32)0u + (1));
    r15 = (u32)(r13 - r15);
    r14 = (u32)(0u - r15);
    r15 = (u32)(r15 | r14);
    r15 = (u32)(r15 >> 31);
    r2 = (u32)(r2 - r15);
    return r2;
}

u32 duplicate_unplaced_00304db0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)((u64)r4 << 32);
    r14 = (u32)(0x7fffu << 16);
    r15 = (u32)((s64)(u64)r15 >> 32);
    r14 = (u32)(r14 | 0xffffu);
    r13 = (u32)(0u - r15);
    r2 = (u32)((s64)(u64)r4 >> 32);
    r15 = (u32)(r15 | r13);
    r2 = (u32)(r2 & r14);
    r15 = (u32)(r15 >> 31);
    r14 = (u32)(0x7ff0u << 16);
    r2 = (u32)(r2 | r15);
    r2 = (u32)(r14 - r2);
    r2 = (u32)(r2 >> 31);
    return r2;
}

u32 duplicate_unplaced_00305aa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r2 + (s32)(24776)) = 0u;
    return r2;
}

u32 duplicate_unplaced_00305ce0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r2 = ((u32(*)())__errno)();
    r3 = (u32)((s32)0u + (5));
    *(volatile u32*)((u32)r2 + (s32)(0)) = r3;
    r2 = (u32)((s32)0u + (-1));
    return r2;
}

u32 duplicate_unplaced_00305dd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)((s32)0u + (8192));
    *(volatile u64*)((u32)r5 + (s32)(72)) = (u64)0u;
    *(volatile u32*)((u32)r5 + (s32)(4)) = r2;
    r2 = 0u;
    return r2;
}

u32 duplicate_unplaced_00305e20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r2 = ((u32(*)())__errno)();
    r3 = (u32)((s32)0u + (5));
    *(volatile u32*)((u32)r2 + (s32)(0)) = r3;
    r2 = (u32)((s32)0u + (-1));
    return r2;
}

u32 duplicate_unplaced_00305e48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r2 = ((u32(*)())__errno)();
    r3 = (u32)((s32)0u + (5));
    *(volatile u32*)((u32)r2 + (s32)(0)) = r3;
    r2 = (u32)((s32)0u + (-1));
    return r2;
}

u32 duplicate_unplaced_00306900(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r2 = (u32)(0x01e3u << 16);
    r3 = (u32)((s32)r2 + (21184));
    *(volatile u32*)((u32)r2 + (s32)(21184)) = r4;
    r4 = (u32)((s32)r3 + (16));
    r2 = r3;
    *(volatile u32*)((u32)r3 + (s32)(8)) = r4;
    *(volatile u32*)((u32)r3 + (s32)(4)) = 0u;
    *(volatile u32*)((u32)r3 + (s32)(12)) = r4;
    return r2;
}

u32 duplicate_unplaced_00307f40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = r6;
    if (r4 != 0u) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kprintf_deci2_putc)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
    r2 = (u32)((s32)0u + (1));
    return r2;
}

u32 duplicate_unplaced_00307f68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = r6;
    if (r4 != 0u) {
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kprintf_sio_putc)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
    r2 = (u32)((s32)0u + (1));
    return r2;
}

u32 duplicate_unplaced_00308200(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(0x01e3u << 16);
    r4 = (u32)(r4 << 2);
    r2 = (u32)((s32)r2 + (22912));
    r4 = (u32)(r4 + r2);
    r2 = *(volatile u32*)((u32)r4 + (s32)(0));
    return r2;
}

u32 duplicate_unplaced_00308650(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r4 = (u32)((s32)0u + (5));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))DisableDmac)(r4, r5, r6, r7, r8, r9, r10, r11);
    r3 = (u32)(0x01e3u << 16);
    r4 = (u32)((s32)0u + (5));
    r5 = *(volatile u32*)((u32)r3 + (s32)(22484));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00305350)(r4, r5, r6, r7, r8, r9, r10, r11);
    r3 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r3 + (s32)(24792)) = 0u;
    return r2;
}

u32 duplicate_unplaced_003088b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r2 = r6;
    r3 = r7;
    r11 = r8;
    r10 = r9;
    r6 = r5;
    r7 = r2;
    r8 = r3;
    r9 = r11;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sif_send_cmd_common)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_003088f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r2 = r6;
    r3 = r7;
    r11 = r8;
    r10 = r9;
    r6 = r5;
    r7 = r2;
    r8 = r3;
    r9 = r11;
    r5 = (u32)((s32)0u + (1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))sif_send_cmd_common)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00308cd0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())sceSifExitCmd)();
    r2 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r2 + (s32)(24796)) = 0u;
    return r2;
}

u32 duplicate_unplaced_00308da0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r3 = *(volatile u32*)((u32)r4 + (s32)(16));
    r2 = (u32)(0xffffu << 16);
    r2 = (u32)(r2 | 0xfffeu);
    *(volatile u32*)((u32)r4 + (s32)(24)) = 0u;
    r3 = (u32)(r3 & r2);
    *(volatile u32*)((u32)r4 + (s32)(16)) = r3;
    return r2;
}

u32 duplicate_unplaced_00308f00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r5 = r7;
    r4 = (u32)(0x8000u << 16);
    r4 = (u32)(r4 | 0x0008u);
    r6 = (u32)((s32)0u + (64));
    r7 = *(volatile u32*)((u32)r5 + (s32)(36));
    r8 = *(volatile u32*)((u32)r5 + (s32)(40));
    r9 = *(volatile u32*)((u32)r5 + (s32)(44));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))isceSifSendCmd)(r4, r5, r6, r7, r8, r9, r10, r11);
    r3 = (u32)((s32)0u + (2048));
    if (r2 != 0u) r3 = 0u;
    r2 = r3;
    return r2;
}

u32 duplicate_unplaced_003091c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r5 = r7;
    r4 = (u32)(0x8000u << 16);
    r4 = (u32)(r4 | 0x0008u);
    r6 = (u32)((s32)0u + (64));
    r7 = 0u;
    r8 = 0u;
    r9 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))isceSifSendCmd)(r4, r5, r6, r7, r8, r9, r10, r11);
    r3 = (u32)((s32)0u + (2048));
    if (r2 != 0u) r3 = 0u;
    r2 = r3;
    return r2;
}

u32 duplicate_unplaced_0030a2d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = ((u32(*)())fileio_init_sema)();
    r2 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r2 + (s32)(24940));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00305660)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = 0u;
    return r2;
}

u32 duplicate_unplaced_0030a300(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r2 + (s32)(24940));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00305640)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0030a690(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r2 = (u32)(0x0036u << 16);
    r4 = (u32)(0x01e4u << 16);
    *(volatile u32*)((u32)r2 + (s32)(24932)) = 0u;
    r4 = (u32)((s32)r4 + (-30296));
    r5 = 0u;
    r6 = (u32)((s32)0u + (4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))memset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = 0u;
    return r2;
}

u32 duplicate_unplaced_0030df00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r2 = (u32)(0x0036u << 16);
    r3 = (u32)((s32)0u + (-1));
    r4 = (u32)&D_01e38e68;
    *(volatile u32*)((u32)r2 + (s32)(24960)) = r3;
    r5 = 0u;
    r6 = (u32)((s32)0u + (4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))memset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = 0u;
    return r2;
}

u32 sceSifLoadStartModule(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0030e790: definition moved into src/sdk/eeloadfile.c

u32 duplicate_unplaced_0030ec28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r4 = (u32)((s32)0u + (4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00305a30)(r4, r5, r6, r7, r8, r9, r10, r11);
    r3 = (u32)(0x0001u << 16);
    r2 = (u32)(r2 & r3);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

u32 duplicate_unplaced_0030f3a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    return ((u32(*)())InitTLB)();
}

u32 duplicate_unplaced_0030f420(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16, r17;
    r17 = r5;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))exec_copy_args)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = r2;
    r2 = ((u32(*)())exec_init_tlb)();
    r2 = (u32)(0x0036u << 16);
    r4 = r16;
    r6 = *(volatile u32*)((u32)r2 + (s32)(29880));
    r5 = r17;
    r6 = (u32)((s32)r6 + (4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00305260)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0030f468(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))exec_init_tlb)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00305240)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0030f490(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r6 = r5;
    r16 = r4;
    r4 = (u32)(0x0038u << 16);
    r5 = r16;
    r4 = (u32)((s32)r4 + (-31728));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))exec_copy_args)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())exec_init_tlb)();
    r2 = (u32)(0x0036u << 16);
    r4 = r16;
    r5 = *(volatile u32*)((u32)r2 + (s32)(29880));
    r5 = (u32)((s32)r5 + (4));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00305a40)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0030f690(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = r4;
    r4 = (u32)(0xb000u << 16);
    r4 = (u32)(r4 | 0x1000u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SetT2)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0030f6a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = r4;
    r4 = (u32)(0xb000u << 16);
    r4 = (u32)(r4 | 0x1010u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SetT2)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0030f6b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r5 = r4;
    r4 = (u32)(0xb000u << 16);
    r4 = (u32)(r4 | 0x1020u);
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))SetT2)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00310d80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r3;
    r2 = (u32)(0x0036u << 16);
    r3 = (u32)(0x0036u << 16);
    r4 = (u32)(0x01e4u << 16);
    *(volatile u32*)((u32)r2 + (s32)(28984)) = 0u;
    *(volatile u32*)((u32)r3 + (s32)(28988)) = 0u;
    r4 = (u32)((s32)r4 + (-19704));
    r5 = 0u;
    r6 = (u32)((s32)0u + (512));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))memset)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00315628(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&std_bad_cast_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00315650(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&std_bad_cast_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00315678(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&std_bad_cast_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_003156b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&std_bad_typeid_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_003156d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&std_bad_typeid_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00315700(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&std_bad_typeid_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00315768(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__type_info__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00315790(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__type_info__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_003157b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__type_info__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00315818(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&si_class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))__class_type_info__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00315840(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&si_class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))__class_type_info__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_003158a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&vmi_class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))__class_type_info__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_003158c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&vmi_class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))__class_type_info__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 std__exception__deleting_dtor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00316818: definition moved into src/libsupc++/eh_exception.cpp

u32 duplicate_unplaced_00316840(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&std_bad_exception_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00316868(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&std_bad_exception_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00316890(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&std_bad_exception_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))std__exception__base_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 get_globals_init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00316998: definition moved into src/libsupc++/eh_globals.cpp

void duplicate_unplaced_003191d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r5 = (u32)(r5 << 2);
    r5 = (u32)(r5 + r4);
    r15 = *(volatile u32*)((u32)r5 + (s32)(0));
    *(volatile u64*)((u32)r15 + (s32)(0)) = (u64)r6;
}

u32 duplicate_unplaced_003197f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r4 = *(volatile u32*)((u32)r4 + (s32)(4));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00319f88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ys_voice_iop_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__VOICE__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031a048(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7;
    r4 = (u32)((s32)r4 + (2568));
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__combo_start)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031a2b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031a508(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031ab38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_image_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (32));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002361d0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031abd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031acc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031ad60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031ae18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r5 = r4;
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031af68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031b070(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)(0x0035u << 16);
    r14 = (u32)(0x0034u << 16);
    r15 = (u32)((s32)r15 + (-31344));
    r14 = (u32)((s32)r14 + (32352));
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(260)) = r14;
    r16 = r4;
    r4 = (u32)((s32)r4 + (284));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r16 + (s32)(260)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031bab8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&D_00349d90;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))set_vtbl_3486a8_b)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031c028(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031c068(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__draw)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (448));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))gif_send_2qw)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__SpriteMessage__drawMessage)(r4, r5, r6, r7, r8, r9, r10, r11);
    r16 = (u32)((s32)r16 + (480));
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))gif_send_2qw)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031c0b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r5 = r4;
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031c8e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Obj2D__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031c980(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&dk_sprite_message_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__dtor_3)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031c9a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r15 = (u32)&dk_sprite_message_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__dtor_3)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r5 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031c9f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&dk_sprite_message_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__dtor_3)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031ca20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15, r16;
    r15 = (u32)&dk_sprite_message_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__Sprite__dtor_3)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r5 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031cd50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031cd90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE_FREEZE__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031cdd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE_FREEZE__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))menu_free_if_set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031ce70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE_FREEZE__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))menu_free_if_set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031d6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031d770(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r5 = r4;
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031d7c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r5 = r4;
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031d800(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_0031d978(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r5 = r4;
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031e008(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = (u32)&D_0034b268;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r5 = r4;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-19848));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031e068(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r15;
    r13 = (u32)(0x0035u << 16);
    r15 = (u32)(0x0035u << 16);
    r13 = (u32)((s32)r13 + (-31080));
    r15 = (u32)((s32)r15 + (-29352));
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    *(volatile u32*)((u32)r4 + (s32)(144)) = r13;
    *(volatile u32*)((u32)r4 + (s32)(416)) = r13;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031e0b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r13, r14;
    r14 = (u32)(0x0035u << 16);
    r13 = (u32)(0x0035u << 16);
    r14 = (u32)((s32)r14 + (-29352));
    r13 = (u32)((s32)r13 + (-31080));
    *(volatile u32*)((u32)r4 + (s32)(0)) = r14;
    *(volatile u32*)((u32)r4 + (s32)(80)) = r13;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031e110(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r15 = (u32)&dk_sky_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__BgObj__dtor_a)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-14536));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(4));
    r5 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031e630(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&yi_win_seq_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031e668(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&yi_win_seq_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__SEQUENCE__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031e7f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r15 = (u32)&ys_voice_ee_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__VOICE__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031eb68(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031ebb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031f008(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&D_00350388;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031f238(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_attack_magic_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031f340(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031f4b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_window_credit_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__WINDOW__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031f940(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r4 = *(volatile u32*)((u32)r4 + (s32)(24));
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(16));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031fd78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__WINDOW_BASE__page_end)(r4, r5, r6, r7, r8, r9, r10, r11);
    r14 = *(volatile u32*)((u32)r16 + (s32)(0));
    r15 = *(volatile u32*)((u32)r14 + (s32)(32));
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_0031fe88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_pierrot_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0031fec0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_0031ff88(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_enemybase_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0031ffc0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00320050(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_voice_iop_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__VOICE__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00320118(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_pierrot_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0031fec0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00320198(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00320290(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_003206f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_player_command_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2496));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SPECIAL_COMMAND__reset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00320768(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_player_command_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2496));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__SPECIAL_COMMAND__reset)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_003207c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_prizebox_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ__dtor_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00320bc0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00320c80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_enemybase_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_0031ffc0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00321648(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_mission_gauge_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION_GAUGE__destroy)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_003218c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00321910(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00321a70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&D_00352a20;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00321aa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&D_00352a20;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00321ad0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&D_00352a20;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00321b00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&D_00352a20;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00321da8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_003228c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_00322968(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14;
    r14 = *(volatile u32*)((u32)r4 + (s32)(0));
    r13 = *(volatile u32*)((u32)r14 + (s32)(20));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r13)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00322ba8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (56));
    r16 = (u32)((s32)r16 + (192));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))kn__DrawParam__DrawParam)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_001ddd10)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00322d70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE_FREEZE__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_00322db8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE_FREEZE__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))menu_free_if_set)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00322e18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r13, r14, r15;
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r5 = r4;
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(20));
    r13 = *(volatile u32*)((u32)r4 + (s32)(0));
    r15 = *(volatile u32*)((u32)r13 + (s32)(4));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)r15)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00323b50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_00323bf0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_00323c90(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_00323d30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_00324938(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    return r2;
}

u32 duplicate_unplaced_00324980(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00324b08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__OBJ_ATTACK__clear)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__ATTACK_CHECK__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))big_obj_dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00324b78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&worldmap_obj_widget_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002eec58)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_003251f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&worldmap_camera_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00325408(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_player_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002d0f38)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00325550(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_player_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002d0f38)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00105110)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 Ti__ACTION_PO_JUMP_TIGGER__dtor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00325590: definition moved into src/anon/unit_00324808.cpp

u32 duplicate_unplaced_003255b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_action_po_jump_tigger_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))set_vtbl_362d20)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00325618(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_action_po_jump_roo_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))set_vtbl_362d20)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00325678(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&ti_action_po_jump_player_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))set_vtbl_362d20)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = r16;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00325aa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&menu_layout_widget_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (64));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (40));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE_FREEZE__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&menu_widget_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

u32 duplicate_unplaced_00325ae8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&menu_layout_widget_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (64));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__LAYOUT__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (40));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YI__IMAGE_FREEZE__dtor)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&menu_widget_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}

u32 duplicate_unplaced_00325b80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r15 = (u32)&tz_cm_tutorial_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (468));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00239870)(r4, r5, r6, r7, r8, r9, r10, r11);
    r4 = (u32)((s32)r16 + (48));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002361d0)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&menu_widget_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00106420)(r4, r5, r6, r7, r8, r9, r10, r11);
}
extern u8 D_00348000;
extern "C" u32 YI__SEQUENCE__SetNumber(...);

u32 func_0013ac60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0013ac60: definition moved into src/anon/unit_0013a8b8.cpp
