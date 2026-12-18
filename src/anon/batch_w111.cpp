/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 11 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Functions: Is984Two, Is9bcTwo, Isa64Two, VScale, DistSq14.
 */
#include "../common/types.h"
extern "C" {
struct EhFde { u32 length; s32 CIE_delta; u32 pc_begin[1]; };
struct EhFdeVec { void* orig; u32 count; EhFde* array[1]; };
struct EhAccu { EhFdeVec* linear; };
struct EhObj { u32 pc_begin; u32 tbase; u32 dbase; u32 u; union { struct { unsigned long sorted:1; unsigned long from_array:1; unsigned long mixed_encoding:1; unsigned long encoding:8; unsigned long count:21; } b; u32 i; } s; EhObj* next; };
u32 base_from_object(u8, EhObj*);  // classify_subtype
s32 get_cie_encoding(u8*);
u8* fde_read_encoded_value_with_base(u8, u32, u32*, u32*);
u32 fde_size_of_encoded_value(u8);  // classify_arg_masked3
// add_fdes: insert every live FDE of an object into the accumulator.
void add_fdes(EhObj* ob, EhAccu* accu, EhFde* this_fde);  // 0x00101050: definition moved into src/libgcc/unwind-dw2-fde.c
struct EhObj2 { u32 pc_begin; u32 tbase; u32 dbase; u32 u; union { struct { unsigned long sorted:1; unsigned long from_array:1; unsigned long mixed_encoding:1; unsigned long encoding:8; unsigned long count:21; } b; u32 i; } s; EhObj* next; };
struct EhBases { u32 tbase; u32 dbase; u32 func; };
EhFde* search_object(EhObj*, void*);
s32 DIntr(void);
void EIntr(void);  // ee_intr_get_enable
extern s32 D_0037aa2c;
extern EhObj* D_0037aa30;
extern EhObj* D_0037aa34;
// _Unwind_Find_FDE: find the FDE covering pc, classifying unseen objects on the way.
EhFde* _Unwind_Find_FDE(void* pc, EhBases* bases);  // 0x00101698: definition moved into src/libgcc/unwind-dw2-fde.c


void MENU__SetPauseExitCallBack(s32);  // set_hook_ptr
void func_0014c9d8(s32);
void func_0014df88(void);
void func_0014e0d8(void);
void set_global_byte1(void);  // set_global_byte1
s32 func_001050c8(void);
s32 gumibattle_get_allocator(void);
s32 gumimenu_get_allocator(void);
s32 TITLE__GetAllocator(void);
void save_stack_open(s32);
void MENU__ClearMapJump(void);  // clear_hook_ptr
void menu_clear_ba38(void);
void PROC__start(void*);
void pad_lock_all(void);
void TASK__kill(void*);
extern s32 menu_game_mode;
extern s32 D_0032b984;
extern s32 D_0032b9bc;
extern s32 D_0032ba64;
extern s32 menu_current_id;
struct St32 { u8 pad[28]; s32 f28; };
extern St32 field_mode;
extern St32 gumi_battle_mode;
extern u8 menu_mode[];
#define IsMode156(m) ((m) == 1 || (m) == 5 || (m) == 6)
static inline bool Is984Two() { return D_0032b984 == 2; }
static inline bool Is9bcTwo() { return D_0032b9bc == 2; }
static inline bool Isa64Two() { return D_0032ba64 == 2; }
// Mode-dependent setup step, then common tail work.
// 001037f8: moved to src/common/unit_001031b0.cpp
}

typedef unsigned int u128 __attribute__((mode(TI)));
struct Mtx11 { u128 q[4]; };
struct VObj11 { void** vt; };
#define MCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t" \
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" \
                         : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
