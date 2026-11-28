#!/usr/bin/env python3
"""PS Vita LiveArea & Icon asset generator + strict verifier for Chaos Legion Vita (CHLG00002).

Generates PS Vita-compatible 8-bit indexed palette ("8-bit colormap") PNG assets
composited from original Chaos Legion artwork (TIM/TITLE/TITLEBG.tga and
TIM/LEG_BACK.tga) with a pure-Python fallback if the PC game directory is absent.

PS Vita ScePromoterUtil / VitaShell strictly requires every PNG in sce_sys/ to be
an 8-bit indexed colormap PNG (IHDR bit_depth=8, color_type=3, PLTE <= 256 RGB
entries). Non-indexed (RGB/RGBA) PNGs fail installation with error 0x8010113D.

`--verify-only` uses Python 3 stdlib only (no Pillow/NumPy required) so CMake
configure-time verification has zero external dependencies.

Outputs:
  - <out-dir>/icon0.png                      (128x128, 8-bit colormap)
  - <out-dir>/pic0.png                       (960x544, 8-bit colormap)
  - <out-dir>/livearea/contents/bg.png       (840x500, 8-bit colormap)
  - <out-dir>/livearea/contents/startup.png  (280x158, 8-bit colormap)
  - <out-dir>/livearea/contents/template.xml
"""

from __future__ import annotations

import argparse
import math
import os
import struct
import sys
import xml.etree.ElementTree as ET
import zlib
from typing import Dict, List, Optional, Tuple

TEMPLATE_XML = """<?xml version="1.0" encoding="utf-8"?>
<livearea style="a1" format-ver="01.00" content-rev="1">
  <livearea-background>
    <image>bg.png</image>
  </livearea-background>
  <gate>
    <startup-image>startup.png</startup-image>
  </gate>
</livearea>
"""


# ---------------------------------------------------------------------------
# Strict stdlib-only PNG / XML verification & canonical indexed PNG encoder
# ---------------------------------------------------------------------------

def png_chunk(chunk_type: bytes, data: bytes) -> bytes:
    crc = zlib.crc32(chunk_type)
    crc = zlib.crc32(data, crc) & 0xFFFFFFFF
    return struct.pack(">I", len(data)) + chunk_type + data + struct.pack(">I", crc)


def write_canonical_indexed_png(
    out_path: str,
    width: int,
    height: int,
    palette_rgb: List[Tuple[int, int, int]],
    indices: bytes,
) -> int:
    """Write a minimal canonical 8-bit indexed PNG (IHDR+PLTE+IDAT+IEND only)."""
    if not (1 <= len(palette_rgb) <= 256):
        raise ValueError(f"Invalid palette length {len(palette_rgb)} (expected 1..256)")
    if len(indices) != width * height:
        raise ValueError(f"Index buffer size {len(indices)} != {width * height}")

    # PNG spec §12.8: filter type 0 (None) is best for indexed-color images
    row_stride = width + 1
    raw = bytearray(row_stride * height)
    for y in range(height):
        dst = y * row_stride
        raw[dst] = 0
        src = y * width
        raw[dst + 1 : dst + row_stride] = indices[src : src + width]

    ihdr = struct.pack(">IIBBBBB", width, height, 8, 3, 0, 0, 0)
    plte = bytes(ch for rgb in palette_rgb for ch in rgb)
    idat = zlib.compress(bytes(raw), level=9)

    png_bytes = (
        b"\x89PNG\r\n\x1a\n"
        + png_chunk(b"IHDR", ihdr)
        + png_chunk(b"PLTE", plte)
        + png_chunk(b"IDAT", idat)
        + png_chunk(b"IEND", b"")
    )

    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    with open(out_path, "wb") as f:
        f.write(png_bytes)
    return len(palette_rgb)


def verify_png_bytes(
    data: bytes,
    label: str,
    expected_w: int,
    expected_h: int,
) -> Tuple[int, int, int, int, int]:
    """Strictly validate PNG signature, IHDR (8-bit indexed colormap), PLTE, IDAT, IEND & CRCs."""
    if len(data) < 33 or data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError(f"{label}: invalid PNG signature")

    pos = 8
    total_len = len(data)
    ihdr_info: Optional[Tuple[int, int, int, int]] = None
    plte_entries: Optional[int] = None
    idat_parts: List[bytes] = []
    seen_iend = False
    chunk_index = 0

    while pos < total_len:
        if pos + 12 > total_len:
            raise ValueError(f"{label}: truncated PNG chunk header at offset {pos}")
        chunk_len, chunk_type = struct.unpack(">I4s", data[pos : pos + 8])
        data_start = pos + 8
        data_end = data_start + chunk_len
        crc_end = data_end + 4
        if crc_end > total_len:
            raise ValueError(f"{label}: truncated PNG chunk {chunk_type!r} at offset {pos}")

        chunk_data = data[data_start:data_end]
        (stored_crc,) = struct.unpack(">I", data[data_end:crc_end])
        calc_crc = zlib.crc32(chunk_data, zlib.crc32(chunk_type)) & 0xFFFFFFFF
        if stored_crc != calc_crc:
            raise ValueError(
                f"{label}: CRC mismatch in chunk {chunk_type!r} "
                f"(stored=0x{stored_crc:08x}, calc=0x{calc_crc:08x})"
            )

        if chunk_index == 0:
            if chunk_type != b"IHDR" or chunk_len != 13:
                raise ValueError(f"{label}: invalid IHDR chunk ({chunk_type!r}, len={chunk_len})")
            w, h, bit_depth, color_type, comp, filt, interlace = struct.unpack(
                ">IIBBBBB", chunk_data
            )
            if (w, h) != (expected_w, expected_h):
                raise ValueError(
                    f"{label}: dimensions {w}x{h} != expected {expected_w}x{expected_h}"
                )
            if bit_depth != 8:
                raise ValueError(
                    f"{label}: bit depth {bit_depth} != 8 "
                    f"(PS Vita LiveArea requires 8-bit colormap PNG)"
                )
            if color_type != 3:
                raise ValueError(
                    f"{label}: color type {color_type} != 3 "
                    f"(PS Vita LiveArea strictly requires 8-bit indexed colormap PNG; "
                    f"non-indexed PNGs fail with VitaShell Error 0x8010113D)"
                )
            if comp != 0 or filt != 0 or interlace != 0:
                raise ValueError(
                    f"{label}: unexpected PNG flags comp={comp} filt={filt} interlace={interlace}"
                )
            ihdr_info = (w, h, bit_depth, color_type)
        elif chunk_type == b"IHDR":
            raise ValueError(f"{label}: duplicate IHDR chunk")
        elif chunk_type == b"PLTE":
            if plte_entries is not None:
                raise ValueError(f"{label}: duplicate PLTE chunk")
            if idat_parts:
                raise ValueError(f"{label}: PLTE chunk must appear before IDAT")
            if chunk_len == 0 or (chunk_len % 3) != 0:
                raise ValueError(
                    f"{label}: invalid PLTE length {chunk_len} (must be non-empty multiple of 3)"
                )
            entries = chunk_len // 3
            if entries > 256:
                raise ValueError(f"{label}: PLTE has {entries} entries (> 256 max)")
            plte_entries = entries
        elif chunk_type == b"IDAT":
            if plte_entries is None:
                raise ValueError(f"{label}: missing PLTE chunk before IDAT")
            idat_parts.append(chunk_data)
        elif chunk_type == b"IEND":
            if chunk_len != 0:
                raise ValueError(f"{label}: IEND chunk must have length 0 (got {chunk_len})")
            seen_iend = True
            pos = crc_end
            break

        pos = crc_end
        chunk_index += 1

    if ihdr_info is None:
        raise ValueError(f"{label}: missing IHDR chunk")
    if plte_entries is None:
        raise ValueError(f"{label}: missing PLTE chunk")
    if not idat_parts:
        raise ValueError(f"{label}: missing IDAT chunk")
    if not seen_iend:
        raise ValueError(f"{label}: missing IEND chunk")
    if pos != total_len:
        raise ValueError(f"{label}: {total_len - pos} trailing bytes after IEND")

    w, h, bit_depth, color_type = ihdr_info
    try:
        raw = zlib.decompress(b"".join(idat_parts))
    except zlib.error as exc:
        raise ValueError(f"{label}: corrupt IDAT zlib stream: {exc}") from exc

    expected_raw_len = h * (w + 1)
    if len(raw) != expected_raw_len:
        raise ValueError(
            f"{label}: decompressed IDAT length {len(raw)} != expected {expected_raw_len}"
        )

    row_stride = w + 1
    for y in range(h):
        row_off = y * row_stride
        filt_byte = raw[row_off]
        if filt_byte > 4:
            raise ValueError(f"{label}: invalid PNG filter byte {filt_byte} on scanline {y}")
        if filt_byte == 0 and plte_entries < 256:
            row_max = max(raw[row_off + 1 : row_off + row_stride])
            if row_max >= plte_entries:
                raise ValueError(
                    f"{label}: scanline {y} references palette index {row_max} >= PLTE {plte_entries}"
                )

    return w, h, bit_depth, color_type, plte_entries


