"""Soft-edged shapes for the CPU renderer: its triangles have hard edges, so each shape gets a pixel that fades out."""
import math

import numpy as np
import raylib_nb as rl

RING = np.column_stack((np.cos(np.linspace(0, 2 * math.pi, 33)), np.sin(np.linspace(0, 2 * math.pi, 33))))


def pack(rgb, alpha=1.0) -> np.ndarray:
  """Colors as the renderer takes them. rgb is (..., 3), alpha 0 to 1 and as many as there are colors, or one"""
  rgb = np.asarray(rgb, dtype=np.uint32)
  a = np.rint(np.clip(alpha, 0.0, 1.0) * np.float64(255)).astype(np.uint32)
  return (rgb[..., 0] | rgb[..., 1] << 8 | rgb[..., 2] << 16 | a << 24).astype(np.uint32)


def triangles(points: np.ndarray, colors: np.ndarray, mode: int = rl.cpu.TRIANGLE_LIST) -> None:
  if len(points) >= 3:
    rl.cpu.target_raylib()
    rl.cpu.triangles(np.ascontiguousarray(points, dtype=np.float32), np.ascontiguousarray(colors, dtype=np.uint32), mode)


def quads(a, b, c, d, colors_ab, colors_cd) -> None:
  """Many quads at once, a-b on one side and d-c on the other. All (n, 2)"""
  points = np.empty((len(a), 6, 2), dtype=np.float32)
  colors = np.empty((len(a), 6), dtype=np.uint32)
  for i, (corner, color) in enumerate(((a, colors_ab), (b, colors_ab), (c, colors_cd), (a, colors_ab), (c, colors_cd), (d, colors_cd))):
    points[:, i], colors[:, i] = corner, color
  triangles(points.reshape(-1, 2), colors.reshape(-1))


def _strokes(p: np.ndarray, q: np.ndarray, side_p: np.ndarray, side_q: np.ndarray, width: float, rgb: np.ndarray, alpha: float) -> None:
  """A stroke from each p to each q, the sides being unit vectors across it at either end"""
  full, clear = pack(rgb, alpha), pack(rgb, 0.0)
  inner, outer = max(width / 2 - 0.5, 0.0), width / 2 + 0.5
  rails = ((-outer, -inner, clear, full), (-inner, inner, full, full), (inner, outer, full, clear))
  quads(np.concatenate([p + side_p * near for near, *_ in rails]), np.concatenate([q + side_q * near for near, *_ in rails]),
        np.concatenate([q + side_q * far for _, far, *_ in rails]), np.concatenate([p + side_p * far for _, far, *_ in rails]),
        np.concatenate([c for *_, c, _ in rails]), np.concatenate([c for *_, c in rails]))


def _unit(v: np.ndarray) -> np.ndarray:
  return v / np.maximum(np.hypot(v[:, 0], v[:, 1]), 1e-6)[:, None]


def segments(p: np.ndarray, q: np.ndarray, width: float, rgb) -> None:
  """Separate straight lines from each p to each q, in one color"""
  side = _unit(np.column_stack((p[:, 1] - q[:, 1], q[:, 0] - p[:, 0])))
  _strokes(p, q, side, side, width, np.tile(rgb, (len(p), 1)), 1.0)


def line(points: np.ndarray, width: float, rgb: np.ndarray, alpha: float = 1.0) -> None:
  """A line through the points, with a color for each part of it (one less than there are points)"""
  if len(points) < 2:
    return
  part = np.diff(points, axis=0)
  normal = _unit(np.column_stack((-part[:, 1], part[:, 0])))
  side = np.concatenate((normal[:1], normal[:-1] + normal[1:], normal[-1:]))
  back = np.hypot(side[:, 0], side[:, 1]) < 0.4  # turning back on itself
  side[back] = np.concatenate((normal, normal[-1:]))[back]
  side = _unit(side)
  _strokes(points[:-1], points[1:], side[:-1], side[1:], width, rgb, alpha)


def disc(x: float, y: float, r: float, rgb, alpha: float = 1.0) -> None:
  center = np.array([x, y])
  full, clear = pack(rgb, alpha), pack(rgb, 0.0)
  inner, outer = center + RING * max(r - 0.5, 0.0), center + RING * (r + 0.5)
  triangles(np.concatenate((center[None], inner)), np.full(len(inner) + 1, full), rl.cpu.TRIANGLE_FAN)
  n = len(inner) - 1
  quads(inner[:-1], inner[1:], outer[1:], outer[:-1], np.full(n, full), np.full(n, clear))


def polygon(points: np.ndarray, rgb) -> None:
  """A convex polygon"""
  triangles(points, np.full(len(points), pack(rgb)), rl.cpu.TRIANGLE_FAN)
  closed = np.concatenate((points, points[:1]))
  line(closed, 1.0, np.tile(rgb, (len(points), 1)))
