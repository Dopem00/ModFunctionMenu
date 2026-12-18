# Mod Function Menu

## 1.7.104 port

An **unofficial** build of **Mod Function Menu** by **ccld** for Skyrim **1.7.99 / 1.7.104** ([Nexus 118580](https://www.nexusmods.com/skyrimspecialedition/mods/118580), source [ccldrepo/ModFunctionMenu](https://github.com/ccldrepo/ModFunctionMenu)).
All credit for the mod goes to its author; this fork only changes what is needed to build and load it on 1.7.x.

- **Unofficial.** Not made or supported by the original author. Please report problems with this build to the fork's
  issues, not to the original author.
- **Requires the original mod.** Install the original first, then put this DLL over it. Nothing else of the original
  is changed or shipped here.
- Tested on Skyrim 1.7.104 only (SKSE 2.3.1 and Address Library format 5).

Why: the original DLL is built on a CommonLibSSE-NG that cannot read Address Library format 5 (`versionlib-1-7-*.bin`,
1.7.99+), and it lacks the `AddressLibraryV5` flag that SKSE 2.3.x checks, so SKSE does not load it on 1.7.x.

Branch `port-1.7.104` = upstream `a6fd06d` (v1.5.0 and the five fix commits after the tag) plus these commits:

- New `CMakeLists.txt` + `vcpkg.json` on CommonLibVR 12.1 (the upstream ones are kept as `CMakeLists.upstream.txt` /
  `CMakePresets.upstream.json`). SE + AE, static CRT, PDB.
- ImGui glue on the 12.1 API names: `renderer->data` -> `GetRuntimeData()` (Renderer.cpp), `CharEvent::keycode` ->
  `keyCode` (Input.cpp). Same offsets.
- `SKSE::Init(.., { .log = false })` and one `SKSE::AllocTrampoline(64)` before the hooks (12.1 allocates the trampoline
  only once, so the per-hook 14 bytes covered only the first hook).
- Five host exports for menus that open MFM by name (`ModFunctionMenu_OpenMenu`, `_CloseMenu`, `_IsMenuOpen`,
  `_SetHotkeyEnabled`, `_SetCloseHotkeyEnabled`), as Risa's All In One Menu looks them up. Both hotkey switches start
  on, so without such a menu nothing changes.
- No feature change.

Release tag `v1.5.0-1.7.104`. The DLL from this branch is distributed under GPL-3.0-or-later because it links CommonLibVR
(GPL-3.0-or-later); the original licence and credits stay as they are (see `NOTICE.txt` in the release).

### Building the 1.7.104 port

Visual Studio 2022 (MSVC 19.44), CMake 3.24+, Ninja, vcpkg in manifest mode, and a checkout of alandtse/CommonLibVR `ng` 12.1.0 (commit `8ffc2b74af015f837de53cc02b0cb470a15678e4`).

```
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release ^
  -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows-static ^
  -DCOMMONLIB_PATH=<CommonLibVR checkout>
cmake --build build --target ccld_ModFunctionMenu
```

Dependencies come from vcpkg builtin-baseline `3af1d1e60af2b2abf55760538cd607829029b07a`.

---

SKSE plugin that provide an elegant interface to invoke mod function.

## Build Requirements

- Visual Studio 2022
- CMake >= 3.28
- Ninja

## Dependencies

- [CommonLibSSE NG](https://github.com/CharmedBaryon/CommonLibSSE-NG)
- [Dear ImGui](https://github.com/ocornut/imgui) (vendored)
- [fmt](https://github.com/fmtlib/fmt)
- [spdlog](https://github.com/gabime/spdlog)
- [toml++](https://github.com/marzer/tomlplusplus)
- [zlib](https://github.com/madler/zlib)
- [libpng](https://github.com/pnggroup/libpng)
- [FreeType](https://github.com/freetype/freetype)
- [Abseil](https://github.com/abseil/abseil-cpp)
