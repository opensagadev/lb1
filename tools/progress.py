#!/usr/bin/env python3
"""Progress: the numbers and the todo list, from config/symbols.csv and src/.

    tools/progress.py            print matching.json's headline numbers. Reads
                                 tracked files only, with or without the exe
    tools/progress.py --todo     only write build/todo.md (make todo)
    tools/progress.py --complete   CI: also fail unless every game function
                                 functions.tsv and sizes.tsv list is matched,
                                 and README.md and docs/badges/ have the
                                 numbers of matching.json
    tools/progress.py --refresh  maintainer (make refresh): first re-measure
                                 sizes.tsv and fuzzy.tsv against the exe, with
                                 VC8. The only thing that writes them
    tools/progress.py --functions DUMP   maintainer (make refresh): rewrite
                                 functions.tsv from ghidra's dump (make
                                 ghidra-import, make fid): its rows in GAME

The site is built from the same numbers by site/build.py.

Inputs (all tracked, so this works on a fresh clone, without the exe):
  config/functions.tsv   every function ghidra found in game code (GAME)
  config/sizes.tsv       sizes of functions in src/ where ghidra has
                                none or not the real one
  config/retail-hashes.csv      the least length each function can have
  config/fuzzy.tsv       stub fuzzy %, keyed by source sha1
  config/pc-names.csv    PC <-> Mac 1.0.1 names
  docs/mapping/linkmap.md               leaked source-file anchors
  config/symbols.csv            the functions src/ has, each with its file
  build/reference/saga/src      (optional) marks todo items that already have a saga body
  build/reference/saga-pc/matching.json  (optional) the same for saga-pc, with its match status

Library functions (FID/EH-named by ghidra) are excluded from the denominator.
"""
import csv, json, math, os, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE / d) for d in (".", "decomp-tools")]
if not (HERE / "decomp-tools/annotated/counting.py").is_file():
    sys.exit("tools/decomp-tools is empty or old: run git submodule update --init tools/decomp-tools")

import settings  # noqa: E402

# wibo of make vc8, for a setup without nix
os.environ["PATH"] += f"{os.pathsep}{os.environ.get('LB1_TOOLCHAIN', HERE.parent / 'build/tools')}/bin"

ROOT = HERE.parent
REPO = settings.REPOSITORY  # where the issues live, also for forks
BESIDE_BADGES = (f"[![build](https://img.shields.io/github/actions/workflow/status/{REPO}/check.yml?branch=main&style=for-the-badge&label=build)]"
                 f"(https://github.com/{REPO}/actions/workflows/check.yml)")
MODULE = settings.NAME
# Game code in .text (docs/mapping/recon.md). The CRT and the other static libraries
# lie between the two: the linker put the editor library (gameapi/edtools,
# gameapi/edlevel) behind them. A function outside both is not counted,
# and main() says so.
GAME = settings.CODE
FUNCS = ROOT / "config/functions.tsv"
LINKMAP = ROOT / "docs/mapping/linkmap.md"
EXE = Path(os.environ.get("EXE", ROOT / "res/orig" / settings.EXE))
SIZES = ROOT / "config/sizes.tsv"
FUZZY = ROOT / "config/fuzzy.tsv"
MANIFEST = ROOT / "config/retail-hashes.csv"

METHOD = {}                   # addr -> how its name was paired (tools/mac/macnames.py)
WEAK = ("order", "gapfill")
# Static-library code inside GAME that ghidra left as FUN_:
# 0x532826 NvAPI_Initialize of NVIDIA's nvapi.lib. Hand-written asm (pushad,
# popad) that fills the table at 0x94d8d0 through nvapi_QueryInterface.
# 0x53247a the same of a second copy: it loads "nvapi.dll", asks
# nvapi_QueryInterface for 0x0150e828 (NvAPI_Initialize) and fills the table at
# 0x94d490 whose `jmp [table]` thunks start at 0x5324fa.
LIBRARY = {0x0053247a, 0x00532826}
SYMBOL_FILE = ROOT / "config/symbols.csv"  # the address of every function and variable of src/

# Only tools/decomp-tools reads these: its annotated/__init__.py says what they are.
THUNKS = settings.THUNKS
DATA_LO = settings.DATA
BUILT_AT = settings.BUILT_AT
SYMBOLS = ROOT / "config"
REFERENCE = ROOT / "build/reference"  # make reference: saga-pc and saga
NOTES = ROOT / "docs/functions"
COMPILER_NOTES = "tools/decomp-tools/notes/spots"
UNPROVEN = "_unk"
GAME_FOLDER = "batman"
AFTERWARDS = ("\nNext: naming and struct cleanup (issues #55, #35), a standalone exe of our own (#468), "
              "source layout (#12, #375).")
FOUND_BY = dict.fromkeys(("confirmed", "strings", "calls", "order", "gapfill"), "from the Mac build")


