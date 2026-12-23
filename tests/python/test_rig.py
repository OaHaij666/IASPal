"""Exercise the separation of shader palettes from the global simulation."""
import unittest
import numpy as np
import convert
import mesh
import cooked


def joint_array(indices):
    w=np.zeros((len(indices),8),dtype='i4')
    w[:,0],w[:,4]=indices,255
    return w


def component(indices):
    return {'parts':[(None,None,None,joint_array(indices),None,None)]}


class PaletteTests(unittest.TestCase):
    def test_preserve_simulation_and_render_ancestors(self):
        bones=[dict(name='root',parent=0)]
        for i in range(2,301):
            bones.append(dict(name=str(i),parent=i-1 if i%2==1 else 1))
        profiles=[dict(ids=[[9,200],[10,201],[11,203]])]
        j=joint_array([201,1])[:,:4]
        bins={1:[(None,None,None,None,j,None)]}
        n=mesh.compact_palette(bones,profiles,bins,[1])
        self.assertEqual(n,3)
        self.assertEqual(bones[1:3],[dict(name='200',parent=1),dict(name='201',parent=2)])
        self.assertEqual(j[:,0].tolist(),[3,1])
        self.assertEqual([bones[idx-1]['name'] for _,idx in profiles[0]['ids']],['200','201','203'])
        self.assertTrue(all(b['parent']<i for i,b in enumerate(bones,1)))

    def test_multiple_palettes_keep_weight_identity_and_parents(self):
        bones=[dict(name='root',parent=0),dict(name='head',parent=1)]
        bones.extend(dict(name='aux'+str(i),parent=2 if i%2 else 1) for i in range(3,431))
        original={'a':list(range(3,214)),'b':list(range(214,431)), 'c':[420,425,426]}
        units={fid:component(ids) for fid,ids in original.items()}
        palettes=mesh.split_palettes(units,bones,{'root','head'})
        self.assertEqual(len(palettes),2)
        self.assertEqual(units['b']['palette'],units['c']['palette'])
        for fid,unit in units.items():
            ids=palettes[unit['palette']-1]
            self.assertLessEqual(len(ids),239)
            self.assertEqual(ids[:2],[1,2])
            local=cooked.palette_bones(bones,ids)
            w=unit['parts'][0][3]
            self.assertEqual([ids[i-1] for i in w[:,0]],original[fid])
            for joint,idx in zip(local,ids):
                p=joint['parent']
                self.assertEqual(ids[p-1] if p else 0,bones[idx-1]['parent'])

    def test_cannot_drop_weighted_joint(self):
        bones=[dict(name=str(i),parent=i-1) for i in range(1,241)]
        with self.assertRaisesRegex(ValueError,'239'):
            mesh.split_palettes({'large':component([240])},bones,set())
        with self.assertRaisesRegex(ValueError,'hierarchy'):
            cooked.palette_bones(bones,[1,3])

    def test_large_single_material_splits_on_complete_triangles(self):
        bones=[dict(name='root',parent=0)]
        bones.extend(dict(name=f'aux{i}',parent=1) for i in range(2,302))
        ids=np.arange(2,302)
        values=ids[:,None]
        part=(values,values,values,joint_array(ids),np.arange(300).reshape(-1,3),{})
        chunks=mesh.split_units({'part':dict(parts=[part],sections=1)},bones,{'root'})
        self.assertEqual(chunks['part#1']['owner'],'part')
        palettes=mesh.split_palettes(chunks,bones,{'root'})
        seen=[]
        for chunk in chunks.values():
            palette=palettes[chunk['palette']-1]
            for positions,_,_,weights,faces,_ in chunk['parts']:
                seen.extend(positions[faces].ravel())
                np.testing.assert_array_equal(np.array(palette)[weights[:,0]-1],positions[:,0])
        np.testing.assert_array_equal(seen,ids)

    def test_33_materials_follow_same_route(self):
        part=component([1])['parts'][0]
        result=mesh.split_units({'part':dict(parts=[part]*33,sections=33)},[dict(name='root',parent=0)],set())
        self.assertEqual([len(u['parts']) for u in result.values()],[32,1])
        self.assertEqual(result['part#1']['owner'],'part')

    def test_merge_multiple_skin_channels_before_quantizing(self):
        fields = {(6,0):np.array([[0,1,2,3]]), (6,1):np.array([[1,4,5,0]]),
                  (7,0):np.array([[.10,.15,.10,.05]]), (7,1):np.array([[.25,.2,.15,0]])}
        formats={k:(28 if k[0]==6 else 3) for k in fields}
        stats=dict(reduced_vertices=0,max_dropped_weight=0)
        joints,weights=mesh.influences(fields,formats,[0],np.arange(6),np.arange(6),6,stats)
        np.testing.assert_array_equal(joints,[[1,4,5,0]])
        self.assertEqual(weights.sum(),255)
        self.assertEqual(stats['reduced_vertices'],1)
        self.assertAlmostEqual(stats['max_dropped_weight'],.15)
