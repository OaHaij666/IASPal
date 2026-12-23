"""Developer acceptance test. Read SDK data only, never import an external add-on."""
import argparse
import ast
from collections import Counter
import json
from resources import TEMPLATES
from pathlib import Path
import hashlib
import subprocess
from tempfile import TemporaryDirectory
from unittest.mock import patch
from zipfile import ZipFile

import convert
import cooked
from ias_read import Resource, check, material, uid
import ias_materials
from shader_layouts import STOCK
from shader_policy import CustomShaderError, require_stock
from test_materials import MaterialTests, MID, descriptor
from test_archives import patch as write_patch
from test_end_to_end import synthetic_skin
from test_special import with_parameters


def parents(source):
    for node in ast.parse(source).body:
        if isinstance(node, ast.Assign) and any(getattr(t,'id',None)=='Global_MaterialParentIDs'
                                                for t in node.targets):
            return {uid(key) for key in ast.literal_eval(node.value)}
    raise ValueError('SDK parent registry missing')


def templates(aq,community,study):
    with ZipFile(aq) as archive:
        constants = next(k for k in archive.namelist() if k.endswith('/utils/constants.py'))
        registered = parents(archive.read(constants)) | parents((community/'utils/constants.py').read_bytes())
        check(not registered-STOCK.keys(),f'Unmapped SDK parent IDs {registered-STOCK.keys()}')
        print('SDK registry union',len(registered))
        for path in archive.namelist():
            if '/materials/' in path and path.endswith('.material'):
                yield 'AQ',Path(path).name,archive.read(path)
    for source,folder in [('CE',community/'materials'),('study',study/'research/official_templates')]:
        paths=sorted(folder.glob('*.material'))
        check(paths,f'Missing {folder}')
        for file in paths:
            yield source,file.name,file.read_bytes()


def bake(r,mid,z):
    report={}
    mat=ias_materials.resolve(r,mid,report=report)
    with patch.object(cooked,'skeletal',return_value={}):
        assets,slots=cooked._cook_one(z,r,[(mat,)],[])
    check(all(k+'.uexp' in assets for k in slots[0][:3]),f'No cooked maps for {mid}')
    return report[mid]['mode']


def check_cli(cli,case,data,custom):
    """Send an actual miniature character, plus the template as an external Patch."""
    with TemporaryDirectory(prefix='iaspal-sdk-') as tmp:
        root=Path(tmp)
        source,extra=synthetic_skin(root)
        output=root/'converted.zip'
        rows=[('material',91,data)]
        for (kind,key),texture in case.r.items():
            if kind=='texture':
                rows.append(('texture',int(key,16),texture.data,texture.payload()))
        write_patch(extra,*rows,slot=7)
        proc=subprocess.run([cli,source,'--materials',extra,'--json','-o',output],capture_output=True)
        result=json.loads(proc.stdout)
        if custom:
            check(proc.returncode==1 and result.get('type')=='CustomShaderError'
                  and not output.exists(),f'Expected CustomShaderError, got {result}')
            return
        check(proc.returncode==0,result.get('error','CLI failed'))
        with ZipFile(output) as z:
            check(not z.testzip(),'CRC mismatch')
            pak=z.read(next(k for k in z.namelist() if k.endswith('.pak') and not k.endswith('UI.pak')))
            check(hashlib.sha256(pak).hexdigest()==result['pak_sha256'],'PAK digest mismatch')
        print('  ZIP SHA-256',hashlib.sha256(output.read_bytes()).hexdigest())


def verify_templates(args,z):
    # Preserve the actual binding table and parameter values. Supply generated
    # swatches for external textures the SDK templates only reference by ID.
    case=MaterialTests()
    case.setUp()
    counts=Counter()
    covered=set()
    try:
        for source,name,data in templates(args.aq,args.community,args.study):
            obj=Resource(data,None,0,0)
            try:
                require_stock(name,'material',MID,obj)
            except CustomShaderError:
                check(name.startswith('ultra'),f'Unexpected rejection {name}')
                if args.cli:
                    case.r={}
                    check_cli(args.cli,case,data,True)
                counts[source+' rejected']+=1
                continue
            check(not name.startswith('ultra'),f'Custom template accepted {name}')
            case.r={('material',MID):obj}
            raw=material(data)
            for field,key in raw['textures'].items():
                size=(23,8) if field=='7e662968' else (4,4)
                case.add_texture(key,(192,128,80,255),size=size)
            mode=bake(case.r,MID,z)
            counts[source+' baked']+=1
            covered.add(raw['parent'])
            print(source,name,mode)
            if args.cli:
                check_cli(args.cli,case,data,False)
    finally:
        case.doCleanups()
    print('Templates with synthetic swatches',dict(counts),'distinct stock parents',len(covered))


def verify_samples(study,z):
    resources={}
    for file in (study/'assets/textures').glob('*.dds'):
        with file.open('rb') as f:
            header=f.read(148)
        offset=148 if header[84:88]==b'DX10' else 128
        resources['texture',uid(int(file.name.split('_')[0]))]=Resource(
            bytes(192)+header[:offset],file,offset,file.stat().st_size-offset)
    results=Counter()
    records=json.loads((study/'research/materials.json').read_bytes())['records']
    for record in records:
        parent=uid(int(record['parent_material_id']))
        bindings={int(b['texture_type_id'],16):uid(int(b['texture_resource_id']))
                  for b in record['texture_bindings']}
        if not bindings and not int(parent,16):
            results['no instance']+=1
            continue
        check(parent in STOCK,f'Unknown sample family {parent}')
        if not any(('texture',key) in resources for key in bindings.values()):
            results[STOCK[parent].name+' missing textures']+=1
            continue
        mid=uid(int(record['material_id']))
        params={v['variable_id']:v['raw_float_values'] for v in record['shader_variables']}
        resources['material',mid]=with_parameters(descriptor(parent,bindings),params)
        results[bake(resources,mid,z)+' baked']+=1
    print('Real bindings and DDS',len(resources)-sum(k=='material' for k,_ in resources),dict(results))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('aq','community','study'):
        parser.add_argument(name,type=Path)
    parser.add_argument('--cli',type=Path,help='Also export each template using a packaged IASPal-cli')
    args=parser.parse_args()
    with ZipFile(TEMPLATES) as z:
        verify_templates(args,z)
        verify_samples(args.study,z)
