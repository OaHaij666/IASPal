-- luajit test_panel.lua
-- Exercise the actual controller with synthetic registrations. The in-game
-- smoke test covers Slate input, mouse capture and the cooked viewport asset.
local function skin(id,name,groups)
    local data={directory='IAS'..id,skin={name=name},options={},profiles={},chosen={}}
    for i=1,groups do
        local opts={
            {id='a',label='A',routes={['main'..i]='a',['shared'..i]='fixed'}},
            {id='b',label='B',routes={['main'..i]='b',['shared'..i]='fixed'}}
        }
        data.options[i]={label='Part '..i,default='a',options=opts}
        for src,fid in pairs(opts[1].routes) do data.chosen[src]=fid end
    end
    return data
end
local db={['0011']=skin('0011','One',7),['0022']=skin('0022','Two',1),['0033']=skin('0033','Two',0)}
local registry=''
for _,id in ipairs({'0033','0022','0011','0022'}) do
    registry=registry..'|Mods/IASPal_IAS'..id..'/Scripts/avatar.lua'
end
local loads,keys=0,{}
local ui,model,dispatch={},nil,nil
local failOpen=false
function ui.visible() return model~=nil end
function ui.recover() end
function ui.close() model=nil end
function ui.open(_,_,_,read,send)
    model,dispatch=read,send
    if failOpen then error('simulated partial open') end
end
function ui.refresh(first) ui.first=first end
local pawn={IsValid=function() return true end,IsA=function() return true end}
local pc={IsValid=pawn.IsValid,Pawn=pawn}
local env=setmetatable({
    Key=setmetatable({},{__index=function(_,k) return k end}),
    RegisterKeyBind=function(key,fn) assert(not keys[key]) keys[key]=fn end,
    ExecuteInGameThread=function(fn) fn() end,
    LoopAsync=function() end,LoopInGameThreadAfterFrames=function() end,
    ModRef={GetSharedVariable=function(_,k) if k=='IASPalSkinPaths' then return registry end end},
    require=function(name)
        if name=='UEHelpers' then return {GetPlayerController=function() return pc end} end
        if name=='ias_window' then return ui end
        error(name)
    end,
    dofile=function(path)
        local id=assert(path:match('^Z:/Game/ue4ss/Mods/IASPal_IAS(%x+)/Scripts/avatar%.lua$'),path)
        loads=loads+1
        return assert(db[id])
    end,
},{__index=_G})
local f=assert(io.open('tests/lua/reference/main.lua','rb'))
local code=assert(loadstring(f:read('*a'),'@Z:\\Game\\ue4ss\\Mods\\IASPal\\Scripts\\main.lua'))
f:close()
setfenv(code,env)()
assert(not ui.visible() and not keys.F6)
pc.Pawn=nil
keys.F4()
assert(not ui.visible())
pc.Pawn=pawn
failOpen=true
keys.F4()
assert(not ui.visible())
failOpen=false
keys.F4()
assert(model().total==3 and model().index==1 and #model().groups==7)
assert(model().groups[7].value=='A')
dispatch({'option',7,1})
assert(model().groups[7].value=='B' and model().groups[1].value=='A')
dispatch('prevSkin')
assert(model().index==3 and #model().groups==0 and ui.first)
local other=model().name
dispatch('prevSkin')
assert(model().index==2 and #model().groups==1 and other~=model().name)
keys.F11()
assert(model().groups[1].value=='B')
keys.F7()
dispatch('nextSkin')
assert(model().index==1 and model().groups[7].value=='B')
dispatch('reset')
assert(model().groups[7].value=='A')
keys.F4()
assert(not ui.visible())
keys.F4()
dispatch('nextSkin')
assert(model().groups[1].value=='B')
keys.F4()
assert(not ui.visible() and loads==3)
-- Several ordinary armors can share every visible Unit. The menu must still
-- advance by identity, remember its selection and reset to the exported look.
local set=db['0022']
local routes={['body.1.0']='torso',['head.1.0']='hidden'}
set.chosen={['body.1.0']='torso',['head.1.0']='hidden'}
set.options={{id='equipment',label='Armor',default='same2',options={
    {id='same1',routes=routes},{id='same2',routes=routes},
    {id='different',routes={['body.1.0']='other',['head.1.0']='cap'}}}}}
keys.F4()
assert(model().groups[1].value=='same2')
keys.F11()
assert(model().groups[1].value=='different' and set.chosen['head.1.0']=='cap')
keys.F11()
assert(model().groups[1].value=='same1' and set.chosen['head.1.0']=='hidden')
dispatch('reset')
assert(model().groups[1].value=='same2')
keys.F4()
print('PASS: F4 lifecycle, failed-open cleanup, three skins, shared routes, reset, independent selections')
