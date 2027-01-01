# how a match is checked

CI has no copy of the game, so it can't compare our code with the original.
`config/retail-hashes.csv` lets it anyway: a hash of the original's bytes, for
each function and variable. `make check` compiles `src/`, fills in every
address and compares the hashes. The other opensaga decomps check theirs the same way.

```
make check     # what CI runs (needs VC8, not the exe)
make refresh   # rebuild it and the other generated files (needs the exe; maintainers)
```

`.github/workflows/build.yml` is the same in every opensaga decomp. Its steps are in
`tools/decomp-tools/.github/actions/check/`, and run as separate jobs, side by side:

| job | runs |
|---|---|
| check (source) | `make check-source`: the format, and no more `#pragma optimize`, `asm`, local `volatile` and the like than `config/oddscan-budget.json` allows |
| check (matches) | that no hash main has was altered, that `matching.json`, `README.md` and `docs/badges/` are what `results` makes of `src/`, which compares everything as `make check` does, and that `src/` links (`make link`, without the original's resources) |
| check (tools) | `selfcheck`: the shared tools still find mistakes. Only when the version of `tools/decomp-tools` changes |
| build | the required status: passes only if every job above did |

A PR that only touches root `*.md` (not `README.md`), `docs/` (not `docs/functions/` and `docs/badges/`) or `LICENSE`
compiles nothing, and `build` still reports.

Before Alfred merges a PR himself he also looks at its `matching.json`: no function may be less than exact that was
exact on main, and the sizes of the original may not change (`lost()` in `tools/alfred.py`).

Where it sits among the other generated files: `docs/pipeline.md`.

## what's in it

`address,size,sha256`, with the first 128 bits of the hash, for

- every length that a function of the game could have at each possible start
- every variable that `src/` defines
- every string literal, float constant, import and thunk that
  `config/symbols.csv` names. An import has the hash of its name

It is written from the exe by `tools/decomp-tools/decomp.py retail`, a part of `make refresh`.
The rows of functions need only the exe, `config/functions.tsv` and
`starts.txt`, never `src/`, so a PR can't change what it's checked against. A
variable that is new, or has changed size, fails until its hash is added.
`src/` does reach `functions.tsv` between two refreshes: it is Ghidra's dump,
and `make ghidra-import` seeds Ghidra with the starts and matched sizes in
`src/` (merged, checked code). Read its diff before committing it.
`config/starts.txt` lists the starts nothing in the exe points at, and
the few the exe gets wrong.

## what src/ may not carry

Code or data that nothing compares with the original could still be run by
`make play`, so `make check` refuses it (`tools/decomp-tools/annotated/surface.py`):

- files other than `.c`, `.cpp` and `.h`, dotfiles, symlinks (in `docs/functions/`,
  anything but `.md`)
- linker directives, `#pragma`s other than a short list, `#import`, `#using`,
  `__if_exists`, `__DATE__`, `__TIME__`, `__TIMESTAMP__`
- `__FUNCDNAME__`, and a string that reads like a build date or time
- `__FILE__` used so that the code depends on where the repo lies: every
  statement that has the path in it after the preprocessor is pinned (`path`
  below) and may only pass it to a function called by its plain name, and its
  users are compiled a second time, from another directory. For the original's
  path write `SOURCE_DIR "\\nu2api\\..."` instead: that is compared

What exists today of the following is pinned by content in
`config/unchecked.tsv`; anything else fails, and so does editing one of them:

| kind | what is pinned |
|---|---|
| `fn` | a compiled function without a row in `config/symbols.csv`: inlines, templates and dynamic initialisers too, unless its code equals that of one with a row |
| `data` | a variable or string with a value, or part of one, that no matched function's operand led to |
| `eh` | exception tables, unwind and catch funclets |
| `sec` | a section the game's code has no need for (`.CRT$XCU`, TLS, ...) |
| `pp` | a preprocessor branch the build doesn't compile, and a `##` |
| `path` | a statement with `__FILE__` in it, however it is spelled, and how the function it is passed to is declared |
| `dup` | a name defined in more than one file |

`tools/decomp-tools/decomp.py manifest allow` rewrites the file. Nothing runs it automatically, and
a changed line is the maintainer's to review. So a PR that adds, edits or
renames a function without a row in `config/symbols.csv`, or names an address
for the first time without a row, isn't a PR that merges itself.

## what a pass proves

The function has exactly the original's bytes, addresses included, once it is
linked where the original is. The addresses come from `config/symbols.csv` and
nowhere else. So loading the wrong global, calling the wrong function or a wrong
struct offset fails, and so does a name that has no address there. A variable has
to hold the original's bytes in the same way, the pointers in it included. The
functions of the libraries that the original is linked with, such as the C runtime,
are compared too, from the library's own file. And no game code may be left out:
`GAP` names a stretch that no function has.

`config/symbols.csv` also has rows for what has no name in the source: string
literals (`??_C@...`), float constants (`__real@...`), imports (`__imp_...`), and
the incremental-link thunks (`@ILT+N(NAME)`) through which the original calls some
functions. `tools/decomp-tools/decomp.py retail` keeps those up to date. Two names for one
address have a row each; the one without a size is the second.

A hash only tells that something differs. `DIFF` says which function, and what is
missing if it is an address; `make match FUNC=0x...` shows the rest, with the exe.

**Layout:** the linker lays one translation unit out contiguously, so the
matched functions of one `.cpp` must sit in one address range that no other
file's functions interleave with. `make check` fails with `LAYOUT` naming both
files and the functions that cross. Files that don't hold yet (names from the
Mac build that mix several originals, functions filed in the wrong place) are
listed with a measurement in `LAYOUT_EXEMPT` in `tools/settings.py`; split the
file and delete its entry (an entry that no longer interleaves is an error).
Folded inlines and templates that land elsewhere go in the same table.

