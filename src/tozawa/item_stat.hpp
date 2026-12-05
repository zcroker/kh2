#pragma once

#include "../common/types.h"
#include "../harata/libdk/sprite.hpp"
#include <stddef.h>

namespace Tz {

// Memory layout of a Tz::ItemStat (item status window), as seen from unit_00290f78.
// Three rows of dk::SpriteMessage (0x1b4 each), the text buffers they point at, then sequence numbers.
struct ItemStatLayout {
    u32 field_0;                              // 0x0000
    dk::SpriteMessageLayout label[5];         // 0x0004 (label[0].sprite.parent is the anchor sprite)
    dk::SpriteMessageLayout value[5];         // 0x0888
    dk::SpriteMessageLayout stat[15];         // 0x110c
    char text[15][8];                         // 0x2a98 number strings shown by stat[] (cleared by ClearSeq)
    u32 layout;                               // 0x2b10 Tz::Layout* (Init argument 1; ItemStatData in unit_0028f1e0.hpp)
    s32 field_2b14;                           // 0x2b14
    s32 field_2b18;                           // 0x2b18
    s32 field_2b1c;                           // 0x2b1c
    s16 font_seq[14];                         // 0x2b20 sequence numbers (GetFontSeq)
    u8 default_param[4];                      // 0x2b3c default item parameter record (size unknown)
};
#define TZ_ITEMSTAT_CHECK(f, off) typedef char check_ItemStatLayout_##f[(offsetof(ItemStatLayout, f) == (off)) ? 1 : -1]
TZ_ITEMSTAT_CHECK(label, 0x4);
TZ_ITEMSTAT_CHECK(value, 0x888);
TZ_ITEMSTAT_CHECK(stat, 0x110c);
TZ_ITEMSTAT_CHECK(text, 0x2a98);
TZ_ITEMSTAT_CHECK(layout, 0x2b10);
TZ_ITEMSTAT_CHECK(font_seq, 0x2b20);
TZ_ITEMSTAT_CHECK(default_param, 0x2b3c);

class ItemStat {
public:
    s32 GetFontSeq(s32);
    void UpdateNowStat(s32, s32, s32, s32, s32);
    void* ClearSeq();
    void Clear();
};

}  // namespace Tz

