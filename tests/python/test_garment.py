"""Check the converter side of the IAS 2.2.1 local write boundary."""
from contextlib import redirect_stdout
from io import StringIO
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch as mock
import zipfile

import convert
from ias_read import archive, descriptor_tables, uid, num
from planner import validate_rules
from test_archives import lua, patch
from test_end_to_end import BODY, CAP, synthetic_skin


def garment():
    q=[0,0,0,1]
    axis=[1,1,1,[[-90,-90,0,0],[90,90,0,0]],3,[[1,0,0],[1,0,0]]]
    rule=dict(inputs=[[2,1,q]],mode=2,axes=[axis]*3,target=3)
    return dict(count=18,sources=[1,2],localBones=[[3,2,[0,0,.4],q,1,'strap']],
                chains=[],cols=[],rules=[rule],poseVersion=2,poseChainOrder=[])


class GarmentTests(unittest.TestCase):
    def test_same_named_attachments_get_independent_outputs(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            _,materials = synthetic_skin(root)
            raw = archive(root/'source')
            model = descriptor_tables(raw)[0][0]
            rows=[]
            for (kind,key),record in raw.items():
                if kind=='lua':
                    continue
                blob = record.data
                if kind=="unit":
                    # The simulated strap hangs from the hips, separate from the torso.
                    blob = bytearray(blob)
                    at = num(blob,52)+16+128*18
                    for i in (3,4,11):
                        struct.pack_into("<H",blob,at+4*i+2,1)
                if kind=='bones':
                    blob = blob.replace(b'chest',b'strap')
                rows.append((kind,int(key,16),blob,record.payload()))
            for records in model['profiles'].values():
                records[2][1]='strap'
            rows.append(('lua',7,lua('local model = '+convert.literal(model))))
            for fid in (BODY,CAP):
                source = 'return {version=3,unit="'+uid(fid)+'",definition='+convert.literal(garment())+'}'
                rows.append(('lua',100+fid,lua(source)))
            patch(root/'dressed',*rows)
            prepared=convert.prepare(root/'dressed',root/'work',materials=materials)
            _,meta,*_=convert.load_mesh(prepared)
            a,b=meta['profiles']
            self.assertEqual(a['definition']['resourceVersion'],3)
            self.assertEqual(a['parents'][:4],[0,1,2,2])
            self.assertEqual(dict(a['ids'])[1],dict(b['ids'])[1])
            self.assertNotEqual(dict(a['ids'])[3],dict(b['ids'])[3])

            output = root/'native.zip'
            dll = root/'native.dll'
            dll.write_bytes(b'test module')
            log = StringIO()
            with mock.object(convert, 'native_runtime', return_value=dll), redirect_stdout(log):
                result = convert.main([str(root/'dressed'), '--materials', str(materials),
                                       '--game-runtime', 'native', '--json', '-o', str(output)])
            self.assertEqual(result, 0, log.getvalue())
            with zipfile.ZipFile(output) as package:
                descriptor = next(name for name in package.namelist() if name.endswith('/avatar.json'))
                profiles = json.loads(package.read(descriptor))['profiles']
                self.assertEqual(profiles, meta['profiles'])

    def test_invalid_schedule_driver_and_tangents(self):
        for fault in ('order','driver','slope'):
            d=garment()
            if fault=='order':
                d['poseChainOrder']=[1]
            elif fault=='driver':
                d['rules'][0]['inputs'][0][0]=4
            else:
                d['rules'][0]['axes'][0][5]=[]
            with self.assertRaises(ValueError):
                validate_rules(d,lambda i: None)
