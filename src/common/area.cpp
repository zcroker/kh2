/*
 * System overview: areas and map jumps (moving between rooms and worlds).
 * What it does in the game: keeps the current world, area and entrance, and runs the "map jump"
 * when Sora walks through an exit: fade out, unload, load the new area, fade in.
 * Main class: AREA (world/area/entrance plus the layout, event and battle id triple).
 * Key functions: set/setCurrent, start/area_start_by_entrance, MapJump/MapJumpTask/mainThread
 * (the jump task and thread), IsMapJumpExec/ClearMapJumpExec, Exit, Alloc/Free/CreateAllocator/
 * GetAllocator/DestroyAllocator (the area heap), is_same_area, get_area_name, area_is_skip_area.
 * Globals: the current and next AREA objects (built by the static initialiser).
 * Connections: dk::Fade, dk::JumpEffect and dk::Monochrome for the transition, dk::BGM and
 * dk::BGSE for music and ambient sound, sa::EVENT for events at the entrance, YS::TREASURE
 * and YS::RECOV. The per-area data is loaded by YS::AREADATA (yasui/libys/areadata.cpp);
 * world names come from WORLD (world.cpp).
 */
#include "./types.h"

// AREA (0x104910-0x105550): the current world/area/entrance, the map jump task and thread,
// and the area heap. gcc makes the static initialiser (0x105400) and its _GLOBAL__I_ stub.

struct TASK;

// The id triple (layout, event, battle) is a member with its own constructor, so the static
// initialiser clears each AREA through a pointer to this +4 part.
struct AREA_ID {
    u16 layout;    // 4
    u16 event;     // 6
    u16 btl;       // 8

    AREA_ID() { set(0xffff); }
    void set(u32 v) {
        layout = v;
        event = v;
        btl = v;
    }
};

class AREA {
public:
    u8 world;      // 0
    u8 area;       // 1
    u8 entrance;   // 2
    u8 pad3;
    AREA_ID id;    // 4

    AREA() { init(0xffff); }
    void init(u32 v) {
        world = v;
        area = v;
        entrance = v;
        id.set(v);
    }

    void start();
    char* get_area_name(char* buf) const;
    bool is_same_area(const AREA* a) const;
    static void MapJumpTask(TASK* task);
    static void* GetAllocator();
    static void* Alloc(u32 size);
    static void Free(void* p);
    static bool IsMapJumpExec();
    static void DestroyAllocator();
};

// The map jump task (created by MapJump).
struct MAPJUMP_TASK {
    u32 f0;
    s32 counter;   // 4: frames to wait
    u8 flag8;      // 8
    u32 id;        // 12
    u32 snd;       // 16
};

struct Jumper {
    u32 f0;
    AREA dest;
    u8 pad14[18];
    u32 f32;
    u8 pad36[12];
};

struct Allocator {
    struct VT {
        void* (*alloc)(Allocator*, u32, void*);
        void (*free)(Allocator*, void*);
    }* vt;
};

u8 area_running;                // 1 while an area runs
AREA area_current;              // current area
AREA area_next;              // next area
AREA unit_group_map_jump_dest;
AREA area_last_arrived;
Allocator* area_allocator;        // area heap
MAPJUMP_TASK* volatile area_map_jump_exec;

static u8 area_jump_in_thread;         // a map jump happens inside the thread
static AREA area_jump_in_thread_pos;

