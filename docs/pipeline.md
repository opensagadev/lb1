# pipeline

What is checked against what, which files are generated, and who regenerates
them. Read this before changing a tool, or when you wonder whether something
is out of date.

## what decides

One thing decides whether a function is matched: **`make check`**
(`tools/decomp-tools/decomp.py manifest verify -s`). It compiles `src/` with VC8 and compares
every function and variable of `config/symbols.csv` with `config/retail-hashes.csv`,
hashes of the original (`docs/manifest.md`). It needs no exe, so CI runs exactly that:
on every PR and every push to main, from a fresh checkout
with only the compiler cached. CI's answer is the final one.

The rest are closer or faster looks at the same question:

| run | what it adds | needs |
|---|---|---|
| `make match FUNC=0x...` | the diff against the real bytes, instruction by instruction, and wrong globals and callees | VC8, exe |
| `make match` (no `FUNC`) | what only the whole tree shows: vtable slots, and game code no matched function has (see below) | VC8, exe |
| `tools/decomp-tools/decomp.py reloccheck` | what each relocation points at, and the initial value of every variable of ours it points at (by the type the compiler recorded), read from the exe. | VC8, exe |
| the pre-commit hook | both of those and `make check`, on the files you staged (every file when a header is staged) | VC8, exe |

`make match` exits nonzero on any of:

- `DIFF`: other bytes, or an operand that does not point where the exe's does:
  another CRT function, global or offset, or a number typed where the exe has
  the address of a thunk, function, variable or string.
- `WRONG`: a symbol that would need two addresses, or an external name or
  variable with two rows in `config/symbols.csv`;
- `VTABLE`: a slot of one of our vtables naming another function than the exe's;
- `GAP`: bytes in the game's ranges that are neither padding, the thunk table,
  a matched function nor the nvapi assembly.

**What CI cannot see**, having no exe: nothing that `make match`
fails on. What has no hash yet (a new or resized variable) fails instead of
passing. Neither compares exception tables and funclets, or functions without a
row. `make check` holds these as they were when the maintainer last reviewed
`config/unchecked.tsv` (`docs/manifest.md`): it can't tell that they are right,
only that they haven't changed.

Every function that `config/symbols.csv` gives an address has to be byte-exact:
`make check` fails for any other, however well it plays, so only exact ones
merge.

## what is counted

`make progress` prints the numbers of `matching.json`, which the README
and https://lb1.dev show too: exact match, whole exe and functions. The game's functions
are every function Ghidra found in the game runs of
`.text` (`CODE` in `tools/settings.py`) that isn't a named library function
(`config/functions.tsv`), corrected where Ghidra has a size wrong or
missed one (`config/sizes.tsv`). A matched function counts the bytes
it compiles to, which are the exe's. A row
outside the game runs is checked like the rest and not counted;
`make progress` then prints `NOT COUNTED`.

`make match` prints `N/M bytes matched` over the functions with a row it
compiled.

The site's map shows which bytes of the exe `src/` produces. Game code is live
from `src/`; the rest is as of the last `make refresh` (`config/exe-map.tsv`;
`config/link.tsv` has the totals, and `tools/decomp-tools/decomp.py linkstat` says how each
is counted).
The names of the variables on it come from `matching.json`.

## written by hand

| file | what |
|---|---|
| `src/**` | the code |
| `config/symbols.csv` | the address of each function and variable, one row each: `address,symbol,size,ctype,unit`. The address is a function's identity; its name and file can change. `make symbols` brings the names, sizes and files up to date from `src/`; a new address is given with `make symbols SET="0x... name"` |
| `docs/functions/**` | notes (`docs/functions/README.md`) |
| `config/confirmed.txt`, `rejected.txt` | names checked by hand, and Mac pairings proven wrong |
| `config/starts.txt` | function starts `tools/decomp-tools/decomp.py retail` can't find by itself |
| `config/skip.txt` | addresses `make new` shouldn't offer at random |
| `config/mac-1.0.1.nm` | the Mac build's symbol table |

## generated and committed

Never edited by hand. `make refresh` regenerates all of them, in this order.
It needs the exe, so the maintainer runs it on main and commits what changed.
Only the last row also changes in a PR.

