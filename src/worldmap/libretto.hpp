#pragma once

#include "../common/types.h"
#include <stddef.h>

namespace worldmap {

    // Child object in the Libretto list at +0x10.
    struct LibrettoChild {
        void (**vt)(void*);   // 0x00 vtable; slot 1 is the deleting destructor
        u8 pad_04[0x20 - 0x04];
        LibrettoChild* next;  // 0x20
    };

    class Libretto {
    public:
        static bool isExec();
        void leaveAllObj();
        void waitFlush();
        static u32 isExistObj();

        u32 id;              // 0x00 ctor argument
        u32 slot;            // 0x04 from libretto_slot_alloc, freed by YS__LIBRETTO__Free
        void* widget_vtbl;   // 0x08 menu::Widget base (menu__Widget__Widget_2(this + 8))
        u32 field_0c;        // 0x0c
        void* children;      // 0x10 child objects (vtable at +0, next at +0x20), deleted in the dtor
        u8 pad_14[0x2c - 0x14];
        u32 widgets[4];       // 0x2c worldmap::ObjWidget pointers, cleared by the ctor
        u32 field_3c;        // 0x3c
        u8 file_name;        // 0x40 first char of the file name given to YS_CACHE_BUFF_Alloc
        u8 pad_41[0x68 - 0x41];
        u32 file_buf;         // 0x68 YS_CACHE_BUFF_Alloc(file_name); freed by YS::CACHE_BUFF::Free in the dtor
    };
    typedef char check_libretto_children[(offsetof(Libretto, children) == 0x10) ? 1 : -1];
    typedef char check_libretto_40[(offsetof(Libretto, file_name) == 0x40) ? 1 : -1];
    typedef char check_libretto_68[(offsetof(Libretto, file_buf) == 0x68) ? 1 : -1];

}  // namespace worldmap

