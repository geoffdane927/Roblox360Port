# Xbox 360 port work

This directory contains a separate Xbox 360 platform target and early porting scaffolding. It does not change the original Windows decompilation target.

## Current scope

- Read a local game catalog, navigate entries, and confirm a selection.
- Read Xbox 360 controller state through XInput and adapt it to Roblox's existing input interface.
- Keep split-screen as a later investigation; it is not part of the first playable milestone.

## Game catalog format

The catalog is UTF-8/ASCII text, one entry per line:

```
# id|display name|local content path
baseplate|Baseplate|game:\\Games\\Baseplate
obby01|Obstacle Course|game:\\Games\\Obby01
```

Blank lines and lines whose first non-whitespace character is `#` are ignored. All three fields are required. `GameCatalog` reads and validates entries; `GameBrowser` adds wraparound selection and A-button confirmation. The caller chooses the catalog path so the eventual XEX can use the storage location appropriate to the deployment. The selected entry is not launched yet.

## Browser controls

- D-pad up/down or left-stick up/down: change selection (one entry per press).
- A: confirm the highlighted entry.

## Controller mapping

The XInput adapter maps the left stick to the existing WASD movement inputs, the right stick and D-pad to arrow inputs, A to jump, Start to Return, Back to Escape, and shoulder/trigger inputs to modifier keys. It exposes controller state through `RBX::UserInputBase`, which the existing `RBX::PlayerController` already consumes.

## Integration status

The code here is an isolated foundation, not yet wired into Roblox's startup, renderer, or data model. It has not been compiled with the Xbox 360 XDK or tested on hardware. The next integration step is a minimal XEX entry point and a browser screen using the engine's existing GUI/rendering facilities.
