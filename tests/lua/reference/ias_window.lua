-- Runtime contents of WBP_IASPal. The cooked UserWidget owns the entire tree.
local M={}
local state
local function valid(o) return o and o:IsValid() end
local function xy(x,y) return {X=x,Y=y} end
local function color(r,g,b,a) return {R=r,G=g,B=b,A=a or 1} end
local ink=color(.008,.018,.033,.97)
local surface=color(.020,.048,.075)
local control=color(.038,.094,.145)
local teal=color(.10,.86,.78)
local hover=color(.048,.34,.39)
local white=color(.91,.97,1)
local dim=color(.46,.64,.75)
local gold=color(1,.71,.26)
local rows=6
local function make(s,name)
    local cls=StaticFindObject('/Script/UMG.'..name)
    local o=StaticConstructObject(cls,s.tree)
    assert(valid(o),'cannot construct '..name)
    return o
end

local function place(s,o,x,y,w,h)
    local slot=s.canvas:AddChildToCanvas(o)
    slot:SetPosition(xy(x,y))
    slot:SetSize(xy(w,h))
    slot:SetZOrder(s.layer)
    s.layer=s.layer+1
    return o
end
local function fill(s,x,y,w,h,c)
    local o=make(s,'Image')
    o:SetColorAndOpacity(c)
    o:SetVisibility(3)
    return place(s,o,x,y,w,h)
end
local function label(s,text,x,y,w,h,size,c,justify)
    local o=make(s,'TextBlock')
    o.Font.Size=size
    o:SetColorAndOpacity({SpecifiedColor=c,ColorUseRule=0})
    o:SetJustification(justify or 0)
    o:SetVisibility(3)
    o:SetClipping(1)
    o:SetText(FText(tostring(text)))
    return place(s,o,x,y,w,h)
end

