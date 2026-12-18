/*
 * System overview: field 2D-demo files.
 * What it does in the game: loads the field's 2D files (field2d/<room>/...2dd) that hold the
 * on-screen 2D images and sequences of the field (probably the command menu graphics and other
 * field HUD parts), and keeps their image (imd) and sequence (sqd) tables.
 * Main class: dk::Field2DD (getImd, getSqd, getSqdCommand, readConfigCommand, ensureMonochrome).
 * Key functions: dk__Field2DD__initField/initArea, read, readCommand, restartCommand,
 * isReadConfigCommand.
 * Connections: YS::FILE (ReadBarBack), dk::COMMAND_DRAW (the command menu drawing),
 * Tz::Config::isCommandKH2 (command menu style option), area_current. Called by dk::Area
 * (area.cpp).
 */
#include "field2dd.hpp"
#include "../../yasui/libys/areadata.h"

// dk::Field2DD (0x13a368-0x13a8b8): loads the field's 2D-demo files (field2d/<room>/...2dd)
// and keeps their image/sequence tables.

struct Entry2DD {
    u32 imd;  // 0
    u32 sqd;  // 4
};

template <int N>
struct Table2DD {
    u32 res;
    s32 count;
    Entry2DD e[N];
    Table2DD() : res(0), count(0) {
        for (s32 i = 0; i < N; i++) {
            e[i].imd = 0;
            e[i].sqd = 0;
        }
    }
};

Table2DD<4> dk_field2dd_files;     // field demo images and sequences
Table2DD<1> dk_field2dd_command_files;     // command demo
u32 dk_field2d_loaded_lang = (u32)-1;   // language of the loaded field files
u32 dk_field2d_loaded_room = (u32)-1;   // room of the loaded command file
s32 dk_field2d_loaded_chapter = -1;        // chapter of the loaded command file
u8 dk_field2dd_read_config_command = 0;          // command demo pending

extern "C" {
extern u8 dk_field2dd_field_filename[];  // field file name
extern char dk_field2dd_command_filename[];  // command file name
extern u8 dk_field2dd_field_buf[];  // field file buffer
extern u8 dk_field2dd_command_buf[];  // command file buffer
extern char* region_data_language;
extern u8 area_current;
u32 bar_count_type(void*, s32);
u8* bar_find_nth(void*, s32, s32);  // entry_array_find_nth
s32 func_0013d498(void);
void command_draw_global_recreate(void);
void dk__COMMAND_DRAW__leaveAll(void);
s32 func_00242ea8(void);
s32 func_0014a1f0(void);
s32 func_00242c70(void) asm("_ZN2Tz6Config12isCommandKH2Ev");
s32 ys_areainfo_current_byte52(void);
u32 func_00105ee8(u32);
void sprintf(char*, const char*, ...);  // sprintf
void strlen(char*);  // strlen
void func_001688c8(void*);
void YS__FILE__ReadBarBack(void*, u8*, s32, s32);
void bar_collect_type25_entries(void*, void*);

void dk_field2dd_clear_read_config_command(void);
s32 dk__Field2DD__readCommand(void);
void dk_field2dd_reset_command_ids(void);

// Builds the command demo table from the (25, 24) resource entries of the command file.
void dk__Field2DD__restartCommand(void) {
    s32 i;
    dk_field2dd_command_files.res = (u32)dk_field2dd_command_buf;
    dk_field2dd_command_files.count = bar_count_type(dk_field2dd_command_buf, 25);
    for (i = 0; i < dk_field2dd_command_files.count; i++) {
        dk_field2dd_command_files.e[i].sqd = ((BarEntry*)bar_find_nth((void*)dk_field2dd_command_files.res, 25, i))->data;
        if (bar_find_nth((void*)dk_field2dd_command_files.res, 24, 0))
            dk_field2dd_command_files.e[i].imd = ((BarEntry*)bar_find_nth((void*)dk_field2dd_command_files.res, 24, i))->data;
        else
            dk_field2dd_command_files.e[i].imd = 0;
    }
    if (func_0013d498()) return;
    command_draw_global_recreate();
    dk_field2dd_clear_read_config_command();
}

}

