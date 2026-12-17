import struct,json,math,random,os,zipfile
from pathlib import Path
def I(*a):return struct.pack('<'+'I'*len(a),*(x&0xffffffff for x in a))
def F(*a):return struct.pack('<'+'f'*len(a),*a)
def S(*a):return b''.join(x.encode()+b'\0' for x in a)
table=[0]*1280
seed=1048577
for i in range(256):
 for k in range(i,1280,256):
  seed=(125*seed+3)%0x2aaaab
  a=seed&65535
  seed=(125*seed+3)%0x2aaaab
  table[k]=a*65536+(seed&65535)
M=0xffffffff
def h(s,t):
 a,b=0x7fed7fed,0xeeeeeeee
 for c in s.upper().encode():
  a=(table[t*256+c]^(a+b))&M
  b=(c+a+33*b+3)&M
 return a
def enc(s,data):
 a,b=h(s,3),0xeeeeeeee
 out=b''
 for v, in struct.iter_unpack('<I',data):
  b=(b+table[1024+(a&255)])&M
  out+=I(v^(a+b))
  a=(((~a<<21)+0x11111111)|(a>>11))&M
  b=(v+33*b+3)&M
 return out
def mpq(files):
 files={**files,'(listfile)':('\r\n'.join(files)+'\r\n').encode()}
 n=64
 ht=[b'\xff'*16]*n
 bt=data=b''
 for j,(key,value) in enumerate(files.items()):
  i=h(key,0)%n
  while ht[i]!=b'\xff'*16:i=(i+1)%n
  ht[i]=I(h(key,1),h(key,2),0,j)
  bt+=I(32+len(data),len(value),len(value),0x81000000)
  data+=value
 off=len(data)+32
 return b'MPQ\x1a'+I(32,off+16*n+len(bt),3<<16,off,off+16*n,n,len(files))+data+enc('(hash table)',b''.join(ht))+enc('(block table)',bt)
chapters,story,maps,plans=json.load(open('story.json'))
import mainstory as ms
ms.expand(chapters,story,maps,plans)
melee=dict(kaz='hfoo',nov='hmil',mon='ogru',bog='hfoo',undead='uske')
ranged=dict(kaz='hrif',nov='nogr',mon='earc',bog='hmpr',undead='uskm')
def obj(old,new,fields):
 result=old.encode()+new.encode()+I(len(fields))
 for k,v in fields.items():
  t={int:0,float:1,str:3}[type(v)]
  result+=k.encode()+I(t)+{0:I,1:F,3:S}[t](v)+new.encode()
 return result
