#!/usr/bin/env python3
"""Check matches without the exe (CI, or anyone without one).

    tools/manifest.py verify [-s] [file...] compile src/ and compare every function and
                                            variable with config/retail-hashes.csv
                                            (needs VC8, not the exe); -s also reports
                                            the inexact ones. Exit code = number of
                                            problems.
    tools/manifest.py generate              the same as tools/decomp.py retail: write
                                            that file (needs the exe and VC8)
    tools/manifest.py allow                 rewrite tools/unchecked.tsv: a maintainer's
                                            word for what src/ compiles unchecked

A function passes when it has the hash of the original's bytes with every
address filled in from config/symbols.csv (tools/decomp-tools/annotated/retail.py).
docs/manifest.md says what that proves and what the file publishes.

A full verify also checks that the matched functions leave no game code out,
that no address has two functions (duplicate_addresses), that no two files'
matched address ranges interleave (verify_layout), and that src/ compiles
nothing that escapes all of this (tools/decomp-tools/annotated/surface.py).

MANIFEST and CONSTS are written from the exe for the tools that search for a
match. They say where each operand of the original points.
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.modules.setdefault("manifest", sys.modules[__name__])  # one copy for both, also as a command
import match  # noqa: E402

ROOT = match.ROOT
SYMBOLS = ROOT / "tools/symbols"
HASHES = ROOT / "config/retail-hashes.csv"
MANIFEST = ROOT / "build/manifest.tsv"
CONSTS = ROOT / "build/consts.tsv"
DATA = (match.VERSION,)
STARTS = SYMBOLS / "starts.txt"
UNCHECKED = ROOT / "tools/unchecked.tsv"
NOTES, ONLY_NOTES = ROOT / "brain/fn", ROOT / "brain"
PRAGMAS = {"data_seg"}  # nuwin32_unk.cpp puts a variable in the shared section .shr
SWITCH = None
# Third-party code the game really was built from, asm and all. Pinned by
# content: an edit to one of these files is checked like any other file.
ALLOWED = {
    "src/lib/libvorbis/lib/os.h":  # libvorbis 1.2.0 vorbis_ftoi (x87 fistp)
        "1b83550e5e4f2f5ebe0cf5e2c2fa8a163b4b56710a59194bbb4f70e29422fafd",
}
# The game's own functions that were asm in its source. Each entry pins one
# function, from its first line to the closing brace, so asm can neither
# grow nor sit in a stub, and adding one needs a maintainer (tools/ never merges
# itself). What an entry needs: docs/manifest.md, "Asm".
ASM = {
    0x005318a0:  # CpuDetectFeatures: pushfd/popfd, `shr edi, 0`, a flag stored twice
        "e0d5b193ab1daf4bfbe144d542033d33a26a19caaf7e48e56f7c60c6707ec2be",
    0x006f2290:  # PCVecMtxTransformClipBlocks: SSE, saves esi/edi/ebx/ecx/edx inside the body
        "1f5dd4b88423001f83975b84c714c0e5d395f06219e079821770f54e4ece75c0",
}

# Files whose matched functions are not one contiguous run of the exe, though
# the linker lays a translation unit out contiguously: the file name came from
# the Mac build and holds functions of several originals, or functions filed
# in the wrong place (measured by the first `make check` of this rule; the
# reason says how bad). Inlines and templates the linker folded away can land
# elsewhere too, and would be listed here with what they are. Each entry is
# debt: split the file, delete the entry (one that no longer interleaves with a
# file outside this table is an error, so the table only shrinks).
LAYOUT_EXEMPT = {
    "src/batman/cnuconsole_unk.cpp":
        "56 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/batman/hub_unk.cpp":
        "54 matched functions in 2 runs of the exe with 5 functions of 1 other file between them",
    "src/batman/text_unk.cpp":
        "29 matched functions in 5 runs of the exe with 3093 functions of 139 other files between them",
    "src/batman/unk_0053a490.cpp":
        "29 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/gameapi/gameobjects_unk.cpp":
        "9 matched functions in 5 runs of the exe with 85 functions of 4 other files between them",
    "src/gameapi/lighting_unk.cpp":
        "45 matched functions in 6 runs of the exe with 25 functions of 5 other files between them",
    "src/nu2api/nu3d/nudiagnostic_unk.cpp":
        "one empty function 0x6fce80 inside nu3dall_unk.cpp's run, whose callers did not see its body",
    "src/nu2api/nu3d/unk_00695180.cpp":
        "holds ClampPositiveF32 0x695d80, which lies in unk_00696150.cpp's run",
    "src/nu2api/nusound/nusound3_include_unk.cpp":
        "15 matched functions in 2 runs of the exe with 12 functions of 4 other files between them",
}

from annotated.verifying import *  # noqa: E402,F403

if __name__ == "__main__":
    run()  # noqa: F405
