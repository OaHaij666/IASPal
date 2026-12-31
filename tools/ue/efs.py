"""Generate the IASPal EFS face material in an empty Pal UE 5.1 project."""
from pathlib import Path

import unreal as ue


DIRECTORY = '/Game/IASPalEFS'
EDIT = ue.MaterialEditingLibrary
TOOLS = ue.AssetToolsHelpers.get_asset_tools()
SOURCE = Path(ue.Paths.project_dir()).resolve().parent
WHITE = ue.load_asset('/Engine/EngineResources/WhiteSquareTexture')

def data_texture():
    task = ue.AssetImportTask()
    task.filename = str(SOURCE / 'White.png')
    task.destination_path = DIRECTORY
    task.destination_name = 'T_WhiteData'
    task.automated = True
    task.replace_existing = True
    task.save = True
    task.factory = ue.TextureFactory()
    TOOLS.import_asset_tasks([task])
    image = ue.load_asset(DIRECTORY + '/T_WhiteData')
    image.set_editor_property('compression_settings', ue.TextureCompressionSettings.TC_MASKS)
    image.set_editor_property('srgb', False)
    image.set_editor_property('never_stream', True)
    ue.EditorAssetLibrary.save_loaded_asset(image, False)
    return image


WHITE_DATA = data_texture()


