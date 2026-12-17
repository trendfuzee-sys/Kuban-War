globals
    unit captain
    unit base
    unit mine
    boolean array used
    sound array clips
    integer quiet = 0
    integer speedEnd = 0
    unit array slowed
    real array speed
    integer affected = 0
    integer releaseAt = 0
    integer side = @SIDE@
    integer nextLine = 0
    integer lastLine = 0
    string array speech
    unit array sites
    unit array people
    real array px
    real array py
    integer step = 1
    integer elapsed = 0
    integer held = 0
    integer raised = 0
    integer offered = 0
    integer wave = 0
    integer rest = 0
    real pool = 120.
    real cap = 120.
    real rate = 0.45
    integer price = 16
    real frost = 40.
    integer aspect = 1
    integer difficulty = 1
    boolean started = false
    boolean finished = false
    boolean spoke = false
    boolean relic = false
    boolean eston = @EST@
    integer chapter = @N@
    integer corpses = 0
    real array cx
    real array cy
    effect array bones
    effect marker
    dialog menu
    button array choices
    integer page = 0
    quest task
    string goal = "@GOAL@"
    string status = ""
    string defeat = "Глава провалена."
    timer clock
    integer array ready
    group scan
endglobals

function Say takes string s returns nothing
    call DisplayTimedTextToPlayer(Player(0),0.,0.,12.,s)
endfunction

function Live takes unit u returns boolean
    return u != null and GetWidgetLife(u) > 0.405
endfunction

function Near takes unit u, real x, real y returns boolean
    return Live(u) and IsUnitInRangeXY(u,x,y,510.)
endfunction

function Count takes integer owner, real x, real y, real radius returns integer
    local integer amount = 0
    local unit u
    call GroupClear(scan)
    call GroupEnumUnitsInRange(scan,x,y,radius,null)
    loop
        set u = FirstOfGroup(scan)
        exitwhen u == null
        call GroupRemoveUnit(scan,u)
        if Live(u) and GetOwningPlayer(u)==Player(owner) and u!=captain and GetUnitTypeId(u)!='k012' and (not IsUnitType(u,UNIT_TYPE_STRUCTURE) or owner==1) then
            set amount = amount+1
        endif
    endloop
    return amount
endfunction

function Owned takes integer id returns integer
    local integer amount=0
    local unit u
    call GroupClear(scan)
    call GroupEnumUnitsInRange(scan,0.,0.,12000.,null)
    loop
        set u=FirstOfGroup(scan)
        exitwhen u==null
        call GroupRemoveUnit(scan,u)
        if Live(u) and GetOwningPlayer(u)==Player(0) and GetUnitTypeId(u)==id and GetWidgetLife(u)>=GetUnitState(u,UNIT_STATE_MAX_LIFE)*0.99 then
            set amount=amount+1
        endif
    endloop
    return amount
endfunction

function Voice takes integer slot returns nothing
    if elapsed>=quiet or slot==4 then
        call SetSoundVolume(clips[slot],112)
        call StartSound(clips[slot])
        set quiet=elapsed+4
    endif
endfunction

function Respond takes nothing returns nothing
    if side==11 and not eston and GetUnitTypeId(GetTriggerUnit())=='hpea' and not finished then
        if GetTriggerEventId()==EVENT_PLAYER_UNIT_SELECTED then
            call Voice(7)
        else
            call Voice(8)
        endif
    elseif GetTriggerUnit()==captain and not finished then
        if GetTriggerEventId()==EVENT_PLAYER_UNIT_SELECTED then
            call Voice(5*ModuloInteger(elapsed,2))
        else
            call Voice(1+5*ModuloInteger(elapsed,2))
        endif
    endif
endfunction

function Mark takes nothing returns nothing
    if marker!=null then
        call DestroyEffect(marker)
    endif
    set marker=AddSpecialEffect("Abilities\\Spells\\Other\\TalkToMe\\TalkToMe.mdl",px[step],py[step])
    call PingMinimapEx(px[step],py[step],6.,255,200,30,true)
endfunction

