#pragma once
// Line and curve drawing (nuvp_unk.cpp). C linkage: terrain.c calls it.

#include "../nucore/common.h"

struct CurveV4; // 16 byte point, nuvp_unk.cpp

extern "C" void NuRndrCurve(struct CurveV4 *pts, i32 count, i32 sub, f32 width, f32 h, void *material, u32 colour, f32 maxd);

extern "C" void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, i32 colour);
