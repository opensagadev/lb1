// batman/cnuconsole_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nufile.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

static char g_error_msg[0x800] = {0};
static char PCNativeDebugFormatBuffer[0x800] = {0};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern HWND g_hwnd;

void Unk_0052e4e0(char *msg);
int NuFileWriteString(int output, char *msg);
extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);
extern "C" const char *WINAPI DXGetErrorDescription9A(HRESULT hr);

struct Unk_0052e510_s {
    Unk_0052e510_s *Get();
};

Unk_0052e510_s *Unk_0052e510_s::Get() {
    return this;
}

void CNuConsole::CloseOutputUnk0052e520() {
    if (active) {
        active = 0;
        if (output_enabled) {
            NuFileClose((int)output);
        }
    }
}

struct Unk_0052e540_s {
    u8 unk_00[0x1];
    u8 value; // 0x1
    void Set(u8 v);
};

void Unk_0052e540_s::Set(u8 v) {
    value = v;
}

void Unk_0052e550(void) {
}

void CNuConsole::ResetFontUnk0052e560() {
    i14 = -1;
    i10 = -1;
    i18 = -1;
    font_size = 12;
    strcat(font, "Arial");
    colours[0] = 0xff;
    colours[1] = 0xff4c5844;
    colours[2] = 0xff889180;
    colours[3] = 0xff2d3128;
    colours[4] = 0xff3e4637;
}

void CNuConsole::SendDebugText(char *fmt, ...) {
    if (fmt != NULL) {
        va_list args;
        (va_start(args, fmt));
        vsprintf(PCNativeDebugFormatBuffer, fmt, args);
    }
    sprintf(g_error_msg, "NUDEBUG: %s", PCNativeDebugFormatBuffer);
    if (debug_enabled) {
        OutputDebugStringA(g_error_msg);
    }
}

void CNuConsole::ExitNow(char *fmt, ...) {
    if (fmt != NULL) {
        va_list args;
        (va_start(args, fmt));
        vsprintf(PCNativeDebugFormatBuffer, fmt, args);
    }
    sprintf(g_error_msg, "\n%s\n", PCNativeDebugFormatBuffer);
    MessageBoxA(g_hwnd, g_error_msg, "Fatal Error!", MB_ICONERROR);
    raise(SIGABRT);
    _exit(3);
}

// CNuConsole::WarningBox: the class in nu2api_types.h does not declare it yet,
// so the this pointer is spelled out (same __cdecl code).
void CNuConsole_WarningBox(CNuConsole *console, char *fmt, ...) {
    if (fmt != NULL) {
        va_list args;
        (va_start(args, fmt));
        vsprintf(PCNativeDebugFormatBuffer, fmt, args);
    }
    sprintf(g_error_msg, "\n%s\n", PCNativeDebugFormatBuffer);
    MessageBoxA(g_hwnd, g_error_msg, "", MB_ICONWARNING);
}

void CNuConsole::SendError(char *fmt, ...) {
    if (fmt != NULL) {
        va_list args;
        (va_start(args, fmt));
        vsprintf(PCNativeDebugFormatBuffer, fmt, args);
    }

    sprintf(g_error_msg,
            "Important. Do not ignore!\n\n%s\n\n(Your application has generated "
            "an error message)\n\n",
            PCNativeDebugFormatBuffer);
    Unk_0052e4e0(g_error_msg);

    switch (MessageBoxA(g_hwnd, g_error_msg, "Nu2Api Runtime Error!", MB_ICONERROR | MB_ABORTRETRYIGNORE)) {
        case IDABORT:
            raise(SIGABRT);
            _exit(3);
        case IDRETRY:
            DebugBreak();
    }

    sprintf(g_error_msg, "NUERROR: %s\r\n", PCNativeDebugFormatBuffer);
    OutputDebugStringA(g_error_msg);

    if (output_enabled && output != NULL) {
        NuFileWriteString((int)output, g_error_msg);
    }
}

