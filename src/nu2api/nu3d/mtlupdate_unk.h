#pragma once
// The fields of the material that NuMtlUpdatePS reads.

#include "../nucore/common.h"

struct MtlShaderFlags1f0 {
    u32 lo : 11;
    u32 tex_units : 3;
    u32 mid : 4;
    u32 is_2d : 1;
    u32 hi : 13;
};

struct MtlUpdateView {
    char pad00[0x3c];
    i32 f3c;     // 0x03c
    u32 flags40; // 0x040
    u32 flags44; // 0x044
    char pad48[0x74 - 0x48];
    i16 tex_id; // 0x074
    char pad76[0x15c - 0x76];
    u8 b15c; // 0x15c
    char pad15d[0x1f0 - 0x15d];
    MtlShaderFlags1f0 flags1f0; // 0x1f0
    i16 shader_id;              // 0x1f4
    i16 shader_variant_id;      // 0x1f6
    char pad1f8[0x270 - 0x1f8];
    u32 flags270; // 0x270
    char pad274[0x2bc - 0x274];
    i32 f2bc; // 0x2bc
};
