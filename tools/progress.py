#!/usr/bin/env python3
"""Progress: map and todo list, from config/symbols.csv and src/.

    tools/progress.py            print matching.json's headline numbers. Reads
                                 tracked files only, with or without the exe
    tools/progress.py --todo     only write build/todo.md (make todo)
    tools/progress.py --complete   CI: also fail unless every game function
                                 functions.tsv and sizes.tsv list is matched
    tools/progress.py --refresh  maintainer (make refresh): first re-measure
                                 sizes.tsv and fuzzy.tsv against the exe, with
                                 VC8. The only thing that writes them
    tools/progress.py --functions DUMP   maintainer (make refresh): rewrite
                                 functions.tsv from ghidra's dump (make
                                 ghidra-import, make fid): its rows in GAME
    tools/progress.py --write [DIR]   also build the progress site into DIR
                                 (default build/site): site/ plus data.json,
                                 badges/, report.json (an objdiff report,
                                 recomp.fyi's source for the match %) and
                                 todo.md. CI publishes it to GitHub Pages
                                 (.github/workflows/progress.yml);
                                 nothing generated is committed.
        [--contributors FILE]    a `gh api repos/OWNER/REPO/contributors` dump,
                                 for the site's contributor wall (default: ask
                                 gh, if it's installed and logged in)
        [--authors FILE]         {"shas": {commit sha: login}, "prs": {PR
                                 number: login}}: whose GitHub account each
                                 commit and merged PR is (default: ask gh)

Inputs (all tracked, so this works on a fresh clone, without the exe):
  config/functions.tsv   every function ghidra found in game code (GAME)
  config/sizes.tsv       sizes of functions in src/ where ghidra has
                                none or not the real one
  config/retail-hashes.csv      the least length each function can have
  config/fuzzy.tsv       stub fuzzy %, keyed by source sha1
  config/pc-names.csv    PC <-> Mac 1.0.1 names
  docs/mapping/linkmap.md               leaked source-file anchors
  config/exe-map.tsv     what every byte of the exe is, and which of
                                them src/ produces (linkstat; the site's map)
  config/symbols.csv            the functions src/ has, each with its file
  src/**                        how each is declared (the site's names)
  docs/functions/*.md           what each stub waits on (the site's stub board)
  git history of both           the site's progress chart, recent matches, and who matched what
                                (author of each squash-merged PR; models from the Co-Authored-By
                                and Generated-by lines that match .github/agent-trailers.txt)
  build/reference/saga/src      (optional) marks todo items that already have a saga body
  build/reference/saga-pc/matching.json  (optional) the same for saga-pc, with its match status

Library functions (FID/EH-named by ghidra) are excluded from the denominator.
"""
import ast, bisect, csv, datetime, json, math, os, re, shutil, subprocess, sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE / d) for d in (".", "decomp-tools")]
if not (HERE / "decomp-tools/annotated/counting.py").is_file():
    sys.exit("tools/decomp-tools is empty or old: run git submodule update --init tools/decomp-tools")

import settings  # noqa: E402

# wibo of make vc8, for a setup without nix
os.environ["PATH"] += f"{os.pathsep}{os.environ.get('LB1_TOOLCHAIN', HERE.parent / 'build/tools')}/bin"

ROOT = HERE.parent
REPO = settings.REPOSITORY  # where the issues and the site live, also for forks
MODULE = settings.NAME
# Game code in .text (docs/mapping/recon.md). The CRT and the other static libraries
# lie between the two: the linker put the editor library (gameapi/edtools,
# gameapi/edlevel) behind them. A function outside both is not counted,
# and main() says so.
GAME = settings.CODE
FUNCS = ROOT / "config/functions.tsv"
LINKMAP = ROOT / "docs/mapping/linkmap.md"
SITE = "https://lb1.dev"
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
from annotated.counting import *  # noqa: E402,F403
from annotated.counting import (MATCHED, NAMED, STUB, UNKNOWN, fuzzy_scores, load, refresh_functions, saga_bodies,
                                sources, summary, unmatched, write_todo)  # noqa: E402


# --- stubs: what each one waits on --------------------------------------------
# From the last finding in docs/functions/<addr>.md, by keyword; the first group that
# fits wins. The site counts them, so the habit that would free the most stubs
# is the one to work out and write up in the shared notes next.
BLOCKERS = (  # code, label, page in tools/decomp-tools/notes, what the note says
    ("caller", "needs its caller", "spots/calling-conventions.md",
     r"needs? (a |its |the )?caller|calling[ -]convention|reg(ister)?[ -]arg|"
     r"(arrives?|args?|passed|takes \w+( \w+)?) in (e[a-ds][xi]|st0|registers?)"),
    ("x87", "x87 order", "spots/x87.md", r"x87|\bfpu\b|\bst\(?[0-7]\)?|\bf(ld|stp|xch)\b"),
    ("flow", "loop and branch layout", "spots/loops-and-switch.md",
     r"loop|unroll|block (layout|order)|branch|jump table|switch|tail (call|merge)"),
    ("regs", "register allocation", "spots/reloads-and-addressing.md",
     r"reg(ister)?[ -]?alloc|regalloc|schedul|\bsched\b|(instruction|operand) order|reload"),
    ("frame", "stack frame", "spots/locals-and-frame.md", r"frame|stack slot|spill|locals? order|align"),
    ("inline", "inlining", "spots/inlining-and-tu.md", r"inlin|needs callee"),
    ("other", "something else", "README.md", None),
    ("none", "no note yet", "README.md", None),
)


