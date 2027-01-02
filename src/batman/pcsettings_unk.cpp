// Settings kept in pcconfig.txt and the registry; file name unproven.

#include "pcsettings_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nu3d/pc/cd3dcore_pc_unk.h"
#include "../nu2api/nucore/nuapi_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "batman_types.h"
#include "nufpjmp_unk.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>

i32 Unk_00524b40(NUFPAR *parser);
i32 NuFParGetIntRDP(NUFPAR *parser);

NUFPCOMJMP g_pcConfigKeywords[] = {
    {"FileVersion", PCSettingsManager::xReadFileVersion},
    {"ScreenWidth", PCSettingsManager::xReadScreenWidth},
    {"ScreenHeight", PCSettingsManager::xReadScreenHeight},
    {"WindowWidth", PCSettingsManager::xReadWindowWidth},
    {"WindowHeight", PCSettingsManager::xReadWindowHeight},
    {"WindowLeft", PCSettingsManager::xReadWindowLeft},
    {"WindowTop", PCSettingsManager::xReadWindowTop},
    {"ScreenRefreshRate", PCSettingsManager::xReadScreenRefreshRate},
    {"VerticalSync", PCSettingsManager::xReadVerticalSync},
    {"FSAA", PCSettingsManager::xReadFSAA},
    {"Widescreen", PCSettingsManager::xReadWidescreen},
    {"TextureQuality", PCSettingsManager::xReadTextureQuality},
    {"ForceMultithreadedD3D", PCSettingsManager::xReadForceMultithreadedD3D},
    {"IgnoreVendorPresets", PCSettingsManager::xReadIgnoreVendorPresets},
    {"SFXVolume", PCSettingsManager::xReadSFXVolume},
    {"MusicVolume", PCSettingsManager::xReadMusicVolume},
    {"MasterVolume", PCSettingsManager::xReadMasterVolume},
    {"MusicEnabled", PCSettingsManager::xReadMusicEnabled},
    {"MouseSensitivity", PCSettingsManager::xReadMouseSensitivity},
    {"InvertY", PCSettingsManager::xReadInvertY},
    {"Vibration", PCSettingsManager::xReadVibration},
    {"BloomEnabled", PCSettingsManager::xReadBloomEnabled},
    {"DofEnabled", PCSettingsManager::xReadDofEnabled},
    {"DesiredShadowMethod", PCSettingsManager::xReadDesiredShadowMethod},
    {"ShadowsEnabled", PCSettingsManager::xReadShadowsEnabled},
    {"DesiredDynamicLightQuality", PCSettingsManager::xReadDesiredDynamicLightQuality},
    {"SpeedBlurEnabled", PCSettingsManager::xReadSpeedBlurEnabled},
    {"ProcessColourEnabled", PCSettingsManager::xReadProcessColourEnabled},
    {"EdgeAAEnabled", PCSettingsManager::xReadEdgeAAEnabled},
    {"SSAOEnabled", PCSettingsManager::xReadSSAOEnabled},
    {"AllowVendorExtensions", PCSettingsManager::xReadAllowVendorExtensions},
    {"UseHires", PCSettingsManager::xReadUseHires},
    {"UseHiresPending", PCSettingsManager::xReadUseHiresPending},
    {"ForceShaderModel", PCSettingsManager::xReadForceShaderModel},
    {"BloomMethod", (void (*)(NUFPAR *))Unk_00524b40},
    {"ShadowMethod", (void (*)(NUFPAR *))Unk_00524b40},
    {"SpeedBlurSupported", (void (*)(NUFPAR *))Unk_00524b40},
    {0, 0},
};
i32 g_unk0094ab90 = 2; // config file version
PCSettingsManager g_PCSettings;

// Unreferenced.
i32 g_unk0094b180[20] = {51, 50, 58, 60, 59, 0, 1, 0, 7, 9, 8, 0, 10, 11, 12, 13, 14, 0, 0, 0};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

u8 PCSettingsManager::GetUseHires() {
    return use_hires;
}

struct Unk_005240d0_s {
    u8 unk_00[0x608];
    i32 value; // 0x608
    i32 *Get();
};

i32 *Unk_005240d0_s::Get() {
    return &value;
}

u8 PCSettingsManager::FUN_005240e0(i32 mode) {
    u8 result = 1;
    if (mode == 2) {
        result = f470;
    }
    return result;
}

extern CD3DCoreGrab g_d3dCoreGrab;

