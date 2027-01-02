// gameapi/unk_0059f120.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/optionssave_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "../nu2api/nusound/nusound_api.h"
#include "../nu2api/nusound/nusound_types.h"
#include <new>
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gameobject1144_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "gruntsfx_unk.h"
#include "streamstate_unk.h"
#include "techno_unk.h"
#include "timer_unk.h"
#include <string.h>

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct WORLDINFO_s WORLDINFO;

struct GAMEAUDIO;
extern struct TERRSURFACE_s SurfaceTypes[32];
extern WORLDINFO_s *WORLD;
extern GAMEAUDIO *GameAudio;
extern "C" void PlaySfxById(i32 sfx_id, nuvec_s *position);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);

extern u16 id_CROCODILE;
extern i32 g_unk0095f4ac;
struct CHARACTERMODEL_s;
u32 AnimFlags(CHARACTERMODEL_s *model, i32 animation);

typedef struct nupad_s nupad_s;

extern "C" void PlaySfxById(i32 sfx_id, nuvec_s *position);

extern "C" nuvec_s nusound_special_positions[5];

struct SfxNamePair005a0e20 {
    char *name;
    u32 idx;
};

struct GAMEAUDIO {
    i32 (*override_footstep_fn)(GameObject_s *, i32);
    i32 (*check_reverb_fn)(void);
    i16 sfx_ids[201];
};

i32 g_unk00a948e8 = 0;
i32 g_unk00a948ec = 0;
i16 *ActionPairTab = 0;
f32 g_unk00a948f4 = 0.0f;
i32 g_unk00a948f8 = 0;
nusound_filename_info_s *g_unk00a948fc = 0;
i32 AreaMusic = 0;
i32 g_unk00a94904 = 0;
GAMEAUDIO GameAudio_Default;
extern GAMEAUDIO *GameAudio;

extern "C" void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);

extern f32 sticky_attack_timeout[2];
extern WORLDINFO_s *WORLD;
extern LEVELDATA_s *TITLES_LDATA;

extern "C" void SetSfxGlobalF32(f32 volume);

extern "C" nuvec_s APIObjectZeroMomentumPC;

extern i32 last_chatter_sfx;
extern f32 FRAMETIME;

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

extern "C" void PlaySfx(char *name, nuvec_s *position);

extern f32 g_unk0095dd9c;
extern i32 g_unk0095f588;
extern i32 g_unk00ac9580;
f32 SeekLinearF(f32 current, f32 target, f32 step);
extern "C" void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern "C" void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume);

__declspec(noinline) void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration, float speed);
__declspec(noinline) void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
__declspec(noinline) void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);

struct FSClimb {
    u32 flags;
    u8 pad4[24];
};

extern i32 g_unk0095f494;
extern i32 g_unk0095f48c;
extern i32 g_unk0095f574;
extern i32 g_unk0095f4ec;
extern i32 VehicleArea;

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);

extern "C" void PlaySfx(char *name, nuvec_s *pos);

extern "C" void SfxBitsRestore(u16 *bits);
i32 NuSound3SetReverb(i32 on);

extern i32 CUTSTOPGAME;

i32 repsfxcount = 0;
i32 g_unk00a94aa8 = 0;
i32 g_unk00a94aac = 0;
i32 g_unk00a94ab0 = 0;
i32 g_unk00a94ab4 = 0;
RepeatSfx repsfxtab[32];
u16 CurrentSFXTAB[102] = {0};
i16 *AmbientPairTab = 0;
char *(*g_unk00a94d88)(void) = 0;
char *(*g_unk00a94d8c)(void) = 0;
i32 (*g_unk00a94d90)(i32 a) = 0;
i32 g_unk00a94d94 = 0;
f32 g_unk00a94d98 = 0.0f;
i32 (*g_unk00a94d9c)(void) = 0;
i32 (*g_unk00a94da0)(void) = 0;
f32 chattersfxwait = 0.0f;
void *g_unk00a94da8 = 0;
void (*ExtraHurtSfxFn)(GameObject_s *object) = 0;
void (*ExtraDieSfxFn)(GameObject_s *object) = 0;
i32 ticktock = 0;
i32 BeenAttacked = 0;
i32 g_unk00a94dbc = 0;

extern i32 VehicleArea;
extern "C" f32 g_unk0094daa8;
extern "C" f32 g_nuSoundFadeStart;

void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration, float speed);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);

extern GAMEAUDIO *GameAudio;

extern f32 sticky_attack_timeout[2];
extern GAMEAUDIO *GameAudio;
extern i32 last_chatter_sfx;
extern f32 g_unk0095dd9c;