static inline void VScale(void* v, f32 k) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(v), "f"(k) : "$8", "memory");
}
extern "C" {
extern Mtx11 D_00347af0;
extern Mtx11 kn_model_work_matrix;
void func_0011d440(void);
void fmatrix_set_identity(Mtx11*);
typedef void (*Fn11a)(VObj11*, u8*, Mtx11*, u32, u32, f32);
typedef void (*Fn11b)(VObj11*, u8*);
// Sets the object's work matrix (and negates its two direction vectors), publishes it, then runs the setup hook.
#define WORK_MTX(o) ((Mtx11*)((o) + 128))
void kn__ModelObj__calcWithMatrix(u8* o, Mtx11* m, VObj11* src, u32 a3, u32 a4, Mtx11* m2, f32 f);  // 0x0011c4e8: definition moved into src/anon/unit_0011c128.cpp
}

#define QCOPY12(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define MCOPY12(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t" \
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" \
                         : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct V12 { f32 x, y, z, w;
    V12& operator=(const V12& o) { if (this != &o) QCOPY12(this, &o); return *this; }
} __attribute__((aligned(16)));
struct M12 { V12 r[4];
    M12& operator=(const M12& o) { if (this != &o) MCOPY12(this, &o); return *this; }
};
struct Heap12 { void** vt; };
typedef void* (*AllocFn12)(Heap12*, s32, void*);
struct Src12Info { u8 pad[4]; s32 kind; };
struct Src12Sub { void** vt; Src12Info* info; };
struct Src12Tbl { u8 pad[8]; s32 n; u8 pad2[4]; u8 data[1]; };
struct Src12 {
    u8 pad[12]; u32 flags; u8 pad2[4]; Src12Sub* shape; Src12Sub* sub; V12* pos; V12* scl; u8 pad3[4]; union { M12* mtx; f32 fx; };
};
struct Dst12 { V12* pos; union { M12* mtx; f32 fx; }; u8 pad[4]; union { s32 f12; Src12Sub* f12p; }; void* tbl; Src12Sub* shape; u8 b24; u8 b25; };
// Builds a runtime pose copy (positions, scales, matrices, optional link table) from a source shape.
extern "C" {
void skeleton_matrices_invalidate(Dst12*);
void* motion_find_entry_by_id(Src12Sub*, s32);
void memcpy(void*, void*, s32);
Dst12* kn__Motion__duplicateMotionContext(Src12* o, Heap12* heap) asm("_Z34kn__Motion__duplicateMotionContextPv");
typedef s32 (*CountFn12)(Src12Sub*);
typedef s32 (*SubFn12)(Src12Sub*, Src12*, Heap12*);
Dst12* kn__Motion__duplicateMotionContext(Src12* o, Heap12* heap);  // 0x00127a88: definition moved into src/anon/unit_00127a88.cpp
}

struct Node14 { s16 child[8]; u8 box[24]; s16 first; s16 end; u8 pad[4]; };
struct Item14 { u8 on; u8 pad[3]; u8 box[24]; };
struct Tree14 { u8 pad[4]; Node14* nodes; Item14* items; u8 pad2[484]; u8 view[1]; };
extern "C" {
s32 aabbox_transform_vertices(void*, void*);
void dk__OctDrawFile__collectVisibleNodes(Tree14*, s32, void*);
s32 dk__OctDrawFile__occlusionCulling(Tree14*, void*);
void array_push_short(Tree14*, void*, s16);
void dk__OctDrawFile__classifyEntry(Tree14*, void*, s16);
void dk__OctDrawFile__drawObject(Tree14*, Node14*);
// Recursively visits a node tree against a view volume, handling items of partly visible nodes.
void dk__OctDrawFile__drawTree(Tree14* t, s32 idx, void* arg);  // 0x00146498: definition moved into src/anon/unit_00145600.cpp
}

