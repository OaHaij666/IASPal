-- luajit test_runtime.lua Scripts/ias_solver.lua [path/to/main.lua]
-- Run the real Pal bridge on a tiny pendulum and a moving socket.
local solver=dofile(assert(arg[1]))
local f=assert(io.open(arg[2] or 'runtime/main.lua','rb'))
local src=f:read('*a')
f:close()
local chunk=src:sub(1,assert(src:find('local function report%('))-1)
local entry=assert(loadstring(chunk..[[
return function(data,module)
    avatar,solver=data,module
    return configurePhysics,simulate,scalePhysicsRotation
end]]))
local init=setfenv(entry,setmetatable({require=function() return {} end},{__index=_G}))()
local function def(h,contact)
    local a={{1},.08,.2,-1,0,.01,{}}
    local b={{2},.08,.2,-1,0,.01,{1}}
    return {count=2,sources={1},fixed_dt=h,rules={},
        localBones={{2,1,{0,0,-.5},{0,0,0,1},false,'tip'}},
        cols={{1,1,.2,0,-.5,.2,0,-.5,.04,0}},
        chains={{force={0,0,0},j={a,b},segment_count=contact and 1 or nil}}}
end
local function replay(amplitude,h,fps,contact)
    local data={scale=1,physicsAmplitude=amplitude,profiles={{ids={{1,1},{2,2}},definition=def(h,contact)}}}
    local configure,simulate=init(data,solver)
    local q={X=0,Y=0,Z=0,W=1}
    local origin={X=100005,Y=200005,Z=345}
    local c={p={X=0,Y=0,Z=120},final=q,name='chest'}
    local tip={p={X=0,Y=0,Z=70},final=q,name='tip'}
    local s={source={GetSocketTransform=function() return {Translation=origin,Rotation=q} end},
        byName={chest=c},links={c,tip},steps=0,peak=0,physicsEnabled=true,frames=0}
    configure(s,{})
    local function step(dt)
        s.frames=s.frames+1
        simulate(s,dt)
        assert(tip.simFrame==s.frames and math.abs(tip.simR.W)<=1.000001)
        assert(math.abs(tip.simP.Y)<1e-6)
        return tip.simP.X
    end
    assert(math.abs(step(0))<1e-6)
    local peak=0
    for i=1,fps*3 do
        origin.X=100005+5*math.sin(4*math.pi*i/fps)
        peak=math.max(peak,math.abs(step(1/fps)))
    end
    local state=s.sim[1].state
    assert(not not state.display==contact)
    assert(math.abs(s.steps-1-3/h)<1.001 and s.resets==1)
    -- A chain root can teleport while the component is still.
    c.p.X,tip.p.X=900,900
    assert(math.abs(step(1/fps)-900)<.00001 and s.resets==2)
    assert(math.abs(step(9*h)-900)<.00001 and s.resets==3)
    origin.X=origin.X+350
    assert(math.abs(step(1/fps)-900)<.00001 and s.resets==4)
    s.origin=nil
    assert(math.abs(step(0)-900)<.00001 and s.resets==5)
    return peak
end
for _,hz in ipairs({60,120}) do
    for _,fps in ipairs({30,60,90,144}) do
        local h=1/hz
        local normal=replay(1,h,fps,false)
        local low=replay(.65,h,fps,false)
        local high=replay(3,h,fps,false)
        assert(normal>0 and math.abs(low-.65*normal)<1e-8 and math.abs(high-3*normal)<1e-8)
        print(('solver %d Hz @ %d FPS, lateral peaks at 65 / 100 / 300 percent: %.3f / %.3f / %.3f cm'):format(hz,fps,low,normal,high))
        replay(1,h,fps,true)
    end
end
-- On a display-only frame, a turn must carry the visible shape around its root.
local data=def(1/60)
local input={{0,0,0,0,0,0,1},{0,0,-.5,0,0,0,1}}
local obj=solver.bindProfile(data,input,{chest=1,tip=2})
obj.step(obj,0)
for i=1,6 do
    input[1][1]=.01*i
    obj.step(obj,1/60)
end
local old=obj.written[2][1]-.06
assert(math.abs(old)>.001)
-- At a constant phase the same local position must be returned. Compare
-- against an identical, unrotated run including the fractional blend.
local other=solver.bindProfile(def(1/60),{{0,0,0,0,0,0,1},{0,0,-.5,0,0,0,1}},{})
other.step(other,0)
for i=1,6 do other.u.input[1][1]=.01*i;other.step(other,1/60) end
input[1][6],input[1][7]=math.sqrt(.5),math.sqrt(.5)
for _,s in ipairs({obj,other}) do s.step(s,1/240);assert(s.ticks==0) end
assert(math.abs(obj.written[2][1]-.06)<1e-8)
assert(math.abs(obj.written[2][2]-other.written[2][1]+.06)<1e-8)
assert(not pcall(solver.bindProfile,def(0),input,{}))
print('PASS fixed rates, display interpolation, root-space rotation, contact routing, amplitude and resets')

-- A persistent garment keeps its two samples when an unrelated route changes.
local data={scale=1,profiles={
    {fid='a',ids={{1,1},{2,2}},definition=def(1/60)},
    {fid='b',ids={{1,1},{2,3}},definition=def(1/120)}}}
local configure,simulate,scaleRotation=init(data,solver)
local q={X=0,Y=0,Z=0,W=1}
local origin={X=60,Y=0,Z=0}
local function node(name,z) return {p={X=0,Y=0,Z=z},final=q,name=name} end
local s={source={GetSocketTransform=function() return {Translation=origin,Rotation=q} end},
    links={node('chest',120),node('a',70),node('b',70)},
    steps=0,peak=0,physicsEnabled=true,frames=0}
s.byName={chest=s.links[1]}
configure(s,{a=true,b=true})
for i=0,120 do
    s.frames=i
    origin.X=origin.X+.025*i
    simulate(s,i==0 and 0 or 1/120)
end
assert(s.steps==182 and s.resets==2)
local a=s.sim[1].state
s.frames=s.frames+1
data.physicsAmplitude=1
simulate(s,0)
local x=s.links[2].simP.X
assert(math.abs(x)>1e-4)
for _,amplitude in ipairs({.4,3,.65}) do
    data.physicsAmplitude=amplitude
    s.frames=s.frames+1
    simulate(s,0)
    assert(s.resets==2 and math.abs(amplitude*x-s.links[2].simP.X)<1e-8)
    local base={X=0,Y=0,Z=math.sin(.2),W=math.cos(.2)}
    local solved={X=0,Y=0,Z=-math.sin(.5),W=-math.cos(.5)}
    scaleRotation(solved,base,amplitude,{},{})
    assert(math.abs(math.atan2(solved.Z,solved.W)-(.2+.3*amplitude))<1e-8)
end
configure(s,{a=true})
s.frames=s.frames+1
simulate(s,1/60)
assert(s.sim[1].state==a and s.resets==2 and s.links[3].simFrame~=s.frames)
configure(s,{a=true,b=true})
s.frames=s.frames+1
simulate(s,1/60)
assert(s.sim[1].state==a and s.resets==3 and s.links[3].simFrame==s.frames)
local steps=s.steps
data.physicsAmplitude=0
s.frames=s.frames+1
simulate(s,1/60)
assert(s.steps==steps and s.links[2].simFrame~=s.frames and s.links[3].simFrame~=s.frames)
data.physicsAmplitude=1
s.frames=s.frames+1
simulate(s,0)
assert(s.resets==5 and s.links[2].simFrame==s.frames)
print('PASS simultaneous rates, live amplitude changes, zero amplitude and per-profile switch history')
