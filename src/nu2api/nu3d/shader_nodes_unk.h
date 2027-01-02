#pragma once
// Nodes and tables of the shader compiler that more than one file reads.

#include "../nucore/common.h"

// from saga-pc nu2api/shader_parser.h
struct ShaderConditionNode {    // size 0xc
    ShaderConditionNode *left;  // 0x0
    ShaderConditionNode *right; // 0x4
    char *token;                // 0x8

    ShaderConditionNode(char *token, ShaderConditionNode *left, ShaderConditionNode *right);
    ShaderConditionNode *AppendOperand(ShaderConditionNode *operand);
};

struct ShaderMacroDefinition { // size 0xc
    const char *name;          // 0x0
    const char *value;         // 0x4
    u8 constant;               // 0x8
    ShaderMacroDefinition(const char *name, const char *value, u8 constant);
};

struct ShaderSourceNode {        // size 0x24
    u32 flags;                   // 0x00
    i32 type;                    // 0x04
    i32 array_count;             // 0x08
    const char *name;            // 0x0c
    i32 semantic;                // 0x10
    const char *custom_semantic; // 0x14
    i32 vertex_register;         // 0x18
    i32 pixel_register;          // 0x1c
    i32 expansion_state;         // 0x20
    ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32, i32) throw();
    const char *SemanticName();
    i32 GetComponentCount();
    const char *GetTypeName();
};

struct Table698350 {
    ShaderMacroDefinition *items[0x15e]; // 0x000
    i32 count;                           // 0x578
    char pad57c[0xa38 - 0x57c];
    char *pool; // 0xa38
    void Remove(const char *name);
};

struct Unk00698420Entry;

// The sorted entries after Table698350's macros, in the same object.
struct Unk00698420Table {
    char pad0[0x57c];
    Unk00698420Entry *entries[0x104]; // 0x57c
    i32 count;                        // 0x98c
    Unk00698420Entry *Find(const char *name, i32 key);
    Unk00698420Entry *FindFlagged(const char *name);
    void InsertSorted(Unk00698420Entry *entry);
};
