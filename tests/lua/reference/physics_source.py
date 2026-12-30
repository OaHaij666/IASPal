"""Assemble a local runtime from the two pinned IAS modules, never from skin Lua."""
import hashlib
import zipfile

PREFIX = 'lua/9ba626afa44a3aa3.patch_0-'
POINT = ('fa6db91342370a87', '6de27537c7e3850bc0e2926f21787ed9326508d38c8ff704decb8823b2c9027b')
CONTACT = ('1c834d1b219517ad', 'c93f2dfa4063d17852146a5bcbe540aa7999ca8dd9a4b1e6f97acb9824274e0b')


def _read(z, ident, digest):
    raw = z.read(PREFIX+ident+'.lua')
    if hashlib.sha256(raw).hexdigest() != digest:
        raise ValueError('unrecognized solver source '+ident)
    return raw.decode().replace('math.atan2(', 'atan2(')


def _part(text, start, end):
    i = text.index(start)
    return text[i:text.index(end, i)]


def _native_display(code):
    marker = 'function M.display(obj,poses,over,reset,sameSample,dt)'
    prefix, display = code.split(marker, 1)
    for first, last, call in (
        ('            for n,ch in ipairs(p.order) do\n', '        end\n        for ordinal=',
         'displaySaveMounts(p,over)'),
        ('                local src,dst=states.attachSample,over[ch.attach]\n',
         '            end\n            if states.contact', 'displayReframe(ch,states,over)'),
        ('                for i,j in ipairs(ch.j) do\n', '                -- The reset sample is the simulation',
         'displaySeed(ch,states,target,over,fixed,reset,tailBias)'),
    ):
        original = _part(display, first, last)
        indent = first[:len(first) - len(first.lstrip())]
        fallback = ''.join('    '+line if line.strip() else line for line in original.splitlines(keepends=True))
        native = (f'{indent}if IASPalChainKernels then\n{indent}    IASPalChainKernels.{call}\n'
                  f'{indent}else\n{fallback}{indent}end\n')
        display = display.replace(original, native, 1)
    return prefix + marker + display


