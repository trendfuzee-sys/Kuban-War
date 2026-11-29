/* KW 3D terrain integration: no changes to simulation or network state. */
(()=>{
 let angle=0,tilt=1,qualityLevel=null;const adaptive=window.KWQuality3D.adaptive();try{const saved=localStorage.getItem('kw.3d.quality');if(saved!==null&&/^[0-3]$/.test(saved))qualityLevel=Number(saved)}catch(_){}
 let enabled=true,renderer=null,failed=false,ready=false,cache=null,signature='',lastMap=null,waterMap=null,waterMesh=null,drawnBuildings=new Set(),drawnDecor=new Set(),drawnActors=new Set(),drawnShips=new Set();
 window.KW3DShip=e=>ready&&drawnShips.has(e);
 window.KW3DActor=e=>ready&&drawnActors.has(e);
 window.KW3DBuilding=e=>ready&&drawnBuildings.has(e);window.KW3DDecor=e=>ready&&drawnDecor.has(e);
 
 const toggle=document.createElement('button');toggle.type='button';toggle.className='b';toggle.style.cssText='position:fixed;right:12px;top:50px;z-index:8;font-size:12px;padding:5px 9px';toggle.hidden=true;
 function label(){toggle.textContent=enabled&&!failed?'Графика: 3D (тест)':'Графика: 2D'}
 label();document.body.append(toggle);
 const controls=document.createElement('div');controls.style.cssText='position:fixed;right:12px;top:88px;z-index:8;display:flex;gap:4px';controls.hidden=true;controls.style.display='none';
 for(const [name,act] of [['↶',()=>angle-=Math.PI/12],['↷',()=>angle+=Math.PI/12],['Наклон',()=>tilt=tilt===1?.8:tilt===.8?.65:1],['Сброс',()=>{angle=0;tilt=1}]]){
 const b=document.createElement('button');b.type='button';b.className='b';b.textContent=name;b.onclick=()=>{act();angle=(angle+Math.PI*2)%(Math.PI*2);dr=null};controls.append(b)}
 const qualitySelect=document.createElement('select');qualitySelect.title='Качество 3D';qualitySelect.setAttribute('aria-label','Качество 3D');for(const [v,n] of [['auto','Авто'],['0','Низкое'],['1','Среднее'],['2','Высокое'],['3','Ультра']]){const o=document.createElement('option');o.value=v;o.textContent=n;qualitySelect.append(o)}qualitySelect.value=qualityLevel===null?'auto':String(qualityLevel);qualitySelect.onchange=()=>{qualityLevel=qualitySelect.value==='auto'?null:Number(qualitySelect.value);adaptive.reset();try{if(qualityLevel===null)localStorage.removeItem('kw.3d.quality');else localStorage.setItem('kw.3d.quality',String(qualityLevel))}catch(_){}};controls.append(qualitySelect);document.body.append(controls);
 const camera=()=>window.KWCamera3D.camera(cam.x,cam.y,W/Z,H/Z,ready?angle:0,ready?tilt:1);
 window.KWCameraWorld=(sx,sy)=>camera().unproject(sx/Z,sy/Z);
 window.KWCameraScreen=(x,y)=>{const p=camera().project(x,y);return {x:p.x*Z,y:p.y*Z}};
 window.KWCameraTransform=(ctx,sx=0,sy=0)=>{const v=camera(),a=S*Z*v.c,b=S*Z*v.s*v.k,c=-S*Z*v.s,d=S*Z*v.c*v.k;ctx.setTransform(a,b,c,d,S*(W/2+sx)-a*v.cx-c*v.cy,S*(H/2+sy)-b*v.cx-d*v.cy)};
 window.KWCameraMargin=()=>ready&&(angle||tilt!==1)?Math.hypot(W,H)/Z:0;
 const priorScroll=scrollCam;scrollCam=function(dt){if(!ready||(!angle&&tilt===1))return priorScroll(dt);const x=cam.x,y=cam.y;priorScroll(dt);const dx=cam.x-x,dy=(cam.y-y)/tilt,c=Math.cos(angle),s=Math.sin(angle);cam.x=x+c*dx+s*dy;cam.y=y-s*dx+c*dy;clampC()};
 
 toggle.onclick=()=>{enabled=true;failed=false;ready=false;adaptive.reset();if(!enabled&&renderer){renderer.dispose();renderer=null}try{localStorage.setItem('kw.terrain3d',enabled?'1':'0')}catch(_){}label()};
 const oldDraw=draw;draw=function(...args){toggle.hidden=true;controls.hidden=!run||paused||!enabled||failed;controls.style.display=controls.hidden?'none':'flex';return oldDraw(...args)};
 const oldMenu=menu;menu=function(...args){toggle.hidden=true;controls.hidden=true;controls.style.display='none';return oldMenu(...args)};
 window.KWDrawTerrain3D=function(ctx,map,x,y,w,h,sx,sy,dw,dh){
 ready=false;if(!enabled||failed||!map)return false;
 try{
 renderer??=window.KWTerrain3D.create();
 const resolution=adaptive.sample(performance.now()),network=!!window.kubanOnlineAlpha?.currentMatch,baseQuality=window.KWQuality3D.preset(qualityLevel??ST.q),quality=network&&qualityLevel===null?{...baseQuality,actors:Math.min(baseQuality.actors,Math.round(140*resolution)),shadows:baseQuality.shadows&&resolution>.85}:baseQuality;
 const flat=!!mis?.echo||mis?.ci===4||terrainBiome()==='cellar'||!!layout?.river;
 const mask=(x,y)=>(PONDS||[]).some(p=>((x-p[0])/(p[2]+28))**2+((y-p[1])/(p[3]+28))**2<1)||layout?.bases?.some(b=>Math.hypot(x-b.x,y-b.y)<160);
 const margin=160+((angle||tilt!==1)?Math.hypot(w,h):0),visible=o=>o.x>=x-margin&&o.x<=x+w+margin&&o.y>=y-margin&&o.y<=y+h+margin;
 const objects=E.filter(e=>e.k==='b'&&!e.echoType&&!e.dead&&(e.pg==null||e.pg>=1)&&['h','b','s','t','w','l'].includes(e.ty)&&visible(e)&&known(e));
 const decors=DEC.filter((d,i)=>visible(d)&&((i*37)%100)<quality.decor*100);
 const seaMode=mis?.ci===4&&!!naval,theme=terrainBiome(),props=seaMode?[]:(layout?.props||[]).filter(visible),obstacles=seaMode?[]:(layout?.obstacles||[]).filter(visible);
 const key=quality.decor+'|'+theme+'|'+props.map(p=>[p.x,p.y,p.type,p.variant,p.name,p.w,p.d,p.h].join(',')).join(';')+'|'+obstacles.map(o=>[o.x,o.y,o.rx,o.ry].join(',')).join(';')+'|'+objects.map(e=>[e.id,e.x,e.y,e.r,e.race,e.ty,e.team].join(',')).join(';')+'|'+decors.map(d=>[d.x,d.y,d.t,d.s].join(',')).join(';');
 if(lastMap!==map||signature!==key){cache=window.KWEnvironment3D.build(objects,decors,(a,b)=>window.KWTerrain3D.elevation(a,b,map.width,map.height,mapSeed||0,flat||mask(a,b)),!!layout?.river,map.width,map.height);const landmarks=window.KWMission3D.build(props,obstacles,theme,(a,b)=>window.KWTerrain3D.elevation(a,b,map.width,map.height,mapSeed||0,flat||mask(a,b)),()=>true);const combined=new Float32Array(cache.length+landmarks.length);combined.set(cache);combined.set(landmarks,cache.length);cache=combined;signature=key;lastMap=map}
 const actors=window.KWQuality3D.choose(E.filter(e=>e.k==='u'&&!e.dead&&!e.ship&&visible(e)&&seen(e)),quality.actors,x+w/2,y+h/2);
 let actorMesh=window.KWActors3D.build(actors,(a,b)=>window.KWTerrain3D.elevation(a,b,map.width,map.height,mapSeed||0,flat||mask(a,b)),t);
 const ships=seaMode?E.filter(e=>e.ship&&!e.dead&&visible(e)&&seen(e)):[];
 if(ships.length){const vessel=window.KWNaval3D.build(ships,t,naval.shield,naval.phase),merged=new Float32Array(actorMesh.length+vessel.length);merged.set(actorMesh);merged.set(vessel,actorMesh.length);actorMesh=merged}
 const atmosphere=window.KWAtmosphere3D;
 const height=(a,b)=>window.KWTerrain3D.elevation(a,b,map.width,map.height,mapSeed||0,flat||mask(a,b));
 if(waterMap!==map){waterMesh=seaMode?window.KWNaval3D.sea(map.width,map.height,deck):atmosphere.water(map.width,map.height,PONDS,layout?.river&&typeof KW_RIVER!=='undefined'?KW_RIVER.river:null,false);waterMap=map}
 const fx={quality,resolution,view:[Math.cos(angle),Math.sin(angle),tilt],time:t,light:atmosphere.light(t,!!(ST.dn&&NIGHT),terrainBiome()==='cellar'),water:quality.water?waterMesh:null,shadows:ST.sh&&quality.shadows?atmosphere.shadows(objects.concat(actors),height,!!NIGHT):null};
 const frame=renderer.draw(map,x,y,w,h,dw,dh,mapSeed||0,flat,mask,cache,actorMesh,fx);
 if(!frame)throw Error('Terrain context unavailable');
 ctx.drawImage(frame,sx,sy,dw,dh);drawnBuildings=new Set(objects);drawnDecor=new Set(decors);drawnActors=new Set(actors);drawnShips=new Set(ships);ready=true;return true;
 }catch(err){failed=true;try{renderer?.dispose()}catch(_){}renderer=null;label();console.warn('[3D terrain fallback]',err);return false}
 };
})();