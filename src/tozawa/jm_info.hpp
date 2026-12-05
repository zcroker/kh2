#pragma once

#include "../common/types.h"

namespace Tz {

// Jiminy's journal records. Only the fields the JmInfo checks read are named.
struct JmStoryDataInfo {
    u8 pad_0x0[0xa];
    u16 progress_flag;   // 0x0a: YS::PROGRESS flag that enables the entry
};
struct JmAlbumDataInfo {
    u8 pad_0x0[0x6];
    u16 progress_flag;   // 0x06: YS::PROGRESS flag that enables the entry
};
struct JmAnsemDataInfo {
    u16 id;              // 0x00: passed to HasAnsemEntry
};
// World record (16 bytes; tables of them follow a 16-byte JmDataTable header).
struct JmWorldDataInfo {
    s8 world;            // 0x00: world index (< 16 for real worlds)
    u8 pad_0x1[0x7];
    u16 progress_flag;   // 0x08: YS::PROGRESS flag that opens the world
    u8 pad_0xa[0x4];
    u16 chgname_flag;    // 0x0e: YS::PROGRESS flag for the changed name
};
struct JmCharaDataInfo {
    u8 pad_0x0[0xc];
    u16 chara;           // 0x0c: passed to GetCharaData
    u8 pad_0xe[0x2];
    u16 flags;           // 0x10: bit 0x800 = has a defeat count
};
// Diagram record (Tz__JmInfo__isEnableDiagram).
struct JmDiagramDataInfo {
    u16 id;              // 0x00: checked with func_00181500 (or func_001a3570 when type == 2)
    u16 block_id;        // 0x02: nonzero and func_00181500 true disables the entry
    u8 pad_0x4[0x2];
    s8 type;             // 0x06
};
struct JmLimitDataInfo {
    u16 id;              // 0x00: passed to GetLimitEntry
};
// Header of a journal table (func_00294000); the records start at 0x10.
struct JmDataTable {
    u8 pad_0x0[0x8];
    s32 count;           // 0x08: number of records
    u8 pad_0xc[0x4];
};
#define JM_CHECK(T, f, o) typedef char check_##T##_##f[(((u32)&((T*)0)->f) == (o)) ? 1 : -1]
JM_CHECK(JmStoryDataInfo, progress_flag, 0xa);
JM_CHECK(JmAlbumDataInfo, progress_flag, 0x6);
JM_CHECK(JmWorldDataInfo, progress_flag, 0x8);
JM_CHECK(JmWorldDataInfo, chgname_flag, 0xe);
JM_CHECK(JmCharaDataInfo, chara, 0xc);
JM_CHECK(JmCharaDataInfo, flags, 0x10);
JM_CHECK(JmDataTable, count, 0x8);
JM_CHECK(JmDiagramDataInfo, type, 0x6);
typedef char check_JmWorldDataInfo_size[(sizeof(JmWorldDataInfo) == 16) ? 1 : -1];
typedef char check_JmDataTable_size[(sizeof(JmDataTable) == 16) ? 1 : -1];

u32 JiminyGetBase() asm("_Z10getSaveRamv");

class JmInfo {
public:
    static void Exit();
    static u32 isInit();
    static u32 GetData(s32);
    static u32 GetDefeatCnt(JmCharaDataInfo const*);
    static u32 isWorldOpen(JmWorldDataInfo const*);
    static u32 isWorldChgName(JmWorldDataInfo const*);
    static u32 isEnableStory(JmStoryDataInfo const*);
    static u32 isEnableAlbum(JmAlbumDataInfo const*);
    static u32 isHaveAnsem(JmAnsemDataInfo const*);
    static u32 isEnableLimit(JmLimitDataInfo const*);
    static u32 GetCharaData(u32);
    static u32 FindDefeatCount(u32, u32);
    static u32 GetDataImpl(...);
    static u32 HasAnsemEntry(u32);
    static u32 GetLimitEntry(...);
    static u32 IsLimitEnabled(...);
    static u32 IsLoaded(u32);
    static void Unload(...);
};

}  // namespace Tz