def verify_png_ihdr(path: str, expected_w: int, expected_h: int) -> Tuple[int, int, int, int, int]:
    if not os.path.isfile(path):
        raise ValueError(f"{path}: file does not exist")
    with open(path, "rb") as f:
        data = f.read()
    return verify_png_bytes(data, path, expected_w, expected_h)


def verify_template_xml(xml_path: str) -> int:
    if not os.path.isfile(xml_path):
        raise ValueError(f"{xml_path}: file does not exist")
    with open(xml_path, "r", encoding="utf-8") as f:
        content = f.read()
    if not content.strip():
        raise ValueError(f"{xml_path}: file is empty")
    try:
        root = ET.fromstring(content)
    except ET.ParseError as exc:
        raise ValueError(f"{xml_path}: invalid XML: {exc}") from exc
    if root.tag != "livearea":
        raise ValueError(f"{xml_path}: root element is <{root.tag}>, expected <livearea>")
    bg_node = root.find("./livearea-background/image")
    startup_node = root.find("./gate/startup-image")
    if bg_node is None or (bg_node.text or "").strip() != "bg.png":
        raise ValueError(f"{xml_path}: missing <livearea-background><image>bg.png</image>")
    if startup_node is None or (startup_node.text or "").strip() != "startup.png":
        raise ValueError(f"{xml_path}: missing <gate><startup-image>startup.png</startup-image>")
    return os.path.getsize(xml_path)


# ---------------------------------------------------------------------------
# Original Chaos Legion TGA loader (handles 8-bit 32-bit-BGRA CLUT TGAs)
# ---------------------------------------------------------------------------

def load_cl_tga(path: str):
    """Load Chaos Legion palettized (32-bit BGRA CLUT) or RGBA TGA into a PIL RGBA Image."""
    from PIL import Image

    with open(path, "rb") as f:
        data = f.read()

    id_len, cmap_type, img_type = struct.unpack_from("<BBB", data, 0)
    _cmap_orig, cmap_len, cmap_depth = struct.unpack_from("<HHB", data, 3)
    _x_orig, _y_orig, w, h, bpp, desc = struct.unpack_from("<HHHHBB", data, 8)
    pos = 18 + id_len

    palette: Optional[List[Tuple[int, int, int, int]]] = None
    if cmap_type == 1:
        bpc = cmap_depth // 8
        cmap_bytes = data[pos : pos + cmap_len * bpc]
        pos += cmap_len * bpc
        palette = []
        for i in range(cmap_len):
            off = i * bpc
            if bpc == 4:
                b, g, r, a = cmap_bytes[off : off + 4]
                palette.append((r, g, b, a))
            elif bpc == 3:
                b, g, r = cmap_bytes[off : off + 3]
                palette.append((r, g, b, 255))
            else:
                raise ValueError(f"{path}: unsupported cmap_depth={cmap_depth}")

    is_rle = img_type in (9, 10, 11)
    raw_type = img_type - 8 if is_rle else img_type
    px_bytes = bpp // 8
    total_px = w * h

    if not is_rle:
        pix = data[pos : pos + total_px * px_bytes]
    else:
        buf = bytearray()
        while len(buf) < total_px * px_bytes and pos < len(data):
            hdr = data[pos]
            pos += 1
            cnt = (hdr & 0x7F) + 1
            if hdr & 0x80:
                val = data[pos : pos + px_bytes]
                pos += px_bytes
                buf.extend(val * cnt)
            else:
                buf.extend(data[pos : pos + cnt * px_bytes])
                pos += cnt * px_bytes
        pix = bytes(buf)

    out_px = bytearray(total_px * 4)
    if raw_type == 1 and palette is not None:
        plen = len(palette)
        for i in range(total_px):
            idx = pix[i]
            r, g, b, a = palette[idx] if idx < plen else (0, 0, 0, 255)
            o = i * 4
            out_px[o] = r
            out_px[o + 1] = g
            out_px[o + 2] = b
            out_px[o + 3] = a
    elif raw_type == 2:
        for i in range(total_px):
            off = i * px_bytes
            b, g, r = pix[off], pix[off + 1], pix[off + 2]
            a = pix[off + 3] if px_bytes == 4 else 255
            o = i * 4
            out_px[o] = r
            out_px[o + 1] = g
            out_px[o + 2] = b
            out_px[o + 3] = a
    else:
        raise ValueError(f"{path}: unsupported TGA img_type={img_type}")

    img = Image.frombytes("RGBA", (w, h), bytes(out_px))
    if (desc & 0x20) == 0:
        img = img.transpose(Image.FLIP_TOP_BOTTOM)
    return img


