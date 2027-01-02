
// batman/, per-level files unknown: small level Init/Reset functions.

// MakeColour32 is defined below: the original's copy is in the middle of this file.
#define MAKECOLOUR32_IN_LEVELS
#include "levels_unk.h"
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
#include "interactivedisplaymanager_unk.h"
#include "leveldata_unk.h"
#include "levels_types_unk.h"
#include "nufpjmp_unk.h"
#include "shopmenu_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

struct GameObject_s;

struct GameObject_s;
extern TRENCHRUN_s trenchrun;
extern GIZAIMESSAGE_s *g_unk009c9264[8];
extern i32 g_unk009cda00;
f32 g_unk00944a08 = 5.0f;
f32 g_unk00944a0c = 10.0f;
extern i16 id_RGOON_VAN;
void DrawMeleeTargetsSpecials(i16 *ids, nuvec_s *flags_, f32 *alphas, i32 count, void *normal, void *special);

extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern nuhspecial_s g_unk009cd908;
extern nuhspecial_s g_unk009cd8f8;
extern nuhspecial_s g_unk009cd9e0;
extern nuhspecial_s g_unk009cd914;
extern numtx_s g_unk009cd9a0;
extern numtx_s g_unk009cd920;
extern nuvec_s g_unk009cd978;
extern GIZAIMESSAGE_s *g_unk009cd8c0;
extern GIZAIMESSAGE_s *g_unk009cd984;
extern f32 g_unk009cd904;
extern i32 g_unk009cd8f0;
extern Unk505b70Entry g_unk009cd870[10];
extern void *g_unk009cd988;
extern i16 id_TWO_FACE_TRUCK;
extern u16 id_POLICECHOPPERBOSS;
i32 NuSpecialExistsFn(nuhspecial_s *special);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
extern "C" void NuMtxSetIdentity(numtx_s *m);
extern void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);
GameObject_s *FindGameObject(i32 character_id, u32 required_flags, i32 alive_only, i32 vehicle_only, i32 non_level_only);
extern EvilArcticCState g_unk009cdc00;
struct Unk5103a0Obj;
extern View_00510220 *g_unk009cdf58;
extern Unk5103a0Obj *g_unk009cdfb8;

extern Unk510a90S g_unk009cdd8c;
extern Unk510a90S g_unk009cdfbc;
extern Unk510a90S g_unk009cdde8;

static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuMtxCopyInline(f32 *dst, f32 *src);
static void NuMtxSetTransInline(f32 *m, f32 *v);

extern i32 LEVELCOUNT;

extern LEVELDATA *LDataList;

extern i32 Paused;
extern i32 PauseMenus_Align;
extern f32 PauseMenus_X;
extern i32 dme_align;
extern i32 MenuA;

void _DrawMenuEntryEx(struct menu_s *, char *, u8);

extern i32 lever_gizmotype_id;

// Slot order from the PC vtable at 0x0085d75c (src/batman/unk_004f6ca0.cpp).
struct numtl_s;
#include "interactivedisplay_unk.h"

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

struct numtl_s;

extern i32 g_unk0095f684[2];
extern i32 g_unk0095f68c[2];

class SecurityCamera : public InteractiveDisplay {
  public:
    static f32 m_noFocusCameraTime;

    enum SecurityCameraType {};

    virtual void ActivateLevel(WORLDINFO_s *world);
    virtual void InitializeLevel(WORLDINFO_s *world);
    virtual void DumpLevel(WORLDINFO_s *world);
    virtual void Update(f32 dt);
    virtual void Render();
    void FUN_00513a10();
    void FUN_00513210();
    static i32 AllowPlayerDropOut();
    static f32 FUN_00512ef0();
    static i32 AreVillainLevelsAvailable();
    void InitializePerm(SecurityCameraType type, variptr_u *buffer, variptr_u *buffer_end);

    ANIMPACKET_s anim340; // 0x340
    ANIMPACKET_s anim388; // 0x388
    u8 *p3d0;             // 0x3d0
    void *p3d4;
    void *p3d8;
    void *p3dc;
    void *p3e0;
    f32 f3e4;        // 0x3e4
    f32 f3e8;        // 0x3e8
    i32 kind;        // 0x3ec, 1 = hologram
    numtl_s *mtl3f0; // 0x3f0
    numtl_s *mtl3f4; // 0x3f4
    u8 b3f8;         // 0x3f8
    u8 pad3f9[3];
    GIZMO_s *lever; // 0x3fc
    i32 i400;       // 0x400
};

static void NuMtxSetRotXYZ3x3Inline(f32 *m, i32 *rot);

static void NuMtxSetDiagonalInline(f32 *dst, f32 *src);

static void NuMtxMulAffineInline(f32 *dst, f32 *a, f32 *b);

struct Unk00512e40 {
    char pad0[0x27c];
    char name[1];
    void SetName(const char *s);
};

struct numtl_s;

void *Unk_00512c90(void) {
    return (void *)&DynamicMaterialManager::m_oSingleton;
}

extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index);

numtl_s *FUN_00512ca0(nuhspecial_s *special) {
    return (numtl_s *)NuSpecialGetMtl(special, 0);
}