function Grave takes real x, real y returns nothing
    set corpses=corpses+1
    set cx[corpses]=x
    set cy[corpses]=y
    set bones[corpses]=AddSpecialEffect("Abilities\\Spells\\Undead\\PlagueCloud\\PlagueCloudCaster.mdl",x,y)
endfunction

function Fall takes nothing returns nothing
    local unit u=GetTriggerUnit()
    if u==captain then
        call Voice(4)
    elseif side==11 and not eston and GetUnitTypeId(u)=='hpea' then
        call Voice(9)
    endif
    if eston and not IsUnitType(u,UNIT_TYPE_STRUCTURE) then
        call Grave(GetUnitX(u),GetUnitY(u))
    endif
    set u=null
endfunction

function RaiseCrew takes nothing returns nothing
    local integer i=1
    local integer amount=0
    local integer total=Count(0,0.,0.,12000.)
    loop
        exitwhen i>corpses or amount==4 or pool<price or total+amount>=30
        if not used[i] and Near(captain,cx[i],cy[i]) then
            set used[i]=true
            if bones[i]!=null then
                call DestroyEffect(bones[i])
            endif
            set bones[i]=null
            call CreateUnit(Player(0),'k004',cx[i],cy[i],310.)
            set pool=pool-price
            set amount=amount+1
            set raised=raised+1
        endif
        set i=i+1
    endloop
    if amount>0 then
        call Voice(2)
        set ready[1]=elapsed+9
        set rest=12
    else
        if ModuloInteger(elapsed,15)!=0 then
            call Say("Нужны зелёные могилы рядом, мана и место в отряде (до 30 бойцов).")
        endif
    endif
endfunction

function Pulse takes boolean ice returns nothing
    local integer amount=0
    local unit u
    local group g=CreateGroup()
    call GroupEnumUnitsInRange(g,GetUnitX(captain),GetUnitY(captain),650.,null)
    loop
        set u=FirstOfGroup(g)
        exitwhen u==null or (ice and amount>=6)
        call GroupRemoveUnit(g,u)
        if Live(u) and not IsUnitType(u,UNIT_TYPE_STRUCTURE) then
            if ice and GetOwningPlayer(u)==Player(1) then
                call DestroyEffect(AddSpecialEffectTarget("Abilities\\Spells\\Undead\\FrostNova\\FrostNovaTarget.mdl",u,"origin"))
                if side==12 and not eston and affected<6 then
                    set affected=affected+1
                    set slowed[affected]=u
                    set speed[affected]=GetUnitMoveSpeed(u)
                    call SetUnitMoveSpeed(u,105.)
                    set releaseAt=elapsed+8
                endif
                call UnitDamageTarget(captain,u,frost,true,false,ATTACK_TYPE_NORMAL,DAMAGE_TYPE_MAGIC,null)
                set amount=amount+1
            elseif not ice and GetOwningPlayer(u)==Player(0) then
                call SetWidgetLife(u,GetWidgetLife(u)+120.)
                call DestroyEffect(AddSpecialEffectTarget("Abilities\\Spells\\Human\\Heal\\HealTarget.mdl",u,"origin"))
                set amount=amount+1
            endif
        endif
    endloop
    call DestroyGroup(g)
    set g=null
    set u=null
    if amount==0 then
        call Say("Рядом нет целей.")
    elseif ice then
        call Voice(3)
        if eston then
            set pool=pool-42.
        endif
        set ready[2]=elapsed+23
        set rest=12
    else
        if eston then
            set pool=pool-55.
        endif
        set ready[3]=elapsed+32
        set rest=12
    endif
endfunction