def find_game_dir(explicit: Optional[str]) -> Optional[str]:
    """Locate Chaos_Legion_(ran setup) read-only game asset directory."""
    candidates: List[str] = []
    if explicit:
        candidates.append(explicit)
    script_dir = os.path.dirname(os.path.abspath(__file__))
    repo_root = os.path.abspath(os.path.join(script_dir, ".."))
    candidates.extend(
        [
            os.path.join(repo_root, "..", "Chaos_Legion_(ran setup)"),
            os.path.expanduser("~/Projects/P_V/game_port/Chaos_Legion_(ran setup)"),
        ]
    )
    for c in candidates:
        c_abs = os.path.abspath(c)
        if os.path.isfile(os.path.join(c_abs, "TIM", "TITLE", "TITLEBG.tga")) and os.path.isfile(
            os.path.join(c_abs, "TIM", "LEG_BACK.tga")
        ):
            return c_abs
    return None


def load_serif_font(size: int, bold: bool = False):
    """Load a chiseled gothic-friendly serif font (falls back cleanly if unavailable)."""
    from PIL import ImageFont

    font_candidates = [
        ("/System/Library/Fonts/Optima.ttc", 1 if bold else 0),
        ("/System/Library/Fonts/Palatino.ttc", 1 if bold else 0),
        ("/System/Library/Fonts/Times.ttc", 1 if bold else 0),
        ("/System/Library/Fonts/Supplemental/Cinzel.ttf", 0),
        ("/System/Library/Fonts/Supplemental/Copperplate.ttc", 1 if bold else 0),
        ("/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf", 0),
        ("/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf", 0),
    ]
    for path, idx in font_candidates:
        if os.path.isfile(path):
            try:
                return ImageFont.truetype(path, size=size, index=idx)
            except OSError:
                try:
                    return ImageFont.truetype(path, size=size)
                except OSError:
                    continue
    return ImageFont.load_default()


def draw_tracked_text(
    img,
    text: str,
    cx: int,
    cy: int,
    font,
    tracking: int,
    top_rgb: Tuple[int, int, int],
    bot_rgb: Tuple[int, int, int],
    shadow_offset: int = 2,
    shadow_blur: float = 2.0,
    glow_rgb: Optional[Tuple[int, int, int]] = None,
) -> None:
    """Render crisp, horizontally centered tracked text with vertical metallic gradient & drop shadow."""
    from PIL import Image, ImageDraw, ImageFilter
    import numpy as np

    # Measure individual glyphs
    dummy = ImageDraw.Draw(Image.new("L", (1, 1)))
    glyph_w: List[int] = []
    max_h = 0
    ascent_min = 9999
    descent_max = -9999
    for ch in text:
        bbox = dummy.textbbox((0, 0), ch, font=font)
        gw = max(1, bbox[2] - bbox[0]) if ch != " " else max(4, int(font.size * 0.38))
        glyph_w.append(gw)
        if ch != " ":
            ascent_min = min(ascent_min, bbox[1])
            descent_max = max(descent_max, bbox[3])
    if ascent_min > descent_max:
        ascent_min, descent_max = 0, font.size
    max_h = max(1, descent_max - ascent_min)
    total_w = sum(glyph_w) + tracking * max(0, len(text) - 1)

    pad = max(10, int(shadow_blur * 3) + shadow_offset + 4)
    mw = total_w + pad * 2
    mh = max_h + pad * 2
    mask = Image.new("L", (mw, mh), 0)
    mdraw = ImageDraw.Draw(mask)

    x_cur = pad
    for ch, gw in zip(text, glyph_w):
        if ch != " ":
            bbox = dummy.textbbox((0, 0), ch, font=font)
            mdraw.text((x_cur - bbox[0], pad - ascent_min), ch, fill=255, font=font)
        x_cur += gw + tracking

    x0 = cx - total_w // 2 - pad
    y0 = cy - max_h // 2 - pad

    # Optional soft crimson back-glow
    if glow_rgb is not None:
        glow_m = mask.filter(ImageFilter.GaussianBlur(radius=shadow_blur * 1.8))
        glow_layer = Image.new("RGBA", (mw, mh), (*glow_rgb, 0))
        ga = (np.asarray(glow_m, dtype=np.float32) * 0.55).clip(0, 255).astype(np.uint8)
        glow_layer.putalpha(Image.fromarray(ga, mode="L"))
        img.alpha_composite(glow_layer, (x0, y0))

    # Crisp drop shadow
    if shadow_offset > 0:
        sh_m = mask.filter(ImageFilter.GaussianBlur(radius=shadow_blur))
        sh_layer = Image.new("RGBA", (mw, mh), (4, 2, 4, 0))
        sa = (np.asarray(sh_m, dtype=np.float32) * 0.92).clip(0, 255).astype(np.uint8)
        sh_layer.putalpha(Image.fromarray(sa, mode="L"))
        img.alpha_composite(sh_layer, (x0 + shadow_offset, y0 + shadow_offset))

    # Vertical metallic gradient fill
    grad = np.zeros((mh, mw, 4), dtype=np.uint8)
    for py in range(mh):
        t = (py - pad) / max(1.0, float(max_h - 1))
        t = max(0.0, min(1.0, t))
        grad[py, :, 0] = int(top_rgb[0] * (1.0 - t) + bot_rgb[0] * t + 0.5)
        grad[py, :, 1] = int(top_rgb[1] * (1.0 - t) + bot_rgb[1] * t + 0.5)
        grad[py, :, 2] = int(top_rgb[2] * (1.0 - t) + bot_rgb[2] * t + 0.5)
    grad[:, :, 3] = np.asarray(mask, dtype=np.uint8)
    img.alpha_composite(Image.fromarray(grad, mode="RGBA"), (x0, y0))


