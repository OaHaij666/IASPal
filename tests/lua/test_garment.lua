-- Drive the host boundary with the same bone indices and authored curves that
-- the SDK emits. No game modules or skin scripts are loaded.
local solver=dofile(arg[1] or 'tests/lua/reference/ias_solver.lua')
local function pose(x,z) return {x,0,z,0,0,0,1} end
local function bone(id,parent,x,z,rule,name,passive)
    return {id,parent,{x,0,z},{0,0,0,1},rule,name,passive}
end
local function joint(id) return {{id},.08,.2,-1,0,.015,{}} end
local function rule(kind,physical)
    local flat={{-90,0,0,0},{90,0,0,0}}
    return {target=3,physical=physical,inputs={{2,1,{0,0,0,1}}},mode=2,influence=1,
        axes={{1,1,1,{{-90,-90,0,0},{90,90,0,0}},kind,{{1,0,0},{1,0,0}}},
              {1,1,2,flat},{1,1,3,flat}}}
end
for _,kind in ipairs({0,1,2,3,4}) do
    for _,guided in ipairs({false,true}) do
        local d={count=4,poseVersion=2,poseChainOrder={},sources={1,2},chains={},cols={},
            rules={rule(kind,guided)},localBones={bone(3,1,0,-.1,1,'skirt'),bone(4,3,0,-.2,false,'hem')}}
        local input={pose(0,0),pose(0,0),pose(0,-.1),pose(0,-.3)}
        local s=solver.bindProfile(d,input,{},'cloth',{0,1,1,3},3)
        assert((s.root.garment~=nil)==guided)
        s.step(s,0)
        input[2][4],input[2][7]=math.sqrt(.5),math.sqrt(.5)
        s.step(s,1/60)
        assert(math.abs(s.written[3][4]-math.sqrt(.5))<1e-6)
        assert(math.abs(s.written[4][2]-.2)<1e-6)
    end
end
-- Legacy pose drivers may lie outside the sampled roots.
local old={count=3,sources={1},chains={},cols={},rules={rule(0)},
           localBones={bone(3,1,0,-.2,1,'skirt')}}
old.rules[1].target=nil
local driver={pose(0,0),pose(0,0),pose(0,-.2)}
local legacy=solver.bindProfile(old,driver,{})
legacy.step(legacy,0)
driver[2][4],driver[2][7]=.5,math.sqrt(.75)
legacy.step(legacy,1/60)
assert(math.abs(legacy.written[3][4]-.5)<1e-7)

local function strips(mode)
    local a={force={0,0,0},j={joint(1),joint(2),joint(3)}}
    local b={force={0,0,0},j={joint(4),joint(5),joint(6)}}
    local d={count=7,guards={{1,'rootA'},{4,'rootB'}},sources={1,4},chains={a,b},rules={},cols={},
        localBones={bone(2,1,0,-.2,false,'a'),bone(3,2,0,-.2,false,'b'),
                    bone(5,4,0,-.2,false,'c'),bone(6,5,0,-.2,false,'d'),
                    bone(7,6,0,-.04,false,'helper',true)}}
    if mode=='dynamic' then
        d.cols={{2,3,0,0,0,0,0,0,.065,0}}
        d.dynamic={{1,{5,6}}}
    elseif mode=='links' then
        d.links={{1,2,.65,.04,false,{}}}
        d.poseVersion,d.poseChainOrder=2,{1,2}
    elseif mode=='split' then
        a.segment_count=2
        d.cols={{1,1,.08,0,-.25,.08,0,-.25,.05,0}}
        a.j[2][7]={1}
        d.cols[2]={2,3,0,0,0,0,0,0,.02,0}
        d.dynamic={{2,{},{1}}}
    elseif mode=='shared' then
        a.shareKey,a.shareInputs,a.shareColliders=string.rep('a',64),{1},{}
    end
    local input={pose(0,0),pose(0,-.2),pose(0,-.4),pose(.05,0),
                 pose(.05,-.2),pose(.05,-.4),pose(.05,-.44)}
    return solver.bindProfile(d,input,{},mode,{0,1,2,0,4,5,6})
end
for _,mode in ipairs({'dynamic','links','split','shared'}) do
    local a,b=strips(mode),strips(mode)
    if mode=='split' then assert(a.root.contact and a.root.ordinary) end
    if mode=='dynamic' then assert(a.def.contactSolver) end
    if mode=='shared' then assert(a.def.shareable) end
    for t=0,90 do
        local scope={components=mode=='links',paired=mode=='shared',[string.rep('a',64)]=true}
        for _,s in ipairs({a,b}) do
            s.u.input[1][1]=.01*math.sin(t/5)
            s.step(s,1/60,scope)
            assert(s.resets==1)
            for _,n in ipairs({2,3,5,6,7}) do
                local v=s.written[n]
                assert(math.abs(v[1])<2 and math.abs(v[7])<=1.00001)
            end
            local x,y=s.written[6],s.written[7]
            assert(math.abs((x[1]-y[1])^2+(x[2]-y[2])^2+(x[3]-y[3])^2-.04^2)<1e-8)
        end
        for id,v in pairs(a.written) do
            for k=1,7 do assert(math.abs(v[k]-b.written[id][k])<1e-6) end
        end
    end
    a.previous=nil
    a.step(a,0)
    assert(a.resets==2)
end
print('PASS external and V2 pose drivers, guided curves, dynamic contacts, split clocks, passive and shared chains')