extern "C" {
extern u8 save_data[];       // SAVERAM
extern u32 field_mode[];
extern u32 field_task_manager;
extern s32 D_0034ecd0;
extern s32 D_0034ecd4;
extern u32 D_0034ecec;
extern u32 D_0034ecf0;
extern u64 D_0034ecc0;
extern char ys_mutex_2[];

void GAME_MODE__enable(void);
void continue_save_if_allowed(void);
u32 func_0014ac08(void);
u32 get_data_359840(void);
u32 get_data_359950(void);
u32 func_0014abd8(void);
u32 get_data_3595a0(void);
u32 get_data_3596b0(void);
u32 func_0014aba8(void);
void dk__Fade__fadeIn(u32, s32, s32);
void ryj__PAX__Init(void*, u32, u32);
void ryj__SHAKE__Init(void);
void dk__Area__initMap(u64);
void YS__AreaStart(void);
void kn_friend_reset_globals_thunk(void);
void dk__Area__start(void);
void sa__EVENT__clear_area_state(void);
void dk__BGM__areaStart(void);
void dk__JumpEffect__inByType(void);
void YS__MISSION__Activate(void);
void func_0019ef70(Jumper*);
void YS__JUMPER__exec(Jumper*, s32);
void dk__Vsync__initGameSpeed(void);
void kn__VU1Draw__init(void);
void YS__AreaInit(TASK*);
void set_table_word(s32, u32);
s32 YS__TREASURE__IsInfoEmpty(void);
s32 YS__TREASURE__GetInfoNum(void);
void func_001382b8(s32);
void func_00102448(TASK*, s32);  // Tz::TaskYield
void TASK_MANAGER__killTasks(u32, s32, s32);
void ryj__PAX__Ensure(void);
void YS__UNIT__DeleteAll(void);
s32 func_002283b0(void);
void SOUND__areaInit(s32);
void func_00149ca0(void);
void dk__BGSE__areaRead(TASK*);
void dk__BGM__areaInit(void);
void func_00169148(TASK*);
void dk__Monochrome__init(void);
void func_00149c08(void);
s32 monochrome_take_request_or_is_on(void);
void ryj__PAX__ReadRequest(s32);
void YS__AreaReadRequest(void);
void func_00170888(TASK*);
void dk__BGSE__playBackGroundSe(void);
void dk__BGM__areaRead(TASK*);
s32 dk__JumpEffect__outIsExist(void);
void func_00102c18(s32, s32, void (*)(TASK*));
void TASK__kill(TASK*);
void TASK_MANAGER__create_thread(u32, s32, s32, void (*)(TASK*), s32);
void pad_lock_all(void);
void func_00169308(void);
void kn__GSEnv__GSEnv(void);
void dk__Area__exit(void);
void func_00169350(void);
void dk__Area__finalizer(AREA*);
void dk__Monochrome__exit(AREA*);
void func_00181ba0(void);
void dk__JumpEffect__outByType(u32);
s32 func_00103b38(void);
s32 func_002ee530(void);
void YS__RECOV__Exec(u32);
void YS__CONTINUE__Load(void);
MAPJUMP_TASK* func_00102788(u32, u32, u32, void (*)(TASK*));
void func_001c8d80(char*, s32);
const char* func_00105ee8(u32);
s32 sprintf(char*, const char*, ...);
s32 strlen(const char*);
s32 YS__CA_SHIP__IsSkipArea(AREA*, Jumper*);
s32 YS__EVENT_SKIP__IsSkip(AREA*, Jumper*);
void* func_00106178(void*, u32);
u8* YS__CACHE_BUFF__FixAlloc(u32);
void draw_buffers_alloc(void*, s32, u32);
void draw_buffers_free(void*);
void func_00170c00(void*);
void func_00170320(s32);

void func_00104cc0(TASK* task);
void area_start_thread(AREA* a);
void AREA__Exit(void);
void AREA__ClearMapJumpExec(void);
void AREA__setCurrent(AREA* a);
s32 area_is_skip_area(AREA* a, Jumper* j);
void AREA__CreateAllocator(u32 size, u32 a1);
}

// Starts an area: enables the game mode, fades in, loads area tables,
// initialises effects, shake, map and party/friend state and clears event state.
void AREA::start() {
    area_running = 1;
    GAME_MODE__enable();
    continue_save_if_allowed();
    dk__Fade__fadeIn(func_0014ac08(), 0, 0);
    dk__Fade__fadeIn(get_data_359840(), 0, 0);
    dk__Fade__fadeIn(get_data_359950(), 0, 0);
    dk__Fade__fadeIn(get_data_3595a0(), 0, 0);
    dk__Fade__fadeIn(get_data_3596b0(), 0, 0);
    dk__Fade__fadeIn(func_0014abd8(), 0, 0);
    dk__Fade__fadeIn(func_0014aba8(), 0, 0);
    ryj__PAX__Init(GetAllocator(), D_0034ecec, D_0034ecf0);
    ryj__SHAKE__Init();
    dk__Area__initMap(D_0034ecc0);
    YS__AreaStart();
    kn_friend_reset_globals_thunk();
    dk__Area__start();
    sa__EVENT__clear_area_state();
    dk__BGM__areaStart();
    dk__JumpEffect__inByType();
    YS__MISSION__Activate();
}

