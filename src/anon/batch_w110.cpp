#include "../common/types.h"
extern "C" {
void draw_reset_bound_texture(void);  // set_global_3756_return
void to_109450_zero(void);  // to_109450_zero
void kn__Vif1__setDoubleBuffer(u32);
void kn__VU1DrawContext__setVU1DrawDefaultEnv(void*);
void kn__VU1DrawContext__setFogcol(void*, u64);
void kn__VU1DrawContext__flush(void*);
void vu1draw_draw_model_list(void*);
void vu1draw_draw_image_list(void*);
void register_static_buffer(void);
u64 kn__VU1DrawContext__getTest(void*);  // get_field16_64
void kn__VU1DrawContext__setPacketForce(void*, u32, u64, u64, u64, u64, u64, u64);
void vu1draw_run_list_callbacks(void*);
void vu1draw_flush_shadow_queue(void);
void kn__VU1DrawContext__setSystemDefaultEnv(void*);
void draw_buffers_reset(void);
}
extern void* D_0033cc78[5];
extern u8 D_00340ed0[3];
extern s32 D_00340ed4;
extern u8 D_00340ed8[];
// Runs the scene passes over the four draw lists (pass id in D_00340ed4).
void ctarget0_0010a618(void);  // 0010a618: moved to src/anon/unit_00109c30.cpp

extern "C" {
void Tz__MenuObj__SetAdjustPos(void*, s32, s32, s32);  // store_2halfwords_2928
void func_0014b610(u8*, u64);
void func_0014b608(u8*, u64);
void func_0014b5e0(u8*, u32);
void func_0014b220(u8*, s32, s32, s32, s32);
void func_0014b208(u8*, s32, s32);
void func_0014b630(u8*, u32);
void func_0014b618(u8*, u32);
void rectbase_set_uv_point(u8*, s32, s32);
void func_0014b628(u8*, u64);
}
extern u64 D_00371510;
extern u64 D_00371518;
struct Slot { u8 pad0[48]; u32 f30; u8 pad1[60]; u32 f70; u32 f74; u8 pad2[196]; u8 f13c; u8 pad3[3]; };
struct Work {
    u8 pad0[1632];
    Slot slot[4];
    u8 pad1[2912 - 1632 - 1280];
    u8 kind[4];
    u8 index[4];
    u32 f2920;
    s32 count;
    u8 pad2[16];
    u8 gs0[784];
    u8 gs1[784];
    u8 gs2[784];
    u8 pad3[5296 - 5296];
    u32 a[4];
    u32 b[4];
    u32 c[4];
    u8 flag[3];
};
extern "C" {
// Resets the four slots and sets up the three GS draw contexts.
void Tz__MenuObj__Init(Work* w);  // 0x0023d5b8: definition moved into src/anon/unit_0023d260.cpp
}

extern "C" {
void func_0031a838(u8*);
void func_00239700(u8*);
extern u8 dk_obj2d_vtable[];
extern u8 dk_sprite_vtable[];
extern u8 dk_sprite_message_vtable[];
}
static inline void CtorC(u8* q) {
    *(u32*)q = (u32)dk_obj2d_vtable;
    func_0031a838(q + 12);
    *(u32*)q = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
    *(u32*)(q + 408) = 0;
    *(u32*)q = (u32)dk_sprite_message_vtable;
}
static inline void CtorB(u8* q) {
    *(u32*)(q + 12) = 0;
    *(u32*)q = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
}
static inline void CtorArr(u8* q) { for (s32 i = 4; i != -1; i--, q += 436) CtorC(q); }
static inline void CtorC2(u8* q) {
    *(u32*)q = (u32)dk_obj2d_vtable;
    func_0031a838(q + 12);
    *(u32*)q = (u32)dk_sprite_vtable;
    func_00239700(q + 24);
    *(u32*)q = (u32)dk_sprite_message_vtable;
    *(u32*)(q + 408) = 0;
}
extern "C" {
// Constructs the member objects (vtable chain A -> B -> C) of a 6.5 KB container.
void func_00323fd8(u8* p);  // 0x00323fd8: definition moved into src/anon/unit_00323978.cpp
}