def _native_kernels(code):
    """Keep the upstream Lua functions as the script runtime's reference path."""
    code = code.replace(
        'return M\n\nend)()\n',
        '''if IASPalContactKernels then
    M.closest=IASPalContactKernels.closest
    M.prepare=IASPalContactKernels.prepare
    M.find=IASPalContactKernels.find
end
return M

end)()
''', 1)
    code = code.replace(
        '-- A nearby list is valid until an endpoint',
        '''if IASPalContactKernels then dynamicEndpoints=IASPalContactKernels.dynamicEndpoints end

-- A nearby list is valid until an endpoint''', 1)
    code = code.replace(
        'local function tailParticleGap(a,b,s,r)\n',
        '''if IASPalContactKernels then validTail=IASPalContactKernels.validTail end
local function tailParticleGap(a,b,s,r)
''', 1)
    code = code.replace(
        'local function tailWeight(p,states,ch,target,dt,reset)',
        '''if IASPalTailKernels then
    recoverTails=IASPalTailKernels.bindRecovery(validTail,validTailParticles,publishOffsetFrames,writeOverrides)
end
local function tailWeight(p,states,ch,target,dt,reset)''', 1)
    code = code.replace(
        'local function writeOverrides(ch,states,poses,overrides,positionsOnly,published)',
        'if IASPalChainKernels then integrate=IASPalChainKernels.integrateContact end\n'
        'local function writeOverrides(ch,states,poses,overrides,positionsOnly,published)', 1)
    code = code.replace(
        'local function sameInputs(ch,poses,cols,entry)',
        'if IASPalChainKernels then integrate=IASPalChainKernels.integrateOrdinary end\n'
        'local function sameInputs(ch,poses,cols,entry)', 1)
    code = code.replace(
        'local function projectGroups(p,poses,over,sweep)',
        '''if IASPalContactKernels then
    projectDynamic=IASPalContactKernels.bindProjectDynamic(pushDynamic,pushDynamicBody,dynamicParticles,translateNode)
end
local function projectGroups(p,poses,over,sweep)''', 1)
    for symbol, kernel, marker in (
        ('updateColliderBounds', 'IASPalBroadphaseKernels', 'local function collider_points(profile,poses,fixed,historyOnly,shared)'),
        ('edgeFrame', 'IASPalBroadphaseKernels', 'local function jointAxis(state,frame,bent,qi,qj,qk,qw)'),
        ('activeContacts', 'IASPalBroadphaseKernels', 'local function preparePair(pair,states,p,reset)'),
        ('projectImpact', 'IASPalContactKernels', 'local function supportPlane(col,x,y,z)'),
        ('sweptImpact', 'IASPalContactKernels', 'local function activeContacts(states,p,first)'),
        ('refreshEdge', 'IASPalContactKernels', 'local function carryNormal(a,b,moveParent,t,nx,ny,nz,travel)'),
        ('carryImpact', 'IASPalContactKernels', 'local function tangentAxis(px,py,pz,nx,ny,nz,radius)'),
        ('fitChain', 'IASPalChainKernels', 'pushEdge=function(a,b,t,nx,ny,nz,depth,moveParent)'),
        ('fitContactCone', 'IASPalChainKernels', '-- Preserve the first impulse.'),
        ('pushEdge', 'IASPalTailKernels', 'local function projectImpact(a,b,c,t,v,nx,ny,nz,ra,rb,moveParent)'),
        ('stripFrames', 'IASPalStripFrameKernels', '-- A dependency joins the entire connected component'),
        ('coneDirection', 'IASPalStripFrameKernels', '-- Collision masks are immutable author data'),
        ('fitCone', 'IASPalStripFrameKernels', '-- Keep the finite bounds adjacent'),
    ):
        code = code.replace(marker, f'if {kernel} then {symbol}={kernel}.{symbol} end\n{marker}')
    code = code.replace(
        'local function displacePoint(a,b,c,r)',
        'if IASPalContactKernels then separateEdge=IASPalContactKernels.bindSeparateEdge(fitContactCone) end\n'
        'local function displacePoint(a,b,c,r)', 1)
    code = code.replace(
        'local function solvePoints(ch,states,p,contacts,reset)',
        '''if IASPalContactKernels then
    displacePoint=IASPalContactKernels.displacePoint
    projectPoint=IASPalContactKernels.projectPoint
    pointPass=IASPalContactKernels.pointPass
end
local function solvePoints(ch,states,p,contacts,reset)''', 1)
    code = code.replace(
        '-- Only orientations used by offset dynamic shapes',
        '''if IASPalTailKernels then
    validTailParticles=function(items,over,pad)
        return IASPalTailKernels.validTailParticles(items,over,pad,dynamicEndpoints)
    end
end
-- Only orientations used by offset dynamic shapes''', 1)
    code = code.replace(
        'local function writePose(s,poses,over,anchorParents,group)',
        '''if IASPalInterpolationKernels then
    blendPose=IASPalInterpolationKernels.blendPose
    interpolateInput=IASPalInterpolationKernels.interpolateInput
end
local function writePose(s,poses,over,anchorParents,group)''')
    code = code.replace(
        'local function blendPose(out,a,b,t)',
        '''if IASPalBindSampleKernel then sample=IASPalBindSampleKernel(sharedSources,ruleRotation) end
local function blendPose(out,a,b,t)''')
    code = code.replace(
        '    local particles,display,n=g.particles,g.display,0',
        '''    if IASPalComponentKernels then
        IASPalComponentKernels.priorSample(g.particles,prior,g.display)
        return prior
    end
    local particles,display,n=g.particles,g.display,0''', 1)
    code = code.replace(
        '    local particles,other,frames=g.particles,entry.particles,entry.targets',
        '''    if IASPalComponentKernels then
        return IASPalComponentKernels.sameFrames(g.particles,entry.particles,targets,entry.targets,over,prior,g.display)
    end
    local particles,other,frames=g.particles,entry.particles,entry.targets''', 1)
    code = code.replace(
        '    local particles,other,outputs=g.particles,entry.particles,entry.over',
        '''    if IASPalComponentKernels then
        return IASPalComponentKernels.adoptComponent(g.particles,entry.particles,g.writable,over,entry.over,g.display)
    end
    local particles,other,outputs=g.particles,entry.particles,entry.over''', 1)
    code = code.replace(
        '    for i,state in ipairs(g.particles) do\n        local id,k=state.node,slot.particles[i]',
        '''    if IASPalComponentKernels then
        IASPalComponentKernels.saveComponent(g.particles,record.targets,record.over,slot.particles,slot.targets,slot.over)
        record.particles,record.targets,record.over=slot.particles,slot.targets,record.over and slot.over
        return
    end
    for i,state in ipairs(g.particles) do
        local id,k=state.node,slot.particles[i]''', 1)
    code = code.replace(
        '-- Hold display samples in the chain root frame.',
        '''if IASPalWritePose then writePose=IASPalWritePose end
-- Hold display samples in the chain root frame.''')
    code = code.replace(
        'local function freshLocal(p,plan,base,current)',
        '''if IASPalChainKernels then fitStrip=IASPalChainKernels.bindFitStrip(staticPoints) end
local function freshLocal(p,plan,base,current)''', 1)
    code = code.replace(
        'local function correctWorld(rows,g,poses,over)',
        '''if IASPalChainKernels then
    predictLeaf,fitSwing,fitWorld=IASPalChainKernels.bindWorldFitters(staticPoints)
end

local function correctWorld(rows,g,poses,over)''', 1)
    code = code.replace(
        'local function newPoseState(w,u,id,def,step,route)',
        '''if IASPalAnchorKernels then
    anchorLocal,anchorWorld=IASPalAnchorKernels.anchorLocal,IASPalAnchorKernels.anchorWorld
end
local function newPoseState(w,u,id,def,step,route)''')
    code = _native_clocks(_native_display(code))
    code = code.replace(
        'local function step(s,dt,scope)',
        '''local nativeContactStep=IASPalBindContactClock and IASPalBindContactClock({
    reserve=reserveSubsteps,interpolate=interpolateInput,write=writeDisplay,
    tick=Solver.componentTick,step=Solver.step,display=Solver.display,follow=Solver.followView,
    localize=anchorLocal,world=anchorWorld,
})
local function step(s,dt,scope)''', 1)
    code = code.replace(
        '    local aligned=not reset and scope and scope.components and s.def.links',
        '''    if not reset and nativeContactStep then return nativeContactStep(s,dt,scope,pose,prev,fixed) end
    local aligned=not reset and scope and scope.components and s.def.links''', 1)
    code = _native_host(code)
    code = code.replace(
        '        states.chain=ch\n        states.linked=rows.linked\n',
        '''        states.chain=ch
        states.linked=rows.linked
        if IASPalBindStripKernel then states.nativeStep=IASPalBindStripKernel(states) end
''', 1)
    code = code.replace(
        '        simulateLocal(states,plan,not states.linked and output)\n',
        '''        if states.nativeStep then states.nativeStep(plan,not states.linked and output)
        else simulateLocal(states,plan,not states.linked and output) end
''', 1)
    code = code.replace(
        'local function cacheRotation(q)\n',
        '''if IASPalBindStaticContacts then staticPoints=IASPalBindStaticContacts(staticPoints) end
local function cacheRotation(q)
''', 1)
    code = code.replace(
        'local function axis(x,y,z,fx,fy,fz)\n',
        '''linkProjection=IASPalLinkProjection or linkProjection
local function axis(x,y,z,fx,fy,fz)
''')
    code = code.replace(
        'local function projectGroups(p,poses)\n',
        'projectBar=IASPalProjectBar or projectBar\nlocal function projectGroups(p,poses)\n',
        1)
    code = code.replace(
        'local function driverAngles(s,input)\n',
        'local garmentKernels=IASPalGarmentKernels\nlocal function driverAngles(s,input)\n')
    code = code.replace(
        '        local relative=driver.relative or {}\n',
        '''        if garmentKernels then
            driver.neutral=driver.neutral or inv(input[3])
            driver.angles=garmentKernels.driverAngles(q[input[1]],q[input[2]],driver.neutral,driver.angles,1)
            driver.frame=s.frame
            return driver.angles
        end
        local relative=driver.relative or {}
''')
    code = code.replace(
        '    return mappedRotation(r,driverAngles(s,r.inputs[1]),r.inputs[2] and driverAngles(s,r.inputs[2]),s.interpolate,nil,s.ruleScratch)\n',
        '''    local first,second=driverAngles(s,r.inputs[1]),r.inputs[2] and driverAngles(s,r.inputs[2])
    if garmentKernels then
        s.nativeRules=s.nativeRules or {}
        local apply=s.nativeRules[r]
        if not apply then
            apply=garmentKernels.bindRule(r,s.interpolate==garmentCurve)
            s.nativeRules[r]=apply
        end
        return apply(first,second,s.ruleScratch)
    end
    return mappedRotation(r,first,second,s.interpolate,nil,s.ruleScratch)
''')
    code = code.replace(
        '''            local q=pair.rotation
            q[1],q[2],q[3],q[4]=-b[1],-b[2],-b[3],b[4]
            qmul(q,a,q)
            pair.value=angles(qmul(pair.neutralInv,q,q),pair.value)
''',
        '''            if garmentKernels then
                pair.value=garmentKernels.driverAngles(src,ref,pair.neutralInv,pair.value,4)
            else
                local q=pair.rotation
                q[1],q[2],q[3],q[4]=-b[1],-b[2],-b[3],b[4]
                qmul(q,a,q)
                pair.value=angles(qmul(pair.neutralInv,q,q),pair.value)
            end
''', 1)
    return code.replace(
        '                cache.rotation=mappedRotation(cache.rule,first,second,garmentCurve,cache.firstAxis,cache.rotation)\n',
        '''                if garmentKernels then
                    cache.nativeRule=cache.nativeRule or garmentKernels.bindRule(cache.rule,true,cache.firstAxis)
                    cache.rotation=cache.nativeRule(first,second,cache.rotation)
                else
                    cache.rotation=mappedRotation(cache.rule,first,second,garmentCurve,cache.firstAxis,cache.rotation)
                end
''', 1)


