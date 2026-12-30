-- Run with the matching PUC Lua 5.4 runner. Optional arguments after the
-- module are trusted local avatar.lua files, including all inactive variants.
local root=debug.getinfo(1,'S').source:sub(2):gsub('\\','/'):match('^(.*)tests/lua/test_native.lua$')
local api=assert(package.loadlib(arg[1],'luaopen_ias_physics'))()
assert(api.abi==1)
local reference=dofile(root..'runtime/ias_solver.lua')
local f=assert(io.open(root..'runtime/main.lua','rb'))
local text=f:read('a')
f:close()
local prefix=text:sub(1,assert(text:find('local function report%('))-1)
local env=setmetatable({require=function() return {} end,print=function() end},{__index=_G})
local init=assert(load(prefix..[[
return function(lib)
    nativePhysics,solver=lib,reference
    return function(d,input,parents,names,fid)
        return bindSimulation{definition=d,input=input,parents=parents,names=names or {},fid=fid}
    end
end]],'@manager','t',env))()
env.reference=reference
local bind=init(api)
local function clone(x)
    if type(x)~='table' then return x end
    local y={}
    for k,v in pairs(x) do y[k]=clone(v) end
    return y
end
local function point(x,z) return {x,0,z,0,0,0,1} end
local function bone(id,parent,x,z) return {id,parent,{x,0,z},{0,0,0,1},false,'bone'..id} end
local function joint(id) return {{id},.08,.2,.5,math.sqrt(.75),.012,{}} end
local function chain()
    return {count=3,sources={1},rules={},localBones={bone(2,1,0,-.2),bone(3,2,0,-.2)},
        cols={{1,1,.04,0,-.22,.04,0,-.22,.055,0}},chains={
        {force={0,.0001,-.0005},bend=true,j={joint(1),joint(2),joint(3)}}}},
        {point(0,0),point(0,-.2),point(0,-.4)}
