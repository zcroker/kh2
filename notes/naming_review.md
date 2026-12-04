# Naming review of the "likely" proposals

Reviewed on 2026-12-05 (no build run). Input: the 374 `likely` rows of part 2 of `notes/naming_worklist.md`.
For each one the C/C++/asm body was read together with its callers, callees and the named functions around it.
Where a linked C++ unit gives methods real names in the source, the object file of the last build
(`out/build/.../*.o`, `nm` at the unit offset) was used to tell which method sits at the address.

## Counts

| decision | rows |
|---|---|
| accepted as proposed | 225 |
| changed (better name given) | 86 |
| rejected (left unnamed) | 63 |
| total | 374 |

By proposal source:

| source | accepted | changed | rejected |
|---|---|---|---|
| E3 hint | 152 | 25 | 53 |
| vtable slot | 1 | 0 | 4 |
| notes/function_names.tsv (deepseek) | 72 | 61 | 6 |

The 311 accepted and changed rows are in `scratch/reviewed_names.tsv` (addr, name, evidence).
`tools/rename_fn.py --check --allow-unsourced scratch/reviewed_names.tsv` reports 311 to rename and 0 refused.
`--allow-unsourced` is needed for 31 rows that sit in linked C++ units whose functions the build places by unit
(mapfile.cpp, area.cpp, fade.cpp, talkcamera.cpp, targetcamera.cpp and a few others); without it those 31 are refused.
Nothing was renamed or committed.

## Main reasons for rejection

- **The body does not do what the name says** (most rejections). Examples: `00147240` returns a bool but was
  called drawOneObject; `00164c70` returns a float distance but was called setMatrix; `001cd4c0` returns a
  condition but was called CONTINUE::Save; `00258b28` is a setter but was called is...; `002a7f20` returns a
  pointer but was called GetWorldOpenCnt.
- **The signature does not fit the E3 signature**: `00133e50` (no args vs addEndPacket(label, 3 uints)),
  `001dcfb0` (frees all vs Free(id)), `0016a108` (ignores the int of get_motion(int)), `00294288`, `002577b0`.
- **Wrong class, right class unclear**: E3 sim-low/med hints from a different module (OvlShop::ItemShop in Tz
  menus, Title::NewGame / Title::EvView in Tz units, gm::GUMI, YS::VACUUM, YS::DEADREQUEST, kn::clearZBuffer in Ti code).
  When the right class was clear from callers/neighbours the name was changed instead.
- **Two sources disagree**: the object symbol at the address names a different method than E3
  (`001492d8` getTelopSqdAddress vs getPlxAddress, `00182910` UNIT::update vs ReadRequest, `001ba340` ITEM_EFFECT::use vs exec).
- **vtable-slot class wrong**: `001aea60` calls YS::ENEMY::_OVR__dead first, so it is a subclass override, not
  BTLOBJ::dead; `0031f408`, `0031fe88`, `00321de8` reset a vtable other than the one they sit in or belong to a container class.
- **Deepseek names that are wrong with no good replacement**: `002226a0` (stores $vf31, not a copy),
  `001b6d88` (no modulo), `001ad280` (address in the name), `00244db8`, `0029e050`, `0029e298`.
- `0029a820` was going to be `Tz__JmDic__Init`, but that name already belongs to `00322e58`; left unnamed.

## Notable changes

- `001491d8` is `dk::MapFile::clear()` (object symbol), not the constructor; the constructors at 001491a8/001491c0 call it.
- `00115240` is Beast's `dtor_base` (vtable D_00346e80), not a Tron constructor; `00114c30`, `001151f8`, `00115350`
  are the second constructors (`_2`) of Pin, Beast and Jack, like `kn__Auron__Auron_2`.
- `001e4e18` does the grey conversion (0.3/0.59/0.11), so it gets `dpd_set_monochrome_rsd_data`; the E3 hint had put that name on `001e4320`.
- `0011bfa0`, `0017aad0`, `00197ea8` are gcc static init/destruct bodies (init==1, prio 0xffff), named `*_static_init_destruct`
  like `field_static_init_destruct`, not E3 `__sti__`/RotTransPers names.
- `002223f0` is an atan2 (`vec2_atan2`), `00232348` returns the voice-language string (`sa__EVENT__getVoiceLanguage`),
  `002ef988` returns the region code "US"/"JP"/"EU" (`get_region_code`), `001d30c0` is a bsearch call (`event_table_bsearch`).
