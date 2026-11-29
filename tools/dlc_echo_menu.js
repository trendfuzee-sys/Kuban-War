/* KW_ECHO_DLC_MENU_V1 */
(()=>{
'use strict';
const menuRoot=document.getElementById('menu');
if(!menuRoot||document.getElementById('kwEchoStyles'))return;
const style=document.createElement('style');style.id='kwEchoStyles';
style.textContent="\n#menu .kw-echo-card{cursor:pointer;border-color:#98b3c2;transition:transform .18s ease,box-shadow .18s ease,border-color .18s ease;background:linear-gradient(145deg,#2c4149,#18232c 60%,#11191e)}\n#menu .kw-echo-card:hover,#menu .kw-echo-card:focus-visible{outline:none;border-color:#d6effb;transform:translateY(-3px);box-shadow:0 6px 22px #6cb6cc55,inset 0 0 22px #c7e9ef12}\n#menu .kw-echo-card .dlc-icon{border-color:#90b3c3}\n#menu .kw-echo-card .dlc-copy strong{color:#e0f3ff}\n#menu .kw-echo-card .dlc-badge{background:linear-gradient(#405b69,#22343f);border-color:#8fb4c5;color:#e3f7ff}\n#menu .kw-echo-card .dlc-badge::before{content:'›';font-size:17px;color:#c5edfa}\n#kwEchoDlc{position:fixed;inset:0;z-index:9990;isolation:isolate;overflow:auto;overscroll-behavior:contain;color:#e3f1f5;background:#101b22 url('img/dlc/echo_dead_sea.png') center/cover no-repeat;box-sizing:border-box;font-family:'PT Sans','Segoe UI',sans-serif;scrollbar-color:#6f8998 #142129}\n#kwEchoDlc,#kwEchoDlc *{box-sizing:border-box}\n#kwEchoDlc .kw-echo-media,#kwEchoDlc .kw-echo-shade,#kwEchoDlc .kw-echo-frame{position:fixed;inset:0;width:100%;height:100%;pointer-events:none}\n#kwEchoDlc .kw-echo-media{z-index:-3;object-fit:cover;background:transparent}\n#kwEchoDlc .kw-echo-poster{z-index:-4;object-fit:cover}\n#kwEchoDlc .kw-echo-shade{z-index:-2;background:linear-gradient(90deg,rgba(8,18,27,.91) 0%,rgba(9,20,29,.7) 30%,rgba(9,19,28,.2) 58%,transparent 86%),linear-gradient(0deg,#071019c7,transparent 32%,transparent 76%,#07101980)}\n#kwEchoDlc .kw-echo-frame{z-index:-1;inset:14px;width:auto;height:auto;border:1px solid #aac3cf60;box-shadow:inset 0 0 0 4px #0e23303d,inset 0 0 60px #03101a44}\n#kwEchoDlc .kw-echo-frame::before,#kwEchoDlc .kw-echo-frame::after{content:'';position:absolute;width:60px;height:60px;border:2px solid #c6e4ed9c}\n#kwEchoDlc .kw-echo-frame::before{top:0;left:0;border-right:0;border-bottom:0}\n#kwEchoDlc .kw-echo-frame::after{bottom:0;right:0;border-left:0;border-top:0}\n#kwEchoDlc .kw-echo-layout{min-height:100%;display:flex;flex-direction:column;justify-content:center;align-items:flex-start;padding:clamp(35px,6vw,105px);padding-bottom:72px;gap:22px}\n#kwEchoDlc .kw-echo-header{max-width:min(100%,630px);text-align:left;text-shadow:0 3px 24px #000}\n#kwEchoDlc .kw-echo-kicker{display:flex;align-items:center;gap:12px;font:700 12px/1.5 'PT Sans',sans-serif;letter-spacing:.25em;color:#bedce9;text-transform:uppercase;margin-bottom:16px}\n#kwEchoDlc .kw-echo-kicker::after{content:'';display:block;width:75px;height:1px;background:linear-gradient(90deg,#9fb9c9,transparent)}\n#kwEchoDlc .kw-echo-header h1{font:700 clamp(38px,5.1vw,80px)/1.02 Georgia,serif;letter-spacing:.025em;margin:0;color:#e9f4f9;text-shadow:0 3px 2px #12212b,0 6px 30px #000}\n#kwEchoDlc .kw-echo-header h1 span{display:block;color:#a9c5d5;font-size:.80em;line-height:1.13}\n#kwEchoDlc .kw-echo-sub{font:italic 17px/1.45 Georgia,serif;color:#b9d1db;margin:15px 0 0;max-width:430px}\n#kwEchoDlc .kw-echo-panel{width:min(100%,390px);padding:19px;border:1px solid #8eacbf88;background:linear-gradient(145deg,#233a48ea,#101e29ec 80%);box-shadow:0 16px 55px #0008,inset 0 0 0 4px #0e1c2655;display:grid;gap:10px;text-align:left}\n#kwEchoDlc .kw-echo-panel-head{font:700 11px/1.4 'PT Sans',sans-serif;letter-spacing:.2em;color:#9ebac9;text-transform:uppercase;padding:1px 5px 8px;border-bottom:1px solid #a1c5d633}\n#kwEchoDlc .kw-echo-button{width:100%;display:flex;align-items:center;justify-content:space-between;text-align:left;gap:10px;padding:13px 15px;min-height:52px;color:#e0eff5;font:600 16px/1.2 Georgia,serif;background:linear-gradient(165deg,#385160,#233642 50%,#182b36 51%,#263d49);border:1px solid #7899aa;box-shadow:0 3px 8px #0005,inset 0 1px 0 #e7f6ff18;cursor:pointer;transition:background .18s,border-color .18s,transform .18s}\n#kwEchoDlc .kw-echo-button:not(:disabled):hover,#kwEchoDlc .kw-echo-button:focus-visible{outline:2px solid #bce6f6;outline-offset:2px;background:linear-gradient(145deg,#4c7184,#2c4556);transform:translateX(3px);border-color:#c5eafa}\n#kwEchoDlc .kw-echo-button:disabled{opacity:.55;cursor:not-allowed}\n#kwEchoDlc .kw-echo-button small{color:#a7beca;font:10px/1.2 'PT Sans',sans-serif;text-align:right;max-width:105px}\n#kwEchoDlc .kw-echo-button.kw-echo-back{background:#101b24;border-color:#57717f}\n#kwEchoDlc .kw-echo-details{font:14px/1.55 'PT Sans','Segoe UI',sans-serif;color:#c7dbe3;padding:10px 8px;white-space:normal;margin:0}\n#kwEchoDlc .kw-echo-details[hidden]{display:none!important}\n#kwEchoDlc .kw-echo-footer{position:absolute;bottom:25px;left:clamp(35px,6vw,105px);font:11px/1.2 'PT Sans',sans-serif;letter-spacing:.18em;color:#aac0cd;text-shadow:0 1px 5px #000}\n@media(max-height:700px){#kwEchoDlc .kw-echo-layout{padding-top:32px;gap:16px}#kwEchoDlc .kw-echo-header h1{font-size:clamp(32px,5vw,64px)}#kwEchoDlc .kw-echo-panel{padding:13px;gap:7px}#kwEchoDlc .kw-echo-button{min-height:43px;padding:10px 12px}#kwEchoDlc .kw-echo-footer{position:relative;bottom:auto;padding:0 0 25px}}\n@media(max-width:700px){#kwEchoDlc .kw-echo-layout{padding:38px 28px 50px;justify-content:center}#kwEchoDlc .kw-echo-panel{width:min(100%,390px)}#kwEchoDlc .kw-echo-shade{background:linear-gradient(90deg,#08151ee8,#08151e40),linear-gradient(0deg,#08151ed9,transparent 70%)}#kwEchoDlc .kw-echo-footer{position:relative;left:28px;bottom:auto;padding:0 0 20px}#kwEchoDlc .kw-echo-frame{inset:8px}}\n@media(prefers-reduced-motion:reduce){#kwEchoDlc *,#menu .kw-echo-card{transition:none!important;animation:none!important}}\n";
document.head.append(style);
let active=null;
const reduced=()=>window.matchMedia('(prefers-reduced-motion: reduce)').matches;
const play=v=>{if(v){try{const p=v.play();if(p&&p.catch)p.catch(()=>{});}catch(_){}}};
const sound=()=>{try{if(typeof sfx==='function')sfx(420,.055,'triangle')}catch(_){}};
function animate(el,from,to,duration){
 if(!duration||typeof el.animate!=='function')return {cancel(){},finished:Promise.resolve()};
 return el.animate([{transform:'translateX('+from+'%)'},{transform:'translateX('+to+'%)'}],{duration,easing:'cubic-bezier(.22,.75,.22,1)',fill:'forwards'});
}
function cancelAnimation(a){if(a)try{a.cancel()}catch(_){}}
function cleanup(state,focus=true){
 if(active!==state)return;
 active=null;cancelAnimation(state.frontAnimation);cancelAnimation(state.overlayAnimation);
 const video=state.video;if(video){video.pause();video.removeAttribute('src');video.load()}
 state.overlay.remove();state.front.inert=state.inert;state.front.style.pointerEvents=state.pointerEvents;
 if(state.front.isConnected&&state.homeVideo&&!state.homeWasPaused)play(state.homeVideo);
 if(focus&&state.card.isConnected)state.card.focus({preventScroll:true});
}
async function close(){
 const state=active;if(!state||state.busy)return;state.busy=true;sound();
 const duration=reduced()?0:540;
 cancelAnimation(state.frontAnimation);cancelAnimation(state.overlayAnimation);
 state.frontAnimation=animate(state.front,-100,0,duration);
 state.overlayAnimation=animate(state.overlay,0,100,duration);
 if(!state.homeWasPaused)play(state.homeVideo);
 await Promise.allSettled([state.frontAnimation.finished,state.overlayAnimation.finished]);
 cleanup(state);
}
async function open(card){
 if(active||menuRoot.hidden)return;
 const front=card.closest('.front-menu');if(!front)return;
 const overlay=document.createElement('section');overlay.id='kwEchoDlc';overlay.setAttribute('role','dialog');overlay.setAttribute('aria-modal','true');overlay.setAttribute('aria-labelledby','kwEchoTitle');overlay.tabIndex=-1;
 overlay.innerHTML="<img class=\"kw-echo-media kw-echo-poster\" src=\"img/dlc/echo_dead_sea_poster.jpg\" alt=\"\" aria-hidden=\"true\">\n<video class=\"kw-echo-media\" muted loop playsinline preload=\"auto\" aria-hidden=\"true\" poster=\"img/dlc/echo_dead_sea_poster.jpg\"></video><div class=\"kw-echo-shade\"></div><div class=\"kw-echo-frame\"></div>\n<div class=\"kw-echo-layout\"><header class=\"kw-echo-header\"><div class=\"kw-echo-kicker\">Дополнение I · Война за Кубань</div><h1 id=\"kwEchoTitle\">ЭХО <span>МЁРТВОГО МОРЯ</span></h1><p class=\"kw-echo-sub\">Кубань пала. Север ждёт своего императора.</p></header>\n<nav class=\"kw-echo-panel\" aria-label=\"Меню дополнения\"><div class=\"kw-echo-panel-head\">Кампания дополнения</div>\n<button type=\"button\" class=\"kw-echo-button\" data-echo-start>Новая кампания <small>Глава I</small></button>\n<button type=\"button\" class=\"kw-echo-button\" data-echo-continue disabled>Продолжить <small>Нет сохранений</small></button>\n<button type=\"button\" class=\"kw-echo-button\" data-echo-info aria-expanded=\"false\" aria-controls=\"kwEchoDetails\">О дополнении <span aria-hidden=\"true\">›</span></button>\n<p class=\"kw-echo-details\" id=\"kwEchoDetails\" hidden>Эстон собирает армию нежити среди замёрзших городов и ищет знания о великой волне. 26 глав — от замёрзшей Кубани до Кавказских гор.</p>\n<button type=\"button\" class=\"kw-echo-button kw-echo-back\" data-echo-back>‹ Главное меню <small>Esc</small></button></nav></div>\n<footer class=\"kw-echo-footer\">KUBAN WAR &nbsp; / &nbsp; DLC 01</footer>";
 const poster=overlay.querySelector('img');poster.addEventListener('error',()=>{poster.hidden=true;poster.style.display='none'});
 const video=overlay.querySelector('video');video.muted=true;video.defaultMuted=true;video.volume=0;
 video.addEventListener('error',()=>{video.style.display='none'});
 if(reduced())video.style.display='none';else video.src='img/dlc/echo_dead_sea_motion.mp4';
 const homeVideo=front.querySelector('video');const state={card,front,overlay,video,homeVideo,homeWasPaused:!homeVideo||homeVideo.paused,inert:front.inert,pointerEvents:front.style.pointerEvents,busy:true,frontAnimation:null,overlayAnimation:null};
 active=state;document.body.append(overlay);front.inert=true;front.style.pointerEvents='none';
 overlay.querySelector('[data-echo-back]').addEventListener('click',close);
 const opts=window.KWEchoProgress?.()||{}, settings=document.createElement('div');settings.style.cssText='display:grid;gap:8px;margin:6px 0 12px;color:#d9edf5;font:13px Segoe UI,sans-serif';settings.innerHTML='<label>Сложность <select data-echo-difficulty style="width:100%;padding:8px;background:#182c3b;color:#e4f6ff;border:1px solid #769bad"><option value="0">Лёгкая</option><option value="1">Обычная</option><option value="2">Тяжёлая</option></select></label><label>Аспект Эстона <select data-echo-aspect style="width:100%;padding:8px;background:#182c3b;color:#e4f6ff;border:1px solid #769bad"><option value="0">Некромант</option><option value="1">Ледяной адмирал</option><option value="2">Император мёртвых</option></select></label><small data-echo-aspect-info></small>';
 const diff=settings.querySelector('[data-echo-difficulty]'),asp=settings.querySelector('[data-echo-aspect]');diff.value=String(opts.difficulty??1);asp.value=String(opts.aspect??1);const describe=()=>{settings.querySelector('[data-echo-aspect-info]').textContent=['135 маны · Воскрешение 9 маны · 560 HP','120 маны · Ледяной удар 46 урона · 590 HP','110 маны · Воля 9 с · 650 HP'][Number(asp.value)]||''};asp.addEventListener('change',describe);describe();overlay.querySelector('[data-echo-start]').before(settings);
 const startButton=overlay.querySelector('[data-echo-start]');startButton.addEventListener('click',()=>{if(state.busy||typeof window.KWEchoStart!=='function')return;cleanup(state,false);window.KWEchoStart(1,{difficulty:Number(diff.value),aspect:Number(asp.value)})});
 const continueButton=overlay.querySelector('[data-echo-continue]');if(window.KWEchoProgress?.().completed){continueButton.disabled=false;const next=Math.min(26,Number(window.KWEchoProgress().completed||0)+1);continueButton.innerHTML='Продолжить <small>Глава '+next+' · '+window.KWEchoChapterTitle(next)+'</small>';continueButton.addEventListener('click',()=>{if(state.busy)return;cleanup(state,false);window.KWEchoContinue()})}
 overlay.querySelector('[data-echo-info]').addEventListener('click',e=>{const p=overlay.querySelector('#kwEchoDetails');p.hidden=!p.hidden;e.currentTarget.setAttribute('aria-expanded',String(!p.hidden));sound()});
 sound();overlay.focus({preventScroll:true});
 if(!reduced())play(video);
 const duration=reduced()?0:640;
 state.frontAnimation=animate(front,0,-100,duration);
 state.overlayAnimation=animate(overlay,100,0,duration);
 await Promise.allSettled([state.frontAnimation.finished,state.overlayAnimation.finished]);
 if(active!==state)return;
 if(homeVideo)homeVideo.pause();
 state.busy=false;overlay.querySelector('[data-echo-info]').focus({preventScroll:true});
}
menuRoot.addEventListener('click',e=>{const card=e.target.closest('[data-kw-echo]');if(!card)return;e.preventDefault();e.stopImmediatePropagation();open(card)},true);
window.addEventListener('keydown',e=>{
 if(active){
  if(e.code==='Escape'){e.preventDefault();e.stopImmediatePropagation();if(!e.repeat)close();return}
  if(e.code==='Tab'){
   const buttons=Array.from(active.overlay.querySelectorAll('button:not(:disabled),select:not(:disabled)'));if(!buttons.length)return;
   const first=buttons[0],last=buttons[buttons.length-1],focused=document.activeElement;
   if(e.shiftKey&&(focused===first||!active.overlay.contains(focused))){e.preventDefault();last.focus()}else if(!e.shiftKey&&(focused===last||!active.overlay.contains(focused))){e.preventDefault();first.focus()}
  }
  if(e.target?.tagName==='SELECT')return;
  e.stopImmediatePropagation();return;
 }
 const card=e.target&&e.target.closest&&e.target.closest('[data-kw-echo]');
 if(card&&(e.code==='Enter'||e.code==='Space')){e.preventDefault();e.stopImmediatePropagation();if(!e.repeat)open(card)}
},true);
new MutationObserver(()=>{if(active&&(!active.front.isConnected||menuRoot.hidden))cleanup(active,false)}).observe(menuRoot,{childList:true,subtree:true,attributes:true,attributeFilter:['hidden']});
})();