inline u32 InteractiveDisplay::MakeColour32(u8 r, u8 g, u8 b, u8 a, numtl_s *mtl, i32 force) {
    i32 dyn = DynamicMaterialManager::IsDynamicMaterial(mtl);
    if (mtl != 0 && (!dyn || force != 0)) {
        r = (u8)(i32)(mtl->diffuse_r * (f32)r);
        g = (u8)(i32)(mtl->diffuse_g * (f32)g);
        b = (u8)(i32)(mtl->diffuse_b * (f32)b);
    }
    return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
}

struct Unk_00512df0_s {
    u8 unk_00[0x90];
    i32 value; // 0x90
    i32 *Get();
};

i32 *Unk_00512df0_s::Get() {
    return &value;
}

struct Unk00512e00 {
    char pad0[0x50];
    char name[1];
    void SetNameOnce(const char *s);
};

void Unk00512e00::SetNameOnce(const char *s) {
    if (name[0] == 0) {
        NuStrCpy(name, s);
    }
}

struct Unk00512e20 {
    char pad0[0x23c];
    char name[1];
    void SetName(const char *s);
};

void Unk00512e20::SetName(const char *s) {
    NuStrCpy(name, s);
}

void Unk00512e40::SetName(const char *s) {
    NuStrCpy(name, s);
}

struct Unk00513100 {
    char pad0[0x340];
    char arr340[2][0x48];
    i32 *ids;
    char *a[2];
    char *b[2];
    void Update(f32 x);
};

extern f32 FRAMETIME;
void UpdateAnimPacket(struct CHARACTERMODEL_s *model, ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);

struct Unk_00512e60_s {
    u8 unk_00[0x22c];
    f32 value; // 0x22c
    f32 Get();
};

f32 Unk_00512e60_s::Get() {
    return value;
}

struct Unk_00512e70_s {
    u8 unk_00[0x120];
    i32 value; // 0x120
    i32 *Get();
};

i32 *Unk_00512e70_s::Get() {
    return &value;
}

void InteractiveDisplay::FUN_00512e80(f32 level, numtl_s *mtl) {
    u8 c = (u8)(level * 128.0);
    RenderBackground(c, c, c, mtl);
}

struct Unk_00512ee0_s {
    u8 unk_00[0x334];
    f32 value; // 0x334
    void Set(f32 v);
};

void Unk_00512ee0_s::Set(f32 v) {
    value = v;
}

extern "C" struct numtx_s vumtx_identity;

extern "C" void NuMtlUpdate(numtl_s *mtl);

class InteractiveDisplay;

i32 Episode_CountOpenAreas(i32 episode, i32 area);

f32 SecurityCamera::FUN_00512ef0() {
    return m_noFocusCameraTime;
}

struct Unk_00512f00_s {
    u8 unk_00[0x3d4];
    i32 i3d4;
    i32 i3d8;
    i32 i3dc;
    i32 i3e0;
    i32 AllSet();
};

i32 Unk_00512f00_s::AllSet() {
    if (i3d4 != 0 && i3d8 != 0 && i3dc != 0 && i3e0 != 0) {
        return 1;
    }
    return 0;
}

HiresTextureManager *HiresTextureManager::FUN_00512f40() {
    return &m_oSingleton;
}

i32 SecurityCamera::AllowPlayerDropOut() {
    if (WORLD != NULL && NuStrIStr((char *)WORLD, "batcave_a")) {
        if (m_noFocusCameraTime < 5.0f) {
            return 0;
        }
        if (InteractiveDisplayManager::GetTransitioningDisplay() != NULL) {
            return 0;
        }
        return InteractiveDisplayManager::GetCameraTarget() == NULL;
    }
    return 1;
}

void SecurityCamera::ActivateLevel(WORLDINFO_s *world) {
    if (NuStrICmp((char *)world, level_name) == 0) {
        lever = GizmoFindByName(WORLD->gizmo_sys, lever_gizmotype_id, kind == 1 ? "hologram_lever" : "projectorLever");
        lever = (lever != NULL && ((u8 *)lever)[6] == lever_gizmotype_id) ? lever : NULL;
    }
}

void SecurityCamera::DumpLevel(WORLDINFO_s *world) {
    InteractiveDisplay::DumpLevel(world);
    if (NuStrICmp((char *)world, level_name) == 0) {
        if (mtl3f4 != NULL) {
            mtl3f4->tex_id = 0;
            NuMtlUpdate(mtl3f4);
        }
        lever = NULL;
        m_noFocusCameraTime = 1000.0f;
    }
}

i32 SecurityCamera::AreVillainLevelsAvailable() {
    if (Episode_CountOpenAreas(3, -1)) {
        return 1;
    }
    if (Episode_CountOpenAreas(4, -1)) {
        return 1;
    }
    return Episode_CountOpenAreas(5, -1) != 0;
}

void Unk00513100::Update(f32 x) {
    for (i32 i = 0; i < 2; i++) {
        a[i] = 0;
        b[i] = 0;
        if (ids != 0) {
            i32 id = ids[i];
            if (id >= 0) {
                i16 s = apicharsys->playermodelids[id];
                if (s >= 0) {
                    CHARACTERMODEL_s *item = &apicharsys->models[s];
                    a[i] = (char *)item;
                    b[i] = (char *)CDataList + id * 0x48;
                    if (a[i] != 0 && b[i] != 0) {
                        UpdateAnimPacket((struct CHARACTERMODEL_s *)a[i], (ANIMPACKET_s *)arr340[i], FRAMETIME * 30.0, 0.0f, x, 0.0f);
                    }
                }
            }
        }
    }
}

