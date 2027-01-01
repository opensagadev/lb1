#pragma once
// Engine file API (nucore/nufile_gen.cpp).

#include "common.h"

void NuFileClose(int file);
int NuFileOpen(char *path, int mode);
extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