typedef unsigned int u128 __attribute__((mode(TI)));
struct Arg4 { u32 v; };
struct Obj6 { u8 pad[16]; void* f16; void* f20; void* f24; };
extern "C" {
extern u32 D_00352be4, D_00352be8, D_00352bec, D_00352bf0, D_00352bf4, D_00352bf8, D_00352bfc;
union C64 { u64 v; struct { u64 lo : 32; u64 hi : 32; } b; };
extern C64 D_00352c00;
extern u64 D_00352c08, D_00352c10, D_00352c18, D_00352c20, D_00352c28, D_00352c30;
extern u32 D_00352c40, D_00352c44;
extern u8 D_00352c48[], D_00353e48[], D_00354248[];
extern Obj6 D_01d9e6b8;
extern Obj6* ppp_data_header;
extern u32 ppp_stop, D_01d9eaa0;
extern u8 D_01d9ea40[];
union QU { u128 q; f32 f[4]; };
extern QU D_01d9ea80;
struct NoTail { ~NoTail() {} };
void ppp_init_dma_subsystems(u32, u32, u32, u32);
void pppCreateHeap(Obj6*, u32, u32);
void sceVu0UnitMatrix(void*);  // vu_store_w_splat
void ppp_set_packet_buffer(u32, u32);
void ppp_timer0_start(void);
// Stores the draw parameters into the global state block, then resets and starts the pass.
void pppInitPartRender(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, Arg4 s0, u32 s1, u32 s2, u64 c,
                      u64 d0, u64 d1, u64 d2, u64 d3, u64 d4, u64 d5);  // 0x001e6d38: definition moved into src/anon/unit_001e0cb8.cpp
}
struct Bigint { Bigint* next; s32 k, maxwds, sign, wds; u32 x[1]; };
#define Storeinc(a, b, c) (((u16*)a)[1] = (u16)b, ((u16*)a)[0] = (u16)c, a++)
extern "C" {
Bigint* _Balloc(void* ptr, s32 k);
// newlib mprec.c multiply(): c = a * b
Bigint* __multiply(void* ptr, Bigint* a, Bigint* b);  // 0x00303ff8: definition moved into src/newlib/libc/mprec.c
}
// libgcc unwind-dw2.c (gcc 3.2): extract_cie_info
struct DwCie { u32 length; s32 CIE_id; u8 version; u8 augmentation[1]; };
struct UwFrameState {
    u8 regs[2864];
    u32 pc;
    void* personality;
    s64 data_align;
    u64 code_align;
    u8 retaddr_column;
    u8 fde_encoding;
    u8 lsda_encoding;
    u8 saw_z;
    void* eh_ptr;
};
union Unaligned { void* p; } __attribute__((packed));
extern "C" {
u32 strlen(const u8*);  // strlen
const u8* read_uleb128(const u8*, u64*);  // varint64_decode
const u8* read_sleb128(const u8*, s64*);
u32 base_of_encoded_value(u8, void*);  // classify_subtype_c
const u8* read_encoded_value_with_base(u8, u32, const u8*, u32*);
static inline const u8* read_encoded_value(void* context, u8 encoding, const u8* p, u32* val) {
    return read_encoded_value_with_base(encoding, base_of_encoded_value(encoding, context), p, val);
}
const u8* extract_cie_info(DwCie* cie, void* context, UwFrameState* fs);  // 0x00317140: definition moved into src/libgcc/unwind-dw2.c
}

struct ListCur {
    s16 def_cur;
    u16 pad2;
    s16 rows;
    u8 pad6[12];
    s16 def_top;
    u16 pad20;
    s16 count;
    u8 pad24[12];
    u8 wrap;
};
extern "C" {
s32 test_bit_field32(ListCur*, s32);  // test_bit_field32
// Moves the cursor up one entry (scrolling / wrapping), skipping entries the check accepts.
s32 select_cursor_prev_enabled(ListCur* o, s16* cur, s16* top);  // 0x00289d28: definition moved into src/anon/unit_00288b00.cpp
}

struct JmSrc { u8 pad[18]; u16 f18; u16 f20; };
extern "C" {
extern u32 D_004f63a0;
extern u8 D_0032f054;
extern s32 D_00350cd0;
u32 func_001d1438(u32);
u32 func_0017df70(s32);
u32 func_00198040(s32);
u32 func_0016eb18(u32, s32);
JmSrc* get_data_1c7cc10(void);  // get_data_1c7cc10
u32 YS__FRIEND__GetMenuEntryId(s32);
void* registry96_bsearch(u32);
void* GetCharaData_0016e920(u32 id) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
// Maps special chara ids (story-dependent) to their data entry.
void* GetCharaData_0016e920(u32 id);  // 0x0016e920: definition moved into src/anon/unit_0016e8f8.cpp
}

