-- Exercise the same bindings used by F4 and by the pose loop, with no UE.
local f=assert(io.open('tests/lua/reference/main.lua','rb'))
local code=f:read('*a')
f:close()
local entry=assert(loadstring(code:sub(1,assert(code:find('local function uiModel%('))-1)..[[
return function(data)
    avatar=data
    return configureFace,animateFace,faceAction,faceRows,followSimulated
end]]))
local init=setfenv(entry,setmetatable({require=function() return {} end},{__index=_G}))()
local function channel(id)
    return {id=id,name=id,min=0,max=1,default=0}
end
local eye,a,b,lip=channel('eyes_closed'),channel('smile'),channel('frown'),channel('mouth_a')
a.group,b.group='emotion','emotion'
local extra={id='shape',name='shape',min=-1,max=1,default=.25,scale=.5,baseline=.25}
local data={scale=1,chosen={head='face'},bones={{},{expressions={
    face={eyes_closed={0,0,-.03},smile={0,.01,0},frown={0,-.01,0},mouth_a={.1,0,0}},
    second={shape={.02,0,0}}},helper=true}},
    expressions={channels={eye,a,b,lip,extra},blink=eye.id,automatic=true,idle=true,
        units={face={eye.id,a.id,b.id,lip.id},second={extra.id}}}}
local bind,animate,send,rows,follow=init(data)
local identity={X=0,Y=0,Z=0,W=1}
local p={bind=identity,simP={X=10,Y=20,Z=30},simR=identity,simFrame=1}
local lid={offset={X=0,Y=0,Z=1},parent=p}
local s={links={p,lid},frames=1,physicsEnabled=true}
local function near(x,y) assert(math.abs(x-y)<1e-7,x..' vs '..y) end
bind(s,{face=true})
assert(#rows()==8)
animate(s,.08)
near(lid.offset.Z,-2)
animate(s,.22)
near(lid.offset.Z,1)
near(lid.offset.X,.6)
send({'faceSet',eye.id,.5})
animate(s,3.58)
near(lid.offset.Z,-.5)
send({'faceSet','smile',1})
animate(s,0)
near(lid.offset.Y,1)
send({'faceSet','frown',1})
animate(s,0)
near(lid.offset.Y,-1)
send({'faceOption','eyes',1})
send({'faceSet',eye.id})
animate(s,0)
near(lid.offset.Z,1)
for _=1,120 do
    send({'faceOption','interval',-1})
    send({'faceOption','duration',1})
end
near(s.face.interval,1)
near(s.face.duration,.50)
send({'faceReset'})
animate(s,.08)
near(lid.offset.Z,-2)
data.chosen.head='second'
bind(s,{second=true})
assert(#rows()==1 and rows()[1].key=='shape')
animate(s,0)
near(lid.offset.X,0)
near(lid.offset.Z,1)
send({'faceSet','shape',1})
for _=1,1000 do animate(s,1/60) end
near(lid.offset.X,3)
s.sim={{}}
p.p,p.final={X=0,Y=0,Z=0},identity
lid.p,lid.final=lid.offset,identity
follow(s)
near(lid.simP.X,13)
p.simR={X=0,Y=0,Z=math.sqrt(.5),W=math.sqrt(.5)}
s.frames,p.simFrame=2,2
follow(s)
near(lid.simP.X,10)
near(lid.simP.Y,23)
near(lid.simP.Z,31)
data.chosen.head='hidden'
bind(s,{})
assert(not rows() and #s.movers==0)
near(lid.offset.X,0)
print('PASS automatic blink and mouth timing, overrides, reset, variant visibility, normalized morph and simulated parent')