f32 sticky_attack_timeout[2] = {1.0f, 6.0f};
i32 g_unk0095dd7c[6] = {-1, -1, -1, -1, -1, -1};
GAMEAUDIO *GameAudio = &GameAudio_Default;
i32 last_chatter_sfx = -1;
f32 g_unk0095dd9c = 1.25f;
i32 g_unk0095ddac = -1;
i32 g_unk0095ddb0 = 1;
i32 g_unk0095ddb4 = -1;
i32 g_unk0095ddb8 = -1;
i32 TitleSeqTracks[6] = {-1, -1, -1, -1, -1, -1};
SfxNamePair005a0e20 g_sfxNames005a0e20[222] = {
    {"jump_normal", 0},
    {"jump_astromech", 1},
    {"jump_jedi_normal", 2},
    {"jump_jedi_double", 3},
    {"jump_jedi_lunge", 4},
    {"jump_jedi_slam", 5},
    {"jump_jedi_flip", 6},
    {"land_normal", 7},
    {"land_normal_metal", 8},
    {"land_metal", 9},
    {"land_droid_metal", 10},
    {"land_lunge", 11},
    {"land_slam", 12},
    {"land_bigjump", 13},
    {"land_combatroll", 14},
    {"footstep_normal", 15},
    {"footstep_normal_metal", 16},
    {"footstep_droid", 17},
    {"footstep_droid_metal", 18},
    {"footstep_water", 19},
    {"footstep_beast_small", 20},
    {"footstep_beast_medium", 21},
    {"footstep_beast_big", 22},
    {"footstep_beast_huge", 23},
    {"footstep_magnetic_normal", 24},
    {"footstep_magnetic_surface", 25},
    {"footstep_mud", 26},
    {"footstep_climb", 27},
    {"footstep_swim", 28},
    {"footstep_tightrope_walk", 29},
    {"footstep_tightrope_hang", 30},
    {"grunt_beast", 31},
    {"grunt_girl", 32},
    {"grunt_boy", 33},
    {"hurt_beast", 34},
    {"hurt_girl", 35},
    {"hurt_boy", 36},
    {"die_vehicle", 37},
    {"die_vehicle", 38},
    {"die_vehicle", 39},
    {"die_vehicle_flying", 38},
    {"die_vehicle_floating", 39},
    {"die_minikit", 40},
    {"die_droid", 41},
    {"die_beast", 42},
    {"die_girl", 43},
    {"die_boy", 44},
    {"tick", 45},
    {"tock", 46},
    {"dropin", 47},
    {"dropout", 48},
    {"tag", 49},
    {"tag_fail", 50},
    {"swap", 51},
    {"toggle_left", 52},
    {"toggle_right", 53},
    {"minikit_appear", 54},
    {"minikit_nearby", 55},
    {"minikit_pickup", 56},
    {"minikit_hitpanel", 57},
    {"heart", 58},
    {"bolt_hit", 59},
    {"bolt_ricochet", 60},
    {"bolt_deflect", 61},
    {"award_jingle", 62},
    {"award_100percent", 63},
    {"screenwipe", 64},
    {"cutscene_skip", 190},
    {"magnet", 65},
    {"menu_move", 66},
    {"menu_select", 67},
    {"menu_back", 68},
    {"menu_noentry", 69},
    {"blowup_destroy", 70},
    {"blowup_damage", 71},
    {"doublescore", 72},
    {"pause", 73},
    {"unpause", 74},
    {"spinner_move", 75},
    {"spinner_stuck", 76},
    {"buildit_clunk", 77},
    {"buildit_piece", 78},
    {"buildit_hop", 79},
    {"lego_click", 80},
    {"lego_clatter", 81},
    {"sword_putaway", 82},
    {"sword_getout", 83},
    {"sword_block", 84},
    {"sword_swing", 85},
    {"sword_hit", 86},
    {"sword_spark", 87},
    {"sword_combo1", 88},
    {"sword_combo2", 89},
    {"gun_putaway", 90},
    {"gun_getout", 91},
    {"grapple_attach", 92},
    {"grapple_up", 93},
    {"grapple_down", 94},
    {"grapple_swing", 95},
    {"grapple_detach", 96},
    {"splash", 97},
    {"splash", 98},
    {"splash", 99},
    {"splash", 100},
    {"splash_in", 97},
    {"splash_in", 99},
    {"splash_out", 98},
    {"splash_out", 100},
    {"splash_deep_in", 97},
    {"splash_deep_out", 98},
    {"splash_shallow_in", 99},
    {"splash_shallow_out", 100},
    {"splash_mud", 101},
    {"splash_mud", 102},
    {"splash_mud", 103},
    {"splash_mud", 104},
    {"splash_mud_in", 101},
    {"splash_mud_in", 103},
    {"splash_mud_out", 102},
    {"splash_mud_out", 104},
    {"splash_mud_deep_in", 101},
    {"splash_mud_deep_out", 102},
    {"splash_mud_shallow_in", 103},
    {"splash_mud_shallow_out", 104},
    {"pushblock_start", 105},
    {"pushblock_moving", 106},
    {"shoot", 107},
    {"punch_swipe", 108},
    {"punch_hit", 109},
    {"beepbeep", 110},
    {"whip_swish", 111},
    {"whip_hit", 112},
    {"whip_miss", 113},
    {"fallapart", 114},
    {"powerup_on", 115},
    {"powerup_loop", 116},
    {"powerup_off", 117},
    {"supercounter", 118},
    {"gunshot", 119},
    {"ricochet", 120},
    {"suit_change", 121},
    {"batarang_target", 122},
    {"batarang_target", 123},
    {"batarang_target_p1", 122},
    {"batarang_target_p2", 123},
    {"batarang_throw", 124},
    {"batarang_catch", 125},
    {"batarang_spin", 126},
    {"zipup_attach", 127},
    {"zipup_wind", 128},
    {"zipup_swing", 129},
    {"zipup_detach", 130},
    {"explode", 131},
    {"detonator_drop", 132},
    {"detonator_beep", 133},
    {"detonator_explode", 134},
    {"penguin_bomb", 135},
    {"penguin_bomb_detonate", 136},
    {"grabber_idle", 137},
    {"grabber_move", 138},
    {"grabber_down", 139},
    {"grabber_grab", 140},
    {"grabber_drop", 141},
    {"grabber_up", 142},
    {"grabber_magnetattach", 143},
    {"zipdown", 144},
    {"throw", 145},
    {"pickup", 146},
    {"lever_up", 147},
    {"lever_down", 148},
    {"trampoline_low", 149},
    {"trampoline_high", 150},
    {"supercarry_impact", 151},
    {"slide", 152},
    {"teleport_hatchopen", 153},
    {"teleport_hatchclose", 154},
    {"dig_spadein", 155},
    {"dig_spadeout", 156},
    {"sonar", 157},
    {"rideengine_idle", 158},
    {"rideengine_drive", 159},
    {"mechanic", 160},
    {"wheelie", 161},
    {"puzzlesimon", 162},
    {"puzzleright", 163},
    {"puzzlewrong", 164},
    {"puzzlecomplete", 165},
    {"puzzlecursor", 166},
    {"security_access_knock", 167},
    {"lady_scream", 168},
    {"blacksleep_enter", 169},
    {"blacksleep_leave", 170},
    {"glide", 171},
    {"attracto_target_start", 172},
    {"attracto_target_loop", 173},
    {"attracto_target_end", 174},
    {"attracto_target_collect", 175},
    {"attracto_deposit_plop", 176},
    {"attracto_deposit_loop", 177},
    {"underwater", 178},
    {"techno_operate", 179},
    {"glide_start_suit", 180},
    {"glide_end_suit", 181},
    {"glide_start_brolly", 182},
    {"glide_end_brolly", 183},
    {"icecube_loop", 184},
    {"icecube_smash", 185},
    {"mindcontrol_loop", 186},
    {"vehicle_manoeuvre", 187},
    {"vehicle_impact", 188},
    {"vehicle_dive", 189},
    {"levelselect_rollover", 191},
    {"levelselect_rolloff", 192},
    {"levelselect_radarbeep", 193},
    {"TVSTATIC_2S", 194},
    {"TVSTATIC_3S", 195},
    {"grabthrow", 196},
    {"skid", 197},
    {"sonar_smash", 198},
    {"mud_sink", 199},
    {"torpedo_fire", 200},
    {0, 0xffffffff},
};

