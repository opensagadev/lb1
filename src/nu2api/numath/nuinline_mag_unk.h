#pragma once

// Two header statics of nuinline_fn_unk.h, apart because unk_004f6ca0.cpp has
// them in the middle of the file. NuFsqrt is declared in nufloat.h.

// 33 bytes, v in eax; name unproven.
static f32 NuVecMagSqrInline(f32 *v) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

// 46 bytes, v in eax; name unproven.
static f32 NuVecMagInline(f32 *v) {
    return NuFsqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}
