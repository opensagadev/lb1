#pragma once

#include "../nucore/common.h"

struct LayerOwnerView;
struct LayerOtherView;

struct LayerCheck {
    LayerOwnerView *owner; // 0x00
    LayerOtherView *other; // 0x04
    i32 f8;                // 0x08
    char padc[4];
    u8 b10; // 0x10
    char pad11[0x1c - 0x11];
    i32 f1c; // 0x1c
    bool Check(i32 idx);
};
