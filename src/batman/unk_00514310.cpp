// batman/unk_00514310.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

// Empty in the release build; the original has it before the header statics.
static void Unk_00514300(...) {
}

#include "../gameapi/anim_unk.h"
#include "../gameapi/apichar_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include <new>
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/menu_unk.h"
#include "../gameapi/menuinfo_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "credits_unk.h"
#include "dynamicmaterialmanager_unk.h"
#include "gamesave_unk.h"
#include "hirestexturemanager_unk.h"
#include "interactivedisplay_unk.h"
#include "interactivedisplaymanager_unk.h"
#include "leveldata_unk.h"
#include "levels_types_unk.h"
#include "nufpjmp_unk.h"
#include "shopmenu_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static __declspec(noinline) void NuMtxCopyInline(f32 *dst, f32 *src);
static void NuMtxSetTransInline(f32 *m, f32 *v);

static void NuMtxSetDiagonalInline(f32 *dst, f32 *src);

static void NuMtxMulAffineInline(f32 *dst, f32 *a, f32 *b);

extern f32 SeekValF(f32 current, f32 target, f32 rate);

struct Unk_00514830_s {
    u8 unk_00[0x230];
    i32 value; // 0x230
    void Set(i32 v);
};

void Unk_00514830_s::Set(i32 v) {
    value = v;
}

struct Unk_00514840_s {
    u8 unk_00[0x338];
    f32 value; // 0x338
    f32 Get();
};

f32 Unk_00514840_s::Get() {
    return value;
}

void SeekSixAt514850::Update(f32 dt) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        NuVecScaleInline(0, 0, 0);
        NuVecAddInline(0, 0, 0);
        NuVecSubInline(0, 0, 0);
    }
    f32 bestVal = 0.0f;
    i32 i;
    dt = dt * 100.0;
    best = 0;
    for (i = 0; i < 6; i++) {
        cur[i] = SeekValF(cur[i], tgt[i], dt);
        f32 d = NuFabs(cur[i] - tgt[i]);
        if (d < 0.001f) {
            tgt[i] = NuRandFloat();
        }
        if (cur[i] > bestVal) {
            best = i;
            bestVal = cur[i];
        }
    }
}

struct Unk_00514920_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

i32 Unk_00514920_s::Get() {
    return value;
}

i32 Unk_00514930(void) {
    return 6;
}

struct Unk_00514940_s {
    f32 Get(i32 idx);
};

f32 Unk_00514940_s::Get(i32 idx) {
    return ((f32 *)this)[idx];
}

struct Unk_005149b0_s {
    i32 *values; // 0x0
    i32 Get(i32 idx);
};

struct Unk_00514950_s {
    u8 pad0[8];
    f32 f8;
    u8 padc[0x1c - 0xc];
    f32 f1c;
    void Set(i32 on);
};

void Unk_00514950_s::Set(i32 on) {
    f1c = on ? 1.0f : 0.0f;
    f8 = on ? 0.0f : 1.0f;
}

i32 Unk_005149b0_s::Get(i32 idx) {
    return values[idx];
}

void SHOPMENU_s::SetIndex(i32 idx, i32 update_ratio) {
    i32 n, c;
    f32 r;
    if (idx >= 0) {
        n = count;
        selected = idx;
        if (n - 1 < idx) {
            c = n - 1;
        } else {
            c = idx;
        }
        selected = c;
        if (update_ratio != 0) {
            r = (f32)c / n;
            ratio = r;
            ratio_target = r;
        }
    }
}

i32 SHOPMENU_s::GetSelected() {
    return selected;
}

f32 SHOPMENU_s::GetRatio() {
    return ratio;
}

f32 SHOPMENU_s::GetFade() {
    return fade;
}

struct Unk00514a80 {
    char pad0[0x24];
    i32 mode;
    bool IsMode1Or3();
};

struct Unk_00514a50_s {
    u8 unk_00[0x1c];
    f32 value; // 0x1c
    f32 Get();
};

f32 Unk_00514a50_s::Get() {
    return value;
}

struct Unk_00514a60_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

i32 Unk_00514a60_s::Get() {
    return value;
}

struct Unk_00514a70_s {
    u8 unk_00[0x10];
    f32 *values; // 0x10
    f32 Get(i32 idx);
};

f32 Unk_00514a70_s::Get(i32 idx) {
    return values[idx];
}

bool Unk00514a80::IsMode1Or3() {
    return mode == 1 || mode == 3;
}

struct Unk00514b50 {
    char pad0[0x380];
    f32 v;
    u8 ScaledByte();
};

struct Unk_00514aa0_s {
    u8 unk_00[0x24];
    i32 value; // 0x24
    void Set(i32 v);
};

void Unk_00514aa0_s::Set(i32 v) {
    value = v;
}

struct Unk_00514ab0_s {
    u8 unk_00[8];
    f32 v8; // 0x08
    u8 unk_0c[0x1c - 0xc];
    f32 v1c; // 0x1c
    i32 Check();
};

i32 Unk_00514ab0_s::Check() {
    return v1c < 0.001f && v8 > (f64)0.999f;
}

struct Unk00514af0 {
    char pad0[8];
    f32 v;
    i32 IsAboveEpsilon();
};

i32 Unk00514af0::IsAboveEpsilon() {
    return v > 0.001f;
}

i32 GetUnk009cbce8();
i32 GetUnk009cbbd4();

struct Unk00514b10 {
    u8 pad0[0x38c];
    u8 unk_38c[0x4a4 - 0x38c];
    void *current; // 0x4a4
    i32 Get();
};

i32 Unk00514b10::Get() {
    if (current == unk_38c) {
        return GetUnk009cbce8();
    }
    return GetUnk009cbbd4();
}

i32 Unk_00514b30(void) {
    return GetUnk009cbce8();
}

bool FUN_004e5960();

