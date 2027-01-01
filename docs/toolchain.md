# toolchain

The matching compiler, how it runs on Linux, and how to try the game.
`docs/mapping/recon.md` has the evidence for the versions named here.

## the compiler: VC8 (Visual C++ 2005 SP1)

`cl.exe` 14.00.50727.762, `link.exe` 8.00.50727.762.

```
make vc8            # download, verify, install; needs only git
```

It produces, in `build/tools/` (gitignored; `TOOLCHAIN=/elsewhere` to move it):

```
build/tools/msvc8/      bin/ (cl, c1, c1xx, c2, link, mspdb80 ...)
                      include/ lib/ (CRT headers, libcmt/libcpmt)
                      PlatformSDK/ (Include/ Lib/: windows.h, kernel32.lib, d3d9.h ...)
build/tools/msvc8-rtm/  bin/ (the RTM compiler, for one file, below)
build/tools/dxsdk/      Include/ Lib/ (the DirectX SDK, below)
```

The script is `vc8/setup.py` in `tools/decomp-tools`, and saga-pc gets the same
compiler from it. It checks every file against `vc8/toolchain.json` there, so
two contributors hold the same bytes. Compilers are not redistributable, so the
repos hold hashes, never the files.

**One file is built with VC8 RTM** (14.00.50727.42, `COMPILERS` in
`tools/settings.py`): `batman/pc/unk_00531fd0.cpp`, where SP1 turns a
`mov eax, 1` into `lea eax, [ebx+1]`. The exe's Rich header records build
50727 for both, so only matching tells them apart. Headers and libs are SP1's.
`tools/decomp-tools/decomp.py c2trace` still traces SP1's `c2.dll`.

**DirectX SDK, August 2007**: the exe imports `d3dx9_35.dll`, first shipped in
that release. The build and clangd put its headers ahead of the Windows SDK's.

## linking the exe

```
make link            # link src/ into build/LEGOBatman.exe
```

`make link` (`LINK` in `tools/settings.py`) links the objects of `make match` and the game's
shaders with the libraries of the toolchain. Of
`res/orig/` it takes only the icon, the Games Explorer files and the Xbox LIVE data that
`src/resources/batman.rc` names. The resource compiler needs wine; without it the exe has no resources. It links them in
the order of the original, and doesn't reach its layout yet. Without the original, as in CI, it links with the stand-in that `tools/decomp-tools/decomp.py
selfcheck --stand-in` makes of `src/`: that exe has no resources. It fails while `src/` lacks a symbol or
defines one twice. `tools/decomp-tools/decomp.py link --report` lists
them all in `build/link.txt`, and every symbol that several
objects define: where inline functions or vtables of one name differ, the linker
keeps the first and says nothing.
Where two files of `src/` each have a copy of one variable of the original,
`tools/joined.py` makes them use the same one; `build/exe-joined.txt` lists the
copies.

- `LIBRARIES` in `tools/settings.py` names what the game was built with, and `vc8/toolchain.json` in
  decomp-tools pins each by commit and sha256. `make vc8` puts NVIDIA's nvapi.lib (440 KB, MIT) into
  `build/tools/nvapi/`, Microsoft's shader compiler (100 MB) into `build/tools/d3dx9/`, and the sources of Ogg and
  Vorbis into `src/lib/`.
- The shaders are HLSL in `src/nu2api/nu3d/shaders/`. `tools/decomp-tools/decomp.py shaders`
  compiles them with the DLL that made the game's (`d3dx9_35.dll`, which hands
  `ps_1_x` to `d3dx9_31.dll`), run by wibo. It needs
  `7z`. Its header says how the `// GLOBAL:` line of a shader is written.
  `tools/decomp-tools/decomp.py shaders check` compares the results with `res/orig/`, and `make check`
  with `config/retail-hashes.csv`. Without the shader compiler
  `make check` only says how many it did not compare.
- `tools/imports/binkw32.def` names what the game imports from `binkw32.dll`. The
  import library is made from it; the DLL is the player's own.
- `tools/nvidia.cpp` stands in for four NVIDIA functions that no public
  library has.

## flags

`CFLAGS` in `tools/settings.py` is the one place: `/O2 /Oy /GS /EHsc /MT /Gd /Gy
/Z7 /D_WIN32_WINNT=0x0501` (the Windows XP API). C files have no `/EHsc`, and the libvorbis sources in `src/lib/` mostly
build with `/GS-` (same file has the list).