extern char **TTab;
extern i16 g_unk009cc704;

extern f32 g_unk00944ca0[4];

void SecurityCamera::FUN_00513210() {
    VuVec pos;
    f32 d;
    pos.x = g_unk00944ca0[0] * 0.5;
    pos.y = g_unk00944ca0[1] * 0.5;
    pos.z = 0.5 * g_unk00944ca0[2];
    numtl_s *mtl = this->mtl3f0;
    u32 color = InteractiveDisplay::MakeColour32(0, 0x80, 0, 0x40, mtl, 0);
    d = depth;
    RenderRectangle((IDVEC2_s *)&pos, GetDisplayAspectRatio(), 1.0f, &color, this->mtl3f0, d);
}

static void __fastcall Unk_005133b0(f32 *m) {
    NuMtxCopyInline(m, (&vumtx_identity.m00));
}

void *FUN_005133c0(const char *a, const char *b, int c) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        Unk_005133b0(0);
        NuSinApprox(0);
        NuCosApprox(0);
        NuVec4Copy(0, 0);
        NuVec4Set(0, 0, 0, 0, 0);
        NuVecScaleInline(0, 0, 0);
    }
    return DynamicMaterialManager::m_oSingleton.GetMaterial(a, b, c);
}

i32 FUN_005133e0(char *name, WORLDINFO_s *world) {
    return HiresTextureManager::m_oSingleton.GetTexture_Internal(name, world);
}

void SecurityCamera::InitializePerm(SecurityCameraType type, variptr_u *buffer, variptr_u *buffer_end) {
    kind = type;
    NuStrCpy(level_name, "levels\\batcave\\batcave_a");
    if (kind == 1) {
        NuStrCpy(background_name, "Stuff\\interactivedisplay\\securitycamera\\bg_seevillains");
        NuStrCpy(overlay_name, "Stuff\\interactivedisplay\\frames\\frame_hero");
        if (transition_name[0] == 0) {
            NuStrCpy(transition_name, "transition_monitor1");
        }
        p3d0 = ((u8 *)g_unk0095f68c);
    } else {
        NuStrCpy(background_name, "Stuff\\interactivedisplay\\securitycamera\\bg_seeheroes");
        NuStrCpy(overlay_name, "Stuff\\interactivedisplay\\frames\\frame_villain");
        if (transition_name[0] == 0) {
            NuStrCpy(transition_name, "transition_monitor2");
        }
        p3d0 = ((u8 *)g_unk0095f684);
    }
    mtl3f4 =
        (numtl_s *)DynamicMaterialManager::m_oSingleton.GetMaterial("Stuff\\interactivedisplay\\securitycamera\\icon_play", level_name, 4);
    mtl3f0 = (numtl_s *)DynamicMaterialManager::m_oSingleton.GetMaterial(NULL, level_name, 3);
    InteractiveDisplay::InitializePerm("", buffer, buffer_end);
    b3f8 = 0;
    lever = NULL;
}

void SecurityCamera::InitializeLevel(WORLDINFO_s *world) {
    InteractiveDisplay::InitializeLevel(world);
    if (NuStrICmp((char *)world, level_name) == 0) {
        numtl_s *mtl = (numtl_s *)NuSpecialGetMtl(&screen, 0);
        if (mtl != NULL) {
            *(u32 *)&mtl->attribs |= 0xc000;
            NuMtlUpdate(mtl);
        }
        if (mtl3f4 != NULL) {
            mtl3f4->tex_id =
                HiresTextureManager::m_oSingleton.GetTexture_Internal("Stuff\\interactivedisplay\\securitycamera\\icon_play", world);
            NuMtlUpdate(mtl3f4);
        }
        ResetAnimPacket(&anim340, 1);
        ResetAnimPacket(&anim388, 1);
        f3e4 = f3e8 = 1.0f;
        b3f8 = 0;
        lever = NULL;
        m_noFocusCameraTime = 1000.0f;
        i400 = 0;
    }
}

extern "C" nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern i32 g_unk009ce574;
extern i32 g_unk009ce578[2];
f32 SeekValF(f32 current, f32 target, f32 rate);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);

static const f32 kNoiseFallSpeed = 50.0f;
static const f32 kNoiseRiseSpeed = 110.0f;
static const f32 kLiveNoise = 0.2f;

