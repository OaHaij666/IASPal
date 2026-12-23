"""Offline generation only. This neutral grid contains no game or addon assets."""
from pathlib import Path
import sys
import bpy
import numpy as np

out = Path(sys.argv[-1])
bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene
scene.unit_settings.system = 'METRIC'
scene.unit_settings.scale_length = .01
rig = bpy.data.armatures.new('Palette')
arm = bpy.data.objects.new('Armature',rig)
scene.collection.objects.link(arm)
bpy.context.view_layer.objects.active = arm
bpy.ops.object.mode_set(mode='EDIT')
for i in range(240):
    b = rig.edit_bones.new('j%03d'%i)
    b.head=(0,0,0)
    b.tail=(0,1,0)
    if i: b.parent=rig.edit_bones['j000']
bpy.ops.object.mode_set(mode='OBJECT')
n,slots=48,32
z,y,x=np.indices((slots,n,n),dtype=np.float32).reshape(3,-1)
verts=np.column_stack((x*6-141, y*6-141, z*10-60))
a=np.arange(len(x),dtype=np.int32).reshape(slots,n,n)[:,:-1,:-1].flatten()
faces=(a[:,None]+[0,1,n,n,1,n+1]).reshape(-1,3).astype(np.int32)
m=bpy.data.meshes.new('Grid')
o=bpy.data.objects.new('Grid',m)
scene.collection.objects.link(o)
for i in range(slots): m.materials.append(bpy.data.materials.new('S%02d'%i))
m.vertices.add(len(x))
m.vertices.foreach_set('co',verts.ravel())
m.loops.add(faces.size)
m.loops.foreach_set('vertex_index',faces.ravel())
m.polygons.add(len(faces))
m.polygons.foreach_set('loop_start',np.arange(0,faces.size,3,dtype=np.int32))
m.polygons.foreach_set('material_index',np.repeat(np.arange(slots,dtype=np.int32),len(faces)//slots))
m.update(calc_edges=True)
m.shade_smooth()
uv=m.uv_layers.new()
uv.data.foreach_set('uv',(np.column_stack((x,y))[faces.ravel()] / (n-1)).ravel())
for i in range(240):
    vg=o.vertex_groups.new(name='j%03d'%i)
    for k,weight in enumerate([.4,.3,.2,.1]):
        vg.add(list(range((i-k)%240,len(x),240)),weight,'REPLACE')
o.parent=arm
o.modifiers.new('Skin','ARMATURE').object=arm
bpy.ops.export_scene.fbx(filepath=str(out/'Grid.fbx'),add_leaf_bones=False,bake_anim=False,
                        mesh_smooth_type='FACE',axis_forward='-Y',axis_up='Z')
