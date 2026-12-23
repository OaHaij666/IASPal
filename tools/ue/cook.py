from pathlib import Path
import unreal
root = Path(unreal.Paths.project_dir()).resolve().parent
task = unreal.AssetImportTask()
task.filename = str(root/'Grid.fbx')
task.destination_path = '/Game/IAS00000000'
task.destination_name = 'SK_Grid'
options = unreal.FbxImportUI()
options.automated_import_should_detect_type = False
options.mesh_type_to_import = unreal.FBXImportType.FBXIT_SKELETAL_MESH
options.import_as_skeletal = True
options.import_mesh = True
options.import_animations = False
options.import_materials = False
options.import_textures = False
options.create_physics_asset = False
task.automated = True
task.replace_existing = True
task.options = options
task.save = True
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
mesh=unreal.load_asset('/Game/IAS00000000/SK_Grid')
if not isinstance(mesh,unreal.SkeletalMesh):
    raise RuntimeError('Probe was not imported as a skeletal mesh')
unreal.log('Probe imported '+mesh.get_path_name()+' slots '+str([str(m.material_slot_name) for m in mesh.materials]))
skeleton = mesh.get_editor_property("skeleton")
if not skeleton or not unreal.EditorAssetLibrary.save_loaded_asset(skeleton,False):
    raise RuntimeError("Could not save probe skeleton")
unreal.EditorAssetLibrary.save_loaded_asset(mesh,False)

for prefix,compression in [('B',unreal.TextureCompressionSettings.TC_DEFAULT),
                           ('A',unreal.TextureCompressionSettings.TC_DEFAULT),
                           ('N',unreal.TextureCompressionSettings.TC_NORMALMAP),
                           ('M',unreal.TextureCompressionSettings.TC_MASKS)]:
    for size in [4,1024,2048]:
        name='T_'+prefix+str(size)+'_0000'
        t=unreal.AssetImportTask()
        t.filename=str(root/(('alpha' if prefix=='A' else '')+str(size)+'.png'))
        t.destination_path=task.destination_path
        t.destination_name=name
        t.automated=True
        t.replace_existing=True
        t.factory=unreal.TextureFactory()
        unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
        tex=unreal.load_asset(task.destination_path+'/'+name)
        tex.set_editor_property('compression_settings',compression)
        tex.set_editor_property('srgb',prefix in ('B','A'))
        tex.set_editor_property('never_stream',True)
        unreal.EditorAssetLibrary.save_loaded_asset(tex,False)