void SecurityCamera::Update(f32 dt) {
    m_noFocusCameraTime = m_noFocusCameraTime + dt;
    i32 on = kind == 2 || (kind == 1 && AreVillainLevelsAvailable() != 0);
    i32 full = p3d4 && p3d8 && p3dc && p3e0;
    i32 old = i400;
    if (old == 2 && !(f3e8 > (f64)0.99f) && i400 == old) {
    } else {
        if (on && full) {
            i400 = 3;
        } else if (!on) {
            i400 = 0;
        } else {
            i400 = 1;
        }
    }
    if (i400 == 3 && old == 1) {
        i400 = 2;
    }
    f32 target = 1.0f;
    switch (i400) {
        case 0:
        case 2:
            target = 1.0f;
            break;
        case 1:
            target = 0.5f;
            break;
        case 3:
            if (g_unk009ce574 != 0) {
                target = 1.0f;
            } else {
                target = kLiveNoise;
            }
            break;
    }
    f32 rate;
    if (target > f3e8) {
        rate = kNoiseRiseSpeed;
    } else {
        rate = kNoiseFallSpeed;
    }
    f32 v = SeekValF(f3e8, target, rate * dt);
    f3e8 = v;
    f3e4 = v;
    f334 = v;
    i32 idx = kind != 1;
    if (g_unk009ce578[idx] == 1) {
        g_unk009ce578[idx] = 2;
        GameAudio_PlaySfx(0xc3, NuSpecialGetPos(&screen), 0, 0);
    }
    ((InteractiveDisplay *)this)->InteractiveDisplay::Update(dt);
    ((Unk00513100 *)this)->Update(dt);
    f32 flick = ((i32)(Game_->game_time * 2.0f)) % 3 != 0 ? 1.0f : 0.0f;
    f32 level = (f32)((f64)b3f8 / (f64)51.2f);
    f32 fade = (f32)(dt * 575.0);
    b3f8 = (u8)(SeekValF(level, flick, fade) * (f64)0.4f * 128.0);
    if (lever != NULL) {
        char *data = *(char **)lever;
        i32 want = i400 == 3;
        if (data != NULL) {
            if (!want) {
                if (*(u8 *)(data + 0x94) & 0x80) {
                    goto activate;
                }
                return;
            }
            if (!(*(u8 *)(data + 0x94) & 0x80)) {
            activate:
                GizmoActivate(WORLD->gizmo_sys, lever, want, 1);
            }
        }
    }
}

extern const f32 g_unk0085f574[2];
extern const i32 g_unk0085f558[6];
i32 GameDrawCharacterModel(CHARACTERMODEL_s *model, void *animation, numtx_s *matrix, numtx_s *secondary, numtx_s *reflection,
                           numtx_s *auxiliary, GameObject_s *object, u32 flags, void *character_data);

void SecurityCamera::FUN_00513a10() {
    static VuVec pos[2] = {VuVec(0.35f, 0.775f, 0.0f, 1.0f), VuVec(0.65f, 0.74f, 0.0f, 1.0f)};
    SecurityCamera *base = this;
    for (i32 k = 0; k < 2; k++) {
        void **q = &(&base->p3dc)[k];
        if (q[-2] == 0 || q[0] == 0) {
            continue;
        }
        VuVec a = pos[k];
        a.z = depth;
        VuVec out;
        TransformDisplayToWorld(&out.x, &a.x);
        VuMtx m1;
        m1 = *(VuMtx *)&vumtx_identity.m00;

        struct Rot {
            i32 x, y, z;
        };

        Rot rot = ((Rot *)g_unk0085f558)[k];
        rot.y += 0x8000;
        m1.SetRotXYZ(&rot.x);
        VuVec s(g_unk0085f574[k], g_unk0085f574[k], g_unk0085f574[k], 1.0f);
        VuMtx m2;
        m2 = *(VuMtx *)&vumtx_identity.m00;
        m2.SetDiagonal(s);
        m1 = m2 * m1;
        static VuVec sc(1.0f, 1.0f, 0.1f, 1.0f);
        m2 = *(VuMtx *)&vumtx_identity.m00;
        m2.SetDiagonal(sc);
        m1 *= m2;
        m1 *= base->m120;
        m1.SetTranslation(out);
        m1.m[15] = 1.0f;
        char *anim = (char *)base + 0x340 + k * 0x48;
        GameDrawCharacterModel((CHARACTERMODEL_s *)q[-2], anim, (numtx_s *)&m1, 0, 0, 0, 0,
                               *(i32 *)(*(char **)((char *)q[0] + 0x24) + 0x158), q[0]);
    }
}

static const f32 kNoSignalTextScale = 0.15f;

void SecurityCamera::Render() {
    SecurityCamera *base = this;
    if (base->i400 == 3) {
        depth = -0.95f;
        RenderBackground(0x80, 0x80, 0x80, 0);
        depth = -0.5f;
        FUN_00513a10();
        depth = 0.0f;
        FUN_00513210();
        depth += 0.05f;
        static VuVec vs(0.5f, 0.8f, 0.0f, 1.0f);
        if (base->b3f8 != 0) {
            u32 c = InteractiveDisplay::MakeColour32(0xff, 0xff, 0xff, base->b3f8, base->mtl3f4, 0);
            RenderSquare(vs, 0.1f, c, base->mtl3f4, depth);
        }
    } else {
        depth = 0.0f;
        depth += 0.05f;
        RenderBackground(0x2a, 0x2a, 0x2a, 0);
        i32 st = base->i400;
        if (st == 1 || st == 2) {
            static VuVec vt(0.5f, 0.66667f, 0.0f, 1.0f);
            depth = 0.5f;
            RenderText(TTab[g_unk009cc704], &vt.x, kNoSignalTextScale, 0, 0x80, 0x80, 0x80, 0x80, 0, 0);
        }
    }
    depth += 0.05f;
    InteractiveDisplay::RenderWhiteNoise(base->f3e4);
    depth += 0.05f;
    RenderInterlacePattern();
    depth += 0.05f;
    RenderStrobePattern();
    depth += 0.05f;
    RenderOverlay();
}