function Invoke takes integer a returns nothing
    local integer i=0
    local unit u
    if a=='K001' then
        set i=1
    elseif a=='K002' then
        set i=2
    elseif a=='K003' then
        set i=3
    elseif a=='K004' then
        set i=4
    elseif a=='K005' then
        set i=5
    elseif a=='K006' then
        set i=6
    elseif a=='K007' then
        set i=7
    endif
    if i<1 or finished or not started or not Live(captain) then
        return
    endif
    if elapsed<ready[i] then
        call Say("Осталось "+I2S(ready[i]-elapsed)+" с.")
    elseif i==6 then
        call Voice(2)
        set ready[6]=elapsed+24
        if side==11 or side==13 then
            call SetUnitMoveSpeed(captain,475.)
            call SetWidgetLife(captain,GetWidgetLife(captain)+160.)
            set speedEnd=elapsed+12
            if side==13 then
                call CreateUnit(Player(0),'k026',GetUnitX(captain),GetUnitY(captain),0.)
            endif
        elseif side==12 then
            call SetPlayerState(Player(0),PLAYER_STATE_RESOURCE_GOLD,GetPlayerState(Player(0),PLAYER_STATE_RESOURCE_GOLD)+125)
            call CreateUnit(Player(0),'k006',GetUnitX(captain),GetUnitY(captain),0.)
        else
            call UnitApplyTimedLife(CreateUnit(Player(0),'k019',GetUnitX(captain),GetUnitY(captain),0.),'BTLF',35.)
        endif
    elseif i==7 then
        call Voice(3)
        set ready[7]=elapsed+25
        set frost=110.
        call Pulse(side!=11)
    elseif i==1 then
        call RaiseCrew()
    elseif i==2 and raised>=4 and pool>=42. then
        call Pulse(true)
    elseif i==3 and raised>=8 and pool>=55. then
        call Pulse(false)
    elseif i==4 and Near(captain,px[1],py[1]) then
        call GroupClear(scan)
    call GroupEnumUnitsInRange(scan,px[1],py[1],550.,null)
        loop
            set u=FirstOfGroup(scan)
            exitwhen u==null
            call GroupRemoveUnit(scan,u)
            if Live(u) and GetUnitTypeId(u)=='k004' then
                call RemoveUnit(u)
                set offered=offered+1
                set pool=RMinBJ(cap,pool+7.)
                set ready[4]=elapsed+2
                return
            endif
        endloop
        call Say("Приведите матросов к алтарю.")
    elseif i==5 and not Live(base) then
        set base=CreateUnit(Player(0),'k011',GetUnitX(captain),GetUnitY(captain),270.)
        call Say("Цитадель возведена. Защищайте её.")
    else
        call Say("Проверьте запас маны и условия в описании умения.")
    endif
    if eston then
        call SetUnitState(captain,UNIT_STATE_MANA,pool)
    endif
endfunction

function Cast takes nothing returns nothing
    if GetTriggerUnit()==captain then
        call Invoke(GetSpellAbilityId())
    endif
endfunction

function Shortcut takes nothing returns nothing
    local string key=GetEventPlayerChatString()
    if not started or finished then
        return
    endif
    if key=="-q" then
        if eston then
            call Invoke('K001')
        else
            call Invoke('K006')
        endif
    elseif key=="-e" then
        if eston then
            call Invoke('K002')
        else
            call Invoke('K007')
        endif
    elseif key=="-r" and eston then
        call Invoke('K003')
    elseif key=="-t" and eston then
        if chapter==17 or chapter==22 then
            call Invoke('K004')
        elseif chapter==2 or chapter==26 then
            call Invoke('K005')
        endif
    elseif key=="-goal" then
        call Say(goal+"|n"+status)
        call Mark()
    endif
endfunction

function Squad takes integer size,real x,real y,boolean raid returns nothing
    local unit u
    loop
        exitwhen size<=0
        if ModuloInteger(size,3)==0 then
            set u=CreateUnit(Player(1),'k024',x+70.,y+65.,180.)
        else
            set u=CreateUnit(Player(1),'k004',x,y,180.)
        endif
        if raid then
            if Live(base) then
                call IssuePointOrder(u,"attack",GetUnitX(base),GetUnitY(base))
            else
                call IssuePointOrder(u,"attack",GetUnitX(captain),GetUnitY(captain))
            endif
        endif
        set size=size-1
    endloop
    set u=null
endfunction

function Middle takes nothing returns nothing
    if not spoke then
        set spoke=true
@MID@
    endif
endfunction

function Finish takes boolean won returns nothing
    set finished=true
    call PauseTimer(clock)
    call PauseAllUnitsBJ(true)
    if won then
        call QuestSetCompleted(task,true)
        call Say("Победа! Задача выполнена.")
        call Middle()
