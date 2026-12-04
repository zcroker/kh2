#include "../common/types.h"

struct Q128 { u32 w[4]; };

extern "C" {
void kn__FriendPersonality__dtor_base(void*);
void func_00105110(void*);
void kn__Model__dtor_base(void*);  // set_vtbl_347940
void func_00106420(void*);
void* kn__ModelMulti__getModel(void*, s32);  // list_nth_node_rel
void func_002ba848(s32);
void dk__BGSE__terminate(void);
void func_0013f030(void);
void* func_00102c80(void);
void TASK_MANAGER__create_thread(u32, s32, u32, void*, s32);
void func_0013f450(void);
void zero_fields_0_4_6_8(void*);  // zero_fields_0_4_6_8
void func_00138c10(void*, s32);
void func_0014e098(s32);
void TASK__kill(void*);
u8 func_00176db0(void*, u32);
u8 func_0016b558(void*, u32);
u32 YS__BG__GetCrossPos(u32, u32, u32, u32);
void* bar_find_nth(void*, s32, s32);  // entry_array_find_nth
void YS__ACT__callback(void*, s32, void*, s32);
void YS__LOCKON__release(void*);
u8* YS__PLACE__GetElem(void);
void YS__LINK_FLAG__Check(void);
void func_003201e8(void*, void*);
s32 func_001bb4a0(void);
void YS__OBJ___OVR_exec(void*);  // to_16a950
void func_001c14e0(void*);
void func_001c8d98(void*, s32);
void func_0014c9f0(s32);
void func_001bbe78(s32);
void YS__OBJ__StopEndAll(s32);
void YS__OBJ__prepare_jump(void*, void*);
void func_0016bd60(void*, s32);
void func_001a4e30(void*);
void func_001d2210(void*);
void func_001dc878(void*);
void ryj__LAST_XEMNUS_LASER__init(void*);
s32 sa__EVENT__checkStart(s32);
void func_00102c18(s32, s32, void*);
void func_0022dc30(void);
void func_00237238(void*);
s32 func_00139d78(void*);
void func_00139510(void*);
void Tz__CmTutorial__LeaveList(s32);
void func_00287c78(s32);
void func_0028b8a0(void*);
u8 Tz__LayFile__dtor_base(void*);
u32 func_002b823c(void);
Q128* Ti__Path__calc_curve_pos(void*, void*);  // hash_bucket_get
void func_002cd878(void*, u32, s32, f32);
void func_002cff98(void*);
f32 YS__TARGET__get_dist(void*, void*);
void func_00239870(void*);
u8 dk__Obj2D__dtor_base(void*);
void YS__VOICE__dtor_base(void*);
void set_vtbl_362d20(void*);  // set_vtbl_362d20

extern u8 D_003467b8;
extern u8 D_00347a28;
extern u8 D_00347d54;
extern u8 D_00347d55;
extern u8 D_00347d56;
extern u8* D_004f41c0;
extern u32 D_01c60bd0[3];
extern void* D_00350444;
extern u32 D_0032dec0[];
extern u8 D_01d48c80;
extern u8* D_01d49320;
extern u8 D_00351ec0;
extern u8 D_00351f78;
extern void* D_00351f68;
extern u8 D_003525e8;
extern u8* D_00352ae0;
extern u8* D_01d9e340;
extern u32* D_0035dcf8;
extern s32 D_0035e370;
extern void (*D_0035e380[])(void);
extern u8 D_0035eaf8;
extern u8* D_0035f2b8;
extern s32 D_0035f2f0;
extern s32 D_0035f2f4;
extern s32 D_0035f2f8;
extern s32 D_0035f2fc;
extern u8 D_0035f3a0;
extern u32 D_003617e0;
extern u32 D_003617e4;
extern u8 D_003617e8;
extern u8 D_00362ad8;
extern u8* D_01e2c0d0;
extern u8 D_00347e60;
extern u8 D_00350e60;
extern u8 D_00362c18;

void Camera_onceCover(void*) asm("_ZN2dk6Camera9onceCoverEP4TASK");
void trap_bg_cross_pos(u32*) asm("_ZN2YS17trap_bg_cross_posEP8BD_VALUE");
void MANAGER_exec_zsort(u8*) asm("_ZN2YS10MASSEFFECT7MANAGER10exec_zsortEv");
void SEQUENCE_D0(void*) asm("_ZN2YI8SEQUENCED0Ev");
void* func_002cd910_f(void*, u32, f32) asm("_Z16split_float_callf");

void func_00114cc8(void** p);  // 0x00114cc8: definition moved into src/anon/unit_00114a90.cpp

void kn__ModelSKL__dtor_delete(void** p);  // 0x001207c8: definition moved into src/anon/unit_00120520.cpp

typedef s32 (*VFn2)(void*, s32);
s32 kn__ModelMulti__partName2matrixNo(void* a, s32 b);  // 0x00123d90: definition moved into src/anon/unit_00123990.cpp

// 001373a0: moved to src/harata/libdk/bgm.cpp

void func_0013f4d8(void);  // 0x0013f4d8: definition moved into src/anon/unit_0013ef70.cpp

// 0014dbc8: moved to src/anon/unit_0014d680.cpp

void dk__TIMER__alert(u8* p);  // 0x001514b0: definition moved into src/anon/unit_0014ecb8.cpp


void Camera_onceCover(void* task);  // 0x001617e8: definition moved into src/anon/unit_001614e8.cpp

u8* dk__ObjOcc__each(u8* p);  // 0x00165ef0: definition moved into src/anon/unit_00165db8.cpp

u8 YS__OBJ__get_bone_matrix_weapon(u8* p, u32 a1, u32 a2);  // 0x0016b518: definition moved into src/anon/unit_00169f98.cpp

void trap_bg_cross_pos(u32* v);  // 0x001732c8: definition moved into src/anon/unit_00171e58.cpp

// 00179c80: moved to src/yasui/libys/player.cpp

// 00180408: moved to src/anon/unit_00180408.cpp

// 00188430: moved to src/anon/unit_00185d10.cpp
void YS__ACT__reflect(u8* p, u32 a1, u32 a2);

void func_0019c970(void* p);  // 0x0019c970: definition moved into src/anon/unit_0019ba60.cpp

u8* func_0019f8c0(void);  // 0x0019f8c0: definition moved into src/anon/unit_0019ee80.cpp

// 001a6c90: moved to src/anon/unit_001a6a10.cpp

void YS__VOICE__request(u8* p, s32 a1, s32 a2, s32 a3);  // 0x001b0210: definition moved into src/anon/unit_001ada38.cpp

// 001b2488: moved to src/anon/unit_001b1d20.cpp

// 001bb9b0: moved to src/yasui/libys/mission.cpp

// 001c6ee8: moved to src/anon/unit_001c6e58.cpp (linked unit)

// 0x1c8750: moved to src/yasui/libys/summon.cpp

void YS__ACTION_CARPETBLOW__jump(void* a0, void* a1, Q128* a2);  // 0x001c9080: definition moved into src/anon/unit_001c8e80.cpp

void func_001ca718(void** p);  // 0x001ca718: definition moved into src/anon/unit_001ca638.cpp

void YS__COMBOCOUNTER__dtor_delete(void** p);  // 0x001d2070: definition moved into src/anon/unit_001d14e0.cpp

void func_001dcfb0(void);  // 0x001dcfb0: definition moved into src/anon/unit_001dbfd8.cpp

typedef void (*VFnP)(void*, void*);
void func_001e0158(void* a);  // 0x001e0158: definition moved into src/anon/unit_001deb58.cpp

void func_001e27c0(u8* p);  // 0x001e27c0: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__set_bin_effect_delete(u8* p);  // 0x0022dd40: definition moved into src/anon/unit_0022d358.cpp

u32* func_00232e60(void);  // 0x00232e60: definition moved into src/anon/unit_00231500.cpp

void YI__MCARD__Control(void);  // 0x00236148: definition moved into src/anon/unit_00234f60.cpp

void SEQUENCE_D0(void* self);  // 0x00239898: definition moved into src/anon/unit_002384f8.cpp


void func_002835d8(void);  // 0x002835d8: definition moved into src/anon/unit_00282c68.cpp

void func_00287b30(void);  // 0x00287b30: definition moved into src/anon/unit_00286d28.cpp

u8 Tz__SaveFile__dtor(void** p);  // 0x0028b7f8: definition moved into src/anon/unit_00288b00.cpp


void func_002bd538(void);  // 0x002bd538: definition moved into src/anon/unit_002bc978.cpp

Q128* copy_vec4_result(Q128* out, void* a, void* b);  // 0x002cb7c8: definition moved into src/taito/path.cpp

void* func_002cd910_f(void* r, u32 a1, f32 f);  // 0x002cd910: definition moved into src/taito/path.cpp

void func_002de810(void** p);  // 0x002de810: definition moved into src/anon/unit_002de3c8.cpp

void Ts__trap_target_dist(u32* p);  // 0x002e7ff8: definition moved into src/anon/unit_002e7b10.cpp

u32 YS__LANDING__GetSqd(void);  // 0x002f1898: definition moved into src/anon/unit_002f17e0.cpp


// fdlibm isnan(): 1 if x is NaN
union DblBits { double d; u64 u; };
s32 isnan(double d);  // 0x00304db0: definition moved into src/newlib/libc/s_isnan.c

u8 func_0031c8e8(void** p);  // 0x0031c8e8: definition moved into src/anon/unit_0031b9e0.cpp

void YS__VOICE_IOP__dtor_delete(void** p);  // 0x00320050: definition moved into src/anon/unit_0031f2f8.cpp

void func_00325678(void** p);  // 0x00325678: definition moved into src/anon/unit_00324808.cpp

}
