#pragma once

#include "pc_types.h"

struct IDirect3D9;
struct IDirect3DDevice9;
struct IDirect3DSurface9;
struct IDirect3DVertexDeclaration9;
struct tagRECT;
struct HWND__;
struct _RGNDATA;
typedef struct tagRECT RECT;
typedef struct HWND__ *HWND;
typedef struct _RGNDATA RGNDATA;
typedef struct _D3DVIEWPORT9 D3DVIEWPORT9;
typedef enum _D3DTEXTUREFILTERTYPE D3DTEXTUREFILTERTYPE;

struct RtView;
struct D3DSurfaceHolder;
struct GRAPHICS_RENDER_TEXTURE;

// The next three are g_d3dCoreGrab's class too, split by the methods of one
// address range each; their names are guesses.
struct CD3DCoreStretch2 { // size 0x700
    u8 pad0[8];
    IDirect3DDevice9 *dev; // 0x008
    u8 padc[0x638 - 0xc];
    i32 f638; // 0x638
    u8 pad63c[0x6e8 - 0x63c];
    IDirect3DSurface9 *src; // 0x6e8
    u8 pad6ec[0x6fc - 0x6ec];
    IDirect3DSurface9 *src2; // 0x6fc
    void FUN_0052d220(GRAPHICS_RENDER_TEXTURE *texture);
};

struct CD3DCoreStretch { // size 0x6ec
    u8 pad0[8];
    IDirect3DDevice9 *dev; // 0x008
    u8 padc[0x6e8 - 0xc];
    IDirect3DSurface9 *src; // 0x6e8
    void FUN_0052d300(GRAPHICS_RENDER_TEXTURE *texture);
};

struct CD3DCorePresent { // size 0x744
    i32 f0;              // 0x000
    u8 pad4[4];
    IDirect3DDevice9 *dev; // 0x008
    u8 padc[0x604 - 0xc];
    i32 f604; // 0x604
    u8 pad608[0x730 - 0x608];
    i32 f730; // 0x730
    i32 f734; // 0x734
    i32 f738; // 0x738
    i32 f73c; // 0x73c
    i32 f740; // 0x740
    void FUN_0052e150(const RECT *a, const RECT *b, HWND c, const RGNDATA *d);
};

// g_d3dCoreGrab's class with its methods; CD3DCoreGrab in pc_types.h is the
// same memory as the constructor writes it.
class CD3DCore {
  public:
    i32 FindNearestMode(unsigned int width, unsigned int height, unsigned int depth) const;
    void SetNextDisplayMode(unsigned int width, unsigned int height, unsigned int depth);
    i32 DetermineNominalAspectRatio(unsigned int width, unsigned int height) const;
    void PreInitialize();
    void FUN_0052c140();
    void FUN_0052c210();
    void FUN_0052abe0();
    void FUN_0052ad80();
    void FUN_0052af40();
    i32 FUN_0052af90();
    void SetDepthSurfaceFrom(D3DSurfaceHolder *holder);
    i32 FUN_0052b000();
    i32 FUN_0052b030();
    void FUN_0052b050(char flag);
    void FUN_0052b0c0(char flag);
    void FUN_0052b1a0();
    void FUN_0052b1e0();
    void DrawGrid();
    void FUN_0052b2d0(char flag);
    void FUN_0052b350(char flag);
    void FUN_0052b3d0(char flag);
    void FUN_0052b450(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth, char flag);
    void FUN_0052bae0(char a, char b, i32 mode);
    void SetViewport(const D3DVIEWPORT9 *vp);
    void ApplyAspectMode(i32 mode);
    void CopySurfaceTarget(char *target, D3DTEXTUREFILTERTYPE filter);
    i32 FUN_0052baa0();
    void FUN_0052b130(char *target, D3DTEXTUREFILTERTYPE filter);
    void FUN_0052ab70();
    void FUN_0052a850(i32 mode);
    void FUN_0052a870();
    void FUN_0052a980();
    void FUN_0052aa90();
    void FUN_0052ab00();
    i32 FUN_0052bac0();
    void FUN_0052d010();
    void FUN_0052d020();
    void FUN_0052b790();
    void FUN_0052b890();
    void FUN_0052d110(RtView *rt, i32 index);
    void FUN_0052bb70(i32 index, IDirect3DSurface9 *surface);
    i32 HaveVideoChangesPending();
    u32 FUN_0052bea0();
    bool FUN_0052d3d0();
    void FUN_0052dda0(char skip);
    void FUN_0052df20(u32 color);
    void FUN_0052e2b0();
    void FUN_0052e140();
    void BuildDeviceFromResolution(i32 reposition);