// Local whose (empty) destructor keeps the final call from becoming a tail call.
struct NoTail14 { ~NoTail14() {} };
struct SObj14 { void** vt; u8 pad[268]; };
extern "C" {
extern SObj14 dk_fade_all;
extern SObj14 dk_fade_3d;
extern SObj14 dk_fade_wide_bar_top_1;
extern SObj14 dk_fade_wide_bar_bottom_1;
extern SObj14 dk_fade_wide_bar_top_2;
extern SObj14 dk_fade_wide_bar_bottom_2;
extern SObj14 dk_fade_wide_mask_before;
extern void* dk_rect_base_vtable[];
void dk__Fade__Fade(SObj14*);
void set_vtbl_3486a8(SObj14*);  // set_vtbl_3486a8
void dk__Fade__static_init_and_destroy(int init, int prio) asm("_Z33dk__Fade__static_init_and_destroyii");
}
// Static construction / destruction of this unit's seven global objects.
// 0014aed0: static initialiser, now made by gcc in src/harata/libdk/fade.cpp

extern "C" {
extern u8 D_00349e20;
extern u32 D_00349e1c;
extern u32 D_00349e08;
extern f32 dk_vsync_func_frame_time;
extern f32 dk_vsync_game_speed;
extern f32 dk_vsync_frame_time;
extern f32 dk_vsync_inv_func_frame_time;
void worker_signal_all(void);
void dk__Vsync__update_frame_time(void) asm("_Z28dk__Vsync__update_frame_timev");
}
// Per-frame timing step: catch up on missed ticks, then derive the clamped frame delta and its rate.
void dk__Vsync__update_frame_time(void);  // 0x0014d060: definition moved into src/anon/unit_0014c7f0.cpp

