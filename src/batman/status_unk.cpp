// batman/, file unknown: Status_LoadVec and this TU's header statics. The
// status screen stages from 0x0047e790 are in unk_004782f0.cpp.

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

struct IndexEntryView {
    char *name;
    i32 *idx;
};

// -1, the id of a spline type that is not registered.
extern i32 g_unk0096696c;

// Its destructor does nothing. Only its atexit registration is left, so its
// type and place in memory are unknown.
struct Unk_0084ba40 {
    ~Unk_0084ba40() {
    }
};

static Unk_0084ba40 g_unk0084ba40;

// Spline type ids, unset until edSpline_RegisterSplineTypes runs.
i32 g_flockBatmanSplineType = g_unk0096696c;
i32 g_climbBatmanSplineType = g_unk0096696c;
i32 g_pushObstacleBatmanSplineType = g_unk0096696c;
i32 g_penguinBombSplineType = g_unk0096696c;

IndexEntryView dat_0093c674[5] = {
    {"flock_batman", &g_flockBatmanSplineType},
    {"climb_batman", &g_climbBatmanSplineType},
    {"pushobstacle_batman", &g_pushObstacleBatmanSplineType},
    {"penguin_bomb", &g_penguinBombSplineType},
    {0, 0},
};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
extern i32 dat_00ad0fd0;
extern i32 g_unk00ad0fd4;
extern i32 g_unk00ad0fd8;
extern i32 g_unk00ad0fdc;
void edSpline_RegisterSplineTypes(struct IndexEntryView *entries);

static void Unk_00478190(void);

void Status_LoadVec(void) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        Unk_00478190();
    }
    edSpline_RegisterSplineTypes(dat_0093c674);
    g_unk00ad0fdc = g_climbBatmanSplineType;
    dat_00ad0fd0 = g_flockBatmanSplineType;
    g_unk00ad0fd8 = g_pushObstacleBatmanSplineType;
    g_unk00ad0fd4 = g_penguinBombSplineType;
}

static void Unk_00478190(void) {
}