bool Unk_00514b40(void) {
    return FUN_004e5960();
}

u8 Unk00514b50::ScaledByte() {
    f32 dummy = 0.0f;
    return (u8)(v * 128.0f);
}

class ShopComputer : public InteractiveDisplay {
  public:
    static i32 IsAnyMenuChanging();
    i32 IsMenuChanging();
    void RenderWhiteNoise() const;
    void InitializePerm(char *name, variptr_u *buf, variptr_u *end);
    void InitializeLevel(WORLDINFO_s *world);
    void ActivateLevel(WORLDINFO_s *world);
    void DumpLevel(WORLDINFO_s *world);
    static void parse_reversedirection(struct nufpar_s *fp);
    static void parse_levelpath(struct nufpar_s *fp);
    static void parse_bgimagefilename(struct nufpar_s *fp);
    static void parse_overlayimagefilename(struct nufpar_s *fp);
    static void parse_specialobjectname(struct nufpar_s *fp);
    static void parse_villainmode(struct nufpar_s *fp);
    void LoadSettings(char *name);
    i32 RenderInfoText(i32 a, char *s, i32 f);
    void FUN_00516e50(i32 score, f32 x, f32 y, f32 scale, f32 spacing, f32 alpha);
    void Update(f32 dt);
    void FUN_00515510();
    void FUN_00515570(char *s, f32 *pos, f32 scale, u8 sel);
    void Render();
    void FUN_00517250();
    void FUN_00517b60();
    void FUN_00517bc0();
    void FUN_00515830();
    void FUN_00516070();
    void FUN_00515da0();
    void FUN_00517c90(void *arg);
    void FUN_00517d00();
    void FUN_00517d50();

    i32 villain_mode;          // 0x340
    i32 i344;                  // 0x344
    SeekSixAt514850 icon_seek; // 0x348
    f32 f37c;                  // 0x37c
    f32 f380;                  // 0x380
    numtl_s *mtl384;           // 0x384
    nugscn_s *icons_scene;     // 0x388
    SHOPMENU_s menu_data[7];   // 0x38c
    SHOPMENU_s *menu;          // 0x4a4
    f32 f4a8;                  // 0x4a8
    f32 f4ac;                  // 0x4ac
    f32 f4b0;                  // 0x4b0
    f32 f4b4;                  // 0x4b4
    char message[0x10];        // 0x4b8
    i32 i4c8;                  // 0x4c8
    f32 f4cc;                  // 0x4cc
    u8 pad4d0[4];
    f32 f4d4;         // 0x4d4
    f32 white_noise;  // 0x4d8
    f32 f4dc[6];      // 0x4dc
    numtl_s *mtls[9]; // 0x4f4
    numtl_s *mtl518;  // 0x518
    numtl_s *mtl51c;  // 0x51c
};

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);

i32 Unk004e8d00(i32 menu, WORLDINFO_s *world); // entries in a shop menu
extern i32 g_unk009621a8;

extern char *g_shopIconNames[7];

extern char **TTab;
extern i16 g_unk009cc704;

extern "C" void NuMtlUpdate(numtl_s *mtl);
void NuGScnRemove(nugscn_s *scene);
extern "C" nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
extern i32 g_unk009ce698;

extern "C" i32 NuFParGetWord(NUFPAR *parser);
extern "C" NUFPAR *NuFParCreate(char *filename);
extern "C" i32 NuFParPushCom(NUFPAR *parser, void *commands);
extern "C" i32 NuFParGetLine(NUFPAR *parser);
extern "C" i32 NuFParInterpretWord(NUFPAR *parser);
extern "C" void NuFParDestroy(NUFPAR *parser);
extern ShopComputer *g_unk009ce618; // the shop computer being parsed

extern nufpcomjmp_s g_unk00944d00[]; // ShopComputer keyword table

void ShopComputer::InitializeLevel(WORLDINFO_s *world) {
    InteractiveDisplay::InitializeLevel(world);
    if (NuStrICmp((char *)world, level_name) == 0) {
        menu_data[0].Init(world, 6, 0);
        i32 plane = NuMtlSetCurrentRenderPlane(3);
        icons_scene =
            NuGScnRead(&world->buffer_ptr, world->buffer_end, "stuff\\interactivedisplay\\shopcomputer\\icons\\computer_icons.gsc");
        NuMtlSetCurrentRenderPlane(plane);
        if (icons_scene != NULL) {
            for (i32 i = 0; g_shopIconNames[i] != NULL; i++) {
                menu_data[0].icons[i] = InteractiveDisplay::GetFirstSpecialMaterial(icons_scene, g_shopIconNames[i]);
            }
        }
        f4d4 = 0.0f;
        i4c8 = 0;
        f4cc = 0.0f;
        menu = menu_data;
        for (i32 j = 0; j < 6; j++) {
            f4dc[j] = 1.0f;
        }
    }
}

void ShopComputer::ActivateLevel(WORLDINFO_s *world) {
    if (NuStrICmp((char *)world, level_name) == 0 && i4c8++ == 0) {
        menu_data[1].Init(world, Unk004e8d00(0, world), 0);
        menu_data[2].Init(world, Unk004e8d00(1, world), 0);
        menu_data[3].Init(world, Unk004e8d00(2, world), 0);
        menu_data[4].Init(world, 0, 0);
        menu_data[5].Init(world, Unk004e8d00(4, world), 0);
        menu_data[6].Init(world, Unk004e8d00(5, world), 0);
        for (i32 i = 0; i < 6; i++) {
            for (i32 j = 0; j < Unk004e8d00(i, world); j++) {
                char name[32];
                NuSPrintf(name, "%s_%i", g_shopIconNames[i], j);
                void *icon = InteractiveDisplay::GetFirstSpecialMaterial(icons_scene, name);
                if (icon == NULL) {
                    icon = menu_data[0].icons[i];
                }
                menu_data[i + 1].SetIcon(j, icon);
                menu_data[i + 1].ResetScroll();
            }
        }
        numtl_s *frame = (numtl_s *)GetFrameMaterial(world, g_unk009621a8);
        if (frame != NULL) {
            mtl51c->tex_id = frame->shader.tids[0];
            mtl518->tex_id = mtl51c->tex_id;
            *(nuvec_s *)&mtl51c->diffuse_r = *(nuvec_s *)&frame->diffuse_r;
            *(nuvec_s *)&mtl518->diffuse_r = *(nuvec_s *)&mtl51c->diffuse_r;
            mtl51c->opacity = frame->opacity;
            mtl518->opacity = mtl51c->opacity;
            NuMtlUpdate(mtl518);
            NuMtlUpdate(mtl51c);
        }
        f4d4 = 0.0f;
        i344 = 0;
        f4cc = 0.0f;
    }
}

