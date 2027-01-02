#pragma once

#include "../../nu2api/nucore/common.h"

struct CutDrawSystem {
    void *cheat; // 0x00
    u32 pad4;
    i16 object_id;    // 0x08
    u8 normal_layers; // 0x0a
};

extern u8 CutSceneCameraCTRL;

struct instnugcutscene_s;

typedef void (*GCutsceneCallback)(void *);
typedef void (*GCutsceneItemCallback)(int index, instnugcutscene_s *cs, float t, void *user);

void GCutsceneSetCallback_ad7590(GCutsceneItemCallback fn);
void GCutsceneSetCallback_ad7598(GCutsceneCallback fn);
void GCutsceneSetCallback_ad759c(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75a4(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75a8(GCutsceneCallback fn);
void GCutsceneSetCallback_ad75b4(GCutsceneCallback fn);
