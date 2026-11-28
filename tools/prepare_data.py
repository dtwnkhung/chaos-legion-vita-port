#!/usr/bin/env python3
"""Prepare extracted Chaos Legion PC data for PS Vita (ux0:data/chaos_legion/).

Copies required assets from a legally obtained Chaos Legion PC installation
without copying PC executables (.exe/.dll) or savegames. Optionally converts
cutscene .mpg/.m1v videos into PS Vita SceAvPlayer-compatible .mp4 files
when --convert-movies is passed and ffmpeg is installed.
"""

from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

REQUIRED_FILES = ("CLDIP.DAT", "ENG_LAN.dat", "config.txt")
REQUIRED_DIRS = ("ALG", "BG", "IHT", "TIM", "model", "sound")
MOVIE_EXTS = {".mpg", ".mpeg", ".m1v", ".mp4"}


def find_entry_case_insensitive(parent: Path, name: str) -> Path | None:
    direct = parent / name
    if direct.exists():
        return direct
    target_lower = name.lower()
    if parent.is_dir():
        for entry in parent.iterdir():
            if entry.name.lower() == target_lower:
                return entry
    return None


def verify_source_tree(src: Path) -> list[str]:
    missing: list[str] = []
    for fname in REQUIRED_FILES:
        if find_entry_case_insensitive(src, fname) is None:
            missing.append(fname)
    for dname in REQUIRED_DIRS:
        entry = find_entry_case_insensitive(src, dname)
        if entry is None or not entry.is_dir():
            missing.append(f"{dname}/")
    return missing


def convert_movies(movie_src: Path, movie_dst: Path) -> int:
    ffmpeg = shutil.which("ffmpeg")
    if not ffmpeg:
        print("Error: --convert-movies requires ffmpeg on PATH.", file=sys.stderr)
        return 1

    movie_dst.mkdir(parents=True, exist_ok=True)
    clips = sorted(
        p for p in movie_src.iterdir()
        if p.is_file() and p.suffix.lower() in MOVIE_EXTS
    )
    if not clips:
        print(f"Warning: No movie clips found in {movie_src}")
        return 0

    for clip in clips:
        out_mp4 = movie_dst / f"{clip.stem.upper()}.mp4"
        if clip.suffix.lower() == ".mp4":
            shutil.copy2(clip, out_mp4)
            print(f"[movie] copied   {clip.name} -> {out_mp4.name}")
            continue

        cmd = [
            ffmpeg, "-y", "-i", str(clip),
            "-c:v", "libx264", "-profile:v", "baseline", "-level", "3.1",
            "-pix_fmt", "yuv420p", "-vf", "scale=640:-2",
            "-c:a", "aac", "-ar", "48000", "-ac", "2",
            "-movflags", "+faststart",
            str(out_mp4),
        ]
        print(f"[movie] convert  {clip.name} -> {out_mp4.name}")
        res = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
        if res.returncode != 0:
            print(f"Error converting {clip.name}:\n{res.stderr}", file=sys.stderr)
            return res.returncode
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Stage Chaos Legion PC game assets for PS Vita (ux0:data/chaos_legion/)."
    )
    parser.add_argument(
        "--src", required=True, type=Path,
        help="Path to your extracted Chaos Legion PC game folder."
    )
    parser.add_argument(
        "--out", default=Path("./vita_data_staging"), type=Path,
        help="Output staging folder to copy to ux0:data/chaos_legion/ (default: ./vita_data_staging)."
    )
    parser.add_argument(
        "--convert-movies", action="store_true",
        help="Transcode MOVIE/*.mpg and *.m1v into Vita-compatible H.264/AAC MP4 files using ffmpeg."
    )
    args = parser.parse_args()

    src = args.src.expanduser().resolve()
    out = args.out.expanduser().resolve()

    if not src.is_dir():
        print(f"Error: Source folder does not exist: {src}", file=sys.stderr)
        return 1

    missing = verify_source_tree(src)
    if missing:
        print(
            "Error: Missing required Chaos Legion PC assets in source folder:\n  "
            + "\n  ".join(missing),
            file=sys.stderr,
        )
        return 1

    out.mkdir(parents=True, exist_ok=True)

    for fname in REQUIRED_FILES:
        src_file = find_entry_case_insensitive(src, fname)
        assert src_file is not None
        shutil.copy2(src_file, out / fname)
        print(f"[file] {src_file.name} -> {out / fname}")

    for dname in REQUIRED_DIRS:
        src_dir = find_entry_case_insensitive(src, dname)
        assert src_dir is not None
        dst_dir = out / dname
        shutil.copytree(src_dir, dst_dir, dirs_exist_ok=True)
        print(f"[dir]  {src_dir.name}/ -> {dst_dir}/")

    tim_dir = out / "TIM" / "pc"
    orb_tex = find_entry_case_insensitive(tim_dir, "PERM_CL4_AddTex00.tga") if tim_dir.is_dir() else None
    if orb_tex is None:
        print(
            "Warning: TIM/pc/PERM_CL4_AddTex00.tga was not found. Soul Orb particle sprites may not display.",
            file=sys.stderr,
        )

    movie_src = find_entry_case_insensitive(src, "MOVIE")
    if movie_src and movie_src.is_dir():
        if args.convert_movies:
            rc = convert_movies(movie_src, out / "MOVIE")
            if rc != 0:
                return rc
        else:
            shutil.copytree(movie_src, out / "MOVIE", dirs_exist_ok=True)
            print("[dir]  MOVIE/ copied (pass --convert-movies with ffmpeg to transcode cutscenes to .mp4)")

    (out / "save").mkdir(exist_ok=True)
    print(f"\nDone! Copy the contents of:\n  {out}\ninto ux0:data/chaos_legion/ on your PS Vita.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
