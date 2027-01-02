#pragma once
// The numtx functions; see nuvec_api.h.

#include "numtx.h"
#include "nuvec_api.h"

#ifdef __cplusplus
extern "C" {
#endif
    void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
    void NuMtxSetIdentity(NUMTX *m);
    void NuMtxTranslate(NUMTX *m, NUVEC *v);
    void NuMtxRotateY(NUMTX *m, i32 a);
    void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
    void NuMtxRotateX(NUMTX *m, i32 a);
    void NuMtxRotateZ(NUMTX *m, i32 a);
    void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);
    void NuMtxInvRSS(NUMTX *inverse, NUMTX *matrix);
    void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
    void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
#ifdef __cplusplus
}
#endif

void NuVecInvMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear, f32 *zFar);
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count);
f32 NuVecMtxTransformH(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuMtxSetTranslation(NUMTX *m, NUVEC *v);
void NuMtxSetScale(NUMTX *m, NUVEC *s);
void NuMtxSetRotationX(NUMTX *m, i32 a);
void NuMtxSetRotationY(NUMTX *m, i32 a);
void NuMtxSetRotationZ(NUMTX *m, i32 a);
void NuMtxPreTranslate(NUMTX *m, NUVEC *t);
#ifdef __cplusplus
extern "C" {
#endif
    void NuMtxScale(NUMTX *m, NUVEC *s);
    void NuMtxPreRotateY(NUMTX *m, i32 a);
#ifdef __cplusplus
}
#endif
void NuMtxScaleU(NUMTX *m, f32 s);
void NuMtxPreScaleU(NUMTX *m, f32 s);
NUVEC NuMtxGetScale(NUMTX *m);
void NuMtxPreScale(NUMTX *m, NUVEC *s);
void NuMtxPreRotateX(NUMTX *m, i32 a);
void NuMtxPreRotateZ(NUMTX *m, i32 a);
void NuMtxTranspose(NUMTX *m, NUMTX *m0);
void NuMtxInv(NUMTX *m, NUMTX *m0);
void NuMtxInvR(NUMTX *m, NUMTX *m0);
void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
void NuMtxLookAtZ(NUMTX *m, NUVEC *pnt);
void NuMtxGetTranslation(NUMTX *m, NUVEC *t);
void NuMtxAlignY(NUMTX *m, NUVEC *v);
void NuMtxAlignZ(NUMTX *m, NUVEC *v);
void NuMtxLookAtD3D(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up);
void NuMtxSetOrthoBlend(NUMTX *mtx, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);
void NuMtxGetFrustumD3D(NUMTX *matrix, f32 *left, f32 *right, f32 *bottom, f32 *top, f32 *z_near_out, f32 *z_far_out);
