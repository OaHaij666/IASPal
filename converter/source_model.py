"""Per-input IAS resource index shared by planning, diagnostics and export."""
from dataclasses import dataclass

from ias_read import check, lod_meshes, read, skeleton, uid
import ias_materials


@dataclass(frozen=True)
class Unit:
    meshes: list
    nodes: list
    materials: tuple
    raw_nodes: list | None = None


class SourceModel:
    """Cache immutable interpretation of one archive plus its material rules.

    Variant choices, selected physics and pose state belong to the conversion,
    so changing a menu choice never mutates this index.
    """

    def __init__(self, resources, rules, *, stock=None, errors=None):
        self.resources = resources
        self.rules = rules
        self.units = {}
        self.channels = {}
        self.placeholders = {}
        self.outline_draws = {}
        self.overlay_draws = {}
        self.auxiliary_roots = {mid:entry.render.effect for (kind,mid),entry in resources.items()
                                if kind=='material' and entry.render and
                                entry.render.effect in ('outline','overlay')}
        self.omitted = set()
        self.recipes = {}
        self.decisions = {}
        self.stock = stock
        self.errors = errors or {}

    def unit(self, fid):
        if fid not in self.units:
            entry = self.resources.get(('unit', fid))
            check(entry is not None, f'缺少模型 {fid}，请补全原包或用 unit_map 重绑')
            if fid in self.errors:
                raise ValueError(self.errors[fid])
            meshes = [] if fid in self.omitted else lod_meshes(entry.data)
            check(not meshes or entry.length > 0, f'{fid} 缺少网格数据')
            if self.auxiliary_roots:
                passes = {mid:self.auxiliary_pass(mid) for mid in {row[0] for _,draws in meshes for row in draws}}
                outlines = sorted(mid for mid,kind in passes.items() if kind=='outline')
                overlays = sorted(mid for mid,kind in passes.items() if kind=='overlay')
                if outlines or overlays:
                    meshes = [(p,[row for row in draws if not passes[row[0]]]) for p,draws in meshes]
                    meshes = [(p,draws) for p,draws in meshes if draws]
                if outlines:
                    self.outline_draws[fid] = outlines
                if overlays:
                    self.overlay_draws[fid] = overlays
            raw = None
            if meshes and self.stock is not None:
                binding = self.stock[fid]
                nodes, raw = binding['nodes'], binding['raw']
            else:
                nodes = skeleton(self.resources, entry.data) if meshes else []
            if any(row[4]==3 and row[2]==3 for _,draws in meshes for row in draws):
                from mesh import stream
                import numpy as np
                keep, skipped = [], []
                payload=entry.payload()
                for p,draws in meshes:
                    visible=[]
                    for row in draws:
                        if row[4]==3 and row[2]==3:
                            xyz,=stream(entry,p,[row],raw or nodes,payload=payload,positions_only=True)
                            check(np.isfinite(xyz).all(),'invalid placeholder geometry')
                            if np.linalg.norm(np.ptp(xyz,axis=0))<.001:
                                skipped.append(row[0])
                                continue
                        visible.append(row)
                    if visible:
                        keep.append((p,visible))
                if skipped:
                    self.placeholders[fid]=skipped
                    meshes=keep
            materials = tuple(sorted({row[0] for _, draws in meshes for row in draws}))
            self.units[fid] = Unit(meshes, nodes, materials, raw)
        return self.units[fid]

    def recipe(self, mid):
        if mid not in self.recipes:
            self.recipes[mid] = ias_materials.resolve(
                self.resources, mid, self.rules, self.decisions)
        return self.recipes[mid]

    def auxiliary_pass(self,mid):
        seen = set()
        while mid not in seen:
            if mid in self.auxiliary_roots:
                return self.auxiliary_roots[mid]
            seen.add(mid)
            entry = self.resources.get(('material',mid))
            if entry is None or len(entry.data)<32:
                break
            mid = uid(read(entry.data,24,'Q')[0])
        return None
