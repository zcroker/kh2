/*
 * System overview: object entries and the cache buffer (loading model and motion files).
 * What it does in the game: before an object can appear, its files must be loaded: the model
 * (.mdlx), the effects (.apdx) and the motion set (.mset). This code builds those file paths,
 * requests them, tracks which are loaded, and keeps them in the cache buffer heap with its own
 * loader thread and header flush/transfer steps; allies get load priorities.
 * Main classes: YS::OBJENTRY (Load, ReadRequest, Appear, make_mdlx_path/make_apdx_path/
 * make_mset_path, is_exist_mset, AllocFriendPriority, GetCacheBuffStatus); YS::CACHE_BUFF
 * (init_heap, thread/start_thread, heap_alloc/heap_free, SetPlayerBlockSize, HEADER::flush/
 * transfer/clear, SearchByName/SearchByAddr, ReadRequestSub/ReadRequestApdx/ReadRequestPack).
 * Connections: YS::FILE (src/yasui/libys/file.cpp), YS::OBJ creation (unit_00169f98.cpp), the
 * weapon entries for party members.
 */
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "unit_0016e8f8_structs.hpp"
#include "../tozawa/menu_sound.hpp"

// 0016e8f8 (from src/anon/batch_w5.cpp)
namespace n0016e8f8 {
u32 YS__DATABUFF__Read(u32) asm("YS__DATABUFF__Read");
void registry96_add(u32) asm("registry96_add");
extern u32 ys_objentry_file_name asm("ys_objentry_file_name");
void YS__OBJENTRY__Load(void) asm("YS__OBJENTRY__Load");
void YS__OBJENTRY__Load(void) {
    registry96_add(YS__DATABUFF__Read(ys_objentry_file_name));
}
} // n0016e8f8

// 0016e920 (from src/anon/batch_w110.cpp)
namespace n0016e920 {
struct JmSrc { u8 pad[18]; u16 f18; u16 f20; };
extern u32 D_004f63a0 asm("D_004f63a0");
extern u8 save_current_form_id asm("save_current_form_id");
extern s32 D_00350cd0 asm("D_00350cd0");
u32 func_001d1438(u32) asm("func_001d1438");
u32 func_0017df70(s32) asm("func_0017df70");
u32 func_00198040(s32) asm("func_00198040");
u32 func_0016eb18(u32, s32) asm("func_0016eb18");
JmSrc* get_data_1c7cc10(void) asm("get_data_1c7cc10");
u32 YS__FRIEND__GetMenuEntryId(s32) asm("YS__FRIEND__GetMenuEntryId");
void* registry96_bsearch(u32) asm("registry96_bsearch");
// Looks up the character data for object id `id`: a few special ids are first mapped to a real id
// (party member, friend menu entry, story-dependent choices), then the id is searched in the
// registry. Returns the data pointer or 0.
void* GetCharaData_0016e920(u32 id) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
void* GetCharaData_0016e920(u32 id) {
    u32 r = id;
    switch (id & 0xfffffff) {
    case 566:
        {
            u32 t = D_004f63a0;
            if (t) { r = t; break; }
        }
    case 571:
        r = func_001d1438(save_current_form_id);
        if (!r) r = func_001d1438(0);
        break;
    case 567: r = func_0017df70(1); break;
    case 568: r = func_0017df70(2); break;
    case 572: r = func_00198040(1); break;
    case 573: r = func_0016eb18(566, 0); break;
    case 575: r = func_0016eb18(get_data_1c7cc10()->f18, 0); break;
    case 576: r = func_0016eb18(get_data_1c7cc10()->f20, 0); break;
    case 704: r = func_0016eb18(101, 0); break;
    case 793: r = YS__FRIEND__GetMenuEntryId(1); break;
    case 794: r = YS__FRIEND__GetMenuEntryId(2); break;
    case 1006: r = YS__FRIEND__GetMenuEntryId(3); break;
    case 1578: r = D_00350cd0 == 1035 ? 1036 : 1035; break;
    case 1579: r = D_00350cd0 == 1035 ? 1035 : 1036; break;
    }
    if (r == 0) return 0;
    return registry96_bsearch(r & 0xfffffff);
}
} // n0016e920

// 0016eb18 (from src/anon/batch_w10.cpp)
namespace n0016eb18 {
void* func_0016e920(void*, void*) asm("func_0016e920");
void func_0016f6a0(void*, void*) asm("func_0016f6a0");
void func_0016eb18(void* a, void* b) asm("func_0016eb18");
void func_0016eb18(void* a, void* b) {
    func_0016f6a0(func_0016e920(a, b), b);
}
} // n0016eb18

// 0016eb48 (from src/anon/batch_w1992.cpp)
namespace n0016eb48 {
YsObjEntry* func_0016e920(u32) asm("func_0016e920");
s32 YS__OBJENTRY__IsActor(u32) asm("YS__OBJENTRY__IsActor");
s32 YS__OBJENTRY__AllocFriendPriority(u32) asm("YS__OBJENTRY__AllocFriendPriority");
s32 objentry_set_friend_priority(u32) asm("objentry_set_friend_priority");
u32 YS__OBJENTRY__make_mdlx_path(YsObjEntry*, s32) asm("YS__OBJENTRY__make_mdlx_path");
u32 YS__OBJENTRY__make_apdx_path(YsObjEntry*, s32) asm("YS__OBJENTRY__make_apdx_path");
u32 YS__OBJENTRY__make_mset_path(YsObjEntry*, u32, s32) asm("YS__OBJENTRY__make_mset_path");
u32 func_0016f6a0(YsObjEntry*, s32) asm("func_0016f6a0");
void func_00170518(u32, s32, s32) asm("func_00170518");
void YS__CACHE_BUFF__ReadRequestApdx(u32, s32, s32, s32) asm("YS__CACHE_BUFF__ReadRequestApdx");
void func_0016ef58(u16, s32, u32, s32, s32) asm("func_0016ef58");
extern s32 D_0036c278[] asm("D_0036c278");
static inline s32 w1992_off2(YsObjEntry* p) { return !(p->flags & 1); }
// Requests the files of an object entry: works out its model path and priority (for
// party members) and asks the cache buffer to read them.
void w1992_tail4_16eb48(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28YS__OBJENTRY__ReadRequestSubjjjj");
void w1992_tail4_16eb48(u32 a0, u32 a1, u32 a2, u32 a3) {
    YsObjEntry* p = func_0016e920(a0);
    if (p == 0) return;
    if ((s32)a1 == -1) {
        a1 = (u32)-200;
        if (!YS__OBJENTRY__IsActor(a0)) a1 = D_0036c278[p->type];
        if (!YS__OBJENTRY__AllocFriendPriority(a0) && a1 == 2400) a1 = objentry_set_friend_priority(p->id);
    }
    func_00170518(YS__OBJENTRY__make_mdlx_path(p, 0), a1, 0);
    if (!YS__OBJENTRY__IsActor(a0)) {
        if (!YS__OBJENTRY__AllocFriendPriority(a0)) {
            if (w1992_off2(p)) YS__CACHE_BUFF__ReadRequestApdx(YS__OBJENTRY__make_apdx_path(p, 0), a1, a2, 0);
        }
    }
    if (!YS__OBJENTRY__IsActor(a0)) {
        u32 r = YS__OBJENTRY__make_mset_path(p, a0, 0);
        if (r) func_00170518(r, a1, 0);
    }
    if (YS__OBJENTRY__AllocFriendPriority(a0)) return;
    for (s32 i = 0; i < 2; ) {
        if ((s32)a1 >= 0) a1++;
        u32 r = func_0016f6a0(p, i);
        s32 k = i++;
        u32 c = a2;
        if ((s32)a3 >= 0) a2 = a3;
        if (r) { r |= a0 & 0x40000000; func_0016ef58(p->field_4e, k, r, a1, c); }
    }
    for (s32 j = 3; j >= 0; j--) {
        u16* q = &p->field_58[3 - j];
        if (*q) w1992_tail4_16eb48(*q, a1, a2, a3);
    }
}
} // n0016eb48

// 0016ed50 (from src/anon/batch_w110.cpp)
namespace n0016ed50 {
void* GetCharaData_0016e920(u32 id) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
extern u32 D_004f63a0 asm("D_004f63a0");
extern u32 ys_objentry_friend_ids asm("ys_objentry_friend_ids");
extern u32 D_004f63ac asm("D_004f63ac");
extern u8 save_current_form_id asm("save_current_form_id");
u32 func_001d1438(u32) asm("func_001d1438");
s32 YS__OBJENTRY__IsActor(u32) asm("YS__OBJENTRY__IsActor");
s32 YS__OBJENTRY__AllocFriendPriority(u32) asm("YS__OBJENTRY__AllocFriendPriority");
u32 YS__OBJENTRY__ReadRequestSub(u32, u32, u32, s32) asm("YS__OBJENTRY__ReadRequestSub");
u32 func_0016ef28(u8) asm("func_0016ef28");
// Requests the files for object entry `id`: finds its character data and reads its model
// and motions. Returns nonzero if the request was made.
u32 YS__OBJENTRY__ReadRequest(u32 id, u32 kind, u32 mode, u32) asm("YS__OBJENTRY__ReadRequest");
u32 YS__OBJENTRY__ReadRequest(u32 id, u32 kind, u32 mode, u32) {
    switch (id) {
    case 568: return YS__OBJENTRY__ReadRequestSub(id, kind, 6, -1);
    case 567: return YS__OBJENTRY__ReadRequestSub(id, kind, 5, -1);
    case 566:
        if (D_004f63a0) {
            return YS__OBJENTRY__ReadRequestSub(D_004f63a0, kind, 4, -1);
        } else {
            YsObjEntry* e = (YsObjEntry*)GetCharaData_0016e920(func_001d1438(0));
            u32 r = YS__OBJENTRY__ReadRequestSub(e->id, kind, 4, 7);
            if (e->field_57 < 7 && save_current_form_id) return func_0016ef28(save_current_form_id);
            return r;
        }
    case 793: return YS__OBJENTRY__ReadRequestSub(0x20000237, kind, 5, -1);
    case 794: return YS__OBJENTRY__ReadRequestSub(0x20000238, kind, 6, -1);
    }
    if (!YS__OBJENTRY__IsActor(id) && !YS__OBJENTRY__AllocFriendPriority(id) && mode == 30) {                         
        YsObjEntry* e = (YsObjEntry*)GetCharaData_0016e920(id);
        if (!e) return;
        switch (e->type) {
        case 1: mode = 5; break;
        case 0: D_004f63a0 = id; mode = 4; break;
        case 19: mode = 7; break;
        }
    }
    switch (kind) {
    case 2410: ys_objentry_friend_ids = id; break;
    case 2420: D_004f63ac = id; break;
    }
    YS__OBJENTRY__ReadRequestSub(id, kind, mode, -1);
}
} // n0016ed50

// 0016ef28 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n0016ef28 {
u32 func_001d1438(u32, u32, u32, u32) asm("func_001d1438");
u32 YS__OBJENTRY__ReadRequestSub(u32, u32, u32, u32) asm("YS__OBJENTRY__ReadRequestSub");
// Gets the object entry for the given id and queues a load request for its files.
u32 func_0016ef28(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0016ef28");
u32 func_0016ef28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_001d1438)(u32, u32, u32, u32) = func_001d1438;
    r2 = fp_call4_001d1438(r4, r5, r6, r7);
    r4 = r2;
    r5 = (u32)((s32)0u + (5000));
    r6 = (u32)((s32)0u + (4));
    r7 = (u32)((s32)0u + (7));
    return YS__OBJENTRY__ReadRequestSub(r4, r5, r6, r7);
}
} // n0016ef28