def read_names():
    """{address: name} of the Mac build's names. Fills METHOD."""
    names = {}
    for r in csv.DictReader(open(ROOT / "config/pc-names.csv")):
        names[int(r["pc_addr"], 16)] = r["demangled"]
        METHOD[int(r["pc_addr"], 16)] = r["method"]
    return names


sys.modules.setdefault("progress", sys.modules[__name__])  # one copy for both, also as a command
from annotated import results  # noqa: E402
from report import badges  # noqa: E402
from annotated.counting import *  # noqa: E402,F403
from annotated.counting import (MATCHED, NAMED, STUB, UNKNOWN, fuzzy_scores, load, refresh_functions, saga_bodies,
                                sources, summary, unmatched, write_todo)  # noqa: E402


def two_decimals(value):
    """A percentage to two decimals, cut off, never rounded up: as everywhere."""
    return f"{math.floor(value * 100 + 1e-9) / 100:.2f}%"


def print_numbers(exact):
    print(f"Exact match: {two_decimals(exact['exact_match_percent'])} "
          f"({exact['exact_match_bytes']:,} of {exact['total_bytes']:,} bytes of code and data)")
    print(f"Whole exe: {two_decimals(exact['executable_match_percent'])}")
    print(f"Functions: {exact['exact_functions']:,} of {exact['functions']:,}")


def write_todo_list(path, funcs, state, names, by):
    if by[STUB][0] + by[NAMED][0] + by[UNKNOWN][0]:
        write_todo(path, [
            "# todo",
            "",
            "Generated by `tools/progress.py` from `src/` on every push to main. A",
            "function disappears from here once it has a row in `config/symbols.csv`;",
            "`make new` picks from this list. Functions whose name is known",
            "(paired from the Mac build, or through saga-pc) and every stub are listed;",
            f"the other {by[UNKNOWN][0]:,} are in `config/functions.tsv`.",
            "",
            "Smallest first inside each group. **saga-pc** = opensagadev/saga-pc (TCS PC,",
            "same compiler and flags) has it under `build/reference/saga-pc/`; *exact* there means",
            "VC8 source for the same engine, so try it first. **saga** = opensagadev/saga",
            "(TCS Android) has a body under `build/reference/saga/src/` (a starting point, not VC8).",
            "**stub** = written but not byte-identical yet. **hint** = the name comes",
            "from a weak pairing (Mac order/gapfill, or saga-pc's own guess where TCS's",
            "symbols lack the name): check the code agrees; fix it in",
            "`config/confirmed.txt` or `rejected.txt`.",
        ], funcs, state, names)
        return
    path.write_text("\n".join([
        "# todo",
        "",
        f"Nothing left to match: all {by[MATCHED][0]:,} functions of the game code are byte-identical.",
        "(`LEGOBatman.exe` as a whole is not yet built from source.) What is left:",
        "",
        f"- one definition per type ([#55](https://github.com/{REPO}/issues/55)) and one prototype per "
        f"function ([#35](https://github.com/{REPO}/issues/35))",
        "- real names for the functions, fields and globals still named by address",
        f"- the file layout of `src/` ([#12](https://github.com/{REPO}/issues/12), "
        f"[#375](https://github.com/{REPO}/issues/375))",
        f"- a standalone exe of our own ([#468](https://github.com/{REPO}/issues/468))",
        "",
    ]))


def main(argv):
    # not the shared start(): it prints its own percentages
    if "--functions" in argv:
        refresh_functions(argv[argv.index("--functions") + 1])
        return
    refresh = "--refresh" in argv
    if refresh and not EXE.exists():
        sys.exit(f"progress: --refresh measures the original; {EXE} is missing")
    funcs, lib, names, state = load(refresh=refresh)
    total, by, _ = summary(funcs, lib, state)
    matching = json.loads((ROOT / "matching.json").read_text())
    print_numbers(matching["progress"])
    if outside := sorted(a for a in state if a not in funcs):
        print(f"NOT COUNTED: {len(outside)} annotated functions outside the game code this counts "
              f"(GAME in tools/progress.py), first {outside[0]:08x}.")
    if "--todo" in argv:
        write_todo_list(ROOT / "build/todo.md", funcs, state, names, by)
    if "--complete" in argv and (left := sorted({*unmatched(state), *results.unfinished()})):
        sys.exit(f"progress: {len(left)} game functions are not matched: "
                 + ", ".join(f"{a:#010x}" for a in left[:10]) + (" ..." if left[10:] else ""))
    if "--complete" in argv and (old := badges.stale(ROOT, results.shown(matching["progress"]))):
        sys.exit(f"progress: not up to date with matching.json: {', '.join(old)}. Run tools/decomp.py results")


if __name__ == "__main__":
    main(sys.argv[1:])