@OUTRO@
        call TriggerSleepAction(7.)
@NEXT@
        call CustomVictoryBJ(Player(0),true,true)
    else
        call CustomDefeatBJ(Player(0),defeat)
    endif
endfunction

function Tick takes nothing returns nothing
    local integer army=Count(0,0.,0.,12000.)
    local integer foes=Count(1,0.,0.,12000.)
    local integer i=1
    local integer left=0
    local integer cargo=0
    local real x=px[step]
    local real y=py[step]
    local integer nearby=Count(0,x,y,600.)
    local boolean safe=Count(1,x,y,660.)==0
    local boolean close=Near(captain,x,y)
    local boolean win=false
    local boolean fail=false
    if finished or not started then
        return
    endif
    if not Live(captain) then
        set defeat="Погиб герой. Держи его под прикрытием отряда."
        call Finish(false)
        return
    endif
    set elapsed=elapsed+1
    if eston and ((chapter==1 and raised<12) or (chapter==20 and (raised<22 or army<20)) or ((chapter==17 or chapter==22) and army<8)) and ModuloInteger(elapsed,15)==0 and army<26 then
        call RaiseCrew()
    endif
    if eston and (chapter==2 or chapter==26) and elapsed==45 and base==null then
        call Invoke('K005')
    endif
    if eston and (chapter==17 or chapter==22) and ModuloInteger(elapsed,5)==0 and Near(captain,px[1],py[1]) and offered<14 then
        call Invoke('K004')
    endif
    if elapsed==releaseAt then
        loop
            exitwhen affected<=0
            if Live(slowed[affected]) then
                call SetUnitMoveSpeed(slowed[affected],speed[affected])
            endif
            set slowed[affected]=null
            set affected=affected-1
        endloop
    endif
    if elapsed==speedEnd then
        call SetUnitMoveSpeed(captain,300.)
    endif
    if ModuloInteger(elapsed,8)==3 and nextLine<lastLine then
        call Say(speech[nextLine])
        set nextLine=nextLine+1
    endif
    if army<4 and ModuloInteger(elapsed,25)==0 then
        if eston then
            call Grave(GetUnitX(captain)+120.,GetUnitY(captain))
            set pool=cap
        else
            call CreateUnit(Player(0),'k005',GetUnitX(captain)+100.,GetUnitY(captain),90.)
            call CreateUnit(Player(0),'k006',GetUnitX(captain)-100.,GetUnitY(captain),90.)
        endif
        call Say("Подмога рядом с героем.")
    endif
    if Live(base) and not eston and ModuloInteger(elapsed,24)==0 and army<26 then
        call CreateUnit(Player(0),'k005',GetUnitX(base),GetUnitY(base)+240.,0.)
        call SetPlayerState(Player(0),PLAYER_STATE_RESOURCE_GOLD,GetPlayerState(Player(0),PLAYER_STATE_RESOURCE_GOLD)+65)
    endif
    if eston then
        if Count(1,GetUnitX(captain),GetUnitY(captain),640.)>0 then
            set rest=12
        elseif rest>0 then
            set rest=rest-1
        else
            set pool=RMinBJ(cap,pool+rate*3.)
        endif
        call SetUnitState(captain,UNIT_STATE_MANA,pool)
    endif
// objectives
@TICK@
// end objectives
    if ModuloInteger(elapsed,12)==1 then
        call PingMinimapEx(px[step],py[step],4.,255,195,30,true)
    endif
    if step<=3 and not safe and close and chapter!=12 and chapter!=16 and chapter!=21 and chapter!=17 and chapter!=22 then
        set status=status+"   Рядом враг"
    endif
    if ModuloInteger(elapsed,20)==2 then
        call Say(status)
    endif
    call QuestSetDescription(task,goal+"|n|n"+status)
    call LeaderboardSetItemValue(PlayerGetLeaderboard(Player(0)),0,army)
    call LeaderboardSetLabel(PlayerGetLeaderboard(Player(0)),status)
    if fail then
        set defeat="@DEFEAT@"
        call Finish(false)
    elseif win then
        call Finish(true)
    endif