struct Vq14 {
    f32 x, y, z, w;
    Vq14& operator=(const Vq14& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Sph14 { Vq14 c; f32 r; };
struct Pts14 { Vq14* v[4]; s32 n; };
static inline f32 DistSq14(const void* a, const void* b) {
    f32 d;
    asm volatile("lqc2 $vf6, 0(%1)\n\tlqc2 $vf4, 0(%2)\n\tvsub.xyzw $vf5, $vf6, $vf4\n\tvmove.xyzw $vf4, $vf5\n\t"
                 "vmul.xyz $vf5, $vf4, $vf5\n\tvaddy.x $vf5, $vf5, $vf5y\n\tvaddz.x $vf5, $vf5, $vf5z\n\tqmfc2 $2, $vf5\n\tmtc1 $2, %0"
                 : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}
extern "C" {
void* kn__getCamera(s32);  // buffer_get_by_index
void kn__Camera__getPosition(void*, Vq14*);  // vec_copy_at80_if_diff
Vq14* dk__Octree__getPlane(u16);
Pts14* dk__Octree__getPolygon(u16);
s32 sphere_plane_distance(Sph14*, Vq14*, f32*);
s32 sphere_polygon_contact_point(Sph14*, Pts14*, Vq14*, f32*, Vq14*);
s32 sphere_polygon_collide(Sph14*, Pts14*, Vq14*);
s32 sphere_find_nearest_point(Sph14*, Pts14*, Vq14*);
// Picks the point of object `id` nearest the camera (within 5000 units); *direct tells whether it was a direct hit.
s32 dk__POLYGONSE__calc(s32 id, Vq14* out, u8* direct);  // 0x0014ee28: definition moved into src/anon/unit_0014ecb8.cpp
}

struct Motor17 { void** vt; };
struct Info17 { u8 pad[4]; f32 f4; };
struct Obj17 {
    u8 pad[12]; Motor17* motor; u8 pad2[192]; f32 t; f32 end; u8 pad3[48]; union { u32 flags; struct { u32 b0:17; u32 b17:1; u32 b18:1; u32 rest:13; } fb; };
    u8 pad4[1148]; u32 mode; u8 pad5[1060]; f32 f2480;
};
typedef void (*MotorFn17)(Motor17*, Obj17*, f32);
extern "C" {
extern Info17* ys_pref_player;
s32 YS__ACTION_JUMP__CanHold(void*, Obj17*);
s32 YS__ACTION_HANG__Check(Obj17*);
s32 YS__ACTION_JUMP__is_change_fall_motion(void*, Obj17*);  // can_run_when_268_bit0
void YS__ACTION_JUMP__change_fall_motion(void*, Obj17*);  // handle_field256_eq4
// 0017c690: moved to src/anon/unit_0017c400.cpp
}

struct E18a { u8 b[276]; };
struct E18b { u8 b[56]; };
struct E18c { u8 b[4]; };
struct E18d { u8 on; u8 pad[3]; s32 v; };
struct Obj18 {
    E18a a[13]; u8 pad0[0]; E18b b[10]; u8 pad1[0];
    u8 c4148, c4149, c4150, c4151, c4152, c4153, c4154; u8 pad2[9];
    E18c c[19]; u8 pad3[320]; s32 w4560[8]; s32 w4592; u8 pad4[20]; s16 h4616[4]; u8 pad5[4];
    s32 w4628[8]; s32 w4660[8]; s32 w4692; u8 pad6[1600]; s32 w6296[10]; u8 pad7[4];
    E18d d[64]; u8 sub6852[26]; u8 sub6878[28]; s16 h6906;
};
extern "C" {
void YS__PARTRAM__PARTRAM(E18a*);
void YS__FORMRAM__FORMRAM(E18b*);
void YS__MEMBER__MEMBER(E18c*);  // obj_set_header_bytes
void zero_4_words(void*);
void YS__BATTLE_REPORT__BATTLE_REPORT(void*);
// Initialises the owner object: constructs its element arrays and clears the tables.
void YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(Obj18* o);  // 0x00188e08: definition moved into src/anon/unit_00188848.cpp
}

struct Data1c { u16 h0; u16 kind; u8 pad[2]; s8 slot; u8 b7; };
struct Src1c { u8 pad[2]; u16 id; u8 b4; u8 pad2[7]; u8 body[1]; };
struct Ent1c { u16 flags; u8 pad[3]; u8 state; u8 pad2[6]; };
struct Slot1c { u8 pad[8]; s32 busy; };
struct Owner1c { u8 pad[2528]; void* res; };
struct Mgr1c { u8 pad[4]; Owner1c* owner; s32 n; Ent1c ent[1]; };
extern "C" {
Data1c* YS__COMMAND_ELEM__Get(u32);
void YS__OBJ__is_exist(void*);
Src1c* func_001bd570(Owner1c*, s32);
void YS__COMMAND_SLOT__set(Ent1c*, Data1c*, void*, void*, u32);
s32 ys_command_list_any_low(Slot1c*);
// Appends an entry for `id` (redirected through a linked source when present) and sets its initial state.
Ent1c* YS__COMMAND_MENU__add(Mgr1c* o, u32 id, void* body, u32 b);  // 0x001bc780: definition moved into src/anon/unit_001bc568.cpp
}

struct Pad24 { u8 pad[8]; u64 trig; };
struct Info24 { u8 kind; u8 pad[3]; s32 count; };
struct Sel24 { u8 pad[14664]; s8 cur; };
struct Sub24 { u8 pad[8]; s8 cur; };
extern "C" {
extern void* heco_top_sel;
extern u8* heco_sel_info;
extern u8 heco_menu_flag_table0[];
extern u8 heco_menu_flag_table1[];
extern u8 D_00371cb8[];
extern u8 D_00371cc0[];
Pad24* func_00167f18(s32);
s32 func_002891e8(void*);
s32 heco_entry_is_complete(s32);
s32 heco_nth_enabled_index(s32);
s32 func_00246840(void);
Info24* func_001d56c8(u32);
// Steps the current selection up/down (wrapping on a fresh press); returns whether it changed.
bool Tz__HECO__MoveMaker(u8 down);  // 0x00247870: definition moved into src/anon/unit_00242478.cpp
}

extern "C" {
extern void* cana_top_sel;
extern void* cana_sel;
s32 func_00287cd0(void);
s32 select_update_input(void*);
s32 cana_main_parts_exist(void);
s32 func_00289310(void*);
void menu_pad_mask_add(s32);
void cana_leave_main_parts(void);
void func_0028af18(void*, s32);
void func_00287bd0(s32, s32);
s32 func_0028ae28(void*, s32);
void func_0028ab20(void*);
void func_00287c90(s32);
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32);
void func_0028aa40(void*);
void cana_main_lay_fade_out(void);
s32 func_002891e8(void*);
s32 cana_sel_to_item_index(s32);
void func_00287b08(s32);
void cana_set_item_lay_seq(void);
void func_00287da0(void);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords
// Menu update: handles the confirm/close states and dispatches the chosen entry.
void Tz__CANA__ControlSel(void);  // 0x00251780: definition moved into src/anon/unit_00250fb8.cpp
}

extern "C" {
extern void* camp_menu_confirm_sel;
extern u8 D_0035f0f0;
s32 select_update_input(void*);
s32 func_00287cd0(void);
s32 func_002938e0(void);
s32 func_002938f0(void);
void Tz__CmParty__SetupPartyObj(void);
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
void cmparty_update_help_mess(void);
void func_00287c90(s32);
s32 func_002892f8(void*);
s32 func_00289310(void*);
s32 Tz__MenuBase__PadSE(s32, s32, s32, void (*)(void), s32);
s32 func_00242848(s32);
void cmparty_swap_members(void);
void func_00287da0(void);
s32 func_00287dc0(void);
void Tz__MenuObj__DestroyObj(s32);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords
void func_0026d960(void);
// Menu update for this list: close handling, cursor feedback and entry dispatch.
void Tz__CmParty__Ctrl2ndSel(void);  // 0x0026c818: definition moved into src/anon/unit_0026c450.cpp
}

struct Pt27 { s16 x; s16 pad; s16 y; };
struct Heap27 { void** vt; };
typedef void* (*AllocFn27)(Heap27*, s32, void*);
struct Sys27 { u8 pad[20]; Heap27* heap; };
struct Item27 { void* vt; u8 pad[8]; s32 f12; u8 pad2[8]; u8 sub[384]; };
extern "C" {
extern u8 dk_obj2d_vtable[];
extern u8 tz_layout_vtable[];
extern u8 dk_sprite_vtable[];
extern union { u8* p; s16 h; } jiminy_layout;
extern Item27* jiminy_parent;
extern void* jiminy_item_image;
extern void* jiminy_item_seq;
extern u8 D_00373d78[];
extern u8 D_00373d80[];
extern Sys27* dk_obj2d_heap;
Pt27* global_ptr_by_flag2(void);  // global_ptr_by_flag2
void* menu_alloc_caller(s32);
void func_0031a838(void*);
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*);  // obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(void*);  // obj_ctor_36eae8
void Tz__MenuUtil__CreateLay(void*, s32, s32, s32, s32, s32, s32, s32, s32);
void Tz__Layout__SetImageCache(void*);
void Tz__SelHist__Init(void*, void*, void*, void*, void*);
void jiminy_clear_tables(void);
void func_00239700(void*);
void Tz__Jiminy__SetParentSeqNum(s32, s32);
void jiminy_create_main_frame_cursor(void);
s32 func_00287bc0(void);
void Tz__JmWorldSel__Setup(void);
void Tz__JmReport__SetupRoxas(void);
void Tz__JmReport__Setup(void);
void func_00276588(s32);
void func_0028fb28(s32, s32);
void Tz__JmMiniGame__Setup(void);
// Creates this screen's main object and item, then enters the mode-specific setup.
void Tz__Jiminy__Setup(void);  // 0x00274fa8: definition moved into src/anon/unit_002748a0.cpp
}

extern "C" {
u64 __subdf3(u64, u64);
s32 dpcmp(u64, u64);  // double_compare
char* _dtoa_r(void*, u64, s32, s32, s32*, s32*, char**);
// cvt (newlib vfprintf): convert a double to digits for %e/%f/%g.
char* cvt(void* data, u64 value, s32 ndigits, s32 flags, char* sign, s32* decpt, s32 ch, s32* length);  // 0x003012d8: definition moved into src/newlib/libc/vfprintf.c
}
