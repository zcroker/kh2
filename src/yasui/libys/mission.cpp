/*
 * System overview: missions (scored or timed objectives inside a battle or event).
 * What it does in the game: starting and ending a mission, success and failure (Complete/Failed,
 * game over), the mission score (attacks, steps), boss-defeat signals, the help and information
 * messages, the countdown warning sound, and Colosseum checks.
 * Main class: YS::MISSION (the current mission) and YS::MISSION_TABLE (one row per mission).
 * Key functions: Start/End/Exit/Return/Quit, Complete/complete, Failed, DeadBoss, EndSignal,
 * score_on_attack/score_on_exec/score_add_steps, ShowHelp/ShowInformation, Activate/Activate2d,
 * GetCurrent/GetCurrentId, IsExec, IsNoExp, allows_control, MISSION_TABLE::is_colosseum.
 * Globals: the mission object, built by the static initialiser at the end of the file.
 * Connections: YS::PLAYER reports attacks here; uses YS::SIGNAL for event signals, dk::Timer and
 * dk::INFORMATION for on-screen timers and messages, YS::GAMEOVER on failure, Tz::CampMenu to
 * block the pause menu, YS::SELECTOR for choices. Only the accessor part (0x1bb270-0x1bc188) is in
 * this file; the rest of the original file is not linked yet.
 */
#include "../../common/types.h"
#include "party_obj.h"
#include "mission_obj.h"

// YS::MISSION accessors (0x1bb270-0x1bc188): queries and signals on the current mission.
// The rest of the file (the MISSION constructors and its exec/parse code before 0x1bb270) is not
// linked yet. The static initialiser of the mission object and its stubs are at the end.

struct C1bb2c8 { u16 type; u16 pad; union { f32 f; s32 i; } a; s32 b; s32 c; u16 n; };
struct Flags16 { u16 lo:9; u16 bit9:1; u16 hi:6; };
struct Flags1bc { u16 a : 14; u16 b : 1; u16 c : 1; };

