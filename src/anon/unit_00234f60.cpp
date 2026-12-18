/*
 * System overview: the memory card request steps of YI::MCARD.
 * What it does in the game: each save/load operation is a small state machine called once per
 *   frame: get card info, read a directory, format or unformat, change or make a directory, create,
 *   read, write, delete or rename a file; each starts the sceMc call, waits for it with retries and
 *   turns the result into a status code.
 * Main functions: YI::MCARD::Control, command_get_info and the per-request step functions.
 * Globals: yi_mcard_cmd_step, yi_mcard_cmd_id, yi_mcard_retry_count, yi_mcard_sync_result,
 *   mcard_port, mcard_slot.
 * Connections: the sceMc library; used by the save and load screens.
 */
// Linked unit 0x00234f60-0x00236180: memory card request steps (one state machine per request type; gap functions written here).
#include "../common/types.h"

// 00234f60 (was src/anon/batch_w1697.cpp)
namespace n00234f60 {
/* 00234f60: small state machine (yi_mcard_cmd_step = step) that sets up a 2-entry table,
   waits on sceMcSync, then updates the current slot of a [N][4] slot grid
   from the result code in yi_mcard_sync_result. */
struct W1697Slot {
    s32 state;   /* 0x00 */
    s32 b;       /* 0x04 */
    s32 c;       /* 0x08 */
    s32 mode;    /* 0x0c */
    s32 flag10;  /* 0x10 */
    s32 flag14;  /* 0x14 */
    s32 flag18;  /* 0x18 */
    s32 pad1c;   /* 0x1c */
};
extern s32 yi_mcard_cmd_step asm("yi_mcard_cmd_step");
extern s32 yi_mcard_retry_count asm("yi_mcard_retry_count");
extern s32 yi_mcard_retry_wait asm("yi_mcard_retry_wait");
extern s32 D_01dae438 asm("D_01dae438");
extern s32 yi_mcard_sync_result asm("yi_mcard_sync_result");
extern s32 mcard_port asm("mcard_port");
extern s32 mcard_slot asm("mcard_slot");
extern W1697Slot yi_mcard_slot_info[][4] asm("yi_mcard_slot_info");
extern s32 D_01dae580[2] asm("D_01dae580");
extern s32 D_01dae588[2] asm("D_01dae588");
void YI__MCARD__command_finish(void) asm("YI__MCARD__command_finish");
s32 sceMcGetSlotMax(s32) asm("sceMcGetSlotMax");
s32 sceMcSync(s32, s32, s32*) asm("sceMcSync");
void sceMcGetInfo(s32, s32, s32*, s32*, s32*) asm("sceMcGetInfo");
// Memory card request step for "get info": asks each slot for its card type,
// free space and format, waits for the result and finishes the request.
/*TARGET 00234f60*/
void YI__MCARD__command_get_info(void) asm("YI__MCARD__command_get_info");
void YI__MCARD__command_get_info(void) {
    switch (yi_mcard_cmd_step) {
    case 0: {
        s32 i;
        for (i = 0; i < 2; i++) {
            D_01dae580[i] = 1;
            D_01dae588[i] = sceMcGetSlotMax(i);
        }
        sceMcGetInfo(mcard_port, mcard_slot, &yi_mcard_slot_info[mcard_port][mcard_slot].state,
                      &yi_mcard_slot_info[mcard_port][mcard_slot].c, &yi_mcard_slot_info[mcard_port][mcard_slot].b);
        yi_mcard_cmd_step++;
        break;
    }
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) {
            yi_mcard_cmd_step++;
        }
        break;
    case 2:
        if (yi_mcard_sync_result < -2 && yi_mcard_retry_count != 0) {
            yi_mcard_retry_count--;
            yi_mcard_retry_wait = 1;
            yi_mcard_cmd_step = 3;
        } else {
            W1697Slot* p = &yi_mcard_slot_info[mcard_port][mcard_slot];
            if (p->state == 3) {
                p->mode = 3;
            } else {
                switch (yi_mcard_sync_result) {
                case -1:
                    p->mode = 1;
                    D_01dae438 = 0;
                    p->flag10 = 1;
                    p->flag14 = 1;
                    break;
                case -2:
                    p->mode = 2;
                    D_01dae438 = 0;
                    p->flag10 = 1;
                    p->flag14 = 1;
                    break;
                case 0:
                    p->mode = 0;
                    D_01dae438 = 0;
                    break;
                default: {
                    W1697Slot* q = &yi_mcard_slot_info[mcard_port][mcard_slot];
                    q->mode = 3;
                    if (D_01dae438 == 0) {
                        q->flag10 = 1;
                        q->flag18 = 1;
                    }
                    D_01dae438 = 1;
                    break;
                }
                }
            }
            YI__MCARD__command_finish();
        }
        break;
    case 3:
        if (yi_mcard_retry_wait != 0) {
            yi_mcard_retry_wait--;
        } else {
            yi_mcard_cmd_step = 0;
        }
        break;
    }
}
}  // namespace n00234f60

