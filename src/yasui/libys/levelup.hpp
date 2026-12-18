#pragma once

#include "../../common/types.h"

namespace YS {
namespace LEVELUP {

// Message list built while showing a level-up (80 bytes on the stack of YS__LEVELUP__exec).
struct INFO_Layout {
    u32 msg[2];       // 0x00 message pointers (YS__MESSAGE__Get / message_format results)
    u32 count;        // 0x08 number of messages added
    u8 text[2][32];   // 0x0c text buffers, one per message
    u8 pad_0x4c[4];
};
typedef char check_INFO_Layout_count[(((u32)&((INFO_Layout*)0)->count) == 0x8) ? 1 : -1];
typedef char check_INFO_Layout_text[(((u32)&((INFO_Layout*)0)->text) == 0xc) ? 1 : -1];

class INFO {
public:
    INFO();
};

}  // namespace LEVELUP
}  // namespace YS

