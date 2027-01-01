// gameapi/unk_00674ba0.cpp: cut out of gameapi/sfx_unk.cpp.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include <new>
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/debris_types.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "basething_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

class GameThingManager : public ThingManager {
  public:
    GameThingManager();
    virtual ~GameThingManager();
};

extern GameThingManager *g_gameThingManager;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

GameThingManager::GameThingManager() {
    g_gameThingManager = this;
}

GameThingManager::~GameThingManager() {
    g_gameThingManager = 0;
}

void Unk_00674c00(void) {
}

void Unk_00674c10(void) {
}

void GameThingManager_Create(void) {
    g_gameThingManager = new GameThingManager();
}

void Unk_00674cd0(void) {
}