// 002351f8 (was gap)
namespace n002351f8 {
struct McSlotS { s32 state, b, c, mode, f10, f14, f18, f1c; };
extern s32 yi_mcard_cmd_id asm("yi_mcard_cmd_id");
extern s32 yi_mcard_cmd_step asm("yi_mcard_cmd_step");
extern s32 yi_mcard_retry_count asm("yi_mcard_retry_count");
extern s32 yi_mcard_retry_wait asm("yi_mcard_retry_wait");
extern s32 yi_mcard_cmd_path asm("yi_mcard_cmd_path");
extern s32 D_01dae40c asm("D_01dae40c");
extern s32 D_01dae410 asm("D_01dae410");
extern s32 D_01dae414 asm("D_01dae414");
extern s32 D_01dae418 asm("D_01dae418");
extern s32 yi_mcard_cmd_callback asm("yi_mcard_cmd_callback");
extern s32 mcard_result_info_root asm("mcard_result_info_root");
extern s32 D_01dae440 asm("D_01dae440");
extern s32 yi_mcard_format_result asm("yi_mcard_format_result");
extern s32 D_01dae448 asm("D_01dae448");
extern s32 mcard_result_change_dir asm("mcard_result_change_dir");
extern s32 D_01dae450 asm("D_01dae450");
extern s32 yi_mcard_makefile_result asm("yi_mcard_makefile_result");
extern s32 D_01dae458 asm("D_01dae458");
extern s32 yi_mcard_read_result asm("yi_mcard_read_result");
extern s32 yi_mcard_write_result asm("yi_mcard_write_result");
extern s32 D_01dae464 asm("D_01dae464");
extern s32 D_01dae46c asm("D_01dae46c");
extern s32 yi_mcard_sync_result asm("yi_mcard_sync_result");
extern s32 D_01dae474 asm("D_01dae474");
extern s32 mcard_port asm("mcard_port");
extern s32 mcard_slot asm("mcard_slot");
extern McSlotS yi_mcard_slot_info[][4] asm("yi_mcard_slot_info");
void YI__MCARD__command_finish(void) asm("YI__MCARD__command_finish");
s32 sceMcSync(s32, s32, s32*) asm("sceMcSync");
void sceMcGetDir(s32, s32, s32, s32, s32, s32) asm("sceMcGetDir");
void sceMcFormat(s32, s32) asm("sceMcFormat");
void sceMcUnformat(s32, s32) asm("sceMcUnformat");
void sceMcChdir(s32, s32, s32, s32) asm("sceMcChdir");
void sceMcMkdir(s32, s32, s32) asm("sceMcMkdir");
void sceMcDelete(s32, s32, s32) asm("sceMcDelete");
void sceMcRename(s32, s32, s32, s32) asm("sceMcRename");
struct McResults { void* p; s32 a[12]; };
extern McResults D_01dae438 asm("D_01dae438");
void sceMcOpen(s32, s32, s32, s32) asm("sceMcOpen");
void sceMcWrite(s32, s32, s32) asm("sceMcWrite");
void sceMcClose(s32) asm("sceMcClose");
void sceMcRead(s32, s32, s32) asm("sceMcRead");
// Memory card request step: reads a directory listing (sceMcGetDir), waits for it and
// finishes the request (second variant).
void func_002351f8(void) asm("func_002351f8");
void func_002351f8(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcGetDir(mcard_port, mcard_slot, yi_mcard_cmd_path, 0, D_01dae418, D_01dae46c);
        yi_mcard_cmd_step++;
        break;
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        if (yi_mcard_sync_result >= 0) {
            mcard_result_info_root = 0;
            yi_mcard_slot_info[mcard_port][mcard_slot].f1c = yi_mcard_sync_result;
        } else if (yi_mcard_sync_result == -2) {
            mcard_result_info_root = 3;
            yi_mcard_slot_info[mcard_port][mcard_slot].f1c = -1;
        } else if (yi_mcard_sync_result == -4) {
            mcard_result_info_root = 1;
            yi_mcard_slot_info[mcard_port][mcard_slot].f1c = -1;
        } else {
            mcard_result_info_root = 2;
            yi_mcard_slot_info[mcard_port][mcard_slot].f1c = -1;
        }
        YI__MCARD__command_finish();
        break;
    }
}
// Memory card request step: reads a directory listing (sceMcGetDir), waits for it and
// finishes the request.
void func_00235398(void) asm("func_00235398");
void func_00235398(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcGetDir(mcard_port, mcard_slot, yi_mcard_cmd_path, 0, D_01dae418, D_01dae46c);
        yi_mcard_cmd_step++;
        break;
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        if (yi_mcard_sync_result >= 0) {
            D_01dae440 = 0;
            yi_mcard_slot_info[mcard_port][mcard_slot].f1c = yi_mcard_sync_result;
        } else if (yi_mcard_sync_result == -2) {
            D_01dae440 = 4;
            yi_mcard_slot_info[mcard_port][mcard_slot].f1c = -1;
        } else if (yi_mcard_sync_result == -4) {
            D_01dae440 = 2;
            yi_mcard_slot_info[mcard_port][mcard_slot].f1c = -1;
        } else {
            D_01dae440 = 3;
            yi_mcard_slot_info[mcard_port][mcard_slot].f1c = -1;
        }
        YI__MCARD__command_finish();
        break;
    }
}
// Memory card request step: formats the card (sceMcFormat), waits for it to finish and
// passes the result to the request finish handler.
void func_00235528(void) asm("func_00235528");
void func_00235528(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcFormat(mcard_port, mcard_slot);
        yi_mcard_cmd_step++;
        break;
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        if (yi_mcard_sync_result != 0) {
            if (yi_mcard_retry_count != 0) {
                yi_mcard_retry_count--;
                yi_mcard_retry_wait = 60;
                yi_mcard_cmd_step = 3;
            } else {
                yi_mcard_format_result = 1;
                YI__MCARD__command_finish();
            }
        } else {
            yi_mcard_format_result = 0;
            YI__MCARD__command_finish();
        }
        break;
    case 3:
        if (yi_mcard_retry_wait != 0) yi_mcard_retry_wait--;
        else yi_mcard_cmd_step = 0;
        break;
    }
}
// Memory card request step: unformats the card (sceMcUnformat), waits for it to finish
// and passes the result to the request finish handler.
void func_00235638(void) asm("func_00235638");
void func_00235638(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcUnformat(mcard_port, mcard_slot);
        yi_mcard_cmd_step++;
        break;
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        if (yi_mcard_sync_result != 0) {
            if (yi_mcard_retry_count != 0) {
                yi_mcard_retry_count--;
                yi_mcard_retry_wait = 60;
                yi_mcard_cmd_step = 3;
            } else {
                D_01dae448 = 1;
                YI__MCARD__command_finish();
            }
        } else {
            D_01dae448 = 0;
            YI__MCARD__command_finish();
        }
        break;
    case 3:
        if (yi_mcard_retry_wait != 0) yi_mcard_retry_wait--;
        else yi_mcard_cmd_step = 0;
        break;
    }
}
// Memory card change-directory request step: starts changing folder, waits for the
// result and turns it into a status code (0 ok, 1-4 for errors), then finishes the
// command.
void func_00235748(void) asm("func_00235748");
void func_00235748(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcChdir(mcard_port, mcard_slot, yi_mcard_cmd_path, 0);
        yi_mcard_cmd_step++;
        break;
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        switch (yi_mcard_sync_result) {
        case 0: mcard_result_change_dir = 0; break;
        case -2: mcard_result_change_dir = 4; break;
        case -4: mcard_result_change_dir = 1; break;
        case -6: mcard_result_change_dir = 3; break;
        default: mcard_result_change_dir = 2; break;
        }
        YI__MCARD__command_finish();
        break;
    }
}
// Memory card make-directory request step: starts creating the folder, waits for the
// result and turns it into a status code (0 ok, 1-4 for errors), then finishes the
// command.
void func_00235850(void) asm("func_00235850");
void func_00235850(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcMkdir(mcard_port, mcard_slot, yi_mcard_cmd_path);
        yi_mcard_cmd_step++;
        break;
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        switch (yi_mcard_sync_result) {
        case 0: D_01dae450 = 0; break;
        case -2: D_01dae450 = 4; break;
        case -3: D_01dae450 = 1; break;
        case -4: D_01dae450 = 2; break;
        default: D_01dae450 = 3; break;
        }
        YI__MCARD__command_finish();
        break;
    }
}
// Memory card request step that creates and writes a file: opens the path with create
// flags, writes the buffer and closes it, one step per call, then finishes the command.
void func_00235958(void) asm("func_00235958");
void func_00235958(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcOpen(mcard_port, mcard_slot, yi_mcard_cmd_path, 515);
        yi_mcard_cmd_step++;
        break;
    case 1:
    case 4:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        if (yi_mcard_sync_result >= 0) {
            D_01dae474 = yi_mcard_sync_result;
            yi_mcard_cmd_step++;
        } else {
            if (yi_mcard_sync_result == -2) yi_mcard_makefile_result = 6;
            else if (yi_mcard_sync_result == -3) yi_mcard_makefile_result = 1;
            else if (yi_mcard_sync_result == -4) yi_mcard_makefile_result = 2;
            else if (yi_mcard_sync_result == -5) yi_mcard_makefile_result = 3;
            else if (yi_mcard_sync_result == -7) yi_mcard_makefile_result = 7;
            else yi_mcard_makefile_result = 5;
            YI__MCARD__command_finish();
        }
        break;
    case 3:
        sceMcWrite(D_01dae474, D_01dae410, D_01dae414);
        yi_mcard_cmd_step++;
        break;
    case 5:
        if (yi_mcard_sync_result >= 0) {
            if (yi_mcard_sync_result == D_01dae414) yi_mcard_makefile_result = 0;
            else yi_mcard_makefile_result = 4;
        } else {
            if (yi_mcard_sync_result == -2) yi_mcard_makefile_result = 6;
            else if (yi_mcard_sync_result == -3) yi_mcard_makefile_result = 1;
            else if (yi_mcard_sync_result == -4) yi_mcard_makefile_result = 7;
            else if (yi_mcard_sync_result == -5) yi_mcard_makefile_result = 3;
            else if (yi_mcard_sync_result == -8) yi_mcard_makefile_result = 4;
            else yi_mcard_makefile_result = 5;
        }
        yi_mcard_cmd_step++;
        break;
    case 6:
        sceMcClose(D_01dae474);
        yi_mcard_cmd_step++;
        break;
    case 7:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) YI__MCARD__command_finish();
        break;
    }
}
// Memory card delete request step: starts deleting the file, waits for the result and
// turns it into a status code (0 ok, 1-5 for the card errors), then finishes the
// command.
void func_00235b40(void) asm("func_00235b40");
void func_00235b40(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcDelete(mcard_port, mcard_slot, yi_mcard_cmd_path);
        yi_mcard_cmd_step++;
        break;
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        switch (yi_mcard_sync_result) {
        case 0: D_01dae458 = 0; break;
        case -2: D_01dae458 = 4; break;
        case -4: D_01dae458 = 1; break;
        case -5: D_01dae458 = 5; break;
        case -6: D_01dae458 = 2; break;
        default: D_01dae458 = 3; break;
        }
        YI__MCARD__command_finish();
        break;
    }
}
// Memory card request step that reads a file: opens the path for reading, reads it into
// the buffer and closes it, one step per call, then finishes the command.
void func_00235c50(void) asm("func_00235c50");
void func_00235c50(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcOpen(mcard_port, mcard_slot, yi_mcard_cmd_path, 1);
        yi_mcard_cmd_step++;
        break;
    case 1:
    case 4:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        if (yi_mcard_sync_result >= 0) {
            D_01dae474 = yi_mcard_sync_result;
            yi_mcard_cmd_step++;
        } else {
            if (yi_mcard_sync_result == -2) yi_mcard_read_result = 5;
            else if (yi_mcard_sync_result == -3) yi_mcard_read_result = 6;
            else if (yi_mcard_sync_result == -4) yi_mcard_read_result = 1;
            else if (yi_mcard_sync_result == -5) yi_mcard_read_result = 2;
            else if (yi_mcard_sync_result == -7) yi_mcard_read_result = 7;
            else yi_mcard_read_result = 4;
            YI__MCARD__command_finish();
        }
        break;
    case 3:
        sceMcRead(D_01dae474, D_01dae410, D_01dae414);
        yi_mcard_cmd_step++;
        break;
    case 5:
        if (yi_mcard_sync_result >= 0) {
            if (yi_mcard_sync_result == D_01dae414) yi_mcard_read_result = 0;
            else yi_mcard_read_result = 3;
        } else {
            if (yi_mcard_sync_result == -2) yi_mcard_read_result = 5;
            else if (yi_mcard_sync_result == -3) yi_mcard_read_result = 3;
            else if (yi_mcard_sync_result == -4) yi_mcard_read_result = 7;
            else if (yi_mcard_sync_result == -5) yi_mcard_read_result = 2;
            else yi_mcard_read_result = 4;
        }
        yi_mcard_cmd_step++;
        break;
    case 6:
        sceMcClose(D_01dae474);
        yi_mcard_cmd_step++;
        break;
    case 7:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) YI__MCARD__command_finish();
        break;
    }
}
// Memory card request step that writes a file: opens the path for writing, writes the
// buffer and closes it, one step per call, then finishes the command.
void func_00235e28(void) asm("func_00235e28");
void func_00235e28(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcOpen(mcard_port, mcard_slot, yi_mcard_cmd_path, 2);
        yi_mcard_cmd_step++;
        break;
    case 1:
    case 4:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        if (yi_mcard_sync_result >= 0) {
            D_01dae474 = yi_mcard_sync_result;
            yi_mcard_cmd_step++;
        } else {
            if (yi_mcard_sync_result == -2) yi_mcard_write_result = 7;
            else if (yi_mcard_sync_result == -3) yi_mcard_write_result = 1;
            else if (yi_mcard_sync_result == -4) yi_mcard_write_result = 2;
            else if (yi_mcard_sync_result == -5) yi_mcard_write_result = 3;
            else if (yi_mcard_sync_result == -7) yi_mcard_write_result = 4;
            else yi_mcard_write_result = 6;
            YI__MCARD__command_finish();
        }
        break;
    case 3:
        sceMcWrite(D_01dae474, D_01dae410, D_01dae414);
        yi_mcard_cmd_step++;
        break;
    case 5:
        if (yi_mcard_sync_result >= 0) {
            if (yi_mcard_sync_result == D_01dae414) yi_mcard_write_result = 0;
            else yi_mcard_write_result = 5;
        } else {
            if (yi_mcard_sync_result == -2) yi_mcard_write_result = 7;
            else if (yi_mcard_sync_result == -3) yi_mcard_write_result = 1;
            else if (yi_mcard_sync_result == -4) yi_mcard_write_result = 4;
            else if (yi_mcard_sync_result == -5) yi_mcard_write_result = 3;
            else if (yi_mcard_sync_result == -8) yi_mcard_write_result = 5;
            else yi_mcard_write_result = 6;
        }
        yi_mcard_cmd_step++;
        break;
    case 6:
        sceMcClose(D_01dae474);
        yi_mcard_cmd_step++;
        break;
    case 7:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) YI__MCARD__command_finish();
        break;
    }
}
// Memory card rename request step: starts the rename, waits for it, then maps the result
// to a status code (0 ok, 3 not found, 1 / 2 errors) and finishes the command.
void func_00236010(void) asm("func_00236010");
void func_00236010(void) {
    switch (yi_mcard_cmd_step) {
    case 0:
        sceMcRename(mcard_port, mcard_slot, yi_mcard_cmd_path, D_01dae40c);
        yi_mcard_cmd_step++;
        break;
    case 1:
        if (sceMcSync(1, 0, &yi_mcard_sync_result)) yi_mcard_cmd_step++;
        break;
    case 2:
        switch (yi_mcard_sync_result) {
        case 0: D_01dae464 = 0; break;
        case -2: D_01dae464 = 3; break;
        case -4: D_01dae464 = 1; break;
        default: D_01dae464 = 2; break;
        }
        YI__MCARD__command_finish();
        break;
    }
}
void func_00236110(void) asm("func_00236110");
void func_00236110(void) {
    D_01dae438.a[11] = ((s32 (*)(s32))yi_mcard_cmd_callback)(yi_mcard_cmd_id) == 0;
    YI__MCARD__command_finish();
}
}  // namespace n002351f8

// 00236148 (was src/anon/batch_w13.cpp)
namespace n00236148 {
extern s32 yi_mcard_cmd_type asm("yi_mcard_cmd_type");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
/*TARGET 00236148*/
// 0x00232e60: definition moved into src/anon/unit_00231500.cpp

void YI__MCARD__Control(void) asm("YI__MCARD__Control");
// 0x00232e60: definition moved into src/anon/unit_00231500.cpp

void YI__MCARD__Control(void) {
    yi_mcard_command_table[yi_mcard_cmd_type]();
}
}  // namespace n00236148

