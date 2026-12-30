-- Stub only UE widget primitives. Use the real render/tick/refresh code to
-- exercise hit targets, including the second page of the expression tab.
local hits,texts={},{}
local function noop() end
local widget={}
function widget:IsValid() return true end
function widget:IsHovered() return false end
function widget:IsChecked() return self.checked end
function widget:ClearChildren() hits,texts={},{} end
function widget:AddChildToCanvas(child)
    return {SetPosition=function(_,v)
        if child.class=='CheckBox' then hits[v.X..','..v.Y]=child end
    end,SetSize=noop,SetZOrder=noop,SetAnchors=noop,SetAlignment=noop}
end
function widget:SetText(s) texts[s]=true end
function widget:AddToViewport() self.shown=true end
function widget:IsInViewport() return self.shown end
function widget:RemoveFromParent() self.shown=false end
local function make(cls)
    return setmetatable({class=cls,Font={},WidgetTree={},checked=false},
        {__index=function(_,k) return widget[k] or noop end})
end
local lib={Create=function() return make('win') end,GetViewportScale=function() return 1 end,
           GetViewportSize=function() return {X=1920,Y=1080} end}
local env=setmetatable({StaticConstructObject=make,FText=function(s) return s end,
    StaticFindObject=function(path) return path:match('Default__') and lib or path:match('%.([^%.]+)$') end},
    {__index=_G})
local ui=setfenv(assert(loadfile('tests/lua/reference/ias_window.lua')),env)()
local data={index=1,total=1,name='avatar',mode='test',groups={},face={}}
local action
for i=1,8 do
    data.face[i]={title='key'..i,key='k'..i,value='0.50',fraction=.5}
end
data.face[1]={title='自动眨眼',key='eyes',value='开'}
local pc={IsValid=widget.IsValid,Pawn=make('pawn'),bShowMouseCursor=true}
ui.open(pc,make,noop,function() return data end,function(a) action=a;ui.refresh() end)
local function click(x,y)
    local key=x..','..y
    assert(hits[key],key).checked=true
    ui.tick()
end
assert(texts['表情'] and not texts['自动眨眼'])
click(150,163)
assert(texts['自动眨眼'] and texts['key6'] and not texts['key7'])
click(380,210)
assert(action[1]=='faceOption' and action[2]=='eyes')
click(578,164)
assert(texts['key7'] and not texts['key6'])
click(344+13*15,214)
assert(action[1]=='faceSet' and action[2]=='k7' and action[3]==.75)
click(260,212)
assert(action[1]=='faceSet' and action[2]=='k7' and action[3]==nil)
click(483,358)
assert(action[1]=='faceReset')
data.face=nil
ui.refresh(true)
assert(not texts['表情'] and texts['外观差分'])
click(552,19)
assert(not ui.visible())
print('PASS real UMG tab, paging, expression slider, reset, hidden head, close')
