"""Recognize the published EFS and Workshop material interfaces as data."""
from dataclasses import dataclass
import re
import struct

from ias_read import material, num, read, resource_hash

MAIN = '8172b593'  # Workshop compiler binding for _MainTex.
EFS_NORMAL, EFS_MASK = 'e04e7768', 'c03c2f69'
EFS_GAIN_CONTROL = 'hd2cl_morph_weight7'
EFS_GAIN_SLOT = f'{resource_hash(EFS_GAIN_CONTROL) >> 32:08x}'
# The compiler's material table keys, paired with the corresponding reflected
# texture names. A populated legacy slot is not sufficient to enable a map.
EFS_MAPS = {
    'FaceSDF': ('1da7a3d5', 'EFFaceSDF'),
    'FaceMask': ('53742d85', 'EFSDFMaskTexture'),
}
WORKSHOP_NORMAL = 'ebc38ce5'
WORKSHOP_SLOTS = {WORKSHOP_NORMAL, '0685a061', 'f403bb88', '53747939'}
WORKSHOP_OPAQUE = 'lhd2_073_dof04_opaque_world'
WORKSHOP_GLASS = {'lhd2_073_dof04_main_world', 'lhd2_073_dof04_back_world'}
WORKSHOP_EDGES = {'lhd2_073_outline_world', 'lhd2_073_dof04_outline_world'}
EFS_DRAW = 'ef_ty_r4_draw_'
EFS_DRAWS = {*(range(1,13)), 103, 104, 106, 107, 109, 110, 111, 112, 212, 215,
             312, 413, 414}
EFS_EDGES = {103, 104, 106, 107, 109, 110, 111}
PASS_NAMES = ('ef_d_body', 'ef_d_edge', 'ef_d_alpha', WORKSHOP_OPAQUE,
              *WORKSHOP_EDGES, *WORKSHOP_GLASS, *(f'{EFS_DRAW}{i}' for i in EFS_DRAWS))
PASS_IDS = {resource_hash(name) >> 32: name for name in PASS_NAMES}
_PACKED_BIAS = struct.pack('<4I', *(0xe0000000,)*4)
_PACKED_SCALE = re.compile(
    re.escape(struct.pack('<4fI',-512.,-512.,-512.,0.,0x0a000038)) +
    rb'.{20}(.{4})\1\1\x00\x00\x00\x00', re.S)


@dataclass(frozen=True)
class RenderMaterial:
    family: str
    effect: str
    normal_slot: str | None = None
    mask_slot: str | None = None
    mask_kind: str | None = None
    efs_maps: tuple[str, ...] = ()
    efs_gain: bool = False


def identify(record):
    """Match the compiler header, pass signatures and named texture bindings.

    The match describes a supported input layout. It does not authenticate
    arbitrary GPU programs. Only material parameters and textures are used.
    """
    d = record.data
    if len(d) < 136 or not 48 <= record.length <= 64 * 1024**2:
        return None
    if read(d,16,'QQ') != (record.length,0):
        return None
    count = num(d,64)
    if not 0 < count <= 128 or 136+12*count > len(d):
        return None
    slots = {f'{value:08x}' for value in read(d,136,f'{count}I')}
    if MAIN not in slots:
        return None
    with record.gpu.open('rb') as handle:
        handle.seek(record.offset)
        header = handle.read(48)
        if len(header) != 48:
            return None
        version, _, size, table_end, table_count, code = read(header,0,'6I')
        if (version != 179 or table_count != 1 or table_end % 4 or
                not 48 <= table_end <= code <= size <= record.length or table_end > 2 * 1024**2):
            return None
        internals = handle.read(table_end-48)
        if len(internals) != table_end-48:
            return None
        passes = {PASS_IDS[v] for (v,) in struct.iter_unpack('<I', internals) if v in PASS_IDS}
        if not passes:
            return None
        handle.seek(record.offset+code)
        reflection = handle.read(size-code)
    if (len(reflection) != size-code or b'DXBC' not in reflection or
            b'__lhd2_E59_prepare__MainTex\0' not in reflection):
        return None
    try:
        params = material(d)['params']
    except (ValueError, struct.error):
        return None

    efs = {int(name[len(EFS_DRAW):]) for name in passes if name.startswith(EFS_DRAW)}
    if efs and passes.intersection({'ef_d_body','ef_d_edge','ef_d_alpha'}):
        if efs <= EFS_EDGES | {112} and 'ef_d_edge' in passes and 'ef_d_body' not in passes:
            return RenderMaterial('EFS 1.1','outline')
        if efs <= {413,414}:
            return RenderMaterial('EFS 1.1','overlay')
        maps = tuple(role for role,(key,name) in EFS_MAPS.items() if key in slots and
                     f'__lhd2_E59_prepare__{name}\0'.encode() in reflection)
        effect = 'glass' if 'ef_d_alpha' in passes else 'masked' if efs & {10,12,112} else 'cloth'
        normal = EFS_NORMAL if b'__lhd2_E59_prepare__EFNormalTexture\0' in reflection else None
        use_mask = EFS_MASK in slots and b'__lhd2_E59_prepare__EFMaskTexture\0' in reflection
        mask_kind = ('hair' if efs & {10,12,112} else 'cloth') if use_mask else None
        return RenderMaterial('EFS 1.1',effect,normal,EFS_MASK if use_mask else None,mask_kind,
                              maps if 'FaceSDF' in maps else (),
                              efs_gain=params.get(EFS_GAIN_SLOT) == (0.,) and b'c_ias_gain\0' in reflection)
    glass = WORKSHOP_GLASS <= passes
    if WORKSHOP_SLOTS <= slots and (glass or WORKSHOP_OPAQUE in passes or passes & WORKSHOP_EDGES):
        if not glass and WORKSHOP_OPAQUE not in passes:
            return RenderMaterial('Workshop Shared v7','outline')
        normal = WORKSHOP_NORMAL if b'__lhd2_E59_prepare__BumpMap\0' in reflection else None
        return RenderMaterial('Workshop Shared v7','glass' if glass else 'cloth',normal)
    return None


def packed_morph_scale(record):
    """Read the quantization step from a recognized four-influence VS layout."""
    raw = record.payload()
    scales = set()
    for match in re.finditer(b'DXBC',raw):
        start = match.start()
        if start+32>len(raw):
            continue
        version,length,count = read(raw,start+20,'3I')
        if version!=1 or not 1<=count<=32 or not 32+4*count<=length<=len(raw)-start:
            continue
        for offset in read(raw,start+32,f'{count}I'):
            if not 32+4*count<=offset<=length-16:
                continue
            at = start+offset
            tag,size,target,words = read(raw,at,'4s3I')
            if (tag not in (b'SHEX',b'SHDR') or target!=0x10050 or
                    size!=4*words or not 8<=size<=length-offset-8):
                continue
            code = raw[at+16:at+8+size]
            if code.count(_PACKED_BIAS)!=2:
                continue
            steps = list(_PACKED_SCALE.finditer(code))
            if len(steps)==4 and all(hit.start()%4==0 for hit in steps):
                scales.update(read(hit[1],0,'f')[0] for hit in steps)
    if len(scales)==1:
        step, = scales
        if 0<step<1/512:
            return step
    return None