void PCSettingsManager::FUN_00524100() {
    char buf[0x100];
    HKEY key;
    unsigned long size;
    i32 value;
    screen_width = (u32)((i32)g_d3dCoreGrab.desktop_mode.width) > 1024 ? 1024 : ((i32)g_d3dCoreGrab.desktop_mode.width);
    screen_height = (u32)((i32)g_d3dCoreGrab.desktop_mode.width) > 1024 ? 768 : ((i32)g_d3dCoreGrab.desktop_mode.height);
    window_width = 1024;
    window_height = 768;
    window_left = 0;
    window_top = 0;
    screen_refresh_rate = ((i32)g_d3dCoreGrab.desktop_mode.refresh_rate);
    vertical_sync = 0;
    fsaa = 0;
    widescreen = (*(CD3DCore *)&g_d3dCoreGrab.f0)
                     .DetermineNominalAspectRatio(((i32)g_d3dCoreGrab.desktop_mode.width), ((i32)g_d3dCoreGrab.desktop_mode.height));
    sfxvolume = 10;
    master_volume = 10;
    mouse_sensitivity = 10;
    texture_quality = 1;
    force_multithreaded_d3_d = 0;
    ignore_vendor_presets = 0;
    f43c = 1;
    music_volume = 8;
    music_enabled = 1;
    invert_y = 0;
    vibration = 0;
    bloom_enabled = 1;
    dof_enabled = 1;
    f45c = 2;
    desired_shadow_method = 2;
    shadows_enabled = 1;
    f468 = 2;
    desired_dynamic_light_quality = 2;
    speed_blur_enabled = 1;
    process_colour_enabled = 1;
    edge_aaenabled = 0;
    ssaoenabled = 0;
    allow_vendor_extensions = 1;
    use_hires = 1;
    use_hires_pending = 1;
    if (p404 != 0 && f47e != 0) {
        NuStrCpy(buf, "SOFTWARE\\");
        NuStrCat(buf, p404);
        if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 1, &key) == 0) {
            size = 4;
            if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value, &size) == 0) {
                use_hires = value == 1;
                use_hires_pending = value == 1;
            }
            RegCloseKey(key);
        }
    }
    force_shader_model = 0;
}

// Writes the settings back to the config file (and the Hires registry value).
void PCSettingsManager::FUN_00524310() {
    char buf[0x100];
    HKEY key;
    i32 value;
    FILE *fp;
    if (f408 != 0) {
        return;
    }
    fp = fopen(path, "w");
    if (fp == 0) {
        return;
    }
    fprintf(fp, "FileVersion                 %d\n", g_unk0094ab90);
    fprintf(fp, "ScreenWidth                 %d\n", screen_width);
    fprintf(fp, "ScreenHeight                %d\n", screen_height);
    fprintf(fp, "WindowWidth                 %d\n", window_width);
    fprintf(fp, "WindowHeight                %d\n", window_height);
    fprintf(fp, "WindowLeft                  %d\n", window_left);
    fprintf(fp, "WindowTop                   %d\n", window_top);
    fprintf(fp, "ScreenRefreshRate           %d\n", screen_refresh_rate);
    fprintf(fp, "VerticalSync                %d\n", vertical_sync);
    fprintf(fp, "FSAA                        %d\n", fsaa);
    fprintf(fp, "Widescreen                  %d\n", widescreen);
    fprintf(fp, "TextureQuality              %d\n", texture_quality);
    fprintf(fp, "ForceMultithreadedD3D       %d\n", force_multithreaded_d3_d);
    fprintf(fp, "IgnoreVendorPresets         %d\n", ignore_vendor_presets);
    fprintf(fp, "SFXVolume                   %d\n", sfxvolume);
    fprintf(fp, "MusicVolume                 %d\n", music_volume);
    fprintf(fp, "MasterVolume                %d\n", master_volume);
    fprintf(fp, "MusicEnabled                %d\n", music_enabled != 0);
    fprintf(fp, "MouseSensitivity            %d\n", mouse_sensitivity);
    fprintf(fp, "InvertY                     %d\n", invert_y);
    fprintf(fp, "Vibration                   %d\n", vibration);
    fprintf(fp, "BloomEnabled                %d\n", bloom_enabled != 0);
    fprintf(fp, "DofEnabled                  %d\n", dof_enabled != 0);
    fprintf(fp, "DesiredShadowMethod         %d\n", desired_shadow_method);
    fprintf(fp, "ShadowsEnabled              %d\n", shadows_enabled != 0);
    fprintf(fp, "DesiredDynamicLightQuality  %d\n", desired_dynamic_light_quality);
    fprintf(fp, "SpeedBlurEnabled            %d\n", speed_blur_enabled != 0);
    fprintf(fp, "ProcessColourEnabled        %d\n", process_colour_enabled != 0);
    fprintf(fp, "EdgeAAEnabled               %d\n", edge_aaenabled != 0);
    fprintf(fp, "SSAOEnabled                 %d\n", ssaoenabled != 0);
    fprintf(fp, "AllowVendorExtensions       %d\n", allow_vendor_extensions != 0);
    fprintf(fp, "UseHires                    %d\n", use_hires != 0);
    fprintf(fp, "UseHiresPending             %d\n", use_hires_pending != 0);
    fprintf(fp, "ForceShaderModel            %d\n", force_shader_model);
    if (p404 != 0 && f47e != 0) {
        NuStrCpy(buf, "SOFTWARE\\");
        NuStrCat(buf, p404);
        if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 2, &key) == 0) {
            value = use_hires_pending != 0;
            RegSetValueExA(key, "Hires", 0, 4, (const unsigned char *)&value, 4);
            RegCloseKey(key);
        }
    }
    fclose(fp);
}