class Material:
    def __init__(self, name):
        path = f'{DIRECTORY}/{name}'
        self.asset = ue.load_asset(path) if ue.EditorAssetLibrary.does_asset_exist(path) else (
            TOOLS.create_asset(name, DIRECTORY, ue.Material, ue.MaterialFactoryNew()))
        EDIT.delete_all_material_expressions(self.asset)
        self.asset.set_editor_property('blend_mode', ue.BlendMode.BLEND_MASKED)
        self.asset.set_editor_property('shading_model', ue.MaterialShadingModel.MSM_DEFAULT_LIT)
        self.asset.set_editor_property('used_with_skeletal_mesh', True)
        self.asset.set_editor_property('tangent_space_normal', False)
        self.count = 0

    def node(self, name, **props):
        self.count += 1
        node = EDIT.create_material_expression(
            self.asset, getattr(ue, 'MaterialExpression' + name),
            -800 - self.count % 3 * 260, self.count // 3 * 160)
        for field, value in props.items():
            node.set_editor_property(field, value)
        return node

    def texture(self, name, *, linear=False):
        return self.node('TextureObjectParameter', parameter_name=name, texture=WHITE_DATA if linear else WHITE,
                         sampler_type=(ue.MaterialSamplerType.SAMPLERTYPE_MASKS if linear
                                       else ue.MaterialSamplerType.SAMPLERTYPE_COLOR))

    def scalar(self, name, default):
        return self.node('ScalarParameter', parameter_name=name, default_value=default)

    def vector(self, name, rgb):
        return self.node('VectorParameter', parameter_name=name, default_value=ue.LinearColor(*rgb))

    def custom(self, code, output, **inputs):
        pins = []
        for name in inputs:
            pin = ue.CustomInput()
            pin.set_editor_property('input_name', name)
            pins.append(pin)
        node = self.node('Custom', code=code, output_type=getattr(ue.CustomMaterialOutputType, 'CMOT_' + output),
                         inputs=pins)
        for name, arg in inputs.items():
            source, pin = arg if isinstance(arg, tuple) else (arg, '')
            if not EDIT.connect_material_expressions(source, pin, node, name):
                raise RuntimeError(f'{node.get_name()}: failed to connect {name}')
        return node

    def transform(self, source, start, end):
        node = self.node('Transform',
                         transform_source_type=getattr(ue.MaterialVectorCoordTransformSource, 'TRANSFORMSOURCE_' + start),
                         transform_type=getattr(ue.MaterialVectorCoordTransform, 'TRANSFORM_' + end))
        if not EDIT.connect_material_expressions(source, '', node, ''):
            raise RuntimeError('Could not connect vector transform')
        return node

    def connect(self, node, destination):
        if not EDIT.connect_material_property(node, '', getattr(ue.MaterialProperty, 'MP_' + destination)):
            raise RuntimeError(f'Could not connect {destination}')

    def save(self):
        EDIT.recompile_material(self.asset)
        if not ue.EditorAssetLibrary.save_loaded_asset(self.asset, False):
            raise RuntimeError(f'Could not save {self.asset.get_path_name()}')


def face():
    m = Material('M_Face')
    uv = m.node('TextureCoordinate')
    normal = m.node('Constant3Vector', constant=ue.LinearColor(0, 0, 1, 0))
    tangent = m.node('Constant3Vector', constant=ue.LinearColor(1, 0, 0, 0))
    bitangent = m.node('Constant3Vector', constant=ue.LinearColor(0, 1, 0, 0))
    head_forward = m.vector('HeadForward', (0, 1, 0, 0))
    head_up = m.vector('HeadUp', (0, 0, 1, 0))
    face_mask = m.texture('FaceMask', linear=True)
    has_face_mask = m.scalar('HasFaceMask', 0)
    geometric_normal = m.node('VertexNormalWS')
    code = (SOURCE / 'efs_face.hlsl').read_text(encoding='utf-8')
    m.connect(m.custom(
        code, 'FLOAT3', Uv=uv, Base=m.texture('Base'),
        Sun=m.node('SkyAtmosphereLightDirection'),
        HeadF=head_forward,
        HeadR=m.vector('HeadRight', (1, 0, 0, 0)),
        HeadU=head_up,
        FaceSDF=m.texture('FaceSDF', linear=True),
        FaceMask=face_mask, HasFaceMask=has_face_mask,
    ), 'BASE_COLOR')
    m.connect(m.custom(
        '''
        float geometry = FaceMask.Sample(FaceMaskSampler, Uv).g * HasFaceMask;
        float2 xy = (NormalMap.Sample(NormalMapSampler, Uv).rg * 2 - 1) * HasNormal;
        float3 mapped = normalize(T * xy.x + B * xy.y + N * sqrt(saturate(1 - dot(xy, xy))));
        // The SDF region uses a broad front-facing normal. The mask restores
        // the actual mesh response around the eyes, nose, and authored details.
        float3 smoothFace = normalize(HeadF.xyz);
        return normalize(lerp(smoothFace, lerp(GeoN, mapped, 0.65), geometry));
        ''',
        'FLOAT3', Uv=uv, HeadF=head_forward, HeadU=head_up,
        N=m.transform(normal, 'TANGENT', 'WORLD'),
        T=m.transform(tangent, 'TANGENT', 'WORLD'),
        B=m.transform(bitangent, 'TANGENT', 'WORLD'),
        GeoN=geometric_normal,
        NormalMap=m.texture('NormalMap', linear=True), HasNormal=m.scalar('HasNormal', 0),
        FaceMask=face_mask, HasFaceMask=has_face_mask,
    ), 'NORMAL')
    pbr = m.custom(
        '''
        float3 packed = MaterialProperties.Sample(MaterialPropertiesSampler, Uv).rgb;
        return lerp(packed, packed.bgr, MaskedProperties);
        ''',
        'FLOAT3', Uv=uv, MaterialProperties=m.texture('MaterialProperties', linear=True),
        MaskedProperties=m.scalar('MaskedProperties', 0),
    )
    for channel, destination in zip(('r', 'g', 'b'), ('METALLIC', 'ROUGHNESS', 'AMBIENT_OCCLUSION')):
        mask = m.node('ComponentMask', **{channel: True})
        if not EDIT.connect_material_expressions(pbr, '', mask, ''):
            raise RuntimeError(f'Could not connect PBR channel {channel}')
        m.connect(mask, destination)
    m.connect(m.custom(
        'return lerp(1, AlphaMap.Sample(AlphaMapSampler, Uv).r, HasAlpha);',
        'FLOAT1', Uv=uv, AlphaMap=m.texture('AlphaMap', linear=True),
        HasAlpha=m.scalar('HasAlpha', 0),
    ), 'OPACITY_MASK')
    m.save()


face()
