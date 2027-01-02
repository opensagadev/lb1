#pragma once

// The OpenAutomate types and API shared by the SDK client
// (openautomate_unk.cpp) and the game-side glue (unk_00532940.cpp). No
// common.h: the client cannot take it.

typedef int oaBool;
typedef double oaFloat;
typedef char oaChar;
typedef int oaOptionDataType;
typedef int oaSignalType;

union oaValue {
    const oaChar *s;
    int i;
    int pad[2];
};

struct oaCommand {
    int type;
    const oaChar *name;
};

struct oaNamedOption {
    oaOptionDataType type; // 0x00
    const oaChar *name;    // 0x04
    oaValue value;         // 0x08
    int pad10[4];
    int comparison_op; // 0x20, OA_COMP_OP_INVALID (-1) after init
    int pad24;
    const oaChar *dep_name; // 0x28
    unsigned int dep_a;     // 0x2c
    unsigned int dep_b;     // 0x30
    int pad34;
};

struct oaMessage {
    int type;
    const oaChar *text;
};

extern "C" int oaGetNextCommand(oaCommand *command);
extern "C" const oaNamedOption *oaGetNextOption();
extern "C" void oaInitOption(oaNamedOption *option);
extern "C" void oaAddOption(const oaNamedOption *option);
extern "C" void oaAddOptionValue(const oaChar *name, oaOptionDataType type, const oaValue *value);
extern "C" void oaAddBenchmark(const oaChar *name);
extern "C" void oaInitMessage(oaMessage *message);
extern "C" void oaStartBenchmark();
extern "C" void oaDisplayFrame(oaFloat t);
extern "C" void oaEndBenchmark();
// oaSendSignal is not here: the client defines it with a third argument that
// the glue's calls do not pass.
