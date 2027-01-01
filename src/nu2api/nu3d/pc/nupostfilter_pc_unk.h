#pragma once

// The render targets of the PC post filters. The filter classes are in
// ../nupostfilter_gen_unk.h.

#include "../../nucore/common.h"
#include "../../numath/nuvec4.h"
#include "pc_types.h"

struct nueffecttex_s;

struct PC_SURFACE_OBJ;

struct PC_TEXLEVEL_DESC {
    u32 d0, d1, d2, d3, d4, d5;
    u32 width;
    u32 height;
};
struct PC_RESOURCE_OBJ;

struct PC_RESOURCE_VTBL {
    u8 pad0[0x44];
    i32(__stdcall *get_level_desc)(PC_RESOURCE_OBJ *self, u32 level, PC_TEXLEVEL_DESC *desc);
    i32(__stdcall *get_surface_level)(PC_RESOURCE_OBJ *self, u32 level, PC_SURFACE_OBJ **out);
};

struct PC_RESOURCE_OBJ {
    PC_RESOURCE_VTBL *methods;
};

struct PC_SURFACE_VTBL {
    void *query;
    void *addref;
    void(__stdcall *release)(void *self);
};

struct PC_SURFACE_OBJ {
    PC_SURFACE_VTBL *methods;
};

struct PC_EFFECT_TEXTURE {
    PC_RESOURCE_OBJ *resource;
    u16 width;
    u16 height;
    char pad[0x20];
    PC_SURFACE_OBJ *surface;
    char pad2c[4];
    i32 stamp;
};

// A render-target attachment (unknown class name) embedded in the PC filters.
struct PC_EFFECT_SURFACE { // size 0x1c
    PC_EFFECT_TEXTURE *texture;
    u8 owns_texture;
    u8 pad5[3];
    PC_SURFACE_OBJ *surface;
    u16 level;
    u8 padE[2];
    i32 face;
    u16 width;
    u16 height;
    i16 registry_index; // 0x18
    u8 pad1a[2];
    PC_EFFECT_SURFACE();
    ~PC_EFFECT_SURFACE();
    void Reset();
    void Set(PC_EFFECT_TEXTURE *tex, u32 lvl, char owns);
    void CopyFrom(PC_EFFECT_SURFACE *source);
    static void ReleaseResources();
    static void RestoreResources();
};
