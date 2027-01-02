#pragma once

#include "../../nucore/common.h"

struct PC_EFFECT_TEXTURE;
struct PC_SURFACE_OBJ;

// A render-target attachment embedded in the PC filters. TCS name, from saga-pc
// nu2api/nuwin32/d3dCore.h.
struct PC_EFFECT_SURFACE {      // size 0x1c
    PC_EFFECT_TEXTURE *texture; // 0x00
    u8 owns_texture;            // 0x04
    // No padding arrays, so that locals carry no /GS cookie.
    PC_SURFACE_OBJ *surface; // 0x08
    u16 level;               // 0x0c
    i32 face;                // 0x10
    u16 width;               // 0x14
    u16 height;              // 0x16
    i16 registry_index;      // 0x18
    u16 GetWidth();
    u16 GetHeight();
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
    void Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns);
    void CopyFrom(PC_EFFECT_SURFACE *source);
    static void ReleaseResources();
    static void RestoreResources();
};
