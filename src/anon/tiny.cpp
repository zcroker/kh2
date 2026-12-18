/*
 * System overview: auto-generated collection file of short functions from different systems,
 *   grouped by build options rather than by system (merged from: jtraps_wrappers.cpp).
 * Not in the current build list (no object file is made from it); 123 unit files note that code
 *   came from here, so it is probably kept as a record of the earlier split.
 * Functions: func_001395a8, func_001395f8, func_001396c0.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"

// merged from: jtraps_wrappers.cpp
void __deregister_frame_info_bases(void*);
void TASK_MANAGER__removeTask(void*);
void menu_lookup_table_id(void*);
void kn_vif1_add_end_packet(void*);
void kn__Vif1__sync(void*);
void kn_position_buffer_reset(void*);
void kn__Friend__searchEnemy_free(void*);
void kn__vrand(void*);  // int_to_float_scaled
void kn__Motion__duplicateMotionContext(void*);
void dk_bgse_stop_current(void*);
void dk__Sprite__update(void*);
extern "C" void dk_Aabbox_set_vectors(void*) asm("_ZN2dk6Aabbox3setERKN2kn7FVectorES4_");
void dk__Aabbox__setMerge(void*);
void pyramid_corners_to_planes(void*);
void dk__MapFile__clear(void*);
void dk__BILLBOARD__exit(void*);
void dk__INFORMATION__init(void*);
void dk__INFORMATION__exit(void*);
void dk__INFORMATION__on(void*);
void dk__INFORMATION__off(void*);
void dk__COUNTER__releaseAlert(void*);
void Tz__Layout__End(void*);
void dk__GAUGE_ENEMY__end(void*);
void dk__GAUGE_FRIEND__cure(void*);
void dk_octree_get_model_obj(void*);
void dk__Octree__showSky(void*);
void dk__Octree__hideSky(void*);
void fmatrix_set_identity(void*);
void idx_load_gumi(void*);
void YS__PLAYER__detach(void*);
void YS__STDOBJ___OVR__destroy(void*);
void btlobj_dead_stop_all(void*);
void npc_rtn_action_reset(void*);
void message_measure_page(void*);
void idset_groups_init_all(void*);
void YS__WINDOW__close(void*);
void YS__ACTION_JUMP__start(void*);
void func_00105110(void*);
void YS__STDOBJ___OVR_voice(void*);
void YS__ACTION__jump(void*);
void timer_get_count(void*);
void YS__SINGLETON_SE__stop(void*);
void YS__FIELD_COMMAND__init_field(void*);
void dpd_setup(void*);
void pppSetFogParam(void*);
void pppAlloc(void*);  // alloc_aligned16
void gs_send_fogcol(void*);
void ke_lns_arnd_update_shape(void*);
void ke_lns_crn_update_shape(void*);
void ke_lns_fls_update_shape(void*);
void read_wk_loaded_cb(void*);
void func_00236830(void*);
void YI__IMAGE_CACHE__Reset(void*);
void Tz__CMData__ReadCallback(void*);
void Tz__SelHist__LeaveAll(void*);
void Tz__CmTop__LeaveListSubWin(void*);
void cmequip_free_item_info(void*);
void itempicdraw_reset_state(void*);
void Tz__CmAbility__Exit(void*);
void Tz__PartyInfo__dtor(void*);
void cmnewflg_set_sram_bit(void*);
void func_0028da70(void*);
void ssl_set_reverb_depth(void*);
void ssl_bgm_transfer(void*);
void ssl_bgm_cmd18(void*);
void ssl_voice_play(void*);
void ssl_all_voice_stop(void*);
void ssl_cmd41(void*);
void ssl_rpc_func2(void*);
void ssl_pcm_stop(void*);
void YS__OBJ___OVR_exec(void*);  // to_16a950
void Ti__IntervalVoice__stop(void*);
void editsave_flag_init(void*);
void editsave_state_init(void*);
void __ieee754_asinf(void*);
void __ieee754_powf(void*);
void strchr(void*);  // memset
void func_00139858(s32);
void dk__Obj2D__selectManager(s32);
void dk__Obj2D__DestroyLoop(s32);
void dk__Obj2D__hideGroup(s32);
void kn__VU1Draw__kick(s32);
void func_001069f8(s32);
void dk__Camera__crossFadeStart(s32);
void DelayThread(s32);
void sceGsSyncV(s32);
void dk__Obj2D__leaveGroup(s32);
void cmitem_set_category(s32);
namespace Tz {}
void func_00257530(s32);
void Tz__CmComm__SetDrawMunnies(s32);
void Tz__CmComm__SetDrawTime(s32);
void Tz__LayMsg__setMsg_2(s32);
void ssl_rpc_func1(s32);
void YS__LIBRETTO__exec(s32);
void Ti__MGOarashi__reset_and_pre_exec(s32);
void Ti__MGHachimitsu__exec(s32);
void Ti__MGHachimitsu__post_exec(s32);
void Ti__MGJump__pre_exec(s32);
void Ti__MGJump__draw(s32);
void Ti__MGJump__update_camera(s32);
void Ti__MG_ALEscape__calc_afp_matrix(s32);
void saveram_static_init(s32, s32);
void camera_static_init_destruct(s32, s32);
void unit_0010aef0__static_init_and_destroy(s32, s32);
void kn__Friend__static_init_and_destroy(s32, s32);
void vif1_static_init_destruct(s32, s32);
void light_static_init(s32, s32);
void dk__Obj2D__static_init_and_destroy(s32, s32);
void unit_00141100__static_init_and_destroy(s32, s32);
void unit_00148ef0__static_init_and_destroy(s32, s32);
void dk__Area__static_init_and_destroy(s32, s32);
void unit_00149fa8__static_init_and_destroy(s32, s32);
void dk__Fade__static_init_and_destroy(s32, s32);
void unit_0014d680__static_init_and_destroy(s32, s32);
void dk__LightCycleCamera__static_init_and_destroy(s32, s32);
void dk__TalkCamera__static_init_and_destroy(s32, s32);
void dk__TargetCamera__static_init_and_destroy(s32, s32);

void __deregister_frame_info(BD_VALUE* bd);  // 0x001008d0: definition moved into src/libgcc/unwind-dw2-fde.c
// 00102670: moved to src/global/unit_001022c0.cpp
// 00103398: Tz::MenuBasic::GetMenuNameId, moved to src/common/unit_001031b0.cpp
void kn__VU1Draw__close(BD_VALUE* bd);  // 00109e18: moved to src/anon/unit_00109c30.cpp
void kn__VU1Draw__wait(BD_VALUE* bd);  // 00109e90: moved to src/anon/unit_00109c30.cpp
void kn_position_buffer_reset_thunk(BD_VALUE* bd);  // 0x0010b450: definition moved into src/anon/unit_0010b450.cpp
void kn__Friend__searchEnemy_lockon(BD_VALUE* bd);  // 0x0010d900: definition moved into src/anon/unit_0010d900.cpp
void func_0010f648(BD_VALUE* bd);  // 0x0010f648: definition moved into src/anon/unit_0010f338.cpp
void motion_duplicate_context_thunk(BD_VALUE* bd);  // 0x0011d710: definition moved into src/anon/unit_0011c128.cpp
// 001369b8: moved to src/harata/libdk/bgse.cpp
void dk__SpriteMessage__update(BD_VALUE* bd);  // 0x001390a8: definition moved into src/anon/unit_00138480.cpp
void dk__Aabbox__Aabbox_vv_base(BD_VALUE* bd);  // 0x001444b0: definition moved into src/anon/unit_00144450.cpp
void dk__Aabbox__Aabbox_merge(BD_VALUE* bd);  // 0x001444f8: definition moved into src/anon/unit_00144450.cpp
void pyramid_corners_to_planes_thunk(BD_VALUE* bd);  // 0x00146bd8: definition moved into src/anon/unit_00145600.cpp
// 001491c0: moved to src/harata/libdk/mapfile.cpp
void dk__LAYER_MAP__finalizer(BD_VALUE* bd);  // 0x0014f1e0: definition moved into src/anon/unit_0014ecb8.cpp
void func_0014f208(BD_VALUE* bd);  // 0x0014f208: definition moved into src/anon/unit_0014ecb8.cpp
void dk__LAYER_MISSION__finalizer(BD_VALUE* bd);  // 0x0014f220: definition moved into src/anon/unit_0014ecb8.cpp
void dk__LAYER_MISSION__on(BD_VALUE* bd);  // 0x0014f238: definition moved into src/anon/unit_0014ecb8.cpp
void dk__LAYER_MISSION__off(BD_VALUE* bd);  // 0x0014f250: definition moved into src/anon/unit_0014ecb8.cpp
void dk_counter_release_alert_thunk(BD_VALUE* bd);  // 0x00150648: definition moved into src/anon/unit_0014ecb8.cpp
void dk__Layout__exit(BD_VALUE* bd);  // 0x00153c80: definition moved into src/anon/unit_00153678.cpp
// 00154b80: moved to src/anon/unit_00153ea0.cpp
void gauge_enemy_end_thunk(BD_VALUE* bd);
// 001554a8: moved to src/anon/unit_00153ea0.cpp
void gauge_friend_cure_thunk(BD_VALUE* bd);
// 0015ef38: moved to src/harata/libdk/map.cpp
// 0015f6e8: moved to src/harata/libdk/map_effect.cpp
// 0015f700: moved to src/harata/libdk/map_effect.cpp
void fmatrix_identity_thunk(BD_VALUE* bd);  // 0x001616d8: definition moved into src/anon/unit_001614e8.cpp
// 00179ea0: moved to src/yasui/libys/player.cpp
// 00186008: moved to src/anon/unit_00185d10.cpp
void YS__BTLOBJ___OVR__destroy(BD_VALUE* bd);
// 00187850: moved to src/anon/unit_00185d10.cpp
void YS__BTLOBJ___OVR__dead(BD_VALUE* bd);
void npc_trap_rtn_action_clear(BD_VALUE* bd);  // 0x0018c420: definition moved into src/yasui/libys/npc.cpp
// 00192800: moved to src/yasui/libys/message.cpp
void ys_trap_idset_groups_init(BD_VALUE* bd);  // 0x00195738: definition moved into src/anon/unit_00194790.cpp
// 001acda8: moved to src/anon/unit_001abb28.cpp
// 001b20f0: moved to src/anon/unit_001b1d20.cpp
void YS__OBJCLSN__free(BD_VALUE* bd);  // 0x001b78b8: definition moved into src/anon/unit_001b6a50.cpp
// 0x1c8b30: moved to src/yasui/libys/summon.cpp
void YS__ACTION_LKDASH_JUMP__jump(BD_VALUE* bd);  // 0x001ce838: definition moved into src/anon/unit_001ce6e8.cpp
void YS__MISSION_TIMER__get(BD_VALUE* bd);  // 0x001d1998: definition moved into src/anon/unit_001d14e0.cpp
void singleton_se_stop_bd(BD_VALUE* bd);  // 0x001d5700: definition moved into src/anon/unit_001d4f40.cpp
void YS__SINGLETON_SE__dtor(BD_VALUE* bd);  // 0x001d5718: definition moved into src/anon/unit_001d4f40.cpp
void YS__INDICATION__init_field(BD_VALUE* bd);  // 0x001d68e0: definition moved into src/anon/unit_001d68e0.cpp
void dpd_setup_bd(BD_VALUE* bd);  // 0x001dbfd8: definition moved into src/anon/unit_001dbfd8.cpp
void ryj__EFFECT__SetFogRange(BD_VALUE* bd);  // 0x001dd1b0: definition moved into src/anon/unit_001dbfd8.cpp
void ppp_alloc_bd(BD_VALUE* bd);  // 0x001e2b78: definition moved into src/anon/unit_001e0cb8.cpp
void ppp_send_fogcol(BD_VALUE* bd);  // 0x001e6630: definition moved into src/anon/unit_001e0cb8.cpp
void pppKeLnsArnd(BD_VALUE* bd);  // 0x001fa830: definition moved into src/anon/unit_001fa1b8.cpp
void pppKeLnsCrn(BD_VALUE* bd);  // 0x001fabc8: definition moved into src/anon/unit_001fa1b8.cpp
void pppKeLnsFls(BD_VALUE* bd);  // 0x001fad78: definition moved into src/anon/unit_001fa1b8.cpp
void sa__EVENT__motionCallback(BD_VALUE* bd);  // 0x002330b0: definition moved into src/anon/unit_00232f08.cpp
void to_236830(BD_VALUE* bd);  // 0x00236788: definition moved into src/anon/unit_00236180.cpp
void trap_yi_image_cache_reset(BD_VALUE* bd);  // 0x00236ce0: definition moved into src/anon/unit_00236180.cpp
void cmdata_bd_read_callback(BD_VALUE* bd);  // 0x002539d0: definition moved into src/anon/unit_002530c8.cpp
void cmload_selhist_leave_all(BD_VALUE* bd);  // 0x0025f550: definition moved into src/anon/unit_0025da20.cpp
void cmitem_leave_list_sub_win(BD_VALUE* bd);  // 0x002631f8: definition moved into src/anon/unit_0025f6b8.cpp
void Tz__CmEquip__Exit(BD_VALUE* bd);  // 0x00267608: definition moved into src/anon/unit_00265580.cpp
void cmequip_bd_reset_itempic(BD_VALUE* bd);  // 0x002677d8: definition moved into src/anon/unit_00265580.cpp
void cmability_bd_exit(BD_VALUE* bd);  // 0x00277008: definition moved into src/anon/unit_002748a0.cpp
void cmability_leave_list_sub_win(BD_VALUE* bd);  // 0x0027b510: definition moved into src/anon/unit_0027a6d8.cpp
void partyinfo_bd_destroy_alt(BD_VALUE* bd);  // 0x00280ec8: definition moved into src/anon/unit_0027f2b0.cpp
void partyinfo_bd_destroy(BD_VALUE* bd);  // 0x00280ee0: definition moved into src/anon/unit_0027f2b0.cpp
void Tz__CmNewFlg__SetMagicFlg(BD_VALUE* bd);  // 0x00286280: definition moved into src/anon/unit_002853b8.cpp
void func_0028dac8(BD_VALUE* bd);  // 0028dac8: moved to src/anon/unit_0028c878.cpp
void Tz__HelpGra__update(BD_VALUE* bd);  // 00290708: moved to src/anon/unit_0028f1e0.cpp
void SslSetReverbDepth(BD_VALUE* bd);  // 0x002b9ab8: definition moved into src/anon/unit_002b9ab8.cpp
void sound_bgm_transfer(BD_VALUE* bd);  // 0x002ba1a0: definition moved into src/anon/unit_002b9ab8.cpp
void bd_ssl_bgm_cmd18(BD_VALUE* bd);  // 0x002ba2d0: definition moved into src/anon/unit_002b9ab8.cpp
void SOUND__voicePlay(BD_VALUE* bd);  // 0x002baa08: definition moved into src/anon/unit_002b9ab8.cpp
void func_002baa60(BD_VALUE* bd);  // 0x002baa60: definition moved into src/anon/unit_002b9ab8.cpp
void bd_ssl_cmd41(BD_VALUE* bd);  // 0x002baba8: definition moved into src/anon/unit_002b9ab8.cpp
void bd_ssl_rpc_func2(BD_VALUE* bd);  // 0x002bd588: definition moved into src/anon/unit_002bc978.cpp
void bd_ssl_pcm_stop(BD_VALUE* bd);  // 0x002bd5c8: definition moved into src/anon/unit_002bc978.cpp
void YS__OBJ__VTABLE_MGHachimitsuGimObj__exec(BD_VALUE* bd);  // 0x002dabd0: definition moved into src/anon/unit_002da040.cpp
void bd_interval_voice_stop(BD_VALUE* bd);  // 0x002e7310: definition moved into src/anon/unit_002e5f70.cpp
void to_2e7458(BD_VALUE* bd);  // 0x002e7328: definition moved into src/anon/unit_002e5f70.cpp
// 002e7670, 002e7698, 002e76b0: moved to src/anon/unit_002e7658.cpp
void to_2f9268(BD_VALUE* bd);  // 0x002f8ab8: definition moved into src/newlib/libm/wf_asin.c
void func_002f8b30(BD_VALUE* bd);  // 0x002f8b30: definition moved into src/newlib/libm/wf_pow.c
void index(BD_VALUE* bd);  // 0x002fd3d0: definition moved into src/newlib/libc/index.c

void dk__TREASURE_INFO__on(BD_VALUE* bd);  // 0x00138128: definition moved into src/anon/unit_001374c8.cpp
void dk__Obj2D__ExecAllTaskFinalizer(BD_VALUE* bd);  // 0x001393c8: definition moved into src/anon/unit_001393c8.cpp
void dk__Obj2D__ExecMenuAllTaskFinalizer(BD_VALUE* bd);  // 0x001393e0: definition moved into src/anon/unit_001393c8.cpp
void dk__Obj2D__DestroyTask(BD_VALUE* bd);  // 0x001394c0: definition moved into src/anon/unit_001393c8.cpp
void dk_obj2d_select_manager_0(BD_VALUE* bd);  // 0x00139de8: definition moved into src/anon/unit_001393c8.cpp
void dk__LockOn__hide(BD_VALUE* bd);  // 0x0013e8a8: definition moved into src/anon/unit_0013dfb8.cpp
void dk__LEVELUP_INFO__on(BD_VALUE* bd);  // 0x00153140: definition moved into src/anon/unit_0014ecb8.cpp
void dk__Camera__packet_kick(BD_VALUE* bd);  // 0x00161868: definition moved into src/anon/unit_001614e8.cpp
namespace kn { void setCameraNumber(s32); }
void camera_set_number0_task(BD_VALUE* bd);  // 0x00161a10: definition moved into src/anon/unit_001614e8.cpp
void camera_set_number1_task(BD_VALUE* bd);  // 0x00161a28: definition moved into src/anon/unit_001614e8.cpp
void to_161f48_arg1(BD_VALUE* bd);  // 0x00162058: definition moved into src/anon/unit_001614e8.cpp
void camera_crossfade_start_task(BD_VALUE* bd);  // 0x00162070: definition moved into src/anon/unit_001614e8.cpp
void to_306698_arg10(BD_VALUE* bd);  // 0x001ae678: definition moved into src/anon/unit_001ada38.cpp
void bd_gs_sync_v(BD_VALUE* bd);  // 0x001ae690: definition moved into src/anon/unit_001ada38.cpp
void sa__VIEWER__hideAllTask(BD_VALUE* bd);  // 0x00225248: definition moved into src/anon/unit_00224780.cpp
// 0022b930: moved to src/sasa/musical_2d.cpp (linked unit)
void cmitem_bd_reset_category(BD_VALUE* bd);  // 0x0025f698: definition moved into src/anon/unit_0025da20.cpp
void cmparty_fade_out_warning_win(BD_VALUE* bd);  // 0x0026d168: definition moved into src/anon/unit_0026c450.cpp
void func_0028ff00(BD_VALUE* bd);  // 0028ff00: moved to src/anon/unit_0028f1e0.cpp
void func_00290420(BD_VALUE* bd);  // 00290420: moved to src/anon/unit_0028f1e0.cpp
void bd_laymsg_set_msg(BD_VALUE* bd);  // 0x002b4370: definition moved into src/anon/unit_002b3ac8.cpp
void bd_ssl_rpc_func1(BD_VALUE* bd);  // 0x002bd570: definition moved into src/anon/unit_002bc978.cpp
void worldmap__Libretto__exec(BD_VALUE* bd);  // 0x002bdb58: definition moved into src/anon/unit_002bc978.cpp
void bd_mgoarashi_reset(BD_VALUE* bd);  // 0x002d1f50: definition moved into src/anon/unit_002cf260.cpp
void Ti__MGHachimitsu__task_main(BD_VALUE* bd);  // 0x002d8cf0: definition moved into src/anon/unit_002d6f70.cpp
void Ti__MGHachimitsu__task_post_exec(BD_VALUE* bd);  // 0x002d8d28: definition moved into src/anon/unit_002d6f70.cpp
void Ti__MGJump__task_pre_exec(BD_VALUE* bd);  // 0x002dd198: definition moved into src/anon/unit_002da040.cpp
void Ti__MGJump__task_draw_cloth(BD_VALUE* bd);  // 0x002dd1e8: definition moved into src/anon/unit_002da040.cpp
void Ti__MGJump__task_update_camera(BD_VALUE* bd);  // 0x002dd200: definition moved into src/anon/unit_002da040.cpp
void bd_mg_alescape_calc_afp_matrix(BD_VALUE* bd);  // 0x002e1758: definition moved into src/anon/unit_002de3c8.cpp
// 001059d0: _GLOBAL__I_ stub, now made by gcc in src/common/saveram.cpp
// 001059f0: _GLOBAL__D_ stub, now made by gcc in src/common/saveram.cpp
// 00108028: moved to src/naka/libkn/camera.cpp
void unit_0010aef0__static_init(BD_VALUE* bd);  // 0010b418: moved to src/anon/unit_0010aef0.cpp
// 001135e8: moved to src/anon/unit_001117d8.cpp
void kn__Vif1__static_init(BD_VALUE* bd);  // 0x00134580: definition moved into src/anon/unit_00133cf0.cpp
// 00135788: moved to src/anon/unit_00134668.cpp
void dk__Obj2D__static_init(BD_VALUE* bd);  // 0x0013a328: definition moved into src/anon/unit_001393c8.cpp
void unit_00141100__static_init(BD_VALUE* bd);  // 0x00141418: definition moved into src/anon/unit_00141100.cpp
void unit_00148ef0__static_init(BD_VALUE* bd);  // 0x00149188: definition moved into src/anon/unit_00148ef0.cpp
// 00149f68: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/area.cpp
void unit_00149fa8__static_init(BD_VALUE* bd);  // 0014a8d8: moved to src/anon/unit_00149fa8.cpp
// 0014b110: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/fade.cpp
// 0014e280: moved to src/anon/unit_0014d680.cpp
// 00159220: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/lightcyclecamera.cpp
// 00159cc0: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/talkcamera.cpp
// 0015a7d0: _GLOBAL__I_ stub, now made by gcc in src/harata/libdk/targetcamera.cpp

// merged from: tiny_patterns.cpp
// 00102e90: moved to src/common/title.cpp

// 00103560: moved to src/common/unit_001031b0.cpp

// 00103570: Tz::LoadDataGetSystem, moved to src/common/unit_001031b0.cpp

// 00103580: MENU::GetObjAllocator, moved to src/common/unit_001031b0.cpp

// 00103b38: MENU::isRunning, moved to src/common/unit_001031b0.cpp

// 00103c70: moved to src/common/unit_001031b0.cpp

// 00103c80: MENU::SetMapJump, moved to src/common/unit_001031b0.cpp

// 00103ea0: moved to src/common/unit_001031b0.cpp

// 001041a0: moved to src/common/gumibattle.cpp

// 001041f0: moved to src/common/gumibattle.cpp

// 00104288: moved to src/common/gumibattle.cpp

// 00104600: moved to src/common/gumimenu.cpp

// 001050b8: moved to src/common/area.cpp

// 001050c8: moved to src/common/area.cpp

// 00105a10: moved to src/common/unit_00105a10.cpp

// 00105c30: moved to src/common/region.cpp

// 001069a8: moved to src/naka/libkn/camera.cpp

// 001069e8: moved to src/naka/libkn/camera.cpp

// 00106a08: moved to src/naka/libkn/camera.cpp

// 00106ab8: moved to src/naka/libkn/camera.cpp

u32 get_global_34ed4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0010aba8: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__getFlag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00112740: definition moved into src/anon/unit_001117d8.cpp

void friend_obj_list_clear(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001127b0: definition moved into src/anon/unit_001117d8.cpp

u32 friend_get_global_3417d0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00112c48: definition moved into src/anon/unit_001117d8.cpp

void kn__Friend__disableFollowEnemy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001133f8: definition moved into src/anon/unit_001117d8.cpp

u32 kn__AnimationWork__getType(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00132338: definition moved into src/anon/unit_00131418.cpp

u32 kn__Vif1__getDmacHandlerId(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001341e8: definition moved into src/anon/unit_00133cf0.cpp

// 001357c8: moved to src/naka/libkn/obj_observer.cpp

// 00135d78: moved to src/naka/libkn/effect_observer.cpp

// 00136958: moved to src/harata/libdk/bgse.cpp

extern "C" void func_00136a50(u32, u32, u32, u32) asm("_ZN2dk4BGSE8clearOffEv");

void dk__Obj2D__update(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001391f0: definition moved into src/anon/unit_001391c8.cpp

void dk__Obj2D__setPause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001396d0: definition moved into src/anon/unit_001393c8.cpp

void dk__Obj2D__setLocalPause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00139708: definition moved into src/anon/unit_001393c8.cpp

void dk__Obj2D__setLeaveHide(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00139740: definition moved into src/anon/unit_001393c8.cpp

// 0013a4a8: moved to src/harata/libdk/field2dd.cpp

// 0013a4b8: moved to src/harata/libdk/field2dd.cpp

// 0013a800: moved to src/harata/libdk/field2dd.cpp

u32 get_global_358050(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013cb80: definition moved into src/anon/unit_0013a8b8.cpp

void dk__COMMAND_DRAW__resetBGskip(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013d7d0: definition moved into src/anon/unit_0013a8b8.cpp

u32 gauge_draw_get_global_3485f8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013d810: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__JumpEffect__outIsExist(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013ef80: definition moved into src/anon/unit_0013ef70.cpp

void dk__ObjCamera__destroy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00140db0: definition moved into src/anon/unit_0013fca8.cpp

void dk__Octree__resetSkipAll(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143278: definition moved into src/anon/unit_00142c90.cpp

void dk__Octree__wallClipOff(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001432a8: definition moved into src/anon/unit_00142c90.cpp

void dk__LoopDemo__reset(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a1e0: moved to src/anon/unit_00149fa8.cpp

void zero_global_byte_b(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a248: moved to src/anon/unit_00149fa8.cpp

u32 softreset_task_stop_requested(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a258: moved to src/anon/unit_00149fa8.cpp

void dk__SoftReset__enable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a4c0: moved to src/anon/unit_00149fa8.cpp

void func_0014a4f0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a4f0: moved to src/anon/unit_00149fa8.cpp

void dk__allFadeEnable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ace8: definition moved into src/harata/libdk/fade.cpp

u32 timer_get_count(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ca38: definition moved into src/anon/unit_0014c7f0.cpp

// 0014df98: moved to src/anon/unit_0014d680.cpp

void func_0015b770(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0015b770: definition moved into src/anon/unit_0015b100.cpp

// 0015ce80: moved to src/anon/unit_0015cdb0.cpp

// 0015ce90: moved to src/anon/unit_0015cdb0.cpp

// 0015f268: moved to src/harata/libdk/map_effect.cpp

// 0015f288: moved to src/harata/libdk/map_effect.cpp

// 001604f0: moved to src/harata/libdk/bgobj.cpp

// 00160d18: moved to src/harata/libdk/bgobj.cpp

// 00160d28: moved to src/harata/libdk/bgobj.cpp

// 00161228: moved to src/anon/unit_001611a8.cpp

void dk__Motion__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00161530: definition moved into src/anon/unit_001614e8.cpp

u32 dk__Camera__isMultiCrossFade(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00162088: definition moved into src/anon/unit_001614e8.cpp

u32 dk__Camera__isCrossFade(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00162098: definition moved into src/anon/unit_001614e8.cpp

void dk__ObjOcc__disableWall(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00165870: definition moved into src/anon/unit_001656b8.cpp

void screen_effect_stop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00167218: definition moved into src/anon/unit_001664c0.cpp

// 00182df0: moved to src/anon/unit_00182780.cpp

// 00182f28: moved to src/anon/unit_00182780.cpp

// 00185880: moved to src/anon/unit_001855e0.cpp

// 00185910: moved to src/anon/unit_001855e0.cpp

// 00185d98: moved to src/anon/unit_00185d10.cpp
void YS__ENEMY__Init(u32 a0, u32 a1, u32 a2, u32 a3);

void sys_table_set_arif(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00194790: definition moved into src/anon/unit_00194790.cpp

void worldpoint_set_table(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00196608: definition moved into src/anon/unit_00195d00.cpp

void sys_table_set_atkp(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019fe80: definition moved into src/anon/unit_0019fb70.cpp

// 001a5b58: moved to src/yasui/libys/prizetable.cpp

// 001a6648: moved to src/yasui/libys/magic.cpp

// 001a6a10: moved to src/anon/unit_001a6a10.cpp

// 001a81e0: moved to src/anon/unit_001a8098.cpp

void sys_table_set_ftst(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a97e8: definition moved into src/anon/unit_001a9130.cpp

u32 YS__FONT__GetSequence(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ab810: definition moved into src/anon/unit_001ab598.cpp

// 001ad938: moved to src/anon/unit_001abb28.cpp

u32 cd_get_last_error(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ae990: definition moved into src/anon/unit_001ada38.cpp

u32 get_global_1c9408c(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001aec40: definition moved into src/anon/unit_001ada38.cpp

void YS__VOICE__ReadEnd(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001afae0: definition moved into src/anon/unit_001ada38.cpp

// 001b13f0: moved to src/yasui/libys/databuff.cpp

void sys_table_set_lvup(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b6fa0: definition moved into src/anon/unit_001b6a50.cpp

void zero_global_byte_f(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b8218: definition moved into src/anon/unit_001b6a50.cpp

void progress_table_set_wldf(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b87a0: definition moved into src/anon/unit_001b87a0.cpp

void sys_table_set_cmd(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b8e78: definition moved into src/anon/unit_001b87a0.cpp

// 001c0638: moved to src/anon/unit_001c0638.cpp
void sys_table_set_bons(u32 a0, u32 a1, u32 a2, u32 a3);

// 001c09f0: moved to src/anon/unit_001c0638.cpp
void sys_table_set_btlv(u32 a0, u32 a1, u32 a2, u32 a3);

// 001c0c18: moved to src/anon/unit_001c0638.cpp
u32 get_global_35c638(u32 a0, u32 a1, u32 a2, u32 a3);

// 001c0c70: moved to src/anon/unit_001c0638.cpp
void sys_table_set_lvpm(u32 a0, u32 a1, u32 a2, u32 a3);

// 001c0cc8: moved to src/anon/unit_001c0638.cpp
u32 get_global_35c63c(u32 a0, u32 a1, u32 a2, u32 a3);

// 001c10b8: moved to src/anon/unit_001c0638.cpp
void sys_table_set_slct(u32 a0, u32 a1, u32 a2, u32 a3);

// 001c20d8: moved to src/anon/unit_001c0638.cpp
void sys_table_set_patn(u32 a0, u32 a1, u32 a2, u32 a3);

void sys_table_set_sklt(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c2d38: definition moved into src/anon/unit_001c2b58.cpp

void sys_table_set_plrp(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c2d78: definition moved into src/anon/unit_001c2b58.cpp

void progress_table_set_epsd(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c3660: definition moved into src/anon/unit_001c2b58.cpp

void progress_table_set_wlds(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c3f48: definition moved into src/anon/unit_001c2b58.cpp

u32 get_global_byte_35d60c(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c4160: definition moved into src/anon/unit_001c4120.cpp

void sys_table_set_darkness(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c8e80: definition moved into src/anon/unit_001c8e80.cpp

void func_001c9770(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c9770: definition moved into src/yasui/libys/sacrifice.cpp

void func_001d16f8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d16f8: definition moved into src/anon/unit_001d14e0.cpp

void sys_table_set_item_stat(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d2298: definition moved into src/anon/unit_001d14e0.cpp

void sys_table_set_rcct(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d23d0: definition moved into src/anon/unit_001d14e0.cpp

// 001d30b0: moved to src/anon/unit_001d30b0.cpp

void sys_table_set_limt(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d3c08: definition moved into src/anon/unit_001d3c08.cpp

void progress_table_set_link(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d58e0: definition moved into src/anon/unit_001d4f40.cpp

void YS__EVENT_SKIP__ResetSkipFlag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d5a48: definition moved into src/anon/unit_001d4f40.cpp

void sys_table_set_fmlv(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d5b68: definition moved into src/anon/unit_001d4f40.cpp

void sys_table_set_sumn(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d6cb8: definition moved into src/anon/unit_001d68e0.cpp

void sys_table_set_stop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d7970: definition moved into src/anon/unit_001d7458.cpp

void sys_table_set_ptya(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d7eb8: definition moved into src/anon/unit_001d7458.cpp

void sys_table_set_enmp(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001db598: definition moved into src/anon/unit_001d9d00.cpp

void ryj__EFFECT__boot_init_nop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dcd50: definition moved into src/anon/unit_001dbfd8.cpp

void ryj__EFFECT__StartTask(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ddb68: definition moved into src/anon/unit_001dd920.cpp

void func_001e2b68(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e2b68: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_001e2c78(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e2c78: definition moved into src/anon/unit_001e0cb8.cpp

void ppp_set_pause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e6d28: definition moved into src/anon/unit_001e0cb8.cpp

void pppSetMonochrome(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e70a0: definition moved into src/anon/unit_001e0cb8.cpp

u32 get_global_36dad0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002247d8: definition moved into src/anon/unit_00224780.cpp

u32 sa__MUSICAL__getSuccessNg(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224860: definition moved into src/anon/unit_00224780.cpp

void sa__MUSICAL__clearCombo(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002248c0: definition moved into src/anon/unit_00224780.cpp

u32 sa__MUSICAL__getScore(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224910: definition moved into src/anon/unit_00224780.cpp

void sa__MUSICAL__setScore(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224920: definition moved into src/anon/unit_00224780.cpp

void musical_combo_pending_clear(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224940: definition moved into src/anon/unit_00224780.cpp

u32 musical_combo_pending_is_set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224968: definition moved into src/anon/unit_00224780.cpp

u32 musical_combo_pending_value(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224978: definition moved into src/anon/unit_00224780.cpp

u32 musical_end_flag_get(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224988: definition moved into src/anon/unit_00224780.cpp

void musical_set_stage(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002249a8: definition moved into src/anon/unit_00224780.cpp

u32 sa__MUSICAL__getStage(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002249b8: definition moved into src/anon/unit_00224780.cpp

void musical_result_flag_clear(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002249d8: definition moved into src/anon/unit_00224780.cpp

u32 musical_result_flag_get(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002249e8: definition moved into src/anon/unit_00224780.cpp

u32 func_00224e90(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224e90: definition moved into src/anon/unit_00224780.cpp

u32 get_global_byte_36de29(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00225540: definition moved into src/anon/unit_00224780.cpp

void sa__EVENT__waitSoundOff(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00225a00: definition moved into src/anon/unit_00224780.cpp

void sa__EVENT__waitMessageOff(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00225a20: definition moved into src/anon/unit_00224780.cpp

u32 func_00225e48(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00225e48: definition moved into src/anon/unit_00224780.cpp

void func_00226968(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00226968: definition moved into src/anon/unit_00224780.cpp

void func_00227108(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00227108: definition moved into src/anon/unit_00224780.cpp

void sa__EVENT__initSecretMovie(u32 a0, u32 a1, u32 a2, u32 a3);  // 0022bd80: moved to src/sasa/event_movie.cpp (linked unit)

u32 sa__EVENT__isSecretMovie(u32 a0, u32 a1, u32 a2, u32 a3);  // 0022bd90: moved to src/sasa/event_movie.cpp (linked unit)

void sa__EVENT__set_bin_light(u32 a0, u32 a1, u32 a2, u32 a3);  // 0022c9f0: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__initWide(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0022d7c8: definition moved into src/anon/unit_0022d358.cpp

u32 sa__EVENT__isWide(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0022d7d8: definition moved into src/anon/unit_0022d358.cpp

u32 YI__MCARD__GetResultFormat(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00234778: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__GetResultMakeDir(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002347a8: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__GetResultMakeFile(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002347b8: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__GetResultDelete(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002347c8: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__GetResultRead(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002347d8: definition moved into src/anon/unit_002335e8.cpp

u32 YI__MCARD__GetResultWrite(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002347e8: definition moved into src/anon/unit_002335e8.cpp

void YI__SPRITE__SetDrawZ(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00237ad8: definition moved into src/anon/unit_00237068.cpp

void YI__VIBRATION__Disable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023d1e0: definition moved into src/anon/unit_0023c968.cpp

void YI__VIBRATION__Stop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023d230: definition moved into src/anon/unit_0023c968.cpp


u32 Tz__MCard__GetSystemMode(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00240108: definition moved into src/anon/unit_0023f5b8.cpp

u32 Tz__MCard__GetFnameBuffer(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00240430: definition moved into src/anon/unit_0023f5b8.cpp

u32 submenu_get_current_id(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002431c0: definition moved into src/anon/unit_00242478.cpp

u32 Tz__CampMenu__GetWorldMapType(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00253578: definition moved into src/anon/unit_002530c8.cpp

void cmitem_set_category(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002634c8: definition moved into src/anon/unit_002632d0.cpp

u32 get_global_36f1d0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00263ea8: definition moved into src/anon/unit_002632d0.cpp

void Tz__IShopInfo__SetDataPtr(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00264318: definition moved into src/anon/unit_002640a8.cpp

void func_0026d808(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0026d808: definition moved into src/anon/unit_0026c450.cpp

u32 Tz__MenuBase__GetLoadImage(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00287ec8: definition moved into src/anon/unit_00286d28.cpp

u32 get_global_36f7d4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00288008: definition moved into src/anon/unit_00286d28.cpp

void menubasic_set_menu_id(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00288648: definition moved into src/anon/unit_002880b8.cpp

void set_field28_half(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0028b248: definition moved into src/anon/unit_00288b00.cpp

void Tz__ChgWeapon__ResetPause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002936e8: definition moved into src/anon/unit_00292e60.cpp

u32 Tz__ChgWeapon__isPause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002936f8: definition moved into src/anon/unit_00292e60.cpp

u32 Tz__ChgMember__isInitInfo(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00293ba0: definition moved into src/anon/unit_00292e60.cpp

u32 get_global_36f594(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00296f80: definition moved into src/anon/unit_00295d28.cpp

u32 get_global_36f598(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00296f90: definition moved into src/anon/unit_00295d28.cpp

void Tz__CmSLBase__InitDummySeq(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002b4ae0: definition moved into src/anon/unit_002b3ac8.cpp

void Tz__CmSLBase__InitSeqNumTbl(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002b4af0: definition moved into src/anon/unit_002b3ac8.cpp

void Tz__CmSLBase__ResetWarningWinWait(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002b50f8: definition moved into src/anon/unit_002b3ac8.cpp

extern "C" u32 func_002b64c8(u32, u32, u32, u32) asm("_ZN2Tz10SyntheData15GetMixDataFnameEv");

extern "C" u32 func_002ba358(u32, u32, u32, u32) asm("_ZN5SOUND13isSeAlertPlayEv");

void sound_event_mode_off(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba610: definition moved into src/anon/unit_002b9ab8.cpp

u32 func_002ba620(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba620: definition moved into src/anon/unit_002b9ab8.cpp

extern "C" void func_002bc798(u32, u32, u32, u32) asm("_ZN5SOUND10SE3DEnableEv");

u32 sound_global_pair_get_second(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bd250: definition moved into src/anon/unit_002bc978.cpp

void worldmap__Manager__readPackEnable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bea00: definition moved into src/anon/unit_002be020.cpp

void worldmap__Key__setTable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c22a8: definition moved into src/anon/unit_002c2228.cpp

void dk_wm_gumi_noop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002cb530: definition moved into src/anon/unit_002cb200.cpp

u32 func_002d1260(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1260: definition moved into src/anon/unit_002cf260.cpp

u32 get_global_35e958(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dc7f8: definition moved into src/anon/unit_002da040.cpp

void Ts__SKATEBOARDSCORE__clear_instance(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002eda30: definition moved into src/anon/unit_002ecdb0.cpp

// 002ef618: moved to src/anon/unit_002ef1f8.cpp

// 002ef7b8: moved to src/anon/unit_002ef6b0.cpp

// 002efa88: moved to src/anon/unit_002ef938.cpp

u32 YS__LANDING__GetList(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002f1888: definition moved into src/anon/unit_002f17e0.cpp

u32 __errno(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00316d08: definition moved into src/newlib/libc/errno.c

u32 _Unwind_GetRegionStart(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00317128: definition moved into src/libgcc/unwind-dw2.c

void _Unwind_SetIP(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x003191f0: definition moved into src/libgcc/unwind-dw2.c

void func_0031ae00(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031ae00: definition moved into src/anon/unit_003197d0.cpp

// merged from: tiny_patterns2.cpp
extern u32 field_mode;
extern u32 title_mode;
extern u32 D_0032ba2c;
extern u32 menu_mode;
extern u32 gumi_battle_mode;
extern u32 gumimenu_mode;
extern u32 area_map_jump_exec;
extern u32 save_data;
extern u32 kn_camera_multi_view;
extern u32 kn_camera_vtable;
extern u32 kn_vu1draw_context;
extern u32 kn_friend_personality_vtable;
extern u32 kn_model_vtable;
extern u32 kn_motion_vtable;
extern u32 kn_animation_work_vtable;
extern u32 kn_vif1_packet_buffer;
extern u32 D_00347cc0;
extern u32 dk_pause_disable_mask;
extern u32 dk_monochrome_effect_common_read;
extern u32 dk_obj_camera_instance;
extern u32 D_00348754;
extern u32 dk_blur_type;
extern u32 dk_fade_all;
extern u32 dk_fade_wide_bar_top_2;
extern u32 dk_fade_wide_bar_bottom_2;
extern u32 dk_fade_3d;
extern u32 dk_fade_wide_bar_top_1;
extern u32 dk_fade_wide_bar_bottom_1;
extern u32 dk_fade_wide_mask_before;
extern u32 dk_timer_pause_flags;
extern u32 D_00349e20;
extern u32 dk_dbuf_instance;
extern u32 dk_map_color_fog;
extern u32 dk_map_color_fog_base;
extern u32 dk_fog_default;
extern u32 dk_map_pax;
extern u32 D_0034d840;
extern u32 ys_status_mode;
extern u32 ys_event_current;
extern u32 D_01c6cae0;
extern u32 D_01c6cc10;
extern u32 ys_area_bgm;
extern u32 D_01c6cd20;
extern u32 ys_gameover_instance;
extern u32 ys_itempic_sequence_data;
extern u32 ys_itempic_read_thread;
extern u32 ys_limit_instance;
extern u32 D_01d48dc0;
extern u32 ys_mission_current;
extern u32 D_001c6108;
extern u32 ys_global_object;
extern u32 ys_global_object_prev;
extern u32 sa_musical_combo;
extern u32 sa_musical_max_combo;
extern u32 sa_musical_score;
extern u32 D_01dad918;
extern u32 yi_image_vtable;
extern u32 yi_sprite_vtable;
extern u32 yi_vibration_vtable;
extern u32 yi_vibration_active;
extern u32 cm_top_sel_seq_table;
extern u32 cm_top_scroll_bar_seq_table;
extern u32 D_0035f054;
extern u32 D_0035f055;
extern u32 D_00373788;
extern u32 jiminy_scr_bar_seq_table;
extern u32 jiminy_menu_hide_light_cursor;
extern u32 D_0035f320;
extern u32 menu_cursor_sel;
extern u32 jm_info_init;
extern u32 D_01e2a5e8;
extern u32 worldmap_libretto_current;
extern u32 D_00361a50;
extern u32 D_01e2bda0;
extern u32 ti_mini_game_current;
extern u32 ti_action_po_jump_vtable;
extern u32 D_003637f8;
extern u32 D_01e2c088;
extern u32 sce_gs_gparam;
extern u32 D_00377cc8;
extern u32 std_type_info_vtable;
extern u32 std_exception_vtable;
extern u32 D_00367928;
extern u32 D_00369928;
extern u32 dk_obj2d_vtable;
extern u32 dk_rect_param_base_vtable;

// 00102c80: getFieldMode, moved to src/common/unit_00102a70.cpp

// 00103070: moved to src/common/title.cpp

// 00103c90: moved to src/common/unit_001031b0.cpp

// 00103eb0: getMenuMode, moved to src/common/unit_001031b0.cpp

// 00104190: moved to src/common/gumibattle.cpp

// 001045f0: moved to src/common/gumimenu.cpp

// 00105300: moved to src/common/area.cpp

// 001058e8: moved to src/common/saveram.cpp

// 001070c8: moved to src/naka/libkn/camera.cpp

u32 kn__VU1Draw__getContext(u32 a0, u32 a1, u32 a2, u32 a3);  // 0010ae90: moved to src/anon/unit_0010a918.cpp

u32 kn__Friend__getEnemyVec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0010cc70: definition moved into src/anon/unit_0010b978.cpp

void func_0010eed8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0010eed8: definition moved into src/anon/unit_0010dee8.cpp

u32 is_field912_set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0010f8d0: definition moved into src/anon/unit_0010f338.cpp

u32 kn__Friend__getMovement(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0010fa28: definition moved into src/anon/unit_0010f338.cpp

u32 kn__Friend__getInertia(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0010fa58: definition moved into src/anon/unit_0010f338.cpp

void kn__FriendPersonality__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00113668: definition moved into src/anon/unit_00113628.cpp

void kn__Model__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0011ee58: definition moved into src/anon/unit_0011c128.cpp

void kn__Motion__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00124c08: definition moved into src/anon/unit_00123990.cpp

u32 kn__Chunk__getData(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00132170: definition moved into src/anon/unit_00131418.cpp

void kn__AnimationWork__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001322f0: definition moved into src/anon/unit_00131418.cpp

u32 kn__Vif1__getPacketBuffer(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001344f8: definition moved into src/anon/unit_00133cf0.cpp

// 00135640: moved to src/anon/unit_00134668.cpp

u32 dk__Pause__isDisable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001384c0: definition moved into src/anon/unit_00138480.cpp

void dk__Monochrome__setEffectCommonRead(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013a9e8: definition moved into src/anon/unit_0013a8b8.cpp

u32 obj_state_is_5(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013ba50: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__ObjCamera__isExist(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001410b8: definition moved into src/anon/unit_0013fca8.cpp

void dk__Blur__setBlurType(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a7e8: moved to src/anon/unit_00149fa8.cpp

u32 func_0014aba8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014aba8: definition moved into src/harata/libdk/fade.cpp

u32 get_data_359840(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014abb8: definition moved into src/harata/libdk/fade.cpp

u32 get_data_359950(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014abc8: definition moved into src/harata/libdk/fade.cpp

u32 func_0014abd8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014abd8: definition moved into src/harata/libdk/fade.cpp

u32 get_data_3595a0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014abe8: definition moved into src/harata/libdk/fade.cpp

u32 get_data_3596b0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014abf8: definition moved into src/harata/libdk/fade.cpp

u32 func_0014ac08(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ac08: definition moved into src/harata/libdk/fade.cpp

u32 get_global_359e0c(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ca10: definition moved into src/anon/unit_0014c7f0.cpp

void func_0014ce20(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ce20: definition moved into src/anon/unit_0014c7f0.cpp

// 0014e088: moved to src/anon/unit_0014d680.cpp

// 0014e638: moved to src/harata/libdk/fpscamera.cpp

// 0014e648: moved to src/harata/libdk/fpscamera.cpp

u32 dk__MapColor__getFog(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0015cc50: definition moved into src/anon/unit_0015cb18.cpp

u32 dk__MapColor__getFogBase(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0015cc60: definition moved into src/anon/unit_0015cb18.cpp

// 001688b8: moved to src/yasui/libys/file.cpp

// 00198e50: moved to src/anon/unit_00198e40.cpp

// 00198e60: moved to src/anon/unit_00198e40.cpp

extern "C" u32 func_0019f060(u32, u32, u32, u32) asm("_ZN2YS6JUMPER7is_jumpEv");

// 001a3a78: moved to src/yasui/libys/effect.cpp

u32 get_data_1c7cc10(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a8b28: definition moved into src/anon/unit_001a8618.cpp

u32 ys_area_bgm_get(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a9130: definition moved into src/anon/unit_001a9130.cpp

u32 func_001ab800(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ab800: definition moved into src/anon/unit_001ab598.cpp

u32 YS__GAMEOVER__IsExec(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001af9e8: definition moved into src/anon/unit_001ada38.cpp

u32 YS__VOICE__is_play(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b0320: definition moved into src/anon/unit_001ada38.cpp

// 001b1e58: moved to src/anon/unit_001b1d20.cpp

u32 func_001b58a8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b58a8: definition moved into src/anon/unit_001b2780.cpp

// 001bb4a0: moved to src/yasui/libys/mission.cpp

void spawner_node_set_state_fn(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c6310: definition moved into src/anon/unit_001c5b90.cpp

u32 is_field340_eq195(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001c9100: definition moved into src/anon/unit_001c8e80.cpp

void func_001d16e8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d16e8: definition moved into src/anon/unit_001d14e0.cpp

// 001d30f8: moved to src/anon/unit_001d30b0.cpp

u32 func_001dc9e0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dc9e0: definition moved into src/anon/unit_001dbfd8.cpp

void store_global_object(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e02f8: definition moved into src/anon/unit_001deb58.cpp

u32 ppp_counted_list_items(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e3650: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppPartMngGetScl(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e6cd8: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppPartMngGetAng(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e6ce8: definition moved into src/anon/unit_001e0cb8.cpp

u32 pppPartMngGetCol(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e6cf8: definition moved into src/anon/unit_001e0cb8.cpp

u32 musical_combo_ptr(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224870: definition moved into src/anon/unit_00224780.cpp

u32 musical_max_combo_ptr(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224880: definition moved into src/anon/unit_00224780.cpp

u32 musical_score_ptr(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224930: definition moved into src/anon/unit_00224780.cpp

u32 sa__EVENT__getProjectName(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00227120: definition moved into src/anon/unit_00224780.cpp

u32 musical_score_is_type4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0022ab80: moved to src/sasa/musical_input.cpp (linked unit)

void func_002361d0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YI5IMAGED1Ev");  // YI::IMAGE::~IMAGE
void func_002361d0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002361d0: definition moved into src/anon/unit_00236180.cpp

void func_00237238(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00237238: definition moved into src/anon/unit_00237068.cpp

void func_0023ca70(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023ca70: definition moved into src/anon/unit_0023c968.cpp

void func_0023cd68(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023cd68: definition moved into src/anon/unit_0023c968.cpp

u32 YI__VIBRATION__IsBusy(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023d240: definition moved into src/anon/unit_0023c968.cpp

extern "C" u32 func_002570e0(u32, u32, u32, u32) asm("_ZN2Tz5CmTop15GetTopSelSeqTblEv");

extern "C" void func_00257718(u32, u32, u32, u32) asm("_ZN2Tz5CmTop12SetDelCursorEb");

extern "C" u32 func_00282d58(u32, u32, u32, u32) asm("_ZN2Tz8ItemInfo15GetItemEmptyMsgEi");

void Tz__MenuBase__SetLoadImage(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00287eb8: definition moved into src/anon/unit_00286d28.cpp


// 002baf38: moved to src/anon/unit_002bac78.cpp

u32 worldmap__Event__isActive(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bfdf8: definition moved into src/anon/unit_002bebd0.cpp

u32 get_global_361f60(u32 a0, u32 a1, u32 a2, u32 a3);  // 002cebb0: moved to src/taito/minigame_base.cpp (linked unit)

u32 Ti__MGOarashi__camera_matrix(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1f00: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGOarashi__pre_camera_matrix(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1f10: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGOarashi__get_camera_movement(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1f20: definition moved into src/anon/unit_002cf260.cpp

u32 Ti__MGOarashi__pre_camera_movement(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1f30: definition moved into src/anon/unit_002cf260.cpp

u32 obj_state_is_14(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d51f0: definition moved into src/anon/unit_002d4548.cpp

u32 Ti__MGOarashiPlayer__is_attack_move(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d5578: definition moved into src/anon/unit_002d4548.cpp

u32 Ti__MGHachimitsu__get_current_center_matrix(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d8110: definition moved into src/anon/unit_002d6f70.cpp

u32 Ti__MGHachimitsu__is_reverse_control(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d8900: definition moved into src/anon/unit_002d6f70.cpp

u32 is_field340_eq14(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002da110: definition moved into src/anon/unit_002da040.cpp

u32 Ti__MGJump__get_cord(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dc7e8: definition moved into src/anon/unit_002da040.cpp

void set_vtbl_362d20(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002dea80: definition moved into src/anon/unit_002de3c8.cpp

u32 Ti__MG_ALEscape__pre_camera_matrix(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002e10c0: definition moved into src/anon/unit_002de3c8.cpp

// 002e2920: moved to src/anon/unit_002e1908.cpp

// 002e2930: moved to src/anon/unit_002e1908.cpp

u32 func_002ee530(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ee530: definition moved into src/anon/unit_002ecdb0.cpp

// 002ee6d8: moved to src/menu/tutorial_widget.cpp

// 002ee840: moved to src/menu/tutorial_widget.cpp

u32 sceGsGetGParam(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002f1fa8: definition moved into src/sdk/libgraph_002f1e18.c

u32 _localeconv_r(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x003037b0: definition moved into src/newlib/libc/locale.c

void std__type_info__base_dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x003155e8: definition moved into src/libsupc++/tinfo.cpp

void std__exception__base_dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x003167f8: definition moved into src/libsupc++/eh_exception.cpp

u32 __gthread_get_ee_key_value(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00316e00: definition moved into src/libgcc/ee-gthr.c

u32 __gthread_get_ee_key_use(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00316e10: definition moved into src/libgcc/ee-gthr.c

void dk__Obj2D__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031a840: definition moved into src/anon/unit_003197d0.cpp

void dk__Ft4__dtor(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031b910: definition moved into src/anon/unit_003197d0.cpp

void set_vtbl_3486a8_b(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031baa8: definition moved into src/anon/unit_0031b9e0.cpp

void set_vtbl_3486a8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031bb08: definition moved into src/anon/unit_0031b9e0.cpp

void set_vtbl_348c08_b(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031bbc8: definition moved into src/anon/unit_0031b9e0.cpp

void set_vtbl_3486a8_c(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031d6b0: definition moved into src/anon/unit_0031b9e0.cpp

// merged from: tiny_patterns3.cpp
extern u32 field_flag;
extern u32 D_0032f8e4;
extern u32 D_0032fb1c;
extern u32 kn_vu1draw_bound_texture;
extern u32 D_003417c8;
extern u32 D_003417cc;
extern u32 dk_bgse_bgm_slots;
extern u32 D_003484a4;
extern u32 dk_jump_effect_out_exist;
extern u32 D_00348730;
extern u32 dk_octree_model;
extern u32 dk_octree_skip_all;
extern u32 dk_octree_wall_clip;
extern u32 softreset_task_stop_flag;
extern u32 dk_soft_reset_disabled;
extern u32 dk_fade_all_disabled;
extern u32 dk_vsync_game_speed;
extern u32 dk_vsync_func_frame_time;
extern u32 D_0034a3e0;
extern u32 dk_light_fadeout;
extern u32 dk_light_fadein;
extern u32 D_0034c70d;
extern u32 dk_camera_cover_disabled;
extern u32 ys_event_skip_skip_flag;
extern u32 ryj_effect_tex_common_loaded;
extern u32 ryj_effect_task_stopped;
extern u32 ppp_frame_time;
extern u32 D_0035dadd;
extern u32 D_0035dade;
extern u32 sa_event_wait_sound;
extern u32 sa_event_wait_message;
extern u32 sa_event_state;
extern u32 D_0035de09;
extern u32 sa_event_bin_seq_start_camera;
extern u32 yi_vibration_enabled;
extern u32 D_0035eb81;
extern u32 m_card_info;
extern u32 tz_crc_value;
extern u32 cm_top_cur_pos;
extern u32 jiminy_cur_pos;
extern u32 menu_base_next_mode;
extern u32 D_0035f314;
extern u32 chg_member_init_info_set;
extern u32 jm_dic_setup_flag;
extern u32 se3d_disabled;
extern u32 D_003617d8;
extern u32 D_003617dc;
extern u32 worldmap_read_pack_disabled;
extern u32 ys_item_form_to_item;
extern u32 ys_item_magic_to_item;
extern u32 D_0036dad0;
extern u32 ys_objpart_target_command_table;
extern u32 ys_objpart_changein_command_table;
extern u32 D_0036e088;
extern u32 cm_top_font_color_seq_table;
extern u32 cm_top_top_plate_seq_table;
extern u32 cm_top_plate2_seq_table;
extern u32 jiminy_font_color_seq_table;
extern u32 D_00374cb0;
extern u32 worldmap_total_info_base_num_table;
extern u32 eventcamera_saved_fov;
extern u32 eventcamera_saved_roll;
extern u32 ys_cache_buff_block_sizes;
extern u32 ys_status_prize_ratio;
extern u32 ys_status_lock_on_ratio;
extern u32 ys_status_lock_out_range;
extern u32 D_01c62f98;
extern u32 D_01c6cc60;
extern u32 ys_mission_current;
extern u32 ys_mission_map;
extern u32 D_01dad910;
extern u32 D_01e2a560;

// 00102b58: moved to src/common/unit_00102a70.cpp

// 001058d8: moved to src/common/saveram.cpp

u64 kn__VU1DrawContext__getFrame(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109040: moved to src/anon/unit_001085a8.cpp

u64 kn__VU1DrawContext__getZbuf(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109048: moved to src/anon/unit_001085a8.cpp

u64 kn__VU1DrawContext__getTest(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109050: moved to src/anon/unit_001085a8.cpp

u64 kn__VU1DrawContext__getAlpha(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109058: moved to src/anon/unit_001085a8.cpp

u64 kn__VU1DrawContext__getFogcol(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109060: moved to src/anon/unit_001085a8.cpp

u64 kn__VU1DrawContext__getRgbaq(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109068: moved to src/anon/unit_001085a8.cpp

void draw_reset_bound_texture(u32 a0, u32 a1, u32 a2, u32 a3);  // 00109330: moved to src/anon/unit_001085a8.cpp

void kn__Friend__disableSystemWishDir(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0010f8f0: definition moved into src/anon/unit_0010f338.cpp

f32 friend_get_global_3417c8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00112c28: definition moved into src/anon/unit_001117d8.cpp

f32 friend_get_global_3417cc(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00112c38: definition moved into src/anon/unit_001117d8.cpp

f32 kn__FriendPersonality__getMagicRatio(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001142a0: definition moved into src/anon/unit_001142a0.cpp

f32 kn__FriendPersonality__getHopRatio(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001142b0: definition moved into src/anon/unit_001142a0.cpp

f32 kn__FriendPersonality__getSearchEnemyRange(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001142c0: definition moved into src/anon/unit_001142a0.cpp

f32 kn__FriendPersonality__getLostTargetDistance(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001142d0: definition moved into src/anon/unit_001142a0.cpp

f32 kn__FriendPersonality__getStayDistance(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00114380: definition moved into src/anon/unit_001142a0.cpp

f32 kn__FriendPersonality__getAwayDistance(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00114390: definition moved into src/anon/unit_001142a0.cpp

// 00136b48: moved to src/harata/libdk/bgm.cpp

// 00136b60: moved to src/harata/libdk/bgm.cpp

// 00136b78: moved to src/harata/libdk/bgm.cpp

void func_001395a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = *(u32*)((u32)a0 + (12));
    v &= (u32)((s32)-65);
    *(u32*)((u32)a0 + (12)) = v;
}

void func_001395f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = *(u32*)((u32)a0 + (12));
    v &= (u32)((s32)-9);
    *(u32*)((u32)a0 + (12)) = v;
}

u32 func_001396c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = *(u32*)((u32)a0 + (12));
    v &= 0x0002u;
    return (v != 0);
}

void dk__Obj2D__resetPause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001396e0: definition moved into src/anon/unit_001393c8.cpp

void dk__Obj2D__resetLocalPause(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00139718: definition moved into src/anon/unit_001393c8.cpp

void dk__COMMAND_DRAW__setBGskip(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013d7c0: definition moved into src/anon/unit_0013a8b8.cpp

void jump_effect_out_set_exist(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013ef70: definition moved into src/anon/unit_0013ef70.cpp

void func_0013f020(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013f020: definition moved into src/anon/unit_0013ef70.cpp

void func_00140f10(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00140f10: definition moved into src/anon/unit_0013fca8.cpp

void dk__ObjCamera__setHome(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00140f20: definition moved into src/anon/unit_0013fca8.cpp

f32 func_00141070(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00141070: definition moved into src/anon/unit_0013fca8.cpp

void dk__Octree__clearFlag140(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001431c0: definition moved into src/anon/unit_00142c90.cpp

void dk__Octree__setSkipAll(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143268: definition moved into src/anon/unit_00142c90.cpp

void dk__Octree__wallClipOn(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00143298: definition moved into src/anon/unit_00142c90.cpp

// 00149308: moved to src/harata/libdk/mapfile.cpp

// 00149320: moved to src/harata/libdk/mapfile.cpp

// 00149338: moved to src/harata/libdk/mapfile.cpp

void softreset_task_request_stop(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a238: moved to src/anon/unit_00149fa8.cpp

void dk__allFadeDisable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014acd8: definition moved into src/harata/libdk/fade.cpp

// 0014b248: moved to src/anon/unit_0014b150.cpp

void dk__Vsync__setGameSpeed_2(f32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ce50: definition moved into src/anon/unit_0014c7f0.cpp

f32 dk__Vsync__getFuncFrameTime(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0014ce78: definition moved into src/anon/unit_0014c7f0.cpp

// 0014dda0: moved to src/anon/unit_0014d680.cpp

// 0014df88: moved to src/anon/unit_0014d680.cpp

// 0015ced0: moved to src/anon/unit_0015cdb0.cpp

// 0015cee0: moved to src/anon/unit_0015cdb0.cpp

// 0015f278: moved to src/harata/libdk/map_effect.cpp

// 00160d38: moved to src/harata/libdk/bgobj.cpp

void camera_cover_disable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001617c8: definition moved into src/anon/unit_001614e8.cpp

void set_table_word(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016fa98: definition moved into src/anon/unit_0016e8f8.cpp

void YS__NPC__rtn_action_set_reached(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0018c480: definition moved into src/yasui/libys/npc.cpp

// 00191c30: moved to src/yasui/libys/status.cpp

void YS__JUMPER__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019ef60: definition moved into src/anon/unit_0019ee80.cpp

// 001a36e0: moved to src/anon/unit_001a2a50.cpp

// 001a36f8: moved to src/anon/unit_001a2a50.cpp

u32 func_001aae68(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001aae68: definition moved into src/anon/unit_001aaa08.cpp

u32 table_entry_ptr_b(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b6d70: definition moved into src/anon/unit_001b6a50.cpp

u32 YS__OBJPART__GetMessageId(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b77d0: definition moved into src/anon/unit_001b6a50.cpp

u32 YS__OBJPART__GetTargetCommand(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b77e8: definition moved into src/anon/unit_001b6a50.cpp

u32 YS__OBJPART__GetChangeinCommand(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001b7800: definition moved into src/anon/unit_001b6a50.cpp

// 001bb270: moved to src/yasui/libys/mission.cpp

// 0x1c8cc0: moved to src/yasui/libys/summon.cpp

void YS__MISSION2D__clear_flag4(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d1708: definition moved into src/anon/unit_001d14e0.cpp

u32 func_001d56c8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d56c8: definition moved into src/anon/unit_001d4f40.cpp

void YS__EVENT_SKIP__SetSkipFlag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001d5a38: definition moved into src/anon/unit_001d4f40.cpp

void ryj__EFFECT__TexCommonLoaded(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dcd58: definition moved into src/anon/unit_001dbfd8.cpp

void ryj__EFFECT__StopTask(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001ddb58: definition moved into src/anon/unit_001dd920.cpp

void pppLoopEnd(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e2c80: definition moved into src/anon/unit_001e0cb8.cpp

void pppSetFrameTime(f32 a0, u32 a1, u32 a2, u32 a3);  // 0x001e7008: definition moved into src/anon/unit_001e0cb8.cpp

void musical_end_flag_set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00224998: definition moved into src/anon/unit_00224780.cpp

void musical_result_flag_set(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002249c8: definition moved into src/anon/unit_00224780.cpp

void event_bgm_volume_store(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00225280: definition moved into src/anon/unit_00224780.cpp

void set_global_byte1_D(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00225530: definition moved into src/anon/unit_00224780.cpp

void sa__EVENT__waitSoundOn(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002259f0: definition moved into src/anon/unit_00224780.cpp

void sa__EVENT__waitMessageOn(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00225a10: definition moved into src/anon/unit_00224780.cpp

void event_set_state_ready(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002272a8: definition moved into src/anon/unit_00224780.cpp

void sa__EVENT__set_bin_seq_start_camera(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00232100: definition moved into src/anon/unit_00231500.cpp

void YI__SPRITE__SetNormalMode(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002373a8: definition moved into src/anon/unit_00237068.cpp

void YI__VIBRATION__Enable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023d1d0: definition moved into src/anon/unit_0023c968.cpp

void Tz__MenuObj__SetSyncPos(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023ebd0: definition moved into src/anon/unit_0023e5d0.cpp

void set_global_byte1(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0023ed90: definition moved into src/anon/unit_0023e5d0.cpp

void Tz__MCard__ResetFindSystem(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00241a60: definition moved into src/anon/unit_0023f5b8.cpp

void set_global_crc_m1(u32 a0, u32 a1, u32 a2, u32 a3);  // 00242408: moved to src/tozawa/crc.cpp (linked unit)

u32 get_entry20_field16(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00281128: definition moved into src/anon/unit_0027f2b0.cpp

void clear_global_flag_return_m1(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00287c20: definition moved into src/anon/unit_00286d28.cpp


void Tz__Select__Set2DMode(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0028b200: definition moved into src/anon/unit_00288b00.cpp

void Tz__ChgMember__SetInitInfo(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00293bb0: definition moved into src/anon/unit_00292e60.cpp

void jmdic_set_setup_flag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0029ae30: definition moved into src/anon/unit_00299920.cpp

u32 halfword_table_374cb0(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002b3b60: definition moved into src/anon/unit_002b3ac8.cpp

void sound_event_mode_on(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002ba600: definition moved into src/anon/unit_002b9ab8.cpp

extern "C" void func_002bc788(u32, u32, u32, u32) asm("_ZN5SOUND11SE3DDisableEv");

void sound_global_pair_clear(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bd218: definition moved into src/anon/unit_002bc978.cpp

void func_002be760(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002be760: definition moved into src/anon/unit_002be020.cpp

void worldmap__Manager__readPackDisable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002bea10: definition moved into src/anon/unit_002be020.cpp

u32 dk__WM_LANDING__get_jump_flag(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002c5140: definition moved into src/anon/unit_002c4ca8.cpp

// 002c65f8: moved to src/anon/unit_002c6420.cpp (linked unit)

u32 halfword_375540_b(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x2c83a8: moved to src/anon/unit_002c7e68.cpp


u32 halfword_375540(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x2c9e90: moved to src/anon/unit_002c9998.cpp


void Ti__MGOarashi__set_flag88(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x002d1f40: definition moved into src/anon/unit_002cf260.cpp

// 002e7688: moved to src/anon/unit_002e7658.cpp

void store_zero_u32(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0031e938: definition moved into src/anon/unit_0031e268.cpp

void func_00320400(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00320400: definition moved into src/anon/unit_0031f2f8.cpp
// 001bbcb0: moved to src/yasui/libys/mission.cpp

// 0x1c8ab0: moved to src/yasui/libys/summon.cpp
void dk__Obj2D__DoubleSuicideOn(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001396b0: definition moved into src/anon/unit_001393c8.cpp
