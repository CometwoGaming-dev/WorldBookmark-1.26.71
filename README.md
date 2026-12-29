# World Bookmark — Levi Launcher native mod (development build)

World Bookmark is a native C++ mod for Levi Launcher / Preloader. It stores named coordinate bookmarks in the mod's config directory and scopes them by a manually supplied world ID.

## Current status

Implemented in this development build:
- Preloader lifecycle using `PL_REGISTER_MOD` and `pl::mod::ModContext`.
- Levi Launcher Mod Menu registration using `pl::modmenu::ModuleBuilder`.
- Persistent JSON bookmark storage in the mod config directory.
- Add/list/search/update/delete and import/export primitives in the core storage classes.
- Manual coordinate, dimension, category, description, and world ID entry.

Not yet implemented:
- Automatic player coordinate or dimension capture.
- Automatic/stable world identity.
- Full bookmark browser and edit/delete screens.
- Live distance/compass, world-space markers, and screenshot thumbnails.

The uploaded Reach Visualization source was used as a reference for the Preloader lifecycle, Mod Menu callback signatures, xmake/NDK build, and `.mcmod` packaging approach. Its BedrockTools game wrappers are not copied into this project.

## Build

The GitHub Actions workflow builds for Android ARM64 with Android NDK r28c and packages `WorldBookmark.mcmod`. The workflow artifact is published as `WorldBookmark-mcmod` after a successful run.

For a local build, install xmake, Python 3, and Android NDK r28c, then run:

```sh
xmake f -y -p android -a arm64-v8a -m release --ndk=/path/to/android-ndk-r28c
xmake -r -y
```

Output: `build/android/arm64-v8a/release/WorldBookmark.mcmod`.

## Compatibility note

The manifest targets Minecraft `1.26.71`, but this is not a runtime compatibility guarantee. Test the generated package with your exact Levi Launcher and Preloader versions before treating it as a release.
