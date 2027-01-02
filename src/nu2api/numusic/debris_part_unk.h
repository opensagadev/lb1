#pragma once
// A debris effect's particle animation (also read from C).

#include "../nucore/common.h"

typedef struct DEBRIS_PARTICLE_FRAME { // 0x28

    struct {
        f32 x, y, z;
    } position; // 0x00

    struct {
        f32 x, y, z;
    } texture_offset; // 0x0c

    struct {
        f32 x, y, z;
    } extent; // 0x18

    u32 colour; // 0x24
} DEBRIS_PARTICLE_FRAME;

typedef struct debris_part_header_s { // 0xa4c
    u8 fields_000[16];                // 0x000
    f32 gravity;                      // 0x010
    f32 last_render_time;             // 0x014
    u8 fields_018[16];                // 0x018
    f32 texture_u0;                   // 0x028
    f32 texture_v0;                   // 0x02c
    f32 texture_u1;                   // 0x030
    f32 texture_v1;                   // 0x034
    u8 fields_038[20];                // 0x038
    DEBRIS_PARTICLE_FRAME frames[64]; // 0x04c
} debris_part_header_s;