def units():
 a=[]
 def add(base,id,name,hp,**kw):
  a.append(obj(base,id,dict(unam=name,uhpm=hp,**kw)))
 troops=dict(kaz='Шашечник',nov='Гопник',mon='Багатур',bog='Заочник',undead='Матрос легиона')
 shooters=dict(kaz='Пластун',nov='Бугай с розочкой',mon='Конный лучник',bog='Ботан',undead='Мёртвый стрелок')
 for i,(mana,hp,dmg) in enumerate([(135,470,21),(120,510,24),(110,570,28)]):
  add('unec','k00'+str(i),'Адмирал Эстон',hp+250,uico='KHero.blp',umpm=mana,umpi=mana,umpr=0.,ua1b=dmg,ua1c=1.4,uabi='',usca=1.32,umvs=300)
 add({'kaz':'hkni','bog':'hmpr','nov':'hmil','mon':'orai'}[fac],'k003',hero,1150,uico='KHero.blp',uabi='',ua1b=37,ua1c=1.4,usca=1.3,umvs=300)
 add(melee['undead' if est else enemy],'k004',troops['undead' if est else enemy],310,ua1b=16,umvs=290)
 def icon(f,k):return 'K'+f+str(k)+'.blp'
 slot=dict(kaz=(1,3),nov=(1,2),mon=(2,1),bog=(2,1))
 def look(f,i):
  if f=='undead':return {}
  visual=dict(uico=icon(f,slot[f][i]),uabi='')
  if f=='mon' and i:visual['ufil']=r'Units\NightElf\Huntress\Huntress.mdl'
  return visual
 add(melee[fac],'k005',troops[fac],300 if fac=='nov' else 410,ua1b=16,umvs=365 if fac=='nov' else 290,**look(fac,0))
 add(ranged[fac],'k006',shooters[fac],520 if fac=='nov' else 310,ua1b=19,umvs=350 if fac=='mon' else 280,**look(fac,1))
 add('hhou','k007','Мёртвый квартал',430)
 add('hhou','k008','Печать волны',350)
 add('uzig','k009','Алтарь волны',1060)
 add('htow','k010','Убежище',2400)
 add('unpl','k011','Южная цитадель',2300)
 add('nvil','k012','Беженец',370,umvs=270)
 add('hmtm','k013','Повозка с грузом',1250,umvs=260,uaen=0,ufil=r'Units\Other\SupplyCart\SupplyCart.mdl')
 add('unec','k014','Адмирал Эстон',2600,ua1b=52,usca=1.65,uabi='')
 add('hhou','k015','Каменная преграда',1050,ufil=r'Doodads\Terrain\RockChunks\RockChunks0.mdl',usca=2.)
 add('nogr','k016','Болотный страж',1900,ua1b=38)
 add('hhou','k017','Запертая дверь',950,ufil=r'Doodads\LordaeronSummer\Terrain\Gate\Gate.mdl')
 add('htow','k018','Штаб противника',1850)
 add('ogru','k019','Араб',780,ua1b=32)
 for j,(f,t) in enumerate([('nov','hmil'),('mon','orai'),('bog','hmpr')],1):
  add(t,'k02'+str(j),ms.names[f],800,usca=1.25,ua1b=32)
 add(ranged[enemy],'k024',shooters[enemy],435 if enemy=='nov' else 260,ua1b=15,**look(enemy,1))
 add(melee[enemy],'k025',troops[enemy],325,ua1b=16,**look(enemy,0))
 if fac=='kaz':add('hkni','k026','Джигит',390,ua1b=20,umvs=390,uico=icon(fac,2))
 if fac=='bog':add('hfoo','k026','Старшекурсник',350,ua1b=24,umvs=335,uico=icon(fac,3))
 if fac=='mon':
  add('orai','k026','Конный копейщик',420,ua1b=24,umvs=380,uico=icon(fac,4))
  add('ogru','k027','Кешиктен',580,ua1b=18,umvs=280,usca=1.2,uico=icon(fac,3))
 return I(2,0,len(a))+b''.join(a)
def dist(x,y,a,b):
 u,v=b[0]-a[0],b[1]-a[1]
 t=max(0,min(1,((x-a[0])*u+(y-a[1])*v)/(u*u+v*v)))
 return math.hypot(x-a[0]-t*u,y-a[1]-t*v)
def road(x,y):return min(dist(x,y,a,b) for a,b in zip(route,route[1:]))
def terrain():
 data=b'W3E!'+I(11)+tiles+I(0,5)+(b'IdirIrokIsnwIiceIdki' if tiles==b'I' else b'LdrtLrokLgrsLgrdLdro')+I(2)+b'CLdiCLgr'+I(65,65)+F(-4096,-4096)
 for j in range(65):
  for i in range(65):
   x,y=(i-32)*128,(j-32)*128
   r=road(x,y)
   w=math.sin(i*.32+n)+math.cos(j*.41)+.55*math.sin((i+j)*.6)
   z=int((65 if biome=='mountain' else 16)*w*min(1,r/800))
   tile=2 if w<1 else 1
   if biome=='city' and (i%7==0 or j%7==0):tile=0
   if biome=='coast' and j<11+math.sin(i*.22)*3 or biome=='river' and abs(i-33-4*math.cos(j*.2))<4 or biome in ('ritual','snow','grave') and w<-.6:tile=3 if w<0 else 4
   if r<205:tile=0 if biome!='snow' else 4
   edge=i<5 or j<5 or i>=59 or j>=59
   data+=struct.pack('<HHBBB',8192+z,8192+16384*edge,tile,0,2)
 return data