**Duplicates:** `make check` fails with `DUP`, naming both `file:line` places,
when one address has two functions, or when VC8
rejects a redefinition (C2084, C2011, C2374, C2086, C2370). Functions in
different files that merely share a name are fine.

CI also refuses, in `src/`: inline asm, `_emit`, `naked`, custom code sections
(hand-written bytes aren't decompiling), odd file names, `#line`, symlinks, and
includes from outside `src/` and the toolchain. And in `docs/functions/`: a note
for a function that is matched now and doesn't say so (a `[confirmed]` line
with "matched" in it), because what it says blocks the function is history.

**Asm:** "the compiler won't give me these bytes" is not a reason for asm. That
function stays C, and doesn't merge until it matches. The exceptions are
listed in `ASM` in `tools/settings.py`, for functions that were asm in the
game's own source. An entry pins one exact function by hash, so changing a
single character of it fails CI, and it has to match. Only the maintainer adds
one, in a PR that shows both of these:

- instructions or an order VC8 never generates from C, intrinsics included;
  a low score or many failed tries prove nothing
- source for it that isn't the disassembly typed over (`CpuDetectFeatures` is
  in saga-pc). Without that it doesn't merge: disassembly doesn't go in the repo

The only exception to this: `NvAPI_Initialize` (`0x0053247a`) and `NVPMInit`
(`0x00532826`). They are NVIDIA's, not the game's, were asm in its libraries, and
have no source that can be used, so they are written from the disassembly.

## what it publishes

- **in the clear:** addresses, lengths and names. Anyone with the game gets them
  from Ghidra.
- **hashed:** the rest. A hash can be brute-forced only when few bytes are
  unknown, which means thunks, functions of a few instructions, small variables,
  constants and short strings.

For scale: every function already matched in `src/` compiles to the exact
original bytes (https://lb1.dev has the count). That's what a matching
decomp is.

## when it's wrong

`make check` says `the original's could be N B` or `has no hash there` but
`make match` says MATCH: open an issue with the address. Fix goes in
`starts()`/`ends()` in `annotated/hashes.py` of the shared tools (or `starts.txt`), then regenerate.
