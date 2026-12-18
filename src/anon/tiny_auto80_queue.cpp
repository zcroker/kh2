/*
 * System overview: auto-generated collection file of short functions from different systems,
 *   grouped by build options rather than by system.
 * Not in the current build list (no object file is made from it); 173 unit files note that code
 *   came from here, so it is probably kept as a record of the earlier split.
 * Classes touched: AREADATA (1).
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "./tiny_auto80_queue_objs.hpp"
#include "./unit_001fa1b8_ppp.h"
#include "../global/task.h"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
extern "C" void dk_Timer_start_exact_0014c9b8(void) asm("_ZN2dk5Timer5startEv");

// ============================================================
// Forward declarations for tiny_auto80_queue.cpp
// ============================================================

#include <stdarg.h>

// ---- Function pointer typedefs ----

typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);

// ---- Namespace declarations ----

namespace worldmap { namespace Gumi { u32 getCourse(); } }
extern u8 progress_world_flag_bits;
extern u8 D_001b8520;
namespace YS {
extern u8 musical_combo_pending;
extern u8 musical_combo_pending_arg;
extern u8 sa_event_bgm_heap;
extern u8 sa_event_state;
extern u8 D_0035de27;
extern u8 sa_event_file_thread;
extern u8 sa_event_ctrl_thread;
extern u8 D_0035de38;
extern u8 sa_event_task_mgr;
extern u8 D_0035de5c;
extern u8 D_0035de54;
extern u8 D_003710d0;
extern u8 D_0035de2c;
extern u8 yi_mcard_cmd_type;
extern u8 yi_mcard_command_table;
extern u8 D_00351604;
extern u8 D_00351608;
extern u8 ys_mutex_1;
extern u8 D_00351eb8;
extern u8 ys_mutex_2;
    namespace SELECTOR { void ResetPauseMode(s32); }
    namespace EVENT { void ControlOn(); void ControlOff(); }
}

// ---- Special helper functions ----

void sprintf(u32, u32, u32, u32);
static inline u32 add_lhs(u32 a, u32 b) { return a + b; }

// ---- Forward declarations for functions defined in other TUs ----

u32 func_00138480(u32);
u32 dk__COMMAND_DRAW__createObj(u32);
u32 func_0014aa58(u32, u32, u32);
void func_00192260(u32, u32);
void func_00192290(u32, u32);
void func_001bdc18(u32);
void timedraw_set_values(u32, u32, u32);
u32 func_00276638(u32);
u32 Ti__MGObj__dtor_2(u32);
extern "C" u32 func_00138c10(...);
extern "C" u32 layfile_construct(...);
extern "C" u32 YI__SEQUENCE__dtor_base(...);  // set_vtbl_36eb28_then_call
extern "C" u32 func_00239870(...);
extern "C" u32 func_00246840(...);
extern "C" u32 func_00294000(...) asm("_ZN2Tz6JmInfo7GetDataEi");
extern "C" void func_002c9ed8(...);
extern "C" u32 Ti__MGOarashiGimObj__dtor_2(...);
extern "C" u32 Ti__MGHachimitsuYukidama__dtor_2(...);
extern "C" u32 __class_type_info__base_dtor(...);
extern "C" u32 dk__MapFile__readRequest(...);
extern "C" u32 func_001b83d0(...);
extern "C" u32 func_001940f0(...);
extern "C" u32 func_00194108(...);
extern "C" u32 idset_group_contains(...);
extern "C" u32 sysdata_get_u16_entry(...);
extern "C" u32 YS__COMBOCOUNTER__reset(...);
extern "C" void func_001bc688(...);
extern "C" u32 func_002595e8(...);

// ---- Non-function global symbols used as data/function-pointer values ----

extern u8 se_bank_field_slots;
extern u32 sound_iop_buffer;
extern u32 menu_sound_pause_depth;
extern u8  D_003617e8;
extern u32 sound_stream_voice;
extern u32 D_003617f0;
extern u32 D_003617f4;
extern u8  D_003617f8;
extern u32 worldmap_libretto_current;
extern u8  worldmap_obj_vtable;
extern u8  worldmap_pack_file_names;
extern u32 worldmap_message_widget_vtable;
extern u32 dk_wm_total_info_instance;
extern u8  bgm_music_path_fmt;
extern u8  worldmap_pack_path;
extern u8  wm_ws_path_fmt;
extern u8  se_bank_table;
extern u8  D_01e2a5e8;
extern u8  sound_node_list;
extern u8  bgm_music_path_buf;
extern u8  wm_ws_path_buf;
extern u8  sound_stream_task;
extern u8  D_0032b91c;
extern u32 region_data_language;
extern u8  D_001c6a28;
extern "C" void func_00292608(...) asm("_ZN2Tz8LoadData9FlushTaskEP4TASK");
extern u8  D_00292620;
extern u8  D_002c53c8;

// ---- Data symbols ----

extern u8  D_001384d0;
extern u8  D_001dda78;
extern u8  D_001ddb30;
extern u8  D_00263db0;
extern u8  D_0026dd40;
extern u8  ys_member_table;
extern u32 ys_mission_flag_bits[];
extern u8  D_0032fcc9;
extern u32 region_language;
extern u32 region_data_language;
extern f32 kn_vu1draw_fog_scale;
extern f32 kn_vu1draw_fog_offset;
extern f32 D_00340ec8[];
extern f32 kn_vu1draw_fog_color[];
extern u8 ability_item_table;
extern u32 dk_pause_disable_mask;
extern u32 dk_obj2d_heap;
extern u32 dk_octree_coll_file;
extern u32 dk_octree_och_file;
extern u32 dk_octree_owa_file;
extern u8  dk_octree_wall_clip;
extern u32 dk_octree_occlusion_count;
extern u32 dk_octree_occlusion_frustums;
extern u32 dk_timer_frames;
extern u32 dk_timer_start_frame;
extern u32 dk_timer_limit;
extern u32 dk_timer_count;
extern u32 dk_timer_state;
extern u32 dk_timer_is_down;
extern f32 dk_vsync_frame_time;
extern u32 D_00349e1c;
extern u8  D_00349e20;
extern u32 pointlight_atten_const;
extern u32 pointlight_atten_linear;
extern u32 pointlight_atten_quad;
extern u32 pointlight_allocator;
extern u32 pointlight_work;
extern u8  D_0034c770;
extern u8  D_0034c771;
extern u32 dk_camera_crossfade_task;
extern u32 D_0034c778;
extern u32 msg_place_path_fmt;
extern u32 ys_effect_bar_file_name;
extern u32 ys_prize_instance;
extern u8  ys_magic_entries;
extern u8  D_00350990;
extern u8  ys_window_system_tutorial_vtable;
extern u8  ys_window_vtable;
extern u32 ys_pref_player;
extern u32 sys_vbrt;
extern u8  ys_jigsawpiece_vtable;
extern u8* ryj_last_xemnus_laser_instance;
extern u32 yi_vibration_active;
extern u32 yi_vibration_enabled;
extern u8  D_0035eb50;
extern u32 D_0035eb54;
extern u8  menu_pad_map_pushed;
extern u8  D_0035eb81;
extern u8  tz_layout_nest_count;
extern u32 tz_menu_allocator;
extern u32 tz_layout_saved_allocator;
extern u32 save_stack_heap;
extern u32 save_stack_count;
extern u32 mcard_allocator;
extern u32 mcard_fname_buf;
extern u32 mcard_save_buf;
extern u32 m_card_info;
extern u32 mcard_dir_entries;
extern u32 mcard_local_save_list;
extern u32 D_0035ecb8;
extern u32 tz_heap_allocator;
extern u32 tz_crc_table;
extern u16 menu_sound_common_se;
extern u32 heft_top_sel;
extern u32 heco_top_sel;
extern u32 mumi_top_sel;
extern u32 trte_top_sel;
extern u32 hbte_top_sel;
extern u32 ttpt_top_sel;
extern u32 D_0035edf4;
extern u32 ttmy_sel;
extern u32 ttmy_sel_item;
extern u32 cana_top_sel;
extern u32 cana_layout;
extern u32 D_0035ee7c;
extern u32 alca_layout;
extern u32 D_0035eea8;
extern u32 cm_top_enabled_selectors;
extern u32 camp_menu_list_sel;
extern u32 camp_menu_sub_sel;
extern u32 camp_menu_scroll_bar;
extern u32 cm_top_light_cur;
extern u16 cm_comm_num_blank_seq;
extern u16 cm_comm_time_separator_seq;
extern u16 cm_comm_time_digit_seq;
extern u32 cmenu_help_mess;
extern u32 cm_stat_work;
extern u32 D_0035f118;
extern u32 selector_data;
extern u8  D_0035f120;
extern u32 cm_custom_work;
extern u32 jiminy_wm_flags;
extern u32 jiminy_menu_info;
extern u32 jiminy_seq_tbl;
extern u32 cm_ability_work;
extern u32 D_0035f23c;
extern u32 D_0035f240;
extern u32 gumi_pause_work;
extern u32 D_0035f274;
extern u16 help_mess_current_id;
extern u32 cm_item_help_sprite;
extern u8  D_0035f298;
extern u8  D_0035f299;
extern u32 D_0035f2b0;
extern u32 cm_tutorial_state;
extern u32 ending_2ld_file_name;
extern u32 ending_sound_buffer;
extern u32 ending_win_msg;
extern u32 ending_sel;
extern u32 menu_base_mode_max;
extern s32 menu_base_s_mode_max;
extern u32 menu_base_mode;
extern s32 menu_base_chg_mode;
extern u32 menu_base_phase;
extern s32 D_0035f310;
extern u64* menu_base_save_pad;
extern u16 menu_basic_menu_id;
extern void* menu_basic_fade_sprite;
extern void* menu_pad_owner;
extern void* menu_cursor_sel;
extern u8  worldmap_read_pack_disabled;
extern u32 D_00361a50;
extern u32 D_00361fb0;
extern u32 ti_mg_obj_vtable;
extern u32 ti_mg_player_instance;
extern u32 ti_mg_player_vtable;
extern u32 D_00365c48;
extern f32 k_prize_mu_scatter_unit[];
extern u8* ys_prize_po_table;
extern u8 ys_areadata_cost_max;
extern u8 ys_areadata_cost;
extern u8  ys_limit_filename_fmt;
extern u8 D_0036e648;
extern u8  menu_sound_common_se_sets;
extern u8  heco_item_info_table0;
extern u8  heco_item_info_table1;
extern u8  D_00371ee8;
extern u8  D_00371f30;
extern u8  ttpt_pos_table0;
extern u8  ttpt_pos_table1;
extern u32 ttpt_item_count0;
extern u32 ttpt_item_count1;
extern u8  D_00372608;
extern u8  D_00372610;
extern u8  D_00372650;
extern u8  D_00372eea;
extern u8  D_00373d50;
extern u8  D_00373d58;
extern u8  cm_config_option_values1;
extern u8  cm_config_option_values2;
extern u8  cm_config_option_values_default;
extern u8  cm_config_option_table;
extern s32 D_00378ae4;
extern u32 D_01c62fb0;
extern u32 D_01c6cb20;
extern u32 D_01c6cb90;
extern u32 D_01c6cba0;
extern u8  ys_window_list;
extern u8* ys_limit_filename_buf;
extern u32 sys_vbrt_table;
extern u8* sys_sumn;
extern u32 ryj_pax_list;
extern u32 ppp_data_header;
extern u8* sa_musical_2d_file_name;
extern u8* sa_event_layout_file_name;
extern u32 yi_vibration_task_state;
extern u8  D_01e2bda0;

// dk_glow_panel_second is a pointer to Obj0015de58
extern Obj0015de58* dk_glow_panel_second;

// ---- Function forward declarations (from missing_decls) ----

void __attribute__((noreturn)) crt0_exit(u32);
extern "C" void to_1025f8(...);  // to_1025f8
extern "C" u32 FIELD__CreateThread(...);
extern "C" u32 func_00103398(...);
extern "C" u32 func_00103580(...);
extern "C" void func_00103c80(...);
extern "C" u32 func_00105ee8(...);
extern "C" u32 func_001063f0(...);
extern "C" u32 kn__vrand(...);  // int_to_float_scaled
void kn__Friend__invalidateWarpPoint(u32, f32);
extern "C" void dk__TREASURE_INFO_BASE__init(...);
extern "C" void dk__TREASURE_INFO__openBoxInfo(...);
extern "C" void dk__Obj2D__update(...);
extern "C" void dk__Obj2D__DoubleSuicideOn(...);
extern "C" void dk__COMMAND_DRAW__releaseRows(...);
extern "C" void dk__OctCollFile__getNormal(...);  // find_record16_and_copy
u32* func_00142398(u32, u32);
extern "C" void dk__Octree__wallClipOn(...);
extern "C" void dk__Octree__wallClipOff(...);
extern "C" u32 YS__OBJ__can_control(...);  // vtable_call_slot64_flags
extern "C" void func_00143e50(...);
extern "C" void dk__LoopDemo__reset(...);
extern "C" u32 get_data_359840(...);  // get_data_359840
extern "C" u32 get_data_359950(...);  // get_data_359950
extern "C" void func_0014c940(...);
extern "C" void func_0014c9f0(...);
u32 dk__Vsync__setGameSpeed_2(f32);
extern "C" void dk__INFORMATION__openInformationWindow(...);
extern "C" void dk__COUNTER__releaseAlert(...);
extern "C" void dk__MISSION_GAUGE__releaseAlert(...);
extern "C" void dk__NEXT_EXP__initNumber(...);
extern "C" u32 dk__LEVELUP_INFO__openSummon(...);
extern "C" void func_0015ee10(...);
extern "C" void func_0015ee90(...);
extern "C" void dk__Map__showSky(...);
extern "C" void dk__Map__hideSky(...);
extern "C" void func_00161aa8(...);
extern "C" void dk__OctCollFile__selectOcclusionFrustum(...);
extern "C" void pad_push_button_map(...);
extern "C" void pad_pop_button_map(...);
extern "C" void YS__OBJ__set_xyzrot(...);
extern "C" u32 YS__OBJ__search_collision(...);
extern "C" void YS__OBJ__get_center_pos(...);
extern "C" void YS__OBJ__StopAllByType(...);
extern "C" void YS__OBJ__StopEndAll(...);
extern "C" void YS__OBJENTRY__ReadRequest(...);
extern "C" void YS__CACHE_BUFF__ReadRequestPack(...);
extern "C" void YS__CACHE_BUFF__WaitFlush(...);
extern "C" void YS__PLAYER__ctor_b(...);
extern "C" void YS__ACTION_JUMP__start(...);
extern "C" void YS__MOTION__start_2(...);
void kn__MotionPrototype0__calcLimitValue(u32, u32, f32, f32);
extern "C" void YS__BTLOBJ__ctor_base(...);
extern "C" void YS__COLLISION__set(...);
extern "C" void YS__TARGET__search_by_kind(...);
extern "C" void YS__STATUS__StopStart(...);
extern "C" void YS__STATUS__StopEnd(...);
extern "C" u32 YS__STATUS__IsDisableCampMenu(...);
extern "C" u32 message_next_page(...);
extern "C" void func_00195858(...);
extern "C" void YS__EVENT__LayerOn(...);
extern "C" void YS__STDOBJ___OVR_initialize(...);
extern "C" u32 YS__PLACE__GetElem(...);
extern "C" u32 YS__SHEET__alloc(...);
extern "C" void YS__SHEET__set(...);
extern "C" void YS__SHEET__add_mp(...);
extern "C" void sheet_refill_mp(...);
extern "C" u32 YS__ITEM__GetNum(...);
extern "C" void YS__PRIZE__get_common(...);
extern "C" void YS__PRIZE__CheckGetGauge(...);
extern "C" u32 YS__MAGIC__GetTable(...);
extern "C" void YS__BG__RANDOM_POS__RANDOM_POS(...);
extern "C" void YS__BG__RANDOM_POS__search(...);
extern "C" void YS__MESSAGEDRAW__set_page(...);
extern "C" u32 func_001ab800(...);
extern "C" u32 YS__FONT__GetSequence(...);  // get_global_1c7cec0
extern "C" void ys_window_tutorial_part_draw(...);
extern "C" void YS__WINDOW_BASE___draw(...);
extern "C" void YS__WINDOW_TUTORIAL__ctor_base(...);
extern "C" void YS__FADE__exec(...);  // float_accumulate_clamped
extern "C" void YS__GAMEOVER__GAMEOVER(...);
extern "C" void YS__VOICE__request(...);
extern "C" void YS__OBJ__can_look_2(...);
extern "C" u32 YS__DATABUFF__ReadBar(...);
extern "C" void func_001b3b70(...);
extern "C" u32 func_001b58a8(...);
extern "C" void YS__CHANGEFORM__begin(...);
extern "C" u32 YS__LEVELUP__AddExp(...);
extern "C" u32 func_001b77a8(...);
u32 YS__LIBRETTO__exec(u32, u32, u32, u32);
u32 YS__LIBRETTO__get_entry_data(u32, u32, u32, u32);
extern "C" void YS__LIBRETTO__Free(...);  // alloc_from_pool_magic_c
extern "C" void func_001bc720(...);
extern "C" void func_001bd2d0(...);
extern "C" void YS__PLAYER_COMMAND__open(...);
extern "C" u32 YS__SELECTOR__GetCurrent(...);
extern "C" void obj_init_from_src(...);  // obj_init_from_src
extern "C" u32 func_001c2b58(...);
extern "C" u32 landing_find_entry_by_kind(...);
extern "C" void YS__PRIZEEFFECT__get(...);
extern "C" void func_001c8d80(...);
extern "C" void func_001c8d98(...);
extern "C" void YS__DARKNESS__Set(...);
void YS__SACRIFICE__StartPart(void*, f32);
extern "C" void mission2d_add_count(...);
extern "C" u32 YS__BGHIT__check_line(...);
extern "C" u32 func_001d56c8(...);
extern "C" void YS__LINK_FLAG__Check(...);
extern "C" u32 YS__SCORE__update(...);
extern "C" void YS__FORM_LEVEL__AddExp(...);
extern "C" void YS__MISSION__OptionRead(...);
extern "C" u32 func_001d83c0(...);
void YS__MISSION__AddGauge(f32, u32);
void func_001d8da0(f32, u32);
extern "C" void YS__MISSION__WarningGauge(...);
void YS__MISSION__AddComboCounter(u32, u32, f32);
extern "C" u32 battle_report_counter_inc(...);
extern "C" u32 YS__ENEMYPARAM__Get(...);
extern "C" u32 func_001dc9d0(...) asm("_ZN3ryj6EFFECT8is_aliveEv");
extern "C" u32 ryj__EFFECT__TexCommonLoaded(...);
extern "C" u32 ryj__EFFECT__load_texcommon(...);
extern "C" void ryj__EFFECT__StartTask(...);
extern "C" u32 ryj__PAX__each_group(...);
extern "C" u32 func_001de568(...);
extern "C" void ryj__PAX__MANAGER__update_all(...);
extern "C" void effect_group_prune_finished(...);
extern "C" void ryj__PAX__Setup(...);
extern "C" f32 ryj__SAVERAM_GUMIBATTLE__get_all_treasure_complete(...);
extern "C" void ryj__LAST_XEMNUS_LASER__setup(...);
extern "C" u32 ppp_counted_list_items(...);  // ptr_add4
extern "C" u32 ppp_counted_list_skip(...);
extern "C" u32 dpd_set_monochrome_clut_data(...);
extern "C" u32 dpd_set_monochrome_model_data(...);
extern "C" u32 dpd_set_monochrome_rsd_data(...);
extern "C" s32 ppp_vcache_alloc(...);
extern "C" void ppp_part_mng_clear(...);
extern "C" u32 pppAlloc(...);  // alloc_aligned16
extern "C" void pppFree(...);
extern "C" void vec3_length(...);  // vec3_length
extern "C" void megabirth_user_ctrl_draw_shapes(...);
extern "C" void sa__MUSICAL__addScore(...);
extern "C" u32 musical_end_flag_get(...);  // get_global_byte_36dad5
extern "C" s32 sa__MUSICAL__getStage(...);  // get_global_36dac0
extern "C" s32 musical_result_flag_get(...);  // get_global_byte_36dad6
extern "C" u32 sa__EVENT_ALLOC__alloc(...);
extern "C" void event_heap_free(...);
extern "C" void sa__EVENT__fixAlloc(...);
extern "C" u32 func_00227818(...);
extern "C" u32 sa__READ_WK__set_buffer(...);
extern "C" u32 sa__EVENT__checkStart(...);
extern "C" void sa__MUSICAL_GAUGE4__update(...);
extern "C" void sa__MUSICAL_GAUGE3__calcCursorPos(...);
extern "C" s32 musical_score_is_type4(...);
extern "C" u32 sa__EVENT__isTTPacheVoicePlay(...);
extern "C" void YI__MCARD__EntryInfoRoot(...);
extern "C" void YI__MCARD__EntryMakeFile(...);
extern "C" void YI__MCARD__EntryDelete(...);
extern "C" void YI__SEQUENCE__Init(...);
extern "C" s32 YI__SEQUENCE__GetAllFrame(...);  // find_entry_in_group
extern "C" u32 YI__LAYOUT__GetAllFrame(...);
extern "C" void menucommon_boot_reset_ids(...);
extern "C" void newgame_clear_save_area(...);
extern "C" void set_global_byte1(...);  // set_global_byte1
extern "C" u32 func_0023f100(...);
extern "C" void save_stack_alloc(...);
extern "C" void save_stack_free(...);
extern "C" void save_stack_push(...);
extern "C" void save_stack_pop(...);
extern "C" u32 global_flag_nonzero(...);  // global_flag_nonzero
extern "C" void Tz__MCard__MakeFname(...);
extern "C" void func_00240be0(...);
extern "C" void Tz__MCard__SetFileInfo(...);
extern "C" void Tz__Crc__MakeTable(...);
extern "C" void set_global_crc_m1(...);  // set_global_crc_m1
extern "C" void crc_byte_update(...);  // crc_byte_update
extern "C" u32 func_00242708(...);
extern "C" void Tz__Config__Init(...);
extern "C" u32 Tz__TRTE__GetSeqInfo(...);
extern "C" u32 cana_sel_to_item_index(...);
extern "C" void Tz__ALCA__SetNextLay(...);
extern "C" void Tz__ALCA__ChgMode(...);
extern "C" void Tz__ALCA__SetMess(...);
extern "C" void Tz__CMData__Init(...);
extern "C" void cmdata_release_from_index(...);
extern "C" void func_00253b30(...);
extern "C" void Tz__CmTop__ResetCurPos(...);
extern "C" void Tz__CmTop__SetupWarningConfirm(...);
extern "C" void Tz__CmTop__SetupWarningWin(...);
extern "C" void cmtop_leave_list_all(...);
extern "C" u32 func_00258c48(...) asm("_ZN2Tz5Pause10isLoopFadeEv");
extern "C" u32 func_00258cd8(...);
extern "C" void set_short_pair(...);
extern "C" u32 Tz__CmComm__GetItemIcon(...);
extern "C" void func_002595b8(...);
extern "C" void func_002597f0(...);
extern "C" u32 Tz__CMenuHelp__isExist(...);
extern "C" void Tz__CmStat__FadeOutTopList(...);
extern "C" void Tz__CmStat__LeaveTopList(...);
extern "C" void cmstat_fade_out_list_all(...);
extern "C" void cmstat_leave_list_all(...);
extern "C" void Tz__Selector__Init(...);
extern "C" void cmcustom_fade_out_top_list(...);
extern "C" void cmcustom_leave_top_list(...);
extern "C" u32 cmcustom_any_obj_exists(...);
extern "C" void Tz__CmCustom__FadeOutAll(...);
extern "C" void cmcustom_leave_list_all(...);
extern "C" void Tz__Jiminy__SetParentSeqNum(...);
extern "C" u32 Tz__Jiminy__AreaWorld2JmWorld(...);
extern "C" u32 func_00276c18(...);
extern "C" void Tz__CmAbility__LeaveSelList(...);
extern "C" void cmability_leave_list(...);
extern "C" void Tz__CmAbility__LeaveAbilityList(...);
extern "C" void Tz__ItemPicDraw__Create(...);
extern "C" u32 func_00281c30(...);
extern "C" void func_00281f40(...);
extern "C" void Tz__ItemInfo__SetItemInfo(...);  // memset_1920
extern "C" void item_info_clear_table(...);
extern "C" void Tz__ItemInfo__ItemInfo(...);
extern "C" u32 Tz__CmTutorial__CreateList(...);
extern "C" void cmtutorial_fade_out_list(...);
extern "C" void cmtutorial_leave_list(...);
extern "C" void Tz__CmTutorial__GetDrawList(...);
extern "C" void Tz__CmTutorial__Setup(...);
extern "C" void clear_global_flag_return_m1(...);  // clear_global_flag_return_m1
extern "C" void store_global_m1_pair(...);
extern "C" void func_00287da0(...) asm("_ZN2Tz8MenuBase7SetExitEv");
extern "C" u32 Tz__Select__Alloc(...);
extern "C" u32 func_002891e8(...);
extern "C" void Tz__Select__SetCurrent(...);
extern "C" void func_0028abe0(...);
extern "C" u32 func_0028acc8(...);
extern "C" u32 func_0028be58(...);
extern "C" void func_0028ce38(...);
extern "C" u32 func_0028d6e8(...) asm("_ZN2Tz8LightCur7isExistEv");
extern "C" void func_00256ea8(...) asm("_ZN2Tz5CmTop12LeavePadHelpEv");
extern "C" void Tz__SelHist__Create(...);
extern "C" void Tz__SelHist__FadeOut(...);  // record884_refresh_by_index
extern "C" void func_0028f7e8(...);
extern "C" u32 func_00290940(...);
extern "C" u32 Tz__MenuFile__buildData(...);
extern "C" void func_00290a60(...);
extern "C" u32 Tz__UnitLoad__isLoad(...);
extern "C" void func_002926a8(...) asm("_ZN2Tz8LoadData10CacheAllocEPKc");
extern "C" void unitload_add_ids(...);
extern "C" void func_00293bd0(...);
extern "C" void Tz__JMData__MakeFname(...);
extern "C" void jminfo_get_story_msg_ids(...);
extern "C" void jmworldsel_update_sel_mess(...);
extern "C" void Tz__JmWorldSel__DrawUpdate(...);
extern "C" u32 menu_mode_is_7_or_26(...);
extern "C" void func_002a67a8(...);
extern "C" void jmsynthe_leave_list(...);
extern "C" void jmminigame_leave_list(...);
extern "C" void jmquest_rows_call_slot20(...);
extern "C" void OvlShop__ItemShop__SetupConfirm(...);
extern "C" u32 ssl_se_transfer(...);
extern "C" u32 ssl_iop_voice_transfer(...);
extern "C" void ssl_bgm_stop(...);
extern "C" void ssl_bgm_fade(...);
extern "C" void ssl_se_stop(...);
extern "C" u32 ssl_get_iop_buffer(...);
extern "C" void ssl_pcm_stop(...);
extern "C" void ssl_rpc_set_pause(...);
extern "C" void voice_stream_reset(...);
extern "C" u32 voice_stream_setup(...);
extern "C" void voice_stream_update(...);
extern "C" u32 se_bank_lookup_loaded_default(...);
extern "C" void SOUND__voicePlay(...);
extern "C" void func_002baa60(...);
extern "C" void SOUND__silentBgSeOn(...);
extern "C" void SOUND__silentBgSeOff(...);
extern "C" void sound_create_se_at_pos(...);
extern "C" void SOUND__destroySeBank(...);
extern "C" void SOUND__destroyIopVoiceBank(...);
extern "C" void sound_stream_fade(...);
extern "C" void global_cleanup(...);
extern "C" void worldmap__Libretto__leaveObj(...);  // quad_entry_process
u32 func_002be5b8();
extern "C" void dk__WM_TOTAL_INFO__WM_TOTAL_INFO(...);
extern "C" void worldmap__Gumi__setState(...);
extern "C" u32 dk__WM_LANDING__get_jump_flag(...);
extern "C" void worldmap__CameraManager__ctor(...);
extern "C" u32 func_002cab48(...);
extern "C" void func_002cb7c0(...);
extern "C" void func_002cbd08(...);
extern "C" void Ti__Path__clear_active_path(...);
extern "C" void Ti__Path__reset_active_path(...);
void split_float_call(f32);  // split_float_call
extern "C" void func_002cf268(...);
extern "C" void Ti__MGObj__clear_fields(...);
extern "C" void Ti__MGObj___OVR__destroy(...);
extern "C" void matrix_to_euler(...);
extern "C" u32 func_002d1260(...);
extern "C" void Ti__MGOarashi__MGOarashi(...);
extern "C" u32 func_002d1878(...);
extern "C" void func_002d2948(...);
extern "C" u32 Ti__MGOarashiPlayer__is_attack_move(...);  // is_field340_eq151
extern "C" void Ti__MGOarashiPiglet__set_field3100(...);
extern "C" void Ti__MGOarashiPlayer__stop_tornado_attack(...);
extern "C" void Ti__MGJump__MGJump(...);
extern "C" u32 func_002dc7c8(...);
extern "C" void Ti__MGJump__get_move_range(...);
void Ti__Afp__calc_all_matrix(u32, f32);
extern "C" void Ti__IntervalVoice__IntervalVoice(...);
extern "C" void skateboard_nop(...);
extern "C" void Ts__skateboard_motion_change(...);
extern "C" void Ts__ACTION_SKATEBOARD__TrickMotionPush(...);
extern "C" void Ts__TRINITY_SHOT_OBJ__ctor_2(...);
extern "C" void Ts__SKATEBOARDSCORE__clear_instance(...);
extern "C" void MOVIE__ensure(...);
extern "C" u32 SysDataKH2__isValidHeader(...);
extern "C" u32 SysDataCOM__isValidHeader(...);
extern "C" void sceVu0SubVector(...);  // vec4_sub
f32 float_to_int_2(f32);
extern "C" void memcpy(...);
extern "C" void raise(...);
extern "C" u32 sprintf(...);
extern "C" void strlen(...);  // strlen
extern "C" u32 vfprintf(...);  // fprintf_stream_va
extern "C" u32 _vfprintf_r(...);
extern "C" s32 glue_close(...);
extern "C" s32 sbrk(...);
extern "C" void sceSifStartModule(...);
extern "C" void udivmoddi4_for_umoddi3(...);
extern "C" void __make_dp(...);
extern "C" void __unpack_f(...);
extern "C" void __unpack_d(...);
extern "C" void __fpcmp_parts_d(...);
extern "C" void __pack_f(...);
extern "C" void __cxxabiv1____terminate(...) __attribute__((noreturn));
extern "C" void list_unlink_off124(...);
extern "C" void list_contains_node(...);

// ---- Additional function declarations needed from solver_decls ----

extern "C" u32 func_0011d440(...);
extern "C" u32 YS__FRIEND___OVR_initialize(...);
extern "C" u32 func_00227d10(...);


extern "C" u32 getGumiBattleStageNo(...);
extern u8 D_0036a070;


extern "C" u32 srand(...);


extern "C" u32 YS__OBJ__is_exist(...);

u32 obj_exists_with_flag4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00112c80: definition moved into src/anon/unit_001117d8.cpp

extern u8 kn_friend_personality_vtable;


extern u8 kn_friend_personality_vtable;


extern "C" u32 func_00105110(...);
extern u8 kn_friend_personality_vtable;


u32 kn__FriendPersonality__getHopParamNum(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001137f0: definition moved into src/anon/unit_00113628.cpp

extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_donald_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_donald_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_goofy_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_goofy_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_auron_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_auron_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_pin_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_pin_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_mulan_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_mulan_vtable;


extern "C" u32 kn__FriendPersonality__execScriptAction(...);


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_aladdin_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_aladdin_vtable;


extern "C" u32 kn__FriendPersonality__execScriptAction(...);


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_sparrow_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_sparrow_vtable;


extern "C" u32 kn__FriendPersonality__execScriptAction(...);


extern "C" u32 kn__FriendPersonality__execScriptAction(...);


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_beast_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_beast_vtable;


extern "C" u32 kn__FriendPersonality__execScriptAction(...);


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_jack_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_jack_vtable;


extern "C" u32 kn__FriendPersonality__execScriptAction(...);


extern "C" u32 kn__FriendPersonality__execScriptAction(...);


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_simba_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_simba_vtable;


extern "C" u32 kn__FriendPersonality__execScriptAction(...);


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_tron_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_tron_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_riku_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_riku_vtable;


extern "C" u32 func_00113990(...);


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_genie_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_peterpan_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_peterpan_vtable;


extern u8 kn_tink_vtable;


extern u8 kn_tink_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_tink_vtable;


extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_tink_vtable;


extern "C" u32 kn__Model__dtor_base(...);  // set_vtbl_347940
extern u8 kn_model_bg_vtable;


extern "C" u32 kn__Model__dtor_base(...);  // set_vtbl_347940
extern u8 kn_model_bg_vtable;


extern "C" u32 kn__Model__destroyModelObj(...);


extern "C" u32 kn__ModelBG__drawCommon(...);


extern "C" u32 kn__Model__dtor_base(...);  // set_vtbl_347940
extern u8 kn_model_skl_vtable;


extern "C" u32 kn__Model__dtor_base(...);  // set_vtbl_347940
extern u8 kn_model_skl_vtable;


extern "C" u32 kn__Motion__dtor_base(...);  // set_vtbl_347b88
extern u8 kn_motion_prototype0_vtable;


extern "C" u32 kn__Motion__dtor_base(...);  // set_vtbl_347b88
extern u8 kn_motion_prototype0_vtable;


extern "C" u32 kn__Motion__ctor(...);  // obj_ctor_347b88
extern u8 kn_motion_raw_vtable;


extern "C" u32 kn__Motion__ctor(...);  // obj_ctor_347b88
extern u8 kn_motion_raw_vtable;


extern "C" u32 kn__Motion__dtor_base(...);  // set_vtbl_347b88
extern u8 kn_motion_raw_vtable;


extern "C" u32 kn__Motion__dtor_base(...);  // set_vtbl_347b88
extern u8 kn_motion_raw_vtable;


extern "C" u32 kn__AnimationWork__dtor_base(...);  // set_vtbl_347c00
extern u8 kn_tex_anm_work_vtable;


extern "C" u32 kn__AnimationWork__dtor_base(...);  // set_vtbl_347c00
extern u8 kn_tex_anm_work_vtable;


extern "C" u32 kn__Chunk__getData(...);

u32 kn__TEXAnmWork__getChunkData(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00132c68: definition moved into src/anon/unit_00131418.cpp

extern "C" u32 kn__AnimationWork__ctor(...);  // obj_ctor_347c00
extern u8 kn_uv_scroll_work_vtable;


extern "C" u32 kn__AnimationWork__ctor(...);  // obj_ctor_347c00
extern u8 kn_uv_scroll_work_vtable;


extern "C" u32 kn__AnimationWork__dtor_base(...);  // set_vtbl_347c00
extern u8 kn_uv_scroll_work_vtable;


extern "C" u32 kn__AnimationWork__dtor_base(...);  // set_vtbl_347c00
extern u8 kn_uv_scroll_work_vtable;


extern "C" u32 kn__Chunk__getData(...);

u32 kn__UVScrollWork__getChunkData(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001333c8: definition moved into src/anon/unit_00131418.cpp

extern "C" u32 kn__Vif1PacketBuffer__releasePacketBuffer(...);



extern "C" u32 YI__SEQUENCE__UpdateActive(...);

u32 func_0023a950(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023a950: definition moved into src/anon/unit_00239988.cpp

extern "C" u32 YI__SEQUENCE__UpdateActive(...);

u32 func_0023a988(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023a988: definition moved into src/anon/unit_00239988.cpp



extern "C" u32 kn__Vif1PacketBuffer__getUsedSize(...);


extern "C" u32 kn__Vif1PacketBuffer__addGsDirectPacket_2(...);


extern "C" u32 entry16_init_flag16(...);  // entry16_init_flag16


extern "C" u32 entry16_init_flag96(...);  // entry16_init_flag96


extern "C" u32 dmatag_add_end(...);


extern "C" u32 kn__Vif1PacketBuffer__releasePacketBuffer(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 kn__Vif1PacketBuffer__saveCurrent(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 kn__Vif1PacketBuffer__restoreCurrent(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 kn__Vif1PacketBuffer__getUsedSize(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 kn__Vif1PacketBuffer__addGsDirectPacket(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 forward_sub24_to_133848(...);  // forward_sub24_to_133848
extern u8 kn_vif1_packet_buffer;


extern "C" u32 forward_sub24_to_133938(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 kn__Vif1PacketBuffer__addNextPacketSkip(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 forward_sub24_to_133980(...);  // forward_sub24_to_133980
extern u8 kn_vif1_packet_buffer;


extern "C" u32 kn__Vif1PacketBuffer__addRefPacket(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 kn__Vif1PacketBuffer__setGsRegisterPacket(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 kn__Vif1PacketBuffer__restoreTop(...);
extern u8 kn_vif1_packet_buffer;


extern "C" u32 forward_sub24_to_133848(...);  // forward_sub24_to_133848
extern u8 kn_vif1_packet_buffer;


extern "C" u32 func_00170c00(...);


extern u8 dk_bgse_loaded_info;


extern u8 dk_bgse_loaded_info;


extern "C" u32 func_00239c38(...);


extern "C" u32 dk__COMMAND_DRAW__off(...);


extern "C" u32 dk__GAUGE_DRAW__off(...);


extern "C" u32 dk__GAUGE__checkFlag(...);
extern u8 dk_gauge_work;


extern "C" u32 dk__GAUGE__resetFlag(...);
extern u8 dk_gauge_work;


extern "C" u32 dk__GAUGE__getObjAt(...);
extern u8 dk_gauge_work;


extern "C" u32 dk__GAUGE__setObj(...);
extern u8 dk_gauge_work;


extern "C" u32 dk__GAUGE__clearObj(...);
extern u8 dk_gauge_work;


extern "C" u32 dk__Ft4Base__Ft4Base(...);
extern u8 dk_ft4_vtable;


extern "C" u32 dk__Ft4Base__Ft4Base(...);
extern u8 dk_ft4_vtable;


extern "C" u32 zero_global_byte(...);  // zero_global_byte


extern "C" u32 func_00140dc0(...);
extern "C" u32 dk__ObjCamera__isExist(...);

u32 dk__ObjCamera__isSubjective(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00141080: definition moved into src/anon/unit_0013fca8.cpp

extern "C" u32 func_00140dc0(...);
extern "C" u32 dk__ObjCamera__isExist(...);

u32 dk__ObjCamera__isMode7(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001410c8: definition moved into src/anon/unit_0013fca8.cpp

extern "C" u32 dk__Octree__hideSky(...);


extern "C" u32 dk__Octree__showSky(...);


extern "C" u32 dk__OctDrawFile__drawRequestOneObject(...);


extern "C" u32 dk__OctDrawFile__drawRequestOneObject(...);


extern "C" u32 func_00149370(...);
extern u8 area_current;


extern "C" u32 func_00170518(...);


extern "C" u32 func_00170950(...);


extern "C" u32 dk__MapFile__setMapFile(...);
extern u8 D_00348d68;


extern "C" u32 func_0013dd28(...);


extern "C" u32 cd_get_last_error(...);
extern "C" u32 ssl_get_1e2a3c0(...);

u32 softreset_can_resume(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0014a290: moved to src/anon/unit_00149fa8.cpp

extern "C" u32 func_0014b248(...);
extern u8 dk_blur_ft4;


extern "C" u32 func_0014b208(...);
extern u8 dk_blur_ft4;


extern "C" u32 get_global_359e0c(...);  // get_global_359e0c

u32 timer_tick(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0014ca48: definition moved into src/anon/unit_0014c7f0.cpp

extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_0023aa98(...);


extern u8 D_0034a878;


extern "C" u32 func_00139598(...);


extern "C" u32 func_00140df0(...);


void dk_billboard_disable_reason_set(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0015aea8: definition moved into src/anon/unit_0015a810.cpp

void dk_radar_enable(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0015c1f0: definition moved into src/anon/unit_0015bab8.cpp

// 0015e018: moved to src/anon/unit_0015d828.cpp

extern "C" u32 func_0014e0d8(...);


extern "C" u32 count_div4_compare(...);  // count_div4_compare


extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 YS__OBJ__get_model_data(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0016a0d0: definition moved into src/anon/unit_00169f98.cpp

extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 YS__OBJ__get_texture_data(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0016a108: definition moved into src/anon/unit_00169f98.cpp

extern "C" u32 func_0019c400(...);


extern "C" u32 func_0016cb88(...);
extern "C" u32 YS__VM__call_pc(...);


extern "C" u32 func_0019ec88(...);


extern "C" u32 func_001c0cd8(...);


extern "C" u32 func_0016a070(...);


extern "C" u32 func_0016a020(...);


extern "C" u32 func_0019c4e8(...);


extern "C" u32 func_00198828(...);


extern "C" u32 func_001b9c28(...);


extern "C" u32 func_001b9c58(...);


extern "C" u32 func_0016bd60(...);


extern "C" u32 func_00177460(...);


extern "C" u32 func_001a0798(...);


extern "C" u32 YS__OBJ__start_effect_at(...);


extern "C" u32 YS__OBJ__start_pax(...);


extern "C" u32 YS__OBJ__start_pax(...);


extern "C" u32 func_0016c008(...);


extern "C" u32 func_00179dd0(...);


extern "C" u32 func_001d6ab0(...);


extern "C" u32 YS__PLAYER_COMMAND__mask_ab0_set(...);


extern "C" u32 func_00190878(...);


extern "C" u32 func_001913b8(...);


extern "C" u32 func_001bb4a0(...);


extern "C" u32 func_001762c0(...);


extern "C" u32 func_0023f070(...);


extern "C" u32 YS__INDICATION__init_area(...);
extern u8 ys_player_res;


extern "C" u32 YS__PARTY___OVR_is_wish_dir(...);

// 0017a298: moved to src/yasui/libys/player.cpp

extern "C" u32 get_flag_bit0(...);


extern "C" u32 func_00170950(...);

// 0017ebf0: moved to src/yasui/libys/motion.cpp

extern "C" u32 bar_find_named(...);  // find_entry16_by_half_word

// 00181ba8: moved to src/yasui/libys/areadata.cpp

extern "C" u32 bar_find_named(...);  // find_entry16_by_half_word

// 00181be8: moved to src/yasui/libys/areadata.cpp

extern "C" u32 bar_find_named(...);  // find_entry16_by_half_word

// 00181c80: moved to src/yasui/libys/areadata.cpp

extern "C" u32 pool_alloc(...);
extern "C" u32 YS__UNIT__UNIT(...);


extern "C" u32 func_001849b8(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2YS3OBJ10get_groundEv");

// 0018cef8: moved to src/yasui/libys/damage.cpp

extern "C" u32 func_001a3a78(...);


extern "C" u32 target_record_set(...);


extern u8 D_01c61970;


extern "C" u32 func_00192c40(...);


extern "C" u32 kn__ModelObj__showPart(...);


extern "C" u32 kn__ModelObj__hidePart(...);


extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_00195328(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00195328: definition moved into src/anon/unit_00194790.cpp

extern "C" u32 idset256_contains(...);


extern u8 save_data;


extern u8 save_data;


extern "C" u32 YS__VM__list_append(...);
extern u8 ys_unitscript_slots;

void YS__UNITSCRIPT__Stop(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001969c0: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 ys_event_current_flag1_set(...);
extern "C" u32 YS__EVENT__CanStart(...);

u32 YS__EVENT__IsExecPreEvent(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001977a0: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 YS__SIGNAL_HOOK__Search(...);

// 00198d20: moved to src/anon/unit_00198b88.cpp

extern "C" u32 YS__BG__IsCulling(...);

extern "C" u32 func_0016a070(...);


extern "C" u32 gauge_enemy_end_thunk(...);

void lockon_release_libra(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0019cbe8: definition moved into src/anon/unit_0019ba60.cpp

extern "C" u32 dk__LockOn__end(...);

void lockon_release_mark(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0019d228: definition moved into src/anon/unit_0019ba60.cpp

extern "C" u32 YS__OBJ__is_exist(...);

u32 link28_obj_has_flag_20000000(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0019d4a8: definition moved into src/anon/unit_0019ba60.cpp

extern "C" u32 dk__LockOn__end(...);

void recom_end_effect(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0019d548: definition moved into src/anon/unit_0019ba60.cpp

extern u8 ys_area_flag_bits;


extern "C" u32 YS__PRIZEOBJ__PRIZEOBJ(...);
extern u8 D_003507a0;


extern "C" u32 YS__PRIZEOBJ__PRIZEOBJ(...);
extern u8 D_003507a0;


extern "C" u32 YS__MASSEFFECT__MANAGER__clear(...);
extern "C" u32 YS__PRIZE_MU__ClearAll(...);

// 001a58f8: moved to src/anon/unit_001a4db0.cpp

extern u8 save_data;


extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_001a93e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a93e8: definition moved into src/anon/unit_001a9130.cpp

extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_001a9420(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a9420: definition moved into src/anon/unit_001a9130.cpp

extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_001a9528(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a9528: definition moved into src/anon/unit_001a9130.cpp

extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_001a97b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a97b8: definition moved into src/anon/unit_001a9130.cpp

// 001abd10: moved to src/anon/unit_001abb28.cpp

extern "C" u32 idx_find_entry(...);

u32 idx_get_file_length(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001ae1b0: definition moved into src/anon/unit_001ada38.cpp

extern "C" u32 idx_find_entry(...);

u32 idx_get_file_block(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001ae1e0: definition moved into src/anon/unit_001ada38.cpp

extern u8 D_01c94100;


extern "C" u32 YS__ENEMYBASE__ENEMYBASE_base(...);
extern u8 D_00350f28;


extern "C" u32 YS__ENEMYBASE__ENEMYBASE_base(...);
extern u8 D_00350f28;


extern "C" u32 func_001d3f80(...);


extern "C" u32 is_halfword42_zero(...);  // is_halfword42_zero


extern "C" u32 func_001c8ab0(...);

u32 func_001b6d40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001b6d40: definition moved into src/anon/unit_001b6a50.cpp

extern "C" u32 func_00170950(...);


extern "C" u32 YS__LIBRETTO__init(...);  // to_2fd248_block8


extern "C" u32 func_001bb020(...);

// 001bb468: moved to src/yasui/libys/mission.cpp
void func_001bb468(void);


extern "C" u32 func_001bd570(...);


extern "C" u32 command_draw_global_on(...);

void func_001bdc48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001bdc48: definition moved into src/anon/unit_001bc568.cpp

extern "C" u32 func_0016a020(...);


extern "C" u32 entry12_by_index(...);


extern "C" u32 YS__ZAKO__ZAKO_base(...);
extern u8 ys_largezako_vtable;


extern u8 ys_deadrequest_list;


extern "C" u32 YS__PRIZEEFFECT__call_owner_slot22(...);


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_mu_vtable;


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_kind7_vtable;


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_po_vtable;


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_po_vtable;


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_ca_vtable;


extern "C" u32 prize_appear_scattered(...);
extern u8 ys_prize_effect_params;

// 001cc128: moved to src/anon/unit_001cc048.cpp

extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_tt_vtable;


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_tt_vtable;


extern "C" u32 Tz__Mg2DTron__Mg2DTron(...);


extern "C" u32 Tz__Mg2DTron__Mg2DTron(...);


extern "C" u32 Tz__Mg2DTron__dtor(...);


extern "C" u32 Tz__Mg2DTron__dtor(...);


void YS__MISSION2D__disable(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d1878: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 YS__MISSION2D__init(...);  // obj_init_28bytes


extern "C" u32 func_0014fa08(...);

void func_001d1c70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d1c70: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 dk__INFORMATION__isOpenCounter(...);

u32 YS__MISSION_COUNT__is_open(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d1ca8: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 YS__MISSION2D__init(...);  // obj_init_28bytes


extern "C" u32 func_0014fb60(...);

void YS__MISSION_GAUGE__destroy(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d1ed0: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 dk__INFORMATION__isOpenMissionGauge(...);

u32 YS__MISSION_GAUGE__is_open(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d1f08: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 obj_set_clamped_index(...);


extern "C" u32 dk__INFORMATION__closeInformationWindow(...);

void func_001d2710(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d2710: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_tr_vtable;


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_tr_vtable;


extern "C" u32 dk__COMMAND_DRAW__resetSpecialCommandImage(...);

void YS__SPECIAL_COMMAND__reset(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d48b0: definition moved into src/anon/unit_001d3c08.cpp

extern u8 ys_special_command_table;


extern "C" u32 dk__INFORMATION__openCounter(...);
extern "C" u32 func_001d16f8(...);


extern "C" u32 SOUND__destroySe(...);

void YS__SINGLETON_SE__stop(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d5730: definition moved into src/anon/unit_001d4f40.cpp

extern "C" u32 YS__EVENT_SKIP__ResetSkipFlag(...);


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_colosseum_vtable;


extern "C" u32 YS__MISSION2D__init(...);  // obj_init_28bytes


extern "C" u32 func_001bb4a0(...);
extern "C" u32 func_001bbcb0(...);

u32 YS__MISSION__is_2d_active(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001d8158: definition moved into src/anon/unit_001d7458.cpp

extern u8 jigsaw_bits;


extern "C" u32 YS__PRIZE__PRIZE(...);
extern u8 ys_prize_kind16_vtable;


// 001dbd38: moved to src/anon/unit_001dbbe0.cpp

u32 ryj__EFFECT__get_relative_id(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001dcd38: definition moved into src/anon/unit_001dbfd8.cpp

extern "C" u32 ppp_set_pause(...);


extern "C" u32 pppSetFogColor(...);


extern "C" u32 pppSetFogClamp(...);


extern "C" u32 pppSetMonochrome(...);


extern "C" u32 store_global_object(...);


extern "C" u32 SOUND__destroySe(...);

void ryj__LAST_XEMNUS_LASER__stop_se(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001e21f8: definition moved into src/anon/unit_001e0cb8.cpp

extern "C" u32 dma_pri_list16_build_chain(...);
extern "C" u32 dma_pri_list_send(...);

void ppp_send_pri_lists_if_any(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001e2b90: definition moved into src/anon/unit_001e0cb8.cpp

extern "C" u32 pppAngMoveLoopCon(...);


extern u8 ke_lns_default_head;


extern u8 ke_lns_default_head;


extern "C" u32 ke_shp_anim_init(...);


extern u8 ke_lns_default_head;


extern u8 ke_lns_default_head;


u32 pop_free_node(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00221f98: definition moved into src/anon/unit_00221e28.cpp

extern "C" u32 func_00242ea8(...);


extern "C" u32 func_001688b8(...);
extern "C" u32 YS__CACHE_BUFF__IsFlushingList(...);

u32 func_00225a30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00225a30: definition moved into src/anon/unit_00224780.cpp

extern "C" u32 func_00224e90(...);
extern "C" u32 sa__EVENT__isJumpMode(...);  // flag_query_by_index

u32 func_00225b50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00225b50: definition moved into src/anon/unit_00224780.cpp

extern "C" u32 YS__EVENT_SKIP__SetSkipFlag(...);


extern "C" u32 func_001384a0(...);
extern "C" u32 dk__SoftReset__enable(...);


extern "C" u32 event_bgm_volume_reset(...);


extern "C" u32 func_00197920(...) asm("_ZN2YS5EVENT6IsExecEv");
extern "C" u32 func_002ba620(...);

extern "C" u32 func_00228378(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2sa5EVENT16isSceneEventExecEv");

extern "C" u32 func_00139580(...);


extern "C" u32 func_00139570(...);


extern "C" u32 layfile_free_data(...);


extern "C" u32 yi_image_freeze_entry_ptr(...);


extern "C" u32 func_0023c4b8(...);


extern "C" u32 func_002ef7a0(...);


extern u8 yi_mcard_slot_info;


extern u8 yi_mcard_slot_info;


extern u8 yi_mcard_slot_info;


extern u8 yi_mcard_slot_info;


extern u8 yi_mcard_slot_info;


extern "C" u32 func_00237238(...);
extern u8 yi_sequence_vtable;


extern "C" u32 func_00237238(...);
extern u8 yi_sequence_vtable;


extern "C" u32 YI__SEQUENCE__ChangeNumber(...);

void YI__SEQUENCE__SetNumber(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00239bf8: definition moved into src/anon/unit_00239988.cpp

extern "C" u32 yi_image_freeze_entry_ptr(...);


extern "C" u32 func_0023f070(...);


extern "C" u32 Tz__LayFile__Init(...);
extern u8 tz_lay_file_vtable;


extern "C" u32 Tz__LayFile__Init(...);
extern u8 tz_lay_file_vtable;


extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_0023f908(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023f908: definition moved into src/anon/unit_0023f5b8.cpp

extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_0023f948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023f948: definition moved into src/anon/unit_0023f5b8.cpp

extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_0023f988(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023f988: definition moved into src/anon/unit_0023f5b8.cpp

extern "C" u32 bar_find_nth(...);  // entry_array_find_nth

u32 func_0023f9c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023f9c8: definition moved into src/anon/unit_0023f5b8.cpp

extern "C" u32 func_00170518(...);


extern "C" u32 func_00181500(...);


extern "C" u32 func_00106450(...);

void Tz__McSys__dtor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00242048: definition moved into src/anon/unit_00241fd0.cpp

extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);
extern "C" u32 Tz__Munny__isEnough(...);


extern "C" u32 func_002ba2e8(...);


extern "C" u32 SOUND__popState10(...);
extern "C" u32 func_002bd6d0(...);
extern "C" u32 func_002ef7b8(...);


extern "C" u32 func_002ba8e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 func_001058e8(...);


extern "C" u32 submenu_get_current_id(...);


extern u8 heco_pos_table0;
extern u8 heco_pos_table1;

u32 heco_get_pos_table(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00246868: definition moved into src/anon/unit_00242478.cpp

extern "C" u32 func_00246840(...);
extern u8 cmdata_entries;


extern u8 cmdata_buffer;


extern u8 cm_top_cur_pos;


extern "C" u32 cmtop_any_sub_obj_exists(...);
extern "C" u32 cmtop_any_list_obj_exists(...);

u32 cmtop_any_obj_exists(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00257780: definition moved into src/anon/unit_00254020.cpp

extern "C" u32 func_001058e8(...);


extern "C" u32 func_00192c90(...);


extern "C" u32 itempicdraw_reset_state(...);


extern "C" u32 func_00257770(...);

u32 is_state_0x129_or_0x132(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00262f18: definition moved into src/anon/unit_0025f6b8.cpp

extern "C" u32 func_00257770(...);


extern "C" u32 func_00106420(...);

void Tz__CmStat__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002643d0: definition moved into src/anon/unit_002640a8.cpp

extern "C" u32 func_001a3168(...);


extern "C" u32 func_00106420(...);

void Tz__CmCustom__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0026eda8: definition moved into src/anon/unit_0026c450.cpp

extern u8 jiminy_cur_pos;


extern "C" u32 func_002766b0(...);


extern "C" u32 func_00106420(...);

void Tz__CmAbility__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00277070: definition moved into src/anon/unit_002748a0.cpp

extern "C" u32 func_00106450(...);

void Tz__CmConfig__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0027c508: definition moved into src/anon/unit_0027a6d8.cpp

extern "C" u32 func_001058e8(...);


extern "C" u32 func_00287bd0(...);


extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 Tz__MenuObj__DestroyObj(...);
extern "C" u32 func_00287dc0(...);

u32 jiminy_destroy_menu_obj(u32 a0);  // 0x002763c8: definition moved into src/anon/unit_002748a0.cpp

extern "C" u32 func_0023fa08(...);
extern "C" u32 func_002537c8(...);
extern u8 lead_data_layfile;

u32 duplicate_unplaced_00276410(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r4 = (u32)((s32)0u + (3));
    r2 = ((u32(*)(u32,u32))func_002537c8)(r4, r5);
    r4 = (u32)&lead_data_layfile;
    r5 = r2;
    return ((u32(*)(u32,u32))func_0023fa08)(r4, r5);
}

extern "C" u32 func_00276608(...);
extern "C" u32 func_00276620(...);

u32 duplicate_unplaced_00276638(u32 a0) {
    u32 r4 = a0, r2, r16, r17;
    r17 = r4;
    r2 = ((u32(*)(u32))func_00276608)(r4);
    r4 = r17;
    r16 = r2;
    r2 = ((u32(*)(u32))func_00276620)(r4);
    r16 = (u32)(r16 + r2);
    r2 = r16;
    return r2;
}

extern "C" u32 YS__MESSAGE__Get(...);
extern "C" u32 Tz__Jiminy__CreateHelp(...);

u32 duplicate_unplaced_00276c50(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r2 = 0u;
    r16 = (u32)(r5 & 0x00ffu);
    if ((s32)r4 >= 0) {
        r2 = ((u32(*)(u32,u32))YS__MESSAGE__Get)(r4, r5);
    }
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32))Tz__Jiminy__CreateHelp)(r4, r5);
}

extern "C" u32 func_00139510(...);
extern "C" u32 Tz__Jiminy__isExistHelp(...);

void Tz__Jiminy__LeaveHelp(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00276e28: definition moved into src/anon/unit_002748a0.cpp

extern "C" u32 func_00139510(...);
extern "C" u32 dk_obj2d_is_registered(...);

void Tz__Jiminy__LeaveCover(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00276f60: definition moved into src/anon/unit_002748a0.cpp

extern "C" u32 func_00257770(...);
extern "C" u32 func_0028dac8(...);

u32 duplicate_unplaced_0027b4e8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r2 = ((u32(*)())func_00257770)();
    r15 = (u32)(0u | 0xb350u);
    r5 = (u32)((s32)0u + (274));
    r4 = (u32)(r2 + r15);
    return ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
}

extern "C" u32 Tz__CmConfig__FadeOutAll(...);
extern "C" u32 func_00287bc0(...);

u32 cmconfig_fade_out_in_mode36(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0027c540: definition moved into src/anon/unit_0027a6d8.cpp

extern "C" u32 cmconfig_leave_list(...);
extern "C" u32 func_00287bc0(...);

extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 Tz__CmConfig__UpdateList(...);
extern "C" u32 cmconfig_update_help_mess(...);
extern "C" u32 Tz__CmConfig__UpdateActive(...);
extern "C" u32 cmconfig_update_enable_button(...);
extern "C" u32 func_0028b040(...);

u32 duplicate_unplaced_0027d598(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))Tz__CmConfig__UpdateList)(r4);
    r2 = ((u32(*)())cmconfig_update_help_mess)();
    r2 = ((u32(*)())Tz__CmConfig__UpdateActive)();
    r4 = r16;
    r2 = ((u32(*)(u32))func_0028b040)(r4);
    r4 = r2;
    return ((u32(*)(u32))cmconfig_update_enable_button)(r4);
}

extern "C" u32 func_00287db0(...);
extern "C" u32 func_0028dac8(...);

u32 func_0027dbd8(u32 a0, u32 a1);  // 0x0027dbd8: definition moved into src/anon/unit_0027d2e8.cpp

extern "C" u32 func_002800d0(...) asm("_ZN2Tz9GumiPause12UpdateAdviceEv");
extern "C" u32 Tz__GumiPause__CreateAdvice(...);
extern "C" u32 func_00287cc0(...);

u32 duplicate_unplaced_0027f9b0(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())Tz__GumiPause__CreateAdvice)();
    r2 = ((u32(*)())func_002800d0)();
    r4 = 0u;
    return ((u32(*)(u32))func_00287cc0)(r4);
}

extern "C" u32 func_0028dac8(...);

u32 duplicate_unplaced_00280240(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = (u32)((s32)0u + (9));
    r16 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r5 = (u32)((s32)0u + (12));
    r4 = (u32)((s32)r4 + (460));
    r2 = ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r5 = (u32)((s32)0u + (3));
    r4 = (u32)((s32)r4 + (896));
    return ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
}

extern "C" u32 func_0028da70(...);

u32 duplicate_unplaced_002803e0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = (u32)((s32)0u + (8));
    r16 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32,u32))func_0028da70)(r4, r5);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3484));
    r5 = (u32)((s32)0u + (11));
    r4 = (u32)((s32)r4 + (460));
    return ((u32(*)(u32,u32))func_0028da70)(r4, r5);
}

extern "C" u32 func_0023fa08(...);
extern "C" u32 func_002537c8(...);
extern u8 lead_data_layfile;

u32 duplicate_unplaced_002806c8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r4 = (u32)((s32)0u + (5));
    r2 = ((u32(*)(u32,u32))func_002537c8)(r4, r5);
    r4 = (u32)&lead_data_layfile;
    r5 = r2;
    return ((u32(*)(u32,u32))func_0023fa08)(r4, r5);
}

extern "C" u32 partyinfo_setup(...);
extern "C" u32 Tz__PartyInfo__dtor(...);

u32 duplicate_unplaced_002810c8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32))Tz__PartyInfo__dtor)(r4, r5);
    r4 = r16;
    r5 = r17;
    return ((u32(*)(u32,u32))partyinfo_setup)(r4, r5);
}

extern "C" u32 func_0016e920(...);
extern "C" u32 func_00281238(...);

u32 duplicate_unplaced_00281108(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_00281238)();
    r4 = r2;
    return ((u32(*)(u32))func_0016e920)(r4);
}

extern "C" u32 func_001a3570(...);
extern "C" u32 func_001a36e0(...);
extern "C" u32 Tz__PartyInfo__isIllegalWorld(...);

u32 party_member_has_item_stock(u32 a0);  // 0x00281340: definition moved into src/anon/unit_0027f2b0.cpp

extern "C" u32 func_00170320(...);
extern "C" u32 func_0023f900(...);
extern "C" u32 layfile_free_data(...);
extern "C" u32 func_00293d80(...);
extern "C" u32 func_00293eb0(...);
extern "C" u32 func_00293db8(...) asm("_ZN2Tz6JMData10CacheAllocEiPKc");

u32 func_00285460(u32 a0);  // 0x00285460: definition moved into src/anon/unit_002853b8.cpp

extern "C" u32 func_0023fa08(...);
extern "C" u32 func_002537c8(...);

u32 duplicate_unplaced_00288610(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32))func_002537c8)(r4, r5);
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-3276));
    r5 = r2;
    return ((u32(*)(u32,u32))func_0023fa08)(r4, r5);
}

extern "C" u32 select_free_tables(...);


extern "C" u32 Tz__SaveFile__Init(...);
extern u8 tz_save_file_vtable;

u32 duplicate_unplaced_0028b750(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))layfile_construct)(r4);
    r15 = (u32)&tz_save_file_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32))Tz__SaveFile__Init)(r4);
}

extern "C" u32 Tz__SaveFile__Init(...);
extern u8 tz_save_file_vtable;

u32 duplicate_unplaced_0028b788(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))layfile_construct)(r4);
    r15 = (u32)&tz_save_file_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32))Tz__SaveFile__Init)(r4);
}

extern "C" u32 Tz__LayFile__dtor_base(...);
extern "C" u32 Tz__SaveFile__free(...);
extern u8 tz_save_file_vtable;

u32 duplicate_unplaced_0028b7f8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_save_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    u32 (*fp_call4_0028b8a0)(u32) = (u32(*)(u32))Tz__SaveFile__free;
    r2 = fp_call4_0028b8a0(r4);
    r4 = r16;
    u32 (*fp_call4_0023f820)(u32) = (u32(*)(u32))Tz__LayFile__dtor_base;
    r2 = fp_call4_0023f820(r4);
    return r2;
}

extern "C" u32 func_00106420(...);
extern "C" u32 Tz__LayFile__dtor_base(...);
extern "C" u32 Tz__SaveFile__free(...);
extern u8 tz_save_file_vtable;

u32 duplicate_unplaced_0028b830(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_save_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Tz__SaveFile__free)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))Tz__LayFile__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00139510(...);
extern "C" u32 dk_obj2d_is_registered(...);

u32 duplicate_unplaced_0028c170(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))dk_obj2d_is_registered)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00139510)(r4);
}

extern "C" u32 func_00239700(...);
extern "C" u32 lightcur_init_fields(...);
extern u8 dk_sprite_vtable;
extern u8 tz_light_cur_vtable;

u32 duplicate_unplaced_0028d0f8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    ((u32*)(u32)r4)[3] = 0u;
    r15 = (u32)&dk_sprite_vtable;
    ((u32*)(u32)r4)[0] = r15;
    r16 = r4;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32))func_00239700)(r4);
    r15 = (u32)&tz_light_cur_vtable;
    r4 = r16;
    ((u32*)(u32)r16)[0] = r15;
    return ((u32(*)(u32))lightcur_init_fields)(r4);
}

extern "C" u32 func_00239700(...);
extern "C" u32 lightcur_init_fields(...);
extern u8 dk_sprite_vtable;
extern u8 tz_light_cur_vtable;

u32 duplicate_unplaced_0028d140(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    ((u32*)(u32)r4)[3] = 0u;
    r15 = (u32)&dk_sprite_vtable;
    ((u32*)(u32)r4)[0] = r15;
    r16 = r4;
    r4 = (u32)((s32)r4 + (24));
    r2 = ((u32(*)(u32))func_00239700)(r4);
    r15 = (u32)&tz_light_cur_vtable;
    r4 = r16;
    ((u32*)(u32)r16)[0] = r15;
    return ((u32(*)(u32))lightcur_init_fields)(r4);
}

extern "C" u32 func_00138d48(...);
extern "C" u32 func_001395f8(...);

u32 duplicate_unplaced_0028d708(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_00138d48)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_001395f8)(r4);
}

extern "C" u32 dk_obj2d_is_registered(...);


extern "C" u32 dk_obj2d_is_registered(...);


extern "C" u32 dk_obj2d_is_registered(...);


extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 func_00239d30(...);

u32 duplicate_unplaced_0028e6c0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16, r17;
    r16 = r5;
    r17 = r4;
    r2 = ((u32(*)(u32,u32))dk_obj2d_is_registered)(r4, r5);
    r15 = (u32)((s32)0u + (380));
    r4 = *(volatile u32*)((u32)r17 + (s32)(56));
    r16 = (u32)((s32)r16 * (s32)r15);
    r4 = (u32)(r4 + r16);
    r5 = *(volatile u32*)((u32)r4 + (s32)(276));
    r2 = ((u32(*)(u32,u32))func_00239d30)(r4, r5);
    r2 = (u32)(r2 & 0x00ffu);
    return r2;
}

extern "C" u32 dk_obj2d_is_registered(...);


extern "C" u32 dk_obj2d_is_registered(...);


extern "C" u32 dk_obj2d_is_registered(...);


extern "C" u32 dk_obj2d_is_registered(...);


extern "C" u32 YS__MESSAGE__Get(...);
extern "C" u32 func_0028fb68(...);

u32 duplicate_unplaced_0028fb28(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r2 = 0u;
    r16 = r4;
    r4 = r5;
    if ((s32)r5 >= 0) {
        r2 = ((u32(*)(u32,u32))YS__MESSAGE__Get)(r4, r5);
    }
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32))func_0028fb68)(r4, r5);
}

extern "C" u32 func_00106420(...);
extern "C" u32 Tz__MenuFile__free(...);
extern u8 tz_menu_file_vtable;

u32 duplicate_unplaced_00290870(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_menu_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Tz__MenuFile__free)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00170518(...);


u32 int_compare_lt2_eq1_gt0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 00292520: moved to src/anon/unit_00290f78.cpp

extern "C" u32 func_00292690(...) asm("_ZN2Tz8LoadData5ClearEi");


extern "C" u32 func_00290948(...);
extern "C" u32 func_002941a8(...) asm("_ZN2Tz6JmInfo11isWorldOpenEPKNS_15JmWorldDataInfoE");

extern "C" u32 func_00181500(...);


extern "C" u32 func_001d44d8(...);
extern "C" u32 func_001d4550(...);


extern "C" u32 func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
extern "C" u32 func_00287bc0(...);
extern "C" u32 Tz__JmWorldSel__LeaveAll(...);

u32 jmworldsel_leave_on_mode0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002945a8: definition moved into src/anon/unit_00292e60.cpp

extern "C" u32 Tz__JmWorldSel__GetId2Info(...);

u32 duplicate_unplaced_002954e0(u32 a0) {
    u32 r4 = a0, r2;
    u32 (*fp_call0_002953c8)() = (u32(*)())Tz__JmWorldSel__GetId2Info;
    r2 = fp_call0_002953c8();
    r4 = r2;
    u32 (*fp_call4_002941a8)(u32) = (u32(*)(u32))func_002941a8;
    r2 = fp_call4_002941a8(r4);
    return r2;
}

extern "C" u32 Tz__JmWorldSel__GetCur2Idx(...);

u32 duplicate_unplaced_002956c0(u32 a0) {
    u32 r4 = a0, r2, r16, r17;
    r17 = r4;
    r4 = 0u;
    u32 (*fp_call4_00294000)(u32) = (u32(*)(u32))func_00294000;
    r2 = fp_call4_00294000(r4);
    r4 = r17;
    r16 = (u32)((s32)r2 + (16));
    u32 (*fp_call4_00295158)(u32) = (u32(*)(u32))Tz__JmWorldSel__GetCur2Idx;
    r2 = fp_call4_00295158(r4);
    r2 = (u32)(r2 << 4);
    r16 = (u32)(r16 + r2);
    r4 = r16;
    u32 (*fp_call4_002941a8)(u32) = (u32(*)(u32))func_002941a8;
    r2 = fp_call4_002941a8(r4);
    return r2;
}

extern "C" u32 func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
extern "C" u32 func_00287bc0(...);
extern "C" u32 Tz__JmReport__LeaveAll(...);

u32 jmreport_leave_on_mode1_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00295868: definition moved into src/anon/unit_00292e60.cpp

extern "C" u32 func_00103570(...);
extern "C" u32 func_001063c0(...);

u32 duplicate_unplaced_00296fa0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r2 = ((u32(*)())func_00103570)();
    r5 = r2;
    r4 = (u32)((s32)0u + (520));
    r2 = ((u32(*)(u32,u32))func_001063c0)(r4, r5);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(-2668)) = r2;
    return r2;
}

extern "C" u32 func_00106420(...);

void Tz__JmStory__Exit(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00296fd0: definition moved into src/anon/unit_00295d28.cpp



extern "C" u32 func_002766d0(...);
extern "C" u32 func_0028dac8(...);

u32 duplicate_unplaced_00299238(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (17304));
    r5 = (u32)((s32)0u + (3));
    return ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
}

extern "C" u32 func_00276c50(...);
extern "C" u32 func_00287bc0(...);

u32 duplicate_unplaced_00299260(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r2 = (u32)(r2 ^ 0x0004u);
    r15 = (u32)((s32)0u + (18649));
    r4 = (u32)((s32)0u + (18648));
    r5 = 0u;
    if (r2 != 0u) r4 = r15;
    return ((u32(*)(u32,u32))func_00276c50)(r4, r5);
}

extern "C" u32 func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
extern "C" u32 func_00287bc0(...);
extern "C" u32 jmcollection_file_free(...);

u32 Tz__JmCollection__LeaveAll(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002995a8: definition moved into src/anon/unit_002982f0.cpp



extern "C" u32 func_002766d0(...);
extern "C" u32 func_0028dac8(...);

u32 duplicate_unplaced_0029df98(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (17304));
    r5 = (u32)((s32)0u + (3));
    return ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
}

extern "C" u32 func_002766d0(...);
extern "C" u32 func_0028dac8(...);

u32 duplicate_unplaced_0029e050(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (18528));
    r5 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
}

extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 func_002766d0(...);

u32 duplicate_unplaced_0029e0d0(u32 a0) {
    u32 r4 = a0, r2;
    u32 (*fp_call0_002766d0)() = (u32(*)())func_002766d0;
    r2 = fp_call0_002766d0();
    r4 = (u32)((s32)r2 + (18528));
    u32 (*fp_call4_00139d78)(u32) = (u32(*)(u32))dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4);
    return r2;
}

extern "C" u32 func_002766d0(...);
extern "C" u32 func_0028da70(...);

u32 duplicate_unplaced_0029e148(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_002766d0)();
    r4 = (u32)((s32)r2 + (18528));
    r5 = (u32)((s32)0u + (5));
    return ((u32(*)(u32,u32))func_0028da70)(r4, r5);
}

extern "C" u32 func_002766d0(...);
extern "C" u32 func_0028dac8(...);

u32 duplicate_unplaced_0029e258(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))func_002766d0)(r4, r5);
    r16 = (u32)((s32)r16 + (1));
    r15 = (u32)((s32)0u + (408));
    r16 = (u32)((s32)r16 * (s32)r15);
    r5 = (u32)((s32)0u + (9));
    r4 = (u32)(r2 + r16);
    r4 = (u32)((s32)r4 + (17304));
    return ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
}

extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 func_002766d0(...);

u32 duplicate_unplaced_0029e2f8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    u32 (*fp_call4_002766d0)(u32) = (u32(*)(u32))func_002766d0;
    r2 = fp_call4_002766d0(r4);
    r16 = (u32)((s32)r16 + (1));
    r15 = (u32)((s32)0u + (408));
    r16 = (u32)((s32)r16 * (s32)r15);
    r4 = (u32)(r2 + r16);
    r4 = (u32)((s32)r4 + (17304));
    u32 (*fp_call4_00139d78)(u32) = (u32(*)(u32))dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4);
    return r2;
}

extern "C" u32 func_002766d0(...);
extern "C" u32 func_0028da70(...);

u32 duplicate_unplaced_0029e3a0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))func_002766d0)(r4, r5);
    r16 = (u32)((s32)r16 + (1));
    r15 = (u32)((s32)0u + (408));
    r16 = (u32)((s32)r16 * (s32)r15);
    r5 = (u32)((s32)0u + (8));
    r4 = (u32)(r2 + r16);
    r4 = (u32)((s32)r4 + (17304));
    return ((u32(*)(u32,u32))func_0028da70)(r4, r5);
}

extern "C" u32 func_00276c50(...);
extern "C" u32 func_00287bc0(...);

u32 duplicate_unplaced_002a03a0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r2 = (u32)(r2 ^ 0x0018u);
    r15 = (u32)((s32)0u + (18669));
    r4 = (u32)((s32)0u + (18668));
    r5 = 0u;
    if (r2 != 0u) r4 = r15;
    return ((u32(*)(u32,u32))func_00276c50)(r4, r5);
}

extern "C" u32 func_00139510(...);
extern "C" u32 dk_obj2d_is_registered(...);


extern "C" u32 func_00294000(...) asm("_ZN2Tz6JmInfo7GetDataEi");
extern "C" u32 YS__JIGSAW__is_get(...);


extern "C" u32 func_00276c50(...);
extern "C" u32 func_00287bc0(...);

u32 duplicate_unplaced_002a65a0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r2 = ((u32(*)())func_00287bc0)();
    r2 = (u32)(r2 ^ 0x0025u);
    r15 = (u32)((s32)0u + (19200));
    r4 = (u32)((s32)0u + (18680));
    r5 = 0u;
    if (r2 != 0u) r4 = r15;
    return ((u32(*)(u32,u32))func_00276c50)(r4, r5);
}

extern "C" u32 func_001058e8(...);


u32 jmpuzzle_nth_flagged_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002b2338: definition moved into src/anon/unit_002b1db8.cpp

extern "C" u32 Tz__JmNewInfo__SetPuzzlePieceFlg(...);
extern "C" u32 Tz__JmPuzzle__GetImageInfo(...);  // list_entry_by_index_checked

u32 duplicate_unplaced_002b3420(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())Tz__JmPuzzle__GetImageInfo)();
    r4 = (u32)(*(u8*)((u32)r2 + (s32)(2)));
    return ((u32(*)(u32))Tz__JmNewInfo__SetPuzzlePieceFlg)(r4);
}

extern u8 jm_puzzle_grid_layout_table;


extern "C" u32 cmsl_any_obj_exists(...);
extern "C" u32 Tz__CmSLBase__SetListMess(...);

u32 func_002b5a20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002b5a20: definition moved into src/anon/unit_002b3ac8.cpp


extern u8 D_00374d30;


extern "C" u32 ssl_cmd50(...);
extern "C" u32 se_bank_reset_slots_2_3(...);
extern "C" u32 SOUND__worldInit(...);
extern "C" u32 func_002ba390(...);
extern "C" u32 SE_BANK__setFieldMode(...);
extern "C" u32 SE_BANK__clearField(...);
extern u8 se_bank_table;

u32 duplicate_unplaced_002b9e80(u32 a0) {
    u32 r4 = a0, r2, r16;
    r4 = 0u;
    r16 = (u32)&se_bank_table;
    r2 = ((u32(*)(u32))ssl_cmd50)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))SE_BANK__setFieldMode)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))SE_BANK__clearField)(r4);
    r2 = ((u32(*)())se_bank_reset_slots_2_3)();
    r2 = ((u32(*)())func_002ba390)();
    return ((u32(*)())SOUND__worldInit)();
}

extern "C" u32 transfer_is_busy(...);


extern "C" u32 func_002ba2e8(...);


extern "C" u32 ssl_cmd10(...);
extern u8 sound_state_stack;


extern "C" u32 se3d_node_init_se(...);
extern "C" u32 SOUND__allocSe(...);

u32 SOUND__createSe(u32 a0, u32 a1);  // 0x002bc1e8: definition moved into src/anon/unit_002bb8b0.cpp

extern "C" u32 se3d_node_init_event_se(...);
extern "C" u32 SOUND__allocSe(...);

u32 func_002bc238(u32 a0, u32 a1);  // 0x002bc238: definition moved into src/anon/unit_002bb8b0.cpp

extern "C" u32 se3d_find_node(...);

u32 SOUND__setVolume0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002bc3f0: definition moved into src/anon/unit_002bb8b0.cpp

extern "C" u32 se3d_node_is_playing(...);
extern "C" u32 se3d_find_node(...);

u32 SOUND__isPlaySe(u32 a0);  // 0x002bc420: definition moved into src/anon/unit_002bb8b0.cpp

extern "C" u32 se3d_set_distance_scale(...);


extern "C" u32 func_002b6ab8(...);
extern "C" u32 ssl_clear_bank(...);

u32 duplicate_unplaced_002bd188(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r4 = (u32)((s32)0u + (2));
    r16 = r5;
    r2 = ((u32(*)(u32,u32))ssl_clear_bank)(r4, r5);
    r5 = r16;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32))ssl_clear_bank)(r4, r5);
    return ((u32(*)())func_002b6ab8)();
}

extern "C" u32 sound_get_bgm_wave_filename(...);


extern "C" u32 func_00105110(...);
extern "C" u32 worldmap__Libretto__dtor(...);

void func_002be3c8(u32 a0);  // 0x002be3c8: definition moved into src/anon/unit_002be020.cpp

extern "C" u32 set_table_word(...);  // set_table_word
extern "C" u32 func_002c23d8(...);
extern "C" u32 YS__LANDING__ReadRequest(...);


extern "C" u32 table_entry_ptr_b(...);  // table_entry_ptr_b
extern "C" u32 worldmap__Symbol__setState(...);

u32 duplicate_unplaced_002bf618(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(2808));
    r4 = (u32)(*(u8*)((u32)r15 + (s32)(4)));
    r2 = ((u32(*)(u32,u32))table_entry_ptr_b)(r4, r5);
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32))worldmap__Symbol__setState)(r4, r5);
}

extern "C" u32 func_00105110(...);
extern u8 worldmap_camera_vtable;


extern "C" u32 func_002c6218(...);
extern "C" u32 worldmap__CameraManager__remove(...);

u32 duplicate_unplaced_002c0700(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_002c6218)();
    r4 = r2;
    r5 = (u32)((s32)0u + (1));
    return ((u32(*)(u32,u32))worldmap__CameraManager__remove)(r4, r5);
}

extern "C" u32 func_002c14a8(...);

void func_002c17a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = (u32)(0x0036u << 16);
    r15 = *(volatile u32*)((u32)r16 + (s32)(6800));
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002c14a8)(r4, r5, r6, r7, r8, r9, r10, r11);
        *(volatile u32*)((u32)r16 + (s32)(6800)) = 0u;
    }
}

extern "C" u32 func_0016bd60(...);


extern "C" u32 func_0016c008(...);


extern "C" u32 func_00103748(...);
extern "C" u32 func_00170c00(...);
extern "C" u32 func_00274f50(...);
extern "C" u32 func_00288b78(...);
extern "C" u32 func_0028c4f8(...);
extern "C" u32 func_0028ca78(...);

u32 func_002c2458(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = (u32)(0x0036u << 16);
    r2 = ((u32(*)())func_00274f50)();
    r2 = ((u32(*)())func_0028ca78)();
    r2 = ((u32(*)())func_0028c4f8)();
    r2 = ((u32(*)())func_00288b78)();
    r2 = ((u32(*)())func_00103748)();
    r4 = *(volatile u32*)((u32)r16 + (s32)(7176));
    r2 = ((u32(*)(u32))func_00170c00)(r4);
    *(volatile u32*)((u32)r16 + (s32)(7176)) = 0u;
    return r2;
}

extern "C" u32 dk__WM_OBJ__WM_OBJ_base(...);
extern u8 dk_wm_exit_vtable;


extern "C" u32 YS__STDOBJ__STDOBJ_base(...);
extern u8 dk_wm_obj_vtable;


extern "C" u32 YS__STDOBJ___OVR__destroy(...);
extern "C" u32 func_001dc920(...);

u32 dk__WM_OBJ___OVR__destroy(u32 a0);  // 0x002c56d0: definition moved into src/anon/unit_002c53c8.cpp

extern "C" u32 func_0016bd60(...);
extern "C" u32 func_001780d8(...);
extern "C" u32 worldmap__ObjCamera__create(...);

u32 duplicate_unplaced_002c58c8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))func_001780d8)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (47));
    r2 = ((u32(*)(u32,u32))func_0016bd60)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(2872));
    r4 = r16;
    return ((u32(*)(u32,u32))worldmap__ObjCamera__create)(r4, r5);
}

extern "C" u32 func_001b9c28(...);


extern "C" u32 func_001b9c58(...);


extern "C" u32 func_002c8550(...);

void func_002c8648(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = (u32)(0x0036u << 16);
    r15 = *(volatile u32*)((u32)r16 + (s32)(7640));
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002c8550)(r4, r5, r6, r7, r8, r9, r10, r11);
        *(volatile u32*)((u32)r16 + (s32)(7640)) = 0u;
    }
}

extern u8 D_003757e0;


void func_002ca0a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = (u32)(0x0036u << 16);
    r15 = *(volatile u32*)((u32)r16 + (s32)(7680));
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_002c9ed8)(r4, r5, r6, r7, r8, r9, r10, r11);
        *(volatile u32*)((u32)r16 + (s32)(7680)) = 0u;
    }
}

extern "C" u32 func_00105110(...);
extern u8 worldmap_camera_vtable;


extern "C" u32 func_002c6218(...);
extern "C" u32 worldmap__CameraManager__remove(...);

u32 duplicate_unplaced_002cb160(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_002c6218)();
    r4 = r2;
    r5 = (u32)((s32)0u + (2));
    return ((u32(*)(u32,u32))worldmap__CameraManager__remove)(r4, r5);
}

extern "C" u32 func_00105110(...);
extern "C" u32 Ti__MGObj__release_work(...);
extern u8 ti_mini_game_vtable;

u32 duplicate_unplaced_002ceaa8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mini_game_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGObj__release_work)(r4);
    r15 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r15 + (s32)(8032)) = 0u;
    r4 = r16;
    *(volatile u8*)((u32)r16 + (s32)(88)) = (u8)0u;
    return ((u32(*)(u32))func_00105110)(r4);
}

u32 func_002ceb08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 002ceb08: moved to src/taito/minigame_base.cpp (linked unit)

extern "C" u32 func_002cec08(...);

u32 func_002cec20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 002cec20: moved to src/taito/minigame_base.cpp (linked unit)

extern "C" u32 func_002cec08(...);


extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_002cff98(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    u32 (*fp_call4_0019f9a8)(u32) = (u32(*)(u32))YS__OBJ_ATTACK__clear;
    r2 = fp_call4_0019f9a8(r4);
    r4 = (u32)((s32)r16 + (2640));
    u32 (*fp_call4_001c0248)(u32) = (u32(*)(u32))YS__ATTACK_CHECK__dtor;
    r2 = fp_call4_001c0248(r4);
    r4 = r16;
    u32 (*fp_call4_00319fb0)(u32) = (u32(*)(u32))big_obj_dtor;
    r2 = fp_call4_00319fb0(r4);
    return r2;
}

extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_002cffe0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    u32 (*fp_call4_0019f9a8)(u32) = (u32(*)(u32))YS__OBJ_ATTACK__clear;
    r2 = fp_call4_0019f9a8(r4);
    r4 = (u32)((s32)r16 + (2640));
    u32 (*fp_call4_001c0248)(u32) = (u32(*)(u32))YS__ATTACK_CHECK__dtor;
    r2 = fp_call4_001c0248(r4);
    r4 = r16;
    u32 (*fp_call4_00319fb0)(u32) = (u32(*)(u32))big_obj_dtor;
    r2 = fp_call4_00319fb0(r4);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_002d0028(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 YS__BTLOBJ___OVR_leave_req(...);
extern "C" u32 func_001dc818(...);

u32 Ti__MGObj___OVR_leave_req(u32 a0);  // 0x002d0d48: definition moved into src/anon/unit_002cf260.cpp

extern "C" u32 Ti__MiniGame__dtor_base(...);
extern u8 ti_mg_oarashi_vtable;


extern "C" u32 Ti__MiniGame__dtor_base(...);
extern u8 ti_mg_oarashi_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 Ti__MiniGame__dtor_base(...);
extern u8 ti_mg_oarashi_vtable;

u32 duplicate_unplaced_002d1840(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MiniGame__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 Ti__MGOarashi__set_flag88(...);


extern u8 ti_mg_oarashi_gim_obj_vtable;


extern u8 ti_mg_oarashi_gim_obj_vtable;


extern "C" u32 func_00105110(...);
extern u8 ti_mg_oarashi_gim_obj_vtable;

u32 duplicate_unplaced_002d2a58(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 to_2e7458(...);  // to_2e7458
extern u8 ti_mg_oarashi_piglet_vtable;

u32 duplicate_unplaced_002d47a8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_piglet_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (3208));
    u32 (*fp_call4_002e7328)(u32) = (u32(*)(u32))to_2e7458;
    r2 = fp_call4_002e7328(r4);
    r4 = r16;
    u32 (*fp_call4_002d2a08)(u32) = (u32(*)(u32))Ti__MGOarashiGimObj__dtor_2;
    r2 = fp_call4_002d2a08(r4);
    return r2;
}

extern "C" u32 to_2e7458(...);  // to_2e7458
extern u8 ti_mg_oarashi_piglet_vtable;

u32 duplicate_unplaced_002d47e8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_piglet_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (3208));
    u32 (*fp_call4_002e7328)(u32) = (u32(*)(u32))to_2e7458;
    r2 = fp_call4_002e7328(r4);
    r4 = r16;
    u32 (*fp_call4_002d2a08)(u32) = (u32(*)(u32))Ti__MGOarashiGimObj__dtor_2;
    r2 = fp_call4_002d2a08(r4);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 to_2e7458(...);  // to_2e7458
extern u8 ti_mg_oarashi_piglet_vtable;

u32 duplicate_unplaced_002d4828(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_piglet_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (3208));
    r2 = ((u32(*)(u32))to_2e7458)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))Ti__MGOarashiGimObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_001c0cd8(...);

u32 func_002d5c98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002d5c98: definition moved into src/anon/unit_002d4548.cpp

extern "C" u32 to_2e7458(...);  // to_2e7458
extern u8 ti_mg_oarashi_po_vtable;

u32 duplicate_unplaced_002d5dd0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2872));
    u32 (*fp_call4_002e7328)(u32) = (u32(*)(u32))to_2e7458;
    r2 = fp_call4_002e7328(r4);
    r4 = r16;
    u32 (*fp_call4_002cff98)(u32) = (u32(*)(u32))Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 to_2e7458(...);  // to_2e7458
extern u8 ti_mg_oarashi_po_vtable;

u32 duplicate_unplaced_002d5e10(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2872));
    r2 = ((u32(*)(u32))to_2e7458)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 obj_init_field1416_bit800(...);  // obj_init_field1416_bit800
extern u8 ti_mg_oarashi_balloon_vtable;


extern "C" u32 obj_init_field1416_bit800(...);  // obj_init_field1416_bit800
extern u8 ti_mg_oarashi_balloon_vtable;


extern u8 ti_mg_oarashi_balloon_vtable;


extern u8 ti_mg_oarashi_balloon_vtable;


extern "C" u32 func_00105110(...);
extern u8 ti_mg_oarashi_balloon_vtable;

u32 duplicate_unplaced_002d6af0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_balloon_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 ti_mg_hachimitsu_gim_obj_vtable;


extern "C" u32 func_00105110(...);
extern u8 ti_mg_hachimitsu_gim_obj_vtable;

u32 duplicate_unplaced_002dab30(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 ti_mg_hachimitsu_gopher_vtable;


extern u8 ti_mg_hachimitsu_gopher_vtable;


extern "C" u32 func_00105110(...);
extern u8 ti_mg_hachimitsu_gopher_vtable;

u32 duplicate_unplaced_002dad40(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_gopher_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 obj_init_field1416_bit800(...);  // obj_init_field1416_bit800
extern u8 ti_mg_hachimitsu_yukidama_vtable;


extern "C" u32 obj_init_field1416_bit800(...);  // obj_init_field1416_bit800
extern u8 ti_mg_hachimitsu_yukidama_vtable;


extern u8 ti_mg_hachimitsu_yukidama_vtable;


extern u8 ti_mg_hachimitsu_yukidama_vtable;


extern "C" u32 func_00105110(...);
extern u8 ti_mg_hachimitsu_yukidama_vtable;

u32 duplicate_unplaced_002db580(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_yukidama_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(...);
extern u8 ti_mg_hachimitsu_pod_vtable;


extern "C" u32 Ti__MGHachimitsuYukidama__MGHachimitsuYukidama(...);
extern u8 ti_mg_hachimitsu_pod_vtable;


extern u8 ti_mg_hachimitsu_pod_vtable;


extern u8 ti_mg_hachimitsu_pod_vtable;


extern "C" u32 func_00105110(...);
extern u8 ti_mg_hachimitsu_pod_vtable;

u32 duplicate_unplaced_002db730(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_pod_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGHachimitsuYukidama__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 YS__OBJ___OVR_exec(...);  // to_16a950
extern "C" u32 Ti__MGHachimitsuPod__set_run_effect(...);

u32 duplicate_unplaced_002db7d0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__OBJ___OVR_exec)(r4, r5);
    r15 = (u32)(*(u8*)((u32)r16 + (s32)(568)));
    r4 = r16;
    r5 = (u32)((s32)0u + (-1));
    r15 = (u32)(r15 & 0x0001u);
    if (r15 != 0u) r5 = 0u;
    return ((u32(*)(u32,u32))Ti__MGHachimitsuPod__set_run_effect)(r4, r5);
}

extern "C" u32 to_2e7458(...);  // to_2e7458
extern u8 ti_mg_hachimitsu_po_vtable;

u32 duplicate_unplaced_002db8a8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2976));
    u32 (*fp_call4_002e7328)(u32) = (u32(*)(u32))to_2e7458;
    r2 = fp_call4_002e7328(r4);
    r4 = r16;
    u32 (*fp_call4_002cff98)(u32) = (u32(*)(u32))Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4);
    return r2;
}

extern "C" u32 to_2e7458(...);  // to_2e7458
extern u8 ti_mg_hachimitsu_po_vtable;

u32 duplicate_unplaced_002db8e8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2976));
    u32 (*fp_call4_002e7328)(u32) = (u32(*)(u32))to_2e7458;
    r2 = fp_call4_002e7328(r4);
    r4 = r16;
    u32 (*fp_call4_002cff98)(u32) = (u32(*)(u32))Ti__MGObj__dtor_2;
    r2 = fp_call4_002cff98(r4);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 to_2e7458(...);  // to_2e7458
extern u8 ti_mg_hachimitsu_po_vtable;

u32 duplicate_unplaced_002db928(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_hachimitsu_po_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2976));
    r2 = ((u32(*)(u32))to_2e7458)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 Ti__MiniGame__dtor_base(...);
extern "C" u32 in_even_range(...);  // in_even_range
extern u8 ti_mg_jump_vtable;

u32 duplicate_unplaced_002dc708(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (256));
    u32 (*fp_call4_002e4a90)(u32) = (u32(*)(u32))in_even_range;
    r2 = fp_call4_002e4a90(r4);
    r4 = r16;
    u32 (*fp_call4_002cea28)(u32) = (u32(*)(u32))Ti__MiniGame__dtor_base;
    r2 = fp_call4_002cea28(r4);
    return r2;
}

extern "C" u32 Ti__MiniGame__dtor_base(...);
extern "C" u32 in_even_range(...);  // in_even_range
extern u8 ti_mg_jump_vtable;

u32 duplicate_unplaced_002dc748(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (256));
    u32 (*fp_call4_002e4a90)(u32) = (u32(*)(u32))in_even_range;
    r2 = fp_call4_002e4a90(r4);
    r4 = r16;
    u32 (*fp_call4_002cea28)(u32) = (u32(*)(u32))Ti__MiniGame__dtor_base;
    r2 = fp_call4_002cea28(r4);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 Ti__MiniGame__dtor_base(...);
extern "C" u32 in_even_range(...);  // in_even_range
extern u8 ti_mg_jump_vtable;

u32 duplicate_unplaced_002dc788(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (256));
    r2 = ((u32(*)(u32))in_even_range)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))Ti__MiniGame__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 Ti__MGPlayer__MGPlayer_2(...);
extern u8 ti_mg_jump_player_vtable;


extern "C" u32 Ti__MGPlayer__MGPlayer_2(...);
extern u8 ti_mg_jump_player_vtable;


extern u8 ti_mg_jump_gim_obj_vtable;


extern "C" u32 func_00105110(...);
extern u8 ti_mg_jump_gim_obj_vtable;

u32 duplicate_unplaced_002ddb80(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_gim_obj_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_002d00a0(...);


u32 func_002de738(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002de738: definition moved into src/anon/unit_002de3c8.cpp

extern "C" u32 obj_init_field1416_bit800(...);  // obj_init_field1416_bit800
extern u8 ti_mg_jump_pooh_vtable;


extern "C" u32 obj_init_field1416_bit800(...);  // obj_init_field1416_bit800
extern u8 ti_mg_jump_pooh_vtable;


extern u8 ti_mg_jump_pooh_vtable;


extern u8 ti_mg_jump_pooh_vtable;


extern "C" u32 func_00105110(...);
extern u8 ti_mg_jump_pooh_vtable;

u32 duplicate_unplaced_002de810(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_pooh_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))Ti__MGObj__dtor_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 Ti__MGJump__get_cord(...);


extern "C" u32 func_001050d8(...);
extern "C" u32 Ti__MG_ALEscape__MG_ALEscape(...);

u32 duplicate_unplaced_002e0bb0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (240));
    r2 = ((u32(*)(u32,u32))func_001050d8)(r4, r5);
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32))Ti__MG_ALEscape__MG_ALEscape)(r4, r5);
}

extern "C" u32 Ti__MapPathOpt__get_course_info(...);  // list_walk_stride12

u32 func_002e0fe8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002e0fe8: definition moved into src/anon/unit_002de3c8.cpp

extern "C" u32 func_001050d8(...);
extern "C" u32 Ti__MG_EHSidecar__MG_EHSidecar(...);

u32 duplicate_unplaced_002e1f40(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (320));
    r2 = ((u32(*)(u32,u32))func_001050d8)(r4, r5);
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32))Ti__MG_EHSidecar__MG_EHSidecar)(r4, r5);
}

extern "C" u32 func_0018b1b8(...);


extern "C" u32 func_0018ac80(...);


extern "C" u32 YS__NPC__set_option_flag(...);


extern "C" u32 editsave_flag_ctor(...);
extern "C" u32 editsave_state_ctor_b(...);
extern "C" u32 Ts__EDITSAVE__init(...);

u32 duplicate_unplaced_002e7738(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))editsave_flag_ctor)(r4);
    r4 = (u32)((s32)r16 + (4));
    r2 = ((u32(*)(u32))editsave_state_ctor_b)(r4);
    r4 = r16;
    return ((u32(*)(u32))Ts__EDITSAVE__init)(r4);
}

extern "C" u32 editsave_flag_ctor(...);
extern "C" u32 editsave_state_ctor_b(...);
extern "C" u32 Ts__EDITSAVE__init(...);

u32 duplicate_unplaced_002e7768(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))editsave_flag_ctor)(r4);
    r4 = (u32)((s32)r16 + (4));
    r2 = ((u32(*)(u32))editsave_state_ctor_b)(r4);
    r4 = r16;
    return ((u32(*)(u32))Ts__EDITSAVE__init)(r4);
}

extern "C" u32 func_001058e8(...);


extern "C" u32 func_0016bd60(...);


extern "C" u32 func_0016bd60(...);


extern "C" u32 Ts__TARGET_SEARCHER__reset(...);


extern "C" u32 YS__OBJ__stop_end(...);


extern "C" u32 func_00190878(...);


extern "C" u32 kn__Friend__forceWarp(...);


extern "C" u32 kn__Friend__setWarpLevel(...);


extern "C" u32 func_00194648(...);


extern "C" u32 YS__OBJ__detach_camera(...);


extern "C" u32 func_0016bd60(...);


extern "C" u32 func_0016bd60(...);


extern "C" u32 func_0016bd60(...);



extern "C" u32 func_0016bd60(...);


extern "C" u32 Ts__FLARE__Free(...);


extern "C" u32 kn_friend_exchange_cf4(...);


extern "C" u32 kn__Friend__disableSystemWishDir(...);


extern "C" u32 func_0016bd60(...);


extern "C" u32 func_0016bd60(...);
extern "C" u32 YS__OBJ__prepare_jump_height(...);

u32 duplicate_unplaced_002eaaf0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__OBJ__prepare_jump_height)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (44));
    return ((u32(*)(u32,u32))func_0016bd60)(r4, r5);
}

extern "C" u32 func_0016bd60(...);
extern "C" u32 YS__OBJ__prepare_jump_height(...);

u32 duplicate_unplaced_002eb4b0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__OBJ__prepare_jump_height)(r4, r5);
    r15 = (u32)((s32)0u + (256));
    *(volatile u32*)((u32)r16 + (s32)(256)) = r15;
    r4 = r16;
    r5 = (u32)((s32)0u + (49));
    r15 = (u32)((s32)0u + (257));
    *(volatile u32*)((u32)r16 + (s32)(260)) = r15;
    return ((u32(*)(u32,u32))func_0016bd60)(r4, r5);
}

extern "C" u32 YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL(...);
extern "C" u32 menu__Widget__ctor(...);  // obj_ctor_3637e0
extern u8 menu_tutorial_widget_vtable;

u32 duplicate_unplaced_002ee5d8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16, r17;
    r16 = r4;
    r17 = r5;
    r2 = ((u32(*)(u32,u32))menu__Widget__ctor)(r4, r5);
    r15 = (u32)&menu_tutorial_widget_vtable;
    ((u32*)(u32)r16)[10] = r17;
    ((u32*)(u32)r16)[9] = 0u;
    ((u32*)(u32)r16)[0] = r15;
    r4 = (u32)((s32)r16 + (44));
    r5 = r17;
    return ((u32(*)(u32,u32))YS__WINDOW_TUTORIAL__WINDOW_TUTORIAL)(r4, r5);
}

extern "C" u32 PROC__start(...);
extern "C" u32 GAME_MODE__getCurrent(...);
extern "C" u32 func_001031b0(...);
extern "C" u32 menu__Mode__get(...);  // get_data_1e2c088

u32 duplicate_unplaced_002ee778(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))GAME_MODE__getCurrent)(r4);
    *(volatile u32*)((u32)r16 + (s32)(44)) = r2;
    r4 = r16;
    r2 = ((u32(*)(u32))PROC__start)(r4);
    r2 = ((u32(*)())menu__Mode__get)();
    r16 = r2;
    r2 = ((u32(*)())func_001031b0)();
    *(volatile u32*)((u32)r16 + (s32)(4)) = r2;
    return r2;
}

extern "C" u32 func_0014c9d8(...);
extern "C" u32 func_0014df88(...);
extern "C" u32 func_0014e0d8(...);

// 002ee7c0 menu::Mode::initialize: moved to src/menu/tutorial_widget.cpp

extern "C" u32 zero_global_byte(...);  // zero_global_byte

// 002ee808: moved to src/menu/tutorial_widget.cpp

extern "C" u32 menu__Motion__start(...);


extern "C" u32 SysDataKH2__MergeProgress(...);
extern "C" u32 SysDataKH2__Update(...);

u32 duplicate_unplaced_002efb60(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))SysDataKH2__Update)(r4);
    r4 = r16;
    return ((u32(*)(u32))SysDataKH2__MergeProgress)(r4);
}

extern "C" u32 func_0016bd60(...);
extern "C" u32 YS__OBJ__prepare_jump_height(...);

u32 duplicate_unplaced_002f05d8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__OBJ__prepare_jump_height)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (63));
    return ((u32(*)(u32,u32))func_0016bd60)(r4, r5);
}

extern "C" u32 func_0010c7e8(...);
extern "C" u32 kn__Stitch__set_screen_position(...);

u32 duplicate_unplaced_002f0708(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32))func_0010c7e8)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32))kn__Stitch__set_screen_position)(r4, r5);
}

extern "C" u32 func_0010c7e8(...);
extern "C" u32 kn__Genie__changeForm(...);

u32 duplicate_unplaced_002f08d8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32))func_0010c7e8)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32))kn__Genie__changeForm)(r4, r5);
}

extern "C" u32 func_0010c7e8(...);
extern "C" u32 kn__Stitch__shotEffect(...);

u32 duplicate_unplaced_002f09d8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32))func_0010c7e8)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32))kn__Stitch__shotEffect)(r4, r5);
}

extern "C" u32 func_0010c7e8(...);
extern "C" u32 entry64_set_bit30(...);

u32 duplicate_unplaced_002f0a68(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32))func_0010c7e8)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32))entry64_set_bit30)(r4, r5);
}

extern "C" u32 func_0010c7e8(...);
extern "C" u32 func_0011a408(...);

u32 duplicate_unplaced_002f0c58(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r16 = r4;
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32))func_0010c7e8)(r4);
    r4 = r2;
    r2 = ((u32(*)(u32))func_0011a408)(r4);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

extern "C" u32 func_0010c7e8(...);
extern "C" u32 kn__Stitch__move_request(...);

u32 duplicate_unplaced_002f0da8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32))func_0010c7e8)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32))kn__Stitch__move_request)(r4, r5);
}

extern "C" u32 func_0010c7e8(...);
extern "C" u32 kn__FriendPersonality__getActionParam(...);

u32 duplicate_unplaced_002f0e60(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r16 = r4;
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32))func_0010c7e8)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    r2 = ((u32(*)(u32,u32))kn__FriendPersonality__getActionParam)(r4, r5);
    *(volatile u32*)((u32)r16 + (s32)(0)) = r2;
    return r2;
}

extern "C" u32 func_0010eed8(...);


extern "C" u32 kn__Friend__startLeave(...);


extern "C" u32 kn__Friend__disableFollowEnemy(...);


extern "C" u32 kn__Friend__getEffectObserver(...);
extern "C" u32 kn__EffectObserver__addEntry(...);

u32 duplicate_unplaced_002f1130(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32))kn__Friend__getEffectObserver)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32))kn__EffectObserver__addEntry)(r4, r5);
}

extern "C" u32 Ts__TARGET_SEARCHER__set_check_hide_from_friend(...);


extern "C" u32 func_0010c7e8(...);
extern "C" u32 kn__ChickenLittle__set_shoot_target(...);

u32 duplicate_unplaced_002f1230(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r15 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = *(volatile u32*)((u32)r15 + (s32)(4));
    r2 = ((u32(*)(u32,u32))func_0010c7e8)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32))kn__ChickenLittle__set_shoot_target)(r4, r5);
}

extern "C" u32 func_00170950(...);

void func_002f1850(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002f1850: definition moved into src/anon/unit_002f17e0.cpp

extern "C" u32 func_001dc920(...);

void func_002f1990(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002f1990: definition moved into src/anon/unit_002f17e0.cpp

extern "C" u32 func_001dc840(...);

void YS__SINGLETON_EFFECT__loop_end_kill(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002f19c8: definition moved into src/anon/unit_002f17e0.cpp

extern "C" u32 func_001dc978(...);

void func_002f1a00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x002f1a00: definition moved into src/anon/unit_002f17e0.cpp

extern "C" u32 _localeconv_r(...);


extern "C" u32 _free_r(...);

u32 cleanup_glue(u32 a0, u32 a1);  // 0x00304b60: definition moved into src/newlib/libc/reent.c

extern "C" u32 loadfile_load_module(...);


extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_cast_vtable;


extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_cast_vtable;


extern "C" u32 func_00106420(...);
extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_cast_vtable;

u32 duplicate_unplaced_00315678(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&std_bad_cast_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    u32 (*fp_call4_003167f8)(u32) = (u32(*)(u32))std__exception__base_dtor;
    r2 = fp_call4_003167f8(r4);
    r4 = r16;
    u32 (*fp_call4_00106420)(u32) = (u32(*)(u32))func_00106420;
    r2 = fp_call4_00106420(r4);
    return r2;
}

extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_typeid_vtable;


extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_typeid_vtable;


extern "C" u32 func_00106420(...);
extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_typeid_vtable;

u32 duplicate_unplaced_00315700(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&std_bad_typeid_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    u32 (*fp_call4_003167f8)(u32) = (u32(*)(u32))std__exception__base_dtor;
    r2 = fp_call4_003167f8(r4);
    r4 = r16;
    u32 (*fp_call4_00106420)(u32) = (u32(*)(u32))func_00106420;
    r2 = fp_call4_00106420(r4);
    return r2;
}

extern "C" u32 std__type_info__base_dtor(...);  // set_vtbl_367878
extern u8 class_type_info_vtable;


extern "C" u32 std__type_info__base_dtor(...);  // set_vtbl_367878
extern u8 class_type_info_vtable;


extern "C" u32 func_00106420(...);
extern "C" u32 std__type_info__base_dtor(...);  // set_vtbl_367878
extern u8 class_type_info_vtable;

u32 duplicate_unplaced_003157b8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))std__type_info__base_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern u8 si_class_type_info_vtable;


extern "C" u32 func_00106420(...);
extern u8 si_class_type_info_vtable;

u32 duplicate_unplaced_00315840(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&si_class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))__class_type_info__base_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern u8 vmi_class_type_info_vtable;


extern "C" u32 func_00106420(...);
extern u8 vmi_class_type_info_vtable;

u32 duplicate_unplaced_003158c8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&vmi_class_type_info_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))__class_type_info__base_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00106420(...);
extern u8 std_exception_vtable;


extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_exception_vtable;


extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_exception_vtable;


extern "C" u32 func_00106420(...);
extern "C" u32 std__exception__base_dtor(...);  // set_vtbl_367910
extern u8 std_bad_exception_vtable;

u32 duplicate_unplaced_00316890(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&std_bad_exception_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    u32 (*fp_call4_003167f8)(u32) = (u32(*)(u32))std__exception__base_dtor;
    r2 = fp_call4_003167f8(r4);
    r4 = r16;
    u32 (*fp_call4_00106420)(u32) = (u32(*)(u32))func_00106420;
    r2 = fp_call4_00106420(r4);
    return r2;
}

extern "C" u32 eh_globals_gthread_key_create(...);
extern u8 D_003168d8;
extern u8 D_01e4c7a0;


extern "C" u32 YS__VOICE__dtor_base(...);
extern u8 ys_voice_iop_vtable;


extern "C" u32 YS__OBJ_ATTACK__combo_start(...);


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern "C" u32 dk__Obj2D__dtor_base(...);
extern u8 dk_sprite_vtable;

u32 duplicate_unplaced_0031a508(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    u32 (*fp_call4_00239870)(u32) = (u32(*)(u32))func_00239870;
    r2 = fp_call4_00239870(r4);
    r4 = r16;
    u32 (*fp_call4_0031a840)(u32) = (u32(*)(u32))dk__Obj2D__dtor_base;
    r2 = fp_call4_0031a840(r4);
    return r2;
}

extern "C" u32 func_002361d0(...);
extern u8 dk_sprite_image_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern "C" u32 set_vtbl_3486a8_b(...);  // set_vtbl_3486a8_b
extern u8 D_00349d90;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern "C" u32 dk__Sprite__draw(...);
extern "C" u32 dk__SpriteMessage__drawMessage(...);
extern "C" u32 gif_send_2qw(...);

u32 duplicate_unplaced_0031c068(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))dk__Sprite__draw)(r4);
    r4 = (u32)((s32)r16 + (448));
    r2 = ((u32(*)(u32))gif_send_2qw)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))dk__SpriteMessage__drawMessage)(r4);
    r16 = (u32)((s32)r16 + (480));
    r4 = r16;
    return ((u32(*)(u32))gif_send_2qw)(r4);
}

extern "C" u32 dk__Obj2D__dtor_base(...);
extern u8 dk_sprite_vtable;

u32 duplicate_unplaced_0031c8e8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&dk_sprite_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (24));
    u32 (*fp_call4_00239870)(u32) = (u32(*)(u32))func_00239870;
    r2 = fp_call4_00239870(r4);
    r4 = r16;
    u32 (*fp_call4_0031a840)(u32) = (u32(*)(u32))dk__Obj2D__dtor_base;
    r2 = fp_call4_0031a840(r4);
    return r2;
}

extern "C" u32 dk__Sprite__dtor_3(...);
extern u8 dk_sprite_message_vtable;


extern "C" u32 dk__Sprite__dtor_3(...);
extern u8 dk_sprite_message_vtable;


extern "C" u32 YI__IMAGE_FREEZE__dtor(...);  // set_vtbl_36eac8_then_call
extern "C" u32 YI__LAYOUT__dtor(...);  // set_vtbl_36eae8_then_call
extern u8 dk_obj2d_vtable;
extern u8 tz_layout_vtable;

u32 duplicate_unplaced_0031cd90(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32))YI__LAYOUT__dtor)(r4);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32))YI__IMAGE_FREEZE__dtor)(r4);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

extern "C" u32 YI__IMAGE_FREEZE__dtor(...);  // set_vtbl_36eac8_then_call
extern "C" u32 YI__LAYOUT__dtor(...);  // set_vtbl_36eae8_then_call
extern "C" u32 menu_free_if_set(...);
extern u8 dk_obj2d_vtable;
extern u8 tz_layout_vtable;

u32 duplicate_unplaced_0031cdd8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32))YI__LAYOUT__dtor)(r4);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32))YI__IMAGE_FREEZE__dtor)(r4);
    r15 = (u32)&dk_obj2d_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32))menu_free_if_set)(r4);
}

extern "C" u32 YI__IMAGE_FREEZE__dtor(...);  // set_vtbl_36eac8_then_call
extern "C" u32 YI__LAYOUT__dtor(...);  // set_vtbl_36eae8_then_call
extern "C" u32 menu_free_if_set(...);
extern u8 dk_obj2d_vtable;
extern u8 tz_layout_vtable;

u32 duplicate_unplaced_0031ce70(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32))YI__LAYOUT__dtor)(r4);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32))YI__IMAGE_FREEZE__dtor)(r4);
    r15 = (u32)&dk_obj2d_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32))menu_free_if_set)(r4);
}

extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern "C" u32 func_00106420(...);
extern u8 yi_win_seq_vtable;

u32 duplicate_unplaced_0031e630(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&yi_win_seq_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YI__SEQUENCE__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern u8 yi_win_seq_vtable;


extern "C" u32 YS__VOICE__dtor_base(...);
extern u8 ys_voice_ee_vtable;


extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_0031eb68(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    u32 (*fp_call4_0019f9a8)(u32) = (u32(*)(u32))YS__OBJ_ATTACK__clear;
    r2 = fp_call4_0019f9a8(r4);
    r4 = (u32)((s32)r16 + (2640));
    u32 (*fp_call4_001c0248)(u32) = (u32(*)(u32))YS__ATTACK_CHECK__dtor;
    r2 = fp_call4_001c0248(r4);
    r4 = r16;
    u32 (*fp_call4_00319fb0)(u32) = (u32(*)(u32))big_obj_dtor;
    r2 = fp_call4_00319fb0(r4);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_0031ebb0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ__dtor_base(...);
extern u8 D_00350388;

u32 duplicate_unplaced_0031f008(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&D_00350388;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__OBJ__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__ATTACK__dtor_base(...);
extern u8 ys_attack_magic_vtable;

u32 duplicate_unplaced_0031f238(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_attack_magic_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__ATTACK__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_0031f340(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__WINDOW__dtor_base(...);
extern u8 ys_window_credit_vtable;

u32 duplicate_unplaced_0031f4b8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_window_credit_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__WINDOW__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_0031fec0(...);
extern u8 ys_pierrot_vtable;

u32 duplicate_unplaced_0031fe88(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_pierrot_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_0031fec0)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_0031ffc0(...);
extern u8 ys_enemybase_vtable;

u32 duplicate_unplaced_0031ff88(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_enemybase_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_0031ffc0)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00106420(...);
extern "C" u32 YS__VOICE__dtor_base(...);
extern u8 ys_voice_iop_vtable;

u32 duplicate_unplaced_00320050(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_voice_iop_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__VOICE__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_0031fec0(...);
extern u8 ys_pierrot_vtable;

u32 duplicate_unplaced_00320118(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_pierrot_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_0031fec0)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_00320198(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_00320290(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00106420(...);
extern u8 ys_player_command_vtable;

u32 duplicate_unplaced_003206f0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_player_command_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2496));
    r2 = ((u32(*)(u32))YS__SPECIAL_COMMAND__reset)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00106420(...);
extern u8 ys_player_command_vtable;

u32 duplicate_unplaced_00320768(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_player_command_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2496));
    r2 = ((u32(*)(u32))YS__SPECIAL_COMMAND__reset)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ__dtor_base(...);
extern u8 ys_prizebox_vtable;

u32 duplicate_unplaced_003207c8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_prizebox_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__OBJ__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_00320bc0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_0031ffc0(...);
extern u8 ys_enemybase_vtable;

u32 duplicate_unplaced_00320c80(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_enemybase_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_0031ffc0)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00106420(...);
extern u8 ys_mission_gauge_vtable;

u32 duplicate_unplaced_00321648(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_mission_gauge_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__MISSION_GAUGE__destroy)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_003218c8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    u32 (*fp_call4_0019f9a8)(u32) = (u32(*)(u32))YS__OBJ_ATTACK__clear;
    r2 = fp_call4_0019f9a8(r4);
    r4 = (u32)((s32)r16 + (2640));
    u32 (*fp_call4_001c0248)(u32) = (u32(*)(u32))YS__ATTACK_CHECK__dtor;
    r2 = fp_call4_001c0248(r4);
    r4 = r16;
    u32 (*fp_call4_00319fb0)(u32) = (u32(*)(u32))big_obj_dtor;
    r2 = fp_call4_00319fb0(r4);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_00321910(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern u8 D_00352a20;


extern "C" u32 func_00105110(...);
extern u8 D_00352a20;


extern "C" u32 func_00105110(...);
extern u8 D_00352a20;


extern "C" u32 func_00105110(...);
extern u8 D_00352a20;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern "C" u32 kn__DrawParam__DrawParam(...);
extern "C" u32 func_001ddd10(...);

u32 duplicate_unplaced_00322ba8(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (56));
    r16 = (u32)((s32)r16 + (192));
    u32 (*fp_call4_00108698)(u32) = (u32(*)(u32))kn__DrawParam__DrawParam;
    r2 = fp_call4_00108698(r4);
    r4 = r16;
    u32 (*fp_call4_001ddd10)(u32) = (u32(*)(u32))func_001ddd10;
    r2 = fp_call4_001ddd10(r4);
    return r2;
}

extern "C" u32 YI__IMAGE_FREEZE__dtor(...);  // set_vtbl_36eac8_then_call
extern "C" u32 YI__LAYOUT__dtor(...);  // set_vtbl_36eae8_then_call
extern u8 dk_obj2d_vtable;
extern u8 tz_layout_vtable;

u32 duplicate_unplaced_00322d70(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32))YI__LAYOUT__dtor)(r4);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32))YI__IMAGE_FREEZE__dtor)(r4);
    r15 = (u32)&dk_obj2d_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

extern "C" u32 YI__IMAGE_FREEZE__dtor(...);  // set_vtbl_36eac8_then_call
extern "C" u32 YI__LAYOUT__dtor(...);  // set_vtbl_36eae8_then_call
extern "C" u32 menu_free_if_set(...);
extern u8 dk_obj2d_vtable;
extern u8 tz_layout_vtable;

u32 duplicate_unplaced_00322db8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_layout_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (48));
    r2 = ((u32(*)(u32))YI__LAYOUT__dtor)(r4);
    r4 = (u32)((s32)r16 + (24));
    r2 = ((u32(*)(u32))YI__IMAGE_FREEZE__dtor)(r4);
    r15 = (u32)&dk_obj2d_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32))menu_free_if_set)(r4);
}

extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern u8 dk_sprite_vtable;
extern u8 dk_obj2d_vtable;


extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_00324938(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    u32 (*fp_call4_0019f9a8)(u32) = (u32(*)(u32))YS__OBJ_ATTACK__clear;
    r2 = fp_call4_0019f9a8(r4);
    r4 = (u32)((s32)r16 + (2640));
    u32 (*fp_call4_001c0248)(u32) = (u32(*)(u32))YS__ATTACK_CHECK__dtor;
    r2 = fp_call4_001c0248(r4);
    r4 = r16;
    u32 (*fp_call4_00319fb0)(u32) = (u32(*)(u32))big_obj_dtor;
    r2 = fp_call4_00319fb0(r4);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_00324980(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ_ATTACK__clear(...);  // array8_free_slots
extern "C" u32 YS__ATTACK_CHECK__dtor(...);
extern "C" u32 big_obj_dtor(...);  // big_obj_dtor
extern u8 ys_btlobj_vtable;

u32 duplicate_unplaced_00324b08(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_btlobj_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (2568));
    r2 = ((u32(*)(u32))YS__OBJ_ATTACK__clear)(r4);
    r4 = (u32)((s32)r16 + (2640));
    r2 = ((u32(*)(u32))YS__ATTACK_CHECK__dtor)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))big_obj_dtor)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_002eec58(...);
extern u8 worldmap_obj_widget_vtable;

u32 duplicate_unplaced_00324b78(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&worldmap_obj_widget_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_002eec58)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern u8 worldmap_camera_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 func_002d0f38(...);
extern u8 ti_mg_oarashi_player_vtable;

u32 duplicate_unplaced_00325408(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_oarashi_player_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_002d0f38)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_002d0f38(...);
extern u8 ti_mg_jump_player_vtable;

u32 duplicate_unplaced_00325550(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_mg_jump_player_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_002d0f38)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 set_vtbl_362d20(...);  // set_vtbl_362d20
extern u8 ti_action_po_jump_tigger_vtable;


extern "C" u32 func_00106420(...);
extern "C" u32 set_vtbl_362d20(...);  // set_vtbl_362d20
extern u8 ti_action_po_jump_tigger_vtable;

u32 duplicate_unplaced_003255b8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_action_po_jump_tigger_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))set_vtbl_362d20)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00106420(...);
extern "C" u32 set_vtbl_362d20(...);  // set_vtbl_362d20
extern u8 ti_action_po_jump_roo_vtable;

u32 duplicate_unplaced_00325618(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_action_po_jump_roo_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))set_vtbl_362d20)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00106420(...);
extern "C" u32 set_vtbl_362d20(...);  // set_vtbl_362d20
extern u8 ti_action_po_jump_player_vtable;

u32 duplicate_unplaced_00325678(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ti_action_po_jump_player_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))set_vtbl_362d20)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 YI__IMAGE_FREEZE__dtor(...);  // set_vtbl_36eac8_then_call
extern "C" u32 YI__LAYOUT__dtor(...);  // set_vtbl_36eae8_then_call
extern u8 menu_widget_vtable;
extern u8 menu_layout_widget_vtable;

u32 duplicate_unplaced_00325aa0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&menu_layout_widget_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (64));
    r2 = ((u32(*)(u32))YI__LAYOUT__dtor)(r4);
    r4 = (u32)((s32)r16 + (40));
    r2 = ((u32(*)(u32))YI__IMAGE_FREEZE__dtor)(r4);
    r15 = (u32)&menu_widget_vtable;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return r2;
}

extern "C" u32 func_00106420(...);
extern "C" u32 YI__IMAGE_FREEZE__dtor(...);  // set_vtbl_36eac8_then_call
extern "C" u32 YI__LAYOUT__dtor(...);  // set_vtbl_36eae8_then_call
extern u8 menu_widget_vtable;
extern u8 menu_layout_widget_vtable;

u32 duplicate_unplaced_00325ae8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&menu_layout_widget_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (64));
    r2 = ((u32(*)(u32))YI__LAYOUT__dtor)(r4);
    r4 = (u32)((s32)r16 + (40));
    r2 = ((u32(*)(u32))YI__IMAGE_FREEZE__dtor)(r4);
    r15 = (u32)&menu_widget_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00106420(...);
extern "C" u32 func_002361d0(...);
extern u8 menu_widget_vtable;
extern u8 tz_cm_tutorial_vtable;

u32 duplicate_unplaced_00325b80(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_cm_tutorial_vtable;
    r16 = r4;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    r4 = (u32)((s32)r4 + (468));
    r2 = ((u32(*)(u32))func_00239870)(r4);
    r4 = (u32)((s32)r16 + (48));
    r2 = ((u32(*)(u32))func_002361d0)(r4);
    r15 = (u32)&menu_widget_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 TASK_MANAGER__allocTask(...);
extern "C" u32 func_00106178(...);

u32 duplicate_unplaced_00102508(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_00106178)();
    r4 = r2;
    return ((u32(*)(u32))TASK_MANAGER__allocTask)(r4);
}

extern u8 D_00102d10;
extern u8 D_00102dc0;
extern u8 title_mode;


extern "C" u32 memset(...);
extern u8 D_0032b9d0;
extern u8 title_flags;


extern u8 title_allocator;

// 00102ea0: moved to src/common/title.cpp

extern u8 D_00103f68;
extern u8 D_00104018;
extern u8 gumi_battle_mode;


extern "C" u32 gumimenu_get_flag(...);
extern u8 D_003a6b00;

// 00104370: moved to src/common/gumimenu.cpp

extern "C" u32 gumimenu_get_flag(...);
extern u8 D_003a7300;

// 001043a0: moved to src/common/gumimenu.cpp

extern u8 D_001043e8;
extern u8 D_001044f0;
extern u8 gumimenu_mode;


extern "C" u32 TASK_MANAGER__create_thread(...);
extern "C" u32 AREA__setCurrent(...);
extern u8 D_00104a48;
extern u8 field_task_manager;
extern u8 area_jump_in_thread;

u32 duplicate_unplaced_00104da0(u32 a0) {
    *(volatile u8*)((u32)&area_jump_in_thread + (s32)(0)) = (u8)0u;
    ((u32(*)())AREA__setCurrent)();
    u32 r4 = *(volatile u32*)((u32)&field_task_manager + (s32)(0));
    return ((u32(*)(u32, u32, u32, u32, u32))TASK_MANAGER__create_thread)(
        r4,
        1u,
        5000u,
        (u32)&D_00104a48,
        0x2000u
    );
}

extern "C" u32 area_start_thread(...);

// 00104de0: moved to src/common/area.cpp

extern "C" u32 draw_buffers_free(...);
extern "C" u32 func_00170320(...);
extern "C" u32 func_00170c00(...);

u32 duplicate_unplaced_001053c0(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = (u32)(0x0033u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-17636));
    r2 = ((u32(*)(u32))draw_buffers_free)(r4);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-17636));
    r2 = ((u32(*)(u32))func_00170c00)(r4);
    r4 = 0u;
    r2 = ((u32(*)(u32))func_00170320)(r4);
    *(volatile u32*)((u32)r16 + (s32)(-17636)) = 0u;
    return r2;
}

extern u8 u32_stack_buf;


extern u8 region_product_codes;


extern u8 D_00105c68;
extern u8 D_00105d08;
extern u8 shop_mode;


extern "C" u32 kn__Vif1__closeGsRegisterPacket(...);

void kn__VU1DrawContext__flush(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 00109008: moved to src/anon/unit_001085a8.cpp







extern "C" u32 kn__Vif1__addGsDirectPacket(...);
extern u8 D_00340f30;


extern "C" u32 kn__Vif1__addGsDirectPacket(...);
extern u8 kn_vu1draw_fb2tex_packet;


extern "C" u32 func_00135878(...);

f32 kn__vrandf_range(u32,u32,u32,u32,u32,u32,u32,u32);

void kn__Friend__setActionTimer(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0010f880: definition moved into src/anon/unit_0010f338.cpp

f32 duplicate_unplaced_0010f8a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    return *(volatile f32*)((u32)a0 + (s32)(3284));
}

extern "C" u32 func_00112570(...);


f32 duplicate_unplaced_00112c28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = (u32)(0x0034u << 16);
    return *(volatile f32*)((u32)r15 + (s32)(6088));
}

f32 duplicate_unplaced_00112c38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = (u32)(0x0034u << 16);
    return *(volatile f32*)((u32)r15 + (s32)(6092));
}

extern "C" u32 func_0010eed8(...);
extern "C" u32 func_001c0cd8(...);
extern "C" u32 func_001c0e60(...);

void kn__FriendSaveRam__FriendSaveRam(u32 a0);  // 0x00114580: definition moved into src/anon/unit_001142a0.cpp

extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_donald_vtable;

u32 duplicate_unplaced_00114850(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_donald_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_goofy_vtable;

u32 duplicate_unplaced_00114968(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_goofy_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_auron_vtable;

u32 duplicate_unplaced_00114b90(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_auron_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_pin_vtable;

u32 duplicate_unplaced_00114cc8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_pin_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_mulan_vtable;

u32 duplicate_unplaced_00114de0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_mulan_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_aladdin_vtable;

u32 duplicate_unplaced_00114f38(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_aladdin_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 kn_sparrow_action_table;
extern u8 kn_sparrow_vtable;


extern u8 kn_sparrow_action_table;
extern u8 kn_sparrow_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_sparrow_vtable;

u32 duplicate_unplaced_00115090(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_sparrow_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 kn_beast_action_table;
extern u8 kn_beast_vtable;


extern u8 kn_beast_action_table;
extern u8 kn_beast_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_beast_vtable;

u32 duplicate_unplaced_00115290(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_beast_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 kn_jack_action_table;
extern u8 kn_jack_vtable;


extern u8 kn_jack_action_table;
extern u8 kn_jack_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_jack_vtable;

u32 duplicate_unplaced_001153e8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_jack_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 kn_simba_action_table;
extern u8 kn_simba_vtable;


extern u8 kn_simba_action_table;
extern u8 kn_simba_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_simba_vtable;

u32 duplicate_unplaced_00115560(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_simba_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 kn_tron_action_table;
extern u8 kn_tron_vtable;


extern u8 kn_tron_action_table;
extern u8 kn_tron_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_tron_vtable;

u32 duplicate_unplaced_001156b8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_tron_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 kn_riku_action_table;
extern u8 kn_riku_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_riku_vtable;

u32 duplicate_unplaced_001157d0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_riku_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 D_00347728;
extern u8 kn_genie_vtable;


extern "C" u32 kn__Genie__changeForm(...);
extern "C" u32 YS__SUMMON__get_current_tink_msg(...);

u32 duplicate_unplaced_00119c88(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__SUMMON__get_current_tink_msg)(r4, r5);
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32))kn__Genie__changeForm)(r4, r5);
}

extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_genie_vtable;

u32 duplicate_unplaced_00119d08(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_genie_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern u8 kn_peterpan_action_table;
extern u8 kn_peterpan_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_peterpan_vtable;

u32 duplicate_unplaced_0011a340(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_peterpan_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 kn__Friend__setFlag(...);
extern "C" u32 kn__Friend__getFlag(...);  // get_field2940

u32 duplicate_unplaced_0011a430(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32,u32))kn__Friend__getFlag)(r4, r5);
    r4 = *(volatile u32*)((u32)r16 + (s32)(4));
    r5 = (u32)(r2 | 0x0200u);
    return ((u32(*)(u32,u32))kn__Friend__setFlag)(r4, r5);
}

extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern u8 kn_tink_vtable;

u32 duplicate_unplaced_0011a510(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_tink_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__FriendPersonality__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern "C" u32 dk__LockOn__end(...);
extern u8 kn_chicken_little_vtable;

u32 kn__ChickenLittle__dtor_base(u32 a0);  // 0x0011a700: definition moved into src/anon/unit_0011a660.cpp

extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern "C" u32 dk__LockOn__end(...);
extern u8 kn_chicken_little_vtable;

u32 kn__ChickenLittle__dtor(u32 a0);  // 0x0011a750: definition moved into src/anon/unit_0011a660.cpp

u32 kn__Stitch__allocEffectSlot(u32 a0);  // 0x001178d0: definition moved into src/anon/unit_001178b8.cpp

extern "C" u32 kn__Friend__checkHpRatio(...);  // count_reached_threshold
extern "C" u32 func_00111e38(...);
extern "C" u32 kn_stitch_count_visible_enemies(...);

u32 kn_stitch_cond_hp_ratio_with_enemies(u32 a0);  // 0x00118328: definition moved into src/anon/unit_001182d0.cpp

extern "C" u32 kn__Friend__checkMpRatio(...);  // count_reached_threshold_b
extern "C" u32 func_00111e38(...);

u32 kn_stitch_cond_mp_ratio(u32 a0);  // 0x00118958: definition moved into src/anon/unit_00118958.cpp

extern u8 kn_chicken_little_action_table;
extern u8 kn_chicken_little_vtable;


extern "C" u32 func_00105110(...);
extern "C" u32 kn__FriendPersonality__dtor_base(...);
extern "C" u32 dk__LockOn__end(...);
extern u8 kn_chicken_little_vtable;

u32 func_0011a7a0(u32 a0);  // 0x0011a7a0: definition moved into src/anon/unit_0011a660.cpp

extern "C" f32 angle_wrap_pi(...);  // float_bucket_index
extern "C" u32 sceVu0RotMatrixX(...);

extern "C" f32 angle_wrap_pi(...);  // float_bucket_index
extern "C" u32 sceVu0RotMatrixY(...);

extern "C" f32 angle_wrap_pi(...);  // float_bucket_index
extern "C" u32 sceVu0RotMatrixZ(...);

void duplicate_unplaced_0011c210(u32 a0) {
    u64 r15 = *(volatile u64*)((u32)a0 + (s32)(16));
    u64 r14 = (u64)1u;
    r14 = (u64)(r14 << 53);
    r15 = (u64)(r15 | r14);
    *(volatile u64*)((u32)a0 + (s32)(16)) = r15;
}

u64 duplicate_unplaced_0011c230(u32 a0) {
    u64 r2 = *(volatile u64*)((u32)a0 + (s32)(16));
    r2 = (u64)(r2 >> 53);
    return (u64)(r2 & 0x0001u);
}

extern "C" u32 kn__ModelObj__getGMatrix(...);

f32 kn__ModelObj__getPartMatrix(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0011d6c0: definition moved into src/anon/unit_0011c128.cpp

extern "C" u32 kn__ModelObj__destroyAnimationList(...);
extern "C" u32 kn__ModelObj__addAnimation(...);

u32 duplicate_unplaced_0011e410(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16, r17;
    r17 = r5;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r4 + (s32)(56));
    r2 = ((u32(*)(u32,u32))kn__ModelObj__destroyAnimationList)(r4, r5);
    *(volatile u32*)((u32)r16 + (s32)(56)) = 0u;
    r4 = r16;
    r5 = r17;
    return ((u32(*)(u32,u32))kn__ModelObj__addAnimation)(r4, r5);
}

extern u8 kn_model_vtable;

void duplicate_unplaced_0011ee18(u32 a0, u32 a1) {
    u32 t7 = (u32)&kn_model_vtable;
    ((u32*)(u32)a0)[1] = a1;
    ((u32*)(u32)a0)[2] = 0u;
    ((u32*)(u32)a0)[0] = t7;
    ((u32*)(u32)a0)[3] = 0u;
}

u32 kn__Model__getNextModelObj(u32 a0, u32 a1);  // 0x0011ef70: definition moved into src/anon/unit_0011c128.cpp

s32 duplicate_unplaced_0011f238(u32 a0, u32 a1) {
    u32 s0 = a1;
    u32 t7 = *(volatile u32*)((u32)a0 + (s32)(0));
    u32 v0 = ((u32(*)(u32))(*(volatile u32*)((u32)t7 + (s32)(32))))(a0);
    s0 = (u32)((u32)s0 << 6);
    s0 = (u32)(s0 + v0);
    return *(s16*)((u32)s0 + (s32)(4));
}

extern "C" u32 func_00106420(...);
extern "C" u32 kn__Model__dtor_base(...);  // set_vtbl_347940
extern u8 kn_model_bg_vtable;

u32 duplicate_unplaced_0011f5a0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_model_bg_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__Model__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00106420(...);
extern "C" u32 kn__Model__dtor_base(...);  // set_vtbl_347940
extern u8 kn_model_skl_vtable;

u32 duplicate_unplaced_001207c8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_model_skl_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__Model__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 kn__ModelMulti__getModel(...);  // list_nth_node_rel

u32 duplicate_unplaced_00123d90(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r5;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32))kn__ModelMulti__getModel)(r4, r5);
    r15 = ((u32*)(u32)r2)[0];
    r4 = r2;
    r2 = ((u32*)(u32)r15)[6];
    r5 = r16;
    r2 = ((u32(*)(u32,u32))(u32)r2)(r4, r5);
    return r2;
}

extern "C" u32 kn__ModelMulti__getModel(...);  // list_nth_node_rel

u32 duplicate_unplaced_00123dd0(u32 a0) {
    u32 model = kn__ModelMulti__getModel(a0, 0u);  // list_nth_node_rel
    u32 t7 = *(volatile u32*)((u32)model + (s32)(0));
    u32 fp = *(volatile u32*)((u32)t7 + (s32)(28));
    return ((u32(*)(u32))fp)(model);
}

extern "C" u32 kn__ModelMulti__getModel(...);  // list_nth_node_rel

u32 duplicate_unplaced_00123e00(u32 a0) {
    u32 model = kn__ModelMulti__getModel(a0, 0u);  // list_nth_node_rel
    u32 t7 = *(volatile u32*)((u32)model + (s32)(0));
    u32 fp = *(volatile u32*)((u32)t7 + (s32)(32));
    return ((u32(*)(u32))fp)(model);
}

extern "C" u32 func_00106420(...);
extern "C" u32 kn__Motion__dtor_base(...);  // set_vtbl_347b88
extern u8 kn_motion_prototype0_vtable;

u32 duplicate_unplaced_00128008(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_motion_prototype0_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__Motion__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00106420(...);
extern "C" u32 kn__Motion__dtor_base(...);  // set_vtbl_347b88
extern u8 kn_motion_raw_vtable;

u32 duplicate_unplaced_00131770(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_motion_raw_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__Motion__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

u32 kn__Chunk__getTag(u32 a0);  // 0x001320b0: definition moved into src/anon/unit_00131418.cpp

u32 kn__Chunk__getSize(u32 a0);  // 0x001320f0: definition moved into src/anon/unit_00131418.cpp

extern "C" u32 kn__Chunk__getSize(...);
extern "C" u32 kn__Chunk__isChunkData(...);

u32 duplicate_unplaced_00132130(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__Chunk__getSize)(r4);
    r2 = (u32)((s32)r2 + (8));
    r16 = (u32)(r16 + r2);
    r4 = r16;
    r2 = ((u32(*)(u32))kn__Chunk__isChunkData)(r4);
    if (r2 == 0u) r16 = 0u;
    r2 = r16;
    return r2;
}

void kn__AnimationWork__setRatio(u32 a0, u32 a1, u32 a2, f32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00132370: definition moved into src/anon/unit_00131418.cpp

extern "C" u32 func_00106420(...);
extern "C" u32 kn__AnimationWork__dtor_base(...);  // set_vtbl_347c00
extern u8 kn_tex_anm_work_vtable;

u32 duplicate_unplaced_00132590(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_tex_anm_work_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__AnimationWork__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}


extern "C" u32 kn__TEXAnmWork__getChunkData(...);
u32 kn__TEXAnmWork__getChunkData(void);
u32 kn__TEXAnmWork__isBusy(u32 a0);  // 0x00132a70: definition moved into src/anon/unit_00131418.cpp


u32 kn__TEXAnmWork__getX(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00132cd0: definition moved into src/anon/unit_00131418.cpp


u32 kn__TEXAnmWork__getY(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00132d00: definition moved into src/anon/unit_00131418.cpp


u32 kn__TEXAnmWork__getW(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00132d30: definition moved into src/anon/unit_00131418.cpp


u32 kn__TEXAnmWork__getH(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00132d60: definition moved into src/anon/unit_00131418.cpp

extern "C" u32 func_00106420(...);
extern "C" u32 kn__AnimationWork__dtor_base(...);  // set_vtbl_347c00
extern u8 kn_uv_scroll_work_vtable;

u32 duplicate_unplaced_00133228(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&kn_uv_scroll_work_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))kn__AnimationWork__dtor_base)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

u32 vif1_packet_buffer_get_current(u32 a0);  // 0x001336f8: definition moved into src/anon/unit_00131418.cpp

extern "C" u32 kn__ObjObserver__update(...);
extern u8 D_00347cf0;

// 001357d8: moved to src/naka/libkn/obj_observer.cpp

extern "C" u32 func_00135aa0(...);
extern u8 D_00347cf0;
extern u8 D_00347d00;

void duplicate_unplaced_001358c0(u32 a0) {
    u32 s0 = a0;
    u32 t7 = (u32)&D_00347d00;
    *(volatile u32*)((u32)a0 + (s32)(0)) = t7;
    func_00135aa0(a0);
    u32 t6 = (u32)&D_00347cf0;
    u32 t7b = *(volatile u32*)((u32)t6 + (s32)(0));
    *(volatile u32*)((u32)s0 + (s32)(8)) = t7b;
    *(volatile u32*)((u32)t6 + (s32)(0)) = s0;
}

extern "C" u32 func_00135aa0(...);
extern u8 D_00347cf0;
extern u8 D_00347d00;

void duplicate_unplaced_00135900(u32 a0) {
    u32 s0 = a0;
    u32 t7 = (u32)&D_00347d00;
    *(volatile u32*)((u32)a0 + (s32)(0)) = t7;
    func_00135aa0(a0);
    u32 t6 = (u32)&D_00347cf0;
    u32 t7b = *(volatile u32*)((u32)t6 + (s32)(0));
    *(volatile u32*)((u32)s0 + (s32)(8)) = t7b;
    *(volatile u32*)((u32)t6 + (s32)(0)) = s0;
}

extern "C" u32 kn__ObjObserver__update(...);
extern "C" u32 kn__ObjObserver__replaceEntry(...);

void duplicate_unplaced_00135c50(u32 a0, u32 a1) {
    u32 s0 = a0;
    kn__ObjObserver__replaceEntry(a0, a1, 0u);
    kn__ObjObserver__update(s0);
}

extern "C" u32 kn__EffectObserver__update(...);
extern u8 D_00347d08;

// 00135d88: moved to src/naka/libkn/effect_observer.cpp

extern "C" u32 func_001050d8(...);
extern "C" u32 kn__EffectObserver__EffectObserver(...);

u32 duplicate_unplaced_00135dc8(u32 a0) {
    u32 r4 = a0, r2, r16, r17;
    r17 = r4;
    r4 = (u32)((s32)0u + (272));
    r2 = ((u32(*)(u32))func_001050d8)(r4);
    r16 = r2;
    r4 = r2;
    r2 = ((u32(*)(u32))kn__EffectObserver__EffectObserver)(r4);
    *(volatile u32*)((u32)r16 + (s32)(4)) = r17;
    *(volatile u32*)((u32)r17 + (s32)(0)) = r16;
    return r2;
}

extern "C" u32 kn__EffectObserver__clear(...);
extern u8 D_00347d08;
extern u8 D_00347d18;

void duplicate_unplaced_00135e10(u32 a0) {
    u32 s0 = a0;
    u32 t7 = (u32)&D_00347d18;
    *(volatile u32*)((u32)a0 + (s32)(0)) = t7;
    kn__EffectObserver__clear(a0);
    u32 t6 = (u32)&D_00347d08;
    u32 t7b = *(volatile u32*)((u32)t6 + (s32)(0));
    *(volatile u32*)((u32)s0 + (s32)(8)) = t7b;
    *(volatile u32*)((u32)t6 + (s32)(0)) = s0;
}


extern "C" u32 func_001688c8(...);
extern "C" u32 YS__CACHE_BUFF__FixAlloc(...);  // alloc_align128

void duplicate_unplaced_00136790(u32 a0, u32 a1) {
    u32 s0 = a1;
    u32 v0 = func_001688c8(a0);
    *(volatile u32*)((u32)s0 + (s32)(0)) = v0;
    a0 = (u32)((s32)v0 + (2047));
    u32 t7 = (u32)-2048;
    a0 = (u32)(a0 & t7);
    YS__CACHE_BUFF__FixAlloc(a0);  // alloc_align128
}

extern "C" u32 SOUND__destroySe(...);
extern u8 dk_bgse_back_ground_se_handle;

// 00136840: moved to src/harata/libdk/bgse.cpp

extern "C" u32 func_00136a50(...);
extern "C" u32 SOUND__bgSeClear(...);
extern u8 dk_bgse_clear_request;

// 00136a60: moved to src/harata/libdk/bgse.cpp

extern u8 D_00347d50;
extern u8 D_00347d54;
extern u8 D_00347d55;

void duplicate_unplaced_00136a98(void) {
    *(volatile u32*)(u32)&D_00347d50 = 0u;
    *(volatile u8*)(u32)&D_00347d54 = (u8)0u;
    *(volatile u8*)(u32)&D_00347d55 = (u8)0u;
}

extern "C" u32 func_00242ea8(...);
extern "C" u32 func_002ba848(...);

extern "C" u32 dk__BGM__transferWaveFile(...);

// 00136cc8: moved to src/harata/libdk/bgm.cpp

extern "C" u32 bgm_slot_set_volume(...);  // entry16_set_field8
extern "C" u32 ssl_bgm_play_pending_count(...);
extern "C" u32 SOUND__bgmFadeOut(...);
extern u8 D_00347d40;

// 00136cf0: moved to src/harata/libdk/bgm.cpp

void dk__TREASURE_INFO__exit(void);  // 0x001380e8: definition moved into src/anon/unit_001374c8.cpp

extern "C" u32 dk__Obj2D__leaveGroup(...);
extern "C" u32 dk__Obj2D__hideGroup(...);

u32 duplicate_unplaced_00138140(u32 a0) {
    u32 r4 = a0, r2, r12, r13, r14, r15;
    r4 = (u32)((s32)0u + (13));
    r2 = ((u32(*)(u32))dk__Obj2D__hideGroup)(r4);
    r4 = (u32)((s32)0u + (13));
    r2 = ((u32(*)(u32))dk__Obj2D__leaveGroup)(r4);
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

void duplicate_unplaced_00138480(u32 a0) {
    u32 t5 = (u32)(0x0034u << 16);
    u32 t7 = 1u;
    u32 t6 = *(volatile u32*)((u32)t5 + (s32)(32264));
    t7 = (u32)(t7 << a0);
    t6 = (u32)(t6 | t7);
    *(volatile u32*)((u32)t5 + (s32)(32264)) = t6;
}

extern "C" u32 YI__IMAGE__Init(...);
extern "C" u32 YI__IMAGE__InitLoadImage(...);  // obj_dispatch_bitfield64

u32 duplicate_unplaced_00138698(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = (u32)((s32)r4 + (32));
    r4 = r16;
    r2 = ((u32(*)(u32))YI__IMAGE__Init)(r4);
    r4 = r16;
    return ((u32(*)(u32))YI__IMAGE__InitLoadImage)(r4);
}

extern "C" u32 dk__Sprite__draw(...);
extern "C" u32 dk__SpriteMessage__drawMessage(...);

u32 duplicate_unplaced_001390c0(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))dk__Sprite__draw)(r4);
    r4 = r16;
    return ((u32(*)(u32))dk__SpriteMessage__drawMessage)(r4);
}

extern "C" u32 dk__Sprite__draw(...);

void func_00139170(u32 a0);  // 0x00139170: definition moved into src/anon/unit_00138480.cpp

extern "C" u32 TASK_MANAGER__destroy(...);
extern "C" u32 dk__Obj2D__DestroyTask(...);
extern "C" u32 func_00139768(...);

u32 duplicate_unplaced_001394d8(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_00139768)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))dk__Obj2D__DestroyTask)(r4);
    r15 = (u32)(0x0034u << 16);
    r14 = *(volatile u32*)((u32)r15 + (s32)(32640));
    r4 = *(volatile u32*)((u32)r14 + (s32)(0));
    return ((u32(*)(u32))TASK_MANAGER__destroy)(r4);
}

extern "C" u32 dk__Field2DD__readCommand(...);
extern "C" u32 dk__COMMAND_DRAW__leaveAll(...);
extern "C" u32 func_0013d498(...);
extern u8 dk_field2dd_read_config_command;

extern "C" u32 dk_field2dd_reset_command_ids(...);
extern "C" u32 func_00242c70(...) asm("_ZN2Tz6Config12isCommandKH2Ev");

extern "C" u32 color_tree_to_gray(...);
extern u8 dk_monochrome_mode;
extern u8 dk_monochrome_initialized;

void dk_monochrome_apply(void);  // 0x0013a8b8: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 func_0013a9d0(...);
extern u8 dk_monochrome_effect_common_read;

u32 monochrome_take_request_or_is_on(void);  // 0x0013a9f8: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 dk__Sprite__update(...);
extern "C" u32 YI__SEQUENCE__Control(...);
extern u8 D_0034805c;

extern u8 D_00348000;


extern "C" u32 func_001391c8(...);
extern "C" u32 dk__COMMAND_DRAW__clearSlots(...);

void duplicate_unplaced_0013b1a0(u32 a0) {
    u32 s0 = a0;
    func_001391c8(a0, (u32)((s32)5302), (u32)((s32)1));
    dk__COMMAND_DRAW__clearSlots(s0);
}

extern "C" u32 dk__COMMAND_DRAW__create(...);
extern "C" u32 dk_command_draw_set_player_cmd(...);
extern "C" u32 dk__COMMAND_DRAW__createBGSprite(...);

u32 duplicate_unplaced_0013b260(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))dk_command_draw_set_player_cmd)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))dk__COMMAND_DRAW__create)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))dk__COMMAND_DRAW__createBGSprite)(r4);
    r4 = r16;
    return ((u32(*)(u32))dk__COMMAND_DRAW__createObj)(r4);
}

f32 mul_float692_688(u32 a0);  // 0x0013b298: definition moved into src/anon/unit_0013a8b8.cpp

f32 mul_float684_692(u32 a0);  // 0x0013b2a8: definition moved into src/anon/unit_0013a8b8.cpp

extern u8 dk_command_draw_instance;

f32 command_draw_global_get_f2b0(void);  // 0x0013b2e8: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 func_00103b38(...);
extern "C" u32 dk__Obj2D__selectManager(...);
extern "C" u32 dk__Obj2D__pushManager(...);

void obj2d_push_manager0_if_menu(void);  // 0x0013b570: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 func_00103b38(...);
extern "C" u32 dk__Obj2D__popManager(...);

void obj2d_pop_manager_if_menu(void);  // 0x0013b5a8: definition moved into src/anon/unit_0013a8b8.cpp

extern u8 D_004573c0;


u32 obj_has_sub(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0013c698: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 obj_has_sub(...);
extern u8 dk_command_draw_instance;

u32 command_draw_global_has_sub(void);  // 0x0013c6b8: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 dk__COMMAND_DRAW__getPlayerCmdA24Value(...);
extern u8 dk_command_draw_instance;

u32 command_draw_global_get_cmd_a24(void);  // 0x0013c6e8: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__COMMAND_DRAW__isModeChanged(u32 a0, u32 a1);  // 0x0013c888: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 TASK__kill(...);
extern "C" u32 dk__COMMAND_DRAW__clearSlots(...);
extern "C" u32 dk__COMMAND_DRAW__resetSpecialCommandImage(...);
extern "C" u32 dk__COMMAND_DRAW__setBGskip(...);

u32 duplicate_unplaced_0013d750(u32 a0) {
    u32 r4 = a0, r2, r15, r16, r17;
    r17 = r4;
    r2 = ((u32(*)(u32))dk__COMMAND_DRAW__resetSpecialCommandImage)(r4);
    r16 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-31584));
    r2 = ((u32(*)(u32))dk__COMMAND_DRAW__clearSlots)(r4);
    r15 = *(volatile u32*)((u32)r16 + (s32)(-31584));
    *(volatile u32*)((u32)r15 + (s32)(676)) = 0u;
    r2 = ((u32(*)())dk__COMMAND_DRAW__setBGskip)();
    r4 = r17;
    return ((u32(*)(u32))TASK__kill)(r4);
}

extern "C" u32 dk__Ft4Base__createPacket(...);
extern "C" u32 obj_init_fields_14b150(...);  // obj_init_fields_14b150
extern u8 dk_ft4_base_vtable;

u32 duplicate_unplaced_0013e900(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))obj_init_fields_14b150)(r4);
    r15 = (u32)&dk_ft4_base_vtable;
    ((u32*)(u32)r16)[68] = 0u;
    ((u32*)(u32)r16)[69] = 0u;
    ((u32*)(u32)r16)[0] = r15;
    r4 = r16;
    ((u32*)(u32)r16)[70] = 0u;
    return ((u32(*)(u32))dk__Ft4Base__createPacket)(r4);
}

extern "C" u32 dk__ObjCamera__resetToHome(...);

u32 dk__ObjCamera__checkHomeRequest(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00140370: definition moved into src/anon/unit_0013fca8.cpp

f32 duplicate_unplaced_00141070(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = (u32)(0x0035u << 16);
    return *(volatile f32*)((u32)r15 + (s32)(-30928));
}

extern "C" u32 dk__Field2DD__readCommand(...);
extern "C" u32 dk__Field2DD__read(...);
extern "C" u32 dk__MapFile__setMapFile_2(...);
extern u8 D_00348d68;

u32 duplicate_unplaced_00149c08(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = (u32)&D_00348d68;
    r2 = ((u32(*)())dk__Field2DD__read)();
    r2 = ((u32(*)())dk__Field2DD__readCommand)();
    r4 = r16;
    r2 = ((u32(*)(u32))dk__MapFile__setMapFile_2)(r4);
    r4 = r16;
    return ((u32(*)(u32))dk__MapFile__readRequest)(r4);
}

extern "C" u32 dk__Blur__update(...);
extern "C" u32 dk__Blur__init(...);

u32 func_0014a830(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0014a830: moved to src/anon/unit_00149fa8.cpp

extern "C" u32 clear_fields_244_260(...);  // clear_fields_244_260
extern "C" u32 rect_ctor(...);
extern u8 dk_rect_vtable;

u32 duplicate_unplaced_0014a950(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))rect_ctor)(r4);
    r15 = (u32)&dk_rect_vtable;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(0)) = r15;
    return ((u32(*)(u32))clear_fields_244_260)(r4);
}

extern "C" u32 clear_fields_244_260(...);  // clear_fields_244_260
extern "C" u32 dk__allFadeEnable(...);
extern u8 dk_fade_all;

u32 duplicate_unplaced_0014acf8(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())dk__allFadeEnable)();
    r4 = (u32)&dk_fade_all;
    return ((u32(*)(u32))clear_fields_244_260)(r4);
}

f32 duplicate_unplaced_0014ce78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = (u32)(0x0035u << 16);
    return *(volatile f32*)((u32)r15 + (s32)(-25072));
}

extern "C" u32 func_0014cf80(...);
extern "C" u32 dk__Vsync__update_frame_time(...);
extern "C" u32 dbuf_get_instance(...);
extern "C" u32 dbuf_send_copy_packet(...);
extern "C" u32 qwbuf_sync_reset(...);
extern "C" u32 qwbuf_select_by_pause(...);

u32 duplicate_unplaced_0014cf88(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_0014cf80)();
    r2 = ((u32(*)())qwbuf_sync_reset)();
    r2 = ((u32(*)())qwbuf_select_by_pause)();
    r2 = ((u32(*)())dk__Vsync__update_frame_time)();
    r2 = ((u32(*)())dbuf_get_instance)();
    r4 = r2;
    return ((u32(*)(u32))dbuf_send_copy_packet)(r4);
}

extern u8 worker_pool;


extern "C" u32 sceGsSyncPath(...);
extern "C" u32 sceDmaSend(...);
extern "C" u32 func_003058a0(...);

u32 duplicate_unplaced_0014d8d0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32))func_003058a0)(r4, r5);
    r4 = 0u;
    r5 = 0u;
    r2 = ((u32(*)(u32,u32))sceGsSyncPath)(r4, r5);
    r5 = r16;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-24840));
    return ((u32(*)(u32,u32))sceDmaSend)(r4, r5);
}

extern "C" u32 sceGsSyncPath(...);
extern "C" u32 sceDmaSend(...);

u32 duplicate_unplaced_0014d910(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r5 = 0u;
    r16 = r4;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32))sceGsSyncPath)(r4, r5);
    r5 = r16;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-24840));
    return ((u32(*)(u32,u32))sceDmaSend)(r4, r5);
}

extern "C" u32 func_00140df0(...);
extern "C" u32 fpscamera_calc_look_angles(...);

u32 duplicate_unplaced_0014ec20(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_00140df0)();
    r4 = r2;
    return ((u32(*)(u32))fpscamera_calc_look_angles)(r4);
}

extern "C" u32 get_global_1c9408c(...);  // get_global_1c9408c

u32 func_0014ecf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0014ecf8: definition moved into src/anon/unit_0014ecb8.cpp

extern "C" u32 func_00139858(...);
extern "C" u32 dk__Obj2D__resetPauseGroup(...);

u32 duplicate_unplaced_0014f4d8(u32 a0) {
    u32 r4 = a0, r2;
    r4 = (u32)((s32)0u + (7));
    r2 = ((u32(*)(u32))func_00139858)(r4);
    r4 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32))func_00139858)(r4);
    r4 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32))func_00139858)(r4);
    r4 = (u32)((s32)0u + (10));
    r2 = ((u32(*)(u32))func_00139858)(r4);
    r4 = (u32)((s32)0u + (7));
    r2 = ((u32(*)(u32))dk__Obj2D__resetPauseGroup)(r4);
    r4 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32))dk__Obj2D__resetPauseGroup)(r4);
    r4 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32))dk__Obj2D__resetPauseGroup)(r4);
    r4 = (u32)((s32)0u + (10));
    return ((u32(*)(u32))dk__Obj2D__resetPauseGroup)(r4);
}

extern "C" u32 dk__Obj2D__hideGroup(...);
extern "C" u32 dk__Obj2D__setPauseGroup(...);

u32 duplicate_unplaced_0014f528(u32 a0) {
    u32 r4 = a0, r2;
    r4 = (u32)((s32)0u + (7));
    r2 = ((u32(*)(u32))dk__Obj2D__hideGroup)(r4);
    r4 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32))dk__Obj2D__hideGroup)(r4);
    r4 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32))dk__Obj2D__hideGroup)(r4);
    r4 = (u32)((s32)0u + (10));
    r2 = ((u32(*)(u32))dk__Obj2D__hideGroup)(r4);
    r4 = (u32)((s32)0u + (7));
    r2 = ((u32(*)(u32))dk__Obj2D__setPauseGroup)(r4);
    r4 = (u32)((s32)0u + (9));
    r2 = ((u32(*)(u32))dk__Obj2D__setPauseGroup)(r4);
    r4 = (u32)((s32)0u + (8));
    r2 = ((u32(*)(u32))dk__Obj2D__setPauseGroup)(r4);
    r4 = (u32)((s32)0u + (10));
    return ((u32(*)(u32))dk__Obj2D__setPauseGroup)(r4);
}

extern u8 dk_info_obj_height_table;


u32 duplicate_unplaced_00150578(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (840));
    r16 = (u32)((s32)r16 + (1248));
    r2 = ((u32(*)(u32,u32))func_00138c10)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32))func_00138c10)(r4, r5);
}


u32 duplicate_unplaced_00150610(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = (u32)((s32)0u + (1));
    r16 = r4;
    r4 = (u32)((s32)r4 + (840));
    r16 = (u32)((s32)r16 + (1248));
    r2 = ((u32(*)(u32,u32))func_00138c10)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (7));
    return ((u32(*)(u32,u32))func_00138c10)(r4, r5);
}


u32 duplicate_unplaced_001514b0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (496));
    r16 = (u32)((s32)r16 + (904));
    r2 = ((u32(*)(u32,u32))func_00138c10)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32))func_00138c10)(r4, r5);
}


u32 duplicate_unplaced_00151b40(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (840));
    r16 = (u32)((s32)r16 + (2472));
    r2 = ((u32(*)(u32,u32))func_00138c10)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32))func_00138c10)(r4, r5);
}

extern "C" u32 func_00138c10(...);
ObjCommon_001050c8* func_001050c8(void);
extern "C" u32 menu_set_allocator(...);

u32 duplicate_unplaced_00153c60(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_001050c8)();
    r4 = r2;
    return ((u32(*)(u32))menu_set_allocator)(r4);
}

extern "C" u32 dk__Obj2D__localShowGroup(...);
extern "C" u32 dk__Obj2D__resetLocalPauseGroup(...);

u32 duplicate_unplaced_00154af0(u32 a0) {
    u32 r4 = a0, r2, r15;
    r15 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r4 + (s32)(15584)) = (u8)r15;
    r4 = (u32)((s32)0u + (6));
    r2 = ((u32(*)(u32))dk__Obj2D__localShowGroup)(r4);
    r4 = (u32)((s32)0u + (6));
    return ((u32(*)(u32))dk__Obj2D__resetLocalPauseGroup)(r4);
}

extern "C" u32 dk__Obj2D__localHideByOwner(...);
extern "C" u32 dk__Obj2D__setLocalPauseGroup(...);

u32 duplicate_unplaced_00154b18(u32 a0) {
    u32 r4 = a0, r2;
    *(volatile u8*)((u32)r4 + (s32)(15584)) = (u8)0u;
    r4 = (u32)((s32)0u + (6));
    r2 = ((u32(*)(u32))dk__Obj2D__localHideByOwner)(r4);
    r4 = (u32)((s32)0u + (6));
    return ((u32(*)(u32))dk__Obj2D__setLocalPauseGroup)(r4);
}

// 00156030: moved to src/anon/unit_00153ea0.cpp
u32 gauge_player_sheet_mode_is_4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

// 00156058: moved to src/anon/unit_00153ea0.cpp
u32 state_code_is_2(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

// 00156080: moved to src/anon/unit_00153ea0.cpp
u32 state_code_is_3(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

extern "C" u32 func_00140df0(...);
extern "C" u32 dk__ObjCamera__loadPreset(...);

u32 duplicate_unplaced_001586b8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r2 = ((u32(*)())func_00140df0)();
    r15 = (u32)((s32)0u + (8));
    *(volatile u32*)((u32)r2 + (s32)(64)) = r15;
    r4 = r2;
    r5 = (u32)((s32)0u + (3));
    return ((u32(*)(u32,u32))dk__ObjCamera__loadPreset)(r4, r5);
}

extern "C" u32 func_0013fca8(...);
extern "C" u32 dk__TalkCamera__calcCamera(...);

// 00159b00: moved to src/harata/libdk/talkcamera.cpp

extern "C" u32 TASK__kill(...);
extern "C" u32 func_00140dd0(...);
extern "C" u32 func_00140df0(...);
extern "C" u32 func_00140f10(...);

u32 duplicate_unplaced_00159be0(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_00140df0)(r4);
    r4 = r2;
    r2 = ((u32(*)(u32))func_00140f10)(r4);
    r2 = ((u32(*)())func_00140df0)();
    r4 = r2;
    r2 = ((u32(*)(u32))func_00140dd0)(r4);
    r4 = r16;
    return ((u32(*)(u32))TASK__kill)(r4);
}

extern "C" u32 func_00139858(...);
extern "C" u32 dk__Obj2D__resetPauseGroup(...);

u32 duplicate_unplaced_0015b780(u32 a0) {
    u32 r4 = a0, r2;
    r4 = (u32)((s32)0u + (15));
    r2 = ((u32(*)(u32))func_00139858)(r4);
    r4 = (u32)((s32)0u + (15));
    return ((u32(*)(u32))dk__Obj2D__resetPauseGroup)(r4);
}

extern "C" u32 dk__Obj2D__hideGroup(...);
extern "C" u32 dk__Obj2D__setPauseGroup(...);

u32 duplicate_unplaced_0015b7a0(u32 a0) {
    u32 r4 = a0, r2;
    r4 = (u32)((s32)0u + (15));
    r2 = ((u32(*)(u32))dk__Obj2D__hideGroup)(r4);
    r4 = (u32)((s32)0u + (15));
    return ((u32(*)(u32))dk__Obj2D__setPauseGroup)(r4);
}

f32 duplicate_unplaced_0015ced0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = (u32)(0x004fu << 16);
    return *(volatile f32*)((u32)r15 + (s32)(14352));
}

f32 duplicate_unplaced_0015cee0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = (u32)(0x004fu << 16);
    return *(volatile f32*)((u32)r15 + (s32)(14356));
}

extern "C" u32 TASK__kill(...);
extern "C" u32 func_0014e098(...);

u32 duplicate_unplaced_001617e8(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (216));
    r2 = ((u32(*)(u32))func_0014e098)(r4);
    r4 = r16;
    return ((u32(*)(u32))TASK__kill)(r4);
}

extern "C" u32 TASK__kill(...);
extern "C" u32 func_0014e0d8(...);

u32 duplicate_unplaced_00161f10(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_0014e0d8)(r4);
    r4 = r16;
    return ((u32(*)(u32))TASK__kill)(r4);
}



extern u8 pad_ports;


extern u8 pad_ports_logical;


extern "C" u32 func_00170888(...);
extern "C" u32 func_001afaf0(...);
extern "C" u32 func_001badd8(...);

u32 duplicate_unplaced_00169148(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_00170888)(r4);
    r2 = ((u32(*)())func_001badd8)();
    r4 = r16;
    return ((u32(*)(u32))func_001afaf0)(r4);
}

extern "C" u32 YS__MESSAGE__Exit(...);
extern "C" u32 func_00197be8(...);
extern "C" u32 YS__MAGIC__ClearAll(...);
extern "C" u32 path_buffer_free_all(...);
extern "C" u32 func_001ba740(...);

u32 duplicate_unplaced_00169308(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())YS__MAGIC__ClearAll)();
    r2 = ((u32(*)())func_001ba740)();
    r2 = ((u32(*)())path_buffer_free_all)();
    r2 = ((u32(*)())func_001bb468)();
    r4 = (u32)((s32)0u + (2));
    r2 = ((u32(*)(u32))YS__MESSAGE__Exit)(r4);
    r2 = ((u32(*)())func_001b83d0)();
    return ((u32(*)())func_00197be8)();
}

extern "C" u32 obj_release_part_8b0(...);
extern "C" u32 func_001a9350(...);

u32 duplicate_unplaced_0016a328(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (1952));
    r2 = ((u32(*)(u32))func_001a9350)(r4);
    r4 = r16;
    return ((u32(*)(u32))obj_release_part_8b0)(r4);
}

extern "C" u32 func_0016bf20(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2YS3OBJ14get_appear_wayEv");
extern "C" u32 func_0016bff0(u32, u32, u32, u32, u32, u32, u32, u32) asm("_ZN2YS3OBJ10get_serialEv");

extern "C" u32 func_001891b8(...);
extern "C" u32 YS__SAVERAM_BATTLE__get_formram(...);
extern u8 saveram_battle;

u32 duplicate_unplaced_0016e130(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r4 + (s32)(0));
    r4 = (u32)&saveram_battle;
    r2 = ((u32(*)(u32,u32))YS__SAVERAM_BATTLE__get_formram)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(4));
    r4 = r2;
    return ((u32(*)(u32,u32))func_001891b8)(r4, r5);
}

extern "C" u32 YS__DATABUFF__Read(...);
extern "C" u32 registry96_add(...);

u32 duplicate_unplaced_0016e8f8(u32 a0) {
    u32 r4 = a0, r2, r15;
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-9176));
    r2 = ((u32(*)(u32))YS__DATABUFF__Read)(r4);
    r4 = r2;
    return ((u32(*)(u32))registry96_add)(r4);
}

extern "C" u32 func_0016e920(...);
extern "C" u32 func_0016f6a0(...);

u32 duplicate_unplaced_0016eb18(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32))func_0016e920)(r4, r5);
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32))func_0016f6a0)(r4, r5);
}

f32 YS__AREADATA__GetCostRatio(u32,u32,u32,u32,u32,u32,u32,u32);

void func_00173120(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00173120: definition moved into src/anon/unit_00171e58.cpp

extern "C" u32 YS__CHANGEFORM__Capture(...);
extern "C" u32 func_001d14a0(...);

u32 duplicate_unplaced_001741e0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))func_001d14a0)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(0));
    r4 = r2;
    return ((u32(*)(u32,u32))YS__CHANGEFORM__Capture)(r4, r5);
}

extern "C" u32 func_00140df0(...);
extern "C" u32 func_00140f10(...);

u32 duplicate_unplaced_00174ba8(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_00140df0)();
    r4 = r2;
    return ((u32(*)(u32))func_00140f10)(r4);
}

extern "C" u32 func_00140df0(...);
extern "C" u32 dk__ObjCamera__setHome(...);

u32 duplicate_unplaced_00174bc8(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_00140df0)();
    r4 = r2;
    return ((u32(*)(u32))dk__ObjCamera__setHome)(r4);
}

extern "C" u32 kn__getCamera(...);  // buffer_get_by_index
extern "C" u32 kn__Camera__getReference(...);  // vec_copy_at96_if_diff
extern u8 ys_trap_obj_result_vec;

u32 duplicate_unplaced_00174d98(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16, r17;
    r17 = r4;
    r4 = (u32)((s32)0u + (1));
    r16 = (u32)&ys_trap_obj_result_vec;
    r2 = ((u32(*)(u32,u32))kn__getCamera)(r4, r5);
    r5 = r16;
    r4 = r2;
    r2 = ((u32(*)(u32,u32))kn__Camera__getReference)(r4, r5);
    *(volatile u32*)((u32)r17 + (s32)(0)) = r16;
    return r2;
}

extern "C" u32 func_001382b8(...);
extern "C" u32 YS__TREASURE__TABLE__GetEvent(...);
extern "C" u32 func_001a8418(...);
extern "C" u32 YS__TREASURE__GetInfoNum(...);  // mod8_of_difference

u32 duplicate_unplaced_001754d0(u32 a0) {
    u32 r4 = a0, r2;
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r2 = ((u32(*)(u32))YS__TREASURE__TABLE__GetEvent)(r4);
    r4 = r2;
    r2 = ((u32(*)(u32))func_001a8418)(r4);
    r2 = ((u32(*)())YS__TREASURE__GetInfoNum)();
    r4 = r2;
    return ((u32(*)(u32))func_001382b8)(r4);
}

// 00176a60: moved to src/yasui/libys/party.cpp

extern "C" u32 func_0016c7d8(...);
extern "C" u32 YS__VM__dtor(...);

// 00177498: moved to src/yasui/libys/party.cpp


u32 duplicate_unplaced_001775f8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = (u32)((s32)0u + (2));
    r16 = r4;
    r2 = ((u32(*)(u32,u32))func_001940f0)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (12));
    r2 = ((u32(*)(u32,u32))func_001940f0)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (22));
    return ((u32(*)(u32,u32))func_001940f0)(r4, r5);
}


u32 duplicate_unplaced_00177638(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = (u32)((s32)0u + (2));
    r16 = r4;
    r2 = ((u32(*)(u32,u32))func_00194108)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (12));
    r2 = ((u32(*)(u32,u32))func_00194108)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (22));
    return ((u32(*)(u32,u32))func_00194108)(r4, r5);
}

extern "C" u32 dk__ObjCamera__destroy(...);
extern "C" u32 YS__UNIT__SetPlayer(...);  // store_global_35ed04
extern "C" u32 YS__INDICATION__end(...);

u32 duplicate_unplaced_001781e8(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))dk__ObjCamera__destroy)(r4);
    r4 = 0u;
    r2 = ((u32(*)(u32))YS__UNIT__SetPlayer)(r4);
    r4 = ((u32*)(u32)r16)[719];
    r2 = ((u32(*)(u32))YS__INDICATION__end)(r4);
    ((u32*)(u32)r16)[719] = 0u;
    return r2;
}

extern "C" u32 YS__PARTY___OVR__dead(...);
extern "C" u32 YS__INDICATION__release_lockon(...);

u32 duplicate_unplaced_00179e18(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2876));
    r2 = ((u32(*)(u32))YS__INDICATION__release_lockon)(r4);
    *(volatile u32*)((u32)r16 + (s32)(2888)) = 0u;
    r4 = r16;
    return ((u32(*)(u32))YS__PARTY___OVR__dead)(r4);
}

extern "C" u32 YS__PLAYER__attach(...);
extern "C" u32 func_00179f10(...);

u32 duplicate_unplaced_00179f58(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_00179f10)(r4);
    r4 = r16;
    return ((u32(*)(u32))YS__PLAYER__attach)(r4);
}

extern "C" u32 kn__Friend__notify_player(...);
extern "C" u32 YS__PARTY___OVR_exec_damage(...);

u32 duplicate_unplaced_0017a1c8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r14, r15, r16;
    r14 = (u32)((s32)0u + (-3));
    r16 = r5;
    r15 = *(volatile u32*)((u32)r4 + (s32)(268));
    r15 = (u32)(r15 & r14);
    *(volatile u32*)((u32)r4 + (s32)(268)) = r15;
    r2 = ((u32(*)(u32,u32))YS__PARTY___OVR_exec_damage)(r4, r5);
    r5 = r16;
    r4 = 0u;
    return ((u32(*)(u32,u32))kn__Friend__notify_player)(r4, r5);
}

extern "C" u32 YS__PARTY___OVR_menu_in(...);
extern "C" u32 YS__PLAYER_COMMAND__close_submenu(...);

u32 duplicate_unplaced_0017a230(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2884));
    r2 = ((u32(*)(u32))YS__PLAYER_COMMAND__close_submenu)(r4);
    r4 = r16;
    return ((u32(*)(u32))YS__PARTY___OVR_menu_in)(r4);
}

extern "C" u32 YS__PARTY___OVR_is_control(...);
extern "C" u32 YS__MISSION__allows_control(...);

// 0017a680: moved to src/yasui/libys/player.cpp

extern "C" u32 func_0016bd60(...);
extern "C" u32 YS__OBJ__prepare_jump_height(...);

u32 duplicate_unplaced_0017a938(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r4 = r5;
    r16 = r5;
    r2 = ((u32(*)(u32,u32))YS__OBJ__prepare_jump_height)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (1));
    return ((u32(*)(u32,u32))func_0016bd60)(r4, r5);
}

extern "C" u32 func_00175af8(...);
extern "C" u32 YS__FRIEND__exec_stun(...);

u32 duplicate_unplaced_0017dc98(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__FRIEND__exec_stun)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00175af8)(r4);
}

extern "C" u32 YS__MOTION__dtor(...);
extern "C" u32 motion_release(...);

u32 duplicate_unplaced_0017eb68(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    u32 (*fp_call4_00180ce0)(u32) = (u32(*)(u32))motion_release;
    r2 = fp_call4_00180ce0(r4);
    r4 = r16;
    u32 (*fp_call4_0017ee68)(u32) = (u32(*)(u32))YS__MOTION__dtor;
    r2 = fp_call4_0017ee68(r4);
    return r2;
}

extern "C" u32 YS__MOTION__dtor(...);
extern "C" u32 motion_release(...);

u32 duplicate_unplaced_0017eb98(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    u32 (*fp_call4_00180ce0)(u32) = (u32(*)(u32))motion_release;
    r2 = fp_call4_00180ce0(r4);
    r4 = r16;
    u32 (*fp_call4_0017ee68)(u32) = (u32(*)(u32))YS__MOTION__dtor;
    r2 = fp_call4_0017ee68(r4);
    return r2;
}

extern "C" u32 YS__MOTION__id_to_num(...);
extern "C" u32 YS__MOTION__start_id(...);
extern "C" u32 ys_motion_get_motion_data(...);

u32 duplicate_unplaced_001805a8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__MOTION__id_to_num)(r4, r5);
    r4 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32))YS__MOTION__start_id)(r4, r5);
    r4 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32))ys_motion_get_motion_data)(r4, r5);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

extern "C" u32 YS__OBJ___OVR_leave_req(...);
extern "C" u32 func_001dc920(...);

// 001855a0: moved to src/anon/unit_00183088.cpp

extern u8 save_data;


extern "C" u32 func_00105110(...);
extern "C" u32 YS__VACUUM__dtor(...);

void func_00190000(u32 a0);  // 0x00190000: definition moved into src/anon/unit_0018f140.cpp

extern "C" u32 func_00190208(...);

u32 obj_first_target_is_active(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001906c0: definition moved into src/anon/unit_001900d0.cpp

f32 duplicate_unplaced_00191c20(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = (u32)(0x01c6u << 16);
    return *(volatile f32*)((u32)r15 + (s32)(6504));
}

f32 duplicate_unplaced_00191c40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = (u32)(0x01c6u << 16);
    return *(volatile f32*)((u32)r15 + (s32)(6508));
}

extern "C" u32 func_001708f8(...);
extern "C" u32 YS__MESSAGE__Set(...);
extern "C" u32 YS__MESSAGE__GetFilename(...);

u32 duplicate_unplaced_00192290(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r5;
    r2 = ((u32(*)(u32,u32))YS__MESSAGE__GetFilename)(r4, r5);
    r4 = r2;
    r5 = (u32)((s32)0u + (-1));
    r2 = ((u32(*)(u32,u32))func_001708f8)(r4, r5);
    r4 = r16;
    r5 = r2;
    return ((u32(*)(u32,u32))YS__MESSAGE__Set)(r4, r5);
}

// 00192fb8: moved to src/yasui/libys/message.cpp

extern "C" u32 YS__OBJ___OVR_leave(...);
extern "C" u32 func_001dc878(...);

u32 duplicate_unplaced_00195f88(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2548));
    r2 = ((u32(*)(u32))func_001dc878)(r4);
    r4 = r16;
    return ((u32(*)(u32))YS__OBJ___OVR_leave)(r4);
}

extern u8 D_0032da20;


extern "C" u32 func_00197c90(...);
extern "C" u32 YS__RECOV__Exec(...);
extern "C" u32 YS__OBJ__LeaveAll(...);

u32 duplicate_unplaced_00197738(u32 a0) {
    u32 r4 = a0, r2;
    r4 = (u32)((s32)0u + (2000));
    r2 = ((u32(*)(u32))YS__OBJ__LeaveAll)(r4);
    r2 = ((u32(*)())func_00197c90)();
    r4 = (u32)((s32)0u + (11));
    return ((u32(*)(u32))YS__RECOV__Exec)(r4);
}

extern "C" u32 func_001b9c28(...);

u32 duplicate_unplaced_00197760(u32 a0) {
    u32 r4 = a0, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32))func_001b9c28)(r4);
    r4 = (u32)((s32)0u + (1));
    return ((u32(*)(u32))func_001b9c28)(r4);
}

extern "C" u32 func_001b9c58(...);

u32 duplicate_unplaced_00197780(u32 a0) {
    u32 r4 = a0, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32))func_001b9c58)(r4);
    r4 = (u32)((s32)0u + (1));
    return ((u32(*)(u32))func_001b9c58)(r4);
}

extern u8 ys_unit_group_pool;


u32 byte48_ge100(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0019a9e0: definition moved into src/anon/unit_00199688.cpp

extern "C" u32 func_0016a070(...);
extern "C" u32 func_0019c898(...);

u32 duplicate_unplaced_0019c8a8(u32 a0) {
    u32 r4 = a0, r2;
    u32 (*fp_call0_0016a070)() = (u32(*)())func_0016a070;
    r2 = fp_call0_0016a070();
    r4 = r2;
    u32 (*fp_call4_0019c898)(u32) = (u32(*)(u32))func_0019c898;
    r2 = fp_call4_0019c898(r4);
    return r2;
}

extern "C" u32 func_00190128(...);
extern "C" u32 func_0019ca20(...);

u32 duplicate_unplaced_0019c8d0(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (4));
    r2 = ((u32(*)(u32))func_00190128)(r4);
    *(volatile u32*)((u32)r16 + (s32)(24)) = 0u;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(32)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(44)) = 0u;
    r2 = ((u32(*)(u32))func_0019ca20)(r4);
    r14 = (u32)(0x0035u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(1092));
    if (r15 == 0u) r15 = r16;
    *(volatile u32*)((u32)r14 + (s32)(1092)) = r15;
    return r2;
}

extern "C" u32 func_00190128(...);
extern "C" u32 func_0019ca20(...);

u32 duplicate_unplaced_0019c920(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    *(volatile u32*)((u32)r4 + (s32)(0)) = 0u;
    r16 = r4;
    r4 = (u32)((s32)r4 + (4));
    r2 = ((u32(*)(u32))func_00190128)(r4);
    *(volatile u32*)((u32)r16 + (s32)(24)) = 0u;
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(32)) = 0u;
    *(volatile u32*)((u32)r16 + (s32)(44)) = 0u;
    r2 = ((u32(*)(u32))func_0019ca20)(r4);
    r14 = (u32)(0x0035u << 16);
    r15 = *(volatile u32*)((u32)r14 + (s32)(1092));
    if (r15 == 0u) r15 = r16;
    *(volatile u32*)((u32)r14 + (s32)(1092)) = r15;
    return r2;
}

extern "C" u32 YS__RECOM__init(...);

u32 duplicate_unplaced_0019d720(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))recom_end_effect)(r4);
    r4 = r16;
    return ((u32(*)(u32))YS__RECOM__init)(r4);
}

extern "C" u32 YS__SHEET__load(...);
extern "C" u32 YS__SHEET__save(...);

u32 duplicate_unplaced_001a1460(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__SHEET__save)(r4, r5);
    r4 = r16;
    r5 = 0u;
    return ((u32(*)(u32,u32))YS__SHEET__load)(r4, r5);
}

u32 YS__SHEET__is_attack_max(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a2758: definition moved into src/anon/unit_0019fb70.cpp

u32 YS__SHEET__is_wisdom_max(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a2778: definition moved into src/anon/unit_0019fb70.cpp

u32 YS__SHEET__is_defence_max(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a2798: definition moved into src/anon/unit_0019fb70.cpp

u32 YS__SHEET__is_ap_max(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a27b8: definition moved into src/anon/unit_0019fb70.cpp

u32 YS__SHEET__get_level(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001a27d8: definition moved into src/anon/unit_0019fb70.cpp

extern "C" u32 YS__ITEM_TABLE__Get(...);  // table24_find_by_id
extern "C" u32 YS__COMMAND_ELEM__Get(...);

u32 duplicate_unplaced_001a3868(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())YS__ITEM_TABLE__Get)();
    r4 = (u32)(*(u16*)((u32)r2 + (s32)(16)));
    return ((u32(*)(u32))YS__COMMAND_ELEM__Get)(r4);
}

extern "C" u32 func_00170950(...);
extern "C" u32 ryj__PAX__ensure(...);
extern "C" u32 ryj__PAX__kill_all(...);
extern u8 D_01c6cae0;

u32 duplicate_unplaced_001a3b08(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = (u32)&D_01c6cae0;
    r4 = r16;
    r2 = ((u32(*)(u32))ryj__PAX__kill_all)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))ryj__PAX__ensure)(r4);
    r15 = (u32)(0x01c7u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-13572));
    return ((u32(*)(u32))func_00170950)(r4);
}

extern u8 magic_mp_drive_bits;


extern "C" u32 func_001a6598(...);
extern u8 magic_mp_drive_bits;


extern "C" u32 YS__HISTORY__set(...);
extern u8 fieldobj_mark_history;

u32 duplicate_unplaced_001a6c38(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_0016bff0)();
    r4 = (u32)&fieldobj_mark_history;
    r5 = r2;
    return ((u32(*)(u32,u32))YS__HISTORY__set)(r4, r5);
}

extern u8 fieldobj_mark_history;

u32 duplicate_unplaced_001a6c60(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    u32 (*fp_call0_0016bff0)() = (u32(*)())func_0016bff0;
    r2 = fp_call0_0016bff0();
    r4 = (u32)&fieldobj_mark_history;
    r5 = r2;
    u32 (*fp_call4_00195700)(u32, u32) = (u32(*)(u32,u32))idset_group_contains;
    r2 = fp_call4_00195700(r4, r5);
    return r2;
}

extern "C" u32 idset_group_contains(...);
extern u8 menuflag_bits;


extern "C" u32 YS__OBJ__can_decide(...);
extern "C" u32 YS__COMMAND_ELEM__Get(...);

u32 duplicate_unplaced_001a74f8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r14, r15;
    u32 (*fp_call0_001b8e88)() = (u32(*)())YS__COMMAND_ELEM__Get;
    r2 = fp_call0_001b8e88();
    r14 = (u32)(0x01c7u << 16);
    r5 = r2;
    r15 = *(volatile u32*)((u32)r14 + (s32)(-13448));
    *(volatile u32*)((u32)r15 + (s32)(2480)) = 0u;
    r4 = *(volatile u32*)((u32)r14 + (s32)(-13448));
    u32 (*fp_call4_0019c218)(u32, u32) = (u32(*)(u32,u32))YS__OBJ__can_decide;
    r2 = fp_call4_0019c218(r4, r5);
    return r2;
}

extern "C" u32 sys_table_set_item_stat(...);



extern "C" u32 get_data_1c7cc10(...);  // get_data_1c7cc10


extern "C" u32 func_0016e920(...);

u32 func_001a8b68(u32 a0);  // 0x001a8b68: definition moved into src/anon/unit_001a8618.cpp

extern "C" u32 func_0016e920(...);
extern "C" u32 get_data_1c7cc10(...);  // get_data_1c7cc10
extern "C" u32 get_bits5_at(...);  // get_bits5_at

u32 func_001a8c10(u32 a0);  // 0x001a8c10: definition moved into src/anon/unit_001a8618.cpp

extern "C" u32 YS__MEMBER__is_fix(...);
extern "C" u32 YS__MEMBER__find_index(...);

u32 func_001a90a8(u32 a0, u32 a1);  // 0x001a90a8: definition moved into src/anon/unit_001a8618.cpp


extern "C" u32 YS__MEMBER__PartToMemberPart(...);  // arg_map_0_1_2

u32 duplicate_unplaced_001a90f0(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())YS__MEMBER__PartToMemberPart)();
    r4 = r2;
    return ((u32(*)(u32))sysdata_get_u16_entry)(r4);
}

extern u8 saveflag_bits;


extern "C" u32 sceCdSync(...);
extern "C" u32 sceCdDiskReady(...);
extern "C" u32 sceCdBreak(...);

u32 duplicate_unplaced_001ae650(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())sceCdBreak)();
    r4 = 0u;
    r2 = ((u32(*)(u32))sceCdSync)(r4);
    r4 = 0u;
    return ((u32(*)(u32))sceCdDiskReady)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_001af210(...);

void func_001af3e0(u32 a0);  // 0x001af3e0: definition moved into src/anon/unit_001ada38.cpp

extern "C" u32 func_001708f8(...);
extern "C" u32 YS__GAMEOVER__get_motion(...);

u32 duplicate_unplaced_001af778(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r15 = (u32)(0x0035u << 16);
    r5 = (u32)((s32)0u + (-1));
    r16 = r4;
    r4 = *(volatile u32*)((u32)r15 + (s32)(3564));
    r2 = ((u32(*)(u32,u32))func_001708f8)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(48));
    r4 = r16;
    *(volatile u32*)((u32)r16 + (s32)(4)) = r2;
    r2 = ((u32(*)(u32,u32))YS__GAMEOVER__get_motion)(r4, r5);
    *(volatile u32*)((u32)r16 + (s32)(52)) = r2;
    return r2;
}

extern "C" u32 func_00106420(...);
extern "C" u32 YS__VOICE__stop(...);
extern u8 ys_voice_vtable;

u32 duplicate_unplaced_001b01d8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_voice_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__VOICE__stop)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_0016bd60(...);
extern "C" u32 YS__OBJ__prepare_jump_height(...);

u32 duplicate_unplaced_001b27c0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r4 = r5;
    r16 = r5;
    r2 = ((u32(*)(u32,u32))YS__OBJ__prepare_jump_height)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (20));
    return ((u32(*)(u32,u32))func_0016bd60)(r4, r5);
}

extern "C" u32 func_0016bd60(...);
extern "C" u32 YS__OBJ__prepare_jump_height(...);

u32 duplicate_unplaced_001b2c18(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r4 = r5;
    r16 = r5;
    r2 = ((u32(*)(u32,u32))YS__OBJ__prepare_jump_height)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (20));
    return ((u32(*)(u32,u32))func_0016bd60)(r4, r5);
}

ObjCommon_001050c8* func_001050c8(void);
extern "C" u32 dk__ObjOcc__init(...);

u32 duplicate_unplaced_001b2f10(u32 a0) {
    u32 r4 = a0, r2, r14, r15;
    r15 = (u32)((s32)0u + (1));
    r14 = (u32)(0x01d5u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-29552)) = r15;
    r2 = ((u32(*)())func_001050c8)();
    r4 = r2;
    return ((u32(*)(u32))dk__ObjOcc__init)(r4);
}

extern "C" u32 func_001d20a8(...);

u32 duplicate_unplaced_001b5c78(u32 a0) {
    u32 r4 = a0, r2, r16, r17;
    r16 = (u32)((s32)r4 + (104));
    r4 = r16;
    r17 = *(volatile u32*)((u32)r16 + (s32)(44));
    r2 = ((u32(*)(u32))YS__COMBOCOUNTER__reset)(r4);
    r4 = r16;
    r2 = ((u32(*)(u32))func_001d20a8)(r4);
    r2 = r17;
    return r2;
}

u32 func_001b8fd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001b8fd8: definition moved into src/anon/unit_001b87a0.cpp

extern "C" u32 func_001a36e0(...);
extern "C" u32 YS__ITEM_TABLE__Get(...);  // table24_find_by_id
extern "C" u32 YS__COMMAND_ELEM__Get(...);

u32 duplicate_unplaced_001b90c8(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_001a36e0)();
    r4 = r2;
    r2 = ((u32(*)(u32))YS__ITEM_TABLE__Get)(r4);
    r4 = (u32)(*(u16*)((u32)r2 + (s32)(16)));
    return ((u32(*)(u32))YS__COMMAND_ELEM__Get)(r4);
}

extern "C" u32 TASK_MANAGER__execAllTasks(...);
extern "C" u32 YS__EFFECT__Exec(...);

u32 duplicate_unplaced_001b92d0(u32 a0) {
    u32 r4 = a0, r2, r15;
    u32 (*fp_call0_001a3c88)() = (u32(*)())YS__EFFECT__Exec;
    r2 = fp_call0_001a3c88();
    r15 = (u32)(0x0035u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(4628));
    u32 (*fp_call4_001029e8)(u32) = (u32(*)(u32))TASK_MANAGER__execAllTasks;
    r2 = fp_call4_001029e8(r4);
    return r2;
}

extern "C" u32 YS__ITEM_EFFECT__end(...);
extern "C" u32 func_003204c8(...);
extern u8 D_01d48de0;

u32 duplicate_unplaced_001ba310(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__ITEM_EFFECT__end)(r4, r5);
    r5 = r16;
    r4 = (u32)&D_01d48de0;
    return ((u32(*)(u32,u32))func_003204c8)(r4, r5);
}

extern "C" u32 YS__SIGNAL__Call(...);
extern "C" u32 YS__MISSION__PostEnd(...);

u32 duplicate_unplaced_001bb858(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))YS__MISSION__PostEnd)(r4, r5);
    r2 = ((u32(*)())func_001bb468)();
    r5 = r16;
    r4 = (u32)((s32)0u + (15));
    return ((u32(*)(u32,u32))YS__SIGNAL__Call)(r4, r5);
}

extern "C" u32 func_001bb4a0(...);
extern "C" u32 func_001bbcb0(...);
extern "C" u32 is_byte8_eq30(...);

// 001bc090: moved to src/yasui/libys/mission.cpp

extern "C" u32 YS__PLAYER_COMMAND__close_all(...);

u32 duplicate_unplaced_001bdc18(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (2496));
    r2 = ((u32(*)(u32))YS__SPECIAL_COMMAND__reset)(r4);
    r4 = r16;
    return ((u32(*)(u32))YS__PLAYER_COMMAND__close_all)(r4);
}

extern "C" u32 func_00190128(...);

u32 duplicate_unplaced_001bde58(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_001bc688)(r4);
    r16 = (u32)((s32)r16 + (12));
    r4 = r16;
    return ((u32(*)(u32))func_00190128)(r4);
}

extern "C" void func_001bc688(...);
extern "C" u32 YS__FIELD_COMMAND__set_side(...);
extern "C" u32 func_002ba2e8(...);

u32 duplicate_unplaced_001be4b0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r14;
    r5 = (u32)((s32)0u + (6));
    r14 = *(volatile u32*)((u32)r4 + (s32)(2724));
    if (r14 != 0u) r5 = 0u;
    r2 = ((u32(*)(u32,u32))YS__FIELD_COMMAND__set_side)(r4, r5);
    r4 = (u32)((s32)0u + (20));
    r5 = 0u;
    return ((u32(*)(u32,u32))func_002ba2e8)(r4, r5);
}

extern "C" u32 func_001bc778(...);
extern "C" u32 YS__COMMAND_MENU__make(...);
extern u8 D_00351248;

u32 duplicate_unplaced_001bf0c8(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = (u32)((s32)r4 + (1428));
    r4 = r16;
    r2 = ((u32(*)(u32,u32))func_001bc778)(r4, r5);
    r4 = r16;
    r5 = (u32)&D_00351248;
    return ((u32(*)(u32,u32))YS__COMMAND_MENU__make)(r4, r5);
}

extern u8 ys_attack_check_slot_bits;


extern "C" u32 func_001c0cd8(...);
extern "C" u32 YS__OBJ__attach(...);


extern "C" u32 request_pool_block64(...);  // request_pool_block64
extern u8 ys_selector_entries;


extern "C" u32 index_pool_free(...);
extern "C" u32 list_unlink_off36(...);

u32 duplicate_unplaced_001c1890(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(28));
    r5 = r16;
    r4 = (u32)((s32)r4 + (12));
    u32 (*fp_call4_003208a8)(u32, u32) = (u32(*)(u32,u32))list_unlink_off36;
    r2 = fp_call4_003208a8(r4, r5);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    r5 = r16;
    r4 = (u32)((s32)r4 + (20));
    u32 (*fp_call4_001db8b8)(u32, u32) = (u32(*)(u32,u32))index_pool_free;
    r2 = fp_call4_001db8b8(r4, r5);
    return r2;
}

extern "C" u32 YS__OBJ___OVR_exec(...);  // to_16a950
extern "C" u32 YS__MASSEFFECT__MANAGER__exec(...);

u32 duplicate_unplaced_001c2578(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__OBJ___OVR_exec)(r4);
    r4 = *(volatile u32*)((u32)r16 + (s32)(2548));
    return ((u32(*)(u32))YS__MASSEFFECT__MANAGER__exec)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YS__OBJ___OVR_leave_req(...);
extern "C" u32 YS__MASSEFFECT__MANAGER__dtor(...);

// 001c25a0: moved to src/anon/unit_001c0638.cpp
u32 YS__MASSOBJ___OVR_leave_req(u32 a0);

extern "C" u32 YS__STATUS__IsFreeAbility(...);

u32 YS__ABILITY__get_level(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x001c3618: definition moved into src/anon/unit_001c2b58.cpp

extern "C" u32 YS__OBJ___OVR_exec(...);  // to_16a950
extern "C" u32 YS__MASSEFFECT__MANAGER__exec_zsort(...);

u32 duplicate_unplaced_001c6ee8(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__OBJ___OVR_exec)(r4);
    r4 = *(volatile u32*)((u32)r16 + (s32)(2548));
    return ((u32(*)(u32))YS__MASSEFFECT__MANAGER__exec_zsort)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_001a4e30(...);
extern u8 ys_prize_mu_vtable;

u32 duplicate_unplaced_001c7c68(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_mu_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(7576)) = 0u;
    r2 = ((u32(*)(u32))func_001a4e30)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_0016bd60(...);
extern "C" u32 YS__OBJ__prepare_jump_height(...);

u32 duplicate_unplaced_001c90c0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r4 = r5;
    r16 = r5;
    r2 = ((u32(*)(u32,u32))YS__OBJ__prepare_jump_height)(r4, r5);
    r4 = r16;
    r5 = (u32)((s32)0u + (20));
    return ((u32(*)(u32,u32))func_0016bd60)(r4, r5);
}

extern "C" u32 func_0017e668(...);

u32 duplicate_unplaced_001c9d88(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_001a8b68)();
    r4 = r2;
    r2 = ((u32(*)(u32))func_0017e668)(r4);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_001a4e30(...);
extern u8 ys_prize_kind7_vtable;

u32 duplicate_unplaced_001ca718(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_kind7_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(8040)) = 0u;
    r2 = ((u32(*)(u32))func_001a4e30)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_001a4e30(...);
extern u8 ys_prize_po_vtable;

u32 duplicate_unplaced_001cbbf8(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_po_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(8164)) = 0u;
    r2 = ((u32(*)(u32))func_001a4e30)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_001a4e30(...);
extern u8 ys_prize_ca_vtable;

u32 duplicate_unplaced_001cc0e8(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_ca_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(8272)) = 0u;
    r2 = ((u32(*)(u32))func_001a4e30)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_001a4e30(...);
extern u8 ys_prize_tt_vtable;

u32 duplicate_unplaced_001cced8(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_tt_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(8384)) = 0u;
    r2 = ((u32(*)(u32))func_001a4e30)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 YS__OBJ___OVR_leave_req(...);
extern "C" u32 YS__CROWDOBJ__dec_child(...);

u32 duplicate_unplaced_001ce458(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = *(volatile u32*)((u32)r4 + (s32)(2548));
    r2 = ((u32(*)(u32))YS__CROWDOBJ__dec_child)(r4);
    r4 = r16;
    return ((u32(*)(u32))YS__OBJ___OVR_leave_req)(r4);
}

extern "C" u32 get_data_1c7cc10(...);  // get_data_1c7cc10


extern "C" u32 YS__PLAYER___OVR_leave_req(...);
extern "C" u32 YS__STDOBJ__reset_special_command(...);

u32 duplicate_unplaced_001d0200(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))YS__STDOBJ__reset_special_command)(r4);
    r4 = r16;
    return ((u32(*)(u32))YS__PLAYER___OVR_leave_req)(r4);
}

extern "C" u32 YS__LOCKON__release(...);

u32 duplicate_unplaced_001d07e0(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r16 = r4;
    r4 = (u32)((s32)r4 + (2932));
    r2 = ((u32(*)(u32))func_001d2710)(r4);
    r4 = ((u32*)(u32)r16)[720];
    r2 = ((u32(*)(u32))YS__LOCKON__release)(r4);
    r15 = ((u32*)(u32)r16)[67];
    r14 = (u32)(0x0020u << 16);
    r15 = (u32)(r15 | r14);
    ((u32*)(u32)r16)[67] = r15;
    return r2;
}

extern "C" u32 dk__INFORMATION__closeCounter(...);
extern "C" u32 YS__MISSION2D__clear_flag4(...);

u32 YS__MISSION_COUNT__deactivate(u32 a0);  // 0x001d1ae8: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 dk__INFORMATION__closeCounter(...);
extern "C" u32 YS__MISSION2D__clear_flag4(...);

u32 YS__MISSION_COUNT__limit_deactivate(u32 a0);  // 0x001d1b28: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 dk__INFORMATION__closeMissionGauge(...);
extern "C" u32 YS__MISSION2D__clear_flag4(...);

u32 YS__MISSION_GAUGE__deactivate(u32 a0);  // 0x001d1d68: definition moved into src/anon/unit_001d14e0.cpp

extern "C" u32 func_00106420(...);
extern "C" u32 func_001d2210(...);
extern u8 ys_combocounter_vtable;

u32 duplicate_unplaced_001d2070(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&ys_combocounter_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_001d2210)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 func_001a4e30(...);
extern u8 ys_prize_tr_vtable;

u32 duplicate_unplaced_001d28f0(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_tr_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(9832)) = 0u;
    r2 = ((u32(*)(u32))func_001a4e30)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 YS__MISSION_COUNT__set(...);


extern "C" u32 func_00105110(...);
extern "C" u32 func_001a4e30(...);
extern u8 ys_prize_colosseum_vtable;

u32 duplicate_unplaced_001d74f8(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_colosseum_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(10212)) = 0u;
    r2 = ((u32(*)(u32))func_001a4e30)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 dk__INFORMATION__closeHiTimer(...);
extern "C" u32 YS__MISSION2D__clear_flag4(...);

u32 YS__MISSION_WATCH__deactivate(u32 a0);  // 0x001d7c90: definition moved into src/anon/unit_001d7458.cpp

extern "C" u32 YS__MISSION__init_mission2d(...);


extern "C" u32 YS__MISSION__init_mission2d(...);


extern "C" u32 YS__MISSION__init_mission2d(...);


extern "C" u32 YS__OBJ___OVR_leave_req(...);
extern "C" u32 func_001dc920(...);

u32 YS__OBJ__VTABLE_JIGSAWPIECE__leave_req(u32 a0);  // 0x001da158: definition moved into src/anon/unit_001d9d00.cpp

extern "C" u32 func_00105110(...);
extern "C" u32 func_001a4e30(...);
extern u8 ys_prize_kind16_vtable;

u32 duplicate_unplaced_001da278(u32 a0) {
    u32 r4 = a0, r2, r14, r15, r16;
    r15 = (u32)&ys_prize_kind16_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r14 = (u32)(0x0035u << 16);
    r16 = r4;
    *(volatile u32*)((u32)r14 + (s32)(10592)) = 0u;
    r2 = ((u32(*)(u32))func_001a4e30)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00105110)(r4);
}

extern "C" u32 func_001dc9e0(...);
extern "C" u32 pppPartMngGetPos(...);

u32 duplicate_unplaced_001dc5f8(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_001dc9e0)(r4);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    return ((u32(*)(u32))pppPartMngGetPos)(r4);
}

extern "C" u32 func_001dc9e0(...);
extern "C" u32 pppPartMngGetScl(...);

u32 duplicate_unplaced_001dc620(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_001dc9e0)(r4);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    return ((u32(*)(u32))pppPartMngGetScl)(r4);
}

extern "C" u32 func_001dc9e0(...);
extern "C" u32 pppPartMngGetAng(...);

u32 duplicate_unplaced_001dc648(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_001dc9e0)(r4);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    return ((u32(*)(u32))pppPartMngGetAng)(r4);
}

extern "C" u32 func_001dc9e0(...);
extern "C" u32 pppPartMngGetCol(...);

u32 duplicate_unplaced_001dc670(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_001dc9e0)(r4);
    r4 = *(volatile u32*)((u32)r16 + (s32)(28));
    return ((u32(*)(u32))pppPartMngGetCol)(r4);
}

extern "C" u32 func_001dc9e0(...);
extern "C" u32 func_001e2c78(...);

u32 duplicate_unplaced_001dc7e8(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_001dc9e0)(r4);
    r4 = ((u32*)(u32)r16)[7];
    r2 = ((u32(*)(u32))func_001e2c78)(r4);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

extern "C" u32 func_001dc9e0(...);
extern "C" u32 pppPartMngIsWaiting(...);

u32 duplicate_unplaced_001dc9f0(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))func_001dc9e0)(r4);
    r4 = ((u32*)(u32)r16)[7];
    r2 = ((u32(*)(u32))pppPartMngIsWaiting)(r4);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}

extern "C" u32 entry64_by_field32(...);  // entry64_by_field32
extern "C" u32 ryj_xlaser_parts_add(...);

u32 duplicate_unplaced_001e0f90(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))entry64_by_field32)(r4, r5);
    r15 = (u32)(0x0035u << 16);
    r5 = r2;
    r4 = ((u32*)(u32)r15)[2804];
    r2 = ((u32(*)(u32,u32))ryj_xlaser_parts_add)(r4, r5);
    r15 = (u32)((s32)0u + (5));
    ((u32*)(u32)r16)[10] = 0u;
    ((u32*)(u32)r16)[9] = r15;
    return r2;
}

extern "C" u32 sceGsSyncPath(...);
extern "C" u32 sceDmaSend(...);
extern u8 ppp_gs_test1_alpha_greater_packet;

u32 duplicate_unplaced_0020f118(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r4 = 0u;
    r5 = 0u;
    u32 (*fp_call4_002f25a0)(u32, u32) = (u32(*)(u32,u32))sceGsSyncPath;
    r2 = fp_call4_002f25a0(r4, r5);
    r15 = (u32)(0x0036u << 16);
    r5 = (u32)&ppp_gs_test1_alpha_greater_packet;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-28216));
    u32 (*fp_call4_002f3918)(u32, u32) = (u32(*)(u32,u32))sceDmaSend;
    r2 = fp_call4_002f3918(r4, r5);
    return r2;
}

extern "C" u32 sceGsSyncPath(...);
extern "C" u32 sceDmaSend(...);
extern u8 ppp_gs_test1_zbuffer_only_packet;

u32 duplicate_unplaced_0020f150(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r4 = 0u;
    r5 = 0u;
    u32 (*fp_call4_002f25a0)(u32, u32) = (u32(*)(u32,u32))sceGsSyncPath;
    r2 = fp_call4_002f25a0(r4, r5);
    r15 = (u32)(0x0036u << 16);
    r5 = (u32)&ppp_gs_test1_zbuffer_only_packet;
    r4 = *(volatile u32*)((u32)r15 + (s32)(-28216));
    u32 (*fp_call4_002f3918)(u32, u32) = (u32(*)(u32,u32))sceDmaSend;
    r2 = fp_call4_002f3918(r4, r5);
    return r2;
}

extern "C" u32 func_0014a4b0(...);

u32 duplicate_unplaced_00226d88(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_0014a4b0)();
    r4 = 0u;
    return ((u32(*)(u32))func_00138480)(r4);
}


extern "C" u32 dk__Sprite3D__update(...);
extern "C" u32 sa__MUSICAL_COMBO__updateGauge(...);

u32 duplicate_unplaced_00229d68(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))sa__MUSICAL_COMBO__updateGauge)(r4);
    r4 = r16;
    return ((u32(*)(u32))dk__Sprite3D__update)(r4);
}

extern "C" u32 dk__Sprite3D__update(...);
extern "C" u32 sa__MUSICAL_INPUT__updateGauge(...);

u32 duplicate_unplaced_0022acd0(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))sa__MUSICAL_INPUT__updateGauge)(r4);
    r4 = r16;
    return ((u32(*)(u32))dk__Sprite3D__update)(r4);
}

extern "C" u32 func_00105110(...);
extern "C" u32 YI__IMAGE_FREEZE__dtor(...);  // set_vtbl_36eac8_then_call
extern "C" u32 YI__LAYOUT__dtor(...);  // set_vtbl_36eae8_then_call
extern "C" u32 func_0023f848(...);

// 0022b968: moved to src/sasa/musical_2d.cpp (linked unit)

extern "C" u32 TASK__kill(...);
extern "C" u32 sa__EVENT__request_end(...);

u32 duplicate_unplaced_0022be28(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = r4;
    r4 = 0u;
    r2 = ((u32(*)(u32))sa__EVENT__request_end)(r4);
    r4 = r16;
    return ((u32(*)(u32))TASK__kill)(r4);
}

extern "C" u32 sceDmaGetChan(...);
extern "C" u32 sceDmaSend(...);
extern u8 yi_image_upload_header1;

u32 duplicate_unplaced_002367a0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r4 = (u32)((s32)0u + (2));
    r2 = ((u32(*)(u32,u32))sceDmaGetChan)(r4, r5);
    r5 = (u32)&yi_image_upload_header1;
    r4 = r2;
    return ((u32(*)(u32,u32))sceDmaSend)(r4, r5);
}

extern "C" u32 sceGsExecLoadImage(...);

u32 duplicate_unplaced_002368b0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r5 = *(volatile u32*)((u32)r4 + (s32)(56));
    r4 = (u32)((s32)r4 + (64));
    r2 = ((u32(*)(u32,u32))sceGsExecLoadImage)(r4, r5);
    r5 = *(volatile u32*)((u32)r16 + (s32)(60));
    r16 = (u32)((s32)r16 + (160));
    r4 = r16;
    return ((u32(*)(u32,u32))sceGsExecLoadImage)(r4, r5);
}

extern "C" u32 func_00106420(...);
extern "C" u32 YI__IMAGE_FREEZE__free_images(...);
extern u8 yi_image_freeze_vtable;

u32 duplicate_unplaced_00236a18(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&yi_image_freeze_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YI__IMAGE_FREEZE__free_images)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}


extern "C" u32 func_00106420(...);
extern "C" u32 func_00237238(...);
extern u8 yi_sequence_vtable;

u32 duplicate_unplaced_00239898(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&yi_sequence_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))func_00237238)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 YI__SEQUENCE__UpdateActive(...);

u32 func_0023a918(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023a918: definition moved into src/anon/unit_00239988.cpp





extern "C" u32 func_00106420(...);
extern "C" u32 YI__LAYOUT__free_sequences(...);
extern u8 yi_layout_vtable;

u32 duplicate_unplaced_0023c0c0(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&yi_layout_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))YI__LAYOUT__free_sequences)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_0023c598(...);
extern "C" u32 YI__LAYOUT__ChangeNumber(...);

u32 duplicate_unplaced_0023c6f8(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r2 = ((u32(*)(u32))YI__LAYOUT__ChangeNumber)(r4);
    r15 = (u32)((s32)0u + (1));
    *(volatile u32*)((u32)r16 + (s32)(56)) = r15;
    r4 = r16;
    return ((u32(*)(u32))func_0023c598)(r4);
}


extern "C" u32 Tz__MenuObj__DestroyObj(...);

void menu_obj_destroy_once(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0023d7c8: definition moved into src/anon/unit_0023d260.cpp

extern "C" u32 kn__ModelObj__setDefaultTexanm(...);





extern "C" u32 func_00106420(...);
extern "C" u32 layfile_release(...);
extern u8 tz_lay_file_vtable;

u32 duplicate_unplaced_0023f870(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r15 = (u32)&tz_lay_file_vtable;
    *(volatile u32*)((u32)r4 + (s32)(0)) = r15;
    r16 = r4;
    r2 = ((u32(*)(u32))layfile_release)(r4);
    r4 = r16;
    return ((u32(*)(u32))func_00106420)(r4);
}

extern "C" u32 func_001708f8(...);
extern "C" u32 func_0023fa08(...);

u32 duplicate_unplaced_0023fa90(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r16 = r4;
    r4 = r5;
    r5 = (u32)((s32)0u + (-1));
    r2 = ((u32(*)(u32,u32))func_001708f8)(r4, r5);
    r4 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32))func_0023fa08)(r4, r5);
    r15 = (u32)((s32)0u + (1));
    *(volatile u8*)((u32)r16 + (s32)(24)) = (u8)r15;
    return r2;
}

extern "C" u32 Tz__McSys__randomize_buffer(...);
extern "C" u32 SysDataKH2__Init(...);

u32 duplicate_unplaced_002421c0(u32 a0) {
    u32 r4 = a0, r2, r16;
    r16 = *(volatile u32*)((u32)r4 + (s32)(4));
    r2 = ((u32(*)(u32))Tz__McSys__randomize_buffer)(r4);
    r4 = r16;
    return ((u32(*)(u32))SysDataKH2__Init)(r4);
}

extern "C" u32 submenu_request_menu_by_id(...);
extern "C" u32 submenu_find_index(...);

u32 duplicate_unplaced_002430b0(u32 a0) {
    u32 r4 = a0, r2, r14;
    r14 = (u32)(0x0036u << 16);
    *(volatile u32*)((u32)r14 + (s32)(-4896)) = r4;
    r2 = ((u32(*)(u32))submenu_find_index)(r4);
    r4 = r2;
    return ((u32(*)(u32))submenu_request_menu_by_id)(r4);
}

extern "C" u32 func_001a6d08(...);

u32 duplicate_unplaced_00246968(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    u32 (*fp_call4_00246868)(u32) = (u32(*)(u32))heco_get_pos_table;
    r2 = fp_call4_00246868(r4);
    r15 = (u32)((s32)0u + (36));
    r16 = (u32)((s32)r16 * (s32)r15);
    r16 = (u32)(r16 + r2);
    r4 = (u32)(s32)(*(s8*)((u32)r16 + (s32)(28)));
    u32 (*fp_call4_001a6d08)(u32) = (u32(*)(u32))func_001a6d08;
    r2 = fp_call4_001a6d08(r4);
    return r2;
}

extern "C" u32 Tz__MenuUtil__GetLaySeq(...);
extern u8 D_00372348;
extern u8 D_00372380;


extern "C" u32 Tz__CampMenu__Start(...);
extern "C" u32 func_0026d808(...);

u32 duplicate_unplaced_002533e0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r16 = r4;
    r4 = r5;
    r2 = ((u32(*)(u32,u32))func_0026d808)(r4, r5);
    r5 = r16;
    r4 = (u32)((s32)0u + (6));
    return ((u32(*)(u32,u32))Tz__CampMenu__Start)(r4, r5);
}

extern "C" u32 func_00258af0(...);
extern "C" u32 func_00258b00(...);

u32 duplicate_unplaced_00253480(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_00258b00)();
    r4 = (u32)((s32)0u + (9));
    return ((u32(*)(u32))func_00258af0)(r4);
}

extern "C" u32 Tz__CampMenu__Start(...);
extern "C" u32 func_00274f98(...);

extern "C" u32 menu_set_request_id(...);
extern "C" u32 MENU__startPauseTask(...);
extern "C" u32 campmenu_find_entry(...);
extern "C" u32 menubasic_set_menu_id(...);

u32 duplicate_unplaced_00253538(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())menubasic_set_menu_id)();
    r4 = (u32)((s32)0u + (10));
    r2 = ((u32(*)(u32))campmenu_find_entry)(r4);
    r4 = (u32)(s32)(*(s16*)((u32)r2 + (s32)(2)));
    r2 = ((u32(*)(u32))menu_set_request_id)(r4);
    return ((u32(*)())MENU__startPauseTask)();
}

extern "C" u32 func_0023fa08(...);
extern "C" u32 func_002537c8(...);
extern u8 lead_data_layfile;

u32 duplicate_unplaced_00256b40(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r4 = (u32)((s32)0u + (2));
    r2 = ((u32(*)(u32,u32))func_002537c8)(r4, r5);
    r4 = (u32)&lead_data_layfile;
    r5 = r2;
    return ((u32(*)(u32,u32))func_0023fa08)(r4, r5);
}

extern "C" u32 func_00257770(...);
extern "C" u32 func_0028dac8(...);

u32 duplicate_unplaced_00256e80(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = (u32)((s32)r2 + (2940));
    r5 = (u32)((s32)0u + (239));
    return ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
}

extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 func_00257770(...);

u32 duplicate_unplaced_00256ef0(u32 a0) {
    u32 r4 = a0, r2;
    u32 (*fp_call0_00257770)() = (u32(*)())func_00257770;
    r2 = fp_call0_00257770();
    r4 = (u32)((s32)r2 + (2940));
    u32 (*fp_call4_00139d78)(u32) = (u32(*)(u32))dk_obj2d_is_registered;
    r2 = fp_call4_00139d78(r4);
    return r2;
}

extern "C" u32 func_00257070(...);
extern "C" u32 func_00257088(...);

u32 duplicate_unplaced_002570a0(u32 a0) {
    u32 r4 = a0, r2, r16, r17;
    r17 = r4;
    r2 = ((u32(*)(u32))func_00257070)(r4);
    r4 = r17;
    r16 = r2;
    r2 = ((u32(*)(u32))func_00257088)(r4);
    r16 = (u32)(r16 + r2);
    r2 = r16;
    return r2;
}

extern "C" u32 func_0023fa08(...);
extern "C" u32 func_002537c8(...);

u32 duplicate_unplaced_00258a88(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32))func_002537c8)(r4, r5);
    r15 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r15 + (s32)(-3980));
    r5 = r2;
    return ((u32(*)(u32,u32))func_0023fa08)(r4, r5);
}

extern "C" u32 func_00257770(...);
extern "C" u32 func_0028da70(...);

u32 duplicate_unplaced_00263188(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = (u32)((s32)r2 + (408));
    r5 = (u32)((s32)0u + (300));
    return ((u32(*)(u32,u32))func_0028da70)(r4, r5);
}

extern "C" u32 func_00257770(...);
extern "C" u32 func_0028da70(...);

u32 duplicate_unplaced_002631b0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15;
    r2 = ((u32(*)())func_00257770)();
    r15 = (u32)(0u | 0xb350u);
    r5 = (u32)((s32)0u + (307));
    r4 = (u32)(r2 + r15);
    return ((u32(*)(u32,u32))func_0028da70)(r4, r5);
}

extern "C" u32 id_in_range_5_7_131(...);  // id_in_range_5_7_131
extern "C" u32 Tz__CmItem__isSoraOnly(...);

u32 duplicate_unplaced_00263688(u32 a0) {
    u32 r4 = a0, r2;
    u32 (*fp_call0_002632d0)() = (u32(*)())Tz__CmItem__isSoraOnly;
    r2 = fp_call0_002632d0();
    r4 = (u32)(*(u16*)((u32)r2 + (s32)(0)));
    u32 (*fp_call4_001a3888)(u32) = (u32(*)(u32))id_in_range_5_7_131;
    r2 = fp_call4_001a3888(r4);
    return r2;
}

extern "C" u32 YS__MESSAGE__Get(...);
extern "C" u32 Tz__CMenuHelp__Create_2(...);

u32 duplicate_unplaced_00263a58(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r2 = 0u;
    r16 = (u32)(r5 & 0x00ffu);
    if ((s32)r4 >= 0) {
        r2 = ((u32(*)(u32,u32))YS__MESSAGE__Get)(r4, r5);
    }
    r5 = r16;
    r4 = r2;
    return ((u32(*)(u32,u32))Tz__CMenuHelp__Create_2)(r4, r5);
}

extern "C" u32 func_00257770(...);
extern "C" u32 func_0028da70(...);

u32 duplicate_unplaced_00265780(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = r2;
    r5 = (u32)((s32)0u + (141));
    return ((u32(*)(u32,u32))func_0028da70)(r4, r5);
}

extern "C" u32 func_00257770(...);
extern "C" u32 func_0028da70(...);

u32 duplicate_unplaced_00265c50(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r2 = ((u32(*)())func_00257770)();
    r4 = r2;
    r5 = (u32)((s32)0u + (321));
    return ((u32(*)(u32,u32))func_0028da70)(r4, r5);
}

extern "C" u32 cmequip_pack_item_slots(...);
extern "C" u32 Tz__CmEquip__SortEquip(...);
extern "C" u32 Tz__CmEquip__SortItem(...);

u32 duplicate_unplaced_0026b448(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())cmequip_pack_item_slots)();
    r2 = ((u32(*)())Tz__CmEquip__SortEquip)();
    r4 = (u32)((s32)0u + (-1));
    return ((u32(*)(u32))Tz__CmEquip__SortItem)(r4);
}

extern "C" u32 Tz__MenuObj__DestroyObj(...);
extern "C" u32 func_00287dc0(...);

u32 duplicate_unplaced_0026c450(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())func_00287dc0)();
    r4 = r2;
    return ((u32(*)(u32))Tz__MenuObj__DestroyObj)(r4);
}

extern "C" u32 func_00257708(...) asm("_ZN2Tz5CmTop13SetHideCursorEb");
extern "C" u32 Tz__CmParty__Setup(...);
extern "C" u32 cmparty_setup_member_change_confirm(...);

u32 duplicate_unplaced_0026c9c8(u32 a0) {
    u32 r4 = a0, r2;
    r2 = ((u32(*)())Tz__CmParty__Setup)();
    r4 = 0u;
    r2 = ((u32(*)(u32))func_00257708)(r4);
    return ((u32(*)())cmparty_setup_member_change_confirm)();
}

extern "C" u32 func_0023fa08(...);
extern "C" u32 func_002537c8(...);
extern u8 lead_data_layfile;

u32 duplicate_unplaced_0026ec70(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    r4 = 0u;
    r2 = ((u32(*)(u32,u32))func_002537c8)(r4, r5);
    r4 = (u32)&lead_data_layfile;
    r5 = r2;
    return ((u32(*)(u32,u32))func_0023fa08)(r4, r5);
}

extern "C" u32 YS__MESSAGE__Get(...);
extern u8 cm_custom_message_ids;

u32 duplicate_unplaced_00271828(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r15, r16;
    r15 = (u32)&cm_custom_message_ids;
    r4 = (u32)(r4 << 2);
    r4 = (u32)(r4 + r15);
    r4 = *(volatile u32*)((u32)r4 + (s32)(0));
    r16 = r5;
    r2 = ((u32(*)(u32,u32))YS__MESSAGE__Get)(r4, r5);
    r4 = r16;
    r5 = r2;
    r2 = ((u32(*)(u32,u32))func_002595e8)(r4, r5);
    r2 = r16;
    return r2;
}

extern "C" u32 Tz__Jiminy__FadeOutMainFrameLR(...);
extern "C" u32 func_0028dac8(...);

u32 duplicate_unplaced_00275c78(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    r5 = (u32)((s32)0u + (55));
    r16 = (u32)(0x0036u << 16);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3572));
    r4 = (u32)((s32)r4 + (872));
    r2 = ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
    r4 = *(volatile u32*)((u32)r16 + (s32)(-3572));
    r5 = (u32)((s32)0u + (46));
    r4 = (u32)((s32)r4 + (1308));
    r2 = ((u32(*)(u32,u32))func_0028dac8)(r4, r5);
    return ((u32(*)())Tz__Jiminy__FadeOutMainFrameLR)();
}

extern "C" u32 dk_obj2d_is_registered(...);
extern u8 jiminy_parent;

u32 Tz__Jiminy__isExistParent(void);  // 0x00276368: definition moved into src/anon/unit_002748a0.cpp

extern "C" u32 func_001058e8(...);


extern "C" u32 YS__OBJPART__GetMessageId(...);


extern "C" u32 func_001058e8(...);
extern "C" u32 YS__SAVERAM_BATTLE__get_formram(...);

u32 func_002814b0(u32 a0, u32 a1);  // 0x002814b0: definition moved into src/anon/unit_0027f2b0.cpp

extern "C" u32 func_001058e8(...);


extern "C" u32 Tz__Ending__LeaveAll(...);
extern "C" u32 Tz__Ending__isExistAll(...);

void ending_leave_all_if_exist(void);  // 0x002843c0: definition moved into src/anon/unit_00284220.cpp

extern "C" u32 func_0028af18(...);
extern "C" u32 func_0028b1b0(...);

u32 duplicate_unplaced_0028b0e0(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16;
    *(u8*)((u32)r4 + (s32)(37)) = (u8)0u;
    r5 = (u32)((s32)0u + (115));
    *(u8*)((u32)r4 + (s32)(38)) = (u8)0u;
    r16 = r4;
    *(u16*)((u32)r4 + (s32)(24)) = (u16)0u;
    *(u16*)((u32)r4 + (s32)(26)) = (u16)0u;
    r2 = ((u32(*)(u32,u32))func_0028af18)(r4, r5);
    r4 = r16;
    r5 = 0u;
    return ((u32(*)(u32,u32))func_0028b1b0)(r4, r5);
}

extern "C" u32 func_00289310() asm("_ZN2Tz6Select12isCursorMoveEv");
extern "C" u32 menu_mode_is_8_or_33();
extern "C" void func_00296ed0() asm("_ZN2Tz8JmReport10DrawUpdateEPNS_6SelectEii");

extern "C" u32 func_0029a740() asm("_ZN2Tz12JmCollection10DrawUpdateEPNS_6SelectEii");

void jmcollection_on_cursor_move(void);  // 0x0029a718: definition moved into src/anon/unit_00299920.cpp

f32 duplicate_unplaced_001070a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    return *(volatile f32*)((u32)a0 + (s32)(108));
}

f32 duplicate_unplaced_001142a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = *(volatile u32*)((u32)a0 + (s32)(8));
    return *(volatile f32*)((u32)r15 + (s32)(96));
}

f32 duplicate_unplaced_001142b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = *(volatile u32*)((u32)a0 + (s32)(8));
    return *(volatile f32*)((u32)r15 + (s32)(100));
}

f32 duplicate_unplaced_001142c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = *(volatile u32*)((u32)a0 + (s32)(8));
    return *(volatile f32*)((u32)r15 + (s32)(104));
}

f32 duplicate_unplaced_001142d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = *(volatile u32*)((u32)a0 + (s32)(8));
    return *(volatile f32*)((u32)r15 + (s32)(108));
}

f32 duplicate_unplaced_00114370(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = *(volatile u32*)((u32)a0 + (s32)(8));
    return *(volatile f32*)((u32)r15 + (s32)(128));
}

f32 duplicate_unplaced_00114380(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = *(volatile u32*)((u32)a0 + (s32)(8));
    return *(volatile f32*)((u32)r15 + (s32)(132));
}

f32 duplicate_unplaced_00114390(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r15 = *(volatile u32*)((u32)a0 + (s32)(8));
    return *(volatile f32*)((u32)r15 + (s32)(136));
}

extern u8 kn_donald_action_table;
extern u8 kn_donald_vtable;


extern u8 kn_donald_action_table;
extern u8 kn_donald_vtable;


extern u8 kn_goofy_action_table;
extern u8 kn_goofy_vtable;


extern u8 kn_auron_action_table;
extern u8 kn_auron_vtable;


extern u8 kn_auron_action_table;
extern u8 kn_auron_vtable;


extern u8 kn_pin_action_table;
extern u8 kn_pin_vtable;


extern u8 kn_pin_action_table;
extern u8 kn_pin_vtable;


extern u8 kn_mulan_action_table;
extern u8 kn_mulan_vtable;


extern u8 kn_aladdin_action_table;
extern u8 kn_aladdin_vtable;


extern u8 kn_aladdin_action_table;
extern u8 kn_aladdin_vtable;


extern "C" u32 dk_obj2d_is_registered(...);
extern u8 D_00347d60;

extern "C" u32 dk_command_draw_top_menu_is_14(...);
extern "C" u32 YS__COMMAND_MENU__is_shortcut_menu(...);  // state_in_set_5_10_13to18

extern "C" u32 func_0013a810(...);
extern "C" u32 dk_command_draw_top_menu_is_14(...);
extern u8 dk_command_draw_instance;

extern "C" u32 func_0023aa98(...);

void dk_command_one_set_state_from_seq(u32 a0, u32 a1);  // 0x0013cdc8: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 func_00102c18(...);
extern u8 D_0013d750;

void duplicate_unplaced_0013d798(void) {
    u32 a1 = 0x000186a0u;
    u32 a2 = (u32)&D_0013d750;
    func_00102c18(1u, a1, a2);
}

extern "C" u32 func_00157880(...);
extern u8 D_003485ec;

void dk__GAUGE__clearObjs(u32 a0);  // 0x0013dbe0: definition moved into src/anon/unit_0013a8b8.cpp

u32 dk__GAUGE__findObjIndex(u32 a0, u32 a1);  // 0x0013dc08: definition moved into src/anon/unit_0013a8b8.cpp

void dk__GAUGE__setFlag(u32 a0, u32 a1, u32 a2);  // 0x0013dc78: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 dk__GAUGE__findObjIndex(...);  // list_contains_id_b
extern "C" u32 dk__GAUGE__setFlag(...);
extern u8 dk_gauge_work;

void dk__GAUGE__damageSmall(u32 a0);  // 0x0013de08: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 dk__GAUGE__findObjIndex(...);  // list_contains_id_b
extern "C" u32 dk__GAUGE__setFlag(...);
extern u8 dk_gauge_work;

void dk__GAUGE__damageMiddle(u32 a0);  // 0x0013de58: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 dk__GAUGE__findObjIndex(...);  // list_contains_id_b
extern "C" u32 dk__GAUGE__setFlag(...);
extern u8 dk_gauge_work;

void dk__GAUGE__damageLarge(u32 a0);  // 0x0013dea8: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 dk__GAUGE__findObjIndex(...);  // list_contains_id_b
extern "C" u32 dk__GAUGE__setFlag(...);
extern u8 dk_gauge_work;

void dk__GAUGE__cure(u32 a0);  // 0x0013def8: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 dk__Sprite3D__update(...);
extern "C" u32 dk_obj2d_is_registered(...);

void dk__LockOn__update(u32 a0);  // 0x0013e470: definition moved into src/anon/unit_0013dfb8.cpp

void func_0013ee18(u32 a0, u64 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    *(volatile u64*)((u32)a0 + (s32)(128)) = a1;
}

void duplicate_unplaced_0013ee40(u32 a0, u64 a1, u64 a2, u64 a3, u64 a4, u32 a5, u32 a6, u32 a7) {
    *(volatile u64*)((u32)a0 + (s32)(208)) = a1;
    *(volatile u64*)((u32)a0 + (s32)(256)) = a4;
    *(volatile u64*)((u32)a0 + (s32)(224)) = a2;
    *(volatile u64*)((u32)a0 + (s32)(240)) = a3;
}

extern "C" u32 func_0013f030(...);
extern "C" u32 func_0013f048(...);
extern "C" u32 dk__Fade__fadeIn(...);
extern "C" u32 func_0014aba8(...);

u32 duplicate_unplaced_0013f160(void) {
    func_0013f030();
    func_0013f048();
    u32 r2 = func_0014aba8();
    return dk__Fade__fadeIn(r2, 1u, 0u);
}

extern "C" u32 TASK__kill(...);
extern "C" u32 func_0013f020(...);
extern "C" u32 func_0014aba8(...);

void dk__FadeBlackJumpEffect__jumpEffectOut_task(u32 a0);  // 0x0013f198: definition moved into src/anon/unit_0013ef70.cpp

extern "C" u32 TASK__kill(...);
extern "C" u32 func_0013f048(...);
extern "C" u32 func_0014aba8(...);

void dk_jump_effect_wait_fade_task(u32 a0);  // 0x0013f1e8: definition moved into src/anon/unit_0013ef70.cpp

extern "C" u32 TASK__kill(...);
extern "C" u32 func_0013f048(...);
extern "C" u32 func_0014aba8(...);

void dk__FadeBlackJumpEffect__jumpEffectIn_task(u32 a0);  // 0x0013f330: definition moved into src/anon/unit_0013ef70.cpp

extern "C" u32 func_00102448(...);
extern "C" u32 func_0013f048(...);
extern "C" u32 func_0014e098(...);

void duplicate_unplaced_0013f450(u32 a0) {
    u32 s0 = a0;
    func_0014e098((u32)((s32)0u + (216)));
    func_00102448(s0, 0u);
    func_0014e098((u32)((s32)0u + (216)));
    func_00102448(s0, 0u);
    func_0013f048();
}

extern "C" u32 func_00102788(...);
extern "C" u32 func_00102c80(...);
extern "C" u32 dk__JumpEffect__outInit(...);
extern "C" u32 func_0013f428(...);

void duplicate_unplaced_0013f498(void) {
    dk__JumpEffect__outInit();
    u32 r2 = func_00102c80();
    u32 a0 = *(volatile u32*)((u32)r2 + (s32)(4));
    u32 a2 = (u32)(0x0004u << 16);
    u32 a3 = (u32)&func_0013f428;
    u32 a1 = 0u;
    a2 = (u32)(a2 | 0x93e0u);
    func_00102788(a0, a1, a2, a3);
}

extern "C" u32 TASK_MANAGER__create_thread(...);
extern "C" u32 func_00102c80(...);
extern "C" u32 func_0013f030(...);
void func_0013f450(u32);

void duplicate_unplaced_0013f4d8(void) {
    func_0013f030();
    u32 r2 = func_00102c80();
    u32 a0 = *(volatile u32*)((u32)r2 + (s32)(4));
    u32 a2 = (u32)(0x0004u << 16);
    u32 a3 = (u32)&func_0013f450;
    u32 a1 = (u32)((s32)0u + (1));
    a2 = (u32)(a2 | 0x93e0u);
    u32 a4 = (u32)((s32)0u + (4096));
    TASK_MANAGER__create_thread(a0, a1, a2, a3, a4);
}

f32 func_002f8ad0(f32, f32);

void func_0013fcd8(u32 a0, f32* a1);  // 0x0013fcd8: definition moved into src/anon/unit_0013fca8.cpp

u32 obj_clamp_min(u32 a0);  // 0x0013fda0: definition moved into src/anon/unit_0013fca8.cpp

u32 obj_clamp_max(u32 a0);  // 0x0013fdc8: definition moved into src/anon/unit_0013fca8.cpp

extern "C" u32 func_00102788(...);
extern "C" u32 func_00102c80(...);
extern "C" u32 kn__pushCameraNumber(...);  // swap_global_word
extern "C" u32 dk__ObjCamera__reset(...);
extern "C" u32 func_00140cc8(...);
extern "C" u32 dk__EventCamera__resetEventInterpolation(...);  // zero_global_byte_g
extern u8 dk_obj_camera_instance;

void duplicate_unplaced_00140ce8(void) {
    dk__EventCamera__resetEventInterpolation();  // zero_global_byte_g
    kn__pushCameraNumber(0u);  // swap_global_word
    dk__ObjCamera__reset((u32)&dk_obj_camera_instance);
    u32 r2 = func_00102c80();
    u32 a0 = *(volatile u32*)((u32)r2 + (s32)(4));
    u32 a3 = (u32)&func_00140cc8;
    u32 a1 = (u32)((s32)0u + (1));
    u32 a2 = (u32)((s32)0u + (26000));
    func_00102788(a0, a1, a2, a3);
}

extern "C" u32 dk__ObjCamera__setDefaultFovRoll(...);  // copy_float_220_to_48
extern "C" u32 dk__ObjCamera__resetVectors(...);

void func_00140f30(u32 a0);  // 0x00140f30: definition moved into src/anon/unit_0013fca8.cpp

void dk__OctCollFile__checkAttrKind5(u32 a0);  // 0x00141808: definition moved into src/anon/unit_00141458.cpp


extern "C" u32 vtable_get12(...);  // vtable_get12
extern "C" u32 aabbox_dequantize(...);

u32 duplicate_unplaced_00142900(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s1 = a2;
    u32 s0 = *(u32*)((u32)a0 + (s32)(4));
    u32 v0 = vtable_get12(a0, a1, a2, a3);  // vtable_get12
    s0 = (u32)((s32)s0 + (16));
    return aabbox_dequantize(s0, v0, s1);
}


extern "C" u32 dk__Octree__intersectLineMap_2(...);

u32 func_00143ac0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x00143ac0: definition moved into src/anon/unit_00142c90.cpp

extern "C" u32 dk__OctCollFile__getPlane(...);


void func_00144450(u32 a0);  // 0x00144450: definition moved into src/anon/unit_00144450.cpp

void func_00144490(u32 a0, u32 a1, u32 a2, f32 a3, f32 a4, f32 a5, f32 a6, f32 a7, f32 a8) {
    *(volatile f32*)((u32)a0 + (s32)(0)) = a3;
    *(volatile f32*)((u32)a0 + (s32)(4)) = a4;
    *(volatile f32*)((u32)a0 + (s32)(8)) = a5;
    *(volatile f32*)((u32)a0 + (s32)(12)) = a6;
    *(volatile f32*)((u32)a0 + (s32)(16)) = a7;
    *(volatile f32*)((u32)a0 + (s32)(20)) = a8;
}

void func_001447c0(u32 a0, u32 a1, u32 a2, f32 a3, f32 a4, f32 a5, f32 a6, f32 a7, f32 a8) {
    *(volatile f32*)((u32)a0 + (s32)(0)) = a3;
    *(volatile f32*)((u32)a0 + (s32)(4)) = a4;
    *(volatile f32*)((u32)a0 + (s32)(8)) = a5;
    *(volatile f32*)((u32)a0 + (s32)(12)) = a6;
    *(volatile f32*)((u32)a0 + (s32)(16)) = a7;
    *(volatile f32*)((u32)a0 + (s32)(20)) = a8;
}

void dk__OctDrawFile__clearNodeObjDrawList(u32 a0);  // 0x00146d28: definition moved into src/anon/unit_00145600.cpp

void dk__OctDrawFile__clearDrawListFlags(u32 a0);  // 0x00146de0: definition moved into src/anon/unit_00145600.cpp

void dk_octdrawfile_set_sky_object(u32 a0, u32 a1, u32 a2);  // 0x00146e70: definition moved into src/anon/unit_00145600.cpp

u32 array_find_prev_not_one(u32 a0, u32 a1, u32 a2);  // 0x00147a68: definition moved into src/anon/unit_00147140.cpp

extern "C" u32 kn__Vif1__openGsRegisterPacket(...);

void dk__OctDrawFile__showSky(u32 a0);  // 0x00148528: definition moved into src/anon/unit_00147140.cpp

void dk__OctDrawFile__hideSky(u32 a0);  // 0x00148560: definition moved into src/anon/unit_00147140.cpp

extern u8 dk_octdrawfile_slot_table;

void octdrawfile_slot_table_clear(u32 a0);  // 0x00148a30: definition moved into src/anon/unit_00147140.cpp

extern "C" u32 kn__DrawParam__DrawParam(...);
extern u8 D_00457480;

void unit_00148ef0__static_init_and_destroy(u32 a0, u32 a1);  // 0x00149150: definition moved into src/anon/unit_00148ef0.cpp

extern u8 D_0036b028;

u32 area_pair_lookup(u32 a0);  // 00149fa8: moved to src/anon/unit_00149fa8.cpp

extern "C" u32 TASK_MANAGER__create_thread(...);
extern u8 D_0014a0a0;
extern u8 field_task_manager;

void duplicate_unplaced_0014a138(u32 a0) {
    u32 s0 = a0;
    u32 a2 = (u32)(0x0004u << 16);
    u32 a3 = (u32)&D_0014a0a0;
    u32 v0 = TASK_MANAGER__create_thread(
        *(volatile u32*)((u32)&field_task_manager + (s32)(0)),
        0u,
        (u32)(a2 | 0x93e0u),
        a3,
        0x1000u
    );
    s0 = (u32)(s0 & 0xffu);
    *(volatile u8*)((u32)v0 + (s32)(4)) = (u8)s0;
}

extern "C" u32 func_00102c18(...);
extern "C" u32 dk__Field2DD__initField(...);
extern "C" u32 dk__Monochrome__setEffectCommonRead(...);
extern "C" u32 dk__createFieldFadeTask(...);
extern "C" u32 worldmap__Manager__readPackEnable(...);
extern u8 D_0014a830;

void duplicate_unplaced_0014a188() {
    dk__Field2DD__initField();
    u32 v0 = func_00102c18(0u, 0x000124f8u, (u32)&D_0014a830);
    *(u8*)((u32)v0 + (s32)(4)) = (u8)0u;
    dk__createFieldFadeTask();
    dk__Monochrome__setEffectCommonRead(0x1u);
    worldmap__Manager__readPackEnable();
}

extern u8 dk_loop_demo_flag;

u32 func_0014a1f0();  // 0014a1f0: moved to src/anon/unit_00149fa8.cpp

extern "C" u32 func_00102788(...);
extern "C" u32 zero_global_byte_b(...);  // zero_global_byte_b
extern u8 D_0014a310;
extern u8 D_0032b91c;
extern u8 D_0034926a;

u32 duplicate_unplaced_0014a470() {
    D_0034926a = (u8)0u;
    zero_global_byte_b();  // zero_global_byte_b
    u32 a0 = *(u32*)((u32)&D_0032b91c + (s32)(0));
    return func_00102788(a0, 0u, 0x0001c908u, (u32)&D_0014a310);
}

extern u8 dk_blur_rot_speed;
extern u8 dk_blur_rot_frames;
extern u8 dk_blur_rot_timer;

void dk__Blur__setBlurRot(u32 a0, u32 a1, u32 a2, f32 a3);  // 0014a7b8: moved to src/anon/unit_00149fa8.cpp

extern "C" u32 dk__Blur__setBlurRot(...);
extern u8 dk_blur_enable;

void dk__Blur__setEnable(u32 a0, u32 a1, u32 a2, u32 a3);  // 0014a7f8: moved to src/anon/unit_00149fa8.cpp

extern "C" u32 dk__Fade__fadeSetup(...);

u32 duplicate_unplaced_0014aa58(u32 a0, u32 a1, u32 a2) {
    a2 = (u32)(a2 & 0x00ffu);
    *(u8*)((u32)a0 + (s32)(244)) = (u8)a2;
    *(u32*)((u32)a0 + (s32)(252)) = 3u;
    return ((u32(*)())dk__Fade__fadeSetup)();
}

extern "C" u32 dk__Fade__update(...);
extern u8 dk_fade_all;
extern u8 dk_fade_all_disabled;

void fade_update_all_screen();  // 0x0014ac18: definition moved into src/harata/libdk/fade.cpp

extern "C" u32 func_00102788(...);
extern "C" u32 fade_reset_all_screen(...);
extern u8 D_0014ac18;
extern u8 D_0032b91c;

u32 duplicate_unplaced_0014ad20() {
    fade_reset_all_screen();
    u32 a0 = *(u32*)((u32)&D_0032b91c + (s32)(0));
    return func_00102788(a0, 0u, 0x00050910u, (u32)&D_0014ac18);
}

void duplicate_unplaced_0014b220(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    a1 = (u32)(a1 & 0xffu);
    a2 = (u32)(a2 & 0xffu);
    a3 = (u32)(a3 & 0xffu);
    *(u8*)((u32)a0 + (s32)(16)) = (u8)a1;
    a4 = (u32)(a4 & 0xffu);
    *(u8*)((u32)a0 + (s32)(17)) = (u8)a2;
    *(u8*)((u32)a0 + (s32)(18)) = (u8)a3;
    *(u8*)((u32)a0 + (s32)(19)) = (u8)a4;
}

void duplicate_unplaced_0014b5e8(u32 a0, u64 a1, u64 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    *(volatile u64*)((u32)a0 + (s32)(208)) = a1;
    *(volatile u64*)((u32)a0 + (s32)(224)) = a2;
}

void duplicate_unplaced_0014bb00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    a1 = (u32)((s32)(a1 << 16) >> 16);
    a2 = (u32)((s32)(a2 << 16) >> 16);
    a3 = (u32)(a3 & 0xffffu);
    *(u16*)((u32)a0 + (s32)(320)) = (u16)a1;
    a4 = (u32)(a4 & 0xffffu);
    *(u16*)((u32)a0 + (s32)(322)) = (u16)a2;
    *(u16*)((u32)a0 + (s32)(324)) = (u16)a3;
    *(u16*)((u32)a0 + (s32)(326)) = (u16)a4;
}

extern "C" u32 func_00102788(...);
extern "C" u32 timer_clear_all(...);
extern u8 D_0014c7f0;
extern u8 D_0032b91c;

u32 duplicate_unplaced_0014c908() {
    timer_clear_all();
    u32 a0 = *(u32*)((u32)&D_0032b91c + (s32)(0));
    return func_00102788(a0, 0u, 1u, (u32)&D_0014c7f0);
}

extern "C" u32 func_001058e8(...);

void dk__Clock__newGame();  // 0x0014cb58: definition moved into src/anon/unit_0014c7f0.cpp

extern "C" u32 func_00102788(...);
extern "C" u32 obj_set_lerp_params(...);  // obj_set_lerp_params
extern u8 D_0014cd98;
extern u8 D_0032b91c;
extern u8 dk_vsync_game_speed_lerp;

u32 duplicate_unplaced_0014cde0() {
    obj_set_lerp_params((u32)&dk_vsync_game_speed_lerp);  // obj_set_lerp_params
    u32 a0 = *(u32*)((u32)&D_0032b91c + (s32)(0));
    return func_00102788(a0, 0u, 0x000c3500u, (u32)&D_0014cd98);
}

extern "C" u32 func_0014ce20(...);
extern "C" u32 func_0014ce30(...);
extern "C" u32 dk__Vsync__initGameSpeed(...);
extern u8 D_00349e08;

void duplicate_unplaced_0014cfc8() {
    func_0014ce20(1u);
    func_0014ce30(1u);
    dk__Vsync__initGameSpeed();
    u32 t7 = (u32)(0x35u << 16);
    u32 t6 = (u32)(0x35u << 16);
    *(u32*)((u32)t7 + (s32)(-25084)) = 0u;
    *(u32*)((u32)&D_00349e08 + (s32)(0)) = 0u;
}

extern "C" u32 func_003054b0(...);
extern "C" u32 func_00305510(...);
extern "C" u32 func_00305620(...);
extern u8 worker_sema;

extern "C" u32 func_00305660(...);
extern u8 D_00349e7c;

// 0014d430: moved to src/anon/unit_0014d298.cpp

extern "C" u32 func_00305650(...);
extern "C" u32 func_003056a0(...);
extern u8 worker_sema;

// 0014d4e8: moved to src/anon/unit_0014d298.cpp

extern "C" u32 drawbuf_build_env_packet(...);
extern "C" u32 drawbuf_build_clear_packet(...);

// 0014dd18: moved to src/anon/unit_0014d680.cpp

void duplicate_unplaced_0014dd60(u32 a0, u32 a1, u32 a2, u32 a3) {
    a1 = (u32)(a1 & 0xffu);
    a2 = (u32)(a2 & 0xffu);
    a3 = (u32)(a3 & 0xffu);
    *(u8*)((u32)a0 + (s32)(470)) = (u8)a1;
    *(u8*)((u32)a0 + (s32)(471)) = (u8)a2;
    *(u8*)((u32)a0 + (s32)(472)) = (u8)a3;
}

extern "C" u32 func_00140dc0(...);
extern "C" u32 func_00140dd0(...);
extern "C" u32 func_00140df0(...);

extern u8 dk_polygonse_count;
extern u8 dk_polygonse_handles;

void dk__POLYGONSE__init();  // 0x0014ecb8: definition moved into src/anon/unit_0014ecb8.cpp

u32 value_approach_clamp(u32);

u32 value_approach_step2(u32 a0);  // 0x0014f0b0: definition moved into src/anon/unit_0014ecb8.cpp

u32 value_approach_clamp(u32);

u32 value_approach_step_frame(u32 a0);  // 0x0014f0e0: definition moved into src/anon/unit_0014ecb8.cpp

extern "C" u32 dk__LockOn__exit(...);
extern "C" u32 dk__LEVELUP_INFO__exit(...);
extern "C" u32 func_0015b778(...);

void dk__LAYER_ETC__finalizer();  // 0x0014f148: definition moved into src/anon/unit_0014ecb8.cpp

extern "C" u32 func_00150dc0(...);
extern u8 dk_information_timer;

u32 duplicate_unplaced_0014f688(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    return func_00150dc0(*(volatile u32*)((u32)&dk_information_timer + (s32)(0)), a0, a1, a2, a3, a4);
}

extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 dk__TIMER__close(...);
extern u8 dk_information_timer;

void dk__INFORMATION__closeTimer();  // 0x0014f6c8: definition moved into src/anon/unit_0014ecb8.cpp

extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 dk__TIMER__alert(...);
extern u8 dk_information_timer;

void dk__INFORMATION__alertTimer();  // 0x0014f708: definition moved into src/anon/unit_0014ecb8.cpp

extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 dk__TIMER__forceLeave(...);
extern u8 dk_information_timer;

void dk__INFORMATION__forceLeaveTimer();  // 0x0014f748: definition moved into src/anon/unit_0014ecb8.cpp

extern "C" u32 dk_obj2d_is_registered(...);
extern "C" u32 dk__TIMER__forceLeave(...);

void dk__INFORMATION__forceLeaveHiTimer(u32 a0);  // 0x0014f890: definition moved into src/anon/unit_0014ecb8.cpp

extern u8 dk_info_obj_height_table;

u32 sum_table_shorts(u32 a0);  // 0x0014fbf8: definition moved into src/anon/unit_0014ecb8.cpp

extern "C" u32 dk__TIMER__init(...);

u32 duplicate_unplaced_001514e8(u32 a0) {
    func_00138c10((u32)((s32)a0 + (496)), 3u);
    func_00138c10((u32)((s32)a0 + (904)), 9u);
    return dk__TIMER__init(a0);
}

f32 scale_ratio_2888_2880(u32 a0);  // 0x00151690: definition moved into src/anon/unit_0014ecb8.cpp

extern "C" u32 dk__GET_MUNNY__initNumber(...);

u32 duplicate_unplaced_001520c0(u32 a0, u32 a1) {
    *(volatile u32*)((u32)a0 + (s32)(2892)) = (u32)(*(volatile u32*)((u32)a0 + (s32)(2892)) + a1);
    func_00138c10((u32)((s32)a0 + (48)), 17u);
    return dk__GET_MUNNY__initNumber(a0);
}

extern "C" u32 func_0023ca70(...);
extern "C" u32 func_0023f1b0(...);

u32 func_00153e28(f32 a0, f32 a1);  // 0x00153e28: definition moved into src/anon/unit_00153678.cpp

extern "C" u32 dk__Sprite__update(...);

// 00154330: moved to src/anon/unit_00153ea0.cpp
void dk__FACE__update(u32 a0);

extern "C" u32 dk__Sprite__draw(...);
extern "C" u32 to_236830(...);  // to_236830

// 00154358: moved to src/anon/unit_00153ea0.cpp
void dk__FACE__draw(u32 a0);

extern "C" u32 state_index_0_1_2(...);  // state_index_0_1_2

// 00154408: moved to src/anon/unit_00153ea0.cpp
void func_00154408(u32 a0, u32 a1);

// 00154910: moved to src/anon/unit_00153ea0.cpp
u32 dk__GAUGE_ENEMY__getBarIndex(u32 a0);

// 00154930: moved to src/anon/unit_00153ea0.cpp
u32 dk__GAUGE_ENEMY__getDispBarIndex(u32 a0);

extern "C" u32 gauge_draw_get_global_3485f8(...);
extern "C" u32 dk__GAUGE_ENEMY__setHP(...);

u32 duplicate_unplaced_00154b40(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a0;
    u32 s1 = a1;
    u32 v0 = gauge_draw_get_global_3485f8(a0, a1, a2);
    return dk__GAUGE_ENEMY__setHP(v0, s0, s1);
}

extern "C" u32 dk__GAUGE_FRIEND__getBaseSqNum(...);  // field24_state_code
extern "C" u32 func_001581f8(...);

u32 duplicate_unplaced_00155528(u32 a0) {
    u32 s0 = a0;
    func_001581f8(a0);
    u32 s1 = (u32)((s32)s0 + (916));
    u32 baseSqNum = dk__GAUGE_FRIEND__getBaseSqNum(s0);  // field24_state_code
    return func_00138c10(s1, baseSqNum);
}

// 00156010: moved to src/anon/unit_00153ea0.cpp
u32 gauge_player_sheet_mode_is_zero(u32 a0);

extern "C" u32 dk__GAUGE_PLAYER__getDriveLoopSqNum(...);
extern "C" u32 func_00156408(...);

u32 duplicate_unplaced_00157068(u32 a0) {
    u32 s0 = a0;
    u32 driveLoopSqNum = dk__GAUGE_PLAYER__getDriveLoopSqNum(a0);
    func_00138c10((u32)((s32)s0 + (11648)), driveLoopSqNum);
    return func_00156408(s0);
}

extern "C" u32 dk__GAUGE_PLAYER__setSummonFace(...);

// 001574a0: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_PLAYER__checkSummonFaceTask(u32 a0);

extern "C" u32 func_00242b58(...) asm("_ZN2Tz6Config12isCameraAutoEv");

u32 duplicate_unplaced_001585a0(u32 a0) {
    u32 result = 1u;
    u64 t7 = *(u64*)(u32)a0;
    u64 t6 = 1ull;
    t6 = (u64)(t6 << 32);
    t7 = (u64)(t7 & t6);
    if (t7 == 0ull) {
        result = 0u;
    }
    u32 v0 = func_00242b58();
    if (v0 == 0u) {
        result = (u32)(result < 1u);
    }
    return result;
}

extern "C" u32 func_00140dc0(...);
extern "C" u32 func_00140dd0(...);
extern "C" u32 func_00140df0(...);

extern "C" u32 func_00140dc0(...);
extern "C" u32 func_00140dd0(...);
extern "C" u32 func_00140df0(...);

// 00158f90: moved to src/harata/libdk/bookcamera.cpp

extern "C" u32 func_00140dc0(...);
extern "C" u32 func_00140dd0(...);
extern "C" u32 func_00140df0(...);

// 001591a0 dk::LightCycleCamera::create: moved to src/harata/libdk/lightcyclecamera.cpp

// 001591e8: static initialiser, now made by gcc in src/harata/libdk/lightcyclecamera.cpp

extern "C" u32 func_00140df0(...);
extern u8 dk_lightcycle_camera_fixed_view;

void duplicate_unplaced_00159700(void) {
    *(volatile u32*)(u32)&dk_lightcycle_camera_fixed_view = 0u;
    u32 v0 = func_00140df0();
    *(volatile u32*)((u32)v0 + (s32)(64)) = 5u;
}

extern "C" u32 dk__ObjCamera__collision_2(...);
extern "C" u32 dk__TargetCamera__getTargetPos(...);

// 0015a4e0: moved to src/harata/libdk/targetcamera.cpp

extern u8 dk_target_camera_change;
extern u8 dk_target_camera_lock_target;

void duplicate_unplaced_0015a6c8(u32 a0) {
    u32 t5 = *(volatile u32*)((u32)a0 + (s32)(0));
    u32 t4 = (u32)&dk_target_camera_lock_target;
    *(volatile u32*)(u32)&dk_target_camera_lock_target = t5;
    u32 t7 = *(volatile u32*)((u32)a0 + (s32)(4));
    *(volatile u32*)((u32)t4 + (s32)(4)) = t7;
    u32 t6 = *(volatile u32*)((u32)a0 + (s32)(8));
    *(volatile u32*)((u32)t4 + (s32)(8)) = t6;
    u32 t7b = *(volatile u32*)((u32)a0 + (s32)(12));
    u32 one = 1u;
    *(volatile u32*)((u32)t4 + (s32)(12)) = t7b;
    u32 t5b = *(volatile u32*)((u32)a0 + (s32)(16));
    *(volatile u8*)(u32)&dk_target_camera_change = (u8)one;
    *(volatile u32*)((u32)t4 + (s32)(16)) = t5b;
}

extern "C" u32 YS__OBJ__collect_collisions18(...);
extern u32 dk_blind_collision_buf;
extern u8 dk_blind_collision_count;

void duplicate_unplaced_0015a8a0(void) {
    u32 a0 = *(volatile u32*)(u32)&dk_blind_collision_buf;
    u32 v0 = YS__OBJ__collect_collisions18(a0, 64u);
    *(volatile u32*)(u32)&dk_blind_collision_count = v0;
}

extern "C" u32 func_001390c0(...);
extern "C" u32 func_00139538(...);

void func_0015aef0(u32 a0);  // 0x0015aef0: definition moved into src/anon/unit_0015a810.cpp

extern "C" u32 dk__RadarRect__createRect(...);
extern "C" u32 dk__RadarRect__updateRect(...);

void duplicate_unplaced_0015b7c0(u32 a0, u32 a1) {
    *(volatile u32*)((u32)a0 + (s32)(2928)) = a1;
    *(volatile u32*)((u32)a0 + (s32)(2932)) = 16u;
    u32 s0 = a0;
    dk__RadarRect__createRect(a0);
    dk__RadarRect__updateRect(s0);
}

extern u8 dk_radar_instance;

void dk_radar_destroy(void);  // 0x0015c1b0: definition moved into src/anon/unit_0015bab8.cpp

extern u8 dk_radar_instance;

void dk_radar_disable(void);  // 0x0015c210: definition moved into src/anon/unit_0015bab8.cpp

extern "C" u32 dbuf_set_clear_color(...);
extern "C" u32 mapcolor_get_current_rgba(...);

void mapcolor_apply_clear_color(void);  // 0x0015c4b8: definition moved into src/anon/unit_0015bab8.cpp

extern u8 dk_map_color_default;

void duplicate_unplaced_0015cb18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t5 = (u32)&dk_map_color_default;
    *(volatile u8*)((u32)a0 + (s32)(0)) = *(volatile u8*)((u32)t5 + (s32)(0));
    *(volatile u8*)((u32)a1 + (s32)(0)) = *(volatile u8*)((u32)t5 + (s32)(1));
    *(volatile u8*)((u32)a2 + (s32)(0)) = *(volatile u8*)((u32)t5 + (s32)(2));
    *(volatile u8*)((u32)a3 + (s32)(0)) = *(volatile u8*)((u32)t5 + (s32)(3));
}

extern u8 dk_map_color_loaded;

void duplicate_unplaced_0015cb78(u32 a0, u32 a1) {
    u32 p = (u32)((u32)&dk_map_color_loaded + (u32)(a1 << 2));
    *(volatile u8*)((u32)a0 + (s32)(0)) = *(volatile u8*)((u32)p + (s32)(4));
    a0 = (u32)((s32)a0 + (1));
    *(volatile u8*)((u32)a0 + (s32)(0)) = *(volatile u8*)((u32)p + (s32)(5));
    a0 = (u32)((s32)a0 + (1));
    *(volatile u8*)((u32)a0 + (s32)(0)) = *(volatile u8*)((u32)p + (s32)(6));
    *(volatile u8*)((u32)a0 + (s32)(1)) = *(volatile u8*)((u32)p + (s32)(7));
}

extern "C" u32 kn__pushCameraNumber(...);  // swap_global_word
u32 dk__ObjCamera__cancelSubjective(f32);
extern "C" u32 dk__EventCamera__resetEventInterpolation(...);  // zero_global_byte_g
extern "C" u32 eventcamera_init_interpolation(...);

// 0015cdb0 dk::EventCamera::start: moved to src/anon/unit_0015cdb0.cpp

extern "C" u32 dk__Glow__create(...);
extern "C" u32 dk__Glow__on(...);
extern "C" u32 dk__Glow__off(...);
extern "C" u32 YS__AREAINFO__IsGlow(...);

// 0015df68: moved to src/anon/unit_0015d828.cpp

// dk_glow_panel_second declared as Obj0015de58* in declaration block above

// 0015df98: moved to src/anon/unit_0015d828.cpp

extern u8 dk_glow_panel_first;

// 0015dfd8: moved to src/anon/unit_0015d828.cpp

extern "C" u32 kn__ModelObj__setAnimationSpeedRatio(...);
extern "C" u32 dk_octree_get_model_obj(...);
extern "C" u32 dk__BgObj__setAnimationSpeedRatioAll(...);

// 0015ef50: moved to src/harata/libdk/map.cpp

extern u8 dk_map_group_mask;

// 0015f718: moved to src/harata/libdk/map_effect.cpp

extern "C" u32 func_00102788(...);
extern u8 D_001609e0;
extern u8 D_00160a90;
extern u8 dk_bgobj_task_manager;

void duplicate_unplaced_00160ac0(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 a2 = a1;
    u32 a3 = (u32)&D_001609e0;
    u32 v0 = func_00102788(*(volatile u32*)(u32)&dk_bgobj_task_manager, 0u, a2, a3);
    *(volatile u32*)((u32)v0 + (s32)(4)) = s0;
    *(volatile u32*)((u32)v0 + (s32)(48)) = (u32)&D_00160a90;
}

extern "C" u32 dk__BgObj__show(...);
extern "C" u32 dk__BgObj__getNth(...);

// 00160fd0: moved to src/harata/libdk/bgobj.cpp

extern "C" u32 dk__BgObj__hide(...);
extern "C" u32 dk__BgObj__getNth(...);

// 00161000: moved to src/harata/libdk/bgobj.cpp

extern "C" u32 func_00144450(...);
extern "C" u32 fmatrix_identity_thunk(...);

void duplicate_unplaced_001614e8(u32 a0, u32 a1) {
    *(volatile u32*)((u32)a0 + (s32)(68)) = a1;
    u32 s0 = a0;
    *(volatile u32*)((u32)s0 + (s32)(64)) = 0u;
    *(volatile u32*)((u32)s0 + (s32)(72)) = 0u;
    *(volatile u32*)((u32)s0 + (s32)(76)) = 0u;
    *(volatile u32*)((u32)s0 + (s32)(80)) = 0u;
    func_00144450((u32)((s32)s0 + (84)));
    fmatrix_identity_thunk(s0);
}

extern "C" u32 TASK_MANAGER__killTasks(...);
extern "C" u32 func_00102c80(...);

void duplicate_unplaced_001619e8() {
    u32 v0 = func_00102c80();
    TASK_MANAGER__killTasks(*(volatile u32*)((u32)v0 + (s32)(4)), 3u, 3u);
}

extern "C" u32 TASK_MANAGER__killTasks(...);
extern "C" u32 func_00102c80(...);

void duplicate_unplaced_001623b0() {
    u32 v0 = func_00102c80();
    TASK_MANAGER__killTasks(*(volatile u32*)((u32)v0 + (s32)(4)), 5u, 5u);
}

void vec3pair_to_vec4pair(u32 a0, u32 a1);  // 0x00162a20: definition moved into src/anon/unit_001614e8.cpp

extern "C" u32 YS__PLAYER__CheckCrown(...);
extern "C" u32 YS__OBJ__is_exist(...);
extern u8 ys_player;

// 0017a798: moved to src/yasui/libys/player.cpp

u32 ceil_log2(u32 a0);  // 0x001667d0: definition moved into src/anon/unit_001664c0.cpp

extern "C" u32 zero_fields_0_4_6_8(...);  // zero_fields_0_4_6_8

void duplicate_unplaced_001668f8(u32 a0) {
    u32 s0 = a0;
    zero_fields_0_4_6_8(a0);  // zero_fields_0_4_6_8
    *(u16*)((u32)s0 + (s32)(12)) = (u16)0u;
    *(volatile u8*)((u32)s0 + (s32)(14)) = (u8)1u;
    *(u16*)((u32)s0 + (s32)(10)) = (u16)0u;
}

extern "C" u32 zero_fields_0_4_6_8(...);  // zero_fields_0_4_6_8

void duplicate_unplaced_00166930(u32 a0) {
    u32 s0 = a0;
    zero_fields_0_4_6_8(a0);  // zero_fields_0_4_6_8
    *(u16*)((u32)s0 + (s32)(12)) = (u16)0u;
    *(volatile u8*)((u32)s0 + (s32)(14)) = (u8)1u;
    *(u16*)((u32)s0 + (s32)(10)) = (u16)0u;
}

f32 int_div_float(s32 a0, s32 a1);  // 0x00166d10: definition moved into src/anon/unit_001664c0.cpp

extern "C" u32 int_div_float(...);

f32 dk__GAUGE_STATUS__getHpRate(u32 a0);  // 0x00166d38: definition moved into src/anon/unit_001664c0.cpp

extern "C" u32 int_div_float(...);

f32 dk__GAUGE_STATUS__getMpRate(u32 a0);  // 0x00166d70: definition moved into src/anon/unit_001664c0.cpp

extern "C" u32 screen_effect_draw(...);
extern "C" u32 screen_effect_stop(...);
extern u8 screen_fade_state;

u32 screen_effect_task(u32 a0);  // 0x00167228: definition moved into src/anon/unit_001664c0.cpp

extern "C" u32 sceVibSetActParam(...);
extern u8 D_0034d7f0;

// 00167c90: moved to src/anon/unit_00167358.cpp

extern "C" u32 YS__PAD__clear(...);
extern "C" u32 pad_remap_port(...);

u64 duplicate_unplaced_00167e28(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = 0u, r14, r15, r16;
    r14 = (u32)-2;
    r15 = *(u32*)((u32)r4 + (s32)(72));
    r16 = r4;
    r15 = (u32)(r15 & r14);
    *(u32*)((u32)r4 + (s32)(72)) = r15;
    YS__PAD__clear(r4, r5);
    r4 = r16;
    u64 q = pad_remap_port(r4);
    *(u64*)((u32)r16 + (s32)(0)) = q;
    return q;
}

extern "C" u32 idx_read_sectors(...);
extern "C" u32 func_003058a0(...);


extern "C" u32 YS__FILE__Read(...);
extern "C" u32 bar_relocate(...);

extern "C" u32 func_001ae4b8(...);

// 00168370: moved to src/yasui/libys/file.cpp

extern u8 D_0034d840;

// 00168a30: moved to src/yasui/libys/file.cpp

void clear_15_words_at1976(u32 a0);  // 0x0016a2b0: definition moved into src/anon/unit_00169f98.cpp

void YS__OBJ__destroy(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);  // 0x0016a2e0: definition moved into src/anon/unit_00169f98.cpp

extern "C" u32 YS__VM__exec(...);
extern "C" u32 YS__ACT__exec(...);

void YS__OBJ__exec_vm(u32 a0);  // 0x0016a950: definition moved into src/anon/unit_00169f98.cpp

extern "C" u32 ryj__PAX__start(...);  // scan_list_by_half

u32 func_0016abf8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016abf8: definition moved into src/anon/unit_00169f98.cpp

f32 func_0016ae58(u32);

void func_0016aeb8(u32 a0);  // 0x0016aeb8: definition moved into src/anon/unit_00169f98.cpp

extern "C" u32 YS__OBJ__get_dir(...);
f32 func_002f8ad0(f32, f32);

void func_0016afe0(u32 a0);  // 0x0016afe0: definition moved into src/anon/unit_00169f98.cpp

extern "C" u32 func_0016cce8(...);

void func_0016bae8(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0016bae8: definition moved into src/anon/unit_00169f98.cpp

extern "C" u32 table_word_get(...);

void duplicate_unplaced_0016bd10(u32 a0, u32 a1) {
    u32 s1 = a0;
    u32 v0 = table_word_get(a1);
    u32 t6 = *(u32*)((u32)v0 + (s32)(0));
    u32 s0 = v0;
    u32 t7 = *(u32*)((u32)t6 + (s32)(0));
    ((void(*)(u32,u32))t7)(v0, s1);
    *(u32*)((u32)s1 + (s32)(12)) = s0;
}

extern "C" u32 YS__OBJ__get_jump_height_2(...);


extern "C" u32 func_0016cce8(...);

void func_0016c698(u32 a0, u32 a1, u32 a2);  // 0x0016c698: definition moved into src/anon/unit_00169f98.cpp

// 0016ce90: moved to src/anon/unit_0016c770.cpp

extern "C" u32 func_0016cf00(...);

// 0016cfa0: moved to src/anon/unit_0016c770.cpp

extern u8 ys_vm_allocator;

// 0016d1a0: moved to src/anon/unit_0016c770.cpp

// 0016d1f0: moved to src/anon/unit_0016c770.cpp

f32 fabsf(f32);  // fabsf

// 0016d310: moved to src/anon/unit_0016d2e0.cpp

f32 func_002f8ad0(f32, f32);

// 0016d728: moved to src/anon/unit_0016d2e0.cpp

extern "C" u32 ryj__EFFECT__fadeout_free(...);
extern "C" u32 func_001dc978(...);

// 0016e338: moved to src/anon/unit_0016d2e0.cpp

extern "C" u32 YS__PARTRAM__set_item_max(...);

void duplicate_unplaced_0016e688(u32 a0) {
    u32 a1 = *(u32*)((u32)a0 + (s32)(4));
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a0 = t7;
    YS__PARTRAM__set_item_max(a0, a1);
}

extern "C" u32 func_00188b68(...);

void duplicate_unplaced_0016e718(u32 a0) {
    u32 a2 = *(u32*)((u32)a0 + (s32)(8));
    u32 a1 = *(u32*)((u32)a0 + (s32)(4));
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a2 = (u32)(0u < a2);
    a0 = t7;
    func_00188b68(a0, a1, a2);
}

extern "C" u32 YS__ITEM__Get(...);


extern u8 trap_random_seed;

// 0016e858: moved to src/anon/unit_0016d2e0.cpp

extern u8 D_004f63a0;
extern u32 ys_objentry_friend_ids;

void duplicate_unplaced_0016f7b0(void) {
    u32* t5 = &ys_objentry_friend_ids;
    ys_objentry_friend_ids = 0u;
    D_004f63a0 = 0u;
    t5[1] = 0u;
}

extern u8 ys_cache_buff_heap;

void duplicate_unplaced_0016fb00(u32 a0) {
    u32 a1 = a0;
    u32 a0x = *(u32*)((u32)&ys_cache_buff_heap + (s32)(0));
    u32 t6 = *(u32*)((u32)a0x + (s32)(0));
    u32 t7 = *(u32*)((u32)t6 + (s32)(4));
    ((void(*)(u32,u32))t7)(a0x, a1);
}

extern "C" u32 YS__CACHE_BUFF__remove_header(...);
extern u8 ys_cache_buff_list;

void func_00170a50(void);  // 0x00170a50: definition moved into src/anon/unit_0016e8f8.cpp

extern u8 ys_cache_buff_list;

void func_00170e58(void);  // 0x00170e58: definition moved into src/anon/unit_0016e8f8.cpp

void duplicate_unplaced_00171348(u32 a0) {
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a0 = *(u32*)((u32)t7 + (s32)(4));
    u32 t6 = *(u32*)((u32)a0 + (s32)(0));
    u32 t7f = *(u32*)((u32)t6 + (s32)(68));
    ((void(*)(u32))(u32)t7f)(a0);
}

void duplicate_unplaced_00171378(u32 a0) {
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a0 = *(u32*)((u32)t7 + (s32)(4));
    u32 t6 = *(u32*)((u32)a0 + (s32)(0));
    u32 t7f = *(u32*)((u32)t6 + (s32)(72));
    ((void(*)(u32))(u32)t7f)(a0);
}

void duplicate_unplaced_00171810(u32 a0) {
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    u32 a1 = *(u32*)((u32)a0 + (s32)(4));
    u32 t6 = *(u32*)((u32)t7 + (s32)(4));
    u32 a2 = *(u32*)((u32)a0 + (s32)(8));
    u32 t5 = *(u32*)((u32)t6 + (s32)(0));
    u32 t7f = *(u32*)((u32)t5 + (s32)(84));
    ((void(*)(u32,u32,u32))(u32)t7f)(t6,a1,a2);
}

void duplicate_unplaced_00171e58(u32 a0) {
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a0 = *(u32*)((u32)t7 + (s32)(4));
    u32 t6 = *(u32*)((u32)a0 + (s32)(0));
    u32 t7f = *(u32*)((u32)t6 + (s32)(32));
    ((void(*)())(u32)t7f)();
}

extern "C" u32 YS__OBJ__get_target_pos(...);
extern "C" u32 YS__PRIZE_MU__Scatter(...);

void func_00171f20(u32 a0);  // 0x00171f20: definition moved into src/anon/unit_00171e58.cpp

extern "C" u32 YS__OBJ__get_target_pos(...);
extern "C" u32 YS__PRIZE_TR__Scatter(...);

void func_00171f68(u32 a0);  // 0x00171f68: definition moved into src/anon/unit_00171e58.cpp

void duplicate_unplaced_001721d8(u32 a0) {
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    u32 a2 = *(u32*)((u32)a0 + (s32)(4));
    u32 a1 = *(u32*)((u32)t7 + (s32)(4));
    a0 = *(u32*)((u32)a1 + (s32)(12));
    u32 t6 = *(u32*)((u32)a0 + (s32)(0));
    u32 t7f = *(u32*)((u32)t6 + (s32)(8));
    ((void(*)(u32,u32,u32))(u32)t7f)(a0,a1,a2);
}

extern "C" u32 func_0016bd60(...);
extern "C" u32 YS__OBJ__is_valid(...);  // list_contains_ptr

void duplicate_unplaced_001723d0(u32 a0) {
    u32 s0 = a0;
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    YS__OBJ__is_valid(*(u32*)((u32)t7 + (s32)(4)));  // list_contains_ptr
    t7 = *(u32*)((u32)s0 + (s32)(0));
    u32 a1 = 0u;
    u32 t6 = *(u32*)((u32)t7 + (s32)(4));
    a0 = t6;
    func_0016bd60(a0, a1);
}

extern "C" u32 func_0016a020(...);
extern "C" u32 func_0016ace0(...);
extern "C" u32 YS__UNIT_GROUP__RandomPosPlayer(...);

void func_001728e0(u32 a0);  // 0x001728e0: definition moved into src/anon/unit_00171e58.cpp

u32 duplicate_unplaced_00172ae0(u32 a0) {
    u32 s0 = a0;
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    u32 a3 = *(u32*)((u32)a0 + (s32)(12));
    u32 a1 = *(u32*)((u32)s0 + (s32)(4));
    a0 = *(u32*)((u32)t7 + (s32)(4));
    a3 = (u32)(0u < a3);
    t7 = *(u32*)((u32)a0 + (s32)(0));
    u32 fn = *(u32*)((u32)t7 + (s32)(120));
    u32 result = ((u32(*)(u32,u32,u32,u32))(u32)fn)(a0, a1, *(u32*)((u32)s0 + (s32)(8)), a3);
    *(u32*)((u32)s0 + (s32)(0)) = result;
    return result;
}

extern "C" u32 YS__OBJ__SearchByEntry(...);

void duplicate_unplaced_00172ba8(u32 a0) {
    u32 t7 = a0;
    u32 s0 = *(u32*)((u32)t7 + (s32)(0));
    u32 v0 = YS__OBJ__SearchByEntry(*(u32*)((u32)a0 + (s32)(4)));
    *(u32*)((u32)s0 + (s32)(4)) = v0;
}

extern "C" u32 YS__OBJ__SearchBySerial(...);

void duplicate_unplaced_00172bd8(u32 a0) {
    u32 t7 = a0;
    u32 s0 = *(u32*)((u32)t7 + (s32)(0));
    u32 v0 = YS__OBJ__SearchBySerial(*(u32*)((u32)a0 + (s32)(4)));
    *(u32*)((u32)s0 + (s32)(4)) = v0;
}

extern "C" u32 YS__OBJ__SearchByPart(...);

void duplicate_unplaced_00172c08(u32 a0) {
    u32 t7 = a0;
    u32 s0 = *(u32*)((u32)t7 + (s32)(0));
    u32 v0 = YS__OBJ__SearchByPart(*(u32*)((u32)a0 + (s32)(4)));
    *(u32*)((u32)s0 + (s32)(4)) = v0;
}

f32 YS__AREADATA__GetCostRest();  // global_float_diff

void func_001730b0(u32 a0);  // 0x001730b0: definition moved into src/anon/unit_00171e58.cpp

void duplicate_unplaced_00173270(u32 a0) {
    typedef void (*M)(VObj_00173270*);
    VObj_00173270* self = *(VObj_00173270**)(u32)a0;
    M m = (M)(u32)(((u32*)(u32)self->vtbl)[8]);
    m(self);
}

extern "C" u32 YS__BG__GetCrossPos(...);

u32 duplicate_unplaced_001732c8(u32 a0) {
    u32 s0 = a0;
    u32 a2 = *(u32*)((u32)s0 + (s32)(8));
    u32 a1 = *(u32*)((u32)s0 + (s32)(4));
    u32 a0v = *(u32*)((u32)a0 + (s32)(0));
    u32 a3 = *(u32*)((u32)s0 + (s32)(12));
    u32 crossPos = YS__BG__GetCrossPos(a0v, a1, a2, a3);
    *(u32*)((u32)s0 + (s32)(0)) = crossPos;
    return crossPos;
}

extern "C" u32 func_00143f28(...);

u32 func_00173300(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00173300: definition moved into src/anon/unit_00171e58.cpp

u32 YS__BG__GetGroundPos(u32, u32, u32, f32, f32);

u32 func_001733b8(u32 a0);  // 0x001733b8: definition moved into src/anon/unit_00171e58.cpp

f32 YS__MOTION__get_length(u32, int);

void func_00173a60(u32 a0);  // 0x00173a60: definition moved into src/anon/unit_00171e58.cpp

extern "C" u32 YS__MOTION__get_loop_top(...);

void func_00173a98(u32 a0);  // 0x00173a98: definition moved into src/anon/unit_00171e58.cpp

extern "C" u32 YS__OBJ__turn_to_dir(...);

void func_00173c38(u32 a0);  // 0x00173c38: definition moved into src/anon/unit_00171e58.cpp

f32 YS__MATH__JumpHeightToUpTime(f32);  // sqrt_scaled_double

void func_00173ff8(u32 a0);  // 0x00173ff8: definition moved into src/anon/unit_00171e58.cpp

void YS__FADE__start(u32, f32, f32, f32);

void func_001746c8(u32 a0);  // 0x001746c8: definition moved into src/anon/unit_00171e58.cpp

void YS__STATUS__SetLockOnRatio(f32);

void func_001749c8(u32 a0);  // 0x001749c8: definition moved into src/anon/unit_00171e58.cpp

extern "C" u32 dk__ReactionCamera__create(...);
extern "C" u32 func_00190128(...);
extern "C" u32 func_00190878(...);

void func_00174be8(u32 a0);  // 0x00174be8: definition moved into src/anon/unit_00171e58.cpp

extern "C" u32 YS__PRIZE_TR__Scatter(...);

void duplicate_unplaced_001751f8(u32 a0) {
    u32 a1 = *(u32*)((u32)a0 + (s32)(4));
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a0 = t7;
    YS__PRIZE_TR__Scatter(a0, a1);
}

extern f32 dk_vsync_func_frame_time;

// 00176a68: moved to src/yasui/libys/party.cpp

extern "C" u32 func_0017df58(...);
extern u8 ys_player;

// 00176b20: moved to src/yasui/libys/party.cpp

extern "C" u32 func_0016a070(...);
extern "C" u32 YS__STDOBJ___OVR_voice(...);
extern "C" u32 YS__VOICE__GetPartyNum(...);

void duplicate_unplaced_00176d68(u32 a0, u32 a1) {
    u32 s0 = a1;
    u32 s1 = a0;
    u32 v0 = func_0016a070(a0, a1);
    v0 = YS__VOICE__GetPartyNum(v0, s0);
    u32 a2 = 0u;
    YS__STDOBJ___OVR_voice(s1, v0, a2);
}

extern "C" u32 func_0016a070(...);
extern "C" u32 func_001a3458(...);

// 00176e78: moved to src/yasui/libys/party.cpp

extern "C" u32 YS__WEAPON__appear(...);

// 001775a8: moved to src/yasui/libys/party.cpp

extern "C" u32 func_00176b20(...);

// 001776a8: moved to src/yasui/libys/party.cpp

extern "C" u32 func_00176b20(...);

// 00177710: moved to src/yasui/libys/party.cpp

extern "C" u32 func_00177860(...);
extern "C" u32 YS__SHEET__is_mpdrive(...);

// 00177870: moved to src/yasui/libys/party.cpp

extern "C" u32 func_001778c0(...);

// 00177958: moved to src/yasui/libys/party.cpp

extern "C" u32 YS__INDICATION__exec(...);

// 00178888: moved to src/yasui/libys/player.cpp

extern "C" u32 func_00179f10(...);
extern "C" u32 func_001d6ab0(...);

u32 duplicate_unplaced_00179f80(u32 a0) {
    u32 s0 = a0;
    func_00179f10(a0);
    func_001d6ab0(*(u32*)((u32)s0 + (s32)(2876)));
    u32 t7 = *(u32*)((u32)s0 + (s32)(1164));
    a0 = s0;
    u32 t6 = *(u32*)((u32)s0 + (s32)(0));
    u32 a2 = 0u;
    u32 a1 = *(u32*)((u32)t7 + (s32)(4));
    return ((u32(*)(u32,u32,u32,u32))*(u32*)((u32)t6 + (s32)(120)))(a0, a1, a2, 0u);
}

// 0017cb48: moved to src/anon/unit_0017c400.cpp

extern "C" u32 func_0017ce10(...);
extern "C" u32 cosf(...);
extern "C" u32 sinf(...);

// 0017d0e8: moved to src/anon/unit_0017c400.cpp

extern "C" u32 func_001c9770(...);
extern u32 friend_table;

void duplicate_unplaced_0017dec0() {
    u32* t6 = &friend_table;
    friend_table = 0u;
    t6[1] = 0u;
    func_001c9770();
}

extern "C" u32 YS__FRIEND__can_sacrifice_leave(...);

// 0017e310: moved to src/yasui/libys/friend.cpp

extern "C" u32 func_0017df58(...);

// 0017e6d8: moved to src/yasui/libys/friend.cpp

extern "C" u32 YS__MOTION__set_hook(...);
extern "C" u32 YS__MOTION__id_to_num(...);
extern "C" u32 func_001a97b8(...);

// 0017ec30: moved to src/yasui/libys/motion.cpp

extern "C" u32 YS__MOTIONSET__is_raw(...);

// 0017eda8: moved to src/yasui/libys/motion.cpp

extern "C" void func_0017fd30(u32, u32) asm("_ZN2YS6MOTION4syncEPS0_");

void duplicate_unplaced_001805e8(u32 a0) {
    u32 a = *(u32*)((u32)a0 + (s32)(36));
    u32 b = *(u32*)((u32)a0 + (s32)(32));
    a = (u32)(a & (u32)-2);
    *(u32*)((u32)a0 + (s32)(40)) = 0u;
    a = (u32)(a & (u32)-3);
    b = (u32)(b & 0x7183u);
    *(u32*)((u32)a0 + (s32)(32)) = b;
    *(u32*)((u32)a0 + (s32)(36)) = a;
}

extern "C" u32 YS__ANMATR__each_trigger_event(...);

// 001807a0: moved to src/anon/unit_00180408.cpp

extern "C" u32 YS__ANMATR__each_range_event(...);

// 001807d0: moved to src/anon/unit_00180408.cpp

extern "C" u32 SOUND__destroySe(...);

// 00180c38: moved to src/anon/unit_00180408.cpp

// 00180df8: moved to src/anon/unit_00180408.cpp

extern "C" u32 func_00181500(...);

// 00181858: moved to src/yasui/libys/progress.cpp

extern "C" u32 func_00181500(...);

// 001818a0: moved to src/yasui/libys/progress.cpp

extern "C" u32 func_00181500(...);

// 001818e8: moved to src/yasui/libys/progress.cpp

extern "C" u32 func_00181500(...);

extern "C" u32 func_00181500(...);

extern "C" u32 func_00181178(...);
extern u8 save_data;

u32 duplicate_unplaced_00181a90(u32 a0) {
    u32 r4 = a0, r2, r13, r14, r15;
    r4 = (u32)((s32)0u + (18504));
    r2 = ((u32(*)(u32))func_00181178)(r4);
    r4 = (u32)((s32)0u + (18505));
    r2 = ((u32(*)(u32))func_00181178)(r4);
    r14 = (u32)&save_data;
    r15 = (u32)((s32)0u + (18));
    r13 = (u32)((s32)0u + (99));
    *(u8*)((u32)r14 + (s32)(12)) = (u8)r15;
    *(u8*)((u32)r14 + (s32)(14)) = (u8)r13;
    *(u8*)((u32)r14 + (s32)(13)) = (u8)r15;
    return r2;
}

f32 YS__AREADATA__GetCostRest();  // global_float_diff

// 00182690: moved to src/yasui/libys/areadata.cpp

extern u8 ys_areadata_cost;

// 001826c8: moved to src/yasui/libys/areadata.cpp

extern "C" u32 YS__UNIT_GROUP__read_request(...);

// 00182910 YS::UNIT::update: moved to src/anon/unit_00182780.cpp

extern "C" u32 YS__UNITSCRIPT__Start(...);
extern "C" u32 YS__UNIT_GROUP__init_appear(...);

// 00182940 YS::UNIT::activate: moved to src/anon/unit_00182780.cpp

extern "C" u32 YS__UNIT_GROUP__exec(...);

// 00182980 YS::UNIT::draw: moved to src/anon/unit_00182780.cpp

// 001842c0: moved to src/anon/unit_00183088.cpp

f32 YS__OBJ__get_shadow_height(u32);

// 00184a90: moved to src/anon/unit_00183088.cpp

extern u8 D_0034ed0c;

// 00185118: moved to src/anon/unit_00183088.cpp

extern "C" u32 func_0016ad38(...);
extern "C" u32 YS__OBJ__get_move_to_space_pos(...);

// 00185278: moved to src/anon/unit_00183088.cpp

void duplicate_unplaced_00185a98(u32 a0) {
    a0 = *(u32*)((u32)a0 + (s32)(2548));
    u32 t6 = *(u32*)((u32)a0 + (s32)(0));
    u32 t7 = *(u32*)((u32)t6 + (s32)(76));
    ((void(*)(u32))(u32)t7)(a0);
}

extern "C" u32 func_001c0cd8(...);

// 00185ac0: moved to src/anon/unit_001855e0.cpp

extern "C" u32 YS__BTLOBJ__exec_damage_small_spot(...);
extern "C" u32 YS__BTLOBJ__set_hitback(...);

// 00186548: moved to src/anon/unit_00185d10.cpp
void btlobj_exec_damage_small_spot_hitback(u32 a0, u32 a1, f32 f12);

extern "C" u32 YS__BTLOBJ___exec_damage_small_air(...);
extern "C" u32 YS__BTLOBJ__exec_damage_hitback(...);

// 001866a0: moved to src/anon/unit_00185d10.cpp
void YS__BTLOBJ__exec_damage_small_tornado(u32 a0, u32 a1, f32 f12);

extern "C" u32 YS__BTLOBJ___exec_damage_small_air(...);
extern "C" u32 YS__BTLOBJ__set_hitback(...);

// 001866f0: moved to src/anon/unit_00185d10.cpp
void btlobj_exec_damage_small_air_hitback(u32 a0, u32 a1, f32 f12);

extern "C" u32 btlobj_dir_opposes(...);
extern "C" u32 YS__BTLOBJ__tornado(...);

void duplicate_unplaced_00186948(u32 a0, u32 a1) {
    u32 s0 = a1;
    u32 s1 = a0;
    u32 v0 = btlobj_dir_opposes(a0, a1);
    YS__BTLOBJ__tornado(s1, *(u32*)((u32)s0 + (s32)(28)), v0);
}

extern "C" u32 func_0016cce8(...);

// 00186fd8: moved to src/anon/unit_00185d10.cpp
void YS__BTLOBJ___OVR_exec_reflect_bg(u32 a0, u32 a1);

void YS__SHEET__set_mpdrive_time(u32, f32);


extern "C" u32 YS__OBJ___OVR_pre_exec(...);
extern "C" u32 func_001dc920(...);
extern "C" u32 func_001dc9e0(...);

// 00187750: moved to src/anon/unit_00185d10.cpp
void func_00187750(u32 a0);

// 00187818: moved to src/anon/unit_00185d10.cpp
void func_00187818(u32 a0);

// 00187b30: moved to src/anon/unit_00185d10.cpp
u32 YS__ACT__TABLE__find_free(u32 a0);

extern "C" u32 YS__ACT__TABLE__search(...);

// 00187b68: moved to src/anon/unit_00185d10.cpp
void YS__ACT__TABLE__remove(void);

extern "C" u32 func_00187b90(...);

// 00187f90: moved to src/anon/unit_00185d10.cpp
void func_00187f90(u32 a0);

extern "C" u32 func_001880b0(...);
extern "C" u32 func_001883d8(...);

// 00188120: moved to src/anon/unit_00185d10.cpp
void func_00188120(u32 a0, u32 a1);

extern "C" u32 YS__ACT__callback(...);
extern u8 ys_act_damage_args;

void duplicate_unplaced_001883f8(u32 a0, u32 a1) {
    u32 t4 = a1;
    u32 t6 = (u32)&ys_act_damage_args;
    u32 t7 = (u32)((s32)t6 + (0));
    u32 t5 = *(u32*)((u32)a0 + (s32)(136));
    *(u32*)((u32)t6 + (s32)(0)) = t5;
    *(u32*)((u32)t7 + (s32)(4)) = t4;
    YS__ACT__callback(a0, (u32)3, t7, (u32)2);
}

extern "C" u32 YS__ACT__callback(...);
extern u8 ys_act_reflect_args;

void duplicate_unplaced_00188430(u32 a0, u32 a1, u32 a2) {
    u32 t6 = (u32)&ys_act_reflect_args;
    u32 t7 = (u32)((s32)t6 + (0));
    u32 t4 = a2;
    u32 t5 = *(u32*)((u32)a0 + (s32)(136));
    *(u32*)((u32)t6 + (s32)(0)) = t5;
    *(u32*)((u32)t7 + (s32)(4)) = a1;
    *(u32*)((u32)t7 + (s32)(8)) = t4;
    YS__ACT__callback(a0, (u32)7, t7, (u32)3);
}

extern u8 ys_act_shout_list;

// 001887d8: moved to src/anon/unit_00188550.cpp
void YS__ACT__static_init_destruct(u32 a0, u32 a1);

extern "C" u32 u16pair_store(...);
extern "C" u32 YS__SAVERAM_BATTLE__get_partram(...);

void duplicate_unplaced_00189028(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s0 = a2;
    u32 s1 = a3;
    u32 partram = YS__SAVERAM_BATTLE__get_partram(a0, a1);
    a1 = s0;
    a2 = s1;
    a0 = partram;
    u16pair_store(a0, a1, a2);
}

u32 YS__SAVERAM_BATTLE__get_kill_count_pt(u32 a0, u32 a1);  // 0x00189068: definition moved into src/anon/unit_00188848.cpp

void YS__FORMRAM__FORMRAM(u32 a0);  // 0x00189170: definition moved into src/anon/unit_00188848.cpp

u32 func_0018a218(u32 a0, u32 a1);  // 0x0018a218: definition moved into src/anon/unit_00189d38.cpp

extern "C" u32 body_pushout_vector(...);

void body_pushout_if_round(u32 a0, u32 a1);  // 0x0018a7d0: definition moved into src/anon/unit_00189d38.cpp

void func_0018a958(u32 a0, u32 a1, f32 f12, f32 f13);  // 0x0018a958: definition moved into src/anon/unit_00189d38.cpp

void YS__NPC__set_time_param(u32 a0, u32 a1);  // 0x0018acd8: definition moved into src/yasui/libys/npc.cpp

extern "C" u32 ys_obj_get_aim_pos(...);
extern "C" u32 npc_face_point(...);

void npc_face_target_pos(u32 a0, u32 a1, u32 a2);  // 0x0018b0c8: definition moved into src/yasui/libys/npc.cpp

u32 npc_is_turn_fading(u32 a0);  // 0x0018b198: definition moved into src/yasui/libys/npc.cpp

u32 YS__NPC__talk_eye(u32 a0);  // 0x0018b1d8: definition moved into src/yasui/libys/npc.cpp

void YS__NPC__after_talk(f32);

void func_0018b270(void);  // 0x0018b270: definition moved into src/yasui/libys/npc.cpp

u32 npc_rtn_action_is_active(u32 a0);  // 0x0018c458: definition moved into src/yasui/libys/npc.cpp

extern f32 dk_vsync_func_frame_time;

void npc_rtn_action_tick_timer(u32 a0);  // 0x0018c570: definition moved into src/yasui/libys/npc.cpp

// 0018ca90: moved to src/yasui/libys/damage.cpp

u32 duplicate_unplaced_0018cae0(u32 a0) {
    u32 t7 = *(u32*)((u32)a0 + (s32)(32));
    u32 v0 = *(u8*)((u32)t7 + (s32)(18));
    v0 = (u32)(v0 >> 5);
    v0 = (u32)(v0 & 1u);
    return (u32)((u8)v0);
}


u32 YS__ATTACK__Each(u32 a0);  // 0x0018ee10: definition moved into src/anon/unit_0018d050.cpp

u32 YS__ATTACK__EachMagic(u32 a0);  // 0x0018ee28: definition moved into src/anon/unit_0018d050.cpp

void set_flag_80_when_ne2(u32 a0);  // 0x0018efe8: definition moved into src/anon/unit_0018d050.cpp

u32 duplicate_unplaced_0018f010(u32 a0) {
    u32 v0 = *(u8*)((u32)*(u32*)((u32)a0 + (s32)(40)) + (s32)(4));
    v0 = (u32)((s32)v0 + (-2));
    v0 = (u32)(v0 < 2u);
    return (u32)((u8)v0);
}

extern "C" u32 YS__ATTACK__is_exist(...);  // list_contains_ptr_b

void func_0018f028(u32 a0);  // 0x0018f028: definition moved into src/anon/unit_0018d050.cpp

extern "C" u32 YS__OBJ__is_exist(...);

void func_0018f428(u32 a0);  // 0x0018f428: definition moved into src/anon/unit_0018f140.cpp

extern "C" u32 func_0018ca48(...);

void func_0018f4c0(u32 a0);  // 0x0018f4c0: definition moved into src/anon/unit_0018f140.cpp

extern "C" u32 YS__ATTACK_MAGIC__set_pos(...);

void duplicate_unplaced_0018f770(u32 a0) {
    u32 a1 = *(u32*)((u32)a0 + (s32)(4));
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a0 = t7;
    YS__ATTACK_MAGIC__set_pos(a0, a1);
}

extern "C" u32 YS__ATTACK__set_team(...);

void duplicate_unplaced_0018f8a0(u32 a0) {
    u32 a1 = *(u32*)((u32)a0 + (s32)(4));
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a0 = t7;
    YS__ATTACK__set_team(a0, a1);
}

extern "C" u32 YS__ATTACK__SetHitmarkPos(...);

void duplicate_unplaced_0018fc20(u32 a0) {
    u32 a1 = *(u32*)((u32)a0 + (s32)(4));
    u32 t7 = *(u32*)((u32)a0 + (s32)(0));
    a0 = t7;
    YS__ATTACK__SetHitmarkPos(a0, a1);
}

extern "C" u32 func_001050d8(...);
extern "C" u32 YS__VACUUM__VACUUM(...);

void func_0018ffb8(u32 a0);  // 0x0018ffb8: definition moved into src/anon/unit_0018f140.cpp

extern "C" u32 YS__OBJ__is_exist(...);


extern "C" u32 func_00190140(...);
extern "C" u32 YS__OBJ__can_lockon(...);

u32 func_001901c0(u32 a0);  // 0x001901c0: definition moved into src/anon/unit_001900d0.cpp

u32 func_00190680(u32 a0, u32 a1);  // 0x00190680: definition moved into src/anon/unit_001900d0.cpp

extern u8 ys_player;
extern u8 ys_status_flags;

// 001919d0: moved to src/yasui/libys/status.cpp

extern u8 ys_player;
extern u8 ys_status_flags;

// 001919f8: moved to src/yasui/libys/status.cpp

extern "C" u32 func_001917b0(...);
extern u8 ys_status_flags;

// 00191c88: moved to src/yasui/libys/status.cpp

extern "C" u32 func_00170518(...);
extern "C" u32 YS__MESSAGE__GetFilename(...);

void duplicate_unplaced_00192260(u32 a0, u32 a1) {
    u32 s0 = a1;
    u32 filename = YS__MESSAGE__GetFilename(a0);
    func_00170518(filename, s0, 0u);
}

extern "C" u32 YS__MESSAGE__each(...);  // skip_control_codes

// 00192b30: moved to src/yasui/libys/message.cpp

extern u8 D_01c61970;

// 00192fc8: moved to src/yasui/libys/message.cpp

void YS__FADE__start(u32, f32, f32, f32);
extern "C" u32 YS__PARTS_COLOR__get_work(...);

void func_00194610(u32 a0, f32 a1);  // 0x00194610: definition moved into src/anon/unit_00193be8.cpp

u32 duplicate_unplaced_001946f0(u32 a0) {
    u32 t6 = *(u32*)((u32)a0 + (s32)(1416));
    u32 t5 = (u32)((s32)a0 + (1880));
    u32 t7 = (u32)(0x2000u << 16);
    t6 = (u32)(t6 & t7);
    a0 = (u32)((s32)a0 + (2236));
    if (t6 == 0u) {
        a0 = t5;
    }
    return a0;
}

void idset256_init(u32 a0);  // 0x00195430: definition moved into src/anon/unit_00194790.cpp

extern "C" u32 idset256_find(...);

void idset256_remove(u32 a0, u32 a1);  // 0x001954f8: definition moved into src/anon/unit_00194790.cpp

extern "C" u32 idset_group_init(...);
extern u8 ys_unit_group_table;
extern u8 fieldobj_mark_history;

void duplicate_unplaced_00195750(void) {
    idset_group_init((u32)&ys_unit_group_table);
    idset_group_init((u32)&fieldobj_mark_history);
}

extern "C" u32 YS__DATABUFF__Read(...);

void duplicate_unplaced_00196170(void) {
    u32 t7 = (u32)(0x0035u << 16);
    u32 v0 = YS__DATABUFF__Read(*(u32*)((u32)t7 + (s32)(816)));
    t7 = (u32)(0x01c6u << 16);
    *(u32*)((u32)t7 + (s32)(6912)) = v0;
}

extern "C" u32 YS__DATABUFF__Read(...);

void duplicate_unplaced_00196300(void) {
    u32 t7 = (u32)(0x0035u << 16);
    u32 v0 = YS__DATABUFF__Read(*(u32*)((u32)t7 + (s32)(820)));
    t7 = (u32)(0x01c6u << 16);
    *(u32*)((u32)t7 + (s32)(6916)) = v0;
}

u32 YS__WORLDPOINT__AreaToNum(u32 a0, u32 a1);  // 0x00196388: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 YS__VM__list_delete_all(...);
extern "C" u32 YS__UNITSCRIPT__Stop(...);

void YS__UNITSCRIPT__Finalizer(void);  // 0x00196a08: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 YS__UNITSCRIPT__DamageCallback(...);

void unitscript_signal_callback(u32 a0, u32 a1);  // 0x00196b28: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 YS__UNITSCRIPT__DamageCallback(...);

void YS__UNITSCRIPT__damage_event6(u32 a0, u32 a1);  // 0x00196b58: definition moved into src/anon/unit_00195d00.cpp

void YS__EVENT__set_phase(u32 a0, u32 a1, u32 a2, f32 a3);  // 0x00196e88: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 YS__EVENT__set_phase(...);
extern "C" u32 func_002bc788(...) asm("_ZN5SOUND11SE3DDisableEv");

void YS__EVENT__phase_after_fadein(u32 a0);  // 0x00197568: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 YS__EVENT__set_phase(...);
extern "C" u32 YS__SELECTOR__SetPauseMode(...);  // copy_record_block_to_table

void func_001978f0(void);  // 0x001978f0: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 func_00102c18(...);
extern u8 D_00197cf0;


u32 YS__EVENT__IsScene(void);  // 0x00197e40: definition moved into src/anon/unit_00195d00.cpp

extern "C" u32 YS__VOICE__exec(...);

// 00198660: moved to src/anon/unit_00197fe0.cpp

extern "C" u32 YS__SIGNAL_HOOK__Search(...);
extern "C" u32 YS__SIGNAL_HOOK__exec(...);
extern "C" u32 YS__SIGNAL_HOOK__SignalCall(...);

// 00198cb8: moved to src/anon/unit_00198b88.cpp

extern "C" u32 YS__UNIT_DATA_OBJ__appear(...);

void func_00199938(u32 a0, u32 a1);  // 0x00199938: definition moved into src/anon/unit_00199688.cpp

extern u8 ys_unit_group_state;
extern u8 ys_unit_group_pool;

u32 unit_group_sum_remaining(void);  // 0x0019abe8: definition moved into src/anon/unit_00199688.cpp

extern "C" u32 YS__OBJ__SearchBySerial(...);
extern u8 ys_unit_group_table;

u32 func_0019ac30(u32 a0, u32 a1);  // 0x0019ac30: definition moved into src/anon/unit_00199688.cpp

extern "C" u32 YS__SIGNAL__Call(...);

u32 duplicate_unplaced_0019af98(u32 a0) {
    u32 s0 = a0;
    u32 t7 = *(u32*)((u32)a0 + (s32)(8));
    u32 a1 = (u32)(*(u16*)((u32)t7 + (s32)(2)));
    u32 result = YS__SIGNAL__Call(*(u32*)((u32)t7 + (s32)(28)), a1);
    t7 = *(u32*)((u32)s0 + (s32)(4));
    t7 = (u32)(t7 | 0x0001u);
    *(u32*)((u32)s0 + (s32)(4)) = t7;
    return result;
}

u32 obj_is_blocked(u32 a0);  // 0x0019bb18: definition moved into src/anon/unit_0019ba60.cpp

u32 YS__OBJ__is_hit_attack(u32 a0);  // 0x0019bb58: definition moved into src/anon/unit_0019ba60.cpp

extern "C" u32 YS__LOCKON__release(...);
extern u8 ys_lockon_instance;

void duplicate_unplaced_0019c970(u32 a0) {
    u32 s0 = a0;
    YS__LOCKON__release();
    u32 t7 = *(u32*)((u32)&ys_lockon_instance + (s32)(0));
    u32 t6 = s0;
    s0 = (u32)(t7 ^ t6);
    if (s0 == 0u) {
        t7 = 0u;
    }
    *(u32*)((u32)&ys_lockon_instance + (s32)(0)) = t7;
}

extern "C" u32 YS__LOCKON__release(...);
extern u8 ys_lockon_instance;

void duplicate_unplaced_0019c9a8(u32 a0) {
    u32 s0 = a0;
    YS__LOCKON__release();
    u32 t7 = *(u32*)((u32)&ys_lockon_instance + (s32)(0));
    u32 t6 = s0;
    s0 = (u32)(t7 ^ t6);
    if (s0 == 0u) {
        t7 = 0u;
    }
    *(u32*)((u32)&ys_lockon_instance + (s32)(0)) = t7;
}

extern "C" u32 dk__TargetCamera__create(...);

void func_0019c9e0(u32 a0, u32 a1);  // 0x0019c9e0: definition moved into src/anon/unit_0019ba60.cpp


extern "C" u32 dk__GAUGE_ENEMY__damage(...);
extern "C" u32 match_global_entry(...);

void YS__LOCKON__Damage(u32 a0, u32 a1, u32 a2);  // 0x0019d3b8: definition moved into src/anon/unit_0019ba60.cpp

extern "C" u32 dk__GAUGE_ENEMY__cure(...);
extern "C" u32 match_global_entry(...);

void YS__LOCKON__Cure(u32 a0, u32 a1, u32 a2);  // 0x0019d3f8: definition moved into src/anon/unit_0019ba60.cpp

extern "C" u32 dk__TargetCamera__destroy(...);
extern "C" u32 link28_obj_has_flag_20000000(...);
extern "C" u32 worldmap__LockOnCamera__end(...);

void func_0019d480(void);  // 0x0019d480: definition moved into src/anon/unit_0019ba60.cpp

extern "C" u32 func_00190128(...);

void duplicate_unplaced_0019da20(u32 a0, u32 a1) {
    *(u32*)((u32)a0 + (s32)(0)) = a1;
    u32 s0 = a0;
    *(u16*)((u32)s0 + (s32)(4)) = 0u;
    func_001bc688((u32)((s32)a0 + (4)));
    func_00190128((u32)((s32)s0 + (16)));
    u32 t7 = (u32)-1;
    *(u32*)((u32)s0 + (s32)(80)) = 0u;
    *(u32*)((u32)s0 + (s32)(60)) = 0u;
    *(u32*)((u32)s0 + (s32)(36)) = t7;
}

u32 func_0019e698(u32 a0, u32 a1);  // 0x0019e698: definition moved into src/anon/unit_0019ba60.cpp

extern "C" u32 func_00102c18(...);
extern "C" u32 func_0019ec88(...);
extern "C" u32 YS__BLUR__stop(...);
extern u8 D_0019ec68;
extern u8 ys_blur_work;

void duplicate_unplaced_0019ec20(void) {
    u32 s0 = (u32)&ys_blur_work;
    func_0019ec88(s0);
    YS__BLUR__stop(s0);
    func_00102c18(1u, 0xa410u, (u32)&D_0019ec68);
}

void YS__FADE__start(u32, f32, f32, f32);

void func_0019ed78(u32 a0, f32 a1);  // 0x0019ed78: definition moved into src/anon/unit_0019ea10.cpp

extern u8 ys_area_flag_bits;

void ys_area_flags_clear(void);  // 0x0019ef30: definition moved into src/anon/unit_0019ee80.cpp

void func_0019ef70(u32 a0) {
    u32 t7 = (u32)-1;
    *(u32*)((u32)a0 + (s32)(32)) = 0u;
    *(u32*)((u32)a0 + (s32)(0)) = 0u;
    *(u32*)((u32)a0 + (s32)(24)) = 0u;
    *(u32*)((u32)a0 + (s32)(28)) = 0u;
    *(u32*)((u32)a0 + (s32)(20)) = t7;
}

void duplicate_unplaced_0019f490(u32 a0, u32 a1) {
    u32 t7 = 1u;
    u32 t6 = (u32)(a1 >> 5);
    t6 = (u32)(t6 << 2);
    a1 = (u32)(a1 & 0x1fu);
    a0 = (u32)(a0 + t6);
    t7 = (u32)(t7 << a1);
    u32 t5 = *(u32*)((u32)a0 + (s32)(0));
    t5 = (u32)(t5 | t7);
    *(u32*)((u32)a0 + (s32)(0)) = t5;
}

void duplicate_unplaced_0019f4b8(u32 a0, u32 a1) {
    u32 idx = a1 >> 5;
    a0 += 4;
    idx <<= 2;
    a1 &= 31;
    a0 += idx;
    u32 val = *(u32*)a0;
    u32 mask = 1u << a1;
    val |= mask;
    *(u32*)a0 = val;
}

void func_0019f578(u32 a0) {
    u32 t6 = (u32)((s32)a0 + (96));
    do {
        *(u32*)((u32)a0 + (s32)(0)) = 0u;
        a0 = (u32)((s32)a0 + (12));
    } while ((s32)a0 < (s32)t6);
}

extern "C" u32 find_entry12_pair(...);  // find_entry12_pair

void pair_flag_table_remove(void);  // 0x0019f6c8: definition moved into src/anon/unit_0019ee80.cpp

extern "C" u32 func_001dc620(...);

// 0016e1c0: moved to src/anon/unit_0016d2e0.cpp
extern "C" u32 func_001796e8(...);
extern u8 ys_trap_obj_result_vec;

void func_00174190(u32 a0);  // 0x00174190: definition moved into src/anon/unit_00171e58.cpp

extern "C" u32 YS__TARGET__get_pos(...);  // vec4_from_arg
extern u8 ys_trap_obj_result_vec;

void func_00174558(u32 a0);  // 0x00174558: definition moved into src/anon/unit_00171e58.cpp
void duplicate_unplaced_00198ea8(u32 a0, u32 a1) {
    s32 t7 = (s32)(*(s16*)((u32)a0 + (s32)(46)));
    a1 = (u32)(a1 & 0x1fffu);
    a1 = (u32)(a1 << 2);
    u32 t6 = (u32)t7;
    t7 = (s32)(t7 + 1);
    t6 = (u32)(t6 << 1);
    *(u16*)((u32)a0 + (s32)(46)) = (u16)t7;
    a0 = (u32)(a0 + t6);
    u32 t7u = (u32)(*(u16*)((u32)a0 + (s32)(32)));
    t7u = (u32)(t7u & 0xfffcu);
    t7u = (u32)(t7u | 1u);
    t7u = (u32)(t7u & 0x8001u);
    t7u = (u32)(t7u | a1);
    *(u16*)((u32)a0 + (s32)(32)) = (u16)t7u;
}

u32 has_entry12_flag_set(u32 a0, u32 a1, u32 a2);  // 0x0019f6f0: definition moved into src/anon/unit_0019ee80.cpp

f32 YS__SHEET__mpdrive_ratio(u32 a0);  // 0x001a1e00: definition moved into src/anon/unit_0019fb70.cpp

extern "C" u32 func_00190128(...);
extern u8 D_01c6cb7c;

// 001a7530: static initialiser, now made by gcc in src/anon/unit_001a6a10.cpp

extern "C" u32 func_00102c18(...);
extern u8 D_001ba6b0;


extern "C" u32 YS__MISSION__activate(...);
extern u8 ys_mission_current;

// 001bb438: moved to src/yasui/libys/mission.cpp

extern "C" u32 entry_registry_ctor(...);
extern u8 D_01d5ba10;

// 001d3588: static initialiser, now made by gcc in src/anon/unit_001d30b0.cpp

extern "C" u32 YS__INDICATION__release_lockon(...);
extern u8 ys_indication_instance;

void func_001d6c58(void);  // 0x001d6c58: definition moved into src/anon/unit_001d68e0.cpp

extern "C" u32 func_001d6ab0(...);
extern u8 ys_indication_instance;

void func_001d6c88(void);  // 0x001d6c88: definition moved into src/anon/unit_001d68e0.cpp

extern "C" u32 YS__DATABUFF__Read(...);

void duplicate_unplaced_001d9d00(void) {
    u32 t7 = (u32)(0x0035u << 16);
    u32 v0 = YS__DATABUFF__Read(*(u32*)((u32)t7 + (s32)(10492)));
    t7 = (u32)(0x01d6u << 16);
    *(u32*)((u32)t7 + (s32)(-17752)) = v0;
}

extern u8 ryj_effect_allocator;

void duplicate_unplaced_001dc4b8(u32 a0) {
    u32 a1 = a0;
    u32 a0x = *(u32*)((u32)&ryj_effect_allocator + (s32)(0));
    u32 t6 = *(u32*)((u32)a0x + (s32)(0));
    u32 t7 = *(u32*)((u32)t6 + (s32)(4));
    ((void(*)(u32,u32))t7)(a0x, a1);
}

extern u8 pax_heap;

void duplicate_unplaced_001de978(u32 a0) {
    u32 a1 = a0;
    u32 a0x = *(u32*)((u32)&pax_heap + (s32)(0));
    u32 t6 = *(u32*)((u32)a0x + (s32)(0));
    u32 t7 = *(u32*)((u32)t6 + (s32)(4));
    ((void(*)(u32,u32))t7)(a0x, a1);
}

extern u8 pax_heap;

void duplicate_unplaced_001e0158(u32 a0) {
    u32 a1 = a0;
    u32 a0x = *(u32*)((u32)&pax_heap + (s32)(0));
    u32 t6 = *(u32*)((u32)a0x + (s32)(0));
    u32 t7 = *(u32*)((u32)t6 + (s32)(4));
    ((void(*)(u32,u32))t7)(a0x, a1);
}

extern u8 pax_heap;

void duplicate_unplaced_001e01b8(u32 a0) {
    u32 a1 = a0;
    u32 a0x = *(u32*)((u32)&pax_heap + (s32)(0));
    u32 t6 = *(u32*)((u32)a0x + (s32)(0));
    u32 t7 = *(u32*)((u32)t6 + (s32)(4));
    ((void(*)(u32,u32))t7)(a0x, a1);
}

extern "C" u32 func_00242ea8(...);
extern "C" u32 SOUND__createSe(...);

void func_002251c8(u32 a0);  // 0x002251c8: definition moved into src/anon/unit_00224780.cpp

extern "C" u32 dk_obj2d_is_registered(...);

void func_0022b638(u32 a0, u32 a1);  // 0022b638: moved to src/sasa/musical_target.cpp (linked unit)

extern u8 sa_musical_target_image;

extern "C" u32 YS__MEMBER__MEMBER(...);  // obj_set_header_bytes
extern u8 D_0035f060;

void func_00258120(u32 a0, u32 a1);  // 0x00258120: definition moved into src/anon/unit_00254020.cpp

extern "C" u32 TASK_MANAGER__hasTask(...);  // list_contains_id
extern "C" u32 func_00103eb0(...);
extern u8 D_00293b08;

u32 duplicate_unplaced_00293b70(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2;
    u32 (*fp_call0_00103eb0)() = (u32(*)())func_00103eb0;
    r2 = fp_call0_00103eb0();
    r4 = *(volatile u32*)((u32)r2 + (s32)(4));
    r5 = (u32)&D_00293b08;
    u32 (*fp_call4_00102a38)(u32, u32) = (u32(*)(u32,u32))TASK_MANAGER__hasTask;
    r2 = fp_call4_00102a38(r4, r5);
    return r2;
}

s32 func_001de2e0(u32 a0, u64 a1);  // 0x001de2e0: definition moved into src/anon/unit_001ddcf0.cpp

void ryj__PAX__ExecTask(void);  // 0x001de690: definition moved into src/anon/unit_001ddcf0.cpp

void effect_groups_prune_all(void);  // 0x001de6d0: definition moved into src/anon/unit_001ddcf0.cpp

void ryj__PAX__WatchTaskFinalizer(void);  // 0x001de710: definition moved into src/anon/unit_001ddcf0.cpp

u32 ryj__PAX__ReadRequest(u32 a0);  // 0x001de7b0: definition moved into src/anon/unit_001ddcf0.cpp

u32 duplicate_unplaced_001de948(u32 a0) {
    u32 a1 = a0;
    u32 r4 = pax_heap;
    u32 t7 = (u32)((Ta80VObj*)r4)->vt;
    u32 slot_00 = ((Ta80Vtbl*)t7)->slot_00;
    return ((u32(*)(u32, u32, u32))(u32)slot_00)(r4, a1, 0u);
}

u32 duplicate_unplaced_001e0128(u32 a0) {
    u32 a1 = a0;
    u32 r4 = pax_heap;
    u32 t7 = (u32)((Ta80VObj*)r4)->vt;
    u32 slot_00 = ((Ta80Vtbl*)t7)->slot_00;
    return ((u32(*)(u32, u32, u32))(u32)slot_00)(r4, a1, 0u);
}

u32 duplicate_unplaced_001e0188(u32 a0) {
    u32 a1 = a0;
    u32 r4 = pax_heap;
    u32 t7 = (u32)((Ta80VObj*)r4)->vt;
    u32 slot_00 = ((Ta80Vtbl*)t7)->slot_00;
    return ((u32(*)(u32, u32, u32))(u32)slot_00)(r4, a1, 0u);
}

// 001e0400: moved to src/anon/unit_001e0398.cpp

// 001e0a90: moved to src/rikeda/saveram_gumibattle.cpp

void duplicate_unplaced_001e0dc8(u32 a0) {
    u32 t7 = *(u32*)((u32)a0 + (s32)(32));
    u32 t5 = *(u32*)((u32)ryj_last_xemnus_laser_instance + (s32)(3524));
    t7 = (u32)(t7 << 6);
    t5 = (u32)(t5 + t7);
    *(u32*)((u32)t5 + (s32)(60)) = 0u;
}

void duplicate_unplaced_001e1ce0(u32 a0) {
    u32 s0 = a0;
    ryj__LAST_XEMNUS_LASER__setup(a0);
    u32 t6 = *(u32*)((u32)s0 + (s32)(3532));
    *(u32*)((u32)s0 + (s32)(3520)) = 1u;
    *(u32*)((u32)s0 + (s32)(3564)) = t6;
    *(u32*)((u32)s0 + (s32)(3560)) = 0u;
    *(u32*)((u32)s0 + (s32)(3556)) = 0u;
}

u32 duplicate_unplaced_001e4f00(void) {
    u32 v0 = ppp_counted_list_items();  // ptr_add4
    v0 = ppp_counted_list_skip(v0, 1u);
    v0 = dpd_set_monochrome_clut_data(v0);
    v0 = dpd_set_monochrome_rsd_data(v0);
    return dpd_set_monochrome_model_data(v0);
}

void ppp_vcache_alloc_tex(u32 a0, u32 a1);  // 0x001e5f40: definition moved into src/anon/unit_001e0cb8.cpp

void ppp_vcache_alloc_clut(u32 a0, u32 a1);  // 0x001e5f88: definition moved into src/anon/unit_001e0cb8.cpp

void obj_dec_timer(u32 a0);  // 0x001e6000: definition moved into src/anon/unit_001e0cb8.cpp

u32 func_001e6b90(void);  // 0x001e6b90: definition moved into src/anon/unit_001e0cb8.cpp

u32 fill_words(u32 a0, u32 a1, s32 a2);  // 0x001e7188: definition moved into src/anon/unit_001e0cb8.cpp

f32 duplicate_unplaced_001ed130(f32 a0, f32 a1) {
    f32 f0 = (f32)(a0 * a1);
    return (f32)(f0 - a0);
}

f32 duplicate_unplaced_001ed2d8(f32 a0, f32 a1) {
    return (f32)(a0 * a1);
}

f32 duplicate_unplaced_001ed488(f32 a0, f32 a1) {
    return (f32)(a0 * a1);
}

s32 ppp_rand_iv_scale(s32 a0, f32 a1);  // 0x001ed638: definition moved into src/anon/unit_001ec098.cpp

s8 ppp_rand_cv_scale(s8 a0, f32 a1);  // 0x001edb18: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_rand_up_cv_scale(s32 a0, f32 a1);  // 0x001edce0: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_rand_down_cv_scale(s32 a0, f32 a1);  // 0x001edea8: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_rand_hcv_scale(s32 a0, f32 a1);  // 0x001ee070: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_rand_up_hcv_scale(s32 a0, f32 a1);  // 0x001ee238: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_rand_down_hcv_scale(s32 a0, f32 a1);  // 0x001ee400: definition moved into src/anon/unit_001ec098.cpp

f32 duplicate_unplaced_001ee5c8(f32 a0, f32 a1) {
    return a0 * a1 - a0;
}

f32 duplicate_unplaced_001ee7a0(f32 a0, f32 a1) {
    return a0 * a1;
}

f32 duplicate_unplaced_001ee980(f32 a0, f32 a1) {
    return a0 * a1;
}

s32 ppp_srand_cv_scale(s32 a0, f32 a1);  // 0x001eeb60: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_srand_up_cv_scale(s32 a0, f32 a1);  // 0x001eed60: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_srand_down_cv_scale(s32 a0, f32 a1);  // 0x001eef68: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_srand_hcv_scale(s32 a0, f32 a1);  // 0x001ef170: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_srand_up_hcv_scale(s32 a0, f32 a1);  // 0x001ef370: definition moved into src/anon/unit_001ec098.cpp

s32 ppp_srand_down_hcv_scale(s32 a0, f32 a1);  // 0x001ef578: definition moved into src/anon/unit_001ec098.cpp

void ppp_point_loop_init(u32 a0, u8* a1);  // 0x001eff30: definition moved into src/anon/unit_001ef780.cpp

void ppp_scale_loop_init(u32 a0, u8* a1);  // 0x001f02b0: definition moved into src/anon/unit_001ef780.cpp

void pppEiDrawShipolyDes(u32 a0, u8* a1);  // 0x001f45f8: definition moved into src/anon/unit_001f45f8.cpp

extern "C" void KeLnsClm_Init(...);
extern "C" void KeLnsArnd_Init(...);
extern "C" void KeLnsCrn_Init(...);
extern "C" void KeLnsFls_Init(...);
void duplicate_unplaced_001fa928(u32 a0, u8* pppPrgCtx) {
    KeLnsArnd_Init(a0 + *((PppPrgCtx*)pppPrgCtx)->off + 160);
}

void duplicate_unplaced_001fab08(u32 a0, u8* pppPrgCtx) {
    u8* pppWorkLnsShp2 = (u8*)(a0 + *((PppPrgCtx*)pppPrgCtx)->off + 160);
    KeLnsClm_Init((u32)pppWorkLnsShp2);
    ((PppWorkLnsShp2*)pppWorkLnsShp2)->field_8 = 4;
}

void duplicate_unplaced_001facd0(u32 a0, u8* pppPrgCtx) {
    KeLnsCrn_Init(a0 + *((PppPrgCtx*)pppPrgCtx)->off + 160);
}

void duplicate_unplaced_001fae80(u32 a0, u8* pppPrgCtx) {
    KeLnsFls_Init(a0 + *((PppPrgCtx*)pppPrgCtx)->off + 160);
}

void duplicate_unplaced_001fb698(u32 a0, u8* pppPrgCtx) {
    KeLnsArnd_Init(a0 + *((PppPrgCtx*)pppPrgCtx)->off + 160);
}

void duplicate_unplaced_001fb870(u32 a0, u8* pppPrgCtx) {
    u8* pppWorkLnsShp2 = (u8*)(a0 + *((PppPrgCtx*)pppPrgCtx)->off + 160);
    KeLnsClm_Init((u32)pppWorkLnsShp2);
    ((PppWorkLnsShp2*)pppWorkLnsShp2)->field_8 = 4;
}

void duplicate_unplaced_001fba88(u32 a0, u8* pppPrgCtx) {
    KeLnsCrn_Init(a0 + *((PppPrgCtx*)pppPrgCtx)->off + 160);
}

void duplicate_unplaced_001fbc78(u32 a0, u8* pppPrgCtx) {
    KeLnsFls_Init(a0 + *((PppPrgCtx*)pppPrgCtx)->off + 160);
}

void pppRyjDrawShipolyDes(u32 a0, u8* a1);  // 0x002029a0: definition moved into src/anon/unit_002029a0.cpp

void pppRyjDrawShipolyBoneDes(u32 a0, u8* a1);  // 0x002039f8: definition moved into src/anon/unit_002039c0.cpp

s32 megabirth_filter_can_emit(u8* a0, u8* a1);  // 0x0020a060: definition moved into src/anon/unit_00209d68.cpp

s32 megabirth_model_filter_can_emit(u8* a0, u8* a1);  // 0x0020b4b8: definition moved into src/anon/unit_0020ad28.cpp

void pppRyjDrawMegaBirthUserCtrl(u32 a0, u8* a1);  // 0x0020ce60: definition moved into src/anon/unit_0020c580.cpp

void list_set_flag_clear(u8* a0, u32 a1);  // 0x00220088: definition moved into src/anon/unit_0021e988.cpp

void vec4_sub_length(u32 a0, u32 a1);  // 0x00222a00: definition moved into src/anon/unit_00222548.cpp

void sa__MUSICAL__setSuccess();  // 0x00224828: definition moved into src/anon/unit_00224780.cpp

s32 musical_update_max_combo();  // 0x00224890: definition moved into src/anon/unit_00224780.cpp

void duplicate_unplaced_00224950(u32 a0) {
    *(u8*)&musical_combo_pending = 1;
    *(u32*)&musical_combo_pending_arg = a0;
}

void func_00224b88(u32 a0);  // 0x00224b88: definition moved into src/anon/unit_00224780.cpp

void func_00224bd0();  // 0x00224bd0: definition moved into src/anon/unit_00224780.cpp

void sa__printTaskFinalizer(u8* a0);  // 0x00224f08: definition moved into src/anon/unit_00224780.cpp

void func_002255f0();  // 0x002255f0: definition moved into src/anon/unit_00224780.cpp

void func_00225208();  // 0x00225208: definition moved into src/anon/unit_00224780.cpp

u32 duplicate_unplaced_00225640(u32 a0, u32 a1, u32 a2) {
    u32 s16 = a2;
    u32 s17 = a1;
    u32 v = func_00227818(a0);
    u32 r = sa__EVENT_ALLOC__alloc(*(u32*)&sa_event_bgm_heap, v, s16);
    return sa__READ_WK__set_buffer(r, s17, s16);
}

extern "C" void read_wk_clear(...);
extern "C" u32 func_00225a30(...);
void duplicate_unplaced_00225690(u8* a0) {
    event_heap_free(*(u32*)&sa_event_bgm_heap, ((Ta80ReadWk*)a0)->buffer);
    read_wk_clear((u32)a0);
}

s32 sa__EVENT__is_waiting_cache_flush();  // 0x00225a68: definition moved into src/anon/unit_00224780.cpp

void read_wk_loaded_cb(u32 a0, u32 a1, u8* a2);  // 0x00226030: definition moved into src/anon/unit_00224780.cpp

void duplicate_unplaced_00226a78() {
    *(u32*)&sa_event_state = 0;
    *(u8*)&D_0035de27 = 0;
    *(u32*)&sa_event_file_thread = 0;
    *(u32*)&sa_event_ctrl_thread = 0;
    *(u32*)&D_0035de38 = 0;
    *(u32*)&sa_event_task_mgr = 0;
}

void duplicate_unplaced_00226f78(u32 a0) {
    *(u32*)&D_0035de5c = a0;
    *(u8*)&D_0035de54 = 1;
}

u8* find_loaded_read_wk(u32 a0, u32 a1);  // 0x00227bd8: definition moved into src/anon/unit_00224780.cpp

f32 func_00227c78(u16* a0);  // 0x00227c78: definition moved into src/anon/unit_00224780.cpp

u32 func_00227ca8(u16* a0);  // 0x00227ca8: definition moved into src/anon/unit_00224780.cpp

u8* func_00227d10(u32 a0);  // 0x00227d10: definition moved into src/anon/unit_00224780.cpp

u8* event_idx_find_data(u32 a0);  // 0x00227d58: definition moved into src/anon/unit_00224780.cpp

s32 sa__EVENT__getRestFrame();  // 0x002283f8: definition moved into src/anon/unit_00224780.cpp

void duplicate_unplaced_002289c0(u32 a0) {
    u32 s0 = a0;
    u32 vtbl = (u32)((Ta80VObj*)a0)->vt;
    void (*fn)(u32) = (void (*)(u32))((Ta80Vtbl*)vtbl)->slot_1c;
    fn(a0);
    sa__MUSICAL_GAUGE4__update(s0);
}

void duplicate_unplaced_00228e28(u32 a0) {
    u32 s0 = a0;
    u32 vtbl = (u32)((Ta80VObj*)a0)->vt;
    void (*fn)(u32) = (void (*)(u32))((Ta80Vtbl*)vtbl)->slot_1c;
    fn(a0);
    sa__MUSICAL_GAUGE3__calcCursorPos(s0);
}

void sa__MUSICAL_SCORE_BASE__updateInit(u32 a0);  // 00229448: moved to src/sasa/musical_score.cpp (linked unit)

void sa__MUSICAL_INPUT__initFace(u8* a0);  // 0022ab90: moved to src/sasa/musical_input.cpp (linked unit)

s32 sa__MUSICAL_INPUT__GoodScore(s32 a0);  // 0022afe8: moved to src/sasa/musical_input.cpp (linked unit)

void sa__MUSICAL_TARGET__update(u8* a0);  // 0022b5f0: moved to src/sasa/musical_target.cpp (linked unit)

u32 duplicate_unplaced_0022b7f0() {
    u32 result = (u32)sa_musical_2d_file_name;
    sprintf(result, (u32)(((u8*)&D_003710d0 + 104)), *(u32*)&region_data_language);
    strlen(result);  // strlen
    return result;
}

void func_0022bbc8();  // 0022bbc8: moved to src/sasa/event_movie.cpp (linked unit)

void func_0022beb0(u8* a0);  // 0022beb0: moved to src/sasa/event_countdown.cpp (linked unit)

u32 duplicate_unplaced_0022c4b8(u32 a0) {
    u32 result = (u32)sa_event_layout_file_name;
    sprintf(result, (u32)(((u8*)&D_003710d0 + 192)), *(u32*)&region_data_language, a0);
    strlen(result);  // strlen
    return result;
}

extern "C" u32 sa__EVENT__getLayoutFileName(...);
void duplicate_unplaced_0022c508() {
    u32 p = sa__EVENT__getLayoutFileName();
    func_00170518(p, (u32)-200, 0);
}

void sa__EVENT__vibTaskFinalizer(u8* a0);  // 0022cc08: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__set_bin_seq_obj_pause(u8* a0);  // 0022ce00: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__set_bin_seq_glow(u8* a0);  // 0022ce50: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__blackFogTaskFinalizer(u32* a0);  // 0022d068: moved to src/sasa/event_layout.cpp (linked unit)

void sa__EVENT__set_bin_sky_off(u8* a0);  // 0022d238: moved to src/sasa/event_layout.cpp (linked unit)

extern "C" u32 YS__EVENT__IsExecPreEvent(...);
void func_0022d358(u32 a0);  // 0x0022d358: definition moved into src/anon/unit_0022d358.cpp

void sa__EVENT__set_bin_wide_mask();  // 0x0022d688: definition moved into src/anon/unit_0022d358.cpp

extern "C" void func_0022d6d8() asm("_ZN2sa5EVENT7wide_onEv");

void sa__EVENT__set_bin_wide(u8* a0);  // 0x0022d728: definition moved into src/anon/unit_0022d358.cpp

void sa__EVENT__set_bin_wall_clip(u8* a0);  // 0x0022d778: definition moved into src/anon/unit_0022d358.cpp

u32 func_0022e110(u8* a0);  // 0x0022e110: definition moved into src/anon/unit_0022d358.cpp

extern "C" void read_wk_loaded_cb(...);
void duplicate_unplaced_0022e160(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a2;
    read_wk_loaded_cb(a0, a1, a2);
    ryj__PAX__Setup(((Ta80ReadWk*)s0)->pax_data);
}

void sa__EVENT__objScaleTaskFinalizer(u32* a0);  // 0x0022e7e8: definition moved into src/anon/unit_0022d358.cpp

void sa__EVENT__objTurnTaskFinalizer(u32* a0);  // 0x0022e9f8: definition moved into src/anon/unit_0022d358.cpp

void sa__EVENT__shadowAlphaTaskFinalizer(u32* a0);  // 0x0022ee00: definition moved into src/anon/unit_0022d358.cpp

void duplicate_unplaced_0022f5a0(u32 a0, u32 a1, u32 a2) {
    (void)a0;
    a1 |= 0x40000000;
    u32 s0 = a2;
    YS__OBJENTRY__ReadRequest(a1, 0xffffffff, 30);
    u8* v0 = func_00227d10(s0);
    v0[22] = 1;
}

f32 vec4_dot(f32* a0, f32* a1);  // 0x0022f8f0: definition moved into src/anon/unit_0022d358.cpp

void event_voice_play(u32* a0);  // 0x002326d0: definition moved into src/anon/unit_00231500.cpp

void duplicate_unplaced_00232718() {
    s32 t6 = *(s32*)&D_0035de2c - 1;
    t6 = (t6 < 0) ? 0 : t6;
    *(s32*)&D_0035de2c = t6;
}

void sa__EVENT__set_bin_seq_bgse(u8* a0);  // 0x00232d60: definition moved into src/anon/unit_00231500.cpp

u32 event_motion_wk_find(u32 a0);  // 0x00232e18: definition moved into src/anon/unit_00231500.cpp

void duplicate_unplaced_00236148() {
    u32 idx = *(u32*)&yi_mcard_cmd_type;
    void (*fn)() = *(void (**)())(((u8*)&yi_mcard_command_table) + (idx << 2));
    fn();
}

void YI__SPRITE__SetScale(u8* a0, f32 a1, f32 a2, f32 a3);  // 0x00237a68: definition moved into src/anon/unit_00237068.cpp

f32 yi_sequence_get_total_time(u8* a0);  // 0x00239bb8: definition moved into src/anon/unit_00239988.cpp

u32 duplicate_unplaced_00239cf0(u8* a0) {
    u32 index = ((Ta80Obj239cf0*)a0)->index;
    u32 t6 = 36;
    u32 table = ((Ta80Obj239cf0*)a0)->table;
    index = index * t6;
    index = index + table;
    u32 v0 = ((Ta80Ent36*)index)->field_2;
    return (v0 < 1);
}

void YI__SEQUENCE__SetXRotate(u8* a0, f32 a1);  // 0x00239d50: definition moved into src/anon/unit_00239988.cpp

void YI__SEQUENCE__SetYRotate(u8* a0, f32 a1);  // 0x00239da0: definition moved into src/anon/unit_00239988.cpp

void YI__SEQUENCE__SetZRotate(u8* a0, f32 a1);  // 0x00239df0: definition moved into src/anon/unit_00239988.cpp

f32 yi_sequence_get_active_scale_y(u8* a0);  // 0x0023a8e0: definition moved into src/anon/unit_00239988.cpp

extern "C" u32 yi_layout_get_anim_field(...);
u32 yi_layout_get_last_frame(u32 a0);  // 0x0023c5a0: definition moved into src/anon/unit_0023bc58.cpp

f32 layout_get_all_frame_scaled(u32 a0);  // 0x0023c6b8: definition moved into src/anon/unit_0023bc58.cpp

u32 YI__LAYOUT__isPlaying(u32 a0);  // 0x0023c900: definition moved into src/anon/unit_0023bc58.cpp

void duplicate_unplaced_0023cdb8() {
    yi_vibration_enabled = 1;
    yi_vibration_active = 0;
    yi_vibration_task_state = 0;
}

void duplicate_unplaced_0023d260() {
    menucommon_boot_reset_ids();
    Tz__CMData__Init();
    Tz__CmTop__ResetCurPos();

    u8 v13 = D_00349e20;
    u32 v12 = D_00349e1c;
    D_0035eb50 = (u8)(v13 < 1);
    D_0035eb54 = v12;
}

void duplicate_unplaced_0023d3d0() {
    u32 v0 = func_001058e8();
    memset(v0 + 16796, 0, 5124);
    Tz__Config__Init();
    newgame_clear_save_area();
    Tz__CmTop__ResetCurPos();
}

void Tz__MenuPad__Push();  // 0x0023ed00: definition moved into src/anon/unit_0023e5d0.cpp

void menubase_restore_pad_map();  // 0x0023ed38: definition moved into src/anon/unit_0023e5d0.cpp

void Tz__Layout__End();  // 0x0023ede8: definition moved into src/anon/unit_0023e5d0.cpp

u32 menu_alloc_caller(u32 a0);  // 0x0023ee30: definition moved into src/anon/unit_0023e5d0.cpp

extern "C" u32 YI__LAYOUT__SetNumber(...);
void Tz__Layout__update(u32 a0);  // 0x0023f168: definition moved into src/anon/unit_0023e5d0.cpp

extern "C" u32 func_0023a918(...);
u32 func_0023f6f8(u32 a0, u32 a1);  // 0x0023f6f8: definition moved into src/anon/unit_0023f5b8.cpp

void Tz__LayMsg__SetLayNum(u32 a0, u32 a1);  // 0x0023f778: definition moved into src/anon/unit_0023f5b8.cpp

void Tz__LayMsg__SetSeqNum(u32 a0, u32 a1);  // 0x0023f7a8: definition moved into src/anon/unit_0023f5b8.cpp

void duplicate_unplaced_0023fb00(u32 a0) {
    save_stack_heap = a0;
    save_stack_alloc();
    save_stack_count = 0;
}

void duplicate_unplaced_0023fb28() {
    save_stack_free();
    save_stack_heap = 0;
    save_stack_count = 0;
}

u32 global_heap_alloc_caller(u32 a0);  // 0x0023fb58: definition moved into src/anon/unit_0023f5b8.cpp

void duplicate_unplaced_0023fb90(u32 a0) {
    if (a0 != 0) {
        u32 a1 = a0;
        a0 = save_stack_heap;
        u32 t6 = *(u32*)a0;
        u32 slot_04 = ((Ta80Vtbl*)t6)->slot_04;
        ((void(*)(u32, u32))slot_04)(a0, a1);
    }
}

u32 tz_mcard_alloc_caller(u32 a0);  // 0x0023fdf0: definition moved into src/anon/unit_0023f5b8.cpp

void duplicate_unplaced_0023fe28(u32 a0) {
    if (a0 != 0) {
        u32 a1 = a0;
        a0 = mcard_allocator;
        u32 t6 = *(u32*)a0;
        u32 slot_04 = ((Ta80Vtbl*)t6)->slot_04;
        ((void(*)(u32, u32))slot_04)(a0, a1);
    }
}

void duplicate_unplaced_002409b8(u32 a0) {
    u32 s0 = a0;
    if (s0 == 0) {
        s0 = mcard_save_buf;
    }
    set_global_crc_m1();  // set_global_crc_m1
    crc_byte_update(s0, 8);  // crc_byte_update
    crc_byte_update(s0 + 12, 0x10FB4);  // crc_byte_update
}

void duplicate_unplaced_00240b48(u32 a0) {
    u32 s0 = a0;
    if (s0 == 0) {
        s0 = mcard_save_buf;
    }
    a0 = func_001058e8();
    memcpy(a0, s0, 0x10FC0);
}

void duplicate_unplaced_00240e10() {
    Tz__MCard__MakeFname();

    u32 t5 = m_card_info;
    u32 a1 = mcard_dir_entries;
    u32 a3 = mcard_fname_buf;
    u32 a0 = (u32)*(s8*)t5;
    YI__MCARD__EntryInfoRoot(a0, a1, 99, a3, 0);
}

void duplicate_unplaced_00240fd8(s32 cur, u32 a1) {
    if (cur < 0) {
        u32 t7 = m_card_info;
        cur = ((Ta80MCardHdr*)t7)->cur;
    }

    u32 t5 = m_card_info;
    u32 t6 = ((u32)cur) << 5;
    t6 += t5;
    u32 t7 = ((Ta80MCardEntry*)t6)->flags;
    t7 |= a1;
    ((Ta80MCardEntry*)t6)->flags = t7;
}

void duplicate_unplaced_00241320() {
    u32 a0 = mcard_local_save_list;
    u32 cur = ((Ta80MCardSlots*)a0)->cur;
    a0 += cur * 40;
    a0 += 8;
    memset(a0, 0, 40);
}

void duplicate_unplaced_00241528() {
    strlen(mcard_fname_buf);  // strlen
    u32 a1 = mcard_fname_buf;
    u32 t6 = m_card_info;
    u32 a0 = (u32)*(s8*)t6;
    YI__MCARD__EntryDelete(a0, a1, 0);
}

void duplicate_unplaced_00241568() {
    u32 t6 = m_card_info;
    u32 a0 = (u32)*(s8*)t6;
    u32 a1 = mcard_fname_buf;
    YI__MCARD__EntryMakeFile(a0, a1, 0, 0, 0);
}

void duplicate_unplaced_00241740(s32 cur) {
    if (cur < 0) {
        u32 t6 = m_card_info;
        cur = ((Ta80MCardHdr*)t6)->cur;
    }
    Tz__MCard__SetFileInfo((u32)cur, 0, 19);
}

u32 duplicate_unplaced_00241770(s32 cur) {
    if (cur < 0) {
        u32 t7 = m_card_info;
        cur = ((Ta80MCardHdr*)t7)->cur;
    }

    u32 t7 = m_card_info;
    u32 t6 = ((u32)cur) << 5;
    t6 += t7;
    s32 flags = (s32)((Ta80MCardEntry*)t6)->flags;
    flags >>= 4;
    return (u32)(flags & 1);
}

void Tz__McSys__SetGameClear(u32 a0, u32 a1);  // 0x002420d8: definition moved into src/anon/unit_00241fd0.cpp

void Tz__McSys__randomize_tail(u32 a0);  // 0x00242258: definition moved into src/anon/unit_00241fd0.cpp


void Tz__Crc__Term();  // 002422f0: moved to src/tozawa/crc.cpp (linked unit)

u32 tz_heap_alloc_caller(u32 a0);  // 00242330: moved to src/tozawa/crc.cpp (linked unit)

void duplicate_unplaced_00242368(u32 a0) {
    if (a0 != 0) {
        u32 a1 = a0;
        a0 = tz_heap_allocator;
        u32 t6 = *(u32*)a0;
        u32 slot_04 = ((Ta80Vtbl*)t6)->slot_04;
        ((void(*)(u32, u32))slot_04)(a0, a1);
    }
}

u32 duplicate_unplaced_002424c0(u32 a0) {
    u32 s0 = a0;
    u32 t7 = ((Ta80Save*)func_001058e8())->munny;
    u32 v0 = 0x000F423F;
    t7 += s0;
    return (u32)!((u32)(v0 < t7));
}

void Tz__MenuSound__SetCommonSE(u32 a0);  // 0x002425d0: definition moved into src/anon/unit_00242478.cpp


void duplicate_unplaced_00242a28(u32 a0) {
    u32 s0 = a0 & 0xFF;
    s0 = (u32)(0 < s0);
    u32 v0 = (u32)&((Ta80Save*)func_001058e8())->opt;
    u32 flags = ((Ta80SaveFlags*)v0)->flags;
    flags &= (u32)-2;
    flags |= s0;
    ((Ta80SaveFlags*)v0)->flags = flags;
}

void duplicate_unplaced_00242b10(u32 a0) {
    u32 s0 = a0 & 0xFF;
    s0 = (u32)(0 < s0);
    u32 v0 = (u32)&((Ta80Save*)func_001058e8())->opt;
    u32 flags = ((Ta80SaveFlags*)v0)->flags;
    flags &= (u32)-9;
    flags |= s0 * 8;
    ((Ta80SaveFlags*)v0)->flags = flags;
}

void duplicate_unplaced_00242b88(u32 a0) {
    u32 s0 = a0 & 0xFF;
    s0 = (u32)(s0 < 1);
    u32 v0 = (u32)&((Ta80Save*)func_001058e8())->opt;
    u32 flags = ((Ta80SaveFlags*)v0)->flags;
    flags &= (u32)-17;
    flags |= s0 * 16;
    ((Ta80SaveFlags*)v0)->flags = flags;
}

void duplicate_unplaced_00242ca0(u32 a0) {
    u32 s0 = a0 & 0xFF;
    s0 = (u32)(s0 < 1);
    u32 v0 = (u32)&((Ta80Save*)func_001058e8())->opt;
    u32 flags = ((Ta80SaveFlags*)v0)->flags;
    flags &= (u32)-65;
    flags |= s0 * 64;
    ((Ta80SaveFlags*)v0)->flags = flags;
}

void duplicate_unplaced_00242d10(u32 a0) {
    u32 s0 = a0 & 0xFF;
    s0 = (u32)(0 < s0);
    u32 v0 = (u32)&((Ta80Save*)func_001058e8())->opt;
    u32 flags = ((Ta80SaveFlags*)v0)->flags;
    flags &= (u32)-129;
    flags |= s0 * 128;
    ((Ta80SaveFlags*)v0)->flags = flags;
}

void duplicate_unplaced_00242d80(u32 a0) {
    u32 s0 = a0 & 0xFF;
    s0 = (u32)(0 < s0);
    u32 v0 = (u32)&((Ta80Save*)func_001058e8())->opt;
    u32 flags = ((Ta80SaveFlags*)v0)->flags;
    flags &= (u32)-257;
    flags |= s0 * 256;
    ((Ta80SaveFlags*)v0)->flags = flags;
}

void cache_buff_free_if_nonnull(u32 a0);  // 0x00243130: definition moved into src/anon/unit_00242478.cpp

void heft_push_cursor();  // 0x00244988: definition moved into src/anon/unit_00242478.cpp

void heft_pop_cursor();  // 0x002449c0: definition moved into src/anon/unit_00242478.cpp

void queue_push_word();  // 0x002467b8: definition moved into src/anon/unit_00242478.cpp

void heco_pop_cursor_pos();  // 0x002467f0: definition moved into src/anon/unit_00242478.cpp

u32 heco_get_item_info(u32 a0);  // 0x002468a0: definition moved into src/anon/unit_00242478.cpp

void mumi_push_cursor_pos();  // 0x00249148: definition moved into src/anon/unit_00247ff0.cpp

void mumi_pop_cursor_pos();  // 0x00249180: definition moved into src/anon/unit_00247ff0.cpp

void trte_push_cursor_pos();  // 0x0024abb0: definition moved into src/anon/unit_00249ef0.cpp

void trte_pop_cursor_pos();  // 0x0024abe8: definition moved into src/anon/unit_00249ef0.cpp

u32 entry36_by_index(u32 a0);  // 0x0024ac38: definition moved into src/anon/unit_00249ef0.cpp

void hbte_push_cursor_pos();  // 0x0024c618: definition moved into src/anon/unit_0024ba58.cpp

void hbte_pop_cursor_pos();  // 0x0024c650: definition moved into src/anon/unit_0024ba58.cpp

void ttpt_push_cursor_pos();  // 0x0024df58: definition moved into src/anon/unit_0024cda8.cpp

void ttpt_pop_cursor_pos();  // 0x0024df90: definition moved into src/anon/unit_0024cda8.cpp

u32 ttpt_get_item_count();  // 0x0024dfe0: definition moved into src/anon/unit_0024cda8.cpp

u32 ttpt_get_pos_table();  // 0x0024e058: definition moved into src/anon/unit_0024cda8.cpp

void refresh_global_record();  // 0x0024f2d0: definition moved into src/anon/unit_0024e7e8.cpp

void ttmy_push_cursor_pos();  // 0x0024f310: definition moved into src/anon/unit_0024e7e8.cpp

void ttmy_pop_cursor_pos();  // 0x0024f348: definition moved into src/anon/unit_0024e7e8.cpp

void duplicate_unplaced_00251e90(u32 a0) {
    a0 <<= 3;
    u32 a2 = a0 + (u32)&D_00372610;
    Tz__MenuUtil__GetLaySeq(cana_layout, (u32)&D_00372608, a2);
}

void duplicate_unplaced_00252618() {
    u32 v0 = func_002891e8(cana_top_sel);
    v0 = cana_sel_to_item_index(v0);

    u32 t7 = 6;
    v0 = v0 * t7;

    v0 = v0 + (u32)&D_00372650;
    u32 a1 = (u32)((Ta80Ent6*)v0)->field_2;
    func_0028dac8(D_0035ee7c, a1);
}

void alca_next_lay_when_done();  // 0x00252ba8: definition moved into src/anon/unit_00250fb8.cpp

void alca_exit_when_lay_done();  // 0x00252bf0: definition moved into src/anon/unit_00250fb8.cpp

void func_00252f98();  // 0x00252f98: definition moved into src/anon/unit_00250fb8.cpp

void cmdata_release_slot(u32 a0);  // 0x002537e0: definition moved into src/anon/unit_002530c8.cpp

u32 duplicate_unplaced_002538f8(u32 a0) {
    a0 <<= 4;
    u32 t7 = a0 + (u32)&cmdata_entries;
    u32 flags = ((Ta80Ent16*)t7)->flags;
    u8 b = (u8)(flags & 1);
    return (u32)b;
}

u32 duplicate_unplaced_00258068(s32 a0) {
    s32 v0 = (s32)(u32)cm_top_enabled_selectors;
    v0 = v0 >> a0;
    u8 b = (u8)(v0 & 1);
    return (u32)b;
}

void duplicate_unplaced_00258d58(u32 a0, u32 a1, u32 a2) {
    cm_comm_num_blank_seq = (u16)a0;
    cm_comm_time_separator_seq = (u16)a1;
    cm_comm_time_digit_seq = (u16)a2;
}

void duplicate_unplaced_00258d78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s2 = a1;
    u32 s1 = a3;
    set_short_pair(a0, a2);
    timedraw_set_values(a0, s2, s1);
}

void duplicate_unplaced_00259570(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s1 = a1;
    u32 s0 = a3 & 0xFF;
    u32 itemIcon = Tz__CmComm__GetItemIcon(a0, a2 & 0xFF);
    func_002595b8(itemIcon, s1, s0);
}

void duplicate_unplaced_0025a1d0() {
    OvlShop__ItemShop__SetupConfirm();
    Tz__SelHist__Create(0, (u32)D_00372eea, 0);
    func_00240be0();
}

void duplicate_unplaced_0025ccc0() {
    u32 v0 = func_0014aba8();
    func_0014aa58(v0, 15, 0);
    func_00287cc0(0);
}

void cmsave_map_jump_when_faded();  // 0x0025ccf0: definition moved into src/anon/unit_002588e8.cpp

void duplicate_unplaced_0025cd40() {
    u32 v0 = func_0014aba8();
    func_0014aa58(v0, 15, 0);
    sound_stream_fade(60);
    func_00287cc0(0);
}

void duplicate_unplaced_0025dba8() {
    OvlShop__ItemShop__SetupConfirm();
    func_00240be0();
    Tz__SelHist__Create(0, 0x8A7F, 0);
}

void func_00262118();  // 0x00262118: definition moved into src/anon/unit_0025f6b8.cpp

extern "C" u32 cmtop_any_obj_exists(...);
u32 Tz__CmItem__isExistTop();  // 0x00262160: definition moved into src/anon/unit_0025f6b8.cpp

extern "C" void func_00262538() asm("_ZN2Tz9ScrollBar7FadeOutEv");

u32 duplicate_unplaced_00263d70() {
    u32 task_mgr = ((Ta80Sys*)func_00103eb0())->task_mgr;
    return ((u32(*)(u32, u32, u32, const char*, u32))TASK_MANAGER__create_thread)(task_mgr, 0u, 2000u, (const char*)&D_00263db0, 4096u);
}

u32 Tz__IShopInfo__ChkData(void* a0);  // 0x00263eb8: definition moved into src/anon/unit_002632d0.cpp

extern "C" u32 func_00256e80(...);
void Tz__CmStat__FadeOutAll();  // 0x00264408: definition moved into src/anon/unit_002640a8.cpp

void Tz__CmStat__LeaveAll();  // 0x00264458: definition moved into src/anon/unit_002640a8.cpp

u32 global_ptr_by_flag32();  // 0x00267248: definition moved into src/anon/unit_00265580.cpp

u32 cmstat_mask_count_bits();  // 0x002674b8: definition moved into src/anon/unit_00265580.cpp

u32 duplicate_unplaced_002691c8() {
    Tz__CmTop__SetupWarningWin(0x846au, 0u);
    Tz__CmTop__SetupWarningConfirm(1u);
    return func_00287cc0(0u);
}

u32 duplicate_unplaced_00269378() {
    Tz__CmTop__SetupWarningWin(0xc22eu, 0u);
    Tz__CmTop__SetupWarningConfirm(0u);
    return func_00287cc0(0u);
}

u32 duplicate_unplaced_0026dcb8() {
    Tz__Selector__Init();
    func_00287bd0(0u, 0u);
    u32 task_mgr = ((Ta80Sys*)func_00103eb0())->task_mgr;
    return ((u32(*)(u32, u32, u32, const char*, u32))TASK_MANAGER__create_thread)(task_mgr, 0u, 2000u, (const char*)&D_0026dd40, 4096u);
}

void duplicate_unplaced_0026dd18(u32 a0, u32 a1, s32 a2) {
    *(u32*)(u32)&D_0035f118 = a0;
    *(u32*)(u32)&selector_data = a1;
    if (a2 < 0) {
        return;
    }
    *(u8*)(u32)&D_0035f120 = (u8)a2;
}

void cmcustom_fade_out_windows();  // 0x0026ede0: definition moved into src/anon/unit_0026c450.cpp

extern "C" void func_0026ee30() asm("_ZN2Tz8CmCustom8LeaveAllEv");

u32 cmcustom_any_obj_or_scroll_busy();  // 0x00272428: definition moved into src/anon/unit_00271e08.cpp

void journal_msg_load_once();  // 0x00274db8: definition moved into src/anon/unit_002748a0.cpp

void jiminy_message_init_once();  // 0x00274e08: definition moved into src/anon/unit_002748a0.cpp

void jiminy_message_exit();  // 0x00274e50: definition moved into src/anon/unit_002748a0.cpp

void jiminy_restore_parent_seq();  // 0x00276300: definition moved into src/anon/unit_002748a0.cpp

void jiminy_clear_tables();  // 0x00276598: definition moved into src/anon/unit_002748a0.cpp

void Tz__Jiminy__FadeOutHelp();  // 0x00276dc0: definition moved into src/anon/unit_002748a0.cpp

u32 global_ptr_by_flag2();  // 0x00276fa8: definition moved into src/anon/unit_002748a0.cpp

extern "C" void func_00277128() asm("_ZN2Tz9CmAbility8LeaveAllEv");

u32 Tz__CmAbility__isExistSelList();  // 0x0027a1c8: definition moved into src/anon/unit_0027a108.cpp

u32 cmability_get_item_entry(u32 a0);  // 0x0027bba0: definition moved into src/anon/unit_0027a6d8.cpp

u32 cmconfig_get_option_table(u32 a0);  // 0x0027d4f0: definition moved into src/anon/unit_0027d2e8.cpp

void duplicate_unplaced_0027dc20(u32* a0, u32* a1) {
    *a0 = *(u32*)(u32)&D_0035f240;
    *a1 = *(u32*)(u32)&D_0035f23c;
}

void clear_global_call6();  // 0x002804f0: definition moved into src/anon/unit_0027f2b0.cpp

u32 func_002811b0(u32 a0, s32 a1);  // 0x002811b0: definition moved into src/anon/unit_0027f2b0.cpp

u32 func_00281388(u32 a0) {
    u32 result = 0u;
    if (a0 == 1u || a0 == 4u || a0 == 5u) {
        result = 1u;
    }
    return result;
}

void func_002814f0(u32 a0, u32 a1);  // 0x002814f0: definition moved into src/anon/unit_0027f2b0.cpp

u32 cmitem_is_exist_help();  // 0x00281be0: definition moved into src/anon/unit_0027f2b0.cpp

void func_00281e20();  // 0x00281e20: definition moved into src/anon/unit_00281cf0.cpp

void duplicate_unplaced_00281e70(u32 a0) {
    *(u32*)(u32)&cm_item_help_sprite = a0;
    *(u8*)(u32)&D_0035f299 = 0u;
}

void duplicate_unplaced_00281e88(u32 a0) {
    u32 s0 = a0;
    func_00281f40(s0, 0u);
    Tz__ItemInfo__SetItemInfo(s0);  // memset_1920
    item_info_clear_table(s0);
    Tz__ItemInfo__ItemInfo(s0);
}

void duplicate_unplaced_00281ec8(u32 a0) {
    u32 s0 = a0;
    func_00281f40(s0, 0u);
    Tz__ItemInfo__SetItemInfo(s0);  // memset_1920
    item_info_clear_table(s0);
    Tz__ItemInfo__ItemInfo(s0);
}

u32 duplicate_unplaced_00282228(u32 a0, u32 a1, u32 a2) {
    (void)a0;
    u32 m = 1u << a1;
    return (u32)((a2 & m) != 0u);
}

void cmtutorial_fade_out_in_mode37();  // 0x00283180: definition moved into src/anon/unit_00282c68.cpp

void Tz__CmTutorial__FadeOutAll();  // 0x002831b0: definition moved into src/anon/unit_00282c68.cpp

u32 duplicate_unplaced_002831e0(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 s1 = a1;
    func_00257708(1u);
    *(u32*)(*(u32*)(u32)&cm_tutorial_state) = s1;
    Tz__CmTutorial__GetDrawList(s0);
    Tz__CmTutorial__Setup();
    return Tz__CmTutorial__CreateList();
}

u32 duplicate_unplaced_00284048() {
    if (func_00290940(*(u32*)(u32)&D_0035f2b0) != 0u) {
        func_00290a60(*(u32*)(u32)&D_0035f2b0);
    }
    return func_00170320(5100u);
}

void duplicate_unplaced_00284ea8() {
    global_cleanup();
    u32 a0 = func_00103580();
    u32 vt = *(u32*)a0;
    u32 fn = ((Ta80Vtbl*)vt)->slot_04;
    ((void(*)(u32, u32))fn)(a0, *(u32*)(u32)&ending_sound_buffer);
    *(u32*)(u32)&ending_sound_buffer = 0u;
}

void ending_load_menu_file();  // 0x00285418: definition moved into src/anon/unit_002853b8.cpp

u32 Tz__Ending__isExistWin();  // 0x00285728: definition moved into src/anon/unit_002853b8.cpp

void mg2dtron_leave_entry(void* a0, u32 a1);  // 0x00287880: definition moved into src/anon/unit_00286d28.cpp

void Tz__Mg2DTron__Leave(void* a0);  // 0x002878c8: definition moved into src/anon/unit_00286d28.cpp

void duplicate_unplaced_00287b30() {
    menu_base_mode_max = 0;
    menu_base_chg_mode = -1;
    menu_base_s_mode_max = 0;
    menu_base_mode = 0;
    store_global_m1_pair(0);
}

void duplicate_unplaced_00287b98() {
    menu_base_mode = menu_base_mode - 1;
    store_global_m1_pair();
    clear_global_flag_return_m1();  // clear_global_flag_return_m1
}

void duplicate_unplaced_00287d08() {
    menu_base_phase = 0;
    D_0035f310 = -1;
}

extern "C" u32 func_00167f18(...);
s32 duplicate_unplaced_00288088() {
    u64 v0 = ((Ta80Obj167f18*)func_00167f18(0))->field_8;
    return (s32)(v0 != 0ull);
}

void menubasic_leave_fade_obj();  // 0x002885d0: definition moved into src/anon/unit_002880b8.cpp

void duplicate_unplaced_00288c20(void* a0) {
    if (a0 != (void*)0) {
        void* obj = menu_pad_owner;
        ((void (*)(void*, void*))(((Ta80VObj*)obj)->vt->slot_04))(obj, a0);
    }
}

void duplicate_unplaced_00288c58(void* a0, u32 a1) {
    u8* s1 = (u8*)a0;
    u32 s0 = a1 << 3;
    ((Ta80Select*)s1)->buf_28 = Tz__Select__Alloc(a1 << 2);
    ((Ta80Select*)s1)->buf_2c = Tz__Select__Alloc(s0);
    ((Ta80Select*)s1)->buf_30 = Tz__Select__Alloc(s0);
}


u32 func_00289358(void* a0);  // 0x00289358: definition moved into src/anon/unit_00288b00.cpp

void duplicate_unplaced_0028af90(void* a0, s32 a1) {
    u32 t7;
    if (a1 >= 0) {
        t7 = (u32)a1;
        goto done;
    } else {
        t7 = (u32)((Ta80Obj28af90*)a0)->field_4;
    }
done:
    ((Ta80Obj28af90*)a0)->field_16 = (u16)t7;
}

void Tz__LaySeq__SetSeqNum(void* a0, void* a1);  // 0x0028b4c0: definition moved into src/anon/unit_00288b00.cpp

void Tz__LaySeq__SetLayNum(void* a0, void* a1);  // 0x0028b4f0: definition moved into src/anon/unit_00288b00.cpp

void Tz__LaySeqMess__SetLayNum(void* a0, void* a1);  // 0x0028b6f0: definition moved into src/anon/unit_00288b00.cpp

void Tz__LaySeqMess__SetSeqNum(void* a0, void* a1);  // 0x0028b720: definition moved into src/anon/unit_00288b00.cpp

void duplicate_unplaced_0028cc40(void* a0) {
    if (a0 != (void*)0) {
        void* obj = menu_cursor_sel;
        ((void (*)(void*, void*))(((Ta80VObj*)obj)->vt->slot_04))(obj, a0);
    }
}

extern "C" u32 func_0028ddd8(s32) asm("_ZN2Tz8MenuUtil11GetFontTypeEi");

void duplicate_unplaced_0028e710(void* a0, u32 a1) {
    u8* s0 = (u8*)a0;
    u32 s1 = a1;
    dk_obj2d_is_registered(s0);
    ((Ta80Obj28e*)s0)->field_30 = s1;
}

extern "C" u32 func_0023aa18(...);
extern "C" u32 func_0023aa38(...);
void duplicate_unplaced_0028eab8(void* a0, void* a1) {
    u8* s0 = (u8*)a1 + 24;
    u8* s1 = (u8*)a0;
    ((Ta80Obj28e*)s1)->field_24 = func_0023aa18(s0);
    ((Ta80Obj28e*)s1)->field_28 = func_0023aa38(s0);
}

void multiseq_set_field2c(void* a0, f32 a1);  // 0028eb00: moved to src/anon/unit_0028c878.cpp

void multiseq_set_seq_field164(void* a0, s32 a1, f32 a2);  // 0028eb38: moved to src/anon/unit_0028c878.cpp

void func_0028f7a0();  // 0028f7a0: moved to src/anon/unit_0028f1e0.cpp

u32 munnydraw_is_exist(void* a0);  // 00290060: moved to src/anon/unit_0028f1e0.cpp

u32 timedraw_is_exist(void* a0);  // 00290580: moved to src/anon/unit_0028f1e0.cpp

void duplicate_unplaced_00290a10(void* a0, void* a1, void* a2) {
    u8* s1 = (u8*)a0;
    void* s0 = a2;
    u32 v0 = func_001708f8(a1, (u32)-1);
    Tz__MenuFile__buildData((u32)s1, v0, (u32)s0);
    ((Ta80MenuFile*)s1)->built = 1;
}

u32 duplicate_unplaced_002925c0() {
    u32 result = func_00103eb0();
    u32 task_mgr = ((Ta80Sys*)result)->task_mgr;
    result = TASK_MANAGER__create_thread(task_mgr, 0, 0x000222e0u, (u32)func_00292608, 4096u);
    ((TASK*)result)->finalizer = (u32)D_00292620;
    return result;
}

void Tz__ChgMember__Exit();  // 0x00293780: definition moved into src/anon/unit_00292e60.cpp

u32 jminfo_alloc(u32 a0);  // 0x00293f40: definition moved into src/anon/unit_00292e60.cpp

void duplicate_unplaced_00293f78(u32 a0) {
    if (a0 != 0) {
        u32 base = 0x00360000u;
        u32 obj = *(u32*)(base + (s32)-2704);
        u32 vtbl = *(u32*)obj;
        u32 fn = ((Ta80Vtbl*)vtbl)->slot_04;
        ((void(*)(u32, u32))fn)(obj, a0);
    }
}

u32 duplicate_unplaced_00293fc0() {
    u32 base = 0x00360000u;
    func_00290940(*(u32*)(base + (s32)-2700));
    u32 v0 = func_00293db8(0, 0);
    return Tz__MenuFile__buildData(*(u32*)(base + (s32)-2700), v0, 43);
}

u32 duplicate_unplaced_002943b0(void* a0) {
    u32 d = ((Ta80BitIdx*)a0)->bit;
    u32 base = 0x00360000u;
    u32 table = *(u32*)(base + (s32)-2696);
    u32 off = (d >> 5) << 2;
    u32 shift = d & 31;
    off = off + table;
    u32 mask = 1u << shift;
    u32 v = *(u32*)off;
    v = v & mask;
    return 0u < v;
}

s32 duplicate_unplaced_00295228(u32 a0) {
    u32 s1 = a0;
    u32 base = func_00294000(0);
    u32 s0 = base + 16;
    u32 idx = Tz__JmWorldSel__GetCur2Idx(s1);
    idx = idx << 4;
    idx = idx + s0;
    return *(s8*)idx;
}

void jmworldsel_on_cursor_move();  // 0x00295668: definition moved into src/anon/unit_00292e60.cpp

extern "C" u32 jmdic_info3_entry(...);
void func_0029dd60() {
    s16 tmp;
    u32 v0 = func_00276638(15);
    u32 base = 0x00360000u;
    v0 = v0 << 1;
    v0 = v0 + *(u32*)(base + (s32)-2644);
    v0 = jmdic_info3_entry((u32)(s16)((Ta80JmEnt*)v0)->id);
    tmp = ((Ta80JmInfo3*)v0)->field_1;
    unitload_add_ids(&tmp, 1);
}

u32 jmdic_is_base_win_loop();  // 0x0029e0f8: definition moved into src/anon/unit_0029d008.cpp

void Tz__JmAnsem__LeaveAll();  // 0x0029ee38: definition moved into src/anon/unit_0029d008.cpp

u32 duplicate_unplaced_002a01c8(u32 a0) {
    u32 s0 = a0;
    u32 v0 = func_00294000(4);
    s0 = s0 << 3;
    v0 = v0 + 16;
    return v0 + s0;
}

u32 duplicate_unplaced_002a0360() {
    u32 base = 0x00360000u;
    u32 p = *(u32*)(base + (s32)-2608);
    s32 result = *(s8*)p;
    u32 v0 = func_00276c18();
    result = (result != 0);
    if (v0 == 0) {
        return (u32)result;
    }
    return 1;
}

u32 select_id_by_check();  // 0x002a3910: definition moved into src/anon/unit_002a3648.cpp

u32 duplicate_unplaced_002a6368(u32 a0) {
    u32 s0 = a0;
    u32 v0 = func_00294000(6);
    s0 = s0 << 3;
    v0 = v0 + 16;
    return v0 + s0;
}

void Tz__JmSynthe__LeaveAll();  // 0x002a6a18: definition moved into src/anon/unit_002a5a90.cpp

u32 Tz__JmSynthe__isEnableRecipe();  // 0x002a7490: definition moved into src/anon/unit_002a7308.cpp

void Tz__JmMiniGame__LeaveAll();  // 0x002a7760: definition moved into src/anon/unit_002a7308.cpp

u32 duplicate_unplaced_002a7f20(u32 a0) {
    u32 s0 = a0;
    u32 v0 = func_00294000(7);
    s0 = s0 << 3;
    v0 = v0 + 16;
    return v0 + s0;
}

u32 duplicate_unplaced_002a8920() {
    u32 v0 = *(u8*)func_001d56c8();
    return v0 >= 2u;
}

void Tz__JmQuest__LeaveAll();  // 0x002a8a88: definition moved into src/anon/unit_002a8748.cpp

u32 duplicate_unplaced_002a92a0(u32 a0) {
    u32 s0 = a0;
    u32 v0 = func_00294000(8);
    s0 = s0 << 4;
    v0 = v0 + 16;
    return v0 + s0;
}

void duplicate_unplaced_002b6530(u32 a0) {
    if (a0 == 0) {
        u32 base = 0x00360000u;
        a0 = *(u32*)(base + (s32)-2340);
    }
    func_00290a60(a0);
}

u32 duplicate_unplaced_002ba140(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a1;
    u32 s1 = a0;
    SOUND__destroyIopVoiceBank(s1);
    u32 s2 = a2;
    return ssl_iop_voice_transfer(s1, s0, s2);
}

u32 duplicate_unplaced_002ba1b8(u32 a0, u32 a1, u32 a2) {
    u32 s0 = a1;
    u32 s1 = a0;
    SOUND__destroySeBank(s1);
    u32 s2 = a2;
    return ssl_se_transfer(s1, s0, s2);
}

void duplicate_unplaced_002ba8a8() {
    ssl_bgm_stop(0);
    ssl_bgm_stop(1);
    ((void(*)(u32, u32, u32))ssl_se_stop)(0xffffff9cu, 0xffffffffu, 0);
    func_002baa60();
    ssl_pcm_stop();
}

void duplicate_unplaced_002ba948() {
    ssl_bgm_fade(0, 12288, 240);
    ssl_bgm_fade(1, 12288, 240);
}

void sound_cpp_static_init(u32 a0, u32 a1);  // 0x002bac08: definition moved into src/anon/unit_002b9ab8.cpp

// 002bac78: moved to src/anon/unit_002bac78.cpp

void se_number_split(s32 a0, s32* a1, s32* a2);  // 0x002bb0a0: definition moved into src/anon/unit_002bb070.cpp

void se3d_node_check_handle(u32 a0);  // 0x002bb0e0: definition moved into src/anon/unit_002bb070.cpp

void obj_init_with_temp_blocks(u32 a0, u32 a1);  // 0x002bb180: definition moved into src/anon/unit_002bb070.cpp

void se3d_node_set_pos(void* a0, void* a1);  // 0x002bb5a8: definition moved into src/anon/unit_002bb070.cpp

void find_entry12_set_field(s32 a0, u32 a1, u32 a2);  // 0x002bc9a8: definition moved into src/anon/unit_002bc978.cpp

s32 table_find_word(s32 a0, u32 a1);  // 0x002bca48: definition moved into src/anon/unit_002bc978.cpp

s32 se_bank_lookup_loaded(s32 a0, u32 a1);  // 0x002bcd60: definition moved into src/anon/unit_002bc978.cpp

void se_bank_reset_entry(s32 a0, u32 a1);  // 0x002bcda8: definition moved into src/anon/unit_002bc978.cpp

void find_entry12_set_flag(u32* a0, u32 a1);  // 0x002bce10: definition moved into src/anon/unit_002bc978.cpp

void SE_BANK__objectDestroy();  // 0x002bcfa0: definition moved into src/anon/unit_002bc978.cpp

void SE_BANK__backGroundClear(u32* a0);  // 0x002bcfe8: definition moved into src/anon/unit_002bc978.cpp

void SE_BANK__backGroundDestroy();  // 0x002bd030: definition moved into src/anon/unit_002bc978.cpp

void SE_BANK__footStepClear(u32* a0);  // 0x002bd078: definition moved into src/anon/unit_002bc978.cpp

void SE_BANK__footStepDestroy();  // 0x002bd0b8: definition moved into src/anon/unit_002bc978.cpp

void SE_BANK__weaponClear(u32* a0);  // 0x002bd100: definition moved into src/anon/unit_002bc978.cpp

void SE_BANK__weaponDestroy();  // 0x002bd140: definition moved into src/anon/unit_002bc978.cpp

u32 duplicate_unplaced_002bd260(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    u32 p = (u32)&bgm_music_path_buf;
    u32 x = (u32)&bgm_music_path_fmt;
    sprintf(p, x, a0, a3);
    strlen(p);  // strlen
    return p;
}

void duplicate_unplaced_002bd538() {
    menu_sound_pause_depth = 0;
    u32 v = ssl_get_iop_buffer();
    sound_iop_buffer = v;
    D_003617e8 = 1;
}

void Tz__MenuSound__SetPauseImpl();  // 0x002bd680: definition moved into src/anon/unit_002bc978.cpp

u32 duplicate_unplaced_002bd730(u32 a0, u32 a1, u32 a2, u32 a3) {
    D_003617f0 = a0;
    return voice_stream_setup(sound_stream_voice, a1, 64, a2, a3);
}

void duplicate_unplaced_002bd788(u32 a0) {
    u8* pf = &D_003617f8;
    u32* pe = &sound_stream_voice;
    *pe = a0;
    *pf = 0;
    voice_stream_reset();
    u32 v = func_00102788(D_0032b91c, 0, 0x0005cc60, (u32)&sound_stream_task);
    D_003617f4 = v;
}

void sound_stream_read_done();  // 0x002bd838: definition moved into src/anon/unit_002bc978.cpp

void entry_set_vec4(u32 a0, u32 a1, kn::FVector* a2);  // 0x002be318: definition moved into src/anon/unit_002be020.cpp

void duplicate_unplaced_002be568(u32* a0, u32 a1) {
    u32 s0 = a1;
    u32* s1 = a0;
    func_002baa60((u32)s1);
    u32* v0 = (u32*)bar_find_nth(s1[26], 0xFFFFFFFF, s0);  // entry_array_find_nth
    SOUND__voicePlay(v0[2], v0[3], 0x3FFF, 64);
}

u32 func_002be5f8();  // 0x002be5f8: definition moved into src/anon/unit_002be020.cpp

void duplicate_unplaced_002be770(u32* a0, u32 a1, u32 a2) {
    u32* s0 = a0;
    YS__BTLOBJ__ctor_base((u32)s0, a1, 4, a2);
    u32 t5 = s0[0x588 / 4];
    u32 t7 = (u32)&worldmap_obj_vtable;
    t5 = t5 | 0x40000000;
    s0[0] = t7;
    s0[0x588 / 4] = t5;
}

void duplicate_unplaced_002be7b8(u32* a0, u32 a1, u32 a2) {
    u32* s0 = a0;
    YS__BTLOBJ__ctor_base((u32)s0, a1, 4, a2);
    u32 t5 = s0[0x588 / 4];
    u32 t7 = (u32)&worldmap_obj_vtable;
    t5 = t5 | 0x40000000;
    s0[0] = t7;
    s0[0x588 / 4] = t5;
}

void worldmap__Manager__readPack();  // 0x002bea20: definition moved into src/anon/unit_002be020.cpp

u32 duplicate_unplaced_002beb90(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    u32 p = (u32)&wm_ws_path_buf;
    u32 s = (u32)&wm_ws_path_fmt;
    a2 = region_data_language;
    sprintf(p, s, a2, a3);
    return p;
}

void duplicate_unplaced_002bee58(u32* a0) {
    a0[0] = (u32)&worldmap_message_widget_vtable;
    u32 child = (u32)((Ta80Obj2bee58*)a0)->child;
    u32 t7 = *(u32*)child;
    void (*fn)(u32) = (void(*)(u32))(((Ta80Vtbl*)t7)->slot_0c);
    fn(child);
    a0[0] = (u32)&menu_widget_vtable;
}

void duplicate_unplaced_002beea8(u32* a0) {
    a0[0] = (u32)&worldmap_message_widget_vtable;
    u32 child = (u32)((Ta80Obj2bee58*)a0)->child;
    u32 t7 = *(u32*)child;
    void (*fn)(u32) = (void(*)(u32))(((Ta80Vtbl*)t7)->slot_0c);
    fn(child);
    a0[0] = (u32)&menu_widget_vtable;
    func_00105110((u32)a0);
}

void duplicate_unplaced_002bfaf0() {
    D_00361a50 = 0;
    YS::SELECTOR::ResetPauseMode(12);

    u32* p35 = (u32*)0x00350000;
    u32 t6 = *(u32*)((u8*)p35 + (s16)0xe948);
    u32 t5 = ((Ta80YsObj*)t6)->field_b40;
    u32 flags = ((Ta80B40*)t5)->flags;
    ((Ta80B40*)t5)->flags = flags & 0xFFFFFFFE;

    YS::EVENT::ControlOn();
    YS__EVENT__LayerOn();
    func_00139858(201);
}

void duplicate_unplaced_002bfb40() {
    D_00361a50 = 0;
    YS::SELECTOR::ResetPauseMode(12);

    u32* p35 = (u32*)0x00350000;
    u32 t6 = *(u32*)((u8*)p35 + (s16)0xe948);
    u32 t5 = ((Ta80YsObj*)t6)->field_b40;
    u32 flags = ((Ta80B40*)t5)->flags;
    ((Ta80B40*)t5)->flags = flags & 0xFFFFFFFE;

    YS::EVENT::ControlOn();
    YS__EVENT__LayerOn();
    func_00139858(201);
}

void dk__WM_TOTAL_INFO__start();  // 0x002c1750: definition moved into src/anon/unit_002c10e0.cpp

void duplicate_unplaced_002c1c50(u32 a0) {
    u32 s0 = a0;
    u32 v0 = worldmap::Gumi::getCourse();
    v0 = func_001c2b58(v0);
    worldmap__Gumi__setState(s0, v0);
}

void worldmap__BG__showGroup(u32 a0);  // 0x002c2228: definition moved into src/anon/unit_002c2228.cpp

void worldmap__BG__hideGroup(u32 a0);  // 0x002c2248: definition moved into src/anon/unit_002c2228.cpp

extern "C" void dk__BgObj__showNth(...);
extern "C" void dk__BgObj__hideNth(...);
void worldmap__BG__showObj(u32 a0);  // 0x002c2268: definition moved into src/anon/unit_002c2228.cpp

void worldmap__BG__hideObj(u32 a0);  // 0x002c2288: definition moved into src/anon/unit_002c2228.cpp

void wm_story_msg_lookup_first(u32 a0);  // 0x002c24e0: definition moved into src/anon/unit_002c2228.cpp

void wm_story_msg_lookup_second(u32 a0);  // 0x002c2518: definition moved into src/anon/unit_002c2228.cpp

u32 landing_entry_count(u32 a0);  // 0x002c2550: definition moved into src/anon/unit_002c2228.cpp

u32 dk__WM_LANDING__is_jump();  // 0x002c5150: definition moved into src/anon/unit_002c4ca8.cpp

void duplicate_unplaced_002c5418(u32 a0) {
    u32 ctor = (u32)D_002c53c8;
    u32* obj = (u32*)func_00102788(field_task_manager, 0, 0x000493e0, ctor);
    obj[1] = a0;
}

void dk__WM_OBJ___OVR_pre_exec(u32 a0);  // 0x002c55b0: definition moved into src/anon/unit_002c53c8.cpp

void duplicate_unplaced_002c5628(u32 a0) {
    u32 flags_108 = ((Ta80YsObj*)a0)->flags_108;
    u32 flags_10c = ((Ta80YsObj*)a0)->flags_10c;

    flags_108 &= 0xfffffffdu;
    flags_108 &= 0xffffffbfu;
    flags_10c &= 0xfffffeffu;

    ((Ta80YsObj*)a0)->flags_108 = flags_108;
    ((Ta80YsObj*)a0)->flags_10c = flags_10c;
}

void worldmap__CameraManager__initialize(u32 a0);  // 0x002c6190: definition moved into src/worldmap/cameramanager.cpp

void worldmap__CameraManager__static_init_body(u32 a0, u32 a1);  // 0x002c63c8: definition moved into src/worldmap/cameramanager.cpp

void func_002c9f20(u32 a0);  // 0x2c9f20: moved to src/anon/unit_002c9998.cpp


u32 func_002cab58();  // 0x2cab58: moved to src/anon/unit_002ca0e0.cpp


void func_002cb7a0(u32 a0, u32 a1);  // 0x002cb7a0: definition moved into src/taito/path.cpp

u32 Ti__Path__reverse_way(u32 a0);  // 0x002cb800: definition moved into src/taito/path.cpp

u32 Ti__Path__calc_curve_pos(u32 a0, s32 a1);  // 0x002cb890: definition moved into src/taito/path.cpp

u32 func_002cb8b8(u32 a0);  // 0x002cb8b8: definition moved into src/taito/path.cpp

u32 func_002cb8e0(u32 a0);  // 0x002cb8e0: definition moved into src/taito/path.cpp

u32 func_002cbed8(u32 a0, u32 a1);  // 0x002cbed8: definition moved into src/taito/path.cpp

u32 func_002ceb28();  // 002ceb28: moved to src/taito/minigame_base.cpp (linked unit)

void minigame_current_call_slot12(u32 a0);  // 002cec50: moved to src/taito/minigame_base.cpp (linked unit)

void minigame_current_call_slot20(u32 a0, u32 a1, u32 a2);  // 002cf170: moved to src/taito/minigame_base.cpp (linked unit)

u32 Ti__MiniGame__current_vcall20(u32 a0);  // 002cf1b8: moved to src/taito/minigame_base.cpp (linked unit)

void Ti__LFlag__set(u32 a0, u32 a1, u32 a2);  // 0x002cf280: definition moved into src/anon/unit_002cf260.cpp

void Ti__MGObj__clear_prize_counter();  // 0x002cf2d8: definition moved into src/anon/unit_002cf260.cpp

void duplicate_unplaced_002cff00(u32 a0) {
    func_001b3b70(a0);
    *(u32*)a0 = (u32)ti_mg_obj_vtable;
    func_002cf268(a0 + 2800, 0);
    ((Ta80YsObj*)a0)->flags_588 |= 0x08000000u;
    Ti__MGObj__clear_fields(a0);
}

void Ti__MGObj__set_matrix(u32 a0, u32 a1);  // 0x002d0b88: definition moved into src/anon/unit_002cf260.cpp

void Ti__MGObj__set_matrix_2(u32 a0, u32 a1);  // 0x002d0bd8: definition moved into src/anon/unit_002cf260.cpp

void duplicate_unplaced_002d0ef0(u32 a0, u32 a1, u32 a2, u32 a3) {
    YS__PLAYER__ctor_b(a0, a1, 11, a2, a3);
    *(u32*)a0 = (u32)ti_mg_player_vtable;
    ti_mg_player_instance = a0;
    YS__UNIT__SetPlayer(a0);  // store_global_35ed04
}

void duplicate_unplaced_002d1270(u32 a0, u32 a1) {
    u32 p = func_001050d8(336);
    Ti__MGOarashi__MGOarashi(p, a0, a1);
}

void duplicate_unplaced_002d4200(u32 a0, u32 a1, u32 a2) {
    func_002d2948(a0, a1, 1, a2);
    *(u32*)a0 = (u32)ti_mg_oarashi_piglet_vtable;
    Ti__IntervalVoice__IntervalVoice(a0 + 3208);
}

void YS__OBJ__VTABLE_MGOarashiPiglet___destroy(u32 a0);  // 0x002d4290: definition moved into src/anon/unit_002d2498.cpp

void duplicate_unplaced_002d5d10(u32 a0, u32 a1, u32 a2) {
    obj_init_field1416_bit800(a0, a1, 1, a2);  // obj_init_field1416_bit800
    *(u32*)a0 = (u32)ti_mg_oarashi_po_vtable;
    Ti__IntervalVoice__IntervalVoice(a0 + 2872);
}

void duplicate_unplaced_002d5d50(u32 a0, u32 a1, u32 a2) {
    obj_init_field1416_bit800(a0, a1, 1, a2);  // obj_init_field1416_bit800
    *(u32*)a0 = (u32)ti_mg_oarashi_po_vtable;
    Ti__IntervalVoice__IntervalVoice(a0 + 2872);
}

u32 Ti__MGOarashiPlayer__is_attack_move_bit0(u32 a0);  // 0x002d5cc8: definition moved into src/anon/unit_002d4548.cpp

void Ti__ACTION_PO_OARASHI_TORNADO_S__start(u32 a0);  // 0x002d6cd8: definition moved into src/anon/unit_002d62d0.cpp

void ti_oarashi_timed_action_start(u32 a0);  // 0x002d6dd0: definition moved into src/anon/unit_002d62d0.cpp

void Ti__ACTION_PO_OARASHI_TORNADO_S__control(u32 a0, u32 a1);  // 0x002d6d88: definition moved into src/anon/unit_002d62d0.cpp

void ti_oarashi_timed_action_control(u32 a0, u32 a1);  // 0x002d6e60: definition moved into src/anon/unit_002d62d0.cpp

void duplicate_unplaced_002daa50(u32 a0, u32 a1, u32 a2) {
    obj_init_field1416_bit800(a0, a1, 3, a2);  // obj_init_field1416_bit800
    *(u32*)a0 = (u32)ti_mg_hachimitsu_gim_obj_vtable;
    Ti__LFlag__set(a0 + 2800, 1, 0);
}

void duplicate_unplaced_002daa98(u32 a0, u32 a1, u32 a2) {
    obj_init_field1416_bit800(a0, a1, 3, a2);  // obj_init_field1416_bit800
    *(u32*)a0 = (u32)ti_mg_hachimitsu_gim_obj_vtable;
    Ti__LFlag__set(a0 + 2800, 1, 0);
}

void duplicate_unplaced_002dac50(u32 a0, u32 a1, u32 a2) {
    obj_init_field1416_bit800(a0, a1, 3, a2);  // obj_init_field1416_bit800
    ((Ta80YsObj*)a0)->field_b14 = 0;
    ((Ta80YsObj*)a0)->field_b18 = 0;
    *(u32*)a0 = (u32)ti_mg_hachimitsu_gopher_vtable;
    ((Ta80YsObj*)a0)->field_b1c = 0;
    Ti__LFlag__set(a0 + 2800, 1, 0);
}

void duplicate_unplaced_002daca0(u32 a0, u32 a1, u32 a2) {
    obj_init_field1416_bit800(a0, a1, 3, a2);  // obj_init_field1416_bit800
    ((Ta80YsObj*)a0)->field_b14 = 0;
    ((Ta80YsObj*)a0)->field_b18 = 0;
    *(u32*)a0 = (u32)ti_mg_hachimitsu_gopher_vtable;
    ((Ta80YsObj*)a0)->field_b1c = 0;
    Ti__LFlag__set(a0 + 2800, 1, 0);
}

f32 func_002dc100(u32 a0);  // 0x002dc100: definition moved into src/anon/unit_002da040.cpp

void duplicate_unplaced_002dc278(u32 a0, u32 a1) {
    u32 p = func_001050d8(0x80a0);
    Ti__MGJump__MGJump(p, a0, a1);
}

f32 Ti__MGJump__cfg_get_field10(u32 a0, u32 a1);  // 0x002dd250: definition moved into src/anon/unit_002da040.cpp

f32 get_float_indexed(u32 a0, u32 a1);  // 0x002dd280: definition moved into src/anon/unit_002da040.cpp

f32 Ti__MGJump__cfg_get_field74();  // 0x002dd2b0: definition moved into src/anon/unit_002da040.cpp

f32 Ti__MGJump__clamp_to_move_range(u32 a0, f32 a1);  // 0x002dd348: definition moved into src/anon/unit_002da040.cpp

void Ti__MGJump__add_combo_count(u32 a0, u32 a1);  // 0x002dd4a8: definition moved into src/anon/unit_002da040.cpp

f32 Ti__MGJumpGimObj__get_top_pos(u32 a0);  // 0x002de6e8: definition moved into src/anon/unit_002de3c8.cpp

void Ti__MG_ALEscape__calc_afp_matrix(u32 a0);  // 0x002e13d8: definition moved into src/anon/unit_002de3c8.cpp

// 002e3980: moved to src/anon/unit_002e2f08.cpp

// 002e3b08: moved to src/anon/unit_002e2f08.cpp

// 002e3b48: moved to src/anon/unit_002e2f08.cpp

// 002e3be8: moved to src/anon/unit_002e2f08.cpp

void quat_copy(u32 a0, u32 a1);  // 0x002e40a8: definition moved into src/anon/unit_002e3f58.cpp

u32 vec4_scale(u32 a0, f32 a1);  // 0x002e44c0: definition moved into src/anon/unit_002e3f58.cpp

f32 vec4_dot_2(u32 a0, u32 a1);  // 0x002e49a8: definition moved into src/anon/unit_002e3f58.cpp

u32 Ti__Afp__getData(s32 a0, u32 a1);  // 0x002e64b8: definition moved into src/anon/unit_002e5f70.cpp

u32 scan_records_by_pair(u32* a0, u32 a1, u32 a2);  // 002e9a38: moved to src/anon/unit_002e9a00.cpp

void func_002e9cb8(u8* a0, u32 a1, u32 a2);  // 002e9cb8: moved to src/anon/unit_002e9a00.cpp

void duplicate_unplaced_002ead20(u32 a0, u32 a1) {
    u32 t6 = *(u32*)a0;
    Fn_002ead20 fn = (Fn_002ead20)((Ta80Vtbl*)t6)->slot_24;
    fn(a0, a1, 43);
}

extern "C" u32 func_002cbed8(...);
// 002eb1a0: moved to src/anon/unit_002eaf38.cpp

// 002eb990: moved to src/anon/unit_002eaf38.cpp

// 002ebc38: moved to src/anon/unit_002eaf38.cpp

// 002ec5b0: moved to src/anon/unit_002eaf38.cpp

void duplicate_unplaced_002ecdb0(u32 a0) {
    u32 t6 = *(u32*)a0;
    Fn_002ecdb0 fn = (Fn_002ecdb0)((Ta80Vtbl*)t6)->slot_24;
    fn(a0);
}

void duplicate_unplaced_002ecdf8(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 s1 = a1;
    func_00195858((void*)(s1 + 272), 60);
    u32 t6 = *(u32*)s0;
    Fn_002ecdf8 fn = (Fn_002ecdf8)((Ta80Vtbl*)t6)->slot_24;
    fn(s0, s1);
}

void duplicate_unplaced_002ece48(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 s1 = a1;
    func_00195858((void*)(s1 + 272), 63);
    u32 t6 = *(u32*)s0;
    Fn_002ece48 fn = (Fn_002ece48)((Ta80Vtbl*)t6)->slot_24;
    fn(s0, s1);
}

void duplicate_unplaced_002ed438() {
    u32 s0 = func_001050d8(2560);
    u32 v0 = func_0016e920(1475);
    Ts__TRINITY_SHOT_OBJ__ctor_2(s0, v0, 256);
}

void Ts__TRINITY_SHOT_OBJ__Ensure();  // 0x002ed478: definition moved into src/anon/unit_002ecdb0.cpp

void duplicate_unplaced_002ed508(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 s1 = a2;
    u32 s0 = a0;
    obj_init_from_src(s0, ((Ta80YsObj*)a1)->field_9f4, a3, a4);  // obj_init_from_src
    ((Ta80Obj2ed508*)s0)->field_50 = s1;
    func_00190128(s0 + 100);
    ((Ta80Obj2ed508*)s0)->field_78 = 0;
}

void duplicate_unplaced_002ed558(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 s1 = a2;
    u32 s0 = a0;
    obj_init_from_src(s0, ((Ta80YsObj*)a1)->field_9f4, a3, a4);  // obj_init_from_src
    ((Ta80Obj2ed508*)s0)->field_50 = s1;
    func_00190128(s0 + 100);
    ((Ta80Obj2ed508*)s0)->field_78 = 0;
}

void func_002edaf8(f32* a0);  // 0x002edaf8: definition moved into src/anon/unit_002ecdb0.cpp

void Ts__SKATEBOARDSCORE__ExecFinalize();  // 0x002edbb0: definition moved into src/anon/unit_002ecdb0.cpp

void func_002edfa8(u32* a0, u32 a1);  // 0x002edfa8: definition moved into src/anon/unit_002ecdb0.cpp

// 002efa40: moved to src/anon/unit_002ef938.cpp

// 002efb88: moved to src/anon/unit_002ef938.cpp

// 002efc70: moved to src/anon/unit_002efbb8.cpp

void duplicate_unplaced_002f0798(u32* a0) {
    u32 t7 = a0[0];
    u32 v0 = func_0010c7e8(((Ta80Obj2f0798*)t7)->field_4);
    u32 t6 = *(u32*)v0;
    Fn_002f0798 fn = (Fn_002f0798)((Ta80Vtbl*)t6)->slot_28;
    fn(v0);
}

void duplicate_unplaced_002f07c8(u32* a0) {
    u32 t7 = a0[0];
    u32 v0 = func_0010c7e8(((Ta80Obj2f0798*)t7)->field_4);
    u32 t6 = *(u32*)v0;
    Fn_002f07c8 fn = (Fn_002f07c8)((Ta80Vtbl*)t6)->slot_2c;
    fn(v0);
}

extern "C" u32 func_0011a430(...);
// 002f0c90: moved to src/naka/libkn/trapfunctions.cpp

// 002f11d0: moved to src/naka/libkn/trapfunctions.cpp

void func_002f1460(u32* a0, u32 a1, f32 f12, f32 f13, f32 f14, f32 f15);  // 0x002f1460: definition moved into src/anon/unit_002f12b0.cpp

u32 func_002f18c8(u8* a0);  // 0x002f18c8: definition moved into src/anon/unit_002f17e0.cpp

void YS__SINGLETON_EFFECT__start_bind(u32* a0, u32 a1, u32 a2);  // 0x002f1900: definition moved into src/anon/unit_002f17e0.cpp

extern "C" void func_002f1990(...);
void ryj_effect_slot_clear_if_dead(u32* a0);  // 0x002f1940: definition moved into src/anon/unit_002f17e0.cpp

void YS__SINGLETON_EFFECT__loop_end(u32* a0);  // 0x002f1a38: definition moved into src/anon/unit_002f17e0.cpp

void duplicate_unplaced_002f5c48(u32 a0, ...) {
    volatile u8 pad[64];
    (void)pad;
    va_list ap;
    va_start(ap, a0);
    va_end(ap);
}

void abort();  // 0x002fd160: definition moved into src/newlib/libc/abort.c

s32 func_002fd178(s32 a0);  // 0x002fd178: definition moved into src/newlib/libc/abs.c

void bzero(u8* a0, u32 a1);  // 0x002fd310: definition moved into src/newlib/libc/bzero.c

u32 _printf_r(void* a0, u32 a1, ...);  // 0x002fdf88: definition moved into src/newlib/libc/printf.c

u32 printf(u32 a0, ...);  // 0x002fdfc8: definition moved into src/newlib/libc/printf.c

void _sbrk_r(s32* a0, u32 a1);  // 0x002fea70: definition moved into src/newlib/libc/sbrkr.c

s32 _mbtowc_r(u32 a0, u32* a1, u8* a2, u32 a3);  // 0x00303958: definition moved into src/newlib/libc/mbtowc_r.c

void _close_r(s32* a0, u32 a1);  // 0x00305068: definition moved into src/newlib/libc/closer.c

void sceSifLoadModuleBuffer(u32 a0, u32 a1, u32 a2);  // 0x0030e508: definition moved into src/sdk/eeloadfile.c

void sceSifLoadModule(u32 a0, u32 a1, u32 a2);  // 0x0030e770: definition moved into src/sdk/eeloadfile.c

extern "C" u32 func_00305a50(...);
u32 sceDeci2Close(u32 a0);  // 0x00311028: definition moved into src/sdk/libkernl_00310fe0.c

void sceDeci2Poll(u32 a0);  // 0x00311080: definition moved into src/sdk/libkernl_00310fe0.c

void deci2_call_21(u32 a0);  // 0x003110d8: definition moved into src/sdk/libkernl_00310fe0.c

void sceDeci2ExLock(u32 a0);  // 0x003111a0: definition moved into src/sdk/libkernl_00310fe0.c

void sceDeci2ExUnLock(u32 a0);  // 0x003111c8: definition moved into src/sdk/libkernl_00310fe0.c

void kputs(u32 a0);  // 0x003111f0: definition moved into src/sdk/libkernl_00310fe0.c

u64 __umoddi3(u32 a0, u32 a1);  // 0x00313498: definition moved into src/libgcc/_umoddi3.c

void fptodp(f32 a0);  // 0x00313b80: definition moved into src/libgcc/_sf_to_df.c

void dpcmp(u64 a0, u64 a1);  // 0x003142e0: definition moved into src/libgcc/_compare_df.c

void __make_fp(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x00314698: definition moved into src/libgcc/_make_sf.c

void duplicate_unplaced_003191d0(u32* a0, u32 a1, unsigned long long a2) {
    *(unsigned long long*)a0[a1] = a2;
}

void zero_4_words(u32* a0);  // 0x00319d30: definition moved into src/anon/unit_003197d0.cpp

void dk_sprite_set_parent(u8* s0, u32 a1);  // 0x0031a260: definition moved into src/anon/unit_003197d0.cpp

extern "C" void dk_sprite_set_parent(...);
void func_0031ac78(u8* a0, u32 a1);  // 0x0031ac78: definition moved into src/anon/unit_003197d0.cpp

void index_pool_init16(u32* a0);  // 0x003200c0: definition moved into src/anon/unit_0031f2f8.cpp

void index_pool_init8(u32* a0);  // 0x00320418: definition moved into src/anon/unit_0031f2f8.cpp

void zero_3_words(u32* a0);  // 0x00321198: definition moved into src/anon/unit_00320528.cpp

void PROC__end(u32* a0, u32 a1);  // 0x00102158: definition moved into src/global/unit_00101d50.cpp

// 001033b0: Tz::MenuBase::Reset, moved to src/common/unit_001031b0.cpp

void duplicate_unplaced_0010a800(u8* a0, u8* a1, u8* a2) {
    *a0 = kn_vu1draw_fog_color[0];
    *a1 = kn_vu1draw_fog_color[1];
    *a2 = kn_vu1draw_fog_color[2];
}

void kn__VU1Draw__setFogLimiter(f32 f12, f32 f13);  // 0010a8a8: moved to src/anon/unit_00109c30.cpp

void kn__VU1Draw__getFogParam(f32* a0);  // 0010a8e0: moved to src/anon/unit_00109c30.cpp

void duplicate_unplaced_0010c7f0(C7F0_State* a0) {
    C7F0_State* s0 = a0;
    YS__FRIEND___OVR_initialize((u32)a0);
    C7F0_Obj* obj = s0->obj;
    obj->vtbl->fn5(obj);
}

void duplicate_unplaced_0010c828(C828_State* a0) {
    C828_Obj* obj = a0->obj;
    obj->vtbl->fn6(obj);
}

void set_bit_and_fields(u8* a0, u32 a1, f32 f12);  // 0x0010cac8: definition moved into src/anon/unit_0010b978.cpp

void duplicate_unplaced_0010dee8(u32 a0, u32* a1, u32* a2) {
    (void)a0;
    a2[0] = a1[0];
    a2[1] = a1[1];
    a2[2] = a1[2];
    a2[3] = a1[3];
    a2[4] = a1[4];
}

f32 kn__Friend__getMoveSpeed(u8* a0, u32 a1);  // 0x0010e7e0: definition moved into src/anon/unit_0010dee8.cpp

void kn_friend_clear_action_history(u8* a0);  // 0x0010eee8: definition moved into src/anon/unit_0010dee8.cpp

void duplicate_unplaced_0010ef28(u8* a0, u32 a1) {
    Ta80Obj10ef28* o = (Ta80Obj10ef28*)a0;
    s32 i;
    for (i = 2; i > 0; i--) {
        o->hist[i] = o->hist[i - 1];
    }
    o->hist[0] = a1;
}

s32 kn_ability_info_ability2index(u32 a0);  // 0x00114690: definition moved into src/anon/unit_001142a0.cpp

void duplicate_unplaced_0011c4b0(C4B0_State* a0) {
    C4B0_State* s0 = a0;
    func_0011d440((u32)a0);
    C4B0_Obj* obj = s0->obj;
    obj->vtbl->fn11(obj, s0);
}

u32 kn__ModelSKL__getHrc(u8* a0);  // 0x001208b8: definition moved into src/anon/unit_00120520.cpp

void kn__Motion__clearIKAdjustResult(u32 a0);  // 0x00127cf8: definition moved into src/anon/unit_00127a88.cpp

void kn__Vif1PacketBuffer__swapBuffer(u32 a0);  // 0x00133690: definition moved into src/anon/unit_00131418.cpp

u32 duplicate_unplaced_00133938(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    ((Ta80PktTag*)*(u32*)a0)->field_2 = 0;
    ((Ta80PktTag*)*(u32*)a0)->field_8 = a3;
    ((Ta80PktTag*)*(u32*)a0)->field_c = a4;
    ((Ta80PktTag*)*(u32*)a0)->field_3 = 32;
    ((Ta80PktTag*)*(u32*)a0)->field_4 = a1;
    volatile u32* q = (volatile u32*)a0;
    u32 t7 = q[0];
    *(volatile u16*)t7 = (u16)a2;
    u32 v0 = q[0];
    *(u32*)a0 = a1;
    return v0 + 16;
}

u32 duplicate_unplaced_00133980(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 ofs = a2 << 4;
    ((Ta80PktTag*)*(u32*)a0)->field_2 = 0;
    ((Ta80PktTag*)*(u32*)a0)->field_8 = a3;
    ((Ta80PktTag*)*(u32*)a0)->field_c = a4;
    ((Ta80PktTag*)*(u32*)a0)->field_3 = 80;
    ((Ta80PktTag*)*(u32*)a0)->field_4 = a1;
    volatile u32* q = (volatile u32*)a0;
    u32 t7 = q[0];
    *(volatile u16*)t7 = (u16)a2;
    u32 result = q[0];
    u32 next = result + ofs;
    next += 16;
    result += 16;
    *(u32*)a0 = next;
    return result;
}

u32 duplicate_unplaced_001339d0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 result = a1;
    ((Ta80PktTag*)*(u32*)a0)->field_2 = 0;
    ((Ta80PktTag*)*(u32*)a0)->field_8 = a3;
    ((Ta80PktTag*)*(u32*)a0)->field_c = a4;
    ((Ta80PktTag*)*(u32*)a0)->field_3 = 48;
    ((Ta80PktTag*)*(u32*)a0)->field_4 = a1;
    volatile u32* q = (volatile u32*)a0;
    u32 t5 = q[0];
    *(volatile u16*)t5 = (u16)a2;
    u32 t7 = q[0];
    t7 += 16;
    *(u32*)a0 = t7;
    return result;
}

u32 duplicate_unplaced_001344b8(u32 a0) {
    u32 a2 = a0 | 0x03000000u;
    u32 a3 = ((1024u - a0) >> 1) | 0x02000000u;
    return forward_sub24_to_133848((u32)&kn_vif1_packet_buffer, 0, a2, a3);  // forward_sub24_to_133848
}

void dk_treasure_box_info_init(u32 a0, u32 a1);  // 0x00137840: definition moved into src/anon/unit_001374c8.cpp

u32 duplicate_unplaced_001385c0() {
    dk_pause_disable_mask = 0;
    u32 a2 = (u32)&D_001384d0;
    u32 a3 = 4096;
    u32 a0 = 1;
    u32 a1 = 0x0004baf0u;
    return FIELD__CreateThread(a0, a1, a2, a3);
}

u32 duplicate_unplaced_00138650(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s1 = a2;
    u32 s0 = a0;
    func_001391c8(a0, a1, a3);
    s0 += 32;
    YI__IMAGE__Init(s0, s1);
    return YI__IMAGE__InitLoadImage(s0);  // obj_dispatch_bitfield64
}

void duplicate_unplaced_001387f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    u32 s0 = a0;
    u32 s1 = a3;
    YI__SEQUENCE__Init(a0 + 24);
    func_00138c10(s0, s1);
    ((Ta80Obj1387f8*)s0)->field_188 = 0xFFFFFFFFu;
}

void dk__COMMAND_DRAW__releaseRowsIfCountChanged(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013c900: definition moved into src/anon/unit_0013a8b8.cpp

extern "C" u32 dk__OctCollFile__getBoundingBox(...);
void duplicate_unplaced_001434d0(u32 a0) {
    dk__OctCollFile__getBoundingBox(dk_octree_coll_file, 0, a0);
}

void dk__Octree__getAttr(u32 a0, u32 a1);  // 0x00143ee8: definition moved into src/anon/unit_00142c90.cpp

void func_00143f78(u32 a0, u32 a1);  // 0x00143f78: definition moved into src/anon/unit_00142c90.cpp

void dk_octdrawfile_push_draw_entry(u32 a0, u32 a1);  // 0x00146e28: definition moved into src/anon/unit_00145600.cpp

void dk_octdrawfile_request_draw_object(u32 a0, u32 a1);  // 0x00146e88: definition moved into src/anon/unit_00145600.cpp

void dk__Timer__setCountUp(u32 a0);  // 0x0014c970: definition moved into src/anon/unit_0014c7f0.cpp

void func_0014c9b8() {
    u32 t5 = dk_timer_frames;
    u32 t4 = 1;
    dk_timer_start_frame = t5;
    dk_timer_state = t4;
}

u32 duplicate_unplaced_0014ca20() {
    u32 v = dk_timer_count;
    dk_timer_state = 0u;
    return v;
}

extern "C" u32 value_approach_step2(...);
u32 dk__Vsync__gameSpeedTask(u32 a0);  // 0x0014cd98: definition moved into src/anon/unit_0014c7f0.cpp

extern "C" void dk__INFO_BASE__destroy(...);  // entry_clear_by_fields
void dk__COUNTER__destroy(Obj001502e8* a0);  // 0x001502e8: definition moved into src/anon/unit_0014ecb8.cpp

void dk__NEXT_EXP__setNumber(Obj00152498* a0, u32 a1);  // 0x00152498: definition moved into src/anon/unit_0014ecb8.cpp

void pointlight_set_attenuation(f32 a0, f32 a1, f32 a2);  // 0x001535f0: definition moved into src/anon/unit_00153158.cpp

void pointlight_exit();  // 0x001537f8: definition moved into src/anon/unit_00153678.cpp

void duplicate_unplaced_00155410(u8* a0) {
    u32 p15 = ((Ta80GaugeFriend*)a0)->field_34;
    u32 p14 = ((Ta80Gf34*)p15)->field_48c;
    u32 v = *(u32*)p14;
    ((Ta80GaugeFriend*)a0)->field_28 = v;
    u32 m = (((Ta80GaugeFriend*)a0)->field_24 = v, dk__GAUGE_FRIEND__getBaseSqNum((u32)a0));  // field24_state_code
    func_00138c10(a0 + 916, m);
    func_00154408((u32)(a0 + 64), ((Ta80GaugeFriend*)a0)->field_18);
}

// 001570d0: moved to src/anon/unit_00153ea0.cpp
u32 gauge_player_mode_left_4(u8* a0);

// 00157100: moved to src/anon/unit_00153ea0.cpp
u32 gauge_player_mode_entered_3(u8* a0);

// 00157130: moved to src/anon/unit_00153ea0.cpp
u32 gauge_player_mode_left_3(u8* a0);

// 00159f50: moved to src/harata/libdk/targetcamera.cpp

void duplicate_unplaced_0015a810() {
    Obj0015a810* o = func_001050c8();
    dk_blind_collision_buf = o->vtbl->fn0(o, 2048, 0);
}

void dk__BlindCollision__exit();  // 0x0015a850: definition moved into src/anon/unit_0015a810.cpp

void duplicate_unplaced_0015b4c0(u32 a0) {
    Obj0015b4c0* o = func_001050c8();
    o->vtbl->fn4(o, a0);
}

// 0015de58: moved to src/anon/unit_0015d828.cpp

void duplicate_unplaced_001618b8() {
    u8* p = (u8*)func_00102c18(1, 0x00016b48u, &D_001dda78);
    ((TASK*)p)->finalizer = (u32)&D_001ddb30;
}

void dk__Camera__singleAfter2CameraTask(u32 a0);  // 0x00161c20: definition moved into src/anon/unit_001614e8.cpp

void duplicate_unplaced_00161ee8() {
    D_0034c770 = 0;
    D_0034c771 = 0;
    dk_camera_crossfade_task = 0;
    D_0034c778 = 0;
}

void func_0019f790();  // 0x0019f790: definition moved into src/anon/unit_0019ee80.cpp

u32 func_0019f880();  // 0x0019f880: definition moved into src/anon/unit_0019ee80.cpp

u32 func_0019fa08(u8* a0, u32 a1, u32 a2);  // 0x0019fa08: definition moved into src/anon/unit_0019ee80.cpp

u32 YS__ACTION__calc_movement_obj_limit(u32 a0, u32, u32 a2);  // 0x0019fe48: definition moved into src/anon/unit_0019fb70.cpp

void func_001a0400(u32* param_1);  // 0x001a0400: definition moved into src/anon/unit_0019fb70.cpp

void func_001a0420(u32* param_1);  // 0x001a0420: definition moved into src/anon/unit_0019fb70.cpp

void duplicate_unplaced_001a04f8(u32* param_1) {
    YS__MISSION__WarningGauge(param_1[0] != 0u, param_1[1]);
}

void duplicate_unplaced_001a0678(u32* param_1) {
    param_1[0] = YS__SCORE__update(param_1[0], param_1[1], param_1[2]);
}

void duplicate_unplaced_001a06e0(u32* param_1) {
    param_1[0] = battle_report_counter_inc(param_1[0], param_1[1]);
}

u32 duplicate_unplaced_001a07b0(u32 param_1, u32, u32 param_3) {
    u32 obj = table_word_get(5u);
    ((Vt_001a07b0*)(*(u32*)obj))->fn(param_1, obj, param_3);
    return param_1;
}

u32 duplicate_unplaced_001a1018(u32 param_1) {
    u32 ret = YS__SHEET__alloc(param_1);
    u32 tmp = YS__ENEMYPARAM__Get(param_1);
    YS__SHEET__set(ret, tmp);
    return ret;
}

void func_001a05b8(u32* param_1);  // 0x001a05b8: definition moved into src/anon/unit_0019fb70.cpp

void func_001a1a50(u32 a0, u32 a1);  // 0x001a1a50: definition moved into src/anon/unit_0019fb70.cpp

s32 sheet_drive_gauge_level(u32 a0);  // 0x001a1c30: definition moved into src/anon/unit_0019fb70.cpp

void duplicate_unplaced_001a1c70(u32 a0) {
    ((Ta80Obj1a1c70*)a0)->field_1b0 = 100;
    ((Ta80Obj1a1c70*)a0)->field_1b1 = ((Ta80Obj1a1c70*)a0)->field_1b2;
    ((Ta80Obj1a1c70*)a0)->field_1b4 = 0;
    ((Ta80Obj1a1c70*)a0)->field_1b8 = 0;
}

extern "C" void func_001a1c90(u32, u32, s32) asm("_ZN2YS5SHEET11start_driveEii");

void YS__SHEET__set_element_rate(u32 a0, u32 a1, s32 a2);  // 0x001a2438: definition moved into src/anon/unit_0019fb70.cpp

void duplicate_unplaced_001a3a50(void) {
    func_00170518(ys_effect_bar_file_name, 1000, 0);
}

// 001a49d8: moved to src/anon/unit_001a3e70.cpp

// 001a4d40: moved to src/anon/unit_001a3e70.cpp

void duplicate_unplaced_001a5380(u32 a0, u32 a1, u32 a2) {
    YS__PRIZEEFFECT__get(a2, a1, 0);
    YS__PRIZE__get_common(a0, a1, a2);
}

void duplicate_unplaced_001a53d0(u32 a0, u32 a1, u32 a2) {
    YS__PRIZEEFFECT__get(a2, a1, 1);
    YS__PRIZE__get_common(a0, a1, a2);
}

// 001a5ac8: moved to src/anon/unit_001a4db0.cpp

// 001a4530: moved to src/anon/unit_001a3e70.cpp

// 001a4d78: moved to src/anon/unit_001a3e70.cpp

// 001a5bd0: moved to src/yasui/libys/prizetable.cpp

extern "C" void func_001826c8(...);
// 001a6490: moved to src/yasui/libys/magic.cpp

void duplicate_unplaced_001a6c90(u32 a0) {
    u32* p = (u32*)((u8*)&menuflag_bits + ((a0 >> 5) << 2));
    u32 m = 1u << (a0 & 0x1Fu);
    *p = *p | m;
    YS__LINK_FLAG__Check();
}

// 001a64c0: moved to src/yasui/libys/magic.cpp

// 001a67b0: moved to src/yasui/libys/magic.cpp

// 001a5c48: moved to src/yasui/libys/magic.cpp

// 001a6d38: moved to src/anon/unit_001a6a10.cpp

// 001a6d68: moved to src/anon/unit_001a6a10.cpp

// 001a6d98: moved to src/anon/unit_001a6a10.cpp

// 001a75d8: moved to src/yasui/libys/bg.cpp

// 001a7888: moved to src/yasui/libys/bg.cpp

// 001a8020: static initialiser, now made by gcc in src/yasui/libys/bg.cpp

// 001a8110: moved to src/anon/unit_001a8098.cpp

// 001a84b0: moved to src/anon/unit_001a82f0.cpp
u8* YS__TREASURE__GetInfo(void);

// YS__TREASURE__GetInfo returns u8* but callers treat return value as u32 (pointer-as-integer).
// Provide a u32-returning wrapper used by subsequent callers via macro.
static inline u32 _func_001a84b0_as_u32() { return (u32)((u8*(*)())YS__TREASURE__GetInfo)(); }
#define YS__TREASURE__GetInfo _func_001a84b0_as_u32

u32 duplicate_unplaced_001a84f0(void) {
    u32* p = &D_01c6cba0;
    return p[1] == p[0];
}

void duplicate_unplaced_001a8548(void) {
    u32 p = YS__TREASURE__GetInfo();
    dk__TREASURE_INFO__openBoxInfo(((Ta80TreasureInfo*)p)->field_0, ((Ta80TreasureInfo*)p)->field_8);
}
#undef YS__TREASURE__GetInfo

void duplicate_unplaced_001a8ff8(u32 a0, u32 a1, u32 a2) {
    u8 t = *(u8*)(a0 + a1);
    *(u8*)(a0 + a1) = *(u8*)(a0 + a2);
    *(u8*)(a0 + a2) = t;
}

u32 duplicate_unplaced_001a91c8(u32 a0) {
    u32* p = (u32*)((u8*)&saveflag_bits + ((a0 >> 5) << 2));
    u32 m = 1u << (a0 & 0x1Fu);
    return ((*p & m) != 0u);
}

u32 duplicate_unplaced_001aa6f0(u32 a0, u32 a1) {
    u32 v = ((a1 >> 24) * (u32)((Ta80Obj1aa6f0*)a0)->alpha) >> 7;
    if (v > 0xFFu) {
        v = 0xFFu;
    }
    return (a1 & 0x00FFFFFFu) | (v << 24);
}

u32 messagedraw_try_next_page(u32 a0);  // 0x001aa688: definition moved into src/anon/unit_001a9130.cpp

void duplicate_unplaced_001abb28(u32* a0) {
    a0[0] = 0;
    u32 p = (u32)(a0 + 5);
    func_00239700(p);
    u32 x = YS__FONT__GetSequence();  // get_global_1c7cec0
    u32 y = func_001ab800();
    YI__SEQUENCE__Init(p, x, y);
}

extern "C" void YI__SEQUENCE__SetNumber(...);

// 001abe48: moved to src/anon/unit_001abb28.cpp

void duplicate_unplaced_001abfd8(u8* a0) {
    a0[0] = 0;
    u32 p = (u32)(a0 + 4);
    func_00239700(p);
    u32 x = YS__FONT__GetSequence();  // get_global_1c7cec0
    u32 y = func_001ab800();
    YI__SEQUENCE__Init(p, x, y);
}

void duplicate_unplaced_001ac028(u8* a0) {
    a0[0] = 0;
    u32 p = (u32)(a0 + 4);
    func_00239700(p);
    u32 x = YS__FONT__GetSequence();  // get_global_1c7cec0
    u32 y = func_001ab800();
    YI__SEQUENCE__Init(p, x, y);
}

// 001ac0d0: moved to src/anon/unit_001abb28.cpp

void duplicate_unplaced_001ac208(u32* a0) {
    a0[0] = 0;
    u32 p = (u32)(a0 + 3);
    func_00239700(p);
    u32 x = YS__FONT__GetSequence();  // get_global_1c7cec0
    u32 y = func_001ab800();
    YI__SEQUENCE__Init(p, x, y);
}

void duplicate_unplaced_001ac258(u32* a0) {
    a0[0] = 0;
    u32 p = (u32)(a0 + 3);
    func_00239700(p);
    u32 x = YS__FONT__GetSequence();  // get_global_1c7cec0
    u32 y = func_001ab800();
    YI__SEQUENCE__Init(p, x, y);
}

void duplicate_unplaced_001ac660(u32 a0) {
    u32 s0 = a0;
    *(u32*)s0 = (u32)&ys_window_vtable;
    list_unlink_off124((u32)&ys_window_list, s0);
    func_00105110(s0);
}

// 001ac728: moved to src/anon/unit_001abb28.cpp

void duplicate_unplaced_001ad3e0(u32 a0) {
    u32 a3 = ((Ta80WinBase*)a0)->w >> 1;
    u32 t0 = ((Ta80WinBase*)a0)->h >> 1;
    u32 a1 = ((Ta80WinBase*)a0)->x;
    u32 a2 = ((Ta80WinBase*)a0)->y;
    {
        u32 t1 = a1;
        u32 t2 = a3;
        a3 = t1 + t2;
    }
    {
        u32 t1 = a2;
        u32 t2 = t0;
        t0 = t1 + t2;
    }
    YS__WINDOW_BASE___draw(a0, a1, a2, a3, t0, 432);
    ys_window_tutorial_part_draw(a0 + 0xB6C);
}

void duplicate_unplaced_001ad5a8(void* a0) {
    u8* base = (u8*)0x00350000;
    u32 one = 1;
    YS__WINDOW_TUTORIAL__ctor_base(a0);
    *(u32*)a0 = (u32)&ys_window_system_tutorial_vtable;
    base[0x0A56] = (u8)one;
    YS__SELECTOR__SetPauseMode(12);  // copy_record_block_to_table
    func_0014c9d8(8);
}

void duplicate_unplaced_001ad5f0(void* a0) {
    u8* base = (u8*)0x00350000;
    u32 one = 1;
    YS__WINDOW_TUTORIAL__ctor_base(a0);
    *(u32*)a0 = (u32)&ys_window_system_tutorial_vtable;
    base[0x0A56] = (u8)one;
    YS__SELECTOR__SetPauseMode(12);  // copy_record_block_to_table
    func_0014c9d8(8);
}

void add_offset_to_entries(u32* a0, u32* a1, u32* a2);  // 0x001adc08: definition moved into src/anon/unit_001ada38.cpp

void gameover_create_mode1();  // 0x001af2e8: definition moved into src/anon/unit_001ada38.cpp

void duplicate_unplaced_001af328(u32 a0) {
    u32 s0 = a0;
    u32 p = func_001050d8(80);
    YS__GAMEOVER__GAMEOVER(p, s0, 2);
}

void duplicate_unplaced_001af360(u32 a0) {
    u32 s0 = a0;
    u32 p = func_001050d8(80);
    YS__GAMEOVER__GAMEOVER(p, s0, 3);
}

void YS__GAMEOVER__Abort();  // 0x001af9f8: definition moved into src/anon/unit_001ada38.cpp

// 001b0700: moved to src/yasui/libys/lookat.cpp

void YS__OBJ__can_look(u32 a0);

// 001b1400: moved to src/yasui/libys/databuff.cpp

// 001b1b58: moved to src/anon/unit_001b14d8.cpp

// 001b1c10: moved to src/anon/unit_001b14d8.cpp

// 001b2028: moved to src/anon/unit_001b1d20.cpp

u32 YS__ACTION_CARPET__calc_movement(u8* a0);  // 0x001b2b58: definition moved into src/anon/unit_001b2780.cpp

void duplicate_unplaced_001b3bb8(u8* a0) {
    u8* s0 = a0;
    YS__BTLOBJ__ctor_base((u32)s0);
    u32 v = ((Ta80YsObj*)s0)->flags_58c;
    u32 p = (u32)((u8*)&ys_pierrot_vtable);
    ((Ta80YsObj*)s0)->field_aec = 0;
    v |= 2;
    ((Ta80YsObj*)s0)->vtbl = p;
    ((Ta80YsObj*)s0)->flags_58c = v;
    ((Ta80YsObj*)s0)->field_ae4 = 0;
}

void YS__PIERROT__set_attacker(u8* a0, u32 a1);  // 0x001b3cb0: definition moved into src/anon/unit_001b2780.cpp

void YS__PIERROT___OVR_attack_callback(u8* a0, u32 a1, u32 a2);  // 0x001b4098: definition moved into src/anon/unit_001b2780.cpp

void func_001b5970(u32 a0, u32 a1);  // 0x001b5970: definition moved into src/anon/unit_001b2780.cpp

void func_001b59c0(u32 a0, u32 a1, u32 a2);  // 0x001b59c0: definition moved into src/anon/unit_001b2780.cpp

void YS__LIMIT__PlayVoice(u32 a0, u32 a1, u32 a2);  // 0x001b5a60: definition moved into src/anon/unit_001b2780.cpp

void YS__LIMIT__ComboHit();  // 0x001b5ab0: definition moved into src/anon/unit_001b2780.cpp

void duplicate_unplaced_001b6c60(u8* a0) {
    u8* s0 = a0;
    YS__VOICE__stop(((Ta80YsObj*)a0)->voice);
    u8* b = (u8*)0x00330000;
    b[-4012] = 0;
    u32 p = func_001050d8(32);
    YS__CHANGEFORM__begin(p, (u32)s0, 0, 0);
}

u32 YS__LEVELUP__get_ap(u8* a0, u32 a1);  // 0x001b73e8: definition moved into src/anon/unit_001b6a50.cpp

u32 duplicate_unplaced_001b7428(u32 a0) {
    u32 s0 = a0;
    u32 v0 = func_001a3a78(s0);
    return ryj__PAX__start(v0, 15, 1, 1, 10005, s0);  // scan_list_by_half
}

u32 duplicate_unplaced_001b7468(u32 a0) {
    u32 s0 = a0;
    u32 v0 = func_001a3a78(s0);
    return ryj__PAX__start(v0, 16, 1, 1, 10005, s0);  // scan_list_by_half
}

u32 func_001b74c8(u32 a0, u32 a1);  // 0x001b74c8: definition moved into src/anon/unit_001b6a50.cpp

void YS__LEVELUP__INFO__add_message_if_positive(u32 a0, s32 a1, u32 a2);  // 0x001b7508: definition moved into src/anon/unit_001b6a50.cpp

u32 arg123_to_index(u32 a0, s32 a1);  // 0x001b75b0: definition moved into src/anon/unit_001b6a50.cpp

u32 duplicate_unplaced_001b7768(u32* a0, u32 a1) {
    u32* s0 = a0;
    u32 s1 = a1;
    u32 v0 = func_001b77a8(1);
    return dk__LEVELUP_INFO__openSummon(v0, s0[0], s1);
}

s32 func_001b7818(s32 a0);  // 0x001b7818: definition moved into src/anon/unit_001b6a50.cpp

// 001b82d8: moved to src/anon/unit_001b82d8.cpp

// 001b8318: moved to src/anon/unit_001b82d8.cpp

// 001bae08: moved to src/anon/unit_001ba7e0.cpp

// 001bbe18: moved to src/yasui/libys/mission.cpp

// 001bbe38: moved to src/yasui/libys/mission.cpp
void YS__MISSION__set_flags528(u32);

// 001bbe78: moved to src/yasui/libys/mission.cpp
void YS__MISSION__clear_flags528(u32);

// 001bbf80: moved to src/yasui/libys/mission.cpp

u32 func_001bcf18(u32* a0);  // 0x001bcf18: definition moved into src/anon/unit_001bc568.cpp

void YS__PLAYER_COMMAND__clear_menu(u8* a0);  // 0x001bd370: definition moved into src/anon/unit_001bc568.cpp

extern "C" u32 YS__PLAYER_COMMAND__clear_override(...);
void player_command_clear_overrides(u8* a0);  // 0x001bd3a0: definition moved into src/anon/unit_001bc568.cpp

void YS__FIELD_COMMAND__init_field(u8* a0);  // 0x001bde88: definition moved into src/anon/unit_001bc568.cpp

void duplicate_unplaced_001bdf38(u32 a0) {
    u32 s0 = a0;
    func_001bd2d0(s0);
    u32 cmd_aa4 = ((Ta80YsObj*)s0)->cmd_aa4;
    YS__PLAYER_COMMAND__open(s0, cmd_aa4, 0);
}

void duplicate_unplaced_001befa8(u32 a0) {
    u32 s0 = a0;
    func_001bdc18(s0);
    u32 cmd_aa4 = ((Ta80YsObj*)s0)->cmd_aa4;
    YS__PLAYER_COMMAND__open(s0, cmd_aa4, 0);
}

void duplicate_unplaced_001befd8(u32 a0, u32 a1, u32 a2) {
    ((Ta80YsObj*)a0)->field_aa8 = a1;
    ((Ta80YsObj*)a0)->field_aac = a2;
    u32 s0 = a0;
    YS__PLAYER_COMMAND__close_all(s0);
    YS__PLAYER_COMMAND__open(s0, 10, 0);
}

u32 duplicate_unplaced_001bf140(u32 a0, u32 a1) {
    if (a1 == 0) {
        return 0;
    }
    u32 cmd_mask = ((Ta80YsObj*)a0)->cmd_mask;
    u32 t7 = 1u << a1;
    cmd_mask &= t7;
    return (u32)(0 < cmd_mask);
}

void duplicate_unplaced_001bfbd8() {
    YS__OBJENTRY__ReadRequest(952, -1, 30);
    YS__OBJENTRY__ReadRequest(953, -1, 30);
    YS__OBJENTRY__ReadRequest(954, -1, 30);
    YS__OBJENTRY__ReadRequest(955, -1, 30);
}

// 001c0ab0: moved to src/anon/unit_001c0638.cpp
void add_bytes19(u8* a0, u8* a1);

// 001c1218: moved to src/anon/unit_001c0638.cpp
u32 func_001c1218();

// 001c16f0: moved to src/anon/unit_001c0638.cpp
u32 func_001c16f0(u32* a0, u32* a1);

void YS__ACTION_GLIDE__start(void* a0, u8* a1);  // 0x001c3ca8: definition moved into src/anon/unit_001c2b58.cpp

u32 duplicate_unplaced_001c4170() {
    u32 a = *(u32*)&D_00351604;
    u32 b = *(u32*)&D_00351608;
    return a - b;
}

void duplicate_unplaced_001c6c60(u8* a0) {
    ((Ta80Obj1c6c60*)a0)->field_15 = 0;
    ((Ta80Obj1c6c60*)a0)->field_54 = (u32)&D_001c6a28;
}

// 001c71b8: moved to src/anon/unit_001c7148.cpp (linked unit)

// 0x1c7ea8: moved to src/anon/unit_001c7bc8.cpp

void duplicate_unplaced_001c8710() {
    func_001c8d80(((u8*)&ys_mutex_1), 3);
    func_0014c9d8(16);
    YS__MISSION__set_flags528(1);
    YS__OBJ__StopAllByType(2, 0xFFF7FFDC);
}

void duplicate_unplaced_001c8750() {
    func_001c8d98(((u8*)&ys_mutex_1), 3);
    func_0014c9f0(16);
    YS__MISSION__clear_flags528(1);
    YS__OBJ__StopEndAll(2);
}

// 0x1c8d08: moved to src/yasui/libys/summon.cpp

// 001c8db8 YS::MUTEX::is_lock: moved to src/yasui/libys/mutex.cpp (linked unit).

void duplicate_unplaced_001c8de0() {
    *(u32*)&D_00351eb8 = 0;
    *(u32*)&ys_mutex_1 = 0;
    *(u32*)&ys_mutex_2 = 0;
}

void YS__DARKNESS__Init();  // 0x001c8e90: definition moved into src/anon/unit_001c8e80.cpp

void* func_0016a070(f32);
void func_001c9780(f32 f12);  // 0x001c9780: definition moved into src/yasui/libys/sacrifice.cpp

f32 YS__PRIZE_PO__table_field4(u32 a0);  // 0x001ca8e0: definition moved into src/anon/unit_001ca8e0.cpp

void YS__PRIZEEFFECT_PO__set_get_param(f32 a0, f32 a1);  // 0x001ca8f8: definition moved into src/anon/unit_001ca8e0.cpp

void YS__PRIZEEFFECT_PO__play_se(u8* a0);  // 0x001ca910: definition moved into src/anon/unit_001ca8e0.cpp

// 001ccd78: moved to src/anon/unit_001cc868.cpp

// 001cd660: moved to src/anon/unit_001cd660.cpp
void YS__PRIORITYTARGET__clear(u8* a0);

u32 YS__LIGHTCYCLE__get_request_arg();  // 0x001cecc8: definition moved into src/anon/unit_001ce6e8.cpp

u32 float2608_negative(u8* a0);  // 0x001cf0b0: definition moved into src/anon/unit_001cf0b0.cpp

u32 YS__MICKEY__IsExist();  // 0x001d0820: definition moved into src/anon/unit_001cf0b0.cpp

void YS__SORA__set_dead_action(u8* a0);  // 0x001d0eb8: definition moved into src/anon/unit_001d0cb8.cpp

void YS__MISSION2D__set_param(u8* a0, u32 a1, u32 a2, u32 a3);  // 0x001d1698: definition moved into src/anon/unit_001d14e0.cpp

void YS__MISSION2D__send_signal(u8* a0, u32 a1);  // 0x001d1720: definition moved into src/anon/unit_001d14e0.cpp

void YS__MISSION_TIMER__start(u8* a0, s32 a1);  // 0x001d1950: definition moved into src/anon/unit_001d14e0.cpp

void YS__MISSION_COUNT__reset_warning(u8* a0);  // 0x001d1c28: definition moved into src/anon/unit_001d14e0.cpp

void YS__MISSION_GAUGE__reset_warning(u8* a0);  // 0x001d1e88: definition moved into src/anon/unit_001d14e0.cpp

void info_win_user_open(u8* a0, u32 a1, f32 a2);  // 0x001d2668: definition moved into src/anon/unit_001d14e0.cpp

void* YS__ACTION_LM_DOLPHIN__calc_movement(void* a0, u32 a1, u32 a2);  // 0x001d2e28: definition moved into src/anon/unit_001d2810.cpp

// 001d32e8: moved to src/anon/unit_001d30b0.cpp

// 001d3558: moved to src/anon/unit_001d30b0.cpp

// 001d3698: moved to src/anon/unit_001d35e0.cpp

// 001d36e8: moved to src/anon/unit_001d35e0.cpp

u32 duplicate_unplaced_001d3f98(u8* a0) {
    u8* result = ys_limit_filename_buf;
    u32 a2 = region_language;
    sprintf((u32)result, (u32)ys_limit_filename_fmt, a2, (u32)(a0 + 4));
    return (u32)result;
}

u32 duplicate_unplaced_001d4528(u8* a0) {
    return (s32)YS__ITEM__GetNum(((Ta80Obj1d4528*)a0)->item, a0[1]) > 0;
}

void YS__LIMIT_TABLE__update_score(u8* a0, u32 a1);  // 0x001d4570: definition moved into src/anon/unit_001d3c08.cpp

void duplicate_unplaced_001d4dc0(u8* a0, u32 a1, u32 a2, u32 a3) {
    ((Ta80Obj1d4dc0*)a0)->field_238 = a1;
    ((Ta80Obj1d4dc0*)a0)->field_18 = 9999;
    ((Ta80Obj1d4dc0*)a0)->field_23c = a2;
    ((Ta80Obj1d4dc0*)a0)->field_240 = a3;
    ((Ta80Obj1d4dc0*)a0)->field_2c = 0;
    ((void (*)(u8*))(((Ta80VObj*)a0)->vt->slot_04))(a0);
}

u32 func_001d4ff0(u8* a0);  // 0x001d4ff0: definition moved into src/anon/unit_001d4f40.cpp

void duplicate_unplaced_001d5030(u32 a0) {
    sys_vbrt = a0;
    u32 v0 = bar_find_nth(a0, 2, 0);  // entry_array_find_nth
    sys_vbrt_table = ((Ta80BarEnt*)v0)->field_8;
}

u32 duplicate_unplaced_001d5668(u32 a0) {
    u32 v = ys_mission_flag_bits[a0 >> 5];
    u32 m = 1u << (a0 & 31);
    return (v & m) != 0;
}

void duplicate_unplaced_001d5698(u32 a0) {
    u32 i = a0 >> 5;
    u32 m = 1u << (a0 & 31);
    ys_mission_flag_bits[i] |= m;
}

void func_001d6110(u32 a0, u8* a1);  // 0x001d6110: definition moved into src/anon/unit_001d4f40.cpp

u8* YS__SUMMON_TABLE__Get(s32 a0);  // 0x001d6d58: definition moved into src/anon/unit_001d68e0.cpp

void YS__PRIZEOBJ__VTABLE_PRIZE_COLOSSEUM__check_get(u32 a0, u8* a1);  // 0x001d76e8: definition moved into src/anon/unit_001d7458.cpp

void duplicate_unplaced_001d7e00(u8* a0) {
    u8* s0 = a0;
    YS__TARGET__search_by_kind((u32)(a0 + 2548), 2, (u32)s0);
    YS__STDOBJ___OVR_initialize((u32)s0);
}

u32 func_001d8438();  // 0x001d8438: definition moved into src/anon/unit_001d7458.cpp

u32 func_001d9850();  // 0x001d9850: definition moved into src/anon/unit_001d7458.cpp

u32 area_lottery_find_current(u8* a0);  // 0x001d9af8: definition moved into src/anon/unit_001d7458.cpp

extern "C" u32 func_001d9e78(...);
typedef u32 (*Func_001db610_cb)(u32, u32);
u32 ys_code_list_each(u32, Func_001db610_cb, u32);
u32 duplicate_unplaced_001d9d28(u8* a0) {
    return func_001d9e78(a0[0], a0[1]);
}

u32 func_001d9d88(u8* a0);  // 0x001d9d88: definition moved into src/anon/unit_001d9d00.cpp

void duplicate_unplaced_001d9eb0(u8* a0, u32 a1, u32 a2) {
    u8* s0 = a0;
    YS__STDOBJ__STDOBJ_base((u32)a0, a1, 10, a2);
    ((Ta80YsObj*)s0)->field_9f8 = 0;
    ((Ta80YsObj*)s0)->field_9f4 = 0;
    ((Ta80YsObj*)s0)->vtbl = (u32)&ys_jigsawpiece_vtable;
}

void duplicate_unplaced_001d9ef0(u8* a0, u32 a1, u32 a2) {
    u8* s0 = a0;
    YS__STDOBJ__STDOBJ_base((u32)a0, a1, 10, a2);
    ((Ta80YsObj*)s0)->field_9f8 = 0;
    ((Ta80YsObj*)s0)->field_9f4 = 0;
    ((Ta80YsObj*)s0)->vtbl = (u32)&ys_jigsawpiece_vtable;
}

u32 player_exists_and_can_control();  // 0x001db200: definition moved into src/anon/unit_001d9d00.cpp

u32 duplicate_unplaced_001dc488(u32 a0) {
    u32 a1 = a0;
    u32 a0g = ryj_effect_allocator;
    u32 t15 = (u32)((Ta80VObj*)a0g)->vt;
    u32 fn = ((Ta80Vtbl*)t15)->slot_00;
    return ((u32 (*)(u32, u32, u32))fn)(a0g, a1, 0);
}

void set_flag_bit21(u8* a0, u32 a1);  // 0x001dc698: definition moved into src/anon/unit_001dbfd8.cpp

void set_flag_bit22(u8* a0, u32 a1);  // 0x001dc700: definition moved into src/anon/unit_001dbfd8.cpp


// ---- Functions assigned to this TU by generate_layout.py ----

u32 dk_command_draw_top_menu_is_14(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0013cb08: definition moved into src/anon/unit_0013a8b8.cpp

namespace YS {

f32 AREADATA::GetCostRest() {
    return *(f32*)&ys_areadata_cost_max - *(f32*)&ys_areadata_cost;
}
}  // namespace YS

extern "C" u32 func_0019ba28(...);
extern "C" u32 func_0019baa8(...);
u32 YS__OBJ__is_exist(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x0019ba60: definition moved into src/anon/unit_0019ba60.cpp

u32 YS__SHEET__is_mpdrive(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001a1de0: definition moved into src/anon/unit_0019fb70.cpp

extern "C" u32 get_region_code(...);
extern "C" u32 save_region_code(...);

// 002ef9e0: moved to src/anon/unit_002ef938.cpp

// 002efc10: moved to src/anon/unit_002efbb8.cpp

extern "C" u32 func_0028b040(...);

extern "C" u32 func_00287bc0(...);
u32 menu_mode_is_8_or_33();  // 0x002a4430: definition moved into src/anon/unit_002a40c8.cpp