void ShopComputer::DumpLevel(WORLDINFO_s *world) {
    InteractiveDisplay::DumpLevel(world);
    if (NuStrICmp((char *)world, level_name) == 0) {
        if (icons_scene != NULL) {
            NuGScnRemove(icons_scene);
            icons_scene = NULL;
        }
        if (mtl518 != NULL) {
            mtl518->tex_id = 0;
            NuMtlUpdate(mtl518);
        }
        if (mtl51c != NULL) {
            mtl51c->tex_id = 0;
            NuMtlUpdate(mtl51c);
        }
        for (i32 i = 0; i < 9; i++) {
            mtls[i]->tex_id = 0;
            NuMtlUpdate(mtls[i]);
        }
        i4c8 = 0;
    }
}

i32 ShopComputer::IsMenuChanging() {
    if (!IsInteractiveMode()) {
        return 0;
    } else if (menu == NULL) {
        return 0;
    } else if (menu->f1c < 0.001f && menu->fade > (f64)0.999f) {
        return 0;
    }
    return 1;
}

i32 ShopComputer::IsAnyMenuChanging() {
    i32 count = InteractiveDisplayManager::NumDisplaysOfClassRegistered("ShopComputer");
    for (i32 i = 0; i < count; i++) {
        ShopComputer *shop = (ShopComputer *)InteractiveDisplayManager::GetDisplayOfClass("ShopComputer", i);
        if (shop != NULL && shop->IsInteractiveMode()) {
            SHOPMENU_s *menu = shop->menu;
            if (menu != NULL && (!(menu->f1c < 0.001f) || !(menu->fade > (f64)0.999f))) {
                return 1;
            }
        }
    }
    return 0;
}

extern i32 *GetUnk009cbca8Ptr(void);
extern i32 *GetUnk009cbc48Ptr(void);

extern f32 g_unk00944df0[4];

static const f32 kMenuTextScale = 0.05f;

i32 ShopComputer::RenderInfoText(i32 a, char *s, i32 f) {
    f32 depth_f = menu ? menu->fade : 0.0f;
    f32 alpha_f = depth_f;
    depth_f = depth;
    VuVec off;
    char buf[0x80];
    off.x = VuVec_Z.x * depth_f;
    off.y = VuVec_Z.y * depth_f;
    off.z = depth_f * VuVec_Z.z;
    VuVec pos(*(VuVec *)g_unk00944df0 + off);
    i32 has_a = (a != 0 && NuStrLen((char *)a) != 0) ? 1 : 0;
    i32 has_b = (s != 0 && NuStrLen(s) != 0) ? 1 : 0;
    if (has_a != 0) {
        if (has_b != 0) {
            if (f != 0) {
                NuSPrintf(buf, "%s (%s)", (char *)a, s);
            } else {
                NuSPrintf(buf, "%s", (char *)a);
                RenderText(buf, &pos.x, kMenuTextScale, 0, 0x80, 0x80, 0x80, (i32)(alpha_f * 128.0), 0, 0);
                NuSPrintf(buf, "%s", s);
                pos.y = pos.y + (f64)0.05f;
                RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80, (i32)(alpha_f * 128.0), 0, 0);
                return 1;
            }
        } else {
            NuSPrintf(buf, "%s", (char *)a);
        }
        RenderText(buf, &pos.x, 0.05f, 0, 0x80, 0x80, 0x80, (i32)(alpha_f * 128.0), 0, 0);
        return 1;
    }
    return 0;
}

void ShopComputer::FUN_00515510() {
    i32 a = (i32)GetUnk009cbca8Ptr();
    char *s = (char *)GetUnk009cbc48Ptr();
    if (s && NuStrLen(s)) {
        RenderInfoText(a, s, 0);
        return;
    }
    RenderInfoText(a, 0, 1);
}

extern f32 g_unk00944e3c;
extern char *g_unk00935e6c[5];

void ShopComputer::FUN_00515570(char *s, f32 *pos, f32 scale, u8 sel) {
    VuVec p;
    VuVec off;
    if (s == 0) {
        return;
    }

    union {
        u32 w;
        u8 b;
    } col;

    col.b = (u8)(i32)(this->menu_data[4].fade * 128.0);
    char ch[2];
    ch[0] = 0;
    ch[1] = 0;
    i32 len = NuStrLen(s);
    u32 i = 0;
    f32 sc = (f32)(len - 1) * scale * g_unk00944e3c;
    sc = sc * 0.5;

    off.x = sc * VuVec_X.x;
    off.y = VuVec_X.y * sc;
    off.z = sc * VuVec_X.z;
    p.x = pos[0] - off.x;
    p.y = pos[1] - off.y;
    p.z = pos[2] - off.z;
    if (0 < len) {
        do {
            ch[0] = s[i];
            RenderText(ch, &p.x, scale * f4dc[i], 0, 0x80, 0x80, 0x80, col.w, 0, 0);
            if (i == sel) {
                f32 ls = scale * (f64)0.6f;
                f64 d = (f64)1.1f * ls;
                VuVec label = p;
                label.y = p.y - d;
                RenderText(g_unk00935e6c[0], &label.x, ls, 0, 0x80, 0x80, 0x80, col.w, 0, 0);
                label.y = (f64)1.2f * ls + d + label.y;
                RenderText(g_unk00935e6c[1], &label.x, ls, 0, 0x80, 0x80, 0x80, col.w, 0, 0);
            }
            i++;
            p.x = p.x + scale * g_unk00944e3c;
        } while ((i32)i < len);
    }
}

