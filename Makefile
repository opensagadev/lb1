# LB1. The commands that every decomp has are in tools/decomp-tools/annotated/commands.mk, among them verify, check, diff,
# fmt, brief, new, next, vc8, reference, setup and Ghidra's. Here is what this game does its own way: docs/setup.md says
# what each tool is and where it comes from.
all: build

TOOLCHAIN ?= $(or $(LB1_TOOLCHAIN),build/tools)
PARTS     := msvc8-rtm wibo
# the site and todo.md in build/site/, as CI publishes them (python3 -m http.server -d build/site)
PROGRESS  := --write
include tools/decomp-tools/annotated/commands.mk

build: link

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

# after a rename, a move or a new function: bring config/symbols.csv up to date from
# src/. SET="0x... name" gives a new function or variable its address
symbols:
	tools/decomp.py symbols $(if $(SET),--set $(SET))

check-scans:
	tools/decomp.py oddscan --check
	tools/decomp.py floatlit --check

# play src/: make link, run under wine from play/. Windowed WINDOW=1280x720 by default,
# FULLSCREEN=1 [RES=1920x1080]; WINE=, D3DX9_DLL=, DXVK=0 to use your own (all settings: tools/play/play.sh help)
play: link
	GAME_EXE=build/LEGOBatman.exe tools/play/play.sh run

# for the targets that need a compiler and may be the first you run
$(VC8)/bin/cl.exe:
	$(MAKE) vc8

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

# the shared tools, where the clone came without them
tools/decomp-tools/annotated/commands.mk:
	git submodule update --init tools/decomp-tools

.PHONY: all build link clean proof match symbols check-scans play refresh