def _native_host(code):
    code = code.replace(
        '-- The integration pass has already followed pose drivers',
        '''if IASPalBindDirectHost then
    directStep,directDisplay=IASPalBindDirectHost(borrowComponents,collider_points,integrate,
        resolveStripPoints,writeOverrides,prepareGuidedLinks,solveIslands,solveStrips,
        saveComponent,tailWeight,edgeFrame,fitChain,recoverTails,rememberDynamic)
end
-- The integration pass has already followed pose drivers''', 1)
    code = code.replace(
        'local function v2Route(u,def)',
        '''if IASPalHostKernels then
    step=IASPalHostKernels.bindOrdinary(sample,localizeSamples,writePose,reserveSubsteps,interpolateInput,
        anchorLocal,anchorWorld,blendPose,Solver,bindRelativeBranches,bindLocalSamples)
end
local function v2Route(u,def)''', 1)
    for marker in ('-- V2 only. Rules read world rotations', 'local function tickBucket'):
        code = code.replace(marker,
            'if IASPalHostKernels then stepViews=IASPalHostKernels.views end\n' + marker,
            1)
    return code.replace(
        '\nlocal bindContacts\n',
        '\nif IASPalHostKernels then stepSplit=IASPalHostKernels.split end\n\nlocal bindContacts\n', 1)


