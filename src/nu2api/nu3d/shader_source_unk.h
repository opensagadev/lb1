// The text that every material's shader is built from: HLSL with the shader
// builder's own #pragma nu2_... It is one text; the parts are only here because
// the compiler takes no string over 64 KB.
#ifndef SHADER_SOURCE_UNK_H
#define SHADER_SOURCE_UNK_H

struct shadersource_s {
    char part1[43651];
    char part2[55598];
    char part3[48485];
    char part4[51061 + 1];
};

#ifdef __cplusplus
extern "C"
#else
extern
#endif
    struct shadersource_s g_unk00969100;

#endif