struct JmEnt { u32 id; u8 type; u8 pad[82]; s8 f87; };
extern "C" {
extern u32 D_004f63a0;
extern u32 D_004f63a8;
extern u32 D_004f63ac;
extern u8 D_0032f054;
u32 func_001d1438(u32);
s32 YS__OBJENTRY__IsActor(u32);  // check_flag_4000_type
s32 YS__OBJENTRY__AllocFriendPriority(u32);  // in_id_special_range
u32 YS__OBJENTRY__ReadRequestSub(u32, u32, u32, s32);
u32 func_0016ef28(u8);
}
// Requests chara data for id (special ids map to story-dependent entries); returns the request result.
u32 YS__OBJENTRY__ReadRequest(u32 id, u32 kind, u32 mode, u32);  // 0x0016ed50: definition moved into src/anon/unit_0016e8f8.cpp

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV {
    f32 x, y, z, w;
    QV() {}
    QV(const QV& o) { QCOPY(this, &o); }
    QV& operator=(const QV& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QV ScaleQ(const QV& a, f32 k) {
    QV r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline void ScaleQIn(QV* a, f32 k) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(a), "f"(k) : "$8", "memory");
}
struct CamP { f32 f0, f4, f8, f12, f16, f20, f24; };
struct CamIn { u8 pad[12]; f32 f12; };
extern "C" {
extern void* ti_mini_game_current;
extern f32 dk_vsync_func_frame_time;
s32 Ti__MGOarashiPlayer__is_attack_move_bit0(void*);
CamP* func_002d1878(void*);
QV Ti__MGOarashiPlayer__get_attack_dir(void*);
QV Ti__MGOarashi__obj_calc_inertia(void*, void*, f32, f32);
// Camera target: clamps the follow distance, refreshes the target vector and returns it scaled.
QV Ti__ACTION_PO_OARASHI__calc_movement(CamIn* in, u8* o);  // 0x002d6b30: definition moved into src/anon/unit_002d62d0.cpp
}

struct Ent8 { u8 f0, f1, f2, f3; u16 f4, f6; };
struct EntTbl { Ent8 list[512]; Ent8 sub[15]; s32 count; s32 active; };
struct ItemRec { u8 f0, f1; u16 id; u8 pad4; u8 f5; };
struct ItemDef { u8 f0, f1, type; };
extern "C" {
union TblPtr { EntTbl* p; u32 w; u16 h; u8 b; };
extern TblPtr jm_treasure_work;
u32 func_00276c18(void);
void memset(void*, s32, s32);
ItemRec* YS__TREASURE__TABLE__Each(ItemRec*);
ItemDef* YS__ITEM_TABLE__Get(u16);  // table24_find_by_id
s32 func_002a43b0(ItemRec*);
u8 Tz__Jiminy__AreaWorld2JmWorld(u8);
void Tz__JmTreasure__SortList(void);
s32 Tz__JmNewInfo__isNaviNew(s32);
s32 Tz__JmNewInfo__isNaviHist(s32);
// Rebuilds the item list table (entries of type 22) and refreshes the 15 slot flags.
void Tz__JmTreasure__GetNaviList(void);  // 0x002a2c40: definition moved into src/anon/unit_002a1d38.cpp
}

struct ReqObj { u32 f0; u32 f4; u32 f8; u32 f12; };
struct SysA { u32 f0; u32 f4; };
struct Tbl16 { u8 pad[16]; u16 v[1]; };
extern "C" {
extern u8 D_0035f4f8;
extern void* chg_member_member;
void* func_001a8bd0(s32);
void func_00170320(s32);
s32 get_bits5_at(void*, s32);  // get_bits5_at
void YS__MEMBER__swap(void*, s32, s32);  // swap_bytes
s32 func_00253598(void);
SysA* func_00103eb0(void);
ReqObj* TASK_MANAGER__create_thread(u32, s32, s32, void*, s32);
u32 func_001a8c10(void*, s32);
u32 func_0017e668(u32);
void func_00293b08(void);
// Starts the party-change request once (flag D_0035f4f8) when the slot setup differs.
u8 Tz__ChgMember__ChkChangeMember(void);  // 0x00293948: definition moved into src/anon/unit_00292e60.cpp
}

struct IdList { u8 pad[5]; s8 count; u8 pad6[2]; s16 ids[1]; };
extern "C" {
extern IdList* jm_dic_work;
u8* func_00294000(s32);
s32 func_00276638(s32);
s32 func_00276620(s32);
s32 test_bit_global_array(u8*);  // test_bit_global_array
void func_002765e8(s32, s32, s32);
void Tz__JmDic__UpdateNewMark(void);
// Moves the list cursor to the next/previous usable entry (wrapping) and scrolls the 10-row window.
void Tz__JmDic__MovePage(s32 dir);  // 0x0029cb28: definition moved into src/anon/unit_0029ba88.cpp
// Moves the list cursor to the next/previous usable entry (wrapping) and scrolls the 10-row window.
}

extern "C" {
extern u32 D_0035ef64, D_0035ef68, D_0035ef6c, camp_menu_lay;
u8* func_00257770(void);
s32 func_00139d78(u8*);
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32);
void func_0028d980(u8*, s32, u32, u32, u32, s32, s32, s32, s32);
s32 func_0023aa98(u8*);
s32 func_0023aa78(u8*);
void func_00138c10(u8*, u32);
void func_00138c68(u8*, s32, s32);
void func_0028dcc0(u8*, u8*);
void func_00139688(u8*);
void func_00139620(u8*);
s32 func_00257140(s32);
void func_001395f8(u8*);
// Builds the 20 grid cells (2 columns) of the window and their labels.
void Tz__CmItem__CreateEquipList(void);  // 0x00261b30: definition moved into src/anon/unit_0025f6b8.cpp
}

