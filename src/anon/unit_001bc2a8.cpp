/*
 * System overview: the battle command availability check (YS::COMMAND_SLOT::GetStatus).
 * What it does in the game: tells whether a battle command can be used by an object right now
 *   (Drive, limits, summons, MP, mission locks and similar) and returns its status: usable, greyed
 *   out or hidden in the command menu.
 * Connections: YS::COMMAND_ELEM, YS::LIMIT, YS::MISSION and YS::MUTEX.
 */
#include "../common/types.h"
#include "../yasui/libys/commandmenu.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"

// ---- 001bc2a8 from src/anon/batch_w3768_aj1.cpp
namespace n001bc2a8 {
struct BtlStatus {
    u8 pad0[0x180];
    s32 level;                      
};
struct BtlObj {
    u8 pad0[0x48c];
    BtlStatus* status;              
    u8 pad490[0x588 - 0x490];
    u32 flags;                                           
    u8 pad58c[0xaf0 - 0x58c];
    s32 faf0;                       
    u8 padaf4[0xb44 - 0xaf4];
    s32 fb44;                       
    u8 padb48[0xb50 - 0xb48];
    s32 fb50;                       
};
struct BtlCmd {
    u16 f0;
    u16 id;                        
    s16 arg;                       
    u8 pad6[0x1c - 6];
    u8 level;                      
    u8 pad1d[0x2e - 0x1d];
    u8 f2e;                        
};
extern u8 ys_mutex_1 asm("ys_mutex_1");
s32 YS__SHEET__is_mpdrive(BtlStatus*) asm("YS__SHEET__is_mpdrive");
s32 func_001a6598(s16) asm("func_001a6598");
s32 func_001b58a8(void) asm("func_001b58a8");
s32 YS__LIMIT__GetCommandStatus(BtlObj*, BtlCmd*, s32) asm("YS__LIMIT__GetCommandStatus");
s32 YS__COMMAND_ELEM__is_invalid(BtlCmd*, BtlObj*) asm("YS__COMMAND_ELEM__is_invalid");
s32 func_001b91d0(BtlCmd*, s32) asm("func_001b91d0");
s32 func_001bb4a0(void) asm("func_001bb4a0");
s32 YS__MISSION__info_flag_bit11(void) asm("YS__MISSION__info_flag_bit11");
s32 mission_info_flag_bit14(void) asm("mission_info_flag_bit14");
s32 YS__COMMAND_SLOT__CanDrive(BtlCmd*, BtlObj*) asm("YS__COMMAND_SLOT__CanDrive");
s32 YS__PLAYER_COMMAND__mask_ab0_test(s32, u8) asm("YS__PLAYER_COMMAND__mask_ab0_test");
s32 func_001c8ab0(void) asm("func_001c8ab0");
s32 YS__MUTEX__is_lock(void*, s32) asm("YS__MUTEX__is_lock");
s32 YS__SACRIFICE__can_end_all(void) asm("YS__SACRIFICE__can_end_all");
// Tells whether battle command `cmd` can be used by `obj` right now (Drive,
// limits, summons, MP, mission locks and similar). Returns the command's
// status (usable, greyed out or hidden).
s32 YS__COMMAND_SLOT__GetStatus(BtlCmd* cmd, BtlObj* obj) asm("YS__COMMAND_SLOT__GetStatus");
s32 YS__COMMAND_SLOT__GetStatus(BtlCmd* cmd, BtlObj* obj) {
    s32 r = 0;
    BtlObj* pl = 0;
    if (obj != 0) pl = (obj->flags & 0x80) ? obj : 0;
    u16 id = cmd->id;
    switch (id) {
    case 0:
        r = 5;
        break;
    case 1:
        if (pl == 0) {
            r = 5;
        } else if (pl->faf0 == 0) {
            r = 5;
        }
        break;
    case 2:
        if (pl != 0) {
            if (YS__SHEET__is_mpdrive(pl->status)) {
                r = 5;
            } else if (pl->status->level < cmd->level) {
                r = func_001a6598(cmd->arg) ? 2 : 5;
            }
            if (YS__MISSION__info_flag_bit11()) r = 5;
        }
        break;
    case 5:
        r = YS__SACRIFICE__can_end_all() ? 0 : 5;
    case 0x37:
    case 0x7f:
        if (YS__MUTEX__is_lock(&ys_mutex_1, 0)) r = 5;
        break;
    case 0x48:
        r = mission_info_flag_bit14() ? 5 : 0;
    case 4:
        if (!YS__COMMAND_SLOT__CanDrive(cmd, pl)) r = 5;
        break;
    case 0x67:
    case 0x68:
        r = 5;
        break;
    case 0x1c4:
        if (YS__SHEET__is_mpdrive(pl->status)) {
            r = 5;
        } else if (pl->status->level < cmd->level) {
            r = 2;
        }
        break;
    case 0x14a:
        r = func_001bb4a0() ? 5 : 0;
        break;
    case 0x13c:
        if (func_001c8ab0() != 2) {
            r = 5;
        } else if (func_001b58a8()) {
            r = 5;
        }
        break;
    case 0x51:
    case 0x2c3:
        r = YS__LIMIT__GetCommandStatus(pl, cmd, 0);
        break;
    }
    if (YS__COMMAND_ELEM__is_invalid(cmd, obj) || (pl != 0 && func_001b91d0(cmd, pl->fb50)) || YS__PLAYER_COMMAND__mask_ab0_test(pl->fb44, cmd->f2e)) r = 5;
    return r;
}
}  // namespace n001bc2a8

