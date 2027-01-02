#pragma once
// Prototypes after saga/src/nu2api/nucore/nustring.h.

#include "common.h"

char *NuStrIStr(char *str, char *sub);
#ifdef __cplusplus
extern "C" {
#endif
    i32 NuStrICmp(const char *a, const char *b);
    i32 NuStrLen(const char *str);
    i32 NuStrCpy(char *dst, const char *src);
    void NuStrCat(char *str, const char *ext);
    int NuStrNCpy(char *dst, const char *src, int n);
    i32 NuSPrintf(char *dest, const char *format, ...);
#ifdef __cplusplus
}
#endif
void NuUnicodeToAscii(char *dst, const unsigned short *src);
int NuAToI(const char *str);
f32 NuAToF(char *str);

char *NuStrChr(char *s, char c);
int NuStrCmp(const char *a, const char *b);
int NuStrFixExt(char *dst, char *src, char *ext, int dst_size);
int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size, char *platform_string);
void NuStrLwr(char *dst, const char *src);
void NuStrUpr(char *dst, const char *src);