i32 GameAudio_GetPlrSfxBits(void *object_ptr) {
    GameObject_s *object = (GameObject_s *)object_ptr;
    if (object != 0 && (object->b1fc & 0x80)) {
        return 1 << object->b24c;
    }
    return 0;
}

void GameAudio_Reset() {
    GameAudio = &GameAudio_Default;
    memset(&GameAudio_Default, 0, sizeof(GameAudio_Default));
    for (i32 i = 0; i < 201; ++i) {
        GameAudio_Default.sfx_ids[i] = -1;
    }
}

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32) {
    if (flags != 0) {
        if (flags == 1 || flags == 3) {
            nusound_special_positions[1] = *position;
            PlaySfxById(sfx_id, &nusound_special_positions[1]);
        }
        if (flags == 2 || flags == 3) {
            nusound_special_positions[2] = *position;
            PlaySfxById(sfx_id, &nusound_special_positions[2]);
        }
    } else {
        PlaySfxById(sfx_id, position);
    }
}

// from saga legoapi/audio/sfx.cpp
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume) {
    if ((u32)sfx <= 200) {
        GameAudio_PlaySfxById(GameAudio->sfx_ids[sfx], position, flags, volume);
    }
}

void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume) {
    if ((u32)sfx <= 200) {
        PlaySfxByIdAndSetVolume(GameAudio->sfx_ids[sfx], position, volume);
    }
}

i32 GameAudio_GetSfxId(i32 sfx) {
    if ((u32)sfx <= 200) {
        return GameAudio->sfx_ids[sfx];
    }
    return -1;
}

void AddSfxIdUnique0059f2d0(i32 sfx, i32 *list, i32 *count, i32 max) {
    i32 id;
    i32 i;
    if (sfx > -1 && list != 0 && count != 0 && *count < max) {
        id = GameAudio_GetSfxId(sfx);
        if (id != -1) {
            for (i = 0; i < *count; i++) {
                if (list[i] == id) {
                    return;
                }
            }
            list[*count] = id;
            (*count)++;
        }
    }
}

void GameAudio_SetActionMusicTimes(f32 initial_delay, f32 hold_time) {
    sticky_attack_timeout[0] = initial_delay;
    sticky_attack_timeout[1] = hold_time;
}

void legoSetMusicVolume(float v) {
    music_man.SetClassVolume(0x23, v);
}

void legoSetCutVolume(float v) {
    music_man.SetClassVolume(0x10, v);
}

f32 GameGetMusicVolume(OPTIONSSAVE_s *options) {
    f32 volume = (f32)options->music_volume / 10.0f;
    return volume * ((f32)options->master_volume / 10.0f);
}

f32 SetMusicVolumeFromOptions0059f3a0(OPTIONSSAVE_s *options) {
    f32 volume = GameGetMusicVolume(options);
    if (options->music_enabled == 0 && WORLD->current_level == TITLES_LDATA) {
        volume = 0.0f;
    }
    legoSetMusicVolume(volume);
    return volume;
}

f32 SetSfxVolumeFromOptions0059f410(OPTIONSSAVE_s *options) {
    f32 volume = (f32)options->sfx_volume / 10.0f;
    volume = volume * ((f32)options->master_volume / 10.0f);
    SetSfxGlobalF32(volume);
    legoSetCutVolume(options->master_volume * 0.85f / 10.0f);
    return volume;
}

void ResetLevSfx(WORLDINFO_s *world) {
    for (i32 i = 0; i < 0x40; i++) {
        world->level_sfx[i].id = -1;
    }
    world->level_sfx_count = 0;
}

void AddLevSfx(WORLDINFO_s *world, nuvec_s *position, char *name, i32 sfx) {
    if (sfx == -1) {
        if (name == 0) {
            return;
        }
        sfx = GetSfxId(name);
        if (sfx == -1) {
            return;
        }
    }
    i32 index;
    for (index = 0; index < world->level_sfx_count; index++) {
        if (world->level_sfx[index].id == sfx) {
            break;
        }
    }
    if (index < world->level_sfx_count) {
        if (world->level_sfx[index].references < 0xff) {
            world->level_sfx[index].references++;
        }
        return;
    }
    if (world->level_sfx_count < 64) {
        if (position != 0) {
            world->level_sfx[world->level_sfx_count].position = *position;
        } else {
            world->level_sfx[world->level_sfx_count].position = APIObjectZeroMomentumPC;
        }
        world->level_sfx[world->level_sfx_count].id = (i16)sfx;
        world->level_sfx[world->level_sfx_count].references = 1;
        world->level_sfx_count++;
    }
}

void ChatterSfx(GameObject_s *g, i32 a, float b) {
    if (chattersfxwait <= 0.0f && ParticlesPerSecond(2.0f, FRAMETIME) > 0 && g->b257 == 0 && g->character_context == -1) {
        if (a == last_chatter_sfx && b > 0.0f) {
            chattersfxwait = b;
            last_chatter_sfx = -1;
        } else {
            PlaySfxById(a, &g->collision_position);
            i32 random = qrand();
            last_chatter_sfx = a;
            chattersfxwait = (f32)random * (1.0f / 65535.0f) * 2.0f + 3.0f;
        }
    }
}

void LevChatterSfx(char *name, nuvec_s *position) {
    if (chattersfxwait <= 0.0f && qrand() < 0x400) {
        PlaySfx(name, position);
        i32 random = qrand();
        chattersfxwait = (f32)random * (1.0f / 65535.0f) * 2.0f + 3.0f;
    }
}

void EngineNoiseCode(GameObject_s *obj, i32 flag, i32 amount) {
    if ((WORLD->current_level->flags & 0x4e0) == 0) {
        GAMECHARACTERDATA_s *chr = obj->p54->game_character;
        i32 sfx = chr->sfx_engine;
        if (sfx != -1) {
            f32 target = (f32)amount;
            f32 lo;
            f32 rate;
            if ((chr->b14c & 0x20) != 0) {
                lo = 0.0f;
                rate = 2.0f;
            } else {
                lo = 0.5f;
                rate = 1.0f;
            }
            if (g_unk00ac9580 != 0 && obj->ground_flags == 0) {
                target = 1.0f;
            } else if (target > 1.0f) {
                target = 1.0f;
            }
            f32 cur = SeekLinearF(obj->f1228, target, FRAMETIME * rate);
            obj->f1228 = cur;
            f32 volume = (1.0f - lo) * cur + lo;
            f64 k = (f64)0.6f;
            if ((obj->b1fc & 0x80) == 0) {
                volume = volume * k;
            }
            f32 base = cur * (f64)0.4f + k;
            f32 fv = ((f64)obj->object_id / 63.0 * (f64)0.05f - (f64)0.025f) + base;
            f32 pitch = ((f32)qrand() * 1.5259021893143654e-05 * (f64)0.03f + (f64)0.985f) * fv;
            if ((g_unk0095f588 != -1 && obj->character_context == g_unk0095f588) || (g_unk00ac9580 != 0 && obj->ground_flags == 0)) {
                pitch = g_unk0095dd9c * pitch;
            }
            PlaySfxByIdAndSetVolumeAndPitch(sfx, &obj->collision_position, volume, pitch);
        }
        sfx = obj->p54->game_character->sfx_siren;
        if (sfx != -1 && flag == 0 && GameTimer.time_elapsed != 0.0f) {
            PlaySfxById(sfx, &obj->collision_position);
        }
    }
}