    i32 f0;                   // 0x000
    IDirect3D9 *d3d;          // 0x004
    IDirect3DDevice9 *device; // 0x008
    u8 padc[0x10 - 0xc];      // 0x00c
    u8 caps[0x130];           // 0x010, D3DCAPS9
    u32 back_width;           // 0x140
    u8 pad144[0x178 - 0x144]; // 0x144
// d3dCore.cpp reads the fields of the D3D structs held by value and asks for
// their DirectX types; typedefs for the two move a register in _NuMovieGrabFrame.
#ifdef CD3DCORE_D3D_TYPES
    D3DVIEWPORT9 viewport; // 0x178
#else
    D3DCOREVIEWPORT_s viewport; // 0x178
#endif
    u8 pad190[0x1ac - 0x190]; // 0x190
    u8 identifier[0x450];     // 0x1ac, D3DADAPTER_IDENTIFIER9
    u8 pad5fc[0x608 - 0x5fc]; // 0x5fc
#ifdef CD3DCORE_D3D_TYPES
    D3DDISPLAYMODE desktop_mode; // 0x608
    i32 mode_count;              // 0x618
    D3DDISPLAYMODE *modes;       // 0x61c
#else
    D3DCOREMODE_s desktop_mode; // 0x608
    i32 mode_count;             // 0x618
    D3DCOREMODE_s *modes;       // 0x61c
#endif
    i32 current_mode;                                     // 0x620
    i32 nominal_aspect;                                   // 0x624
    f32 aspect;                                           // 0x628
    i32 nominal_aspect2;                                  // 0x62c
    f32 aspect2;                                          // 0x630
    u8 pad634[0x65c - 0x634];                             // 0x634
    u8 flags65c;                                          // 0x65c
    u8 pad65d[0x664 - 0x65d];                             // 0x65d
    u8 requested_windowed;                                // 0x664
    u8 pad665[3];                                         // 0x665
    i32 next_mode;                                        // 0x668
    u8 next_vsync;                                        // 0x66c
    u8 pad66d[3];                                         // 0x66d
    i32 next_multisample;                                 // 0x670
    u8 pad674[0x68c - 0x674];                             // 0x674
    IDirect3DVertexDeclaration9 *position_uv_declaration; // 0x68c
    void *vb690;                                          // 0x690
    void *vb694;                                          // 0x694
    void *grid_vertex_buffer;                             // 0x698
    void *grid_index_buffer;                              // 0x69c
    void *vb6a0;                                          // 0x6a0
    void *ib6a4;                                          // 0x6a4
    void *vb6a8;                                          // 0x6a8
    void *ib6ac;                                          // 0x6ac
    void *vb6b0;                                          // 0x6b0
    void *ib6b4;                                          // 0x6b4
    u8 pad6b8[0x6c4 - 0x6b8];                             // 0x6b8
    u32 grid_vertex_count;                                // 0x6c4
    u32 grid_triangle_count;                              // 0x6c8
    u32 f6cc;                                             // 0x6cc
    u32 f6d0;                                             // 0x6d0
    u32 f6d4;                                             // 0x6d4
    u32 f6d8;                                             // 0x6d8
    u32 f6dc;                                             // 0x6dc
    u32 f6e0;                                             // 0x6e0
    IDirect3DVertexDeclaration9 *screen_uv_declaration;   // 0x6e4
    IDirect3DSurface9 *back_buffer;                       // 0x6e8
    u32 f6ec;                                             // 0x6ec
    u8 pad6f0[4];                                         // 0x6f0
    u32 f6f4;                                             // 0x6f4
    u8 pad6f8[4];                                         // 0x6f8
    u32 f6fc;                                             // 0x6fc
    u8 pad700[4];                                         // 0x700
    u32 f704;                                             // 0x704
    u8 pad708[0x720 - 0x708];                             // 0x708
    IDirect3DSurface9 *current_surface;                   // 0x720
    IDirect3DSurface9 *depth_surface_724;                 // 0x724
    u8 pad728[4];                                         // 0x728
    IDirect3DSurface9 *depth_surface_72c;                 // 0x72c
    u8 pad730[0x10];                                      // 0x730
    IDirect3DSurface9 *depth_surface_740;                 // 0x740
};
