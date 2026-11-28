# 2007 engine loading notes for the Xbox port

These notes come from the current decompilation sources and are intended to guide the next integration stage. They are not a claim that the engine currently builds on Xenon.

## Existing place-load path

The original `RBX::DataModel::loadContent(ContentId)` does the following:

1. Calls `ContentProvider::singleton().getContent(contentId)` to obtain a `std::istream`.
2. Calls `Serializer::load(stream, this)`.
3. Calls `workspace->joinAllHack()` after deserialization.

`DataModel::createDataModel()` constructs the DataModel, calls `initializeContents()`, and starts its RunService. That initialization also creates the Workspace, GUI roots, backpack, StarterPackService, SoundService and JointsService.

## Serializer format discovered

`SerializerV2::load(std::istream&, DataModel*)` accepts either:

- Raw XML, passed directly to `loadXML`; or
- An `RBX_` wrapper. The current code expects file-format version 1, reads a content-table offset, then reads embedded-content records. Each embedded record has a 32-byte content ID, a 32-bit length and a compression byte. The implementation currently rejects non-zero compression. The XML section also has a compression byte and is currently required to be uncompressed.

`loadXML` parses a `roblox` root element and requires schema version 4 or newer before loading children into the DataModel.

This gives us a concrete route to local place loading, but does not yet mean all place files or their assets are supported.

## Xbox blockers in the existing path

- `ContentProvider::findFile` and `findAsset` use Windows ATL `CPath` and `FileExists`.
- `ContentProvider::readContent` writes embedded assets into a Windows cache directory.
- `ContentProvider` construction calls `SHGetFolderPathAndSubDir` and initializes Windows-specific content infrastructure.
- The client renderer still depends on the desktop `Adorn`/G3D rendering path, and the desktop application owns the frame loop and window lifecycle.

## Port sequence

1. Replace the ContentProvider's Windows filesystem/cache paths with an Xbox implementation rooted under `game:/Games/Assets/` (and keep local game files under `game:/Games/`).
2. Preserve the existing `SerializerV2` parser where possible; test raw XML and the `RBX_` container against real 2007 sample places.
3. Create and close DataModel instances safely on the title's lifecycle.
4. Implement a Xenon rendering backend and connect Workspace rendering to it.
5. Only then make A actually enter the selected place instead of merely checking that its file exists.
