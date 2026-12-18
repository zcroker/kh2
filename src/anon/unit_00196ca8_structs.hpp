/*
 * Event (cutscene) control on the game side (YS::EVENT, 176 bytes). The event description record
 * says the event type, the fade kind (dk::Fade or a jump effect) and which start phases run. Used
 * by unit_00196ca8.cpp.
 */
#pragma once
// Data layouts used by src/anon/unit_00196ca8.cpp (YS::EVENT).
#include <stddef.h>
#include "../common/types.h"
#include "../harata/libdk/fade_obj.h"
#include "../yasui/libys/party_obj.h"

// Event description record at YS::EVENT + 0x3c.
struct YsEventInfo {
    u8 type;      // 0x0 (16 sets event flag 4)
    u8 kind;      // 0x1 fade kind (1, 2: dk::Fade; 3: jump effect)
    u16 bits;     // 0x2 bit 0, 1, 5 select the start phases
    f32 val;      // 0x4
};
YS_CHECK_OFFSET(YsEventInfo, bits, 0x2);

// YS::EVENT (176 bytes, allocated by YS::EVENT::Start).
struct YsEvent {
    u32 flags;            // 0x00
    u32 field_4;          // 0x04 passed to func_00227118
    u8* pax;          // 0x08 ryj::PAX (see StdEvent in unit_00197fe0_obj.h)
    u32 start_arg[9];     // 0x0c copied from the YS::EVENT::Start argument
    u8 pad_0x30[4];
    u32 waiting;         // 0x34 set to 1 while the event waits (cache flush, fade)
    u8 pad_0x38[4];
    YsEventInfo* info;    // 0x3c
    u8 camera_target[0x70]; // 0x40 store_pair target (size unknown)
};
YS_CHECK_OFFSET(YsEvent, start_arg, 0xc);
YS_CHECK_OFFSET(YsEvent, waiting, 0x34);
YS_CHECK_OFFSET(YsEvent, info, 0x3c);
YS_CHECK_OFFSET(YsEvent, camera_target, 0x40);
typedef char check_YsEvent_size[(sizeof(YsEvent) == 176) ? 1 : -1];