end
local checked,maxError=0,0
local function compare(d,input,parents,expect,names,fid)
    local s=bind(clone(d),input,parents,names,fid)
    local lua=reference.bindProfile(clone(d),input,names or {},fid,parents,d.resourceVersion)
    assert((s.native~=nil)==expect,'wrong backend for '..tostring(fid))
    local rates={1/30,1/60,1/144,1/120,1/60,1/100,1/240}
    for frame=0,200 do
        local dt=rates[frame%#rates+1]
        if frame==0 or frame==52 then dt=0 end
        if frame==83 then s.previous,lua.previous=nil,nil end
        if frame==177 then dt=.35 end
        if frame==104 then
            input=clone(input)
            lua.u.input,s.u.input=input,input
        end
        for _,id in ipairs(d.sources) do
            local p=input[id]
            p[1]=p[1]+.008*math.sin(frame*.08)+(frame==124 and 3.5 or 0)
            local angle=.13*math.sin(frame*.1+id*.07)
            p[6],p[7]=math.sin(angle),math.cos(angle)
            p[4],p[5]=0,0
            if frame%19==1 then p[6],p[7]=-p[6],-p[7] end
        end
        lua:step(dt)
        s:step(dt)
        assert((s.native~=nil)==expect,'unexpected fallback')
        assert(s.ticks==lua.ticks and s.resets==lua.resets,'clock mismatch')
        for id,row in pairs(lua.written) do
            for j=1,7 do
                local err=math.abs(s.written[id][j]-row[j])
                assert(err<1.e-8, ('%s frame %d node %d component %d error %.12g'):format(tostring(fid),frame,id,j,err))
                maxError=math.max(err,maxError)
                checked=checked+1
            end
        end
        for id in pairs(s.written) do assert(lua.written[id]) end
    end
end

for _,limit in ipairs({false,'HINGE','ELLIPSE'}) do
    local d,input=chain()
    local j=d.chains[1].j[2]
    j[7]={1,2,3,4}
    d.cols[2]={1,1,.02,.03,-.3,.02,.03,-.1,.036,1}
    d.cols[3]={1,1,.09,0,0,-1,0,0,0,2}
    d.cols[4]={1,1,0,0,-.2,0,0,-.2,.18,0,true}
    j[8],j[9],j[10]=0,0,-1
    if limit then
        j[11],j[12],j[13],j[14],j[15],j[16]=limit,.52,.23,1,0,0
    end
    compare(d,input,nil,true)
end
do
    local d,input=chain()
    d.fixed_dt=1/120
    d.nested=true
    d.count=6
    d.localBones[3]=bone(4,3,.06,-.1)
    d.localBones[4]=bone(5,4,0,-.1)
    d.localBones[5]=bone(6,5,.01,-.1)
    d.localBones[5][7]=true
    d.chains[2]={force={.0001,0,0},attach=3,root_swing=true,j={joint(4),joint(5)}}
    input[4],input[5],input[6]=point(.06,-.5),point(.06,-.6),point(.07,-.7)
    compare(d,input,nil,true)
end
for kind=0,4 do
    local d,input=chain()
    d.chains={}
    d.poseVersion,d.poseChainOrder=2,{}
    d.count=4
    input[4]=point(0,0)
    d.sources={1,4}
    d.localBones[1][5]=1
    local pts={{-90,-80,0,0},{90,70,0,0}}
    local slopes={{.5,0,0},{.8,0,0}}
    local flat={{-90,0,0,0},{90,0,0,0}}
    d.rules={{target=2,mode=3,influence=.65,inputs={{4,1,{0,0,0,1}},{1,4,{0,0,0,1}}},
        axes={{1,1,1,flat},{1,1,2,flat},{1,.5,3,pts,kind,slopes}}}}
    compare(d,clone(input),{0,1,2,0},true)
    d.rules[1].physical=true
    compare(d,clone(input),{0,1,2,0},false)
end
do
    -- Shareable ordinary chains must retain the Lua host so duplicate units
    -- can exchange their animation samples through the shared scope.
    local d,input=chain()
    d.shareable=true
    d.chains[1].shareKey=string.rep('s',64)
    d.chains[1].shareInputs={1}
    d.chains[1].shareColliders={}
    compare(d,input,nil,false)
end
do
    local d,input=chain()
    d.chains[1].segment_count=1
    d.chains[1].j[2][7]={1}
    compare(d,input,nil,false)
    assert(not api.bind(d))
    d.chains[1].segment_count=nil
    d.chains[1].j[2][1][1]=9000
    assert(not api.bind(d),'untrusted joint index')
    d.chains[1].j[2][1][1]=2
    local h=assert(api.bind(d))
    assert(not pcall(api.step,h,{}, {},1/60,true))
    assert(not pcall(api.step,h,input,{},-1,true))
    local lua=init(false)(clone(d),input)
    assert(not lua.native)
    lua:step(0)
    local bad=init({bind=api.bind,step=function() error('injected') end})(clone(d),input)
    assert(bad.native)
    bad:step(0)
    assert(not bad.native and bad.written[3] and bad.resets==1)
    init(api)
end
-- A 120 Hz native strand and a 60 Hz swept strand share a moving parent.
-- Replace the second part mid-flight, checking that the first keeps both
-- interpolation samples and its fractional time across the wardrobe change.
local function wardrobe(backend)
    local simple=chain()
    simple.fixed_dt=1/120
    local swept=chain()
    swept.chains[1].segment_count=2
    swept.chains[1].j[2][7]={1}
    local data={scale=1,profiles={
        {fid='a',ids={{1,1},{2,2},{3,3}},definition=simple},
        {fid='b',ids={{1,1},{2,4},{3,5}},definition=swept}}}
    local setup=assert(load(prefix..[[
return function(data,lib)
    avatar,nativePhysics,solver=data,lib,reference
    return configurePhysics,simulate
end]],'@manager','t',env))()
    local configure,simulate=setup(data,backend)
    local q={X=0,Y=0,Z=0,W=1}
    local origin={X=100000,Y=75200,Z=0}
    local function node(name,z) return {p={X=0,Y=0,Z=z},final=q,name=name} end
    local s={source={GetSocketTransform=function() return {Translation=origin,Rotation=q} end},
        links={node('chest',120),node('a1',100),node('a2',80),node('b1',100),node('b2',80)},
        byName={},steps=0,peak=0,physicsEnabled=true}
    s.byName.chest=s.links[1]
    configure(s,{a=true,b=true})
    local first
    return function(frame)
        if frame==31 then configure(s,{a=true}) end
        if frame==55 then configure(s,{a=true,b=true}) end
        if frame==67 then data.physicsAmplitude=.35 end
        origin.X=100000+math.sin(frame*.14)*25
        s.frames=frame
        simulate(s,1/90)
        first=first or s.sim[1].state
        assert(first==s.sim[1].state and (first.native~=nil)==(backend~=false))
        if s.sim[2] then assert(not s.sim[2].state.native) end
        return s
    end
end
do
    local allLua,mixed=wardrobe(false),wardrobe(api)
    for i=0,100 do
        local a,b=allLua(i),mixed(i)
        assert(a.steps==b.steps and a.resets==b.resets)
        for j=2,5 do
            local x,y=a.links[j],b.links[j]
            assert(x.simFrame==y.simFrame)
            for _,key in ipairs({'X','Y','Z','W'}) do
                if key~='W' then assert(math.abs(x.simP[key]-y.simP[key])<1.e-8) end
                assert(math.abs(x.simR[key]-y.simR[key])<1.e-8)
            end
        end
    end
end
for i=2,#arg do
    local a=dofile(arg[i])
    for _,p in ipairs(a.profiles) do
        local input,names={},{}
        for _,r in ipairs(p.ids) do
            local b=a.bones[r[2]]
            names[b.name]=r[1]
            local factor=100*a.scale
            input[r[1]]={-b.p[1]/factor,b.p[2]/factor,b.p[3]/factor,table.unpack(b.q)}
        end
        compare(p.definition,input,p.parents,true,names,p.fid)
    end
    print(a.skin.name,#a.profiles)
end
print(('PASS IAS C++/Lua clocks, constraints, drivers, reset and fallback, %d components, max error %.3g'):format(checked,maxError))