extern "C" {
extern YsMission* ys_mission_current;     // the current mission
extern u32 D_01d49320_w asm("ys_mission_current");  // same, as a word
#define MISSION_W ((YsMission*)D_01d49320_w)  // stores go through (u32*) so the word is reloaded after each
extern u8* ys_mission_map;
extern YsMission ys_mission_work;    // the mission object
extern YsPartyObj* ys_player;
extern u32 ys_status_flags;
extern u8 ys_mutex_2;
u32 YS__MISSION__MISSION(YsMission*, s32, const char*);
void YS__MISSION__activate(YsMission*);
void func_001bb020(YsMission*);
void func_001d5470_x8493(YsMissionSub*, s32, C1bb2c8*) asm("YS__MISSION_CAMERA__set");
void YS__MISSION__start_timer(YsMission*, C1bb2c8*);
void mission_init_count_part(YsMission*, C1bb2c8*);
void func_001d8b68(YsMission*, C1bb2c8*);
void YS__MISSION__start_combo(YsMission*, C1bb2c8*);
void YS__MISSION__start_watch(YsMission*, C1bb2c8*);
void func_001d5370_x8499(u32*, s32, s32) asm("YS__IMAGE_DATA__set_by_bar");
void YS__MISSION_SCORE__open(u32*, s32, s32, s32);
void func_0019ba60_x8501(YsPartyObj*) asm("YS__OBJ__is_exist");
void YS__SHEET__add_drive(u8*, s32);
void func_001c0890(u8);
s32 func_001d83c0(s32);
void func_001d4fd0(u32*);
void func_001d4ff0(u32*);
void YS__MISSION__play_se_if(void*);
void YS__MISSION__PostEnd(void);
u32 signal_hook_exists(s32, s32);
void YS__MISSION_CAMERA__start(void*, void*, u32);
void mission_set_state_4(YsMission*);
void func_001bb630(u32, u32);
u8 func_001bba30_u8(YsMission*) asm("YS__MISSION__ShowHelp");
void YS__MISSION__complete(YsMission*, u32, u32);
s32 type_is_2_or_25(void);
u32 request_pool_block64(s32);
void Tz__CampMenu__StartSelector(u32, s32);
s32 YS__SIGNAL__Call(u32, u32);
void mission_end_gameover(void);
u32 func_001bc090(u32);
u32 YS__SIGNAL_HOOK__Search(s32, u32);
s32 func_00181500(u32);
s32 mission_end_signal_waiting(void);
void dk__Timer__end(void);
void func_001d6c58(void);
void func_001c11a8(s32);
void YS__SELECTOR__SetPauseMode(s32);
void YS__GAMEOVER__Abort(void);
void YS__STATUS__ResetMode(void);
void func_001d6c88(void);
void func_001bbac0(void);
void func_002bc798(void);
void func_001c8d98(u8*, s32);
s32 w1758_ys_mission_isexec(void) asm("func_001bb4a0");
u32 w1758_tail4_192048(s32) asm("_Z16YS__MESSAGE__Getjjjj");
void dk__INFORMATION__openInformationWindow(u32);
void YS__IMAGE_DATA__set_by_bar(u32*, u32, s32);
void Tz__CampMenu__StartHelpGra(u32, u32);
s32 is_byte8_eq30(u32);
void YS__HE_COLOSSEUM__Start(void);
void YS__RECOV__Exec(s32);
void YS__SIGNAL_HOOK__GetJumper(u8*, s32);
void YS__JUMPER__exec(u8*, u32);
void gameover_create_mode3(s32);
void gameover_create_mode1(void);
void YS__MISSION_SCORE__on_exec(u8*, u32);
void YS__MISSION_SCORE__on_attack(u8*, u32);
void YS__MISSION_COUNT__set_steps(u8*, u32);
void SOUND__createSe(void);
u32 func_001bb4a0(void);
YsMission* func_001bbcb0(void);
void func_001bb468(void);

// Clears the current mission.
void YS__MISSION__Init(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    ys_mission_current = 0;
    ys_mission_map = 0;
}

// Builds the mission work and makes it the current mission.
u32 func_001bb288(s32 id, const char* name) {
    u32 r = YS__MISSION__MISSION(&ys_mission_work, id, name);
    ys_mission_current = &ys_mission_work;
    return r;
}

// Interpreter for one opcode of a mission script: starts timers, counters, combo
// and watch missions, opens the score display and adds drive gauge. Returns
// nonzero to continue parsing (probably).
s32 YS__MISSION__CodeParser(C1bb2c8* c, YsMission* x) {
    switch (c->type) {
    case 1:
        func_001d5470_x8493(&x->field_4c, x->bar, c);
        break;
    case 2:
        func_001d5470_x8493(&x->field_68, x->bar, c);
        break;
    case 3:
        func_001d5470_x8493(&x->field_a0, x->bar, c);
        break;
    case 4:
        YS__MISSION__start_timer(x, c);
        break;
    case 5:
        mission_init_count_part(x, c);
        break;
    case 6:
        func_001d8b68(x, c);
        break;
    case 7:
        YS__MISSION__start_combo(x, c);
        break;
    case 8: {
        u32* q = &x->score;
        func_001d5370_x8499(x->score_bar, x->bar, c->n - 1);
        YS__MISSION_SCORE__open(q, c->a.i, c->b, c->c);
        break;
    }
    case 9:
        YS__MISSION__start_watch(x, c);
        break;
    case 10:
        x->count_warning_se = c->a.i;
        break;
    case 11:
        x->drive_rate = c->a.f;
        break;
    case 12: {
        YsPartyObj* o = ys_player;
        func_0019ba60_x8501(o);
        if (o->sheet_p[431] == 1) YS__SHEET__add_drive(o->sheet_p, c->a.i);
        break;
    }
    case 13:
        func_001d5470_x8493(&x->field_84, x->bar, c);
        break;
    }
    return 1;
}

void YS__MISSION__Activate(void) {
    YsMission* p = ys_mission_current;
    if (p) YS__MISSION__activate(p);
}

// Ends the current mission, if any, and clears the current mission pointer.
void func_001bb468(void) {
    YsMission* p = ys_mission_current;
    if (p) {
        func_001bb020(p);
        ys_mission_current = 0;
    }
}

u32 func_001bb4a0(void) {
    return ys_mission_current != 0;
}

// Returns 1 if a mission is running and its flag 4 is clear.
u32 YS__MISSION__is_exec_flag4_clear(void) {
    u32 r = 0;
    if (func_001bb4a0()) { u32 m = ys_mission_current->flags & 4; r = m == 0; }
    return r;
}

// Marks a mission complete with result `id`/`arg`: plays the success sound,
// finishes the score display, fires the end hook and starts the mission camera.
void YS__MISSION__complete(YsMission* o, u32 id, u32 arg) {
    u8 snd = o->info->snd;
    if (snd) func_001c0890(snd);
    u32* q = &o->score;
    if (o->score_flags & 4) {
        if (func_001d83c0(0) > 0) func_001d4fd0(q);
        func_001d4ff0(q);
    }
    YS__MISSION__play_se_if(o->info->complete_se);
    YS__MISSION__PostEnd();
    u32* m = &o->field_68.field_0;
    if (m[1]) {
        u32 v = signal_hook_exists(id, -1);
        if (id == 16 || id == 156 || (v && !(o->info->flags & 0x40))) {
            YS__MISSION_CAMERA__start(m, o->field_c, 0);
            o->state = 2;
        } else {
            YS__MISSION_CAMERA__start(m, o->field_c, v);
            mission_set_state_4(o);
        }
        o->complete_id = id;
        o->complete_arg = arg;
    } else {
        func_001bb630(id, arg);
    }
}

// Handles a mission failure/end signal: shows the retry selector of the camp
// menu or calls the signal hook, else ends with game over.
void func_001bb630(u32 signalArg, u32 paramArg) {
    u32 signal = signalArg;
    u32 param = paramArg;
    if (type_is_2_or_25() == 0) {  // type_is_2_or_25
        if (signal != 156) {
            goto L001bb684;
        }
    }
L001bb660:
    {
        u32 block = request_pool_block64(26);  // request_pool_block64
        return Tz__CampMenu__StartSelector(block, 0);
    }

L001bb684:
    if (YS__SIGNAL__Call(signal, param) != 0) {
        return func_001bb468();
    }
    if (signal == 8) {
        return mission_end_gameover();
    }
    (void)param;
}

struct MissionSignalHook { u8 pad_0x0[8]; u32 progress_flag; };  // record returned by YS__SIGNAL_HOOK__Search
// Mission signal handler: if the signal hook or progress flag allows it, marks
// the mission complete.
void func_001bb6d0(u32 signalArg) {
    u32 signal = signalArg;
    u32 hookKey = signal;
    u32 hook = func_001bc090(signalArg);
    if (hook != 0) {
        hook = YS__SIGNAL_HOOK__Search(7, hookKey);
        if (hook != 0) {
            u32 flagId = ((MissionSignalHook*)hook)->progress_flag;
            if (flagId != 0xffff) {
                if (func_00181500(flagId) != 0) {
                    return YS__MISSION__complete(ys_mission_current, 156, signal);
                }
            }
        }
    }

    return YS__MISSION__complete(ys_mission_current, 7, signal);
}

void func_001bb740(s32 a) {
    YS__MISSION__complete(ys_mission_current, 16, a);
}

// Mission success end: plays the end sound, starts the mission camera, then either moves
// to the complete state or ends in game over.
void func_001bb768(void) {
    YS__MISSION__play_se_if(MISSION_W->info->field_18);
    *(u32*)&MISSION_W->field_a0.field_14 = 2;
    YS__MISSION_CAMERA__start(&MISSION_W->field_a0, MISSION_W->field_c, 0);
    YS__MISSION__PostEnd();
    if (mission_end_signal_waiting()) {
        *(u32*)&MISSION_W->complete_id = 8;
        *(u32*)&MISSION_W->complete_arg = -1;
        mission_set_state_4(MISSION_W);
        return;
    }
    mission_end_gameover();
}

// Returns 1 if a mission is running and its end signal is waiting (or a field is set).
s32 mission_end_signal_waiting(void) {
    s32 r = 0;
    if (func_001bb4a0() && (signal_hook_exists(8, -1) || ys_mission_current->field_a0.field_c)) r = 1;
    return r;
}

// Mission end: runs the after-end step and sends signal 15.
void func_001bb858(s32 a) {
    YS__MISSION__PostEnd();
    func_001bb468();
    YS__SIGNAL__Call(15, a);
}

// Mission end cleanup: sets mission flags 4 and 0x10, ends the timer, sets status flag 2, sets
// pause mode 5 and aborts any game over (plus two unnamed calls, probably camera related).
void YS__MISSION__PostEnd(void) {
    *(u32*)&MISSION_W->flags |= 4;
    *(u32*)&MISSION_W->flags |= 0x10;
    dk__Timer__end();
    ys_status_flags |= 2;
    func_001d6c58();
    func_001c11a8(8);
    YS__SELECTOR__SetPauseMode(5);  // copy_record_block_to_table
    YS__GAMEOVER__Abort();
}

// Ends a mission: clears its flag, resets the status mode and mission displays, and
// unlocks the mission mutex.
void func_001bb8f0() {
    YsMission* g = ys_mission_current;
    g->flags &= 0xffffffef;
    YS__STATUS__ResetMode();

    ys_status_flags &= 0xfffffffd;
    func_001d6c88();
    func_001bbac0();
    func_002bc798();
    return func_001c8d98((u32)&ys_mutex_2, 0);
}

// Opens the information window of the current mission or of the given id.
void YS__MISSION__ShowInformation(s32 n) {
    if (n == 0) {
        if (!w1758_ys_mission_isexec()) return;
        n = ys_mission_current->info->information;
    }
    if (n > 0) dk__INFORMATION__openInformationWindow(w1758_tail4_192048(n));
}

// Returns flag bit 4 of the current mission info.
s32 YS__MISSION__info_flag_bit4(void) {
    s32 r = 0;
    if (func_001bb4a0()) {
        u32 h = ys_mission_current->info->flags;
        r = (h >> 4) & 1;
    }
    return r;
}

// Returns mission info flag bit 9 if a mission is running.
u8 mission_info_flag_bit9(void) {
    u8 r = 0;
    if (func_001bb4a0()) r = ((Flags16*)&ys_mission_current->info->flags)->bit9;
    return r;
}

// Shows a mission's help image from its BAR file; returns 0 when it has none.
s32 YS__MISSION__ShowHelp(YsMission* o) {
    u32 buf[2];
    buf[0] = 0;
    buf[1] = 0;
    u32 a = o->bar;
    u8 c;
    if (!a || (c = o->info->help) == 0) return 0;
    YS__IMAGE_DATA__set_by_bar(buf, a, c - 1);
    Tz__CampMenu__StartHelpGra(buf[1], buf[0]);
    return 1;
}

u8 mission_show_help_if_exec(void) {
    if (func_001bb4a0()) return func_001bba30_u8(ys_mission_current);
    return 0;
}

// If a mission is running, applies the action for its mission type.
void func_001bbac0(void) {
    if (func_001bb4a0()) {
        u8 c = ys_mission_current->info->type;
        if (c) func_001c11a8(c);
    }
}

// Returns the id of the current mission, or 0.
u32 YS__MISSION__GetCurrentId(void) {
    YsMission* p = ys_mission_current;
    if (p == 0) return 0;
    return p->id;
}

// Returns whether the current mission gives no EXP.
u32 YS__MISSION__IsNoExp(void) {
    YsMission* p = ys_mission_current;
    if (p == 0) return 0;
    if (p->info->flags & 0x400) return 1;
    return 0;
}

// Returns 1 when the current mission is of type 2, 25 or 32 (probably the kinds that use
// a special display).
s32 type_is_2_or_25(void) {  // type_is_2_or_25
    YsMission* p = ys_mission_current;
    if (!p) return 0;
    switch (p->info->type) {
    case 2:
    case 25:
    case 32:
        return 1;
    }
    return 0;
}

// Quits a mission: mode 3 may start a Coliseum match and uses jump 139, mode 4 recovers
// the party and uses jump 141; then ends the mission and runs the jump.
void YS__MISSION__Quit(s32 m) {
    s32 id = -1;
    u8 buf[48];
    switch (m) {
    case 3:
        if (is_byte8_eq30(ys_mission_map)) YS__HE_COLOSSEUM__Start();
        id = 139;
        break;
    case 4:
        YS__RECOV__Exec(9);
        id = 141;
        break;
    }
    func_001bb468();
    YS__SIGNAL_HOOK__GetJumper(buf, id);
    YS__JUMPER__exec(buf, 0x40000000);
}

// Mission failure that ends in game over: uses the special game over mode for some
// mission types, the normal one otherwise.
void mission_end_gameover(void) {
    u8 k = ys_mission_current->info->type;
    func_001bb468();
    switch (k) {
    case 2:
    case 30:
    case 35:
        gameover_create_mode3(0);
        break;
    default:
        gameover_create_mode1();
        break;
    }
}

YsMission* func_001bbcb0(void) {
    return ys_mission_current;
}

s32 mission_get_info_field_e(void) {
    if (func_001bb4a0()) return func_001bbcb0()->info->field_e;
    return 1;
}

// Passes an action to the current mission's score counter, if scoring is on.
void YS__MISSION__score_on_exec(u32 execArg) {
    u32 execId = execArg;
    if (func_001bb4a0() == 0) {
        return;
    }

    YsMission* mission = func_001bbcb0();
    if ((mission->score_flags & 4) == 0) {
        return;
    }

    mission = func_001bbcb0();
    return YS__MISSION_SCORE__on_exec((u8*)&mission->score, execId);
}

// Passes an attack hit to the current mission's score counter, if scoring is on.
void YS__MISSION__score_on_attack(u32 attackArg) {
    u32 attackId = attackArg;
    if (func_001bb4a0() == 0) {
        return;
    }

    YsMission* mission = func_001bbcb0();
    if ((mission->score_flags & 4) == 0) {
        return;
    }

    mission = func_001bbcb0();
    return YS__MISSION_SCORE__on_attack((u8*)&mission->score, attackId);
}

// Mission: adds steps to the mission score if a mission is running and counts steps;
// returns 1 if added.
s32 YS__MISSION__score_add_steps(u32 steps) {
    if (func_001bb4a0()) {
        if (func_001bbcb0()->score_flags & 4) {
            YS__MISSION_COUNT__set_steps((u8*)&func_001bbcb0()->score, steps);
            return 1;
        }
    }
    return 0;
}

// Plays a mission sound effect if one is given.
void YS__MISSION__play_se_if(void* se) {
    if (se != 0) {
        SOUND__createSe();
    }
}

// Sets the given bits in the current mission's flags.
void YS__MISSION__set_flags528(u32 mask) {
    u32 bits = mask;
    if (func_001bb4a0() != 0) {
        YsMission* mission = func_001bbcb0();
        u32 flags = mission->mission_flags;
        flags |= bits;
        mission->mission_flags = flags;
    }
}

// Clears the given bits in the current mission's flags.
void YS__MISSION__clear_flags528(u32 mask) {
    u32 bits = mask;
    if (func_001bb4a0() != 0) {
        YsMission* mission = func_001bbcb0();
        u32 flags = mission->mission_flags;
        u32 keep = ~bits;
        flags &= keep;
        mission->mission_flags = flags;
    }
}

// Returns flag bit 11 of the current mission info.
u32 YS__MISSION__info_flag_bit11(void) {
    u32 r = 0;
    if (func_001bb4a0()) {
        u32 h = func_001bbcb0()->info->flags;
        r = (h >> 11) & 1;
    }
    return r;
}

// Returns mission info flag bit 12 if a mission is running.
u32 YS__MISSION__info_flag_bit12(void) {
    if (!func_001bb4a0()) return 0;
    u32 v = func_001bbcb0()->info->flags;
    return (v >> 12) & 1;
}

// Returns flag bit 1 of the current mission's info, or 0.
u32 YS__MISSION__info_flag_bit1(void) {
    u32 r = 0;
    if (func_001bb4a0()) {
        YsMission* v = func_001bbcb0();
        u32 x = v->info->flags;
        r = (x >> 1) & 1;
    }
    return r;
}

// Returns the count warning sound of the current mission, or the given default.
u32 YS__MISSION__get_count_warning_se(u32 defaultSe) {
    u32 se = defaultSe;
    if (func_001bb4a0() != 0) {
        YsMission* p = func_001bbcb0();
        if (p->count_warning_se != 0) {
            return func_001bbcb0()->count_warning_se;
        }
    }
    return se;
}

f32 mission_get_field_530(void) {
    if (func_001bb4a0()) return func_001bbcb0()->drive_rate;
    return 1.0f;
}

// Returns mission info flag bit 13 if a mission is running.
u32 YS__MISSION__info_flag_bit13(void) {
    u32 r = 0;
    if (func_001bb4a0()) { u32 h = func_001bbcb0()->info->flags; r = (h >> 13) & 1; }
    return r;
}

bool mission_info_flag_bit14(void) {
    if (!func_001bb4a0()) return 0;
    return ((Flags1bc*)&func_001bbcb0()->info->flags)->b;
}

// Returns 1 if a mission is running and its type is 30.
u32 func_001bc090(u32) {
    u32 r = 0;
    if (func_001bb4a0()) r = 0 < (u32)is_byte8_eq30((u32)func_001bbcb0()->info);
    return r;
}

void mission_set_state_4(YsMission* m) { m->state = 4; }

// Returns 1 if the player may move (no mission, or the mission does not block control).
s32 YS__MISSION__allows_control(void) {
    s32 r = 0;
    if (!func_001bb4a0() || !(func_001bbcb0()->flags & 0x10)) r = 1;
    return r;
}

// Returns 1 when no mission is running or the mission asks for its 2D display.
s32 YS__MISSION__IsActivate2d(void) {
    s32 r = 0;
    if (func_001bb4a0() == 0) goto yes;
    {
        u8 f = (func_001bbcb0()->info->flags >> 2) & 1;
        if (!f) goto out;
    }
yes:
    r = 1;
out:
    return r;
}


}  // extern "C"