extern u8 g_unk00944e40[8];

extern i16 id_TWOFACE;

struct Unk00515da0Col {
    u32 r, g, b;
};

extern const Unk00515da0Col g_unk0085f688;

static __forceinline u8 Unk00515da0Byte(f32 f) {
    return (u8)(i32)(f * 128.0);
}

static const f32 kScreenCentre = 0.5f;
// Unreferenced.
extern const f32 g_unk0085f67c = 0.6f;
extern const f32 g_unk0085f6a0 = 0.6f;
extern const f32 g_unk0085f6a4 = 2.0f;
extern const f32 g_unk0085f6a8 = 0.5f;
extern const f32 g_unk0085f6ac = 3.5f;
f32 g_unk00944de0[4] = {1.0f, 1.0f, 0.0f, 1.0f}; // unreferenced
static const f32 kMessageScale = 0.075f;

static const f32 kPointerRadius = 0.02f;
static const f32 kIconsLeft = 0.275f;

void ShopComputer::FUN_00515830() {
    static VuVec lo(kIconsLeft, 0.2f, 0.0f, 0.0f);
    static VuVec hi(0.75f, 0.8f, 0.0f, 0.0f);
    VuVec d;
    f32 right = hi.x;
    d.x = right - lo.x;
    d.y = hi.y - lo.y;
    f32 step = (f32)(d.y / 6.0);
    for (i32 i = 0; i < 6; i++) {
        VuVec v40 = lo;
        v40.y += (f32)i * step;
        VuVec v30 = v40;
        v30.y = (f32)((f32)(v30.y + step) - (f64)0.01f);
        v30.x = this->icon_seek.cur[i] * d.x + v30.x;
        f32 z = depth;
        Unk005c47c0((IDVEC2_s *)&v40, (IDVEC2_s *)&v30,
                    InteractiveDisplay::MakeColour32(g_unk00944e40[7], g_unk00944e40[4], g_unk00944e40[5], (u8)(g_unk00944e40[6] * f380),
                                                     mtl384, 0),
                    mtl384, z, 0);
    }
    VuVec v50 = lo;
    v50.y = (f32)((f37c + 0.5) * step + lo.y);
    v50.x = (f32)(v50.x - (f64)0.03f);
    f32 al = g_unk00944e40[2];
    RenderSolidCircle((IDVEC2_s *)&v50, kPointerRadius, 0x10, mtl384,
                      InteractiveDisplay::MakeColour32(g_unk00944e40[3], g_unk00944e40[1], g_unk00944e40[0], (u8)(al * f380), mtl384, 0));
}

void ShopComputer::FUN_00515da0() {
    ShopComputer *base = this;
    numtl_s *icon = (numtl_s *)GetCharacterIconMaterial(WORLD, id_TWOFACE, 0);
    if (icon != 0) {
        i32 id = icon->shader.tids[0];
        if (id != base->mtls[0]->tex_id) {
            base->mtls[0]->tex_id = (i16)id;
            *(Unk00515da0Col *)&base->mtls[0]->diffuse_r = g_unk0085f688;
            base->mtls[0]->opacity = icon->opacity;
            NuMtlUpdate(base->mtls[0]);
        }
    }
    u8 bg = Unk00515da0Byte(0.0f);
    RenderBackground(bg, bg, bg, 0);
    static VuVec vs(kScreenCentre, 0.75f, depth, 1.0f);
    depth += 0.05f;
    RenderText(base->message, &vs.x, kMessageScale, 0, 0x80, 0x80, 0x80, 0x80, 0, 0);
    static VuVec vq(0.5f, 0.45f, 0.0f, 1.0f);
    i32 col = InteractiveDisplay::MakeColour32(0, 0xff, 0, 0x80, base->mtl518, 1);
    RenderSquare(vq, 0.5f, col, base->mtl518, depth);
    depth += 0.05f;
    col = InteractiveDisplay::MakeColour32(0xff, 0xff, 0xff, 0x80, base->mtls[0], 1);
    RenderSquare(vq, 0.5f, col, base->mtls[0], depth);
}

static __forceinline f32 Unk00516070Sin(f64 t) {
    t *= -32768.0;
    return NuCosApprox(-(i32)t);
}

static const f32 kNoiseHoldTime = 2.0f;
static const f32 kNoiseInTime = 0.6f;

