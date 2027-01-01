# contributing

Help is welcome: humans, AI agents, or both. All of the game code is matched.
The work now is names, types, prototypes and an exe that links, with every
function still matching.

## 1. set up

You need your own copy of the game from GOG: its exe is the one being
decompiled, and Steam's is another build (`docs/mapping/recon.md`). Nothing from the
game is in this repo and nothing ever will be. Full details are in
`docs/setup.md`; the minimum to build and check is:

```
git clone --recurse-submodules https://github.com/opensagadev/lb1
cd lb1
nix develop          # or the manual path in docs/setup.md
make hooks           # once per clone. Without nix: make setup, then . .venv/bin/activate
# copy LEGOBatman.exe from your install into res/orig/
make verify          # sha1 must be the one in config/checksum.sha1
make match           # should end with 0 differ
```

In a clone from before the folders had the names of the other decomps, move your
own files once:

```
mkdir -p build res
mv orig res/orig
mv toolchain build/tools
mv ref build/reference       # if you have it
git submodule update --init tools/decomp-tools
```

Ghidra (`make ghidra-import`, 30-60 min) is optional: `make new` and
`make match` don't need it, but it is the easiest way to read the original.

## 2. say what you're taking

Comment on the issue ([#55](https://github.com/opensagadev/lb1/issues/55), [#35](https://github.com/opensagadev/lb1/issues/35), [#12](https://github.com/opensagadev/lb1/issues/12),
[#468](https://github.com/opensagadev/lb1/issues/468)) before a large change, or open one.

## 3. keep it matching

```
make match                     # every function; must end with 0 differ
make match FUNC=0x5b2cc0       # one function
make diff FUNC=0x5b2cc0        # side by side even when it matches
tools/decomp-tools/decomp.py func row 0x5b2cc0       # everything known about one
```

- **matched** = a function with a row in `config/symbols.csv` that
  `make check` accepts (CI runs the same; `make match` shows the diff on the
  way there). Every function of the game code has one.
- **a change stops a function matching?** Fix it or drop it. Don't take
  its row out of `config/symbols.csv` for the sake of a cleanup.
- **exact, but only with an odd line?** It needs a `// Exact, but this spelling
  is a guess: ...` comment saying why, and must not change behaviour.

### which file

The tree under `src/` mirrors TT's (`nu2api/`, `gameapi/`, `batman/`, see
`docs/mapping/recon.md`), and one function goes in the file TT had it in. `make new`
chose it for most of them. By hand: a source file is one contiguous run of the exe, and
`docs/mapping/linkmap.md` brackets every address between files the exe names. If
nothing pins the file, use the directory the bracket implies and a
placeholder, `unk_<addr>.cpp`. Move it when evidence arrives, and run
`make symbols`: the address is the function's identity, not the file.

### writing it

The source has no addresses above functions and variables. `config/symbols.csv`
says which address each has, one row per function or variable:

```
address,symbol,size,ctype,unit
0x0058b6b0,?SetUnk0095d230@@YAHH@Z,16,,gameapi/unk_0058b6b0.cpp
```

```cpp
int SetUnk0095d230(int value)
{
    int old = g_unk_0095d230;
    g_unk_0095d230 = value;
    return old;
}
```

- Renamed, moved or removed something? `make symbols` brings the rows up to
  date and says what it changed; commit the file with the source.
- A new function or variable: `make symbols SET="0x0058b6b0 SetUnk0095d230"`
  gives it its address. A variable's row has no size.
- A name that only its file has (`static`) is written `file.cpp:symbol`.
- Unknown name: describe what it does and keep the address in the name
  (`SetUnk0095d230`, `struct Unk0051e8d0`). Never invent a plausible one;
  that is how wrong names become permanent.
- Structs: declare only the fields you have evidence for and pad the rest
  (`unsigned char pad[N]`), so offsets are explicit.
- Declare a function the way it is defined.

### when it differs

`make match` prints original and recompiled side by side, `!` on the lines
that differ. Usual causes: operation order, a field's type (`int` against
`float`), a missing `const`, inlining, the calling convention.

- Read the page of the shared [compiler notes](https://github.com/opensagadev/decomp-tools/blob/main/notes/README.md)
  (`tools/decomp-tools/notes/`) for your kind of diff before fighting the
  compiler: most diffs have been seen before. Add what you learn there.
- `tools/decomp-tools/decomp.py func why 0x...` gives the score and names the source lines behind each
  differing spot; `tools/decomp-tools/decomp.py func row 0x...` prints all there is to know before you
  write. [`docs/agents.md`](docs/agents.md) has the rest of the fast tools.
- `tools/decomp-tools/decomp.py fingerprint 0x...` lists what your code does that the original does
  not, whatever the registers: calls, branches, reads and writes, frame. Fix
  them in that order.
- `tools/decomp-tools/decomp.py permute 0x...` tries source variations; see its header.

## 4. send a PR

- Commit through the hooks (`make hooks`). They format and re-check the files
  you touched (the whole tree if a header changed) with `make match`
  (bytes and what they refer to) and the hashes CI uses, so green here is
  green there. Don't use `--no-verify`.
- Smaller PRs merge faster: one file or subsystem is ideal.
- Title it `area: what changed` (`gameapi: one definition of GIZMO_s`); it
  becomes the commit subject.
- A PR that changes only `src/` (not `src/lib/`), `config/symbols.csv`, `matching.json` and the numbers made from it in `README.md` and `docs/badges/` needs no review: Alfred merges it once `build`
  is green and the branch has all of `main`. One that touches anything else
  waits for the maintainer, `docs/functions/` included unless a maintainer wrote it. So
  does one whose code `make check` can't judge: it is red until the maintainer
  has pinned that (`docs/manifest.md`, "what src/ may not carry").
- CI re-checks every match without the exe (`make check`, same thing locally;
  how: `docs/manifest.md`). Red means something doesn't match; Alfred's
  comment on the PR says what and how to fix it (below).
- Before a commit: `make proof`. It formats, brings `matching.json`, with the
  README's numbers, up to date, and runs the checks. It needs the compiler. With
  the exe it also brings `config/symbols.csv` up to date after a rename or a
  move, and compares with the exe. CI fails when `matching.json` is not up to
  date.
- The other generated files (`config/*.tsv`, `*.csv`, `docs/mapping/linkmap.md`) aren't
  updated in a source PR: the maintainer regenerates them on main with
  `make refresh`. What is derived from what: `docs/pipeline.md`.

### Alfred

`lb1-alfred[bot]` is the repo's GitHub App. His notes on PRs come
from a program (`tools/alfred.py`), not a model: every word of them is in that
file, and nobody reads a reply to them. He keeps **one comment per PR** and
edits it as the PR changes, so there is never a second one to look for. A
returning contributor's PR that merges itself and needs nothing said gets no
comment at all, and neither does his own refresh PR. Where a function or a
headline number in the PR's `matching.json` differs from the merge base's, the
comment ends with a matching report that lists what changed.

Comments signed "Alfred, by Claude" are different: an AI that keeps the issues
(status, labels, links, closing) wrote them, and replies to those are read
while it is on duty.

What his comment can say, and what to do:

| he says | meaning | you do |
|---|---|---|
| welcome | your first PR here | nothing |
| "I will merge it" | nothing changed outside `src/`, `config/symbols.csv`, `matching.json` and its numbers in the README (or `docs/functions/`, by a maintainer) | nothing; it merges when `build` is green |
| "needs the maintainer's review: ..." | why it needs the maintainer; he requests the review | wait for review, or take out what is named |
| "I merged `main` into your branch" / "have merged it into your branch" | `build` runs again | `git pull` before you push to it |
| "did not let me update your branch" | GitHub refused him that | `git fetch origin && git rebase origin/main`, `git push --force-with-lease` |
| "did not let me merge this" | GitHub refused, for the reason he quotes | nothing, unless the reason names something of yours |
| "holds CI for new contributors" | the maintainer has to allow your first CI run | wait |
| "This is a draft" | no review is asked for yet | mark it ready when it is |
| "Please change the title" | not `area: what changed`; the `pr` check stays red | `gh pr edit N --title "area: what changed"` |
| "has merge conflicts" | conflict with main | `git fetch origin && git rebase origin/main`, fix, `git push --force-with-lease` |
| "`build` passed" / "did not pass" | CI is done: a table of how each of its jobs ended, and the lines of those that failed | see below |
| "N commits behind `main`" | CI checks your branch merged with main, so rules newer than your branch apply | rebase, then `make check` shows the same locally |
| "Matching report" | the functions and headline numbers your `matching.json` changes | check that it is what you meant |
| "Merged into `main` as ..." / "on lb1.dev" | done; you are credited on [lb1.dev](https://lb1.dev/#credits) | nothing |

The lines he quotes from a red `build` are `make check`'s own:

- `DIFF  <addr> <name>: ...` a function of `config/symbols.csv` whose bytes or
  relocation targets disagree with the original. `make match FUNC=0x<addr>`
  shows the difference; if it will not match, put the function back.
- `LINT  <file>: ...` a rule about a file (a `docs/functions/` note for a function
  that is matched now, a source file the checker refuses). The line says
  the fix.
- `LAYOUT  ...` a matched function in a file whose address range it falls
  outside. `make brief FUNC=0x<addr>` names the file it belongs in.
- `DUP  ...` the function or address is already defined at the place named.
  Edit that one. If yours is a different function, give it a different name
  (names need not be exact); never add a second row for one address.
- `VTABLE  ...` a class has another virtual function in that slot than the
  original: check their order and which ones it overrides.
- `GAP  ...` a stretch of the game no matched function has any longer: a
  function was changed or removed. If you renamed or moved it, run
  `make symbols` and commit `config/symbols.csv`.
- `source`: the format differs (`make fmt`), a form that `config/oddscan-budget.json`
  counts is used more often than it allows, or a float has more digits than it
  needs (`tools/decomp-tools/decomp.py floatlit --fix`).
- `matching.json`: it, the README's numbers or the badges are not what `src/` gives: run `make proof` and commit the result.
- `link`: `src/` no longer links: a name is missing or defined twice. `make link` shows the same.

The next run's result replaces this one's. He also runs the audit
against the real exe (commit status `exe`, `docs/pipeline.md`).

### no test files

`make check` is the test: `src/` compiles to the bytes of the original. We
don't add unit tests, test files or test CI steps, and a PR that adds one
will have it removed. That includes a regression test for a `tools/` fix.
Small tool changes are verified by reading them; run the tool with your
change and say what you ran in the PR body. If a tool grows complicated
enough to want a test suite, open an issue and we'll decide first.

## shared headers

Struct layouts and globals live in shared headers (`*_unk.h` etc.), and a
wrong field can break functions you never touched. Edit them freely, but
always run a full `make match` after (the hook does this when a header is
staged). If cleanup is blocked on a type nobody has worked out yet, open an issue
with the `struct` label naming the type and the functions that use it.

## AI agents

Fully allowed. Agents follow [`AGENTS.md`](AGENTS.md), and
[`docs/agents.md`](docs/agents.md) for speed. The same rule applies to
everyone: it counts if it matches. A prompt to start one:

```
You're contributing to LB1. Read AGENTS.md and docs/agents.md. Take one type from #55 or
one group of prototypes from #35, say so on the issue, and keep `make match` at 0 differ.
Open one PR.
```

One hard rule, for transparency: a commit an AI helped write ends with a
trailer naming it, e.g. `Co-Authored-By: Claude <noreply@anthropic.com>`.
The site's credits read it
(`site/agent-trailers.txt`; add your tool's if it's missing).

## never commit

Game files, exes or DLLs, disassembly dumps, the Ghidra project, or anything
from leaked or confidential sources. `res/orig/`, `ghidra/` and `build/`
are gitignored for a reason.