void PlayJumpSfx(GameObject_s *object_, i32 type) {
    GameObject_s *object = object_;
    i32 sfx;
    const u32 flags = object->p54->model_flags;
    if ((flags & 0x40) != 0) {
        sfx = GameAudio->sfx_ids[1];
    } else if ((flags & 8) != 0) {
        switch (type) {
            case 0:
                sfx = GameAudio->sfx_ids[2];
                break;
            case 1:
                sfx = GameAudio->sfx_ids[3];
                break;
            case 3:
                sfx = GameAudio->sfx_ids[4];
                break;
            case 4:
                sfx = GameAudio->sfx_ids[5];
                break;
            case 2:
                sfx = GameAudio->sfx_ids[6];
                break;
            default:
                return;
        }
    } else {
        sfx = GameAudio->sfx_ids[0];
    }
    if (sfx != -1) {
        if ((object->b1fc & 0x80) == 0 && (object->flags140c & 0x80000000) == 0) {
            PlaySfxByIdAndSetVolume(sfx, &object->lower_position, 0.5f);
        } else {
            PlaySfxById(sfx, &object->lower_position);
        }
    }
}

void PlayLandSfx(GameObject_s *object, i32 type, i32 unk) {
    i32 sfx;
    if (type == -1) {
        return;
    }
    if (type == 1) {
        if (object->p54->game_character->sfx_land_lunge != -1) {
            if ((object->p54->game_character->flags13c & 0x800000) && object->p54->game_character->sfx_land_slam != -1) {
                PlaySfxById(object->p54->game_character->sfx_land_slam, &object->lower_position);
            }
            sfx = object->p54->game_character->sfx_land_lunge;
        } else {
            if ((object->p54->model_flags & 8) == 0) {
                return;
            }
            sfx = GameAudio->sfx_ids[11];
        }
    } else if (type == 2) {
        if (object->p54->game_character->sfx_land_slam == -1) {
            return;
        }
        sfx = object->p54->game_character->sfx_land_slam;
    } else if (type == 3) {
        sfx = GameAudio->sfx_ids[13];
    } else if (type == 4) {
        if (object->p54->game_character->sfx_land_combatroll != -1) {
            sfx = object->p54->game_character->sfx_land_lunge;
        } else {
            sfx = GameAudio->sfx_ids[14];
        }
    } else {
        if (object->is_underwater != 0 || object->intersects_water != 0) {
            return;
        }
        i32 alternate = WorldInfo_CurrentlyActive()->current_level->flags & 0x1000;
        if (object->p54->model_flags & 0x10) {
            if (alternate != 0) {
                sfx = GameAudio->sfx_ids[10];
            } else {
                sfx = GameAudio->sfx_ids[9];
            }
        } else {
            if (type != 0) {
                return;
            }
            if (alternate != 0) {
                sfx = GameAudio->sfx_ids[8];
            } else if (object->p54->game_character->sfx_land_normal != -1) {
                sfx = object->p54->game_character->sfx_land_normal;
            } else {
                sfx = GameAudio->sfx_ids[7];
            }
        }
    }
    if (sfx != -1) {
        if ((object->b1fc & 0x80) || (object->flags140c & 0x80000000)) {
            PlaySfxById(sfx, &object->lower_position);
        } else {
            PlaySfxByIdAndSetVolume(sfx, &object->lower_position, 0.5f);
        }
    }
}

void PlayFootStepSfx(GameObject_s *object_) {
    GameObject_s *object = object_;
    i32 on_platform;
    i32 sound;
    i32 alternate;
    i32 result;
    i32 (*override_footstep)(GameObject_s *, i32);
    CHARACTERANIM_s *config;

    sound = -1;
    if ((g_unk0095f494 != -1 && object->character_context == g_unk0095f494) ||
        (g_unk0095f48c != -1 && object->character_context == g_unk0095f48c)) {
        if (object->b9dd == 5) {
            sound = GameAudio->sfx_ids[25];
            NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 2, 0);
        } else {
            sound = GameAudio->sfx_ids[27];
        }
    } else if (g_unk0095f574 != -1 && object->character_context == g_unk0095f574) {
        sound = GameAudio->sfx_ids[28];
    } else if (g_unk0095f4ec != -1 && object->character_context == g_unk0095f4ec) {
        if ((object->p54->game_character->flags13c & 0x80000) != 0) {
            sound = GameAudio->sfx_ids[29];
        } else {
            sound = GameAudio->sfx_ids[30];
        }
    }
    if (sound == -1) {
        if (object->s15b8 != -1 || object->supporting_platform_id != -1 ||
            (object->surface != -1 && (((FSClimb *)ClimbTypes)[object->surface].flags & 2) != 0)) {
            on_platform = 1;
        } else {
            on_platform = 0;
        }
        if ((u8)object->ground_layer == 6 && GameAudio->sfx_ids[26] != -1) {
            sound = GameAudio->sfx_ids[26];
        } else if (object->p54->game_character->sfx_footstep != 0xffff) {
            sound = (i16)object->p54->game_character->sfx_footstep;
        } else if ((override_footstep = GameAudio->override_footstep_fn) != 0 && (result = override_footstep(object_, on_platform)) != -1) {
            sound = result;
        } else if (object->is_underwater == 0 && object->intersects_water == 0) {
            alternate = WorldInfo_CurrentlyActive()->current_level->flags & 0x1000;
            if (object->p1144 != 0 && (object->p1144->flags14 & 0x40) != 0) {
                if (alternate) {
                    sound = GameAudio->sfx_ids[25];
                } else {
                    sound = GameAudio->sfx_ids[24];
                }
            } else if ((object->p54->model_flags & 0x10) != 0) {
                if (alternate) {
                    sound = GameAudio->sfx_ids[18];
                } else {
                    sound = GameAudio->sfx_ids[17];
                }
            } else if ((object->p54->model_flags & 0x40000000) != 0) {
                sound = GameAudio->sfx_ids[21];
            } else if (alternate) {
                sound = GameAudio->sfx_ids[16];
            } else {
                sound = GameAudio->sfx_ids[15];
            }
        } else {
            sound = GameAudio->sfx_ids[19];
        }
    }
    if (sound != -1) {
        if ((object->flags1fc & 0x80) != 0 || (object->flags140c & 0x80000000) != 0) {
            PlaySfxById(sound, &object->lower_position);
        } else {
            PlaySfxByIdAndSetVolume(sound, &object->lower_position, 0.5f);
        }
    }
    if (object->anim_blending == 0 && (u16)object->animation_index != 0xffff) {
        config = object->p50->animation_configs[(i16)(u16)object->animation_index];
        if (config != 0) {
            if ((config->flags & 0x1000) != 0) {
                GameCam_Judder(GameCam, -0.25f, 0, &object->collision_position);
                NewRumbleAllPlayers(0.125f, 0.0f, 1, 0);
            } else if ((config->flags & 0x2000) != 0 && VehicleArea == 0) {
                GameCam_NewShake(GameCam, 0.5f, 0.5f, 1.0f);
                NewRumbleAllPlayers(0.125f, 0.0f, 2, 0);
            }
        }
    }
    if ((*(void (*(*))(void *)) & g_unk00a94da8) != 0) {
        (*(void (*(*))(void *)) & g_unk00a94da8)(object);
    }
}

