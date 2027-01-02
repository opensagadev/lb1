#pragma once

#include "../../nu2api/nucore/common.h"

struct MouseDevice;
struct ShutCom;
struct PC_DI_MOUSE_STATE;

// The input devices' owner, nu_keyboard_owner.
struct NuKeyboardOwner {     // size 0x48
    f32 rescan_interval;     // 0x00
    i32 rescan_count;        // 0x04
    f32 rescan_timer;        // 0x08
    i32 device_count;        // 0x0c
    u8 device_present[0x10]; // 0x10
    MouseDevice *mouse;      // 0x20
    ShutCom *keyboard;       // 0x24
    i32 poll_status;         // 0x28
    i32 key_count;           // 0x2c
    ShutCom *factory;        // 0x30
    i32 mouse_axes;          // 0x34
    i32 mouse_buttons;       // 0x38
    i32 mouse_cooperative;   // 0x3c
    u8 mouse_enabled;        // 0x40
    u8 pad41[0x48 - 0x41];

    NuKeyboardOwner();
    // Inline in windows.cpp, the unit that defines the object.
    ~NuKeyboardOwner();

    void *GetFactory() {
        return factory;
    }

    i32 GetMouseCaps(i32 *axes, i32 *buttons);
    i32 SetMouseCooperative(i32 value);
    PC_DI_MOUSE_STATE *PollMouse();
    void Shutdown();
    i32 HasDevice();
    void FUN_0051eb00();
};
