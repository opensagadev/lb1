# What only LB1 has. Every other target is in tools/decomp-tools/annotated/game.mk and commands.mk.

# play src/: make link, run under wine from play/. Windowed WINDOW=1280x720 by default,
# FULLSCREEN=1 [RES=1920x1080]; WINE=, D3DX9_DLL=, DXVK=0 to use your own (all settings: tools/play/play.sh help)
play: link
	GAME_EXE=build/LEGOBatman.exe tools/play/play.sh run

# src/ with a log of crashes, hangs, levels and the engine's messages, and a recording of the pad (docs/toolchain.md, "trying the
# game"). make play-debug names a new session, play/logs/<time>; REPLAY=play/logs/x.rec plays a recording first
Debug:
	tools/decomp-tools/decomp.py link --build Debug
play-debug: Debug
	@mkdir -p play/logs; session="Z:$(CURDIR)/play/logs/$$(date +%Y%m%d-%H%M%S)"; \
	LB1_LOG="$$session.log" LB1_REC="$$session.rec" LB1_REPLAY="$(if $(REPLAY),Z:$(abspath $(REPLAY)))" \
	  GAME_EXE=build/LEGOBatman_debug.exe tools/play/play.sh run

# a part of make refresh: pair the functions with the names of the Mac build
REFRESH_NAMES := macnames
macnames:
	@if [ -f "res/orig/donors/mac/LEGO Batman" ]; then tools/mac/macnames.py; \
	 else echo "refresh: no res/orig/donors/mac/LEGO Batman, config/pc-names.csv left as it is"; fi

.PHONY: play macnames Debug play-debug