- Deepseek names with wrong counts or meanings were replaced (`init_6_entries` clears 7, `alloc_two_fields` allocates 3,
  `obj_dtor_parts` constructs, `copy_9_bytes_const` copies 10 bytes, `vtable_call_slot*` are allocator alloc/free wrappers).

## All rejections

| addr | proposed | reason |
|---|---|---|
| `00133e50` | `kn__Vif1PacketBuffer__addEndPacket` | E3 addEndPacket takes a VIF1LABEL and three uints; this function has no arguments and works on the fixed buffer D_00347c88 (three packet calls then func_00133768) |
| `0013b838` | `dk__COMMAND_DRAW__initSpecialCommand` | E3 sim-low only; the body walks 4 rows x 9 command-draw slots from a per-row start index and calls each slot's virtual +20 then clears it; nothing ties it to "special command" |
| `00147240` | `dk__OctDrawFile__drawOneObject` | returns a bool (distance f compared to field_774 when object flag 1 is set); not a draw function, E3 sim-low drawOneObject does not fit |
| `00147a68` | `dk__OctDrawFile__isAlphaSprite` | scans an index array backward for the first entry != 1 and returns it, updating the index; nothing alpha- or sprite-specific; E3 sim-low isAlphaSprite unsupported |
| `001492d8` | `dk__MapFile__getPlxAddress` | source and object symbol give dk::MapFile::getTelopSqdAddress (returns the field loaded from bar type 14), E3 says getPlxAddress; the two disagree, so left unnamed |
| `00154b18` | `dk__GAUGE_ENEMY__end` | called by dk::GAUGE_ENEMY::create as well as 00154b40, so "end" (E3 sim-low) is doubtful; body only clears a byte and resets pause group 6 |
| `00159368` | `dk__OctCollFile__calcOnPos` | body is a camera position calculation (fixed eye/at vectors, called by dk::ObjCamera::update); nothing about collision, so E3 dk::OctCollFile::calcOnPos is wrong |
| `00164c70` | `dk__OctCollFile__setMatrix` | returns a float (10 x distance between a normalised direction a->c and b); takes three vectors, sets no matrix; E3 sim-low setMatrix(FMatrix const&) does not fit |
| `00166da8` | `__sti___9_model_cpp_9c2e5057` | not a static initializer: it is not in .ctors, has a normal caller (func_00167228) and writes GS packet words from an object's z/mode; E3 __sti__ for model.cpp does not fit |
| `0016a108` | `YS__MOTIONSET__get_motion` | ignores its int argument and returns the data of the object's bar entry of type 7 (texture type in map bars); E3 MOTIONSET::get_motion(int) does not fit |
| `0016d968` | `gm__GUMI__GetPlaneInfo` | has no callers and no effect (builds a scale/translate matrix and discards it); sits among trap_vector_* helpers; nothing links it to gm::GUMI::GetPlaneInfo |
| `00170e18` | `YS__CACHE_BUFF__GetFree` | returns a flag from a walk of the cache list (1 if empty or any entry has priority >= 10000); it returns no size or block, so "GetFree" is not supported |
| `00177540` | `YS__PARTY__get_weapon_matrix` | calls virtual +72 on the two party weapon objects then func_00177638; returns nothing and takes no matrix, so E3 get_weapon_matrix(int, FMatrix&) does not fit |
| `00182910` | `YS__UNIT__ReadRequest_2` | object symbol at this offset is YS::UNIT::update() while E3 says ReadRequest; the two disagree |
| `00188398` | `YS__ACT__wedge` | helper that runs a battle script callback through YS::VM::syscallback with three args, used by ACT callback/listen/start; nothing shows a "wedge(char const*)" |
| `001920f0` | `YS__MESSAGE__GetData` | formats six numbers with "%d" and builds a message text from them; it fetches no message data by id, so E3 GetData(int) does not fit |
| `00196328` | `YS__WORLDPOINT__GetArea` | builds an RGB colour object from table D_01c61b04[i]; returns no area, so E3 WORLDPOINT::GetArea(int) does not fit |
| `00198aa8` | `YS__STDOBJ__play_singleton_se` | only stores bank*1000+v into se[i].id of the STDOBJ; it plays nothing, so "play_singleton_se" is not shown by the code |
| `0019ab80` | `YS__UNIT_GROUP__init_signal` | called when an enemy dies or leaves: counts the group down and sends signals 3 and 2; this is not an init, so E3 init_signal does not fit |
| `0019c590` | `YS__OBJ__is_hide_shadow` | returns whether a mode flag is 1 unless bits 4/0x40 are set, and is used by YS::OBJ::is_stop; nothing ties it to the shadow (E3 sim-low) |
| `001a3958` | `OvlShop__ItemShop__GetStockItem` | lives in the YS::ITEM unit and is called by YS::ITEM::GetForm: takes one stock item of a kind and returns its id; the E3 class OvlShop::ItemShop (0 of 2 neighbours) does not fit |
| `001b1b58` | `YS__MOTION__get_trans_direct` | in the YS::LIGHT unit (between LIGHT::destroy and set_color); runs a YS::FADE and returns whether it is still non-zero; nothing about motion translation |
| `001b24c8` | `YS__VACUUM__Exit` | frees every node of the list D_01d48c80 at area exit; nothing links it to YS::VACUUM (0 of 2 neighbours) |
| `001ba340` | `YS__ITEM_EFFECT__exec` | object symbol at this offset is YS::ITEM_EFFECT::use() while E3 says exec; the two disagree |
| `001c6400` | `YS__DEADREQUEST__Dead` | sets a scaled velocity, a 12.0 timer and a callback on an object; nothing ties it to YS::DEADREQUEST (0 of 2 neighbours) |
| `001c71b8` | `YS__PAD__make_trigger` | timer countdown (returns 1 while flag 4 is set or the timer at +64 is still positive); nothing about pad triggers |
| `001cd4c0` | `YS__CONTINUE__Save` | returns a yes/no condition (progress < 51 and no pending state); saves nothing, so E3 CONTINUE::Save does not fit |
| `001d1720` | `YS__MISSION2D__deactivate` | sends a signal through YS::SIGNAL::Call with the object's id when flag 4 is set; called by MISSION_COUNT::set/MISSION_GAUGE::set; this is not a deactivate |
| `001d1760` | `YS__MISSION2D__set_param` | returns a bool comparing a gauge's current value with n and its max; sets nothing, so E3 set_param does not fit |
| `001d5bb8` | `YS__FORM_LEVEL__GetTable` | counts forms 1..5 with a non-zero level and returns 2 + count; returns no table |
| `001db510` | `YS__ZONE__calc_rtn_action_point` | returns a float (position across a zone box after transform); takes a const vector and writes nothing, unlike E3 calc_rtn_action_point(FVector&) |
| `001dccc8` | `ryj__EFFECT__is_delete` | returns 0 for flag 0x1000000, else a visibility test of the effect's position against D_00352b00; it reads like a draw/cull check, not "is_delete" (E3 sim-low) |
| `001dcfb0` | `ryj__EFFECT__Free` | takes no argument and runs func_001dc878 over every effect in the list D_00352ae0; E3 Free(unsigned int) frees one effect by id, so the signature does not fit |
| `001e0fe8` | `ryj__LASER__explosion` | raises an alpha-like byte by 10 per call and sets state 2 when it saturates; nothing shows an explosion (E3 sim-low) |
| `001e4320` | `dpd_set_monochrome_rsd_data` | E3 dpd_set_monochrome_rsd_data fits 001e4e18 instead (that one does the grey conversion); this one walks model primitives with 16-byte alignment asserts and has no colour work |
| `0022b948` | `sa__MUSICAL_2D__exit` | E3 sim-sandwich only; it is also called by sa::MUSICAL_2D::init, so "exit" is doubtful; body is one call func_0023fad0(D_0035e2e8) |
| `00244938` | `Tz__TRTE__GetLayPic` | returns availability flags from func_001a6d08; it lives in the Tz::HEFT unit and is called by HEFT code; E3 class Tz::TRTE (0 of 2) and GetLayPic do not fit |
| `0024dea8` | `OvlShop__ItemShop__DeleteSelectorItem` | closes two Tz::TTPT windows (called by Tz::TTPT::Draw); E3 class OvlShop::ItemShop (0 of 2) is from another module |
| `00256f18` | `Title__NewGame__CtrlMode` | closes three CmTop windows; in the Tz::CmTop unit and called by CmTop::Control/Draw; E3 Title::NewGame::CtrlMode does not fit |
| `002577b0` | `dk__GAUGE_ENEMY__start` | takes no arguments and returns whether any of the menu parts of D_0035f038 still exist; E3 dk::GAUGE_ENEMY::start(int, int) does not fit |
| `00258b28` | `Tz__CmLoad__isDataLoadSuccess` | stores its argument into D_0035f06b (a setter); an "is..." query name does not fit |
| `002674b8` | `Tz__CmStat__Cur2SelPos` | counts the set bits of a 10-bit mask and ignores any argument; E3 Cur2SelPos(int) does not fit |
| `0027a7e0` | `OvlShop__ItemShop__FadeOutAll` | window fade-out helper called by both CmStat FadeOutAll and CmAbility::CtrlTop; the E3 class OvlShop::ItemShop is wrong and the right class is unclear |
| `0027ad80` | `Title__EvView__isExistPage` | existence check of CmAbility parts, called by Tz::CmAbility::CtrlAbility; E3 class Title::EvView is wrong |
| `00283e48` | `Tz__CmTutorial__SetFadeOut` | advances to the next tutorial page or ends the tutorial; nothing fades out (E3 sim-low) |
| `00294288` | `Tz__JmNewInfo__CheckStory` | takes (id, out a, out b) and looks up two message ids of a story entry; E3 Tz::JmNewInfo::CheckStory() takes no arguments and the class is 0 of 2 |
| `0029a820` | `Tz__JmMiniGame__Init` | allocates and sets up journal globals just before Tz::JmDic::Exit, but Tz__JmDic__Init is already the name of 00322e58, and the E3 class Tz::JmMiniGame (0 of 2 neighbours) does not fit either |
| `002a7f20` | `Tz__JmInfo__GetWorldOpenCnt` | returns a pointer to entry i of journal table 7; it counts nothing, so E3 GetWorldOpenCnt does not fit |
| `002bd788` | `worldmap__CameraManager__execTask` | stores its argument, runs func_002b871c and creates a task with func_002bd870; it creates a task rather than being the task body, and its callers (Tz::Ending::SoundSetup) are not worldmap code |
| `002e60c0` | `kn__clearZBuffer` | in the Ti Tim2 unit (between Ti::Tim2::init and make_packet), builds a GS packet from ten arguments with width/height; nothing ties it to kn::clearZBuffer |
| `002e71a0` | `calc_4` | computes a bone's world matrix by walking the parent chain with Ti::Afp::getData; E3 calc(_pppPObject*, PRyjDrawShipolyBone*, _pppCtrlTable*) does not fit |
| `00322790` | `sa__MUSICAL_INPUT__start` | a constructor (installs base vtables, builds sub-objects) for a musical object; it is not a start(int) |
| `00324448` | `gm__FRONTDIROBJ__Create` | constructs a 9 x 2 array of sprite objects (base vtables then D_00347e40); called by func_002a7678 in the menu code; nothing links it to gm::FRONTDIROBJ::Create |
| `001aea60` | `YS__BTLOBJ__dead` | vtable D_00350ce0 is mostly YS::BTLOBJ but this slot calls YS::ENEMY::_OVR__dead first, so it is a dead override of an ENEMY subclass, not BTLOBJ::dead; subclass unknown |
| `0031f408` | `YS__OBJ___delete` | destructor that resets the vtable to D_003503e0 (not the table D_003509c0 it sits in) and destroys SINGLETON_SE nodes and a VOICE; class unclear, so YS::OBJ::_delete is not shown |
| `0031fe88` | `YS__BTLOBJ___delete` | sets the vtable D_00351100 (not D_00350ce0) then destroys and frees; the class of this deleting destructor is not shown |
| `00321de8` | `dk__Obj2D__dtor` | the vtable D_0035e028 belongs to an object holding three 408-byte dk::Obj2D-sized children (destroyed in a loop) and then resets the base vtable; this is a container class, not dk::Obj2D itself |
| `001ad280` | `obj_init_at3280` | a window constructor (base window init, vtable D_00350ab0, tutorial part, sequences, font size 16) used by YS::WINDOW_SYSTEM_TUTORIAL; "obj_init_at3280" carries an address and says nothing |
| `001b6d88` | `increment_byte_mod3` | sets a state byte to a1 (clearing another byte for state 2), except that state 3 counts up when already >= 3; there is no modulo, so "increment_byte_mod3" is wrong and no better name is clear |
| `002226a0` | `vec2_copy_into` | the code stores $vf31 (not the moved $vf1) to the destination, so it does not copy the source xy; "vec2_copy_into" would mislead |
| `00244db8` | `loop1_global_record` | calls virtual 5 on the two HEFT parts that exist, used by Tz::HEFT::Draw and LeaveAll; "loop1_global_record" says nothing and the role of virtual 5 is unclear |
| `0029e050` | `report_error_block` | calls func_0028dac8(part, 6) on a JmDic window (the same call Ending uses to fade a window); "report_error_block" is wrong and the exact role is unclear |
| `0029e298` | `entry408_by_index` | calls virtual +20 on JmDic part a0+1 when it exists; it returns nothing, so "entry408_by_index" is wrong |