def make_radial_gothic_bg(
    w: int,
    h: int,
    cx: float,
    cy: float,
    rx: float,
    ry: float,
    core_rgb: Tuple[float, float, float],
    edge_rgb: Tuple[float, float, float] = (7.0, 5.0, 9.0),
):
    """Render a smooth obsidian-to-crimson radial gothic backdrop with subtle iron grain."""
    from PIL import Image
    import numpy as np

    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    dx = (xx - cx) / max(1.0, rx)
    dy = (yy - cy) / max(1.0, ry)
    d2 = dx * dx + dy * dy
    glow = 1.0 / (1.0 + d2 * 1.85)
    glow = glow * glow

    nx = (xx / max(1.0, w - 1)) * 2.0 - 1.0
    ny = (yy / max(1.0, h - 1)) * 2.0 - 1.0
    vig = 1.0 - 0.50 * np.minimum(1.0, nx * nx * 0.65 + ny * ny * 0.55)

    # Subtle forged-iron diagonal sheen
    diag = np.where(((xx.astype(np.int32) + yy.astype(np.int32)) & 3) == 0, 0.018, -0.008)
    scale = np.clip(vig + diag, 0.0, 1.15)

    rgb = np.zeros((h, w, 3), dtype=np.float32)
    for ch in range(3):
        rgb[:, :, ch] = (edge_rgb[ch] + (core_rgb[ch] - edge_rgb[ch]) * glow) * scale
    rgb = np.clip(rgb + 0.5, 0, 255).astype(np.uint8)
    return Image.fromarray(rgb, mode="RGB").convert("RGBA")


def composite_glyph(
    dst_rgba,
    glyph_rgba,
    cx: int,
    cy: int,
    target_size: int,
    tint_rgb: Tuple[float, float, float] = (242.0, 236.0, 232.0),
    glow_rgb: Tuple[float, float, float] = (196.0, 24.0, 38.0),
    opacity: float = 1.0,
    glow_strength: float = 0.85,
    glow_radius: float = 5.0,
) -> None:
    """Composite TIM/LEG_BACK.tga Chaos Legion Glyph cleanly with crimson aura and crisp metallic sheen."""
    from PIL import Image, ImageFilter
    import numpy as np

    arr = np.asarray(glyph_rgba, dtype=np.float32)
    # Luminance mask from LEG_BACK (black bg, glowing white glyph)
    lum = (0.299 * arr[:, :, 0] + 0.587 * arr[:, :, 1] + 0.114 * arr[:, :, 2]) / 255.0
    # Tighten black floor slightly to eliminate background haze
    lum = np.clip((lum - 0.04) / 0.96, 0.0, 1.0)

    # Crop tightly around active glyph bbox with 2px pad
    nz = np.argwhere(lum > 0.05)
    if len(nz) > 0:
        y0, x0 = nz.min(axis=0)
        y1, x1 = nz.max(axis=0)
        pad = 2
        y0 = max(0, y0 - pad)
        x0 = max(0, x0 - pad)
        y1 = min(lum.shape[0] - 1, y1 + pad)
        x1 = min(lum.shape[1] - 1, x1 + pad)
        lum = lum[y0 : y1 + 1, x0 : x1 + 1]

    # Fit inside target_size preserving exact 1:1 aspect ratio
    gh, gw = lum.shape
    scale = target_size / max(gw, gh)
    nw = max(1, int(round(gw * scale)))
    nh = max(1, int(round(gh * scale)))

    lum_img = Image.fromarray((lum * 255.0).clip(0, 255).astype(np.uint8), mode="L")
    lum_resized = lum_img.resize((nw, nh), Image.LANCZOS)
    # Crisp unsharp mask so fine runes stay razor sharp
    lum_sharp = lum_resized.filter(ImageFilter.UnsharpMask(radius=1.2, percent=145, threshold=2))

    pad_g = int(math.ceil(glow_radius * 3)) + 6
    pw, ph = nw + pad_g * 2, nh + pad_g * 2
    padded = Image.new("L", (pw, ph), 0)
    padded.paste(lum_sharp, (pad_g, pad_g))

    paste_x = cx - pw // 2
    paste_y = cy - ph // 2

    # 1. Soft dark drop-shadow for contrast
    if opacity >= 0.45:
        sh = padded.filter(ImageFilter.GaussianBlur(radius=max(1.5, glow_radius * 0.45)))
        sh_arr = np.zeros((ph, pw, 4), dtype=np.uint8)
        sh_arr[:, :, 0] = 6
        sh_arr[:, :, 1] = 2
        sh_arr[:, :, 2] = 4
        sh_arr[:, :, 3] = (np.asarray(sh, dtype=np.float32) * 0.75 * opacity).clip(0, 255).astype(
            np.uint8
        )
        dst_rgba.alpha_composite(Image.fromarray(sh_arr, mode="RGBA"), (paste_x + 2, paste_y + 3))

    # 2. Demonic crimson outer aura bloom
    if glow_strength > 0.0:
        gl = padded.filter(ImageFilter.GaussianBlur(radius=glow_radius))
        gl_arr = np.zeros((ph, pw, 4), dtype=np.uint8)
        gl_arr[:, :, 0] = int(glow_rgb[0])
        gl_arr[:, :, 1] = int(glow_rgb[1])
        gl_arr[:, :, 2] = int(glow_rgb[2])
        gl_arr[:, :, 3] = (
            np.asarray(gl, dtype=np.float32) * glow_strength * opacity
        ).clip(0, 255).astype(np.uint8)
        dst_rgba.alpha_composite(Image.fromarray(gl_arr, mode="RGBA"), (paste_x, paste_y))

    # 3. Crisp metallic-silver glyph with subtle top-to-bottom shading & crimson rim tint on mid-tones
    m = np.asarray(padded, dtype=np.float32) / 255.0
    yy = np.linspace(0.0, 1.0, ph, dtype=np.float32)[:, None]
    shade = 1.06 - 0.18 * yy
    fg = np.zeros((ph, pw, 4), dtype=np.uint8)
    # Core pixels -> bone silver; softer halo edges -> subtle crimson warmth
    core = np.clip((m - 0.25) / 0.75, 0.0, 1.0)
    for ch in range(3):
        c_val = glow_rgb[ch] * (1.0 - core) * 0.55 + tint_rgb[ch] * (0.45 + 0.55 * core)
        fg[:, :, ch] = np.clip(c_val * shade, 0, 255).astype(np.uint8)
    fg[:, :, 3] = np.clip(m * 255.0 * opacity * 1.15, 0, 255).astype(np.uint8)
    dst_rgba.alpha_composite(Image.fromarray(fg, mode="RGBA"), (paste_x, paste_y))