namespace dk {

// Reads the command menu config and closes the command menu if needed.
void Field2DD::readConfigCommand() {
    if (dk__Field2DD__readCommand()) {
        if (!func_0013d498()) {
            dk_field2dd_read_config_command = 1;
            dk__COMMAND_DRAW__leaveAll();
        }
    }
}

}  // namespace dk

extern "C" {

void dk_field2dd_clear_read_config_command(void) { dk_field2dd_read_config_command = 0; }
u8 dk__Field2DD__isReadConfigCommand(void) { return dk_field2dd_read_config_command; }

// Loads the command demo file of the current room and chapter when it changed.
s32 dk__Field2DD__readCommand(void) {
    if (func_00242ea8()) return 0;
    if (func_0014a1f0()) return 0;
    if (!func_00242c70()) {
        if (!dk_field2d_loaded_room) return 0;
        dk_field2d_loaded_room = 0;
        dk_field2d_loaded_chapter = -1;
        sprintf(dk_field2dd_command_filename, "field2d/%s/zz0command.2dd", region_data_language);
    } else {
        u32 room = area_current;
        s32 n = ys_areainfo_current_byte52();
        if (room == dk_field2d_loaded_room && n == dk_field2d_loaded_chapter) return 0;
        dk_field2d_loaded_chapter = n;
        dk_field2d_loaded_room = room;
        sprintf(dk_field2dd_command_filename, "field2d/%s/%s%1dcommand.2dd", region_data_language, func_00105ee8(room), n);
    }
    strlen(dk_field2dd_command_filename);
    func_001688c8(dk_field2dd_command_filename);
    YS__FILE__ReadBarBack(dk_field2dd_command_filename, dk_field2dd_command_buf, 0, 0);
    return 1;
}

// Loads the field demo file for the current language when it changed.
void dk__Field2DD__read(void) {
    u32 area = area_current;
    if (area == dk_field2d_loaded_lang) return;
    dk_field2d_loaded_lang = area;
    sprintf((char*)dk_field2dd_field_filename, "field2d/%s/%s0field.2dd", region_data_language, func_00105ee8(area));
    func_001688c8(dk_field2dd_field_filename);
    YS__FILE__ReadBarBack(dk_field2dd_field_filename, dk_field2dd_field_buf, 0, 0);
}

}

namespace dk {

void Field2DD::ensureMonochrome() {
    if (!func_00242c70()) dk_field2dd_reset_command_ids();
}

}  // namespace dk

extern "C" {

void dk_field2dd_reset_command_ids(void) {
    dk_field2d_loaded_room = (u32)-1;
    dk_field2d_loaded_chapter = -1;
}

// Resets the field 2D state: no language loaded, no command ids.
void dk__Field2DD__initField(void) {
    dk_field2d_loaded_lang = (u32)-1;
    dk_field2dd_reset_command_ids();
    dk_field2dd_clear_read_config_command();
}

// Builds the field demo table from the (25, 24) resource entries of the field file.
void dk__Field2DD__initArea(void) {
    dk_field2dd_files.res = (u32)dk_field2dd_field_buf;
    dk_field2dd_files.count = bar_count_type(dk_field2dd_field_buf, 25);
    for (s32 i = 0; i < dk_field2dd_files.count; i++) {
        dk_field2dd_files.e[i].sqd = ((BarEntry*)bar_find_nth((void*)dk_field2dd_files.res, 25, i))->data;
        if (bar_find_nth((void*)dk_field2dd_files.res, 24, 0))
            dk_field2dd_files.e[i].imd = ((BarEntry*)bar_find_nth((void*)dk_field2dd_files.res, 24, i))->data;
        else
            dk_field2dd_files.e[i].imd = 0;
    }
    bar_collect_type25_entries(&dk_field2dd_command_files, dk_field2dd_command_buf);
}

}

namespace dk {

u32 Field2DD::getImd(s32 index) { return dk_field2dd_files.e[index].imd; }
u32 Field2DD::getSqd(s32 index) { return dk_field2dd_files.e[index].sqd; }

}  // namespace dk

extern "C" u32 dk_field2dd_get_imd_command(void) { return dk_field2dd_command_files.e[0].imd; }

namespace dk {

u32 Field2DD::getSqdCommand() { return dk_field2dd_command_files.e[0].sqd; }

}  // namespace dk
