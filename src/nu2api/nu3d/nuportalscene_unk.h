#pragma once
// The portal part of a scene: rooms, frusta and spheres.

#include "../nucore/common.h"
#include "../numath/nuplane.h"
#include "../numath/nuvec.h"

struct NUPORTAL;
struct NuPortalVisRoom;
struct PortalBox;
struct PortalDisplayList;

// TCS layout, from saga-pc nu2api/nu3d/nuportal.h
typedef struct NUPORTALSPHERE { // size 0x10
    NUVEC center;               // 0x0
    f32 radius;                 // 0xc
} NUPORTALSPHERE;

typedef struct NUGSCNROOM_s { // size 0x18
    i16 *instance_indices;    // 0x00
    NUPLANE *planes;          // 0x04
    i16 *portal_indices;      // 0x08
    i16 instance_count;       // 0x0c
    u8 plane_count;           // 0x0e
    u8 portal_count;          // 0x0f
    u8 flags;                 // 0x10
    char pad11[3];
    u8 priority; // 0x14
    char pad15[3];
} NUGSCNROOM;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUPORTAL_FRUSTUM { // size 0xa0
    f32 transposed_planes[32];    // 0x00
    NUPLANE *planes;              // 0x80
    NUVEC minimum;                // 0x84
    NUVEC maximum;                // 0x90
    i16 plane_count;              // 0x9c
    i16 room_id;                  // 0x9e
} NUPORTAL_FRUSTUM;

typedef struct PortalScene {
    char pad0[0x6c];
    i32 max_portals;        // 0x6c
    NUPORTAL *portals;      // 0x70
    i32 num_rooms;          // 0x74
    NuPortalVisRoom *rooms; // 0x78
    char pad7c[0x9c - 0x7c];
    NUPORTAL_FRUSTUM *portal_frusta[16]; // 0x9c
    i32 num_portal_frusta;               // 0xdc
    i32 camera_room;                     // 0xe0
    i32 portal_depth;                    // 0xe4
    char pade8[0xf0 - 0xe8];
    i32 sphere_count;               // 0xf0
    i32 portal_instance_count;      // 0xf4
    NUPORTALSPHERE *portal_spheres; // 0xf8
    PortalBox *portal_boxes;        // 0xfc
    char pad100[0x110 - 0x100];
    PortalDisplayList *display_list; // 0x110
} PortalScene;
