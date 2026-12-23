"""Convert IAS physics data into a Palworld profile module.

The output is deliberately small and engine-neutral. Bone names are supplied
by a mapping file because IAS node indices belong to the source Unit, while a
Palworld replacement owns its target skeleton.
"""
import argparse
import json
from pathlib import Path


def load(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def labels(profile):
    return {str(row[0]): row[5] for row in profile.get("localBones", []) if len(row) >= 6}


def convert(source, mapping, rig):
    colliders=[]
    collider_map={}
    for source_index,row in enumerate(source.get("cols", []),1):
        a,b=row[0],row[1]
        if str(a) not in mapping or str(b) not in mapping:
            continue
        collider_map[source_index]=len(colliders)+1
        colliders.append({"type":"capsule" if a!=b else "sphere",
                          "a":mapping[str(a)],"b":mapping[str(b)],
                          "aOffset":{"X":float(row[2]),"Y":float(row[3]),"Z":float(row[4])},
                          "bOffset":{"X":float(row[5]),"Y":float(row[6]),"Z":float(row[7])},
                          "radius":float(row[8]),"inside":bool(len(row)>10 and row[10])})
    out=[]
    for chain in source.get("chains", []):
        rows=[]
        for row in chain.get("j", [])[1:]:
            node=str(row[0][0])
            label=mapping.get(node)
            if not label:
                raise ValueError(f"missing target mapping for IAS node {node}")
            rows.append({"name":label,
                         "damping":float(row[2]),
                         "follow":float(row[1]),
                         "colliders":[collider_map[i] for i in row[6] if i in collider_map]})
        if not rows:
            continue
        root_id=str(chain["j"][0][0][0])
        root=mapping.get(root_id)
        if not root:
            raise ValueError(f"missing target mapping for IAS root {root_id}")
        out.append({"root":root,
                    "gravity":{"X":float(chain.get("force",[0,0,0])[0]),
                               "Y":float(chain.get("force",[0,0,0])[1]),
                               "Z":float(chain.get("force",[0,0,0])[2])},
                    "iterations":8,
                    "nodes":rows})
    return {"schema":1,"rig":rig,"chains":out,"colliders":colliders}


def lua(value, indent=0):
    pad=" "*indent
    if isinstance(value, dict):
        lines=["{"]
        for k,v in value.items():
            key=k if k.isidentifier() else "["+json.dumps(k)+"]"
            lines.append(" "*(indent+4)+key+"="+lua(v,indent+4)+",")
        lines.append(pad+"}")
        return "\n".join(lines)
    if isinstance(value, list):
        if not value:return "{}"
        return "{\n"+"\n".join(" "*(indent+4)+lua(v,indent+4)+"," for v in value)+"\n"+pad+"}"
    if isinstance(value, str):return json.dumps(value,ensure_ascii=False)
    if isinstance(value, bool):return "true" if value else "false"
    return repr(value)


def main():
    p=argparse.ArgumentParser()
    p.add_argument("physics_json",type=Path)
    p.add_argument("profile_id")
    p.add_argument("mapping_json",type=Path)
    p.add_argument("output",type=Path)
    p.add_argument("--rig",default="PalworldIAS")
    args=p.parse_args()
    data=load(args.physics_json)
    mapping={str(k):v for k,v in load(args.mapping_json).items()}
    result=convert(data[args.profile_id],mapping,args.rig)
    args.output.write_text("return "+lua(result)+"\n",encoding="utf-8")
    print(json.dumps({"profile":args.profile_id,"chains":len(result["chains"]),"output":str(args.output)},ensure_ascii=False))


if __name__=="__main__": main()
