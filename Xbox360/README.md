# Xbox 360 port work

This directory contains a separate Xbox 360 platform target and early porting scaffolding. It does not change the original Windows decompilation target.

## Current scope

- Read a local game catalog and expose entries to a browser UI.
- Read Xbox 360 controller state through XInput.
- Keep split-screen as a later investigation; it is not part of the first playable milestone.

## Game catalog format

The catalog is UTF-8/ASCII text, one entry per line:

```
# id|display name|local content path
baseplate|Baseplate|game:\\Games\\Baseplate
obby01|Obstacle Course|game:\\Games\\Obby01
```

Blank lines and lines whose first non-whitespace character is `#` are ignored. All three fields are required. The parser does not launch content yet; it only reads and validates catalog entries. The caller chooses the catalog path so the eventual XEX can use the storage location appropriate to the deployment.

## Integration status

The code here is an isolated foundation, not yet wired into Roblox's startup, renderer, or data model. It has not been compiled with the Xbox 360 XDK or tested on hardware. The next integration step is a minimal XEX entry point and a browser screen using the engine's existing GUI/rendering facilities.

## Controller mapping

The initial input layer exposes the common face buttons, shoulders, triggers, stick clicks, Start/Back, D-pad, and normalized left/right sticks. UI navigation and in-game actions will be mapped in a later integration step.
