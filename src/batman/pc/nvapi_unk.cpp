// batman/pc/nvapi_unk.cpp: not the game's code but the old nvapi.lib of NVIDIA that it was linked with. Nobody has
// that version: NVIDIA publishes a later one. File name made up.
//
// Each function of the library is a jump through a table, which NvAPI_Initialize fills: it asks nvapi.dll for the function
// of each id. Names of the functions: from NVIDIA's public nvapi_interface.h (MIT), where that has the id.

#include "../../nu2api/nucore/common.h"
#include <windows.h>

struct NvapiFunction {
    i32(__cdecl *function)();
    u32 id;
};

struct NvapiTable {
    i32 status;  // of NvAPI_Initialize
    i32 missing; // what a function returns that nvapi.dll does not have
    NvapiFunction functions[135];
};

extern "C" i32 NvapiNoImplementation();

extern "C" NvapiTable g_nvapi = {
    0,
    -4, // NVAPI_API_NOT_INITIALIZED
    {
        {NvapiNoImplementation, 0x6c2d048c}, // NvAPI_GetErrorMessage
        {NvapiNoImplementation, 0x01053fa5}, // NvAPI_GetInterfaceVersionString
        {NvapiNoImplementation, 0xf951a4d1}, // NvAPI_GetDisplayDriverVersion
        {NvapiNoImplementation, 0x9abdd40d}, // NvAPI_EnumNvidiaDisplayHandle
        {NvapiNoImplementation, 0x20de9260}, // NvAPI_EnumNvidiaUnAttachedDisplayHandle
        {NvapiNoImplementation, 0xe5ac921f}, // NvAPI_EnumPhysicalGPUs
        {NvapiNoImplementation, 0x48b3ea59}, // NvAPI_EnumLogicalGPUs
        {NvapiNoImplementation, 0x34ef9506}, // NvAPI_GetPhysicalGPUsFromDisplay
        {NvapiNoImplementation, 0x5018ed61}, // NvAPI_GetPhysicalGPUFromUnAttachedDisplay
        {NvapiNoImplementation, 0x63f9799e}, // NvAPI_CreateDisplayFromUnAttachedDisplay
        {NvapiNoImplementation, 0xee1370cf}, // NvAPI_GetLogicalGPUFromDisplay
        {NvapiNoImplementation, 0xadd604d1}, // NvAPI_GetLogicalGPUFromPhysicalGPU
        {NvapiNoImplementation, 0xaea3fa32}, // NvAPI_GetPhysicalGPUsFromLogicalGPU
        {NvapiNoImplementation, 0x35c29134}, // NvAPI_GetAssociatedNvidiaDisplayHandle
        {NvapiNoImplementation, 0x22a78b05}, // NvAPI_GetAssociatedNvidiaDisplayName
        {NvapiNoImplementation, 0x4888d790}, // NvAPI_GetUnAttachedAssociatedDisplayName
        {NvapiNoImplementation, 0x2863148d}, // NvAPI_EnableHWCursor
        {NvapiNoImplementation, 0xab163097}, // NvAPI_DisableHWCursor
        {NvapiNoImplementation, 0x67b5db55}, // NvAPI_GetVBlankCounter
        {NvapiNoImplementation, 0x3092ac32}, // NvAPI_SetRefreshRateOverride
        {NvapiNoImplementation, 0xd995937e}, // NvAPI_GetAssociatedDisplayOutputId
        {NvapiNoImplementation, 0xc64ff367}, // NvAPI_GetDisplayPortInfo
        {NvapiNoImplementation, 0xfa13e65a}, // NvAPI_SetDisplayPort
        {NvapiNoImplementation, 0x6ae16ec3}, // NvAPI_GetHDMISupportInfo
        {NvapiNoImplementation, 0x09734f1d}, // FUN_0053258a
        {NvapiNoImplementation, 0x69c6f365}, // FUN_00532590
        {NvapiNoImplementation, 0x4085de45}, // FUN_00532596
        {NvapiNoImplementation, 0x172409b4}, // FUN_0053259c
        {NvapiNoImplementation, 0x9fb063df}, // FUN_005325a2
        {NvapiNoImplementation, 0x3fc9a59c}, // FUN_005325a8
        {NvapiNoImplementation, 0x0f2dd3f2}, // NvAPI_D3D9_GetSurfaceHandle
        {NvapiNoImplementation, 0xc7985ed5}, // FUN_005325b4
        {NvapiNoImplementation, 0x80c9fd3b}, // FUN_005325ba
        {NvapiNoImplementation, 0x6d6fdad4}, // FUN_005325c0
        {NvapiNoImplementation, 0x754033f0}, // FUN_005325c6
        {NvapiNoImplementation, 0xcde4a28a}, // FUN_005325cc
        {NvapiNoImplementation, 0xdbc803ec}, // FUN_005325d2
        {NvapiNoImplementation, 0xd00b8317}, // FUN_005325d8
        {NvapiNoImplementation, 0x3d7a86bb}, // FUN_005325de
        {NvapiNoImplementation, 0x022cad61}, // FUN_005325e4
        {NvapiNoImplementation, 0xb380f218}, // FUN_005325ea
        {NvapiNoImplementation, 0xfc5a155b}, // FUN_005325f0
        {NvapiNoImplementation, 0x72b19155}, // FUN_005325f6
        {NvapiNoImplementation, 0xd5e13573}, // FUN_005325fc
        {NvapiNoImplementation, 0x13c7112e}, // FUN_00532602
        {NvapiNoImplementation, 0x0f7029c5}, // FUN_00532608
        {NvapiNoImplementation, 0x84c9d553}, // FUN_0053260e
        {NvapiNoImplementation, 0xb476bf61}, // FUN_00532614
        {NvapiNoImplementation, 0x89ffd9a3}, // FUN_0053261a
        {NvapiNoImplementation, 0x3111bed1}, // FUN_00532620
        {NvapiNoImplementation, 0x5cf7f862}, // FUN_00532626
        {NvapiNoImplementation, 0x3d596b93}, // FUN_0053262c
        {NvapiNoImplementation, 0x7c20c5be}, // FUN_00532632
        {NvapiNoImplementation, 0x905f5c27}, // FUN_00532638
        {NvapiNoImplementation, 0x6317345c}, // FUN_0053263e
        {NvapiNoImplementation, 0xc182027e}, // FUN_00532644
        {NvapiNoImplementation, 0xe8b4f9e3}, // FUN_0053264a
        {NvapiNoImplementation, 0xa4527bf8}, // FUN_00532650
        {NvapiNoImplementation, 0xbd4bc56f}, // FUN_00532656
        {NvapiNoImplementation, 0x694bff4d}, // FUN_0053265c
        {NvapiNoImplementation, 0xbfdc062c}, // FUN_00532662
        {NvapiNoImplementation, 0xa8f2daa6}, // FUN_00532668
        {NvapiNoImplementation, 0x9d2509ef}, // FUN_0053266e
        {NvapiNoImplementation, 0x63e2f56f}, // FUN_00532674
        {NvapiNoImplementation, 0x0be17923}, // NvAPI_GPU_GetShaderSubPipeCount
        {NvapiNoImplementation, 0x7d554f8e}, // NvAPI_GPU_GetAllOutputs
        {NvapiNoImplementation, 0x1730bfc9}, // NvAPI_GPU_GetConnectedOutputs
        {NvapiNoImplementation, 0x0680de09}, // NvAPI_GPU_GetConnectedSLIOutputs
        {NvapiNoImplementation, 0xcf8caf39}, // NvAPI_GPU_GetConnectedOutputsWithLidState
        {NvapiNoImplementation, 0x96043cc7}, // NvAPI_GPU_GetConnectedSLIOutputsWithLidState
        {NvapiNoImplementation, 0xe3e89b6f}, // NvAPI_GPU_GetActiveOutputs
        {NvapiNoImplementation, 0x37d32e69}, // NvAPI_GPU_GetEDID
        {NvapiNoImplementation, 0x40a505e4}, // NvAPI_GPU_GetOutputType
        {NvapiNoImplementation, 0x34c9c2d4}, // NvAPI_GPU_ValidateOutputCombination
        {NvapiNoImplementation, 0x4eca2c10}, // FUN_005326b6
        {NvapiNoImplementation, 0xceee8e9f}, // NvAPI_GPU_GetFullName
        {NvapiNoImplementation, 0x2ddfb66e}, // NvAPI_GPU_GetPCIIdentifiers
        {NvapiNoImplementation, 0xc33baeb1}, // NvAPI_GPU_GetGPUType
        {NvapiNoImplementation, 0x1bb18724}, // NvAPI_GPU_GetBusType
        {NvapiNoImplementation, 0x1be0b8e5}, // NvAPI_GPU_GetBusId
        {NvapiNoImplementation, 0x2a0a350f}, // NvAPI_GPU_GetBusSlotId
        {NvapiNoImplementation, 0xe4715417}, // NvAPI_GPU_GetIRQ
        {NvapiNoImplementation, 0xacc3da0a}, // NvAPI_GPU_GetVbiosRevision
        {NvapiNoImplementation, 0x2d43fb31}, // NvAPI_GPU_GetVbiosOEMRevision
        {NvapiNoImplementation, 0xa561fd7d}, // NvAPI_GPU_GetVbiosVersionString
        {NvapiNoImplementation, 0x6e042794}, // NvAPI_GPU_GetAGPAperture
        {NvapiNoImplementation, 0xc74925a0}, // NvAPI_GPU_GetCurrentAGPRate
        {NvapiNoImplementation, 0xd048c3b1}, // NvAPI_GPU_GetCurrentPCIEDownstreamWidth
        {NvapiNoImplementation, 0x46fbeb03}, // NvAPI_GPU_GetPhysicalFrameBufferSize
        {NvapiNoImplementation, 0x5a04b644}, // NvAPI_GPU_GetVirtualFrameBufferSize
        {NvapiNoImplementation, 0xe332fa47}, // NvAPI_GPU_GetQuadroStatus
        {NvapiNoImplementation, 0x1ea54a3b}, // FUN_0053271c
        {NvapiNoImplementation, 0x07bcf4ac}, // FUN_00532722
        {NvapiNoImplementation, 0xda141340}, // FUN_00532728
        {NvapiNoImplementation, 0x891fa0ae}, // FUN_0053272e
        {NvapiNoImplementation, 0x8f6ed0fb}, // FUN_00532734
        {NvapiNoImplementation, 0x0518a32c}, // FUN_0053273a
        {NvapiNoImplementation, 0x987947cd}, // FUN_00532740
        {NvapiNoImplementation, 0xd8c4fe63}, // FUN_00532746
        {NvapiNoImplementation, 0xe3640a56}, // NvAPI_GPU_GetThermalSettings
        {NvapiNoImplementation, 0x30c805d5}, // FUN_00532752
        {NvapiNoImplementation, 0x5757474a}, // FUN_00532758
        {NvapiNoImplementation, 0xca36a3ab}, // FUN_0053275e
        {NvapiNoImplementation, 0x6dfd1c8c}, // FUN_00532764
        {NvapiNoImplementation, 0xaed02700}, // FUN_0053276a
        {NvapiNoImplementation, 0x6bb1ee5d}, // FUN_00532770
        {NvapiNoImplementation, 0x57d9060f}, // FUN_00532776
        {NvapiNoImplementation, 0x5dfab48a}, // FUN_0053277c
        {NvapiNoImplementation, 0x15658be6}, // FUN_00532782
        {NvapiNoImplementation, 0x25201f3d}, // FUN_00532788
        {NvapiNoImplementation, 0xa81f8992}, // FUN_0053278e
        {NvapiNoImplementation, 0x8a50f126}, // FUN_00532794
        {NvapiNoImplementation, 0x2fde12c5}, // NvAPI_I2CRead
        {NvapiNoImplementation, 0xe812eb07}, // NvAPI_I2CWrite
        {NvapiNoImplementation, 0x283ac65a}, // FUN_005327a6
        {NvapiNoImplementation, 0x4d7b0709}, // FUN_005327ac
        {NvapiNoImplementation, 0x76bfa16b}, // FUN_005327b2
        {NvapiNoImplementation, 0x50016c78}, // FUN_005327b8
        {NvapiNoImplementation, 0x53dabbca}, // NvAPI_SYS_GetChipSetInfo
        {NvapiNoImplementation, 0x3805ef7a}, // NvAPI_OGL_ExpertModeSet
        {NvapiNoImplementation, 0x22ed9516}, // NvAPI_OGL_ExpertModeGet
        {NvapiNoImplementation, 0xb47a657e}, // NvAPI_OGL_ExpertModeDefaultsSet
        {NvapiNoImplementation, 0xae921f12}, // NvAPI_OGL_ExpertModeDefaultsGet
        {NvapiNoImplementation, 0x0957d7b6}, // NvAPI_SetView
        {NvapiNoImplementation, 0xd6b99d89}, // NvAPI_GetView
        {NvapiNoImplementation, 0x06b89e68}, // NvAPI_SetViewEx
        {NvapiNoImplementation, 0xdbbc0af4}, // NvAPI_GetViewEx
        {NvapiNoImplementation, 0x66fb7fc0}, // NvAPI_GetSupportedViews
        {NvapiNoImplementation, 0xb3bb0772}, // FUN_005327fa
        {NvapiNoImplementation, 0xfb22d656}, // FUN_00532800
        {NvapiNoImplementation, 0xe23b68c1}, // FUN_00532806
        {NvapiNoImplementation, 0x1c5659cd}, // FUN_0053280c
        {NvapiNoImplementation, 0x054fe75a}, // FUN_00532812
        {NvapiNoImplementation, 0xbb9ef1c3}, // FUN_00532818
        {0, 0},
    },
};

