# Xbox 360 port

This is a separate native Xbox 360 title built with the public [xenosworks xsdk](https://github.com/xenosworks/xsdk) homebrew SDK. It does not modify the original Windows decompilation target.

## Build

Build xsdk and its PowerPC toolchain first. Follow xsdk's `docs/GETTING_STARTED.md`; the SDK and GCC toolchain must already be built. Then, from this directory:

```sh
cmake -S . -B build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$HOME/xsdk/cmake/xsdk.cmake" \
  -DXSDK_TOOLCHAIN="$HOME/xsdk-gcc" \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The build produces `build/default.xex` and copies `Xbox360/Games/` to `build/Games/`, beside the executable. The XEX is unsigned and is intended for an RGH/JTAG console that can launch homebrew titles. A GitHub Actions cross-build is defined in `.github/workflows/xbox360-build.yml`; it builds a pinned xsdk revision and uploads the same deployment folder as an artifact.

## Console folder layout

```
default.xex
Games/
  README.txt
  Baseplate.rbxl
  Obby.rbxlx
```

Drop any `.rbxl` or `.rbxlx` place files directly into `Games/`. The browser scans the directory automatically on startup; no manifest or extra setup file is needed. Files are listed alphabetically. The filename is used as the display title, with underscores and hyphens converted to spaces. Subdirectories and unsupported extensions are ignored.

## Controls

- D-pad or left stick up/down: move selection
- A: check/open the selected entry
- B: clear the selected-entry message
- Back: exit to the dashboard

At this stage A verifies that the selected place can be opened and reports its path. The 2007 Roblox place deserializer, DataModel startup and game renderer have not yet been ported, so it does not execute the place yet.

## Status

See [PROGRESS.md](PROGRESS.md). The native browser target is a starting Xbox 360 XEX, not yet a port of the complete Roblox engine.