void CNuConsole::SendWarning(char *fmt, ...) {
    if (fmt != NULL) {
        va_list args;
        (va_start(args, fmt));
        vsprintf(PCNativeDebugFormatBuffer, fmt, args);
    }
    sprintf(g_error_msg, "NUWARNING: %s\r\n", PCNativeDebugFormatBuffer);
    OutputDebugStringA(g_error_msg);
    if (output_enabled && output != NULL) {
        NuFileWriteString((int)output, g_error_msg);
    }
}

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_VERTEX { // size 0x14
    f32 x;                              // 0x00
    f32 y;                              // 0x04
    f32 z;                              // 0x08
    f32 w;                              // 0x0c
    u32 colour;                         // 0x10
} PC_NATIVE_DEBUG_VERTEX;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_HEADER { // size 0xa4
    i32 first;                          // 0x00
    i32 second;                         // 0x04
    i32 third;                          // 0x08
    i32 font_size;                      // 0x0c
    char label[128];                    // 0x10
    u32 shadow_colour;                  // 0x90
    u32 face_colour;                    // 0x94
    u32 high_colour;                    // 0x98
    u32 low_colour;                     // 0x9c
    u32 inner_colour;                   // 0xa0
} PC_NATIVE_DEBUG_HEADER;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_STATE {      // size 0x508
    u8 initialised;                         // 0x000
    u8 enabled;                             // 0x001
    u8 unknown_002[2];                      // 0x002
    i32 cursor_x;                           // 0x004
    i32 cursor_y;                           // 0x008
    i32 line_count;                         // 0x00c
    PC_NATIVE_DEBUG_HEADER header;          // 0x010
    PC_NATIVE_DEBUG_HEADER *current_header; // 0x0b4
    f32 top;                                // 0x0b8
    f32 left;                               // 0x0bc
    f32 right;                              // 0x0c0
    f32 bottom;                             // 0x0c4
    PC_NATIVE_DEBUG_VERTEX vertices[54];    // 0x0c8
    i32 log_file;                           // 0x500
    u8 write_log;                           // 0x504
    u8 unknown_505[3];                      // 0x505
#ifdef __cplusplus
    void InitializeHeader();
    void UpdateGeometry();
    void Initialize();
    void Shutdown();
    PC_NATIVE_DEBUG_STATE *DebugState();
    void SetDebugEnabled(u8 value);
#endif
} PC_NATIVE_DEBUG_STATE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nudebug_pc.cpp
extern "C" void PCNativeDebugPrintAt(PC_NATIVE_DEBUG_STATE *state, i32 x, i32 y, u32 colour, const char *format, ...) {
    va_list arguments;
    if (format != NULL) {
        (va_start(arguments, format));
        vsprintf(PCNativeDebugFormatBuffer, format, arguments);
        (va_end(arguments));
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nudebug_pc.cpp
extern "C" void PCNativeDebugFormat(PC_NATIVE_DEBUG_STATE *state, const char *format, ...) {
    va_list arguments;
    if (format != NULL) {
        (va_start(arguments, format));
        vsprintf(PCNativeDebugFormatBuffer, format, arguments);
        (va_end(arguments));
    }
}

void CNuConsole::SendD3DWarning(long hr, char *fmt, ...) {
    if (fmt != NULL) {
        va_list args;
        (va_start(args, fmt));
        vsprintf(PCNativeDebugFormatBuffer, fmt, args);
    }
    sprintf(g_error_msg, "NUD3DWARNING: %s, DirectDescription: %s, %s\r\n", PCNativeDebugFormatBuffer, DXGetErrorString9A(hr),
            DXGetErrorDescription9A(hr));
    OutputDebugStringA(g_error_msg);
    if (output_enabled && output != NULL) {
        NuFileWriteString((int)output, g_error_msg);
    }
}

i32 NuFileOpen(char *name, i32 mode);

struct PC_NATIVE_DEBUG_POSITION {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

#define DEBUG_RECT(vertex, left, top, right, bottom)                                                                                       \
    do {                                                                                                                                   \
        PC_NATIVE_DEBUG_POSITION *out = (PC_NATIVE_DEBUG_POSITION *)(&(vertex)[0]);                                                        \
        PC_NATIVE_DEBUG_POSITION position;                                                                                                 \
        position.x = (left);                                                                                                               \
        position.y = (top);                                                                                                                \
        position.z = 0.5f;                                                                                                                 \
        position.w = 1.0f;                                                                                                                 \
        *out = position;                                                                                                                   \
    } while (0);                                                                                                                           \
    do {                                                                                                                                   \
        PC_NATIVE_DEBUG_POSITION *out = (PC_NATIVE_DEBUG_POSITION *)(&(vertex)[1]);                                                        \
        PC_NATIVE_DEBUG_POSITION position;                                                                                                 \
        position.x = (right);                                                                                                              \
        position.y = (top);                                                                                                                \
        position.z = 0.5f;                                                                                                                 \
        position.w = 1.0f;                                                                                                                 \
        *out = position;                                                                                                                   \
    } while (0);                                                                                                                           \
    do {                                                                                                                                   \
        PC_NATIVE_DEBUG_POSITION *out = (PC_NATIVE_DEBUG_POSITION *)(&(vertex)[2]);                                                        \
        PC_NATIVE_DEBUG_POSITION position;                                                                                                 \
        position.x = (right);                                                                                                              \
        position.y = (bottom);                                                                                                             \
        position.z = 0.5f;                                                                                                                 \
        position.w = 1.0f;                                                                                                                 \
        *out = position;                                                                                                                   \
    } while (0);                                                                                                                           \
    do {                                                                                                                                   \
        PC_NATIVE_DEBUG_POSITION *out = (PC_NATIVE_DEBUG_POSITION *)(&(vertex)[3]);                                                        \
        PC_NATIVE_DEBUG_POSITION position;                                                                                                 \
        position.x = (left);                                                                                                               \
        position.y = (top);                                                                                                                \
        position.z = 0.5f;                                                                                                                 \
        position.w = 1.0f;                                                                                                                 \
        *out = position;                                                                                                                   \
    } while (0);                                                                                                                           \
    do {                                                                                                                                   \
        PC_NATIVE_DEBUG_POSITION *out = (PC_NATIVE_DEBUG_POSITION *)(&(vertex)[4]);                                                        \
        PC_NATIVE_DEBUG_POSITION position;                                                                                                 \
        position.x = (right);                                                                                                              \
        position.y = (bottom);                                                                                                             \
        position.z = 0.5f;                                                                                                                 \
        position.w = 1.0f;                                                                                                                 \
        *out = position;                                                                                                                   \
    } while (0);                                                                                                                           \
    do {                                                                                                                                   \
        PC_NATIVE_DEBUG_POSITION *out = (PC_NATIVE_DEBUG_POSITION *)(&(vertex)[5]);                                                        \
        PC_NATIVE_DEBUG_POSITION position;                                                                                                 \
        position.x = (left);                                                                                                               \
        position.y = (bottom);                                                                                                             \
        position.z = 0.5f;                                                                                                                 \
        position.w = 1.0f;                                                                                                                 \
        *out = position;                                                                                                                   \
    } while (0)

void CNuConsole::Unk0052e8c0() {
    PC_NATIVE_DEBUG_STATE *self = (PC_NATIVE_DEBUG_STATE *)this;
    PC_NATIVE_DEBUG_VERTEX *vertex = &self->vertices[0];
    DEBUG_RECT(&vertex[0], self->left + 1, self->top + 1, self->right, self->bottom);
    DEBUG_RECT(&vertex[6], self->left, self->top, self->right - 1, self->bottom - 1);
    DEBUG_RECT(&vertex[12], self->left + 1, self->top + 1, self->right - 1, self->bottom - 1);
    for (i32 i = 0; i < 6; i++) {
        self->vertices[i].colour = self->current_header->low_colour;
    }
    for (i32 i = 6; i < 12; i++) {
        self->vertices[i].colour = self->current_header->high_colour;
    }
    for (i32 i = 12; i < 18; i++) {
        self->vertices[i].colour = self->current_header->face_colour;
    }
    DEBUG_RECT(&vertex[18], self->left + 5, self->top + 15, (self->right - 5) - 1, (self->bottom - 40) - 1);
    DEBUG_RECT(&vertex[24], (self->left + 5) + 1, (self->top + 15) + 1, self->right - 5, self->bottom - 40);
    DEBUG_RECT(&vertex[30], (self->left + 5) + 1, (self->top + 15) + 1, (self->right - 5) - 1, (self->bottom - 40) - 1);
    for (i32 i = 18; i < 24; i++) {
        self->vertices[i].colour = self->current_header->low_colour;
    }
    for (i32 i = 24; i < 30; i++) {
        self->vertices[i].colour = self->current_header->high_colour;
    }
    for (i32 i = 30; i < 36; i++) {
        self->vertices[i].colour = self->current_header->inner_colour;
    }
    DEBUG_RECT(&vertex[36], (self->left + 5) + 1, (self->bottom - 35) + 1, self->right - 5, self->bottom - 5);
    DEBUG_RECT(&vertex[42], self->left + 5, self->bottom - 35, (self->right - 5) - 1, (self->bottom - 5) - 1);
    DEBUG_RECT(&vertex[48], (self->left + 5) + 1, (self->bottom - 35) + 1, (self->right - 5) - 1, (self->bottom - 5) - 1);
    for (i32 i = 36; i < 42; i++) {
        self->vertices[i].colour = self->current_header->high_colour;
    }
    for (i32 i = 42; i < 48; i++) {
        self->vertices[i].colour = self->current_header->low_colour;
    }
    for (i32 i = 48; i < 54; i++) {
        self->vertices[i].colour = self->current_header->inner_colour;
    }
}

CNuConsole g_nuConsole;

// Unreferenced: corners of a cube from -1 to 1, then of one from z 0 to 1.
f32 g_unk0094d100[8][4] = {{-1.0f, -1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f, 1.0f}, {1.0f, 1.0f, -1.0f, 1.0f}, {1.0f, -1.0f, -1.0f, 1.0f},
                           {-1.0f, -1.0f, 1.0f, 1.0f},  {-1.0f, 1.0f, 1.0f, 1.0f},  {1.0f, 1.0f, 1.0f, 1.0f},  {1.0f, -1.0f, 1.0f, 1.0f}};
f32 g_unk0094d180[8][4] = {{-1.0f, -1.0f, 0.0f, 1.0f}, {-1.0f, 1.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 0.0f, 1.0f}, {1.0f, -1.0f, 0.0f, 1.0f},
                           {-1.0f, -1.0f, 1.0f, 1.0f}, {-1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, -1.0f, 1.0f, 1.0f}};

CNuConsole::CNuConsole() {
    debug_enabled = 1;
    output_enabled = 0;
    cursor_x = 0;
    cursor_y = 0;
    line_count = 0;
    output = 0;
}

CNuConsole::~CNuConsole() {
    if (active) {
        active = 0;
        if (output_enabled) {
            NuFileClose((int)output);
        }
    }
}

void CNuConsole::Initialize() {
    char path[0x400];
    fb8 = 100.0f;
    active = 1;
    fbc = 100.0f;
    fc0 = 600.0f;
    fc4 = 500.0f;
    ResetFontUnk0052e560();
    pb4 = &i10;
    Unk0052e8c0();
    if (output_enabled) {
        sprintf(path, "Log.txt");
        output = (void *)NuFileOpen(path, 1);
        if (output != NULL) {
            NuFileWriteString((int)output, "-- Log Started --\n\n");
        }
    }
}