| file | made from | by |
|---|---|---|
| `config/functions.tsv` | Ghidra's stats dump: its rows inside the game code (`CODE` in `tools/settings.py`) | `tools/decomp-tools/decomp.py progress --functions` (skipped without the Ghidra project) |
| `config/pc-names.csv` | exe, Mac binary, `mac-1.0.1.nm`, `functions.tsv`, `confirmed.txt`, `rejected.txt` | `tools/mac/macnames.py` (skipped without the Mac binary) |
| `config/retail-hashes.csv`, and the literals, imports and thunks of `config/symbols.csv` | the exe, `functions.tsv`, `starts.txt`, the variables in `src/` | `tools/decomp-tools/decomp.py retail` |
| `docs/mapping/linkmap.md` | exe, Ghidra's stats dump | `tools/decomp-tools/decomp.py linkmap` (skipped without the Ghidra project) |
| `config/sizes.tsv` | exe, `config/symbols.csv`, the compile | `tools/decomp-tools/decomp.py progress --refresh` |
| `config/link.tsv`, `exe-map.tsv` | exe, `src/`, the toolchain's libraries, `sizes.tsv` | `tools/decomp-tools/decomp.py linkstat` |
| `matching.json`, and from it the numbers in `README.md` and `docs/badges/` | exe, `src/`, the toolchain's libraries, the exe that `make link` links | `tools/decomp-tools/decomp.py results` |

`matching.json` has the same format as in every opensaga decomp: each function and variable, exact, different or unwritten,
and three percentages. Fuzzy and exact match are over all code and data, the libraries' included, and whole exe match compares
the linked exe with the original byte by byte. A PR that renames, moves or adds something brings `matching.json` up to date
with `tools/decomp-tools/decomp.py results`, which needs the compiler but no exe. CI runs it too and fails when the file is another one. The whole exe match only
changes with a refresh, and so do the sizes of the original in `program`: Alfred does not merge a PR that changes them, unless it is the refresh's own. Alfred's comment on a PR lists what changed in the file.
`results` also writes the numbers into `README.md` and its badges, `docs/badges/*.svg`; CI fails when they are not
those of `matching.json`. The site and `report.json` are made from it on each deploy.

The hashes of functions never depend on `src/`, and CI fails when a hash that main
has was altered, so a PR can't change what it is judged against. A PR that changes only `src/`, `config/symbols.csv`, `matching.json` and its numbers in `README.md` and `docs/badges/` merges itself when `build` is
green (`tools/alfred.py`; `docs/functions/` too, if a maintainer wrote it); one that
touches anything else, `tools/`, `.github/` or the `Makefile` say, needs the
maintainer (`.github/CODEOWNERS`). `src/` does reach the next refresh:
`make ghidra-import` seeds Ghidra with the function starts and matched
sizes in `src/`, so `functions.tsv`, and the hashes made from it, follow
merged code. Read their diffs before committing them.

What pins the inputs that are not in the repo:

- the exe: `config/checksum.sha1`. `make refresh` refuses any other.
- the Mac binary (`res/orig/donors/mac/LEGO Batman`): its sha256 is in
  `tools/mac/macnames.py`, the only tool that reads it, which refuses any other.
- Ghidra's stats dump (`ghidra/LEGOBatman.exe.stats.tsv`, written by
  `make ghidra-import`, `make ghidra-sync` and `make fid`): nothing. It depends
  on the Ghidra version, its analysis options and `src/` at import. What is
  tracked is what comes out of it,
  `functions.tsv` (and `pc-names.csv` through it) and `docs/mapping/linkmap.md`, so a different
  analysis shows up as a diff after `make refresh`, to be read before it is
  committed. A dump that lacks a function `functions.tsv` lists and `src/`
  has comes from an older project: `make refresh` refuses it.

Some of them fall behind as `src/` moves. None can make a wrong match pass;
they feed the site and `make next`:

