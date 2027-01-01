# LB1 — see docs/setup.md for what each tool is and where it comes from.

# --- inputs ------------------------------------------------------------------
ORIG        ?= res/orig
# the exe the ghidra and refresh targets read: GOG's, or the demo
EXE         ?= $(ORIG)/LEGOBatman.exe

# --- compiler (make vc8) ----------------------------------------------------
TOOLCHAIN ?= $(or $(LB1_TOOLCHAIN),build/tools)
# its folder there, for the compiler that tools/settings.py names
MSVC      := $(shell python3 tools/decomp-tools/vc8/compilers.py tools/settings.py)
VC8       ?= $(TOOLCHAIN)/$(MSVC)
WINSDK6   ?= $(TOOLCHAIN)/$(MSVC)/PlatformSDK

# =============================================================================
all: build

build: link

# GOG's LEGOBatman.exe is the build we match
verify:
	@echo "$$(cut -d' ' -f1 config/checksum.sha1)  $(ORIG)/LEGOBatman.exe" | sha1sum -c -

# link src/ and the libraries into build/LEGOBatman.exe (tools/exe.py)
link: $(VC8)/bin/cl.exe
	python3 tools/exe.py

# what make match and make link made; the compiler and the reference sources stay
clean:
	rm -f build/*.obj build/*.d build/*.moved build/LEGOBatman.exe build/LEGOBatman.map

# before every commit: format, bring config/symbols.csv and matching.json up to date, check against the hashes as CI
# does, and compare with the exe if there is one
proof:
	@$(MAKE) --no-print-directory fmt
	tools/decomp.py symbols
	tools/decomp.py results
	@$(MAKE) --no-print-directory check
	@if [ -f "$(EXE)" ]; then \
	   tools/match.py > build/match.log 2>&1 || { grep -E "^(DIFF|MISS|  wrong)" build/match.log || tail -20 build/match.log; exit 1; }; \
	   tail -1 build/match.log; \
	 else echo "proof: no $(EXE), so nothing was compared with it"; fi

# compile every function of config/symbols.csv and diff it against res/orig/ (FUNC=0x... for one)
match:
	tools/match.py $(FUNC)

# check src/ against config/retail-hashes.csv, as CI does (no exe needed): this is the
# judge, see docs/pipeline.md. BASE=FILE, an older one: its hashes must be unchanged
check:
	@[ -z "$(BASE)" ] || tools/decomp.py retail --base "$(BASE)"
	tools/manifest.py verify -s

# after a rename, a move or a new function: bring config/symbols.csv up to date from
# src/. SET="0x... name" gives a new function or variable its address
symbols:
	tools/decomp.py symbols $(if $(SET),--set $(SET))

# the whole listing of one function, side by side, also when it matches
diff:
	@test -n "$(FUNC)" || { echo 'Usage: make diff FUNC=0x005b2cc0'; exit 2; }
	tools/match.py -v $(FUNC)

# clang-format every file under src/ (.clang-format pins the style)
fmt:
	find src -path src/lib -prune -o \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \) -exec clang-format -i {} +

# fail if anything under src/ is not formatted (CI runs this): quietly on all
# cores, and only a failure is run again for its report, one file after another
FMT_SRC = find src -path src/lib -prune -o \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \)
fmt-check:
	@$(FMT_SRC) -print0 | xargs -0 -n 8 -P "$$(nproc)" clang-format --dry-run -Werror 2>/dev/null \
		|| $(FMT_SRC) -exec clang-format --dry-run -Werror {} +

# the checks of the source: format, and no more of the forms that config/oddscan-budget.json counts than it allows.
# CI runs this one too
check-source: lint check-scans

lint: fmt-check

check-scans:
	tools/decomp.py oddscan --check
	tools/decomp.py floatlit --check

# start a function (FUNC=0x... or a random easy todo): pick its file, insert
# saga's body (or a TODO), try to match
new:
	tools/decomp.py new $(or $(FUNC),random) $(NAME)

# the todo functions and stubs most ready to match, and why (N=15; PLAYED=1:
# only those a play session reached)
next:
	tools/decomp.py brief --next $(N) $(if $(PLAYED),--played)

# everything known about one function before you start (FUNC=0x...)
brief:
	tools/decomp.py brief $(FUNC)

# play src/: make link, run under wine from play/. Windowed WINDOW=1280x720 by default,
# FULLSCREEN=1 [RES=1920x1080]; WINE=, D3DX9_DLL=, DXVK=0 to use your own (all settings: tools/play/play.sh help)
play: link
	GAME_EXE=build/LEGOBatman.exe tools/play/play.sh run

# fetch + verify the compiler and the libraries that tools/settings.py names, and the RTM compiler, into $(TOOLCHAIN)/.
# The sources among the libraries go into src/lib/
vc8:
	python3 tools/decomp-tools/vc8/setup.py $(TOOLCHAIN) --game . msvc8-rtm
	python3 tools/decomp-tools/vc8/casefold.py $(TOOLCHAIN) src

# for the targets that need a compiler and may be the first you run
$(VC8)/bin/cl.exe:
	$(MAKE) vc8

# print progress and build the site + todo.md into build/site/, as CI
# publishes them (python3 -m http.server -d build/site). Reads tracked files
# only: the same numbers with or without an exe
progress:
	tools/progress.py --write

# maintainer, with the exe: regenerate every tracked file that is derived
# from it, from ghidra's dump, from the Mac binary or from src/
# (docs/pipeline.md has the list). No change afterwards = nothing was stale;
# otherwise commit what changed
refresh: $(VC8)/bin/cl.exe
	@$(MAKE) -s verify >/dev/null
	@mkdir -p build
	@if [ -f "$(STATS)" ]; then tools/progress.py --functions "$(STATS)"; \
	 else echo "refresh: no $(STATS) (make ghidra-import), config/functions.tsv left as it is"; fi
	@if [ -f "res/orig/donors/mac/LEGO Batman" ]; then tools/mac/macnames.py; \
	 else echo "refresh: no res/orig/donors/mac/LEGO Batman, config/pc-names.csv left as it is"; fi
	tools/decomp.py retail
	tools/decomp.py linkmap > build/linkmap.md && mv build/linkmap.md docs/mapping/linkmap.md
	tools/progress.py --refresh
	tools/decomp.py linkstat
	@$(MAKE) -s link || echo "refresh: src/ does not link, the whole exe match counts the last exe that did"
	tools/decomp.py results || echo "refresh: matching.json left as it is"
	@git status --short -- config docs/mapping/linkmap.md docs/badges matching.json README.md

# once per clone: pre-commit hook (format + match check) and submodules that
# follow pull/checkout (they stay on their pinned commits)
hooks:
	git config core.hooksPath tools/hooks
	git config submodule.recurse true

# saga-pc and saga, to port from: fetches their newest source, again on every run
reference:
	@for name in saga-pc saga; do \
	   dir=build/reference/$$name; \
	   [ -d $$dir/.git ] || git init -q $$dir || exit 1; \
	   git -C $$dir fetch -q --depth 1 https://github.com/opensagadev/$$name HEAD && \
	   git -C $$dir checkout -q --detach FETCH_HEAD && \
	   echo "$$dir: $$(git -C $$dir log -1 --format='%h %s')" || exit 1; \
	 done

# once per clone: the hooks, the compiler and the SDKs
setup: hooks vc8

# --- ghidra: make ghidra-import, ghidra-sync, ghidra and fid -----------------
GAME_NAME   := $(shell sed -n 's/^NAME = "\(.*\)"$$/\1/p' tools/settings.py)
GAME_MODULE := $(GAME_NAME)
GAME_EXE    := LEGOBatman.exe
GAME_VERIFY := verify
-include tools/decomp-tools/annotated/ghidra/ghidra.mk

.PHONY: all build link clean proof symbols verify check check-source lint check-scans diff progress refresh hooks new next brief play match fmt fmt-check vc8 reference setup
