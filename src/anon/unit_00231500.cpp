/*
 * System overview: event audio, voice and camera commands (sa::EVENT).
 * What it does in the game: during cutscenes, reads the event sound data and audio file names,
 * plays voices (by voice language), handles BGSE and voice fade out, sets up motion control work,
 * and runs camera commands (start camera, object camera, camera collision, crossfade, player
 * offset camera).
 * Main class: sa::EVENT (audio_read_set, set_audio_data, read_se_data, getAudioFileName,
 * getVoiceLanguage, set_bin_seq_bgse/start_camera/objcamera/cameraCollision/crossfade,
 * set_bin_voice_all_fadeout, camera_ctrl, set_player_offset_camera/playerOffsetCameraTask,
 * clearMotionCtrlWk, isTTPacheVoicePlay).
 * Connections: SOUND (voicePlay, setSeEventBank, silentBgSe), YS::FILE::ReadBack, dk::EventCamera,
 * dk::ObjCamera, dk::Camera; the event core is in unit_00224780.cpp.
 */
// Linked unit 0x00231500-0x00232f08 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_00231500_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../sasa/event.hpp"
#include "../tozawa/menu_sound.hpp"

// 00231500 (was src/anon/batch_w2459.cpp)
namespace n00231500 {
#define W1695_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1695Vec {
    f32 x, y, z, w;
    W1695Vec() {}
    W1695Vec(const W1695Vec& o) { W1695_QCOPY(this, &o); }
    W1695Vec& operator=(const W1695Vec& o) { if (this != &o) W1695_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1695Mtx {
    W1695Vec r0, r1, r2, r3;
    // VU0 matrix * column vector.
    W1695Vec operator*(const W1695Vec& v) const {
        W1695Vec o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct W1695Camera {
    W1695Vec eye;
    W1695Vec target;
    f32 roll;
    f32 fov;
};
struct W1695Track { s32 id; s16 start; s16 end; };
// One camera key: eye xyz, target xyz, roll, fov.
struct W1695Key { f32 eye[3]; f32 target[3]; f32 roll; f32 fov; };
s32 dk__Camera__isMultiCrossFade(void) asm("dk__Camera__isMultiCrossFade");
s32 sa__EVENT__isSceneEventExec_thunk(void) asm("sa__EVENT__isSceneEventExec_thunk");
void sa__EVENT__calcValue_enc(W1695Key* out, void* track, f32 t) asm("sa__EVENT__calcValue_enc");
void sa__EVENT__calcValue_objDefault(W1695Key* out, void* ctl, f32 t) asm("sa__EVENT__calcValue_objDefault");
void copy_floats_to_global(W1695Key* key) asm("copy_floats_to_global");
void dk__EventCamera__lookAt(W1695Vec eye, W1695Vec target, f32 roll, f32 fov, s32 one, u8 a, u8 b, u8 c) asm("dk__EventCamera__lookAt");
void* W1695_GetPlayer(void) asm("_ZN2YS3OBJ9GetPlayerEv");
void W1695_setCameraNumber(s32) asm("_ZN2kn15setCameraNumberEi");
extern void** D_0035dce0 asm("D_0035dce0");
extern W1695Track* sa_event_camera_wk asm("sa_event_camera_wk");
extern s32 sa_event_frame asm("sa_event_frame");
extern f32 D_0035de1c asm("D_0035de1c");
extern u8 D_0035de0a asm("D_0035de0a");
extern u8 sa_event_bin_seq_start_camera asm("sa_event_bin_seq_start_camera");
extern s32 D_0035de10 asm("D_0035de10");
extern u8 D_0035de14 asm("D_0035de14");
extern u8 D_0035de15 asm("D_0035de15");
extern W1695Mtx* D_0035de18 asm("D_0035de18");
extern W1695Camera sa_event_camera asm("sa_event_camera");
extern u8 sa_event_channels[8][32] asm("sa_event_channels");
static inline __attribute__((always_inline)) void W1695_Ctl(W1695Key* k, void* c, f32 t) { sa__EVENT__calcValue_objDefault(k, c, t); }
// Moves the event (cutscene) camera each frame: works out eye, target, field
// of view and roll from the event's camera keys and sets the camera.
/*TARGET 00231500*/
void sa__EVENT__camera_ctrl(void) asm("sa__EVENT__camera_ctrl");
void sa__EVENT__camera_ctrl(void) {
    s32 count = 0;
    s32 n = 0;
    s32 i;
    s32 start;
    s32 end;
    W1695Key key;
    key.eye[0] = 0.0f; key.eye[1] = 0.0f; key.eye[2] = 0.0f;
    key.target[0] = 0.0f; key.target[1] = 0.0f; key.target[2] = 0.0f;
    key.roll = 0.0f;
    key.fov = 1.0f;
    if (dk__Camera__isMultiCrossFade() == 1) {
        s32 j;
        for (j = 0; j < 128; j++) {
            W1695Track* tr = &sa_event_camera_wk[j];
            if (tr->id != -1) {
                start = tr->start;
                end = tr->end;
                if (sa_event_frame >= start) count += sa_event_frame < end;
            }
        }
    }
    for (i = 0; i < 128; i++) {
        W1695Camera* cam = &sa_event_camera;
        s32 id = sa_event_camera_wk[i].id;
        if (id == -1) continue;
        start = sa_event_camera_wk[i].start;
        end = sa_event_camera_wk[i].end;
        if (sa__EVENT__isSceneEventExec_thunk()) end--;
        if (sa_event_frame < start || end < sa_event_frame) continue;
        f32 t = 0.0f;
        if (sa__EVENT__isSceneEventExec_thunk()) t = 0.5f;
        t = D_0035de1c * 0.5f + t - start;
        if (!sa__EVENT__isSceneEventExec_thunk()) {
            f32 len = end - start;
            if (len < t) t = len;
        }
        sa__EVENT__calcValue_enc(&key, D_0035dce0[id], t);
        if (dk__Camera__isMultiCrossFade() == 1 && n == count - 1) W1695_setCameraNumber(1);
        else W1695_setCameraNumber(0);
        if (D_0035de0a == 1 && D_0035de10 == 1) {
            W1695_Ctl(&key, sa_event_channels, t);
            copy_floats_to_global(&key);
            sa_event_camera.fov = key.fov;
            sa_event_camera.roll = -key.roll;
            W1695Mtx* m = (W1695Mtx*)((u8*)W1695_GetPlayer() + 0x40);
            sa_event_camera.eye.w = 1.0f;
            sa_event_camera.eye = *m * sa_event_camera.eye;
            sa_event_camera.target.w = 1.0f;
            sa_event_camera.target = *m * sa_event_camera.target;
        } else {
            copy_floats_to_global(&key);
            sa_event_camera.roll = key.roll;
            sa_event_camera.fov = key.fov;
            sa_event_camera.eye.w = 1.0f;
            sa_event_camera.eye = *D_0035de18 * sa_event_camera.eye;
            sa_event_camera.target.w = 1.0f;
            sa_event_camera.target = *D_0035de18 * sa_event_camera.target;
        }
        f32 fov = cam->fov * 0.0174532924f;
        dk__EventCamera__lookAt(cam->eye, cam->target, cam->roll, fov, 1, D_0035de14, D_0035de15, sa_event_bin_seq_start_camera);
        n++;
        W1695_setCameraNumber(0);
    }
}
}  // namespace n00231500
#undef W1695_QCOPY

// 00231928 (was src/anon/tiny_leaf.cpp)
namespace n00231928 {
/*TARGET 00231928*/
// 00229830: moved to src/sasa/musical_score.cpp (linked unit)

void sa_event_register_cmd(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21sa_event_register_cmdjjjj");
// 00229830: moved to src/sasa/musical_score.cpp (linked unit)

extern u32 D_0035dce0 asm("D_0035dce0");
// Registers an event command at its start frame.
void sa_event_register_cmd(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r13 = 0u, r14 = 0u, r15 = 0u;
    r15 = (u32)(s32)(((EvCmd*)r4)->start_id);
    r13 = D_0035dce0;
    r15 = (u32)(r15 << 2);
    r15 = (u32)(r15 + r13);
    *(u32*)r15 = r4;
}
}  // namespace n00231928

// 00231948 (was src/anon/auto80_199_queue.cpp)
namespace n00231948 {
// Event command: starts a camera cross fade with the given length (bit 0x8000 selects
// the mode), unless the event is skipped.
/*TARGET 00231948*/
void sa__EVENT__set_bin_seq_crossfade(u32 evCmd) asm("_Z32sa__EVENT__set_bin_seq_crossfadej");
void sa__EVENT__set_bin_seq_crossfade(u32 evCmd) {
    EvCmd* s16v = (EvCmd*)evCmd;
    s32 t14;
    s32 a4;
    f32 f12;

    if (sa__EVENT__checkStart(((EvCmd*)evCmd)->start_id) != 0) {
        return;
    }
    if (sa__EVENT__isJumpMode(s16v->start_id) != 0) {  // flag_query_by_index
        return;
    }

    t14 = 0;
    a4 = s16v->arg_6;
    if ((a4 & 0x8000) != 0) {
        a4 = a4 & 0x7fff;
        t14 = 1;
    }
    f12 = (f32)a4;
    dk__Camera__crossFadeStart(t14, f12);
}
}  // namespace n00231948

// 002319c0 (was src/anon/batch_w1696.cpp)
namespace n002319c0 {
#define W1696_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1696Vec {
    f32 x, y, z, w;
    W1696Vec() {}
    W1696Vec(const W1696Vec& o) { W1696_QCOPY(this, &o); }
    W1696Vec& operator=(const W1696Vec& o) { if (this != &o) W1696_QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct W1696Mtx {
    W1696Vec r0, r1, r2, r3;
    W1696Mtx() {}
    W1696Mtx(const W1696Mtx& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    W1696Mtx& operator=(const W1696Mtx& o) {
        if (this != &o) {
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        }
        return *this;
    }
    // inverse of a rigid (orthonormal) transform in place: transpose + negated translation
    void invOrtho() {
        asm volatile(".set noreorder\n\t"
                 "lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    // VU0 matrix * column vector.
    W1696Vec operator*(const W1696Vec& v) const {
        W1696Vec o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
// kn::Projection (256 bytes)
struct W1696Proj {
    W1696Mtx m0;
    f32 f40;
    f32 fov[2];     // indexed by WorH (getFOV)
    f32 size[3];    // 0x4c width, 0x50 height
    f32 f58[3];
    f32 f64, f68, f6c, f70, f74, f78;
    W1696Mtx m80;
    W1696Mtx mC0;
};
struct W1696Key {
    s32 time : 29;
    u32 type : 3;
    f32 value;
    f32 tanIn;
    f32 tanOut;
};
struct W1696Chan { W1696Key key[2]; };
struct W1696Player { u8 pad[0x40]; W1696Mtx mtx; };
extern W1696Chan sa_event_channels[8] asm("sa_event_channels");
extern s32 sa_event_end_frame asm("sa_event_end_frame");
void dk__ObjCamera__calcDefaultView(W1696Vec* eye, W1696Vec* at) asm("dk__ObjCamera__calcDefaultView");
W1696Proj* kn__getProjection(s32) asm("kn__getProjection");
void* kn__getCamera(s32) asm("kn__getCamera");
f32 kn__Projection__fovXToFovY(W1696Proj*, f32) asm("kn__Projection__fovXToFovY");
void kn__Camera__getPosition(void* cam, W1696Vec*) asm("kn__Camera__getPosition");
void kn__Camera__getReference(void* cam, W1696Vec*) asm("kn__Camera__getReference");
f32 W1696_getFov(void) asm("_ZN2dk9ObjCamera6getFovEv");
W1696Player* W1696_GetPlayer(void) asm("_ZN2YS3OBJ9GetPlayerEv");
f32 W1696_getRoll(void* cam) asm("_ZNK2kn6Camera7getRollEv");
f32 W1696_getFOV(const W1696Proj* p, s32 worh) asm("_ZNK2kn10Projection6getFOVENS0_4WorHE");
// Starts the object camera at the start of an event (cutscene) at `frame`: works out the
// default view, field of view and roll from the camera and player, so the event camera
// starts from the game view.
/*TARGET 002319c0*/
void sa__EVENT__set_objcamera_event_in(s32 frame) asm("sa__EVENT__set_objcamera_event_in");
void sa__EVENT__set_objcamera_event_in(s32 frame) {
    W1696Vec at;
    W1696Vec eye;
    dk__ObjCamera__calcDefaultView(&eye, &at);
    W1696Proj* proj = kn__getProjection(1);
    f32 fov = kn__Projection__fovXToFovY(proj, W1696_getFov()) * 57.2957763671875f;
    eye.w = 1.0f;
    at.w = 1.0f;
    W1696Mtx m(W1696_GetPlayer()->mtx);
    m.invOrtho();
    eye = m * eye;
    at = m * at;
    for (s32 i = 0; i < 2; i++) {
        sa_event_channels[0].key[i].type = sa_event_channels[1].key[i].type = sa_event_channels[2].key[i].type = sa_event_channels[3].key[i].type = sa_event_channels[4].key[i].type = sa_event_channels[5].key[i].type = sa_event_channels[6].key[i].type = sa_event_channels[7].key[i].type = 2;
        sa_event_channels[0].key[i].tanIn = sa_event_channels[1].key[i].tanIn = sa_event_channels[2].key[i].tanIn = sa_event_channels[4].key[i].tanIn = sa_event_channels[3].key[i].tanIn = sa_event_channels[5].key[i].tanIn = sa_event_channels[6].key[i].tanIn = sa_event_channels[7].key[i].tanIn = 0.0f;
    }
    sa_event_channels[0].key[1].tanOut = sa_event_channels[1].key[1].tanOut = sa_event_channels[2].key[1].tanOut =
        sa_event_channels[3].key[1].tanOut = sa_event_channels[4].key[1].tanOut = sa_event_channels[5].key[1].tanOut =
        sa_event_channels[6].key[1].tanOut = sa_event_channels[7].key[1].tanOut = 0.0f;
    sa_event_channels[0].key[0].time = sa_event_channels[1].key[0].time = sa_event_channels[2].key[0].time =
        sa_event_channels[3].key[0].time = sa_event_channels[4].key[0].time = sa_event_channels[5].key[0].time =
        sa_event_channels[6].key[0].time = sa_event_channels[7].key[0].time = (frame << 9) / 30;
    sa_event_channels[0].key[1].time = sa_event_channels[1].key[1].time = sa_event_channels[2].key[1].time =
        sa_event_channels[3].key[1].time = sa_event_channels[4].key[1].time = sa_event_channels[5].key[1].time =
        sa_event_channels[6].key[1].time = sa_event_channels[7].key[1].time = (sa_event_end_frame << 9) / 30;
    sa_event_channels[0].key[1].value = eye.x;
    sa_event_channels[1].key[1].value = -eye.y;
    sa_event_channels[2].key[1].value = -eye.z;
    sa_event_channels[3].key[1].value = at.x;
    sa_event_channels[4].key[1].value = -at.y;
    sa_event_channels[5].key[1].value = -at.z;
    sa_event_channels[6].key[1].value = 0.0f;
    sa_event_channels[7].key[1].value = fov;

    void* cam = kn__getCamera(1);
    kn__Camera__getPosition(cam, &eye);
    kn__Camera__getReference(cam, &at);
    eye.w = 1.0f;
    at.w = 1.0f;
    f32 roll = W1696_getRoll(cam);
    *proj = *kn__getProjection(1);
    f32 fov2 = kn__Projection__fovXToFovY(proj, W1696_getFOV(proj, 0)) * 57.2957763671875f;
    eye = m * eye;
    at = m * at;
    sa_event_channels[0].key[0].value = eye.x;
    sa_event_channels[1].key[0].value = -eye.y;
    sa_event_channels[2].key[0].value = -eye.z;
    sa_event_channels[3].key[0].value = at.x;
    sa_event_channels[4].key[0].value = -at.y;
    sa_event_channels[5].key[0].value = -at.z;
    sa_event_channels[6].key[0].value = roll * 180.0f / 3.14159274f;
    sa_event_channels[7].key[0].value = fov2;
}
}  // namespace n002319c0
#undef W1696_QCOPY

// 00232070 (was src/anon/batch_w52.cpp)
namespace n00232070 {
u32 sa__EVENT__checkStart(s16) asm("sa__EVENT__checkStart");
u32 func_002ba620(void) asm("func_002ba620");
void sa__EVENT__set_objcamera_event_in(s16) asm("sa__EVENT__set_objcamera_event_in");
extern u8 D_0035de0a[] asm("D_0035de0a");
extern u8 sa_event_end_request[] asm("sa_event_end_request");
extern s32 D_0035de10 asm("D_0035de10");
// Event command: stores the object camera mode from the command; mode 1 starts the object camera
// event-in, mode 0 sets sa_event_end_request unless func_002ba620() is set.
/*TARGET 00232070*/
void sa__EVENT__set_bin_seq_objcamera(s16* p) asm("sa__EVENT__set_bin_seq_objcamera");
void sa__EVENT__set_bin_seq_objcamera(s16* p) {
    if (sa__EVENT__checkStart(p[2])) return;
    D_0035de0a[0] = 1;
    s32 m = p[3];
    D_0035de10 = m;
    if (m != 0) {
        if (m == 1) sa__EVENT__set_objcamera_event_in(p[2]);
    } else if (!func_002ba620()) {
        sa_event_end_request[0] = 1;
    }
}
}  // namespace n00232070

// 00232100 (was src/anon/tiny.cpp)
namespace n00232100 {
extern u32 sa_event_bin_seq_start_camera asm("sa_event_bin_seq_start_camera");
/*TARGET 00232100*/
void sa__EVENT__set_bin_seq_start_camera(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35sa__EVENT__set_bin_seq_start_camerajjjj");
void sa__EVENT__set_bin_seq_start_camera(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&sa_event_bin_seq_start_camera = (u8)v;
}
}  // namespace n00232100

// 00232110 (was src/anon/batch_w12.cpp)
namespace n00232110 {
extern s16 D_0035de14 asm("D_0035de14");
extern u8 D_0035de15 asm("D_0035de15");
// Event command: turns camera collision on or off.
/*TARGET 00232110*/
void sa__EVENT__set_bin_seq_cameraCollision(s16* p) asm("sa__EVENT__set_bin_seq_cameraCollision");
void sa__EVENT__set_bin_seq_cameraCollision(s16* p) {
    *(u8*)&D_0035de14 = 1;
    switch (p[3]) {
    case 0: D_0035de15 = 0; break;
    case 1: D_0035de15 = 1; break;
    }
}
}  // namespace n00232110

// 00232150 (was src/anon/batch_w274.cpp)
namespace n00232150 {
struct V4 {
    f32 x, y, z, w;
    V4() {}
    V4(const V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4& operator=(const V4& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
struct M4 { V4 r[4]; };
struct OB { u8 pad[64]; M4 m; };
union UOB { OB* p; f32 f; };
struct OO { u8 pad[8]; UOB u; };
static inline V4 operator*(const M4& m, const V4& v) {
    V4 r;
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                 "sqc2 $vf5, 0(%0)" : : "r"(&r), "r"(&m), "r"(&v) : "memory");
    return r;
}
static inline V4 operator+(const V4& a, const V4& b) {
    V4 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
// 0x001d0678: definition moved into src/anon/unit_001cf0b0.cpp
extern u8 D_0035de26 asm("D_0035de26");
s32 func_002283b0(void) asm("func_002283b0");
s32 func_002283c8(void) asm("func_002283c8");
OO* event_idx_find_by_id(s32) asm("event_idx_find_by_id");
void* kn__getCamera(s32) asm("kn__getCamera");
// buffer_get_by_index
void kn__Camera__getPosition(void*, V4*) asm("kn__Camera__getPosition");
// vec_copy_at80_if_diff
void kn__Camera__getReference(void*, V4*) asm("kn__Camera__getReference");
// vec_copy_at96_if_diff
s32 YS__OBJ__is_valid(u8*) asm("YS__OBJ__is_valid");
// list_contains_ptr
void kn__Camera__lookAt_2(void*, V4*, V4*) asm("kn__Camera__lookAt_2");
void TASK__kill(void*) asm("TASK__kill");
// Event camera task: while the player-offset camera mode is on, moves the camera
// position and look-at point into the space of the event's player actor (one of three
// ids by game state); otherwise ends the task.
/*TARGET 00232150*/
void sa__EVENT__playerOffsetCameraTask(void* self) asm("sa__EVENT__playerOffsetCameraTask");
void sa__EVENT__playerOffsetCameraTask(void* self) {
    OO* o;
    if (func_002283b0()) o = event_idx_find_by_id(1363);
    else if (func_002283c8()) o = event_idx_find_by_id(1489);
    else o = event_idx_find_by_id(572);
    if (D_0035de26 == 1) {
        V4 a, b;
        void* c = kn__getCamera(1);  // buffer_get_by_index
        kn__Camera__getPosition(c, &a);  // vec_copy_at80_if_diff
        kn__Camera__getReference(c, &b);  // vec_copy_at96_if_diff
        if (o) {
            if (YS__OBJ__is_valid((u8*)o->u.p)) {  // list_contains_ptr
                a.w = 1.0f;
                a = o->u.p->m * a;
                b.w = 1.0f;
                b = o->u.p->m * b;
                kn__Camera__lookAt_2(c, &a, &b);
            } else TASK__kill(self);
        } else TASK__kill(self);
    } else TASK__kill(self);
}
}  // namespace n00232150

// 002322b8 (was src/anon/batch_w47.cpp)
namespace n002322b8 {
// 0x001e7230: definition moved into src/anon/unit_001e0cb8.cpp

extern u8 D_0035de26 asm("D_0035de26");
extern u8 D_00232150[] asm("D_00232150");
void func_00102c18(s32, s32, void*) asm("func_00102c18");
s32 func_002282f0u(u16) asm("sa__EVENT__checkStart");
// Event command: when arg_6 is 0, starts the player offset camera task once (guarded by
// D_0035de26); otherwise clears that guard.
/*TARGET 002322b8*/
void sa__EVENT__set_player_offset_camera(u8* p) asm("sa__EVENT__set_player_offset_camera");
void sa__EVENT__set_player_offset_camera(u8* p) {
    if (func_002282f0u(((EvCmdU*)p)->start_id)) return;
    if (!((EvCmdU*)p)->arg_6) {
        if (D_0035de26) return;
        func_00102c18(1, 29990, D_00232150);
        D_0035de26 = 1;
    } else D_0035de26 = 0;
}
}  // namespace n002322b8

// 00232328 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00232328 {
u32 func_00228378(u32, u32, u32, u32) asm("_ZN2sa5EVENT16isSceneEventExecEv");
/*TARGET 00232328*/
u32 sa__EVENT__isSceneEventExec_thunk(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z33sa__EVENT__isSceneEventExec_thunkjjjj");
u32 sa__EVENT__isSceneEventExec_thunk(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call4_00228378)(u32, u32, u32, u32) = func_00228378;
    r2 = fp_call4_00228378(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00232328

// 00232348 (was src/anon/batch_w63.cpp)
namespace n00232348 {
s32 func_00105c30(void) asm("func_00105c30");
s32 get_voice_language_flag(void) asm("get_voice_language_flag");
extern u32 region_language asm("region_language");
extern u32 region_data_language asm("region_data_language");
extern u8 str_voice_lang_fj asm("str_voice_lang_fj");
/*TARGET 00232348*/
// 0x001e6b00: definition moved into src/anon/unit_001e0cb8.cpp

u32 sa__EVENT__getVoiceLanguage(void) asm("sa__EVENT__getVoiceLanguage");
// 0x001e6b00: definition moved into src/anon/unit_001e0cb8.cpp

u32 sa__EVENT__getVoiceLanguage(void) {
    u32 r;
    if (func_00105c30() == 8) {
        if (get_voice_language_flag()) r = (u32)&str_voice_lang_fj;
        else r = region_language;
    } else r = region_data_language;
    return r;
}
}  // namespace n00232348

// 00232398 (was src/anon/batch_w1816_nsa.cpp)
namespace n00232398 {
// --- 00232398
struct W1816E { void* p; u16 pad; u8 flag; char name[25]; };
struct W1816M { u32 x; s16 count; s16 pad; W1816E e[1]; };
struct W1816O { s32 a; s32 b; s32 c; s32 d; s32 e; u8 pad[28]; char name[16]; };
// o->v = (object matrix) * (0,0,1,0), through a function-local static.
// 0016e3e0: moved to src/anon/unit_0016d2e0.cpp

extern W1816M* sa_event_audio_list asm("sa_event_audio_list");
void sa__EVENT__set_audio_data(void) asm("sa__EVENT__set_audio_data");
W1816O* sa__EVENT__get_free_read_wk(void) asm("sa__EVENT__get_free_read_wk");
void strcat(char*, const char*) asm("strcat");
// Requests the cutscene audio files in a list: gives each a free read work with its file
// name.
/*TARGET 00232398*/
void event_audio_list_request(W1816M* m) asm("event_audio_list_request");
void event_audio_list_request(W1816M* m) {
    s32 i;
    sa__EVENT__set_audio_data();
    sa_event_audio_list = m;
    for (i = 0; i < m->count; i++) { m->e[i].p = 0; m->e[i].flag = 0; }
    for (i = 0; i < m->count; i++) {
        W1816O* o = sa__EVENT__get_free_read_wk();
        o->a = 3; o->b = 1; o->d = -1; o->e = -1;
        o->name[0] = 0;
        strcat(o->name, m->e[i].name);
        m->e[i].p = o;
    }
}
}  // namespace n00232398

// 00232498 (was src/anon/batch_w46.cpp)
namespace n00232498 {
// ---- 00232498: build "voice/<dir>/event/<name>.vag" in a static buffer
extern char sa_event_audio_filename_buf[] asm("sa_event_audio_filename_buf");
extern char sa_event_voice_dir_fmt[] asm("sa_event_voice_dir_fmt");
extern char sa_event_vag_ext[] asm("sa_event_vag_ext");
u32 sa__EVENT__getVoiceLanguage(char*) asm("sa__EVENT__getVoiceLanguage");
void sprintf(char*, char*, u32) asm("sprintf");
void strcat(char*, char*) asm("strcat");
void strlen(char*) asm("strlen");
/*TARGET 00232498*/
// strlen
char* sa__EVENT__getAudioFileName(char* name) asm("sa__EVENT__getAudioFileName");
// strlen
char* sa__EVENT__getAudioFileName(char* name) {
    sa_event_audio_filename_buf[0] = 0;
    u32 v = sa__EVENT__getVoiceLanguage(name);
    sprintf(sa_event_audio_filename_buf, sa_event_voice_dir_fmt, v);
    strcat(sa_event_audio_filename_buf, name);
    strcat(sa_event_audio_filename_buf, sa_event_vag_ext);
    strlen(sa_event_audio_filename_buf);  // strlen
    return sa_event_audio_filename_buf;
}
}  // namespace n00232498

// 00232510 (was src/anon/batch_w54.cpp)
namespace n00232510 {
// 0x001ee5d8: definition moved into src/anon/unit_001ec098.cpp

struct Obj232 {
    u8 pad[20];
    u32 id;
    u8 pad2[24];
    char name[16];
};
Obj232* sa__EVENT__get_read_wk_by_name(void*, s32) asm("sa__EVENT__get_read_wk_by_name");
char* sa__EVENT__getAudioFileName(void*) asm("sa__EVENT__getAudioFileName");
char* strcpy(char*, const char*) asm("strcpy");
u32 func_00227870(char*, void*, void*) asm("func_00227870");
void read_wk_loaded_cb(void) asm("read_wk_loaded_cb");
void YS__FILE__ReadBack(char*, u32, void*, void*) asm("YS__FILE__ReadBack");
// Event audio read: fills a read buffer with the event's audio file name and its id.
/*TARGET 00232510*/
void sa__EVENT__audio_read_set(void* a0, void* a1) asm("sa__EVENT__audio_read_set");
void sa__EVENT__audio_read_set(void* a0, void* a1) {
    Obj232* s = sa__EVENT__get_read_wk_by_name(a0, 3);
    strcpy(s->name, sa__EVENT__getAudioFileName(a0));
    s->id = func_00227870(s->name, s, a1);
    YS__FILE__ReadBack(s->name, s->id, (void*)read_wk_loaded_cb, s);
}
}  // namespace n00232510

// 00232590 (was src/anon/batch_w36.cpp)
namespace n00232590 {
s32 sa__EVENT__isTT(void) asm("sa__EVENT__isTT");
u32 sa__EVENT__getProjectName(void) asm("sa__EVENT__getProjectName");
// get_data_1dbd8f8
s32 strncmp(u32, const char*, u32) asm("strncmp");
extern const char str_tt_event_618[] asm("str_tt_event_618");
extern u8 sa_event_tt_voice_play asm("sa_event_tt_voice_play");
/*TARGET 00232590*/
// 0x001e7878: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__set_audio_data(void) asm("sa__EVENT__set_audio_data");
// 0x001e7878: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__set_audio_data(void) {
    sa_event_tt_voice_play = 0;
    if (sa__EVENT__isTT()) {
        if (strncmp(sa__EVENT__getProjectName(), str_tt_event_618, 12) == 0) sa_event_tt_voice_play = 1;
    }
}
}  // namespace n00232590

// 002325f0 (was src/anon/batch_w78.cpp)
namespace n002325f0 {
extern u8 sa_event_tt_voice_play asm("sa_event_tt_voice_play");
extern char str_voice_tt_titlel_fmt[] asm("str_voice_tt_titlel_fmt");
extern char str_voice_tt_titler_fmt[] asm("str_voice_tt_titler_fmt");
u32 sa__EVENT__getVoiceLanguage(void) asm("sa__EVENT__getVoiceLanguage");
void sprintf(char*, const char*, ...) asm("sprintf");
s32 strncmp(const char*, const char*, s32) asm("strncmp");
void SOUND__voicePlay(u32, u32, s32, s32) asm("SOUND__voicePlay");
/*TARGET 002325f0*/
// Plays the title voice lines when the event name matches.
s32 sa__EVENT__isTTPacheVoicePlay(u8* o) asm("sa__EVENT__isTTPacheVoicePlay");
// Plays the title voice lines when the event name matches.
s32 sa__EVENT__isTTPacheVoicePlay(u8* o) {
    char buf[64];
    s32 r = 0;
    if (sa_event_tt_voice_play == 1) {
    sprintf(buf, str_voice_tt_titlel_fmt, sa__EVENT__getVoiceLanguage());
    if (!strncmp(((EvCmdVoice*)o)->name, buf, 24)) {
        r = 1;
        SOUND__voicePlay(((EvCmdVoice*)o)->voice_a, ((EvCmdVoice*)o)->voice_b, 16383, 0);
    }
    sprintf(buf, str_voice_tt_titler_fmt, sa__EVENT__getVoiceLanguage());
    if (!strncmp(((EvCmdVoice*)o)->name, buf, 24)) {
        r = 1;
        SOUND__voicePlay(((EvCmdVoice*)o)->voice_a, ((EvCmdVoice*)o)->voice_b, 16383, 127);
    }
    }
    return r;
}
}  // namespace n002325f0

// 002326d0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002326d0 {
u32 sa__EVENT__isTTPacheVoicePlay(...) asm("sa__EVENT__isTTPacheVoicePlay");
void SOUND__voicePlay(...) asm("SOUND__voicePlay");
// Event command: plays a voice line unless it is a skipped voice.
/*TARGET 002326d0*/
void event_voice_play(u32* a0) asm("_Z16event_voice_playPj");
void event_voice_play(u32* a0) {
    EvCmdVoice* evCmdVoice = (EvCmdVoice*)a0;
    if (sa__EVENT__isTTPacheVoicePlay((u32)a0) != 0) {
        return;
    }
    SOUND__voicePlay(evCmdVoice->voice_a, evCmdVoice->voice_b, 16383, 64);
}
}  // namespace n002326d0

// 00232718 (was src/anon/auto200_999.cpp)
namespace n00232718 {
extern s32 D_0035de2c asm("D_0035de2c");
/*TARGET 00232718*/
// 0x0027dc20: definition moved into src/anon/unit_0027d2e8.cpp

void decrement_global_clamped() asm("_Z24decrement_global_clampedv");
// 0x0027dc20: definition moved into src/anon/unit_0027d2e8.cpp

void decrement_global_clamped() {  // decrement_global_clamped
    s32 v = D_0035de2c;
    v -= 1;
    if (v < 0) {
        v = 0;
    }
    D_0035de2c = v;
}
}  // namespace n00232718

// 00232738 (was src/anon/batch_w3720.cpp)
namespace n00232738 {
s32 sa__EVENT__isJumpMode(s16) asm("sa__EVENT__isJumpMode");
s32 func_00225b50(s16) asm("func_00225b50");
s32 func_00225e48(void) asm("func_00225e48");
void event_read_wk_free(void*) asm("event_read_wk_free");
void event_voice_play(void*) asm("event_voice_play");
void decrement_global_clamped(void) asm("decrement_global_clamped");
s32 func_002baa20(s32) asm("func_002baa20");
void func_002baa48(s32) asm("func_002baa48");
typedef struct Obj_w { s32 a; s32 type; u8 pad[0xc]; s32 h; } Obj_w;
typedef struct Ent_w { Obj_w* obj; s16 time; s8 state; u8 pad[0x19]; } Ent_w;
typedef struct Hdr_w { s32 a; s16 n; s16 b; Ent_w e[1]; } Hdr_w;
extern Hdr_w* sa_event_audio_list asm("sa_event_audio_list");
extern s32 sa_event_frame asm("sa_event_frame");
extern s32 D_0035de2c asm("D_0035de2c");
// Per-frame audio control for an event (cutscene): plays the voice clips due at the
// current frame (skipping in jump mode), updates the streams and frees finished read
// buffers.
/*TARGET 00232738*/
void sa__EVENT__audio_ctrl(void) asm("sa__EVENT__audio_ctrl");
void sa__EVENT__audio_ctrl(void)
{
    Hdr_w* h = sa_event_audio_list;
    if (h == 0) return;
    s32 now = sa_event_frame;
    Ent_w* e = h->e;
    s16 n = h->n;
    for (s32 i = 0; i < n; i++, e++) {
        switch (e->state) {
        case 0:
            if (now >= e->time) {
                s32 three = 3;
                Obj_w* o = e->obj;
                if (o->type == three) {
                    e->state = 1;
                    if (func_00225e48() == 0 && func_00225b50(e->time) == 0 && sa__EVENT__isJumpMode(e->time) == 0) {
                        event_voice_play(o);
                        D_0035de2c++;
                    }
                }
            }
            break;
        case 1: {
            Obj_w* o = e->obj;
            if (func_00225e48() != 0) {
                if (func_002baa20(o->h) == 1) {
                    s8 state = 2;
                    func_002baa48(o->h);
                    decrement_global_clamped();
                    event_read_wk_free(o);
                    e->state = state;
                }
            } else {
                if (func_002baa20(o->h) == 0) {
                    s8 t2 = 2;
                    decrement_global_clamped();
                    event_read_wk_free(o);
                    e->state = t2;
                }
            }
            break;
        }
        case 2: break;
        }
    }
}
}  // namespace n00232738

// 002328c0 (was src/anon/batch_w80.cpp)
namespace n002328c0 {
// ---- unit 7 (good232.cpp)
struct U7_SeEnt { u8* obj; u8 pad[2]; s8 state; u8 pad2[25]; };
struct U7_SeTbl { u8 pad[4]; s16 n; u8 pad2[2]; U7_SeEnt e[1]; };
struct U7_SeObj { u8 pad[20]; u32 h; };
struct U7_SeReq { u8 pad[4]; s16 id; s16 fade; };
extern U7_SeTbl* sa_event_audio_list asm("sa_event_audio_list");
s32 sa__EVENT__checkStart(s32) asm("sa__EVENT__checkStart");
s32 func_002baa20(u32) asm("func_002baa20");
void ssl_voice_fade(u32, u32, s32) asm("ssl_voice_fade");
// Event command: fades out every playing voice over the given time.
/*TARGET 002328c0*/
void sa__EVENT__set_bin_voice_all_fadeout(U7_SeReq* r) asm("sa__EVENT__set_bin_voice_all_fadeout");
void sa__EVENT__set_bin_voice_all_fadeout(U7_SeReq* r) {
    U7_SeTbl* t;
    s32 sh, i;
    U7_SeEnt* e;
    if (sa__EVENT__checkStart(r->id)) return;
    sh = r->fade << 3;
    t = sa_event_audio_list;
    if (!t) return;
    e = t->e;
    s32 n = t->n;
    for (i = 0; i < n; i++, e++) {
        if (e->state == 1) {
            U7_SeObj* o = (U7_SeObj*)e->obj;
            if (func_002baa20(o->h) == 1) {
                ssl_voice_fade(o->h, 0, sh);
                e->state = 2;
            }
        }
    }
}
}  // namespace n002328c0

// 00232988 (was src/anon/batch_w86.cpp)
namespace n00232988 {
struct Obj { s32 type; u8 p4[16]; s32 f20; };
struct Ent { Obj* obj; s16 f4; s8 kind; u8 p7[25]; };
struct Tbl { u32 f0; s16 n; s16 f6; Ent e[1]; };
extern Tbl* sa_event_audio_list asm("sa_event_audio_list");
s32 func_002baa20(s32) asm("func_002baa20");
void func_002baa48(s32) asm("func_002baa48");
void decrement_global_clamped(void) asm("decrement_global_clamped");
// decrement_global_clamped
void event_read_wk_free(Obj*) asm("event_read_wk_free");
// Frees event audio: stops every playing type-3 audio stream and frees its read work.
/*TARGET 00232988*/
void sa__EVENT__audio_free(void) asm("sa__EVENT__audio_free");
void sa__EVENT__audio_free(void)
{
    Tbl* t = sa_event_audio_list;
    if (!t) return;
    Ent* e = t->e;
    s32 n = t->n;
    for (s32 i = 0; i < n; i++, e++) {
        if (e->kind != 2) continue;
        Obj* o = e->obj;
        if (o->type != 3) continue;
        if (func_002baa20(o->f20) == 1) {
            func_002baa48(o->f20);
            decrement_global_clamped();  // decrement_global_clamped
        }
        event_read_wk_free(o);
    }
}
}  // namespace n00232988

// 00232a48 (was src/anon/batch_w2045_nsa.cpp)
namespace n00232a48 {
void read_wk_loaded_cb(void*) asm("_Z17read_wk_loaded_cbPv");
void func_00102448(void*, s32) asm("func_00102448");
void YS__FILE__ReadBack(char*, s32, void (*)(void*), void*) asm("YS__FILE__ReadBack");
s32 func_001688b8(void) asm("func_001688b8");
s32 func_001688c8(char*) asm("func_001688c8");
s32 func_00227870(char*, void*, s32) asm("func_00227870");
void event_read_wk_free(void*) asm("event_read_wk_free");
void* sa__EVENT__get_free_read_wk(void) asm("sa__EVENT__get_free_read_wk");
void SOUND__setSeEventBank(s32, s32, s32, s32) asm("SOUND__setSeEventBank");
void sound_wait_transfer(void*) asm("sound_wait_transfer");
s32 sprintf(char*, const char*, ...) asm("sprintf");
void strlen(char*) asm("strlen");
extern s32 D_0035e35c asm("D_0035e35c");
extern char str_se_seb_fmt[] asm("str_se_seb_fmt");
extern char str_se_path_fmt[] asm("str_se_path_fmt");
extern char str_wave_wd_fmt[] asm("str_wave_wd_fmt");
struct W2045_Ent { s32 type; u8 pad[16]; s32 h; u8 pad2[24]; char name[32]; };
struct W2045_Arg { u8 pad[6]; s16 a; s16 b; };
/*TARGET 00232a48*/
// ---- 0x232a48 ----
void sa__EVENT__read_se_data(W2045_Arg* p, void* q) asm("sa__EVENT__read_se_data");
// ---- 0x232a48 ----
void sa__EVENT__read_se_data(W2045_Arg* p, void* q) {
    char buf[48];
    char buf2[48];
    s32 r2 = 0;
    W2045_Ent* e1 = 0;
    s32 r1 = 0;
    W2045_Ent* e2 = 0;
    D_0035e35c = p->a;
    if (p->a) {
        e1 = (W2045_Ent*)sa__EVENT__get_free_read_wk();
        e1->type = 4;
        sprintf(e1->name, str_se_seb_fmt, p->a);
        sprintf(buf, str_se_path_fmt, e1->name);
        strlen(buf);
        r1 = func_001688c8(buf);
        e1->h = func_00227870(buf, e1, 0);
        YS__FILE__ReadBack(buf, e1->h, read_wk_loaded_cb, e1);
        if (p->b) {
            e2 = (W2045_Ent*)sa__EVENT__get_free_read_wk();
            e1->type = 5;
            sprintf(e2->name, str_wave_wd_fmt, p->b);
            sprintf(buf2, str_se_path_fmt, e2->name);
            strlen(buf2);
            r2 = func_001688c8(buf2);
            e2->h = func_00227870(buf2, e2, 0);
            YS__FILE__ReadBack(buf2, e2->h, read_wk_loaded_cb, e2);
        }
        while (func_001688b8()) func_00102448(q, 0);
    }
    if (p->a) {
        if (p->b) SOUND__setSeEventBank(e1->h, r1, e2->h, r2);
        else SOUND__setSeEventBank(e1->h, r1, 0, 0);
        sound_wait_transfer(q);
    }
    if (p->a) {
        event_read_wk_free(e1);
        if (p->b) event_read_wk_free(e2);
    }
}
}  // namespace n00232a48

// 00232c88 (was src/anon/batch_w78.cpp)
namespace n00232c88 {
s32 sa__EVENT__checkStart(s16) asm("sa__EVENT__checkStart");
s32 func_00227ca8(void*) asm("func_00227ca8");
s32 sa__EVENT__isJumpMode(s16) asm("sa__EVENT__isJumpMode");
// flag_query_by_index
u32 func_002bc238(s32) asm("func_002bc238");
void SOUND__destroySe(u32, s32) asm("SOUND__destroySe");
extern s32 D_0035e35c asm("D_0035e35c");
extern u32 D_0035db60[] asm("D_0035db60");
struct W78Snd2 { s16 x0, x2, slot, kind; u8 name[4]; s16 id; };
// Event command that starts or stops a sound effect: starts the named effect (in the
// current world bank) or destroys the one in the slot, unless skipping.
/*TARGET 00232c88*/
void sa__EVENT__set_se_seq(W78Snd2* o) asm("sa__EVENT__set_se_seq");
void sa__EVENT__set_se_seq(W78Snd2* o) {
    if (sa__EVENT__checkStart(o->id)) return;
    if (o->kind == 0) {
        s32 v = func_00227ca8(o->name);
        s32 r = v - 1000;
        if (v <= 1000) r = D_0035e35c * 1000 + v;
        if (sa__EVENT__isJumpMode(o->id)) return;
        D_0035db60[o->slot] = func_002bc238(r);
    } else {
        if (sa__EVENT__isJumpMode(o->id)) return;
        u32 h = D_0035db60[o->slot];
        SOUND__destroySe(h, 240);
    }
}
}  // namespace n00232c88

// 00232d60 (was src/anon/tiny_auto80_queue.cpp)
namespace n00232d60 {
u32 sa__EVENT__checkStart(...) asm("sa__EVENT__checkStart");
void SOUND__silentBgSeOn(...) asm("SOUND__silentBgSeOn");
void SOUND__silentBgSeOff(...) asm("SOUND__silentBgSeOff");
// Event command: silences or restores the background sound effects.
/*TARGET 00232d60*/
void sa__EVENT__set_bin_seq_bgse(u8* evCmdBU) asm("_Z27sa__EVENT__set_bin_seq_bgsePh");
void sa__EVENT__set_bin_seq_bgse(u8* evCmdBU) {
    u8* s0 = evCmdBU;
    if (sa__EVENT__checkStart((u32)((EvCmdBU*)evCmdBU)->start_id) != 0) {
        return;
    }
    if (((EvCmdBU*)s0)->arg_6 == 0) {
        SOUND__silentBgSeOn();
    } else {
        SOUND__silentBgSeOff();
    }
}
}  // namespace n00232d60

// 00232db0 (was src/anon/batch_w48.cpp)
namespace n00232db0 {
struct E232 { s32 a; s32 b; s32 c; u8 pad[52]; };
union U232 { E232* p; s32 i; };
extern U232 sa_event_motion_ctrl_wk asm("sa_event_motion_ctrl_wk");
/*TARGET 00232db0*/
/* release the slot owned by id */
void sa__EVENT__clearMotionCtrlWk(s32 id) asm("sa__EVENT__clearMotionCtrlWk");
/* release the slot owned by id */
void sa__EVENT__clearMotionCtrlWk(s32 id) {
    for (s32 i = 0; i < 64; i++) {
        if (sa_event_motion_ctrl_wk.p[i].a != -1 && sa_event_motion_ctrl_wk.p[i].b == id) {
            sa_event_motion_ctrl_wk.p[i].a = -1;
            sa_event_motion_ctrl_wk.p[i].b = -1;
            sa_event_motion_ctrl_wk.p[i].c = 0;
            return;
        }
    }
}
}  // namespace n00232db0

// 00232e18 (was src/anon/tiny_auto80_queue.cpp)
namespace n00232e18 {
extern u8 sa_event_motion_ctrl_wk asm("sa_event_motion_ctrl_wk");
// Returns the event motion work slot (of 64) with id `a0`, or 0.
/*TARGET 00232e18*/
u32 event_motion_wk_find(u32 a0) asm("_Z20event_motion_wk_findj");
u32 event_motion_wk_find(u32 a0) {
    s32 i = 0;
    u8* result = *(u8**)((u8*)&sa_event_motion_ctrl_wk);
    while (true) {
        if (((EvMotionWk*)result)->kind != -1) {
            if (((EvMotionWk*)result)->id == a0) {
                return (u32)result;
            }
        }
        i += 1;
        if (i < 64) {
            result += 64;
            continue;
        }
        return 0;
    }
}
}  // namespace n00232e18

// 00232e60 (was src/anon/batch_w13.cpp)
namespace n00232e60 {
extern u32* sa_event_motion_ctrl_wk asm("sa_event_motion_ctrl_wk");
extern void (*yi_mcard_command_table[])(void) asm("yi_mcard_command_table");
// Cutscene: returns a free motion work entry, or 0.
/*TARGET 00232e60*/
u32* event_motion_wk_get_free(void) asm("event_motion_wk_get_free");
u32* event_motion_wk_get_free(void) {
    u32* p = sa_event_motion_ctrl_wk;
    s32 i;
    for (i = 0; i < 64; i++) {
        if (*p == (u32)-1) return p;
        p += 16;
    }
    return 0;
}
}  // namespace n00232e60

// 00232ea0 (was src/anon/batch_w220.cpp)
namespace n00232ea0 {
union U { u8 c; u16 h; s16 sh; u32 w; float f; };
// Cutscene: fills a motion work entry from the event key data (position, timing, frame
// range).
/*TARGET 00232ea0*/
void event_motion_wk_setup(U* a0, U* a1, U* a2, u32 a3) asm("event_motion_wk_setup");
void event_motion_wk_setup(U* a0, U* a1, U* a2, u32 a3) {
  a0[0].w = a2[0].w; a0[1].w = a2[1].w; a0[2].w = a2[2].w;
  a0[5].f = (float)a1[2].h * 2.0f;
  a0[6].h = ((U*)((u8*)a1+10))->h;
  ((U*)((u8*)a0+26))->h = ((U*)((u8*)a1+12))->h;
  float f0 = (float)(s32)(a1[2].h - ((U*)((u8*)a1+16))->sh) * 2.0f;
  a0[12].c = 1;
  a0[3].w = a3;
  a0[4].f = f0;
}
}  // namespace n00232ea0