void PlayGruntSfx(GameObject_s *object) {
    if ((object->b1fc & 0x80) || (object->flags140c & 0x80000000) || object->b254) {
        CHARACTERDATA *character = object->p54;
        GAMECHARACTERDATA_s *game_character = character->game_character;
        i16 configured_sfx = game_character->sfx_grunt;
        i32 sfx;
        if (configured_sfx != -1 && ((game_character->flags13c & 0x20000) || !(object->flags1414 & 0x4000)) &&
            (!(game_character->flags13c & 0x20000) || (object->flags1414 & 0x4000))) {
            sfx = configured_sfx;
        } else if (character->model_flags & 0x40000000) {
            sfx = GameAudio->sfx_ids[31];
        } else {
            if ((character->model_flags & 0x4002010) || (game_character->flags14c & 0x400)) {
                return;
            }
            if (object->flags1414 & 0x4000) {
                sfx = GameAudio->sfx_ids[32];
            } else {
                sfx = GameAudio->sfx_ids[33];
            }
        }
        if (sfx != -1) {
            PlaySfxById(sfx, &object->collision_position);
        }
    }
}

void PlayHurtSfx(GameObject_s *object) {
    if ((object->b1fc & 0x80) || (object->flags140c & 0x80000000) || object->b254) {
        CHARACTERDATA *character = object->p54;
        GAMECHARACTERDATA_s *game_character = character->game_character;
        i16 configured_sfx = game_character->sfx_hurt;
        i32 sfx;
        if (configured_sfx != -1 && ((game_character->flags13c & 0x20000) || !(object->flags1414 & 0x4000)) &&
            (!(game_character->flags13c & 0x20000) || (object->flags1414 & 0x4000))) {
            sfx = configured_sfx;
        } else if (character->model_flags & 0x40000000) {
            sfx = GameAudio->sfx_ids[34];
        } else {
            if ((character->model_flags & 0x4002010) || (game_character->flags14c & 0x400)) {
                goto extra;
            }
            if (object->flags1414 & 0x4000) {
                sfx = GameAudio->sfx_ids[35];
            } else {
                sfx = GameAudio->sfx_ids[36];
            }
        }
        if (sfx != -1) {
            PlaySfxById(sfx, &object->collision_position);
        }
    extra:
        if (ExtraHurtSfxFn != 0) {
            ExtraHurtSfxFn(object);
        }
    }
}

i32 PlayDoomedSfx(GameObject_s *object) {
    if ((object->b1fc & 0x80) || (object->flags140c & 0x80000000) || object->b254) {
        GAMECHARACTERDATA_s *game_character = object->p54->game_character;
        i16 configured_sfx = game_character->sfx_doomed;
        if (configured_sfx != -1 && ((game_character->flags13c & 0x20000) || !(object->flags1414 & 0x4000)) &&
            (!(game_character->flags13c & 0x20000) || (object->flags1414 & 0x4000))) {
            PlaySfxById(configured_sfx, &object->collision_position);
            return 1;
        }
    }
    return 0;
}

void PlayDieSfx(GameObject_s *object) {
    if ((object->b1fc & 0x80) || (object->flags140c & 0x80000000) || object->b254) {
        CHARACTERDATA *character = object->p54;
        GAMECHARACTERDATA_s *game_character = character->game_character;
        i16 configured_sfx = game_character->sfx_die;
        i32 sfx;
        if (configured_sfx != -1 && ((game_character->flags13c & 0x20000) || !(object->flags1414 & 0x4000)) &&
            (!(game_character->flags13c & 0x20000) || (object->flags1414 & 0x4000))) {
            sfx = configured_sfx;
        } else if (game_character->flags13c & 0x800) {
            sfx = GameAudio->sfx_ids[37];
        } else if (character->model_flags & 0x2000) {
            if (game_character->flags14c & 0x4000) {
                sfx = GameAudio->sfx_ids[38];
            } else if (game_character->flags14c & 0x2000) {
                sfx = GameAudio->sfx_ids[39];
            } else {
                sfx = GameAudio->sfx_ids[37];
            }
        } else if (character->model_flags & 0x4000000) {
            sfx = GameAudio->sfx_ids[40];
        } else if (character->model_flags & 0x10) {
            sfx = GameAudio->sfx_ids[41];
        } else if (character->model_flags & 0x40000000) {
            sfx = GameAudio->sfx_ids[42];
        } else {
            if (game_character->flags14c & 0x400) {
                goto extra;
            }
            if (object->flags1414 & 0x4000) {
                sfx = GameAudio->sfx_ids[43];
            } else {
                sfx = GameAudio->sfx_ids[44];
            }
        }
        if (sfx != -1) {
            PlaySfxById(sfx, &object->collision_position);
        }
    extra:
        if (ExtraDieSfxFn != 0) {
            ExtraDieSfxFn(object);
        }
    }
}

