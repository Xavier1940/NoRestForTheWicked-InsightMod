#!/usr/bin/env python3
"""Package all 3 ASCII-named release zips and write SHA256 into latest.json."""
import hashlib
import json
import os
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILD_DIR = os.path.join(ROOT, "dist", "build")
VER_FILE = os.path.join(ROOT, "packaging", "trainer-mod", "version.txt")


def sha256_file(path: str) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(65536), b""):
            h.update(chunk)
    return h.hexdigest()


def main() -> int:
    with open(VER_FILE, "r", encoding="utf-8") as f:
        ver = f.read().strip()
    tag = f"v{ver}"
    out_dir = os.path.join(ROOT, "dist", f"release-{tag}")
    os.makedirs(out_dir, exist_ok=True)

    packages = {
        f"WickedInsightMod-{tag}.zip": [
            (os.path.join(BUILD_DIR, "hid.dll"), "hid.dll"),
            (os.path.join(BUILD_DIR, "WickedInsightMod.dll"), "WickedInsightMod.dll"),
            (os.path.join(BUILD_DIR, "WickedTrainerOverlay.exe"), "WickedTrainerOverlay.exe"),
            (os.path.join(BUILD_DIR, "WickedTrainerUI.html"), "WickedTrainerUI.html"),
            (os.path.join(BUILD_DIR, "WickedUpdater.exe"), "WickedUpdater.exe"),
            (os.path.join(ROOT, "packaging", "trainer-mod", "version.txt"), "version.txt"),
            (os.path.join(ROOT, "packaging", "trainer-mod", "使用说明.txt"), "使用说明.txt"),
            (os.path.join(ROOT, "packaging", "trainer-mod", "开关修改器.bat"), "开关修改器.bat"),
            (os.path.join(ROOT, "packaging", "trainer-mod", "检查更新.bat"), "检查更新.bat"),
        ],
        f"WickedDifficultyLock-{tag}.zip": [
            (os.path.join(BUILD_DIR, "hid.dll"), "hid.dll"),
            (os.path.join(BUILD_DIR, "WickedDifficultyLock.dll"), "WickedDifficultyLock.dll"),
            (os.path.join(ROOT, "packaging", "coop-difficulty-lock", "使用说明.txt"), "使用说明.txt"),
            (os.path.join(ROOT, "packaging", "coop-difficulty-lock", "开关难度锁定.bat"), "开关难度锁定.bat"),
        ],
        f"WickedInfiniteLives-{tag}.zip": [
            (os.path.join(BUILD_DIR, "hid.dll"), "hid.dll"),
            (os.path.join(BUILD_DIR, "WickedInfiniteLives.dll"), "WickedInfiniteLives.dll"),
            (os.path.join(ROOT, "packaging", "coop-infinite-lives", "使用说明.txt"), "使用说明.txt"),
            (os.path.join(ROOT, "packaging", "coop-infinite-lives", "开关无限命数.bat"), "开关无限命数.bat"),
        ],
    }

    hashes = {}
    for zname, entries in packages.items():
        zpath = os.path.join(out_dir, zname)
        with zipfile.ZipFile(zpath, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zf:
            for src, arc in entries:
                if not os.path.isfile(src):
                    raise FileNotFoundError(f"Missing build artifact: {src}")
                zf.write(src, arc)
        digest = sha256_file(zpath)
        hashes[zname] = digest
        print(f"Created {zname} ({os.path.getsize(zpath)} bytes) sha256={digest}")

    main_zip = f"WickedInsightMod-{tag}.zip"
    manifest_path = os.path.join(ROOT, "latest.json")
    manifest = {}
    if os.path.isfile(manifest_path):
        with open(manifest_path, "r", encoding="utf-8") as f:
            manifest = json.load(f)

    manifest["version"] = ver
    manifest["tag_name"] = tag
    manifest["html_url"] = f"https://github.com/Xavier1940/NoRestForTheWicked-InsightMod/releases/tag/{tag}"
    manifest["asset_name"] = main_zip
    manifest["download_url"] = f"https://github.com/Xavier1940/NoRestForTheWicked-InsightMod/releases/download/{tag}/{main_zip}"
    manifest["sha256"] = hashes[main_zip]

    with open(manifest_path, "w", encoding="utf-8") as f:
        json.dump(manifest, f, ensure_ascii=False, indent=2)
        f.write("\n")
    print(f"Updated latest.json -> version={ver}, sha256={hashes[main_zip]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