def preview():
 from PIL import Image,ImageDraw
 import io
 pic=Image.new("RGB",(256,256),"#31485b")
 draw=ImageDraw.Draw(pic)
 def pt(x,y):return round(128+x/27),round(128-y/27)
 for y in range(0,256,2):
  for x in range(0,256,2):
   w=math.sin((x/4+1)*.32+n)+math.cos((64-y/4)*.41)
   a=int(14*w)
   draw.rectangle((x,y,x+1,y+1),fill=(83+a,113+a,138+a))
 for x,y in obstacles:
  a,b=pt(x,y)
  draw.rectangle((a-4,b-4,a+4,b+4),fill='#30485b',outline='#8098ab')
 line=[pt(*z) for z in route]
 draw.line(line,fill='#30485b',width=9)
 draw.line(line,fill='#ecdfba',width=3)
 for i,(x,y) in enumerate(line):
  draw.ellipse((x-7,y-7,x+7,y+7),fill=('#7bffe5' if i==0 else '#ff9272' if i==4 else '#ffdf86'),outline='#182d42',width=2)
 b=io.BytesIO()
 pic.convert("RGBA").save(b,format="TGA")
 return b.getvalue()
def info():
 b=I(25,1,6060)+S(title,'Kuban War',intro,'1')+F(-3328,-3072,3328,3072,-3328,3072,3328,-3072)+I(5,5,5,5,54,54,flags)+tiles+I(-1)+S('',goal,title,city)+I(0)+S('','','','')+I(0)+F(3000,5000,.5)+bytes([0,0,0,255])+I(0)+S('Default')+tiles+bytes([255]*4)+I(2)
 for i in range(2):b+=I(i,1+i,3 if est!=bool(i) else 1,1)+S(hero if not i else 'Противник')+F(*[start,end][i])+I(0,0)
 return b+I(2,0,1)+S('Кубань')+I(0,2)+S('Противник')+I(0,0,0,0)
def abilities():
 out=I(2,0,7)
 q,e=ms.skills[fac]
 qdesc=dict(kaz='Скорость на 12 с и 160 здоровья.',mon='Скорость на 12 с и конный копейщик.',nov='125 золота и новый бугай.',bog='Союзник на 35 с.')[fac]
 for j,(key,label,desc,order,art) in enumerate([
 ('Q','Поднять легион','До 4 матросов из зелёных могил рядом. 13–16 маны за каждого. Перерыв 9 с.','channel','RaiseDead'),
 ('E','Ледяной удар','После 4 воскрешений. Удар по 6 врагам рядом. 42 маны, 23 с.','thunderclap','FrostNova'),
 ('R','Воля адмирала','После 8 воскрешений. Восстанавливает союзникам 120 здоровья. 55 маны, 32 с.','roar','UnholyAura'),
 ('T','Жертва волне','Принести матроса у алтаря в жертву. Перерыв 2 с.','stomp','DeathPact'),
 ('T','Возвести цитадель','Поставить одну цитадель рядом с Эстоном.','fanofknives','Necropolis'),
 ('Q',q,qdesc+' Перерыв 24 с.','channel','Roar'),
 ('E',e,('Лечит союзников на 120.' if fac=='kaz' else 'Наносит 110 урона шести противникам рядом.')+' Перерыв 25 с.','thunderclap','Heal' if fac=='kaz' else 'ThunderClap')],1):
  id=('K00'+str(j)).encode()
  f=dict(anam=label,aher=0,alev=1,ahky=key,abpx=(j-6 if j>=6 else 3 if j==5 else j-1),abpy=2,aart='ReplaceableTextures\\CommandButtons\\BTN'+art+'.blp',atp1=label+' ['+key+']',aub1=desc,Ncl1=0.,Ncl2=0,Ncl3=1,Ncl4=0.,Ncl5=0,Ncl6=order,amcs=0,acdn=0.,adur=0.,ahdu=0.,aord=order,acat='',atat='',aeat='')
  out+=b'ANcl'+id+I(len(f))
  for k,v in f.items():
   t={str:3,int:0,float:2}[type(v)]
   out+=k.encode()+I(t,int(k.startswith('Ncl') or k in ['atp1','aub1','amcs','acdn','adur','ahdu']),int(k[-1]) if k.startswith('Ncl') else 0)+{3:S,0:I,2:F}[t](v)+id
 return out
