#pragma once

#include "../nucore/common.h"

// TCS layout, from saga-pc gamelib/util/CRC16.h
class CRC16 {
  public:
    CRC16();
    static u32 hash(const unsigned char *, i32);
    static u32 hashInverse(const unsigned char *, i32);
};
