# Daikoukai Jidai IV with Power Up Kit HD Version: matching decompilation

C and C++ source code that compiles back into the program files of the Steam release (Japanese edition) of Koei
Tecmo's *Daikoukai Jidai IV with Power Up Kit HD Version*.

The decompilation is *matching*: it is built with the compiler, options and source order that the original
binaries were built with, and every annotated function is meant to compile to the same machine code as the
original's, apart from addresses.

This folder holds source code and build files. It contains none of the game's files: no original binaries, no data
files of the game folder, and none of the pictures and shader text inside the original binaries. The icons, bitmaps,
cursors and the custom resource of `src/dk4hd/res/` and `src/launcher/res/`, and the HLSL sources
`src/shaders/basic.vsh` and `basic.fsh`, are made from your own copy of the game by `scripts/extract_resources.py`
before the first build ([Before the first build](#before-the-first-build)). The user interface text and the data
tables compiled into the code are part of the sources, because the build has to reproduce them.

## Targets

| Binary (path in the game folder) | Arch | Sources | SHA-256 of the original |
|---|---|---|---|
| `DK4HD_jp.exe` | x64 | `src/dk4hd` (game), `src/ktgl` (KTGL 2.7.6 graphics library), `src/ktsl2` (KTSL2 sound library), `third_party/libogg`, `third_party/libvorbis` | `d998dd543cc490e7185d810280f8765fb929f240ac8a709e7d2ce665dab11e70` |
| `JP\World0.dll` | x64 | `src/world` | `0ac5d2e231a507966b91603e55ee771960a97e217083497b2ff4eae4c8fff4e5` |
| `JP\World1.dll` | x64 | `src/world` | `65ee071160812d8ae7707fe599ef83461cd38a89b239fa7fb76d55776deaad0e` |
| `DK4HDLauncher.exe` | x86 | `src/launcher` (MFC) | `3ae60083e465a9388d202bad7761f01c047758404ad44141e7ddb8ffc84fa634` |
| `res\basic.vpo` | DXBC | `src/shaders` | `8be6b023101f7242615b5183acf4b31c75a3acf42c548d86e93bb9ad665d4b61` |
| `res\basic.fpo` | DXBC | `src/shaders` | `8b498a4d9d57c4ad3b545969720d2a153bae21a2165979079d48da2a49048dda` |

The two EXEs are those without the Steam DRM. The ones Steam installs are wrapped by its DRM (a `.bind` section and
encrypted code), so their hashes differ and they are not what the decompilation matches.

## Status

Measured on 2026-12-08. A function counts as exact when its machine code equals the original's once addresses are
normalised, and every call, jump and function pointer in it reaches the function that the source names. The counts
are of annotated functions (for libogg and libvorbis, of the library functions found in the original); code that
the compiler generates without a function of its own in the source, such as thunks and implicit destructors, is
not counted.

| Code | Annotated functions | Exact |
|---|---:|---:|
| Game (`src/dk4hd`) | 6951 | 6951 |
| KTGL (`src/ktgl`) | 1091 | 952 |
| KTSL2 (`src/ktsl2`) | 2470 | 2016 |
| libogg 1.3.2 | 76 | 76 |
| libvorbis 1.3.4 (including `vorbisfile.c`) | 231 | 231 |
| `World0.dll`, `World1.dll` | 5 + 5 | 5 + 5 |
| `DK4HDLauncher.exe` | 185 | 182 |

Beyond the function code:

- `World0.dll` and `World1.dll` (code, exports, resources and the game data tables) are identical to the originals
  apart from the link timestamps and the PDB identifier.
- The two compiled shaders are byte-identical to the originals, including their checksums and debug data.
- `DK4HD_jp.exe` has the original's resources, exports and PE header settings. The executable as a whole is not
  byte-identical to the original: the comparison is per function, and the KTGL and KTSL2 functions that are not
  exact yet still differ.

The verifier that produced these numbers is not part of this folder. For the launcher, reccmp gives an independent
comparison (see [Comparing with the original](#comparing-with-the-original)).

## Layout

| Path | Contents |
|---|---|
| `src/dk4hd/` | Game code (95 `.cpp` files), `dk4_globals.cpp` (global singletons and the game's static data tables), `dk4hd.rc` and `res/` (the original's icon, cursor and bitmap: made by `scripts/extract_resources.py`) |
| `src/dk4hd/Base/` | The game's framework classes (application, window, DirectX, input, files, fonts, sprites) |
| `src/ktgl/` | Koei Tecmo's KTGL graphics library, as linked into the game (Direct3D 11 back end, file system, threads) |
| `src/ktsl2/` | Koei Tecmo's KTSL2 sound library (XAudio2 back end, Ogg Vorbis and Media Foundation decoders, DSP effects) |
| `src/world/` | The two World DLLs: scenario data tables (`world0_data.inc`, `world1_data.inc`), their strings and the five exported accessors |
| `src/launcher/` | The MFC launcher (dialogs, settings, registry), `launcher.rc` and `res/` (the original's bitmaps, icons, cursor and one custom resource: made by `scripts/extract_resources.py`) |
| `src/shaders/` | The two HLSL shaders (made by `scripts/extract_resources.py` from the debug data of the compiled originals) and `compile_shader.cpp`, the small tool that compiles them |
| `third_party/libogg/`, `third_party/libvorbis/` | Upstream release sources (libogg 1.3.2, libvorbis 1.3.4) with their licences |
| `third_party/steamworks/` | A minimal flat C header for the Steamworks calls the game makes, and the `.def` files for the import libraries |
| `CMakeLists.txt`, `CMakePresets.json` | The build: every target's flags, source order and link options |
| `env.ps1`, `env.cmd` | Put the portable toolchain on `PATH`, `INCLUDE` and `LIB` (x64 or x86) |
| `scripts/extract_resources.py` | Makes the resource files and shader sources above from your copy of the game (Python 3, standard library only) |
| `scripts/build.ps1` | Builds everything or one group of targets |
| `scripts/gen_steam_libs.ps1` | Makes the Steamworks import libraries from the `.def` files (`build.ps1` runs it when needed) |
| `scripts/gen_steam_defs.py` | Regenerates the `.def` files from the game's `steam_api64.dll` and `steam_api.dll` |
| `reccmp-project.yml` | reccmp project file (targets and the originals' hashes) |

### Source conventions

Each decompiled function is preceded by a reccmp-style annotation that names the module and the function's
address in the original binary:

```cpp
// FUNCTION: DK4HD 0x140032e80
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
```

Modules: `DK4HD` (game code in `DK4HD_jp.exe`), `KTGL`, `KTSL2`, `WORLD0`, `WORLD1` and `LAUNCHER`. Global data
carries `// GLOBAL: <module> <address>`. libogg and libvorbis carry no annotations; their functions are
compared by name.

Things that the match depends on:

- `DK4HD_GAME_SRCS` in `CMakeLists.txt` lists the game's translation units in the order in which the original runs
  their static initializers. Keep that order.
- `src/dk4hd/Base` is included by relative path. Do not add it to the include path: `Base/String.h` would hide the
  C runtime's `<string.h>`.
- KTSL2, libogg and libvorbis were built with an older compiler build than the rest (19.00.24210, before
  KB3165756). `CMakeLists.txt` points `cl.exe` at that build's front and back ends with `/B1 /Bx /B2`.
- The World DLLs link with `/PDBALTPATH` set to the original's PDB path, because the length of that path decides
  where the linker places the unwind data.
- The shaders are compiled under their original file names (`C:\Project\KTGL\sample\basic\for_dx11\...`), which
  end up in the shaders' debug data.

### Text encodings

The C and C++ sources are ASCII. Four files keep their original non-ASCII bytes:

- `src/dk4hd/dk4hd.rc` and `src/launcher/launcher.rc` (UTF-8, compiled with `/c65001`) hold the original Japanese
  user interface text.
- `src/shaders/basic.vsh` is Shift-JIS (code page 932). Its Japanese comments are part of the original shader
  source that the compiler stores in the shader's debug data, so they have to stay byte for byte.
- `third_party/libvorbis/lib/info.c` contains the upstream vendor string (UTF-8).

Line endings differ from file to file and are left as they are. The `.gitattributes` file stops Git from converting
them, which would change the shader output.

## Toolchain

The build needs the toolchain that built the original game, in a folder named `tools/` next to this file. It is
not included here, because the Microsoft components cannot be redistributed.

| Component | Version | Folder |
|---|---|---|
| MSVC v140: Visual Studio 2015 Update 3 + KB3165756 | `cl.exe` 19.00.24215.1, `link.exe` 14.00.24215.1, static CRT/STL, ATL and MFC (14.0.24213, from KB3165756) | `tools/msvc140/VC/` |
| The same compiler before KB3165756 | `c1.dll`, `c1xx.dll`, `c2.dll`, `cl.exe`, `1033/clui.dll` from unpatched Update 3 (19.00.24210) | `tools/msvc140/VC/bin/amd64_prekb24210/` |
| Windows 8.1 SDK | 8.100.25984 (headers, `um` import libraries, `rc.exe` and `mt.exe` 6.3.9600) | `tools/winsdk_8.1/` |
| Universal CRT | 10.0.10240.0 (headers and libraries only) | `tools/winsdk_10.0.10240.0/` |
| DirectX SDK (June 2010) | 9.29.1962 | `tools/dxsdk_jun10/` |
| CMake | 3.25 or later (4.5.1 used) | `tools/cmake/` |
| Ninja | 1.13.2 used | `tools/ninja/` |

Expected layout:

```text
tools\msvc140\VC\{bin\amd64, bin\amd64_x86, bin\amd64_prekb24210, include, lib, atlmfc}
tools\winsdk_8.1\{Include\{shared,um,winrt}, Lib\winv6.3\um\{x86,x64}, bin\{x86,x64}}
tools\winsdk_10.0.10240.0\{Include,Lib}\10.0.10240.0\ucrt
tools\dxsdk_jun10\{Include, Lib\{x86,x64}, Utilities\bin\{x86,x64}}
tools\cmake\bin
tools\ninja
```

Sources (official Microsoft downloads):

- Visual Studio 2015 Update 3 Community ISO:
  `https://download.microsoft.com/download/b/e/d/bedddfc4-55f4-4748-90a8-ffe38a40e89f/vs2015.3.com_enu.iso`.
  It carries the VC tools, CRT, ATL and MFC packages, the Windows 8.1 SDK and the Universal CRT SDK. Install or
  extract them and copy the folders above; keep a copy of the unpatched `bin\amd64` compiler files for
  `amd64_prekb24210`.
- KB3165756 (cumulative servicing update for Visual Studio 2015 Update 3):
  `https://download.microsoft.com/download/6/c/e/6cebcf8f-6a01-4c00-8745-cdb5f6591d48/vs14-kb3165756.exe`.
  It updates `cl.exe`, `c1.dll`, `c1xx.dll`, `c2.dll` and `link.exe` to 24215 and replaces the static MFC
  libraries with 14.0.24213.
- DirectX SDK (June 2010): Microsoft's `DXSDK_Jun10.exe`.

`env.ps1` also puts `tools\objdiff` and `.venv\Scripts` on `PATH`; neither has to exist to build.

## Before the first build

Put a copy of the game's installation folder at `original/` in this folder (as in
[Comparing with the original](#comparing-with-the-original)), with the two EXEs without the Steam DRM, and run:

```powershell
py -3 scripts\extract_resources.py           # --check compares with the files there and writes nothing
```

It checks the SHA-256 of `DK4HD_jp.exe`, `DK4HDLauncher.exe`, `res\basic.vpo` and `res\basic.fpo` (above) and refuses
any other file; then it writes `src/launcher/res/` (123 files) and `src/dk4hd/res/` (3), taken from the executables'
resources, and `src/shaders/basic.vsh` and `basic.fsh`, the source text the shader compiler stored in the compiled
shaders' debug data: byte for byte the files the build expects. `--orig DIR` reads the game files from another folder.

## Building

From this folder, in PowerShell:

```powershell
.\scripts\build.ps1                    # everything: DK4HD_jp.exe, World0/1.dll and the shaders (x64), DK4HDLauncher.exe (x86)
.\scripts\build.ps1 -Target dk4hd      # or one group: dk4hd, world, launcher, shaders
.\scripts\build.ps1 -Target clean      # deletes build\x64 and build\x86
```

Outputs:

```text
build\x64\DK4HD_jp.exe
build\x64\JP\World0.dll, build\x64\JP\World1.dll
build\x64\res\basic.vpo, build\x64\res\basic.fpo
build\x86\DK4HDLauncher.exe
```

Each executable and DLL gets a PDB next to it. To work in a shell with the toolchain on `PATH`:

```powershell
. .\env.ps1 -Arch x64    # DK4HD_jp.exe, World0.dll, World1.dll, shaders
. .\env.ps1 -Arch x86    # DK4HDLauncher.exe
```

The game's own build uses `/Od /RTCs` (as the original did), KTGL and KTSL2 `/O2`, the World DLLs a `/MTd` debug
configuration and the launcher `/O2` with static MFC; `CMakeLists.txt` documents the details of each target.

## Comparing with the original

Put a copy of the game's installation folder at `original/` in this folder (so that `original\DK4HD_jp.exe`,
`original\JP\World0.dll`, `original\DK4HDLauncher.exe` and `original\res\basic.vpo` exist). Check the
SHA-256 hashes above: other releases of the game will not match.

[reccmp](https://github.com/isledecomp/reccmp) 0.1.9 compares the launcher function by function. It supports only
32-bit x86 binaries, so it cannot compare the x64 targets.

```powershell
py -3 -m venv .venv                    # Python 3.11 or later
.\.venv\Scripts\python.exe -m pip install reccmp==0.1.9 pefile
.\.venv\Scripts\reccmp-project.exe detect --what original --search-path original original\JP
.\.venv\Scripts\reccmp-project.exe detect --what recompiled --search-path build\x86 build\x64 build\x64\JP
.\.venv\Scripts\reccmp-reccmp.exe --target LAUNCHER
```

The two `detect` commands write `reccmp-user.yml` and `reccmp-build.yml` with absolute paths of your machine;
`.gitignore` keeps them out of Git. reccmp's similarity percentages for the launcher are lower than the status table
above, because reccmp 0.1.9 does not normalise x86 base relocations and jump tables.

`scripts/gen_steam_defs.py` (needs `pefile`) rebuilds `third_party/steamworks/*.def` from `original\steam_api64.dll`
and `original\steam_api.dll`. Listing every export of those DLLs in order lets `lib.exe` reproduce the original
import hints. The `.def` files are already included, so this is only needed to check them.

## Legal

This is an unofficial project, not affiliated with or endorsed by Koei Tecmo. *Daikoukai Jidai* is a trademark of
Koei Tecmo. The reconstructed code and the data tables in `src/` derive from Koei Tecmo's binaries, whose rights
remain with their owners; the resources and shader sources that `scripts/extract_resources.py` makes are Koei Tecmo's
own and are not part of this folder. libogg and libvorbis are copyright the Xiph.Org Foundation under the
BSD-style licences in `third_party/libogg/COPYING` and `third_party/libvorbis/COPYING`. Steamworks is a product of
Valve Corporation; the header here only declares the functions the game calls.
