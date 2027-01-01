{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    # tools/decomp-tools is pinned once, as a git submodule: this has nix
    # (2.27 or later) put it into the flake's source
    self.submodules = true;
  };

  outputs =
    { self, nixpkgs }:
    let
      # wibo, which runs VC8, is an x86 Linux binary
      system = "x86_64-linux";

      # nix fetches github:opensagadev/lb1 as a tarball, which has no
      # submodules (NixOS/nix#14982): then take them with git, at the same commit
      decomp-tools =
        if builtins.pathExists ./tools/decomp-tools/vc8 then
          ./tools/decomp-tools
        else if self ? rev then
          (builtins.fetchGit {
            url = "https://github.com/opensagadev/lb1";
            inherit (self) rev;
            submodules = true;
            shallow = true;
          }).outPath
          + "/tools/decomp-tools"
        else
          throw "tools/decomp-tools is empty: run git submodule update --init tools/decomp-tools";

      # what the dev shells and the packages share
      toolsFor =
        pkgs:
        let
          # nixpkgs wibo is 0.6.14 and cannot run VC8 (missing kernel32 stubs);
          # upstream builds need network at build time, so take the
          # static release binary. See docs/toolchain.md.
          wibo = pkgs.stdenvNoCC.mkDerivation {
            pname = "wibo";
            version = "1.3.0";
            src = pkgs.fetchurl {
              url = "https://github.com/decompals/wibo/releases/download/1.3.0/wibo-i686";
              hash = "sha256-DIRRDxjTI2dx0xhlkAs8+ZkRVB8cLNoolfm+KHyr4ZE=";
            };
            dontUnpack = true;
            installPhase = "install -Dm755 $src $out/bin/wibo";
          };

          # the version of tools/requirements.txt, which nixpkgs no longer has: others format differently
          clang-format = pkgs.stdenv.mkDerivation {
            pname = "clang-format";
            version = "18.1.8";
            src = pkgs.fetchurl {
              url = "https://files.pythonhosted.org/packages/05/a8/d94adc8025c6a313bed5da994c421fff7dc4288d20028b309b1d45e15032/clang_format-18.1.8-py2.py3-none-manylinux_2_17_x86_64.manylinux2014_x86_64.whl";
              sha256 = "2de122b8aa78ba49e326f974131caab2c79f4ae877c227cd4e3e5d82a98d21e5";
            };
            nativeBuildInputs = [
              pkgs.unzip
              pkgs.autoPatchelfHook
            ];
            buildInputs = [ pkgs.stdenv.cc.cc.lib ];
            unpackPhase = "unzip -q $src";
            installPhase = "install -Dm755 clang_format/data/bin/clang-format $out/bin/clang-format";
          };

          python = pkgs.python3.withPackages (
            p: with p; [
              pefile
              lief
              capstone
              libclang # tools/decomp-tools
            ]
          );
          # Microsoft's compiler and SDKs, NVIDIA's nvapi, and the sources of Ogg and
          # Vorbis in lib/: downloaded by make vc8's script, which checks every file. The pins
          # are in the name: else a changed pin would leave the old files in the
          # store in use, their outputHash being the same
          toolchain = pkgs.stdenvNoCC.mkDerivation {
            name = "lb1-toolchain-${
              builtins.substring 0 8 (
                builtins.hashString "sha256" (
                  builtins.readFile (decomp-tools + "/vc8/toolchain.json") + builtins.readFile ./tools/settings.py
                )
              )
            }";
            dontUnpack = true;
            nativeBuildInputs = [
              python
              pkgs.gitMinimal
              pkgs.p7zip
              pkgs.cacert
            ];
            buildPhase = ''
              mkdir -p game/tools
              cp ${./tools/settings.py} game/tools/settings.py
              python3 ${decomp-tools}/vc8/setup.py $out --game game msvc8-rtm
              mv game/src/lib $out/lib
            '';
            dontInstall = true;
            dontFixup = true;
            outputHashMode = "recursive";
            outputHash = "sha256-Jy//mZW1D3du1zyi9rL6jcURWZ2D+Bkt8un/L1pP9vU=";
          };
        in
        {
          inherit
            python
            wibo
            toolchain
            clang-format
            ;
        };
    in
    {
      # nix build: LEGOBatman.exe linked from src/. nix run: play it.
      packages.${system} =
        let
          # nixpkgs calls every file you have to bring yourself unfree
          pkgs = import nixpkgs {
            inherit system;
            config.allowUnfreePredicate = p: nixpkgs.lib.getName p == "LEGOBatman.exe";
          };
          inherit (toolsFor pkgs) python wibo toolchain;

          # The icon and the other resources of the exe are not in this repository, so
          # tools/exe.py takes them out of your own copy (no code is taken).
          original = pkgs.requireFile {
            name = "LEGOBatman.exe";
            sha256 = "sha256-mBOD2MhCqRnf7PYcr4CKJ3RcOvOfT6YZfj2oj15shC8=";
            message = ''
              The exe needs the icon and the other resources in your own copy of the game, GOG's. Add it once:

                nix-store --add-fixed sha256 "/path/to/the game/LEGOBatman.exe"
            '';
          };

          exe = pkgs.stdenvNoCC.mkDerivation {
            name = "lb1-exe";
            src = pkgs.lib.fileset.toSource {
              root = ./.;
              # all but what only people, the site and CI read, so that a new
              # file the build needs is there without being named
              fileset = pkgs.lib.fileset.difference ./. (
                pkgs.lib.fileset.unions [
                  ./.github
                  ./docs
                  ./site
                  (pkgs.lib.fileset.maybeMissing ./matching.json)
                  (pkgs.lib.fileset.maybeMissing ./tools/decomp-tools) # copied below
                  (pkgs.lib.fileset.fileFilter (f: f.hasExt "md") ./.)
                ]
              );
            };
            nativeBuildInputs = [
              python
              wibo
              pkgs.gitMinimal # tools/match.py asks it which files there are
              pkgs.p7zip
              pkgs.llvmPackages.bintools-unwrapped
            ];
            buildPhase = ''
              rm -rf tools/decomp-tools
              cp -r --no-preserve=mode ${decomp-tools} tools/decomp-tools
              mkdir -p build res/orig
              cp -r --no-preserve=mode ${toolchain} build/tools
              mv build/tools/lib src/lib
              python3 tools/decomp-tools/vc8/casefold.py build/tools src
              ln -s ${original} res/orig/LEGOBatman.exe
              python3 tools/exe.py
            '';
            installPhase = "install -Dm755 build/LEGOBatman.exe $out/bin/LEGOBatman.exe";
            dontFixup = true;
          };

          # settings: tools/play/play.sh help. GAME_DIR is the installed game, PLAY
          # where the test copy and the wine prefix go
          play = pkgs.writeShellApplication {
            name = "lb1-play";
            runtimeInputs = with pkgs; [
              wineWow64Packages.stable
              winetricks
              cabextract
            ];
            text = ''
              export GAME_DIR="''${GAME_DIR:-$PWD/game}" PLAY="''${PLAY:-$PWD/play}"
              export EXE=${original} GAME_EXE=${exe}/bin/LEGOBatman.exe
              exec ${
                pkgs.lib.fileset.toSource {
                  root = ./.;
                  fileset = pkgs.lib.fileset.unions [
                    ./tools/play/play.sh
                    ./config/checksum.sha1
                  ];
                }
              }/tools/play/play.sh run "$@"
            '';
          };
        in
        {
          inherit exe play;
          default = exe;
        };

      apps.${system}.default = {
        type = "app";
        program = "${self.packages.${system}.play}/bin/lb1-play";
        meta.description = "play the exe linked from src/ under wine";
      };

      devShells.${system} =
        let
          pkgs = nixpkgs.legacyPackages.${system};
          inherit (toolsFor pkgs)
            python
            wibo
            toolchain
            clang-format
            ;

          ghidra = pkgs.ghidra.withExtensions (
            e: with e; [
              reva
              ghidra-delinker-extension
              machinelearning
            ]
          );
        in
        {
          # tools/play/play.sh: wine is a big download, so it lives in its own shell
          play = pkgs.mkShell {
            name = "lb1-play";
            packages = with pkgs; [
              wineWow64Packages.stable # 32-bit games on 64-bit wine, no multilib
              winetricks
              cabextract # the game's own d3dx9_35 redist cab
              gamescope # tools/play/playtest.py: the game without a window
            ];
          };

          # what make check, make fmt-check, make link and the toolchain scripts need, and
          # nothing else: CI uses this one (.github/workflows/check.yml)
          ci = pkgs.mkShell {
            name = "lb1-ci";

            packages = [
              python
              wibo
              clang-format # before clang-unwrapped, which has another version of it
            ]
            ++ (with pkgs; [
              gnumake
              git # make vc8
              p7zip # tools/decomp.py shaders (make link)
              llvmPackages.bintools-unwrapped # llvm-objdump/llvm-ar/llvm-undname on COFF .obj and .lib
              llvmPackages.clang-unwrapped # clangd, unwrapped: no host headers leak into the LSP
            ]);

            # where the compiler is (repo-local, gitignored);
            # export LB1_TOOLCHAIN before nix develop to keep it elsewhere
            shellHook = ''
              export LB1_TOOLCHAIN="''${LB1_TOOLCHAIN:-$(git rev-parse --show-toplevel 2>/dev/null || pwd)/build/tools}"
              export VC8="$LB1_TOOLCHAIN/msvc8"
              export WINSDK6="$LB1_TOOLCHAIN/msvc8/PlatformSDK"
              export DXSDK="$LB1_TOOLCHAIN/dxsdk"
            '';
          };

          default = pkgs.mkShell {
            name = "lb1";
            inputsFrom = [ self.devShells.${system}.ci ];

            packages = [
              ghidra
            ]
            ++ (with pkgs; [
              file
              gdb # tools/decomp.py c2trace
              binutils # objdump/strings on PE
              objdiff
              openssl # tools/alfred.py signs in with it
            ]);

            # a checkout without a toolchain gets nix build's, as a writable
            # copy with make vc8's case links: clangd needs both. CI's shell
            # doesn't: it keeps the toolchain it cached (make vc8)
            shellHook = ''
              root=$(git rev-parse --show-toplevel 2>/dev/null || pwd)
              if [ -f "$root/tools/match.py" ] && [ ! -e "$LB1_TOOLCHAIN" ]; then
                echo "lb1: copying the compiler and the SDKs to $LB1_TOOLCHAIN" >&2
                new="$LB1_TOOLCHAIN.$$"
                mkdir -p "$(dirname "$new")" &&
                  cp -r --no-preserve=mode ${toolchain} "$new" &&
                  python3 ${decomp-tools}/vc8/casefold.py "$new" "$root/src" >&2 &&
                  mv -T "$new" "$LB1_TOOLCHAIN" ||
                  rm -rf "$new"
              fi
            '';

            env = {
              ANALYZE_HEADLESS = "ghidra-analyzeHeadless";
              GHIDRA_RUN = "ghidra";
              # make ghidra compiles tools/decomp-tools/annotated/ghidra/plugin against these jars
              GHIDRA_INSTALL_DIR = "${pkgs.ghidra}/lib/ghidra";
              JAVAC = "${pkgs.openjdk25}/bin/javac";
            };
          };
        };
    };
}