def stub_notes(state):
    """{addr: (blocker code, the finding)} for every stub."""
    out = {}
    for a, st in state.items():
        if st != STUB:
            continue
        p = ROOT / f"docs/functions/{a:08x}.md"
        finds = [l[2:].strip() for l in p.read_text(errors="ignore").splitlines()
                 if l.startswith("- ") and "tried by" not in l] if p.exists() else []
        text = re.sub(r"^\[\w+\]\s*", "", finds[-1]) if finds else ""
        code = next((c for c, _, _, pat in BLOCKERS if pat and re.search(pat, text, re.I)), "other" if text else "none")
        out[a] = (code, text[:220] or None)
    return out


def homes(funcs, where):
    """{addr: path} for functions src/ lacks: the file both present
    neighbours are in (a .cpp is one contiguous run of the exe), else the
    directory the two share; nothing when they share none."""
    placed, out = sorted(where), {}
    for a in funcs:
        if a in where:
            continue
        i = bisect.bisect_left(placed, a)
        if 0 < i < len(placed):
            fp, fn = where[placed[i - 1]], where[placed[i]]
            common = fp if fp == fn else os.path.commonpath([fp, fn]) + "/"
            if common not in ("/", "src/"):
                out[a] = common
    return out


# --- history: main's past, from git ---------------------------------------------
# a function's row in config/symbols.csv: a variable's has no size
ROW = re.compile(r"^(0x[0-9a-fA-F]{8}),[^,\n]*,[1-9]", re.M)


def rows_of(text):
    return [int(a, 16) for a in ROW.findall(text)]