def scenario():
 lines=[]
 def add(s):lines.append('    '+s)
 def place(id,x,y,owner=0,var=''):
  add((('set '+var+'=') if var else 'call ')+f"CreateUnit(Player({owner}),'{id}',{x}.,{y}.,270.)")
 def guards(x,y,k):add(f'call Squad({k}+difficulty,{x}.,{y}.,false)')
 for j,(x,y) in enumerate(points+[end],1):
  add(f'set px[{j}]={x}.')
  add(f'set py[{j}]={y}.')
 for j in range((3 if n==1 else 3 if n==24 else 10) if est else 12):
  place('k004' if est else ('k006' if j%3==0 else {'mon':'orai','kaz':'k005','nov':'k005','bog':'k005'}[fac]),-3000+95*(j%4),2520-90*(j//4))
 if est:
  for x,y in [start]+points+[end]:
   for j in range(8 if n!=1 or (x,y)!=start else 4):
    add(f'call Grave({x-170+j%4*110}.,{y+160-j//4*290}.)')
 if mode=='raise':
  goal='Q у зелёных могил. Поднять 12 матросов, разрушить 6 ферм, взять рукопись в третьем квартале и выйти на юго-восток с 8 бойцами.'
  for j,(x,y) in enumerate(points):
   for k in range(2):place('k007',x+(-320 if k==0 else 320),y,1,f'sites[{2*j+k+1}]')
   if j:guards(x,y,j)
  add('call AddSpecialEffect("Objects\\\\InventoryItems\\\\tome\\\\tome.mdl",px[3],py[3])')
  tick='''
    loop
        exitwhen i>6
        if Live(sites[i]) then
            set left=left+1
        endif
        set i=i+1
    endloop
    if raised>=4 then
        call Middle()
    endif
    if Near(captain,px[3],py[3]) and not relic then
        set relic=true
        call Say("Рукопись у Эстона. Выход на юго-востоке.")
    endif
    if step<=3 and not Live(sites[step*2]) and not Live(sites[step*2-1]) and (step!=3 or relic) then
        set pool=RMinBJ(cap,pool+48.)
        call Say("Квартал очищен. Эстон получил 48 маны.")
        set step=step+1
        call Mark()
    endif
    set status="Поднято "+I2S(raised)+"/12   Фермы "+I2S(6-left)+"/6"
    set win=left==0 and raised>=12 and relic and army>=8 and Near(captain,px[4],py[4])
'''
 elif mode in ('defend',):
  goal='Защитить убежище в течение 150 секунд и отбить пять волн.'
  place('k010',-2450,2410,0,'base')
  add('set px[1]=-2450.')
  add('set py[1]=2410.')
  tick='''
    if elapsed>=10+wave*28 and wave<5 then
        set wave=wave+1
        call Squad(3+wave+difficulty,-800.,1450.+I2R(ModuloInteger(wave,2))*1100.,true)
        call PingMinimap(-800.,1450.,4.)
    endif
    if wave>=1 then
        call Middle()
    endif
    set status="Оборона "+I2S(elapsed)+"/150   Волны "+I2S(wave)+"/5"
    set fail=not Live(base)
    set win=elapsed>=150
'''
 elif mode in ('ritual','sacrifice','gather'):
  target=14 if n==22 else 8
  if mode=='gather':
   goal='Поднять счётчик воскрешений до 22 и сохранить 20 бойцов. Ищите зелёные могилы.'
   tick='''
    set status="Поднято "+I2S(raised)+"/22   Нужно 20 бойцов"
    if raised>=14 then
        call Middle()
    endif
    if close and step<4 then
        set pool=cap
        set step=step+1
        call Mark()
    endif
    set win=raised>=22 and army>=20
'''
   for x,y in points:guards(x,y,2)
  else:
   goal=f'Подвести матросов и Эстона к алтарю. Жертва каждые 5 с, клавиша T ускоряет обряд. Нужно {target}.'+(' Выжить до 300-й секунды.' if n==22 else '')
   place('k009',*points[0],'PLAYER_NEUTRAL_PASSIVE','sites[1]')
   add('call SetUnitInvulnerable(sites[1],true)')
   guards(*points[0],2)
   tick=f'''
    set status="Жертвы "+I2S(offered)+"/{target}"
    if offered>={target//2} then
        call Middle()
    endif
    set win=offered>={target}
'''
   if n==22:tick+='''
    set status=status+"   "+I2S(300-elapsed)+" с"
    if ModuloInteger(elapsed,60)==0 and elapsed<300 then
        call Squad(2+difficulty,px[2],py[2],true)
    endif
    set fail=elapsed>=300 and not win
    set win=win and elapsed>=300
'''
 elif mode in ('interrupt','assault'):
  goal='Сломать две печати и разрушить алтарь за 420 секунд.' if n==23 else 'Уничтожить три укрепления.'
  for j,(x,y) in enumerate(points,1):
   place('k009' if n==23 and j==1 else 'k008',x,y,1,f'sites[{j}]')
   guards(x+250,y,3)
  if n==23:
   add('set step=2')
   add('call SetUnitInvulnerable(sites[1],true)')
  tick='''
    if chapter==23 and not Live(sites[2]) and not Live(sites[3]) then
        call SetUnitInvulnerable(sites[1],false)
    endif
    if step<=3 and not Live(sites[step]) then
        call Middle()
        set step=step+1
        if step==4 and chapter==23 then
            call SetUnitInvulnerable(sites[1],false)
            set step=1
        endif
        call Mark()
    endif
    set status="Разрушь укрепление "+I2S(step)+"/3"
    set win=not Live(sites[1]) and not Live(sites[2]) and not Live(sites[3])
    if chapter==23 then
        set status="До волны "+I2S(420-elapsed)+" с"
        set fail=elapsed>=420 and not win
    endif
'''
 else:
  base=mode in ('base','final')
  escort=mode=='escort'
  total=2 if escort or mode=='retreat' else 3
  need=1 if mode in ('retreat','base','final') else 0 if escort else 2 if mode=='scout' else 3
  seconds=dict(scout=8,research=22,capture=20,supply=12,search=16,base=10,final=10).get(mode,5)
  count=18 if n==26 else 10
  goal=(f'Клавишей T возвести цитадель. Занять 3 узла героем с бойцом по 10 с. Защитить цитадель 60 с и собрать {count} бойцов.' if base else 'Провести героя и троих из пяти беженцев через две стоянки (по 5 с) к выходу.' if escort else f'{intro} Герой и отряд должны удержать {total} рубежа по {seconds} с, затем идти к выходу. Бойцов рядом с героем — минимум {need}.')
  if escort:
   for j in range(1,6):place('k012',-3100+100*j,2900,0,f'people[{j}]')
  for j,(x,y) in enumerate(points[:total],1):
   guards(x+230,y,1 if mode=='retreat' else j+1)
   if mode=='capture':place('k007',x-200,y,1)
  if total==2:add('set px[3]=px[4]\n    set py[3]=py[4]')
  tick='''
    loop
        exitwhen i>5
        if Live(people[i]) then
            set left=left+1
            if Near(people[i],x,y) then
                set cargo=cargo+1
            endif
        endif
        set i=i+1
    endloop
''' if escort else ''
  if escort:tick+='    set fail=left<3\n'
  condition='cargo>=3' if escort else f'nearby>={need}'
  tick+=f'''
    if step<={total} then
        if safe and close and {condition} then
            set held=held+1
        else
            set held=IMaxBJ(0,held-1)
        endif
        set status="Рубеж "+I2S(step)+"/{total}   "+I2S(held)+"/{seconds} с"
        if held>={seconds} then
            call Middle()
            call Say("Рубеж взят.")
            set held=0
            set step=step+1
            call Mark()
            call SetWidgetLife(captain,GetWidgetLife(captain)+160.)
'''
  if est:tick+="            set pool=RMinBJ(cap,pool+10.)\n"
  if total==2:tick+='            call Squad(1+difficulty,x-550.,y+350.,true)\n'
  if mode=='supply':tick+="            call CreateUnit(Player(0),'k005',x,y,0.)\n"
  if not base:
   tick+=f'''        endif
    else
        set status="Выход  ·  {'Беженцы' if escort else 'Бойцы'} "+I2S({'cargo' if escort else 'nearby'})+"/{3 if escort else need}"
        set win=close and {condition} and safe
    endif
'''
  else:
   tick+=f'''        endif
    else
        if Live(base) and Count(1,GetUnitX(base),GetUnitY(base),600.)==0 then
            set held=held+1
            if ModuloInteger(held,6)==0 and army<30 then
                call CreateUnit(Player(0),'k004',GetUnitX(base),GetUnitY(base),0.)
            endif
        else
            set held=0
        endif
        set status="Цитадель "+I2S(held)+"/60   Нужно {count}"
        set win=held>=60 and army>={count}
    endif
    if step>3 and Live(base) then
        set px[4]=GetUnitX(base)
        set py[4]=GetUnitY(base)
        if held==1 then
            call Mark()
        endif
    endif
    if wave<6 and elapsed>=60+wave*55 then
        set wave=wave+1
        call Squad(2+wave+difficulty,2700.,2550.,true)
    endif
    set fail=base!=null and not Live(base)
'''
 return lines,goal,tick
def clean(x):return x.replace('"','«').replace('\\','/').replace('\n',' ')
def dialogue(k):
 return '\n'.join('    set speech[lastLine]="|cff8cdefe'+clean(a)+'|r  '+clean(b)+'"\n    set lastLine=lastLine+1' for a,b,*_ in story[n-1][k])
def script(campaign):
 s=Path('core.j').read_text()
 s=s.replace('-2850.,2750.',f'{start[0]}.,{start[1]}.').replace('2850.,-2750.',f'{end[0]}.,{end[1]}.')
 s=s.replace("set u=CreateUnit(Player(1),'k004'","set u=CreateUnit(Player(1),'k025'")
 clips='\n'.join(f'    set clips[{i}]=CreateSound("K{voice}{i}.wav",false,false,false,10,10,"")' for i in range(10 if voice=="kaz" else 7))
 outro='''
        loop
            exitwhen nextLine>=lastLine
            call Say(speech[nextLine])
            set nextLine=nextLine+1
            call TriggerSleepAction(6.)
        endloop'''
 reason='Уничтожена база. Оставь у неё резерв.' if mode in ('defend','base','counter','final','evacuate','economy') else 'Потеряна повозка.' if main and mode=='escort' else 'Выжило меньше трёх беженцев.' if mode=='escort' else 'Время вышло. Попробуй пройти рубежи быстрее.'
 for key,v in dict(DEFEAT=reason,SIDE=str(pic),CLIPS=clips,EST=str(est).lower(),N=str(n),GOAL=goal,TITLE=title,HERO=hero,FRIEND='RACE_PREF_UNDEAD' if est else 'RACE_PREF_HUMAN',ENEMY='RACE_PREF_HUMAN' if est else 'RACE_PREF_UNDEAD',NEXT=f'        call SetNextLevelBJ("Echo{n+1:02}.w3x")' if campaign and n<26 else '',MID=dialogue(1),INTRO=dialogue(0),OUTRO=dialogue(2)+outro,TICK=tick,SPAWN='\n'.join(lines)).items():s=s.replace('@'+key+'@',v)
 assert '@' not in s
 if not campaign and n not in (26,60):
  nxt=f'Main{n-25:02}' if main else f'Echo{n+1:02}'
  s=s.replace('call CustomVictoryBJ(Player(0),true,true)',f'call ChangeLevel("Maps/Kuban/{nxt}.w3x",false)')
 return s.encode()
start=(-2850,2750)
end=(2850,-2750)
flags=0x4870
out=Path('KubanEcho')
out.mkdir(exist_ok=True)
campaign={}
name='Война за Кубань — Эхо'
w3f=I(1,1,6060)+S(name,'Три уровня','Kuban War','26 глав. Затопленная Кубань скована льдом. В Новороссийске Эстон собирает свой первый легион.')+I(2,0)+S('','')+I(0)+S('')+I(0)+F(3000,5000,.5)+I(0,0,26)
book=[]
menu=['struct Chapter { LPCWSTR name,place,hero,goal,quote; int pic; } chapters[]={']
Path('scripts').mkdir(exist_ok=True)
for n,(ch,m,p) in enumerate(zip(chapters,maps,plans),1):
 short,fac,mode,city,intro=ch
 main=n>26
 d=ms.rows[n-27] if main else None
 title=f'{n-26 if main else n:02} · {short}'
 tiles=b'L' if main and d['map'][0] not in ('cellar','flood') else b'I'
 if main:start,end=[(round((x-.5)*6720),round((.5-y)*6720)) for x,y in d['map'][1:3]]
 biome,coords,district=m
 hero=ms.names[fac] if main else story[n-1][0][0][0]
 est=hero=='Эстон'
 points=[(round((x-.5)*6720),round((.5-y)*6720)) for x,y in coords]
 route=[start]+points+[end]
 voice='undead' if est else fac
 pic=['kaz','nov','mon','bog','undead'].index(voice)+11
 enemy=('undead' if d['id'] in [4,29,30,31,32,33] else d['e']) if main else fac if est else 'undead'
 lines,goal,tick=ms.mission(d,start,end,points) if main else scenario()
 menu.append('{'+','.join('L'+json.dumps(v,ensure_ascii=False) for v in [short,city+'   /   '+district,hero,goal,story[n-1][0][0][1]])+','+str(pic)+'},')
 rng=random.Random(n)
 obstacles=[]
 for j in range(p[0]*12):
  if len(obstacles)>=p[0]:break
  x,y=rng.randint(-12,12)*256,rng.randint(-11,11)*256
  if road(x,y)<490 or min(math.dist((x,y),z) for z in route)<680 or any(math.dist((x,y),z)<320 for z in obstacles):continue
  obstacles.append((x,y))
  if biome in ('city','fort','rail','camp','coast'):
   t=rng.choice(['hhou','hhou','hlum','hbar'])
   lines.append(f"    call SetUnitInvulnerable(CreateUnit(Player(PLAYER_NEUTRAL_PASSIVE),'{t}',{x}.,{y}.,270.),true)")
  else:
   for j in range(3):lines.append(f"    call CreateDestructable('ITtw',{x+j*80-80}.,{y+rng.randint(-85,85)}.,0.,1.3,0)")
 if main:lines=[v.replace('ITtw','LTlt') for v in lines]
 file=f'Main{n-26:02}.w3x' if main else f'Echo{n:02}.w3x' 
 if not main:w3f+=I(1)+S(f'Глава {n} · {city}',short,file)
 book.append(title+'  —  '+city+'\n'+hero+' · '+district+'\n'+goal)
 header=(b'HM3W'+I(0)+S(title)+I(flags,2)).ljust(512,b'\0')
 pathing=bytes(14 if min(i,j,255-i,255-j)<20 else 0 for j in range(256) for i in range(256))
 files={'war3mapPreview.tga':preview(),'war3map.w3i':info(),'war3map.w3e':terrain(),'war3map.wpm':b'MP3W'+I(0,256,256)+pathing,'war3map.shd':bytes(65536),'war3map.doo':b'W3do'+I(8,11,0,0,0),'war3mapUnits.doo':b'W3do'+I(8,11,0),'war3map.w3u':units(),'war3map.w3a':abilities(),'war3map.wts':b'\r\n'}
 files['KHero.blp']=Path(voice+'.blp').read_bytes()
 for f in {fac,enemy}-{'undead'}:
  for path in Path('.').glob(f+'[1-4].blp'):files['K'+path.name]=path.read_bytes()
 for i in range(10 if voice=='kaz' else 7):files[f'K{voice}{i}.wav']=Path(f'{voice}{i}.wav').read_bytes()
 (Path('scripts')/(file[:-4]+'.j')).write_bytes(script(False))
 for linked in ([False] if main else [False,True]):
  files['war3map.j']=script(linked)
  data=header+mpq(files)
  if linked:campaign[file]=data
  else:(out/file).write_bytes(data)
w3f+=I(26)+b''.join(b'\0'+S(k) for k in campaign)
campaign['war3campaign.w3f']=w3f
outer=(b'HM3W'+I(0)+S(name)+I(0x4000,1)).ljust(512,b'\0')
Path('KubanEcho131.w3n').write_bytes(outer+mpq(campaign))
Path('chapters.txt').write_text('ОСНОВНАЯ ИСТОРИЯ\n\n'+'\n\n'.join(book[26:])+'\n\nЭХО\n\n'+'\n\n'.join(book[:26]))
with open('dialogues.txt','w') as stream:
 for i in list(range(26,60))+list(range(26)):
  print(book[i].splitlines()[0],file=stream)
  for part in story[i]:
   for speaker,line,*rest in part:print(speaker+' — '+line,file=stream)
  print(file=stream)

Path('port2/data.h').write_text('\n'.join(menu+['};']))
