/*
 * System overview: layout text, layout files and the memory card file layer.
 * What it does in the game: sets the text of 2D layouts, loads layout files, and does the
 * bookkeeping for save files on the memory card: file names and paths, the save icon (icon.sys)
 * and title, copying between save RAM and the data buffer, directory and free space information,
 * broken/usable data checks, and the save time.
 * Main classes: Tz::LayMsg (SetLayNum/SetSeqNum/setMsg); Tz::LayFile (Init, getFileAddress);
 * Tz::MCard (CreateBuffer/End, GetSystemMode, MakeFname/GetFname/GetFullPathFname,
 * MakeIconsys/MakeTitle, CopySaveRam2DataBuff/CopyDataBuff2SaveRam, GetDirInfo/UpdateDirInfo,
 * UpdateLocalInfo/ChkLocalInfo, SetFreeSize, SetFileInfo, isBrokenData/isEnableData/isFileUse,
 * SetSaveTime, SetFindSystem/ResetFindSystem, CheckSystem).
 * Connections: the save/load menus (unit_002588e8.cpp) and the save data block
 * (src/common/saveram.cpp).
 */
// Linked unit 0x0023f5b8-0x00241c40: Tz::LayMsg, Tz::LayFile, Tz::MCard (gap functions written here).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../ishi/sequence.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_obj.hpp"
#include "../tozawa/layout.hpp"
#include "../tozawa/laymsg.hpp"
#include "../tozawa/layfile.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/mcard.hpp"
#include "unit_0023f5b8_mcard.hpp"

// 0023f5b8 (was src/anon/batch_w3699.cpp)
namespace n0023f5b8 {
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
u32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
struct O24 { u8 pad[0x20]; u32 v; s32 id;
  void set(s32 n) { if (n >= 0 && n != id) { u32 r = YS__MESSAGE__Get(n); id = n; v = r; } }
};
void Tz__LayMsg__setMsg_2(O24* o, s32 id) asm("_Z20Tz__LayMsg__setMsg_2i");
// Sets the message id of a layout text object.
/*TARGET 0023f5b8*/
void Tz__LayMsg__setMsg_2(O24* o, s32 id) asm("_Z20Tz__LayMsg__setMsg_2i");
void Tz__LayMsg__setMsg_2(O24* o, s32 id) {
    // the original saves s2 without using it (an eliminated pseudo); an s2 pin reproduces the save
    register s32 k asm("$18");
    asm volatile("" : "=r"(k));
    dk_obj2d_is_registered(o);
    o->set(id);
}
}  // namespace n0023f5b8

// 0023f618 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0023f618 {
// Sets field_20 of a layout object to the given value and field_24 to -1.
/*TARGET 0023f618*/
void func_0023f618(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0023f618jjjj");
void func_0023f618(u32 layBaseObjArg, u32 a1, u32 a2, u32 a3) {
    u32 layBaseObj = layBaseObjArg, r5 = a1, r6 = a2, r7 = a3, r15;
    r15 = (u32)((s32)0u + (-1));
    ((LayBaseObj*)layBaseObj)->field_20 = r5;
    ((LayBaseObj*)layBaseObj)->field_24 = r15;
}
}  // namespace n0023f618

// 0023f628 (was src/anon/batch_w17.cpp)
namespace n0023f628 {
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
/*TARGET 0023f628*/
void laybase_set_field40(LayBaseObj* p, u32 a) asm("laybase_set_field40");
void laybase_set_field40(LayBaseObj* p, u32 a) {
    dk_obj2d_is_registered(p);
    p->field_40 = a;
}
}  // namespace n0023f628

// 0023f660 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0023f660 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns field 0x40 of a layout object (after checking it is registered).
/*TARGET 0023f660*/
u32 laybase_get_field40(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19laybase_get_field40jjjj");
u32 laybase_get_field40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = dk_obj2d_is_registered(r4, r5, r6, r7);
    r2 = ((LayBaseObj*)r16)->field_40;
    return r2;
}
}  // namespace n0023f660

// 0023f688 (was src/anon/batch_w18.cpp)
namespace n0023f688 {
// 0014d8d0: moved to src/anon/unit_0014d680.cpp

u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
/*TARGET 0023f688*/
// 0x00226a78: definition moved into src/anon/unit_00224780.cpp

void laybase_set_field28(LayBaseObj* p, u32 v) asm("laybase_set_field28");
// 0x00226a78: definition moved into src/anon/unit_00224780.cpp

void laybase_set_field28(LayBaseObj* p, u32 v) {
    dk_obj2d_is_registered(p);
    p->field_28 = v;
}
}  // namespace n0023f688

// 0023f6c0 (was src/anon/batch_w19.cpp)
namespace n0023f6c0 {
u8 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
/*TARGET 0023f6c0*/
void laybase_set_field48(LayBaseObj* p, u32 a) asm("laybase_set_field48");
void laybase_set_field48(LayBaseObj* p, u32 a) {
    dk_obj2d_is_registered(p);
    p->field_48 = a;
}
}  // namespace n0023f6c0

// 0023f6f8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023f6f8 {
// 0x002251c8: definition moved into src/anon/unit_00224780.cpp

extern "C" u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 func_0023a918(...) asm("func_0023a918");
// Returns the top byte of the layout's current value (probably its state), or 0 when the
// layout is not shown.
/*TARGET 0023f6f8*/
u32 func_0023f6f8(u32 a0, u32 a1) asm("_Z13func_0023f6f8jj");
u32 func_0023f6f8(u32 a0, u32 a1) {
    LayBaseObj* layBaseObj = (LayBaseObj*)a0;
    u32 result = 0;

    if (dk_obj2d_is_registered(a0, a1) == 0) {
        return result;
    }
    u32 t7 = layBaseObj->field_1c;
    if (t7 == 0) {
        return result;
    }
    result = func_0023a918(t7) >> 24;
    return result;
}
}  // namespace n0023f6f8

// 0023f740 (was src/anon/batch_w20.cpp)
namespace n0023f740 {
void dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
/*TARGET 0023f740*/
// 0x00236a18: definition moved into src/anon/unit_00236180.cpp

void entry_set_field68(LayBaseObj* p, u32 a) asm("entry_set_field68");
// 0x00236a18: definition moved into src/anon/unit_00236180.cpp

void entry_set_field68(LayBaseObj* p, u32 a) {
    dk_obj2d_is_registered(p);
    p->field_44 = a;
}
}  // namespace n0023f740

// 0023f778 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023f778 {
// Copies the three layout numbers into a layout message (offset 44).
/*TARGET 0023f778*/
void Tz__LayMsg__SetLayNum(u32 a0, u32 a1) asm("_Z21Tz__LayMsg__SetLayNumjj");
void Tz__LayMsg__SetLayNum(u32 a0, u32 a1) {  // copy_3halfwords_44
    a0 += 44;
    s32 t5 = 0;
    while (1) {
        u16 t7 = *(u16*)a1;
        t5 += 1;
        s32 t6 = (t5 < 3);
        *(u16*)a0 = t7;
        a1 += 2;
        if (t6 == 0) {
            break;
        }
        a0 += 2;
    }
}
}  // namespace n0023f778

// 0023f7a8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023f7a8 {
// Copies the three sequence numbers into a layout message (offset 50).
/*TARGET 0023f7a8*/
void Tz__LayMsg__SetSeqNum(u32 a0, u32 a1) asm("_Z21Tz__LayMsg__SetSeqNumjj");
void Tz__LayMsg__SetSeqNum(u32 a0, u32 a1) {  // copy_3halfwords_50
    a0 += 50;
    s32 t5 = 0;
    while (1) {
        u16 t7 = *(u16*)a1;
        t5 += 1;
        s32 t6 = (t5 < 3);
        *(u16*)a0 = t7;
        a1 += 2;
        if (t6 == 0) {
            break;
        }
        a0 += 2;
    }
}
}  // namespace n0023f7a8

// 0023f7d8 (was src/tozawa/laymsg.cpp)
namespace Tz { // method 0023f7d8
/*TARGET 0023f7d8*/
s32 LayMsg::getSequence() { return reinterpret_cast<LayMsgLayout*>(this)->sequence; }
}  // Tz

// 0023f7e0 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n0023f7e0 {
u32 Tz__LayFile__Init(u32, u32, u32, u32) asm("_Z17Tz__LayFile__Initjjjj");
extern u8 tz_lay_file_vtable asm("tz_lay_file_vtable");
/*TARGET 0023f7e0*/
u32 layfile_construct(u32 layFileObj, u32 a1, u32 a2, u32 a3) asm("_Z17layfile_constructjjjj");
u32 layfile_construct(u32 layFileObj, u32 a1, u32 a2, u32 a3) {
    ((LayFileObj*)layFileObj)->vtbl = (u32)&tz_lay_file_vtable;
    return Tz__LayFile__Init(layFileObj, a1, a2, a3);
}
}  // namespace n0023f7e0

// 0023f800 (was src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n0023f800 {
u32 Tz__LayFile__Init(u32, u32, u32, u32) asm("_Z17Tz__LayFile__Initjjjj");
extern u8 tz_lay_file_vtable asm("tz_lay_file_vtable");
/*TARGET 0023f800*/
u32 func_0023f800(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0023f800jjjj");
u32 func_0023f800(u32 layFileObj, u32 a1, u32 a2, u32 a3) {
    ((LayFileObj*)layFileObj)->vtbl = (u32)&tz_lay_file_vtable;
    return Tz__LayFile__Init(layFileObj, a1, a2, a3);
}
}  // namespace n0023f800

// 0023f820 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0023f820 {
u32 layfile_release(u32, u32, u32, u32) asm("_Z15layfile_releasejjjj");
extern u8 tz_lay_file_vtable asm("tz_lay_file_vtable");
// Layout file destructor body: puts back its vtable and releases the file.
/*TARGET 0023f820*/
u32 Tz__LayFile__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22Tz__LayFile__dtor_basejjjj");
u32 Tz__LayFile__dtor_base(u32 layFileObjArg, u32 a1, u32 a2, u32 a3) {
    u32 layFileObj = layFileObjArg, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&tz_lay_file_vtable;
    ((LayFileObj*)layFileObj)->vtbl = r15;
    u32 (*fp_call4_0023f8c8)(u32, u32, u32, u32) = layfile_release;
    r2 = fp_call4_0023f8c8(layFileObj, r5, r6, r7);
    return r2;
}
}  // namespace n0023f820

// 0023f848 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0023f848 {
u32 layfile_release(u32, u32, u32, u32) asm("_Z15layfile_releasejjjj");
extern u8 tz_lay_file_vtable asm("tz_lay_file_vtable");
// Layout file destructor body: puts back its vtable and releases the file.
/*TARGET 0023f848*/
u32 func_0023f848(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0023f848jjjj");
u32 func_0023f848(u32 layFileObjArg, u32 a1, u32 a2, u32 a3) {
    u32 layFileObj = layFileObjArg, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&tz_lay_file_vtable;
    ((LayFileObj*)layFileObj)->vtbl = r15;
    u32 (*fp_call4_0023f8c8)(u32, u32, u32, u32) = layfile_release;
    r2 = fp_call4_0023f8c8(layFileObj, r5, r6, r7);
    return r2;
}
}  // namespace n0023f848