#pragma const_seg("CONST")
extern "C" const char g_nvapiDll[] = "nvapi.dll";
extern "C" const char g_nvapiQuery[] = "nvapi_QueryInterface";
#pragma const_seg()

extern "C" i32 NvapiNoImplementation() {
    return g_nvapi.missing;
}

// Asm in NVIDIA's library too: pushad and popad are around it, and the one argument of a call is popped into ebx.
extern "C" __declspec(naked) i32 NvAPI_Initialize() {
    __asm {
    pushad
    push offset g_nvapiDll
    call dword ptr [LoadLibraryA]
    test eax, eax
    mov esi, eax
    mov g_nvapi.status, -2
    je done
    push offset g_nvapiQuery
    push esi
    call dword ptr [GetProcAddress]
    test eax, eax
    je failed
    mov ebp, eax
    push 0x0150e828
    call ebp
    pop ebx
    test eax, eax
    je failed
    call eax
    test eax, eax
    js failed
    mov g_nvapi.status, 0
    mov g_nvapi.missing, -3
    mov esi, offset g_nvapi.functions
next:
    mov eax, [esi + 4]
    test eax, eax
    je done
    push eax
    call ebp
    pop ebx
    test eax, eax
    je skip
    mov [esi], eax
skip:
    add esi, 8
    jmp next
failed:
    mov g_nvapi.status, -1
done:
    popad
    mov eax, g_nvapi.status
    ret
    }
}

