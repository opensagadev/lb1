# What only LB1 has. Every other target is in tools/decomp-tools/annotated/game.mk and commands.mk.

# play src/: make link, run under wine from play/. Windowed WINDOW=1280x720 by default,
# FULLSCREEN=1 [RES=1920x1080]; WINE=, D3DX9_DLL=, DXVK=0 to use your own (all settings: tools/play/play.sh help)
play: link
	GAME_EXE=build/LEGOBatman.exe tools/play/play.sh run

# a part of make refresh: pair the functions with the names of the Mac build
REFRESH_NAMES := macnames
macnames:
	@if [ -f "res/orig/donors/mac/LEGO Batman" ]; then tools/mac/macnames.py; \
	 else echo "refresh: no res/orig/donors/mac/LEGO Batman, config/pc-names.csv left as it is"; fi

.PHONY: play macnames
