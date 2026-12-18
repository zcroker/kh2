/*
 * Shared camp menu widgets. The Tz::SelHist entry (884 bytes, four of them at sel_hist_entries) is
 * one selection history slot with a light cursor and a message; Tz::ItemStat holds the item status
 * window with its layout. Unclear fields are named by offset. Used by unit_0028f1e0.cpp,
 * unit_002588e8.cpp and unit_0027d2e8.cpp.
 */
#pragma once

#include "../common/types.h"
#include <stddef.h>
#include "../harata/libdk/sprite_obj.h"

// Raw data layouts seen through unit_0028f1e0.cpp. Field names are offsets
// unless the use is clear from the code.

// Tz::SelHist entry: 884 bytes, array of 4 at sel_hist_entries.
struct SelHistEntry {
    DkSpriteMessage spr;    // 0x000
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
    DkSprite obj;        // 0x000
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