- `sizes.tsv` has the exact size of every matched function Ghidra sized
  wrongly or missed: what it compiles to, which is what the exe has. A
  function matched since the last refresh is counted at the longer of
  Ghidra's size and the shortest one with a hash, and no start of Ghidra's inside
  it counts, so a merged match or a fixed length shows without waiting for a
  refresh. That can be short of the real size (a switch's jump table) and is
  never over it. After `make refresh` the matched bytes that `make progress`
  counts equal those of `make match` to the byte.
`make refresh` followed by an empty `git status` means nothing was stale.

## the audit

CI has no exe, so it judges `src/` against hashes. After every merge
that changes what is built, within about 45 minutes while it is on, the
maintainer's machine judges main against the exe itself:
`tools/alfred.py audit` runs `make match` and `make check` on main's
head, then, as the repo's GitHub App (Alfred):

- posts the commit status `exe` on that commit, with `make match`'s
  last line (on failure, that of the check that failed): it shows beside the
  commit on GitHub.
- on failure, opens an issue labelled `audit` (or adds to the open one) with
  the `DIFF`/`WRONG`/`VTABLE`/`GAP`/`MISS`/`LINT`/`LAYOUT` lines; on the next
  success, closes it.
- on success, runs `make refresh`. If a tracked file changed, the diff
  becomes his one open PR from branch `alfred/refresh`, replaced by each later
  run. The machine merges it as the maintainer once `build` is green, so the
  numbers that need the exe follow main by themselves. If
  `functions.tsv` changed, or a hash that `config/retail-hashes.csv` had was
  altered or removed, it waits for him: those decide what counts as matched.

Only those verdict lines leave the machine: no bytes of the exe, no
disassembly. A check that could not run (no compiler, no exe) is no
verdict: the audit stops, posts nothing, and the timer's unit shows as
failed. The App needs Commit statuses read/write for the status, on top of
what `.github/workflows/pr.yml` lists.

Setup, once, on the machine that has `res/orig/` and the toolchain:

- a checkout of its own that nothing else uses (the audit resets it to
  main's head each time), with `res/orig/LEGOBatman.exe`, the Ghidra project and the
  toolchain reachable as in `CONTRIBUTING.md`;
- the App's private key in `~/.config/lb1-alfred/key.pem` (mode 600) and its
  client id in `~/.config/lb1-alfred/client-id`;
- a timer that runs every 30 minutes and, if main has moved, does in that
  checkout `git fetch` and `git checkout --force --detach` of main's head,
  `tools/alfred.py audit` inside `nix develop`, and the merge above. Set
  `$VC8`, `$WINSDK6` and `$DXSDK` inside it, not before: the dev shell points
  them at `build/tools/`.

To refresh without waiting for the timer, start by hand the unit it starts
(`systemctl --user start lb1-audit.service`). It does nothing if main's head
already has its `exe` status.

## generated, never committed

- `build/`: one object per source file, shared by all the commands of
  `tools/decomp-tools/decomp.py`. Each
  records the files the compiler read for it and is rebuilt when the source,
  one of those files, the flags or the toolchain changes, or when a file of
  the same name appears in `src/` (it could be found first). `make clean`
  is always safe. The compiler and the reference sources are in `build/` too.
- `build/sagapc-map.tsv` (`tools/decomp-tools/decomp.py twinmap`), `build/sib.json`
  (`tools/decomp-tools/decomp.py siblings`), `build/statics.jsonl` (`tools/decomp-tools/decomp.py statics`) and
  `build/rows/`: what `tools/decomp-tools/decomp.py func` shows about a function (`docs/agents.md`).
- The site: everything about it is in `site/`, and nothing outside uses that
  folder. CI builds it with `site/build.py` on every push to main
  (`.github/workflows/progress.yml`). Run by hand, that writes the same into
  `build/site/`, from tracked files only.

## when something big changes

| what changed | what to do | what catches a miss |
|---|---|---|
| a shared header or struct layout | nothing extra: every file that includes it is recompiled | the hook and CI print `DIFF` for each function that no longer matches; fix it or put the function back |
| a function moves to another file | move it, `make symbols` | `make check`: `LAYOUT` if the file's functions now interleave with another file's |
| a real name turns up | rename it in `src/`, `make symbols` | the hook warns when `src/` contradicts `confirmed.txt` |
| a function Ghidra missed | write it, `make symbols SET="0x... name"`. If `make check` says it `has no hash there`, add the address to `starts.txt`; the maintainer runs `make refresh` | `make check` fails until `config/retail-hashes.csv` has it |
| a function becomes matched | delete its `docs/functions/` note, or add `[confirmed] matched` to it | `make check`: `LINT` naming the note |
| the Ghidra analysis is redone | `make refresh` | the diffs of `functions.tsv` and `retail-hashes.csv` show every function whose bounds moved, and `make check` judges all of `src/` against the new hashes |
| matched code turns up outside the game code that is counted | add its region to `CODE` in `tools/settings.py`, `make refresh` | `make progress` prints `NOT COUNTED` with the number of functions and the first address |
| a tool changes what it writes | `make refresh` in the same PR | CI runs the new tool on the new files |