endfunction

function Begin takes nothing returns nothing
    local integer i=0
    local leaderboard board=CreateLeaderboard()
    local trigger t=CreateTrigger()
    if started then
        return
    endif
    set started=true
    call DialogDisplay(Player(0),menu,false)
@CLIPS@
    call Voice(0)
    call PlayerSetLeaderboard(Player(0),board)
    call LeaderboardAddItem(board,"@HERO@  |  Бойцы",0,Player(0))
    call LeaderboardSetSizeByItemCount(board,2)
    call LeaderboardDisplay(board,true)
    call SetPlayerHandicap(Player(1),0.8+0.2*difficulty)
    if eston then
        if aspect==0 then
            set captain=CreateUnit(Player(0),'k000',-2850.,2750.,315.)
        elseif aspect==1 then
            set captain=CreateUnit(Player(0),'k001',-2850.,2750.,315.)
        else
            set captain=CreateUnit(Player(0),'k002',-2850.,2750.,315.)
        endif
        if aspect==0 then
            set price=13
            set cap=135.
            set rate=0.55
            set frost=24.
        elseif aspect==2 then
            set cap=110.
            set rate=0.4
            set frost=30.
        endif
        if difficulty==0 then
            set rate=rate*1.15
        elseif difficulty==2 then
            set rate=rate*0.8
        endif
        set pool=cap
        set raised=8
        if chapter==1 then
            set pool=cap*0.6
            set raised=0
        elseif chapter==24 then
            set pool=35.
            call SetWidgetLife(captain,260.)
        endif
        call UnitAddAbility(captain,'K001')
        call UnitAddAbility(captain,'K002')
        call UnitAddAbility(captain,'K003')
        if chapter==17 or chapter==22 then
            call UnitAddAbility(captain,'K004')
        elseif chapter==2 or chapter==26 then
            call UnitAddAbility(captain,'K005')
        endif
        call SetUnitState(captain,UNIT_STATE_MANA,pool)
        if chapter==2 or chapter==26 then
            call Say("Если не выбрать место вручную, через 45 с цитадель появится у Эстона.")
        endif
    else
        set captain=CreateUnit(Player(0),'k003',-2850.,2750.,315.)
        call UnitAddAbility(captain,'K006')
        call UnitAddAbility(captain,'K007')
    endif
    if eston then
        call SetUnitVertexColor(captain,160,210,255,255)
    endif
    call SelectUnit(captain,true)
    call PanCameraToTimed(-2850.,2750.,0.)
    call SetCameraField(CAMERA_FIELD_TARGET_DISTANCE,1900.,0.)
    call SetPlayerState(Player(0),PLAYER_STATE_RESOURCE_FOOD_CAP,100)
@SPAWN@
    set task=CreateQuest()
    call QuestSetTitle(task,"@TITLE@")
    call QuestSetDescription(task,goal)
    call QuestSetIconPath(task,"ReplaceableTextures\\CommandButtons\\BTNScrollOfTownPortal.blp")
    call QuestSetRequired(task,true)
    call QuestSetDiscovered(task,true)
    call QuestSetEnabled(task,true)
    call Mark()
@INTRO@
    call Say("|cffffd470F9  ·  "+goal+"|r")
    call TriggerRegisterTimerExpireEvent(t,clock)
    call TriggerAddAction(t,function Tick)
    call TimerStart(clock,1.,true,null)
endfunction

function Choose takes nothing returns nothing
    local integer i=0
    loop
        exitwhen i>=3 or GetClickedButton()==choices[i]
        set i=i+1
    endloop
    if i>=3 or started then
        return
    endif
    if page==0 then
        set difficulty=i
        if eston then
            set page=1
            call DialogClear(menu)
            call DialogSetMessage(menu,"Аспект Эстона")
            set choices[0]=DialogAddButton(menu,"Некромант  ·  135 маны",0)
            set choices[1]=DialogAddButton(menu,"Ледяной адмирал  ·  120 маны",0)
            set choices[2]=DialogAddButton(menu,"Император мёртвых  ·  110 маны",0)
            call DialogDisplay(Player(0),menu,true)
            return
        endif
    else
        set aspect=i
    endif
    call Begin()