extern "C" {

// The area thread: loads each area the map jumps ask for, then starts the field.
void AREA__mainThread(TASK* task) {
    Jumper j;

    j.f32 = 0;
    func_0019ef70(&j);
    dk__Vsync__initGameSpeed();
    kn__VU1Draw__init();
    for (;;) {
        YS__AreaInit(task);
        if (!area_is_skip_area(&area_current, &j)) break;
        set_table_word(6, 0x8c0000);
        AREA__CreateAllocator(0x380000, 0x100000);
        ryj__PAX__Init(area_allocator, 0x80000, 0x20000);
        while (!YS__TREASURE__IsInfoEmpty()) {
            func_001382b8(YS__TREASURE__GetInfoNum());
            func_00102448(task, 0);
        }
        area_jump_in_thread_pos = area_current;
        area_jump_in_thread = 1;
        YS__JUMPER__exec(&j, 0);
        func_00102448(task, 0);
        area_jump_in_thread = 0;
        TASK_MANAGER__killTasks(field_mode[1], 8, 8);
        ryj__PAX__Ensure();
        AREA::DestroyAllocator();
        set_table_word(6, 0xc0000);
        YS__UNIT__DeleteAll();
        AREA__setCurrent(&area_jump_in_thread_pos);
    }
    AREA__CreateAllocator(D_0034ecd0 + D_0034ecd4, D_0034ecd4);
    set_table_word(6, 0xc0000);
    SOUND__areaInit(func_002283b0());
    func_00149ca0();
    dk__BGSE__areaRead(task);
    dk__BGM__areaInit();
    func_00169148(task);
    dk__Monochrome__init();
    func_00149c08();
    ryj__PAX__ReadRequest(monochrome_take_request_or_is_on());
    YS__AreaReadRequest();
    func_00170888(task);
    dk__BGSE__playBackGroundSe();
    dk__BGM__areaRead(task);
    while (!dk__JumpEffect__outIsExist()) {
        func_00102448(task, 0);
    }
    func_00102c18(0, 1000, func_00104cc0);
}

void func_00104cc0(TASK* task) {
    area_current.start();
    TASK__kill(task);
}

// Copies the entries of s that are set (not 0xffff).
void area_ids_merge(u16* d, u16* s) {
    if (s[0] != 0xffff) d[0] = s[0];
    if (s[1] != 0xffff) d[1] = s[1];
    if (s[2] != 0xffff) d[2] = s[2];
}

struct Cell104d30 { u8 pad[16]; u16 x, y, z; };

// d = s, with the layout/event/battle set from the save data's table where s leaves them unset.
void AREA__set(AREA* d, AREA* s) {
    d->world = s->world;
    d->entrance = s->entrance;
    d->area = s->area;
    Cell104d30* t = (Cell104d30*)(save_data + d->world * 384 + d->area * 6);
    u16 x = t->x, y = t->y, z = t->z;
    d->id.layout = x;
    d->id.event = y;
    d->id.btl = z;
    area_ids_merge(&d->id.layout, &s->id.layout);
}

// Sets the current area and starts the area main thread.
void area_start_thread(AREA* a) {
    area_jump_in_thread = 0;
    AREA__setCurrent(a);
    TASK_MANAGER__create_thread(field_task_manager, 1, 5000, AREA__mainThread, 0x2000);
}

// Starts loading area `area` of world `world` at entrance `entrance` with default
// layout, event and battle settings.
void area_start_by_entrance(u32 world, u32 area, u32 entrance) {
    struct {
        u8 world, area, entrance, pad;
        u16 layout, event, btl;
    } s;
    u32 m = 0xffff;
    s.world = world;
    s.area = area;
    s.entrance = entrance;
    s.layout = m;
    s.event = m;
    s.btl = m;
    area_start_thread((AREA*)&s);
}

// Leaves the current area: locks the pads, kills field tasks, shuts down the area, PAX
// effects and monochrome mode, and frees the area allocator.
void AREA__Exit(void) {
    area_running = 0;
    pad_lock_all();
    func_00169308();
    kn__GSEnv__GSEnv();
    dk__Area__exit();
    TASK_MANAGER__killTasks(field_task_manager, 1, 1);
    func_00169350();
    dk__Area__finalizer(&area_next);
    ryj__PAX__Ensure();
    dk__Monochrome__exit(&area_next);
    func_00181ba0();
    AREA::DestroyAllocator();
}

}

