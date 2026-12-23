"""Enforce the stock-only boundary on raw Patch records, before layer merging."""
import struct


class CustomShaderError(ValueError):
    def __init__(self, source, patch, kind, key, evidence):
        self.resource = dict(source=source, patch=patch, kind=kind, id=key, evidence=evidence)
        super().__init__(f'检测到自定义 Shader 或替换资源，已拒绝{source}。'
                         f'{patch} / {kind} {key}（{evidence}）。请使用作者提供的原版材质版本。')


# AQ's modern Ultra schema is also identifiable on an instance distributed
# without the external program. Legacy Ultra has an extra slot plus PBR fields.
_ULTRA = {0xe67ac0c7, 0xfe1b13e1, 0x6daf643a, 0xd9a8ed0b, 0x89bbcec2, 0x2738ffea}
_LEGACY = {0xe67ac0c7, 0x4c567810, 0x90b84a53, 0x1625c821}
_SCALES = {0xab4096ab, 0x20d102d1, 0x758d22ba}


def require_stock(patch, kind, key, record, *, source='人物包'):
    if kind in ('shader_library', 'shader_library_group'):
        raise CustomShaderError(source, patch, kind, key, '包内着色器库或库组')
    if kind != 'material':
        return
    data = record.data
    if len(data) < 136:
        return  # Let the material parser explain a malformed instance if referenced.
    if record.length and struct.unpack_from('<Q', data, 24)[0] == 0:
        raise CustomShaderError(source, patch, kind, key, '无父材质且携带 GPU 程序')
    count = struct.unpack_from('<I', data, 64)[0]
    start = 136 + 12*count
    if count < 4 or start > len(data):
        return
    slots = {v for v, in struct.iter_unpack('<I', memoryview(data)[136:136+4*count])}
    if _ULTRA <= slots:
        raise CustomShaderError(source, patch, kind, key, 'AQ Ultra 纹理布局')
    if _LEGACY <= slots:
        size = struct.unpack_from('<I', data, 104)[0] * 20
        if start+size <= len(data):
            params = {v for v, in struct.iter_unpack('<8xI8x', memoryview(data)[start:start+size])}
            if _SCALES <= params:
                raise CustomShaderError(source, patch, kind, key, 'AQ Ultra Legacy 参数布局')
