-- luajit test_palettes.lua [path/to/ias_solver.lua]
-- Run the real registration, F9/F11, pose and cleanup paths against synthetic
-- components. Palette 2 loads first and deliberately omits global bone 3.
local function yes() return true end
local function noop() end
local function pass(_,x) return x end
local function key(i) return ('j%03d'):format(i) end
local f=assert(io.open('runtime/main.lua','rb'))
local code=f:read('*a')
f:close()

local function run(multi,bad,physics,swap,ride)
    local data={directory='IAS01',bones={},units={},profiles={},chosen={a='a',b='b'}}
    local poses,srcIndex,ids={},{},{}
    local function bone(name,parent,x,z,source)
        local i=#data.bones+1
        data.bones[i]={name=name,parent=parent,p={x,0,z},q={0,0,0,1}}
        ids[name]=i
        if source then
            poses[i]={Translation={X=x,Y=0,Z=z},Rotation={X=0,Y=0,Z=0,W=1}}
            srcIndex[source]=i
        end
        return i
    end
    bone('root',0,0,0,'root')
    bone('hips',1,0,80,'pelvis')
    bone('skirt',2,4,52)
    bone('head',2,0,165,'head')
    for _,side in ipairs({'l','r'}) do
        local d=side=='l' and -1 or 1
        local clavicle=bone(side..'_clavicle',2,d*10,130,'clavicle_'..side)
        local arm=bone(side..'_shoulder',clavicle,d*20,130,'upperarm_'..side)
        local elbow=bone(side..'_elbow',arm,d*40,129,'lowerarm_'..side)
        bone(side..'_hand',elbow,d*60,130,'hand_'..side)
        local thigh=bone(side..'_thigh',2,d*10,80,'thigh_'..side)
        local knee=bone(side..'_knee',thigh,d*10,40,'calf_'..side)
        bone(side..'_foot',knee,d*10,0,'foot_'..side)
    end
    if multi then
        for i=19,245 do bone('extra_'..i,2,i,50) end
        local p1,p2={},{}
        for i=1,245 do
            if i<=239 then p1[#p1+1]=i end
            if i~=3 and (i<=18 or i>239) then p2[#p2+1]=i end
        end
        data.palettes={p1,p2}
    end
    data.render_count=#data.bones
    bone('physics_only',2,13,50)
    for _,name in ipairs({'a','b','c','d'}) do
        data.units[name]={directory=name,palette=multi and (name<'c' and 2 or 1) or nil}
    end
    data.units.extra={directory='extra',palette=multi and 1 or nil}
    data.followers={c={'extra'}}
    data.shared_meshes={alias='b'}
    data.units.a.slots={{'base','normal','packed'},
        {'base','normal','mask',{kind='masked',mask='cutout',emission='glow',strength=3}},
        {'base','normal','mask',{kind='glass',opacity=.6}},
        {'base','normal','mask',{kind='flow',noise='noise',speed={.03,.2},speed2={0,.1},
            tint={1,1,1},tint2={1,.5,1},opacity=.4}}}
    local applied={}
    data.options={{id='part',options={
        {id='initial',routes={a='a',b='b'}},
        {id='alternate',routes={a='c',b='d'}},
        {id='combined',routes={a='alias',b='d'}}
    }}}
    local read,send
    local ui={refresh=noop,visible=function() return read~=nil end,recover=noop,tick=noop,
        open=function(_,_,_,m,d) read,send=m,d end,close=function() read,send=nil,nil end}
    if physics then
        data.scale=1
        local j={{1},.1,.2,-1,0,.01,{}}
        local tip={{2},.1,.2,-1,0,.01,{}}
        data.profiles={{ids={{1,2},{2,3}},definition={count=2,rules={},sources={1},
            cols={},localBones={{2,1,{-.04,0,-.28},{0,0,0,1},false,'skirt'}},
            chains={{force={0,0,0},j={j,tip}}}}}}
        srcIndex.None=1
    end
    local now,keys,objects,logs,callback=1,{},{},{}
    local source={IsValid=yes,GetFullName=function() return 'source' end,GetAddress=function() return 2 end,
        GetNumBones=function() return #data.bones end,
        GetBoneIndex=function(_,name) return srcIndex[name] or -1 end,
        GetParentBone=function() return {ToString=function() return 'None' end} end,
        GetRefPoseTransform=function(_,i) return poses[i] end,
        GetSocketTransform=function(_,name) return poses[srcIndex[name]] end}
    local pawn={IsValid=yes,IsA=yes,GetAddress=function() return 1 end,
        GetMainMesh=function() return source end,GetHeadMesh=noop,
        K2_GetComponentsByClass=function() return {} end}
    function pawn:AddComponentByClass()
        local i=#objects+1
        local obj={count=0,validated=0,writes={},reads={},
            IsValid=function(self) return not self.destroyed end,
            GetAddress=function() return i+2 end, SetCollisionEnabled=noop,
            K2_SetRelativeLocation=noop,K2_AttachToComponent=yes,K2_DestroyComponent=function(self) self.destroyed=true end,
            SetVisibility=function(self,v) self.visible=v end,
            SetSkinnedAssetAndUpdate=function(self,mesh) self.mesh=mesh end,
            SetLeaderPoseComponent=function(self,leader) self.leader=leader end}
        function obj:CreateDynamicMaterialInstance(i,parent)
            local values={parent=parent}
            applied[i]=values
            local function save(_,k,v) values[k]=v end
            return {IsValid=yes,SetScalarParameterValue=save,
                    SetVectorParameterValue=save,SetTextureParameterValue=save}
        end
        function obj:GetBoneIndex(name)
            self.validated=self.validated+1
            local n=tonumber(name:match('^j(%d%d%d)$'))
            assert(n and n>0 and n<=239)
            if bad and i==3 and n==3 then return -1 end
            return n
        end
        function obj:SetBoneTransformByName(name,tr,space)
            assert(not self.leader and space==1)
            local p=tr.Translation
            self.writes[name]={X=p.X,Y=p.Y,Z=p.Z,W=tr.Rotation.W}
            self.count=self.count+1
        end
        function obj:GetBoneLocationByName(name,space)
            assert((i==1 or (physics or swap) and not self.leader) and space==1)
            self.reads[#self.reads+1]=name
            return assert(self.writes[name])
        end
        objects[i]=obj
        return obj
    end
    local pc={IsValid=yes,Pawn=pawn,GetAddress=function() return 8 end}
    local registry,other
    if swap then
        registry='Mods/IASPal_IAS01/Scripts/avatar.lua|Mods/IASPal_IAS02/Scripts/avatar.lua'
        other={directory='IAS02',profiles={},bones=data.bones,render_count=data.render_count,
            slots={{'base','normal','packed'}}}
    end
    local assets,loads={},{}
    local function loadAsset(_,path)
        loads[path]=(loads[path] or 0)+1
        local obj={IsValid=yes,path=path}
        assets[#assets+1]=obj
        return obj
    end
    local system={MakeSoftObjectPath=pass,Conv_SoftObjPathToSoftObjRef=pass,
        LoadAsset_Blocking=loadAsset,GetTimeSeconds=function() return now end}
    local shared={}
    local env=setmetatable({
        FName=function(s) return s end, StaticFindObject=function() return system end,
        Key=setmetatable({},{__index=function(_,k) return k end}),
        RegisterKeyBind=function(k,fn) keys[k]=fn end,
        ExecuteInGameThread=function(fn) fn() end,LoopAsync=noop,
        LoopInGameThreadAfterFrames=function(_,fn) callback=fn end,
        ModRef={GetSharedVariable=function(_,k) if k=='IASPalSkinPaths' then return registry end return shared[k] end,
            SetSharedVariable=function(_,k,v) shared[k]=v end},
        dofile=function(path)
            if path:find('IAS01/',1,true) then return data end
            assert(path:find('IAS02/',1,true))
            return other
        end,
        print=function(msg) logs[#logs+1]=msg end,
        require=function(name)
            if name=='UEHelpers' then return {GetPlayerController=function() return pc end} end
            if name=='ias_window' then return ui end
            if name=='ias_solver' then return physics end
            if name=='avatar' then return data end
            error(name)
        end,
    },{__index=_G})
    local observe,component,mount
    local scans,parts=0,{}
    local function addPart(id,name,hidden,mesh)
        local part={bHiddenInGame=hidden,asset=mesh,writes=0,
            IsValid=function(self) return not self.destroyed end,
            GetAddress=function() return id end,GetFullName=function() return 'Player.'..name end,
            GetSkeletalMeshAsset=function(self) return self.asset end,
            SetHiddenInGame=function(self,v,children)
                assert(not self.destroyed and children==false)
                self.bHiddenInGame,self.writes=v,self.writes+1
            end}
        parts[#parts+1]={get=function() return part end}
        return part
    end
    local accessory,hair,weapon
    if ride then
        local function world() return '/Game/Pal/Maps/MainWorld_5.Player' end
        pawn.GetFullName=world
        source.VisibilityBasedAnimTickOption=2
        source.bHiddenInGame=false
        source.GetSkeletalMeshAsset=function() return source end
        source.SetHiddenInGame=function(self,v) self.bHiddenInGame=v end
        parts[1]={get=function() return source end}
        accessory=addPart(21,'HairAttachAccessory',false)
        hair=addPart(22,'HairMesh',true)
        weapon=addPart(23,'Weapon',false,source)
        pawn.K2_GetComponentsByClass=function() scans=scans+1 return parts end
        mount={IsValid=yes,GetAddress=function() return 7 end,
            IsA=function(_,class) return class=='/Script/Pal.PalCharacter' end}
        component={IsValid=yes,IsRiding=function(self) return self.riding end}
        system.IsValid=yes
        pawn.GetComponentByClass=function() return component end
        pc.Pawn=mount
        pc.GetDefaultPlayerCharacter=function() return pawn end
        env.LoopAsync=function(_,fn) observe=function() assert(not fn(),'observer retired') end end
    end
    setfenv(assert(loadstring(code,'@Z:/Mods/IASPal/Scripts/main.lua')),env)()
    if ride then observe() observe() else keys.F9() end
    local a,b=objects[1],objects[2]
    local size=multi and #data.palettes[2] or data.render_count
    assert(a and not a.destroyed and a.visible and b.visible,table.concat(logs))
    assert(applied[0]['Base Texture'] and applied[1]['Opacity_Mask'])
    assert(applied[1]['Emisssive_intensity']==3 and applied[2]['Jewel Opacity']==.6)
    assert(applied[3]['ScrollingV_MainTex']==.2 and applied[3]['ScrollingU_NoiseTex']==0)
    assert(b.leader==a and b.count==0 and a.validated==size and a.count==size)
    assert(a.reads[1]==key(ids.l_hand-(multi and 1 or 0)))
    assert(a.reads[2]==key(multi and 3 or 4) and a.reads[3]==key(ids.l_foot-(multi and 1 or 0)))
    assert(a.writes[key(size)].X==(multi and 245 or 10))
    local function frame()
        now=now+1/60
        callback()
    end
    frame()
    assert(a.count==size,'unchanged bones should not be rewritten')
    if ride then
        -- Already on a mount when the manager starts. Never bind to the Pal.
        assert(source.bHiddenInGame)
        assert(accessory.bHiddenInGame and hair.bHiddenInGame and not weapon.bHiddenInGame)
        assert(shared.IASPalComponents:find('|21=0',1,true) and shared.IASPalComponents:find('|22=1',1,true))
        keys.F4()
        assert(read().worn)
        pc.Pawn=nil
        frame()
        pc.Pawn=pawn
        frame()
        assert(not a.destroyed)
        -- The final character make info can arrive on the same component
        -- several frames after the placeholder. No possession change.
        source.bHiddenInGame,source.VisibilityBasedAnimTickOption=false,3
        accessory.asset,accessory.bHiddenInGame=source,false
        frame()
        assert(source.bHiddenInGame and source.VisibilityBasedAnimTickOption==0)
        assert(accessory.bHiddenInGame and accessory.writes==2 and not weapon.bHiddenInGame)
        -- A passenger can keep the same Pawn while mounting or dismounting.
        component.riding=true
        frame() frame()
        assert(not a.destroyed and source.bHiddenInGame)
        component.riding=false
        frame()
        assert(not a.destroyed and source.bHiddenInGame)
        -- Some game versions expose neither controller accessor. The local
        -- player survives the unpossessed frame and native visibility reset.
        pc.GetDefaultPlayerCharacter=nil
        pc.Pawn=nil
        frame()
        pc.Pawn=mount
        a.visible,source.bHiddenInGame=false,false
        frame()
        accessory.destroyed=true
        local replacement=addPart(24,'OtherSlot',false,
            {IsValid=yes,GetFullName=function() return '/Game/Pal/Model/Character/Player/HeadEquip/Hat' end})
        local before=scans
        for _=1,120 do frame() end
        assert(scans>before and scans-before<=9,'must not enumerate meshes every frame')
        assert(replacement.bHiddenInGame and replacement.writes==1)
        assert(not shared.IASPalComponents:find('|21=',1,true) and shared.IASPalComponents:find('|24=0',1,true))
        assert(a.visible and not a.destroyed and source.bHiddenInGame and #objects==2)
        keys.F7()
        assert(a.destroyed and objects[3].visible and read().index==2,table.concat(logs))
        keys.F9()
        assert(not source.bHiddenInGame and source.VisibilityBasedAnimTickOption==2)
        assert(not replacement.bHiddenInGame and hair.bHiddenInGame and weapon.writes==0)
        assert(not shared.IASPalComponents)
        pc.Pawn=pawn
        frame() observe() observe()
        assert(not read().worn and #objects==3,'manual removal was undone')
        pc.Pawn=mount
        pc.GetRiderCharacter=function() return pawn end
        keys.F9()
        assert(read().worn and objects[4].visible)
        -- A genuinely different human must get the same selection, once.
        local nextPlayer=setmetatable({GetAddress=function() return 9 end},{__index=pawn})
        pc.Pawn=nextPlayer
        frame()
        assert(objects[4].destroyed and not source.bHiddenInGame)
        observe() observe() observe() frame()
        assert(read().worn and read().index==2 and #objects==5,table.concat(logs))
        -- A prolonged loss of possession is a real detach. F8 must keep
        -- preview semantics on rebind and allow explicit removal afterwards.
        keys.F8()
        assert(read().preview and not source.bHiddenInGame,table.concat(logs))
        before=scans
        for _=1,30 do frame() end
        assert(not replacement.bHiddenInGame and not source.bHiddenInGame and scans==before)
        pc.Pawn=nil
        for _=1,90 do frame() end
        assert(objects[6].destroyed)
        pc.Pawn=nextPlayer
        observe() observe()
        assert(read().preview and not source.bHiddenInGame and #objects==7)
        keys.F8()
        observe() observe()
        assert(objects[7].destroyed and #objects==7)
        assert(not table.concat(logs):find('Stopped:'),table.concat(logs))
        print('PASS rider retention, late player meshes, visibility repair, controller gaps, respawn, F8/F9 intent')
        return
    end
    if swap then
        local base='/Game/a/base.base'
        local parent=applied[0].parent.path
        assert(loads[base]==1 and applied[0]['Base Texture']==applied[1].Color)
        local original=assets
        assets={}
        keys.F7()
        assert(a.destroyed and b.destroyed and objects[3].visible,table.concat(logs))
        assert(applied[0]['Base Texture'].path=='/Game/IAS02/base.base')
        -- Destroying A allows UE to recycle the addresses for unrelated
        -- objects. IsValid() still returns true on these old Lua wrappers.
        for _,obj in ipairs(original) do obj.path='/Game/reused.reused' end
        keys.F7()
        assert(objects[3].destroyed and objects[4].visible,table.concat(logs))
        assert(objects[4].mesh.path=='/Game/a/SK_Grid.SK_Grid','recycled mesh')
        assert(applied[0]['Base Texture'].path==base and loads[base]==2,'recycled texture')
        assert(applied[0].parent.path==parent and loads[parent]==3,'recycled parent')
        assert(applied[1].Opacity_Mask.path=='/Game/a/cutout.cutout')
        assert(not table.concat(logs):find('Stopped:'),table.concat(logs))
        print('PASS F7 A/B/A re-resolves meshes, material parents and textures after address reuse')
        return
    end
    if physics then
        keys.F4()
        assert(read().sim and read().physics and read().inertia==65,table.concat(logs))
        for _,v in ipairs({40,100,65}) do
            send('inertia');frame();assert(read().inertia==v and read().physics)
        end
        for _,v in ipairs({0,25,85,100,40}) do
            send({'inertiaSet',v})
            frame()
            assert(read().inertia==v and read().physics,table.concat(logs))
        end
        keys.F5();frame();assert(not read().physics)
        keys.F5();frame();assert(read().physics and read().inertia==40)
        keys.F9();frame();assert(not read().sim)
        keys.F9();frame();assert(read().sim and read().inertia==40 and read().physics)
        keys.F4();keys.F9()
        assert(not table.concat(logs):find('Physics disabled'),table.concat(logs))
        print('PASS F4 inertia, F5 toggle, selection survives re-equip')
        return
    end
    keys.F11() -- first use of palette 1 with no change in the world clock
    local c,d=objects[3],objects[4]
    if bad then
        assert(table.concat(logs):find('wrong palette 1 template index 3',1,true))
        assert(a.destroyed and b.destroyed and c.destroyed)
        return
    end
    assert(not a.visible and not b.visible and c.visible and d.visible,table.concat(logs))
    assert(objects[5].visible)
    if multi then
        assert(not c.leader and d.leader==c and d.count==0)
        assert(a.count==size*2 and c.validated==239 and c.count==239)
        assert(c.writes.j003.X==4 and c.writes.j239.X==239)
        assert(a.writes.j003.Z==c.writes.j004.Z and c.writes.j004.Z==165)
    else
        assert(c.leader==a and d.leader==a and c.count==0 and d.count==0)
    end
    keys.F11()
    frame()
    assert(not a.visible and b.visible and not c.visible and d.visible)
    assert(#objects==5,'a shared mesh must use the existing component')
    assert(not objects[5].visible)
    local beforeA,beforeC=a.count,c.count
    poses[4].Rotation={X=0,Y=0,Z=.6,W=.8}
    frame()
    assert(a.count==beforeA+1 and c.count==beforeC+(multi and 1 or 0))
    assert(math.abs(a.writes[key(multi and 3 or 4)].W-.8)<1e-6)
    if multi then assert(a.writes.j003.W==c.writes.j004.W) end
    for _=1,60 do frame() end
    assert(#a.reads==6 and b.count==0 and d.count==0,table.concat(logs))
    assert(not table.concat(logs):find('Stopped:'),table.concat(logs))
    if multi then c.destroyed=true frame() else keys.F9() end
    for _,obj in ipairs(objects) do assert(obj.destroyed,'unreleased mesh') end
end

run(false,false)
run(true,false)
run(true,true)
run(false,false,nil,true)
run(false,false,nil,true,true)
if arg[1] then run(false,false,dofile(arg[1])) end
print('PASS: legacy, helper bones, 245 bone rig, lazy leaders, shared writes, local readback, invalid index cleanup')

-- Check inherited transforms and quaternion sign/tolerance in the pose cache.
do
    local chunk=code:sub(1,assert(code:find('local function pose%('))-1)
    local factory=assert(loadstring(chunk..[[
return function()
    local function bone(id,parent)
        return {key=id,parent=parent,p=v(id,0,0),final=one,transform=identity(),
            sentP=zeroVector(),sentR={},localP=zeroVector(),localR={}}
    end
    local root=bone(1)
    local child=bone(2,root)
    local tip=bone(3,child)
    return commit,{frames=1,forcePose=true,links={root,child,tip}},root,child,tip
end]]))
    local commit,s,root,child,tip=setfenv(factory,setmetatable({require=function() return {} end},{__index=_G}))()()
    local writes={}
    s.target={SetBoneTransformByName=function(_,id,tr)
        writes[id]={tr.Translation.X,tr.Scale3D.Y}
    end}
    local function step()
        writes={}
        commit(s)
        s.frames=s.frames+1
    end
    step()
    assert(writes[1] and writes[2] and writes[3])
    step()
    assert(not next(writes))
    root.p.X=11
    step()
    assert(writes[1] and writes[2] and not writes[3])
    assert(child.sentP.X==2 and tip.sentP.X==3)
    -- A slightly non-unit quaternion must not hide a small real turn.
    tip.final={X=0,Y=0,Z=.0003,W=1.0000001}
    step()
    assert(writes[3] and not writes[2])
    tip.final={X=0,Y=0,Z=-.0003,W=-1.0000001}
    step()
    assert(not next(writes),'q and -q describe the same orientation')
    tip.final.Z=-.00032
    step()
    assert(not next(writes),'sub-tolerance change')
    tip.final.Z=-.00035
    step()
    assert(writes[3],'compare against committed orientation')
end
