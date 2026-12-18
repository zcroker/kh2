/*
 * System overview: auto-generated collection file of short functions from different systems,
 *   grouped by build options rather than by system.
 * Not in the current build list (no object file is made from it); 31 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 */
#include "../common/types.h"

u32 func_001058e8();
u32 dk__Map__hideSky();
u32 journal_msg_load_once();
u32 func_002baa60();
u32 SE3D__init();
u32 func_002bbe30();
u32 YS__LANDING__ReadRequest();
void func_001384a0(u32, u32, u32, u32);
u32 func_0015ee10(u32, u32, u32, u32);
u32 pad_ports_send_tag_all(u32, u32, u32, u32);
u32 set_table_word(u32, u32, u32, u32);  // set_table_word
u32 YS__STATUS__Init(u32, u32, u32, u32);
u32 YS__PLAYERPARAM__apply_all(u32, u32, u32, u32);
u32 func_00224780(u32, u32, u32, u32);
u32 Tz__Munny__isEnough(u32, u32, u32, u32);
u32 func_00293bd0(u32, u32, u32, u32);
u32 SslInit(u32, u32, u32, u32);
u32 ssl_se_stop(u32, u32, u32, u32);
u32 dk__SoftReset__enable();
u32 dk__Vsync__update_frame_time();
u32 dk__Glow__off();
u32 YS__STATUS__update_battle_mode();
u32 YS__WORLDFLAG__reset();
u32 sa__MUSICAL_2D__read();
u32 ssl_pcm_stop();
u32 SOUND__resetState();
u32 func_002c23d8();