void FUN_005a01e0(GameObject_s *obj) {
    u8 player = (u8)obj->b24c;
    i32 mask;
    if (player == 0 || player == 1) {
        mask = 1 << player;
    } else {
        mask = 0;
    }
    if (obj->p1158 != 0 && (u16)obj->character_id == id_CROCODILE) {
        mask = 0;
    }
    if ((f64)qrand() * 1.5259021893143654e-05 > 0.5) {
        mask = 0;
    }
    if (g_unk0095f4ac != -1 && obj->character_context == g_unk0095f4ac && (AnimFlags(obj->p50, obj->context_animation) & 0x1000000)) {
        GameAudio_PlaySfxById(GameAudio->sfx_ids[111], &obj->collision_position, mask, 0);
        return;
    }
    u16 id = (u16)obj->p54->game_character->sfx_punch;
    if (id != 0xffff) {
        GameAudio_PlaySfxById((i16)id, &obj->collision_position, mask, 0);
    } else {
        GameAudio_PlaySfxById(GameAudio->sfx_ids[108], &obj->collision_position, mask, 0);
    }
}

void PlaySabreSfx(i32 sfx_id, GameObject_s *obj, nuvec_s *position, i32 unused) {
    u8 player = (u8)obj->b24c;
    u32 mask = 0;
    if (player == 0xff) {
        if (WORLD->rooms_visible_ptr[obj->room] == 0) {
            return;
        }
    }
    if (obj->b1fc & 0x80) {
        mask = 1 << player;
    }
    if (sfx_id != -1) {
        if (position == 0) {
            position = &obj->collision_position;
        }
        PlaySfxById(sfx_id, position);
        return;
    }
    i16 s = obj->p54->game_character->sfx_sabre;
    if (s != -1) {
        GameAudio_PlaySfxById(s, &obj->collision_position, mask, 1);
        return;
    }
    PlaySfxById(GameAudio->sfx_ids[85], &obj->collision_position);
}

void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx_count) {
    if (sfx_ids != 0 && sfx_count != 0 && *sfx_count < max_sfx_count) {
        i32 sfx_id = GetSfxId(sfx_name);
        if (sfx_id != -1) {
            for (i32 i = 0; i < *sfx_count; i++) {
                if (sfx_ids[i] == sfx_id) {
                    return;
                }
            }
            sfx_ids[*sfx_count] = sfx_id;
            ++*sfx_count;
        }
    }
}

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    if (sfx_id != -1 && sfx_ids != 0 && sfx_count != 0 && *sfx_count < max_sfx) {
        for (i32 index = 0; index < *sfx_count; ++index) {
            if (sfx_ids[index] == sfx_id) {
                return;
            }
        }
        sfx_ids[*sfx_count] = sfx_id;
        ++*sfx_count;
    }
}

void UpdateLevelSfx(WORLDINFO_s *world, i32 paused) {
    i32 (*check_reverb)(void);
    SfxBitsRestore(CurrentSFXTAB);
    if (paused == 0 && (check_reverb = GameAudio->check_reverb_fn) != 0 && check_reverb() != 0) {
        NuSound3SetReverb(1);
    } else {
        NuSound3SetReverb(0);
        if (paused != 0) {
            return;
        }
    }
    if (CUTSTOPGAME == 0 && world->current_level->sfx_ambient != -1) {
        GameAudio_PlaySfxById(world->current_level->sfx_ambient, 0, 0, 0);
    }
}

void TickTockSfx(void) {
    if (ticktock != 0) {
        PlaySfxById(GameAudio->sfx_ids[45], NULL);
        ticktock = 0;
    } else {
        PlaySfxById(GameAudio->sfx_ids[46], NULL);
        ticktock = 1;
    }
}

static __declspec(noinline) void RepeatSfxClear(RepeatSfx *entry) {
    memset(entry, 0, sizeof(RepeatSfx));
    entry->state = 0;
}

void ResetRepeatSfx(void) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        RepeatSfxClear(0);
    }
    memset(repsfxtab, 0, sizeof(repsfxtab));
    repsfxcount = 0;
    for (i32 i = 0; i < 32; i++) {
        repsfxtab->sfx_id = -1;
    }
}

void PlayRepeatSfx(char *name, i32 sfx_id, f32 initial_delay, char play_count, f32 interval, nuvec_s *position) {
    if (play_count == 1 && initial_delay == 0.0f) {
        if (sfx_id != -1) {
            PlaySfxById(sfx_id, position);
        } else {
            PlaySfx(name, position);
        }
        return;
    }

    if (initial_delay > 0.0f) {
        repsfxtab[repsfxcount].state = 1;
    } else {
        repsfxtab[repsfxcount].state = 2;
    }

    if (sfx_id == -1) {
        sfx_id = GetSfxId(name);
    }

    repsfxtab[repsfxcount].sfx_id = (i16)sfx_id;
    repsfxtab[repsfxcount].timer = initial_delay;
    repsfxtab[repsfxcount].plays_remaining = play_count;
    repsfxtab[repsfxcount].interval = interval;
    repsfxtab[repsfxcount].position = position;
    repsfxcount = (repsfxcount + 1) & 31;
}

void UpdateRepeatSfx(void) {
    RepeatSfx *repeat = repsfxtab;
    for (i32 i = 0; i < 32; i++, repeat++) {
        switch (repeat->state) {
            case 1:
                if (repeat->timer > 0.0f) {
                    repeat->timer -= FRAMETIME;
                } else {
                    repeat->state = 2;
                }
                break;
            case 2:
                PlaySfxById(repeat->sfx_id, repeat->position);
                repeat->plays_remaining--;
                if (repeat->plays_remaining > 0) {
                    repeat->timer = repeat->interval;
                    repeat->state = 3;
                } else {
                    memset(repeat, 0, sizeof(*repeat));
                    repeat->state = 0;
                }
                break;
            case 3:
                if (repeat->timer > 0.0f) {
                    repeat->timer -= FRAMETIME;
                } else {
                    repeat->state = 2;
                }
                break;
        }
    }
}

void SetDefaultAudioOptions005a06e0(i32 a, OPTIONSSAVE_s *options) {
    i32 (*fn)(i32);
    options->sfx_volume = 8;
    options->music_volume = 6;
    if ((fn = g_unk00a94d90) == 0 || fn(a) == 0) {
        if (VehicleArea != 0) {
            g_nuSoundFadeStart = 10.0f;
            g_unk0094daa8 = 80.0f;
        } else {
            g_nuSoundFadeStart = 2.0f;
            g_unk0094daa8 = 15.0f;
        }
    }
    SetSfxVolumeFromOptions0059f410(options);
    SetMusicVolumeFromOptions0059f3a0(options);
}

