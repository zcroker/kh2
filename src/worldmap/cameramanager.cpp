/*
 * System overview: world map camera manager.
 * What it does in the game: keeps the list of cameras used on the world map screen (where the
 * player picks a world for the Gummi Ship) and updates them each frame.
 * Main class: worldmap::CameraManager.
 * Key functions: ctor/initialize, append/remove/removeAll, update, get.
 * Globals: the manager object (static_init at the end of the file).
 * Connections: probably drives kn::Camera (naka/libkn/camera.cpp); the world map type is chosen
 * by Tz::CampMenu (src/anon/unit_002530c8.cpp).
 */
// worldmap::CameraManager (0x2c6120-0x2c6420). Linked unit.
#include "cameramanager.hpp"

extern u32 field_task_manager asm("field_task_manager");
void SINGLETON_TASK__start(void*, u32) asm("SINGLETON_TASK__start");
void worldmap__Camera__clear_flag0(worldmap::ManagedCamera*) asm("worldmap__Camera__clear_flag0");
void TASK__kill(TASK*) asm("TASK__kill");

namespace worldmap {

static void exec(TASK* t);
static CameraManager s_instance;

// World map camera manager constructor: sets up its task (priority 26000) and clears the camera list.
CameraManager::CameraManager() {
    m_flag = 1;
    m_priority = 26000;
    m_exec = exec;
    m_task = 0;
    clear();
}

void CameraManager::clear() {
    ManagedCamera** p = m_cam;
    s32 i = 2;

    do {
        *p = 0;
        i -= 1;
        p += 1;
    } while (i >= 0);
}

// Removes all three world map cameras.
void CameraManager::removeAll() {
    for (s32 i = 0; i < 3; i++) {
        remove(i);
    }
}

ManagedCamera* CameraManager::getCamera(s32 i) {
    return m_cam[i];
}

void* CameraManager::get() {
    return &s_instance;
}

// Puts a camera in slot i on the world map (deleting the old one) and starts the manager task.
void CameraManager::set(s32 i, ManagedCamera* cam) {
    u8* o = (u8*)this;
    remove(i);
    ((u32*)(o + 16))[i] = (u32)cam;
    SINGLETON_TASK__start(o, field_task_manager);
}

// Deletes the world map camera in the given slot, if any.
void CameraManager::remove(s32 i) {
    ManagedCamera** s = (ManagedCamera**)(i * 4 + (u32)this + 16);
    if (*s) {
        ((void (*)(ManagedCamera*))(*s)->vt[1])(*s);
        *s = 0;
    }
}

// Per-frame update of the world map camera stack: from the top slot down, updates each camera; the
// first one still running becomes the current camera, finished ones above it are removed and the
// ones below it get flag 0 cleared. Returns 1 if a camera is current, else 0.
s32 CameraManager::update() {
    s32 found = 0;
    s32 i;
    m_current = 0;
    for (i = 2; i >= 0; i--) {
        ManagedCamera* x = m_cam[i];
        if (!x) continue;
        if (!found) {
            if (x->vt[2](x)) {
                found = 1;
                m_current = m_cam[i];
            } else {
                remove(i);
            }
        } else {
            worldmap__Camera__clear_flag0(x);
        }
    }
    return found;
}

// World map camera task: kills itself when the camera update ends.
static void exec(TASK* t) {
    if (!s_instance.update()) {
        TASK__kill(t);
    }
}

}  // namespace worldmap