void LC_BL_mipmapmode(NUFPAR *parser);
void LC_BL_fix_strobing_anims(NUFPAR *parser);
void LC_BL_max_ter_groups(NUFPAR *parser);
void LC_BL_max_ter_platforms(NUFPAR *parser);
void LC_AL_backr(NUFPAR *parser);
void LC_AL_backg(NUFPAR *parser);
void LC_AL_backb(NUFPAR *parser);
void LC_AL_backr_top(NUFPAR *parser);
void LC_AL_backg_top(NUFPAR *parser);
void LC_AL_backb_top(NUFPAR *parser);
void LC_AL_backr_bottom(NUFPAR *parser);
void LC_AL_backg_bottom(NUFPAR *parser);
void LC_AL_backb_bottom(NUFPAR *parser);
void LC_AL_farclip_hack(NUFPAR *parser);
void LC_AL_farclip(NUFPAR *parser);
void LC_AL_nearclip(NUFPAR *parser);
void LC_AL_hover_height(NUFPAR *parser);
void LC_AL_blobshadow_alpha(NUFPAR *parser);
void LC_AL_blobshadow_fadenear(NUFPAR *parser);
void LC_AL_blobshadow_fadefar(NUFPAR *parser);
void LC_AL_reflect_range(NUFPAR *parser);
void LC_AL_reflect_y(NUFPAR *parser);
void LC_AL_metal(NUFPAR *parser);
void LC_AL_in_space(NUFPAR *parser);
void LC_AL_override_nopickupgravity(NUFPAR *parser);
void LC_AL_hidden_icons(NUFPAR *parser);
void LC_AL_underwater_hidden_icons(NUFPAR *parser);
void LC_AL_pickups_to_panel(NUFPAR *parser);
void LC_AL_forget_takeovers(NUFPAR *parser);
void LC_AL_narrow_socks(NUFPAR *parser);
void LC_AL_camera_rain(NUFPAR *parser);
void LC_AL_terrain_rain(NUFPAR *parser);
void LC_AL_double_score(NUFPAR *parser);
void LC_AL_flat_terrain(NUFPAR *parser);
void LC_AL_cam_tilt(NUFPAR *parser);
void LC_AL_raycaststep(NUFPAR *parser);
void LC_AL_plat_scan_dist(NUFPAR *parser);
void LC_AL_waterripple_startcol_r(NUFPAR *parser);
void LC_AL_waterripple_startcol_g(NUFPAR *parser);
void LC_AL_waterripple_startcol_b(NUFPAR *parser);
void LC_AL_waterripple_startcol_a(NUFPAR *parser);
void LC_AL_waterripple_endcol_r(NUFPAR *parser);
void LC_AL_waterripple_endcol_g(NUFPAR *parser);
void LC_AL_waterripple_endcol_b(NUFPAR *parser);
void LC_AL_waterripple_endcol_a(NUFPAR *parser);
void LC_AL_waterripple_life(NUFPAR *parser);
void LC_AL_cam_pullback_dist(NUFPAR *parser);
void LC_AL_cam_lateral_dist(NUFPAR *parser);
void LC_AL_cam_look_rot_mul(NUFPAR *parser);
void LC_AL_cam_look_rot_mul_x(NUFPAR *parser);
void LC_AL_cam_look_rot_mul_y(NUFPAR *parser);
void LC_AL_campos_seek(NUFPAR *parser);
void LC_AL_camang_seek(NUFPAR *parser);
void LC_AL_shadowtype(NUFPAR *parser);
void LC_AL_music(NUFPAR *parser);
void LC_AL_music_other(NUFPAR *parser);
void LC_AL_sfx_ambient(NUFPAR *parser);
void LC_AL_conveyor(NUFPAR *fp);
void LC_AL_char_clip_dist(NUFPAR *parser);

extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59];

extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5];

