#pragma once
// The compiled shader slots and their keys, shared by unk_00692f70.cpp and
// unk_00695180.cpp.

#include "../nucore/common.h"

class ShaderMtlDescFilter;
struct Obj00694630;

// The material description from layer_flags on, passed by value.
struct PC_SHADER_LAYER_WORD {
    u32 flags;     // 0x0
    u32 selectors; // 0x4
};

class ShaderObjectKey {
  public:
    u32 key; // 0x0

    ShaderObjectKey(u32 a, u32 b);
    ShaderObjectKey(ShaderMtlDescFilter *filter, bool flag);
    bool operator==(const ShaderObjectKey &other) const;
};

// The vector iterators construct and destroy these with 0x694b40/0x694b50.
class NuShaderObject { // size 0x5b0
  public:
    i32 marker;    // 0x000, < 0 = unused
    i32 ref_count; // 0x004
    u32 key;       // 0x008
    char padc[0x5a4 - 0xc];
    void *vertex_shader; // 0x5a4
    void *pixel_shader;  // 0x5a8
    u32 flags;           // 0x5ac
    NuShaderObject();
    ~NuShaderObject();
    void InitHLSL(const u32 *key, i32 index, const char *vertex_source, i32 vertex_length, const char *pixel_source, i32 pixel_length,
                  i32 version);
    i32 GetMarker();
    void IncRefCount();
    void DecRefCount();
    i32 GetRefCount();
    u32 *GetKey();
    void Bind();
};

struct Unk00692ef0Mgr {
    char pad0[4];
    NuShaderObject slots[1000]; // 0x000004
    int cur;                    // 0x163784
    NuShaderObject *bound;      // 0x163788
    Obj00694630 *Alloc(int *out_index);
    void DestroyShaders();
    void BindShader(NuShaderObject *slot);
    NuShaderObject *FindShader(const u32 *key);
    void DestroyShader(u32 index);
    NuShaderObject *GetShader(u32 index);
};