extern "C" {
extern s8 D_0035ed44;
extern u8* D_0035ed34;
extern void* heco_top_sel;
extern u32 D_0035ed28;
extern s32 D_0035f3d4;
s32 func_0028afa8(void*);
u8* func_002891b8(void*, s32);
s32 heco_nth_enabled_index(s32);
void func_0028dcc0(u8*, u8*);
void func_00139648(u8*);
s32 func_0023aa18(u8*);
s32 func_0023aa38(u8*);
void func_00138c68(u8*, s32, s32);
void heco_mark_current_seen(void);
}
extern "C" {
// Re-creates the enabled entry widgets of the list (bit per entry in D_0035ed44).
void Tz__HECO__CreateNewMark(void);  // 0x00247a20: definition moved into src/anon/unit_00242478.cpp
}

struct V4r { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4r { V4r r[4]; };
struct Model {
    u8 pad0[48];
    V4r rows[4];
    u8 pad112[12];
    f32 scale;
    f32 off[3];
    u8 pad140[3];
    u8 noOffset;
    u8 pad144[20];
    f32 size;
};
struct DrawSrc { Model* model; u32 tex; u8 data[1]; };
struct DrawArg { DrawSrc* src; u32 color; void* mtx; f32 len; u16 div; u16 h; f32* scl; };
struct DrawReq {
    u32 tex;
    u32 data;
    u8 pad8[10];
    u16 id;
    union { u32 color; u8 c[4]; };
    u32 f24;
    u16 f28;
    u16 f30;
    M4r* mtx;
    u8 pad36[8];
    u32 f44;
    u8 pad48[16];
};
extern "C" {
extern Model ke_lns_default_head;
struct CamBlk { u8 pad[48]; f32 pos[3]; };
extern CamBlk ppp_view_matrix;
void sceVu0CopyVector(V4r*, V4r*);  // memcpy16
void sceVu0ScaleVector(V4r*, V4r*, f32);  // vec_scale_by_f12
void sceVu0MulMatrix(M4r*, void*, M4r*);
void ke_shp_anim_step(DrawReq*);
void func_0021f060(DrawReq*);
// Builds a billboard matrix from the model rows (scaled by size/length) and queues the draw request.
void KeLnsCrn_Draw(DrawArg* a, u32 id);  // 0x0021fbd8: definition moved into src/anon/unit_0021e988.cpp
}

#define QCPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QP {
    f32 x, y, z, w;
    QP() {}
    QP(const QP& o) { QCPY(this, &o); }
    QP& operator=(const QP& o) {
        if (this != &o) QCPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct Sph {
    s32 type;
    f32 r0, r1;
    s32 f12;
    QP c;
    Sph(const QP& p, f32 r) : type(3), r0(r), r1(r), f12(0), c(p) {}
};
struct HitShape { u8 pad[32]; };
struct ActSub { u8 pad[20]; s32 state; };
struct Actor { u8 pad[320]; ActSub sub; u8 pad344[1072]; u32 flags; };
struct HitCtx { u8 pad[36]; s32 mode; };
extern "C" {
extern u32 D_00352bd0;
s32 YS__OBJ__is_exist(Actor*);
const QP& entry64_by_field32(HitCtx*);  // entry64_by_field32
u32 YS__OBJ__search_collision(Actor*, s32, s32);
void YS__COLLISION__set(HitShape*, Actor*, u32);
s32 state_dispatch_0_1_3(Sph*, HitShape*);  // state_dispatch_0_1_3
s32 YS__MOTION__is_in_loop(ActSub*);
void ryj_xlaser_pos_list_b_add(u32, QP*);
void sound_create_se_at_pos(u32, QP*);
void ryj__LASER__strike(HitCtx*, Actor*);
void ryj_xlaser_pos_list_a_add(u32, QP*);
// Hit check around the context position: big sphere vs downed actor (state 254-256), else small sphere.
s32 ryj__LASER__check_obj_hit(HitCtx* c, Actor* o);  // 0x001e1350: definition moved into src/anon/unit_001e0cb8.cpp
}
