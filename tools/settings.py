"""What the tools have to know about this game. `make init` of the template finds it in the exe, except for the sources
among LIBRARIES. After a correction, run `make refresh`; after another COMPILER or library, `make vc8` first.
"""

# the short name of the project; also what `// TODO NAME 0x...` comments start with
NAME = "LB1"

# the game's full name
TITLE = "LEGO Batman: The Videogame"

# the file name of the original in res/orig/
EXE = "LEGOBatman.exe"

# owner/name on GitHub, or empty
REPOSITORY = "opensagadev/lb1"

# what built the original: a name in tools/decomp-tools/vc8/compilers.py
COMPILER = "vc8-sp1"

# files and folders of src/ that another compiler built, a part in tools/decomp-tools/vc8/toolchain.json, proven by matching: SP1
# writes `lea eax, [ebx+1]` for a `mov eax, 1` in 0x00532140
COMPILERS = {"batman/pc/unk_00531fd0.cpp": "msvc8-rtm"}

# what it was built with: names in tools/decomp-tools/vc8/toolchain.json. The ones we compile go into src/lib/
LIBRARIES = ["libogg-1.1.3", "libvorbis-1.2.0", "dxsdk-aug2007", "d3dx9"]

# the address ranges of the game's own code. What lies outside is not counted
CODE = [(0x00401000, 0x0073c8cb), (0x00795810, 0x007a4d18)]

# addresses of library functions in CODE that src/ lacks
LIBRARY_FUNCTIONS = ()

# every function is written: code of the original that no function in src/ matches is an error
COMPLETE = True

# the exe's incremental-link jmp thunks: the first address, and the one behind the last. Both 0: it has none
THUNKS = (0x00401005, 0x00402996)

# where the data starts: past the end of .text
DATA = 0x00850000

# the folder the original was built in, as its __FILE__ strings start
BUILT_AT = "d:\\projects\\"

# /MT or /MD: how the original was linked with the C runtime
CRT = "/MT"

# its compiler flags (docs/toolchain.md). /Gy only changes packaging: one COMDAT section per function, so each function's size is
# exact. C files get no /EHsc
CFLAGS = ["/nologo", "/c", "/O2", "/Oy", "/GS", "/EHsc", CRT, "/Gd", "/Gy", "/Z7",
          "/D_WIN32_WINNT=0x0501"]  # Windows XP: the headers hide its newer functions otherwise

# files and folders of src/ that need other flags, proven by matching: {"lib/libvorbis/lib": {"/GS": "/GS-"}} replaces
# one, "" drops it, and {"/O2": "/O2 /Op"} adds one.
# The libvorbis core was built with /GS- (29 alloca and array functions match only that way); libvorbisfile (vorbisfile.c,
# its own library upstream) and libogg use the game's flags.
# The files with /Od show it by the order of their functions: with /O2 VC8 sorts a file's functions by their calls, even where
# a pragma turns the optimiser off. The first left out /Gy too, which only the exe's layout needs
EXCEPTIONS = {"lib/libvorbis/lib": {"/GS": "/GS-"},
              "lib/libvorbis/lib/vorbisfile.c": {"/GS-": "/GS"},
              **{f"{unit}.cpp": {"/O2": "/Od"}
                 for unit in ("batman/job_occlusion", "nu2api/nustream/nustreamprocessmanager_unk",
                              "nu2api/nustream/pc/nustreamprocessmanager_pc_unk", "nu2api/nustream/nustreamprocessjob_unk",
                              "nu2api/nustream/nustreamprocessjob_api_unk")},
              # NVIDIA's libraries: their functions stand one behind the other, unaligned
              **{f"batman/pc/{unit}_unk.cpp": {"/O2": "/O1"} for unit in ("nvapi", "nvpmapi")}}

# windows, or console for a program that starts at main
SUBSYSTEM = "windows"

# functions of the C runtime that the compiler calls on its own
HELPERS = {
    0x0073c960: "__ftol2_sse",
    0x0073ca0b: "@__security_check_cookie@4",
    0x0073cb50: "_memset",
    0x0073cbd0: "__allshl",
}

# .def files for DLLs that the toolchain has no import library for
IMPORTS = ["tools/imports/binkw32.def"]