endfunction

function Ask takes nothing returns nothing
    call DialogSetMessage(menu,"@TITLE@|nСложность")
    set choices[0]=DialogAddButton(menu,"Лёгкая",0)
    set choices[1]=DialogAddButton(menu,"Обычная",0)
    set choices[2]=DialogAddButton(menu,"Тяжёлая",0)
    call DialogDisplay(Player(0),menu,true)
endfunction

function main takes nothing returns nothing
    local trigger t
    call SetCameraBounds(-3328.,-3072.,3328.,3072.,-3328.,3072.,3328.,-3072.)
    call SetDayNightModels("Environment\\DNC\\DNCLordaeron\\DNCLordaeronTerrain\\DNCLordaeronTerrain.mdl","Environment\\DNC\\DNCLordaeron\\DNCLordaeronUnit\\DNCLordaeronUnit.mdl")
    call InitBlizzard()
    call SetFloatGameState(GAME_STATE_TIME_OF_DAY,10.)
    call SuspendTimeOfDay(true)
    call FogMaskEnable(false)
    call SetMapMusic("Music",true,0)
    set menu=DialogCreate()
    set clock=CreateTimer()
    set scan=CreateGroup()
    set t=CreateTrigger()
    call TriggerRegisterDialogEvent(t,menu)
    call TriggerAddAction(t,function Choose)
    set t=CreateTrigger()
    call TriggerRegisterPlayerUnitEvent(t,Player(0),EVENT_PLAYER_UNIT_SPELL_EFFECT,null)
    call TriggerAddAction(t,function Cast)
    set t=CreateTrigger()
    call TriggerRegisterPlayerUnitEvent(t,Player(0),EVENT_PLAYER_UNIT_DEATH,null)
    call TriggerRegisterPlayerUnitEvent(t,Player(1),EVENT_PLAYER_UNIT_DEATH,null)
    call TriggerAddAction(t,function Fall)
    set t=CreateTrigger()
    call TriggerRegisterPlayerUnitEvent(t,Player(0),EVENT_PLAYER_UNIT_SELECTED,null)
    call TriggerRegisterPlayerUnitEvent(t,Player(0),EVENT_PLAYER_UNIT_ISSUED_POINT_ORDER,null)
    call TriggerRegisterPlayerUnitEvent(t,Player(0),EVENT_PLAYER_UNIT_ISSUED_TARGET_ORDER,null)
    call TriggerAddAction(t,function Respond)
    set t=CreateTrigger()
    call TriggerRegisterPlayerChatEvent(t,Player(0),"-",false)
    call TriggerAddAction(t,function Shortcut)
    call TimerStart(CreateTimer(),0.2,false,function Ask)
    call TimerStart(CreateTimer(),35.,false,function Begin)
endfunction

function config takes nothing returns nothing
    call SetMapName("@TITLE@")
    call SetMapDescription("@GOAL@")
    call SetPlayers(2)
    call SetTeams(2)
    call SetGamePlacement(MAP_PLACEMENT_USE_MAP_SETTINGS)
    call DefineStartLocation(0,-2850.,2750.)
    call DefineStartLocation(1,2850.,-2750.)
    call SetPlayerStartLocation(Player(0),0)
    call SetPlayerStartLocation(Player(1),1)
    call ForcePlayerStartLocation(Player(0),0)
    call ForcePlayerStartLocation(Player(1),1)
    call SetPlayerColor(Player(0),ConvertPlayerColor(1))
    call SetPlayerColor(Player(1),ConvertPlayerColor(0))
    call SetPlayerRacePreference(Player(0),@FRIEND@)
    call SetPlayerRacePreference(Player(1),@ENEMY@)
    call SetPlayerRaceSelectable(Player(0),false)
    call SetPlayerRaceSelectable(Player(1),false)
    call SetPlayerController(Player(0),MAP_CONTROL_USER)
    call SetPlayerController(Player(1),MAP_CONTROL_COMPUTER)
    call SetPlayerTeam(Player(0),0)
    call SetPlayerTeam(Player(1),1)
endfunction
