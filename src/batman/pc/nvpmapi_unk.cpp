// batman/pc/nvpmapi_unk.cpp: not the game's code but the loader of NVIDIA PerfKit, a profiler (nvpmapi.dll), that the game
// was linked with. It works like nvapi_unk.cpp. The game only calls NVPMShutdown and never NVPMInit, so that does
// nothing. File name made up.

#include "../../nu2api/nucore/common.h"
#include <windows.h>

struct NvpmFunction {
    i32(__cdecl *function)();
    u32 id;
};

extern "C" i32 NvpmNoImplementation();

// The id 0 that ends NVPMInit's loop is not in the table: it is in what the linker puts behind it.
extern "C" NvpmFunction g_nvpm[30] = {
    {NvpmNoImplementation, 0x38a4618f}, // NVPMInitialize
    {NvpmNoImplementation, 0x82054a9e}, // FUN_00532890
    {NvpmNoImplementation, 0x8e91d6f1}, // NVPMShutdown
    {NvpmNoImplementation, 0xd3b468f6}, // FUN_0053289c
    {NvpmNoImplementation, 0xa2933eea}, // FUN_005328a2
    {NvpmNoImplementation, 0xc6802424}, // FUN_005328a8
    {NvpmNoImplementation, 0x57fc239e}, // FUN_005328ae
    {NvpmNoImplementation, 0xa1f5ccf5}, // FUN_005328b4
    {NvpmNoImplementation, 0xa025dbf9}, // FUN_005328ba
    {NvpmNoImplementation, 0x4565c505}, // FUN_005328c0
    {NvpmNoImplementation, 0xf96dcc24}, // FUN_005328c6
    {NvpmNoImplementation, 0xcd4624b6}, // FUN_005328cc
    {NvpmNoImplementation, 0x7663db3f}, // FUN_005328d2
    {NvpmNoImplementation, 0x10747ef3}, // FUN_005328d8
    {NvpmNoImplementation, 0x5864e258}, // FUN_005328de
    {NvpmNoImplementation, 0x667d65ca}, // FUN_005328e4
    {NvpmNoImplementation, 0xcba836e1}, // FUN_005328ea
    {NvpmNoImplementation, 0xe961a9c7}, // FUN_005328f0
    {NvpmNoImplementation, 0x05d95ed0}, // FUN_005328f6
    {NvpmNoImplementation, 0x30aa87e5}, // FUN_005328fc
    {NvpmNoImplementation, 0x11bb4af8}, // FUN_00532902
    {NvpmNoImplementation, 0xc83474b9}, // FUN_00532908
    {NvpmNoImplementation, 0xbc8ff957}, // FUN_0053290e
    {NvpmNoImplementation, 0xdbff3ebe}, // FUN_00532914
    {NvpmNoImplementation, 0xf4f49871}, // FUN_0053291a
    {NvpmNoImplementation, 0x35e5552f}, // FUN_00532920
    {NvpmNoImplementation, 0x7f80c1ef}, // FUN_00532926
    {NvpmNoImplementation, 0x1e0d2a02}, // FUN_0053292c
    {NvpmNoImplementation, 0x2a960947}, // FUN_00532932
    {NvpmNoImplementation, 0x55cfa974}, // FUN_00532938
};

#pragma const_seg("CONST")
extern "C" const char g_nvpmDll[] = "nvpmapi.dll";
extern "C" const char g_nvpmQuery[] = "NVPMQueryInterface";
#pragma const_seg()

#pragma optimize("t", on) // for the size, this would be push and pop

extern "C" i32 NvpmNoImplementation() {
    return -3;
}

#pragma optimize("", on)

// Asm in NVIDIA's library too, as NvAPI_Initialize.
extern "C" __declspec(naked) i32 NVPMInit() {
    __asm {
    pushad
    push offset g_nvpmDll
    call dword ptr [LoadLibraryA]
    test eax, eax
    mov esi, eax
    mov eax, -2
    je done
    push offset g_nvpmQuery
    push esi
    call dword ptr [GetProcAddress]
    test eax, eax
    je failed
    mov ebp, eax
    push 0x38a4618f
    call ebp
    pop ebx
    test eax, eax
    je failed
    call eax
    test eax, eax
    js failed
    mov esi, offset g_nvpm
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
    popad
    mov eax, -1
    ret
done:
    popad
    mov eax, 0
    ret
    }
}

#define NVPM_FUNCTION(name, index)                                                                                                         \
    extern "C" i32 name() {                                                                                                                \
        return g_nvpm[index].function();                                                                                                   \
    }

NVPM_FUNCTION(NVPMInitialize, 0)
NVPM_FUNCTION(FUN_00532890, 1)
NVPM_FUNCTION(NVPMShutdown, 2)
NVPM_FUNCTION(FUN_0053289c, 3)
NVPM_FUNCTION(FUN_005328a2, 4)
NVPM_FUNCTION(FUN_005328a8, 5)
NVPM_FUNCTION(FUN_005328ae, 6)
NVPM_FUNCTION(FUN_005328b4, 7)
NVPM_FUNCTION(FUN_005328ba, 8)
NVPM_FUNCTION(FUN_005328c0, 9)
NVPM_FUNCTION(FUN_005328c6, 10)
NVPM_FUNCTION(FUN_005328cc, 11)
NVPM_FUNCTION(FUN_005328d2, 12)
NVPM_FUNCTION(FUN_005328d8, 13)
NVPM_FUNCTION(FUN_005328de, 14)
NVPM_FUNCTION(FUN_005328e4, 15)
NVPM_FUNCTION(FUN_005328ea, 16)
NVPM_FUNCTION(FUN_005328f0, 17)
NVPM_FUNCTION(FUN_005328f6, 18)
NVPM_FUNCTION(FUN_005328fc, 19)
NVPM_FUNCTION(FUN_00532902, 20)
NVPM_FUNCTION(FUN_00532908, 21)
NVPM_FUNCTION(FUN_0053290e, 22)
NVPM_FUNCTION(FUN_00532914, 23)
NVPM_FUNCTION(FUN_0053291a, 24)
NVPM_FUNCTION(FUN_00532920, 25)
NVPM_FUNCTION(FUN_00532926, 26)
NVPM_FUNCTION(FUN_0053292c, 27)
NVPM_FUNCTION(FUN_00532932, 28)
NVPM_FUNCTION(FUN_00532938, 29)