void ShopComputer::FUN_00516070() {
    ShopComputer *base = this;
    f32 out;
    base->white_noise = 0.0f;
    if (villain_mode == 0) {
        return;
    }
    if (!(f4b4 < 3.5)) {
        if (IsInteractiveMode() != 0) {
            return;
        }
        if (!(f4b0 < kNoiseHoldTime)) {
            return;
        }
    }
    if (f4b4 < kNoiseInTime) {
        out = 1.0f - (Unk00516070Sin(f4b4 / 0.6f) + 1.0) * 0.5;
    } else if (f4b4 < 2.0f) {
        f64 q = (f4b4 - 0.6f) / 1.4f;
        f32 s = NuFabs(Unk00516070Sin(q));
        out = 1.0f - (1.0f - s);
        out = 0.5f + out * 0.5;
        if ((f32)q > 0.5f && g_unk009ce698 == 0) {
            g_unk009ce698 = 1;
            GameAudio_PlaySfx(0xc2, NuSpecialGetPos(&base->screen), 0, 0);
        }
    } else {
        if (IsInteractiveMode() != 0) {
            g_unk009ce698 = 0;
        }
        out = 1.0f - (1.0f - (Unk00516070Sin((f4b4 - 2.0) / 1.5) + 1.0) * 0.5);
    }
    if (IsInteractiveMode() == 0 && f4b0 < 2.0f) {
        if (g_unk009ce698 == 0) {
            g_unk009ce698 = 1;
            GameAudio_PlaySfx(0xc2, NuSpecialGetPos(&base->screen), 0, 0);
        }
        f32 s = NuFabs(Unk00516070Sin(f4b0 * 0.5));
        out = 1.0f - s;
        base->white_noise = out;
        base->f334 = out;
        return;
    }
    if (IsInteractiveMode() == 0) {
        g_unk009ce698 = 0;
    }
    base->white_noise = out;
    base->f334 = out;
}

struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern i32 g_unk009cbce8;
extern i32 g_unk009cbbd4;
extern i16 g_unk009cc700;
extern char **TTab;
i32 FUN_004e8b50();
bool FUN_004e5960(void);
extern const f32 g_unk0085caec;
i32 GetUnk009cbce8();
i32 GetUnk009cbbd4();
extern "C" void NuStrCat(char *dst, const char *src);

void ShopComputer::RenderWhiteNoise() const {
    if (white_noise > 0.001f) {
        InteractiveDisplay::RenderWhiteNoise(white_noise);
    }
}

void ShopComputer::parse_reversedirection(NUFPAR *fp) {
    g_unk009ce618->reverse_direction = 1;
}

void ShopComputer::parse_levelpath(NUFPAR *fp) {
    if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40) {
        NuStrCpy(g_unk009ce618->level_name, fp->word_buf);
    }
}

void ShopComputer::parse_bgimagefilename(NUFPAR *fp) {
    if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40) {
        NuStrCpy(g_unk009ce618->background_name, fp->word_buf);
    }
}

void ShopComputer::parse_overlayimagefilename(NUFPAR *fp) {
    if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40) {
        NuStrCpy(g_unk009ce618->overlay_name, fp->word_buf);
    }
}

void ShopComputer::parse_specialobjectname(NUFPAR *fp) {
    if (NuFParGetWord(fp) && NuStrLen(fp->word_buf) < 0x40 && g_unk009ce618->transition_name[0] == 0) {
        NuStrCpy(g_unk009ce618->transition_name, fp->word_buf);
    }
}

void ShopComputer::parse_villainmode(NUFPAR *fp) {
    g_unk009ce618->villain_mode = 1;
}

void ShopComputer::LoadSettings(char *name) {
    NUFPAR *fp = NuFParCreate(name);
    if (fp == NULL) {
        Unk_00514300(name);
        return;
    }
    g_unk009ce618 = this;
    NuFParPushCom(fp, g_unk00944d00);
    while (NuFParGetLine(fp)) {
        if (NuFParGetWord(fp)) {
            NuFParInterpretWord(fp);
        }
    }
    NuFParDestroy(fp);
    g_unk009ce618 = NULL;
}

static void __fastcall Unk_00516660(f32 *m) {
    NuMtxCopyInline(m, (&vumtx_identity.m00));
}

static const f32 kLongAgo = 100.0f;

