#pragma once
// The shader source parser object (unk_0069e0e0.cpp).

#include "../nucore/common.h"
#include "shader_alloc_unk.h"
#include "shader_parser_unk.h"
#include <vector>

struct ShaderConditionNode;
struct ShaderParserNode;
struct ShaderParserBranchNode;
struct ShaderParserInclude;

// TCS layout, from saga-pc nu2api/shader_parser.h
class ShaderCompilerParser { // size 0x45c
  public:
    char include_directories[0x100];             // 0x000
    std::vector<ShaderParserInclude *> includes; // 0x100
    ShaderLexicalReader lexer;                   // 0x110
    ShaderParserNode *head;                      // 0x114
    ShaderParserNode **tail;                     // 0x118
    VirtualStackAllocator *arena;                // 0x11c
    u8 emit_text;                                // 0x120
    u8 pad121[3];
    ShaderCompilerBufferAllocator text;    // 0x124
    ShaderParserBranchNode *branches[100]; // 0x134
    i32 branch_count;                      // 0x2c4
    ShaderParserBranchNode *scopes[100];   // 0x2c8
    i32 scope_count;                       // 0x458

    ShaderCompilerParser();
    ~ShaderCompilerParser();
    void ClearIncludes();
    void FlushText();
    void DefineMacro(const char *name, const char *value);
    void UndefineMacro(const char *name);
    void BeginIf(ShaderConditionNode *condition);
    void BeginElse();
    void BeginElseIf(ShaderConditionNode *condition);
    void EndIf();
    void SetShowDefinitions(u8 enabled);
    void UseDeclaration(u32 flags, i32 depth, const char *name);
    void AddDeclaration(u32 flags, i32 type, i32 count, const char *name, i32 semantic, const char *custom_semantic, i32 vertex, i32 pixel);
    void EmitDeclarations(u32 flags);
    void SetIncludeDirectories(const char *src);
    void AppendNode(ShaderParserNode *node);
    bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
    ShaderCompilerBufferAllocator *LoadInclude(const char *name);
    void ProcessDirective(ShaderCompilerBufferAllocator *input, i32 *cursor);
    void ParseDeclaration(ShaderCompilerBufferAllocator *input, i32 *cursor);
    ShaderConditionNode *ParseExpression(ShaderCompilerBufferAllocator *input, i32 *cursor);
    bool ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position, ShaderCompilerBufferAllocator *line);
    void AppendTextLine(const ShaderCompilerBufferAllocator &line);
    void LoadSourceLines(ShaderCompilerBufferAllocator *input, i32 offset);
    ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset, u8 emit, VirtualStackAllocator *memory);
};