// Task that performs a requested map jump: waits for the jump effect, exits the
// area, loads continue data and starts the new area thread, then kills itself.
void AREA::MapJumpTask(TASK* t) {
    MAPJUMP_TASK* self = (MAPJUMP_TASK*)t;
    s32 n = self->counter;
    if (n > 0) {
        n -= 1;
        self->counter = n;
        if (n > 0) return;
        dk__JumpEffect__outByType(self->id);
    }
    if (func_00103b38() != 0) return;
    if (func_002ee530() != 0) return;
    if (self->snd != 0) YS__RECOV__Exec(self->snd);
    AREA__Exit();
    if (self->flag8 != 0) {
        YS__CONTINUE__Load();
        area_last_arrived.world = 0xff;
    }
    area_start_thread(&area_next);
    AREA__ClearMapJumpExec();
    TASK__kill(t);
}

extern "C" {

// Requests a jump to another map: starts the exit jump effect, runs recovery,
// locks the pads and stores the destination and sound for the map jump task.
void AREA__MapJump(const AREA* pos, u32 id, u32 mode, u8 flag, u32 snd) {
    if (area_jump_in_thread) {
        dk__JumpEffect__outByType(id | 0x80000000);
        area_jump_in_thread_pos = *pos;
        if (snd) YS__RECOV__Exec(snd);
        return;
    }
    pad_lock_all();
    MAPJUMP_TASK* t = func_00102788(field_task_manager, 0, 0x493e0, AREA::MapJumpTask);
    area_map_jump_exec = t;
    t->counter = mode;
    area_map_jump_exec->flag8 = flag;
    area_map_jump_exec->id = id;
    if (mode == 0) {
        area_map_jump_exec->snd = snd;
        dk__JumpEffect__outByType(id);
    } else {
        YS__RECOV__Exec(snd);
        area_map_jump_exec->snd = 0;
    }
    func_001c8d80(ys_mutex_2, 2);
    area_next = *pos;
}

void AREA__ClearMapJumpExec(void) {
    area_map_jump_exec = 0;
}

}

void* AREA::GetAllocator() {
    return area_allocator;
}

void* AREA::Alloc(u32 size) {
    return area_allocator->vt->alloc(area_allocator, size, __builtin_return_address(0));
}

void AREA::Free(void* p) {
    area_allocator->vt->free(area_allocator, p);
}

// Builds the area name (world code plus two digit area number, like "tt02") into a buffer.
char* AREA::get_area_name(char* buf) const {
    static char s_name[8];
    if (buf == 0) buf = s_name;
    sprintf(buf, "%s%02d", func_00105ee8(world), area);
    return buf;
}

bool AREA::is_same_area(const AREA* a) const {
    return *(u16*)this == *(u16*)a;
}

extern "C" {

// Returns a debug string with the area name, entrance and the layout/event/battle set
// letters.
char* AREA__getDebugString(AREA* p) {
    static char s_str[64];
    sprintf(s_str, "%s(%d) ", p->get_area_name(0), p->entrance);
    if (p->id.layout < 25 && p->id.event < 25 && p->id.btl < 25) {
        sprintf(s_str + strlen(s_str), "%c/%c/%c", p->id.layout + 97, p->id.event + 97, p->id.btl + 97);
    } else {
        sprintf(s_str + strlen(s_str), "%d/%d/%d", p->id.layout, p->id.event, p->id.btl);
    }
    return s_str;
}

// Sets the current world, area and entrance and stores them in the save data.
void AREA__setCurrent(AREA* a) {
    AREA__set(&area_current, a);
    save_data[12] = area_current.world;
    save_data[13] = area_current.area;
    save_data[14] = area_current.entrance;
}

}

bool AREA::IsMapJumpExec() {
    return area_map_jump_exec != 0;
}

extern "C" {

// Returns 1 if the area is skipped (Gummi Ship skip or event skip).
s32 area_is_skip_area(AREA* a, Jumper* j) {
    s32 r = 0;
    if (YS__CA_SHIP__IsSkipArea(a, j) || YS__EVENT_SKIP__IsSkip(a, j)) r = 1;
    return r;
}

// Creates the area memory allocator and its draw buffers.
void AREA__CreateAllocator(u32 size, u32 drawBufSize) {
    void* h = func_00106178(YS__CACHE_BUFF__FixAlloc(size), size);
    area_allocator = (Allocator*)h;
    draw_buffers_alloc(h, 256, drawBufSize);
}

}

// Frees the area memory allocator and its draw buffers.
void AREA::DestroyAllocator() {
    draw_buffers_free(area_allocator);
    func_00170c00(area_allocator);
    func_00170320(0);
    area_allocator = 0;
}
