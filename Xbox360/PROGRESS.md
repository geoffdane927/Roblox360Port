# Xbox 360 port progress

Last updated: 2026-11-27

Status meanings:
- **Scaffolded** — source, interface, build step, or test procedure exists. It may still be unbuilt or not integrated.
- **Buildable** — compiled and linked into a XEX with the documented Xenon toolchain.
- **Working** — functionally tested on an Xbox 360 console.

## Requested features

| Feature | Status | Notes |
|---|---|---|
| Games folder beside default.xex | Scaffolded | CMake copies `Games/` beside the generated XEX. |
| Automatic game discovery | Scaffolded | Scans `game:/Games/` at startup; no manifest is needed. Regular `.rbxl` and `.rbxlx` files are listed alphabetically. |
| Game browser | Scaffolded | Native screen displays discovered place filenames and supports selection. A checks that the selected file can be opened; it does not run the place. |
| Xbox 360 controller support | Scaffolded | Uses xsdk's XAM controller API for D-pad, left stick, A, B and Back. |
| Split-screen | Scaffolded | One-to-four-player viewport layout math exists in `SplitScreenLayout`. Per-player input, cameras, scene rendering and live split-screen integration remain to be connected. |

## Native title and engine port

| Area | Status | Notes |
|---|---|---|
| Separate Xbox 360 CMake target | Scaffolded | `Xbox360/CMakeLists.txt` uses `xsdk_add_xex(default)` and copies the deployment folder. |
| XEX startup and display | Scaffolded | Uses xsdk splash, GPU, present and bitmap text APIs. Not yet confirmed by a Xenon build or console launch. |
| Directory-based game catalog | Scaffolded | Uses `opendir/readdir/stat`; accepts regular files with `.rbxl` or `.rbxlx` extensions and ignores subdirectories/other files. |
| Place-file path validation | Scaffolded | `PlaceRuntime` restricts the probe to a single filename under `game:/Games/`. |
| Roblox place deserialization | Scaffolded | The platform-side probe and runtime seam exist. The original SerializerV2 and XML/binary deserialization have not been ported or connected. |
| DataModel/runtime startup | Scaffolded | Integration findings and the intended initialization path are documented in `ENGINE_PORT_NOTES.md`; the original engine is not yet running on Xenon. |
| Roblox 3D rendering | Scaffolded | `RenderBackend.h` defines the replacement renderer interface. No Xenon scene renderer is implemented yet; the desktop G3D/OpenGL backend is not usable as-is. |
| Split-screen rendering | Scaffolded | Viewport partitioning is implemented for 1–4 players; renderer/camera integration remains outstanding. |
| Host compiler checks | Scaffolded | Earlier browser/catalog/controller sources passed host C++ syntax/link checks with lightweight xsdk stubs. Those checks predate automatic directory scanning and the new engine seams. |
| Cross-build workflow | Scaffolded | GitHub Actions builds a pinned xsdk Xenon toolchain/runtime, compiles the target, verifies deployment layout and uploads an artifact. |
| Build with xsdk | Scaffolded | The build procedure and CI job exist, but no successful XEX build has been confirmed yet. |
| Hardware testing | Scaffolded | Console test checklist: launch `default.xex`, verify automatic discovery, controller navigation, file open probe, and return-to-dashboard behavior. No console run has been performed. |

## Current limitations

- The browser discovers files automatically, but selecting one only probes that it can be opened. It does not deserialize or execute a Roblox place.
- The original December 2007 engine depends on Windows APIs and a desktop G3D/OpenGL renderer. The serializer, platform/content layer, DataModel lifecycle, and Xenon renderer still need real ports.
- Split-screen currently provides viewport geometry only, not four running players.
- No Xenon build or Xbox 360 hardware test is claimed until those steps have actually succeeded.