void ShopComputer::InitializePerm(char *name, variptr_u *buf, variptr_u *end) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        Unk_00516660(0);
    }
    f37c = 0.0f;
    f380 = 0.0f;
    i344 = 0;
    f4b4 = 0.0f;
    villain_mode = 0;
    f4b0 = kLongAgo;
    memset(message, 0, sizeof(message));
    LoadSettings(name);
    InteractiveDisplay::InitializePerm(name, buf, end);
    mtl518 = (numtl_s *)DynamicMaterialManager::m_oSingleton.GetMaterial("characterFrameMaterial", level_name, 2);
    mtl51c = (numtl_s *)DynamicMaterialManager::m_oSingleton.GetMaterial("characterFrameMaterial", level_name, 4);
    for (i32 i = 0; i < 9; i++) {
        char mtl_name[32];
        NuSPrintf(mtl_name, "characterIconMaterial%i", i);
        mtls[i] = (numtl_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(mtl_name, level_name, 3);
    }
    mtl384 = (numtl_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(0, 0, 4);
    f4a8 = 0.5f;
    icons_scene = 0;
    menu = menu_data;
    i4c8 = 0;
}

static const f32 kIconsYInCode = 0.3f;
static const f32 kChosenIconScale = 1.2f;
static const f32 kIconPulseTime = 0.25f;
static const f32 kIconSpeed = 8.0f;
static const f32 kPointerSpeed = 5.0f;

void ShopComputer::Update(f32 dt) {
    ShopComputer *base = this;
    FUN_00516070();
    InteractiveDisplay::Update(dt);
    if (base->transition == 0.0f) {
        GameCam_Blend(GameCam, 1.5f, 0.0f, 0);
    }
    if (IsInteractiveMode() && i344 == 0) {
        i32 hov = GetUnk009cbce8();
        if (hov >= 0) {
            i32 cnt = menu_data[0].count;
            menu_data[0].selected = hov;
            menu_data[0].selected = cnt - 1 < hov ? cnt - 1 : hov;
            f32 r = (f32)menu_data[0].selected / cnt;
            menu_data[0].ratio = r;
            menu_data[0].ratio_target = r;
        }
    }
    icon_seek.Update(dt);
    i32 icon = icon_seek.best;
    f37c = SeekValF(f37c, (f32)icon, kPointerSpeed);
    f32 t = IsInteractiveMode() ? 0.0f : 1.0f;
    f380 = SeekValF(f380, t, 5.0f);
    SHOPMENU_s *m = menu;
    if (IsInteractiveMode()) {
        if (((i32(*)())FUN_004e5960)()) {
            i32 ix = GetUnk009cbce8();
            if (menu != &menu_data[1] + ix) {
                menu->state = 2;
                if (!(menu->fade > 0.001f)) {
                    menu = &menu_data[1] + GetUnk009cbce8();
                    menu->state = 1;
                }
            }
        } else {
            if (menu != menu_data) {
                menu->state = 2;
                if (!(menu->fade > 0.001f)) {
                    menu = menu_data;
                    menu->state = 1;
                }
            } else if (!(menu->fade > 0.001f)) {
                menu->state = 3;
                i32 v;
                if (menu == menu_data) {
                    v = GetUnk009cbce8();
                } else {
                    v = GetUnk009cbbd4();
                }
                menu->SetIndex(v, 1);
            }
        }
        m = menu;
        if (!(m->fade > 0.001f)) {
            if (m->state != 1 && m->state != 3) {
                m->state = 1;
            }
        }
    } else {
        menu->state = 4;
    }
    m = menu;
    i32 sel = (m == menu_data) ? g_unk009cbce8 : g_unk009cbbd4;
    if (sel >= 0) {
        m->selected = sel;
        m->selected = m->count - 1 < sel ? m->count - 1 : sel;
    }
    menu->Update(dt);
    f32 a = ((i32(*)())FUN_004e5960)() ? kIconsYInCode : 0.5f;
    f64 rate = kIconSpeed;
    f4a8 = SeekValF(f4a8, a, rate);
    f32 w = (f32)((0.5 - f4a8) / (f64)(1.0f - 0.8f));
    f32 s = NuFabs(NuCosApprox(-(i32)(w * -32768.0)));
    base->f4ac = (f32)((2.0 - (1.0f - s)) * (f64)0.8f);
    if (villain_mode != 0) {
        base->f234 = 1.0f;
        if (IsInteractiveMode()) {
            f4b0 = 0.0f;
        } else {
            f4b0 = f4b0 + dt;
        }
        if (IsInteractiveMode() && villain_mode != 0) {
            if (f4b4 == 0.0f) {
                GameAudio_PlaySfx(0xc2, NuSpecialGetPos(&base->screen), 0, 0);
            }
            f4b4 = f4b4 + dt;
        } else {
            f4b4 = 0.0f;
        }
        char *str = base->message;
        NuStrCpy(str, TTab[g_unk009cc700]);
        i32 n = (i32)(f4b4 + f4b4) % 4;
        for (i32 i = 0; i < n; i++) {
            NuStrCat(str, ".");
        }
    }
    if (((i32(*)())FUN_004e5960)() && InteractiveDisplayManager::m_oSingleton.i54 != 0) {
        f4cc = 0.0f;
        f4d4 = kIconPulseTime;
    } else {
        f32 v = f4cc + dt;
        f4cc = v;
        f4cc = f4d4 > v ? v : f4d4;
    }
    i32 chosen = FUN_004e8b50();
    for (i32 i = 0; i < 6; i++) {
        f32 tgt = (i == chosen) ? kChosenIconScale : 0.8f;
        f4dc[i] = SeekValF(f4dc[i], tgt, rate);
    }
    i344 = IsInteractiveMode() != 0;
}

extern i16 g_unk009cc720;
i32 FUN_0073c960(f32 v);
void Text_MakeScore(u32 score, char *text);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *m);

void ShopComputer::FUN_00516e50(i32 score, f32 x, f32 y, f32 scale, f32 spacing, f32 alpha) {
    char buf[16];
    VuVec pos;
    pos.x = x;
    pos.y = y;
    pos.z = depth;
    pos.w = 1.0f;
    f32 mod = 1.0f;
    i32 neg = score == -1;
    if (y > 0.5f && f4d4 != 0.0f) {
        mod = 1.0f - NuFabs(NuCosApprox(-(i32)((f4cc * 0.5 / f4d4 + 0.5) * -32768.0)));
        mod *= 0.5f;
        mod += 1.0f;
        scale = mod * scale;
    }
    if (neg) {
        NuStrCpy(buf, TTab[g_unk009cc720]);
    } else {
        Text_MakeScore(score, buf);
    }
    RenderText(buf, &pos.x, scale, 0, 0x80, neg ? 0 : 0x80, 0, (u8)(alpha * 128.0), 0, 0);
    if (!neg) {
        f32 k = (f32)NuStrLen(buf);
        f32 len = k + (1.0f - k / 9.0) * 2.0f;
        k = len * mod;
        f32 ends[2][4];
        f32 *pp = &pos.x;
        pp[0] = pp[0] - k * spacing;
        TransformDisplayToWorld(ends[0], pp);
        pp[0] = spacing * 2.0f * k + pp[0];
        TransformDisplayToWorld(ends[1], pp);
        __declspec(align(16)) numtx_s m1, m2, m3;
        NuMtxCopyInline(&m1.m00, &this->m120.m[0]);
        Unk_00516660(&m2.m00);
        VuVec v(1.0f, 1.0f, 1.0f, 1.0f);
        v.x *= mod * (f64)0.3f * alpha;
        v.y *= mod * (f64)0.3f * alpha;
        v.z *= mod * (f64)0.3f * alpha;
        NuMtxSetDiagonalInline(&m2.m00, &v.x);
        NuMtxMulAffineInline(&m3.m00, &m2.m00, &m1.m00);
        NuMtxCopyInline(&m1.m00, &m3.m00);
        NuMtxSetTransInline(&m1.m00, ends[0]);
        NuSpecialDrawAt(&WORLD->lev_objs[158].special, &m1);
        NuMtxSetTransInline(&m1.m00, ends[1]);
        NuSpecialDrawAt(&WORLD->lev_objs[158].special, &m1);
    }
}