# how it is linked: tools/decomp-tools/annotated/link.py
LINK = {
    "exe": "LEGOBatman.exe",  # make play starts it, whatever your original's file is called ($EXE)
    "complete": True,
    "libraries": ["binkw32", "kernel32", "user32", "gdi32", "advapi32", "shell32", "ole32", "oleaut32", "uuid",
                  "winmm", "ws2_32", "wbemuuid", "d3d9", "d3dx9", "dxerr9", "dsound", "dinput8", "xinput", "dxguid"],
    "flags": ["/section:.shr,RWS", "/base:0x400000", "/fixed", "/nodefaultlib:libc"],
    "resources": "src/resources/batman.rc",
    "extracted": {"batman.spa": ("RT_RCDATA", "SPAFILE", 0x809)},
    "language": 0x809,  # the computer that built the original was a British one
    "before": "joined:objects",  # the shaders too, and one copy of what several objects have a copy of
    "stand_in": True,
}

# the folder in src/ for a function that nothing places
GAME_FOLDER = "batman"

# what the name of a source file ends with while nothing proves the name
UNPROVEN = "_unk"

# what a new source file includes
HEADER = "nu2api/nucore/common.h"

# lists of names found in another build of the game: {file: {how a name was found: (that in words, whether it is sure)}}.
# tools/mac/macnames.py writes this one
NAME_LISTS = {"config/pc-names.csv": {"strings": ("from the Mac build", True), "calls": ("from the Mac build", True),
                                      "order": ("from the Mac build", False), "gapfill": ("from the Mac build", False)}}

# the functions that were asm in the source of the original, the game's own and two of NVIDIA's libraries: {address: the digest
# of its text}. Each entry pins one function, from its first line to the closing brace, so asm can neither grow nor sit in an
# inexact function. Adding one needs the maintainer; what it needs: docs/manifest.md, "Asm"
ASM = {
    0x0053247a:  # NvAPI_Initialize of NVIDIA's nvapi.lib: pushad and popad around it, `pop ebx` after a call
        "c82c52383c2a7c0a3f389dc29ac6174534439ea6d132e20e99796b329dc4bec6",
    0x00532826:  # NVPMInit of NVIDIA PerfKit: the same
        "4177a1f1c3a9a9f5259b7e742697bbd9a5fc117af4d095bf934d4b8827916d98",
    0x005318a0:  # CpuDetectFeatures: pushfd/popfd, `shr edi, 0`, a flag stored twice
        "e0ed67ad969de29eb20b184373e4ed1f516a7e9b2a86ef4bbe63c3c02ad24b4f",
    0x006f2290:  # PCVecMtxTransformClipBlocks: SSE, saves esi/edi/ebx/ecx/edx inside the body
        "84042754e367feccb614a646cd1d77a3730cf475368fc790576ab4af560c31f2",
}

# headers whose macros are asm of the game's own source: {file: sha256}. Only the functions in ASM may use them
ASM_MACROS = {}

# third-party code the game really was built from, asm and all, and its license: {path: sha256 of the file}. An edit to one
# of these files is checked like any other file
ALLOWED = {}

# files whose matched functions are not one contiguous run of the exe, though the linker lays a translation unit out
# contiguously: {file: why}. Inlines and templates the linker folded away can land elsewhere, and are listed here with what
# they are. Any other entry is debt: split the file, delete the entry (one that no longer interleaves with a file outside
# this table is an error, so the table only shrinks)
LAYOUT_EXEMPT = {
    "src/batman/pccontrol_unk.cpp":
        "holds the compiler's array constructor helper ??_H 0x4087a0, which lies in pcbatman.cpp's run: the linker kept that object's copy, and nothing pcbatman.cpp has now makes the compiler emit one",
    "src/nu2api/nu3d/nudiagnostic_unk.cpp":
        "one empty function 0x6fce80 inside nu3dall_unk.cpp's run, whose callers did not see its body",
}

# names of #pragma that src/ may use besides the harmless ones: nuwin32_unk.cpp puts a variable in the shared section .shr,
# and the names that NVIDIA's libraries load are in CONST
PRAGMAS = {"data_seg", "const_seg"}

# suffixes of files in src/ that the compiler does not read
OTHER_FILES = (".rc", ".manifest")

# `make Debug`: the same code with a log of crashes, hangs, levels and the engine's messages, and a recording of the pad
BUILDS = {"Debug": {
    "exe": "LEGOBatman_debug.exe",
    "sources": ["debug/play_runtime.c", "debug/debug_build.cpp"],
    "flags": [*LINK["flags"], "/DEBUG"],
    "before": "joined:debug",
}}

# folders of src/ that only such a build has
NOT_BUILT = ("debug",)