def _native_clocks(code):
    code = code.replace(
        '''    local ticks=dt/fixed
    local budget=s.liveRemainder+ticks
    local steps=math.max(1,math.floor(budget+1e-7))
    s.ticks=steps
    s.liveRemainder=math.max(0,budget-steps)
    local ratio=math.max(.001,ticks/steps)
    if math.abs(ratio-1)<1e-7 then ratio=nil end
''',
        '''    local steps,ratio
    if IASPalClockKernels then
        steps,s.liveRemainder,ratio=IASPalClockKernels.live(s.liveRemainder,dt,fixed)
    else
        local ticks=dt/fixed
        local budget=s.liveRemainder+ticks
        steps=math.max(1,math.floor(budget+1e-7))
        s.liveRemainder=math.max(0,budget-steps)
        ratio=math.max(.001,ticks/steps)
        if math.abs(ratio-1)<1e-7 then ratio=nil end
    end
    s.ticks=steps
''', 1)
    contact_start = '        local carry=s.acc;local time=carry+dt\n'
    contact_end = '        -- Reserve the final projection for the actual displayed sample.'
    code = code.replace(
        _part(code, contact_start, contact_end),
        '''        local carry=s.acc
        local steps,firstFraction,borrow
        if IASPalClockKernels then
            steps,s.acc,s.nearTick,firstFraction=IASPalClockKernels.contact(
                carry,dt,fixed,s.clockGuard.fixed,s.nearTick)
        else
            local time=carry+dt
            steps=math.max(0,math.floor(time/fixed+1e-7))
            local nearTick=math.abs(dt-fixed)<=fixed*.125
            -- Borrow one nearly due tick at a near-native render rate.
            -- The signed remainder accounts for the time borrowed.
            borrow=steps==0 and not s.clockGuard.fixed and nearTick and s.nearTick and time>=fixed*.875
            if borrow then steps=1 end
            s.nearTick=nearTick
            s.acc=time-steps*fixed
        end
''', 1)
    code = code.replace(
        '''            local fraction=(fixed*j-carry)/dt
            if not borrow then fraction=math.min(1,fraction) end
''',
        '''            local fraction=j==1 and firstFraction or (fixed*j-carry)/dt
            if not borrow and not (j==1 and firstFraction) then fraction=math.min(1,fraction) end
''', 1)
    return code.replace(
        '''        local steps=math.floor((carry+dt)/fixed+1e-7)
        s.acc=math.max(0,carry+dt-steps*fixed)
        s.ticks=steps
        for j=1,steps do
            local fraction=math.min(1,(fixed*j-carry)/dt)
''',
        '''        local steps,firstFraction
        if IASPalClockKernels then
            steps,s.acc,firstFraction=IASPalClockKernels.ordinary(carry,dt,fixed)
        else
            steps=math.floor((carry+dt)/fixed+1e-7)
            s.acc=math.max(0,carry+dt-steps*fixed)
        end
        s.ticks=steps
        for j=1,steps do
            local fraction=j==1 and firstFraction or math.min(1,(fixed*j-carry)/dt)
''', 1)


