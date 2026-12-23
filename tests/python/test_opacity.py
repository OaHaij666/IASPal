import unittest
import numpy as np
from opacity import visible_faces

class OpacityTests(unittest.TestCase):
    def setUp(self):
        self.uv = np.array([[.10,.10],[.20,.10],[.15,.20],[.70,.70],[.80,.70],[.75,.80],[0.,.40],[.05,.40],[.02,.50]],dtype=np.float32)
        self.faces = np.array([[0,1,2],[3,4,5],[6,7,8]],dtype=np.uint32)
        self.mask = np.zeros((16,16),dtype=np.uint8)
        self.mask[11:14,11:14] = 255
    def test_only_visible_box_survives(self):
        np.testing.assert_array_equal(visible_faces(self.mask,self.uv,self.faces,.5),self.faces[1:])
    def test_guard_band_and_boundary_are_conservative(self):
        mask=np.zeros((16,16),dtype=np.uint8); mask[1,1]=255
        np.testing.assert_array_equal(visible_faces(mask,self.uv,self.faces,.5),self.faces[[0,2]])
        mask[6,6]=255
        np.testing.assert_array_equal(visible_faces(mask,self.uv,self.faces,.5),self.faces[[0,2]])
    def test_all_hidden_keeps_original(self):
        np.testing.assert_array_equal(visible_faces(np.zeros((16,16),np.uint8),self.uv,self.faces,1),self.faces)
    def test_threshold_and_large_max_pool(self):
        mask=np.zeros((4097,3073),dtype=np.uint8); mask[3500:3502,2500:2502]=255
        uv=np.array([[.812,.854],[.814,.854],[.812,.856],[.1,.1],[.2,.1],[.1,.2]],np.float32); faces=np.array([[0,1,2],[3,4,5]],np.int32)
        np.testing.assert_array_equal(visible_faces(mask,uv,faces,1),faces[:1])
        with self.assertRaises(ValueError): visible_faces(mask,uv,faces,0)
        with self.assertRaises(ValueError): visible_faces(mask,uv,faces,1.1)
    def test_malformed_input(self):
        with self.assertRaises(ValueError): visible_faces(self.mask.astype(np.int16),self.uv,self.faces,.5)
        with self.assertRaises(ValueError): visible_faces(self.mask,self.uv,np.array([[0,1,9]]),.5)
if __name__=='__main__': unittest.main()