def draw_gothic_frame(
    img_rgba,
    margin: int,
    outer_thick: int,
    corner_len: int,
    silver_rgb: Tuple[int, int, int] = (174, 166, 162),
    crimson_rgb: Tuple[int, int, int] = (166, 26, 38),
) -> None:
    """Draw a refined dark-silver & crimson gothic double border with beveled corner accents."""
    from PIL import Image, ImageDraw

    w, h = img_rgba.size
    ov = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    d = ImageDraw.Draw(ov)

    m = margin
    t = max(1, outer_thick)
    # Dark outer gutter shadow
    d.rectangle([m - 1, m - 1, w - m, h - m], outline=(6, 4, 6, 210), width=1)
    # Outer brushed-gunmetal frame
    for k in range(t):
        d.rectangle([m + k, m + k, w - 1 - m - k, h - 1 - m - k], outline=(*silver_rgb, 215))

    # Inner dark channel + subtle crimson hairline
    im = m + t + max(2, t)
    d.rectangle([im - 1, im - 1, w - im, h - im], outline=(12, 6, 8, 190), width=1)
    d.rectangle([im, im, w - 1 - im, h - 1 - im], outline=(*crimson_rgb, 210), width=1)

    # Crisp silver L-brackets & diamond rivets at corners
    cl = corner_len
    hi = (232, 224, 216, 240)
    corners = [
        (m, m, 1, 1),
        (w - 1 - m, m, -1, 1),
        (m, h - 1 - m, 1, -1),
        (w - 1 - m, h - 1 - m, -1, -1),
    ]
    for cx, cy, sx, sy in corners:
        d.line([(cx, cy), (cx + sx * cl, cy)], fill=hi, width=max(1, t))
        d.line([(cx, cy), (cx, cy + sy * cl)], fill=hi, width=max(1, t))
        rx, ry = cx + sx * (t + 4), cy + sy * (t + 4)
        ds = max(2, t + 1)
        poly = [(rx, ry - ds), (rx + ds, ry), (rx, ry + ds), (rx - ds, ry)]
        d.polygon(poly, fill=(*crimson_rgb, 245), outline=hi)

    img_rgba.alpha_composite(ov)


def draw_crimson_divider(img_rgba, cx: int, cy: int, half_len: int, thick: int = 2) -> None:
    """Draw a tapering silver-crimson gothic rule with a centered diamond jewel."""
    from PIL import Image
    import numpy as np

    w, h = img_rgba.size
    ov = np.zeros((h, w, 4), dtype=np.uint8)
    for dx in range(-half_len, half_len + 1):
        px = cx + dx
        if px < 0 or px >= w:
            continue
        t = abs(dx) / max(1.0, float(half_len))
        a = int((1.0 - t * t) * 235)
        r = int(226 * (1.0 - t * 0.35) + 168 * (t * 0.35))
        g = int(214 * (1.0 - t * 0.85) + 26 * (t * 0.85))
        b = int(208 * (1.0 - t * 0.80) + 38 * (t * 0.80))
        for dy in range(thick):
            py = cy + dy
            if 0 <= py < h:
                ov[py, px] = (r, g, b, a)
    ds = thick + 2
    for dy in range(-ds, ds + 1):
        for dx in range(-ds, ds + 1):
            md = abs(dx) + abs(dy)
            if md <= ds:
                px, py = cx + dx, cy + dy
                if 0 <= px < w and 0 <= py < h:
                    if md <= ds - 2:
                        ov[py, px] = (210, 34, 48, 250)
                    else:
                        ov[py, px] = (238, 232, 224, 245)
    img_rgba.alpha_composite(Image.fromarray(ov, mode="RGBA"))


def prepare_title_art_4_3(title_bg_rgba):
    """Aspect-correct 512x448 TITLEBG.tga to natural 4:3 display ratio (598x448) & clean grade."""
    from PIL import Image, ImageEnhance, ImageFilter

    rgb = title_bg_rgba.convert("RGB")
    # Original PS2/PC 512x448 is displayed at 4:3 (640x480 -> 448 * 4/3 = 597.33 -> 598)
    corrected = rgb.resize((598, 448), Image.LANCZOS)
    return corrected


def grade_gothic_cathedral(img_rgb, vig_strength: float = 0.55, crimson_tint: float = 0.14):
    """Apply subtle gothic contrast, obsidian vignette, and deep crimson atmospheric warmth."""
    from PIL import Image, ImageEnhance, ImageFilter
    import numpy as np

    # Gentle crisp sharpening + slight contrast boost
    sharp = img_rgb.filter(ImageFilter.UnsharpMask(radius=1.3, percent=125, threshold=3))
    sharp = ImageEnhance.Contrast(sharp).enhance(1.10)
    sharp = ImageEnhance.Color(sharp).enhance(1.18)

    arr = np.asarray(sharp, dtype=np.float32)
    h, w, _ = arr.shape
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    nx = (xx / max(1.0, w - 1)) * 2.0 - 1.0
    ny = (yy / max(1.0, h - 1)) * 2.0 - 1.0

    # Smooth vignette keeping center bright and edges rich obsidian-crimson
    r2 = nx * nx * 0.72 + ny * ny * 0.58
    vig = np.clip(1.0 - vig_strength * np.power(np.clip(r2, 0.0, 1.4), 1.25), 0.18, 1.0)
    arr *= vig[:, :, None]

    # Subtle crimson tint in mid-dark shadows so it harmonizes with Chaos Legion's soul-fire palette
    lum = (0.299 * arr[:, :, 0] + 0.587 * arr[:, :, 1] + 0.114 * arr[:, :, 2]) / 255.0
    mid_mask = np.clip(1.0 - np.abs(lum - 0.35) * 2.2, 0.0, 1.0)
    arr[:, :, 0] = np.clip(arr[:, :, 0] + mid_mask * (26.0 * crimson_tint * 5.0), 0, 255)
    arr[:, :, 2] = np.clip(arr[:, :, 2] - mid_mask * (6.0 * crimson_tint * 5.0), 0, 255)

    return Image.fromarray(np.clip(arr + 0.5, 0, 255).astype(np.uint8), mode="RGB").convert("RGBA")


# ---------------------------------------------------------------------------
# The 4 PS Vita LiveArea artwork builders
# ---------------------------------------------------------------------------