# Retain the two solvers' own sampling, scheduling and local writeback.
# World outputs are reconstructed once, after all views have written.
_HOST = """-- IAS 2.2.1 secondary motion, generated by converter/physics_source.py
local unpack=table.unpack or unpack
local atan2=math.atan2 or math.atan
local U={}
function U.has_node(u,name) return u.names[name]~=nil end
function U.node(u,name) return u.names[name] end
function U.scene_graph_parent(u,n) return u.parents and u.parents[n] end
function U.set_local_position(u,n,p) u.positions[n]=p end
function U.set_local_rotation(u,n,q) u.rotations[n]=q end
local function vector3(x,y,z) return {x,y,z} end
local function contacts()
"""
_INPUT = """
local function qengine(x,y,z,w)
    local n=math.sqrt(x*x+y*y+z*z+w*w)
    if n<1e-8 then return {0,0,0,1} end
    return {x/n,y/n,z/n,w/n}
end
local function passivePose(s,b,p,q)
    local a=localPose(s.u.scratch,s.u.input[b[2]],s.u.input[b[1]])
    p[1],p[2],p[3]=a[1],a[2],a[3]
    q[1],q[2],q[3],q[4]=a[4],a[5],a[6],a[7]
end
"""
_HOST_STEP = """
local function collect(s,leaves)
    if s.views then
        for _,child in ipairs(s.views) do collect(child,leaves) end
    elseif s.contact then
        collect(s.ordinary,leaves)
        collect(s.contact,leaves)
    else
        leaves[#leaves+1]=s
    end
end
local function advance(state,dt,scope)
    local u=state.u
    for _,leaf in ipairs(state.leaves) do
        if not state.previous then leaf.previous=nil end
        leaf.ticks,leaf.didReset=0,false
    end
    state.root.step(state.root,dt,scope)
    local ticks,reset=0,false
    for _,leaf in ipairs(state.leaves) do
        ticks=math.max(ticks,leaf.ticks)
        reset=reset or leaf.didReset
        state.display=state.display or leaf.display
    end
    state.previous,state.ticks=true,ticks
    if reset then state.resets=state.resets+1 end
    local out=state.written
    for _,b in ipairs(state.def.localBones) do
        local n,parent=b[1],b[2]
        local p,q=u.positions[n],u.rotations[n]
        if not p then
            -- Passive intermediary: inherit the simulated parent using the
            -- current animated local pose, never last frame's output.
            local a=localPose(u.scratch,u.input[parent],u.input[n])
            p,q=a,u.passiveQ
            q[1],q[2],q[3],q[4]=a[4],a[5],a[6],a[7]
        end
        out[n]=compose(out[n] or {},out[parent] or u.input[parent],p,q)
    end
end
function Solver.bindProfile(def,input,names,id,parents,version)
    local h=def.fixed_dt or 1/60
    assert(h>=1/240-1e-9 and h<=1/15+1e-8,'invalid IAS fixed_dt')
    local u={input=input,names=names,parents=parents,positions={},rotations={},scratch={},passiveQ={}}
    id=id or 'avatar'
    version=version or (def.poseVersion==2 and 3 or def.revision or 1)
    def.guards=def.guards or {}
    checkResource({definition=def,unit=id,version=version},id)
    local root=bind(nil,u,id,def)
    local leaves={}
    collect(root,leaves)
    local state={root=root,u=u,def=def,leaves=leaves,step=advance,written={},resets=0,ticks=0}
    if IASPalBindHost then state.step=IASPalBindHost(state) end
    return state
end
return Solver
"""


