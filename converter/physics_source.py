"""Assemble a local runtime from the two pinned IAS modules, never from skin Lua."""
import hashlib
import zipfile

PREFIX = 'lua/9ba626afa44a3aa3.patch_0-'
POINT = ('fa6db91342370a87', '27440ff6440c878c9e1c6a0a9f7bd6e9734aaea482f4a1641a6118443902ade6')
CONTACT = ('1c834d1b219517ad', '431cd8e3c70bfd6ee153fb0d59768bb636c084516c92e5be6809c04323c667ef')


def _read(z, ident, digest):
    raw = z.read(PREFIX+ident+'.lua')
    if hashlib.sha256(raw).hexdigest() != digest:
        raise ValueError('unrecognized solver source '+ident)
    return raw.decode().replace('math.atan2(', 'atan2(')


def _part(text, start, end):
    i = text.index(start)
    return text[i:text.index(end, i)]


# The host supplies world-space XYZW samples and a name index. Keep native
# interpolation, root tests, time budgets and the two display paths together.
# Passive helpers use their actual animated local pose, never last frame's output.
_INPUT = """
local function readQ(u,n)
    local a=u.input[n]
    return {a[4],a[5],a[6],a[7]}
end
local function passivePose(s,b,p,q)
    local a=localPose(s.passiveScratch,s.u.input[b[2]],s.u.input[b[1]])
    p[1],p[2],p[3]=a[1],a[2],a[3]
    q[1],q[2],q[3],q[4]=a[4],a[5],a[6],a[7]
end
"""
_OUTPUT = """
local function writePose(s,poses,over)
    for _,b in ipairs(s.def.localBones) do
        local n,parent=b[1],s.written[b[2]]
        local row=over[n]
        if b[7] or not row then
            if parent then
                local live=b[7] and s.passive[n]
                local p=live and live[1] or b[3]
                local q=s.localRot[n] or (live and live[2] or b[4])
                row=compose(s.inherited[n] or {},parent,p,q)
                s.inherited[n]=row
            else
                row=nil
            end
        end
        s.written[n]=row
    end
end
"""


def _runtime(src, contact):
    # Preserve the original sample cache. Only replace the four engine reads
    # and the unit write boundary. The injected counters have no solver inputs.
    common = (_part(src,'local function qmul(', 'local function qengine(')
              + _part(src,'local function angles(', 'local function readQ(')
              + _INPUT + _part(src,'local function driverAngles(', 'local function writePose(')
              + _OUTPUT + _part(src,'local function anchorGroups(', 'local function tickBucket(' if not contact
                               else '-- V2 only.'))
    world = _part(common,'v[1],v[2],v[3]=E.Vector3.to_elements(', 'local old=previous and previous[n]')
    local = _part(common,'p[1],p[2],p[3]=E.Vector3.to_elements(', 'end\n                    if b[5]')
    common = common.replace(world,'for k=1,7 do v[k]=s.u.input[n][k] end\n        ')
    common = common.replace(local,'passivePose(s,b,p,q)\n                    ')
    core = _part(src, 'local Solver=(function()', '\nlocal function qmul(' if contact else '\nlocal profiles=')
    if contact:
        tail = src[src.index('-- V2 only.'):]
    else:
        tail = _part(src,'local function tickBucket(', 'local function hex(')
    tail = tail.replace('local pose=sample(s)', 's.ticks=0\n    local pose=sample(s)')
    tail = tail.replace('    if reset then\n        if s.sim then', '    if reset then\n        s.ticks=1;s.resets=s.resets+1\n        if s.sim then')
    tail = tail.replace('    if reset then\n        s.sim=Solver.new', '    if reset then\n        s.ticks=1;s.resets=s.resets+1\n        s.sim=Solver.new')
    tail = tail.replace('        for j=1,steps do','        s.ticks=steps\n        for j=1,steps do')
    if 'E.' in common or 's.ticks=steps' not in tail or 's.resets=s.resets+1' not in tail:
        raise ValueError('unexpected IAS runtime layout')
    return core+'\n'+common+tail


def solver(path):
    with zipfile.ZipFile(path) as z:
        point, contact = _read(z,*POINT), _read(z,*CONTACT)
    return ("""-- Local adaptation of the pinned IAS physics modules.
local unpack=table.unpack or unpack
local atan2=math.atan2 or math.atan
local U={}
function U.has_node(u,name) return u.names[name]~=nil end
function U.node(u,name) return u.names[name] end
local function contacts()
""" + _runtime(contact, True) + """
end
""" + _part(point,'local function finiteTuple(', 'local function profileFor(')
            + _runtime(point, False) + """
local bindContacts
function Solver.bindProfile(def,input,names,id)
    local h=def.fixed_dt or 1/60
    assert(h>=1/240-1e-9 and h<=1/15+1e-8,'invalid IAS fixed_dt')
    local unit={input=input,names=names}
    id=id or 'avatar'
    checkResource({definition=def,unit=id,version=def.revision or 1},id)
    local state
    -- The compact Pal rig does not expose every native scene parent.
    -- IAS routes V2 to the full garment pipeline in this situation.
    if def.contactSolver or def.poseVersion==2 then
        bindContacts=bindContacts or contacts()
        state=bindContacts(nil,unit,id,def,def.poseVersion==2 and 'garment' or nil)
    else
        state=newPoseState(nil,unit,id,def,step)
    end
    state.passiveScratch={}
    state.resets,state.ticks=0,0
    return state
end
return Solver
""")