void NewAreaMusicChanges(void) {
    BeenAttacked = 0;
}

extern "C" char *audio_ps2_music_ext;

i32 ActionFromQuiet(i32 idx) {
    if (idx != -1) {
        i16 *tab = ActionPairTab;
        for (i32 entry = 0; tab[entry * 14] != -1; entry++) {
            if (tab[entry * 14] == idx) {
                return tab[entry * 14 + 1];
            }
        }
    }
    return -1;
}

i32 AmbientFromQuiet(i32 idx) {
    if (idx != -1) {
        i16 *tab = AmbientPairTab;
        for (i32 entry = 0; tab[entry * 2] != -1; entry++) {
            if (tab[entry * 2] == idx) {
                return tab[entry * 2 + 1];
            }
        }
    }
    return -1;
}

nusound_filename_info_s *ConfigureMusic(char *file, VARIPTR *bufferStart, VARIPTR *bufferEnd) {
    nusound_filename_info_s *finfo;

    music_man.Initialise("audio\\music.cfg", 0, bufferStart, *bufferEnd);
    music_man.GetSoundFiles(&finfo, 0);

    audio_ps2_music_ext = ".mib";

    u8 *p = (u8 *)((bufferStart->addr + 3) & ~3);
    *(i32 *)p = 0;
    p += 0x1c;
    *(i16 *)p = -1;
    ActionPairTab = (i16 *)p;
    p += 0x1c;
    *(i16 *)p = -1;
    AmbientPairTab = (i16 *)p;
    p += 4;
    bufferStart->void_ptr = p;

    return finfo;
}

struct Unk5a0880Obj {
    char pad0[0x64];
    u32 flags;
    char pad68[0x130 - 0x68];
    i32 s0;
    i32 pad134;
    i32 s1;
    i32 pad13c;
    i32 s2;
};

extern LEVELDATA_s *CREDITS_LDATA;

static void GetMusicHandles(Unk5a0880Obj *o, i32 **a, i32 **b, i32 **c, i32 flag) {
    if (o != 0) {
        if (o == ((Unk5a0880Obj *)TITLES_LDATA) && flag == 0) {
            if (TitleSeqTracks[0] != -1 || TitleSeqTracks[2] != -1 || TitleSeqTracks[4] != -1) {
                *a = &TitleSeqTracks[0];
                *b = &TitleSeqTracks[2];
                *c = &TitleSeqTracks[4];
                return;
            }
        }
        if ((o->flags & 0xe2) == 2 || (o->flags & 0x400) != 0 || o == ((Unk5a0880Obj *)TITLES_LDATA) ||
            o == (Unk5a0880Obj *)CREDITS_LDATA) {
            if (o->s0 != -1 || o->s1 != -1 || o->s2 != -1) {
                *a = &o->s0;
                *b = &o->s1;
                *c = &o->s2;
                return;
            }
        }
    }
    *a = &g_unk0095dd7c[0];
    *b = &g_unk0095dd7c[2];
    *c = &g_unk0095dd7c[4];
}

extern "C" i32 NOMUSIC;

struct Unk5a0940Flag {
    char pad0[7];
    char on;
};

void GamePlayMusic(Unk5a0880Obj *o, i32 same, Unk5a0940Flag *f, i32 flag) {
    i32 other = g_unk00a94aac;
    i32 music_other;
    i32 *a;
    i32 *b;
    i32 *c;

    g_unk0095ddb8 = g_unk0095ddb4;
    g_unk00a94aac = 0;
    if (g_unk00a27b4c != 0 || NOMUSIC != 0) {
        return;
    }
    if (g_unk00a94d9c != 0) {
        music_other = g_unk00a94d9c();
    } else {
        music_other = 0;
    }
    g_unk00a94aac = music_other;
    if (same != 0) {
        if (music_other == other) {
            return;
        }
    } else {
        g_unk00a94d98 = 0.0f;
        g_unk00a94d94 = g_unk00a94ab4;
    }

    GetMusicHandles(o, &a, &b, &c, flag);
    music_man.SelectTrackByHandle(1, a[g_unk00a94aac]);
    music_man.SelectTrackByHandle(2, b[g_unk00a94aac]);
    music_man.SelectTrackByHandle(0x20, c[g_unk00a94aac]);

    if (f->on == 0) {
        music_man.PlayTrack(0x20);
        return;
    }
    if (g_unk00a94d94 != 0) {
        if (music_man.GetTrackHandle(2, 0) != -1) {
            music_man.PlayTrack(2);
        } else if (music_man.GetTrackHandle(1, 0) != -1) {
            music_man.PlayTrack(1);
        } else {
            music_man.PlayTrack(0x20);
        }
    } else {
        if (music_man.GetTrackHandle(1, 0) != -1) {
            music_man.PlayTrack(1);
        } else if (music_man.GetTrackHandle(2, 0) != -1) {
            music_man.PlayTrack(2);
        } else {
            music_man.PlayTrack(0x20);
        }
    }
}

struct MusicPlayer005a0ad0 {
    u8 pad0[0x257];
    u8 dead; // 0x257
    u8 pad258[0x364 - 0x258];
    MusicPlayer005a0ad0 *nearest_opponent; // 0x364
    f32 nearest_opponent_metric;           // 0x368
    u8 pad36c[0x374 - 0x36c];
    MusicPlayer005a0ad0 *opponent; // 0x374
};

struct MusicCutInfo005a0ad0 {
    u8 pad0[0xf4];
    i16 skip_level; // 0xf4
};

struct MusicLevel005a0ad0 {
    u8 pad0[0x64];
    u32 flags; // 0x64
    u8 pad68[0x150 - 0x68];
};

struct MusicOptions005a0ad0 {
    u8 pad0[7];
    u8 music_enabled; // 7
};

extern i32 g_unk009cba68;
struct GameObject_s;
extern GameObject_s *Player[8];
extern i32 Paused;
struct CUTINFO_s;
extern CUTINFO_s *g_unk00aca71c;
extern LEVELDATA_s *LDataList;

i32 Cheat_PowerUpActive(i32 index);
void __fastcall NuMusic_Process_005380d0(NuMusic *music, f32 delta);

i32 CheckMusicSwapInstant(void) {
    return 0;
}