void PCSettingsManager::SetV(i32 v) {
    widescreen = v;
    i32 t = g_PCSettings.widescreen;
    if (t == 3) {
        t = g_d3dCoreGrab.aspect_mode2;
    }
    nuapi.video_aspect = t;
}

void PCSettingsManager::SetFlag(bool v) {
    f456 = v;
    if (!v) {
        f458 = v;
    }
}

void PCSettingsManager::xReadFileVersion(NUFPAR *parser) {
    g_PCSettings.file_version = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadScreenWidth(NUFPAR *parser) {
    g_PCSettings.screen_width = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadScreenHeight(NUFPAR *parser) {
    g_PCSettings.screen_height = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWindowWidth(NUFPAR *parser) {
    g_PCSettings.window_width = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWindowHeight(NUFPAR *parser) {
    g_PCSettings.window_height = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWindowLeft(NUFPAR *parser) {
    g_PCSettings.window_left = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWindowTop(NUFPAR *parser) {
    g_PCSettings.window_top = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadScreenRefreshRate(NUFPAR *parser) {
    g_PCSettings.screen_refresh_rate = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadVerticalSync(NUFPAR *parser) {
    g_PCSettings.vertical_sync = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadFSAA(NUFPAR *parser) {
    g_PCSettings.fsaa = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWidescreen(NUFPAR *parser) {
    g_PCSettings.widescreen = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadTextureQuality(NUFPAR *parser) {
    g_PCSettings.texture_quality = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadForceMultithreadedD3D(NUFPAR *parser) {
    g_PCSettings.force_multithreaded_d3_d = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadIgnoreVendorPresets(NUFPAR *parser) {
    g_PCSettings.ignore_vendor_presets = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadSFXVolume(NUFPAR *parser) {
    g_PCSettings.sfxvolume = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadMusicVolume(NUFPAR *parser) {
    g_PCSettings.music_volume = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadMasterVolume(NUFPAR *parser) {
    g_PCSettings.master_volume = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadMusicEnabled(NUFPAR *parser) {
    g_PCSettings.music_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadMouseSensitivity(NUFPAR *parser) {
    g_PCSettings.mouse_sensitivity = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadInvertY(NUFPAR *parser) {
    g_PCSettings.invert_y = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadVibration(NUFPAR *parser) {
    g_PCSettings.vibration = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadBloomEnabled(NUFPAR *parser) {
    g_PCSettings.bloom_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadDofEnabled(NUFPAR *parser) {
    g_PCSettings.dof_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadDesiredShadowMethod(NUFPAR *parser) {
    g_PCSettings.desired_shadow_method = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadShadowsEnabled(NUFPAR *parser) {
    g_PCSettings.shadows_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadDesiredDynamicLightQuality(NUFPAR *parser) {
    g_PCSettings.desired_dynamic_light_quality = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadSpeedBlurEnabled(NUFPAR *parser) {
    g_PCSettings.speed_blur_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadProcessColourEnabled(NUFPAR *parser) {
    g_PCSettings.process_colour_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadEdgeAAEnabled(NUFPAR *parser) {
    g_PCSettings.edge_aaenabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadSSAOEnabled(NUFPAR *parser) {
    g_PCSettings.ssaoenabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadAllowVendorExtensions(NUFPAR *parser) {
    g_PCSettings.allow_vendor_extensions = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadUseHires(NUFPAR *parser) {
    g_PCSettings.use_hires = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadUseHiresPending(NUFPAR *parser) {
    g_PCSettings.use_hires_pending = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadForceShaderModel(NUFPAR *parser) {
    g_PCSettings.force_shader_model = NuFParGetIntRDP(parser);
}

i32 Unk_00524b40(NUFPAR *parser) {
    return NuFParGetIntRDP(parser);
}

void PCSettingsManager::Validate() {
    if (screen_width <= 0) {
        screen_width = ((i32)g_d3dCoreGrab.desktop_mode.width);
    }
    if (screen_height <= 0) {
        screen_height = ((i32)g_d3dCoreGrab.desktop_mode.height);
    }
    if (window_width <= 0) {
        window_width = screen_width;
    }
    if (window_height <= 0) {
        window_height = screen_height;
    }
    if (screen_refresh_rate < 0) {
        screen_refresh_rate = ((i32)g_d3dCoreGrab.desktop_mode.refresh_rate);
    }
    if (fsaa < 0 || fsaa >= 5) {
        fsaa = 0;
    }
    if (widescreen < 0 || widescreen > 3) {
        widescreen = 3;
    }
    if (texture_quality < 0 || texture_quality >= 2) {
        texture_quality = 1;
    }
    if (sfxvolume < 0 || sfxvolume > 10) {
        sfxvolume = 10;
    }
    if (music_volume < 0 || music_volume > 10) {
        music_volume = 10;
    }
    if (master_volume < 0 || master_volume > 10) {
        master_volume = 10;
    }
    if (f45c < 0 || f45c >= 3) {
        f45c = 2;
    }
    if (desired_shadow_method < 0 || desired_shadow_method >= 3) {
        desired_shadow_method = 2;
    }
    if (f468 < 0 || f468 >= 3) {
        f468 = 2;
    }
    if (desired_dynamic_light_quality < 0 || desired_dynamic_light_quality >= 3) {
        desired_dynamic_light_quality = 2;
    }
    if (force_shader_model < 0 || force_shader_model > 3) {
        force_shader_model = 0;
    }
}

void FUN_00524cc0(void) {
    g_PCSettings.FUN_00524310();
}

bool IsUnk0094b0bbSet(void) {
    return g_PCSettings.use_hires != 0;
}

void PcCreateUserFolder(char *path);

PCSettingsManager::PCSettingsManager() {
    file_version = -1;
    f43c = 1;
    f408 = 0;
    f475 = 0;
    f477 = 0;
    f479 = 0;
    open_automate = 0;
    benchmarking = 0;
    f490 = 0;
    f456 = 1;
    f458 = 1;
    f459 = 1;
    f470 = 1;
    f471 = 1;
    f473 = 1;
    f47d = 1;
    timeout = 90;
    FUN_00524100();
}

void PCSettingsManager::FUN_00524d60(const char *a, bool b, u8 c) {
    f408 = c;
    if (!c) {
        PcCreateUserFolder(path);
        strcat(path, "pcconfig.txt");
    }
    p404 = a;
    f47e = b;
    FUN_00524100();
}

extern "C" NUFPAR *NuFParCreate(char *filename);
extern "C" i32 NuFParPushCom(NUFPAR *parser, void *commands);
extern "C" i32 NuFParGetLine(NUFPAR *parser);
extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern "C" i32 NuFParInterpretWord(NUFPAR *parser);
extern "C" void NuFParDestroy(NUFPAR *parser);
extern "C" void NuFileGetAppDirectory(char *dest);

static __declspec(noinline) void FUN_00524fa0(f32 *out, f32 x, f32 y, f32 z, f32 w);

void PCSettingsManager::FUN_00524dd0() {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        FUN_00524fa0(0, 0, 0, 0, 0);
    }
    char buf[0x104];
    HKEY key;
    unsigned long size;
    u32 value;
    NUFPAR *fp;
    if (f408 != 0) {
        return;
    }
    fp = NuFParCreate(path);
    if (fp == 0) {
        NuFileGetAppDirectory(buf);
        strcat(buf, "pcconfig.txt");
        fp = NuFParCreate(buf);
        if (fp == 0) {
            FUN_00524100();
            FUN_00524310();
            return;
        }
    }
    NuFParPushCom(fp, g_pcConfigKeywords);
    NuFParGetLine(fp);
    while (*fp->line_buf != 0) {
        NuFParGetWord(fp);
        NuFParInterpretWord(fp);
        NuFParGetLine(fp);
    }
    NuFParDestroy(fp);
    if (use_hires_pending != use_hires) {
        use_hires = use_hires_pending;
    }
    if (p404 != 0 && f47e != 0) {
        NuStrCpy(buf, "SOFTWARE\\");
        NuStrCat(buf, p404);
        if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 1, &key) == 0) {
            size = 4;
            if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value, &size) == 0) {
                use_hires = value == 1;
                use_hires_pending = value == 1;
            }
            RegCloseKey(key);
        }
    }
    Validate();
}

static __declspec(noinline) void FUN_00524fa0(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

void Unk_00524fc0(void) {
}