// The level globals and reset/update callbacks of the named levels.
struct LEVELDATA_s;
struct Unk005014a0World;
struct LEVELDATA_s;
struct LEVELDATA_s;
struct WORLDINFO_s;
struct World00501100;
extern i32 g_unk009c97bc;
extern i32 g_unk009c97c0;
extern LEVELDATA *g_unk009c97d8;
extern i32 g_unk009c97dc;
extern LEVELDATA *g_unk009c97e0;
extern LEVELDATA *g_unk009c97e4;
extern LEVELDATA *g_unk009c97e8;
extern LEVELDATA_s *g_unk009c97c4;
extern LEVELDATA *g_unk009c97c8;
extern LEVELDATA_s *g_unk009c97cc;
extern LEVELDATA *g_unk009c97d0;
extern LEVELDATA *g_unk009c97d4;
extern LEVELDATA *g_unk009c97ec;
extern void *g_unk009c97f0;
extern void *g_unk009c97f4;
extern char *g_unk009c97f8;
extern LEVELDATA *g_unk009c97fc;
extern LEVELDATA *g_unk009c9800;
extern LEVELDATA_s *g_unk009c9804;
extern LEVELDATA_s *g_unk009c9808;
extern i32 g_unk009c9814;
extern LEVELDATA_s *g_unk009c9810;
extern LEVELDATA_s *g_unk009c980c;
extern i32 g_unk009c9854;
extern LEVELDATA *g_unk009c9850;
extern LEVELDATA *g_unk009c9858;
extern LEVELDATA *g_unk009c9844;
extern LEVELDATA *g_unk009c9848;
extern LEVELDATA_s *g_unk009c984c;
extern LEVELDATA_s *g_unk009c985c;
extern LEVELDATA_s *g_unk009c9860;
extern LEVELDATA_s *g_unk009c9864;
extern void *g_unk009c9874;
extern LEVELDATA_s *g_unk009c9878;
extern i32 g_unk009c9868;
extern LEVELDATA *g_unk009c986c;
extern LEVELDATA_s *g_unk009c9870;
extern LEVELDATA *g_unk009c987c;
extern i32 g_unk009c9894;
extern LEVELDATA *g_unk009c9898;
extern LEVELDATA *g_unk009c989c;
extern void *g_unk009c98a0;
extern char *g_unk009c988c;
extern void *g_unk009c9890;
extern LEVELDATA *g_unk009c982c;
extern LEVELDATA_s *g_unk009c9830;
extern LEVELDATA_s *g_unk009c9834;
extern LEVELDATA *g_unk009c9824;
extern char *g_unk009c9828;
extern LEVELDATA *g_unk009c9818;
extern char *g_unk009c981c;
extern LEVELDATA *g_unk009c9820;
extern LEVELDATA_s *g_unk009c9838;
extern LEVELDATA *g_unk009c983c;
extern char *g_unk009c9840;
extern char *g_unk009c9880;
extern LEVELDATA *g_unk009c9884;
extern LEVELDATA *g_unk009c9888;
extern char *g_unk009c98a4;
extern i32 g_unk009c98a8;
extern LEVELDATA *g_unk009c98ac;
extern LEVELDATA *g_unk009c98b0;
extern LEVELDATA *g_unk009c98b4;
extern i32 g_unk009c98b8;
extern LEVELDATA *g_unk009c98bc;
extern u32 g_unk009c98c0;
extern LEVELDATA_s *g_unk009c98c4;
extern LEVELDATA *g_unk009c98c8;
extern void *g_unk009c98cc;
void TheHarbour_Update(void);
void TheHarbourC_Reset(WORLDINFO_s *world);
void TheHarbourC_AlwaysUpdate(void);
void ChemicalWorks_A_Reset(WORLDINFO_s *world_);
void ChemicalWorks_A_Update(WORLDINFO_s *world_);
void ChemicalWorks_B_Reset(i32 unused);
void ChemicalWorks_B_Update(void);
void ChemicalWorks_C_Reset(WORLDINFO_s *world);
void ChemicalWorks_C_Update(WORLDINFO_s *world);
void RooftopFlight_A_Init(void);
void RooftopFlight_A_Reset(WORLDINFO_s *world_);
void RooftopFlight_A_Update(WORLDINFO_s *world);
void RooftopFlight_B_Init(void);
void RooftopFlight_B_Reset(WORLDINFO_s *world_);
void RooftopFlight_B_Update(WORLDINFO_s *world);
void RooftopFlight_C_Init(void);
void RooftopFlight_C_Reset(WORLDINFO_s *world_);
void RooftopFlight_C_Update(WORLDINFO_s *world);
void SlumsB_Init(WORLDINFO_s *world_);
void SlumsB_Reset(WORLDINFO_s *world_);
void SlumsB_Update(WORLDINFO_s *world_);
void SlumsB_Draw(void);
void SlumsD_Update(WORLDINFO_s *world_);
void Cathedral_A_Reset(WORLDINFO_s *world);
void Cathedral_A_Draw(WORLDINFO_s *world);
void Cathedral_B_Reset(void);
void Cathedral_C_Reset(WORLDINFO_s *world);
void EvilDocks_C_Reset(WORLDINFO_s *world);
void EvilDocks_C_AlwaysUpdate(WORLDINFO_s *world);
void EvilHarbourA_Reset(WORLDINFO_s *world);
void EvilHarbourA_Update(WORLDINFO_s *world);
void EvilHarbourA_End(WORLDINFO_s *world);
void EvilHarbourB_Reset(WORLDINFO_s *world);
void EvilHarbourB_Update(WORLDINFO_s *world);
void EvilHarbourB_End(void *);
void EvilHarbourC_Reset(WORLDINFO_s *world);
void EvilHarbourC_Update(WORLDINFO_s *world);
void EvilHarbourC_End(void *);
void NastySewersA_Reset(WORLDINFO_s *world);
void fairgroundBad_a_Init(WORLDINFO_s *world);
void fairgroundBad_a_Update(WORLDINFO_s *world);
void fairgroundBad_a_Draw(void);
void Flight_A_Init(WORLDINFO_s *world);
void Flight_A_Reset(WORLDINFO_s *world);
void Flight_A_Update(WORLDINFO_s *world);
void Flight_B_Init(WORLDINFO_s *world);
void Flight_B_Reset(WORLDINFO_s *world);
void Flight_B_Update(WORLDINFO_s *world);
void Flight_C_Init(WORLDINFO_s *world);
void Flight_C_Reset(WORLDINFO_s *world);
void Flight_C_Update(WORLDINFO_s *world);
void TTBatIdent_Init(World00501100 *world);
void TTBatIdent_Update(void);
void TTBatIdent_End(void);
void ArkhamAsylum_B_Update(WORLDINFO_s *world);