// from saga-pc ProcessMusicChanges (legoapi/audio.cpp)
void ProcessMusicChanges(Unk5a0880Obj *level, MusicOptions005a0ad0 *options) {
    i32 *a;
    i32 *c;
    i32 *b;
    if (g_unk00a94da0 != 0) {
        g_unk00a94ab4 = g_unk00a94da0();
    } else if (g_unk009cba68 != 0) {
        g_unk00a94ab4 = 1;
    } else if (Cheat_PowerUpActive(-1) != 0) {
        g_unk00a94ab4 = 1;
    } else if (((MusicPlayer005a0ad0 *)Player[0]) != 0 && (((MusicPlayer005a0ad0 *)Player[0])->opponent != 0 ||
                                                           (((MusicPlayer005a0ad0 *)Player[0])->nearest_opponent != 0 &&
                                                            ((MusicPlayer005a0ad0 *)Player[0])->nearest_opponent->dead == 0 &&
                                                            ((MusicPlayer005a0ad0 *)Player[0])->nearest_opponent_metric < 3.0f))) {
        g_unk00a94ab4 = 1;
    } else if (((MusicPlayer005a0ad0 *)Player[1]) != 0 && (((MusicPlayer005a0ad0 *)Player[1])->opponent != 0 ||
                                                           (((MusicPlayer005a0ad0 *)Player[1])->nearest_opponent != 0 &&
                                                            ((MusicPlayer005a0ad0 *)Player[1])->nearest_opponent->dead == 0 &&
                                                            ((MusicPlayer005a0ad0 *)Player[1])->nearest_opponent_metric < 3.0f))) {
        g_unk00a94ab4 = 1;
    } else {
        g_unk00a94ab4 = 0;
    }
    if (g_unk00a94d9c != 0) {
        g_unk00a94aac = g_unk00a94d9c();
    } else {
        g_unk00a94aac = 0;
    }
    if (Paused == 0 && g_unk00a94d98 > 0.0f) {
        g_unk00a94d98 -= FRAMETIME;
    }
    if (g_unk00a94d94 != g_unk00a94ab4 && g_unk00a94d98 <= 0.0f) {
        g_unk00a94d94 = g_unk00a94ab4;
        g_unk00a94d98 = sticky_attack_timeout[g_unk00a94ab4];
    }
    if ((MusicCutInfo005a0ad0 *)g_unk00aca71c != 0) {
        MusicCutInfo005a0ad0 *cut = (MusicCutInfo005a0ad0 *)g_unk00aca71c;
        if (cut->skip_level != -1 && (LDataList[cut->skip_level].flags & 1) != 0) {
            level = (Unk5a0880Obj *)&LDataList[cut->skip_level];
        }
    }
    GetMusicHandles(level, &a, &b, &c, 0);
    music_man.SelectTrackByHandle(1, a[g_unk00a94aac]);
    music_man.SelectTrackByHandle(2, b[g_unk00a94aac]);
    music_man.SelectTrackByHandle(0x20, c[g_unk00a94aac]);
    if (options->music_enabled == 0) {
        music_man.PlayTrack(0x20);
    } else if (g_unk00a94d94 != 0) {
        if (music_man.GetTrackHandle(2, 0) != -1) {
            music_man.PlayTrack(2);
        } else if (music_man.GetTrackHandle(1, 0) != -1) {
            music_man.PlayTrack(1);
        } else {
            music_man.PlayTrack(0x20);
        }
    } else {
        if (music_man.GetTrackHandle(1, 0) != -1) {
            music_man.PlayTrack(1);
        } else if (music_man.GetTrackHandle(2, 0) != -1) {
            music_man.PlayTrack(2);
        } else {
            music_man.PlayTrack(0x20);
        }
    }
    NuMusic_Process_005380d0(&music_man, FRAMETIME);
}

void MusicClearAll(void) {
    g_unk00a94d98 = 0.0f;
    g_unk00a948f4 = 0.0f;
    g_unk00a948e8 = 0;
    g_unk00a94ab4 = 0;
    g_unk0095ddac = -1;
    g_unk00a94ab0 = 0;
    g_unk00a948ec = 0;
    g_unk00a94dbc = 0;
    g_unk00a94aa8 = 0;
    g_unk00a94904 = 0;
    g_unk0095ddb0 = 1;
    g_unk00a948f8 = 0;
    g_unk0095ddb4 = -1;
}

void Unk_005a0e00(void) {
}

void Unk_005a0e10(void) {
}

struct NuFParView005a0e20 {
    char pad0[0x910];
    char *word_buf;
};

struct GameAudioView005a0e20 {
    i32 a;
    i32 b;
    i16 sfx[201];
};

extern "C" nufpar_s *NuFParCreate(char *filename);
extern "C" i32 NuFParGetLine(nufpar_s *p);
extern "C" i32 NuFParGetWord(nufpar_s *p);
extern "C" void NuFParDestroy(nufpar_s *p);
void MenuRegisterSoundFX(i32 a, i32 b, i32 c, i32 d);

void LoadGameAudioSfx(char *filename, i32 a, i32 b) {
    char buf[64];
    (*(GameAudioView005a0e20 **)&GameAudio) = (GameAudioView005a0e20 *)&GameAudio_Default;
    memset((GameAudioView005a0e20 *)&GameAudio_Default, 0, 0x19c);
    for (i32 i = 0; i < 201; i++) {
        (*(GameAudioView005a0e20 *)&GameAudio_Default).sfx[i] = -1;
    }
    (*(GameAudioView005a0e20 *)&GameAudio_Default).a = a;
    (*(GameAudioView005a0e20 *)&GameAudio_Default).b = b;
    NuFParView005a0e20 *p = (NuFParView005a0e20 *)NuFParCreate(filename);
    if (p != 0) {
        while (NuFParGetLine((nufpar_s *)p)) {
            if (NuFParGetWord((nufpar_s *)p)) {
                NuStrCpy(buf, p->word_buf);
                if (NuFParGetWord((nufpar_s *)p)) {
                    GetSfxId(p->word_buf);
                    for (SfxNamePair005a0e20 *e = g_sfxNames005a0e20; e->name != 0; e++) {
                        if (NuStrICmp(buf, e->name) == 0) {
                            u32 idx = e->idx;
                            if (idx <= 200) {
                                (*(GameAudioView005a0e20 **)&GameAudio)->sfx[idx] = GetSfxId(p->word_buf);
                            }
                        }
                    }
                }
            }
        }
        NuFParDestroy((nufpar_s *)p);
    }
    MenuRegisterSoundFX((*(GameAudioView005a0e20 **)&GameAudio)->sfx[66], (*(GameAudioView005a0e20 **)&GameAudio)->sfx[67],
                        (*(GameAudioView005a0e20 **)&GameAudio)->sfx[68], (*(GameAudioView005a0e20 **)&GameAudio)->sfx[69]);
}