def _runtime(src):
    # Only these calls touch Stingray. Positions/rotations are XYZW arrays.
    start = 'v[1],v[2],v[3]=E.Vector3.to_elements('
    end = 'v[4],v[5],v[6],v[7]=E.Quaternion.to_elements(U.world_rotation(s.u,n))'
    local = 'p[1],p[2],p[3]=E.Vector3.to_elements('
    local_end = 'q[1],q[2],q[3],q[4]=E.Quaternion.to_elements(U.local_rotation(s.u,b[1]))'
    src = (src.replace(_part(src,'local function qengine(', 'local function angles('),_INPUT)
           .replace(_part(src,start,end)+end,'for k=1,7 do v[k]=s.u.input[n][k] end')
           .replace(_part(src,local,local_end)+local_end,'passivePose(s,b,p,q)')
           .replace('E.Quaternion.to_elements(U.world_rotation(s.u,node))','unpack(s.u.input[node],4,7)')
           .replace('E.Vector3','vector3')
           .replace('if not s.deferUpdate then W.update_unit(s.w,s.u) end','')
           .replace('    if reset then\n        if s.fullPoseGroups','    if reset then\n        s.ticks,s.didReset=1,true\n        if s.fullPoseGroups')
           .replace('    if reset then\n        if s.sim then','    if reset then\n        s.ticks,s.didReset=1,true\n        if s.sim then')
           .replace('        for j=1,steps do','        s.ticks=steps\n        for j=1,steps do')
           .replace('    s.liveRemainder=math.max','    s.ticks=steps\n    s.liveRemainder=math.max'))
    if 'E.' in src or 'W.' in src or 's.ticks=steps' not in src or 's.didReset=1' not in src:
        raise ValueError('unexpected IAS runtime layout')
    return src


def solver(path):
    with zipfile.ZipFile(path) as z:
        point, contact = _read(z,*POINT), _read(z,*CONTACT)
    core = _part(point,'local Solver=(function()', '\nlocal profiles=')
    validation = _part(point,'local function finiteTuple(', 'local function profileFor(')
    pose = _part(point,'local function qmul(', 'local function hex(')
    routing = _part(point,'local function v2Route(', 'local function bind(w,u,id,def)')
    bind = _part(point,'    local route,selectRoute', 'local function restore(s)')
    bind = (bind.replace('        local ok,result=pcall(function()\n', '')
            .replace('require("mods/lc/ias_patch_physics/contact_runtime")','contacts()')
            .replace('        end)\n        if ok then instances[u]=result else report(id,result) end\n','')
            .replace('instances[u]=bindOrdinary','return bindOrdinary'))
    bind = '\n'.join(line[4:] if line.startswith('            ') else line for line in bind.splitlines())+'\n'
    code = (_HOST + _runtime(contact[contact.index('local Solver=(function()'):]) +
            '\nend\n' + core + '\n' + validation + _runtime(pose) + routing +
            'local bindContacts\nlocal function bind(w,u,id,def)\n' + bind + _HOST_STEP)
    return '\n'.join(line.rstrip() for line in _native_kernels(code).splitlines())+'\n'
