#include "../common/types.h"

// Batch w8: small leaf / wrapper functions.

typedef void (*VFn)(void*);
typedef void (*VF3)(void*, u32, u32);
typedef u32 (*VR3)(void*, u32, u32);

extern "C" {

// Copy quadword a -> p+0x50 and b -> p+0x60 (each unless aliasing).
// 001072d0: moved to src/naka/libkn/camera.cpp

// Forward to the owned object's virtual slot 16 with this->field_104.
void kn__ModelObj__hidePart(u8* self, u32 x);  // 0x0011c7f8: definition moved into src/anon/unit_0011c128.cpp

void** kn__ModelMulti__getModel(void*, u32);  // list_nth_node_rel
void kn__ModelMulti__getDistanceFromSkeleton(void* p);  // 0x00123d10: definition moved into src/anon/unit_00123990.cpp

// 64-byte (matrix) copy src -> dst unless they are the same.
void copy_quad4_if_diff(u8* dst, u8* src);  // 0x00146680: definition moved into src/anon/unit_00145600.cpp

void func_0017d0e8(f32);
void* YS__OBJ__get_wish_dir(void* r, u8* p);  // 0x0016b040: definition moved into src/anon/unit_00169f98.cpp

u32 YS__OBJENTRY__AllocFriendPriority(s32 x);  // 0x0016f770: definition moved into src/anon/unit_0016e8f8.cpp

void trap_obj_show(void** p) asm("_ZN2YS13trap_obj_showEP8BD_VALUE");
void trap_obj_show(void** p);  // 0x00171378: definition moved into src/anon/unit_00170f58.cpp

u32 YS__OBJ__SearchBySerial(u32);
void trap_obj_search_by_serial(u32* p) asm("_ZN2YS25trap_obj_search_by_serialEP8BD_VALUE");
void trap_obj_search_by_serial(u32* p);  // 0x00172bd8: definition moved into src/anon/unit_00171e58.cpp

void func_00199468(u32, u32, f32, u32);
struct S174060 { u32* obj; f32 f; u32 a; u32 b; };
void YS__trap_signal_reserve_hp(S174060* p);  // 0x00174060: definition moved into src/anon/unit_00171e58.cpp

void YS__OBJ__prepare_jump_height(void*);
void func_0016bd60(void*, u32);
// 0017a938: moved to src/anon/unit_0017a8f8.cpp

void func_00180ce0(void*);
u8 YS__MOTION__dtor(void*);
// 0017eb98: moved to src/yasui/libys/motion.cpp

// Increment a 16-bit counter (table at +0x1458), saturating at 999.
void YS__SAVERAM_BATTLE__inc_rccount(u8* p, u32 i);  // 0x00189228: definition moved into src/anon/unit_00188848.cpp

u32 YS__MESSAGE__GetFilename(u32);
void func_00170518(u32, u32, u32);
void msg_read(u32 a, u32 b) asm("_ZN2YS7MESSAGE4ReadEii");
// read: moved to src/yasui/libys/message.cpp

void func_001dc878(u32);
void YS__OBJ___OVR_leave(void*);
void savepoint_leave(u8* o) asm("_ZN2YS3OBJ6VTABLEINS_9SAVEPOINTEE5leaveEPS0_");
void savepoint_leave(u8* o);  // 0x00195f88: definition moved into src/anon/unit_00195d00.cpp

void func_0019d548(void*);
void YS__RECOM__init(void*);
void func_0019d720(void* p);  // 0x0019d720: definition moved into src/anon/unit_0019ba60.cpp

// Set the RGBA bytes at +20 and refresh.
void func_001b1be0(u8*);
// 001b1bb8: moved to src/anon/unit_001b14d8.cpp

void func_001802d8(u32, u32, void*, u32, u32, void*);
void YS__LIMIT__motion_start(u8* p, u32 a, u32 b);  // 0x001b50b0: definition moved into src/anon/unit_001b2780.cpp

void YS__EFFECT__Exec(void);
u8 TASK_MANAGER__execAllTasks(u32);
extern u32 D_00351214;
u32 YS__OBJ__ExecAllTask(void);  // 0x001b92d0: definition moved into src/anon/unit_001b87a0.cpp

void YS__ITEM_EFFECT__use(void*);
void func_003204c8(void*, void*);
extern u8 D_01d48de0;
void item_effect_dtor(void* self) asm("_ZN2YS11ITEM_EFFECTD1Ev");
// 001ba310: moved to src/yasui/libys/itemeffect.cpp

// Is bit o->field_1c clear in the bit set (words from +4)?
u32 YS__ATTACK_CHECK__is_strike(u32* bits, u8* o);  // 0x001c0268: definition moved into src/anon/unit_001bff88.cpp

void YS__STDOBJ__reset_special_command(void*);
void YS__PLAYER___OVR_leave_req(void*);
void mickey_leave_req(void* o) asm("_ZN2YS3OBJ6VTABLEINS_6MICKEYEE9leave_reqEPS0_");
void mickey_leave_req(void* o);  // 0x001d0200: definition moved into src/anon/unit_001cf0b0.cpp

extern void** D_01d5bb00;
u32 func_001dc488(u32 x);  // 0x001dc488: definition moved into src/anon/unit_001dbfd8.cpp

void func_001dc9e0(void*);
void pppPartMngGetScl(u32);
void ryj_effect_scale(u8* self) asm("_ZN3ryj6EFFECT5scaleEv");
void ryj_effect_scale(u8* self);  // 0x001dc620: definition moved into src/anon/unit_001dbfd8.cpp

extern void** D_01d9e340;
u32 func_001de948(u32 x);  // 0x001de948: definition moved into src/anon/unit_001ddcf0.cpp

void func_001e60b0(void);
struct S354690 { u32 a; s32 b; };
extern S354690 D_00354690;
void func_001e6250(void);  // 0x001e6250: definition moved into src/anon/unit_001e0cb8.cpp

void sa__MUSICAL_COMBO__updateGauge(void*);
void dk__Sprite3D__update(void*);
void sa__MUSICAL_COMBO__update(void* p);  // 00229d68: moved to src/sasa/musical_combo.cpp (linked unit)

void YI__MCARD__queue_get_dir(u32, u32, u32, u32, u32, u32);
void YI__MCARD__EntryGetDir(u32 a, u32 b, u32 c, u32 d, u32 e);  // 0x002345c0: definition moved into src/anon/unit_002335e8.cpp

struct P23 { s16 a; s16 pad[3]; s16 b; };
void Tz__MenuObj__SetAdjustPos(u8* p, u32 i, s16 a, s16 b);  // 0x0023e738: definition moved into src/anon/unit_0023e5d0.cpp

void Tz__MCard__SetFileInfo(s32, u32, u32);
extern s8* D_0035ec94;
void Tz__MCard__SetDataBuff2MCInfo(s32 x);  // 0x00241740: definition moved into src/anon/unit_0023f5b8.cpp

void func_0026d808(const void*);
void Tz__CampMenu__Start(u32, s32);
void camp_start_party(s32 a, const void* b) asm("_ZN2Tz8CampMenu10StartPartyEiPKv");
void camp_start_party(s32 a, const void* b);  // 0x002533e0: definition moved into src/anon/unit_002530c8.cpp

extern s16 D_0035f090;
extern s16 D_0035f092;
extern s16 D_0035f094;
extern s16 D_0035f096;
void Tz__CmComm__ResetMunnyAndTime(void);  // 0x00258dc8: definition moved into src/anon/unit_002588e8.cpp

void Tz__CmTop__SetupWarningWin(u32, u32);
void Tz__CmTop__SetupWarningConfirm(u32);
void func_00287cc0(u32);
void func_00269378(void);  // 0x00269378: definition moved into src/anon/unit_00268b30.cpp

u8* func_00257770(void);
void func_0028dac8(u8*, u32);
void func_0027b4e8(void);  // 0x0027b4e8: definition moved into src/anon/unit_0027a6d8.cpp

extern s32 D_0035f2f8;
void clear_global_flag_return_m1(void);  // clear_global_flag_return_m1
void func_00287c78(s32);
void next_mode_to_mode(s32 mode, s32 next) asm("_ZN2Tz8MenuBase14NextModeToModeEz");
void next_mode_to_mode(s32 mode, s32 next);  // 0x00287bd0: definition moved into src/anon/unit_00286d28.cpp

void func_00139d78(void*);
void func_00139510(void*);
void func_0028c170(void* p);  // 0x0028c170: definition moved into src/anon/unit_0028bfc0.cpp

void ssl_se_play(u32, s32, s32, u32, u32);
void sound_system_se_play(s32 a, s32 b) asm("_ZN5SOUND12systemSePlayEii");
void sound_system_se_play(s32 a, s32 b);  // 0x002ba2e8: definition moved into src/anon/unit_002b9ab8.cpp

void transfer_request(u32, u32, u32, u32, u32, u32);
void func_002ba5d0(u32 a, u32 b);  // 0x002ba5d0: definition moved into src/anon/unit_002b9ab8.cpp

void sound_request_iop_voice_transfer(u32 a, u32 b, u32 c, u32 d, u32 e);  // 0x002bb070: definition moved into src/anon/unit_002bb070.cpp

void Ts__SKATEBOARDSCORE__add_count(u32, u32, f32);
extern u32 D_003637d0;
struct S2e8290 { u32 a; f32 f; };
void Ts__trap_skateboardscore_add_count(S2e8290* p);  // 0x002e8290: definition moved into src/anon/unit_002e7b10.cpp

// Is o->field_c->field_4 one of 0x33 / 0x3d?
// 002eb068: moved to src/anon/unit_002eaf38.cpp

void** func_0010c7e8(u32);
// 002f07c8: moved to src/naka/libkn/trapfunctions.cpp

// Never returns: std__terminate does not come back.
void fputs(void*, u32);
void std__terminate(void) __attribute__((noreturn));
extern u8 D_003785f8;
extern u8* D_00365c48;
void __cxa_pure_virtual(void);  // 0x003155c0: definition moved into src/libsupc++/pure.cpp

u32 __class_type_info____do_upcast_result(u32* a, u32* b, u32 c, u32* d);  // 0x003160e0: definition moved into src/libsupc++/tinfo.cpp

}

// Store two byte arguments as floats into D_00359110 (+8, +12).
struct S359110 { u32 pad[2]; f32 x; f32 y; };
extern "C" S359110 D_00359110;
void wtarget_0020ea70(u32 a0, u32 a1, u32, u32);  // 0x0020ea70: definition moved into src/anon/unit_0020e9f8.cpp