// 0016ef58 (from src/anon/auto80_199_queue.cpp)
namespace n0016ef58 {
// Reads the files of an object entry and, unless it is an actor, also queues its weapon
// motion set file.
void func_0016ef58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("func_0016ef58");
void func_0016ef58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 s0 = a2;
    u32 s1 = a0;
    u32 s2 = a1;
    u32 s3 = a3;

    YS__OBJENTRY__ReadRequestSub(s0, s3, a4, -1);
    if (YS__OBJENTRY__IsActor(s0) != 0) {                         
        return;
    }

    u32 filename = YS__WEAPON_MSET__GetFilename(s1, s2, 0);
    if (filename != 0) {
        func_00170518(filename, s3, 0);
    }
}
} // n0016ef58

// 0016f000 (from src/anon/batch_w1634.cpp)
namespace n0016f000 {
struct W1634CharaData {
    u32 id;
    u8 type;
    u8 pad5[79];
    u8 cost;
    u8 pad55[2];
    s8 level;
};
extern u8 save_current_form_id asm("save_current_form_id");
void* W1634_AREA_Alloc(u32) asm("_ZN4AREA5AllocEj");
W1634CharaData* W1634_GetCharaData(u32) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
u32 W1634_SORA_GetEntryId(s32) asm("_ZN2YS4SORA10GetEntryIdEi");
s32 W1634_AREADATA_CanAddCost(f32) asm("_ZN2YS8AREADATA10CanAddCostEf");
s32 YS__OBJENTRY__IsActor(u32) asm("YS__OBJENTRY__IsActor");
s32 YS__OBJENTRY__AllocFriendPriority(u32) asm("YS__OBJENTRY__AllocFriendPriority");
s32 get_bit28(u32) asm("get_bit28");
void YS__OBJENTRY__actor_obj_ctor(void*, W1634CharaData*, s32, void*, f32) asm("YS__OBJENTRY__actor_obj_ctor");
void* YS__PLAYER__Appear(W1634CharaData*, s32, void*, f32) asm("YS__PLAYER__Appear");
void* YS__FRIEND__Appear(W1634CharaData*, void*, f32) asm("YS__FRIEND__Appear");
void func_001aea00(void*, W1634CharaData*, void*, f32) asm("func_001aea00");
void YS__ZAKO__ZAKO(void*, W1634CharaData*, void*, f32) asm("YS__ZAKO__ZAKO");
void YS__SAVEPOINT__SAVEPOINT(void*, W1634CharaData*, void*, f32) asm("YS__SAVEPOINT__SAVEPOINT");
void YS__BTLNPC__BTLNPC(void*, W1634CharaData*, void*, f32) asm("YS__BTLNPC__BTLNPC");
void YS__TREASURE_BOX__TREASURE_BOX(void*, W1634CharaData*, void*, f32) asm("YS__TREASURE_BOX__TREASURE_BOX");
void func_001aeb40(void*, W1634CharaData*, void*, f32) asm("func_001aeb40");
void func_001b20a0(void*, W1634CharaData*, void*, f32) asm("func_001b20a0");
void YS__FIELDOBJ__FIELDOBJ(void*, W1634CharaData*, void*, f32) asm("YS__FIELDOBJ__FIELDOBJ");
void YS__NPC__NPC(void*, W1634CharaData*, s32, void*, f32) asm("YS__NPC__NPC");
void* Ti__MGObj__create(W1634CharaData*, void*, f32) asm("Ti__MGObj__create");
void* worldmap__Obj__appear(W1634CharaData*, void*, f32) asm("worldmap__Obj__appear");
void YS__PRIZEBOX__PRIZEBOX(void*, W1634CharaData*, void*, s32, f32) asm("YS__PRIZEBOX__PRIZEBOX");
void YS__SUMMON__SUMMON(void*, W1634CharaData*, void*, f32) asm("YS__SUMMON__SUMMON");
void YS__SHOPPOINT__SHOPPOINT(void*, W1634CharaData*, void*, f32) asm("YS__SHOPPOINT__SHOPPOINT");
void YS__LARGEZAKO__LARGEZAKO(void*, W1634CharaData*, void*, f32) asm("YS__LARGEZAKO__LARGEZAKO");
void* YS__MASSOBJ__Create(W1634CharaData*, void*, f32) asm("YS__MASSOBJ__Create");
void YS__OBJTYPE23__ctor(void*, W1634CharaData*, void*, f32) asm("YS__OBJTYPE23__ctor");
void YS__JIGSAWPIECE__JIGSAWPIECE(void*, W1634CharaData*, void*, f32) asm("YS__JIGSAWPIECE__JIGSAWPIECE");
typedef void (*W1634Ctor)(void*, W1634CharaData*, void*, f32);
template <W1634Ctor F, u32 SZ>
static inline void* W1634New(W1634CharaData* cd, void* pos, f32 rot) {
    void* p = W1634_AREA_Alloc(SZ);
    F(p, cd, pos, rot);
    return p;
}
static inline __attribute__((always_inline)) void* W1634Create(W1634CharaData* cd, void* pos, f32 rot) {
    switch (cd->type) {
    case 0:
        return (void*)YS__PLAYER__Appear(cd, cd->level, pos, rot);
    case 1:
        return (void*)YS__FRIEND__Appear(cd, pos, rot);
    case 3:
        return (void*)W1634New<func_001aea00, 0xb00>(cd, pos, rot);
    case 4:
        return (void*)W1634New<YS__ZAKO__ZAKO, 0xb00>(cd, pos, rot);
    case 7:
        return (void*)W1634New<YS__SAVEPOINT__SAVEPOINT, 0xa00>(cd, pos, rot);
    case 9:
        return (void*)W1634New<YS__BTLNPC__BTLNPC, 0xaf0>(cd, pos, rot);
    case 10:
        return (void*)W1634New<YS__TREASURE_BOX__TREASURE_BOX, 0xa00>(cd, pos, rot);
    case 12:
        return (void*)W1634New<func_001aeb40, 0xb00>(cd, pos, rot);
    case 13:
        return (void*)W1634New<func_001b20a0, 0xaf0>(cd, pos, rot);
    default:
        return (void*)W1634New<YS__FIELDOBJ__FIELDOBJ, 0xaf0>(cd, pos, rot);
    case 15:
        { void* p = W1634_AREA_Alloc(0xb40); YS__NPC__NPC(p, cd, 5, pos, rot); return p; }
    case 16:
        return (void*)Ti__MGObj__create(cd, pos, rot);
    case 17:
        return (void*)worldmap__Obj__appear(cd, pos, rot);
    case 18:
        { void* p = W1634_AREA_Alloc(0x9f0); YS__PRIZEBOX__PRIZEBOX(p, cd, pos, 0, 1.0f); return p; }
    case 19:
        return (void*)W1634New<YS__SUMMON__SUMMON, 0xd00>(cd, pos, rot);
    case 20:
        return (void*)W1634New<YS__SHOPPOINT__SHOPPOINT, 0xa00>(cd, pos, rot);
    case 21:
        return (void*)W1634New<YS__LARGEZAKO__LARGEZAKO, 0xb00>(cd, pos, rot);
    case 22:
        return (void*)YS__MASSOBJ__Create(cd, pos, rot);
    case 23:
        return (void*)W1634New<YS__OBJTYPE23__ctor, 0xaf0>(cd, pos, rot);
    case 24:
        return (void*)W1634New<YS__JIGSAWPIECE__JIGSAWPIECE, 0xa00>(cd, pos, rot);
    case 14:                                                                                     
        return (void*)W1634New<YS__FIELDOBJ__FIELDOBJ, 0xaf0>(cd, pos, rot);
    }
    return 0;
}
// Makes the object with entry `id` appear at `pos` with rotation `rot`: allocates it in
// the area, builds the actor or friend object. Returns the new object.
void* YS__OBJENTRY__Appear(u32 id, void* pos, f32 rot) asm("YS__OBJENTRY__Appear");
void* YS__OBJENTRY__Appear(u32 id, void* pos, f32 rot) {                 
    W1634CharaData* cd;
    if (YS__OBJENTRY__IsActor(id)) {
        cd = W1634_GetCharaData(id);
        id = (u32)W1634_AREA_Alloc(0x9c0);
        YS__OBJENTRY__actor_obj_ctor((void*)id, cd, 6, pos, rot);
    } else if (YS__OBJENTRY__AllocFriendPriority(id)) {
        id = 0;
    } else if (get_bit28(id)) {
        id = 0;
    } else if (id == 566) {
        cd = W1634_GetCharaData(W1634_SORA_GetEntryId(0));
        id = cd->level;
        if (id == 0) {
            id = save_current_form_id;
            cd = W1634_GetCharaData(W1634_SORA_GetEntryId(id));
        }
        id = (u32)YS__PLAYER__Appear(cd, id, pos, rot);
    } else {
        cd = W1634_GetCharaData(id);
        id = 0;
        if (W1634_AREADATA_CanAddCost(cd->cost)) {
            id = (u32)W1634Create(cd, pos, rot);
        }
    }
    return (void*)id;
}
} // n0016f000