extern const f32 g_unk0085caec;
extern const Unk00515da0Col g_unk0085f694;
i32 GetUnk009cbce8(void);
char *FUN_004e8a50(i32 n);
i32 FUN_004e8d90(i32 kind, i32 idx);
i32 FUN_004ed1e0(i32 index, i32 *out);

// NuFabs with the result in a float of its own: each use keeps its own slot.
static __forceinline f32 ShopFabs(f32 f) {
    f32 rv;
    *(u32 *)&rv = *(u32 *)&f & 0x7fffffff;
    return rv;
}

void ShopComputer::FUN_00517250() {
    u32 col2;
    u32 menuIdx = GetUnk009cbce8();
    i32 flag40;
    if (IsInteractiveMode() != 0 && !(menu_data[0].f1c < 0.001f && menu_data[0].fade > 0.999f) && menuIdx <= 5) {
        flag40 = 1;
    } else {
        flag40 = 0;
    }
    i32 count = menu->count;
    if (menu->fade > 0.001f && count != 0) {
        i32 sel = menu->selected;
        if (IsInteractiveMode() != 0 && menu == &menu_data[0]) {
            char *name = FUN_004e8a50(sel);
            RenderInfoText((i32)name, 0, 1);
        }
        i32 isMenu2 = (menu == &menu_data[2]);
        i32 isMenu0 = (menu == &menu_data[0]);
        f32 off0 = sel * (0.13f / 1.8f) - (0.13f / 1.8f) * count * menu->ratio;
        for (i32 i = -4; i <= 4; i++) {
            i32 j = sel + i;
            if (j >= count) {
                j -= count;
            }
            if (j < 0) {
                j += count;
            }
            if (menu == &menu_data[0] && flag40 != 0 && j == sel) {
                continue;
            }
            void *mat = 0;
            if (isMenu2 != 0) {
                i32 tmp = 0;
                i32 ch = FUN_004ed1e0(j, &tmp);
                i32 k = i + 4;
                if (k >= 9) {
                    k = 9;
                }
                numtl_s *ic = (numtl_s *)GetCharacterIconMaterial(WORLD, ch, 0);
                if (ic == 0) {
                    mat = menu_data[0].icons[1];
                } else {
                    mat = mtls[k];
                    *(Unk00515da0Col *)&mtls[k]->diffuse_r = (tmp != 0) ? g_unk0085f688 : g_unk0085f694;
                    mtls[k]->opacity = ic->opacity;
                    mtls[k]->tex_id = (ic->tex_id != 0) ? ic->tex_id : ic->shader.tids[0];
                    NuMtlUpdate(mtls[k]);
                }
            }
            f32 x = i * (0.13f / 1.8f);
            x += off0;
            x += 0.5;
            f32 t = (x > 0.5f && j != sel) ? menu->f1c : -menu->f1c;
            t = t * 0.3f + x;
            f64 d = t - 0.5f;
            if (!(ShopFabs((f32)d) > 0.325f)) {
                VuVec pos(t, 0.5f, 0.0f, 1.0f);
                f32 e = d + 0.325f;
                e /= 0.65f;
                if (0.0 > e) {
                    e = 0.0f;
                }
                if (1.0 < e) {
                    e = 1.0f;
                }
                f32 sn = NuCosApprox(-(i32)(e * -32768.0));
                f32 fade = 1.0f - ShopFabs(sn);
                u8 a = (u8)(i32)(fade * 128.0 * menu->fade);
                f32 savedDepth = depth;
                u32 col = InteractiveDisplay::MakeColour32(0xff, 0xff, 0xff, a, mtl518, 1);
                i32 available = 1;
                u32 kind = GetUnk009cbce8();
                u32 r = FUN_004e8d90(kind, j);
                if (isMenu0 == 0) {
                    if (r == -1) {
                        available = 0;
                        col = InteractiveDisplay::MakeColour32(0xff, 0, 0, a, mtl518, 1);
                    } else if (r > 0) {
                        available = 0;
                        col = InteractiveDisplay::MakeColour32(0, 0xff, 0, a, mtl518, 1);
                    }
                }
                if (isMenu2 != 0 && mtl518 != 0) {
                    RenderSquare(pos, menu->sizes[j] * 0.1f, col, mtl518, depth);
                    depth += 0.05f;
                }
                void *mat2;
                if (available != 0) {
                    mat2 = (isMenu2 != 0) ? mat : menu->icons[j];
                } else {
                    mat2 = (isMenu2 != 0) ? mat : menu_data[0].icons[0];
                }
                if (mat2 != 0) {
                    if (isMenu2 != 0 && available == 0) {
                        col2 = InteractiveDisplay::MakeColour32(0, 0, 0, a, (numtl_s *)mat2, 1);
                    } else {
                        col2 = InteractiveDisplay::MakeColour32(0xff, 0xff, 0xff, a, (numtl_s *)mat2, 1);
                    }
                    RenderSquare(pos, menu->sizes[j] * 0.1f, col2, (numtl_s *)mat2, depth);
                }
                if (available == 0 && menu != &menu_data[0] && isMenu2 == 0 && mtl51c != 0) {
                    depth += 0.05f;
                    RenderSquare(pos, menu->sizes[j] * (0.05f * 2.25), col, mtl51c, depth);
                }
                depth = savedDepth;
            }
        }
    }
    char *icn = (char *)menu_data[0].icons[menuIdx];
    if (flag40 != 0 && icn != 0) {
        VuVec pos(0.5f, f4a8, 0.0f, 1.0f);
        u32 col = InteractiveDisplay::MakeColour32(0xff, 0xff, 0xff, 0x7f, (numtl_s *)icn, 0);
        RenderSquare(pos, this->f4ac * 0.1f, col, (numtl_s *)icn, depth);
    }
}