// A caller's arguments stay where they are, so the functions need none here.
#define NVAPI_FUNCTION(name, index)                                                                                                        \
    extern "C" i32 name() {                                                                                                                \
        return g_nvapi.functions[index].function();                                                                                        \
    }

NVAPI_FUNCTION(NvAPI_GetErrorMessage, 0)
NVAPI_FUNCTION(NvAPI_GetInterfaceVersionString, 1)
NVAPI_FUNCTION(NvAPI_GetDisplayDriverVersion, 2)
NVAPI_FUNCTION(NvAPI_EnumNvidiaDisplayHandle, 3)
NVAPI_FUNCTION(NvAPI_EnumNvidiaUnAttachedDisplayHandle, 4)
NVAPI_FUNCTION(NvAPI_EnumPhysicalGPUs, 5)
NVAPI_FUNCTION(NvAPI_EnumLogicalGPUs, 6)
NVAPI_FUNCTION(NvAPI_GetPhysicalGPUsFromDisplay, 7)
NVAPI_FUNCTION(NvAPI_GetPhysicalGPUFromUnAttachedDisplay, 8)
NVAPI_FUNCTION(NvAPI_CreateDisplayFromUnAttachedDisplay, 9)
NVAPI_FUNCTION(NvAPI_GetLogicalGPUFromDisplay, 10)
NVAPI_FUNCTION(NvAPI_GetLogicalGPUFromPhysicalGPU, 11)
NVAPI_FUNCTION(NvAPI_GetPhysicalGPUsFromLogicalGPU, 12)
NVAPI_FUNCTION(NvAPI_GetAssociatedNvidiaDisplayHandle, 13)
NVAPI_FUNCTION(NvAPI_GetAssociatedNvidiaDisplayName, 14)
NVAPI_FUNCTION(NvAPI_GetUnAttachedAssociatedDisplayName, 15)
NVAPI_FUNCTION(NvAPI_EnableHWCursor, 16)
NVAPI_FUNCTION(NvAPI_DisableHWCursor, 17)
NVAPI_FUNCTION(NvAPI_GetVBlankCounter, 18)
NVAPI_FUNCTION(NvAPI_SetRefreshRateOverride, 19)
NVAPI_FUNCTION(NvAPI_GetAssociatedDisplayOutputId, 20)
NVAPI_FUNCTION(NvAPI_GetDisplayPortInfo, 21)
NVAPI_FUNCTION(NvAPI_SetDisplayPort, 22)
NVAPI_FUNCTION(NvAPI_GetHDMISupportInfo, 23)
NVAPI_FUNCTION(FUN_0053258a, 24)
NVAPI_FUNCTION(FUN_00532590, 25)
NVAPI_FUNCTION(FUN_00532596, 26)
NVAPI_FUNCTION(FUN_0053259c, 27)
NVAPI_FUNCTION(FUN_005325a2, 28)
NVAPI_FUNCTION(FUN_005325a8, 29)
NVAPI_FUNCTION(NvAPI_D3D9_GetSurfaceHandle, 30)
NVAPI_FUNCTION(FUN_005325b4, 31)
NVAPI_FUNCTION(FUN_005325ba, 32)
NVAPI_FUNCTION(FUN_005325c0, 33)
NVAPI_FUNCTION(FUN_005325c6, 34)
NVAPI_FUNCTION(FUN_005325cc, 35)
NVAPI_FUNCTION(FUN_005325d2, 36)
NVAPI_FUNCTION(FUN_005325d8, 37)
NVAPI_FUNCTION(FUN_005325de, 38)
NVAPI_FUNCTION(FUN_005325e4, 39)
NVAPI_FUNCTION(FUN_005325ea, 40)
NVAPI_FUNCTION(FUN_005325f0, 41)
NVAPI_FUNCTION(FUN_005325f6, 42)
NVAPI_FUNCTION(FUN_005325fc, 43)
NVAPI_FUNCTION(FUN_00532602, 44)
NVAPI_FUNCTION(FUN_00532608, 45)
NVAPI_FUNCTION(FUN_0053260e, 46)
NVAPI_FUNCTION(FUN_00532614, 47)
NVAPI_FUNCTION(FUN_0053261a, 48)
NVAPI_FUNCTION(FUN_00532620, 49)
NVAPI_FUNCTION(FUN_00532626, 50)
NVAPI_FUNCTION(FUN_0053262c, 51)
NVAPI_FUNCTION(FUN_00532632, 52)
NVAPI_FUNCTION(FUN_00532638, 53)
NVAPI_FUNCTION(FUN_0053263e, 54)
NVAPI_FUNCTION(FUN_00532644, 55)
NVAPI_FUNCTION(FUN_0053264a, 56)
NVAPI_FUNCTION(FUN_00532650, 57)
NVAPI_FUNCTION(FUN_00532656, 58)
NVAPI_FUNCTION(FUN_0053265c, 59)
NVAPI_FUNCTION(FUN_00532662, 60)
NVAPI_FUNCTION(FUN_00532668, 61)
NVAPI_FUNCTION(FUN_0053266e, 62)
NVAPI_FUNCTION(FUN_00532674, 63)
NVAPI_FUNCTION(NvAPI_GPU_GetShaderSubPipeCount, 64)
NVAPI_FUNCTION(NvAPI_GPU_GetAllOutputs, 65)
NVAPI_FUNCTION(NvAPI_GPU_GetConnectedOutputs, 66)
NVAPI_FUNCTION(NvAPI_GPU_GetConnectedSLIOutputs, 67)
NVAPI_FUNCTION(NvAPI_GPU_GetConnectedOutputsWithLidState, 68)
NVAPI_FUNCTION(NvAPI_GPU_GetConnectedSLIOutputsWithLidState, 69)
NVAPI_FUNCTION(NvAPI_GPU_GetActiveOutputs, 70)
NVAPI_FUNCTION(NvAPI_GPU_GetEDID, 71)
NVAPI_FUNCTION(NvAPI_GPU_GetOutputType, 72)
NVAPI_FUNCTION(NvAPI_GPU_ValidateOutputCombination, 73)
NVAPI_FUNCTION(FUN_005326b6, 74)
NVAPI_FUNCTION(NvAPI_GPU_GetFullName, 75)
NVAPI_FUNCTION(NvAPI_GPU_GetPCIIdentifiers, 76)
NVAPI_FUNCTION(NvAPI_GPU_GetGPUType, 77)
NVAPI_FUNCTION(NvAPI_GPU_GetBusType, 78)
NVAPI_FUNCTION(NvAPI_GPU_GetBusId, 79)
NVAPI_FUNCTION(NvAPI_GPU_GetBusSlotId, 80)
NVAPI_FUNCTION(NvAPI_GPU_GetIRQ, 81)
NVAPI_FUNCTION(NvAPI_GPU_GetVbiosRevision, 82)
NVAPI_FUNCTION(NvAPI_GPU_GetVbiosOEMRevision, 83)
NVAPI_FUNCTION(NvAPI_GPU_GetVbiosVersionString, 84)
NVAPI_FUNCTION(NvAPI_GPU_GetAGPAperture, 85)
NVAPI_FUNCTION(NvAPI_GPU_GetCurrentAGPRate, 86)
NVAPI_FUNCTION(NvAPI_GPU_GetCurrentPCIEDownstreamWidth, 87)
NVAPI_FUNCTION(NvAPI_GPU_GetPhysicalFrameBufferSize, 88)
NVAPI_FUNCTION(NvAPI_GPU_GetVirtualFrameBufferSize, 89)
NVAPI_FUNCTION(NvAPI_GPU_GetQuadroStatus, 90)
NVAPI_FUNCTION(FUN_0053271c, 91)
NVAPI_FUNCTION(FUN_00532722, 92)
NVAPI_FUNCTION(FUN_00532728, 93)
NVAPI_FUNCTION(FUN_0053272e, 94)
NVAPI_FUNCTION(FUN_00532734, 95)
NVAPI_FUNCTION(FUN_0053273a, 96)
NVAPI_FUNCTION(FUN_00532740, 97)
NVAPI_FUNCTION(FUN_00532746, 98)
NVAPI_FUNCTION(NvAPI_GPU_GetThermalSettings, 99)
NVAPI_FUNCTION(FUN_00532752, 100)
NVAPI_FUNCTION(FUN_00532758, 101)
NVAPI_FUNCTION(FUN_0053275e, 102)
NVAPI_FUNCTION(FUN_00532764, 103)
NVAPI_FUNCTION(FUN_0053276a, 104)
NVAPI_FUNCTION(FUN_00532770, 105)
NVAPI_FUNCTION(FUN_00532776, 106)
NVAPI_FUNCTION(FUN_0053277c, 107)
NVAPI_FUNCTION(FUN_00532782, 108)
NVAPI_FUNCTION(FUN_00532788, 109)
NVAPI_FUNCTION(FUN_0053278e, 110)
NVAPI_FUNCTION(FUN_00532794, 111)
NVAPI_FUNCTION(NvAPI_I2CRead, 112)
NVAPI_FUNCTION(NvAPI_I2CWrite, 113)
NVAPI_FUNCTION(FUN_005327a6, 114)
NVAPI_FUNCTION(FUN_005327ac, 115)
NVAPI_FUNCTION(FUN_005327b2, 116)
NVAPI_FUNCTION(FUN_005327b8, 117)
NVAPI_FUNCTION(NvAPI_SYS_GetChipSetInfo, 118)
NVAPI_FUNCTION(NvAPI_OGL_ExpertModeSet, 119)
NVAPI_FUNCTION(NvAPI_OGL_ExpertModeGet, 120)
NVAPI_FUNCTION(NvAPI_OGL_ExpertModeDefaultsSet, 121)
NVAPI_FUNCTION(NvAPI_OGL_ExpertModeDefaultsGet, 122)
NVAPI_FUNCTION(NvAPI_SetView, 123)
NVAPI_FUNCTION(NvAPI_GetView, 124)
NVAPI_FUNCTION(NvAPI_SetViewEx, 125)
NVAPI_FUNCTION(NvAPI_GetViewEx, 126)
NVAPI_FUNCTION(NvAPI_GetSupportedViews, 127)
NVAPI_FUNCTION(FUN_005327fa, 128)
NVAPI_FUNCTION(FUN_00532800, 129)
NVAPI_FUNCTION(FUN_00532806, 130)
NVAPI_FUNCTION(FUN_0053280c, 131)
NVAPI_FUNCTION(FUN_00532812, 132)
NVAPI_FUNCTION(FUN_00532818, 133)