// 0023f870 (was src/anon/batch_w21.cpp)
namespace n0023f870 {
void layfile_release(void*) asm("layfile_release");
void func_00106420(void*) asm("func_00106420");
extern u32 tz_lay_file_vtable asm("tz_lay_file_vtable");
// Layout file destructor: releases the file and frees itself.
/*TARGET 0023f870*/
void Tz__LayFile__dtor_delete(void** p) asm("Tz__LayFile__dtor_delete");
void Tz__LayFile__dtor_delete(void** p) {
    *p = &tz_lay_file_vtable;
    layfile_release(p);
    func_00106420(p);
}
}  // namespace n0023f870

// 0023f8a8 (was src/anon/tiny_auto80.cpp)
namespace n0023f8a8 {
void Tz__LayFile__Init(u32, u32, u32, u32) asm("_Z17Tz__LayFile__Initjjjj");
/*TARGET 0023f8a8*/
// 0022c410: moved to src/sasa/event_countdown.cpp (linked unit)

void Tz__LayFile__Init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17Tz__LayFile__Initjjjj");
// 0022c410: moved to src/sasa/event_countdown.cpp (linked unit)

void Tz__LayFile__Init(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    LayFileObj* o = (LayFileObj*)r4;
    *(volatile u32*)&o->count_24 = 0u;
    o->data = 0u;
    *(volatile u8*)&o->loaded = (u8)0u;
    o->count_28 = 0u;
    *(volatile u32*)&o->count_25 = 0u;
    *(volatile u32*)&o->count_29 = 0u;
}
}  // namespace n0023f8a8

// 0023f8c8 (was src/anon/batch_w203.cpp)
namespace n0023f8c8 {
// to_161f48_arg1
void layfile_free_data(void*) asm("layfile_free_data");
// 0x00152ab8: definition moved into src/anon/unit_0014ecb8.cpp

// 00159c20: moved to src/harata/libdk/talkcamera.cpp

void layfile_release(LayFileObj* a) asm("_Z15layfile_releasejjjj");
/*TARGET 0023f8c8*/
void layfile_release(LayFileObj* a) asm("_Z15layfile_releasejjjj");
void layfile_release(LayFileObj* a) {
  if (a->loaded) layfile_free_data(a);
  a->data = 0;
}
}  // namespace n0023f8c8

// 0023f900 (was src/tozawa/layfile.cpp)
namespace Tz { // method 0023f900
/*TARGET 0023f900*/
// 0x002a1cd8: definition moved into src/anon/unit_002a0908.cpp

s32 LayFile::getFileAddress() const {
    return reinterpret_cast<const FileAddressLayout*>(this)->fileAddress;
}
}  // Tz

// 0023f908 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023f908 {
u32 bar_find_nth(...) asm("bar_find_nth");
/*TARGET 0023f908*/
// entry_array_find_nth

u32 func_0023f908(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023f908jjjjjjjj");
// entry_array_find_nth

u32 func_0023f908(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = r5;
    r6 = r5;
    r5 = (u32)((s32)0u + (29));
    r14 = ((u32*)(u32)r4)[4];
    r15 = ((s32)r15 < (s32)r14);
    r2 = 0u;
    if (r15 != 0u) {
        r4 = ((u32*)(u32)r4)[1];
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
        r2 = ((u32*)(u32)r2)[2];
    }
    return r2;
}
}  // namespace n0023f908

// 0023f948 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023f948 {
u32 bar_find_nth(...) asm("bar_find_nth");
/*TARGET 0023f948*/
// entry_array_find_nth

u32 func_0023f948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023f948jjjjjjjj");
// entry_array_find_nth

u32 func_0023f948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = r5;
    r6 = r5;
    r5 = (u32)((s32)0u + (28));
    r14 = ((u32*)(u32)r4)[2];
    r15 = ((s32)r15 < (s32)r14);
    r2 = 0u;
    if (r15 != 0u) {
        r4 = ((u32*)(u32)r4)[1];
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
        r2 = ((u32*)(u32)r2)[2];
    }
    return r2;
}
}  // namespace n0023f948

// 0023f988 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023f988 {
u32 bar_find_nth(...) asm("bar_find_nth");
/*TARGET 0023f988*/
// entry_array_find_nth

u32 func_0023f988(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023f988jjjjjjjj");
// entry_array_find_nth

u32 func_0023f988(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = r5;
    r6 = r5;
    r5 = (u32)((s32)0u + (24));
    r14 = ((u32*)(u32)r4)[5];
    r15 = ((s32)r15 < (s32)r14);
    r2 = 0u;
    if (r15 != 0u) {
        r4 = ((u32*)(u32)r4)[1];
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
        r2 = ((u32*)(u32)r2)[2];
    }
    return r2;
}
}  // namespace n0023f988

// 0023f9c8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023f9c8 {
u32 bar_find_nth(...) asm("bar_find_nth");
/*TARGET 0023f9c8*/
// entry_array_find_nth

u32 func_0023f9c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023f9c8jjjjjjjj");
// entry_array_find_nth

u32 func_0023f9c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r15 = r5;
    r6 = r5;
    r5 = (u32)((s32)0u + (25));
    r14 = ((u32*)(u32)r4)[3];
    r15 = ((s32)r15 < (s32)r14);
    r2 = 0u;
    if (r15 != 0u) {
        r4 = ((u32*)(u32)r4)[1];
        r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
        r2 = ((u32*)(u32)r2)[2];
    }
    return r2;
}
}  // namespace n0023f9c8

// 0023fa08 (was src/anon/batch_w38.cpp)
namespace n0023fa08 {
void LeadDataSetText(LayFileObj*, u32) asm("_ZN2Tz15LeadDataSetTextEPvj");
// 0x002344c0: definition moved into src/anon/unit_002335e8.cpp

u32 bar_count_type(u32, s32) asm("bar_count_type");
// Sets the layout text id and counts its entries of each type.
/*TARGET 0023fa08*/
void LeadDataSetText(LayFileObj* p, u32 id) asm("_ZN2Tz15LeadDataSetTextEPvj");
void LeadDataSetText(LayFileObj* p, u32 id) {
    p->data = id;
    p->count_28 = bar_count_type(id, 28);
    p->count_29 = bar_count_type(p->data, 29);
    p->count_25 = bar_count_type(p->data, 25);
    p->count_24 = bar_count_type(p->data, 24);
}
}  // namespace n0023fa08