-- Checkboxes retain the click through mouse-up even if a frame takes longer
-- than a click. Keep their native hit area and draw the button face separately.
local function button(s,text,x,y,w,h,action,base,fg,size)
    local bg=fill(s,x,y,w,h,base or control)
    size=size or 16
    if text~='' then
        label(s,text,x+2,y+math.floor((h-size*1.67)/2),w-4,h,size,fg or white,1)
    end
    if not action then return end
    local hit=make(s,'CheckBox')
    hit:SetContent(make(s,'Image'))
    hit:SetRenderOpacity(.001)
    hit:SetVisibility(0)
    place(s,hit,x,y,w,h)
    s.buttons[#s.buttons+1]={hit=hit,bg=bg,action=action,color=base or control}
end

-- A compact slider made from clickable track cells. Each cell is a real UMG
-- hit target, so it works with the same input path on UE4SS builds that do not
-- expose Slider.OnValueChanged to Lua. Values are 0..300 in ten-point steps.
local function physicsAmplitudeSlider(s,model,x,y,w,h)
    local steps,increment=30,10
    local stepWidth=(w-8)/steps
    local selected=math.floor(model.physicsAmplitude/increment+.5)
    label(s,'物理幅度 '..model.physicsAmplitude..'%',x,y-26,w,24,14,teal,0)
    fill(s,x,y+math.floor(h/2)-2,w,4,control)
    for i=0,steps do
        local center=x+4+i*stepWidth
        local left=i==0 and x or center-stepWidth/2
        local right=i==steps and x+w or center+stepWidth/2
        local color=i==selected and teal or dim
        local bg=fill(s,center-1,y+math.floor(h/2)-7,2,14,color)
        local hit=make(s,'CheckBox')
        hit:SetContent(make(s,'Image'))
        hit:SetRenderOpacity(.001)
        hit:SetVisibility(0)
        place(s,hit,left,y,right-left,h)
        s.buttons[#s.buttons+1]={hit=hit,bg=bg,action={'physicsAmplitudeSet',i*increment},color=color}
    end
end

local function render(s)
    local model=s.read()
    if not model.face then s.face=false end
    local groups=s.face and model.face or model.groups
    local pages=math.max(1,math.ceil(#groups/rows))
    s.page=math.min(s.page,pages)
    local start=(s.page-1)*rows
    local count=math.min(rows,#groups-start)
    local base=204+math.max(count,1)*65
    local w,h=650,base+162
    s.buttons={}
    s.layer=0
    s.canvas:ClearChildren()
    local anchor=xy(.966,.50)
    local slot=s.slot
    slot:SetAnchors({Minimum=anchor,Maximum=anchor})
    slot:SetAlignment(xy(1,.5))
    slot:SetPosition(xy(0,0))
    slot:SetSize(xy(w,h))
    local view=s.layout:GetViewportSize(s.pc)
    local dpi=s.layout:GetViewportScale(s.pc)
    local scale=math.min(1,view.Y/(dpi*(h+54)),view.X*.84/(dpi*w))
    s.canvas:SetRenderTransformPivot(xy(1,.5))
    s.canvas:SetRenderScale(xy(scale,scale))
    fill(s,0,0,w,h,ink)
    fill(s,0,0,w,4,teal)
    fill(s,0,4,w,75,surface)
    label(s,'IAS',26,17,74,53,26,teal)
    label(s,'幻化衣橱',108,20,236,51,23,white)
    label(s,model.mode,352,28,182,42,15,gold,2)
    button(s,'关闭  F4',552,19,78+3,42,'close',control,white,13)
    label(s,'皮肤  '..model.index..' / '..model.total,28,104,151,44,16,dim)
    local many=model.total>1
    button(s,'‹',176,92,46,50,many and 'prevSkin',many and control or surface,many and white or dim,23)
    button(s,model.name,227,92,339,50,many and 'nextSkin',surface,white,19)
    button(s,'›',571,92,46,50,many and 'nextSkin',many and control or surface,many and white or dim,23)
    fill(s,26,157,w-52,1,control)
    if model.face then
        button(s,'外观差分',26,163,116,34,'outfits',surface,s.face and dim or teal,14)
        button(s,'表情',150,163,96,34,'expressions',surface,s.face and teal or dim,14)
    else
        label(s,'外观差分',28,168,220,36,15,teal)
    end
    if pages>1 then
        button(s,'‹',458,164,38,33,'prevPage')
        label(s,s.page..' / '..pages,500,169,70,33,14,dim,1)
        button(s,'›',578,164,38,33,'nextPage')
    else
        label(s,s.face and '点击数值恢复默认' or '点击选项即可切换',275,169,341,36,14,dim,2)
    end
    if count==0 then label(s,'此皮肤没有可切换的差分',29,218,550,48,17,dim) end
    for i=1,count do
        local index=start+i
        local g=groups[index]
        local y=204+65*(i-1)
        fill(s,22,y,w-44,57,surface)
        if s.face and g.fraction then
            label(s,g.title,38,y+14,217,42,15,white)
            button(s,g.value,260,y+8,74,41,{'faceSet',g.key},control,teal,14)
            for step=0,20 do
                local x=344+13*step
                local on=step==math.floor(g.fraction*20+.5)
                button(s,'',x,y+10,12,37,{'faceSet',g.key,step/20},on and teal or control)
            end
        else
            local key=s.face and g.key or index
            local op=s.face and 'faceOption' or 'option'
            label(s,g.title,38,y+14,285,42,16,white)
            button(s,'‹',331,y+6,44,45,{op,key,-1},control,white,21)
            button(s,g.value,380,y+6,188,45,{op,key,s.face and 0 or 1},color(.018,.125,.15),teal,16)
            button(s,'›',573,y+6,44,45,{op,key,1},control,white,21)
        end
    end
    fill(s,26,base+8,w-52,1,control)
    button(s,'动作补偿 '..(model.ik and '开' or '关'),25,base+24,145,45,'ik',control,model.ik and teal or dim,14)
    button(s,'骨骼物理 '..(not model.sim and '—' or model.physics and '开' or '关'),177,base+24,145,45,model.sim and 'physics',control,model.physics and teal or dim,14)
    if model.sim then
        physicsAmplitudeSlider(s,model,329,base+30,147,38)
    else
        button(s,'物理幅度 —',329,base+24,147,45,nil,control,dim,14)
    end
    button(s,s.face and '重置表情' or '重置差分',483,base+24,140,45,
           s.face and {'faceReset'} or 'reset',control,white,14)
    button(s,model.preview and '退出预览' or '并排预览',25,base+84,220,54,'preview',surface,white,17)
    button(s,model.worn and '恢复原角色' or '应用当前皮肤',254,base+84,369,54,'wear',teal,ink,18)
    s.pages=pages
    s.log(('UMG %d/%d %s, %d groups, %d controls'):format(model.index,model.total,model.name,#groups,#s.buttons))
end

local function releaseCursor(pc,lib)
    if valid(pc) and ModRef:GetSharedVariable('IASPalCursor')==tostring(pc:GetAddress()) then
        pc.bShowMouseCursor=false
        lib:SetInputMode_GameOnly(pc,true)
    end
    ModRef:SetSharedVariable('IASPalCursor',nil)
end
function M.recover(log)
    if state then return end
    for _,win in ipairs(FindAllOf('WBP_IASPal_C') or {}) do
        if valid(win) and win:IsInViewport() then
            win:RemoveFromParent()
            log('Removed stale IAS window')
        end
    end
    if ModRef:GetSharedVariable('IASPalCursor') then
        releaseCursor(require('UEHelpers').GetPlayerController(),
            StaticFindObject('/Script/UMG.Default__WidgetBlueprintLibrary'))
    end
end
function M.close()
    local s=state
    if not s then return end
    state=nil
    if valid(s.win) then s.win:RemoveFromParent() end
    if s.input then releaseCursor(s.pc,s.lib) end
    assert(not valid(s.win) or not s.win:IsInViewport(),'IAS window stayed in viewport')
    s.log('UMG closed')
end
function M.visible() return state~=nil end
function M.open(pc,asset,log,read,dispatch)
    if state then return end
    local lib=StaticFindObject('/Script/UMG.Default__WidgetBlueprintLibrary')
    local klass=asset('/Game/IASPalUI/WBP_IASPal.WBP_IASPal_C')
    assert(valid(klass),'missing IASPalUI.pak')
    local win=lib:Create(pc,klass,pc)
    assert(valid(win),'cannot create WBP_IASPal')
    local s={pc=pc,lib=lib,win=win,tree=win.WidgetTree,read=read,dispatch=dispatch,
        page=1,log=log,oldCursor=pc.bShowMouseCursor,
        layout=StaticFindObject('/Script/UMG.Default__WidgetLayoutLibrary')}
    state=s
    local root=make(s,'CanvasPanel')
    root:SetVisibility(4)
    s.tree.RootWidget=root
    s.canvas=make(s,'CanvasPanel')
    s.slot=root:AddChildToCanvas(s.canvas)
    render(s)
    win:AddToViewport(200)
    assert(win:IsInViewport(),'UMG viewport rejected the window')
    if not s.oldCursor then
        s.input=true
        ModRef:SetSharedVariable('IASPalCursor',tostring(pc:GetAddress()))
        pc.bShowMouseCursor=true
        lib:SetInputMode_GameAndUIEx(pc,win,0,false,true)
    end
    log('UMG opened, cursor owned='..tostring(s.input==true))
end
function M.refresh(firstPage)
    if not state then return end
    if firstPage then state.page=1 end
    render(state)
end
function M.tick()
    local s=state
    if not s then return end
    if not valid(s.win) or not valid(s.pc) or not s.win:IsInViewport() or not valid(s.pc.Pawn) then
        return M.close()
    end
    for _,b in ipairs(s.buttons) do
        if b.hit:IsChecked() then
            local action=b.action
            if action=='close' then s.log('Close button'); return M.close() end
            if action=='expressions' or action=='outfits' then
                s.face,s.page=action=='expressions',1
                render(s)
            elseif action=='prevPage' or action=='nextPage' then
                s.page=(s.page-1+(action=='nextPage' and 1 or -1))%s.pages+1
                render(s)
            else
                s.dispatch(action)
            end
            return
        end
        local over=b.hit:IsHovered()
        if b.over~=over then
            b.over=over
            b.bg:SetColorAndOpacity(over and hover or b.color)
        end
    end
end
return M