def history(funcs, lib, samples=90):
    """[[unix time, sha, functions matched, bytes matched, stubs]], oldest
    first: the functions main had at the last commit of each day and at
    `samples` commits spread over its history, sized as known today. Empty
    without git, one entry in a shallow clone.
    A commit without config/symbols.csv has them in comments in src/."""
    def git(*a):
        return subprocess.run(["git", "-C", str(ROOT), *a], capture_output=True, text=True, check=True).stdout
    try:
        commits = [l.split() for l in git("log", "--first-parent", "--format=%H %at %as", "HEAD").splitlines()]
    except (OSError, subprocess.SubprocessError):
        return []
    keep, day = set(range(0, len(commits), max(1, len(commits) // samples))) | {len(commits) - 1}, None
    for i, (_, _, d) in enumerate(commits):  # newest first: the first of a day is its last commit
        if d != day:
            keep.add(i)
            day = d
    out = []
    for i in sorted(keep, reverse=True):
        sha, t, _ = commits[i]
        kind = {}
        try:
            for a in rows_of(git("show", f"{sha}:{SYMBOL_FILE.relative_to(ROOT)}")):
                if a in funcs and a not in lib:
                    kind[a] = MATCHED
        except subprocess.SubprocessError:  # before the symbol file
            pass
        try:
            hits = kind and "" or git("grep", "-hoE", r"(FUNCTION|SYNTHETIC|STUB):[[:space:]]*LEGOBATMAN[[:space:]]+0x[0-9a-fA-F]+",
                       sha, "--", "src")
        except subprocess.SubprocessError:  # nothing annotated yet
            hits = ""
        for line in hits.splitlines():
            a = int(line.rsplit("0x", 1)[1], 16)
            if a in funcs and a not in lib and kind.get(a) != MATCHED:
                kind[a] = STUB if line.startswith("STUB") else MATCHED
        done = [a for a, k in kind.items() if k == MATCHED]
        out.append([int(t), sha, len(done), sum(funcs[a][0] for a in done), len(kind) - len(done)])
    return out


AGENTS = ROOT / ".github/agent-trailers.txt"


def models_of(message, agent):
    """The models a commit message names: the Co-Authored-By names and
    Generated-by values on lines matching AGENTS. The whole message, not git's
    trailer block: a squash keeps each commit's trailers in the body."""
    out = set()
    for l in message.splitlines():
        key, _, val = l.strip().partition(":")
        if key.lower() in ("co-authored-by", "generated-by") and any(r.search(l.strip()) for r in agent):
            out.add(val.split("<")[0].strip())
    return out - {""}


def agent_patterns():
    return [re.compile(l, re.I) for l in AGENTS.read_text().splitlines() if l.strip() and not l.startswith("#")]


def crew(path=None):
    """([[login, id, commits]], [[name, commits]]): the people GitHub counts as
    contributors (a `gh api repos/OWNER/REPO/contributors` dump, or gh itself;
    nobody when neither is there) and the models main's commits name
    (models_of). Most commits first."""
    try:
        raw = Path(path).read_text() if path else subprocess.run(
            ["gh", "api", f"repos/{REPO}/contributors?per_page=100"], capture_output=True, text=True, check=True,
            timeout=30).stdout
        people = [[c["login"], c["id"], c["contributions"]] for c in json.loads(raw) if c.get("type") == "User"]
    except (OSError, subprocess.SubprocessError, ValueError, KeyError, TypeError, AttributeError):  # or GitHub's error object
        people = []
    try:
        out = subprocess.run(["git", "-C", str(ROOT), "log", "--first-parent", "--format=%B%x01", "HEAD"],
                             capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        out = ""
    agent, count = agent_patterns(), {}
    for message in out.split("\x01"):
        for name in models_of(message, agent):
            count[name] = count.get(name, 0) + 1
    return people, sorted(([n, c] for n, c in count.items()), key=lambda r: -r[1])


def authors(path=None):
    """({sha: login}, {PR number: login}): the GitHub account behind each
    commit of main (when its email is linked to one) and behind each merged PR.
    From the --authors file, or gh itself; empty when neither is there."""
    try:
        if path:
            d = json.loads(Path(path).read_text())
            return dict(d["shas"]), {int(n): l for n, l in d["prs"].items()}
        ask = lambda url, jq: [l.split("\t") for l in subprocess.run(
            ["gh", "api", "--paginate", f"repos/{REPO}/{url}", "-q", jq], capture_output=True, text=True,
            check=True, timeout=120).stdout.splitlines()]
        return (dict(ask("commits?per_page=100", ".[]|select(.author)|[.sha,.author.login]|@tsv")),
                {int(n): l for n, l in ask("pulls?state=closed&per_page=100",
                                           ".[]|select(.merged_at)|[.number,.user.login]|@tsv")})
    except (OSError, subprocess.SubprocessError, ValueError, KeyError, TypeError, AttributeError):
        return {}, {}


# Plain-words areas for the site: a file listed in AREA_FILES goes where it says,
# else the first pattern found in its path wins (src/ is organised by the
# original engine layers, not by what a player sees).
AREAS = (
    ("Sound and music", "playing sound effects and music", r"nusound|numusic|/sfx|radio|libvorbis|libogg|pc/nusound"),
    ("Rendering", "drawing the 3D world: models, textures, lighting, effects", r"nu3d|nulgt|nuvp|nuportal|d3d|nuspecial|lighting|fade|ripples|screen_|backdrop"),
    ("Maths", "vectors, matrices and geometry helpers", r"numath"),
    ("Files and saves", "reading game files and save games", r"nufile|nufpar|saveload|textload"),
    ("Engine core", "memory, timers, lists, input, the Windows layer", r"nucore|nuwin32|gamelib|pcbatman|pccontrol|batman/pc/|nuconsole|cnuconsole|openautomate"),
    ("Enemies and AI", "what enemies and companions do", r"/ai/|aiactions|aiconditions|aisys|traffic|bugpit"),
    ("Cutscenes and credits", "story scenes and the end credits", r"cutscene|credits"),
    ("Levels and hubs", "level setup, the hub, the world map, doors", r"level|hub|worldmap|area_|doors|terrain|collection|minikits|supercounter|scoremultiplier|arcade"),
    ("Menus and text", "menus, shops, on-screen text, cheats", r"menu|text_|shop|status|cheats|customiser|gamemessages"),
    ("Puzzles and gadgets", "buildable and interactive objects", r"giz|cable|sockpar|thermal|killobj|creaturecrate|bolts|techno|losehat"),
    ("Characters and movement", "playable characters, abilities and controls", r"players|characters|charconfig|flight|move_|specialmove|grabber|carrying|powerup|playeritems|gamepads|parts_"),
    ("Level editor tools", "tooling code left in the shipped game", r"edtools|edfile|definedlocators"),
)
AREA_REST = ("Everything else", "game code nobody has sorted yet")

# Files whose name says nothing, sorted by what their functions, their classes
# and their strings say (noted after each). A file with no one clear subject
# stays in AREA_REST.
AREA_FILES = {
    "Sound and music": (
        "batman/soundqueue_unk",
        "batman/wavreader_unk",
        "batman/unk_004e3870",  # SetLevelSfxBits, sound effect names
        "gameapi/unk_00674ce0",  # SpecialSfxLoad, UpdateSpecialSfx
    ),
    "Rendering": (
        "gameapi/unk_0058b6b0",  # real-time lights and fog: rtl*, EdRefRTL, EdRefFog
        "gameapi/unk_00584760",  # PART particle effects and emitters
        "gameapi/unk_005f7760",  # InitPartDebris, InitPartTable
        "batman/game_deb_unk",  # Debris* particle system
        "gameapi/unk_006710a0",  # cross fades and wipes between screens
        "gameapi/unk_005d77a0",  # motion streaks
        "batman/unk_0067c040",  # NuWind*: swaying foliage
        "batman/unk_0067b750",  # NuFadeObj*
        "batman/job_occlusion",  # JobOcc*: occlusion culling
        "batman/unk_0067a7e0",  # DynamicMaterialManager, HiresTextureManager
        "batman/unk_00512030",  # LightFlickerOverlay, LoadScreenDisplay
    ),
    "Maths": (
        "gameapi/utilities_unk",  # mostly angles, lines, splines, sphere overlaps
    ),
    "Files and saves": (
        "batman/unk_0067ae80",  # saveload*, SaveGame
    ),
    "Engine core": (
        "batman/unk_0051e8d0",  # PC_INPUT_RUNTIME: keyboard, mouse and pad mappings
        "batman/pcsettings_unk",
        "batman/unk_00524fd0",  # NuInitHardware, pcapi.cpp
        "batman/unk_00529c10",  # PcDestroyPlatform, d3dApiCalls.cpp
        "gameapi/unk_00591290",  # MemoryManager, ThingManager, NuStreamProcessManager
    ),
    "Enemies and AI": (
        "batman/unk_004117f0",  # Batman_GameAISysInit: AI path link types
        "gameapi/unk_00639300",  # SelectOpponent
        "gameapi/unk_0065d870",  # GameAntinode: what AI steers round
    ),
    "Cutscenes and credits": (
        "gameapi/unk_006511d0",  # Credits_*
        "gameapi/unk_00670230",  # GizMiniCut_*, MiniCut_*
        "gameapi/unk_00674810",  # movie playback: movies\, .bik, .sub
    ),
    "Levels and hubs": (
        "batman/unk_0050bda0",  # per-level Reset/Update: ChemicalWorks, RooftopFlight, Slums
        "batman/unk_00506e80",  # EvilDocks, EvilHarbour, NastySewers
        "batman/unk_00501900",  # Cathedral levels
        "batman/unk_00511810",  # fairground level
        "batman/unk_00679810",  # WorldMapBase
        "batman/unk_0060d0a0",  # Levels_ConfigureList, LevelObjects_InitForLevel
        "gameapi/unk_00648920",  # Episodes
        "gameapi/unk_005fa110",  # Areas_Configure
        "gameapi/unk_0063fe80",  # Collection_Configure
        "gameapi/unk_0062d790",  # Missions
    ),
    "Menus and text": (
        "batman/unk_004b18d0",  # MenuDraw*, save slots
        "batman/unk_004b69c0",  # MenuDrawMissions
        "batman/unk_004dbbc0",  # DrawPanel, Panel_Clear, button prompts
        "batman/unk_004782f0",  # status screen: MiniKit, TrueHero
        "batman/unk_00477dd0",  # hint alpha
        "batman/unk_004f9850",  # Text_SetLanguage
        "batman/unk_0059d660",  # Text_SetLanguage
        "gameapi/unk_005d4550",  # HintSys
        "gameapi/unk_00671b00",  # CustomiserInternal: the character customiser
    ),
    "Puzzles and gadgets": (
        "batman/unk_0040a860",  # Attracto_*
        "batman/unk_00481b80",  # GizAction_*
        "batman/unk_00485150",  # GizBombGen_*
        "batman/unk_0048a7c0",  # GizmoSys_*
        "batman/unk_0048eee0",  # GizPanel_*
        "batman/unk_004916c0",  # GizTorpMachine
        "batman/unk_004efef0",  # Signal_*
        "gameapi/unk_005a63a0",  # Techno_*
        "batman/unk_005b9e10",  # Lever_*
        "batman/unk_00608ad0",  # PushBlock_*
        "gameapi/unk_005b2cc0",  # GizSpinner_*
        "gameapi/unk_005b6c30",  # GizObstacle_*
        "gameapi/unk_005c9aa0",  # Shard_*
        "gameapi/unk_005caa20",  # GizBuildIt_*
        "gameapi/unk_005dfcd0",  # Ledge_*
        "gameapi/unk_005fcc10",  # ZipUp_*
        "gameapi/unk_00603a00",  # GameAnimSet_*: what gizmos animate
        "gameapi/unk_00605610",  # Whipper_*
        "gameapi/unk_00629720",  # SecurityDoor_*
        "gameapi/unk_006334c0",  # GizmoPickup_*
        "gameapi/unk_00649750",  # TightRope_*
        "gameapi/unk_00657370",  # Pulses_*
        "gameapi/unk_006629e0",  # GizSpecial_*
        "gameapi/unk_0066c250",  # Teleport_*
        "gameapi/unk_0066e460",  # Plug_*
        "gameapi/unk_0066f130",  # Portal_*
        "gameapi/unk_0066f540",  # edGizShadow
        "gameapi/unk_0066fa60",  # GizRandom_*
        "gameapi/unk_0066fe00",  # GizTimer_*
        "gameapi/unk_006763a0",  # Puzzle_*
    ),
    "Characters and movement": (
        "batman/unk_0041d1c0",  # player and creature reset, movement, drawing
        "batman/unk_0042f290",  # ElectricShock_MoveCode
        "batman/unk_004fbc90",  # vehicle torpedoes
        "batman/unk_005be590",  # the game object list: add, find, snap, flicker
        "batman/gameobjects_unk",  # TakeOver*, Tag*: swapping characters
        "gameapi/apiobject_unk",  # APICharacter*, APIObject*: models, animation
        "gameapi/unk_005cf5a0",  # JumpCode, StartBigJump
        "gameapi/unk_005e23b0",  # ClimbObj_*, ledge terrain
        "gameapi/unk_006320a0",  # MovePlayer_Rails
        "gameapi/unk_00637620",  # Tag_*, take-over objects
        "gameapi/unk_00642660",  # SuperCarry_*
        "gameapi/unk_00663810",  # RideObject_*
    ),
    "Level editor tools": (
        "gameapi/unk_0065e640",  # edSpline
        "gameapi/unk_0066dda0",  # edbobs
    ),
}


def area_of(path):
    stem = (path or "").removeprefix("src/").rpartition(".")[0]
    for i, (name, _, _) in enumerate(AREAS):
        if stem in AREA_FILES.get(name, ()):
            return i
    for i, (_, _, pat) in enumerate(AREAS):
        if re.search(pat, path or "", re.I):
            return i
    return len(AREAS)


def opener(people, who):
    """f(sha, name, email, subject) -> (login or None, PR number or None) of
    whoever opened the PR a commit of main is: the account GitHub ties to the
    commit, else the PR's opener (who: authors()), else a contributor of the
    same name."""
    by_sha, by_pr = who
    logins = {p[0].lower(): p[0] for p in people}

    def opened(sha, name, email, subject):
        m = re.match(r"(?:\d+\+)?([\w-]+)@users\.noreply\.github\.com$", email)
        pr = re.search(r"\(#(\d+)\)$", subject)
        pr = int(pr.group(1)) if pr else None
        return (m.group(1) if m else by_sha.get(sha) or by_pr.get(pr) or logins.get(name.lower())), pr
    return opened


def changes(people, who, most=14):
    """The latest commits of main, newest first: [[unix time, sha, PR number or
    None, who, [models], what changed]]."""
    try:
        out = subprocess.run(["git", "-C", str(ROOT), "log", "--first-parent", f"-{most}",
                              "--format=%x01%H%x1f%at%x1f%an%x1f%ae%x1f%s%x1f%B", "HEAD"],
                             capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        return []
    agent, opened, rows = agent_patterns(), opener(people, who), []
    for chunk in out.split("\x01")[1:]:
        sha, t, name, email, subject, message = chunk.split("\x1f", 5)
        login, pr = opened(sha, name, email, subject)
        rows.append([int(t), sha, pr, login or name, sorted(models_of(message, agent)),
                     re.sub(r" \(#\d+\)$", "", subject)])
    return rows


def credits(funcs, lib, people, who=({}, {})):
    """(table, sources): who matched each function, from main's history. A
    function counts for the commit (a squash-merged PR) that first gave it a
    row in config/symbols.csv or, before that file, a non-STUB annotation in
    src/, or did so again after it went back to STUB (moving or renaming it
    later changes nothing), and is credited to that commit's opener(). models_of adds the models. Only functions matched at HEAD count.
    table: [[name, login or None, functions, bytes, [models]]], most bytes
    first. sources: [[name, url, functions,
    bytes]], whose code it was before we matched it: functions whose matching PR
    says it ported them from saga / saga-pc, and the Xiph libraries built from
    upstream source."""
    try:
        out = subprocess.run(
            ["git", "-C", str(ROOT), "log", "--first-parent", "-p", "-U0", "--no-renames", "--reverse",
             "--format=%x01%H%x1f%at%x1f%an%x1f%ae%x1f%s%x1f%B%x1f",
             "HEAD", "--", "src", str(SYMBOL_FILE.relative_to(ROOT))], capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        return [], []
    agent, opened = agent_patterns(), opener(people, who)
    line = re.compile(r"^\+\s*//\s*(FUNCTION|STUB|SYNTHETIC):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)")
    owner, commits = {}, []  # addr -> index into commits, while matched
    for chunk in out.split("\x01")[1:]:
        sha, t, name, email, subject, message, diff = chunk.split("\x1f", 6)
        add, stub = set(), set()
        for l in diff.splitlines():
            m = line.match(l)
            if m and (a := int(m.group(2), 16)) in funcs and a not in lib:
                (stub if m.group(1) == "STUB" else add).add(a)
            elif l.startswith("+0x"):
                add.update(a for a in rows_of(l[1:]) if a in funcs and a not in lib)
        for a in stub - add:  # regressed
            owner.pop(a, None)
        won = [a for a in add if a not in owner]
        if not won:
            continue
        login, _ = opened(sha, name, email, subject)
        commits.append([login or name, bool(login), sorted(models_of(message, agent)),
                        "saga" if re.search(r"\bsaga", subject, re.I) else
                        "xiph" if re.search(r"libvorbis|libogg", subject, re.I) else None])
        for a in won:
            owner[a] = len(commits) - 1
    by, per = {}, defaultdict(list)
    for a, i in owner.items():
        per[i].append(a)
    for i, addrs in per.items():
        who, linked, models, _ = commits[i]
        r = by.setdefault(who.lower(), [who, who if linked else None, 0, 0, set()])
        r[2] += len(addrs)
        r[3] += sum(funcs[a][0] for a in addrs)
        r[4].update(models)
    table = sorted(([w, lg, n, b, sorted(ms)] for w, lg, n, b, ms in by.values()), key=lambda r: (-r[3], r[0].lower()))
    sources = []
    for key, name, url in (("saga", "opensaga.dev: saga and saga-pc", "https://github.com/opensagadev"),
                           ("xiph", "Xiph: libogg 1.1.3 and libvorbis 1.2.0", "https://xiph.org")):
        got = [a for i, addrs in per.items() if commits[i][3] == key for a in addrs]
        if got:
            sources.append([name, url, len(got), sum(funcs[a][0] for a in got)])
    return table, sources


# --- the whole exe: exe-map.tsv -----------------------------------------------
AREA_LABELS = {
    ("headers", "headers"): "PE headers",
    (".text", "game"): "game code",
    (".text", "libraries"): "static libraries",
    (".text", "thunks"): "incremental-link jump table",
    (".text", "padding"): "padding and code not listed as the game's",
    ".rdata": "read-only data",
    ".data": "initialised globals",
    "strings": "strings",
    "functions": "vtables and function pointers",
    "eh": "exception handling tables",
    "debug": "debug directory",
    "other": "constants and tables",
    "padding": "padding to the section's end",
    (".idata", "all"): "import tables",
    (".shr", "all"): "shared section",
    ("CONST", "all"): "NVIDIA API names",
    (".rsrc", "RT_RCDATA"): "raw data resources",
    (".rsrc", "DATA"): "DATA resources",
    (".rsrc", "RT_ICON"): "icons",
    (".rsrc", "RT_GROUP_ICON"): "icon groups",
    (".rsrc", "RT_VERSION"): "version information",
    (".rsrc", "RT_MANIFEST"): "manifest",
    (".rsrc", "directory"): "resource directory and padding",
}


MAP = ROOT / "config/exe-map.tsv"
LITERAL = ("??_C@", "__real@")  # matching.json has these too, the map counts them as strings and constants


def spoken(symbol):
    """A global's name without its decoration."""
    if m := re.match(r"\?\?_7(\w+)@@6B", symbol):
        return m.group(1) + " vtable"
    if m := re.match(r"\?(\w+)@((?:\w+@)*)@[0-9]", symbol):
        return "::".join([*m.group(2).split("@")[-2::-1], m.group(1)])
    return re.sub(r"^_(?=[A-Za-z_])", "", symbol)


def exe_map(units, variables):
    """{sections: [[name, address, bytes in the file]], kinds: [[section, what]],
    runs: [[bytes since the last run's end, size, kind, 1 if src/ makes it, name,
    index into units]]}: everything in the exe but the game's functions, by
    address, as of the last make refresh. A variable of matching.json is one run,
    made only if all of it is. Trailing empties dropped."""
    sections, runs = [], []
    for line in MAP.read_text(encoding="utf-8").splitlines():
        kind, *r = line.split("\t")
        if kind == "section":
            sections.append([r[0], int(r[1], 16), int(r[3])])
        elif kind == "run":
            runs.append([int(r[0], 16), int(r[0], 16) + int(r[1]), r[2], len(r) > 3])
    section = lambda a: next(s[0] for s in sections if s[1] <= a < s[1] + s[2])
    unit = {u: i for i, u in enumerate(units)}
    # `file.cpp:name` is a static's symbol, and a library's has the library in front
    named = sorted((int(v["address"], 16), v["target_size"], spoken(v["symbol"].rpartition(":")[2]),
                    unit.get(next(iter(v["units"]), None))) for v in variables if not v["symbol"].startswith(LITERAL))
    out, i = [], 0  # [start, end, area, made, name, unit]
    starts = [n[0] for n in named]
    for lo, hi, area, made in runs:
        while lo < hi:
            i = bisect.bisect_right(starts, lo) - 1
            a, size, name, src = named[i] if i >= 0 else (0, 0, None, None)
            after = starts[i + 1] if i + 1 < len(starts) else hi
            inside = i >= 0 and (lo == a or lo < a + size)
            end = min(hi, after, a + size if inside and size else hi)
            row = [lo, end, area, made, name if inside else None, src if inside else None, a if inside else None]
            if inside and out and out[-1][6] == a and out[-1][1] == lo:  # the same global goes on
                out[-1][1], out[-1][3] = end, out[-1][3] and made
            else:
                out.append(row)
            lo = end
    kinds, rows, at = {}, [], 0
    for lo, hi, area, made, name, src, _ in out:
        sec = section(lo)
        row = [lo - at, hi - lo, kinds.setdefault((sec, AREA_LABELS.get((sec, area)) or AREA_LABELS.get(area) or area),
                                                  len(kinds)), int(made), name, src]
        while row[-1] is None or len(row) == 4 and not row[-1]:
            row.pop()
        rows.append(row)
        at = hi
    return {"sections": sections, "kinds": list(kinds), "runs": rows}


def two_decimals(value):
    """A percentage to two decimals, cut off, never rounded up: as everywhere."""
    return f"{math.floor(value * 100 + 1e-9) / 100:.2f}%"


def print_numbers(exact):
    print(f"Exact match: {two_decimals(exact['exact_match_percent'])} "
          f"({exact['exact_match_bytes']:,} of {exact['total_bytes']:,} bytes of code and data)")
    print(f"Whole exe: {two_decimals(exact['executable_match_percent'])}")
    print(f"Functions: {exact['exact_functions']:,} of {exact['functions']:,}")


def write_badges(out, exact):
    """The badges at /badges/, which README.md shows: matching.json's three headline numbers."""
    from report import badges

    def percent(name, label, value):
        return badges.Badge(name, label, two_decimals(value), value)

    (out / "badges").mkdir(parents=True, exist_ok=True)
    shown = [percent("exact", "exact match", exact["exact_match_percent"]),
             percent("executable", "whole exe", exact["executable_match_percent"]),
             badges.count("functions", "functions", exact["exact_functions"], exact["functions"])]
    for name, text in badges.files(shown).items():
        (out / "badges" / Path(name).name).write_text(text)


# --- data.json: everything the GitHub Pages site needs ------------------------
def split_files():
    """The files of manifest.py's LAYOUT_EXEMPT. Read, not imported: manifest
    needs pefile, which the workflows that build the site do not install."""
    tree = ast.parse((ROOT / "tools/manifest.py").read_text())
    return sorted(next(ast.literal_eval(n.value) for n in tree.body
                       if isinstance(n, ast.Assign) and getattr(n.targets[0], "id", None) == "LAYOUT_EXEMPT"))


# a definition or a declaration: from the start of its line to its { or ;, with what a constructor initialises
DEFINITION = re.compile(r"^[ \t]*(?!(?:return|else|if|for|while|switch|do|case|typedef|extern(?! \"C\"))\b)"
                        r"((?:__declspec\(\w+\)|[\w:~<>*&, \t\n]|extern \"C\")*?((?:\w+(?:<[^<>;{}()]*>)?::)*(?!__declspec)(?:~?\w+|operator[^\w(;]+|operator \w+))"
                        r"[ \t]*\((?![^()]*\)[ \t]*\()[^;{}#]*?\)[^;{}#()=]*?(?::[^:;{}#][^;{}#]*?)?)\s*([{;])", re.M)
NOT_CODE = re.compile(r"//.*|^[ \t]*#(?:.*\\\n)*.*", re.M)
INCLUDED = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+\.(?:c|cpp))"', re.M)
SPECIAL = {"?_G": "`scalar deleting destructor'", "?_E": "`vector deleting destructor'"} | {"?" + code: "operator" + sign for code, sign in {
    "2": " new", "3": " delete", "4": "=", "8": "==", "9": "!=", "A": "[]", "D": "*", "E": "++", "F": "--", "G": "-", "H": "+", "I": "&", "T": "^", "U": "|",
    "K": "/", "M": "<", "R": "()", "X": "*=", "Y": "+=", "Z": "-=", "_U": " new[]", "_V": " delete[]"}.items()}


def plain(symbol):
    """The name in a symbol, without its parameters, or None."""
    from annotated.counting import msvc_short
    if m := re.match(r"\?(\?(?:_[GEUV]|[2-489ADEFGHIKMRTUXYZ]))((?:\w+@)*)@", symbol):
        return "::".join([*m.group(2).split("@")[-2::-1], SPECIAL[m.group(1)]])
    if m := re.match(r"\?\?\$(\w+)@", symbol):  # a function template's
        return m.group(1) + "<>"
    if m := re.match(r"\?(\?(?:_[GEUV]|\w)|\w+@)\?\$(\w+)@([^@]*)@", symbol):  # a class template's member, with its first argument
        method, template, first = m.groups()
        own = {"?0": template, "?1": "~" + template}.get(method) or SPECIAL.get(method) or method.removesuffix("@")
        first = re.sub(r"^(?:P[AB])?[UV]", "", first)
        return f"{template}<{first}>::{own}" if len(first) > 1 else f"{template}::{own}"
    return None if "?$" in symbol else re.sub(r"@\d+$", "", msvc_short(symbol) or "") or None


def written_in(path, texts):
    """The files a compiled file is made of: itself and the .c and .cpp files it includes."""
    out = [path]
    for name in INCLUDED.findall(texts.get(path, "")):
        for base in (os.path.dirname(path), "src"):
            if (there := os.path.normpath(os.path.join(base, name))) in texts and there not in out:
                out += [p for p in written_in(there, texts) if p not in out]
                break
    return out


def shown(names):
    """({address: file}, {address: name}): where each function of config/symbols.csv is written, and as what: as it is
    defined there, or what its symbol says where the compiler wrote it. Functions of one name in a file
    (overloads) stand in the order of their addresses; if there are more of them than functions, none is picked. One that a
    header defines is only declared in the file."""
    from annotated.symbols import placed
    texts = dict(sources())
    defined = {}  # file -> {(name, "{" or ";"): [definition or declaration]}
    for path, text in texts.items():
        of = defined[path] = defaultdict(list)
        for whole, name, end in DEFINITION.findall(NOT_CODE.sub("", text)):
            whole = " ".join(whole.split())
            if end == ";" and not re.search(r"[ *&]", whole.split("(")[0]):  # a call
                continue
            for key in {re.sub(r"\s+", " ", name).lstrip("_"), name.split("::")[-1].lstrip("_")}:
                if whole not in of[key, end]:
                    of[key, end].append(whole)
    where, src_name, wanted, pieces = {}, {}, defaultdict(list), {}
    for a, (path, symbol) in sorted(placed().items()):
        where[a] = path
        name = plain(symbol)
        wanted[path, name].append(a)
        if name := name if name and "<" not in name else names.get(a) or name:
            src_name[a] = name
    for (path, name), addrs in wanted.items():
        if name is None or "<" in name or "`" in name:
            continue
        if path not in pieces:
            pieces[path] = written_in(path, texts)
        for key in ((n, end) for end in "{;" for n in dict.fromkeys((name, name.split("::")[-1]))):
            found = [(piece, whole) for piece in pieces[path] for whole in defined.get(piece, {}).get(key, [])]
            if found:
                break
        if len(found) in (1, len(addrs)):
            for a, (piece, whole) in zip(addrs, found * (len(addrs) if len(found) == 1 else 1)):
                where[a] = piece
                if ("::" in name) == ("::" in whole.split("(")[0]):  # else it stands in its class, whose name it lacks
                    src_name[a] = whole
        elif len({piece for piece, _ in found}) == 1:
            where.update(dict.fromkeys(addrs, found[0][0]))
    return where, src_name


def write_site(out, funcs, lib, names, state, saga, total, by, hist, who, paid, log, matching):
    where, src_name = shown(names)
    code = {MATCHED: "m", STUB: "s", NAMED: "n", UNKNOWN: "u"}
    fuzzy = fuzzy_scores(stale=True)
    notes = stub_notes(state)
    home = homes({a: f for a, f in funcs.items() if a not in lib}, where)
    units = sorted(set(where.values()) | set(home.values()))
    unit = {u: i for i, u in enumerate(units)}
    rows = []
    for a in sorted(funcs):
        s, gname = funcs[a]
        st = code[state[a]] if state[a] in (MATCHED, STUB) else "l" if a in lib else code[state[a]]
        name = src_name.get(a) or names.get(a) or (None if gname.startswith(("FUN_", "thunk_")) else gname)
        short = (name or "").split("(")[0].split(" ")[-1].lstrip("*&_")
        stub = state[a] == STUB
        row = [a, s, st, name,
               unit[where[a]] if a in where else None,
               saga.get(short) if name else None,
               "confirmed" if METHOD.get(a) == "confirmed" else
               None if a in src_name else METHOD.get(a),
               fuzzy[a][0] if stub and a in fuzzy else None,
               notes[a][0] if stub else None,
               unit[home[a]] if a in home else None,
               1 if stub and a in fuzzy and not fuzzy[a][1] else None]
        while row[-1] is None:
            row.pop()
        rows.append(row)
    areas = [[n, d, 0, 0, 0, 0, 0, []] for n, d in [a[:2] for a in AREAS] + [AREA_REST]]
    for i, u in enumerate(units):
        areas[area_of(u)][7].append(i)
    gone = [f for fs in AREA_FILES.values() for f in fs if not any((ROOT / f"src/{f}{s}").exists() for s in (".cpp", ".c"))]
    if gone:
        print(f"STALE: AREA_FILES in tools/progress.py names no such file: {', '.join(gone)}")
    for a, (size, _) in funcs.items():
        if a not in lib:
            r = areas[area_of(where.get(a) or home.get(a))]
            r[2] += 1
            r[4] += size
            if state[a] == MATCHED:
                r[3] += 1
                r[5] += size
            elif state[a] == STUB:
                r[6] += size
    areas.sort(key=lambda r: (r[0] == AREA_REST[0], -r[4]))
    try:
        sha = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "HEAD"], capture_output=True, text=True,
                             check=True).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        sha = None
    data = {
        "generated": datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds"), "sha": sha, "repo": REPO,
        "total": total,
        "counts": {k: by[k][0] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        "bytes": {k: by[k][1] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        # a function row: addr, size, state (m s n u l), name, unit it is
        # in, saga body, how its name was paired, stub's fuzzy %,
        # stub's blocker, unit it probably belongs to, 1 when the
        # fuzzy % is from before its file last changed; trailing nulls dropped
        "units": units,
        # the files that are not one run of addresses
        "split": split_files(),
        "functions": rows,
        "blockers": [list(b[:3]) for b in BLOCKERS],
        "notes": {a: n for a, (_, n) in notes.items() if n},
        "history": hist,
        "people": who[0],
        "machines": who[1],
        # [name, what it is, functions, matched, bytes, matched bytes, stub bytes, [units]]
        "areas": areas,
        # [who, GitHub login or null, functions, bytes, models], most bytes first
        "credits": paid[0],
        # [time, sha, PR, who, models, what changed], newest first
        "changes": log,
        # [name, url, functions, bytes]: code that was someone else's before we matched it
        "sources": paid[1],
    }
    data["map"] = exe_map(units, matching["data"])
    # the headline numbers
    data["exact"] = matching["progress"]
    shutil.copytree(ROOT / "site", out, dirs_exist_ok=True)
    (out / "data.json").write_text(json.dumps(data, separators=(",", ":")))
    write_badges(out, data["exact"])
    write_report(out, matching)


# --- report.json: objdiff progress report (recomp.fyi, decomp.dev) --------------
# matching.json in objdiff's report format (version 2, JSON), so its totals are
# the site's and the README's: code and data by size, the libraries' included.
# One unit per source file or library object, "unassigned" for what has none.
# CI uploads it as the artifact LEGOBatman_report (progress.yml).
def write_report(out, matching):
    from compare import share
    totals, program = matching["progress"], matching["program"]
    kinds = ("code", "data")
    units = defaultdict(lambda: {"functions": [], "complete": True,
                                 **{k: {"total": 0, "matched": 0, "fuzzy": 0.0} for k in kinds}})

    def add(unit, kind, size, matched, score):
        tally = units[unit][kind]
        tally["total"] += size
        tally["matched"] += size * matched
        tally["fuzzy"] += size * score

    for kind, rows in zip(kinds, (matching["functions"], matching["data"])):
        # what is counted of this kind: rows can overlap and reach into the linker's tables, no byte counts twice
        spans = share.without(*([(int(a, 16), int(b, 16)) for a, b in program[k]] for k in (kind, "linker")))
        starts, end = [a for a, _ in spans], 0
        for address, r in sorted(((int(r["address"], 16), r) for r in rows), key=lambda x: x[0]):
            low, end = max(address, end), max(end, address + r["target_size"])
            i = max(bisect.bisect_right(starts, low) - 1, 0)
            size = 0
            while i < len(spans) and spans[i][0] < end:
                size += max(0, min(end, spans[i][1]) - max(low, spans[i][0]))
                i += 1
            unit = r["units"][0] if r["units"] else "unassigned"
            add(unit, kind, size, r["exact_match"], r["objdiff_percent"])
            units[unit]["complete"] &= r["exact_match"]
            if kind == "code":
                units[unit]["functions"].append(r)
        # the bytes no row has
        add("unassigned", kind, totals[f"{kind}_bytes"] - sum(u[kind]["total"] for u in units.values()),
            0, 0.0)

    def percent(x, total):  # x: 100 times the part; two decimals, cut off
        return 100 * x // total / 100 if total else 0.0

    def measures(group):
        """objdiff's measures of some units."""
        m = {k: {f: sum(u[k][f] for u in group) for f in ("total", "matched", "fuzzy")} for k in kinds}
        functions = [f for u in group for f in u["functions"]]
        exact = sum(f["exact_match"] for f in functions)
        done = [u for u in group if u["complete"]]
        out = {"fuzzy_match_percent": percent(m["code"]["fuzzy"], m["code"]["total"]),
               "total_functions": len(functions), "matched_functions": exact,
               "matched_functions_percent": percent(100 * exact, len(functions)),
               "total_units": len(group), "complete_units": len(done)}
        for k in kinds:
            complete = sum(u[k]["total"] for u in done)
            out |= {f"total_{k}": m[k]["total"], f"matched_{k}": m[k]["matched"],
                    f"matched_{k}_percent": percent(100 * m[k]["matched"], m[k]["total"]),
                    f"complete_{k}": complete, f"complete_{k}_percent": percent(100 * complete, m[k]["total"])}
        return out

    report = []
    for name, u in sorted(units.items()):
        source = name.startswith("src/")
        u["complete"] = bool(u["complete"]) and source
        ms = measures([u])
        sections = [{"name": section, "size": u[k]["total"],
                     "fuzzy_match_percent": percent(u[k]["fuzzy"], u[k]["total"])}
                    for section, k in ((".text", "code"), (".data", "data")) if u[k]["total"]]
        functions = [{"name": f["name"], "size": f["target_size"],
                      "fuzzy_match_percent": percent(f["objdiff_percent"], 1),
                      "metadata": {"virtual_address": int(f["address"], 16)}} for f in u["functions"]]
        meta = {"complete": u["complete"]} | ({"source_path": name} if source else {})
        report.append({"name": name, "measures": ms, "sections": sections, "functions": functions,
                       "metadata": meta})
    (out / "report.json").write_text(json.dumps(
        {"measures": measures(list(units.values())), "units": report, "version": 2, "categories": []},
        separators=(",", ":")))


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
    if "--write" in argv:
        i = argv.index("--write") + 1
        out = Path(argv[i]) if i < len(argv) and not argv[i].startswith("--") else ROOT / "build/site"
        out.mkdir(parents=True, exist_ok=True)
        who = crew(argv[argv.index("--contributors") + 1] if "--contributors" in argv else None)
        accounts = authors(argv[argv.index("--authors") + 1] if "--authors" in argv else None)
        write_site(out, funcs, lib, names, state, saga_bodies(), total, by, history(funcs, lib), who,
                   credits(funcs, lib, who[0], accounts), changes(who[0], accounts), matching)
        write_todo_list(out / "todo.md", funcs, state, names, by)
        print(f"site: {out}/index.html, todo: {out}/todo.md")
    if "--complete" in argv and (left := sorted({*unmatched(state), *results.unfinished()})):
        sys.exit(f"progress: {len(left)} game functions are not matched: "
                 + ", ".join(f"{a:#010x}" for a in left[:10]) + (" ..." if left[10:] else ""))


if __name__ == "__main__":
    main(sys.argv[1:])
