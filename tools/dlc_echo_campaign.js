/* KW_ECHO_CAMPAIGN_146: independent DLC mission, using existing RTS simulation. */
(()=>{
'use strict';
const KEY='kw.echo.progress.v1';
let state=null;
const active=()=>!!state&&mis?.echo===true;
const limit=30, maxEssence=100;
const specs=[
 {nm:'Восставший',hp:85,dmg:10,ar:0,sp:70,rng:23,acd:1.3},
 {nm:'Мёртвый воин',hp:145,dmg:14,ar:2,sp:62,rng:24,acd:1.25},
 {nm:'Мёртвый стрелок',hp:80,dmg:12,ar:0,sp:67,rng:165,acd:1.6}
];
function progress(){try{return JSON.parse(localStorage.getItem(KEY)||'{}')||{}}catch(_){return {}}}
window.KWEchoProgress=progress;
const pane=document.createElement('section');pane.id='kwEchoBattle';pane.hidden=true;
pane.style.cssText='position:fixed;top:66px;left:50%;transform:translateX(-50%);z-index:11;width:min(460px,48vw);padding:10px 14px;background:linear-gradient(145deg,#203b49f5,#101e29f5);border:1px solid #90bdcf;color:#e5f4fa;box-shadow:0 6px 20px #0008;font:13px/1.35 Segoe UI,sans-serif;text-align:center;border-radius:5px';
pane.innerHTML='<b style="color:#c7ecff;font:700 16px Georgia">МЁРТВЫЕ УЛИЦЫ</b><div data-stat style="margin:5px"></div><div style="background:#12232e;height:5px;margin:6px 0"><div data-energy style="height:5px;background:#8bc9e0;width:60%"></div></div><div data-actions style="display:flex;gap:6px;justify-content:center;flex-wrap:wrap"></div><div data-hint style="color:#aac9d8;margin-top:6px"></div>';
document.body.append(pane);
const actions=pane.querySelector('[data-actions]');
const buttons=['Q · Воскрешение','E · Ледяной удар','R · Воля адмирала'].map((name,i)=>{const b=document.createElement('button');b.className='b';b.textContent=name;b.style.cssText='font-size:12px;padding:7px;border:1px solid #81a8bb;background:#284655;color:#dff5ff';b.onclick=()=>cast(i);actions.append(b);return b});
const living=()=>E.filter(u=>!u.dead&&u.team===0&&u.echoUndead);
const hero=()=>state?.hero;
const near=(a,b,r)=>Math.hypot(a.x-b.x,a.y-b.y)<=r;
function corpse(x,y,kind=0){state.corpses.push({x,y,kind,used:false});}
function undead(x,y,kind){
 const d=specs[kind],u=unit(0,kind===2?'kaz':'nov',kind===2?2:kind===1?1:0,x,y);
 Object.assign(u,{echoUndead:true,echoKind:kind,nm:d.nm,mh:d.hp,hp:d.hp,dmg:d.dmg,ar:d.ar,sp:d.sp,rng:d.rng,acd:d.acd,pj:kind===2?'arrow':null,wk:false,gd:0,sn:'agg'});
 u.spec={...u.spec,c:'#526e79',p:'#344752',sk:'#a3ced5',m:null,w:kind===2?'bow':'sabre'};
 return u;
}
function cast(i){
 const h=hero(),a=state;if(!active()||!run||paused||!h||h.dead||h.st>0||t<a.ready[i])return;
 if(i===0){
  const pool=a.corpses.filter(c=>!c.used&&near(h,c,180)).sort((x,y)=>D(h,x)-D(h,y));
  const n=Math.min(4,pool.length,Math.floor(a.essence/10),limit-living().length);
  if(n<=0){toast('Нужны тела рядом, эссенция и свободный лимит');return}
  for(const c of pool.slice(0,n)){c.used=true;undead(c.x,c.y,c.kind);a.essence-=10;a.raised++;FX.push({ty:'r',x:c.x,y:c.y,rad:32,l:.8,c:'#8de6ff'})}
  a.ready[0]=t+8;toast('Восстало: '+n);sfx(190,.3,'triangle');
 }else if(i===1){
  if(a.raised<4||a.essence<25)return;
  const targets=E.filter(u=>u.k==='u'&&u.team===1&&!u.dead&&near(h,u,165)).sort((x,y)=>D(h,x)-D(h,y)).slice(0,8);
  if(!targets.length){toast('Рядом нет противников');return}
  a.essence-=25;a.ready[1]=t+16;for(const u of targets){hit(u,42,h);if(!u.dead)u.sl=Math.max(u.sl||0,4)}
  FX.push({ty:'r',x:h.x,y:h.y,rad:165,l:1,c:'#a9eaff'});
 }else{
  if(a.raised<8||a.essence<30)return;
  const us=living().filter(u=>near(h,u,220));if(!us.length){toast('Рядом нет армии');return}
  a.essence-=30;a.ready[2]=t+24;for(const u of us){u.bf=Math.max(u.bf||0,6);u.hp=Math.min(u.mh,u.hp+18)}
  FX.push({ty:'r',x:h.x,y:h.y,rad:220,l:1,c:'#95c9ed'});
 }
}
const priorHit=hit;hit=function(target,damage,source){
 if(!active())return priorHit(target,damage,source);
 if(!target||target.dead||!source)return;
 const was=target.dead;
 const result=priorHit(target,damage,source);
 if(!was&&target.dead){
  if(target.team===1&&target.k==='u'&&!target.echoUndead)corpse(target.x,target.y,target.rng>60?2:1);
  if(target.echoRuin){state.destroyed++;state.essence=Math.min(maxEssence,state.essence+12);state.ruins.push({x:target.x,y:target.y,r:target.r});}
 }
 return result;
};
const priorAI=ai;ai=function(dt){
 if(!active())return priorAI(dt);
 if(!run||t<state.aiAt)return;state.aiAt=t+.65;
 const own=E.filter(u=>!u.dead&&u.team===0&&u.k==='u');
 for(const u of E){if(u.dead||u.team!==1||u.k!=='u')continue;
  const target=own.filter(v=>near(u,v,245)||near(u,v,390)&&near(u,u.echoHome,210)).sort((a,b)=>D(u,a)-D(u,b))[0];
  if(target){u.tg=target;u.o='a';u.auto=0}
  else if(!u.tg||u.tg.dead||!near(u,u.echoHome,350)){u.tg=null;u.o='m';u.tx=u.echoHome.x;u.ty=u.echoHome.y}
 }
};
function terrain(){
 const canvas=document.createElement('canvas');canvas.width=WW;canvas.height=WH;const c=canvas.getContext('2d'),random=seeded(61027);
 c.fillStyle='#a5bbc3';c.fillRect(0,0,WW,WH);
 for(let i=0;i<2300;i++){const x=random()*WW,y=random()*WH,r=10+random()*45;c.fillStyle=i%3?'#dce9ec27':'#46617018';c.beginPath();c.ellipse(x,y,r,r*.55,0,0,7);c.fill()}
 c.fillStyle='#657b85';for(const y of [420,850,1220])c.fillRect(0,y-36,WW,72);for(const x of [430,1050,1740,2300])c.fillRect(x-34,0,68,WH);
 c.strokeStyle='#c9dce14d';c.lineWidth=2;for(let i=0;i<170;i++){const x=random()*WW,y=random()*WH;c.beginPath();c.moveTo(x,y);c.lineTo(x+20,y+10);c.lineTo(x+38,y-4);c.stroke()}
 TR=canvas;
}
function building(x,y,i){
 const b=bld(1,i%2?'nov':'bog',i%3===0?'b':'s',x,y,1);
 Object.assign(b,{echoRuin:true,nm:['Замёрзший склад','Покинутый дом','Разрушенная мастерская'][i%3],mh:180+(i%3)*35,hp:180+(i%3)*35,ar:1});
 return b;
}
function guard(x,y,kind){
 const u=unit(1,'kaz',kind?2:0,x,y);u.echoHome={x,y};u.nm=kind?'Стрелок выживших':'Защитник';u.mh=u.hp=kind?90:125;u.dmg=kind?12:13;u.sn='def';u.gd=0;return u;
}
function launch(){
 if(window.kubanOnlineAlpha?.currentMatch){toast('Сначала завершите сетевую игру');return}
 if(active())mis.echo=false;
 state=null;
 start('nov','kaz',1,-1,{g:300,size:1,biome:3,n:false});
 if(!run)return;
 state={essence:60,ready:[0,0,0],corpses:[],ruins:[],raised:0,destroyed:0,aiAt:0,relic:false,exit:{x:WW-170,y:WH-190},hero:null};
 mis.echo=true;mis.q=[];mis.map='Замёрзший город · Мёртвые улицы';mis.inc=1;
 E=[];FX=[];IT=[];DEC=[];sel=[];groups={};gold=[0,0];UP=[[0,0],[0,0]];uid=0;place=null;amode=0;
 PONDS=[];layout.obstacles=[];layout.routes=[];layout.bases=[{x:200,y:230},{x:WW-170,y:WH-190}];
 const h=unit(0,'nov',9,210,210);state.hero=h;
 Object.assign(h,{nm:'Адмирал Эстон',mh:620,hp:620,dmg:32,ar:3,sp:78,acd:1.1});
 h.base={mh:620,dmg:32,ar:3,sp:78,acd:1.1};h.spec={...h.spec,c:'#192b40',p:'#263d50',sk:'#b5dce2',h:'cap',w:'sabre',x:'gold'};
 for(const [x,y,k] of [[295,235,0],[325,260,0],[345,210,0],[360,280,0],[570,420,1],[620,460,0],[665,410,2],[690,470,0],[990,700,1],[1030,740,2],[1090,700,0],[1150,770,1],[1510,900,2],[1570,950,0],[1630,910,1],[2050,1160,1],[2090,1220,2],[2160,1160,0],[2250,1290,1],[2300,1350,2]])corpse(x,y,k);
 [[580,255],[720,540],[900,390],[1150,580],[1300,810],[1420,1040],[1660,690],[1850,1010],[2010,1450],[2300,970],[2500,1370],[2690,1500]].forEach((p,i)=>building(p[0],p[1],i));
 [[790,440,0],[840,470,1],[1190,720,0],[1240,750,1],[1450,900,0],[1510,920,1],[1690,1080,0],[1770,1100,1],[2110,1250,0],[2180,1290,1],[2480,1460,0],[2520,1490,0],[2560,1450,1]].forEach(p=>guard(...p));
 state.relicPos={x:1700,y:1170};worldHills=[];worldObjects=[];worldEvents=[];worldNext=Infinity;
 terrain();Z=cl(1.05,mnZ(),2.2);cam={x:h.x-W/Z/2,y:h.y-H/Z/2};clampC();sel=[h];ex.fill(0);vs.fill(0);fog();hud.p='';
 $('menu').hidden=true;paused=0;run=true;pane.hidden=false;setMus('eston/battle');
 toast('Эстон: Кубань мертва. Но её жители ещё послужат мне. Q — поднимите первых мертвецов.');
}
window.KWEchoStart=launch;
const priorTerrain=buildTerrain;buildTerrain=function(){if(active())return terrain();return priorTerrain()};
function finish(win){
 if(!active())return;
 const a=state;if(win){const p=progress();try{localStorage.setItem(KEY,JSON.stringify({...p,completed:Math.max(1,p.completed||0),raised:a.raised,destroyed:a.destroyed}))}catch(_){}}
 run=false;paused=0;pane.hidden=true;if($('heroProgress'))$('heroProgress').hidden=true;if($('heroQuick'))$('heroQuick').style.display='none';
 $('mw').innerHTML='<section class="pause-shell"><h1>'+(win?'Мёртвые улицы — победа':'Эстон пал')+'</h1><p>Воскрешено: '+a.raised+' · Разрушено: '+a.destroyed+'</p><p>'+(win?'Эстон собрал первый легион. Но для завоевания мира этого недостаточно. Следующая глава в разработке.':'Армия утратила волю своего повелителя.')+'</p><button class="b" data-echo-retry>Повторить главу</button> <button class="b" data-echo-return>Меню дополнения</button></section>';
 $('menu').hidden=false;state=null;mis.echo=false;
}
const oldCheck=chk;chk=function(){if(!active())return oldCheck();if(!run)return;const h=hero();if(!h||h.dead)return finish(false);if(state.raised>=12&&state.destroyed>=6&&state.relic&&living().length>=8&&near(h,state.exit,120))finish(true)};
const oldTick=tick;tick=function(dt){
 if(!active())return oldTick(dt);
 state.essence=Math.min(maxEssence,state.essence+dt);
 if(!state.relic&&near(hero(),state.relicPos,85)){state.relic=true;state.essence=Math.min(maxEssence,state.essence+35);toast('Найден фрагмент древнего манускрипта. Север ждёт.')}
 return oldTick(dt);
};
const oldAbility=useAb;useAb=function(h,n){if(active()&&h===hero())return cast(n);return oldAbility(h,n)};
const oldInfo=abilityInfo;abilityInfo=function(h,n){if(active()&&h===hero())return n===0?'Воскрешение: до 4 тел, 10 эссенции за бойца, радиус 180, откат 8 с.':'Ледяной удар: 25 эссенции, до 8 целей, откат 16 с.';return oldInfo(h,n)};
const oldHud=hud;hud=function(){
 const r=oldHud();pane.hidden=!active()||!run||!!paused;if(pane.hidden)return r;
 const a=state,h=hero();pane.querySelector('[data-stat]').textContent='Эссенция '+Math.floor(a.essence)+'/100 · Армия '+living().length+'/'+limit;
 pane.querySelector('[data-energy]').style.width=a.essence+'%';
 pane.querySelector('[data-hint]').textContent=a.raised<4?'Q — поднимайте отмеченные тела':a.raised<8?'E — ледяной удар; разрушайте здания':'R — усиление армии; ищите манускрипт';
 for(let i=0;i<3;i++){buttons[i].disabled=h.dead||t<a.ready[i]||a.essence<[10,25,30][i]||a.raised<[0,4,8][i];buttons[i].textContent=['Q · Воскрешение','E · Ледяной удар','R · Воля адмирала'][i]+(t<a.ready[i]?' ('+Math.ceil(a.ready[i]-t)+')':'')}
 $('gd').textContent=Math.floor(a.essence);$('gd').title='Эссенция нежити';$('sp').textContent=living().length+'/'+limit;
 $('obj').innerHTML='<h4>Мёртвые улицы</h4><div>Воскресить 12: '+a.raised+'/12</div><div>Разрушить 6 зданий: '+a.destroyed+'/6</div><div>Найти манускрипт: '+(a.relic?'✓':'не найден')+'</div><div>Собрать 8 бойцов и выйти на юго-восток</div>';
 return r;
};
const oldDraw=draw;draw=function(){
 const r=oldDraw();if(!active()||!run)return r;
 g.save();g.setTransform(S*Z,0,0,S*Z,-cam.x*S*Z,-cam.y*S*Z);
 for(const c of state.corpses){if(c.used||ST.fog&&!ex[ci(c.x,c.y)])continue;g.strokeStyle='#86e7fa';g.lineWidth=2;g.beginPath();g.ellipse(c.x,c.y,13,7,0,0,7);g.stroke();g.fillStyle='#334a5a';g.fillRect(c.x-8,c.y-3,16,6);}
 for(const q of state.ruins){g.fillStyle='#4a606b99';g.fillRect(q.x-q.r,q.y-q.r*.35,q.r*2,q.r*.7)}
 for(const [p,label,color] of [[state.relicPos,state.relic?'Манускрипт найден':'Манускрипт','#c3f5ff'],[state.exit,'Выход из города','#e9d29d']]){
  if(p===state.relicPos&&ST.fog&&!ex[ci(p.x,p.y)])continue;g.strokeStyle=color;g.lineWidth=3;g.beginPath();g.arc(p.x,p.y,25+Math.sin(t*3)*3,0,7);g.stroke();g.font='bold 14px Arial';g.textAlign='center';g.fillStyle=color;g.fillText(label,p.x,p.y-32);
 }g.restore();return r;
};
const oldMenu=menu;menu=function(...args){if(active()){pane.hidden=true;state=null;mis.echo=false}return oldMenu(...args)};
const oldStart=start;start=function(...args){if(active()){state=null;pane.hidden=true;mis.echo=false}return oldStart(...args)};
const oldPause=pauseMenu;pauseMenu=function(){if(!active())return oldPause();paused=1;pane.hidden=true;$('mw').innerHTML='<section class="pause-shell"><h1>ПАУЗА</h1><p>Эхо мёртвого моря · Мёртвые улицы</p><button class="b" data-r=1>Продолжить</button> <button class="b" data-echo-retry>Начать заново</button> <button class="b" data-echo-return>Меню DLC</button></section>';$('menu').hidden=false};
$('menu').addEventListener('click',e=>{const b=e.target.closest('[data-echo-retry],[data-echo-return]');if(!b)return;e.preventDefault();e.stopImmediatePropagation();if(b.hasAttribute('data-echo-retry'))launch();else{menu('home');document.querySelector('[data-kw-echo]')?.click()}},true);
window.addEventListener('keydown',e=>{if(!active()||!run||paused||e.repeat||e.ctrlKey||e.altKey||e.metaKey||/INPUT|TEXTAREA|SELECT/.test(e.target?.tagName||''))return;const i=['KeyQ','KeyE','KeyR'].indexOf(e.code);if(i<0)return;e.preventDefault();e.stopImmediatePropagation();cast(i)},true);
})();