i32 *GetUnk00942d74Ptr();

void ShopComputer::FUN_00517b60() {
    FUN_00516e50((i32)Game_->coins, 0.5f, 0.14f, 0.6f * 0.1f, 0.008f, 1.0f);
}

static const f32 kCodeTextScale = 0.1f;

void ShopComputer::FUN_00517bc0() {
    if (menu == &menu_data[4]) {
        f32 depth_f = depth;
        VuVec off;
        off.x = VuVec_Z.x * depth_f;
        off.y = VuVec_Z.y * depth_f;
        off.z = depth_f * VuVec_Z.z;
        VuVec pos(*(VuVec *)g_unk00944df0 + off);
        FUN_00515570((char *)GetUnk00942d74Ptr(), &pos.x, kCodeTextScale, FUN_004e8b50());
    }
}

static const f32 kScoreY = 0.85f;

void ShopComputer::FUN_00517c90(void *arg) {
    f32 v = menu ? menu->fade : 0.0f;
    if (arg) {
        FUN_00516e50((i32)arg, 0.5f, kScoreY, 0.060000002f, 0.008f, v);
    }
}

extern char **TTab;
i32 *GetUnk009cbca8Ptr(void);
i32 *GetUnk009cbc48Ptr(void);
i32 GetUnk009cbd48(void);

void ShopComputer::FUN_00517d00() {
    i32 a = (i32)GetUnk009cbca8Ptr();
    char *b = (char *)GetUnk009cbc48Ptr();
    if (GetUnk009cbd48() < 0 || RenderInfoText(a, b, 1) != 0) {
        FUN_00517c90((void *)GetUnk009cbd48());
    }
}

void ShopComputer::FUN_00517d50() {
    if (hintsys.active_hint != 0 && hintsys.active_hint->id >= 0) {
        VuVec v;
        v.x = 0.5f;
        v.y = 0.75f;
        v.z = 0.0f;
        v.w = 1.0f;
        depth = (f32)(depth + (f64)0.05f);
        i32 alpha;
        *(u8 *)&alpha = menu ? (u8)(i32)(menu->fade * 128.0) : 0;
        i32 r = RenderText(TTab[hintsys.active_hint->id], &v.x, 0.036000002f, 0, 0x80, 0x80, 0x80, alpha, 0x38, 1);
        v.y = v.y - (f32)r * 0.018000001087784767;
        RenderText(TTab[hintsys.active_hint->id], &v.x, 0.036000002f, 0, 0x80, 0x80, 0x80, alpha, 0x38, 0);
    } else {
        i32 a = (i32)GetUnk009cbca8Ptr();
        char *b = (char *)GetUnk009cbc48Ptr();
        i32 c = GetUnk009cbd48();
        if (c < 0 || RenderInfoText(a, b, 1) != 0) {
            FUN_00517c90((void *)GetUnk009cbd48());
        }
    }
}

extern const f32 g_unk0085caec;

void ShopComputer::Render() {
    ShopComputer *base = this;
    depth = 0.0f;
    if (villain_mode != 0) {
        if (IsInteractiveMode() != 0 && f4b4 < 2.0f && f4b4 > 0.6f) {
            FUN_00515da0();
            goto tail;
        }
        if (villain_mode != 0 && (IsInteractiveMode() == 0 || !(f4b4 > 2.0f)) && (IsInteractiveMode() != 0 || !(f4b0 < 1.0f))) {
            goto tail;
        }
    }
    RenderBackground(0x80, 0x80, 0x80, 0);
    depth = 0.1f;
    FUN_00517250();
    FUN_00516e50((i32)Game_->coins, 0.5f, 0.14f, 0.060000002f, 0.008f, 1.0f);
    if (((i32(*)())FUN_004e5960)() != 0 && base->menu != base->menu_data) {
        switch (GetUnk009cbce8()) {
            case 0:
                FUN_00517d50();
                break;
            case 3:
                FUN_00517bc0();
                break;
            case 4:
                FUN_00515510();
                break;
            case 1:
            case 2:
            case 5:
                FUN_00517d00();
        }
    }
    if (villain_mode == 0) {
        u8 a = (u8)(i32)(f380 * 128.0);
        if (a > 0) {
            depth += 0.05f;
            FUN_00515830();
        }
    }
tail:
    depth += 0.05f;
    if (white_noise > 0.001f) {
        InteractiveDisplay::RenderWhiteNoise(white_noise);
    }
    depth += 0.05f;
    RenderInterlacePattern();
    depth += 0.05f;
    RenderStrobePattern();
    depth += 0.05f;
    RenderOverlay();
}

extern const Unk00515da0Col g_unk0085f688 = {0x3f000000, 0x3f000000, 0x3f000000};
extern const Unk00515da0Col g_unk0085f694 = {0};
char *g_shopIconNames[7] = {"hints_icon", "characters_icon", "extras_icon", "code_icon", "clips_icon", "suits_icon"};
nufpcomjmp_s g_unk00944d00[7] = {{"levelpath", ShopComputer::parse_levelpath},
                                 {"specialobjectname", ShopComputer::parse_specialobjectname},
                                 {"bgimagefilename", ShopComputer::parse_bgimagefilename},
                                 {"overlayimagefilename", ShopComputer::parse_overlayimagefilename},
                                 {"reversedirection", ShopComputer::parse_reversedirection},
                                 {"villainmode", ShopComputer::parse_villainmode},
                                 {0, 0}};
f32 g_unk00944df0[4] = {0.5f, 0.725f, 0.0f, 1.0f};
f32 g_unk00944e3c = 0.4f;
u8 g_unk00944e40[8] = {32, 128, 64, 32, 95, 128, 75, 95};
ShopComputer *g_unk009ce618 = 0; // the shop computer being parsed
i32 g_unk009ce698 = 0;
