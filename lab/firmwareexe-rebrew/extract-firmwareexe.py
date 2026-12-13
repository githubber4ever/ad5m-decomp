#!/usr/bin/env python3
"""Extract FlashForge firmwareExe from a stock OTA tarball (.tgz/.tar/.zip).

Writes to build/firmwareexe-rebrew/firmwareExe by default (gitignored) and
verifies the pinned SHA-256 for Adventurer5MPro-5.2.0.tgz (or any known
release when --allow-any-sha256 is not set).
"""

from __future__ import annotations

import argparse
import hashlib
import io
import os
import re
import sys
import tarfile
import zipfile
from pathlib import Path

_archive_errors: tuple[type[BaseException], ...] = (
    tarfile.TarError,
    zipfile.BadZipFile,
    EOFError,
    OSError,
    RuntimeError,
    ValueError,
)
try:
    import lzma
    import zlib
except ImportError:  # pragma: no cover - stdlib modules absent in minimal builds
    pass
else:
    _archive_errors += (lzma.LZMAError, zlib.error)

PINNED_SHA256 = {
    "Adventurer5MPro-5.2.0": "7cb00b58d26910948049ce7535f0b9fc30f1f7206572a73a7c4796f964e0c100",
    "Adventurer5M-5.2.0": "0a3543529ff38e0b8b5c30f4f4483d61cc0a46c790c43db85c9e978b61711f3b",
    "Adventurer5MPro-3.1.3": "473c0aa21ae37c551353644caa4959437bc6f494f61ac4ec44dc4650f4266c76",
    "Adventurer5MPro-2.3.1": "d90f10771960118ab8c606275e9acc54884a997b8972a2bc9b337ca0ac37f8b6",
}

DEFAULT_EXPECTED_SHA256 = PINNED_SHA256["Adventurer5MPro-5.2.0"]


_SOFTWARE_MEMBER_RE = re.compile(
    r"software-[0-9A-Za-z._-]+\.tar(?:\.(?:xz|gz|bz2))?|software-[0-9A-Za-z._-]+\.(?:tgz|tar\.gz)",
    re.IGNORECASE,
)
_INNER_ARCHIVE_SUFFIXES = (".tgz", ".tar", ".tar.gz", ".tar.xz", ".tar.bz2")


def _extract_from_ota_tar(tar_obj: tarfile.TarFile) -> bytes:
    sw_member = None
    for member in tar_obj.getmembers():
        base = os.path.basename(member.name)
        if _SOFTWARE_MEMBER_RE.fullmatch(base):
            sw_member = member
            break
    if sw_member is None:
        raise FileNotFoundError("No software-*.tar* member found in OTA archive")

    sw_fh = tar_obj.extractfile(sw_member)
    if sw_fh is None:
        raise RuntimeError(f"Could not read {sw_member.name} from OTA archive")

    # Stock FlashForge software-*.tar.xz archives are often uncompressed GNU tar.
    sw_bytes = sw_fh.read()
    with tarfile.open(fileobj=io.BytesIO(sw_bytes), mode="r:*") as sw_tar:
        for member in sw_tar.getmembers():
            if os.path.basename(member.name) == "firmwareExe" and member.isfile():
                fh = sw_tar.extractfile(member)
                if fh is None:
                    raise RuntimeError("Could not extract firmwareExe from software archive")
                data = fh.read()
                if not data:
                    raise RuntimeError(f"firmwareExe member is empty in {sw_member.name}")
                return data
    raise FileNotFoundError(f"firmwareExe not found inside {sw_member.name}")


def extract_firmwareexe(archive_path: Path) -> bytes:
    if zipfile.is_zipfile(archive_path):
        with zipfile.ZipFile(archive_path, "r") as zf:
            tgz_names = sorted(
                n for n in zf.namelist() if n.lower().endswith(_INNER_ARCHIVE_SUFFIXES)
            )
            if not tgz_names:
                raise FileNotFoundError(f"No inner .tgz/.tar found inside {archive_path}")
            # Try each candidate in namelist order; skip non-tar entries
            # instead of crashing on the first or returning a wrong payload.
            errors: list[str] = []
            for name in tgz_names:
                try:
                    inner_bytes = zf.read(name)
                    with tarfile.open(fileobj=io.BytesIO(inner_bytes), mode="r:*") as tf:
                        return _extract_from_ota_tar(tf)
                except Exception as exc:  # noqa: BLE001 - record and try next
                    errors.append(f"{name}: {exc}")
                    continue
            raise FileNotFoundError(
                f"firmwareExe not found in any inner archive of {archive_path}: "
                + "; ".join(errors)
            )

    with tarfile.open(archive_path, mode="r:*") as tf:
        return _extract_from_ota_tar(tf)


def main(argv: list[str] | None = None) -> int:
    repo_root = Path(__file__).resolve().parents[2]
    default_out = repo_root / "original" / "firmwareexe-rebrew" / "firmwareExe"

    parser = argparse.ArgumentParser(
        description="Extract software/firmwareExe from a FlashForge OTA tarball into build/firmwareexe-rebrew/."
    )
    parser.add_argument(
        "ota_archive",
        type=Path,
        help="Path to stock OTA archive (e.g. Adventurer5MPro-5.2.0.tgz)",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        default=default_out,
        help=f"Output path (default: {default_out})",
    )
    parser.add_argument(
        "--expected-sha256",
        default=None,
        help="Expected SHA-256 hex digest (defaults to pinned digest for known archives, or Adventurer5MPro-5.2.0)",
    )
    parser.add_argument(
        "--allow-any-sha256",
        action="store_true",
        help="Skip SHA-256 verification (for inspecting other stock releases)",
    )
    args = parser.parse_args(argv)

    if not args.ota_archive.is_file():
        print(f"error: archive not found: {args.ota_archive}", file=sys.stderr)
        return 2

    try:
        data = extract_firmwareexe(args.ota_archive)
    except _archive_errors as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1
    digest = hashlib.sha256(data).hexdigest()

    expected = args.expected_sha256
    if expected is None and not args.allow_any_sha256:
        stem = args.ota_archive.name
        for suffix in (".tar.gz", ".tar.xz", ".tar.bz2", ".tgz", ".tar", ".zip"):
            if stem.lower().endswith(suffix):
                stem = stem[: -len(suffix)]
                break
        else:
            stem = args.ota_archive.stem
        expected = PINNED_SHA256.get(stem, DEFAULT_EXPECTED_SHA256)

    if not args.allow_any_sha256 and digest != expected:
        print(
            f"error: SHA-256 mismatch for {args.ota_archive.name}\n"
            f"  got:      {digest}\n"
            f"  expected: {expected}\n"
            f"Pass --expected-sha256 <hex> or --allow-any-sha256 for other releases.",
            file=sys.stderr,
        )
        return 1

    try:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_bytes(data)
        os.chmod(args.output, 0o755)
    except OSError as exc:
        print(f"error: cannot write {args.output}: {exc}", file=sys.stderr)
        return 1
    print(f"Extracted {len(data):,} bytes -> {args.output}")
    print(f"SHA-256: {digest} (verified)" if not args.allow_any_sha256 else f"SHA-256: {digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