u32 softreset_wait_frame(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a2f0: moved to src/anon/unit_00149fa8.cpp

u32 YS__SAVERAM_BATTLE__new_game(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00188fc0: definition moved into src/anon/unit_00188848.cpp

// 001919a8: moved to src/yasui/libys/status.cpp

u32 ryj__LAST_XEMNUS_LASER__Optimize(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e2a50: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_00224b60(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224b60: definition moved into src/anon/unit_00224780.cpp

u32 SOUND__softResetInit(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002b9c30: definition moved into src/anon/unit_002b9ab8.cpp

u32 func_001058e8(u32, u32, u32, u32);
void func_001384a0(u32, u32, u32, u32);
u32 dk__SoftReset__enable(u32, u32, u32, u32);
u32 set_table_word(u32, u32, u32, u32);  // set_table_word
u32 count_div4_compare(u32, u32, u32, u32);  // count_div4_compare
u32 set_global_crc_m1(u32, u32, u32, u32);  // set_global_crc_m1
u32 crc_byte_update(u32, u32, u32, u32);  // crc_byte_update
u32 Tz__Munny__isEnough(u32, u32, u32, u32);
u32 func_002c23d8(u32, u32, u32, u32);
u32 set_vtbl_362d20(u32, u32, u32, u32);  // set_vtbl_362d20
u32 YS__LANDING__ReadRequest(u32, u32, u32, u32);
u32 sceMcOpen(u32, u32, u32, u32);
u32 memcpy(u32, u32, u32, u32);
u32 sprintf(u32, u32, u32, u32);
u32 kprintf_deci2_putc(u32, u32, u32, u32);
u32 kprintf_sio_putc(u32, u32, u32, u32);

extern u8 ti_action_po_jump_tigger_vtable;

u32 PROC__start(u32, u32, u32, u32);
u32 GAME_MODE__getCurrent(u32, u32, u32, u32);
u32 func_00102448(u32, u32, u32, u32);
u32 TASK__kill(u32, u32, u32, u32);
u32 TASK_MANAGER__allocTask(u32, u32, u32, u32);
u32 TASK_MANAGER__killTasks(u32, u32, u32, u32);
u32 TASK_MANAGER__killAllTasks(u32, u32, u32, u32);
u32 TASK_MANAGER__destroy(u32, u32, u32, u32);
u32 func_00102788(u32, u32, u32, u32);
u32 TASK_MANAGER__create_thread(u32, u32, u32, u32);
u32 TASK_MANAGER__execAllTasks(u32, u32, u32, u32);
u32 TASK_MANAGER__hasTask(u32, u32, u32, u32);  // list_contains_id
u32 field_request_cache_destroy(u32, u32, u32, u32);
u32 func_00102c18(u32, u32, u32, u32);
u32 FIELD__CreateThread(u32, u32, u32, u32);
u32 func_00102c80(u32, u32, u32, u32);
u32 func_001031b0(u32, u32, u32, u32);
u32 menu_set_request_id(u32, u32, u32, u32);
u32 func_00103570(u32, u32, u32, u32);
u32 func_00103580(u32, u32, u32, u32);
u32 func_00103748(u32, u32, u32, u32);
u32 MENU__startPauseTask(u32, u32, u32, u32);
u32 func_00103bb0(u32, u32, u32, u32);
u32 func_00103eb0(u32, u32, u32, u32);
u32 AREA__MapJump(u32, u32, u32, u32);
u32 func_001050c8(u32, u32, u32, u32);
u32 func_001050d8(u32, u32, u32, u32);
u32 func_00105110(u32, u32, u32, u32);
u32 func_00105140(u32, u32, u32, u32);
u32 AREA__setCurrent(u32, u32, u32, u32);
u32 func_001058e8(u32, u32, u32, u32);
u32 func_00105ee8(u32, u32, u32, u32);
void kn__MemoryAllocator__reset(u32, u32, u32, u32);
u32 func_00106178(u32, u32, u32, u32);
u32 func_001063c0(u32, u32, u32, u32);
u32 func_001063f0(u32, u32, u32, u32);
void func_00106420(u32, u32, u32, u32);
void kn__pushCameraNumber(u32, u32, u32, u32);  // swap_global_word
u32 kn__getCamera(u32, u32, u32, u32);  // buffer_get_by_index
u32 kn__Camera__getReference(u32, u32, u32, u32);  // vec_copy_at96_if_diff
u32 clear_quads_set_flags(u32, u32, u32, u32);  // clear_quads_set_flags
u32 kn__DrawParam__DrawParam(u32, u32, u32, u32);
u32 draw_buffers_alloc(u32, u32, u32, u32);
u32 draw_buffers_free(u32, u32, u32, u32);
u32 kn__Friend__getEffectObserver(u32, u32, u32, u32);
u32 func_0010c7e8(u32, u32, u32, u32);
u32 kn__Friend__setFlag(u32, u32, u32, u32);
u32 kn__Friend__getFlag(u32, u32, u32, u32);  // get_field2940
u32 kn__Friend__notify_player(u32, u32, u32, u32);
void kn__FriendPersonality__FriendPersonality_base(u32, u32, u32, u32);
u32 kn__FriendPersonality__dtor_base(u32, u32, u32, u32);
u32 kn__FriendPersonality__getActionParam(u32, u32, u32, u32);
u32 kn__Stitch__set_screen_position(u32, u32, u32, u32);
u32 entry64_set_bit30(u32, u32, u32, u32);
u32 kn__Stitch__move_request(u32, u32, u32, u32);
u32 kn__Stitch__shotEffect(u32, u32, u32, u32);
u32 kn__Genie__changeForm(u32, u32, u32, u32);
u32 friend_state_timer_expired(u32, u32, u32, u32);
u32 func_0011a408(u32, u32, u32, u32);
u32 kn__ChickenLittle__set_shoot_target(u32, u32, u32, u32);
u32 kn__ModelObj__release_2(u32, u32, u32, u32);
u32 kn__ModelObj__drawImmediate(u32, u32, u32, u32);
void func_0011d440(u32, u32, u32, u32);
u32 kn__ModelObj__destroyAnimationList(u32, u32, u32, u32);
u32 kn__ModelObj__addAnimation(u32, u32, u32, u32);
u32 kn__ModelObj__setDefaultTexanm(u32, u32, u32, u32);
u32 kn__Model__dtor_base(u32, u32, u32, u32);  // set_vtbl_347940
u32 kn__Model__initModelObj(u32, u32, u32, u32);
u32 kn__ModelMulti__getModel(u32, u32, u32, u32);  // list_nth_node_rel
u32 kn__Motion__dtor_base(u32, u32, u32, u32);  // set_vtbl_347b88
u32 kn__Chunk__getSize(u32, u32, u32, u32);
u32 kn__Chunk__isChunkData(u32, u32, u32, u32);
u32 kn__AnimationWork__ctor(u32, u32, u32, u32);  // obj_ctor_347c00
u32 kn__AnimationWork__dtor_base(u32, u32, u32, u32);  // set_vtbl_347c00
u32 vif1_packet_buffer_get_current(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__getCurrent(u32, u32, u32, u32);
u32 forward_sub24_to_133848(u32, u32, u32, u32);  // forward_sub24_to_133848
u32 forward_sub24_to_133938(u32, u32, u32, u32);
u32 kn__Vif1PacketBuffer__addNextPacketSkip(u32, u32, u32, u32);
u32 forward_sub24_to_133980(u32, u32, u32, u32);  // forward_sub24_to_133980
u32 kn__Vif1PacketBuffer__addRefPacket(u32, u32, u32, u32);
u32 kn__Vif1__saveCurrent(u32, u32, u32, u32);
u32 kn__Vif1__getCurrent(u32, u32, u32, u32);
u32 kn__Vif1__openGsRegisterPacket(u32, u32, u32, u32);
u32 kn__Vif1__setGsRegisterPacket(u32, u32, u32, u32);
u32 kn__Vif1__closeGsRegisterPacket(u32, u32, u32, u32);
u32 LIGHTSET__build(u32, u32, u32, u32);
u32 kn__ObjObserver__ObjObserver(u32, u32, u32, u32);
u32 func_00135aa0(u32, u32, u32, u32);
u32 kn__ObjObserver__update(u32, u32, u32, u32);
u32 kn__ObjObserver__replaceEntry(u32, u32, u32, u32);
u32 kn__EffectObserver__EffectObserver(u32, u32, u32, u32);
u32 kn__EffectObserver__clear(u32, u32, u32, u32);
u32 kn__EffectObserver__addEntry(u32, u32, u32, u32);
void dk__BGSE__resetBankIds(u32, u32, u32, u32);
void dk__BGSE__fieldInit(u32, u32, u32, u32);
u32 dk__BGSE__terminate(u32, u32, u32, u32);
u32 func_00136a50(u32, u32, u32, u32);
void dk__BGM__resetFlags(u32, u32, u32, u32);
u32 dk__TREASURE_INFO__openBoxInfo(u32, u32, u32, u32);
u32 func_001382b8(u32, u32, u32, u32);
void func_00138480(u32, u32, u32, u32);
u32 dk__Sprite__draw(u32, u32, u32, u32);
u32 func_00138c10(u32, u32, u32, u32);
u32 func_00138d48(u32, u32, u32, u32);
u32 dk__SpriteMessage__drawMessage(u32, u32, u32, u32);
u32 dk__Sprite3D__update(u32, u32, u32, u32);
u32 func_001391c8(u32, u32, u32, u32);
u32 dk__Obj2D__DestroyTask(u32, u32, u32, u32);
u32 func_00139510(u32, u32, u32, u32);
u32 func_001395f8(u32, u32, u32, u32);
u32 func_00139768(u32, u32, u32, u32);
u32 dk__Obj2D__leaveGroup(u32, u32, u32, u32);
u32 func_00139858(u32, u32, u32, u32);
u32 dk__Obj2D__hideGroup(u32, u32, u32, u32);
u32 dk__Obj2D__localShowGroup(u32, u32, u32, u32);
u32 dk__Obj2D__localHideByOwner(u32, u32, u32, u32);
u32 dk__Obj2D__setPauseGroup(u32, u32, u32, u32);
u32 dk__Obj2D__resetPauseGroup(u32, u32, u32, u32);
u32 dk__Obj2D__setLocalPauseGroup(u32, u32, u32, u32);
u32 dk__Obj2D__resetLocalPauseGroup(u32, u32, u32, u32);
u32 dk_obj2d_is_registered(u32, u32, u32, u32);
u32 dk__Obj2D__destroyLoopExec(u32, u32, u32, u32);
u32 dk__Field2DD__readCommand(u32, u32, u32, u32);
u32 dk__Field2DD__read(u32, u32, u32, u32);
u32 dk__Field2DD__initField(u32, u32, u32, u32);
u32 dk__Monochrome__setEffectCommonRead(u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__clearSlots(u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__createObj(u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__create(u32, u32, u32, u32);
u32 dk_command_draw_set_player_cmd(u32, u32, u32, u32);
u32 obj2d_push_manager0_if_menu(u32, u32, u32, u32);
u32 obj2d_pop_manager_if_menu(u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__createBGSprite(u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__resetSpecialCommandImage(u32, u32, u32, u32);
u32 dk__COMMAND_DRAW__setBGskip(u32, u32, u32, u32);
u32 gauge_draw_get_global_3485f8(u32, u32, u32, u32);
u32 dk__GAUGE__checkFlag(u32, u32, u32, u32);
u32 dk__Ft4Base__createPacket(u32, u32, u32, u32);
u32 dk__JumpEffect__outInit(u32, u32, u32, u32);
u32 func_0013f030(u32, u32, u32, u32);
u32 func_0013f048(u32, u32, u32, u32);
u32 dk__ObjCamera__reset(u32, u32, u32, u32);
u32 dk__ObjCamera__collision_2(u32, u32, u32, u32);
u32 dk__ObjCamera__destroy(u32, u32, u32, u32);
u32 func_00140dd0(u32, u32, u32, u32);
u32 func_00140df0(u32, u32, u32, u32);
u32 dk__ObjCamera__loadPreset(u32, u32, u32, u32);
u32 func_00140f10(u32, u32, u32, u32);
u32 dk__ObjCamera__setHome(u32, u32, u32, u32);
u32 dk__OctCollFile__isExistPolygon(u32, u32, u32, u32);
u32 vtable_get12(u32, u32, u32, u32);  // vtable_get12
u32 func_00144450(u32, u32, u32, u32);
u32 aabbox_dequantize(u32, u32, u32, u32);
u32 dk__MapFile__setMapFile_2(u32, u32, u32, u32);
u32 dk__MapFile__readRequest(u32, u32, u32, u32);
u32 zero_global_byte_b(u32, u32, u32, u32);  // zero_global_byte_b
u32 func_0014a4b0(u32, u32, u32, u32);
void clear_fields_244_260(u32, u32, u32, u32);  // clear_fields_244_260
u32 dk__Fade__fadeSetup(u32, u32, u32, u32);
u32 func_0014aa58(u32, u32, u32, u32);
u32 dk__Fade__fadeIn(u32, u32, u32, u32);
u32 func_0014aba8(u32, u32, u32, u32);
u32 get_data_359840(u32, u32, u32, u32);  // get_data_359840
u32 get_data_359950(u32, u32, u32, u32);  // get_data_359950
u32 dk__allFadeEnable(u32, u32, u32, u32);
u32 fade_reset_all_screen(u32, u32, u32, u32);
u32 dk__createFieldFadeTask(u32, u32, u32, u32);
void obj_init_fields_14b150(u32, u32, u32, u32);  // obj_init_fields_14b150
u32 func_0014b208(u32, u32, u32, u32);
void func_0014b5e8(u32, u32, u32, u32);
u32 rect_ctor(u32, u32, u32, u32);
u32 gif_send_2qw(u32, u32, u32, u32);
void timer_clear_all(u32, u32, u32, u32);
void func_0014c9d8(u32, u32, u32, u32);
void func_0014c9f0(u32, u32, u32, u32);
u32 func_0014ce20(u32, u32, u32, u32);
u32 func_0014ce30(u32, u32, u32, u32);
u32 dk__Vsync__initGameSpeed(u32, u32, u32, u32);
u32 func_0014cf80(u32, u32, u32, u32);
u32 dk__Vsync__update_frame_time(u32, u32, u32, u32);
void worker_clear_slot(u32, u32, u32, u32);
u32 worker_start(u32, u32, u32, u32);
u32 gif_dma_send_sync(u32, u32, u32, u32);
u32 dbuf_load_frame_fields(u32, u32, u32, u32);
u32 gs_store_image_sync(u32, u32, u32, u32);
u32 dbuf_get_instance(u32, u32, u32, u32);
u32 func_0014e098(u32, u32, u32, u32);
u32 func_0014e0d8(u32, u32, u32, u32);
u32 dbuf_send_copy_packet(u32, u32, u32, u32);
u32 ptr_add752(u32, u32, u32, u32);  // ptr_add752
u32 fpscamera_calc_look_angles(u32, u32, u32, u32);
u32 obj_set_lerp_params(u32, u32, u32, u32);  // obj_set_lerp_params
u32 dk__INFORMATION__openCounter(u32, u32, u32, u32);
u32 dk__TIMER__init(u32, u32, u32, u32);
u32 dk__GET_MUNNY__initNumber(u32, u32, u32, u32);
u32 dk__LEVELUP_INFO__openSummon(u32, u32, u32, u32);
u32 rgba_to_vec4_normalized(u32, u32, u32, u32);
u32 dk__Layout__create(u32, u32, u32, u32);
u32 func_00154408(u32, u32, u32, u32);
u32 dk__GAUGE_ENEMY__setHP(u32, u32, u32, u32);
u32 dk__GAUGE_FRIEND__getBaseSqNum(u32, u32, u32, u32);  // field24_state_code
u32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u32, u32, u32, u32);
u32 func_00156408(u32, u32, u32, u32);
u32 func_001581f8(u32, u32, u32, u32);
u32 dk__RadarRect__createRect(u32, u32, u32, u32);
u32 dk__RadarRect__updateRect(u32, u32, u32, u32);
u32 dk__EventCamera__resetEventInterpolation(u32, u32, u32, u32);  // zero_global_byte_g
u32 dk__BgObj__dtor_a(u32, u32, u32, u32);
u32 fmatrix_identity_thunk(u32, u32, u32, u32);
u32 dk__ObjOcc__init(u32, u32, u32, u32);
void zero_fields_0_4_6_8(u32, u32, u32, u32);  // zero_fields_0_4_6_8
u32 screen_set_display_env(u32, u32, u32, u32);
u32 YS__PAD__clear(u32, u32, u32, u32);
u32 pad_read_port(u32, u32, u32, u32);
u32 pad_remap_port(u32, u32, u32, u32);
u32 pad_update_logical(u32, u32, u32, u32);
u32 pad_lock(u32, u32, u32, u32);
u32 pad_unlock(u32, u32, u32, u32);
u32 func_00167f18(u32, u32, u32, u32);
u32 pad_set_button_map(u32, u32, u32, u32);
u32 YS__FILE__ReadBack(u32, u32, u32, u32);
u32 YS__FILE__ReadBackReserved(u32, u32, u32, u32);
u32 func_001688c8(u32, u32, u32, u32);
u32 bar_find_nth(u32, u32, u32, u32);  // entry_array_find_nth
u32 func_0016a070(u32, u32, u32, u32);
u32 func_0016a080(u32, u32, u32, u32);
u32 YS__OBJ__destroy(u32, u32, u32, u32);
u32 YS__OBJ__dtor_base(u32, u32, u32, u32);
u32 YS__OBJ___OVR_exec(u32, u32, u32, u32);  // to_16a950
u32 YS__OBJ__start_pax(u32, u32, u32, u32);
u32 YS__OBJ__start_effect_at(u32, u32, u32, u32);
u32 YS__OBJ___OVR_leave_req(u32, u32, u32, u32);
u32 YS__OBJ___OVR_leave(u32, u32, u32, u32);
u32 YS__OBJ__SearchByEntry(u32, u32, u32, u32);
u32 YS__OBJ__SearchBySerial(u32, u32, u32, u32);
u32 YS__OBJ__SearchByPart(u32, u32, u32, u32);
u32 func_0016bd10(u32, u32, u32, u32);
u32 func_0016bd60(u32, u32, u32, u32);
extern "C" u32 func_0016bff0(u32, u32, u32, u32) asm("_ZN2YS3OBJ10get_serialEv");
u32 obj_release_part_8b0(u32, u32, u32, u32);
u32 YS__OBJ__collect_collisions18(u32, u32, u32, u32);
u32 YS__OBJ__StopAllByType(u32, u32, u32, u32);
u32 YS__OBJ__StopEndAll(u32, u32, u32, u32);
u32 YS__VM__syscallback(u32, u32, u32, u32);
u32 obj_list_insert(u32, u32, u32, u32);
u32 func_0016e920(u32, u32, u32, u32);
u32 YS__OBJENTRY__ReadRequest(u32, u32, u32, u32);
u32 func_0016f6a0(u32, u32, u32, u32);
u32 set_table_word(u32, u32, u32, u32);  // set_table_word
u32 func_00170320(u32, u32, u32, u32);
u32 YS__CACHE_BUFF__ReadRequestSub(u32, u32, u32, u32);
u32 func_00170518(u32, u32, u32, u32);
u32 func_00170888(u32, u32, u32, u32);
u32 func_001708f8(u32, u32, u32, u32);
u32 func_00170950(u32, u32, u32, u32);
u32 YS__CACHE_BUFF__FixAlloc(u32, u32, u32, u32);  // alloc_align128
void func_00170c00(u32, u32, u32, u32);
u32 func_001758b0(u32, u32, u32, u32);
u32 func_00175af8(u32, u32, u32, u32);
u32 YS__PARTY___OVR_exec_damage(u32, u32, u32, u32);
u32 YS__PARTY___OVR__dead(u32, u32, u32, u32);
u32 func_00177498(u32, u32, u32, u32);
u32 YS__PARTY___OVR_menu_in(u32, u32, u32, u32);
u32 YS__PLAYER__ctor_b(u32, u32, u32, u32);
u32 func_001780d8(u32, u32, u32, u32);
u32 YS__PLAYER__start_player_camera(u32, u32, u32, u32);
u32 YS__PLAYER__attach(u32, u32, u32, u32);
u32 YS__PLAYER___OVR_leave_req(u32, u32, u32, u32);
u32 func_00179f10(u32, u32, u32, u32);
u32 YS__PLAYER__CheckCrown(u32, u32, u32, u32);
u32 table_word_get(u32, u32, u32, u32);
u32 YS__OBJ__prepare_jump_height(u32, u32, u32, u32);
u32 YS__FRIEND___OVR_initialize(u32, u32, u32, u32);
u32 YS__FRIEND__exec_stun(u32, u32, u32, u32);
u32 func_0017e668(u32, u32, u32, u32);
u32 YS__MOTION__id_to_num(u32, u32, u32, u32);
u32 YS__MOTION__start_id(u32, u32, u32, u32);
u32 YS__MOTION__dtor(u32, u32, u32, u32);
u32 func_001802d8(u32, u32, u32, u32);
u32 ys_motion_get_motion_data(u32, u32, u32, u32);
u32 YS__MOTION__get_motion(u32, u32, u32, u32);
u32 motion_release(u32, u32, u32, u32);
u32 func_00181178(u32, u32, u32, u32);
u32 YS__UNIT__SetPlayer(u32, u32, u32, u32);  // store_global_35ed04
u32 YS__OBJ__set_ground_pos(u32, u32, u32, u32);
u32 YS__BTLOBJ__ctor_base(u32, u32, u32, u32);
u32 btlobj_dir_opposes(u32, u32, u32, u32);
u32 YS__BTLOBJ___OVR__dead(u32, u32, u32, u32);
u32 YS__ACT__TABLE__add(u32, u32, u32, u32);
u32 YS__ACT__callback(u32, u32, u32, u32);
u32 u16pair_store(u32, u32, u32, u32);
u32 YS__PARTRAM__set_item_max(u32, u32, u32, u32);
u32 func_00188b68(u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__get_partram(u32, u32, u32, u32);
u32 func_001891b8(u32, u32, u32, u32);
u32 YS__SAVERAM_BATTLE__get_formram(u32, u32, u32, u32);
u32 YS__ANMATR__each_range(u32, u32, u32, u32);
u32 YS__ANMATR__each_trigger(u32, u32, u32, u32);
u32 YS__ATTACK__dtor_base(u32, u32, u32, u32);
u32 YS__ATTACK__set_team(u32, u32, u32, u32);
u32 YS__ATTACK__SetHitmarkPos(u32, u32, u32, u32);
void func_00190128(u32, u32, u32, u32);
u32 YS__TARGET__search_by_kind(u32, u32, u32, u32);
u32 YS__MESSAGE__Set(u32, u32, u32, u32);
u32 YS__MESSAGE__Get(u32, u32, u32, u32);
u32 YS__MESSAGE__GetFilename(u32, u32, u32, u32);
u32 YS__MESSAGE__Exit(u32, u32, u32, u32);
u32 func_00192b30(u32, u32, u32, u32);
u32 func_001940f0(u32, u32, u32, u32);
u32 func_00194108(u32, u32, u32, u32);
u32 YS__AREAINFO__Get(u32, u32, u32, u32);
u32 idset_group_init(u32, u32, u32, u32);
u32 YS__HISTORY__set(u32, u32, u32, u32);
u32 idset_group_contains(u32, u32, u32, u32);
u32 func_00195858(u32, u32, u32, u32);
u32 func_00197780(u32, u32, u32, u32);
u32 func_00197be8(u32, u32, u32, u32);
u32 func_00197c90(u32, u32, u32, u32);
u32 YS__EVENT__LayerOn(u32, u32, u32, u32);
u32 YS__STDOBJ__STDOBJ_base(u32, u32, u32, u32);
u32 YS__STDOBJ___OVR_initialize(u32, u32, u32, u32);
u32 YS__STDOBJ___OVR_voice(u32, u32, u32, u32);
u32 YS__STDOBJ__reset_special_command(u32, u32, u32, u32);
u32 signal_hook_get_or_add(u32, u32, u32, u32);
u32 YS__SIGNAL__Call(u32, u32, u32, u32);
u32 YS__UNIT_GROUP__Search(u32, u32, u32, u32);
u32 YS__OBJ__is_exist(u32, u32, u32, u32);
u32 YS__OBJ__can_decide(u32, u32, u32, u32);
extern "C" u32 func_0019c898(u32, u32, u32, u32) asm("_ZN2YS3OBJ8IsKinokoEi");
u32 func_0019ca20(u32, u32, u32, u32);
u32 YS__LOCKON__release(u32, u32, u32, u32);
u32 YS__RECOM__init(u32, u32, u32, u32);
u32 recom_end_effect(u32, u32, u32, u32);
void func_0019ec88(u32, u32, u32, u32);
u32 YS__BLUR__stop(u32, u32, u32, u32);
u32 YS__JUMPER__get_jump_area(u32, u32, u32, u32);
u32 YS__OBJ_ATTACK__clear(u32, u32, u32, u32);  // array8_free_slots
u32 YS__SHEET__alloc(u32, u32, u32, u32);
u32 YS__SHEET__set(u32, u32, u32, u32);
u32 YS__SHEET__load(u32, u32, u32, u32);
u32 func_001a15d0(u32, u32, u32, u32);
u32 YS__SHEET__Free(u32, u32, u32, u32);
u32 YS__SHEET__save(u32, u32, u32, u32);
u32 YS__SHEET___add_hp(u32, u32, u32, u32);  // entry12_add_clamped
u32 func_001a1a50(u32, u32, u32, u32);
void YS__SHEET__max_drive(u32, u32, u32, u32);
u32 YS__SHEET__set_element_rate(u32, u32, u32, u32);
u32 count_div4_compare(u32, u32, u32, u32);  // count_div4_compare
u32 YS__ITEM__Get(u32, u32, u32, u32);
u32 YS__ITEM__GetNum(u32, u32, u32, u32);
u32 func_001a36e0(u32, u32, u32, u32);
u32 id_in_range_5_7_131(u32, u32, u32, u32);  // id_in_range_5_7_131
u32 func_001a3a78(u32, u32, u32, u32);
u32 YS__EFFECT__Exec(u32, u32, u32, u32);
u32 func_001a4550(u32, u32, u32, u32);
u32 YS__ATTACK_MAGIC__set_pos(u32, u32, u32, u32);
u32 YS__ATTACK_MAGIC__set_line(u32, u32, u32, u32);
u32 YS__PRIZE__ctor(u32, u32, u32, u32);
u32 func_001a4e30(u32, u32, u32, u32);
u32 YS__PRIZE__get_common(u32, u32, u32, u32);
u32 YS__PRIZE__Appear(u32, u32, u32, u32);
u32 prize_appear_scattered_n(u32, u32, u32, u32);
u32 YS__MAGIC__ClearAll(u32, u32, u32, u32);
u32 func_001a6598(u32, u32, u32, u32);
u32 YS__TEAMWORK__Alloc(u32, u32, u32, u32);
u32 func_001a6d08(u32, u32, u32, u32);
u32 YS__BG__GetCrossPos(u32, u32, u32, u32);
u32 YS__ITEM_TABLE__Get(u32, u32, u32, u32);  // table24_find_by_id
u32 YS__TREASURE__TABLE__GetEvent(u32, u32, u32, u32);
u32 YS__TREASURE__TABLE___get(u32, u32, u32, u32);
u32 func_001a8418(u32, u32, u32, u32);
u32 YS__TREASURE__GetInfo(u32, u32, u32, u32);
u32 YS__TREASURE__GetInfoNum(u32, u32, u32, u32);  // mod8_of_difference
u32 sysdata_get_u16_entry(u32, u32, u32, u32);
u32 func_001a8b68(u32, u32, u32, u32);
u32 YS__MEMBER__PartToMemberPart(u32, u32, u32, u32);  // arg_map_0_1_2
u32 ys_area_bgm_set(u32, u32, u32, u32);
u32 YS__OBJDATA___set(u32, u32, u32, u32);
u32 func_001a9350(u32, u32, u32, u32);
u32 func_001ab800(u32, u32, u32, u32);
u32 YS__FONT__GetSequence(u32, u32, u32, u32);  // get_global_1c7cec0
u32 ys_window_tutorial_part_draw(u32, u32, u32, u32);
u32 YS__WINDOW__dtor_base(u32, u32, u32, u32);
u32 YS__WINDOW_BASE__page_end(u32, u32, u32, u32);
u32 YS__WINDOW_BASE___draw(u32, u32, u32, u32);
u32 YS__WINDOW_TUTORIAL__ctor_base(u32, u32, u32, u32);
u32 YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(u32, u32, u32, u32);
u32 YS__RECOV__Exec(u32, u32, u32, u32);
u32 idx_read_file(u32, u32, u32, u32);
u32 idx_read_sectors(u32, u32, u32, u32);
u32 YS__GAMEOVER__GAMEOVER(u32, u32, u32, u32);
u32 YS__GAMEOVER__get_motion(u32, u32, u32, u32);
u32 func_001afaf0(u32, u32, u32, u32);
u32 YS__VOICE__GetPartyNum(u32, u32, u32, u32);
u32 YS__VOICE__dtor_base(u32, u32, u32, u32);
u32 YS__VOICE__stop(u32, u32, u32, u32);
u32 YS__DATABUFF__Read(u32, u32, u32, u32);
u32 YS__ITEMPIC__ReadImage(u32, u32, u32, u32);
u32 path_buffer_free_all(u32, u32, u32, u32);
u32 func_001b3b70(u32, u32, u32, u32);
u32 YS__LIMIT__start_effect(u32, u32, u32, u32);
u32 YS__CHANGEFORM__begin(u32, u32, u32, u32);
u32 YS__CHANGEFORM__Capture(u32, u32, u32, u32);
u32 table_entry_ptr_b(u32, u32, u32, u32);  // table_entry_ptr_b
u32 func_001b77a8(u32, u32, u32, u32);
u32 YS__OBJPART__GetMessageId(u32, u32, u32, u32);
u32 qwbuf_sync_reset(u32, u32, u32, u32);
u32 func_001b83d0(u32, u32, u32, u32);
u32 YS__COMMAND_ELEM__Get(u32, u32, u32, u32);
void func_001b9c28(u32, u32, u32, u32);
void func_001b9c58(u32, u32, u32, u32);
u32 YS__OBJ__LeaveAll(u32, u32, u32, u32);
u32 YS__OBJ__is_valid(u32, u32, u32, u32);  // list_contains_ptr
u32 func_001ba158(u32, u32, u32, u32);
u32 YS__ITEM_EFFECT__end(u32, u32, u32, u32);
u32 func_001ba740(u32, u32, u32, u32);
u32 func_001badd8(u32, u32, u32, u32);
u32 func_001bb468(u32, u32, u32, u32);
u32 YS__MISSION__PostEnd(u32, u32, u32, u32);
u32 YS__MISSION__set_flags528(u32, u32, u32, u32);
u32 YS__MISSION__clear_flags528(u32, u32, u32, u32);
void func_001bc688(u32, u32, u32, u32);
u32 func_001bc778(u32, u32, u32, u32);
u32 YS__COMMAND_MENU__make(u32, u32, u32, u32);
u32 func_001bd2d0(u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__open(u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__close_all(u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__decide_command(u32, u32, u32, u32);
u32 YS__PLAYER_COMMAND__close_submenu(u32, u32, u32, u32);
u32 func_001bdc18(u32, u32, u32, u32);
u32 YS__FIELD_COMMAND__init_area(u32, u32, u32, u32);
u32 YS__FIELD_COMMAND__set_side(u32, u32, u32, u32);
u32 YS__ATTACK_CHECK__dtor(u32, u32, u32, u32);
u32 func_001c0cd8(u32, u32, u32, u32);
u32 YS__SELECTOR__SetPauseMode(u32, u32, u32, u32);  // copy_record_block_to_table
u32 func_001c11a8(u32, u32, u32, u32);
u32 YS__MASSEFFECT__MANAGER__exec(u32, u32, u32, u32);
u32 YS__MASSEFFECT__MANAGER__exec_zsort(u32, u32, u32, u32);
u32 YS__BTLOBJ__tornado(u32, u32, u32, u32);
u32 YS__MASSOBJ__MASSOBJ_base(u32, u32, u32, u32);
u32 func_001c2b58(u32, u32, u32, u32);
u32 sklt_find(u32, u32, u32, u32);
u32 YS__PRIZEEFFECT__Init(u32, u32, u32, u32);
u32 YS__PRIZEEFFECT__get(u32, u32, u32, u32);
u32 YS__SUMMON__get_current_tink_msg(u32, u32, u32, u32);
u32 func_001c8d80(u32, u32, u32, u32);
void func_001c8d98(u32, u32, u32, u32);
u32 func_001c9770(u32, u32, u32, u32);
u32 YS__CROWD_EVENT__CROWD_EVENT_base(u32, u32, u32, u32);
u32 func_001d01e0(u32, u32, u32, u32);
u32 func_001d14a0(u32, u32, u32, u32);
void YS__MISSION2D__init(u32, u32, u32, u32);  // obj_init_28bytes
u32 func_001d16f8(u32, u32, u32, u32);
u32 YS__MISSION_COUNT__set(u32, u32, u32, u32);
u32 YS__MISSION_GAUGE__destroy(u32, u32, u32, u32);
u32 func_001d20a8(u32, u32, u32, u32);
u32 YS__COMBOCOUNTER__reset(u32, u32, u32, u32);
u32 func_001d2210(u32, u32, u32, u32);
u32 sys_table_set_item_stat(u32, u32, u32, u32);
u32 YS__INTERVAL_INFO__push(u32, u32, u32, u32);
u32 func_001d2710(u32, u32, u32, u32);
u32 YS__PRIZE_TR__Scatter(u32, u32, u32, u32);
u32 registry96_find_slot(u32, u32, u32, u32);
u32 registry96_on_add_nop(u32, u32, u32, u32);
u32 registry96_add(u32, u32, u32, u32);
u32 func_001d44d8(u32, u32, u32, u32);
u32 func_001d4550(u32, u32, u32, u32);
u32 YS__SPECIAL_COMMAND__reset(u32, u32, u32, u32);
u32 YS__MISSION_COUNT__add_decayed(u32, u32, u32, u32);
u32 func_001d56c8(u32, u32, u32, u32);
u32 YS__LINK_FLAG__Check(u32, u32, u32, u32);
u32 YS__SCORE__update(u32, u32, u32, u32);
u32 YS__INDICATION__start(u32, u32, u32, u32);
u32 YS__INDICATION__end(u32, u32, u32, u32);
u32 func_001d6a28(u32, u32, u32, u32);
u32 YS__INDICATION__release_lockon(u32, u32, u32, u32);
u32 func_001d6ab0(u32, u32, u32, u32);
u32 YS__ENEMYBASE__ENEMYBASE_base(u32, u32, u32, u32);
u32 YS__MISSION__init_mission2d(u32, u32, u32, u32);
u32 YS__MISSION__WarningGauge(u32, u32, u32, u32);
u32 battle_report_counter_inc(u32, u32, u32, u32);
u32 YS__ENEMYPARAM__Get(u32, u32, u32, u32);
u32 YS__SIZEBLOCK__dtor(u32, u32, u32, u32);
u32 index_pool_free(u32, u32, u32, u32);
u32 YS__CROWDOBJ__dec_child(u32, u32, u32, u32);
u32 func_001dc878(u32, u32, u32, u32);
u32 func_001dc920(u32, u32, u32, u32);
u32 func_001dc9e0(u32, u32, u32, u32);
u32 ryj__EFFECT__Init(u32, u32, u32, u32);
u32 ryj__EFFECT__release_all(u32, u32, u32, u32);
void func_001ddd10(u32, u32, u32, u32);
u32 ryj__PAX__ensure(u32, u32, u32, u32);
u32 ryj__PAX__start(u32, u32, u32, u32);  // scan_list_by_half
u32 ryj__PAX__kill_all(u32, u32, u32, u32);
u32 ryj__PAX__ExecTask(u32, u32, u32, u32);
u32 ryj__PAX__Setup(u32, u32, u32, u32);
u32 ryj__PAX__TaskStart(u32, u32, u32, u32);
u32 entry64_by_field32(u32, u32, u32, u32);  // entry64_by_field32
u32 ryj__LAST_XEMNUS_LASER__init(u32, u32, u32, u32);
u32 ryj__LAST_XEMNUS_LASER__setup(u32, u32, u32, u32);
u32 ryj_xlaser_parts_add(u32, u32, u32, u32);
u32 func_001e2c78(u32, u32, u32, u32);
u32 pppLoopEnd(u32, u32, u32, u32);
u32 ppp_counted_list_items(u32, u32, u32, u32);  // ptr_add4
u32 ppp_counted_list_skip(u32, u32, u32, u32);
u32 dpd_set_monochrome_clut_data(u32, u32, u32, u32);
u32 dpd_set_monochrome_model_data(u32, u32, u32, u32);
u32 dpd_set_monochrome_rsd_data(u32, u32, u32, u32);
u32 ppp_dec_all_timers(u32, u32, u32, u32);
u32 ppp_vram_restore(u32, u32, u32, u32);
u32 ppp_send_fogcol(u32, u32, u32, u32);
u32 pppPartMngGetPos(u32, u32, u32, u32);
u32 pppPartMngGetScl(u32, u32, u32, u32);
u32 pppPartMngGetAng(u32, u32, u32, u32);
u32 pppPartMngGetCol(u32, u32, u32, u32);
u32 pppPartMngIsWaiting(u32, u32, u32, u32);
u32 pppFree(u32, u32, u32, u32);
u32 shape_init_giftag_templates(u32, u32, u32, u32);
void KeLnsClm_Init(u32, u32, u32, u32);
void KeLnsArnd_Init(u32, u32, u32, u32);
void KeLnsCrn_Init(u32, u32, u32, u32);
void KeLnsFls_Init(u32, u32, u32, u32);
u32 sa__EVENT_ALLOC__alloc(u32, u32, u32, u32);
u32 event_heap_free(u32, u32, u32, u32);
u32 read_wk_loaded_cb(u32, u32, u32, u32);
u32 sa__EVENT__request_end(u32, u32, u32, u32);
u32 func_00227818(u32, u32, u32, u32);
u32 sa__READ_WK__set_buffer(u32, u32, u32, u32);
void read_wk_clear(u32, u32, u32, u32);
u32 func_00227d10(u32, u32, u32, u32);
u32 sa__MUSICAL_GAUGE4__update(u32, u32, u32, u32);
u32 sa__MUSICAL_GAUGE3__calcCursorPos(u32, u32, u32, u32);
u32 sa__MUSICAL_COMBO__updateGauge(u32, u32, u32, u32);
u32 sa__MUSICAL_INPUT__updateGauge(u32, u32, u32, u32);
u32 sa__EVENT__getLayoutFileName(u32, u32, u32, u32);
u32 YI__MCARD__queue_delete_ex(u32, u32, u32, u32);
u32 YI__MCARD__EntryInfoRoot(u32, u32, u32, u32);
u32 YI__MCARD__EntryMakeFile(u32, u32, u32, u32);
u32 YI__MCARD__EntryDelete(u32, u32, u32, u32);
u32 func_002361d0(u32, u32, u32, u32);
u32 YI__IMAGE__Init(u32, u32, u32, u32);
u32 tex_upload_build_packet(u32, u32, u32, u32);
u32 YI__IMAGE__InitLoadImage(u32, u32, u32, u32);  // obj_dispatch_bitfield64
u32 YI__IMAGE_FREEZE__dtor(u32, u32, u32, u32);  // set_vtbl_36eac8_then_call
u32 YI__IMAGE_FREEZE__free_images(u32, u32, u32, u32);
u32 func_00237238(u32, u32, u32, u32);
u32 func_00239700(u32, u32, u32, u32);
u32 YI__SEQUENCE__dtor_base(u32, u32, u32, u32);  // set_vtbl_36eb28_then_call
u32 func_00239870(u32, u32, u32, u32);
u32 YI__SEQUENCE__Init(u32, u32, u32, u32);
u32 YI__SEQUENCE__SetNumber(u32, u32, u32, u32);
u32 func_00239d30(u32, u32, u32, u32);
u32 func_0023a918(u32, u32, u32, u32);
u32 func_0023aa18(u32, u32, u32, u32);
u32 func_0023aa38(u32, u32, u32, u32);
u32 YI__SEQUENCE__Control(u32, u32, u32, u32);
u32 YI__SEQUENCE__Draw(u32, u32, u32, u32);
u32 YI__LAYOUT__dtor(u32, u32, u32, u32);  // set_vtbl_36eae8_then_call
u32 YI__LAYOUT__free_sequences(u32, u32, u32, u32);
u32 func_0023c598(u32, u32, u32, u32);
u32 YI__LAYOUT__ChangeNumber(u32, u32, u32, u32);
u32 YI__LAYOUT__Draw(u32, u32, u32, u32);
u32 YI__VIBRATION__Create(u32, u32, u32, u32);
u32 menucommon_boot_reset_ids(u32, u32, u32, u32);
u32 newgame_clear_save_area(u32, u32, u32, u32);
u32 Tz__MenuObj__DestroyObj(u32, u32, u32, u32);
u32 menu_set_allocator(u32, u32, u32, u32);
void menu_free_if_set(u32, u32, u32, u32);
u32 Tz__Layout__setNextNum(u32, u32, u32, u32);
u32 layfile_construct(u32, u32, u32, u32);
u32 Tz__LayFile__dtor_base(u32, u32, u32, u32);
u32 func_0023f848(u32, u32, u32, u32);
void Tz__LayFile__Init(u32, u32, u32, u32);
u32 layfile_release(u32, u32, u32, u32);
u32 func_0023fa08(u32, u32, u32, u32);
u32 global_heap_alloc_caller(u32, u32, u32, u32);
void global_heap_free_if_set(u32, u32, u32, u32);
u32 save_stack_alloc(u32, u32, u32, u32);
u32 save_stack_free(u32, u32, u32, u32);
u32 Tz__MCard__MakeFname(u32, u32, u32, u32);
u32 func_00240be0(u32, u32, u32, u32);
u32 Tz__MCard__SetFileInfo(u32, u32, u32, u32);
u32 Tz__McSys__randomize_buffer(u32, u32, u32, u32);
u32 Tz__Crc__MakeTable(u32, u32, u32, u32);
u32 set_global_crc_m1(u32, u32, u32, u32);  // set_global_crc_m1
u32 crc_byte_update(u32, u32, u32, u32);  // crc_byte_update
u32 Tz__Config__Init(u32, u32, u32, u32);
u32 func_00242b58(u32, u32, u32, u32) asm("_ZN2Tz6Config12isCameraAutoEv");
u32 Tz__Config__isCameraHRev(u32, u32, u32, u32);
u32 Tz__Config__isCameraVRev(u32, u32, u32, u32);
u32 submenu_request_menu_by_id(u32, u32, u32, u32);
u32 submenu_find_index(u32, u32, u32, u32);
u32 heco_get_pos_table(u32, u32, u32, u32);
u32 cana_entry1_is_open(u32, u32, u32, u32);
u32 cana_sel_to_item_index(u32, u32, u32, u32);
u32 Tz__CampMenu__Start(u32, u32, u32, u32);
u32 campmenu_find_entry(u32, u32, u32, u32);
u32 Tz__CMData__Init(u32, u32, u32, u32);
u32 func_002537c8(u32, u32, u32, u32);
u32 Tz__CmTop__ResetCurPos(u32, u32, u32, u32);
u32 func_00257070(u32, u32, u32, u32);
u32 func_00257088(u32, u32, u32, u32);
u32 Tz__CmTop__SetupWarningConfirm(u32, u32, u32, u32);
u32 Tz__CmTop__SetupWarningWin(u32, u32, u32, u32);
u32 func_00257708(u32, u32, u32, u32);
u32 func_00257770(u32, u32, u32, u32);
u32 nth_set_bit_index(u32, u32, u32, u32);  // nth_set_bit_index
u32 func_00258af0(u32, u32, u32, u32);
u32 func_00258b00(u32, u32, u32, u32);
u32 set_short_pair(u32, u32, u32, u32);
void timedraw_set_values(u32, u32, u32, u32);
u32 Tz__CmComm__GetItemIcon(u32, u32, u32, u32);
u32 func_002595b8(u32, u32, u32, u32);
u32 func_002595e8(u32, u32, u32, u32);
u32 Tz__CmItem__isSoraOnly(u32, u32, u32, u32);
u32 func_00263a58(u32, u32, u32, u32);
u32 Tz__CMenuHelp__Create_2(u32, u32, u32, u32);
u32 cmequip_pack_item_slots(u32, u32, u32, u32);
u32 Tz__CmEquip__SortEquip(u32, u32, u32, u32);
u32 Tz__CmEquip__SortItem(u32, u32, u32, u32);
u32 Tz__CmParty__Setup(u32, u32, u32, u32);
u32 cmparty_setup_member_change_confirm(u32, u32, u32, u32);
u32 func_0026d808(u32, u32, u32, u32);
u32 Tz__Selector__Init(u32, u32, u32, u32);
u32 jiminy_message_exit(u32, u32, u32, u32);
u32 func_00274f50(u32, u32, u32, u32);
u32 Tz__Jiminy__FadeOutMainFrameLR(u32, u32, u32, u32);
u32 func_00276608(u32, u32, u32, u32);
u32 func_00276620(u32, u32, u32, u32);
u32 func_002766d0(u32, u32, u32, u32);
u32 func_00276c18(u32, u32, u32, u32);
u32 func_00276c50(u32, u32, u32, u32);
u32 Tz__Jiminy__CreateHelp(u32, u32, u32, u32);
u32 Tz__CmConfig__UpdateList(u32, u32, u32, u32);
u32 cmconfig_update_help_mess(u32, u32, u32, u32);
u32 Tz__CmConfig__UpdateActive(u32, u32, u32, u32);
u32 cmconfig_update_enable_button(u32, u32, u32, u32);
extern "C" u32 func_002800d0(u32, u32, u32, u32) asm("_ZN2Tz9GumiPause12UpdateAdviceEv");
u32 Tz__GumiPause__CreateAdvice(u32, u32, u32, u32);
u32 partyinfo_setup(u32, u32, u32, u32);
u32 Tz__PartyInfo__dtor(u32, u32, u32, u32);
u32 func_00281238(u32, u32, u32, u32);
u32 func_00281f40(u32, u32, u32, u32);
u32 Tz__ItemInfo__SetItemInfo(u32, u32, u32, u32);  // memset_1920
u32 item_info_clear_table(u32, u32, u32, u32);
u32 Tz__ItemInfo__ItemInfo(u32, u32, u32, u32);
u32 Tz__CmTutorial__CreateList(u32, u32, u32, u32);
u32 cmtutorial_fade_out_page(u32, u32, u32, u32);
u32 Tz__CmTutorial__GetDrawList(u32, u32, u32, u32);
u32 Tz__CmTutorial__Setup(u32, u32, u32, u32);
u32 Tz__Mg2DTron__Mg2DTron(u32, u32, u32, u32);
u32 Tz__Mg2DTron__Leave(u32, u32, u32, u32);
u32 func_00287bc0(u32, u32, u32, u32);
u32 func_00287bd0(u32, u32, u32, u32);
u32 clear_global_flag_return_m1(u32, u32, u32, u32);  // clear_global_flag_return_m1
void store_global_m1_pair(u32, u32, u32, u32);
u32 func_00287cc0(u32, u32, u32, u32);
u32 func_00287dc0(u32, u32, u32, u32);
u32 menubasic_set_menu_id(u32, u32, u32, u32);
u32 func_00288b78(u32, u32, u32, u32);
u32 Tz__Select__Alloc(u32, u32, u32, u32);
void Tz__Select__Free(u32, u32, u32, u32);
u32 func_002891e8(u32, u32, u32, u32);
u32 func_0028af18(u32, u32, u32, u32);
u32 func_0028b040(u32, u32, u32, u32);
u32 func_0028b1b0(u32, u32, u32, u32);
u32 Tz__SaveFile__Init(u32, u32, u32, u32);
u32 Tz__SaveFile__free(u32, u32, u32, u32);
u32 func_0028c4f8(u32, u32, u32, u32);
u32 func_0028ca78(u32, u32, u32, u32);
u32 lightcur_init_fields(u32, u32, u32, u32);
u32 func_0028da70(u32, u32, u32, u32);
u32 func_0028dac8(u32, u32, u32, u32);
u32 Tz__MenuUtil__GetLaySeq(u32, u32, u32, u32);
u32 Tz__SelHist__Create(u32, u32, u32, u32);
void func_0028fb68(u32, u32, u32, u32);
u32 Tz__MenuFile__free(u32, u32, u32, u32);
u32 func_00290940(u32, u32, u32, u32);
u32 Tz__MenuFile__buildData(u32, u32, u32, u32);
u32 func_002925c0(u32, u32, u32, u32);
u32 func_00292630(u32, u32, u32, u32);
u32 unitload_reset_requests(u32, u32, u32, u32);
u32 func_00293c40(u32, u32, u32, u32);
u32 func_00293d80(u32, u32, u32, u32);
u32 func_00293db8(u32, u32, u32, u32);
u32 func_00293eb0(u32, u32, u32, u32);
u32 func_00294000(u32, u32, u32, u32);
extern "C" u32 func_002941a8(...) asm("_ZN2Tz6JmInfo11isWorldOpenEPKNS_15JmWorldDataInfoE");
u32 Tz__JmWorldSel__GetCur2Idx(u32, u32, u32, u32);
u32 Tz__JmWorldSel__GetId2Info(u32, u32, u32, u32);
u32 Tz__JmCollection__Cur2SelNum(u32, u32, u32, u32);
u32 Tz__JmDic__CrearCharaObj(u32, u32, u32, u32);
u32 Tz__JmNewInfo__SetPuzzlePieceFlg(u32, u32, u32, u32);
u32 Tz__JmPuzzle__GetImageInfo(u32, u32, u32, u32);  // list_entry_by_index_checked
u32 OvlShop__ItemShop__SetupConfirm(u32, u32, u32, u32);
u32 func_002b6ab8(u32, u32, u32, u32);
u32 ssl_clear_bank(u32, u32, u32, u32);
u32 ssl_cmd10(u32, u32, u32, u32);
u32 ssl_se_transfer(u32, u32, u32, u32);
u32 ssl_iop_voice_transfer(u32, u32, u32, u32);
u32 ssl_bgm_stop(u32, u32, u32, u32);
u32 ssl_bgm_fade(u32, u32, u32, u32);
u32 ssl_se_play(u32, u32, u32, u32);
u32 ssl_se_stop(u32, u32, u32, u32);
u32 ssl_se_fade(u32, u32, u32, u32);
u32 ssl_cmd50(u32, u32, u32, u32);
u32 ssl_get_iop_buffer(u32, u32, u32, u32);
u32 ssl_pcm_stop(u32, u32, u32, u32);
u32 voice_stream_reset(u32, u32, u32, u32);
u32 voice_stream_setup(u32, u32, u32, u32);
u32 se_bank_reset_slots_2_3(u32, u32, u32, u32);
u32 SOUND__worldInit(u32, u32, u32, u32);
u32 func_002ba2e8(u32, u32, u32, u32);
u32 func_002ba390(u32, u32, u32, u32);
u32 func_002ba848(u32, u32, u32, u32);
u32 SOUND__voicePlay(u32, u32, u32, u32);
u32 func_002baa60(u32, u32, u32, u32);
u32 transfer_request(u32, u32, u32, u32);
void se3d_set_distance_scale(u32, u32, u32, u32);
u32 se3d_node_check_handle(u32, u32, u32, u32);
u32 next_global_id(u32, u32, u32, u32);  // next_global_id
u32 obj_init_with_temp_blocks(u32, u32, u32, u32);  // obj_init_with_temp_blocks
u32 SOUND__destroySeBank(u32, u32, u32, u32);
u32 SOUND__destroyIopVoiceBank(u32, u32, u32, u32);
extern "C" u32 func_002bc798(u32, u32, u32, u32) asm("_ZN5SOUND10SE3DEnableEv");
void SE_BANK__setFieldMode(u32, u32, u32, u32);
u32 SE_BANK__clearField(u32, u32, u32, u32);
u32 sound_stream_fade(u32, u32, u32, u32);
u32 global_cleanup(u32, u32, u32, u32);
u32 worldmap__Obj__ctor_2(u32, u32, u32, u32);
u32 worldmap__Manager__readPackEnable(u32, u32, u32, u32);
u32 worldmap__Symbol__setState(u32, u32, u32, u32);
u32 func_002c1b48(u32, u32, u32, u32);
u32 worldmap__Gumi__setState(u32, u32, u32, u32);
u32 func_002c23d8(u32, u32, u32, u32);
u32 dk__WM_OBJ__WM_OBJ_base(u32, u32, u32, u32);
u32 worldmap__CameraManager__initialize(u32, u32, u32, u32);
u32 func_002c6218(u32, u32, u32, u32);
u32 worldmap__CameraManager__remove(u32, u32, u32, u32);
u32 worldmap__ObjCamera__create(u32, u32, u32, u32);
u32 Ti__MiniGame__dtor_base(u32, u32, u32, u32);
u32 func_002cf268(u32, u32, u32, u32);
u32 Ti__LFlag__set(u32, u32, u32, u32);
u32 func_002cf2d0(u32, u32, u32, u32);
u32 Ti__MGObj__release_work(u32, u32, u32, u32);
u32 obj_init_field1416_bit800(u32, u32, u32, u32);  // obj_init_field1416_bit800
u32 Ti__MGObj__clear_fields(u32, u32, u32, u32);
u32 Ti__MGObj__dtor_2(u32, u32, u32, u32);
u32 func_002d0f38(u32, u32, u32, u32);
u32 Ti__MGOarashi__MGOarashi(u32, u32, u32, u32);
u32 Ti__MGOarashi__task_pre_exec(u32, u32, u32, u32);
u32 func_002d2948(u32, u32, u32, u32);
u32 Ti__MGOarashiGimObj__dtor_2(u32, u32, u32, u32);
u32 Ti__MGHachimitsuYukidama__dtor_2(u32, u32, u32, u32);
u32 Ti__MGHachimitsuPod__set_run_effect(u32, u32, u32, u32);
u32 Ti__MGJump__MGJump(u32, u32, u32, u32);
u32 set_vtbl_362d20(u32, u32, u32, u32);  // set_vtbl_362d20
u32 Ti__MG_ALEscape__MG_ALEscape(u32, u32, u32, u32);
u32 Ti__MG_EHSidecar__MG_EHSidecar(u32, u32, u32, u32);
u32 in_even_range(u32, u32, u32, u32);  // in_even_range
u32 Ti__IntervalVoice__IntervalVoice(u32, u32, u32, u32);
u32 to_2e7458(u32, u32, u32, u32);  // to_2e7458
u32 editsave_flag_ctor(u32, u32, u32, u32);
u32 editsave_flag_init(u32, u32, u32, u32);
u32 editsave_state_ctor_b(u32, u32, u32, u32);
u32 editsave_state_init(u32, u32, u32, u32);
u32 Ts__EDITSAVE__init(u32, u32, u32, u32);
u32 Ts__TARGET_SEARCHER__init(u32, u32, u32, u32);
u32 Ts__TARGET_SEARCHER__add(u32, u32, u32, u32);
u32 func_002e9cb8(u32, u32, u32, u32);
u32 Ts__TRINITY_SHOT_OBJ__ctor_2(u32, u32, u32, u32);
void menu__Widget__ctor(u32, u32, u32, u32);  // obj_ctor_3637e0
u32 menu__Mode__get(u32, u32, u32, u32);  // get_data_1e2c088
u32 func_002eec58(u32, u32, u32, u32);
u32 menu__Motion__push(u32, u32, u32, u32);
u32 menu__ImageWidget__clearCache(u32, u32, u32, u32);
u32 qwbuf_select_by_pause(u32, u32, u32, u32);
u32 SysDataKH2__Init(u32, u32, u32, u32);
u32 get_region_code(u32, u32, u32, u32);
u32 SysDataKH2__MergeProgress(u32, u32, u32, u32);
u32 SysDataKH2__Update(u32, u32, u32, u32);
u32 YS__LANDING__ReadRequest(u32, u32, u32, u32);
u32 sceGsSyncPath(u32, u32, u32, u32);
u32 sceGsExecLoadImage(u32, u32, u32, u32);
u32 dma_wait_channel_stop(u32, u32, u32, u32);
u32 sceDmaGetChan(u32, u32, u32, u32);
u32 sceDmaSend(u32, u32, u32, u32);
u32 sceVu0CopyVector(u32, u32, u32, u32);  // memcpy16
u32 sceCdSync(u32, u32, u32, u32);
u32 sceCdDiskReady(u32, u32, u32, u32);
u32 sceCdBreak(u32, u32, u32, u32);
u32 sceMcOpen(u32, u32, u32, u32);
u32 bsearch(u32, u32, u32, u32);
u32 memcpy(u32, u32, u32, u32);
u32 memset(u32, u32, u32, u32);
u32 sprintf(u32, u32, u32, u32);
u32 strcpy(u32, u32, u32, u32);
u32 strlen(u32, u32, u32, u32);  // strlen
u32 strtol(u32, u32, u32, u32);
u32 func_00305240(u32, u32, u32, u32);
u32 func_00305260(u32, u32, u32, u32);
u32 func_00305350(u32, u32, u32, u32);
u32 func_003054b0(u32, u32, u32, u32);
u32 func_00305510(u32, u32, u32, u32);
u32 func_00305620(u32, u32, u32, u32);
u32 func_00305640(u32, u32, u32, u32);
u32 func_00305660(u32, u32, u32, u32);
u32 func_003058a0(u32, u32, u32, u32);
u32 func_00305a30(u32, u32, u32, u32);
u32 func_00305a40(u32, u32, u32, u32);
u32 DisableDmac(u32, u32, u32, u32);
u32 kprintf_deci2_putc(u32, u32, u32, u32);
u32 kprintf_sio_putc(u32, u32, u32, u32);
u32 sceSifExitCmd(u32, u32, u32, u32);
u32 isceSifSendCmd(u32, u32, u32, u32);
u32 fileio_init_sema(u32, u32, u32, u32);
u32 loadfile_load_module(u32, u32, u32, u32);
u32 exec_copy_args(u32, u32, u32, u32);
u32 exec_init_tlb(u32, u32, u32, u32);
u32 thread_exit(u32, u32, u32, u32);
u32 SetT2(u32, u32, u32, u32);
u32 InitTLB(u32, u32, u32, u32);
u32 std__type_info__base_dtor(u32, u32, u32, u32);  // set_vtbl_367878
u32 __class_type_info__base_dtor(u32, u32, u32, u32);
u32 std__exception__base_dtor(u32, u32, u32, u32);  // set_vtbl_367910
u32 eh_globals_gthread_key_create(u32, u32, u32, u32);
u32 __errno(u32, u32, u32, u32);  // get_global_365c48
u32 clear_fixed_blocks(u32, u32, u32, u32);  // clear_fixed_blocks
u32 big_obj_dtor(u32, u32, u32, u32);  // big_obj_dtor
u32 dk__Obj2D__dtor_base(u32, u32, u32, u32);
u32 dk__Sprite__dtor_2(u32, u32, u32, u32);
u32 dk__Sprite__dtor_3(u32, u32, u32, u32);
u32 list_unlink_off124(u32, u32, u32, u32);
u32 func_0031fec0(u32, u32, u32, u32);
u32 func_0031ffc0(u32, u32, u32, u32);
u32 list_unlink_off24(u32, u32, u32, u32);
u32 func_003204c8(u32, u32, u32, u32);
u32 list_unlink_off36(u32, u32, u32, u32);
u32 table_find_or_add(u32, u32, u32, u32);
u32 list_remove_by_ptr(u32, u32, u32, u32);
u32 list_unlink_off32(u32, u32, u32, u32);

extern u8 D_00321790;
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
extern u8 D_00347d00;
extern u8 D_00347d18;
extern u8 dk_sprite_message_vtable;
extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_managers;
extern u8 dk_obj2d_vtable;
extern u8 D_00348000;
extern u8 dk_obj_camera_instance;
extern u8 dk_fade_all;
extern u8 dk_rect_vtable;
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
extern u8 ys_window_credit_vtable;
extern u8 ys_window_vtable;
extern u8 ys_voice_iop_vtable;
extern u8 ys_voice_vtable;
extern u8 ys_pierrot_vtable;
extern u8 ys_player_command_vtable;
extern u8 D_00351248;
extern u8 ys_prizebox_vtable;
extern u8 ys_masseffect_manager_vtable;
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
extern u8 ys_sizeblock_vtable;
extern u8 ppp_part_pos;
extern u8 yi_image_freeze_vtable;
extern u8 yi_sequence_vtable;
extern u8 yi_layout_vtable;
extern u8 tz_layout_vtable;
extern u8 tz_lay_file_vtable;
extern u8 tz_save_file_vtable;
extern u8 tz_light_cur_vtable;
extern u8 tz_menu_file_vtable;
extern u8 worldmap_message_widget_vtable;
extern u8 worldmap_gumi_vtable;
extern u8 worldmap_obj_widget_vtable;
extern u8 dk_wm_exit_vtable;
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
extern u8 ts_trinity_shot_obj_vtable;
extern u8 menu_widget_vtable;
extern u8 menu_window_vtable;
extern u8 menu_layout_widget_vtable;
extern u8 tz_cm_tutorial_vtable;
extern u8 vmi_class_type_info_vtable;
extern u8 si_class_type_info_vtable;
extern u8 class_type_info_vtable;
extern u8 std_bad_typeid_vtable;
extern u8 std_bad_cast_vtable;
extern u8 std_bad_exception_vtable;
extern u8 str_mg_lm_mu_2ld_fmt;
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
extern u8 dk_vsync_game_speed_lerp;
extern u8 pad_button_map_stack;
extern u8 D_00ffffff;
extern u8 ys_cache_buff_block_sizes;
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
extern u8 D_01d5ba10;
extern u8 sound_state_stack;
extern u8 sound_seb_filename_buf;
extern u8 sound_wave_filename_buf;
extern u8 bgm_music_path_buf;
extern u8 sound_bgm_wave_filename_buf;
extern u8 D_01e38e68;

// 00106108: moved to src/naka/libkn/memoryallocator.cpp

// 00106420: moved to src/naka/libkn/memoryallocator.cpp

void friend_obj_set_warp_point(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00113450: definition moved into src/anon/unit_001117d8.cpp

void func_0011d440(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0011d440: definition moved into src/anon/unit_0011c128.cpp

void skeleton_matrices_invalidate(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00124828: definition moved into src/anon/unit_00123990.cpp

void kn__Vif1PacketBuffer__releasePacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00133630: definition moved into src/anon/unit_00131418.cpp

u32 kn__Vif1__isBusy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00134020: definition moved into src/anon/unit_00133cf0.cpp

void dk__Sprite__getPosAddOffset(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00138c90: definition moved into src/anon/unit_00138480.cpp

void dk__ObjCamera__clearState(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013f538: definition moved into src/anon/unit_0013ef70.cpp

void zero_6_halfwords(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00144e30: definition moved into src/anon/unit_00144450.cpp

void clear_fields_244_260(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014a988: definition moved into src/harata/libdk/fade.cpp

void zero_fields_0_4_6_8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001666a0: definition moved into src/anon/unit_001664c0.cpp

void YS__CACHE_BUFF__SetPlayerBlockSize(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016fab0: definition moved into src/anon/unit_0016e8f8.cpp

u32 ys_cache_flush_is_requested(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00170c38: definition moved into src/anon/unit_0016e8f8.cpp

u32 func_001740b8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001740b8: definition moved into src/anon/unit_00171e58.cpp

// 00177a28: moved to src/yasui/libys/party.cpp

void npc_rtn_action_reset(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018c438: definition moved into src/yasui/libys/npc.cpp

void YS__COLLISION_FLAG__clear(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019f480: definition moved into src/anon/unit_0019ee80.cpp

// 001ac6a0: moved to src/anon/unit_001abb28.cpp

void YS__CHANGEIN__CHANGEIN(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b5ce8: definition moved into src/anon/unit_001b2780.cpp

u32 ryj__EFFECT__set_data(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dc540: definition moved into src/anon/unit_001dbfd8.cpp

void func_001ddd10(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ddd10: definition moved into src/anon/unit_001ddcf0.cpp

void ryj_laser_init_index(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e0cb8: definition moved into src/anon/unit_001e0cb8.cpp

void ppp_angle_loop_init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001f0080: definition moved into src/anon/unit_001ef780.cpp

void KeThCp_Init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002223e0: definition moved into src/anon/unit_00221e28.cpp

void sa__MUSICAL_CLEAR__destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 002284e8: moved to src/anon/unit_00228490.cpp (linked unit)

void sa__MUSICAL_SCORE__destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 002296f8: moved to src/sasa/musical_score.cpp (linked unit)

void sa__MUSICAL_TARGET__destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0022b5c0: moved to src/sasa/musical_target.cpp (linked unit)

void sa__ROUND_NUMBER__destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0022c410: moved to src/sasa/event_countdown.cpp (linked unit)

void Tz__LayFile__Init(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023f8a8: definition moved into src/anon/unit_0023f5b8.cpp

void SE_BANK__setFieldMode(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bce40: definition moved into src/anon/unit_002bc978.cpp

void dk_wm_total_info_call_slot16_if_set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c1478: definition moved into src/anon/unit_002c10e0.cpp

void dk__WM_LANDING_INFO__destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x2c8520: moved to src/anon/unit_002c7e68.cpp


void dk_wm_glanding_info_call_slot16_if_set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x2c9ea8: moved to src/anon/unit_002c9998.cpp


u32 Ti__MGOarashi__reset_and_pre_exec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d18e8: definition moved into src/anon/unit_002cf260.cpp

void Ts__TARGET_SEARCHER__reset(u32 a0, u32 a1, u32 a2, u32 a3);  // 002e9fa8: moved to src/anon/unit_002e9a00.cpp

// 002eeee8: moved to src/anon/unit_002ee8a8.cpp

// 002eefa8: moved to src/anon/unit_002ee8a8.cpp

void zero_two_words(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00319d20: definition moved into src/anon/unit_003197d0.cpp

void YS__WINDOW_OBJ2D__destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031f910: definition moved into src/anon/unit_0031f2f8.cpp
