# Xbox 360 port progress

Last updated: 2026-11-27

Status meanings:
- **Scaffolded** — source exists but has not been built or verified.
- **Buildable** — compiled and linked into a XEX with the documented toolchain.
- **Working** — functionally tested on an Xbox 360 console.
- **Not started** — no implementation yet.

## Requested features

| Feature | Status | Notes |
|---|---|---|
| Games folder beside default.xex | Scaffolded | CMake copies `Games/` beside the generated `default.xex`. The title reads `game:/Games/games.txt`. |
| Game browser backed by a local file | Scaffolded | Native screen renders catalog entries and supports selection. It checks the selected file; it does not deserialize or run it yet. |
| Xbox 360 controller support | Scaffolded | Uses xsdk's XAM controller API for D-pad, left stick, A, B and Back. |
| Split-screen | Not started | Optional investigation after single-player engine startup works. |

## Native title

| Area | Status | Notes |
|---|---|---|
| Separate Xbox 360 CMake target | Scaffolded | `Xbox360/CMakeLists.txt` uses `xsdk_add_xex(default)` and copies the Games directory beside the XEX. |
| XEX startup and display | Scaffolded | Uses xsdk's title startup, GPU, present and bitmap text APIs. |
| Game catalog | Scaffolded | Reads `game:/Games/games.txt`, validates place filenames and confines paths to the Games folder. |
| Game file verification | Scaffolded | A confirms that the listed file can be opened. |
| Roblox place deserialization | Not started | Needs the original 2007 serializer and DataModel initialization integrated into the console build. |
| Roblox 3D rendering | Not started | Existing desktop graphics stack is not an Xbox backend. |
| Host compiler checks | Scaffolded | Catalog, browser, controller and native menu sources passed local host C++ syntax/link checks and a host CMake build against lightweight xsdk API stubs. The Games folder copy was verified. This does not prove Xenon ABI or XEX compatibility. |
| Cross-build workflow | Scaffolded | Added a GitHub Actions workflow to build xsdk's Xenon toolchain/runtime, compile the title, and upload default.xex plus Games/. No workflow result is available yet. |
| Build with xsdk | Not started | The CMake target has not been built with the Xenon cross-compiler in this environment; no XEX has been produced. |
| Hardware testing | Not started | No XEX has been run on the user's console. |

## Source findings

- The decompilation already has `RBX::UserInputBase` and `RBX::PlayerController`, but the desktop implementation depends on Windows and SDL/G3D types. The native shell uses xsdk's XAM input API instead.
- The public xsdk SDK provides the Xenon GCC toolchain, XEX packaging, XAM controller input, GPU/present and bitmap text, plus POSIX file access under `game:/`.
- The original engine is a December 2007 Windows decompilation. The full engine still needs a port of its platform layer, place loading and rendering.

## Next steps

1. Build this native target using the user's xsdk checkout and resolve actual Xenon compiler/linker errors.
2. Run the browser XEX on the RGH console and confirm Games folder lookup, rendering and controller navigation.
3. Inspect and port the original 2007 place deserializer into the console build.
4. Port the engine's runtime and rendering backend, then connect A to load the selected place.
5. Revisit split-screen after a working single-player place exists.