extern const f32 g_unk0085e144[4];
extern const i32 g_unk0085f558[6];
extern const f32 g_unk0085f574[2];
extern f32 g_unk009444f8;
extern nuvec_s g_unk009444fc;
extern f32 g_unk00944508;
extern f32 g_unk0094450c;
extern i32 g_unk009445e4;
extern f32 g_unk009445e8;
extern f32 g_unk009445ec;
extern f32 g_unk009445f0;
extern f32 g_unk009445f4;
extern nuvec_s g_unk009445fc;
extern nuvec_s g_unk00944614;
extern f32 g_unk00944624;
extern f32 g_unk0094462c;
extern f32 g_unk009446d0;
extern f32 g_unk009446d4;
extern f32 g_unk009446d8;
extern f32 g_unk00944714;
extern f32 g_unk00944734;
extern f32 g_unk00944738;
extern f32 g_unk0094473c;
extern NUVEC g_unk0094474c;
extern f32 g_unk00944ca0[4];
extern nuhspecial_s g_unk009cd7a4;
extern nuhspecial_s g_unk009cd7b8;
extern nuhspecial_s g_unk009cd7c4;
extern i32 g_unk009cd7d0;
extern i32 g_unk009cd7d4;
extern i32 g_unk009cd7d8;
extern i32 g_unk009cd7dc;
extern nuvec_s g_unk009cd7f0;
extern nuvec_s g_unk009cd808;
extern f32 g_unk009cd854;
extern GameObject_s *g_unk009cd858;
extern nuvec_s g_unk009cd864;
extern Unk505b70Entry g_unk009cd870[10];
extern GIZAIMESSAGE_s *g_unk009cd8c0;
extern nuhspecial_s g_unk009cd8c4;
extern f32 g_unk009cd8d0;
extern nuvec_s g_unk009cd8e0;
extern i32 g_unk009cd8f0;
extern nuhspecial_s g_unk009cd8f8;
extern f32 g_unk009cd904;
extern nuhspecial_s g_unk009cd908;
extern nuhspecial_s g_unk009cd914;
extern numtx_s g_unk009cd920;
extern nuhspecial_s g_unk009cd960;
extern nuvec_s g_unk009cd96c;
extern nuvec_s g_unk009cd978;
extern GIZAIMESSAGE_s *g_unk009cd984;
extern void *g_unk009cd988;
extern nuhspecial_s g_unk009cd994;
extern numtx_s g_unk009cd9a0;
extern nuhspecial_s g_unk009cd9e0;
extern i32 g_unk009cda00;
extern TRENCHRUN_s trenchrun;
extern Unk0050b6a0Obj *g_unk009cdaec;
extern i32 g_unk507d70_boss_state;
extern AIAREA_s *g_unk507d70_boss_area;
extern GIZAIMESSAGE_s *g_unk507d70_attack_message;
extern EvilArcticCState g_unk009cdc00;
extern Unk0050b6a0Obj *g_unk009cdc78;
extern f32 g_unk009cdc80;
extern Unk510a90S g_unk009cdd8c;
extern i32 g_unk009cddb4;
extern i32 g_9cddb8;
extern Unk510a90S g_unk009cdde8;
extern const char *g_unk009cdf4c;
extern nuvec_s *g_unk009cdf50;
extern f32 g_unk009cdf54;
extern View_00510220 *g_unk009cdf58;
extern GIZAIMESSAGE_s *g_unk009cdf5c;
extern nugscn_s *g_unk009cdf78;
extern Unk5103a0Obj *g_unk009cdfb8;
extern Unk510a90S g_unk009cdfbc;
extern nuvec_s g_unk009cdfe4;
extern f32 g_unk009cdff0;
extern char g_unk009cdff5;
extern void *g_9ce3ec[3];
extern i16 g_unk009ce3f8;
extern i16 g_unk009ce3fa;
extern i16 g_unk009ce3fc;
extern i16 g_unk009ce3fe;
extern i16 g_unk009ce400;
extern i16 g_unk009ce402;
extern char g_unk009ce404;
extern i32 g_unk009ce570;
extern i32 g_unk009ce574;
extern i32 g_unk009ce578[2];