// 0016f430 (never written before)
namespace n0016f430 {
void registry96_next_entry() asm("registry96_next_entry");
void func_0016f430() asm("func_0016f430");
void func_0016f430() { registry96_next_entry(); }
} // n0016f430

// 0016f448 (from src/anon/tiny_more2.cpp)
namespace n0016f448 {
extern u32 D_0036c278[] asm("D_0036c278");
u32 func_0016f448(u32 a0,u32 a1,u32 a2,u32 a3) asm("func_0016f448");
u32 func_0016f448(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; return D_0036c278[a0]; }
} // n0016f448

// 0016f460 (from src/anon/tiny_leaf.cpp)
namespace n0016f460 {
// Returns whether the object entry has a motion set name.
u32 YS__OBJENTRY__is_exist_mset(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__OBJENTRY__is_exist_mset");
u32 YS__OBJENTRY__is_exist_mset(u32 a0, u32 a1, u32 a2, u32 a3) {                     
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = (u32)(s32)((s8)((YsObjEntry*)r4)->mset_name[0]);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
} // n0016f460

// 0016f470 (from src/anon/batch_w34.cpp)
namespace n0016f470 {
void sprintf(char*, const char*, void*) asm("sprintf");
extern char ys_objentry_mdlx_path_buf[] asm("ys_objentry_mdlx_path_buf");
extern const char str_obj_mdlx_fmt[] asm("str_obj_mdlx_fmt");
// Builds the model (.mdlx) file path of an object entry.
char* YS__OBJENTRY__make_mdlx_path(u8* e, char* buf) asm("YS__OBJENTRY__make_mdlx_path");
char* YS__OBJENTRY__make_mdlx_path(u8* e, char* buf) {
    if (!buf) buf = ys_objentry_mdlx_path_buf;
    sprintf(buf, str_obj_mdlx_fmt, e + 8);
    return buf;
}
} // n0016f470

// 0016f4b8 (from src/anon/batch_w41.cpp)
namespace n0016f4b8 {
extern char ys_objentry_apdx_path_buf[] asm("ys_objentry_apdx_path_buf");
extern char str_obj_a_ext_fmt[] asm("str_obj_a_ext_fmt");
extern u32 region_language asm("region_language");
void sprintf(char*, const char*, ...) asm("sprintf");
// Builds the path of an object entry's language appendix file, or 0 when it has none.
char* YS__OBJENTRY__make_apdx_path(YsObjEntry* p, char* buf) asm("YS__OBJENTRY__make_apdx_path");
char* YS__OBJENTRY__make_apdx_path(YsObjEntry* p, char* buf) {
    s32 notSet = !(p->flags & 1);
    if (notSet) {
        if (!buf) buf = ys_objentry_apdx_path_buf;
        sprintf(buf, str_obj_a_ext_fmt, p->name, region_language);
        return buf;
    }
    return 0;
}
} // n0016f4b8

// 0016f520 (from src/anon/batch_w80.cpp)
namespace n0016f520 {
extern char ys_objentry_mset_path_buf[] asm("ys_objentry_mset_path_buf");
extern char str_obj_path_fmt[] asm("str_obj_path_fmt");
extern char str_memo_mset_suffix[] asm("str_memo_mset_suffix");
extern char str_obj_memo_mset_fmt[] asm("str_obj_memo_mset_fmt");
s32 YS__OBJENTRY__is_exist_mset(void) asm("YS__OBJENTRY__is_exist_mset");
void sprintf(char*, const char*, ...) asm("sprintf");
s32 get_bit28(u32) asm("get_bit28");
s32 YS__OBJENTRY__AllocFriendPriority(u32) asm("YS__OBJENTRY__AllocFriendPriority");
s32 func_00170978(char*) asm("func_00170978");
char* strrchr(char*, s32) asm("strrchr");
void strcpy(char*, const char*) asm("strcpy");
// Builds the file path of an object's motion set, using the memo version for some
// entries.
char* YS__OBJENTRY__make_mset_path(YsObjEntry* r, u32 key, char* buf) asm("YS__OBJENTRY__make_mset_path");
char* YS__OBJENTRY__make_mset_path(YsObjEntry* r, u32 key, char* buf) {
    if (!buf) buf = ys_objentry_mset_path_buf;
    if (YS__OBJENTRY__is_exist_mset()) {
        sprintf(buf, str_obj_path_fmt, r->mset_name);
        if (get_bit28(key) || (YS__OBJENTRY__AllocFriendPriority(key) && r->type && func_00170978(buf) < 2)) {              
            strcpy(strrchr(buf, '.'), str_memo_mset_suffix);
        }
        return buf;
    }
    if (get_bit28(key)) {              
        sprintf(buf, str_obj_memo_mset_fmt, r->name);
    } else buf = 0;
    return buf;
}
} // n0016f520

// 0016f610 (from src/anon/batch_w2434.c)
namespace n0016f610 {
extern u8 saveram_battle[] asm("saveram_battle");
u16* YS__SAVERAM_BATTLE__get_formram(void*, s32) asm("YS__SAVERAM_BATTLE__get_formram");
u16* YS__SAVERAM_BATTLE__get_partram(void*, u16) asm("YS__SAVERAM_BATTLE__get_partram");
static inline __attribute__((always_inline)) u16 getK_0016f610(YsObjEntry* o) { return o->part_num; }
// Returns saved value `a1` of an object entry's party member (from form data for Sora's
// form slot 1), or 0.
u16 ys_obj_get_party_ram_value(YsObjEntry* o, s32 a1) asm("ys_obj_get_party_ram_value");
u16 ys_obj_get_party_ram_value(YsObjEntry* o, s32 a1) {
    u16 r;
    u16* p;
    if (o->field_4e == 0) r = 0;
    else {
        if ((getK_0016f610(o) == 1 || getK_0016f610(o) == 14) && a1 == 1) {
            p = YS__SAVERAM_BATTLE__get_formram(saveram_battle, o->field_57);
            r = 0; if (p) r = *p;
        } else {
            p = YS__SAVERAM_BATTLE__get_partram(saveram_battle, getK_0016f610(o));
            r = 0; if (p) r = p[a1];
        }
    }
    return r;
}
} // n0016f610

// 0016f6a0 (from src/anon/batch_w19.cpp)
namespace n0016f6a0 {
void* ys_obj_get_party_ram_value(const void*, s32) asm("ys_obj_get_party_ram_value");
void* YS__WEAPON_ENTRY__Get(u32, void*) asm("YS__WEAPON_ENTRY__Get");
// Returns the weapon entry for a party member slot, or null.
void* get_weapon_entry(const void* self, s32 i) asm("_ZNK2YS8OBJENTRY16get_weapon_entryEi");
void* get_weapon_entry(const void* self, s32 i) {
    void* e = ys_obj_get_party_ram_value(self, i);
    if (!e) return 0;
    return YS__WEAPON_ENTRY__Get(((const YsObjEntry*)self)->field_4e, e);
}
} // n0016f6a0

// 0016f6e0 (never written before)
namespace n0016f6e0 {
extern u32 obj_entry_kind_names[] asm("obj_entry_kind_names");
u32 func_0016f6e0(s32 i) asm("func_0016f6e0");
u32 func_0016f6e0(s32 i) { return obj_entry_kind_names[i]; }
} // n0016f6e0

// 0016f6f8 (from src/anon/batch_w43.cpp)
namespace n0016f6f8 {
u32 func_0016e920(u32) asm("func_0016e920");
// Returns 1 if the object entry is an actor (some kinds are not).
s32 YS__OBJENTRY__IsActor(u32 id) asm("YS__OBJENTRY__IsActor");
s32 YS__OBJENTRY__IsActor(u32 id) {                         
    if (!(id & 0x40000000)) return 0;
    u8* p = (u8*)func_0016e920(id);
    if (!p) return 0;
    switch (p[4]) {
    case 7: case 22: case 24: return 0;
    default: return 1;
    }
}
} // n0016f6f8

// 0016f770 (from src/anon/batch_w8.cpp)
namespace n0016f770 {
// Returns 1 if the object entry should get ally load priority (three fixed ids or a flag
// bit).
u32 YS__OBJENTRY__AllocFriendPriority(s32 x) asm("YS__OBJENTRY__AllocFriendPriority");
u32 YS__OBJENTRY__AllocFriendPriority(s32 x) {                        
    switch ((u32)x) {
    case 793:
    case 794:
    case 1006:
        return 1;
    }
    return (x >> 29) & 1;
}
} // n0016f770

// 0016f7a0 (from src/anon/tiny_leaf.cpp)
namespace n0016f7a0 {
u32 get_bit28(u32 a0, u32 a1, u32 a2, u32 a3) asm("get_bit28");
u32 get_bit28(u32 a0, u32 a1, u32 a2, u32 a3) {              
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r4 = (u32)((s32)r4 >> 28);
    r4 = (u32)(r4 & 0x0001u);
    r2 = r4;
    return r2;
}
} // n0016f7a0

// 0016f7b0 (from src/anon/batch_w5.cpp)
namespace n0016f7b0 {
extern u32 ys_objentry_friend_ids[2] asm("ys_objentry_friend_ids");
extern u32 D_004f63a0 asm("D_004f63a0");
// Clears the object entry request ids.
void YS__OBJENTRY__reset_request_ids(void) asm("YS__OBJENTRY__reset_request_ids");
void YS__OBJENTRY__reset_request_ids(void) {
    ys_objentry_friend_ids[0] = 0;
    D_004f63a0 = 0;
    ys_objentry_friend_ids[1] = 0;
}
} // n0016f7b0

// 0016f7d0 (from src/anon/batch_w82.cpp)
namespace n0016f7d0 {
u32 func_0016e920(void) asm("func_0016e920");
u32 YS__OBJENTRY__make_mdlx_path(u32, u32) asm("YS__OBJENTRY__make_mdlx_path");
u32 YS__OBJENTRY__make_apdx_path(u32, u32) asm("YS__OBJENTRY__make_apdx_path");
u32 YS__OBJENTRY__make_mset_path(u32, u32, u32) asm("YS__OBJENTRY__make_mset_path");
s32 func_00170978(u32) asm("func_00170978");
s32 YS__OBJENTRY__IsActor(u32) asm("YS__OBJENTRY__IsActor");
s32 YS__OBJENTRY__AllocFriendPriority(u32) asm("YS__OBJENTRY__AllocFriendPriority");
s32 YS__OBJENTRY__is_exist_mset(u32) asm("YS__OBJENTRY__is_exist_mset");
static inline s32 FlagOff0016(u32 a) { return !(((YsObjEntry*)a)->flags & 1); }
// Returns a bit mask of the cache buffers that an object entry's files will use (model,
// motions and extras).
u32 YS__OBJENTRY__GetCacheBuffStatus(u32, u32, u32, u32) asm("_Z32YS__OBJENTRY__GetCacheBuffStatusjjjj");
u32 YS__OBJENTRY__GetCacheBuffStatus(u32 a0, u32 a1, u32, u32)
{
    u32 mask;
    if (!a1) a1 = func_0016e920();
    mask = 1 << func_00170978(YS__OBJENTRY__make_mdlx_path(a1, 0));
    if (!YS__OBJENTRY__IsActor(a0) && !YS__OBJENTRY__AllocFriendPriority(a0) && FlagOff0016(a1))
        mask |= 1 << func_00170978(YS__OBJENTRY__make_apdx_path(a1, 0));
    if (!YS__OBJENTRY__IsActor(a0) && YS__OBJENTRY__is_exist_mset(a1))
        mask |= 1 << func_00170978(YS__OBJENTRY__make_mset_path(a1, a0, 0));
    return mask;
}
} // n0016f7d0

// 0016f8d0 (from src/anon/batch_w44.cpp)
namespace n0016f8d0 {
s32 objentry_find_friend_priority(s32) asm("objentry_find_friend_priority");
extern void* ys_objentry_friend_ids asm("ys_objentry_friend_ids");
extern void* D_004f63ac asm("D_004f63ac");
// Looks up the ally priority for p (falling back to entry 0 when it is 2400) and stores p in the
// 2410 or 2420 slot.
void objentry_set_friend_priority(void* p) asm("objentry_set_friend_priority");
void objentry_set_friend_priority(void* p) {
    s32 v = objentry_find_friend_priority((s32)p);
    if (v == 2400) v = objentry_find_friend_priority(0);
    switch (v) {
    case 2410: ys_objentry_friend_ids = p; break;
    case 2420: D_004f63ac = p; break;
    }
}
} // n0016f8d0

// 0016f930 (from src/anon/batch_w20.cpp)
namespace n0016f930 {
extern s32 ys_objentry_friend_ids[] asm("ys_objentry_friend_ids");
// Returns the file cache priority for an ally slot, or the default priority.
s32 objentry_find_friend_priority(s32 a) asm("objentry_find_friend_priority");
s32 objentry_find_friend_priority(s32 a) {
    for (s32 i = 0; i < 2; i++) {
        if (ys_objentry_friend_ids[i] == a) return 2410 + i * 10;
    }
    return 2400;
}
} // n0016f930

// 0016f970 (from src/anon/batch_w39.cpp)
namespace n0016f970 {
extern u32 ys_cache_buff_heap asm("ys_cache_buff_heap");
extern u32 ys_cache_buff_block_sizes[] asm("ys_cache_buff_block_sizes");
u32 func_00106178(void*, int) asm("func_00106178");
extern u8 ys_cache_buff_heap_mem[] asm("ys_cache_buff_heap_mem");
// File cache init: allocates its heap and sets the default block sizes.
void YS__CACHE_BUFF__init_heap(void) asm("YS__CACHE_BUFF__init_heap");
void YS__CACHE_BUFF__init_heap(void) {
    ys_cache_buff_heap = func_00106178(ys_cache_buff_heap_mem, 16384);
    for (int i = 0; i < 7; i++) ys_cache_buff_block_sizes[i] = 0;
    ys_cache_buff_block_sizes[1] = 0xe0000;
    ys_cache_buff_block_sizes[5] = 0x300000;
    ys_cache_buff_block_sizes[6] = 0xc0000;
}
} // n0016f970

// 0016f9e8 (from src/anon/batch_w38.cpp)
namespace n0016f9e8 {
void func_003058a0(s32) asm("func_003058a0");
void YS__CACHE_BUFF__flush_all(void) asm("YS__CACHE_BUFF__flush_all");
void worker_wait_all(void) asm("worker_wait_all");
extern volatile u8 ys_cache_buff_flush_request asm("ys_cache_buff_flush_request");
// Cache buffer worker thread: loops forever, flushing all cache buffers whenever a flush
// is requested.
void YS__CACHE_BUFF__thread(void) asm("YS__CACHE_BUFF__thread");
void YS__CACHE_BUFF__thread(void) {
    for (;;) {
        func_003058a0(0);
        if (ys_cache_buff_flush_request == 1) {
            do {
                YS__CACHE_BUFF__flush_all();
                ys_cache_buff_flush_request = 0;
            } while (ys_cache_buff_flush_request == 1);
        }
        worker_wait_all();
    }
}
} // n0016f9e8

// 0016fa58 (from src/anon/batch_w14.cpp)
namespace n0016fa58 {
void worker_start(void*, s32, void (*)(void), s32) asm("worker_start");
void YS__CACHE_BUFF__thread(void) asm("YS__CACHE_BUFF__thread");
extern u8 ys_cache_buff_thread_stack[] asm("ys_cache_buff_thread_stack");
void YS__CACHE_BUFF__start_thread(void) asm("YS__CACHE_BUFF__start_thread");
void YS__CACHE_BUFF__start_thread(void) {
    worker_start(ys_cache_buff_thread_stack, 0x3000, YS__CACHE_BUFF__thread, 0);
}
} // n0016fa58

// 0016fa88 (never written before)
namespace n0016fa88 {
u32 func_0016fa88() asm("func_0016fa88");
u32 func_0016fa88() { return 0x01762000; }
} // n0016fa88

// 0016fa98 (from src/anon/tiny.cpp)
namespace n0016fa98 {
extern u32 ys_cache_buff_block_sizes[] asm("ys_cache_buff_block_sizes");
void set_table_word(u32 a0, u32 a1, u32 a2, u32 a3) asm("set_table_word");
void set_table_word(u32 a0, u32 a1, u32 a2, u32 a3) {                   
    (void)a2;
    (void)a3;
    ys_cache_buff_block_sizes[a0] = a1;
}
} // n0016fa98

// 0016fab0 (from src/anon/tiny_auto80.cpp)
namespace n0016fab0 {
extern u32 ys_cache_buff_block_sizes[] asm("ys_cache_buff_block_sizes");
// Sets the player block size and its address in the file cache.
void YS__CACHE_BUFF__SetPlayerBlockSize(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__CACHE_BUFF__SetPlayerBlockSize");
void YS__CACHE_BUFF__SetPlayerBlockSize(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    volatile u32* vb = ys_cache_buff_block_sizes;
    vb[3] = r5;
    ys_cache_buff_block_sizes[2] = r4;
    vb[4] = r5;
}
} // n0016fab0

// 0016fac8 (from src/anon/batch_w19.cpp)
namespace n0016fac8 {
extern void* ys_cache_buff_heap asm("ys_cache_buff_heap");
u32 YS__CACHE_BUFF__heap_alloc(u32 a) asm("YS__CACHE_BUFF__heap_alloc");
u32 YS__CACHE_BUFF__heap_alloc(u32 a) {
    void* o = ys_cache_buff_heap;
    return (*(u32 (**)(void*, u32, void*))*(u8**)o)(o, a, __builtin_return_address(0));
}
} // n0016fac8

// 0016fb00 (from src/anon/batch_w9.cpp)
namespace n0016fb00 {
extern void* ys_cache_buff_heap asm("ys_cache_buff_heap");
void YS__CACHE_BUFF__heap_free(u32 a) asm("YS__CACHE_BUFF__heap_free");
void YS__CACHE_BUFF__heap_free(u32 a) {
    void* o = ys_cache_buff_heap;
    (*(void (**)(void*, u32))(*(u8**)o + 4))(o, a);
}
} // n0016fb00

// 0016fb30 (from src/anon/auto80_199_queue.cpp)
namespace n0016fb30 {
// Base constructor of a cache buffer header: stores size, priority and name `a1`, and
// clears type, state, refs, flags and address.
void YS__CACHE_BUFF__HEADER__ctor_base(YsCacheHeader* a0, u32 a1, u32 a2, u32 size) asm("YS__CACHE_BUFF__HEADER__ctor_base");
void YS__CACHE_BUFF__HEADER__ctor_base(YsCacheHeader* a0, u32 a1, u32 a2, u32 size) {
    YsCacheHeader* s0 = a0;
    u32 s1 = a2;
    u32 s2 = a1;

    s0->size = size;
    s0->priority = s1;
    s0->type = 0;
    s0->state = 0;
    s0->ref_count = 0;
    s0->flags = 0;
    s0->addr = 0;
    s0->field_34 = 0;

    strlen(s2);           
    s0->u38.field_38 = s1;

    strcpy(s0->name, s2);
}
} // n0016fb30

// 0016fba0 (from src/anon/auto80_199_queue.cpp)
namespace n0016fba0 {
// Constructor of a cache buffer header (copy of the base ctor): stores size, priority
// and name `a1`, and clears the other fields.
void func_0016fba0(YsCacheHeader* a0, u32 a1, u32 a2, u32 size) asm("func_0016fba0");
void func_0016fba0(YsCacheHeader* a0, u32 a1, u32 a2, u32 size) {
    YsCacheHeader* s0 = a0;
    u32 s1 = a2;
    u32 s2 = a1;

    s0->size = size;
    s0->priority = s1;
    s0->type = 0;
    s0->state = 0;
    s0->ref_count = 0;
    s0->flags = 0;
    s0->addr = 0;
    s0->field_34 = 0;

    strlen(s2);           
    s0->u38.field_38 = s1;

    strcpy(s0->name, s2);
}
} // n0016fba0

// 0016fc10 (from src/anon/batch_w1947_nsa.cpp)
namespace n0016fc10 {
void YS__FILE__ReadBarBack(void*, u32, void*, void*) asm("YS__FILE__ReadBarBack");
void bar_rebase(u32) asm("bar_rebase");
void bar_release(u32) asm("bar_release");
void YS__CACHE_BUFF__HEADER__transfer(YsCacheHeader*) asm("YS__CACHE_BUFF__HEADER__transfer");
void qmemmove128(void*, const void*, s32) asm("_Z11qmemmove128PvPKvi");
extern u8 D_00170160 asm("D_00170160");
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
static inline YsCacheHeader* nx16fc10(YsCacheHeader* o) { if (o == 0) return ys_cache_buff_list; return o->next; }
static inline bool big16fc10(YsCacheHeader* a) { return a->priority >= 10000; }
static inline u8 ovl16fc10(YsCacheHeader* o, YsCacheHeader* a) {
    u8 ov = 0;
    if (o->field_34 < a->addr + a->size) ov = a->addr < o->field_34 + o->size;
    return ov;
}
// Flushes a cache buffer header: moves or reloads its file data, rebases the archive,
// and recurses into linked headers.
void YS__CACHE_BUFF__HEADER__flush(YsCacheHeader* a) asm("YS__CACHE_BUFF__HEADER__flush");
void YS__CACHE_BUFF__HEADER__flush(YsCacheHeader* a) {
    YsCacheHeader* o;
    u32 fl = a->flags;
    if ((fl & 1) == 1) return;
    if (fl & 2) return;
    a->flags = fl | 1;
    o = 0;
    if (a->addr == a->field_34) {
        YS__CACHE_BUFF__HEADER__transfer(a);
        return;
    }
    while ((o = nx16fc10(o)) != 0) {
        if (o == a) continue;
        fl = o->flags;
        if (fl & 2) continue;
        if (!ovl16fc10(o, a)) continue;
        if ((fl & 1) == 1) break;
        YS__CACHE_BUFF__HEADER__flush(o);
    }
    if (o == 0 && a->field_34 != 0) {
        if (a->size != 0) {
            a->state = 1;
            bar_release(a->field_34);
            qmemmove128((void*)a->addr, (const void*)a->field_34, a->size);
            bar_rebase(a->addr);
            YS__CACHE_BUFF__HEADER__transfer(a);
        }
    } else if (!big16fc10(a)) {
        a->state = 1;
        YS__FILE__ReadBarBack(a->name, a->addr, &D_00170160, a);
    } else {
        a->flags |= 2;
    }
    a->field_34 = a->addr;
}
} // n0016fc10

// 0016fda8 (from src/anon/batch_w3766.cpp)
namespace n0016fda8 {
struct CEnt { u32 a, b; s32 x8; s32 xc; };
struct CArr { u32 a; s32 n; };
struct CHdr { u8 pad[0x28]; s32 x28; u8 pad2[4]; s32 x30; s32 x34; };
struct CObj {
    u8 state; u8 next; u8 pad[0x26];
    s32 x28;
    u8 pad2c[4];
    CArr* arr;
    u8 pad34[4];
    union { u32* ids; struct { s16 id; s16 res; } s; } u;
};
static inline int ge10k(s32 v) { return v >= 10000; }
CEnt* bar_find_nth(CArr*, s32, s32) asm("bar_find_nth");
void bar_relocate(s32) asm("bar_relocate");
CHdr* YS__CACHE_BUFF__heap_alloc(s32) asm("YS__CACHE_BUFF__heap_alloc");
void cbh_ctor_0016fba0(CHdr*, u32, s32, s32) asm("_ZN2YS10CACHE_BUFF6HEADERC1EPKcij");
void* cbh_find_00170240(u32, s32) asm("_Z28YS__CACHE_BUFF__SearchByNamejjjj");
void YS__CACHE_BUFF__remove_header(void*, s32) asm("YS__CACHE_BUFF__remove_header");
void YS__CACHE_BUFF__Link(CHdr*) asm("YS__CACHE_BUFF__Link");
void func_00170178(void) asm("func_00170178");
s16 SOUND__setSe(s16, s32, s32, s32, s32, void (*)(void), CObj*) asm("SOUND__setSe");
// Moves a loaded cache buffer header into place: allocates heap space, relocates its
// data, sets its sounds and links it into the cache list.
void YS__CACHE_BUFF__HEADER__transfer(CObj* o) asm("YS__CACHE_BUFF__HEADER__transfer");
void YS__CACHE_BUFF__HEADER__transfer(CObj* o) {
    CArr* a;
    CEnt* e;
    switch (o->state) {
    case 0:
        break;
    case 1: {
        if (o->u.s.id < 0) break;
        if (ge10k(o->x28)) break;
        a = o->arr;
        e = bar_find_nth(a, 32, 0);
        if (e == 0 || e->x8 == 0) break;
        CEnt* e2 = bar_find_nth(a, 31, 0);
        if (e2 == 0 || e2->x8 == 0) break;
        o->next = 2;
        o->u.s.res = SOUND__setSe(o->u.s.id, e2->x8, e2->xc, e->x8, e->xc, func_00170178, o);
        return;
    }
    case 2: {
        a = o->arr;
        s32 n = a->n;
        u32* p = o->u.ids;
        s32 i;
        for (i = 0; i < n; i++) {
            CHdr* h = (CHdr*)cbh_find_00170240(*p, -1);
            if (h) YS__CACHE_BUFF__remove_header(h, 0);
            e = bar_find_nth(a, -1, i);
            u32 sz = (e->xc + 0x7ff) & ~0x7ff;
            sz = (sz + 0x7f) & ~0x7f;
            CHdr* x = YS__CACHE_BUFF__heap_alloc(0x40);
            u32 q = *p++;
            cbh_ctor_0016fba0(x, q, 5300, sz);
            h = x;
            s32 v = e->x8;
            h->x28 = 10000;
            h->x30 = h->x34 = v;
            bar_relocate(e->x8);
            YS__CACHE_BUFF__Link(h);
        }
        o->next = 3;
        YS__CACHE_BUFF__remove_header(o, 0);
        return;
    }
    }
    o->next = 3;
}
} // n0016fda8

// 0016ffc8 (from src/anon/batch_w24.cpp)
namespace n0016ffc8 {
// Returns a cached file's keep priority; when that is negative for a type-0 file with id
// 2300-2399, 2410-2419 or 2420-2429, returns the id instead.
s32 ys_cache_get_priority(YsCacheHeader* p) asm("ys_cache_get_priority");
s32 ys_cache_get_priority(YsCacheHeader* p) {
    s32 v = p->priority;
    if (v < 0 && p->type == 0) {
        s32 id = p->u38.field_38;
        if ((u32)(id - 2300) < 100 || (u32)(id - 2410) < 10 || (u32)(id - 2420) < 10) return id;
    }
    return v;
}
} // n0016ffc8

// 00170018 (from src/anon/batch_w79.cpp)
namespace n00170018 {
extern s32 D_0034dcc0[] asm("D_0034dcc0");
extern s32 D_0034dcc8[] asm("D_0034dcc8");
s32 ys_cache_get_priority(void*) asm("ys_cache_get_priority");
static inline bool is_big(s32 id) { return id >= 10000; }
// Recomputes a cache header's priority: special ids become 29000, known priorities map
// to 15400+index, other priorities get +10000 (or 30000 if negative); big ids below
// 30000 just get +50.
void YS__CACHE_BUFF__HEADER__clear(YsCacheHeader* p) asm("YS__CACHE_BUFF__HEADER__clear");
void YS__CACHE_BUFF__HEADER__clear(YsCacheHeader* p) {
    s32 i = 0;
    s32 id = p->priority;
    s32 v;
    if (!is_big(id)) {
        for (; i < 2; i++) {
            if (id == D_0034dcc0[i]) { p->priority = 29000; return; }
        }
        i = 0;
        v = ys_cache_get_priority(p);
        p->priority = v;
        for (; i < 13; i++) {
            if (v == D_0034dcc8[i]) { p->priority = i + 15400; return; }
        }
        if (v >= 0) p->priority = v + 10000;
        else p->priority = 30000;
    } else if (id < 30000) {
        p->priority = id + 50;
    }
}
} // n00170018

// 001700e8 (from src/anon/batch_w44.cpp)
namespace n001700e8 {
void YS__CACHE_BUFF__heap_free(void*) asm("YS__CACHE_BUFF__heap_free");
struct List { YsCacheHeader* head; YsCacheHeader* tail; };
extern List ys_cache_buff_list asm("ys_cache_buff_list");
// Removes a header from the cache buffer list and frees its memory.
void YS__CACHE_BUFF__remove_header(YsCacheHeader* n) asm("YS__CACHE_BUFF__remove_header");
void YS__CACHE_BUFF__remove_header(YsCacheHeader* n) {
    YsCacheHeader* prev;
    YsCacheHeader* h = ys_cache_buff_list.head;
    if (n == h) {
        ys_cache_buff_list.head = n->next;
        prev = 0;
    } else {
        prev = h;
        while (prev->next != n) prev = prev->next;
        prev->next = n->next;
    }
    if (n == ys_cache_buff_list.tail) ys_cache_buff_list.tail = prev;
    n->next = 0;
    YS__CACHE_BUFF__heap_free(n);
}
} // n001700e8

// 00170160, 00170178 (never written before)
namespace n00170160 {
void YS__CACHE_BUFF__HEADER__transfer(u32) asm("YS__CACHE_BUFF__HEADER__transfer");
void func_00170160(u32 a0, u32 a1, u32 a2) asm("func_00170160");
void func_00170160(u32 a0, u32 a1, u32 a2) { YS__CACHE_BUFF__HEADER__transfer(a2); }
void func_00170178(u8* p) asm("func_00170178");
void func_00170178(u8* p) { p[1] = 3; }
} // n00170160

// 00170188 (from src/anon/batch_w1788.cpp)
namespace n00170188 {
struct W1788List { YsCacheHeader* first; YsCacheHeader* last; };
extern W1788List ys_cache_buff_list asm("ys_cache_buff_list");
static inline __attribute__((always_inline)) void W1788_link(YsCacheHeader* n, YsCacheHeader* prev) {
    if (!prev) {
        if (!ys_cache_buff_list.first) {
            ys_cache_buff_list.last = n;
            ys_cache_buff_list.first = n;
            n->next = 0;
        } else {
            n->next = ys_cache_buff_list.first;
            ys_cache_buff_list.first = n;
        }
    } else if (prev == ys_cache_buff_list.last) {
        prev->next = n;
        n->next = 0;
        ys_cache_buff_list.last = n;
    } else {
        n->next = prev->next;
        prev->next = n;
    }
}
// Inserts a cache buffer into the cache list ordered by priority.
void YS__CACHE_BUFF__Link(YsCacheHeader* n) asm("YS__CACHE_BUFF__Link");
void YS__CACHE_BUFF__Link(YsCacheHeader* n) {
    YsCacheHeader* prev = 0;
    YsCacheHeader* cur;
    while ((cur = prev ? prev->next : ys_cache_buff_list.first) != 0) {
        if (n->priority >= 0) {
            if (n->priority < cur->priority) break;
        } else {
            if (cur->priority < 0 && n->priority < cur->priority) break;
        }
        prev = cur;
    }
    W1788_link(n, prev);
}
} // n00170188

// 00170240 (from src/anon/batch_wcx.cpp)
namespace n00170240 {
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
s32 strcmp(char*, u32) asm("strcmp");
static inline YsCacheHeader* NextA(YsCacheHeader* n) { if (!n) return ys_cache_buff_list; return n->next; }
// Returns the loaded cache file with the given name (and priority, unless -1), or 0.
YsCacheHeader* YS__CACHE_BUFF__SearchByName(u32, u32, u32, u32) asm("_Z28YS__CACHE_BUFF__SearchByNamejjjj");
YsCacheHeader* YS__CACHE_BUFF__SearchByName(u32 name, u32 id, u32, u32)
{
    YsCacheHeader* n = 0;
    while ((n = NextA(n))) {
        if (strcmp(n->name, name)) continue;
        if ((s32)id == -1 || id == (u32)n->priority) return n;
    }
    return 0;
}
} // n00170240

// 001702e0 (from src/anon/batch_w206.cpp)
namespace n001702e0 {
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
static inline __attribute__((always_inline)) YsCacheHeader* nxt1702e0(YsCacheHeader* p) {
    if (p == 0) return ys_cache_buff_list;
    return p->next;
}
// Finds the file cache entry that holds the given address.
YsCacheHeader* YS__CACHE_BUFF__SearchByAddr(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28YS__CACHE_BUFF__SearchByAddrjjjj");
YsCacheHeader* YS__CACHE_BUFF__SearchByAddr(u32 a0, u32 a1, u32 a2, u32 a3) {
    YsCacheHeader* p = 0;
    while ((p = nxt1702e0(p))) {
        if (p->addr == a0) return p;
    }
    return 0;
}
} // n001702e0

// 00170320 (from src/anon/batch_w57.cpp)
namespace n00170320 {
void YS__CACHE_BUFF__HEADER__clear(void*) asm("YS__CACHE_BUFF__HEADER__clear");
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
static inline YsCacheHeader* CacheNext(YsCacheHeader* n) { if (!n) return ys_cache_buff_list; return n->next; }
// Clears all cache buffers whose priority is at or above (or at or below for negative values) the limit.
void CacheBuffClear(s32 n) asm("_ZN2YS10CACHE_BUFF5ClearEi");
void CacheBuffClear(s32 n) {
    YsCacheHeader* cur = 0;
    while ((cur = CacheNext(cur))) {
        if (n >= 0 ? cur->priority >= n : cur->priority <= n) YS__CACHE_BUFF__HEADER__clear(cur);
    }
}
} // n00170320

// 001703a8 (from src/anon/batch_w8007.cpp)
namespace n001703a8 {
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
void YS__CACHE_BUFF__remove_header(YsCacheHeader*, s32) asm("YS__CACHE_BUFF__remove_header");
// Removes every cached file with the given priority.
void w8007_wtarget_001703a8(u32 id) asm("_Z32YS__CACHE_BUFF__RemoveByPriorityjjjj");
void w8007_wtarget_001703a8(u32 id) {
    YsCacheHeader* n;
    for (YsCacheHeader* p = ys_cache_buff_list; __builtin_expect(p != 0, 0); p = n) {
        n = p->next;
        if (p->priority == id) YS__CACHE_BUFF__remove_header(p, 1);
    }
}
} // n001703a8

// 00170400 (from src/anon/batch_w2383.cpp)
namespace n00170400 {
extern u8 ys_cache_buff_list[] asm("ys_cache_buff_list");
YsCacheHeader* w2383_find(u32, u32) asm("_Z28YS__CACHE_BUFF__SearchByNamejjjj");
s32 w2383_file_size(u32) asm("_ZN2YS4FILE7GetSizeEPKc");
void w2383_header_ctor(YsCacheHeader*, u32, u32, u32) asm("_ZN2YS10CACHE_BUFF6HEADERC1EPKcij");
void list_unlink_off60(void*, YsCacheHeader*) asm("list_unlink_off60");
YsCacheHeader* YS__CACHE_BUFF__heap_alloc(u32) asm("YS__CACHE_BUFF__heap_alloc");
void YS__CACHE_BUFF__Link(YsCacheHeader*) asm("YS__CACHE_BUFF__Link");
// Starts reading a file into the cache buffer: reuses an existing entry for `name`/`id`
// if present, otherwise allocates heap of `size`, builds a header and links it. Returns
// the cache header.
YsCacheHeader* YS__CACHE_BUFF__ReadRequestSub(u32 name, u32 id, u32 size, u32 d) asm("_Z30YS__CACHE_BUFF__ReadRequestSubjjjj");
YsCacheHeader* YS__CACHE_BUFF__ReadRequestSub(u32 name, u32 id, u32 size, u32 d)
{
    YsCacheHeader* p = w2383_find(name, id);
    if (p) { p->state = 0; return p; }
    p = w2383_find(name, (u32)-1);
    if (p) {
        bool spare = p->priority >= 10000;
        if (!spare) {
            if (id == 2301 || id == 5002) p = 0;
            else { p->state = 0; return p; }
        } else {
            list_unlink_off60(ys_cache_buff_list, p);
            p->state = 0;
            p->u38.field_38 = p->priority;
            p->priority = id;
        }
    }
    if (!p) {
        if (size == 0) size = (w2383_file_size(name) + 2047) & ~2047;
        size = (size + 127) & ~127;
        YsCacheHeader* n = YS__CACHE_BUFF__heap_alloc(64);
        w2383_header_ctor(n, name, id, size);
        p = n;
    }
    p->addr = 0;
    YS__CACHE_BUFF__Link(p);
    return p;
}
} // n00170400

// 00170518 (from src/anon/tiny_wrappers_more.cpp)
namespace n00170518 {
u32 YS__CACHE_BUFF__ReadRequestSub(u32, u32, u32, u32) asm("YS__CACHE_BUFF__ReadRequestSub");
u32 func_00170518(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00170518");
u32 func_00170518(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__CACHE_BUFF__ReadRequestSub(a0, a1, a2, a3);
}
} // n00170518

// 00170530 (from src/anon/batch_w17.cpp)
namespace n00170530 {
YsCacheHeader* YS__CACHE_BUFF__ReadRequestSub(u32, u32, u32) asm("YS__CACHE_BUFF__ReadRequestSub");
// Queues a file cache read of the appendix type with the given sub id.
YsCacheHeader* YS__CACHE_BUFF__ReadRequestApdx(u32 a, u32 b, s32 c, u32 d) asm("YS__CACHE_BUFF__ReadRequestApdx");
YsCacheHeader* YS__CACHE_BUFF__ReadRequestApdx(u32 a, u32 b, s32 c, u32 d) {
    YsCacheHeader* v = YS__CACHE_BUFF__ReadRequestSub(a, b, d);
    v->type = 1;
    v->u38.s.field_38_lo = c;
    v->u38.s.field_3a = -1;
    return v;
}
} // n00170530

// 00170570 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00170570 {
u32 YS__CACHE_BUFF__ReadRequestSub(u32, u32, u32, u32) asm("YS__CACHE_BUFF__ReadRequestSub");
// Queues a read request for a pack file into the cache (priority 5300) and tags its
// header as a pack.
u32 YS__CACHE_BUFF__ReadRequestPack(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__CACHE_BUFF__ReadRequestPack");
u32 YS__CACHE_BUFF__ReadRequestPack(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r5;
    r5 = (u32)((s32)0u + (5300));
    r2 = YS__CACHE_BUFF__ReadRequestSub(r4, r5, r6, r7);
    ((YsCacheHeader*)r2)->u38.field_38 = r16;
    r15 = (u32)((s32)0u + (2));
    ((YsCacheHeader*)r2)->type = (u8)r15;
    return r2;
}
} // n00170570

// 001705a8 (from src/anon/batch_w82.cpp)
namespace n001705a8 {
struct Q0017 { YsCacheHeader* head; YsCacheHeader* tail; };
extern Q0017 D_0034dcb8 asm("D_0034dcb8");
extern struct { YsCacheHeader* first; } ys_cache_buff_list asm("ys_cache_buff_list");
void list_unlink_off60(void*, YsCacheHeader*) asm("list_unlink_off60");
void YS__CACHE_BUFF__Link(YsCacheHeader*) asm("YS__CACHE_BUFF__Link");
static inline bool Expired0017(YsCacheHeader* p) { return !(p->priority < 10000); }
static inline YsCacheHeader* Step0017(YsCacheHeader* c)
{
    YsCacheHeader* n = c->next;
    YS__CACHE_BUFF__Link(c);
    return n;
}
// Moves the expired entries of the cache buffer list onto a separate list, then processes each of
// them.
void YS__CACHE_BUFF__clearLink(void) asm("YS__CACHE_BUFF__clearLink");
void YS__CACHE_BUFF__clearLink(void)
{
    YsCacheHeader* p;
    YsCacheHeader* n;
    D_0034dcb8.head = 0;
    D_0034dcb8.tail = 0;
    p = ys_cache_buff_list.first;
    if (p) {
        do {
            n = p->next;
            if (Expired0017(p)) {
                list_unlink_off60(&ys_cache_buff_list, p);
                if (!D_0034dcb8.tail) {
                    D_0034dcb8.tail = p;
                    D_0034dcb8.head = p;
                    p->next = 0;
                } else {
                    D_0034dcb8.tail->next = p;
                    p->next = 0;
                    D_0034dcb8.tail = p;
                }
            }
            p = n;
        } while (n);
    }
    for (p = D_0034dcb8.head; p; ) p = Step0017(p);
}
} // n001705a8

// 00170670 (from src/anon/batch_w273.cpp)
namespace n00170670 {
extern u32 ys_cache_buff_end asm("ys_cache_buff_end");
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
extern u32 ys_cache_buff_flush_limit asm("ys_cache_buff_flush_limit");
extern u32 ys_cache_buff_block_sizes[] asm("ys_cache_buff_block_sizes");
extern u8 D_004fa440[] asm("D_004fa440");
void YS__CACHE_BUFF__clearLink(void) asm("YS__CACHE_BUFF__clearLink");
s32 cache_priority_get_category(s32) asm("cache_priority_get_category");
void YS__CACHE_BUFF__remove_header(YsCacheHeader*, s32) asm("YS__CACHE_BUFF__remove_header");
// Compacts the cache buffer: walks the loaded file headers and removes the ones whose
// priority category allows freeing.
void YS__CACHE_BUFF__FlushCompaction(void) asm("YS__CACHE_BUFF__FlushCompaction");
void YS__CACHE_BUFF__FlushCompaction(void) {
  u32 a[7];
  s32 i;
  s32 n = 0;
  YS__CACHE_BUFF__clearLink();
  for (i = 1; i < 7; i++) a[i] = 0;
  a[0] = (u32)D_004fa440;
  u32 lim = ys_cache_buff_end;
  YsCacheHeader* p = ys_cache_buff_list;
  while (p) {
    s32 t = p->priority;
    p->flags = 0;
    YsCacheHeader* nx = p->next;
    if (t >= 0) {
      s32 k = cache_priority_get_category(t);
      if (a[k] == 0) {
        a[k] = a[0];
        a[0] += ys_cache_buff_block_sizes[k];
      }
      p->addr = a[k];
      a[k] += p->size;
      if (a[0] < a[k]) a[0] = a[k];
      u8 big = p->priority >= 10000;
      if (big) {
        if (lim < a[k] || n >= 128) YS__CACHE_BUFF__remove_header(p, 0);
      }
    } else {
      lim -= p->size;
      p->addr = lim;
    }
    p = nx;
    n++;
  }
  ys_cache_buff_flush_limit = lim;
}
} // n00170670

// 001707d8 (from src/anon/batch_wcx.cpp)
namespace n001707d8 {
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
extern u32 ys_cache_buff_flush_limit asm("ys_cache_buff_flush_limit");
void YS__CACHE_BUFF__remove_header(YsCacheHeader*, s32) asm("YS__CACHE_BUFF__remove_header");
void YS__CACHE_BUFF__HEADER__flush(YsCacheHeader*) asm("YS__CACHE_BUFF__HEADER__flush");
// Flushes the whole cache buffer: removes entries above the limit and flushes the rest,
// then removes every entry flagged for removal (flag 0x2).
void YS__CACHE_BUFF__flush_all(void) asm("YS__CACHE_BUFF__flush_all");
void YS__CACHE_BUFF__flush_all(void)
{
    u32 lim = ys_cache_buff_flush_limit;
    YsCacheHeader* n = ys_cache_buff_list;
    while (n) {
        YsCacheHeader* nx = n->next;
        if (n->priority >= 0 && lim < n->addr + n->size) YS__CACHE_BUFF__remove_header(n, 0);
        else YS__CACHE_BUFF__HEADER__flush(n);
        n = nx;
    }
    n = ys_cache_buff_list;
    while (n) {
        YsCacheHeader* nx = n->next;
        if (n->flags & 2) YS__CACHE_BUFF__remove_header(n, 0);
        n = nx;
    }
}
} // n001707d8

// 00170888 (from src/anon/auto80_199_queue.cpp)
namespace n00170888 {
// Waits for cache entry `a0` to flush, then, unless all entries have high priority,
// compacts the cache, sets the compaction flag and waits again.
void func_00170888(u32 a0) asm("func_00170888");
void func_00170888(u32 a0) {
    u32 s0 = a0;

    if (a0 != 0) {
        YS__CACHE_BUFF__WaitFlush(a0);
    }

    YS__CACHE_BUFF__IsFlushingList();
    if (ys_cache_all_priority_high() != 0) {
        return;
    }

    YS__CACHE_BUFF__FlushCompaction();
    ys_cache_buff_flush_request = 1;

    if (s0 != 0) {
        YS__CACHE_BUFF__WaitFlush(s0);
    }
}
} // n00170888

// 001708f8 (from src/anon/batch_w28.cpp)
namespace n001708f8 {
u32 cache_buff_alloc(const char*, s32) asm("_ZN2YS10CACHE_BUFF5AllocEPKci");
YsCacheHeader* YS__CACHE_BUFF__SearchByName(const char*, s32) asm("YS__CACHE_BUFF__SearchByName");
void func_00170e58(void) asm("func_00170e58");
static inline bool cache_header_full(YsCacheHeader* h) { return h->priority >= 10000; }
// Takes a buffer for a cached file, adding a reference to it; probably stops the game if the cache is full.
u32 cache_buff_alloc(const char* name, s32 n) {
    YsCacheHeader* h = YS__CACHE_BUFF__SearchByName(name, n);
    if (h == 0 || cache_header_full(h)) func_00170e58();
    h->ref_count++;
    return h->addr;
}
} // n001708f8

// 00170950 (from src/anon/tiny_jal_wrappers.cpp)
namespace n00170950 {
u32 YS__CACHE_BUFF__SearchByAddr(u32, u32, u32, u32) asm("YS__CACHE_BUFF__SearchByAddr");
// Finds a cached file by its address and drops one reference from it.
u32 func_00170950(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00170950");
u32 func_00170950(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r2 = YS__CACHE_BUFF__SearchByAddr(r4, r5, r6, r7);
    r15 = (u32)(((YsCacheHeader*)r2)->ref_count);
    r15 = (u32)((s32)r15 + (-1));
    ((YsCacheHeader*)r2)->ref_count = (u16)r15;
    return r2;
}
} // n00170950

// 00170978 (from src/anon/auto80_199_queue.cpp)
namespace n00170978 {
// Cache buffer load status for file `a0`: returns 0 if not cached or a high-priority
// entry, 1 if still loading, 2 if loaded with no users, otherwise the state (3).
u32 func_00170978(u32 a0) asm("func_00170978");
u32 func_00170978(u32 a0) {
    YsCacheHeader* v0 = (YsCacheHeader*)YS__CACHE_BUFF__SearchByName(a0, (u32)-1);
    u32 result = 0;

    if (v0 != 0) {
        u32 t7 = (u32)(v0->priority < 10000);
        t7 ^= 1;
        if (t7 == 0) {
            u32 state = v0->state;
            if (state != 3) {
                return 1;
            }

            u16 t7h = v0->ref_count;
            result = 2;
            if (t7h != 0) {
                result = state;
            }
        }
    }

    return result;
}
} // n00170978

// 001709d0 (from src/anon/auto80_199_queue.cpp)
namespace n001709d0 {
// Removes cache buffer entry `a0`: unlinks its header and fixes the priority chain.
void YS__CACHE_BUFF__Destroy(s32 a0) asm("YS__CACHE_BUFF__Destroy");
void YS__CACHE_BUFF__Destroy(s32 a0) {
    s32 s0 = a0;
    u32 a0v = ys_cache_buff_list;

    if (a0v == 0) {
        return;
    }

loop:
    u32 s1 = (u32)((YsCacheHeader*)a0v)->next;

    if (s0 >= 0) {
        if (((YsCacheHeader*)a0v)->priority < s0) {
            goto next;
        }
    } else {
        if (s0 < ((YsCacheHeader*)a0v)->priority) {
            goto next;
        }
    }

    YS__CACHE_BUFF__remove_header(a0v, 1);

next:
    if (s1 != 0) {
        a0v = s1;
        goto loop;
    }
}
} // n001709d0

// 00170a50 (from src/anon/tiny_auto80_queue.cpp)
namespace n00170a50 {
u32 YS__CACHE_BUFF__remove_header(...) asm("YS__CACHE_BUFF__remove_header");
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
// Removes every header of the file cache list.
void func_00170a50(void) asm("func_00170a50");
void func_00170a50(void) {
    u32 a0 = (u32)ys_cache_buff_list;
    while (a0 != 0u) {
        u32 next = (u32)((YsCacheHeader*)a0)->next;
        YS__CACHE_BUFF__remove_header(a0, 1u);
        a0 = next;
    }
}
} // n00170a50

// 00170a90 (from src/anon/batch_wcx2.cpp)
namespace n00170a90 {
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
s32 strcmp(const char*, const char*) asm("strcmp");
void YS__CACHE_BUFF__remove_header(YsCacheHeader*, s32) asm("YS__CACHE_BUFF__remove_header");
static inline YsCacheHeader* Next170a90(YsCacheHeader* n) { if (n == 0) return ys_cache_buff_list; return n->next; }
static inline bool Ok170a90(YsCacheHeader* n) { return n->priority >= 10000; }
// Removes the first loaded cache file with the given name that is allowed to be removed.
void YS__CACHE_BUFF__remove_by_name(const char* name) asm("YS__CACHE_BUFF__remove_by_name");
void YS__CACHE_BUFF__remove_by_name(const char* name)
{
    YsCacheHeader* n = 0;
    while ((n = Next170a90(n)) != 0) {
        if (strcmp(n->name, name) == 0 && Ok170a90(n)) {
            YS__CACHE_BUFF__remove_header(n, 1);
            return;
        }
    }
}
} // n00170a90

// 00170b30 (from src/anon/batch_w80.cpp)
namespace n00170b30 {
extern s32 D_0034dca8 asm("D_0034dca8");
extern u32 D_01c5c440[] asm("D_01c5c440");
extern u32 ys_cache_buff_end asm("ys_cache_buff_end");
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
void YS__CACHE_BUFF__remove_header(YsCacheHeader*, u32) asm("YS__CACHE_BUFF__remove_header");
static inline bool func_00170b30_locked(YsCacheHeader* b) { return b->priority >= 10000; }
// Takes a fixed-size block from the top of the cache buffer (rounded up to 128 bytes),
// records its size on the fixed stack and drops or removes cached files that now overlap
// it. Returns the new top.
u32 YS__CACHE_BUFF__FixAlloc(u32 size) asm("YS__CACHE_BUFF__FixAlloc");
u32 YS__CACHE_BUFF__FixAlloc(u32 size) {                   
    YsCacheHeader* b;
    size += 127; size &= ~127;
    D_0034dca8--;
    D_01c5c440[D_0034dca8] = size;
    ys_cache_buff_end -= size;
    for (b = ys_cache_buff_list; b; ) {
        YsCacheHeader* next = b->next;
        if (ys_cache_buff_end < b->field_34 + b->size) {
            if (!func_00170b30_locked(b)) { b->state = 0; b->field_34 = 0; }
            else YS__CACHE_BUFF__remove_header(b, 0);
        }
        b = next;
    }
    return ys_cache_buff_end;
}
} // n00170b30

// 00170c00 (from src/anon/tiny_auto80_solver.cpp)
namespace n00170c00 {
void func_00170c00(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_00170c00");
extern u32 D_0034dca8 asm("D_0034dca8");
extern u32 ys_cache_buff_end asm("ys_cache_buff_end");
extern u8 D_01c5c440 asm("D_01c5c440");
// Debug timing helper: adds the next value from a table to a running sum and moves to
// the next entry.
void func_00170c00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_00170c00");
void func_00170c00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = *(u32*)&D_0034dca8;
    u32* values = (u32*)&D_01c5c440;
    u32 sum = *(volatile u32*)&ys_cache_buff_end;
    u32 value = values[idx];
    *(volatile u32*)&D_0034dca8 = idx + 1;
    *(volatile u32*)&ys_cache_buff_end = sum + value;
}
} // n00170c00

// 00170c38 (from src/anon/tiny_auto80.cpp)
namespace n00170c38 {
u32 ys_cache_flush_is_requested(u32 a0, u32 a1, u32 a2, u32 a3) asm("ys_cache_flush_is_requested");
extern volatile u8 D_0034dcac_g asm("ys_cache_buff_flush_request");
// Returns 1 if a cache global is not 1.
u32 ys_cache_flush_is_requested(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r2 = (u32)D_0034dcac_g;

    r2 = (u32)(r2 & 0x00ffu);
    r2 = (u32)(r2 ^ 0x0001u);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
} // n00170c38

// 00170c50 (from src/anon/batch_w64.cpp)
namespace n00170c50 {
s32 ys_cache_flush_is_requested(void) asm("ys_cache_flush_is_requested");
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
static inline YsCacheHeader* next_70c50(YsCacheHeader* n) {
    if (!n) return ys_cache_buff_list;
    return n->next;
}
// Returns 1 while the object cache buffer is still flushing (or loading) files, else 0.
s32 YS__CACHE_BUFF__IsFlushingList(void) asm("YS__CACHE_BUFF__IsFlushingList");
s32 YS__CACHE_BUFF__IsFlushingList(void) {
    if (ys_cache_flush_is_requested()) return 1;
    YsCacheHeader* n = 0;
    while ((n = next_70c50(n))) {
        bool dead = !(n->priority < 10000);
        if (dead) continue;
        u8 k = n->state;
        if (!k) continue;
        if (k != 3) return 1;
    }
    return 0;
}
} // n00170c50

// 00170cd0 (from src/anon/batch_w24.cpp)
namespace n00170cd0 {
u8 func_001688b8(void) asm("func_001688b8");
u8 func_002ba200(void) asm("func_002ba200");
u8 YS__CACHE_BUFF__IsFlushingList(void) asm("YS__CACHE_BUFF__IsFlushingList");
u8 YS__CACHE_BUFF__IsFlushing(void) asm("YS__CACHE_BUFF__IsFlushing");
u8 YS__CACHE_BUFF__IsFlushing(void) {
    if (func_001688b8() || func_002ba200()) return 1;
    return YS__CACHE_BUFF__IsFlushingList();
}
} // n00170cd0

// 00170d18 (from src/anon/tiny_jal_wrappers.cpp)
namespace n00170d18 {
u32 YS__CACHE_BUFF__SearchByAddr(u32, u32, u32, u32) asm("YS__CACHE_BUFF__SearchByAddr");
// Returns the data address of the cached file at an address.
u32 obj_get_payload(u32 a0, u32 a1, u32 a2, u32 a3) asm("obj_get_payload");
u32 obj_get_payload(u32 a0, u32 a1, u32 a2, u32 a3) {                    
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = YS__CACHE_BUFF__SearchByAddr(r4, r5, r6, r7);
    r2 = (u32)&((YsCacheHeader*)r2)->u38;
    return r2;
}
} // n00170d18

// 00170d38 (from src/anon/batch_w40.cpp)
namespace n00170d38 {
extern s32 D_01c5f478 asm("D_01c5f478");
// Returns the category of a cache priority value (fixed ids and ranges), or 0.
s32 cache_priority_get_category(s32 x) asm("cache_priority_get_category");
s32 cache_priority_get_category(s32 x) {
    if (x == 1010) return 1;
    if ((u32)(x - 2300) < 100) return 2;
    if ((u32)(x - 2410) < 10) return 3;
    if ((u32)(x - 2420) < 10) return 4;
    if ((u32)(x - 5000) < 100) return 5;
    if ((u32)(x - 5100) < 100 && D_01c5f478 > 0) return 6;
    return 0;
}
} // n00170d38

// 00170db0 (from src/anon/tiny_jal_wrappers.cpp)
namespace n00170db0 {
u32 YS__CACHE_BUFF__SearchByName(u32, u32, u32, u32) asm("YS__CACHE_BUFF__SearchByName");
// Returns the priority of the cached file with the given name.
u32 YS__CACHE_BUFF__GetPriority(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__CACHE_BUFF__GetPriority");
u32 YS__CACHE_BUFF__GetPriority(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r5 = (u32)((s32)0u + (-1));
    r2 = YS__CACHE_BUFF__SearchByName(r4, r5, r6, r7);
    r2 = (u32)((YsCacheHeader*)r2)->priority;
    return r2;
}
} // n00170db0

// 00170dd0 (from src/anon/batch_w25.cpp)
namespace n00170dd0 {
s32 YS__CACHE_BUFF__IsFlushing(void) asm("YS__CACHE_BUFF__IsFlushing");
void func_00102448(void*, u32) asm("func_00102448");
void YS__CACHE_BUFF__WaitFlush(void* a) asm("YS__CACHE_BUFF__WaitFlush");
void YS__CACHE_BUFF__WaitFlush(void* a) {
    while (YS__CACHE_BUFF__IsFlushing()) func_00102448(a, 0);
}
} // n00170dd0

// 00170e18 (from src/anon/auto200_999.cpp)
namespace n00170e18 {
extern u32 ys_cache_buff_list asm("ys_cache_buff_list");
// Returns 1 if every entry in the cache buffer list has priority 10000 or more (or the
// list is empty), else 0.
u32 ys_cache_all_priority_high() asm("ys_cache_all_priority_high");
u32 ys_cache_all_priority_high() {
    u32 p = ys_cache_buff_list;
    u32 ret = 1;
    if (p != 0) {
        while (1) {
            s32 v = ((YsCacheHeader*)p)->priority;
            ret = 0;
            v = v < 10000;
            v ^= 1;
            u32 next = (u32)((YsCacheHeader*)p)->next;
            if (v == 0) {
                break;
            }
            p = next;
            if (p != 0) {
                continue;
            }
            ret = 1;
            break;
        }
    }
    return ret;
}
} // n00170e18

// 00170e58 (from src/anon/tiny_auto80_queue.cpp)
namespace n00170e58 {
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
// Walks to the end of the cache buffer list (probably a leftover with no effect).
void func_00170e58(void) asm("func_00170e58");
void func_00170e58(void) {
    u32 t6 = 0u;
    u32 t5 = (u32)ys_cache_buff_list;
    while (1) {
        u32 t7 = t5;
        if (t6 != 0u) {
            t7 = (u32)((YsCacheHeader*)t6)->next;
        }
        if (t7 == 0u) break;
        t6 = t7;
    }
}
} // n00170e58

// 00170e80 (from src/anon/batch_w42.cpp)
namespace n00170e80 {
extern s32 ys_cache_buff_end asm("ys_cache_buff_end");
extern YsCacheHeader* ys_cache_buff_list asm("ys_cache_buff_list");
extern u8 D_004fa440[] asm("D_004fa440");
// Returns the free space in the object cache buffer between the low and high priority
// ends.
s32 YS__CACHE_BUFF__GetFreeSize(void) asm("YS__CACHE_BUFF__GetFreeSize");
s32 YS__CACHE_BUFF__GetFreeSize(void)
{
    s32 end = ys_cache_buff_end;
    s32 start = (s32)D_004fa440;
    YsCacheHeader* n = 0;
    while ((n = n ? n->next : ys_cache_buff_list) != 0) {
        bool big = n->priority >= 10000;
        if (big) continue;
        if (n->priority >= 0) start = n->addr + n->size;
        else end = n->addr;
    }
    return end - start;
}
} // n00170e80

// 00170ee8 (from src/anon/batch_w26.cpp)
namespace n00170ee8 {
struct Pair { u32 a, b; };
extern Pair ys_cache_buff_list asm("ys_cache_buff_list");
extern Pair D_0034dcb8 asm("D_0034dcb8");
// Clears the cache buffer lists at startup.
void unit_0016e8f8__static_init_and_destroy(s32 a, s32 b) asm("unit_0016e8f8__static_init_and_destroy");
void unit_0016e8f8__static_init_and_destroy(s32 a, s32 b) {
    if (b == 0xffff && a == 1) {
        ys_cache_buff_list.b = 0;
        ys_cache_buff_list.a = 0;
    }
    if (b == 0xffff && a == 1) {
        D_0034dcb8.b = 0;
        D_0034dcb8.a = 0;
    }
}
} // n00170ee8

// 00170f38 (from src/ys/traps.cpp)
struct BD_VALUE;
namespace n00170f38 {
void unit_0016e8f8__static_init_and_destroy(s32, s32) asm("unit_0016e8f8__static_init_and_destroy");
}
namespace YS {
void trap_sysobj_is_exist(BD_VALUE* bd) {
    (void)bd;
    n00170f38::unit_0016e8f8__static_init_and_destroy(1, 0xffff);
}
}
