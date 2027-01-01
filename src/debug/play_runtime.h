#pragma once
// What play_runtime.c needs to know of the exe it is in. tools/play/hybrid.py builds the same structs, field by field
#include <windows.h>

typedef struct Range {
    DWORD lo, hi;
    DWORD id; // of the function in a recording: its address in the original
    const char *text;
} Range; // sorted by lo

// the start of NUPADREC (src/nu2api/nucore/nuapi_unk.h)
typedef struct PadRec {
    int mode; // 0 off, 1 record, 2 play
    BYTE *buf_start, *buf_end, *record;
} PadRec;

typedef struct Play {
    const char *log_path, *rec_path;
    const char *replay_path; // "": nothing to replay
    DWORD time_limit;        // seconds; 0: someone is playing
    volatile PadRec *pad_record;
    DWORD *frame_time, *forced_time; // f32
    BYTE **world;                    // ->current_level at 0x12c
    int(__cdecl *menu_id)(void);
    const Range *ranges;
    DWORD nranges;
} Play;

#ifdef __cplusplus
extern "C" {
#endif
    void __cdecl lb1_init(const Play *with);
    void __cdecl lb1_frame(DWORD caller); // in front of NuFrameEnd, with its return address
#ifdef __cplusplus
}
#endif