def build_icon0(glyph_rgba):
    """128x128 PS Vita circular bubble icon featuring the iconic Chaos Legion Glyph."""
    from PIL import Image, ImageDraw
    import numpy as np

    w, h = 128, 128
    # Deep obsidian-to-blood-crimson circular medallion
    img = make_radial_gothic_bg(
        w, h, cx=64.0, cy=62.0, rx=52.0, ry=52.0, core_rgb=(142.0, 18.0, 28.0), edge_rgb=(6.0, 4.0, 8.0)
    )

    # Subtle radial crimson energy halo & gothic circular inner ring (r=57px, safe inside Vita bubble)
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    rr = np.hypot(xx - 63.5, yy - 63.5)
    ring_ov = np.zeros((h, w, 4), dtype=np.uint8)

    # Outer dark bezel darkening outside r=59 so bubble edge looks recessed & glossy
    outer_a = np.clip((rr - 57.5) / 4.0, 0.0, 1.0) * 155.0
    ring_ov[:, :, 0] = 6
    ring_ov[:, :, 1] = 3
    ring_ov[:, :, 2] = 6
    ring_ov[:, :, 3] = outer_a.astype(np.uint8)
    img.alpha_composite(Image.fromarray(ring_ov, mode="RGBA"))

    # Crisp double circular metallic hairline at r=56 and r=53 (sits cleanly inside Vita's circular mask)
    ring_hi = np.zeros((h, w, 4), dtype=np.uint8)
    d_outer = np.abs(rr - 56.0)
    a_outer = np.clip(1.0 - d_outer / 1.4, 0.0, 1.0)
    d_inner = np.abs(rr - 52.5)
    a_inner = np.clip(1.0 - d_inner / 1.1, 0.0, 1.0)

    # Top-left lit metallic bevel on circular ring
    lit = np.clip(0.68 - 0.25 * ((xx - 63.5) / 56.0) - 0.30 * ((yy - 63.5) / 56.0), 0.25, 1.0)
    ring_hi[:, :, 0] = np.clip(224 * lit * a_outer + 186 * a_inner, 0, 255).astype(np.uint8)
    ring_hi[:, :, 1] = np.clip(212 * lit * a_outer + 28 * a_inner, 0, 255).astype(np.uint8)
    ring_hi[:, :, 2] = np.clip(206 * lit * a_outer + 42 * a_inner, 0, 255).astype(np.uint8)
    ring_hi[:, :, 3] = np.clip((a_outer * 215.0 + a_inner * 165.0), 0, 255).astype(np.uint8)
    img.alpha_composite(Image.fromarray(ring_hi, mode="RGBA"))

    # Iconic Chaos Legion Glyph centered cleanly inside circular safe zone (96px max extent -> r<=48)
    composite_glyph(
        img,
        glyph_rgba,
        cx=64,
        cy=64,
        target_size=96,
        tint_rgb=(248.0, 242.0, 236.0),
        glow_rgb=(210.0, 22.0, 38.0),
        opacity=1.0,
        glow_strength=0.95,
        glow_radius=4.8,
    )

    return img.convert("RGB")


