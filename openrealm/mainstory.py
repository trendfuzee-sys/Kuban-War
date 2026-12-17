import json
rows=json.load(open('main.json'))
names=dict(kaz='Данил',nov='Кровчински',mon='Субидей',bog='Богдан')
skills=dict(kaz=('Рубить бутылки','Казачий завтрак'),nov=('Сдать бутылки','Белая горячка'),mon=('Тумен','Залп стрел'),bog=('Позвать Араба','Сессия'))
def expand(chapters,story,maps,plans):
 for d in rows:
  f=d['p'];area,a,b,points,desc=d['map']
  loc=desc.split('|')[0]
  chapters.append([d['t'],f,d['mode'],loc,d['tx']])
  lines=d['lines'];k=max(1,len(lines)//3)
  story.append([lines[:k],lines[k:2*k],lines[2*k:]])
  if len(points)<3:
   path=[a]+points+[b]
   while len(path)<5:
    i=max(range(1,len(path)),key=lambda i:sum((x-y)**2 for x,y in zip(path[i],path[i-1])))
    path.insert(i,[(x+y)/2 for x,y in zip(path[i],path[i-1])])
   points=path[1:-1]
  maps.append((area,points,' · '.join(desc.split('|')[1:]) or loc))
  plans.append([24 if area in ('swamp','village','ruin') else 16])
def mission(d,start,end,points):
 mode=d['mode'];uid=d['id'];sx,sy=start;ex,ey=end
 lines=[]
 def add(s):lines.append('    '+s)
 def unit(id,x,y,player=0,target=''):
  add((('set '+target+'=') if target else 'call ')+f"CreateUnit(Player({player}),'{id}',{x}.,{y}.,270.)")
 def mark(x,y,i):
  add(f'set px[{i}]={x}.')
  add(f'set py[{i}]={y}.')
 for i,(x,y) in enumerate(points+[end],1):mark(x,y,i)
 home=mode in ('base','defend','economy','counter','evacuate','tide')
 for j in range(9 if home else 12):
  kind='k006' if j%3==0 else 'k005'
  if d['p']!='nov' and j%4==1:kind='k026'
  if d['p']=='mon' and j==2:kind='k027'
  unit(kind,sx-180+95*(j%5),sy+160+92*(j//5))
 if home:
  unit('htow',sx,sy-365,0,'base')
  unit('ngol',sx+(850 if sx<0 else -850),sy-265,'PLAYER_NEUTRAL_PASSIVE','mine')
  add('call SetResourceAmount(mine,24000)')
  add('call SetPlayerState(Player(0),PLAYER_STATE_RESOURCE_GOLD,350)')
  add('call SetPlayerState(Player(0),PLAYER_STATE_RESOURCE_LUMBER,600)')
  for j in range(4):unit('hpea',sx-165+95*j,sy-90)
  if mode!='economy':unit('hbar',sx+(510 if sx<0 else -510),sy-420)
 goal=d['tx']+'. '
 if mode=='economy':
  mark(sx,sy-365,1)
  goal+='Поручи рабочим добычу золота. Найми ещё двоих в ратуше и построй казарму.'
  tick='''
    set left=Owned('hpea')
    set cargo=GetPlayerState(Player(0),PLAYER_STATE_RESOURCE_GOLD)
    if left>=5 or Owned('hbar')>0 then
        call Middle()
    endif
    set status="Рабочие "+I2S(left)+"/6   Золото "+I2S(cargo)+"/450   Казармы "+I2S(Owned('hbar'))
    set fail=not Live(base)
    set win=left>=6 and cargo>=450 and Owned('hbar')>0
'''
 elif mode in ('defend','counter','evacuate'):
  duration={2:300,12:210,19:480,26:420,31:300}[uid]
  waves=duration//30
  mark(sx,sy-365,1)
  goal+=f'Обороняй ратушу {duration} с. Волны идут каждые 30 с.'
  tick=f'''
    if wave<{waves} and elapsed>=10+30*wave then
        set wave=wave+1
        set i=2+ModuloInteger(wave,3)
        call Squad(3+difficulty+wave/3,px[i],py[i],true)
        call PingMinimap(px[i],py[i],6.)
        if wave==2 then
            call Middle()
        endif
    endif
    set fail=not Live(base)
    set status="Волна "+I2S(wave)+"/{waves}   "+I2S({duration}-elapsed)+" с"
    set win=elapsed>={duration}
'''
  if mode=='evacuate':
   goal+='Затем выведи Данила к порту.'
   tick+='''
    if win then
        if step==1 then
            set step=4
            call Mark()
            call Say("Станица удержана. Данилу пора к порту!")
        endif
        set fail=false
        set status="Уходите к порту"
        set win=Near(captain,px[4],py[4])
    endif
'''
 elif mode=='tide':
  goal+='Через минуту придёт волна. После прилива доберись до мелководья с тремя спутниками.'
  mark(sx,sy,1)
  tick='''
    set status="До прилива "+I2S(60-elapsed)+" с"
    if elapsed==48 then
        call Say("Вода идёт! Собери отряд у Данила.")
    endif
    if elapsed==60 then
        call KillUnit(base)
        call SetWaterBaseColor(45,115,180,255)
        set step=4
        call Mark()
        call Middle()
    endif
    if elapsed>=60 and elapsed<72 then
        call DestroyEffect(AddSpecialEffect("Abilities\\\\Spells\\\\Other\\\\CrushingWave\\\\CrushingWaveDamage.mdl",GetUnitX(captain),GetUnitY(captain)))
        call SetWidgetLife(captain,GetWidgetLife(captain)-12.)
        set status="Прилив "+I2S(72-elapsed)+" с"
    elseif elapsed>=72 then
        set status="Мелководье   "+I2S(nearby)+"/3"
        set win=close and nearby>=3
    endif
'''
 else:
  if mode=='dungeon':goal+=' Сначала зачисти три точки героем.'
  if mode=='escort':
   unit('k013',sx+200,sy,0,'people[1]')
   goal+='Веди повозку и героя через три стоянки к выходу. Потеря повозки означает поражение.'
  elif mode=='rescue':goal+='Зачисти три точки героем. Освобождённые присоединятся к тебе. Выведи героя и трёх бойцов.'
  elif mode=='capture':goal+='Удерживай три точки по 12 с героем с двумя бойцами.'
  elif mode=='dungeon':goal+={6:'Уничтожь каменную стену в конце пути.',18:'После убийства стража подойди за корнем.',25:'Забери ключи на пути к двери и выбей её.',32:'Собери документы на трёх стоянках и разрушь заставу.'}[uid]
  elif mode=='boss':goal+='Уничтожь две печати, затем атакуй Эстона. Не стой рядом с ним во время ледяного удара.'
  elif uid==24:goal+='Зачисти три рубежа и подойди к узлу.'
  elif mode=='base':goal+='Сохрани ратушу. Уничтожь обе башни и вражеский штаб.'
  else:goal+='Пройди три рубежа и уничтожь штаб.'
  for j,(x,y) in enumerate(points,1):
   add(f'call Squad({j+1}+difficulty,{x+130}.,{y}.,false)')
   if mode in ('base','boss') and j<=2:unit('hgtw' if mode=='base' else 'k008',x-100,y,1,f'sites[{j}]')
   if mode=='rescue':
    unit(('k02'+str(j)) if uid==30 else 'k012',x-140,y,'PLAYER_NEUTRAL_PASSIVE',f'people[{j}]')
    add(f'call SetUnitInvulnerable(people[{j}],true)')
   if mode=='dungeon':add(f'call AddSpecialEffect("Objects\\\\InventoryItems\\\\tome\\\\tome.mdl",px[{j}],py[{j}])')
  if mode in ('raid','base','dungeon','boss') and uid!=24:
   unit({4:'k014',6:'k015',18:'k016',25:'k017'}.get(uid,'k018'),ex,ey,1,'sites[4]')
   if mode=='boss':add('call SetUnitInvulnerable(sites[4],true)')
   if mode=='base':add(f'call Squad(5+difficulty,{ex}.,{ey}.,false)')
  if mode in ('base','boss'):
   tick='''
    if step<=2 and not Live(sites[step]) then
        call Middle()
        set step=step+1
        if step==3 then
            set step=4
            call SetUnitInvulnerable(sites[4],false)
            call Say("Путь открыт. Уничтожь последнюю цель!")
        endif
        call Mark()
    endif
    if step==4 then
        set status="Уничтожь штаб"
    else
        set status="Разрушь укрепление "+I2S(step)+"/2"
    endif
    set win=step==4 and not Live(sites[4])
'''
   if mode=='base':tick+='''
    set fail=not Live(base)
    if ModuloInteger(elapsed,75)==0 and not win then
        call Squad(3+difficulty,px[4],py[4],true)
    endif
'''
   else:tick+='''
    if step==4 then
        set status="Эстон   "+I2S(R2I(GetWidgetLife(sites[4])))+" HP"
        if not win and ModuloInteger(elapsed,18)==0 then
            call Squad(2+difficulty,px[4],py[4],true)
            if IsUnitInRangeXY(captain,GetUnitX(sites[4]),GetUnitY(sites[4]),600.) then
                call UnitDamageTarget(sites[4],captain,95.,true,false,ATTACK_TYPE_NORMAL,DAMAGE_TYPE_MAGIC,null)
            endif
        endif
    endif
'''
  else:
   wait=12 if mode=='capture' else 2
   extra={'escort':' and Near(people[1],x,y)','capture':' and nearby>=2'}.get(mode,'')
   action=''
   if mode=='rescue':action='''
                call SetUnitOwner(people[step],Player(0),true)
                call SetUnitInvulnerable(people[step],false)
                call CreateUnit(Player(0),'k005',x,y,90.)
                call CreateUnit(Player(0),'k006',x,y,90.)
                call Say("Спасённые присоединились к отряду.")'''
   if mode=='dungeon':action='\n                call Say("Найдена улика "+I2S(step)+"/3.")'
   endcond={'rescue':'close and nearby>=3','escort':'close and Near(people[1],x,y)','capture':'true'}.get(mode,'not Live(sites[4])')
   if uid==24:endcond='close and safe'
   if uid==18:endcond='close and not Live(sites[4])'
   tick=f'''
    if step<=3 then
        set status="Точка "+I2S(step)+"/3   "+I2S(held)+"/{wait} с"
        if close and safe{extra} then
            set held=held+1
            if held>={wait} then
                call Middle(){action}
                set step=step+1
                set held=0
                call Mark()
                call SetWidgetLife(captain,GetWidgetLife(captain)+140.)
            endif
        else
            set held=0
        endif
    else
        set status="Финал   {d['tx']}"
        set win={endcond}
    endif
'''
   if mode=='escort':tick+='    set fail=not Live(people[1])\n'
   if uid==10:tick+='    set status=status+"   "+I2S(720-elapsed)+" с"\n    set fail=elapsed>=720 and step<=3\n'
 return lines,goal,tick
