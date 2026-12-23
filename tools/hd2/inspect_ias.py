"""Index a single unpacked IAS 2.0 Addon and optionally decode its main textures."""
import argparse
from collections import Counter
import io
import json
from pathlib import Path

import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "converter"))
from ias_read import ADV, SLOTS, archive, check, descriptors, material, lod_meshes, num, read, resolve, skeleton


def textures(resources, materials, out):
    from PIL import Image
    out.mkdir(parents=True,exist_ok=True)
    seen = {}
    for mat in materials.values():
        check(mat['parent']==ADV,'missing material adapter')
        for slot in SLOTS.values():
            key = mat['textures'][slot]
            if (slot,key) in seen:
                continue
            entry = resources['texture',key]
            dds = entry.data[192:340]
            check(dds[:4]==b'DDS ' and dds[84:88]==b'DX10' and num(dds,140)==1,'expected one DX10 texture')
            fmt = num(dds,128)
            check(fmt in (98,99),'expected BC7')
            with Image.open(io.BytesIO(dds+entry.payload())) as image:
                rgba = image.convert('RGBA')
            channels = rgba.split()
            def save(label,im):
                im.save(out/f'{key}_{label}.png',compress_level=2)
            if slot=='AlbedoEmissive':
                save('BaseColor',rgba.convert('RGB'))
                save('EmissionMask',channels[3])
            elif slot=='Nar':
                save('NormalXY',Image.merge('RGB',(*channels[:2],Image.new('L',rgba.size,255))))
                save('AO',channels[2])
                save('Roughness',channels[3])
            else:
                save('Metallic',channels[0])
            seen[slot,key] = dict(id=key,slot=slot,format=fmt,size=rgba.size,range=rgba.getextrema())
    return list(seen.values())


def inspect(root, out, decode=False, body=None, head=None):
    r = archive(root)
    m,ph = descriptors(r)
    chosen = resolve(m,body,head)
    parts = {}
    all_ids = set()
    for f,profile in m['profiles'].items():
        d = r['unit',f].data
        sk = skeleton(r,d)
        for ix,name,op,*_ in profile:
            check(0<ix<=len(sk) and sk[ix-1]['name']==name, f'profile {f} node {ix}')
            check(0<=op<=len(m['operations']), 'bad operation')
        phys = ph.get(f,{})
        if phys:
            check(phys['count']==len(sk),'physics node count')
            for ix,parent,_,_,_,label in phys['localBones']:
                check(0<ix<=len(sk) and sk[ix-1]['name']==label and sk[ix-1]['parent']==parent-1,
                      f'physics hierarchy {f}/{ix}')
            for ix,label in phys['guards']:
                check(sk[ix-1]['name']==label,'bad physics guard')
        sections = [s for _,draws in lod_meshes(d) for s in draws]
        ids = sorted({s[0] for s in sections})
        all_ids.update(ids)
        parts[f] = dict(nodes=len(sk),links=len(profile),chains=len(phys.get('chains',[])),
                        physics_nodes=len(phys.get('localBones',[])),vertices=sum(s[2] for s in sections),
                        triangles=sum(s[4]//3 for s in sections),sections=len(sections),materials=ids)
    check(set(chosen.values())<=parts.keys() and ph.keys()<=parts.keys(),'missing profile')
    mats = {f:material(r['material',f].data) for f in sorted(all_ids)}
    groups = {}
    for f,mat in mats.items():
        signature = json.dumps(mat,sort_keys=True)
        mat['equivalent'] = groups.setdefault(signature,f)
    active = [parts[f] for f in chosen.values()]
    used = {mid for part in active for mid in part['materials']}
    tuples = {(s,mats[f]['textures'].get(s)) for s in SLOTS.values() for f in used}
    missing = sorted({v for mat in mats.values() for v in mat['textures'].values() if ('texture',v) not in r})
    summary = dict(name=m['model']['name'],rig=m['rig'],version=m['version'],
                   counts=Counter(k for k,f in r),unit_profiles=len(parts),routes=len(m['routes']),
                   operations=len(m['operations']),profile_rows=sum(p['links'] for p in parts.values()),
                   physics_profiles=len(ph),all_mesh0_materials=len(mats),
                   all_parents=Counter(material(e.data)['parent'] for (k,f),e in r.items() if k=='material'),
                   all_mesh0_parents=Counter(o['parent'] for o in mats.values()),missing_textures=missing,
                   shape=dict(body=body,head=head),selected=chosen,
                   active={k:sum(p[k] for p in active) for k in ('vertices','triangles','sections','chains','physics_nodes')},
                   active_materials=len(used),active_signatures=len({mats[f]['equivalent'] for f in used}),
                   active_maps=Counter(s for s,key in tuples if key),
                   nonzero_emission=sum(mats[f]['params'].get('EmissiveIntensity',[0])[0]!=0 for f in used))
    out.mkdir(exist_ok=True,parents=True)
    decoded = textures(r,mats,out/'maps') if decode else []
    data = dict(summary=summary,parts=parts,materials=mats,decoded=decoded)
    for name,value in [('audit',data),('descriptor',m),('physics',ph)]:
        (out/f'{name}.json').write_text(json.dumps(value,indent=2,ensure_ascii=False,allow_nan=False)+'\n')
    print(json.dumps(summary,ensure_ascii=False,indent=2))
    return data


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('root',type=Path)
    p.add_argument('out',type=Path)
    p.add_argument('--maps',action='store_true')
    p.add_argument('--body')
    p.add_argument('--head')
    args=p.parse_args()
    inspect(args.root,args.out,args.maps,args.body,args.head)
