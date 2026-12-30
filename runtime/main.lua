-- Single-player IAS avatar runtime. The generated profile contains data only.
local helpers=require('UEHelpers')
local function log(s) print("[IASPal] "..s.."\n") end
local function valid(o) return o and o:IsValid() end
-- Resolve relative registration entries against the manager's script, even
-- when Proton starts in the game root. Load each descriptor once per session.
local modsRoot=debug.getinfo(1,'S').source:gsub('\\','/'):match('^@(.*/)[^/]+/Scripts/main%.lua$')
local skins,skinIndex,avatar,solver={},1
local lastRegistry,descriptors=nil,{}
local function skinName(data)
    return data.skin and data.skin.name or data.directory
end
local function selectSkin(index)
    skinIndex=index
    avatar=skins[index]
    solver=avatar and #(avatar.profiles or {})>0 and require('ias_solver') or nil
end
local function refreshSkins()
    local shared=ModRef:GetSharedVariable('IASPalSkinPaths')
    if type(shared)~='string' then shared='' end
    if lastRegistry==shared then return end
    local found,seen={},{}
    local function add(data)
        if type(data)=='table' and data.directory and not seen[data.directory] then
            seen[data.directory]=true
            found[#found+1]=data
        end
    end
    for entry in shared:gmatch('[^|]+') do
        local folder=entry:match('^Mods/(IASPal_IAS%x+)/Scripts/avatar%.lua$')
        if folder and modsRoot then
            local path=modsRoot..folder..'/Scripts/avatar.lua'
            if not descriptors[path] then
                local ok,data=pcall(dofile,path)
                if ok then descriptors[path]=data else log('Skin load failed '..tostring(data)) end
            end
            add(descriptors[path])
        end
    end
    -- Legacy builds installed a single avatar next to this script.
    if shared=='' and modsRoot then
        local ok,data=pcall(require,'avatar')
        if ok then add(data) end
    end
    table.sort(found,function(a,b)
        if skinName(a)==skinName(b) then return a.directory<b.directory end
        return skinName(a)<skinName(b)
    end)
    local current=avatar and avatar.directory
    skins=found
    local index=1
    for i,data in ipairs(skins) do
        if data.directory==current then index=i end
    end
    selectSkin(index)
    lastRegistry=shared
    log(('Skin catalog %d'):format(#skins))
end
local function asset(path)
    local sys = StaticFindObject("/Script/Engine.Default__KismetSystemLibrary")
    local ref = sys:Conv_SoftObjPathToSoftObjRef(sys:MakeSoftObjectPath(path))
    return sys:LoadAsset_Blocking(ref)
end
local function v(x,y,z) return {X=x,Y=y,Z=z} end
local function add(a,b) return v(a.X+b.X,a.Y+b.Y,a.Z+b.Z) end
local function sub(a,b) return v(a.X-b.X,a.Y-b.Y,a.Z-b.Z) end
local function q(x,y,z,w) return {X=x,Y=y,Z=z,W=w} end
local function qnorm(a)
    local n=math.sqrt(a.X*a.X+a.Y*a.Y+a.Z*a.Z+a.W*a.W)
    if n<1e-8 then return q(0,0,0,1) end
    return q(a.X/n,a.Y/n,a.Z/n,a.W/n)
end
local function inv(a) return q(-a.X,-a.Y,-a.Z,a.W) end
-- Copy the fields of a reflected UE quaternion once. The output can alias an
-- input, which allows the pose and physics paths to reuse their work buffers.
local function product(out,a,b)
    local i,j,k,w=a.X,a.Y,a.Z,a.W
    local x,y,z,t=b.X,b.Y,b.Z,b.W
    local u,h,l,m=w*x+i*t+j*z-k*y,w*y-i*z+j*t+k*x,w*z+i*y-j*x+k*t,w*t-i*x-j*y-k*z
    local n=math.sqrt(u*u+h*h+l*l+m*m)
    if n<1e-8 then
        out.X,out.Y,out.Z,out.W=0,0,0,1
    else
        out.X,out.Y,out.Z,out.W=u/n,h/n,l/n,m/n
    end
    return out
end
local function mul(a,b) return product({},a,b) end
local function zeroVector() return v(0,0,0) end
local function composePoint(out,origin,r,p)
    local x,y,z,w=r.X,r.Y,r.Z,r.W
    local a,b,c=p.X,p.Y,p.Z
    local i,j,k=2*(y*c-z*b),2*(z*a-x*c),2*(x*b-y*a)
    out.X=origin.X+(a+w*i+y*k-z*j)
    out.Y=origin.Y+(b+w*j+z*i-x*k)
    out.Z=origin.Z+(c+w*k+x*j-y*i)
    return out
end
local zeroOrigin=zeroVector()
local function rotate(r,p) return composePoint({},zeroOrigin,r,p) end
local function transform(p,r) return {Translation=p,Rotation=r,Scale3D=v(1,1,1)} end
local function identity() return transform(v(0,0,0),q(0,0,0,1)) end
local function xyz(p) return ("%.1f,%.1f,%.1f"):format(p.X,p.Y,p.Z) end
local function rest(mesh, name, cache)
    if cache[name] then return cache[name] end
    local key=FName(name)
    local index=mesh:GetBoneIndex(key)
    assert(index>=0,"Missing bone "..name)
    local t=mesh:GetRefPoseTransform(index)
    local pos,rot=t.Translation,t.Rotation
    local parent=mesh:GetParentBone(key):ToString()
    local base=parent=="None" and identity() or rest(mesh,parent,cache)
    local p=add(base.Translation,rotate(base.Rotation,pos))
    local r=mul(base.Rotation,rot)
    cache[name]=transform(p,r)
    return cache[name]
end

local compensate=true
local function dot(a,b) return a.X*b.X+a.Y*b.Y+a.Z*b.Z end
local function length(a) return math.sqrt(dot(a,a)) end
local function scale(a,s) return v(a.X*s,a.Y*s,a.Z*s) end
local function cross(a,b) return v(a.Y*b.Z-a.Z*b.Y,a.Z*b.X-a.X*b.Z,a.X*b.Y-a.Y*b.X) end
local function clamp(x,lo,hi) return math.max(lo,math.min(hi,x)) end
local function unit(a)
    local d=length(a)
    if d>1e-6 then return scale(a,1/d) end
end
local function perpendicular(a,n) return sub(a,scale(n,dot(a,n))) end

-- Build a stable hand frame from the palm and three finger roots.  The frame
-- uses X across the palm, Y toward the middle finger and Z as the palm normal.
-- This lets a target rig keep a weapon-facing palm even when its wrist and
-- finger rest axes differ from Palworld's source skeleton.
local function quatFromBasis(xaxis,yaxis,zaxis)
    local m00,m01,m02=xaxis.X,yaxis.X,zaxis.X
    local m10,m11,m12=xaxis.Y,yaxis.Y,zaxis.Y
    local m20,m21,m22=xaxis.Z,yaxis.Z,zaxis.Z
    local tr=m00+m11+m22
    local x,y,z,w
    if tr>0 then
        local s=math.sqrt(tr+1)*2
        w=.25*s; x=(m21-m12)/s; y=(m02-m20)/s; z=(m10-m01)/s
    elseif m00>m11 and m00>m22 then
        local s=math.sqrt(1+m00-m11-m22)*2
        w=(m21-m12)/s; x=.25*s; y=(m01+m10)/s; z=(m02+m20)/s
    elseif m11>m22 then
        local s=math.sqrt(1-m00+m11-m22)*2
        w=(m02-m20)/s; x=(m01+m10)/s; y=.25*s; z=(m12+m21)/s
    else
        local s=math.sqrt(1-m00-m11+m22)*2
        w=(m10-m01)/s; x=(m02+m20)/s; y=(m12+m21)/s; z=.25*s
    end
    return qnorm(q(x,y,z,w))
end

local function handFrame(palm,middle,index,pinky)
    if not palm or not middle or not index or not pinky then return nil end
    local forward=unit(sub(middle,palm))
    local across=unit(sub(pinky,index))
    if not forward or not across then return nil end
    local normal=unit(cross(across,forward))
    if not normal then return nil end
    across=unit(cross(forward,normal))
    return quatFromBasis(across,forward,normal)
end

local function turn(a,b,limit)
    local x,y=unit(a),unit(b)
    if not x or not y then return q(0,0,0,1) end
    local d=clamp(dot(x,y),-1,1)
    if d>1-1e-12 then return q(0,0,0,1) end
    local axis=unit(cross(x,y)) or unit(cross(x,math.abs(x.X)<0.8 and v(1,0,0) or v(0,1,0)))
    local h=math.min(math.acos(d),limit or math.pi)*0.5
    local p=scale(axis,math.sin(h))
    return q(p.X,p.Y,p.Z,math.cos(h))
end

local function solve(chain,weight)
    local a,b,c=chain[1],chain[2],chain[3]
    local goal=c.live
    local before=length(sub(goal,c.p))
    if weight<=0 then return before,before end
    local upper,lower=chain.upper,chain.lower
    local far=upper+lower-0.001
    local near=math.abs(upper-lower)+0.001
    if far<=near then return before,before end
    local target=weight==1 and goal or add(c.p,scale(sub(goal,c.p),weight))
    -- A bounded rotation of the clavicle buys reach without scaling either arm.
    local shoulder=chain[4]
    if shoulder and length(sub(target,a.p))>far then
        local old,aim=sub(a.p,shoulder.p),sub(target,shoulder.p)
        local u,w=length(old),length(aim)
        if u*w>1e-6 then
            local beta=math.acos(clamp(dot(old,aim)/(u*w),-1,1))
            local required=math.acos(clamp((u*u+w*w-far*far)/(2*u*w),-1,1))
            local delta=turn(old,aim,clamp(beta-required,0,math.rad(15)))
            shoulder.r=mul(delta,shoulder.r)
            a.p=add(shoulder.p,rotate(delta,old))
            b.p=add(shoulder.p,rotate(delta,sub(b.p,shoulder.p)))
            c.p=add(shoulder.p,rotate(delta,sub(c.p,shoulder.p)))
            a.r,b.r=mul(delta,a.r),mul(delta,b.r)
        end
    end
    local direction=sub(target,a.p)
    local axis=unit(direction)
    if not axis then return before,length(sub(goal,c.p)) end
    local d=clamp(length(direction),near,far)
    local along=(d*d+upper*upper-lower*lower)/(2*d)
    local height=math.sqrt(math.max(0,upper*upper-along*along))
    -- Transport the bend plane of the observed elbow/knee. Near extension use
    -- the last stable direction, then a side-independent anatomical fallback.
    local srcAxis=unit(sub(c.live,a.live))
    local pole=srcAxis and perpendicular(sub(b.live,a.live),srcAxis)
    if pole and length(pole)>0.6 then
        pole=unit(perpendicular(rotate(turn(srcAxis,axis),pole),axis))
    else
        pole=nil
    end
    pole=pole or (chain.pole and unit(perpendicular(chain.pole,axis)))
        or unit(perpendicular(v(0,shoulder and -1 or 1,0),axis))
        or unit(perpendicular(v(1,0,0),axis))
    chain.pole=pole
    local k=add(a.p,add(scale(axis,along),scale(pole,height)))
    local endPos=add(a.p,scale(axis,d))
    local delta=turn(sub(b.p,a.p),sub(k,a.p))
    local hinge=turn(rotate(delta,sub(c.p,b.p)),sub(endPos,k))
    a.r=mul(delta,a.r)
    b.r=mul(hinge,mul(delta,b.r))
    -- Rebuild the positions using the target rig's original segment lengths.
    b.p=add(a.p,rotate(a.r,b.offset))
    c.p=add(b.p,rotate(b.r,c.offset))
    return before,length(sub(goal,c.p))
end

local function adjust(s,dt)
    local move=s.pawn.CharacterMovement
    local grounded=valid(move) and move:IsMovingOnGround()
    s.legWeight=clamp((s.legWeight or 0)+(grounded and dt/0.18 or -dt/0.14),0,1)
    for i,chain in ipairs(s.chains) do
        local weight=i<=2 and 1 or s.legWeight
        local pre,post
        if weight>0 then pre,post=solve(chain,compensate and weight or 0) end
        if weight>=0.999 then
            local j=i<=2 and 1 or 2
            local stats=s.stats[j]
            stats.n=stats.n+1
            stats.pre=stats.pre+pre
            stats.post=stats.post+post
        end
    end
end

local zero=v(0,0,0)
local one=q(0,0,0,1)
local function blend(a,b,t)
    local u=1-t
    if a.X*b.X+a.Y*b.Y+a.Z*b.Z+a.W*b.W<0 then t=-t end
    local x,y,z,w=u*a.X+t*b.X,u*a.Y+t*b.Y,u*a.Z+t*b.Z,u*a.W+t*b.W
    local n=1/math.sqrt(x*x+y*y+z*z+w*w)
    return q(x*n,y*n,z*n,w*n)
end
local map={root="root",boss="pelvis",hips="pelvis",spine1="spine_01",spine2="spine_02",
           chest="spine_03",neck="neck_01",head="head"}
for _,side in ipairs({"l","r"}) do
    for name,src in pairs({clavicle="clavicle",shoulder="upperarm",elbow="lowerarm",hand="hand",
        thigh="thigh",knee="calf",foot="foot",ball="ball"}) do
        map[side.."_"..name]=src.."_"..side
    end
    for _,finger in ipairs({"thumb","index","middle","ring","pinky"}) do
        for i=1,3 do map[side.."_"..finger.."_finger"..i]=finger.."_0"..i.."_"..side end
    end
end

local function bind(s)
    s.links,s.inputs,s.byName,s.chains={},{},{},{}
    local cache={}
    local n=s.byName
    for i,row in ipairs(avatar.bones) do
        local p,r=row.p,row.q
        local b={name=row.name,parent=s.links[row.parent],
                 ref=v(p[1],p[2],p[3]),bind=q(r[1],-r[2],-r[3],r[4]),correction=one}
        if not avatar.palettes and i<=(avatar.render_count or #avatar.bones) then
            b.key=FName(('j%03d'):format(i))
            assert(s.target:GetBoneIndex(b.key)==i,'wrong template index '..i)
        end
        b.offset=sub(b.ref,b.parent and b.parent.ref or zero)
        local source=map[b.name]
        if source and s.source:GetBoneIndex(FName(source))>=0 then
            if not s.inputs[source] then
                local tr=rest(s.source,source,cache)
                s.inputs[source]={key=FName(source),ref=tr.Translation,inv=inv(tr.Rotation)}
            end
            b.src=s.inputs[source]
        end
        n[b.name]=b
        s.links[i]=b
    end
    -- Correct the difference between the IAS A pose and Pal's T pose, before IK.
    for _,side in ipairs({'l_','r_'}) do
        local function get(part) return n[side..part] end
        for _,spec in ipairs({{'shoulder','elbow','hand','clavicle'},{'thigh','knee','foot'}}) do
            local a,b,c,d=get(spec[1]),get(spec[2]),get(spec[3]),spec[4] and get(spec[4])
            assert(a.src and b.src and c.src and b.parent==a and c.parent==b,'unsupported limb '..a.name)
            a.correction=turn(b.offset,sub(b.src.ref,a.src.ref))
            b.correction=turn(c.offset,sub(c.src.ref,b.src.ref))
            if d then
                -- Match both palm axes in the reference poses. Transfer the full
                -- hand rotation each frame, without deriving twist from curled fingers.
                local function palmFrame(source)
                    local function point(bone)
                        if source then return bone and bone.src and bone.src.ref end
                        return bone and bone.ref
                    end
                    return handFrame(point(c),point(get('middle_finger1')),
                            point(get('index_finger1')),point(get('pinky_finger1')))
                end
                local pal,ias=palmFrame(true),palmFrame(false)
                c.correction=pal and ias and mul(pal,inv(ias)) or b.correction
                for _,finger in ipairs(s.links) do
                    if finger.name:sub(1,2)==side and finger.name:find('_finger',1,true) then
                        finger.correction=c.correction
                    end
                end
                local twist=get('hand_twist')
                if twist then twist.twist=c end
            end
            s.chains[d and (side=='l_' and 1 or 2) or (side=='l_' and 3 or 4)]={a,b,c,d}
        end
    end
    -- Solve only the paths to the IK endpoints before bending the limbs.
    -- All other descendants can be evaluated once, after IK.
    for _,chain in ipairs(s.chains) do
        local b=chain[3]
        while b and not b.beforeIK do
            b.beforeIK=true
            b=b.parent
        end
        for i=1,3 do chain[i].src.needPosition=true end
        chain.upper,chain.lower=length(chain[2].offset),length(chain[3].offset)
    end
    s.pre,s.post,s.twists={},{},{}
    for _,b in ipairs(s.links) do
        if not b.parent or b.name=='boss' then
            b.rootOffset=sub(b.ref,b.src.ref)
            b.src.needPosition=true
        end
        b.pos,b.rot,b.final=zeroVector(),q(0,0,0,1),q(0,0,0,1)
        b.transform=transform(b.pos,b.final)
        b.sentP,b.sentR=zeroVector(),q(0,0,0,1)
        b.localP,b.localR=zeroVector(),q(0,0,0,1)
        local list=b.beforeIK and s.pre or s.post
        list[#list+1]=b
        if b.twist then s.twists[#s.twists+1]=b end
    end
    for _,src in pairs(s.inputs) do
        src.live,src.delta=zeroVector(),q(0,0,0,1)
    end
    s.none=FName('None')
    s.stats={{n=0,pre=0,post=0},{n=0,pre=0,post=0}}
    s.physicsEnabled=solver~=nil and not avatar.physicsOff
end

-- A poseable mesh can share its transforms only with meshes that use the
-- same local palette. Animation, IK and physics always use the global rig.
local function bindPalette(s,id,visual)
    local ids=assert(avatar.palettes[id],'unknown palette '..tostring(id))
    assert(#ids>0 and #ids<=239,'invalid palette size '..#ids)
    local keys={}
    for index,global in ipairs(ids) do
        local b=assert(s.links[global],'bad palette bone '..tostring(global))
        assert(global<=(avatar.render_count or #s.links) and not keys[b],'invalid palette entry '..global)
        local parent=avatar.bones[global].parent
        assert(parent==0 or (b.parent and keys[b.parent]),'missing palette ancestor for '..b.name)
        local key=FName(('j%03d'):format(index))
        assert(visual:GetBoneIndex(key)==index,'wrong palette '..id..' template index '..index)
        keys[b]=key
        b.writers=b.writers or {}
        b.writers[#b.writers+1]={target=visual,key=key}
    end
    for _,name in ipairs({'l_hand','head','l_foot'}) do
        assert(keys[s.byName[name]],'missing palette anchor '..name)
    end
    if not s.readback then s.readback=keys end
    s.leaders[id]=visual
    -- Some global bones belong only to unloaded parts. Do not stop at gaps.
    -- Rebuild in parent-first global order only when a new leader is loaded.
    s.render={}
    for _,b in ipairs(s.links) do
        if b.writers then s.render[#s.render+1]=b end
    end
    s.forcePose=true
end

-- Reduce only the common translation fed into the simulation. Every collider,
-- anchor and particle stays in the same translating frame. In particular we
-- never scale gravity, shrink a bone, or blend a contact back into a collider.
local function inertiaValue(a)
    if a.inertiaValue~=nil then return math.max(0,math.min(1,tonumber(a.inertiaValue) or .65)) end
    return a.inertiaMode==2 and .4 or a.inertiaMode==3 and 1 or .65
end
local function configurePhysics(s,selected)
    local previous={}
    for _,sim in ipairs(s.sim or {}) do previous[sim.definition]=sim.state end
    s.sim,s.samples,s.sharedPlan={},{},nil
    s.forcePose=true
    local samples={}
    for _,profile in ipairs(avatar.profiles) do
        if not profile.fid or selected[profile.fid] then
            local sim={ids={},input={},names={},definition=profile.definition,fid=profile.fid,parents=profile.parents}
            for _,row in ipairs(profile.ids) do
                local i,b=row[1],s.links[row[2]]
                if not samples[b] then
                    local sample={bone=b,input={}}
                    s.samples[#s.samples+1]=sample
                    samples[b]=sample
                end
                sim.ids[i],sim.names[b.name]=b,i
                sim.input[i]=samples[b].input
            end
            -- A change of gloves must not restart gravity on the hair.
            sim.state=previous[profile.definition]
            if sim.state then sim.state.u.input=sim.input end
            s.sim[#s.sim+1]=sim
        end
    end
    table.sort(s.sim,function(a,b) return (a.fid or '')<(b.fid or '') end)
    log(('bound %d bones, %d physics profiles'):format(#s.links,#s.sim))
end

-- Each skin remembers its own manual settings. Build the visible channel
-- list only when the outfit changes. Inactive variants have no say in a pose.
local function faceState(a)
    if not a.expressions then return end
    if a.faceState then return a.faceState end
    local d=a.expressions
    local g={keys={},byId={},time=0,phase=0,interval=3.8,duration=.16,eyes=d.automatic,idle=d.idle}
    local seen={}
    for _,c in ipairs(d.channels) do
        local sig=c.source_object and c.id or ('%.17g/%.17g/%.17g'):format(c.min,c.max,c.default)
        local same=seen[c.name] or {}
        seen[c.name]=same
        local k=same[sig]
        if not k then
            k={id=c.id,name=c.name,value=c.default,default=c.default,min=c.min,max=c.max,
               baseline=c.baseline or 0,scale=c.scale or 1,group=c.group,mode=c.mode,
               threshold=c.threshold,bias=c.eye_bias,source=c.source_object}
            k.mouth=c.name:lower():match('^mouth_[aiueo]$') and c.default==0 and c.min<=0 and c.max>=1
            if next(same) then
                for _,old in pairs(same) do old.distinct=true end
                k.distinct=true
            end
            same[sig]=k
            g.keys[#g.keys+1]=k
        end
        g.byId[c.id]=k
    end
    g.blink=g.byId[d.blink]
    a.faceState=g
    return g
end

local function visibleFace(a)
    local g=faceState(a)
    if not g then return end
    local selected={}
    for _,fid in pairs(a.chosen or {}) do selected[fid]=true end
    for _,k in ipairs(g.keys) do k.visible=false end
    for fid,ids in pairs(a.expressions.units) do
        if selected[fid] then
            for _,id in ipairs(ids) do g.byId[id].visible=true end
        end
    end
    g.visible,g.mouths={},{}
    for _,k in ipairs(g.keys) do
        if k.visible then
            g.visible[#g.visible+1]=k
            if k.mouth then g.mouths[#g.mouths+1]=k end
        end
    end
    g.hasBlink=g.blink and g.blink.visible
    return g
end

local function configureFace(s,selected)
    local g=visibleFace(avatar)
    if not g then return end
    s.face,s.movers=g,{}
    local factor=avatar.scale*100
    for i,row in ipairs(avatar.bones) do
        if row.expressions then
            local b=s.links[i]
            b.neutral=b.neutral or b.offset
            b.offset=b.neutral
            local moves={}
            for fid,shifts in pairs(row.expressions) do
                if selected[fid] then
                    for key,v in pairs(shifts) do
                        moves[#moves+1]={g.byId[key],factor*v[1],factor*v[2],factor*v[3]}
                    end
                end
            end
            if #moves>0 then
                b.offset=zeroVector()
                s.movers[#s.movers+1]={bone=b,moves=moves}
            end
        end
    end
end

local function animateFace(s,dt)
    local g=s.face
    if not g then return end
    local eye,lip,amount
    if g.hasBlink and g.eyes then
        g.phase=(g.phase+dt)%g.interval
        local k=g.blink
        if k.value==k.default and g.phase<g.duration then
            eye=k.default+(k.max-k.default)*math.sin(g.phase*math.pi/g.duration)
        end
    end
    if g.idle and #g.mouths>0 then
        g.time=g.time+dt
        local phase=g.time%2.7
        if phase<.6 then
            lip=g.mouths[1+math.floor(g.time/2.7)%#g.mouths]
            for _,k in ipairs(g.mouths) do if k.value~=0 then lip=nil end end
            amount=.06*math.sin(phase*math.pi/.6)^2
        end
    end
    local bias=0
    for _,k in ipairs(g.visible) do
        local v=(k==g.blink and eye) or (k==lip and amount) or k.value
        if k.mode=='BINARY' then v=v>=(k.threshold or .5) and 1 or 0 end
        k.weight=(v-k.baseline)/k.scale
        if k.bias then bias=math.max(bias,v*k.bias) end
    end
    if g.hasBlink and g.blink.value==g.blink.default and bias>0 then
        g.blink.weight=math.max(g.blink.weight,bias)
    end
    for _,row in ipairs(s.movers) do
        local b=row.bone
        local x,y,z=b.neutral.X,b.neutral.Y,b.neutral.Z
        for _,move in ipairs(row.moves) do
            local w=move[1].weight
            x,y,z=x+w*move[2],y+w*move[3],z+w*move[4]
        end
        b.offset.X,b.offset.Y,b.offset.Z=x,y,z
    end
end

-- Unsimulated children of a driven bone (including morph helpers) keep
-- this frame's animated local pose under the final simulated parent. These
-- writes must not leak back into the next input sample.
local function followSimulated(s)
    if not s.physicsEnabled or #s.sim==0 then return end
    local turn,inverse,offset={},{},zeroVector()
    for _,b in ipairs(s.links) do
        local parent=b.parent
        if parent and parent.simFrame==s.frames and b.simFrame~=s.frames and not b.src then
            local r=parent.final
            inverse.X,inverse.Y,inverse.Z,inverse.W=-r.X,-r.Y,-r.Z,r.W
            product(turn,parent.simR,inverse)
            offset.X,offset.Y,offset.Z=b.p.X-parent.p.X,b.p.Y-parent.p.Y,b.p.Z-parent.p.Z
            b.simP=b.simP or zeroVector()
            b.simR=b.simR or {}
            composePoint(b.simP,parent.simP,turn,offset)
            product(b.simR,turn,b.final)
            b.simFrame=s.frames
        end
    end
end

local function forward(list)
    for _,b in ipairs(list) do
        local parent=b.parent
        if b.src then
            b.live=b.src.live
            b.r=product(b.rot,b.src.delta,b.correction)
        else
            b.r=parent and parent.r or one
        end
        if b.rootOffset then
            b.p=composePoint(b.pos,b.live,b.r,b.rootOffset)
        else
            b.p=composePoint(b.pos,parent.p,parent.r,b.offset)
        end
    end
end

local function animate(s,dt)
    for _,src in pairs(s.inputs) do
        local t=s.source:GetSocketTransform(src.key,2)
        if src.needPosition then
            local p=t.Translation
            src.live.X,src.live.Y,src.live.Z=p.X,p.Y,p.Z
        end
        product(src.delta,t.Rotation,src.inv)
    end
    animateFace(s,dt)
    forward(s.pre)
    adjust(s,dt)
    forward(s.post)
    for _,b in ipairs(s.twists) do b.r=blend(b.parent.r,b.twist.r,.65) end
    for _,b in ipairs(s.links) do product(b.final,b.r,b.bind) end
end

-- Only load the shared manager's binary, never a path from a skin descriptor.
local nativePhysics
local function physicsModule()
    if nativePhysics~=nil then return nativePhysics end
    nativePhysics=false
    if not modsRoot or _VERSION~='Lua 5.4' or not package or not package.loadlib then return end
    local ok,api=pcall(function()
        local entry=assert(package.loadlib(modsRoot..'IASPal/Scripts/ias_physics.dll','luaopen_ias_physics'))
        local module=entry()
        assert(module.abi==1 and type(module.bind)=='function' and type(module.step)=='function',
               'incompatible IAS physics module')
        return module
    end)
    if ok then nativePhysics=api
    else log('Using Lua physics: '..tostring(api)) end
    return nativePhysics
end
local function stepNative(state,dt,scope)
    local ok,ticks,reset=pcall(nativePhysics.step,state.native,state.u.input,state.written,dt,not state.previous)
    if ok then
        state.previous,state.ticks=true,ticks
        if reset then state.resets=state.resets+1 end
        return
    end
    -- The Lua solver has not advanced alongside C++. Restart this profile
    -- from the current animation sample, leaving other garments untouched.
    log('Returning profile to Lua physics: '..tostring(ticks))
    state.native,state.previous,state.written=nil,nil,{}
    state.step=state.luaStep
    return state.step(state,dt,scope)
end

local function bindSimulation(sim)
    local d=sim.definition
    -- Run the reference validation and route selection once. A live garment,
    -- dynamic contact or linked strip must keep its whole simulation clock.
    local state=solver.bindProfile(d,sim.input,sim.names,sim.fid,sim.parents,d.resourceVersion)
    local api=physicsModule()
    if api and not (d.contactSolver or d.links or d.dynamic or state.root.garment or state.root.views) then
        local ok,handle,reason=pcall(api.bind,d)
        if ok and handle then
            state.native,state.luaStep,state.step=handle,state.step,stepNative
        else
            log('Using Lua physics for profile: '..tostring(ok and reason or handle))
        end
    end
    return state
end

-- bindProfile validates shared chains and may remove their share keys.
-- Plan sharing only after validation and rebuild when the outfit changes.
local function bindSimulations(s)
    local scope,nativeCount={},0
    for _,sim in ipairs(s.sim) do
        if not sim.state then
            sim.state=bindSimulation(sim)
        end
        local def=sim.definition
        if sim.state.native then
            nativeCount=nativeCount+1
        elseif def.links then
            if scope.linked then scope.components=true end
            scope.linked=true
        elseif def.shareable then
            for _,chain in ipairs(def.chains) do
                local key=chain.shareKey
                if key then
                    if scope[key]==nil then scope[key]=false
                    else scope[key],scope.paired=true,true end
                end
            end
        end
    end
    log(('Physics profiles: %d C++, %d Lua'):format(nativeCount,#s.sim-nativeCount))
    s.sharedPlan=(scope.paired or scope.components) and {__index=scope} or false
end

local function simulate(s,dt)
    if not s.physicsEnabled or #s.sim==0 then return end
    local t=s.source:GetSocketTransform(s.none,0)
    local r,p=t.Rotation,t.Translation
    local basis=q(r.X,r.Y,r.Z,r.W)
    local inverse=inv(basis)
    local origin=v(p.X,p.Y,p.Z)
    local factor=100*avatar.scale
    local reset=not s.origin or (origin.X-s.origin.X)^2+(origin.Y-s.origin.Y)^2+(origin.Z-s.origin.Z)^2>90000
    s.origin=origin
    local response=inertiaValue(avatar)
    local center=s.byName.chest or s.byName.hips or s.byName.root
    local anchor=composePoint({},origin,basis,center.p)
    -- Integrate only the change in the common frame. Switching the response
    -- while standing still must not teleport the solver or restart gravity.
    if reset then
        s.follow=zeroVector()
    elseif response~=1 then
        local prev,factor,follow=s.lastAnchor,1-response,s.follow
        follow.X=follow.X+(anchor.X-prev.X)*factor
        follow.Y=follow.Y+(anchor.Y-prev.Y)*factor
        follow.Z=follow.Z+(anchor.Z-prev.Z)*factor
    end
    s.lastAnchor=anchor
    local offset=sub(origin,s.follow)
    local point,rot=zeroVector(),q(0,0,0,1)
    for _,sample in ipairs(s.samples) do
        local b,out=sample.bone,sample.input
        composePoint(point,offset,basis,b.p)
        product(rot,basis,b.final)
        out[1],out[2],out[3]=-point.X/factor,point.Y/factor,point.Z/factor
        out[4],out[5],out[6],out[7]=rot.X,-rot.Y,-rot.Z,rot.W
    end
    -- Each Unit owns its time remainder, root discontinuity tests, local
    -- animation hierarchy and two display samples. Never feed back sent poses.
    if s.sharedPlan==nil then bindSimulations(s) end
    -- Never cache a solver sample or tick bucket between frames.
    local scope=s.sharedPlan and setmetatable({},s.sharedPlan)
    for _,sim in ipairs(s.sim) do
        local state=sim.state
        if reset then state.previous=nil end
        local before=state.resets
        state.step(state,dt,scope and
                   (sim.definition.shareable or sim.definition.links) and scope or nil)
        s.steps=s.steps+state.ticks
        s.resets=(s.resets or 0)+state.resets-before
        for i,o in pairs(state.written) do
            local b,a=sim.ids[i],sim.input[i]
            local x,y,z=o[1]-a[1],o[2]-a[2],o[3]-a[3]
            point.X,point.Y,point.Z=-x*factor,y*factor,z*factor
            local squared=dot(point,point)
            b.simP=b.simP or zeroVector()
            b.simR=b.simR or q(0,0,0,1)
            composePoint(b.simP,b.p,inverse,point)
            rot.X,rot.Y,rot.Z,rot.W=o[4],-o[5],-o[6],o[7]
            product(b.simR,inverse,rot)
            if not (squared<62500 and math.abs(b.simR.W)<=1.001) then
                error('solver diverged at '..b.name)
            end
            if squared>s.peak*s.peak then s.peak,s.peakBone=math.sqrt(squared),b.name end
            b.simFrame=s.frames
        end
    end
end

local function report(s)
    local function metric(t)
        if t.n==0 then return '-' end
        return ('%.2f->%.2f'):format(t.pre/t.n,t.post/t.n)
    end
    log(('frames=%d IK=%s wrists=%s ankles=%s physics=%s profileSteps=%d profileResets=%d inertia=%.2f physicsPeak=%.2fcm (%s)'):format(
        s.frames,tostring(compensate),metric(s.stats[1]),metric(s.stats[2]),
        tostring(s.physicsEnabled),s.steps,s.resets or 0,inertiaValue(avatar),s.peak,s.peakBone or '-'))
    s.stats={{n=0,pre=0,post=0},{n=0,pre=0,post=0}}
    s.peak,s.peakBone=0,nil
end

-- UE stores a local pose. Predict what a bone will inherit from its parent's
-- *committed* pose, so skipped movements cannot accumulate along a long chain.
-- 0.005 cm and ~0.005 degrees are absolute component-space tolerances.
local ui
local unitScale=v(1,1,1)
-- Projected rotations come from float poses. Their lengths can differ
-- from one by more than the dot-product tolerance. Compare the squared
-- chord between the nearest quaternion signs (4*sin(0.005 deg / 4)^2).
local function rotationChanged(a,b)
    local x,y,z,w=a.X,a.Y,a.Z,a.W
    local i,j,k,t=b.X,b.Y,b.Z,b.W
    if x*i+y*j+z*k+w*t<0 then i,j,k,t=-i,-j,-k,-t end
    x,y,z,w=x-i,y-j,z-k,w-t
    return x*x+y*y+z*z+w*w>1.90e-9
end
local function commit(s)
    local force=s.forcePose or s.lastPhysics~=s.physicsEnabled or s.frames%600==0
    local inverse,delta=q(0,0,0,1),zeroVector()
    for _,b in ipairs(s.render or s.links) do
        if not b.key and not b.writers then break end
        local parent=b.parent
        local simulated=s.physicsEnabled and b.simFrame==s.frames
        local p=simulated and b.simP or b.p
        local r=simulated and b.simR or b.final
        local pp=parent and parent.sentP or zero
        local pr=parent and parent.sentR or one
        local pos,rot=b.sentP,b.sentR
        local inherited=parent and parent.poseChanged
        if inherited and not force then
            composePoint(pos,pp,pr,b.localP)
            product(rot,pr,b.localR)
        end
        local x,y,z=p.X-pos.X,p.Y-pos.Y,p.Z-pos.Z
        b.poseChanged=inherited
        if force or x*x+y*y+z*z>0.000025 or rotationChanged(rot,r) then
            b.poseChanged=true
            local tr=b.transform
            tr.Translation,tr.Rotation,tr.Scale3D=p,r,unitScale
            if b.key then
                s.target:SetBoneTransformByName(b.key,tr,1)
            else
                for _,writer in ipairs(b.writers) do
                    writer.target:SetBoneTransformByName(writer.key,tr,1)
                end
            end
            pos.X,pos.Y,pos.Z=p.X,p.Y,p.Z
            rot.X,rot.Y,rot.Z,rot.W=r.X,r.Y,r.Z,r.W
            inverse.X,inverse.Y,inverse.Z,inverse.W=-pr.X,-pr.Y,-pr.Z,pr.W
            delta.X,delta.Y,delta.Z=p.X-pp.X,p.Y-pp.Y,p.Z-pp.Z
            composePoint(b.localP,zero,inverse,delta)
            product(b.localR,inverse,r)
        end
    end
    s.forcePose=false
    s.lastPhysics=s.physicsEnabled
end

local function pose(s)
    local now=s.clock:GetTimeSeconds(s.pawn)
    local dt=math.max(0,now-(s.last or now))
    s.last=now
    if dt==0 and s.frames>0 and not s.forcePose then return end
    animate(s,dt)
    local ok,why=pcall(simulate,s,dt)
    if not ok then
        log('Physics disabled: '..tostring(why))
        s.physicsEnabled=false
    end
    followSimulated(s)
    commit(s)
    s.frames=s.frames+1
    if s.frames==1 or s.frames==60 or s.frames%600==0 then
        for _,name in ipairs({'l_hand','head','l_foot'}) do
            local b=s.byName[name]
            local got=s.target:GetBoneLocationByName(s.readback and s.readback[b] or b.key,1)
            assert(length(sub(got,b.sentP))<.2,'readback '..name..' '..xyz(got)..' vs '..xyz(b.sentP))
        end
        if s.frames==60 then
            local n=s.byName
            log('Head '..xyz(n.head.p)..' foot '..xyz(n.l_foot.p)..' R hand '..xyz(n.r_hand.p)..' source '..xyz(n.r_hand.live))
        end
        report(s)
    end
end

local function resource(cache,name,directory)
    local path='/Game/'..(directory or avatar.directory)..'/'..name..'.'..name
    if valid(cache[path]) then return cache[path] end
    local obj=asset(path)
    assert(valid(obj),'missing '..path)
    cache[path]=obj
    return obj
end
-- These cooked permutations belong to the base game. Resolve them per effect
-- and bind only the generated avatar's slots, including legacy three-map rows.
local parents={
    cloth='/Game/Pal/Model/Character/Player/Outfit/SK_Player_Female_Outfit_Cloth001/v01/MI_Player_Female_Outfit_Cloth001_v01_M01',
    emissive='/Game/Pal/Model/Character/NPC/SK_NPC_Male_Reward_Paldex/MI_NPC_Male_Reward_Paldex_Glasses',
    masked='/Game/Others/Legendary_Forge/Materials/Master_materials/Master/M_Master_Props',
    glass='/Game/Pal/Material/Character/Common/MI_PalLitJewel',
    flow='/Game/Pal/Effect/Material/M_Cloud'
}
local function materialParent(cache,kind)
    local path=parents[kind]
    if not path then return nil end
    if valid(cache[path]) then return cache[path] end
    local ok,obj=pcall(asset,path..'.'..path:match('[^/]+$'))
    if not ok or not valid(obj) then return nil end
    cache[path]=obj
    return obj
end

local function bindMaterial(cache,mat,row,fx,directory)
    local function texture(param,name)
        if name then mat:SetTextureParameterValue(FName(param),resource(cache,name,directory)) end
    end
    local function scalar(param,value)
        mat:SetScalarParameterValue(FName(param),value)
    end
    local function color(param,rgb,alpha)
        mat:SetVectorParameterValue(FName(param),{R=rgb[1],G=rgb[2],B=rgb[3],A=alpha or 1})
    end
    if fx.kind=='flow' then
        texture('MainTex',fx.noise)
        texture('NoiseTex',fx.noise2 or fx.noise)
        color('Color1',fx.tint,fx.opacity)
        color('Color2',fx.tint2,fx.opacity)
        color('FresnelColor',fx.tint2,fx.opacity)
        scalar('ScrollingU_MainTex',fx.speed[1])
        scalar('ScrollingV_MainTex',fx.speed[2])
        scalar('ScrollingU_NoiseTex',fx.speed2[1])
        scalar('ScrollingV_NoiseTex',fx.speed2[2])
        scalar('MainAlpha',fx.opacity)
        scalar('NoiseAlpha',1)
        scalar('RGBMax',3)
        scalar('RGBMin',1)
        scalar('LightRadius',100000)
        return
    end
    if fx.kind=='masked' then
        texture('Color',row[1])
        texture('Normal',row[2])
        texture('AORM',row[3])
        texture('Opacity_Mask',fx.mask)
        texture('Emissive',fx.emission)
        -- The three consecutive s characters are part of the cooked parameter name.
        scalar('Emisssive_intensity',fx.strength or 0)
        return
    end
    texture('Base Texture',row[1])
    texture('Normal Map',row[2])
    texture('MetallicRoughnessOcclusionSpecularTexture',row[3])
    color('BaseColor',{1,1,1})
    scalar('Roughness Add',0.05)
    scalar('Occlusion Add',0)
    if fx.kind=='glass' then
        scalar('Jewel Opacity',fx.opacity)
        scalar('Jewel Refraction',1.03)
        scalar('Jewel Refract Color Rate',0)
        texture('Transparency Mask',fx.alpha)
    end
    if fx.emission then
        texture('Emissive Texture',fx.emission)
        scalar('Emissive Texture Intensity',fx.strength or 0)
    end
end

local function dress(cache,visual,unit)
    local slots=(unit and unit.slots) or avatar.slots or {}
    local directory=(unit and (unit.textures or unit.directory)) or avatar.directory
    for i,row in ipairs(slots) do
        local fx=row[4] or {kind='cloth'}
        local parent=materialParent(cache,fx.kind)
        if not valid(parent) then
            log('Material fallback to cloth for '..tostring(fx.kind))
            fx={kind='cloth'}
            parent=materialParent(cache,'cloth')
        end
        assert(valid(parent),'missing base material')
        local mat=visual:CreateDynamicMaterialInstance(i-1,parent,FName('None'))
        assert(valid(mat),'material slot '..i)
        bindMaterial(cache,mat,row,fx,directory)
    end
    log('Applied '..#slots..' materials')
end
-- Only persist scalar IDs across Lua reloads. Reacquire live components on
-- the game thread, and only restore the specific ones owned by this runtime.
local function rememberComponents(s)
    local entries={tostring(s.pawn:GetAddress())}
    for _,c in ipairs(s.originals) do
        if valid(c.obj) then entries[#entries+1]=c.id..'='..(c.hidden and '1' or '0') end
    end
    for _,row in ipairs(s.targets) do
        entries[#entries+1]=row.obj:GetAddress()..'=mesh'
    end
    ModRef:SetSharedVariable('IASPalComponents',table.concat(entries,'|'))
    ModRef:SetSharedVariable('IASPalTick',s.tick)
end

-- Pal can stream the final outfit after IAS has bound to a placeholder.
-- Track the four player slots even when empty. Other skeletal components
-- qualify only if the game actually assigns a player mesh to them.
local playerSlots={CharacterMesh0=true,HeadMesh=true,HairMesh=true,HairAttachAccessory=true}
local function scanOriginals(s,initial)
    local known,changed={},false
    for i=#s.originals,1,-1 do
        local item=s.originals[i]
        if valid(item.obj) then known[item.id]=true
        else table.remove(s.originals,i) changed=true end
    end
    local head=s.pawn:GetHeadMesh()
    local headId=valid(head) and head:GetAddress()
    local list=s.pawn:K2_GetComponentsByClass(StaticFindObject('/Script/Engine.SkeletalMeshComponent'))
    for i=1,#list do
        local c=list[i]:get()
        local id=valid(c) and c:GetAddress()
        if id and not known[id] then
            local name,mesh=c:GetFullName(),c:GetSkeletalMeshAsset()
            local assetName=valid(mesh) and mesh:GetFullName() or '-'
            if id==s.source:GetAddress() or id==headId or playerSlots[name:match('%.([^%.]+)$')]
                or assetName:find('/Character/Player/',1,true) then
                local hidden=c.bHiddenInGame
                s.originals[#s.originals+1]={obj=c,id=id,hidden=hidden}
                known[id],changed=true,true
                log(name..' hidden='..tostring(hidden)..' mesh='..assetName)
            end
        end
    end
    if changed and not initial then rememberComponents(s) end
end

-- Make-info changes can clear HiddenInGame without a possession change.
-- Only repair drift, never propagate it to the attached IAS components.
local function hideOriginals(s)
    if s.source.VisibilityBasedAnimTickOption~=0 then s.source.VisibilityBasedAnimTickOption=0 end
    for _,item in ipairs(s.originals) do
        if valid(item.obj) and not item.obj.bHiddenInGame then item.obj:SetHiddenInGame(true,false) end
    end
end

local function reclaimComponents(pawn)
    local old=ModRef:GetSharedVariable('IASPalComponents')
    if type(old)~='string' or old:match('^%d+')~=tostring(pawn:GetAddress()) then return end
    local owned={}
    for addr,value in old:gmatch('|(%d+)=(%w+)') do owned[addr]=value end
    local source=pawn:GetMainMesh()
    local tick=ModRef:GetSharedVariable('IASPalTick')
    local comps=pawn:K2_GetComponentsByClass(StaticFindObject('/Script/Engine.SkinnedMeshComponent'))
    local count=0
    for i=#comps,1,-1 do
        local c=comps[i]:get()
        local val=valid(c) and owned[tostring(c:GetAddress())]
        if val=='mesh' and c:IsA('/Script/Engine.PoseableMeshComponent') then
            c:SetVisibility(false,false)
            c:K2_DestroyComponent(pawn)
            count=count+1
        elseif val=='0' or val=='1' then
            c:SetHiddenInGame(val=='1',false)
            if tick~=nil and valid(source) and source:GetAddress()==c:GetAddress() then
                source.VisibilityBasedAnimTickOption=tick
            end
        end
    end
    ModRef:SetSharedVariable('IASPalComponents',nil)
    log('Recovered '..count..' old IAS meshes')
end

local active
local function restore()
    local s=active
    if not s then return end
    active=nil
    ModRef:SetSharedVariable('IASPalComponents',nil)
    if s.stats then report(s) end
    for _,item in ipairs(s.originals) do
        if valid(item.obj) then item.obj:SetHiddenInGame(item.hidden,false) end
    end
    if valid(s.source) and s.tick~=nil then s.source.VisibilityBasedAnimTickOption=s.tick end
    for i=#(s.targets or {}),1,-1 do
        local row=s.targets[i]
        if valid(row.obj) then
            row.obj:SetVisibility(false,false)
            row.obj:K2_DestroyComponent(s.pawn)
        end
    end
    log("Restored after "..s.frames.." updates")
end
local function updateUnitVisibility(s)
    local selected={}
    if avatar.units then
        for _,fid in pairs(avatar.chosen) do
            if fid~='hidden' then
                local render=avatar.shared_meshes and avatar.shared_meshes[fid] or fid
                selected[render]=true
                for _,extra in ipairs((avatar.followers or {})[fid] or {}) do
                    selected[extra]=true
                end
            end
        end
    else
        selected[avatar.directory]=true
    end
    local ids={}
    for fid in pairs(selected) do ids[#ids+1]=fid end
    table.sort(ids)
    -- Deduplicate only within this synchronous game-thread update. Once
    -- components are destroyed, UE can recycle an asset address and an old
    -- Lua wrapper may pass IsValid() for an entirely different object.
    local cache={}
    -- Keep each leader alive even when its own geometry is hidden. Load other
    -- parts only when selected, and never share poses across different palettes.
    local addedLeader=false
    for _,fid in ipairs(ids) do
        if not s.loaded[fid] then
            local unit=assert(s.units[fid],'missing variant '..fid)
            local mesh=resource(cache,'SK_Grid',unit.directory)
            local cls=StaticFindObject('/Script/Engine.PoseableMeshComponent')
            local visual=s.pawn:AddComponentByClass(cls,true,identity(),false)
            assert(valid(visual),'Cannot create poseable mesh '..fid)
            local row={id=fid,obj=visual}
            s.targets[#s.targets+1]=row
            visual:SetVisibility(false,false)
            visual:SetCollisionEnabled(0)
            visual:SetSkinnedAssetAndUpdate(mesh,true)
            assert(visual:K2_AttachToComponent(s.source,FName('None'),2,2,2,false),'Attach failed')
            if s.preview then visual:K2_SetRelativeLocation(v(70,0,0),false,{},true) end
            if s.leaders then
                local id=assert(unit.palette,'missing palette for '..fid)
                local leader=s.leaders[id]
                if leader then
                    visual:SetLeaderPoseComponent(leader,true,false)
                else
                    if not s.target then s.target=visual end
                    visual.VisibilityBasedAnimTickOption=0
                    if not s.links then bind(s) end
                    bindPalette(s,id,visual)
                    addedLeader=true
                end
            elseif not s.target then
                s.target=visual
                visual.VisibilityBasedAnimTickOption=0
            else
                visual:SetLeaderPoseComponent(s.target,true,false)
            end
            dress(cache,visual,unit)
            s.loaded[fid]=row
        end
    end
    assert(s.target,'No IAS mesh units')
    if not s.links then bind(s) end
    configurePhysics(s,selected)
    configureFace(s,selected)
    if addedLeader and s.frames>0 then pose(s) end
    rememberComponents(s)
    for _,row in ipairs(s.targets) do
        row.selected=selected[row.id] or false
        row.obj:SetVisibility(row.selected,false)
    end
end

-- Pal hands the controller to the mount. Keep the wardrobe bound to its
-- human rider, including during a skin switch or a Lua reload on the saddle.
local function player(o) return valid(o) and o:IsA('/Script/Pal.PalPlayerCharacter') end
local function fromController(pc,name)
    local obj=pc[name](pc)
    if player(obj) then return obj end
end
local riderPC,riderPawn
local function resolvePlayer(pc)
    if not valid(pc) then return end
    local controlled=pc.Pawn
    if not valid(controlled) then return end
    if player(controlled) then
        riderPC,riderPawn=pc,controlled
        return controlled,false
    end
    if not controlled:IsA('/Script/Pal.PalCharacter') then return end
    -- Both accessors are version-dependent. A missing accessor must never
    -- transfer a player's mesh to a Pal, or stop pose updates for that rider.
    local ok,pawn=pcall(fromController,pc,'GetDefaultPlayerCharacter')
    if not ok or not pawn then ok,pawn=pcall(fromController,pc,'GetRiderCharacter') end
    if ok and pawn then
        riderPC,riderPawn=pc,pawn
    elseif not valid(riderPC) or riderPC:GetAddress()~=pc:GetAddress() or not player(riderPawn) then
        return
    end
    return riderPawn,true
end

-- A passenger can remain the controlled Pawn. Check the rider component
-- as well, without requiring it in versions where only possession changes.
local function getRider(pawn)
    local cls=StaticFindObject('/Script/Pal.PalRiderComponent')
    if valid(cls) then return pawn:GetComponentByClass(cls) end
end
local function riding(component) return component:IsRiding() end
local function mounted(s,otherPawn)
    if otherPawn then return true end
    if valid(s.rider) then
        local ok,result=pcall(riding,s.rider)
        if ok then return result==true end
        s.rider=nil
    end
    return false
end
local function setMounted(s,value,changed)
    -- A mount may reset visibility after the unpossessed frame. Reassert
    -- it on the new possession.
    local transition=s.mounted~=value
    if not transition and not changed then return end
    s.mounted=value
    s.origin,s.forcePose=nil,true
    for _,row in ipairs(s.targets) do
        if valid(row.obj) then
            if row.obj.bHiddenInGame then row.obj:SetHiddenInGame(false,false) end
            row.obj:SetVisibility(row.selected,false)
        end
    end
    if transition then log(value and 'Rider retained' or 'Player control resumed') end
end

local function activate(preview)
    refreshSkins()
    assert(avatar,'No IAS skin descriptor loaded')
    local pc=helpers.GetPlayerController()
    local pawn,other=resolvePlayer(pc)
    assert(pawn,"Enter world first")
    local s={pc=pc,pawn=pawn,source=pawn:GetMainMesh(),frames=0,originals={},steps=0,peak=0,preview=preview,
             clock=StaticFindObject("/Script/Engine.Default__GameplayStatics")}
    assert(valid(s.source),"No source")
    local ok,rider=pcall(getRider,pawn)
    if ok then s.rider=rider end
    s.mounted=mounted(s,other)
    s.controlled=pc.Pawn:GetAddress()
    active=s
    log("Source "..s.source:GetFullName().." bones="..s.source:GetNumBones())
    if not preview then scanOriginals(s,true) end
    s.targets,s.loaded={},{}
    if avatar.palettes then s.leaders={} end
    s.units=avatar.units or {[avatar.directory]={directory=avatar.directory,slots=avatar.slots}}
    if not preview then s.tick=s.source.VisibilityBasedAnimTickOption end
    updateUnitVisibility(s)
    pose(s)
    if not preview then
        hideOriginals(s)
        s.nextScan=s.last+.25
    end
    log("Committed preview="..tostring(preview).." originals="..#s.originals)
end
local function guarded(fn)
    local ok,why=pcall(fn)
    if not ok then
        log("Stopped: "..tostring(why))
        local clean,err=pcall(restore)
        if not clean then log("Cleanup: "..tostring(err)) end
    end
end
local automatic,observed,previewOnBind=true,nil,false
local function rebind(s,reason)
    log('Waiting for player: '..reason)
    automatic,observed,previewOnBind=true,nil,s.preview
    restore()
end
ui=require('ias_window')

local function optionIndex(group)
    local first
    for i,option in ipairs(group.options or {}) do
        local match=true
        for src,fid in pairs(option.routes or {}) do
            if (avatar.chosen or {})[src]~=fid then match=false break end
        end
        if match then
            if group.id~='equipment' or option.id==(group.active or group.default) then return i end
            first=first or i
        end
    end
    return first
end

local faceLabels={eyes_closed='闭眼',smile='微笑',frown='皱眉',pain='痛苦'}
local function faceRows()
    local g=visibleFace(avatar)
    if not g or #g.visible==0 then return end
    local rows={}
    local function row(title,value,key,fraction)
        rows[#rows+1]={title=title,value=value,key=key,fraction=fraction}
    end
    if g.hasBlink then
        row('自动眨眼',g.eyes and '开' or '关','eyes')
        row('眨眼间隔',('%.1f 秒'):format(g.interval),'interval')
        row('眨眼时长',('%.2f 秒'):format(g.duration),'duration')
    end
    if #g.mouths>0 then row('待机口型',g.idle and '开' or '关','idle') end
    for _,k in ipairs(g.visible) do
        local name=faceLabels[k.name] or k.name
        if k.distinct then name=name..' · '..(k.source or k.id:sub(1,6)) end
        row(name,('%.2f'):format(k.value),k.id,(k.value-k.min)/(k.max-k.min))
    end
    return rows
end
local function faceAction(action)
    local g=visibleFace(avatar)
    if not g then return end
    local op,key,step=action[1],action[2],action[3]
    if op=='faceReset' then
        g.phase,g.time,g.interval,g.duration=0,0,3.8,.16
        g.eyes,g.idle=avatar.expressions.automatic,avatar.expressions.idle
        for _,k in ipairs(g.visible) do k.value=k.default end
    elseif op=='faceSet' then
        local k=g.byId[key]
        if not k or not k.visible then return end
        k.value=step and k.min+(k.max-k.min)*math.max(0,math.min(1,step)) or k.default
        if math.abs(k.value-k.default)<1e-8 then k.value=k.default end
        if k.group and k.group~='' and k.value~=k.default then
            for _,other in ipairs(g.visible) do
                if other~=k and other.group==k.group then other.value=other.default end
            end
        end
    elseif key=='eyes' or key=='idle' then
        g[key]=not g[key]
    elseif key=='interval' or key=='duration' then
        local interval,duration=g.interval,g.duration
        if key=='interval' then
            g.interval=step==0 and 3.8 or math.max(1,math.min(10,interval+step*.1))
        else
            g.duration=step==0 and .16 or math.max(.08,math.min(.5,duration+step*.01))
        end
        if g.phase<duration then g.phase=g.phase/duration*g.duration
        else g.phase=g.duration+(g.phase-duration)/(interval-duration)*(g.interval-g.duration) end
    end
    if active then active.forcePose=true end
end

local function uiModel()
    local groups={}
    for _,g in ipairs(avatar.options or {}) do
        local option=g.options[optionIndex(g)]
        groups[#groups+1]={title=g.label or g.id,value=option and (option.label or option.id) or '自定义'}
    end
    local name=skinName(avatar)
    for _,other in ipairs(skins) do
        if other~=avatar and skinName(other)==name then
            name=name..' · '..avatar.directory:sub(-4)
            break
        end
    end
    local preview=active and active.preview or false
    local sim=active and #active.sim>0 and solver~=nil
    return {index=skinIndex,total=#skins,name=name,groups=groups,face=faceRows(),
        mode=preview and '并排预览' or active and '已应用' or '原角色',
        inertia=math.floor(inertiaValue(avatar)*100+.5),ik=compensate,physics=sim and active.physicsEnabled,sim=sim,
        worn=active and not preview,preview=preview}
end

local function cycleOption(index,step)
    local group=(avatar.options or {})[index]
    if not group or #group.options==0 then return end
    local i=((optionIndex(group) or 1)-1+step)%#group.options+1
    local option=group.options[i]
    if group.id=='equipment' then group.active=option.id end
    for src,fid in pairs(option.routes or {}) do avatar.chosen[src]=fid end
    if active then updateUnitVisibility(active) end
    log(('Option %s -> %s'):format(group.label or group.id,option.label or option.id))
end

local function changeSkin(step)
    if #skins<2 then return end
    local wasActive,preview=active~=nil,active and active.preview
    restore()
    selectSkin((skinIndex-1+step)%#skins+1)
    log(('Selected skin %d/%d %s %s'):format(skinIndex,#skins,skinName(avatar),avatar.directory))
    if wasActive then activate(preview) end
end

-- Both native UMG and hotkeys dispatch on the game thread, with one refresh
-- after the new model state has been committed.
local function dispatch(action)
    local switch=action=='prevSkin' or action=='nextSkin'
    guarded(function()
        refreshSkins()
        if not avatar then log('No IAS skin installed') return end
        if switch then
            changeSkin(action=='prevSkin' and -1 or 1)
        elseif type(action)=='table' and (action[1]=='faceSet' or action[1]=='faceOption' or action[1]=='faceReset') then
            faceAction(action)
        elseif action=='ik' then
            if active then report(active);active.origin=nil end
            compensate=not compensate
            log('Compensation enabled='..tostring(compensate))
        elseif action=='inertia' then
            if active and solver and #active.sim>0 then
                avatar.inertiaMode=(avatar.inertiaMode or 1)%3+1
                avatar.inertiaValue=nil
                log('Translation inertia '..inertiaValue(avatar))
            end
        elseif type(action)=='table' and action[1]=='inertiaSet' then
            if active and solver and #active.sim>0 then
                local value=math.max(0,math.min(100,tonumber(action[2]) or 65))/100
                avatar.inertiaValue=value
                log('Translation inertia '..value)
            end
        elseif action=='physics' then
            if active and solver and #active.sim>0 then
                active.origin=nil
                active.physicsEnabled=not active.physicsEnabled
                avatar.physicsOff=not active.physicsEnabled
                log('Physics enabled='..tostring(active.physicsEnabled))
            end
        elseif action=='wear' or action=='preview' then
            local preview=action=='preview'
            local same=active and active.preview==preview
            restore()
            if not same then activate(preview) end
            automatic=false
        elseif action=='reset' then
            for _,g in ipairs(avatar.options or {}) do
                for _,o in ipairs(g.options or {}) do
                    if o.id==g.default then
                        if g.id=='equipment' then g.active=o.id end
                        for src,fid in pairs(o.routes or {}) do avatar.chosen[src]=fid end
                    end
                end
            end
            if active then updateUnitVisibility(active) end
            log('Reset differences')
        elseif type(action)=='table' and action[1]=='option' then
            cycleOption(action[2],action[3])
        end
    end)
    ui.refresh(switch or action=='reset')
end

local function showPanel()
    if ui.visible() then
        log('F4 close')
        return ui.close()
    end
    local pc=helpers.GetPlayerController()
    if not resolvePlayer(pc) then
        log('F4 ignored outside player world')
        return
    end
    refreshSkins()
    if not avatar then log('F4 no registered skin') return end
    log('F4 open')
    ui.open(pc,asset,log,uiModel,dispatch)
end
local function guardUI(fn)
    local ok,err=pcall(fn)
    if not ok then
        log('Panel error '..tostring(err))
        local clean,reason=pcall(ui.close)
        if not clean then log('Panel cleanup '..tostring(reason)) end
    end
end

RegisterKeyBind(Key.F4,function()
    ExecuteInGameThread(function() guardUI(showPanel) end)
end)
local function bindAction(key,action)
    RegisterKeyBind(key,function()
        ExecuteInGameThread(function() guardUI(function() dispatch(action) end) end)
    end)
end
bindAction(Key.F7,'nextSkin')
bindAction(Key.F11,{'option',1,1})
bindAction(Key.F8,'preview')
bindAction(Key.F9,'wear')
bindAction(Key.F10,'ik')
bindAction(Key.F5,'physics')

-- Hot reload drops local Lua handles but leaves the viewport and pawn alive.
-- Clean them up once, without touching another mod's widgets or components.
ExecuteInGameThread(function()
    guardUI(function() ui.recover(log) end)
    if ModRef:GetSharedVariable('IASPalComponents') then
        local pawn=resolvePlayer(helpers.GetPlayerController())
        if pawn then reclaimComponents(pawn) end
    end
end)

LoopInGameThreadAfterFrames(1,function()
    if ui.visible() then guardUI(ui.tick) end
    if not active then return end
    guarded(function()
        local s=active
        if not valid(s.pawn) or not valid(s.source) or not valid(s.target) or not valid(s.pc) then
            return rebind(s,'controller, character or mesh invalid')
        end
        if s.leaders then
            for _,leader in pairs(s.leaders) do
                if not valid(leader) then return rebind(s,'palette leader invalid') end
            end
        end
        local controlled=s.pc.Pawn
        local id=valid(controlled) and controlled:GetAddress() or nil
        local other=id~=s.pawn:GetAddress()
        local changed=id~=s.controlled
        if not id then
            -- UnPossess and Possess need not run on the same game frame.
            local now=s.clock:GetTimeSeconds(s.pawn)
            s.detached=s.detached or now
            if now-s.detached>1 then return rebind(s,'controller unpossessed') end
        else
            s.detached=nil
            if other and changed then
                local pawn=resolvePlayer(s.pc)
                if not pawn or pawn:GetAddress()~=s.pawn:GetAddress() then
                    return rebind(s,'player changed')
                end
            end
        end
        s.controlled=id
        setMounted(s,mounted(s,other),changed)
        if not s.preview then
            if changed or s.last>=s.nextScan then
                local main=s.pawn:GetMainMesh()
                if valid(main) and main:GetAddress()~=s.source:GetAddress() then
                    return rebind(s,'player mesh replaced')
                end
                scanOriginals(s)
                s.nextScan=s.last+.25
            end
            hideOriginals(s)
        end
        pose(s)
    end)
end)
log("Ready. F4 panel, F7 skin, F11 difference, F8 preview, F9 replace, F10 compensation, F5 physics.")

-- Keep the observer alive across respawns and world reloads. Explicit
-- F8/F9 removal and failed activations must not trigger a retry loop.
LoopAsync(1500,function()
    if not automatic then return false end
    ExecuteInGameThread(function()
        if not automatic or active then return end
        refreshSkins()
        if not avatar then return end
        local pawn=resolvePlayer(helpers.GetPlayerController())
        if pawn and pawn:GetFullName():find('/Maps/MainWorld',1,true) then
            if observed==pawn:GetAddress() then
                automatic=false
                guarded(function() activate(previewOnBind) end)
                guardUI(ui.refresh)
            else observed=pawn:GetAddress() end
        else observed=nil end
    end)
    return false
end)
