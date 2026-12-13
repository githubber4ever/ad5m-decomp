#!/usr/bin/env python3
"""Symlink untracked build/ (reference binaries, toolchains, staged Qt 4.8.6 headers)
from the primary git checkout into a git worktree (e.g. gauntlet --jobs N lanes).

Safe and idempotent: no-op in the primary checkout or if build/ already exists.
"""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path


def main() -> int:
    repo_root = Path(__file__).resolve().parent.parent
    local_build = repo_root / "build"
    if local_build.is_symlink() and not local_build.exists():
        try:
            target = local_build.resolve(strict=False)
        except RuntimeError:
            target = local_build.readlink()
        print(
            f"ERR: {local_build} is a broken symlink to {target}",
            file=sys.stderr,
        )
        return 1
    if local_build.exists():
        if not local_build.is_dir():
            print(
                f"ERR: {local_build} exists but is not a directory",
                file=sys.stderr,
            )
            return 1
        print(f"OK: {local_build} already present")
        return 0

    try:
        common_dir = subprocess.check_output(
            ["git", "rev-parse", "--git-common-dir"],
            cwd=repo_root,
            text=True,
            stderr=subprocess.DEVNULL,
        ).strip()
    except (subprocess.CalledProcessError, FileNotFoundError) as exc:
        print(f"ERR: git rev-parse --git-common-dir failed: {exc}", file=sys.stderr)
        return 1

    primary_root = (repo_root / common_dir).resolve().parent
    primary_build = primary_root / "build"
    if not primary_build.is_dir():
        print(
            f"SKIP: primary checkout build/ not found at {primary_build} "
            "(run 'make setup && make setup-toolchains-labs' in primary checkout first)",
            file=sys.stderr,
        )
        return 0

    try:
        local_build.symlink_to(primary_build, target_is_directory=True)
    except FileExistsError:
        if local_build.is_dir():
            print(f"OK: {local_build} already present")
            return 0
        print(f"ERR: {local_build} appeared while linking to {primary_build}", file=sys.stderr)
        return 1
    print(f"OK: linked {local_build} -> {primary_build}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
