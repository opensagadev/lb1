#pragma once

#include "../../nucore/common.h"

// d3dx9's shader compiler and the result types it hands back.
struct D3dxUnknown {
    virtual long __stdcall QueryInterface(const void *iid, void **object);
    virtual u32 __stdcall AddRef();
    virtual u32 __stdcall Release();
};

struct D3dxBuffer : public D3dxUnknown {
    virtual void *__stdcall GetBufferPointer();
};

struct ID3DXConstantTable;

extern "C" long __stdcall D3DXCompileShader(const char *source, u32 length, const void *defines, void *include, const char *function_name,
                                            const char *profile, u32 flags, D3dxBuffer **shader, D3dxBuffer **errors,
                                            ID3DXConstantTable **constants);
