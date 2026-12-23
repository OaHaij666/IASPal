"""Conservative offline alpha-clip triangle filtering."""
import numpy as np


def _pooled(mask, limit=2048):
    """Return uint8 max-pooled mask, pooling factor, and original dimensions."""
    h, w = mask.shape
    factor = max(1, int(np.ceil(max(h, w) / limit)))
    if factor == 1:
        return mask, factor, h, w
    ph = int(np.ceil(h / factor)) * factor
    pw = int(np.ceil(w / factor)) * factor
    padded = np.pad(mask, ((0, ph - h), (0, pw - w)), mode='constant', constant_values=0)
    pooled = padded.reshape(ph // factor, factor, pw // factor, factor).max(axis=(1, 3))
    return pooled, factor, h, w


def visible_faces(pixels, uv, faces, threshold):
    """Return triangles whose conservative UV box reaches visible mask pixels.

    A triangle is removed only when every texel in its expanded UV bounding box
    is below threshold. UVs on the texture boundary are always retained. An
    all-hidden mask also retains every face so callers can issue a warning.
    """
    if type(threshold) not in (float, int) or not np.isfinite(threshold) or not 0 < threshold <= 1:
        raise ValueError('threshold must be a finite number in (0, 1]')
    mask = np.asarray(pixels)
    points = np.asarray(uv)
    triangles = np.asarray(faces)
    if mask.ndim != 2 or mask.dtype != np.uint8 or not mask.size:
        raise ValueError('pixels must be a non-empty uint8 2D mask')
    if points.ndim != 2 or points.shape[1] != 2 or not np.isfinite(points).all():
        raise ValueError('uv must be a finite N×2 array')
    if triangles.ndim != 2 or triangles.shape[1] != 3 or not np.issubdtype(triangles.dtype, np.integer):
        raise ValueError('faces must be an M×3 integer array')
    if triangles.size and (triangles.min() < 0 or triangles.max() >= len(points)):
        raise ValueError('face index outside uv array')
    if not triangles.size:
        return triangles.copy()

    cutoff = int(np.ceil(float(threshold) * 255.0))
    small, factor, original_h, original_w = _pooled(mask, 2048)
    # uint8 comparison avoids making an 8192² float array. If no source texel
    # is visible, keep the original geometry and let the caller warn.
    visible_pixels = small >= cutoff
    if not np.any(visible_pixels):
        return triangles.copy()
    h, w = small.shape
    tri_uv = points[triangles]
    lo, hi = tri_uv.min(axis=1), tri_uv.max(axis=1)
    boundary = (lo <= 0).any(axis=1) | (hi >= 1).any(axis=1)
    visible = boundary.copy()
    interior = ~boundary
    if np.any(interior):
        # Map normalized UV to pooled blocks through original dimensions. This
        # remains correct when the source dimensions are not divisible by factor.
        x0 = np.floor(lo[interior, 0] * original_w / factor).astype(np.int64) - 1
        y0 = np.floor(lo[interior, 1] * original_h / factor).astype(np.int64) - 1
        x1 = np.ceil(hi[interior, 0] * original_w / factor).astype(np.int64) + 1
        y1 = np.ceil(hi[interior, 1] * original_h / factor).astype(np.int64) + 1
        x0 = np.clip(x0, 0, w)
        y0 = np.clip(y0, 0, h)
        x1 = np.clip(x1, 0, w)
        y1 = np.clip(y1, 0, h)
        integral = np.pad(np.cumsum(np.cumsum(visible_pixels, axis=0, dtype=np.uint32),
                                    axis=1, dtype=np.uint32), ((1, 0), (1, 0)))
        sums = (integral[y1, x1].astype(np.uint64) - integral[y0, x1].astype(np.uint64)
                - integral[y1, x0].astype(np.uint64) + integral[y0, x0].astype(np.uint64))
        visible[interior] = sums != 0
    # Never produce an empty mesh from this heuristic.
    return triangles.copy() if not np.any(visible) else triangles[visible]
