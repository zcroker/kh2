/*
 * System overview: the data buffer (a simple heap for loaded files).
 * What it does in the game: one 704 KB buffer from which loaded data files take blocks one after
 * another (a bump allocator); sizes are rounded up to 64 bytes. Read/ReadBar load a file straight
 * into a fresh block.
 * Main class: YS::DATABUFF (Alloc). Key functions: YS__DATABUFF__Read, YS__DATABUFF__ReadBar,
 * databuff_attach/databuff_detach.
 * Connections: YS::FILE (YS__FILE__Read does the loading, file.cpp). Used by YS::MESSAGE to load
 * the message .bar files (message.cpp).
 */
#include "databuff.hpp"

// YS::DATABUFF (0x1b13d8-0x1b14d8): a bump allocator over one 704 KB buffer for loaded files.
// Alloc rounds each file size up to 64 bytes; Read/ReadBar load a file into a fresh block.

u8* ys_databuff_next = 0;  // next free byte (0 while closed)

static u8 s_buff[0xb0000] __attribute__((aligned(64)));

namespace YS {
class FILE {
public:
    static u32 GetSize(const char* name);
    static u32 ReadBar(const char* name, void* buf);
};
}  // namespace YS

extern "C" {
u32 YS__FILE__Read(const char* name, void* buf);  // YS::FILE::Read

void databuff_attach(void) { ys_databuff_next = s_buff; }

void databuff_detach(void) { ys_databuff_next = 0; }
}

namespace YS {

// Takes a block for file `name` from the shared data buffer (size rounded up to 64
// bytes); returns 0 for an empty or missing file.
u8* DATABUFF::Alloc(const char* name, int) {
    u32 size = (FILE::GetSize(name) + 63) & ~63;
    u8* p = 0;
    if (size) {
        u8* cur = ys_databuff_next;
        u8* keep = cur;
        ys_databuff_next = cur + size;
        p = keep;
    }
    return p;
}

}  // namespace YS

extern "C" {

// Takes a data buffer block for a file and reads the file into it.
u8* YS__DATABUFF__Read(const char* name, int x) {
    u8* p = YS::DATABUFF::Alloc(name, x);
    if (p) YS__FILE__Read(name, p);
    return p;
}

// Takes a data buffer block for a .bar file and reads and relocates it.
u8* YS__DATABUFF__ReadBar(const char* name, int x) {
    u8* p = YS::DATABUFF::Alloc(name, x);
    if (p) YS::FILE::ReadBar(name, p);
    return p;
}

}
