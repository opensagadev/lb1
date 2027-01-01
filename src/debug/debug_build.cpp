// Only the Debug build has this folder (make Debug; docs/toolchain.md, "trying the game"). This file starts play_runtime.c: where
// its log, its recording and the time limit come from, the names of the functions, and its place in front of NuFrameEnd.
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/nuapi_unk.h"
#include "play_runtime.h"

#include <intrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern WORLDINFO_s *WORLD;
i32 GetMenuID();

// The game's own NuFrameEnd: debug() in tools/joined.py gives it this name, so that its callers get the one below
f32 NuFrameEndOfGame(void);

f32 NuFrameEnd(void) {
    lb1_frame((DWORD)_ReturnAddress());
    return NuFrameEndOfGame();
}

// The functions that call NuFrameEnd, and where the original has them. A recording says by that address which of them ran a
// frame, so one made with tools/play/hybrid.py's exe also plays in this one, and the other way round
static const struct {
    const char *name;
    DWORD address;
} frame_loops[] = {
    {"?FUN_004ac000@@YAXXZ", 0x004ac000}, {"?Batte_main@@YAHHPAPAD@Z", 0x004b01d0},     {"?FUN_004f84b0@@YAXXZ", 0x004f84b0},
    {"?FinishLoop@@YAXH@Z", 0x005a6030},  {"?FadeLoop@@YAXPADHMP6AXM@Z@Z", 0x005a6130},
};

static Play play;

typedef DWORD(WINAPI *Undecorate)(const char *name, char *out, DWORD size, DWORD flags);

static int __cdecl ByAddress(const void *a, const void *b) {
    DWORD x = ((const Range *)a)->lo, y = ((const Range *)b)->lo;
    return x < y ? -1 : x > y;
}

// The functions in the linker's map, which has to be beside the program. Without it a log has addresses only
static void ReadMap(const char *path) {
    FILE *file = fopen(path, "r");
    HMODULE library = LoadLibraryA("dbghelp.dll");
    Undecorate undecorate = library ? (Undecorate)GetProcAddress(library, "UnDecorateSymbolName") : NULL;
    Range *ranges = NULL;
    DWORD count = 0, room = 0, kept = 0, i;
    static char line[4096], name[4096], shown[1024];

    if (!file) {
        return;
    }
    while (fgets(line, sizeof line, file)) {
        unsigned int segment, offset, address;
        char kind;
        // " 0001:00000010       ?name@@YAXXZ               00401010 f   object.obj": f says that it is a function
        if (sscanf(line, " %x:%x %4095s %x %c", &segment, &offset, name, &address, &kind) != 5 || kind != 'f') {
            continue;
        }
        if (count == room) {
            room = room ? room * 2 : 0x8000;
            ranges = (Range *)realloc(ranges, room * sizeof *ranges);
        }
        ranges[count].lo = address;
        ranges[count].id = address;
        for (i = 0; i < sizeof frame_loops / sizeof *frame_loops; i++) {
            if (strcmp(name, frame_loops[i].name) == 0) {
                ranges[count].id = frame_loops[i].address;
            }
        }
        // 0x1000: UNDNAME_NAME_ONLY
        ranges[count].text =
            _strdup(*name == '?' && name[1] != '?' && undecorate && undecorate(name, shown, sizeof shown, 0x1000) ? shown : name);
        count++;
    }
    fclose(file);
    qsort(ranges, count, sizeof *ranges, ByAddress);
    for (i = 0; i < count; i++) { // the linker gives equal functions one address
        if (!kept || ranges[i].lo != ranges[kept - 1].lo) {
            ranges[kept++] = ranges[i];
        }
    }
    for (i = 0; i < kept; i++) {
        ranges[i].hi = i + 1 < kept ? ranges[i + 1].lo : ranges[i].lo + 0x1000;
    }
    play.ranges = ranges;
    play.nranges = kept;
}

// The path in an environment variable, or else that of the program with another ending
static const char *PathOf(const char *variable, const char *ending) {
    char path[MAX_PATH + 8];
    const char *given = getenv(variable);
    if (given && *given) {
        return _strdup(given);
    }
    GetModuleFileNameA(NULL, path, MAX_PATH);
    path[MAX_PATH] = 0;
    strcpy(strrchr(path, '.'), ending);
    return _strdup(path);
}

static bool Start(void) {
    const char *replay = getenv("LB1_REPLAY"), *seconds = getenv("LB1_SECS");
    play.log_path = PathOf("LB1_LOG", ".log");
    play.rec_path = PathOf("LB1_REC", ".rec");
    play.replay_path = replay ? _strdup(replay) : "";
    play.time_limit = seconds ? atoi(seconds) : 0;
    play.pad_record = (PadRec *)&nuapi.pad_record;
    play.frame_time = (DWORD *)&nuapi.frametime;
    play.forced_time = (DWORD *)&nuapi.forced_frame_time;
    play.world = (BYTE **)&WORLD;
    play.menu_id = (int(__cdecl *)(void))GetMenuID;
    ReadMap(PathOf("LB1_MAP", ".map"));
    lb1_init(&play);
    return true;
}

// Linked last, so this runs after the other files' constructors and before WinMain
static bool started = Start();