// 0023fa70 (was src/anon/tiny_wrappers_more.cpp)
namespace n0023fa70 {
u32 YS_CACHE_BUFF_ReadRequest(u32, u32, u32, u32) asm("_ZN2YS10CACHE_BUFF11ReadRequestEPKcij");
/*TARGET 0023fa70*/
u32 func_0023fa70(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0023fa70jjjj");
u32 func_0023fa70(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_CACHE_BUFF_ReadRequest(a1, a2, 0x00000000u, a3);
}
}  // namespace n0023fa70

// 0023fa90 (was src/anon/batch_w18.cpp)
namespace n0023fa90 {
void* func_001708f8(const char*, s32) asm("func_001708f8");
void func_0023fa08(void*, void*) asm("func_0023fa08");
void LayFile_alloc(LayFileObj* self, const char* name) asm("_ZN2Tz7LayFile5allocEPKc");
/*TARGET 0023fa90*/
void LayFile_alloc(LayFileObj* self, const char* name) asm("_ZN2Tz7LayFile5allocEPKc");
void LayFile_alloc(LayFileObj* self, const char* name) {
    func_0023fa08(self, func_001708f8(name, -1));
    self->loaded = 1;
}
}  // namespace n0023fa90

// 0023fad0 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023fad0 {
u32 func_00170950(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00170950jjjjjjjj");
u32 layfile_free_data(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z17layfile_free_datajjjjjjjj");
// Layout file: frees its data and marks it not loaded.
/*TARGET 0023fad0*/
u32 layfile_free_data(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z17layfile_free_datajjjjjjjj");
u32 layfile_free_data(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r4 = ((LayFileObj*)r4)->data;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170950)(r4, r5, r6, r7, r8, r9, r10, r11);
    ((LayFileObj*)r16)->data = 0u;
    ((LayFileObj*)r16)->loaded = (u8)0u;
    return r2;
}
}  // namespace n0023fad0

// 0023fb00 (was src/anon/batch_w10.cpp)
namespace n0023fb00 {
void save_stack_alloc(void) asm("save_stack_alloc");
extern s32 save_stack_heap asm("save_stack_heap");
extern s32 save_stack_count asm("save_stack_count");
/*TARGET 0023fb00*/
// 0x002346c0: definition moved into src/anon/unit_002335e8.cpp

void save_stack_open(s32 a) asm("save_stack_open");
// 0x002346c0: definition moved into src/anon/unit_002335e8.cpp

void save_stack_open(s32 a) {
    save_stack_heap = a;
    save_stack_alloc();
    save_stack_count = 0;
}
}  // namespace n0023fb00

// 0023fb28 (was src/anon/batch_w6.cpp)
namespace n0023fb28 {
void save_stack_free(void) asm("save_stack_free");
extern u32 save_stack_heap asm("save_stack_heap");
extern u32 save_stack_count asm("save_stack_count");
// Closes the save stack: frees it and clears its count.
/*TARGET 0023fb28*/
void save_stack_close(void) asm("save_stack_close");
void save_stack_close(void) {
    save_stack_free();
    save_stack_heap = 0;
    save_stack_count = 0;
}
}  // namespace n0023fb28

// 0023fb58 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023fb58 {
extern u32 save_stack_heap asm("save_stack_heap");
// Allocates from the global heap, passing the caller address for debugging.
/*TARGET 0023fb58*/
u32 global_heap_alloc_caller(u32 a0) asm("_Z24global_heap_alloc_callerj");
u32 global_heap_alloc_caller(u32 a0) {
    u32 a1 = a0;
    u32 a2 = (u32)__builtin_return_address(0);
    a0 = save_stack_heap;
    u32 t7 = *(u32*)a0;
    u32 v0 = *(u32*)t7;
    return ((u32(*)(u32, u32, u32))v0)(a0, a1, a2);
}
}  // namespace n0023fb58

// 0023fb90 (was src/anon/batch_w23.cpp)
namespace n0023fb90 {
// 0x00237540: definition moved into src/anon/unit_00237068.cpp

extern void* save_stack_heap asm("save_stack_heap");
// Frees a memory block from the menu heap, if set.
/*TARGET 0023fb90*/
void global_heap_free_if_set(void* a) asm("global_heap_free_if_set");
void global_heap_free_if_set(void* a) {
    if (a) {
        void* o = save_stack_heap;
        (*(void (**)(void*, void*))((*(u8**)o) + 4))(o, a);
    }
}
}  // namespace n0023fb90

// 0023fbc8 (was src/anon/tiny_auto80_solver.cpp)
// shared by the functions below (was copied into each namespace)
struct SaveStackV;
struct SaveStackV { u32 f_0; u32 f_4; };

namespace n0023fbc8 {
u32 global_heap_alloc_caller(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z24global_heap_alloc_callerjjjjjjjj");
u32 save_stack_alloc(void) asm("_Z16save_stack_allocv");
extern u8 save_stack_table asm("save_stack_table");
extern u8 save_stack_top asm("save_stack_top");
extern SaveStackV save_stack_heap asm("save_stack_heap");
// Allocates the save stack table (128 bytes) and its stack (256 bytes).
/*TARGET 0023fbc8*/
u32 save_stack_alloc(void) asm("_Z16save_stack_allocv");
u32 save_stack_alloc(void) {
    u32 result = ((u32(*)(u32))global_heap_alloc_caller)(128);
    *(u32*)((u8*)&save_stack_table) = result;
    result = ((u32(*)(u32))global_heap_alloc_caller)(256);
    *(u32*)((u8*)&save_stack_top) = result;
    save_stack_heap.f_4 = result;
    return result;
}
}  // namespace n0023fbc8

// 0023fc08 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023fc08 {
void global_heap_free_if_set(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z23global_heap_free_if_setjjjjjjjj");
u32 save_stack_free(void) asm("_Z15save_stack_freev");
extern u8 save_stack_table asm("save_stack_table");
extern SaveStackV save_stack_heap asm("save_stack_heap");
extern u8 save_stack_top asm("save_stack_top");
// Frees the two save stack buffers and clears the stack.
/*TARGET 0023fc08*/
u32 save_stack_free(void) asm("_Z15save_stack_freev");
u32 save_stack_free(void) {
    ((u32(*)(u32))global_heap_free_if_set)(*(u32*)((u8*)&save_stack_table));
    u32 result = ((u32(*)(u32))global_heap_free_if_set)(save_stack_heap.f_4);
    *(u32*)((u8*)&save_stack_top) = 0;
    return result;
}
}  // namespace n0023fc08

// 0023fc40 (was src/anon/auto80_199_queue.cpp)
namespace n0023fc40 {
// One 8-byte entry of the save stack table at save_stack_table (save_stack_count entries used, data copied to save_stack_top).
struct SaveStackEnt {
    u32 ptr;          // 0x0 copy destination
    u32 size;         // 0x4 bytes copied
};
typedef char check_SaveStackEnt_size[(sizeof(SaveStackEnt) == 8) ? 1 : -1];
// Pushes `sizeArg` bytes from `a0` onto the save stack and records their address and size. Returns
// the copy's address (the old stack top).
/*TARGET 0023fc40*/
u32 save_stack_push(u32 a0, u32 a1) asm("_Z15save_stack_pushjj");
u32 save_stack_push(u32 a0, u32 sizeArg) {
    u32 size = sizeArg;
    u32 t7 = save_stack_top;
    u32 result = memcpy(t7, a0, size);

    u32 ptr = save_stack_top;
    u32 t6 = save_stack_count;
    u32 t7a = save_stack_table;
    t6 = t6 << 3;
    ((SaveStackEnt*)(t6 + t7a))->ptr = ptr;

    u32 t7b = save_stack_count;
    u32 t6a = save_stack_table;
    t7b = t7b << 3;
    ((SaveStackEnt*)(t7b + t6a))->size = size;

    u32 t6b = save_stack_top;
    u32 t7c = save_stack_count;
    t6b = t6b + size;
    save_stack_top = t6b;
    t7c = t7c + 1;
    save_stack_count = t7c;
    return result;
}
}  // namespace n0023fc40

// 0023fcd0 (was src/anon/batch_w39.cpp)
namespace n0023fcd0 {
// --- 0023fcd0
// Pops the top entry of a stack and makes its first word current.
struct S23f { u32 a; u32 b; };
extern u32 save_stack_top asm("save_stack_top");
extern s32 save_stack_count asm("save_stack_count");
extern S23f* save_stack_table asm("save_stack_table");
void memcpy(u32, u32, u32) asm("memcpy");
// Pops the last save stack entry, copying its saved data back.
/*TARGET 0023fcd0*/
void save_stack_pop(u32 x) asm("save_stack_pop");
void save_stack_pop(u32 x) {
    S23f* e = &save_stack_table[save_stack_count];
    memcpy(x, e[-1].a, e[-1].b);
    save_stack_top = e[-1].a;
    save_stack_count--;
}
}  // namespace n0023fcd0

// 0023fd30 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n0023fd30 {
/*TARGET 0023fd30*/
u32 global_flag_nonzero(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19global_flag_nonzerojjjj");
extern s32 save_stack_count asm("save_stack_count");
u32 global_flag_nonzero(u32 a0, u32 a1, u32 a2, u32 a3) {  // global_flag_nonzero
    return 0 < save_stack_count;
}
}  // namespace n0023fd30

// 0023fd40 (was src/anon/auto80_199_queue.cpp)
namespace n0023fd40 {
// Sets up the memory card system with allocator `a0`: creates the buffers, resets state
// and stores whether the card is formatted (probably) in bit 8 of the save buffer flags.
/*TARGET 0023fd40*/
void func_0023fd40(u32 a0) asm("_Z13func_0023fd40j");
void func_0023fd40(u32 a0) {
    McSaveBuf* s17 = (McSaveBuf*)func_001058e8();
    u32 s16 = a0;
    mcard_allocator = s16;
    func_002422b8(s16);
    Tz__MCard__CreateBuffer();
    func_002400f8(0);

    McSaveBuf* v0 = (McSaveBuf*)func_001058e8();
    u32 r = func_00241ed8(v0->field_0c);
    u32 t6 = 0xFFFFFEFFu;
    u32 t7 = s17->field_419c.w;
    t7 = t7 & t6;
    t7 = t7 | ((r & 1u) << 8);
    s17->field_419c.w = t7;
}
}  // namespace n0023fd40

// 0023fdc0 (was src/anon/tiny_auto80_fptr0.cpp)
namespace n0023fdc0 {
u32 Tz__MCard__End() asm("_Z14Tz__MCard__Endv");
u32 Tz__Crc__Term() asm("_Z13Tz__Crc__Termv");
/*TARGET 0023fdc0*/
// 0x00236478: definition moved into src/anon/unit_00236180.cpp

u32 mcard_shutdown(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14mcard_shutdownjjjj");
// 0x00236478: definition moved into src/anon/unit_00236180.cpp

extern u32 mcard_allocator asm("mcard_allocator");
// Memory card shutdown: ends the card system and the CRC helper.
u32 mcard_shutdown(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    u32 (*fp_call0_00240000)() = Tz__MCard__End;
    r2 = fp_call0_00240000();
    u32 (*fp_call0_002422f0)() = Tz__Crc__Term;
    r2 = fp_call0_002422f0();
    mcard_allocator = 0u;
    return r2;
}
}  // namespace n0023fdc0

// 0023fdf0 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023fdf0 {
extern u32 mcard_allocator asm("mcard_allocator");
// Allocates memory card work memory, passing the caller address for debugging.
/*TARGET 0023fdf0*/
u32 tz_mcard_alloc_caller(u32 a0) asm("_Z21tz_mcard_alloc_callerj");
u32 tz_mcard_alloc_caller(u32 a0) {
    u32 a1 = a0;
    u32 a2 = (u32)__builtin_return_address(0);
    a0 = mcard_allocator;
    u32 t7 = *(u32*)a0;
    u32 v0 = *(u32*)t7;
    return ((u32(*)(u32, u32, u32))v0)(a0, a1, a2);
}
}  // namespace n0023fdf0

// 0023fe28 (was src/anon/batch_w11.cpp)
namespace n0023fe28 {
// 0x00237578: definition moved into src/anon/unit_00237068.cpp

typedef void (*VFn2)(void*, void*);
extern void* mcard_allocator asm("mcard_allocator");
// Frees a memory card buffer through the card allocator if it is set.
/*TARGET 0023fe28*/
void tz_mcard_free_if_set(void* a) asm("tz_mcard_free_if_set");
void tz_mcard_free_if_set(void* a) {
    if (a) {
        void* o = mcard_allocator;
        (*(VFn2*)((*(u8**)o) + 4))(o, a);
    }
}
}  // namespace n0023fe28

// 0023fe60 (was src/anon/batch_w1949_nsa.c)
namespace n0023fe60 {
extern s32 mcard_allocator asm("mcard_allocator");
extern u8* mcard_fname_buf asm("mcard_fname_buf");
extern u8* mcard_dir_path asm("mcard_dir_path");
extern u8* mcard_save_buf asm("mcard_save_buf");
extern u8* m_card_info asm("m_card_info");
extern u8* mcard_local_save_list asm("mcard_local_save_list");
extern u8* mcard_dir_entries asm("mcard_dir_entries");
extern u8* D_0035eca0 asm("D_0035eca0");
extern void* mcard_mcsys asm("mcard_mcsys");
u8* func_001063f0(s32, s32) asm("func_001063f0");
u8* func_001063c0(s32, s32) asm("func_001063c0");
void* memset(void*, int, unsigned int) asm("_Z6memsetjjjj");
s32 round_up_1024(s32) asm("round_up_1024");
void Tz__McSys__McSys(void*, s32) asm("Tz__McSys__McSys");
typedef struct W1949_Hd { s8 a; u8 pad; s16 b; } W1949_Hd;
// Allocates the memory card buffers: file name, save data (the larger of the two save
// sizes, in KB pages), card info, directory buffers (64-byte aligned) and the memory
// card system object.
/*TARGET 0023fe60*/
void Tz__MCard__CreateBuffer(void) asm("Tz__MCard__CreateBuffer");
void Tz__MCard__CreateBuffer(void) {
    mcard_fname_buf = func_001063f0(0x50, mcard_allocator); memset(mcard_fname_buf, 0, 0x50);
    mcard_dir_path = func_001063f0(0x1a, mcard_allocator); memset(mcard_dir_path, 0, 0x1a);
    s32 a = round_up_1024(0x8a58);
    s32 sz;
    if (a > round_up_1024(0x10fc0)) sz = round_up_1024(0x8a58); else sz = round_up_1024(0x10fc0);
    sz = sz << 10;
    mcard_save_buf = func_001063f0(sz, mcard_allocator); memset(mcard_save_buf, 0, sz);
    m_card_info = func_001063c0(0xc68, mcard_allocator); memset(m_card_info, 0, 0xc68);
    ((W1949_Hd*)m_card_info)->a = -1;
    ((W1949_Hd*)m_card_info)->b = -1;
    mcard_local_save_list = func_001063c0(0xf80, mcard_allocator); memset(mcard_local_save_list, 0, 0xf80);
    D_0035eca0 = func_001063f0(0x1900, mcard_allocator); memset(D_0035eca0, 0, 0x1900);
    u8* p = D_0035eca0;
    u32 m = (u32)p & 0x3f;
    if (m != 0) p = p - m + 0x40;
    mcard_dir_entries = p;
    void* q = func_001063c0(8, mcard_allocator);
    Tz__McSys__McSys(q, mcard_allocator);
    mcard_mcsys = q;
}
}  // namespace n0023fe60

// 00240000 (was src/anon/batch_w78.cpp)
namespace n00240000 {
void func_00106450(void*) asm("_Z13func_00106450Pv");
void func_00106420(void*) asm("_Z13func_00106420Pv");
void Tz__McSys__dtor(void*) asm("_Z15Tz__McSys__dtorPv");
extern void* mcard_fname_buf asm("mcard_fname_buf");
extern void* mcard_dir_path asm("mcard_dir_path");
extern void* mcard_save_buf asm("mcard_save_buf");
extern void* m_card_info asm("m_card_info");
extern void* mcard_local_save_list asm("mcard_local_save_list");
extern u32 mcard_dir_entries asm("mcard_dir_entries");
extern void* D_0035eca0 asm("D_0035eca0");
extern void* mcard_mcsys asm("mcard_mcsys");
void Tz__MCard__End(void) asm("_Z14Tz__MCard__Endv");
// Shuts down the memory card system: frees the file name, save, card info, local save list and two
// other buffers, clears the directory entry count and destroys the McSys object.
/*TARGET 00240000*/
void Tz__MCard__End(void) asm("_Z14Tz__MCard__Endv");
void Tz__MCard__End(void) {
    if (mcard_fname_buf) { func_00106450(mcard_fname_buf); mcard_fname_buf = 0; }
    if (mcard_dir_path) { func_00106450(mcard_dir_path); mcard_dir_path = 0; }
    if (mcard_save_buf) { func_00106450(mcard_save_buf); mcard_save_buf = 0; }
    if (m_card_info) { func_00106420(m_card_info); m_card_info = 0; }
    if (mcard_local_save_list) { func_00106420(mcard_local_save_list); mcard_local_save_list = 0; }
    if (D_0035eca0) { func_00106450(D_0035eca0); D_0035eca0 = 0; }
    mcard_dir_entries = 0;
    void* p = mcard_mcsys;
    if (p) {
        Tz__McSys__dtor(p);
        func_00106420(p);
        mcard_mcsys = 0;
    }
}
}  // namespace n00240000

// 002400f8 (was src/tozawa/mcard.cpp)
namespace Tz { // method 002400f8
/*TARGET 002400f8*/
extern s32 m_card_system_mode asm("m_card_system_mode");
void MCard::SetSystemMode(s32 mode) {
    m_card_system_mode = mode;
}
}  // Tz

// 00240108 (was src/anon/tiny.cpp)
namespace n00240108 {
/*TARGET 00240108*/
u32 Tz__MCard__GetSystemMode(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24Tz__MCard__GetSystemModejjjj");
extern u32 m_card_system_mode asm("m_card_system_mode");
u32 Tz__MCard__GetSystemMode(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36eb68
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return m_card_system_mode;
}
}  // namespace n00240108

// 00240118 (was src/anon/batch_w93.cpp)
namespace n00240118 {
// VU0 quadword vector helpers (16-byte aligned xyzw).
struct W93V { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline __attribute__((always_inline)) void W93Set(W93V* d, const W93V* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
struct W93Vec { W93V v; W93Vec& operator=(const W93Vec& o) { W93Set(&v, &o.v); return *this; } };
static inline __attribute__((always_inline)) W93Vec operator*(const W93Vec& a, f32 k)
{ W93Vec r; asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory"); return r; }
struct W93Ver { u32 a, b, c; };
void* func_00105c30(void) asm("func_00105c30");
W93Ver* REGION__GetProductCode(void*) asm("REGION__GetProductCode");
// entry12_34cae4
u32 mcard_get_region_fname(void) asm("mcard_get_region_fname");
void sprintf(char*, const char*, ...) asm("sprintf");
extern char str_save_name_fm_wild_fmt[] asm("str_save_name_fm_wild_fmt");
extern char str_save_name_fm_sys_fmt[] asm("str_save_name_fm_sys_fmt");
extern char str_s_s_mcard_fname[] asm("str_s_s_mcard_fname");
extern char str_save_name_fm_num_fmt[] asm("str_save_name_fm_num_fmt");
extern u32 mcard_sys_dir_name asm("mcard_sys_dir_name");
/*TARGET 00240118*/
// Formats the version/build string for the given mode.
void Tz__MCard__GetFname(char* buf, s32 a, s32 mode) asm("Tz__MCard__GetFname");
// Formats the version/build string for the given mode.
void Tz__MCard__GetFname(char* buf, s32 a, s32 mode)
{
    W93Ver* v = REGION__GetProductCode(func_00105c30());  // entry12_34cae4
    if (a < 0) {
        sprintf(buf, str_save_name_fm_wild_fmt, mcard_get_region_fname(), v->a, v->b, v->c);
    } else if (mode == 1) {
        sprintf(buf, str_save_name_fm_sys_fmt, mcard_get_region_fname(), v->a, v->b, v->c);
    } else if (mode == 2) {
        sprintf(buf, str_s_s_mcard_fname, mcard_get_region_fname(), mcard_sys_dir_name);
    } else {
        sprintf(buf, str_save_name_fm_num_fmt, mcard_get_region_fname(), v->a, v->b, v->c, a);
    }
}
}  // namespace n00240118

// 00240240 (was src/anon/batch_w1776_nsa.cpp)
namespace n00240240 {
extern char str_mcard_root[] asm("str_mcard_root");
// 001c6fa8: moved to src/anon/unit_001c6e58.cpp (linked unit)

// 001c7048: moved to src/anon/unit_001c6e58.cpp (linked unit)

void strcpy_w1776(char*, const char*) asm("strcpy");
s32 strlen(const char*) asm("strlen");
void Tz__MCard__GetFname(char*, u32, u32) asm("Tz__MCard__GetFname");
/*TARGET 00240240*/
// Builds "/" + Tz__MCard__GetFname's text in a buffer and copies it twice to dst.
void Tz__MCard__GetFullPathFname(char* dst, u32 a, u32 b) asm("Tz__MCard__GetFullPathFname");
// Builds "/" + Tz__MCard__GetFname's text in a buffer and copies it twice to dst.
void Tz__MCard__GetFullPathFname(char* dst, u32 a, u32 b) {
    char buf[80];
    strcpy_w1776(buf, str_mcard_root);
    s32 l = strlen(buf);
    Tz__MCard__GetFname(&buf[l], a, b);
    l = strlen(buf);
    for (s32 i = 0; i < 2; i++)
        strcpy_w1776(&dst[l * i], buf);
}
}  // namespace n00240240

// 002402e0 (was src/anon/batch_w53.cpp)
namespace n002402e0 {
extern u32 mcard_region_fname asm("mcard_region_fname");
extern u32 mcard_region_prefix_bi asm("mcard_region_prefix_bi");
extern u32 mcard_region_prefix_ba asm("mcard_region_prefix_ba");
extern u32 mcard_region_prefix_be asm("mcard_region_prefix_be");
s32 func_00105c30(void) asm("func_00105c30");
/*TARGET 002402e0*/
// 0x002368e8: definition moved into src/anon/unit_00236180.cpp

u32 mcard_get_region_fname(void) asm("mcard_get_region_fname");
// 0x002368e8: definition moved into src/anon/unit_00236180.cpp

u32 mcard_get_region_fname(void) {
    switch (func_00105c30()) {
    case 1:
    case 8:
        mcard_region_fname = mcard_region_prefix_bi;
        break;
    case 2:
        mcard_region_fname = mcard_region_prefix_ba;
        break;
    default:
        mcard_region_fname = mcard_region_prefix_be;
        break;
    }
    return mcard_region_fname;
}
}  // namespace n002402e0

// 00240360 (was src/anon/batch_w87.cpp)
namespace n00240360 {
// ---- 0x240360 ----
extern void* mcard_fname_buf asm("mcard_fname_buf");
extern char str_mcard_wildcard[] asm("str_mcard_wildcard");
extern char* mcard_icon_sys_name asm("mcard_icon_sys_name");
extern char* mcard_icon_name asm("mcard_icon_name");
extern char* mcard_sys_icon_name asm("mcard_sys_icon_name");
void strcpy(void*, const char*) asm("strcpy");
s32 Tz__MCard__GetSystemMode(void) asm("Tz__MCard__GetSystemMode");
// get_global_36eb68
void Tz__MCard__GetFname(void*, s32, s32) asm("Tz__MCard__GetFname");
// Builds a memory card file name for kind `k` (icon, system icon, or a save file slot).
/*TARGET 00240360*/
void Tz__MCard__MakeFname(s32 k) asm("Tz__MCard__MakeFname");
void Tz__MCard__MakeFname(s32 k) {
    if (k == -5) return;
    if (k == -4) { strcpy(mcard_fname_buf, str_mcard_wildcard); return; }
    if (k == -3) { strcpy(mcard_fname_buf, mcard_icon_sys_name); return; }
    if (k == -2) {
        const char* s;
        if (Tz__MCard__GetSystemMode()) s = mcard_sys_icon_name; else s = mcard_icon_name;
        strcpy(mcard_fname_buf, s);
        return;
    }
    Tz__MCard__GetFname(mcard_fname_buf, k, Tz__MCard__GetSystemMode());
}
}  // namespace n00240360

// 00240430 (was src/anon/tiny.cpp)
namespace n00240430 {
/*TARGET 00240430*/
u32 Tz__MCard__GetFnameBuffer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25Tz__MCard__GetFnameBufferjjjj");
extern u32 mcard_fname_buf asm("mcard_fname_buf");
u32 Tz__MCard__GetFnameBuffer(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return mcard_fname_buf;
}
}  // namespace n00240430

// 00240440 (was src/anon/tiny_more.cpp)
namespace n00240440 {
/*TARGET 00240440*/
// 0x002283e0: definition moved into src/anon/unit_00224780.cpp

u32 round_up_1024(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z13round_up_1024jjjj");
// 0x002283e0: definition moved into src/anon/unit_00224780.cpp

u32 round_up_1024(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 v = (u32)((s32)a0 + (1023)); v = v >> 10; return v; }
}  // namespace n00240440

// 00240450 (was src/anon/batch_w95.cpp)
namespace n00240450 {
struct Cfg84 { u32 d[21]; };
// 0022ad88: moved to src/sasa/musical_input.cpp (linked unit)

extern u8* mcard_save_buf asm("mcard_save_buf");
extern char* mcard_sys_icon_name asm("mcard_sys_icon_name");
extern char* mcard_icon_name asm("mcard_icon_name");
extern Cfg84 D_0035ec30 asm("D_0035ec30");
extern Cfg84 D_0032df74 asm("D_0032df74");
extern u8 str_ps2d[] asm("str_ps2d");
extern u8 mcard_icon_bg_color[] asm("mcard_icon_bg_color");
extern u8 mcard_icon_light_dir[] asm("mcard_icon_light_dir");
extern u8 mcard_icon_light_color[] asm("mcard_icon_light_color");
extern u8 mcard_icon_ambient[] asm("mcard_icon_ambient");
void memset(void*, s32, u32) asm("memset");
void memcpy(void*, const void*, u32) asm("memcpy");
void Tz__MCard__MakeTitle(u8*, s32) asm("Tz__MCard__MakeTitle");
s32 Tz__MCard__GetSystemMode(void) asm("Tz__MCard__GetSystemMode");
// get_global_36eb68
void strcpy(char*, const char*) asm("strcpy");
// Builds the memory card icon.sys header for save slot `n` (into the save buffer if `p`
// is null): background colours, lights, title, and the icon file names (system or
// normal).
/*TARGET 00240450*/
void Tz__MCard__MakeIconsys(McIconSys* p, s32 n) asm("Tz__MCard__MakeIconsys");
void Tz__MCard__MakeIconsys(McIconSys* p, s32 n) {
    if (!p) p = (McIconSys*)mcard_save_buf;
    memset(p, 0, sizeof(McIconSys));
    memcpy(p->magic, str_ps2d, 4);
    p->title_line_offset = 32;
    p->bg_alpha = 96;
    memcpy(p->bg_color, mcard_icon_bg_color, 64);
    memcpy(p->light_dir, mcard_icon_light_dir, 48);
    memcpy(p->light_color, mcard_icon_light_color, 48);
    memcpy(p->ambient, mcard_icon_ambient, 16);
    Tz__MCard__MakeTitle(p->title, n + 1);
    char* s = Tz__MCard__GetSystemMode() ? mcard_sys_icon_name : mcard_icon_name;
    strcpy(p->icon_file, s);
    strcpy(p->copy_icon_file, s);
    strcpy(p->delete_icon_file, s);
    D_0035ec30 = D_0032df74;
}
}  // namespace n00240450

// 002405a8 (was src/anon/batch_w3800.cpp)
namespace n002405a8 {
// Tz__MCard__MakeTitle: build the memory-card save title (Shift-JIS) for slot `slot`:
// header text, game level / completion marks, slot number, item count and play time
// (hours, minutes) added into the template's fullwidth digit characters.

struct W3800_SaveRam {
    u8 pad0[0x249c];
    u32 flag0 : 1;
    u32 : 31;
    u8 pad24a0[0x24f0 - 0x24a0];
    u8 items[1];
};
struct W3800_Item {
    u8 pad0[0xf];
    u8 count;
};
void W3800_memset(void*, s32, u32) asm("_Z6memsetjjjj");
s32 strlen(const char*) asm("strlen");
void* memcpy(void*, const void*, u32) asm("memcpy");
s32 Tz__MCard__GetSystemMode(void) asm("Tz__MCard__GetSystemMode");
s32 W3800_GetGameLevel(W3800_SaveRam*) asm("_ZN7SAVERAM12GetGameLevelEPv");
W3800_SaveRam* W3800_getSaveRam(void) asm("_Z10getSaveRamv");
s32 W3800_isGameComplete(W3800_SaveRam*) asm("_ZN7SAVERAM14isGameCompleteEv");
W3800_Item* W3800_ctarget(void*, u32) asm("_Z31YS__SAVERAM_BATTLE__get_partramjjjj");
void W3800_getPlayTime(u32*, u32*, u32*, u32*) asm("_ZN2dk5Clock18getPlayTimeToHMSMSERjS1_S1_S1_");
extern W3800_SaveRam save_data asm("save_data");
extern const char* mcard_title_game_name asm("mcard_title_game_name");
extern const char* mcard_title_status_template asm("mcard_title_status_template");
extern const char* mcard_title_system_file asm("mcard_title_system_file");
extern const char* D_0035ec18[] asm("D_0035ec18");
extern const char* D_0035ec28 asm("D_0035ec28");
extern const char* D_0035ec2c asm("D_0035ec2c");
// Builds the save file title for `slot` into `buf`: system mode, game level, whether the
// game is complete, the save location and play time.
/*TARGET 002405a8*/
void Tz__MCard__MakeTitle(char* buf, s32 slot) asm("Tz__MCard__MakeTitle");
void Tz__MCard__MakeTitle(char* buf, s32 slot)
{
    W3800_SaveRam* save = &save_data;
    W3800_memset(buf, 0, 0x40);
    s32 len = strlen(mcard_title_game_name);
    memcpy(buf, mcard_title_game_name, len);
    if (Tz__MCard__GetSystemMode() == 0) {
        memcpy(buf + len - 4, D_0035ec18[W3800_GetGameLevel(save)], 2);
        if (W3800_isGameComplete(W3800_getSaveRam())) {
            memcpy(buf + len - 2, D_0035ec2c, 2);
        }
    }
    if (Tz__MCard__GetSystemMode()) {
        memcpy(buf + len, mcard_title_system_file, len);
        return;
    }
    char* line = buf + len;
    memcpy(line, mcard_title_status_template, len);
    buf = line;
    buf += 3;
    s32 v;
    u32 u;
    v = slot / 10; if (v) { line[3] += v; }
    buf += 2;
    v = slot % 10; if (v) { *buf = v + *buf; }
    buf += 8;
    W3800_Item* item;
    if ((u8)save->flag0) item = W3800_ctarget(save->items, 14);
    else item = W3800_ctarget(save->items, 1);
    s32 n = item->count;
    v = n / 10; if (v) { *buf = v + *buf; }
    buf += 2;
    v = n % 10; if (v) { *buf = v + *buf; }
    u32 h, m, s, ms;
    W3800_getPlayTime(&h, &m, &s, &ms);
    buf += 4;
    u32 hour = h;
    s32 big = 0;
    u = hour / 100; if (u) { *buf = u + *buf; big = 1; } else { memcpy(buf - 1, D_0035ec28, 2); }
    hour %= 100;
    buf += 2;
    u = hour / 10; if (u || big) { *buf = u + *buf; } else { memcpy(buf - 1, D_0035ec28, 2); }
    buf += 2;
    v = hour % 10; if (v) { *buf = v + *buf; }
    buf += 4;
    v = m / 10; if (v) { *buf = v + *buf; }
    buf += 2;
    v = m % 10; if (v) { *buf = v + *buf; }
}
}  // namespace n002405a8

// 002408d0 (was src/anon/batch_w88.cpp)
namespace n002408d0 {
s32 round_up_1024(u32) asm("round_up_1024");
/*TARGET 002408d0*/
// 0x00237988: definition moved into src/anon/unit_00237068.cpp

s32 mcard_calc_file_size(u32 mode) asm("mcard_calc_file_size");
// 0x00237988: definition moved into src/anon/unit_00237068.cpp

s32 mcard_calc_file_size(u32 mode) {
    s32 b = 0;
    s32 a = 0;
    if (mode < 2) {
        a = round_up_1024(964);  // round_up_1024
        a += round_up_1024(0x8a58);  // round_up_1024
        a += round_up_1024(0x10fc0);  // round_up_1024
        a = (a + 8) / 5 * 5;
    }
    if (mode == 0 || mode == 2) {
        b = round_up_1024(964);  // round_up_1024
        b += round_up_1024(0x8a58);  // round_up_1024
        b += round_up_1024(1024);  // round_up_1024
        b = (b + 8) / 5 * 5;
    }
    a += b;
    return a;
}
}  // namespace n002408d0

// 002409b8 (was src/anon/batch_w35.cpp)
namespace n002409b8 {
// 0x002343a8: definition moved into src/anon/unit_002335e8.cpp

extern u8* mcard_save_buf asm("mcard_save_buf");
void set_global_crc_m1(void) asm("set_global_crc_m1");
// set_global_crc_m1
void crc_byte_update(void*, u32) asm("crc_byte_update");
/*TARGET 002409b8*/
// crc_byte_update
void savedata_calc_crc(u8* p) asm("savedata_calc_crc");
// crc_byte_update
void savedata_calc_crc(u8* p) {
    if (!p) p = mcard_save_buf;
    set_global_crc_m1();  // set_global_crc_m1
    crc_byte_update(p, 8);  // crc_byte_update
    crc_byte_update(p + 12, 0x10fb4);  // crc_byte_update
}
}  // namespace n002409b8

// 00240a08 (was src/anon/batch_w39.cpp)
namespace n00240a08 {
// --- 00240a08
struct S240 { u32 a; u32 b; u32 c; };
extern S240* mcard_save_buf asm("mcard_save_buf");
u32 savedata_calc_crc(S240*) asm("savedata_calc_crc");
u32 saveram_get_save_magic(void) asm("saveram_get_save_magic");
// Returns whether save data is valid (checksum, magic and version 0x3a).
/*TARGET 00240a08*/
int savedata_is_valid(S240* p) asm("savedata_is_valid");
int savedata_is_valid(S240* p) {
    if (!p) p = mcard_save_buf;
    if (savedata_calc_crc(p) != p->c) return 0;
    if (p->a != saveram_get_save_magic()) return 0;
    return p->b == 0x3a;
}
}  // namespace n00240a08

// 00240a70 (was src/anon/batch_w88.cpp)
namespace n00240a70 {
// round_up_1024
u32 func_001058e8(void) asm("func_001058e8");
void memcpy(void*, u32, u32) asm("memcpy");
u8 mcard_pick_random_available_entry(void) asm("mcard_pick_random_available_entry");
u32 func_00241ed8(u8) asm("func_00241ed8");
u32 savedata_calc_crc(u8*) asm("savedata_calc_crc");
struct B240 { u64 lo : 32; u64 b : 8; u64 f : 1; u64 rest : 23; };
extern u8* mcard_save_buf asm("mcard_save_buf");
extern McBlk84 D_0035ec30 asm("D_0035ec30");
// Copies the live save data into a memory card buffer (the default one when 0), fills in a few
// extra fields and recomputes its CRC.
/*TARGET 00240a70*/
void Tz__MCard__CopySaveRam2DataBuff(McSaveBuf* p) asm("Tz__MCard__CopySaveRam2DataBuff");
void Tz__MCard__CopySaveRam2DataBuff(McSaveBuf* p) {
    if (!p) p = (McSaveBuf*)mcard_save_buf;
    memcpy(p, func_001058e8(), sizeof(McSaveBuf));
    p->field_419c.b = mcard_pick_random_available_entry();
    ((B240*)&p->field_4198)->f = func_00241ed8(p->field_0c) != 0;
    p->field_2444 = D_0035ec30;
    p->crc = savedata_calc_crc((u8*)p);
}
}  // namespace n00240a70

// 00240b48 (was src/anon/batch_w28.cpp)
namespace n00240b48 {
u32 func_001058e8(void) asm("func_001058e8");
void memcpy(u32, u32, u32) asm("memcpy");
extern u32 mcard_save_buf asm("mcard_save_buf");
/*TARGET 00240b48*/
// 0022ae98: moved to src/sasa/musical_input.cpp (linked unit)

void Tz__MCard__CopyDataBuff2SaveRam(u32 a) asm("Tz__MCard__CopyDataBuff2SaveRam");
// 0022ae98: moved to src/sasa/musical_input.cpp (linked unit)

void Tz__MCard__CopyDataBuff2SaveRam(u32 a) {
    if (!a) a = mcard_save_buf;
    memcpy(func_001058e8(), a, 0x10fc0);
}
}  // namespace n00240b48

// 00240b90 (was src/tozawa/mcard.cpp)
namespace Tz { // method 00240b90
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00240b90*/
void MCard::SetSlot(s32 slot) {
    McWork* p = m_card_info;
    p->slot = (u8)slot;
}
}  // Tz

// 00240ba0 (was src/tozawa/mcard.cpp)
namespace Tz { // method 00240ba0
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00240ba0*/
s32 MCard::GetSlot() {
    McWork* p = m_card_info;
    return (s32)p->slot;
}
}  // Tz

// 00240bb0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00240bb0 {
/*TARGET 00240bb0*/
void Tz__MCard__SetFreeSize(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22Tz__MCard__SetFreeSizejjjj");
extern McWork* m_card_info asm("m_card_info");
void Tz__MCard__SetFreeSize(u32 free_size, u32 a1, u32 a2, u32 a3) {  // global_store_half2
    m_card_info->free_size = (u16)free_size;
}
}  // namespace n00240bb0

// 00240bc0 (was src/tozawa/mcard.cpp)
namespace Tz { // method 00240bc0
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00240bc0*/
void MCard::SetPos(s32 pos) {
    McWork* p = m_card_info;
    p->pos = (u8)pos;
}
}  // Tz

// 00240bd0 (was src/anon/tiny_more.cpp)
namespace n00240bd0 {
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00240bd0*/
u32 Tz__MCard__GetPos(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z17Tz__MCard__GetPosjjjj");
u32 Tz__MCard__GetPos(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; McWork* p = m_card_info; return (u32)(s32)p->pos; }
}  // namespace n00240bd0

// 00240be0 (was src/tozawa/mcard.cpp)
namespace Tz { // method 00240be0
u32 memset(u32, u32, u32) asm("_Z6memsetjjjj");
extern u8 D_00360000 asm("D_00360000");
/*TARGET 00240be0*/
u32 MCard::ClearFileInfo() {
    return memset((u32)m_card_info->file, 0, sizeof(m_card_info->file));
}
}  // Tz

// 00240c08 (was src/anon/batch_w2397_nsa.cpp)
namespace n00240c08 {
// Built with -fno-strict-aliasing (_nsa).

struct W2397Sub { s32 a; s32 b; u8 c8; u8 c9; u8 ca; u8 cb; u8 cc; void set9(u8 v) { c9 = v; } void setb(u8 v) { cb = v; } };
struct W2397Ent { s32 x0, x4; u32 fl; s32 xc; W2397Sub s; };
struct W2397Bits64 { u64 lo : 40; u64 hi : 24; };
struct W2397Obj {
    char p0[0xc]; u8 c0c; u8 c0d; char p1[0x2440 - 0xe];
    s32 v2440; s32 v2444; char p2[0x2498 - 0x2448]; u8 c2498; u32 : 0; u32 b249c : 1; u32 : 31;
    char p4[0x24f0 - 0x24a0]; char t24f0[0x4198 - 0x24f0]; u32 w4198; u8 c419c;
};
struct W2397Rec { char p[0xf]; u8 cf; };
s32 func_001058d8(W2397Obj*) asm("func_001058d8");
W2397Rec* YS__SAVERAM_BATTLE__get_partram(void*, s32) asm("YS__SAVERAM_BATTLE__get_partram");
s32 func_0019f880(u8, u8) asm("func_0019f880");
extern W2397Obj* mcard_save_buf asm("mcard_save_buf");
extern W2397Ent* m_card_info asm("m_card_info");
#define W2397_ENT(i) ((W2397Ent*)(((i) << 5) + (u32)m_card_info))
/*TARGET 00240c08*/
// Copies state flags and properties of object o (default mcard_save_buf) into entry i of the m_card_info table.
void Tz__MCard__SetFileInfo(s32 i, W2397Obj* o, u32 fl) asm("Tz__MCard__SetFileInfo");
// Copies state flags and properties of object o (default mcard_save_buf) into entry i of the m_card_info table.
void Tz__MCard__SetFileInfo(s32 i, W2397Obj* o, u32 fl) {
    if (o == 0) o = mcard_save_buf;
    if ((u8)(fl & 1)) m_card_info[i].fl |= 1;
    if (fl & 2) m_card_info[i].fl |= 2;
    if (fl & 0x10) {
        m_card_info[i].fl |= 0x10;
        m_card_info[i].xc = func_0019f880(o->c0d, o->c0c);
        m_card_info[i].s.a = o->v2444;
        m_card_info[i].s.b = o->v2440;
        m_card_info[i].s.c8 = o->c2498;
        if ((u8)o->b249c) W2397_ENT(i)->s.set9(YS__SAVERAM_BATTLE__get_partram(o->t24f0, 14)->cf);
        else W2397_ENT(i)->s.set9(YS__SAVERAM_BATTLE__get_partram(o->t24f0, 1)->cf);
        if (o->c0c >= 19) m_card_info[i].s.ca = 0xff;
        else m_card_info[i].s.ca = o->c0c;
        W2397_ENT(i)->s.setb(o->c419c);
        m_card_info[i].s.cc = ((W2397Bits64*)&o->w4198)->hi & 1;
        if (func_001058d8(o)) m_card_info[i].fl |= 0x10000000;
        else m_card_info[i].fl &= ~0x10000000;
    } else if (fl & 0x40) {
        m_card_info[i].fl |= 0x40;
    } else {
        m_card_info[i].fl |= 0x20;
    }
}
}  // namespace n00240c08

// 00240df8 (was gap)
namespace n00240df8 {
extern McWork* m_card_info asm("m_card_info");
void func_00240df8(s32 i) asm("func_00240df8");
void func_00240df8(s32 i) { m_card_info->file[i].flags = 0; }
}  // namespace n00240df8

// 00240e10 (was src/anon/batch_w19.cpp)
namespace n00240e10 {
void Tz__MCard__MakeFname(void) asm("Tz__MCard__MakeFname");
void YI__MCARD__EntryInfoRoot(s32, u32, s32, u32, s32) asm("YI__MCARD__EntryInfoRoot");
extern McWork* m_card_info asm("m_card_info");
extern u32 mcard_dir_entries asm("mcard_dir_entries");
extern u32 mcard_fname_buf asm("mcard_fname_buf");
/*TARGET 00240e10*/
void Tz__MCard__GetDirInfo(void) asm("Tz__MCard__GetDirInfo");
void Tz__MCard__GetDirInfo(void) {
    Tz__MCard__MakeFname();
    YI__MCARD__EntryInfoRoot(m_card_info->slot, mcard_dir_entries, 99, mcard_fname_buf, 0);
}
}  // namespace n00240e10

// 00240e50 (was src/anon/batch_w3680_nsa.cpp)
namespace n00240e50 {
struct McName { char c[8]; };
struct McSlot {
    union { s32 v; u8 b; } used;
    u8 pad4[0x14];
    McName name;
};
struct McTable {
    s8 port;
    u8 dirty;
    u8 pad2[3];
    s8 hasSystem;
    u8 pad6[2];
    McSlot slot[99];
};
struct McDirEnt {
    u8 pad0[8];
    McName name;
    u8 pad10[4];
    u16 attr;
    u8 pad16[0xa];
    char fname[0x20];
};
extern McTable* m_card_info asm("m_card_info");
extern McDirEnt* mcard_dir_entries asm("mcard_dir_entries");
extern char str_mcard_sys[] asm("str_mcard_sys");
s32 YI_MCARD_GetFileTableMax(s32, s32) asm("_ZN2YI5MCARD15GetFileTableMaxEii");
void memset(void*, s32, u32) asm("_Z6memsetjjjj");
s32 strcmp(const char*, const char*) asm("strcmp");
s32 strlen(const char*) asm("strlen");
static inline s32 num2(u8 a, u8 b) { return (a - '0') * 10 + (b - '0'); }
// Refreshes the memory card directory info: reads the file table and records which save
// files and system file are present. Returns a status.
/*TARGET 00240e50*/
s32 Tz__MCard__UpdateDirInfo(void) asm("Tz__MCard__UpdateDirInfo");
s32 Tz__MCard__UpdateDirInfo(void) {
    McDirEnt* ent = mcard_dir_entries;
    s32 n = YI_MCARD_GetFileTableMax(m_card_info->port, 0);
    s32 i;
    m_card_info->hasSystem = 0;
    memset(m_card_info->slot, 0, sizeof(m_card_info->slot));
    m_card_info->dirty = 0;
    for (i = 0; i < n; i++, ent++) {
        if (ent->attr & 0x20) {
            s32 len = strlen(ent->fname);
            if (len == 18 && strcmp(ent->fname + 0xf, str_mcard_sys) == 0) {
                m_card_info->hasSystem = 1;
            } else if (len == 17) {
                if ((u8)(ent->fname[0xf] - '0') < 10) {
                    s32 idx = num2(ent->fname[0xf], ent->fname[0x10]);
                    m_card_info->slot[idx].used.v = 1;
                    m_card_info->slot[idx].name = ent->name;
                }
            }
        }
    }
    if (m_card_info->hasSystem) n--;
    return n;
}
}  // namespace n00240e50

// 00240fd8 (was src/anon/batch_w7.cpp)
namespace n00240fd8 {
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00240fd8*/
// 0x002367a0: definition moved into src/anon/unit_00236180.cpp

// ORs bits into the flags of entry i (32-byte records); i < 0 means current.
void Tz__MCard__AddDirInfoStat(s32 i, u32 bits) asm("Tz__MCard__AddDirInfoStat");
// 0x002367a0: definition moved into src/anon/unit_00236180.cpp

// ORs bits into the flags of entry i (32-byte records); i < 0 means current.
void Tz__MCard__AddDirInfoStat(s32 i, u32 bits) {
    if (i < 0) i = m_card_info->pos;
    m_card_info->file[i].flags |= bits;
}
}  // namespace n00240fd8

// 00241008 (was src/anon/batch_w95.cpp)
namespace n00241008 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct DirEnt { u8 pad0[16]; u32 size; u16 attr; u8 pad22[10]; char name[32]; };
struct SaveRec { u32 type; u32 size; char name[32]; };
struct SaveList { s32 n; u32 pad; SaveRec rec[1]; };
struct SaveSel { s8 a, b; };
extern SaveSel* m_card_info asm("m_card_info");
extern SaveList* mcard_local_save_list asm("mcard_local_save_list");
extern DirEnt* mcard_dir_entries asm("mcard_dir_entries");
extern char str_mcard_dotdot[] asm("str_mcard_dotdot");
extern char str_mcard_dot[] asm("str_mcard_dot");
void Tz__MCard__MakeFname(s32) asm("Tz__MCard__MakeFname");
s32 func_002349c8(s32, u32) asm("func_002349c8");
void memset(void*, s32, u32) asm("memset");
s32 strcmp(const char*, const char*) asm("strcmp");
// strcmp
void strcpy(char*, const char*) asm("strcpy");
/*TARGET 00241008*/
// Build the list of save files from the directory listing (skipping "." and "..").
s32 Tz__MCard__UpdateLocalInfo(void) asm("Tz__MCard__UpdateLocalInfo");
// Build the list of save files from the directory listing (skipping "." and "..").
s32 Tz__MCard__UpdateLocalInfo(void) {
    DirEnt* e = mcard_dir_entries;
    Tz__MCard__MakeFname(m_card_info->b);
    s32 n = func_002349c8(m_card_info->a, 0);
    memset(mcard_local_save_list, 0, 4);
    mcard_local_save_list->n = n;
    for (s32 i = 0; i < n; i++, e++) {
        if (strcmp(e->name, str_mcard_dotdot) && strcmp(e->name, str_mcard_dot)) {  // strcmp
            strcpy(mcard_local_save_list->rec[i].name, e->name);
            if (e->attr & 0x20) mcard_local_save_list->rec[i].type = 1;
            else mcard_local_save_list->rec[i].type = 2;
            mcard_local_save_list->rec[i].size = e->size;
        }
    }
    return n;
}
}  // namespace n00241008

// 00241160 (was src/anon/batch_w3793.cpp)
namespace n00241160 {
struct Ent { u32 flags; s32 id; char name[32]; };
struct EntX { u32 pad[2]; u32 flags; s32 id; char name[32]; };
struct Tbl { s32 count; s32 pad; Ent e[1]; };
s32 Tz__MCard__GetSystemMode() asm("Tz__MCard__GetSystemMode");
s32 mcard_data_size(s32) asm("mcard_data_size");
s32 strcmp(const char*, const char*) asm("strcmp");
s32 strlen(const char*) asm("strlen");
extern char* mcard_icon_sys_name asm("mcard_icon_sys_name");
extern char* mcard_icon_name asm("mcard_icon_name");
extern char* mcard_sys_icon_name asm("mcard_sys_icon_name");
extern char* mcard_fname_buf asm("mcard_fname_buf");
extern Tbl* mcard_local_save_list asm("mcard_local_save_list");
// Checks the memory card's local info: compares the stored game id and file names
// against what the current system mode expects and checks there is room for the save
// data. Returns a status code (0 when the card is usable).
/*TARGET 00241160*/
s32 Tz__MCard__ChkLocalInfo(void) asm("Tz__MCard__ChkLocalInfo");
s32 Tz__MCard__ChkLocalInfo(void) {
    s32 i;
    s32 r = 0;
    s32 n = mcard_local_save_list->count;
    for (i = 0; i < n; i++) {
        s32 off = (i * 5) << 3;
        if (!(((EntX*)(off + (u32)mcard_local_save_list))->flags & 2)) continue;
        if (strlen(((EntX*)(off + (u32)mcard_local_save_list))->name) == 0) continue;
        if (strcmp(((EntX*)((u32)mcard_local_save_list + off))->name, mcard_icon_sys_name) == 0) {
            r |= 1;
            EntX* e = ((EntX*)(off + (u32)mcard_local_save_list));
            s32 k = 0x3c4;
            if (e->id != k) {
                r |= 0x100;
                e->flags |= 0x10;
            }
        } else {
            const char* s;
            if (Tz__MCard__GetSystemMode()) s = mcard_sys_icon_name; else s = mcard_icon_name;
            if (strcmp(mcard_local_save_list->e[i].name, s) == 0) {
                r |= 2;
                if (mcard_local_save_list->e[i].id != 0x8a58) {
                    r |= 0x200;
                    mcard_local_save_list->e[i].flags |= 0x10;
                }
            } else if (strcmp(mcard_local_save_list->e[i].name, mcard_fname_buf) == 0) {
                r |= 4;
                if (mcard_local_save_list->e[i].id != mcard_data_size(2)) {
                    r |= 0x400;
                    mcard_local_save_list->e[i].flags |= 0x10;
                }
            } else {
                r |= 0x10;
                mcard_local_save_list->e[i].flags |= 0x10;
            }
        }
    }
    return r;
}
}  // namespace n00241160

// 00241320 (was src/anon/batch_w16.cpp)
namespace n00241320 {
void memset(void*, u32, u32) asm("memset");
extern McLocalList* mcard_local_save_list asm("mcard_local_save_list");
/*TARGET 00241320*/
// Clears the current 40-byte slot.
void Tz__MCard__ClrLocalInfo(void) asm("Tz__MCard__ClrLocalInfo");
// Clears the current 40-byte slot.
void Tz__MCard__ClrLocalInfo(void) {
    McLocalList* p = mcard_local_save_list;
    memset(&p->rec[p->cur], 0, sizeof(McLocalRec));
}
}  // namespace n00241320

// 00241358 (was src/anon/batch_w58.cpp)
namespace n00241358 {
// 0x00228240: definition moved into src/anon/unit_00224780.cpp

// Selects the first entry flagged 0x10 and copies its name; returns its index or -1.
struct Ent40 { u32 flags; u32 pad; u8 name[32]; };
struct Tbl40 { s32 n; s32 cur; Ent40 e[1]; };
extern union { Tbl40* p; s32 i; } mcard_local_save_list asm("mcard_local_save_list");
extern union { u32 v; u8 c; } mcard_fname_buf asm("mcard_fname_buf");
void strcpy(u32, void*) asm("strcpy");
// Finds the first memory card file flagged with an error, copies its name and returns
// its index (or -1).
/*TARGET 00241358*/
s32 Tz__MCard__GetErrorFname(void) asm("Tz__MCard__GetErrorFname");
s32 Tz__MCard__GetErrorFname(void) {
    s32 n = mcard_local_save_list.p->n;
    s32 i;
    for (i = 0; i < n; i++) {
        if (mcard_local_save_list.p->e[i].flags & 0x10) {
            mcard_local_save_list.p->cur = i;
            strcpy(mcard_fname_buf.v, mcard_local_save_list.p->e[i].name);
            break;
        }
    }
    return i < n ? i : -1;
}
}  // namespace n00241358

// 002413f0 (was src/anon/batch_w40.cpp)
namespace n002413f0 {
union U241 { u32 w; u8 b; };
struct E241 { U241 f; u8 pad[28]; };
struct T241 { s8 f0; s8 start; u8 pad[6]; E241 e[99]; };
extern T241* m_card_info asm("m_card_info");
static inline bool e241_off(E241* e) { return !(e->f.b & 1); }
/*TARGET 002413f0*/
// First entry from start that is enabled and not busy, or -1.
s32 Tz__MCard__GetLoadPos(void) asm("Tz__MCard__GetLoadPos");
// First entry from start that is enabled and not busy, or -1.
s32 Tz__MCard__GetLoadPos(void) {  // find_next_free_slot
    T241* t = m_card_info;
    s32 i;
    for (i = t->start; i < 99; i++) {
        if (e241_off(&t->e[i])) continue;
        if (!(t->e[i].f.w & 2)) break;
    }
    return i < 99 ? i : -1;
}
}  // namespace n002413f0

// 00241450 (was src/tozawa/mcard.cpp)
namespace Tz { // method 00241450
extern McWork* m_card_info asm("m_card_info");
extern u32 mcard_fname_buf asm("mcard_fname_buf");
extern u32 mcard_dir_path asm("mcard_dir_path");
void strlen(...) asm("strlen");
// strlen
extern "C" void strcat(...) asm("strcat");
u32 YI__MCARD__EntryChangedir(...) asm("YI__MCARD__EntryChangedir");
// Changes the memory card directory: to the root "/" when `doSync` is nonzero, otherwise to "/"
// plus the save folder name.
/*TARGET 00241450*/
u32 MCard::ChgDir(s32 doSync) {
    u32 t5 = mcard_dir_path;
    ((char*)t5)[0] = '/';
    u32 t6 = mcard_dir_path;
    ((char*)t6)[1] = 0;
    if (doSync == 0) {
        strlen(mcard_fname_buf);  // strlen
        strcat(mcard_dir_path, mcard_fname_buf);
    }
    McWork* q = m_card_info;
    return YI__MCARD__EntryChangedir((s32)q->slot, mcard_dir_path, 0);
}
}  // Tz

// 002414c0 (was src/tozawa/mcard.cpp)
namespace Tz { // method 002414c0
extern McWork* m_card_info asm("m_card_info");
extern u32 mcard_fname_buf asm("mcard_fname_buf");
extern u32 mcard_dir_path asm("mcard_dir_path");
void strlen(...) asm("strlen");
// strlen
extern "C" void strcat(...) asm("strcat");
u32 func_00234650(...) asm("func_00234650");
// Memory card: creates the save directory named in the file name buffer.
/*TARGET 002414c0*/
u32 MCard::MakeDir() {
    strlen(mcard_fname_buf);  // strlen
    u32 t5 = mcard_dir_path;
    ((char*)t5)[0] = '/';
    u32 t6 = mcard_dir_path;
    ((char*)t6)[1] = 0;
    strcat(mcard_dir_path, mcard_fname_buf);
    McWork* p = m_card_info;
    return func_00234650((s32)p->slot, mcard_dir_path, 0);
}
}  // Tz

// 00241528 (was src/anon/batch_w15.cpp)
namespace n00241528 {
void strlen(u32) asm("strlen");
// strlen
void YI__MCARD__EntryDelete(s32, u32, u32) asm("YI__MCARD__EntryDelete");
extern u32 mcard_fname_buf asm("mcard_fname_buf");
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00241528*/
void mcard_delete_current_file(void) asm("mcard_delete_current_file");
void mcard_delete_current_file(void) {
    strlen(mcard_fname_buf);  // strlen
    YI__MCARD__EntryDelete(m_card_info->slot, mcard_fname_buf, 0);
}
}  // namespace n00241528

// 00241568 (was src/anon/batch_w12.cpp)
namespace n00241568 {
void YI__MCARD__EntryMakeFile(s32, u32, s32, s32, s32) asm("YI__MCARD__EntryMakeFile");
extern McWork* m_card_info asm("m_card_info");
extern u32 mcard_fname_buf asm("mcard_fname_buf");
/*TARGET 00241568*/
// 0x002375b0: definition moved into src/anon/unit_00237068.cpp

void mcard_make_current_file(void) asm("mcard_make_current_file");
// 0x002375b0: definition moved into src/anon/unit_00237068.cpp

void mcard_make_current_file(void) {
    YI__MCARD__EntryMakeFile(m_card_info->slot, mcard_fname_buf, 0, 0, 0);
}
}  // namespace n00241568

// 002415a0 (was src/anon/batch_w40.cpp)
namespace n002415a0 {
union U241 { u32 w; u8 b; };
struct E241 { U241 f; u8 pad[28]; };
struct T241 { s8 f0; s8 start; u8 pad[6]; E241 e[99]; };
extern T241* m_card_info asm("m_card_info");
u32 mcard_data_size(u32) asm("mcard_data_size");
void YI__MCARD__EntryRead(s32, u32, u32, u32, u32) asm("YI__MCARD__EntryRead");
extern u32 mcard_fname_buf asm("mcard_fname_buf");
extern u32 mcard_save_buf asm("mcard_save_buf");
// Queues a memory card read for the save entry, using the default file name and buffer when none is given.
/*TARGET 002415a0*/
void mcard_read_entry(u32 a, u32 b, u32 c) asm("mcard_read_entry");
void mcard_read_entry(u32 a, u32 b, u32 c) {
    u32 v = mcard_data_size(a);
    T241* t = m_card_info;
    u32 bb = b ? b : mcard_fname_buf;
    u32 cc = c ? c : mcard_save_buf;
    YI__MCARD__EntryRead(t->f0, bb, cc, v, 0);
}
}  // namespace n002415a0

// 00241608 (was src/anon/batch_w41.cpp)
namespace n00241608 {
// 0022b558: moved to src/sasa/musical_target.cpp (linked unit)

u32 mcard_data_size(u32, u32, u32) asm("mcard_data_size");
void YI__MCARD__EntryWrite(s32, u32, u32, u32, u32) asm("YI__MCARD__EntryWrite");
extern McWork* m_card_info asm("m_card_info");
extern u32 mcard_fname_buf asm("mcard_fname_buf");
extern u32 mcard_save_buf asm("mcard_save_buf");
// Memory card: writes a save file (default name and buffer when none given) to the
// current slot.
/*TARGET 00241608*/
void mcard_write_save_entry(u32 a, u32 b, u32 c) asm("mcard_write_save_entry");
void mcard_write_save_entry(u32 a, u32 b, u32 c) {
    u32 v = mcard_data_size(a, b, c);
    McWork* s = m_card_info;
    u32 x = b;
    if (!x) x = mcard_fname_buf;
    u32 y = c;
    if (!y) y = mcard_save_buf;
    YI__MCARD__EntryWrite(s->slot, x, y, v, 0);
}
}  // namespace n00241608

// 00241670 (was src/anon/batch_w33.cpp)
namespace n00241670 {
// 0x00236d10: definition moved into src/anon/unit_00236180.cpp

void set_global_crc_m1(void) asm("set_global_crc_m1");
// set_global_crc_m1
u32 crc_byte_update(void*, u32) asm("crc_byte_update");
// crc_byte_update
extern void* mcard_save_buf asm("mcard_save_buf");
// Returns whether the save data checksum matches.
/*TARGET 00241670*/
s32 savedata_crc_equal(void* a) asm("savedata_crc_equal");
s32 savedata_crc_equal(void* a) {
    set_global_crc_m1();  // set_global_crc_m1
    u32 x = crc_byte_update(a, 0x8a58);  // crc_byte_update
    set_global_crc_m1();  // set_global_crc_m1
    return x == crc_byte_update(mcard_save_buf, 0x8a58);  // crc_byte_update
}
}  // namespace n00241670

// 002416c8 (was gap)
namespace n002416c8 {
extern s32 mcard_save_buf asm("mcard_save_buf");
s32 func_002416c8(void) asm("func_002416c8");
s32 func_002416c8(void) { return mcard_save_buf; }
}  // namespace n002416c8

// 002416d8 (was src/anon/auto80_199_queue.cpp)
namespace n002416d8 {
// Returns the size of a memory card file: 964 for type 0 (icon.sys), 0x8a58 for type 1
// (icon), else 0x10fc0 for a save, or 1024 in system file modes.
/*TARGET 002416d8*/
u32 mcard_data_size(u32 a0) asm("_Z15mcard_data_sizej");
u32 mcard_data_size(u32 a0) {
    u32 result = 964;
    if (a0 != 0) {
        u32 s17 = 1;
        result = 0x8A58;
        if (a0 != s17) {
            result = 0x10FC0;
            if (Tz__MCard__GetSystemMode() == s17) {  // get_global_36eb68
                result = 1024;
            } else {
                u32 systemMode = Tz__MCard__GetSystemMode();  // get_global_36eb68
                if (systemMode == 2) {
                    result = 1024;
                }
            }
        }
    }
    return result;
}
}  // namespace n002416d8

// 00241740 (was src/anon/batch_w8.cpp)
namespace n00241740 {
void Tz__MCard__SetFileInfo(s32, u32, u32) asm("Tz__MCard__SetFileInfo");
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00241740*/
void Tz__MCard__SetDataBuff2MCInfo(s32 x) asm("Tz__MCard__SetDataBuff2MCInfo");
void Tz__MCard__SetDataBuff2MCInfo(s32 x) {
    if (x < 0) x = m_card_info->pos;
    Tz__MCard__SetFileInfo(x, 0, 19);
}
}  // namespace n00241740

// 00241770 (was src/anon/batch_w9.cpp)
namespace n00241770 {
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00241770*/
u32 Tz__MCard__isFileUse(s32 i) asm("Tz__MCard__isFileUse");
u32 Tz__MCard__isFileUse(s32 i) {
    if (i < 0) i = m_card_info->pos;
    return ((s32)m_card_info->file[i].flags >> 4) & 1;
}
}  // namespace n00241770

// 002417a0 (was src/anon/batch_wcx2.cpp)
namespace n002417a0 {
// --------------------
struct E2417a0 { u8 pad[8]; u32 f8; u8 pad2[20]; };
struct T2417a0 { u8 pad[2]; s16 lim; u8 pad4; s8 b5; };
union G2417a0 { T2417a0* p; u32 u; };
extern G2417a0 m_card_info asm("m_card_info");
s32 mcard_calc_file_size(s32) asm("mcard_calc_file_size");
// When the memory card has too little space for a save (normal or system), marks each of
// the 99 slot entries without a status as "full" (64).
/*TARGET 002417a0*/
void Tz__MCard__SetSizeFullInfo() asm("Tz__MCard__SetSizeFullInfo");
void Tz__MCard__SetSizeFullInfo()
{
    T2417a0* t = m_card_info.p;
    if (t == 0) return;
    s16 lim = t->lim;
    if (lim < 0) return;
    if (t->b5) {
        if (lim >= mcard_calc_file_size(1)) return;
    } else {
        if (lim >= mcard_calc_file_size(0)) return;
    }
    {
        for (s32 i = 0; i < 99; i++) {
            E2417a0* e = (E2417a0*)m_card_info.p;
            if (e[i].f8 == 0) e[i].f8 = 64;
        }
    }
}
}  // namespace n002417a0

// 00241850 (was src/anon/batch_w44.cpp)
namespace n00241850 {
void memset(void*, s32, s32) asm("memset");
// 0022bb60: moved to src/sasa/event_movie.cpp (linked unit)

struct B8 { u8 b[8]; };
extern u8* mcard_dir_entries asm("mcard_dir_entries");
extern McWork* m_card_info asm("m_card_info");
// Sets or clears the save time of a memory card file slot.
/*TARGET 00241850*/
void Tz__MCard__SetSaveTime(s32 i, s32 clear) asm("Tz__MCard__SetSaveTime");
void Tz__MCard__SetSaveTime(s32 i, s32 clear) {
    u8* s = mcard_dir_entries;
    if (clear) memset(m_card_info->file[i].name, 255, 8);
    else *(B8*)m_card_info->file[i].name = *(B8*)(s + 8);
}
}  // namespace n00241850

// 002418b8 (was src/anon/batch_w99.cpp)
namespace n002418b8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V13f6 {
    f32 x, y, z, w;
    V13f6() {}
    V13f6(const V13f6& o) { QCOPY(this, &o); }
    V13f6& operator=(const V13f6& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
    V13f6& operator*=(f32 s)
    {
        asm("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    V13f6& operator+=(const V13f6& o)
    {
        asm("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "r"(&o) : "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V13f6 operator-(const V13f6& a, const V13f6& b)
{
    V13f6 r;
    asm("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct Date2418 { u8 pad; u8 sec; u8 min; u8 hour; u8 day; u8 month; u16 year; };
struct Ent2418 { u32 flags; u8 pad[20]; Date2418 date; };
struct T2418 { u8 pad[8]; Ent2418 e[99]; };
extern T2418* m_card_info asm("m_card_info");
static inline __attribute__((always_inline)) s32 Older2418(const Date2418* a, const Ent2418* e)
{
    s32 r = 0;
    if (a->year > e->date.year) ;
    else if (a->year < e->date.year) r = 1;
    else if (a->month > e->date.month) ;
    else if (a->month < e->date.month) r = 1;
    else if (a->day > e->date.day) ;
    else if (a->day < e->date.day) r = 1;
    else if (a->hour > e->date.hour) ;
    else if (a->hour < e->date.hour) r = 1;
    else if (a->min > e->date.min) ;
    else if (a->min < e->date.min) r = 1;
    else if (a->sec > e->date.sec) ;
    else if (a->sec < e->date.sec) r = 1;
    return r;
}
/*TARGET 002418b8*/
// Returns the index of the newest valid entry (0 if none).
s32 mcard_find_newest_save(void) asm("mcard_find_newest_save");
// Returns the index of the newest valid entry (0 if none).
s32 mcard_find_newest_save(void)
{
    Date2418 best;
    s32 found = -1;
    s32 i;
    Ent2418* e = m_card_info->e;
    for (i = 0; i < 99; i++, e++) {
        if (!(e->flags & 0x10)) continue;
        if (found < 0 || Older2418(&best, e)) {
            best = e->date;
            found = i;
        }
    }
    if (found < 0) found = 0;
    return found;
}
}  // namespace n002418b8

// 002419d0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n002419d0 {
/*TARGET 002419d0*/
void store_global_bool_converted(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27store_global_bool_convertedjjjj");
extern McWork* m_card_info asm("m_card_info");
void store_global_bool_converted(u32 a0, u32 a1, u32 a2, u32 a3) {  // store_global_bool_converted
    m_card_info->field_04 = (0u < a0);
}
}  // namespace n002419d0

// 002419e8 (was src/anon/tiny_more2.cpp)
namespace n002419e8 {
extern McWork* m_card_info asm("m_card_info");
/*TARGET 002419e8*/
u32 func_002419e8(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z13func_002419e8jjjj");
u32 func_002419e8(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; McWork* p=m_card_info; s32 v=p->field_04; return (v != 0); }
}  // namespace n002419e8

// 00241a00 (was src/anon/batch_w29.cpp)
namespace n00241a00 {
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00241a00*/
// 0022aef0: moved to src/sasa/musical_input.cpp (linked unit)

// Any of the 99 32-byte entries has flag 0x10 set.
u32 Tz__MCard__isEnableData(void) asm("Tz__MCard__isEnableData");
// 0022aef0: moved to src/sasa/musical_input.cpp (linked unit)

// Any of the 99 32-byte entries has flag 0x10 set.
u32 Tz__MCard__isEnableData(void) {
    u32 r = 0;
    McFileRec* p = m_card_info->file;
    for (s32 i = 0; i < 99; i++) {
        if (p->flags & 0x10) { r = 1; break; }
        p++;
    }
    return r;
}
}  // namespace n00241a00

// 00241a48 (was src/tozawa/mcard.cpp)
namespace Tz { // method 00241a48
extern McWork* m_card_info asm("m_card_info");
// Returns 1 if a memory card system file was found.
/*TARGET 00241a48*/
bool MCard::isFindSystem() {
    McWork* p = m_card_info;
    s32 v = p->find_system;
    return v != 0;
}
}  // Tz

// 00241a60 (was src/anon/tiny.cpp)
namespace n00241a60 {
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00241a60*/
void Tz__MCard__ResetFindSystem(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26Tz__MCard__ResetFindSystemjjjj");
void Tz__MCard__ResetFindSystem(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    m_card_info->find_system = 0;
}
}  // namespace n00241a60

// 00241a70 (was src/anon/tiny_more2.cpp)
namespace n00241a70 {
extern McWork* m_card_info asm("m_card_info");
/*TARGET 00241a70*/
void Tz__MCard__SetFindSystem(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z24Tz__MCard__SetFindSystemjjjj");
void Tz__MCard__SetFindSystem(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; McWork* p=m_card_info; p->find_system = (u8)((u32)((s32)1)); }
}  // namespace n00241a70

// 00241a88 (was src/anon/batch_w283.cpp)
namespace n00241a88 {
struct W283_FE { u8 pad[16]; s32 size; u16 attr; u8 pad2[10]; char name[32]; };
extern char* mcard_fname_buf asm("mcard_fname_buf");
extern W283_FE* mcard_dir_entries asm("mcard_dir_entries");
extern McWork* m_card_info asm("m_card_info");
extern char* mcard_icon_sys_name asm("mcard_icon_sys_name");
extern char* mcard_sys_icon_name asm("mcard_sys_icon_name");
extern char* mcard_frec_sys_icon_name asm("mcard_frec_sys_icon_name");
extern char str_mcard_dotdot[] asm("str_mcard_dotdot");
extern char str_mcard_dot[] asm("str_mcard_dot");
s32 strcmp(const char*, const char*) asm("strcmp");
// strcmp
void Tz__MCard__GetFname(char*, s32, s32) asm("Tz__MCard__GetFname");
s32 W283_GetFileTableMax(s32, s32) asm("_ZN2YI5MCARD15GetFileTableMaxEii");
// Returns 1 if the memory card already has a complete system save folder: the system
// file (1024 bytes), icon.sys (964) and the icon (0x8a58).
/*TARGET 00241a88*/
s32 Tz__MCard__CheckSystem(u8 a) asm("Tz__MCard__CheckSystem");
s32 Tz__MCard__CheckSystem(u8 a) {
    W283_FE* e = mcard_dir_entries;
    u32 got = 0;
    Tz__MCard__GetFname(mcard_fname_buf, 0, a ? 1 : 2);
    s32 n = W283_GetFileTableMax(m_card_info->slot, 0);
    if (n < 3) return 0;
    for (s32 i = 0; i < n; i++, e++) {
        if (strcmp(e->name, str_mcard_dotdot) == 0) continue;
        if (strcmp(e->name, str_mcard_dot) == 0) continue;
        if (e->attr & 0x20) continue;
        if (strcmp(e->name, mcard_fname_buf) == 0) {  // strcmp
            if (e->size == 1024) got |= 4;
        } else if (strcmp(e->name, mcard_icon_sys_name) == 0) {  // strcmp
            if (e->size == 964) got |= 1;
        } else if (strcmp(e->name, !a ? mcard_frec_sys_icon_name : mcard_sys_icon_name) == 0) {  // strcmp
            if (e->size == 0x8a58) got |= 2;
        }
    }
    return got == 7;
}
}  // namespace n00241a88

// 00241c20 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00241c20 {
/*TARGET 00241c20*/
u32 Tz__MCard__isBrokenData(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23Tz__MCard__isBrokenDatajjjj");
extern McWork* m_card_info asm("m_card_info");
u32 Tz__MCard__isBrokenData(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ((s32)m_card_info->file[a0].flags >> 5) & 1;
}
}  // namespace n00241c20