## All changes

| addr | proposed | new name |
|---|---|---|
| `00109450` | `kn__VU1Draw__unlinkModel` | `vram_block_table_fill` |
| `0010c9f8` | `YS__TEST_ACTION__ActionHop` | `kn__Friend__startHop` |
| `00112c58` | `kn__Friend__isStartLeave` | `kn__Friend__startLeave` |
| `00114c30` | `kn__Pin__Pin` | `kn__Pin__Pin_2` |
| `001151f8` | `kn__Beast__Beast` | `kn__Beast__Beast_2` |
| `00115240` | `kn__Tron__Tron` | `kn__Beast__dtor_base` |
| `00115350` | `kn__Jack__Jack` | `kn__Jack__Jack_2` |
| `0011bfa0` | `kn__RotTransPers` | `fmatrix_static_init_destruct` |
| `0011e260` | `kn__ModelObj__bindTexture` | `kn__ModelObj__setChunkList` |
| `00131f48` | `kn__textureSetup` | `chunk_tree_rebase` |
| `001363a0` | `gb__SE__Load` | `dk__BGSE__loadAreaSe` |
| `00137890` | `dk__TREASURE_INFO__update` | `dk__TREASURE_EVENT_INFO__init` |
| `001400b0` | `dk__ObjCamera__springDamp` | `dk__ObjCamera__stepRadiusToDefault` |
| `00146390` | `dk__OctDrawFile__setNotScisGroup` | `dk__OctDrawFile__collectVisibleNodes` |
| `001491d8` | `dk__MapFile__MapFile` | `dk__MapFile__clear` |
| `00159c20` | `dk__TalkCamera__destroy` | `dk__TalkCamera__create` |
| `0015c6d0` | `dk__Ray__intersectPolygon` | `dk__MapColor__setup` |
| `0017aad0` | `__sti___10_action_cpp_23cfd07e` | `YS__ACTION__static_init_destruct` |
| `00197ea8` | `__sti___9_event_cpp_66d8e5fe` | `YS__EVENT__static_init_destruct` |
| `001d5730` | `YS__MOTION__end` | `YS__SINGLETON_SE__stop` |
| `001e4e18` | `pppInitDpd` | `dpd_set_monochrome_rsd_data` |
| `002223f0` | `calc_3` | `vec2_atan2` |
| `00232348` | `Tz__Config__isVoiceJP` | `sa__EVENT__getVoiceLanguage` |
| `0025f588` | `OvlShop__CmSynthe__UpdateHelpMess` | `Tz__CmLoad__UpdateHelpMess` |
| `002856c8` | `Title__NewGame__FadeOutWin` | `Tz__Ending__FadeOutWin` |
| `00196618` | `scan_global_records` | `find_record_by_pair` |
| `00196698` | `clear_halfword_table` | `clear_table_entry_u16` |
| `0019ca28` | `obj_init_from_a1` | `lockon_set_target` |
| `0019cbe8` | `release_field32` | `lockon_release_libra` |
| `0019d228` | `release_field24` | `lockon_release_mark` |
| `0019f6f0` | `find_entry12_flag_b` | `has_entry12_flag_set` |
| `0019f740` | `find_entry12_flag` | `has_entry12_flag_clear` |
| `001a1c30` | `compare_float_fields` | `sheet_drive_gauge_level` |
| `001adc08` | `sum_offsets` | `add_offset_to_entries` |
| `001b75b0` | `index_by_arg_table` | `arg123_to_index` |
| `001bb9f0` | `check_then_global` | `mission_info_flag_bit9` |
| `001bc0d0` | `store_field728` | `mission_set_state_4` |
| `001bd3a0` | `init_6_entries` | `player_command_clear_overrides` |
| `001c16a0` | `dispatch_field4` | `masseffect_set_reference_pos` |
| `001c5f78` | `is_vtable_field_eq_5bd` | `is_field92_kind_5bd` |
| `001c6748` | `set_byte80_handler` | `crowd_set_action_appear` |
| `001c7148` | `copy_quad_or_read` | `collision_to_map_from_obj` |
| `001cd520` | `copy_9_bytes_const` | `copy_map_jump_info` |
| `001d3000` | `pick_float_by_range` | `lerp_param_clamped` |
| `001d30c0` | `request_pool_block8` | `event_table_bsearch` |
| `001d7638` | `entry16_lookup` | `colosseum_prize_appear` |
| `001de948` | `vtable_call_slot0_d` | `pax_heap_alloc_1` |
| `001e0128` | `vtable_call_slot0_c` | `pax_heap_alloc_2` |
| `001e0158` | `vtable_call_slot4_c` | `pax_heap_free_1` |
| `001e0188` | `vtable_call_slot0_b` | `pax_heap_alloc_3` |
| `001e01b8` | `vtable_call_slot4_b` | `pax_heap_free_2` |
| `001e08c8` | `copy_80_bytes_unaligned` | `saveram_gumibattle_add_initial` |
| `00225eb8` | `aligned_alloc_list` | `sa__EVENT_ALLOC__alloc` |
| `00227bd8` | `scan_for_pair` | `find_loaded_read_wk` |
| `0022b7f0` | `snprintf_buf_c` | `musical_2d_file_name` |
| `002376d8` | `entry_set_index104` | `YI__SPRITE__SetGroup` |
| `0023d7c8` | `init_if_unset` | `menu_obj_destroy_once` |
| `0023fb58` | `vtable_call_slot0_flags` | `global_heap_alloc_caller` |
| `0023fb90` | `vtable_call_if_ptr` | `global_heap_free_if_set` |
| `002409b8` | `record_checksum_a` | `savedata_calc_crc` |
| `00240a08` | `record_update_a` | `savedata_is_valid` |
| `00241670` | `checksum_2pass` | `savedata_crc_equal` |
| `00256b80` | `record408_by_index_b` | `cmtop_part_exists` |
| `00262f18` | `check_state_129_and` | `is_state_0x129_or_0x132` |
| `002636b0` | `compare_global_count` | `cmitem_id_in_list` |
| `002670f8` | `first_set_bit_index` | `mask_bit_rank` |
| `00275e68` | `handle_negative_arg` | `jm_set_part_message` |
| `0027bf20` | `entry8_halfword_calc` | `ability_entry_selectable` |
| `002811e0` | `get_entry20_half8` | `party_info_entry_field4` |
| `00287b30` | `reset_globals_pair` | `menubase_reset_mode_state` |
| `00287d08` | `zero_globals_pair` | `reset_global_pair_0_m1` |
| `00288c58` | `alloc_two_fields` | `select_alloc_tables` |
| `0028b120` | `entry_mod_index` | `select_index_to_col_row` |
| `0028e8b8` | `entry_alloc_3args` | `multiseq_set_item_pair` |
| `002914a8` | `lookup_record_by_arg` | `item_kind_in_list` |
| `002937c0` | `clear_flag_and_check` | `chgmember_start_load_thread` |
| `002b740c` | `store_args_return_zero` | `return_zero_4args` |
| `002c2598` | `search_list_first` | `landing_nth_entry_name` |
| `002c2688` | `search_list_by_key` | `landing_nth_entry_flag` |
| `002cd3e0` | `obj_insert_quad` | `ti_path_add_obj_pos` |
| `002cd428` | `ring_insert_entry` | `ti_path_add_point` |
| `002cd878` | `obj_process_float_b` | `ti_path_curve_lerp` |
| `002d48b8` | `float_bucket_index_d` | `angle_wrap_pi_b` |
| `002ef988` | `switch_two_codes` | `get_region_code` |
| `00322ba8` | `obj_dtor_parts` | `obj_ctor_parts` |
| `00324718` | `list_contains_id` | `list_contains_node` |
