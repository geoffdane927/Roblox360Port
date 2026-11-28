# Xbox 360 port progress

Last updated: 2026-11-27

Status meanings:
- **Not started** — no implementation yet.
- **Scaffolded** — an initial isolated implementation exists, but is not integrated or verified on the target.
- **Working** — compiled and functionally tested on Xbox 360 hardware or a suitable XDK test environment.

## Requested features

| Feature | Status | Notes |
|---|---|---|
| Game browser backed by a local file | Scaffolded | Added a catalog parser for `id|title|content path` entries. No browser UI or content launching yet. |
| Xbox 360 controller support | Scaffolded | Added an XInput polling wrapper with button flags, triggers, and normalized sticks. Not compiled against the XDK yet. |
| Split-screen | Not started | Optional investigation after a single-player build works. |

## Port foundation

| Area | Status | Notes |
|---|---|---|
| Separate Xbox 360 source directory | Scaffolded | Work is isolated under `Xbox360/`; original Windows sources are untouched. |
| Xbox 360 XEX entry point | Not started | Requires selecting the XDK startup/runtime setup. |
| Rendering backend | Not started | Existing Windows client relies on Windows UI/MFC and desktop graphics dependencies; an Xbox-native renderer path is still needed. |
| Engine startup integration | Not started | The catalog and controller wrappers are not connected to the Roblox engine yet. |
| Build with Xbox 360 XDK | Not started | No XDK build has been run in this environment. |
| Hardware testing | Not started | No XEX has been produced or run on console. |

## Known constraints

- The source tree is a December 2007 Windows decompilation, not a ready-made cross-platform engine.
- The desktop executable depends on MFC/ATL, Win32 APIs, DirectInput, and desktop rendering libraries. Those cannot be assumed to exist on Xbox 360.
- The first practical milestone is a minimal XEX that can read the catalog, draw a selectable list, and react to a controller. Loading the original game engine comes after the platform shell is proven.
- Split-screen is deliberately deferred because it multiplies rendering, camera, UI, and input integration work.

## Next steps

1. Confirm the XDK include/library setup and compile the catalog and XInput wrappers in a minimal Xbox 360 target.
2. Add a minimal XEX startup loop and verify controller polling.
3. Draw the catalog entries and implement selection/navigation.
4. Define how a catalog entry maps to a locally stored place/world file and connect the selected entry to the engine.
5. Investigate a second viewport/camera and per-player controller assignment for split-screen.
