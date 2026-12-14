#!/usr/bin/env python3
"""Deterministic pure-Python generator for AD5M / 5M Pro open-source splash assets.

Produces exact-size, 100% reproducible splash screens using only the Python
standard library (no PIL/Pillow dependency):
  - bootlogo.bmp, fastbootlogo.bmp:
      800x480x24 uncompressed Windows BMP (BI_RGB, bottom-up, exact 1,152,054 B)
  - boot.img, start.img, end.img, mcu.img:
      800x480 BGRA32 double-buffer framebuffer dump (exact 3,072,000 B)

License: MIT
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass
import hashlib
from pathlib import Path
import struct
from typing import Sequence

WIDTH = 800
HEIGHT = 480
BMP_HEADER_SIZE = 54
BMP_PIXEL_BYTES = WIDTH * HEIGHT * 3
BMP_TOTAL_SIZE = BMP_HEADER_SIZE + BMP_PIXEL_BYTES  # 1,152,054 bytes
FB_SINGLE_SIZE = WIDTH * HEIGHT * 4                 # 1,536,000 bytes
FB_DOUBLE_SIZE = FB_SINGLE_SIZE * 2                 # 3,072,000 bytes

# Minimal 5x7 bitmap font (each glyph is 7 rows of 5-bit masks, MSB on left).
_FONT_5X7: dict[str, tuple[int, ...]] = {
    " ": (0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00),
    ".": (0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C),
    "-": (0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00),
    "!": (0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04),
    "&": (0x0C, 0x12, 0x14, 0x08, 0x15, 0x12, 0x0D),
    "/": (0x01, 0x02, 0x02, 0x04, 0x08, 0x08, 0x10),
    ":": (0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00),
    "0": (0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E),
    "1": (0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E),
    "2": (0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F),
    "3": (0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E),
    "4": (0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02),
    "5": (0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E),
    "6": (0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E),
    "7": (0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08),
    "8": (0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E),
    "9": (0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C),
    "A": (0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11),
    "B": (0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E),
    "C": (0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E),
    "D": (0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C),
    "E": (0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F),
    "F": (0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10),
    "G": (0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F),
    "H": (0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11),
    "I": (0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E),
    "J": (0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C),
    "K": (0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11),
    "L": (0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F),
    "M": (0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11),
    "N": (0x11, 0x11, 0x19, 0x15, 0x13, 0x11, 0x11),
    "O": (0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E),
    "P": (0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10),
    "Q": (0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D),
    "R": (0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11),
    "S": (0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E),
    "T": (0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04),
    "U": (0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E),
    "V": (0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04),
    "W": (0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11),
    "X": (0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11),
    "Y": (0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04),
    "Z": (0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F),
}

RGB = tuple[int, int, int]


@dataclass(frozen=True)
class SplashSpec:
    filename: str
    fmt: str  # "bmp" or "fb32"
    title: str
    subtitle: str
    accent_rgb: RGB
    bg_rgb: RGB = (16, 20, 28)
    card_rgb: RGB = (26, 33, 46)
    fg_rgb: RGB = (236, 241, 248)
    sub_rgb: RGB = (176, 189, 208)


SPLASH_SPECS: tuple[SplashSpec, ...] = (
    SplashSpec("bootlogo.bmp", "bmp", "AD5M OPEN OS", "BOOTING...", (56, 139, 253)),
    SplashSpec("fastbootlogo.bmp", "bmp", "AD5M OPEN OS", "FASTBOOT", (45, 198, 214)),
    SplashSpec("boot.img", "fb32", "AD5M OPEN OS", "STARTING SYSTEM...", (56, 139, 253)),
    SplashSpec("start.img", "fb32", "FIRMWARE UPDATE", "DO NOT POWER OFF", (245, 158, 11)),
    SplashSpec("end.img", "fb32", "UPDATE COMPLETE", "REMOVE USB & REBOOT", (34, 197, 94)),
    SplashSpec("mcu.img", "fb32", "MCU FLASHING", "DO NOT POWER OFF", (249, 115, 22)),
)


def _check_rgb(rgb: RGB, where: str) -> tuple[int, int, int]:
    try:
        r, g, b = rgb
    except (TypeError, ValueError) as exc:
        raise ValueError(f"{where} must be an (r, g, b) triple, got {rgb!r}") from exc
    if not all(type(c) is int and 0 <= c <= 255 for c in (r, g, b)):
        raise ValueError(f"{where} components must be ints in 0..255, got {rgb!r}")
    return r, g, b


class BGRCanvas:
    """Fast 800x480 top-down BGR24 canvas using bytearray slice fills."""

    def __init__(self, bg_rgb: RGB):
        r, g, b = _check_rgb(bg_rgb, "bg_rgb")
        row = bytes([b, g, r]) * WIDTH
        self.buf = bytearray(row * HEIGHT)

    def fill_rect(self, x: int, y: int, w: int, h: int, rgb: RGB) -> None:
        if not all(type(v) is int for v in (x, y, w, h)):
            raise ValueError(f"fill_rect geometry must be ints, got x={x!r} y={y!r} w={w!r} h={h!r}")
        if w < 0 or h < 0:
            raise ValueError(f"fill_rect size must be non-negative, got {w}x{h}")
        _check_rgb(rgb, "fill_rect rgb")
        x0 = max(0, x)
        y0 = max(0, y)
        x1 = min(WIDTH, x + w)
        y1 = min(HEIGHT, y + h)
        if x0 >= x1 or y0 >= y1:
            return
        span = bytes([rgb[2], rgb[1], rgb[0]]) * (x1 - x0)
        row_bytes = WIDTH * 3
        start_col = x0 * 3
        end_col = x1 * 3
        for row_y in range(y0, y1):
            base = row_y * row_bytes
            self.buf[base + start_col : base + end_col] = span

    def draw_text_centered(self, text: str, center_y: int, scale: int, rgb: RGB) -> None:
        if type(center_y) is not int or type(scale) is not int:
            raise ValueError(
                f"draw_text_centered center_y/scale must be ints, got center_y={center_y!r} scale={scale!r}"
            )
        if scale <= 0:
            raise ValueError(f"scale must be positive, got {scale}")
        up = text.upper()
        unknown = sorted({ch for ch in up if ch not in _FONT_5X7})
        if unknown:
            raise ValueError(f"no 5x7 glyph for character(s): {', '.join(repr(c) for c in unknown)}")
        char_w = 5 * scale
        gap = scale
        total_w = len(up) * (char_w + gap) - gap if up else 0
        start_x = (WIDTH - total_w) // 2
        start_y = center_y - (7 * scale) // 2
        cur_x = start_x
        for ch in up:
            glyph = _FONT_5X7.get(ch, _FONT_5X7[" "])
            for gy, row_mask in enumerate(glyph):
                if row_mask == 0:
                    continue
                py = start_y + gy * scale
                for gx in range(5):
                    if row_mask & (1 << (4 - gx)):
                        self.fill_rect(cur_x + gx * scale, py, scale, scale, rgb)
            cur_x += char_w + gap

    def to_bmp24(self) -> bytes:
        """Encode as an exact 1,152,054-byte 800x480x24 bottom-up Windows BMP."""
        file_hdr = struct.pack(
            "<2sIHHI",
            b"BM",
            BMP_TOTAL_SIZE,
            0,
            0,
            BMP_HEADER_SIZE,
        )
        info_hdr = struct.pack(
            "<IIIHHIIIIII",
            40,               # biSize
            WIDTH,            # biWidth
            HEIGHT,           # biHeight (positive = bottom-up)
            1,                # biPlanes
            24,               # biBitCount
            0,                # biCompression = BI_RGB
            BMP_PIXEL_BYTES,  # biSizeImage
            2835,             # biXPelsPerMeter (72 DPI)
            2835,             # biYPelsPerMeter (72 DPI)
            0,                # biClrUsed
            0,                # biClrImportant
        )
        row_bytes = WIDTH * 3
        out = bytearray(BMP_TOTAL_SIZE)
        out[0:BMP_HEADER_SIZE] = file_hdr + info_hdr
        mv = memoryview(self.buf)
        dst_off = BMP_HEADER_SIZE
        for y in range(HEIGHT - 1, -1, -1):
            src_off = y * row_bytes
            out[dst_off : dst_off + row_bytes] = mv[src_off : src_off + row_bytes]
            dst_off += row_bytes
        return bytes(out)

    def to_bgra32_double_buffer(self) -> bytes:
        """Encode as an exact 3,072,000-byte 800x480 BGRA32 double-buffer dump."""
        frame = bytearray(FB_SINGLE_SIZE)
        # Interleave BGR bytes from self.buf with alpha=0xFF using fast slice assignment.
        frame[0::4] = self.buf[0::3]
        frame[1::4] = self.buf[1::3]
        frame[2::4] = self.buf[2::3]
        frame[3::4] = b"\xFF" * (WIDTH * HEIGHT)
        return bytes(frame) + bytes(frame)


def render_splash(spec: SplashSpec) -> bytes:
    """Render a single splash asset according to its SplashSpec."""
    canvas = BGRCanvas(spec.bg_rgb)
    # Top and bottom accent strips
    canvas.fill_rect(0, 0, WIDTH, 8, spec.accent_rgb)
    canvas.fill_rect(0, HEIGHT - 8, WIDTH, 8, spec.accent_rgb)
    # Centered card with subtle border
    canvas.fill_rect(76, 116, WIDTH - 152, HEIGHT - 232, spec.accent_rgb)
    canvas.fill_rect(80, 120, WIDTH - 160, HEIGHT - 240, spec.card_rgb)
    # Divider bar inside card
    canvas.fill_rect(220, 248, WIDTH - 440, 4, spec.accent_rgb)
    # Title & subtitle
    canvas.draw_text_centered(spec.title, center_y=196, scale=6, rgb=spec.fg_rgb)
    canvas.draw_text_centered(spec.subtitle, center_y=298, scale=4, rgb=spec.sub_rgb)

    if spec.fmt == "bmp":
        data = canvas.to_bmp24()
        if len(data) != BMP_TOTAL_SIZE:
            raise ValueError(f"BMP splash size {len(data)} != {BMP_TOTAL_SIZE}")
        return data
    if spec.fmt == "fb32":
        data = canvas.to_bgra32_double_buffer()
        if len(data) != FB_DOUBLE_SIZE:
            raise ValueError(f"fb32 splash size {len(data)} != {FB_DOUBLE_SIZE}")
        return data
    raise ValueError(f"Unsupported splash format: {spec.fmt}")


def generate_all(
    out_dir: Path, only: Sequence[str] | None = None
) -> dict[str, tuple[Path, str, int]]:
    """Generate splash files into `out_dir` and return {filename: (path, sha256, size)}.

    ``only=None`` generates all assets. An explicit empty ``only`` or any
    unknown filename is an error, so callers never silently get the wrong set.
    """
    if only is None:
        selected = None
    else:
        selected = set(only)
        known = {spec.filename for spec in SPLASH_SPECS}
        unknown = sorted(selected - known)
        if unknown:
            raise ValueError(
                f"Unknown splash filename(s): {', '.join(unknown)}; "
                f"known: {', '.join(sorted(known))}"
            )
        if not selected:
            raise ValueError("only must name at least one splash, or be None for all")
    out_dir.mkdir(parents=True, exist_ok=True)
    results: dict[str, tuple[Path, str, int]] = {}
    for spec in SPLASH_SPECS:
        if selected is not None and spec.filename not in selected:
            continue
        blob = render_splash(spec)
        target = out_dir / spec.filename
        target.write_bytes(blob)
        digest = hashlib.sha256(blob).hexdigest()
        results[spec.filename] = (target, digest, len(blob))
    return results


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Generate deterministic open-source AD5M BMP and BGRA32 splashes."
    )
    parser.add_argument(
        "-o",
        "--out-dir",
        type=Path,
        default=Path("build/stock-os/splashes"),
        help="Output directory for generated splash files",
    )
    parser.add_argument(
        "--only",
        nargs="+",
        choices=[s.filename for s in SPLASH_SPECS],
        default=None,
        help="Optional subset of splash filenames to generate",
    )
    parser.add_argument(
        "--manifest",
        action="store_true",
        help="Write SHA256SUMS manifest alongside generated splashes",
    )
    args = parser.parse_args(argv)
    results = generate_all(args.out_dir, only=args.only)
    lines = []
    for name, (_, digest, size) in results.items():
        print(f"{digest}  {name} ({size} bytes)")
        lines.append(f"{digest}  {name}\n")
    if args.manifest:
        (args.out_dir / "SHA256SUMS").write_text("".join(lines), encoding="ascii")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
