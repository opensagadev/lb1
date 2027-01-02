#pragma once
// A header static with one copy per including TU, behind that TU's NuCosApprox and
// before its NuVec4Copy: include this ahead of nuinline_unk.h.
// Real header name unproven. Not in nutrig_unk.h: declaring it there changes the
// code of files that don't use it.

#include "nuinline_scalar_unk.h"

struct numtx_s;
void NuMtxSetRotationXYVU0(numtx_s *m, i32 *a);

static void NuMtxSetRotationXY_unk(numtx_s *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    NuMtxSetRotationXYVU0(m, a);
}
