import argparse
import json
import zipfile
from pathlib import Path
from tempfile import TemporaryDirectory


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--library", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()

    library = args.library.resolve()
    output = args.output.resolve()
    if not library.is_file():
        raise FileNotFoundError(f"Native library not found: {library}")

    manifest = {
        "type": "preload-native",
        "name": "WorldBookmark",
        "author": "World Bookmark Contributors",
        "description": "World-specific coordinate bookmarks for Minecraft Bedrock.",
        "version": "0.2.0-dev",
        "minecraft_versions": ["1.26.71.1"],
        "entry": "libWorldBookmark.so",
        "overwrite_files": [],
        "overwrite_folders": [],
    }

    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as temp_dir:
        temporary = Path(temp_dir) / output.name
        with zipfile.ZipFile(temporary, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
            archive.writestr("manifest.json", json.dumps(manifest, indent=2) + "\n")
            archive.write(library, "libWorldBookmark.so")

        with zipfile.ZipFile(temporary, "r") as archive:
            if set(archive.namelist()) != {"manifest.json", "libWorldBookmark.so"}:
                raise RuntimeError("Unexpected package contents")
            if json.loads(archive.read("manifest.json")) != manifest:
                raise RuntimeError("Manifest validation failed")
            bad_entry = archive.testzip()
            if bad_entry:
                raise RuntimeError(f"Corrupt package entry: {bad_entry}")
        temporary.replace(output)

    print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
