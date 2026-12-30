"""Offline integrity and wardrobe checks for IASPal ordinary conversions.

Usage: python verify_ordinary.py exported.zip [other.zip ...]
Reads JSON or static Lua literals. This is a developer tool for this project's PAK v3 writer.
"""
import hashlib
import json
from pathlib import Path
import struct
import sys
import zipfile

import numpy as np
import convert
from ias_read import check, literal, num


def assets(pak):
    magic,ver,at,n,digest = struct.unpack_from('<IIQQ20s',pak,len(pak)-44)
    check((magic,ver)==(0x5A6F12E1,3) and at+n==len(pak)-44,'invalid PAK footer')
    index = pak[at:at+n]
    check(hashlib.sha1(index).digest()==digest,'PAK index hash mismatch')
    offset = 0
    def string():
        nonlocal offset
        size = num(index,offset)
        offset += size+4
        check(0<size<=offset<=len(index) and index[offset-1]==0,'bad string')
        return index[offset-size:offset-1].decode('ascii')
    check(string()=='../../../Pal/Content/','wrong mount')
    count = num(index,offset)
    offset += 4
    files = {}
    for _ in range(count):
        name = string()
        entry = struct.Struct('<QQQI20sBI')
        start,size,raw,method,sha,flags,block = entry.unpack_from(index,offset)
        offset += entry.size
        check(name not in files and size==raw and method==flags==block==0,'unexpected entry')
        check(start+entry.size+size<=at and
              entry.unpack_from(pak,start)==(0,size,raw,method,sha,flags,block),'bad entry header')
        data = pak[start+entry.size:start+entry.size+size]
        check(hashlib.sha1(data).digest()==sha,'payload hash mismatch '+name)
        files[name] = data
    check(len(index)==offset,'PAK trailing bytes')
    return files


def geometry(blob, bones):
    """Read back the actual packed vertex, UV, triangle and skin weight buffers."""
    n = num(blob,28964)
    p = 28968
    vertices = indices = 0
    check(1<=n<=32,'section count')
    for i in range(n):
        slot,start,triangles = struct.unpack_from('<HII',blob,p+2)
        check(i==slot and start==indices and num(blob,p+25)==vertices,'section base')
        count = num(blob,p+517)
        check(count==num(blob,p+555)>0 and triangles,'section size')
        vertices += count
        indices += triangles*3
        p += 559+8*count+4
    check(num(blob,p)==240,'palette size')
    p += 484+4
    check(struct.unpack_from('<HBII',blob,p)==(1,4,4,indices),'index count')
    p += 11
    faces = np.frombuffer(blob,'<u4',indices,p).reshape(-1,3)
    p += 4*indices
    check(faces.max()<vertices and num(blob,p+4)==vertices,'invalid triangle')
    p += 16
    xyz = np.frombuffer(blob,'<f4',vertices*3,p).reshape(-1,3)
    p += 12*vertices+26+8*vertices+8
    uv = np.frombuffer(blob,'<f2',vertices*2,p).reshape(-1,2)
    p += 4*vertices+30
    weights = np.frombuffer(blob,'u1',vertices*8,p).reshape(-1,8)
    check(p+vertices*8+36==len(blob) and np.isfinite(xyz).all() and np.isfinite(uv).all(),'vertex buffer')
    check(weights[:,:4].max()<=bones and (weights[:,4:].sum(1)==255).all(),'invalid skin weights')
    return xyz,faces,uv


def verify(file):
    with zipfile.ZipFile(file) as z:
        check(z.testzip() is None,'ZIP CRC')
        check(not any(k.endswith('ias_solver.lua') for k in z.namelist()),'unexpected physics')
        def one(suffix):
            name, = [k for k in z.namelist() if k.endswith(suffix)]
            return z.read(name)
        report = json.loads(one('/IASPal-report.json'))
        check(report['rig']=='stock' and not report['chains'],'not an ordinary skin')
        if report.get('game_runtime') == 'native':
            avatar = json.loads(one('/avatar.json'))
            check(avatar.get('schema') == 1, 'unsupported native descriptor schema')
            check(not any(k.endswith('.lua') for k in z.namelist()), 'unexpected Lua in native package')
        else:
            avatar = literal(one('/avatar.lua').decode().removeprefix('return '))
        directory = report['asset_folder']
        check(not avatar['profiles'], 'unexpected physics')
        pak = one('/IASPal_'+directory+'.pak')
        check(avatar['directory']==directory and hashlib.sha256(pak).hexdigest()==report['pak_sha256'],'skin hash')
        files = assets(pak)
        check('IASPalUI/WBP_IASPal.uasset' in assets(one('/IASPalUI.pak')),'missing F4 panel')
    eq = report['equipment']
    units,meshes = avatar['units'],{}
    for fid,unit in units.items():
        owner = eq['shared_meshes'].get(fid,fid)
        check(unit==units[owner] and unit['textures']==directory,'mesh alias mismatch')
        name = unit['directory']
        for base in ('SK_Grid','SK_Grid_Skeleton'):
            for ext in ('.uasset','.uexp'):
                check(name+'/'+base+ext in files,'missing skeletal asset')
        if name not in meshes:
            meshes[name] = geometry(files[name+'/SK_Grid.uexp'],len(avatar['bones']))
        for slot in unit['slots']:
            for channel in slot[:3]:
                for ext in ('.uasset','.uexp'):
                    check(directory+'/'+channel+ext in files,'missing texture '+channel)
    check(len(meshes)==eq['unique_meshes']==sum(k.endswith('/SK_Grid.uexp') for k in files),'mesh count')
    check(len(units)==report['variants'] and len(avatar['bones'])==report['bones'],'unit or joint count')
    if avatar['options']:
        group, = avatar['options']
        check(group['id']=='equipment','wrong F4 group')
        choices = {row['id']:row['routes'] for row in group['options']}
        check(choices[group['default']]==avatar['chosen'],'wrong reset target')
    else:
        choices = {report['body']+'/'+report['head']:avatar['chosen']}
    check(len(choices)==len(eq['looks']),'missing equipment options')
    used = set()
    for look in eq['looks']:
        key = look['body']+'/'+look['head']
        routes = choices[key]
        visible = set(routes.values())-{'hidden'}
        used.update(visible)
        check(routes.keys()==avatar['chosen'].keys() and visible==set(look['visible']),'stale or missing part')
        points = np.vstack([meshes[units[u]['directory']][0] for u in visible])
        print(key,len(visible),'parts',len(points),'vertices',np.round(np.ptp(points,axis=0),2),'cm')
    check(used==units.keys(),'unrouted mesh')
    return report,avatar,meshes


if __name__=='__main__':
    for source in sys.argv[1:]:
        report,_,_ = verify(Path(source))
        print('OK',source,report['pak_sha256'])
