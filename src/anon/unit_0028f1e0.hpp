#pragma once

#include "../common/types.h"
#include <stddef.h>

// Raw data layouts seen through unit_0028f1e0.cpp. Field names are offsets
// unless the use is clear from the code.

// dk::Obj2D data: 408 bytes (allocated with size 408; vtable at 0,
// YI::SEQUENCE constructed at 0x18 by func_00239700).
struct Obj2DData {
    u32 vtbl;             // 0x000
    u8 pad_0x4[8];
    u32 field_c;          // 0x00c (cleared by the constructor)
    u8 pad_0x10[8];
    u8 seq[0x184 - 0x18]; // 0x018 (YI::SEQUENCE)
    s32 field_184;        // 0x184 (compared with sequence ids, set by func_00138c10)
    s32 field_188;        // 0x188
    u32 field_18c;        // 0x18c (passed to func_00138c78 by Tz::CmCustom)
    u32 field_190;        // 0x190
    u8 pad_0x194[0x198 - 0x194];
};
typedef char check_Obj2DData_190[(offsetof(Obj2DData, field_190) == 0x190) ? 1 : -1];
typedef char check_Obj2DData_18c[(offsetof(Obj2DData, field_18c) == 0x18c) ? 1 : -1];
typedef char check_Obj2DData_184[(offsetof(Obj2DData, field_184) == 0x184) ? 1 : -1];
typedef char check_Obj2DData_188[(offsetof(Obj2DData, field_188) == 0x188) ? 1 : -1];
typedef char check_Obj2DData_size[(sizeof(Obj2DData) == 408) ? 1 : -1];

// dk::SpriteMessage data: 436 bytes (Obj2D data + sprite fields).
struct SpriteMsgData {
    Obj2DData obj;        // 0x000
    u32 field_198;        // 0x198 (message set by Tz::CmCustom)
    s32 field_19c;        // 0x19c (y offset, set by the pause menu select setup)
    s32 field_1a0;        // 0x1a0
    u32 field_1a4;        // 0x1a4
    u32 field_1a8;        // 0x1a8 (passed to YS::MESSAGEDRAW by Tz::CmCustom)
    s32 field_1ac;        // 0x1ac
    s32 field_1b0;        // 0x1b0
};
typedef char check_SpriteMsgData_198[(offsetof(SpriteMsgData, field_198) == 0x198) ? 1 : -1];
typedef char check_SpriteMsgData_19c[(offsetof(SpriteMsgData, field_19c) == 0x19c) ? 1 : -1];
typedef char check_SpriteMsgData_1a8[(offsetof(SpriteMsgData, field_1a8) == 0x1a8) ? 1 : -1];
typedef char check_SpriteMsgData_1ac[(offsetof(SpriteMsgData, field_1ac) == 0x1ac) ? 1 : -1];
typedef char check_SpriteMsgData_size[(sizeof(SpriteMsgData) == 436) ? 1 : -1];

// Tz::SelHist entry: 884 bytes, array of 4 at D_0035f480.
struct SelHistEntry {
    SpriteMsgData spr;    // 0x000
    u8 light_cur[444];    // 0x1b4 (Tz::LightCur)
    u32 msg;              // 0x370 (set by Tz::SelHist::SetMsg)
};
typedef char check_SelHistEntry_lc[(offsetof(SelHistEntry, light_cur) == 0x1b4) ? 1 : -1];
typedef char check_SelHistEntry_msg[(offsetof(SelHistEntry, msg) == 0x370) ? 1 : -1];
typedef char check_SelHistEntry_size[(sizeof(SelHistEntry) == 884) ? 1 : -1];

// Tz::ItemStat data (only the fields set by Init and the constructors).
struct ItemStatData {
    u8 pad_0x0[0x2b10];
    u32 layout;           // 0x2b10 (Tz::Layout*, Init argument 1)
    s32 field_2b14;       // 0x2b14
    s32 field_2b18;       // 0x2b18
    s32 field_2b1c;       // 0x2b1c
};
typedef char check_ItemStatData_layout[(offsetof(ItemStatData, layout) == 0x2b10) ? 1 : -1];
typedef char check_ItemStatData_2b1c[(offsetof(ItemStatData, field_2b1c) == 0x2b1c) ? 1 : -1];

// Global object at dk_obj2d_heap; the word at 0x14 is the heap used by the menu parts
// (heap vtable slot 0 = alloc(heap, size, 0)).
struct TzHeapHolder {
    u8 pad_0x0[0x14];
    u8* heap;             // 0x014
};
typedef char check_TzHeapHolder_heap[(offsetof(TzHeapHolder, heap) == 0x14) ? 1 : -1];

// Tz::MunnyDraw / Tz::TimeDraw (20 bytes): an Obj2D (408 bytes), a Tz::MultiSeq (60 bytes),
// three sequence ids and one word.
struct TzDrawParts {
    u8* obj2d;            // 0x00
    u8* multiseq;         // 0x04
    s16 ids[3];           // 0x08 ([0] passed to dk::Sprite::create, [2] = sequence to restore)
    u16 pad_0xe;
    u32 field_10;         // 0x10
};
typedef char check_TzDrawParts_ids[(offsetof(TzDrawParts, ids) == 0x8) ? 1 : -1];
typedef char check_TzDrawParts_10[(offsetof(TzDrawParts, field_10) == 0x10) ? 1 : -1];
typedef char check_TzDrawParts_size[(sizeof(TzDrawParts) == 20) ? 1 : -1];

// Tz::HelpGra: an Obj2D followed by a YI::IMAGE (size unknown).
struct TzHelpGraData {
    Obj2DData obj;        // 0x000
    u32 field_198;        // 0x198 (passed to dk::Sprite::create)
    u8 pad_0x19c[4];
    u8 image[4];          // 0x1a0 YI::IMAGE (size unknown)
};
typedef char check_TzHelpGraData_198[(offsetof(TzHelpGraData, field_198) == 0x198) ? 1 : -1];
typedef char check_TzHelpGraData_image[(offsetof(TzHelpGraData, image) == 0x1a0) ? 1 : -1];

// Tz::MenuFile: a word array filled from a file (wordarray_construct, buildData).
// Tz::JmInfo::Unload clears the same data/loaded fields.
struct TzMenuFile {
    u32 vtbl;             // 0x00
    u32 data;             // 0x04 (file data; 0 when unloaded)
    s32 count;            // 0x08 (entries found by bar_count_type)
    u32 capacity;         // 0x0c (number of words allocated)
    u8 loaded;            // 0x10 (set by alloc, cleared by unload)
    u8 pad_0x11[3];
    u32* words;           // 0x14
};
typedef char check_TzMenuFile_count[(offsetof(TzMenuFile, count) == 0x8) ? 1 : -1];
typedef char check_TzMenuFile_loaded[(offsetof(TzMenuFile, loaded) == 0x10) ? 1 : -1];
typedef char check_TzMenuFile_words[(offsetof(TzMenuFile, words) == 0x14) ? 1 : -1];

// Record returned by record884_type_index (three s16 ids and a pad).
struct TzSelType {
    s16 ids[3];           // 0x0
    s16 pad_0x6;
};