extern const f32 g_unk0085e144[4] = {50.0f, 0.0f, 0.0f, 50.0f};
extern const i32 g_unk0085f558[6] = {0, 26000, 0, 0, 43000};
extern const f32 g_unk0085f574[2] = {0.75f, 0.65f};
f32 g_unk009444f8 = 1.0f;
nuvec_s g_unk009444fc = {0.0f, -1.0f, 2.0f};
f32 g_unk00944508 = 0.5f;
f32 g_unk0094450c = 0.2f;
i32 g_unk009445e4 = 6;
f32 g_unk009445e8 = 0.5f;
f32 g_unk009445ec = 0.35f;
f32 g_unk009445f0 = 3.5f;
f32 g_unk009445f4 = 7.0f;
nuvec_s g_unk009445fc = {15.26f, 6.0f, 0.0f};
nuvec_s g_unk00944614 = {5.0f, 5.0f, 5.0f};
f32 g_unk00944624 = 32.0f;
f32 g_unk0094462c = 0.2f;
f32 g_unk009446d0 = 1.44f;
f32 g_unk009446d4 = 2.1f;
f32 g_unk009446d8 = 0.36f;
f32 g_unk00944714 = 3.925f;
f32 g_unk00944734 = -102.19f;
f32 g_unk00944738 = 7.0f;
f32 g_unk0094473c = 26.65f;
NUVEC g_unk0094474c = {1.0f, 1.0f, 1.0f};
f32 g_unk0094482c = 2.5f;
f32 g_unk00944830 = 0.2f;
f32 SecurityCamera::m_noFocusCameraTime = 1000.0f;
f32 g_unk00944ca0[4] = {1.0f, 1.0f, 0.0f, 1.0f};
extern i32 g_unk00962084;
extern i32 g_unk00962088;
extern i32 g_unk0096208c;
extern i32 g_unk00962090;
extern i32 g_unk00962094;
extern i32 g_unk009620a4;
extern i32 g_unk009620ac;
extern i32 g_unk009620b0;
extern i32 g_unk009620b4;
extern i32 g_unk009620b8;
extern i32 g_unk009620bc;
extern i32 g_unk009620c0;
extern i32 g_unk009620cc;
extern i32 g_unk009621a8; // frame special index
extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5];
extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59];
extern nuhspecial_s g_unk009cd7a4;
extern nuhspecial_s g_unk009cd7b8;
extern nuhspecial_s g_unk009cd7c4;
extern i32 g_unk009cd7d0;
extern i32 g_unk009cd7d4;
extern i32 g_unk009cd7d8;
extern i32 g_unk009cd7dc;
extern nuvec_s g_unk009cd7f0;
extern nuvec_s g_unk009cd808;
extern f32 g_unk009cd854;
extern GameObject_s *g_unk009cd858;
extern nuvec_s g_unk009cd864;
extern Unk505b70Entry g_unk009cd870[10];
extern GIZAIMESSAGE_s *g_unk009cd8c0;
extern nuhspecial_s g_unk009cd8c4;
extern f32 g_unk009cd8d0;
extern nuvec_s g_unk009cd8e0;
extern i32 g_unk009cd8f0;
extern nuhspecial_s g_unk009cd8f8;
extern f32 g_unk009cd904;
extern nuhspecial_s g_unk009cd908;
extern nuhspecial_s g_unk009cd914;
extern __declspec(align(16)) numtx_s g_unk009cd920;
extern nuhspecial_s g_unk009cd960;
extern nuvec_s g_unk009cd96c;
extern nuvec_s g_unk009cd978;
extern GIZAIMESSAGE_s *g_unk009cd984;
extern void *g_unk009cd988;
extern nuhspecial_s g_unk009cd994;
extern __declspec(align(16)) numtx_s g_unk009cd9a0;
extern nuhspecial_s g_unk009cd9e0;
extern i32 g_unk009cda00;
extern TRENCHRUN_s trenchrun;
extern Unk0050b6a0Obj *g_unk009cdaec;
extern i32 g_unk507d70_boss_state;
extern AIAREA_s *g_unk507d70_boss_area;
extern GIZAIMESSAGE_s *g_unk507d70_attack_message;
extern EvilArcticCState g_unk009cdc00;
extern Unk0050b6a0Obj *g_unk009cdc78;
extern f32 g_unk009cdc80;
extern Unk510a90S g_unk009cdd8c;
extern i32 g_unk009cddb4;
extern i32 g_9cddb8;
extern Unk510a90S g_unk009cdde8;
extern const char *g_unk009cdf4c;
extern nuvec_s *g_unk009cdf50;
extern f32 g_unk009cdf54;
extern View_00510220 *g_unk009cdf58;
extern GIZAIMESSAGE_s *g_unk009cdf5c;
extern nugscn_s *g_unk009cdf78;
Unk5103a0Obj *g_unk009cdfb8 = 0;
Unk510a90S g_unk009cdfbc = {0};
nuvec_s g_unk009cdfe4 = {0};
f32 g_unk009cdff0 = 0.0f;
char g_unk009cdff5 = 0;
DiscoFloor g_disco = {0};
Unk50c100Sp g_9ce3e0 = {0};
void *g_9ce3ec[3] = {0};
i16 g_unk009ce3f8 = 0;
i16 g_unk009ce3fa = 0;
i16 g_unk009ce3fc = 0;
i16 g_unk009ce3fe = 0;
i16 g_unk009ce400 = 0;
i16 g_unk009ce402 = 0;
char g_unk009ce404 = 0;
struct GameObject_s;
GameObject_s *g_unk009ce40c = 0;
i32 g_unk009ce570 = 0;
i32 g_unk009ce574 = 0;
i32 g_unk009ce578[2] = {0};
