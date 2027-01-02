#pragma once

// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
struct nugspline_s {     // size 0xc
    short length;        // 0x00
    short pt_size;       // 0x02, signed: MoveSplinePosition movsx
    char *name;          // 0x04
    struct nuvec_s *pts; // 0x08, read as NUVEC[] (PointAlongSpline, SplineLength)
};
