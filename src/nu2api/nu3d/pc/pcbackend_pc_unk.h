#pragma once

#include "../../nucore/common.h"

struct IDirect3DVertexDeclaration9;
struct PC_DISPLAY_MODE;

// TCS name, from saga-pc nu2api/nuwin32/d3dCore.h. The offsets used here are
// those of CD3DCore in cd3dcore_pc_unk.h, so this is likely that object.
struct PC_DEVICE_BACKEND { // size 0x700
    u8 pad00[0x61c];
    PC_DISPLAY_MODE *display_modes; // 0x61c
    u8 pad620[0x62c - 0x620];
    u32 aspect_mode;   // 0x62c
    f32 custom_aspect; // 0x630
    u8 pad634[0x638 - 0x634];
    i32 multisample_index;  // 0x638
    u8 multisample_enabled; // 0x63c
    u8 pad63d[3];
    i32 multisample_quality[5]; // 0x640
    u8 pad654[0x6e4 - 0x654];
    IDirect3DVertexDeclaration9 *decl; // 0x6e4
    u8 pad6e8[0x700 - 0x6e8];

#ifdef SUPPORTSMULTISAMPLE_IN_D3DCORE
    bool SupportsMultisample(i32 type);
#else
    bool SupportsMultisample(i32 type) {
        return multisample_enabled && multisample_quality[type] != -1;
    }
#endif

    f32 GetActiveAspect();
    u32 GetAspectMode();
    u32 GetMultisampleType();
    i32 GetMultisampleQuality();
    u8 SupportsAnyMultisample();
    PC_DISPLAY_MODE *GetDisplayMode(i32 index);
    void Unk_006e44c0();
};