// ---- 0x1bc188: static initialiser of the mission object (kept as a plain function), with its
// _GLOBAL__I_ (0x1bc268) and _GLOBAL__D_ (0x1bc288) stubs.
namespace n001bc188 {
typedef void (*W246Fn)(u8*);
struct W246NoTail { ~W246NoTail() {} };
void __sti___11_mission_cpp_fcee223a(void*) asm("__sti___11_mission_cpp_fcee223a");
void func_001ddd88(void*) asm("func_001ddd88");
static inline __attribute__((always_inline)) void w246_h1(YsMission* self) {
    if (self->field_260 != 0) {
        u8* p = self->field_260 + 64;
        u8* e = self->field_260;
    l1: if (p == e) return;
        p -= 64; (*(W246Fn*)(*(u8**)p + 24))(p);
        goto l1;
    }
}
static inline __attribute__((always_inline)) void w246_h2(YsMission* self) {
    if (self->field_190 != 0) {
        u8* p = self->field_190 + 156;
        u8* e = self->field_190;
    l1: if (p == e) return;
        p -= 52; (*(W246Fn*)(*(u8**)p + 24))(p);
        goto l1;
    }
}
static inline __attribute__((always_inline)) void w246_h3(YsMission* self) {
    func_001ddd88(self->field_c);
}
// Sets up and tears down the mission work at startup and exit.
void wt(u32 a, u32 b) asm("_Z33YS__MISSION__static_init_destructjjjj");
void wt(u32 a, u32 b) {
    W246NoTail nt;
    if (b == 0xffff && a == 1) __sti___11_mission_cpp_fcee223a(&ys_mission_work);
    if (b == 0xffff && a == 0) {
        w246_h1(&ys_mission_work);
        w246_h2(&ys_mission_work);
        w246_h3(&ys_mission_work);
    }
}
void YS__MISSION__static_init(void) asm("YS__MISSION__static_init");
void YS__MISSION__static_init(void) { wt(1, 0xffff); }
void func_001bc288(void) asm("func_001bc288");
void func_001bc288(void) { wt(0, 0xffff); }
}  // namespace n001bc188
