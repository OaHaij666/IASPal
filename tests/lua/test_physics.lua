-- luajit test_physics.lua <manager Scripts> [skin Scripts]
package.path=assert(arg[1],'expected generated Scripts directory')..'/?.lua;'..package.path
local profile=dofile((arg[2] or arg[1])..'/avatar.lua')
local solver=require('ias_solver')
local scale=100*profile.scale
local function dist(a,b)
    return math.sqrt((a[1]-b[1])^2+(a[2]-b[2])^2+(a[3]-b[3])^2)
end
local chains=0
local active=0
for _,def in ipairs(profile.profiles) do
    local obj=solver.new({def.definition})
    local ids={}
    for _,row in ipairs(def.ids) do ids[row[1]]=profile.bones[row[2]] end
    local peak,name,residual=0,'-',0
    for frame=0,300 do
        local poses={}
        local dx=frame<150 and 0 or .3*math.sin((frame-150)*.08)
        for i,b in pairs(ids) do
            poses[i]={-b.p[1]/scale+dx,b.p[2]/scale,b.p[3]/scale,b.q[1],b.q[2],b.q[3],b.q[4]}
        end
        local override=solver.step(obj,poses,frame==0 or frame==300)
        for i,p in pairs(override) do
            local delta=dist(p,poses[i])*scale
            assert(delta<250 and math.abs(p[4]^2+p[5]^2+p[6]^2+p[7]^2-1)<.001)
            if frame==300 then assert(delta<.001,'reset error') end
            if delta>peak then peak,name=delta,ids[i].name end
        end
        for _,ch in ipairs(def.definition.chains) do
            local prev
            for _,j in ipairs(ch.j) do
                local i=j[1][1]
                if prev then
                    local diff=dist(override[i] or poses[i],override[prev] or poses[prev])-dist(poses[i],poses[prev])
                    residual=math.max(residual,math.abs(diff)*scale)
                end
                prev=i
            end
        end
        if frame==149 then print('stationary',name,peak) end
    end
    print('in motion',name,peak,'max length error (cm)',residual)
    assert(residual<.001,'chain length changed')
    chains=chains+#def.definition.chains
    if peak>.01 then active=active+1 end
end
assert(active==#profile.profiles)
print('chains',chains)
