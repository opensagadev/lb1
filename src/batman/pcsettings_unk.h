// Settings kept in pcconfig.txt or the registry (Mac: PCSettingsManager),
// implemented in pcsettings_unk.cpp.

#ifndef LB1_BATMAN_PCSETTINGS_UNK_H
#define LB1_BATMAN_PCSETTINGS_UNK_H

#include "../nu2api/nucore/common.h"

struct nufpar_s;

struct PCSettingsManager {
    i32 file_version;                  // 0x0
    char path[0x400];                  // 0x4
    const char *p404;                  // 0x404
    u8 f408;                           // 0x408
    i32 screen_width;                  // 0x40c
    i32 screen_height;                 // 0x410
    i32 window_width;                  // 0x414
    i32 window_height;                 // 0x418
    i32 window_left;                   // 0x41c
    i32 window_top;                    // 0x420
    i32 screen_refresh_rate;           // 0x424
    u8 vertical_sync;                  // 0x428
    i32 fsaa;                          // 0x42c
    i32 widescreen;                    // 0x430
    i32 texture_quality;               // 0x434
    bool force_multithreaded_d3_d;     // 0x438
    bool ignore_vendor_presets;        // 0x439
    i32 f43c;                          // 0x43c
    i32 sfxvolume;                     // 0x440
    i32 music_volume;                  // 0x444
    i32 master_volume;                 // 0x448
    bool music_enabled;                // 0x44c
    i32 mouse_sensitivity;             // 0x450
    bool invert_y;                     // 0x454
    bool vibration;                    // 0x455
    bool f456;                         // 0x456
    bool bloom_enabled;                // 0x457
    bool f458;                         // 0x458
    u8 f459;                           // 0x459
    bool dof_enabled;                  // 0x45a
    i32 f45c;                          // 0x45c
    i32 desired_shadow_method;         // 0x460
    bool shadows_enabled;              // 0x464
    i32 f468;                          // 0x468
    i32 desired_dynamic_light_quality; // 0x46c
    u8 f470;                           // 0x470
    u8 f471;                           // 0x471
    bool speed_blur_enabled;           // 0x472
    u8 f473;                           // 0x473
    bool process_colour_enabled;       // 0x474
    u8 f475;                           // 0x475
    bool edge_aaenabled;               // 0x476
    u8 f477;                           // 0x477
    bool ssaoenabled;                  // 0x478
    u8 f479;                           // 0x479
    bool allow_vendor_extensions;      // 0x47a
    u8 use_hires;                      // 0x47b
    u8 use_hires_pending;              // 0x47c
    u8 f47d;                           // 0x47d
    u8 f47e;                           // 0x47e
    i32 force_shader_model;            // 0x480
    i32 timeout;                       // 0x484, from "/timeout:", at most 90
    bool open_automate;                // 0x488, OpenAutomate runs the game
    i32 benchmarking;                  // 0x48c, OpenAutomate's "Test1" is running
    u8 f490;                           // 0x490

    PCSettingsManager();
    u8 GetUseHires();
    u8 FUN_005240e0(i32 mode);
    void FUN_00524100();
    void FUN_00524310();
    void SetV(i32 v);
    void SetFlag(bool v);
    void Validate();
    void FUN_00524d60(const char *a, bool b, u8 c);
    void FUN_00524dd0();

    static void xReadFileVersion(nufpar_s *parser);
    static void xReadScreenWidth(nufpar_s *parser);
    static void xReadScreenHeight(nufpar_s *parser);
    static void xReadWindowWidth(nufpar_s *parser);
    static void xReadWindowHeight(nufpar_s *parser);
    static void xReadWindowLeft(nufpar_s *parser);
    static void xReadWindowTop(nufpar_s *parser);
    static void xReadScreenRefreshRate(nufpar_s *parser);
    static void xReadVerticalSync(nufpar_s *parser);
    static void xReadFSAA(nufpar_s *parser);
    static void xReadWidescreen(nufpar_s *parser);
    static void xReadTextureQuality(nufpar_s *parser);
    static void xReadForceMultithreadedD3D(nufpar_s *parser);
    static void xReadIgnoreVendorPresets(nufpar_s *parser);
    static void xReadSFXVolume(nufpar_s *parser);
    static void xReadMusicVolume(nufpar_s *parser);
    static void xReadMasterVolume(nufpar_s *parser);
    static void xReadMusicEnabled(nufpar_s *parser);
    static void xReadMouseSensitivity(nufpar_s *parser);
    static void xReadInvertY(nufpar_s *parser);
    static void xReadVibration(nufpar_s *parser);
    static void xReadBloomEnabled(nufpar_s *parser);
    static void xReadDofEnabled(nufpar_s *parser);
    static void xReadDesiredShadowMethod(nufpar_s *parser);
    static void xReadShadowsEnabled(nufpar_s *parser);
    static void xReadDesiredDynamicLightQuality(nufpar_s *parser);
    static void xReadSpeedBlurEnabled(nufpar_s *parser);
    static void xReadProcessColourEnabled(nufpar_s *parser);
    static void xReadEdgeAAEnabled(nufpar_s *parser);
    static void xReadSSAOEnabled(nufpar_s *parser);
    static void xReadAllowVendorExtensions(nufpar_s *parser);
    static void xReadUseHires(nufpar_s *parser);
    static void xReadUseHiresPending(nufpar_s *parser);
    static void xReadForceShaderModel(nufpar_s *parser);
};

extern PCSettingsManager g_PCSettings;

#endif