def build_pic0(title_bg_rgba, glyph_rgba):
    """960x544 PS Vita full-screen launch splash using aspect-corrected TITLEBG.tga."""
    from PIL import Image
    import numpy as np

    w, h = 960, 544
    src = prepare_title_art_4_3(title_bg_rgba)  # 598x448
    # Scale to width 960 -> height 719 (exact 4:3 proportion, zero aspect distortion)
    scaled_h = int(round(src.height * (w / src.width)))
    scaled = src.resize((w, scaled_h), Image.LANCZOS)

    # Frame y slice to center the CHAOS LEGION logo + epigraph & cleanly crop out old PC copyright
    # In 598x448, logo spans y~52..276, epigraph y~222..305, copyright y~376..400.
    # At height 719 (scale 1.605), crop y=34..578 -> maps source y=21..360 (clean & balanced!).
    crop_y0 = 34
    crop = scaled.crop((0, crop_y0, w, crop_y0 + h))

    img = grade_gothic_cathedral(crop, vig_strength=0.52, crimson_tint=0.14)

    # Subtle bottom dark gradient bar for clean visual grounding + PS VITA caption
    arr = np.zeros((h, w, 4), dtype=np.uint8)
    for py in range(h - 96, h):
        t = (py - (h - 96)) / 96.0
        arr[py, :, 0] = 6
        arr[py, :, 1] = 3
        arr[py, :, 2] = 6
        arr[py, :, 3] = int(t * t * 185)
    img.alpha_composite(Image.fromarray(arr, mode="RGBA"))

    # Subtle ornamental divider & tracked "PLAYSTATION VITA" edition signature near bottom
    draw_crimson_divider(img, cx=w // 2, cy=488, half_len=190, thick=2)
    font_sub = load_serif_font(17, bold=True)
    draw_tracked_text(
        img,
        "PLAYSTATION VITA",
        cx=w // 2,
        cy=512,
        font=font_sub,
        tracking=6,
        top_rgb=(234, 224, 214),
        bot_rgb=(172, 146, 134),
        shadow_offset=2,
        shadow_blur=2.0,
        glow_rgb=(168, 22, 34),
    )

    draw_gothic_frame(img, margin=8, outer_thick=2, corner_len=24)
    return img.convert("RGB")


def build_bg(title_bg_rgba, glyph_rgba):
    """840x500 PS Vita LiveArea background framed for the lower-center Start Gate."""
    from PIL import Image
    import numpy as np

    w, h = 840, 500
    src = prepare_title_art_4_3(title_bg_rgba)  # 598x448

    # Scale slightly above 840px wide (868x650, exact 4:3 proportions) so:
    # 1. The entire CHAOS LEGION logo sits proudly in the upper half above the Start Gate.
    # 2. The original 2003 copyright line (y~546 in 650px) sits cleanly below the 500px crop!
    scaled_w = 868
    scaled_h = int(round(src.height * (scaled_w / src.width)))  # 650
    scaled = src.resize((scaled_w, scaled_h), Image.LANCZOS)

    crop_x0 = (scaled_w - w) // 2
    crop_y0 = 36  # y=36..536 (logo spans y~28..272; copyright at y~546 is fully excluded)
    crop = scaled.crop((crop_x0, crop_y0, crop_x0 + w, crop_y0 + h))

    img = grade_gothic_cathedral(crop, vig_strength=0.56, crimson_tint=0.16)

    # Darken the lower-center area (where the LiveArea Start Gate rests) cleanly with
    # a smooth gothic obsidian-crimson wash so the gate pops with strong figure-ground separation.
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    bot_t = np.clip((yy - 255.0) / 185.0, 0.0, 1.0)
    bot_a = (bot_t * bot_t * 185.0).clip(0, 215)
    # Extra subtle dark halo right under the gate footprint (cx=420, cy=360)
    gx = (xx - 420.0) / 210.0
    gy = (yy - 360.0) / 115.0
    gate_pad = np.exp(-(gx * gx + gy * gy) * 1.4) * 95.0

    wash = np.zeros((h, w, 4), dtype=np.uint8)
    wash[:, :, 0] = 8
    wash[:, :, 1] = 4
    wash[:, :, 2] = 8
    wash[:, :, 3] = np.clip(bot_a + gate_pad, 0, 225).astype(np.uint8)
    img.alpha_composite(Image.fromarray(wash, mode="RGBA"))

    # Subtle crimson soul-glow behind the gate area
    aura = np.zeros((h, w, 4), dtype=np.uint8)
    aura_i = np.exp(-((xx - 420.0) / 230.0) ** 2 - ((yy - 365.0) / 110.0) ** 2)
    aura[:, :, 0] = 165
    aura[:, :, 1] = 18
    aura[:, :, 2] = 30
    aura[:, :, 3] = np.clip(aura_i * 64.0, 0, 255).astype(np.uint8)
    img.alpha_composite(Image.fromarray(aura, mode="RGBA"))

    # Subtle gothic frame along LiveArea perimeter
    draw_gothic_frame(img, margin=7, outer_thick=2, corner_len=20)
    return img.convert("RGB")


def build_startup(title_bg_rgba, glyph_rgba):
    """280x158 PS Vita LiveArea Start Gate graphic with Glyph + crisp Chaos Legion title."""
    from PIL import Image
    import numpy as np

    w, h = 280, 158
    img = make_radial_gothic_bg(
        w, h, cx=140.0, cy=54.0, rx=122.0, ry=72.0, core_rgb=(156.0, 20.0, 32.0), edge_rgb=(8.0, 5.0, 10.0)
    )

    # Subtle gothic arcane concentric rings in background (clean, zero competing text)
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    rr = np.hypot(xx - 140.0, yy - 54.0)
    arc = np.zeros((h, w, 4), dtype=np.uint8)
    r_ring1 = np.clip(1.0 - np.abs(rr - 48.0) / 1.3, 0.0, 1.0)
    r_ring2 = np.clip(1.0 - np.abs(rr - 66.0) / 1.2, 0.0, 1.0) * 0.55
    r_mask = np.clip(r_ring1 + r_ring2, 0.0, 1.0)
    arc[:, :, 0] = 192
    arc[:, :, 1] = 38
    arc[:, :, 2] = 52
    arc[:, :, 3] = (r_mask * 72.0).astype(np.uint8)
    img.alpha_composite(Image.fromarray(arc, mode="RGBA"))

    # Radiant Chaos Legion Glyph positioned cleanly above the title divider
    composite_glyph(
        img,
        glyph_rgba,
        cx=140,
        cy=52,
        target_size=88,
        tint_rgb=(248.0, 242.0, 236.0),
        glow_rgb=(212.0, 24.0, 40.0),
        opacity=0.96,
        glow_strength=0.95,
        glow_radius=4.5,
    )

    # Sleek translucent obsidian ribbon across lower half for razor-sharp title legibility
    band = np.zeros((h, w, 4), dtype=np.uint8)
    y_top, y_bot = 82, 148
    for py in range(y_top, y_bot):
        edge = min(py - y_top, y_bot - 1 - py) / 6.0
        a = int(min(1.0, max(0.0, edge)) * 200)
        band[py, 10 : w - 10] = (8, 4, 8, a)
    img.alpha_composite(Image.fromarray(band, mode="RGBA"))

    draw_crimson_divider(img, cx=140, cy=86, half_len=114, thick=1)

    font_title = load_serif_font(23, bold=True)
    draw_tracked_text(
        img,
        "CHAOS LEGION",
        cx=140,
        cy=106,
        font=font_title,
        tracking=2,
        top_rgb=(248, 242, 234),
        bot_rgb=(192, 156, 142),
        shadow_offset=2,
        shadow_blur=1.8,
        glow_rgb=(182, 20, 34),
    )

    draw_crimson_divider(img, cx=140, cy=124, half_len=86, thick=1)

    font_vita = load_serif_font(12, bold=True)
    draw_tracked_text(
        img,
        "PS VITA",
        cx=140,
        cy=137,
        font=font_vita,
        tracking=5,
        top_rgb=(228, 212, 202),
        bot_rgb=(160, 124, 118),
        shadow_offset=1,
        shadow_blur=1.2,
    )

    draw_gothic_frame(img, margin=3, outer_thick=2, corner_len=13)
    return img.convert("RGB")


def quantize_and_save_pil(img_rgb, out_path: str, max_colors: int = 256) -> int:
    """Quantize PIL RGB Image to <=256 colors (MEDIAN_CUT + Floyd-Steinberg) & write canonical indexed PNG."""
    from PIL import Image

    if img_rgb.mode != "RGB":
        img_rgb = img_rgb.convert("RGB")

    # Pillow MAXCOVERAGE or MEDIANCUT produces super clean 256-color palettes with smooth dithering
    pal_img = img_rgb.quantize(
        colors=max_colors,
        method=Image.Quantize.MEDIANCUT,
        dither=Image.Dither.FLOYDSTEINBERG,
    )
    raw_pal = pal_img.getpalette() or []
    # Determine highest actually used palette index so PLTE stays compact and exact
    idx_bytes = pal_img.tobytes()
    max_idx = max(idx_bytes) if idx_bytes else 0
    num_colors = min(max_colors, max_idx + 1)
    palette_rgb = [
        (raw_pal[i * 3], raw_pal[i * 3 + 1], raw_pal[i * 3 + 2]) for i in range(num_colors)
    ]

    w, h = pal_img.size
    return write_canonical_indexed_png(out_path, w, h, palette_rgb, idx_bytes)


def build_preview_sheet(out_dir: str, preview_path: str) -> None:
    """Build a crisp side-by-side presentation sheet of all 4 generated LiveArea assets."""
    from PIL import Image, ImageDraw

    icon0 = Image.open(os.path.join(out_dir, "icon0.png")).convert("RGB")
    startup = Image.open(os.path.join(out_dir, "livearea", "contents", "startup.png")).convert("RGB")
    bg = Image.open(os.path.join(out_dir, "livearea", "contents", "bg.png")).convert("RGB")
    pic0 = Image.open(os.path.join(out_dir, "pic0.png")).convert("RGB")

    # Also build a simulated Vita LiveArea screen (bg + startup gate positioned at lower-center)
    sim_live = bg.copy()
    gate_x = (bg.width - startup.width) // 2
    gate_y = 296
    sim_live.paste(startup, (gate_x, gate_y))

    # Layout: top row = pic0 (640x363) | sim_live (608x362)
    # bottom row = icon0 (128x128) + circular-masked icon0 (128x128) + startup (280x158) + raw bg (448x267)
    sheet = Image.new("RGB", (1320, 740), (18, 16, 22))
    d = ImageDraw.Draw(sheet)
    font = load_serif_font(15, bold=True)

    # Row 1
    pic_s = pic0.resize((620, 351), Image.LANCZOS)
    live_s = sim_live.resize((600, 357), Image.LANCZOS)
    sheet.paste(pic_s, (24, 34))
    d.text((24, 12), "pic0.png (960x544, 8-bit indexed)", fill=(224, 216, 210), font=font)
    sheet.paste(live_s, (680, 34))
    d.text(
        (680, 12),
        "Simulated LiveArea (bg.png 840x500 + startup.png 280x158)",
        fill=(224, 216, 210),
        font=font,
    )

    # Row 2
    y2 = 430
    sheet.paste(icon0, (24, y2))
    d.text((24, y2 - 22), "icon0.png (128x128)", fill=(224, 216, 210), font=font)

    # Circular bubble preview of icon0
    circ_mask = Image.new("L", (128, 128), 0)
    ImageDraw.Draw(circ_mask).ellipse([2, 2, 125, 125], fill=255)
    circ_bg = Image.new("RGB", (128, 128), (18, 16, 22))
    circ_bg.paste(icon0, (0, 0), mask=circ_mask)
    sheet.paste(circ_bg, (186, y2))
    d.text((186, y2 - 22), "Vita Bubble Mask", fill=(224, 216, 210), font=font)

    sheet.paste(startup, (356, y2))
    d.text((356, y2 - 22), "startup.png (280x158)", fill=(224, 216, 210), font=font)

    bg_s = bg.resize((460, 274), Image.LANCZOS)
    sheet.paste(bg_s, (680, y2))
    d.text((680, y2 - 22), "bg.png raw (840x500)", fill=(224, 216, 210), font=font)

    os.makedirs(os.path.dirname(os.path.abspath(preview_path)), exist_ok=True)
    sheet.save(preview_path)


def main() -> int:
    script_dir = os.path.dirname(os.path.abspath(__file__))
    default_out = os.path.abspath(
        os.path.join(script_dir, "..", "decomp", "platform", "vita", "sce_sys")
    )

    ap = argparse.ArgumentParser(
        description=(
            "Generate or verify 8-bit indexed colormap PS Vita LiveArea assets "
            "for Chaos Legion Vita (CHLG00002)."
        )
    )
    ap.add_argument(
        "--out-dir",
        default=default_out,
        help="Output sce_sys directory (default: <repo>/decomp/platform/vita/sce_sys)",
    )
    ap.add_argument(
        "--game-dir",
        default=None,
        help="Path to Chaos_Legion_(ran setup) directory (read-only artwork source)",
    )
    ap.add_argument(
        "--verify-only",
        action="store_true",
        help=(
            "Validate existing LiveArea PNGs (strict 8-bit colormap + PLTE <= 256) "
            "and template.xml without modifying any files (stdlib only)."
        ),
    )
    ap.add_argument(
        "--preview-out",
        default=None,
        help="Optional path to save a composite PNG preview sheet for visual inspection.",
    )
    args = ap.parse_args()
    out_dir = os.path.abspath(args.out_dir)

    targets = [
        (os.path.join(out_dir, "icon0.png"), (128, 128)),
        (os.path.join(out_dir, "pic0.png"), (960, 544)),
        (os.path.join(out_dir, "livearea", "contents", "bg.png"), (840, 500)),
        (os.path.join(out_dir, "livearea", "contents", "startup.png"), (280, 158)),
    ]
    xml_path = os.path.join(out_dir, "livearea", "contents", "template.xml")

    if args.verify_only:
        errors: List[str] = []
        for path, (exp_w, exp_h) in targets:
            try:
                w, h, bpp, ctype, ncolors = verify_png_ihdr(path, exp_w, exp_h)
                print(
                    f"[make_livearea] VERIFY OK {path} "
                    f"({w}x{h}, bit_depth={bpp}, color_type={ctype} colormap, "
                    f"PLTE={ncolors}, {os.path.getsize(path)} B)"
                )
            except ValueError as exc:
                errors.append(str(exc))
                print(f"[make_livearea] VERIFY FAIL {exc}", file=sys.stderr)
        try:
            xml_size = verify_template_xml(xml_path)
            print(f"[make_livearea] VERIFY OK {xml_path} ({xml_size} B)")
        except ValueError as exc:
            errors.append(str(exc))
            print(f"[make_livearea] VERIFY FAIL {exc}", file=sys.stderr)
        return 1 if errors else 0

    game_dir = find_game_dir(args.game_dir)
    if game_dir is None:
        print(
            "[make_livearea] ERROR: Could not locate Chaos_Legion_(ran setup) artwork directory. "
            "Pass --game-dir <path>.",
            file=sys.stderr,
        )
        return 1

    title_bg = load_cl_tga(os.path.join(game_dir, "TIM", "TITLE", "TITLEBG.tga"))
    glyph = load_cl_tga(os.path.join(game_dir, "TIM", "LEG_BACK.tga"))

    builders = [
        (os.path.join(out_dir, "icon0.png"), (128, 128), lambda: build_icon0(glyph)),
        (os.path.join(out_dir, "pic0.png"), (960, 544), lambda: build_pic0(title_bg, glyph)),
        (
            os.path.join(out_dir, "livearea", "contents", "bg.png"),
            (840, 500),
            lambda: build_bg(title_bg, glyph),
        ),
        (
            os.path.join(out_dir, "livearea", "contents", "startup.png"),
            (280, 158),
            lambda: build_startup(title_bg, glyph),
        ),
    ]

    for path, (exp_w, exp_h), fn in builders:
        img_rgb = fn()
        quantize_and_save_pil(img_rgb, path, max_colors=256)
        w, h, bpp, ctype, ncolors = verify_png_ihdr(path, exp_w, exp_h)
        print(
            f"[make_livearea] OK {path} "
            f"({w}x{h}, bit_depth={bpp}, color_type={ctype} colormap, "
            f"PLTE={ncolors}, {os.path.getsize(path)} B)"
        )

    os.makedirs(os.path.dirname(xml_path), exist_ok=True)
    with open(xml_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(TEMPLATE_XML)
    xml_size = verify_template_xml(xml_path)
    print(f"[make_livearea] OK {xml_path} ({xml_size} B)")

    if args.preview_out:
        build_preview_sheet(out_dir, args.preview_out)
        print(f"[make_livearea] PREVIEW {args.preview_out}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
