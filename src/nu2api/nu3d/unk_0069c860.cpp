// nu2api/nu3d/unk_0069c860.cpp: TU of unknown name, found by its header-static
// copies.

#include "../numath/nuinline_unk.h"

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include <string.h>

#include <stddef.h>

#include "shader_uniform_unk.h"

extern ShaderUniformRecord ShaderUniformRecords[118];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shaderSemantics.cpp
ShaderUniformRecord *NuShaderUniformGetByString(const char *name) {
    i32 i;
    for (i = 0; i < 118; ++i) {
        if ((ShaderUniformRecords[i].fragment_name != NULL && strcmp(ShaderUniformRecords[i].fragment_name, name) == 0) ||
            (ShaderUniformRecords[i].vertex_name != NULL && strcmp(ShaderUniformRecords[i].vertex_name, name) == 0)) {
            return &ShaderUniformRecords[i];
        }
    }
    return NULL;
}
