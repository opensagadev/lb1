#pragma once
// A saved camera and its matrices.

#include "nucamera.h"

// The six clip-plane tables from 0x29e2c70, saved as one block
struct CameraClipPlanesBlock {
    f32 m[0x54];
};

// TCS layout, from saga-pc CAMERA_SAVED_STATE
struct CameraSavedState {           // size 0x410
    NUCAMERA camera;                // 0x000
    NUMTX view;                     // 0x080
    NUMTX projection;               // 0x0c0
    NUMTX screen;                   // 0x100
    NUMTX view_projection;          // 0x140
    NUMTX view_projection_scissor;  // 0x180
    NUMTX view_projection_viewport; // 0x1c0
    NUMTX viewport;                 // 0x200
    NUMTX view_projection_screen;   // 0x240
    NUMTX projection_screen;        // 0x280
    i32 effects;                    // 0x2c0
    f32 zx;                         // 0x2c4
    f32 zy;                         // 0x2c8
    f32 zxs;                        // 0x2cc
    f32 zys;                        // 0x2d0
    CameraClipPlanesBlock planes;   // 0x2d4
};