Five files were compiled without optimisation, `/Od` instead of `/O2`
(`EXCEPTIONS`): the occlusion job and the four stream process files in
`nu2api/nustream/`. The compiler then writes the functions in the order of the
source, each followed by the inline functions it is the first to use. `/O2` with
`#pragma optimize("", off)` gives the same bytes in another order.

## running it on Linux

**wibo** (in the devshell, static 1.3.0 release binary; nixpkgs' 0.6.14 lacks
kernel32 stubs VC8 needs). No prefix, no registry, starts instantly.
[decomp.me](https://decomp.me) runs MSVC on it too and has `msvc8.0p`, a
second opinion on a flag guess.

```
# $VC8 and $WINSDK6 are exported by the devshell
wibo $VC8/bin/cl.exe /nologo /c /O2 /Oy /GS /EHsc /MT /Gd /Gy /Z7 /D_WIN32_WINNT=0x0501 \
     /I"Z:$VC8/include" /I"Z:$WINSDK6/Include" \
     /Fo"Z:out.obj" "Z:in.cpp"
```

Guest paths are `Z:` + host path. **`/Zi` segfaults** (it spawns
`mspdbsrv.exe`, an RPC server wibo cannot host): use `/Z7`. `link.exe` links
under wibo, but `/DEBUG` crashes it there (`docs/mapping/exe-inventory.md`).

**wine** (32-bit support needed) is the fallback for anything wibo cannot do.
Use the Microsoft `msvcr80.dll.ms` there; wine implements activation contexts.

## object-level diffs

`make match` compares bytes (`docs/pipeline.md`). When an object-against-object
view helps, `objdiff` is in the devshell and the ghidra-delinker-extension
exports a function range as COFF: select it, Relocation table synthesizer,
then Export Program. `llvm-objdump -d --x86-asm-syntax=intel` reads a `.obj`;
GNU objdump cannot. reccmp is not used.

## trying the game

`make play` runs the exe made from `src/` under wine and `tools/play/play.sh run` the
original (`docs/setup.md`).

`make Debug` links `build/LEGOBatman_debug.exe`, the same code and `src/debug/`, with a PDB where Wine can write one;
`make play-debug [REPLAY=play/logs/x.rec]` runs it. `LEGOBatman_debug.map` has to be beside it for the names. It reads
these environment variables:

| variable | default | |
|---|---|---|
| `LB1_LOG` | the exe's path with `.log` | levels, the engine's messages (`OutputDebugString`), a crash or hang with its callers |
| `LB1_REC` | the exe's path with `.rec` | the pad and mapped keys, frame by frame |
| `LB1_REPLAY` | none | a recording to play back before the pad is yours |
| `LB1_SECS` | 0 | end after that many seconds; an autopilot plays |

`src/debug/play_runtime.c` does this, in the exe of `tools/play/hybrid.py` too, and a recording of one plays in the other.

`tools/play/hybrid.py` links `src/` into `play/game/LB1.exe`, a copy of your exe with
the bodies of matched functions erased and everything else left
as the original: a way to tell a wrong function from a wrong link.
`GAME_EXE=LB1.exe tools/play/play.sh run` starts it.
Each session writes `play/logs/<time>.log` (the first call of every
original function, the levels, a crash with its callers) and `<time>.rec`, the
pad and mapped keys frame by frame (`--crash`, `--no-stubs`, `--skip 0x...`; see
the top of the script).

- `tools/play/hybrid.py --replay play/logs/x.rec` plays a session's inputs again, then
  hands you the pad. The mouse and keys the game reads directly (Esc) are not
  recorded, and nothing promises the game does the same thing twice.
- `tools/play/playtest.py [--secs N] [--replay REC]` runs the Debug build, or with
  `--hybrid` this exe, unattended in a headless gamescope and says `crashed`, `hung`, `alive` or `exited early`. With no
  recording a crude autopilot starts a new game and walks around; the first
  level takes about two minutes of the 240 s it gets.
- `tools/play/playtest.py --hybrid --replay REC --bisect` finds the moved function behind a
  failure and prints its line for `tools/play/hybrid-skip.txt`.
