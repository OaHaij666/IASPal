"""The Palworld test installation uses v3 unencrypted PAKs and loose cooked exports."""
from hashlib import sha1
from struct import pack

def string(name):
    value = name.encode('ascii')+b'\0'
    return pack('<I',len(value))+value

def write(path, assets):
    index = bytearray(string('../../../Pal/Content/')+pack('<I',len(assets)))
    with open(path,'wb') as out:
        for name,data in sorted(assets.items()):
            entry = pack('<QQI20sBI',len(data),len(data),0,sha1(data).digest(),0,0)
            index.extend(string(name)+pack('<Q',out.tell())+entry)
            out.write(bytes(8)+entry)
            out.write(data)
        start = out.tell()
        out.write(index)
        out.write(pack('<IIQQ20s',0x5A6F12E1,3,start,len(index),sha1(index).digest()))
