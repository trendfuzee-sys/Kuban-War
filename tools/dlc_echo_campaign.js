/* KW_ECHO_CAMPAIGN_146: independent DLC mission, using existing RTS simulation. */
(()=>{
'use strict';
const KEY='kw.echo.progress.v1';
let state=null,lastChapter=1;
const chapters=[
['Мёртвые улицы','nov','raise','Новороссийск','Кубань затоплена. Эстон поднимает первый легион.'],
['Ледяное царство','nov','base','Краснодар','Эстон создаёт первый оплот нежити.'],
['Последнее убежище','kaz','supply','Пятигорск','Данил собирает припасы для четырёх фракций.'],
['Голодная степь','mon','scout','Предгорья','Субидей ищет безопасные стоянки и путь к Астрахани.'],
['Каспийский рубеж','nov','capture','Махачкала','Эстон закрепляет восточную границу перед походом на север.'],
['Последний эшелон','nov','escort','Армавир','Кровчински выводит обоз с остатками припасов.'],
['Забытые знания','bog','research','Горный архив','Богдан изучает происхождение проклятия.'],
['Манускрипт волны','nov','search','Замёрзшие руины','Эстон находит вторую часть заклинания.'],
['Великий исход','kaz','escort','Ставрополье','Казаки сопровождают беженцев на восток.'],
['Через метель','mon','scout','Прикаспийские степи','Орда разведывает дорогу сквозь снежную бурю.'],
['Север зовёт','nov','capture','Нижний Дон','Эстон ищет путь к своему королевству в Эстонии.'],
['Хрупкий союз','nov','defend','Астрахань','Кровчински удерживает лагерь объединённых сил.'],
['Запретная наука','bog','research','Астрахань','Богдан расшифровывает записи о великой волне.'],
['Наследие короля','nov','search','Северные руины','Эстон собирает последние фрагменты ритуала.'],
['Город надежды','kaz','supply','Астрахань','Данил готовит убежище для выживших.'],
['Клятва Орды','mon','defend','Прикаспийские земли','Субидей защищает союзников, несмотря на старую вражду.'],
['Цена бессмертия','nov','sacrifice','Ледяной алтарь','Эстон учится высвобождать энергию собственной нежити.'],
['Правда о волне','bog','research','Заброшенный архив','Богдан выясняет, что ритуал поглотит северные земли.'],
['Последний шанс','nov','assault','Рубеж живых','Кровчински открывает дорогу союзной армии.'],
['Жатва мёртвых','nov','gather','Замёрзшие земли','Эстон собирает легион для жертвоприношения.'],
['Вопреки вражде','kaz','defend','Лагерь союза','Данил объединяет четыре фракции перед решающей битвой.'],
['Волна вечности','nov','ritual','Берег мёртвого моря','Эстон начинает ритуал. Ему нужны ещё мертвецы.'],
['Несостоявшийся конец света','bog','interrupt','Берег мёртвого моря','Союз живых прерывает незавершённое заклинание.'],
['Падение адмирала','nov','retreat','Кавказские предгорья','Волна не достигла Эстонии. Эстон отступает с остатками армии.'],
['Южные земли','mon','escort','Кавказ','Орда выводит последние отряды живых из опасного района.'],
['Южная империя','nov','final','Кавказские горы','Эстон возводит новый оплот и собирает армию нежити с южных земель.']
];
const echoStory=[[[["Эстон","Вот и Кубань. Ни кораблей, ни портов. Один лёд.","Серьёзно"],["Эстон","А под ним — целая армия. Посмотрим, сколько из них ещё способны служить.","Серьёзно"]],[["Эстон","Хорошо. Они слушаются без вопросов. Совсем не то, что живые матросы.","Серьёзно"]],[["Эстон","Какая-то старая рукопись. Здесь говорится о воде, которая подчиняется мёртвым. Заберу её.","Серьёзно"]]],[[["Эстон","Десяток солдат — не армия. Мне нужен оплот, где можно собирать легионы.","Серьёзно"],["Эстон","В Краснодаре осталось достаточно силы. Займём узлы и возведём цитадель.","Серьёзно"]],[["Эстон","Первый узел наш. Теперь я чувствую, как лёд отдаёт накопленную энергию.","Серьёзно"]],[["Эстон","Кубань станет моим плацдармом. Но для целого мира этого мало.","Серьёзно"]]],[[["Данил","В Пятигорске столько людей, что ночевать уже негде.","Серьёзно"],["Кровчински","Продовольствия на всех не хватит. Надо уходить в Астрахань.","Серьёзно"],["Богдан","Вода в низовьях Волги ещё не скована льдом. По крайней мере, по последним сообщениям.","Серьёзно"],["Субидей","Мои люди разведают дорогу. Но сначала накормите детей.","Серьёзно"]],[["Данил","Вот и первые припасы. Отнесите их в общий запас, не делите по фракциям.","Серьёзно"]],[["Данил","Собираемся. Никто не выходит из города в одиночку.","Серьёзно"],["Субидей","Я пойду вперёд. Если дорога закрыта, найду другую.","Серьёзно"]]],[[["Субидей","Снег заметает следы быстрее, чем мы успеваем двигаться.","Серьёзно"],["Араб","Зато впереди видны старые стоянки. Может, найдём укрытие.","Серьёзно"]],[["Субидей","Запомните это место. Здесь караван сможет переждать метель.","Серьёзно"]],[["Субидей","Путь есть. Передайте Данилу: пусть готовит людей.","Серьёзно"]]],[[["Эстон","Прежде чем идти на север, нужно оставить за собой спокойный юг.","Серьёзно"],["Эстон","Каспий и горы ограничат мои владения. Подчините узлы у побережья.","Серьёзно"]],[["Эстон","Один узел уже мой. Живые всё ещё надеются, что горы их спасут.","Серьёзно"]],[["Эстон","Теперь можно искать дорогу домой. Эстония ждёт своего короля.","Серьёзно"]]],[[["Кровчински","В Армавире остался обоз с припасами. Без него половина лагеря не переживёт зиму.","Серьёзно"],["Данил","Забери людей, если найдёшь. Не только грузы.","Серьёзно"]],[["Кровчински","Не растягивайтесь! Если потеряем обоз, возвращаться будет не с чем.","Серьёзно"]],[["Кровчински","Довели. Вот теперь можно спорить, кто кому сколько должен.","Серьёзно"]]],[[["Богдан","В руинах архива нашли запись о потопе, который можно вызвать намеренно.","Серьёзно"],["Араб","Ты думаешь, Эстон его устроил?","Серьёзно"],["Богдан","Не знаю. Но если он узнает, как повторить это, нам конец.","Серьёзно"]],[["Богдан","Здесь не просто описание воды. Речь об энергии погибших.","Серьёзно"]],[["Богдан","Отправлю копии Данилу. Оригиналы могли уже попасть к Эстону.","Серьёзно"]]],[[["Эстон","Первая рукопись была лишь указателем. В этих руинах хранится продолжение.","Серьёзно"],["Эстон","Пусть мои мёртвые расчищают дорогу. Я заберу знания.","Серьёзно"]],[["Эстон","Волна может двигаться против течения. Даже против привычных границ морей.","Серьёзно"]],[["Эстон","Не понадобится ни флот, ни дороги. Само море доставит меня на север.","Серьёзно"]]],[[["Данил","Разведка Субидея подтвердила путь. Выходим.","Серьёзно"],["Богдан","Медленные отряды держите рядом. На морозе отставать опасно.","Серьёзно"]],[["Данил","Не бросайте отставших. Мы ради них и заключили перемирие.","Серьёзно"]],[["Данил","Первый караван прошёл. Теперь главное — добраться до Волги.","Серьёзно"]]],[[["Субидей","Метель усиливается. Дороги больше нет.","Серьёзно"],["Араб","Тогда будем искать ориентиры. По одному не расходимся.","Серьёзно"]],[["Субидей","Нашли стоянку. Отметьте её для тех, кто идёт следом.","Серьёзно"]],[["Субидей","Путь к Астрахани открыт. Передайте остальным.","Серьёзно"]]],[[["Эстон","Север уже ближе. Но вести туда весь легион пешком слишком долго.","Серьёзно"],["Эстон","Займём места силы у Дона. Мне нужно больше энергии для будущей волны.","Серьёзно"]],[["Эстон","Этот узел пригодится. Не тратьте всю силу на бессмысленные драки.","Серьёзно"]],[["Эстон","Осталось выяснить, как заставить море пройти через сушу.","Серьёзно"]]],[[["Кровчински","Данил привёл людей, Субидей нашёл дорогу. А защищать лагерь опять мне.","Серьёзно"],["Данил","Мы в одной лодке. Не время считать старые обиды.","Серьёзно"]],[["Кровчински","Первая атака отбита. Не расслабляться, они ещё идут.","Серьёзно"]],[["Кровчински","Лагерь удержали. Передай Богдану, чтобы продолжал свои исследования.","Серьёзно"]]],[[["Богдан","Записи сходятся. Эстон хочет поднять волну не ради Кубани.","Серьёзно"],["Араб","А ради чего?","Серьёзно"],["Богдан","Ради севера. Если ритуал сработает, проклятие распространится далеко за пределы наших земель.","Серьёзно"]],[["Богдан","Останки расходуются окончательно. Значит, его армия — ещё и топливо.","Серьёзно"]],[["Богдан","Нужно узнать, где он собирается провести ритуал.","Серьёзно"]]],[[["Эстон","В моём королевстве когда-то были карты северных морей. Здесь сохранились их древние аналоги.","Серьёзно"],["Эстон","Найду последнюю часть формулы — и вернусь в Эстонию уже императором.","Серьёзно"]],[["Эстон","Вот оно. Волна подчиняется тому, кто отдаёт ей силу мёртвых.","Серьёзно"]],[["Эстон","Формула полна. Теперь мне нужны не книги, а значительно больше солдат.","Серьёзно"]]],[[["Данил","Астрахань ещё держится. Но город не рассчитан на столько людей.","Серьёзно"],["Кровчински","Сначала склады и тёплые помещения. Потом будем строить планы.","Серьёзно"]],[["Данил","Запас найден. Раздайте по потребности, а не по цвету знамени.","Серьёзно"]],[["Данил","Люди переживут эту ночь. Но от Эстона здесь не спрятаться навсегда.","Серьёзно"]]],[[["Субидей","Когда-то я не стал бы защищать чужой лагерь.","Серьёзно"],["Данил","А сейчас?","Серьёзно"],["Субидей","Сейчас там наши дети. Этого достаточно.","Серьёзно"]],[["Субидей","Держимся. Пока лагерь стоит, союз ещё жив.","Серьёзно"]],[["Субидей","Мы выполнили клятву. Теперь пора заставить Эстона остановиться.","Серьёзно"]]],[[["Эстон","Оказывается, мёртвых можно использовать и иначе. Их сила останется у меня, даже если тела исчезнут.","Серьёзно"],["Эстон","Испытаю формулу на небольшом отряде. Нельзя рисковать всем легионом сразу.","Серьёзно"]],[["Эстон","Энергия действительно высвобождается. Но этих жертв недостаточно даже для малой волны.","Серьёзно"]],[["Эстон","Расчёт верен. Для великой волны мне потребуется почти весь легион.","Серьёзно"]]],[[["Богдан","Я нашёл место ритуала. Старый берег, где сходятся потоки проклятия.","Серьёзно"],["Араб","Тогда надо предупредить остальных. Времени мало.","Серьёзно"]],[["Богдан","Если нарушить связь алтаря с источником силы, заклинание оборвётся.","Серьёзно"]],[["Богдан","Теперь у нас есть шанс. Не уничтожить всю нежить — остановить волну.","Серьёзно"]]],[[["Кровчински","Богдан нашёл алтарь. Но до него ещё надо добраться.","Серьёзно"],["Кровчински","Собирайте отряд. На этот раз мы не будем ждать, пока мёртвые придут сами.","Серьёзно"]],[["Кровчински","Дорога расчищена частично. Не теряем темп.","Серьёзно"]],[["Кровчински","Проход открыт. Данил, теперь твоя очередь.","Серьёзно"]]],[[["Эстон","Кубань дала мне меньше мёртвых, чем я рассчитывал. Многие погребены глубоко подо льдом.","Серьёзно"],["Эстон","Соберите всех, кого ещё можно поднять. Мне нужна сила для возвращения домой.","Серьёзно"]],[["Эстон","Легион растёт. Жаль, что для ритуала придётся с ним расстаться.","Серьёзно"]],[["Эстон","Достаточно для начала. Остальных принесут к алтарю позже.","Серьёзно"]]],[[["Данил","Мы не можем позволить волне уйти на север.","Серьёзно"],["Кровчински","Мои люди готовы.","Серьёзно"],["Субидей","Орда тоже.","Серьёзно"],["Богдан","Я разберусь с алтарём. Только дайте мне время.","Серьёзно"]],[["Данил","Держите строй. Сегодня у нас нет отдельных армий — только один союз.","Серьёзно"]],[["Данил","Путь к алтарю удержан. Богдан, действуй.","Серьёзно"]]],[[["Эстон","Наконец-то. Эстония, я возвращаюсь.","Серьёзно"],["Эстон","Начинайте жертвоприношение. Остальные легионы ещё в пути, но ждать нельзя.","Серьёзно"]],[["Эстон","Вода откликнулась. Продолжайте! Мне нужно больше энергии!","Серьёзно"]],[["Эстон","Волна поднялась, но ещё не набрала силу. Где остальные мертвецы?","Серьёзно"],["Эстон","Нет. Только не сейчас. Живые уже здесь!","Серьёзно"]]],[[["Богдан","Волна ещё не завершена! Видите, как дрожит алтарь?","Серьёзно"],["Араб","Тогда не будем стоять и смотреть.","Серьёзно"],["Богдан","Разрушим связь, пока Эстон не успел завершить жертву.","Серьёзно"]],[["Богдан","Алтарь теряет устойчивость. Ещё немного.","Серьёзно"]],[["Богдан","Получилось! Волна рассыпается. Север спасён.","Серьёзно"],["Араб","А Эстон?","Серьёзно"],["Богдан","Уходит. Мы остановили ритуал, но не его.","Серьёзно"]]],[[["Эстон","Проклятье! Столько силы… и всё впустую.","Серьёзно"],["Эстон","Я не успел закончить жертву. Теперь даже удержать Кубань прежним легионом не смогу.","Серьёзно"],["Эстон","В горы. Там живые не смогут сразу меня достать.","Серьёзно"]],[["Эстон","Остатки армии держатся. Не тратьте их без необходимости.","Серьёзно"]],[["Эстон","За Кавказом — огромные южные земли. Я ещё соберу силу для новой волны.","Серьёзно"]]],[[["Субидей","Эстон ушёл в горы. Значит, южные поселения теперь в опасности.","Серьёзно"],["Араб","У нас мало времени. Выведем тех, кого успеем.","Серьёзно"]],[["Субидей","Держите людей вместе. Мы не можем спасти всех, но этих доведём.","Серьёзно"]],[["Субидей","Караван прошёл. Надо предупредить Астрахань: война не закончилась.","Серьёзно"]]],[[["Эстон","Кубань была слишком маленькой для моих замыслов.","Серьёзно"],["Эстон","Здесь, в Кавказских горах, я построю новый оплот. Южные земли дадут мне армию, о которой север даже не подозревает.","Серьёзно"]],[["Эстон","Первый узел подчинён. На этот раз я не буду спешить с ритуалом.","Серьёзно"]],[["Эстон","Пусть живые празднуют свою победу. Я знаю заклинание. Мне осталось собрать достаточно силы.","Серьёзно"],["Эстон","Я вернусь в Эстонию. А потом весь мир станет моим.","Серьёзно"]]]];
const isEston=n=>[1,2,5,8,11,14,17,20,22,24,26].includes(n);
const titleFor=n=>chapters[n-1]?.[0]||chapters[0][0];
const LAST_CHAPTER=chapters.length;
window.KWEchoChapterTitle=titleFor;
const armyLimit=()=>[2,26].includes(state?.chapter)?Math.min(50,30+10*(state.structures||[]).filter(b=>!b.dead&&b.echoType==='crypt').length):30;
const active=()=>!!state&&mis?.echo===true;
const limit=30, maxEssence=100, maxMana=120; const frostCost=42, commandCost=55, combatDelay=12;
const difficulties=[{name:'Лёгкая',hp:.8,dmg:.75,regen:1.15},{name:'Обычная',hp:1,dmg:1,regen:1},{name:'Тяжёлая',hp:1.25,dmg:1.2,regen:.8}];
const aspects=[{name:'Некромант',raise:13,mana:135,regen:.55,frost:24,hp:470,dmg:21},{name:'Ледяной адмирал',raise:16,mana:120,regen:.45,frost:40,hp:510,dmg:24},{name:'Император мёртвых',raise:16,mana:110,regen:.40,frost:30,hp:570,dmg:28}];
const setting=(v,max,def)=>Number.isInteger(Number(v))&&Number(v)>=0&&Number(v)<max?Number(v):def;
const aspect=()=>aspects[state?.aspect??1];
const difficulty=()=>difficulties[state?.difficulty??1];
window.KWEchoOptions=()=>({difficulties:difficulties.map(x=>x.name),aspects:aspects.map(x=>x.name)});
const manaCap=()=>aspect().mana;
const specs=[
 {nm:'Восставший',hp:85,dmg:10,ar:0,sp:70,rng:23,acd:1.3},
 {nm:'Мёртвый воин',hp:145,dmg:14,ar:2,sp:62,rng:24,acd:1.25},
 {nm:'Мёртвый стрелок',hp:80,dmg:12,ar:0,sp:67,rng:165,acd:1.6},
 {nm:'Ледяной страж',hp:235,dmg:22,ar:4,sp:48,rng:25,acd:1.65},
 {nm:'Вестник глубин',hp:110,dmg:19,ar:0,sp:63,rng:205,acd:1.8},
 {nm:'Пушка проклятых',hp:160,dmg:38,ar:1,sp:38,rng:245,acd:3.2}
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
 const d=specs[kind],u=unit(0,kind===2||kind===4||kind===5?'kaz':'nov',kind===2||kind===4||kind===5?2:kind===1||kind===3?1:0,x,y);
 Object.assign(u,{echoUndead:true,echoKind:kind,nm:d.nm,mh:d.hp,hp:d.hp,dmg:d.dmg,ar:d.ar,sp:d.sp,rng:d.rng,acd:d.acd,pj:kind===2||kind===4||kind===5?'arrow':null,wk:false,gd:0,sn:'agg'});
 u.spec={...u.spec,c:'#526e79',p:'#344752',sk:'#a3ced5',m:null,w:kind===2||kind===4||kind===5?'bow':'sabre'};
 return u;
}
function cast(i){
 const h=hero(),a=state;if(!active()||!run||paused||!h||h.dead||!isEston(a.chapter)||h.st>0||t<a.ready[i])return;
 if(i===0){
  const pool=a.corpses.filter(c=>!c.used&&near(h,c,180)).sort((x,y)=>D(h,x)-D(h,y));
  const n=Math.min(4,pool.length,Math.floor(a.mana/aspect().raise),armyLimit()-living().length);
  if(n<=0){toast('Нужны тела рядом, мана и свободный лимит');return}
  for(const c of pool.slice(0,n)){c.used=true;undead(c.x,c.y,c.kind);a.mana-=aspect().raise;a.raised++;FX.push({ty:'r',x:c.x,y:c.y,rad:32,l:.8,c:'#8de6ff'})}
  a.ready[0]=t+13;a.lastCast=t;toast('Восстало: '+n);sfx(190,.3,'triangle');
 }else if(i===1){
  if(a.raised<4||a.mana<frostCost)return;
  const targets=E.filter(u=>u.k==='u'&&u.team===1&&!u.dead&&near(h,u,165)).sort((x,y)=>D(h,x)-D(h,y)).slice(0,6);
  if(!targets.length){toast('Рядом нет противников');return}
  a.mana-=frostCost;a.ready[1]=t+23;a.lastCast=t;for(const u of targets){hit(u,aspect().frost,h);if(!u.dead)u.sl=Math.max(u.sl||0,3)}
  FX.push({ty:'r',x:h.x,y:h.y,rad:165,l:1,c:'#a9eaff'});
 }else{
  if(a.raised<8||a.mana<commandCost)return;
  const us=living().filter(u=>near(h,u,220));if(!us.length){toast('Рядом нет армии');return}
  a.mana-=commandCost;a.ready[2]=t+32;a.lastCast=t;for(const u of us){u.bf=Math.max(u.bf||0,a.aspect===2?7:5);u.hp=Math.min(u.mh,u.hp+(a.aspect===2?22:12))}
  FX.push({ty:'r',x:h.x,y:h.y,rad:220,l:1,c:'#95c9ed'});
 }
}
const priorHit=hit;hit=function(target,damage,source){
 if(!active())return priorHit(target,damage,source);
 if(!target||target.dead||!source)return;
 const was=target.dead;
 const result=priorHit(target,damage,source);
 if(isEston(state.chapter)&&((target===hero()&&source.team===1)||(source===hero()&&target.team===1)))state.lastCombat=t;
 if(!was&&target.dead){
  if(isEston(state.chapter)&&target.team===1&&target.k==='u'&&!target.echoUndead)corpse(target.x,target.y,target.rng>60?2:1);
  if(target.echoRuin){state.destroyed++;state.essence=Math.min(maxEssence,state.essence+12);state.ruins.push({x:target.x,y:target.y,r:target.r});}
 }
 return result;
};
const priorAI=ai;ai=function(dt){
 if(!active())return priorAI(dt);
 if(!run||t<state.aiAt)return;state.aiAt=t+.65;
 const own=E.filter(u=>!u.dead&&u.team===0&&(u.k==='u'||u.echoType==='citadel'));
 for(const u of E){if(u.dead||u.team!==1||u.k!=='u')continue;
  const target=own.filter(v=>u.echoRaider||near(u,v,245)||near(u,v,390)&&near(u,u.echoHome,210)).sort((a,b)=>D(u,a)-D(u,b))[0];
  if(target){u.tg=target;u.o='a';u.auto=0}
  else if(!u.tg||u.tg.dead||!near(u,u.echoHome,350)){u.tg=null;u.o='m';u.tx=u.echoHome.x;u.ty=u.echoHome.y}
 }
};

const echoMaps=[["city",[[0.23,0.25],[0.52,0.46],[0.82,0.74]],"Замёрзшие кварталы"],["city",[[0.22,0.22],[0.48,0.72],[0.79,0.32]],"Площадь цитадели"],["camp",[[0.22,0.65],[0.5,0.24],[0.79,0.64]],"Склады Пятигорска"],["steppe",[[0.27,0.2],[0.59,0.7],[0.85,0.29]],"Зимние стоянки"],["coast",[[0.28,0.25],[0.53,0.61],[0.83,0.32]],"Каспийские укрепления"],["rail",[[0.24,0.35],[0.55,0.35],[0.86,0.35]],"Железнодорожный узел"],["mountain",[[0.25,0.67],[0.52,0.27],[0.78,0.57]],"Горный архив"],["ritual",[[0.28,0.63],[0.5,0.28],[0.77,0.68]],"Древние руины"],["steppe",[[0.23,0.28],[0.52,0.76],[0.85,0.58]],"Караванный путь"],["snow",[[0.25,0.7],[0.55,0.2],[0.85,0.66]],"Метель"],["river",[[0.2,0.3],[0.49,0.62],[0.78,0.25]],"Донские переправы"],["fort",[[0.35,0.2],[0.63,0.65],[0.85,0.43]],"Оборона Астрахани"],["city",[[0.25,0.72],[0.55,0.4],[0.8,0.22]],"Городской архив"],["fort",[[0.27,0.33],[0.5,0.7],[0.77,0.3]],"Северная крепость"],["camp",[[0.25,0.24],[0.48,0.65],[0.8,0.42]],"Город убежище"],["steppe",[[0.3,0.64],[0.58,0.33],[0.83,0.73]],"Ставка Орды"],["ritual",[[0.38,0.5],[0.62,0.25],[0.8,0.68]],"Малый алтарь"],["coast",[[0.23,0.55],[0.5,0.23],[0.8,0.47]],"Прибрежный архив"],["fort",[[0.32,0.48],[0.55,0.48],[0.8,0.48]],"Линия укреплений"],["grave",[[0.24,0.25],[0.54,0.7],[0.79,0.36]],"Могильники"],["camp",[[0.26,0.5],[0.55,0.25],[0.82,0.62]],"Союзный лагерь"],["ritual",[[0.48,0.47],[0.7,0.23],[0.78,0.71]],"Берег великой волны"],["ritual",[[0.48,0.47],[0.7,0.23],[0.78,0.71]],"Берег великой волны"],["mountain",[[0.24,0.25],[0.51,0.65],[0.85,0.3]],"Горный перевал"],["mountain",[[0.22,0.65],[0.54,0.3],[0.87,0.7]],"Кавказский серпантин"],["mountain",[[0.25,0.25],[0.52,0.68],[0.8,0.3]],"Южная цитадель"]];
const palette={city:['#9eafb8','#536d79'],camp:['#b8c5c6','#77878a'],steppe:['#c1cbd0','#9faeb5'],coast:['#9bb6c0','#637b88'],rail:['#9da9b1','#4d616c'],mountain:['#b0c1ca','#7c8c97'],ritual:['#668b9e','#354e61'],river:['#a8c4cc','#73939f'],fort:['#9eafb7','#65757e'],snow:['#e3eaec','#b5c6cd'],grave:['#829ba8','#506b79']};
function echoMap(){return echoMaps[(state?.chapter||1)-1]}
function mapPoints(){return echoMap()[1].map(([x,y])=>[Math.round(x*WW),Math.round(y*WH)])}
function mapExit(){const [x,y]=mapPoints()[2];return {x,y}}
function echoTerrain(){
 const [kind,,label]=echoMap(),[base,road]=palette[kind],seed=state.chapter===23?22:state.chapter,r=seeded(61027+seed*271),canvas=document.createElement('canvas');canvas.width=WW;canvas.height=WH;const c=canvas.getContext('2d');c.fillStyle=base;c.fillRect(0,0,WW,WH);
 const pts=mapPoints(),route=[[210,210],...pts];
 for(let i=0;i<1800;i++){let x=r()*WW,y=r()*WH,w=8+r()*70;c.fillStyle=i%3?'#ffffff19':'#253c5022';c.beginPath();c.ellipse(x,y,w,w*.38,0,0,7);c.fill()}
 function path(points,width,color){c.strokeStyle=color;c.lineWidth=width;c.lineJoin='round';c.lineCap='round';c.beginPath();points.forEach(([x,y],i)=>i?c.lineTo(x,y):c.moveTo(x,y));c.stroke()}
 if(kind==='city'||kind==='camp'||kind==='fort'){for(const [x,y] of pts){path([[x,0],[x,WH]],52,road);path([[0,y],[WW,y]],54,road);for(let i=0;i<5;i++){c.fillStyle='#324a5625';c.fillRect(x+80+(i%2)*100,y-160+Math.floor(i/2)*83,78,60)}}}
 else if(kind==='rail'){for(let i=0;i<3;i++){let y=WH*(.26+i*.10);path([[0,y],[WW,y]],28,road);for(let x=0;x<WW;x+=24){c.fillStyle='#35464e';c.fillRect(x,y-15,5,30)}path([[0,y-8],[WW,y-8]],3,'#d0dce0');path([[0,y+8],[WW,y+8]],3,'#d0dce0')}}
 else if(kind==='coast'||kind==='river'||kind==='ritual'){const y=WH*(kind==='river'?.54:.83);path([[0,y],[WW*.35,y-55],[WW*.72,y+60],[WW,y-30]],kind==='river'?125:260,'#527c93');path([[0,y],[WW*.35,y-55],[WW*.72,y+60],[WW,y-30]],kind==='river'?85:210,'#7aa6b8');path(route,48,road)}
 else path(route,kind==='mountain'?60:38,road);
 if(kind==='ritual'||kind==='grave'){for(const [x,y] of pts){for(const rad of [80,110,145]){c.strokeStyle='#7edce099';c.lineWidth=3;c.beginPath();c.ellipse(x,y,rad,rad*.66,0,0,7);c.stroke()}for(let j=0;j<12;j++){const a=j*Math.PI/6;c.fillStyle='#293e4c';c.fillRect(x+Math.cos(a)*125-5,y+Math.sin(a)*82-9,10,18)}}}
 if(kind==='mountain'){for(let i=0;i<15;i++){const x=r()*WW,y=r()*WH;if(route.some(p=>Math.hypot(x-p[0],y-p[1])<230))continue;const rx=40+r()*90,ry=30+r()*65;c.fillStyle='#526775';c.beginPath();c.moveTo(x-rx,y+ry);c.lineTo(x,y-ry);c.lineTo(x+rx,y+ry);c.closePath();c.fill();c.fillStyle='#dae8ed';c.beginPath();c.moveTo(x-rx*.32,y-ry*.25);c.lineTo(x,y-ry);c.lineTo(x+rx*.36,y-ry*.22);c.closePath();c.fill()}}
 for(let i=0;i<150;i++){const x=r()*WW,y=r()*WH;c.strokeStyle='#e3f3f54d';c.lineWidth=1.5;c.beginPath();c.moveTo(x,y);c.lineTo(x+12+r()*24,y-6+r()*16);c.stroke()}
 drawEchoDistricts(c);TR=canvas;
}


/* Physical map objects, not just painted ground. Each chapter has its own district plan. */
const districtPlans=[
[56,135,105,'port'],[78,150,122,'metro'],[35,110,85,'shelter'],[6,72,48,'steppe'],[24,118,78,'coast'],[29,145,54,'rail'],[17,105,82,'archive'],[14,85,65,'ruin'],[8,80,54,'road'],[4,60,44,'snow'],[13,95,66,'river'],[29,92,68,'fort'],[51,125,94,'archivecity'],[25,104,75,'castle'],[43,112,86,'refuge'],[12,80,55,'camp'],[10,75,60,'altar'],[24,105,78,'coastarchive'],[27,92,62,'front'],[9,74,55,'grave'],[36,100,76,'alliance'],[16,95,70,'wave'],[16,95,70,'wave'],[9,82,60,'pass'],[13,88,65,'village'],[24,105,82,'citadel']
];
function echoDistricts(){
 const a=state,n=a.chapter,[count,width,depth,style]=districtPlans[n-1],kind=echoMap()[0],rng=seeded(9981+(n===23?22:n)*731),pts=mapPoints(),route=[[210,210],...pts],reserved=[...E.filter(e=>!e.dead).map(e=>({x:e.x,y:e.y,r:(e.r||12)+35})),...a.corpses.map(c=>({x:c.x,y:c.y,r:38})),...a.zones.map(z=>({...z,r:165})),...(a.points||[]).map(z=>({...z,r:145})),...pts.map(([x,y])=>({x,y,r:145})),{x:a.exit.x,y:a.exit.y,r:130},...(a.relicPos?[{...a.relicPos,r:120}]:[])];
 const urban=['port','metro','archivecity','refuge','shelter','alliance'].includes(style);
 const distance=(x,y,p,q)=>{const dx=q[0]-p[0],dy=q[1]-p[1],v=Math.max(0,Math.min(1,((x-p[0])*dx+(y-p[1])*dy)/(dx*dx+dy*dy||1)));return Math.hypot(x-p[0]-v*dx,y-p[1]-v*dy)};
 const corridor=(x,y,r=0)=>route.slice(1).some((q,i)=>distance(x,y,route[i],q)<85+r);
 const placed=[];
 function add(x,y,w,d,h,type){
  const radius=Math.hypot(w,d)/2;
  if(x<radius+35||x>WW-radius-35||y<radius+35||y>WH-radius-35||corridor(x,y,radius)||reserved.some(p=>Math.hypot(x-p.x,y-p.y)<p.r+radius+20)||placed.some(p=>Math.abs(x-p.x)<(p.w+w)/2+36&&Math.abs(y-p.y)<(p.d+d)/2+36))return false;
  const name=type==='tower'?'Многоэтажный жилой дом':type==='block'?'Жилой корпус':type==='warehouse'?'Промышленный склад':type==='wagon'?'Замёрзший вагон':type==='rock'?'Горная скала':type==='tent'?'Зимняя палатка':type==='wall'?'Укрепление':type==='monument'?'Каменный монумент':'Покинутый дом';
  const p={x,y,w,d,h,type:'echo_'+type,name,variant:Math.floor(rng()*4),rx:w/2,ry:d/2};placed.push(p);layout.props.push(p);
  layout.obstacles.push({x,y,rx:w*.5,ry:d*.5,echoSolid:true});
  return true;
 }
 for(let i=0;i<count*30&&placed.length<count;i++){
  const j=placed.length;let x,y,w=width*(.72+rng()*.52),d=depth*(.72+rng()*.5),h=35+rng()*28,type='house';
  if(urban){const gx=style==='metro'?205:style==='port'?185:170,gy=style==='metro'?180:155;x=110+Math.floor(rng()*Math.floor((WW-220)/gx))*gx+(rng()-.5)*35;y=105+Math.floor(rng()*Math.floor((WH-210)/gy))*gy+(rng()-.5)*30;type=j%5===0?'warehouse':j%3===0?'tower':'block';h=type==='tower'?(style==='metro'?145:105)+rng()*45:type==='block'?65+rng()*45:42;}
  else if(style==='rail'){x=140+rng()*(WW-280);y=WH*(.26+Math.floor(rng()*3)*.10)+(rng()<.5?-60:60);type=j%4?'wagon':'warehouse';w=type==='wagon'?120:155;d=type==='wagon'?32:78;h=type==='wagon'?30:50;}
  else if(['pass','village','citadel','archive'].includes(style)){x=100+rng()*(WW-200);y=100+rng()*(WH-200);type=j%3===0&&style!=='pass'?'house':'rock';if(type==='rock'){w*=1.35;d*=1.25;h=95+rng()*85}}
  else if(['fort','castle','front'].includes(style)){x=WW*(.35+Math.floor(rng()*3)*.22)+(rng()-.5)*65;y=100+rng()*(WH-200);type=j%4===0?'tower':'wall';h=type==='tower'?85:35;w=type==='wall'?80:w;d=type==='wall'?36:d;}
  else if(['wave','altar','ruin','grave'].includes(style)){const p=pts[j%3],ang=rng()*Math.PI*2,rad=210+rng()*180;x=p[0]+Math.cos(ang)*rad;y=p[1]+Math.sin(ang)*rad;type='monument';w=45+rng()*30;d=45+rng()*30;h=45+rng()*55;}
  else{x=100+rng()*(WW-200);y=100+rng()*(WH-200);type=kind==='coast'?(j%3?'warehouse':'rock'):j%3?'tent':'house';h=type==='tent'?27:45;}
  add(x,y,w,d,h,type);
 }
 a.districts=placed;layout.routes=route;
}
function drawEchoDistricts(ctx){
 for(const p of state.districts||[]){const {x,y,w,d,h,type}=p;ctx.save();ctx.translate(x,y);
 ctx.fillStyle='#283c4a55';ctx.fillRect(-w/2+12,-d/2+12,w,d);
 if(type==='echo_rock'){ctx.fillStyle='#607585';ctx.beginPath();ctx.moveTo(-w/2,d/2);ctx.lineTo(-w*.1,-h*.6);ctx.lineTo(w*.16,-h*.85);ctx.lineTo(w/2,d/2);ctx.fill();ctx.fillStyle='#d2e3eb';ctx.beginPath();ctx.moveTo(-w*.23,-h*.2);ctx.lineTo(w*.16,-h*.85);ctx.lineTo(w*.33,-h*.2);ctx.fill();}
 else {ctx.fillStyle=type==='echo_tent'?'#777e83':'#53636e';ctx.fillRect(-w/2,-d/2-h*.32,w,d+h*.32);ctx.fillStyle='#c2d3da';ctx.fillRect(-w/2,-d/2-h*.32,w,d*.75);ctx.fillStyle='#2e424e';for(let j=0;j<Math.max(1,Math.floor(h/24));j++)for(let k=0;k<Math.floor(w/24);k++)ctx.fillRect(-w/2+8+k*24,d/2-9-j*9,10,5);}
 ctx.restore();}
}

function terrain(){return echoTerrain();}
function legacyEchoTerrain(){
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
 const u=unit(1,'kaz',kind?2:0,x,y);u.echoHome={x,y};u.nm=kind?'Стрелок выживших':'Защитник';u.mh=u.hp=Math.round((kind?90:125)*difficulty().hp);u.dmg=(kind?12:13)*difficulty().dmg;u.sn='def';u.gd=0;return u;
}
function launch(chapter=1,options=null){
 const saved=progress();const difficultyId=setting(options?.difficulty??saved.difficulty??1,3,1),aspectId=setting(options?.aspect??saved.aspect??1,3,1);try{localStorage.setItem(KEY,JSON.stringify({...saved,difficulty:difficultyId,aspect:aspectId}))}catch(_){}
 chapter=Math.max(1,Math.min(LAST_CHAPTER,Math.floor(Number(chapter)||1),Number(progress().completed||0)+1));lastChapter=chapter;
 if(window.kubanOnlineAlpha?.currentMatch){toast('Сначала завершите сетевую игру');return}
 if(active())mis.echo=false;
 state=null;
 const eston=isEston(chapter),config=chapters[chapter-1];start(config[1],eston?'kaz':'nov',difficultyId,-1,{g:300,size:1,biome:3,n:false});
 if(!run)return;
 state={lastCast:-99,lastCombat:-99,chapter,difficulty:difficultyId,aspect:aspectId,structures:[],zones:[],hold:0,wave:0,nextWave:80,essence:chapter===2?85:60,mana:chapter===1?Math.round(aspects[aspectId].mana*.6):aspects[aspectId].mana,ready:[0,0,0],corpses:[],ruins:[],raised:0,destroyed:0,aiAt:0,relic:false,exit:{x:WW-170,y:WH-190},hero:null};
 mis.echo=true;mis.q=[];mis.map='Замёрзший город · Мёртвые улицы';mis.inc=1;
 E=[];FX=[];IT=[];DEC=[];sel=[];groups={};gold=[0,0];UP=[[0,0],[0,0]];uid=0;place=null;amode=0;
 PONDS=[];layout.obstacles=[];layout.props=[];layout.routes=[];layout.bases=[{x:200,y:230},{x:WW-170,y:WH-190}];
 const h=unit(0,config[1],9,210,210);state.hero=h;
 if(eston){
 Object.assign(h,{nm:'Адмирал Эстон',mh:aspect().hp,hp:aspect().hp,dmg:aspect().dmg,ar:2,sp:70,acd:1.4});
 h.base={mh:aspect().hp,dmg:aspect().dmg,ar:2,sp:70,acd:1.4};h.spec={...h.spec,c:'#192b40',p:'#263d50',sk:'#b5dce2',h:'cap',w:'sabre',x:'gold'};}
 if(chapter<=2){
 for(const [x,y,k] of [[295,235,0],[325,260,0],[345,210,0],[360,280,0],[570,420,1],[620,460,0],[665,410,2],[690,470,0],[990,700,1],[1030,740,2],[1090,700,0],[1150,770,1],[1510,900,2],[1570,950,0],[1630,910,1],[2050,1160,1],[2090,1220,2],[2160,1160,0],[2250,1290,1],[2300,1350,2]])corpse(x,y,k);
 [[580,255],[720,540],[900,390],[1150,580],[1300,810],[1420,1040],[1660,690],[1850,1010],[2010,1450],[2300,970],[2500,1370],[2690,1500]].forEach((p,i)=>building(p[0],p[1],i));
 [[790,440,0],[840,470,1],[1190,720,0],[1240,750,1],[1450,900,0],[1510,920,1],[1690,1080,0],[1770,1100,1],[2110,1250,0],[2180,1290,1],[2480,1460,0],[2520,1490,0],[2560,1450,1]].forEach(p=>guard(...p));
 state.relicPos=chapter===1?{x:1700,y:1170}:null;if(chapter===2){for(const e of E.filter(e=>e.team===1)){e.dead=1}state.corpses=[];for(const [x,y] of mapPoints()){for(let j=0;j<7;j++)corpse(x-75+j%3*45,y-105+Math.floor(j/3)*40,j%3);for(let j=0;j<4;j++)guard(x+100+j%2*35,y+90+Math.floor(j/2)*45,j%2);building(x+175,y-85,1)}setupSecond();}}else setupLater(config);prepareEchoObjectives();worldHills=[];worldObjects=[];worldEvents=[];worldNext=Infinity;
 villages=[];frontierSites=[];herbPatches=[];if(eston){factionOpen=false;document.body.dataset.race='eston';ficApply();}else factionReset();
 echoDistricts();terrain();Z=cl(1.05,mnZ(),2.2);cam={x:h.x-W/Z/2,y:h.y-H/Z/2};clampC();sel=[h];ex.fill(0);vs.fill(0);fog();hud.p='';
 $('menu').hidden=true;paused=0;run=true;pane.hidden=false;setMus((eston?'eston':config[1])+'/battle');
 showTalk(echoStory[chapter-1][0],()=>{if(active()&&state.chapter===chapter)toast(chapter===1?'Q — поднимите первых мертвецов.':config[4])});
}
window.KWEchoStart=launch;
window.KWEchoContinue=()=>launch(Math.min(LAST_CHAPTER,Number(progress().completed||0)+1));
const priorBarrier=campaignBarrier;campaignBarrier=function(x,y,r=0){if(!active())return priorBarrier(x,y,r);return (layout?.obstacles||[]).some(o=>o.echoSolid?Math.abs(x-o.x)<o.rx+r&&Math.abs(y-o.y)<o.ry+r:((x-o.x)/(o.rx+r))**2+((y-o.y)/(o.ry+r))**2<1)};
const priorTerrain=buildTerrain;buildTerrain=function(){if(active())return terrain();return priorTerrain()};
function finish(win){
 if(!active())return;
 const a=state;if(a.finishing)return;a.finishing=true;if(win){showTalk(echoStory[a.chapter-1][2],()=>{if(state===a)finishScreen(true)});return}finishScreen(false);
}
function finishScreen(win){
 if(!active())return;
 const a=state;if(win){const p=progress();try{localStorage.setItem(KEY,JSON.stringify({...p,completed:Math.max(a.chapter,p.completed||0),raised:a.raised,destroyed:a.destroyed,...(a.mode==='ritual'?{ritualSacrificed:a.sacrificed}:{})}))}catch(_){}}
 run=false;paused=0;pane.hidden=true;if($('heroProgress'))$('heroProgress').hidden=true;if($('heroQuick'))$('heroQuick').style.display='none';
 $('mw').innerHTML='<section class="pause-shell"><h1>'+(win?titleFor(a.chapter)+' — победа':'Герой пал или задача провалена')+'</h1><p>Воскрешено: '+a.raised+' · Разрушено: '+a.destroyed+'</p><p>'+(win?(a.chapter===LAST_CHAPTER?'Эстон потерял первую армию, но сохранил знания. В Кавказских горах собирается новый южный легион. Конец дополнения.':chapters[a.chapter][4]):'Попробуйте пройти главу снова.')+'</p>'+(win&&a.chapter<LAST_CHAPTER?'<button class="b" data-echo-next>Следующая глава</button> ':'')+'<button class="b" data-echo-retry>Повторить главу</button> <button class="b" data-echo-return>Меню дополнения</button></section>';
 $('menu').hidden=false;state=null;mis.echo=false;
}

const extra=document.createElement('div');extra.hidden=true;extra.style.cssText='display:flex;flex-wrap:wrap;justify-content:center;gap:4px;margin-top:8px';pane.append(extra);
const choices=[['citadel','Цитадель · 70',70],['crypt','Склеп · 45',45],['altar','Алтарь · 50',50],['guardian','Страж · 35',35],['herald','Вестник · 30',30],['obelisk','Обелиск · 55',55],['grave','Могильный круг · 60',60],['dock','Верфь · 85',85],['siege','Пушка · 65',65]];
const buildButtons=choices.map(([type,name,cost])=>{const b=document.createElement('button');b.className='b';b.textContent=name;b.style.cssText='font-size:11px;padding:5px;background:#1f3543;color:#bce9fa';b.onclick=()=>construct(type,cost);extra.append(b);return b});
function ownedStructure(type){return state.structures.find(b=>!b.dead&&b.echoType===type)}
function construct(type,cost){
 if(!active()||!run||paused||![2,26].includes(state.chapter)||hero().dead||state.essence<cost)return;
 const a=state,h=hero(),node=a.zones.find(z=>z.owned&&near(h,z,145));
 if(['guardian','herald','siege'].includes(type)){
  const base=ownedStructure(type==='guardian'?'crypt':type==='siege'?'dock':'altar');if(!base||!near(h,base,240)||living().length>=armyLimit()||t<(a.trainAt||0)){toast('Нужны свободный лимит и соответствующее здание рядом');return}
  a.essence-=cost;a.trainAt=t+8;const p=campaignFree(base.x+base.r+30,base.y);undead(p.x,p.y,type==='guardian'?3:type==='siege'?5:4);return;
 }
 if(['obelisk','grave','dock'].includes(type)&&ownedStructure(type))return;
 if(!node){toast('Эстон должен находиться рядом с подчинённым узлом');return}
 if(type==='citadel'&&ownedStructure(type)||type==='altar'&&ownedStructure(type)||type==='crypt'&&a.structures.filter(b=>!b.dead&&b.echoType==='crypt').length>=2)return;
 const count=a.structures.filter(b=>!b.dead&&b.echoNode===node).length;
 if(count>=4){toast('Этот узел уже застроен');return}
 const angle=count*1.57+.65,x=node.x+Math.cos(angle)*105,y=node.y+Math.sin(angle)*105;
 const p=campaignFree(x,y),b=bld(0,'nov',type==='citadel'?'h':type==='crypt'?'s':type==='obelisk'?'t':'b',p.x,p.y,1);
 b.echoType=type;b.echoNode=node;b.nm=({citadel:'Цитадель мёртвых',crypt:'Склеп',altar:'Алтарь глубин',obelisk:'Ледяной обелиск',grave:'Могильный круг',dock:'Проклятая верфь'})[type];b.mh=b.hp=({citadel:900,crypt:360,altar:450,obelisk:520,grave:400,dock:650})[type];b.ar=2;a.structures.push(b);a.essence-=cost;
 FX.push({ty:'r',x:b.x,y:b.y,rad:65,l:1,c:'#a9eaff'});toast(b.nm+' возведён');
}
function updateBuildButtons(){
 if(!active()||![2,26].includes(state.chapter))return;const a=state;for(let i=0;i<choices.length;i++){const [type,,cost]=choices[i];buildButtons[i].disabled=a.essence<cost||hero().dead||(type==='citadel'||type==='altar')&&!!ownedStructure(type)||type==='crypt'&&a.structures.filter(b=>!b.dead&&b.echoType==='crypt').length>=2||(type==='guardian'||type==='herald')&&(!ownedStructure(type==='guardian'?'crypt':type==='siege'?'dock':'altar')||living().length>=armyLimit()||t<(a.trainAt||0))}
}
function setupSecond(){
 const a=state;mis.map='Ледяное царство · Краснодар';a.raised=8;
 a.zones=mapPoints().map(([x,y])=>({x,y,capture:0,owned:false}));
 for(let i=0;i<8;i++)undead(240+(i%4)*32,270+Math.floor(i/4)*34,i%3);
 for(let i=0;i<6;i++)guard(1300+i*65,850+(i%2)*70,i%2);
}
function secondTick(dt){
 const a=state,h=hero(),us=living();
 const altar=ownedStructure('altar');if(altar)a.essence=Math.min(maxEssence,a.essence+dt*.35);
 const grave=ownedStructure('grave');if(grave&&t>=(a.graveAt||0)&&a.essence>=20&&living().length<armyLimit()){const c=a.corpses.find(v=>!v.used&&near(v,grave,260));if(c){c.used=true;a.essence-=20;a.graveAt=t+12;undead(c.x,c.y,c.kind);a.raised++}}
 const ob=ownedStructure('obelisk');if(ob)for(const u of E){if(!u.dead&&u.team===1&&u.k==='u'&&near(u,ob,190))u.sl=Math.max(u.sl||0,.25)}
 for(const z of a.zones){
  const friends=us.filter(u=>near(u,z,95)).length+(near(h,z,95)?1:0);
  const hostile=E.some(u=>!u.dead&&u.team===1&&u.k==='u'&&near(u,z,105));
  if(friends>=2&&!hostile)z.capture=Math.min(10,z.capture+dt);
  else if(!z.owned)z.capture=Math.max(0,z.capture-dt*.3);
  if(z.capture>=10&&!z.owned){z.owned=true;a.essence=Math.min(100,a.essence+20);toast('Узел силы подчинён')}
 }
 if(a.zones.every(z=>z.owned)&&ownedStructure('citadel')&&!E.some(u=>!u.dead&&u.team===1&&u.k==='u'&&near(u,ownedStructure('citadel'),160)))a.hold=Math.min(60,a.hold+dt);
 else a.hold=0;
 if(t>=a.nextWave&&a.wave<6){a.wave++;a.nextWave=t+55;const base=ownedStructure('citadel');for(let i=0;i<Math.min(8,3+a.wave);i++){const u=guard(WW-120-i*35,130+(i%3)*55,i%3===0?1:0);u.echoRaider=true;u.echoHome=base?{x:base.x,y:base.y}:{x:h.x,y:h.y};}toast('Контратака выживших: '+a.wave+'/6')}
}


const ritualButton=document.createElement('button');ritualButton.className='b';ritualButton.textContent='Жертва легиона';ritualButton.style.display='none';pane.append(ritualButton);
ritualButton.onclick=()=>{if(!active()||paused||!run||!['sacrifice','ritual'].includes(state.mode))return;const a=state,h=hero(),u=living().filter(v=>near(v,h,230)).sort((x,y)=>D(h,x)-D(h,y))[0];if(a.mode==='ritual'&&a.sacrificed>=a.fullRitual-1){toast('Последний легион ещё не прибыл к алтарю');return}if(!u||!near(h,a.points[0],150)){toast('Подведите Эстона и нежить к алтарю');return}if(t<(a.sacrificeAt||0))return;a.sacrificeAt=t+1.5;u.dead=1;a.sacrificed++;a.mana=Math.min(manaCap(),a.mana+7);FX.push({ty:'r',x:u.x,y:u.y,rad:38,l:1,c:'#8ae9ff'});};
function setupLater(config){
 const a=state,h=hero(),eston=isEston(a.chapter);
 a.mode=config[2];a.status='Подготовка';a.hint=config[4];a.sacrificed=0;a.nextWave=45;a.wave=0;a.done=false;a.failed=false;a.clock=0;a.points=[];
 mis.map=config[3]+' · '+config[0];
 const pts=mapPoints();
 const makePoint=(x,y,n)=>({x,y,n,hold:0,done:false});
 a.points=pts.map((p,i)=>makePoint(...p,['Западный район','Центральный район','Восточный район'][i]));
 if(eston){a.raised=8;for(let i=0;i<(a.mode==='retreat'?3:10);i++)undead(230+i%5*35,270+Math.floor(i/5)*38,i%3);
  for(let i=0;i<27;i++){const p=pts[Math.floor(i/9)];corpse(p[0]-90+(i%3)*55,p[1]-75+Math.floor(i%9/3)*45,i%3)}
 }else{
  gold[0]=120;for(let i=0;i<9;i++){const u=unit(0,config[1],i%2,230+i%5*35,270+Math.floor(i/5)*38);u.sn='agg'}
 }
 for(let i=0;i<3;i++){const p=a.points[i];for(let j=0;j<(a.mode==='retreat'?2:3+i);j++){const u=guard(p.x+100+j%3*35,p.y+100+Math.floor(j/3)*45,j%3===0?1:0);if(!eston){u.echoUndead=true;u.nm='Нежить';u.spec={...u.spec,c:'#526e79',sk:'#a3ced5'}}}building(p.x+170,p.y-100,i)}
 if(['defend','supply'].includes(a.mode)){a.base=bld(0,config[1],'h',360,310,1);a.base.nm='Убежище живых';a.base.hp=a.base.mh=1100}
 if(a.mode==='escort'){a.cargo=Array.from({length:5},(_,i)=>{const u=unit(0,config[1],-1,240+i*30,350);u.nm='Беженец';u.wk=false;u.dmg=0;u.sn='pas';u.echoCargo=true;return u});a.points=[makePoint(mapExit().x,mapExit().y,'Пункт эвакуации')];}
 if(['sacrifice','ritual'].includes(a.mode)){a.points=[makePoint(mapPoints()[0][0],mapPoints()[0][1],'Алтарь волны')];a.goal=a.mode==='ritual'?14:8;if(a.mode==='ritual'){a.fullRitual=24;a.deadline=300;}}
 if(a.mode==='interrupt'){a.points=[makePoint(mapPoints()[0][0],mapPoints()[0][1],'Ритуальный алтарь')];a.target=bld(1,'nov','h',a.points[0].x,a.points[0].y,1);a.target.nm='Алтарь волны';a.target.echoType='altar';a.target.hp=a.target.mh=850+Math.min(23,Math.max(14,Number(progress().ritualSacrificed)||14))*15;a.deadline=300;}
 if(a.mode==='retreat'){a.points=[makePoint(mapExit().x,mapExit().y,'Горный перевал')];h.hp=260;a.mana=35;}
 if(a.mode==='final'){a.zones=pts.map(([x,y])=>({x,y,capture:0,owned:false}));a.points=[];a.nextWave=60;}
}

function echoEnemy(x,y,kind,role='guard'){
 const u=guard(x,y,kind);u.echoRole=role;
 if(!isEston(state.chapter)){u.echoUndead=true;u.nm=kind?'Мёртвый стрелок':'Мёртвый воин';u.spec={...u.spec,c:'#526e79',sk:'#a3ced5'}}
 return u;
}
function echoReinforce(p,count){
 const a=state,units=[];for(let i=0;i<count;i++){
  const angle=i*2.399+a.chapter*.71+a.wave*.37,r=200+(i%3)*38;
  const q=campaignFree(cl(p.x+Math.cos(angle)*r,55,WW-55),cl(p.y+Math.sin(angle)*r,55,WH-55));
  const u=echoEnemy(q.x,q.y,i%3===0?1:0,'reinforcement');u.echoRaider=true;units.push(u);
 }return units;
}
function prepareEchoObjectives(){
 const a=state,mode=a.mode;a.checkpoints=[];
 if(a.chapter===1){a.relicGuards=Array.from({length:3},(_,i)=>echoEnemy(a.relicPos.x+90+i*30,a.relicPos.y-50+i*30,i%2));return}
 if(a.chapter===2||mode==='final')return;
 if(['scout','research','search','capture','supply'].includes(mode)){
  const labels={scout:['Передовой дозор','Скрытая стоянка','Наблюдательный пост'],research:['Архив записей','Хранилище копий','Лаборатория'],search:['Первый фрагмент','Второй фрагмент','Хранилище рукописи'],capture:['Передовой рубеж','Центральный узел','Последний оплот'],supply:['Продовольственный склад','Запасы топлива','Медицинский склад']};
  a.points.forEach((p,i)=>{
   p.n=labels[mode][i];p.guards=E.filter(u=>!u.dead&&u.team===1&&u.k==='u'&&near(u,p,260));
   for(let j=0;j<1+(a.chapter>=11?1:0);j++)p.guards.push(echoEnemy(cl(p.x-100-j*24,55,WW-55),cl(p.y+70+j*38,55,WH-55),j%2));
   p.required=mode==='scout'?8:mode==='research'?22:mode==='capture'?20:mode==='supply'?12:16;
   p.target=E.find(u=>!u.dead&&u.echoRuin&&near(u,p,220));
  });
 }
 if(['escort','retreat'].includes(mode)){
  a.checkpoints=mapPoints().slice(0,2).map(([x,y],i)=>({x,y,n:mode==='escort'?'Безопасная стоянка '+(i+1):'Рубеж отхода '+(i+1),done:false,hold:0}));
  a.checkpoints.forEach(p=>{p.guards=E.filter(u=>!u.dead&&u.team===1&&u.k==='u'&&near(u,p,260));});
 }
 if(mode==='interrupt'){a.seals=mapPoints().slice(1).map(([x,y],i)=>{const b=bld(1,'nov','t',x,y,1);b.nm='Печать ритуала '+(i+1);b.hp=b.mh=350;b.echoSeal=true;return b});a.deadline=420;}
 if(mode==='defend'){a.nextWave=25;a.base.mh=a.base.hp=1350;}
}
function echoObjectiveTick(dt){
 const a=state,h=hero(),mode=a.mode,own=E.filter(u=>!u.dead&&u.team===0&&u.k==='u'&&!u.echoCargo&&u!==h);
 const hostile=p=>E.some(u=>!u.dead&&u.team===1&&u.k==='u'&&near(u,p,125));
 const status=(x,y)=>{a.status=x;a.hint=y;};
 if(['escort','retreat'].includes(mode)){
  const p=a.checkpoints.find(q=>!q.done);
  if(p){
   const cargo=mode==='escort'?a.cargo.filter(u=>!u.dead&&near(u,p,150)).length:0;
   if(near(h,p,145)&&(mode==='escort'?cargo>=3:own.some(u=>near(u,p,155)))&&!hostile(p)&&p.guards.every(u=>u.dead)){p.hold+=dt;if(p.hold>=5){p.done=true;echoReinforce(p,mode==='retreat'?2:3);toast('Рубеж пройден — противник преследует отряд');}}else p.hold=Math.max(0,p.hold-dt*.5);
   status('Рубежи '+a.checkpoints.filter(q=>q.done).length+'/2 · '+p.n+' '+Math.floor(p.hold)+'/5 с',mode==='escort'?'Очистите стоянку и подведите минимум троих беженцев.':'Очистите проход, держите героя рядом с отрядом.');
   if(mode==='escort'&&a.cargo.filter(u=>!u.dead).length<3)a.failed=true;
   return true;
  }
 }
 if(!['scout','research','search','capture','supply'].includes(mode))return false;
 const p=a.points.find(q=>!q.done);
 if(!p){
  const exit=a.exit,survivors=own.filter(u=>near(u,exit,175)).length;
  status('Все задачи выполнены · Отход '+survivors+'/3','Соберите героя и минимум троих бойцов у выхода.');
  if(near(h,exit,125)&&survivors>=3&&!hostile(exit))a.done=true;return true;
 }
 const cleared=p.guards.every(u=>u.dead)&&!hostile(p),friends=own.filter(u=>near(u,p,125)).length;
 const close=near(h,p,120)&&friends>=(mode==='scout'?2:3);
 const buildingClear=mode!=='capture'||!p.target||p.target.dead;
 if(cleared&&close&&buildingClear){
  if(!p.started){p.started=true;p.guards.push(...echoReinforce(p,mode==='scout'?2:3+(a.chapter>=14?1:0)));toast('Вражеское подкрепление! Удерживайте позицию.');}
  else {p.hold+=dt;if(p.hold>=p.required){p.done=true;if(mode==='supply')gold[0]+=90;if(isEston(a.chapter))a.mana=Math.min(manaCap(),a.mana+10);toast('Задача выполнена: '+p.n);}}
 }else p.hold=Math.max(0,p.hold-dt*.4);
 const done=a.points.filter(q=>q.done).length;
 status('Этап '+(done+1)+'/3 · '+p.n+' · '+Math.floor(p.hold)+'/'+p.required+' с',!cleared?'Уничтожьте гарнизон и подошедшее подкрепление.':!buildingClear?'Разрушьте укрепление перед захватом.':mode==='research'?'Защитите Богдана и удерживайте архив.':mode==='supply'?'Охраняйте склад, пока собираются припасы.':'Подведите героя и отряд, удерживайте позицию.');
 return true;
}
function laterTick(dt){
 const a=state,h=hero(),mode=a.mode,eston=isEston(a.chapter);
 const own=E.filter(u=>!u.dead&&u.team===0&&u.k==='u'&&!u.echoCargo);
 const hostile=p=>E.some(u=>!u.dead&&u.team===1&&u.k==='u'&&near(u,p,100));
 const goal=(text,hint)=>{a.status=text;a.hint=hint||chapters[a.chapter-1][4]};
 if(a.base?.dead){a.failed=true;return}
 if(echoObjectiveTick(dt))return;
 if(mode==='final'){
  secondTick(dt);goal('Узлы '+a.zones.filter(z=>z.owned).length+'/3 · Удержание '+Math.floor(a.hold)+'/60 · Легион '+living().length+'/18','Возведите цитадель, склепы и соберите новый южный легион.');
  if(a.hold>=60&&living().length>=18&&ownedStructure('citadel'))a.done=true;return
 }
 if(['sacrifice','ritual'].includes(mode)){
  goal('Жертвы '+a.sacrificed+'/'+(mode==='ritual'?a.fullRitual:a.goal)+(mode==='ritual'?' · До прибытия союза '+Math.max(0,Math.ceil(a.deadline-t))+' с':''),'Подведите войска к алтарю, используйте кнопку жертвоприношения.');
  if(mode==='ritual'){if(a.sacrificed>=a.goal&&!a.waveRaised){a.waveRaised=true;toast('Волна поднялась. Для завершения нужны ещё жертвы.')}if(t>=a.deadline){if(a.sacrificed>=a.goal)a.done=true;else a.failed=true;return}}else if(a.sacrificed>=a.goal){a.done=true;return}
 }else if(mode==='interrupt'){
  goal('Печати '+a.seals.filter(b=>b.dead).length+'/2 · Алтарь '+Math.max(0,Math.ceil(a.target.hp))+' HP · Осталось '+Math.max(0,Math.ceil(a.deadline-t))+' с','Разрушьте две печати и алтарь до окончания времени.');
  if(a.target.dead&&a.seals.every(b=>b.dead)){a.done=true;return}if(t>=a.deadline){a.failed=true;return}
 }else if(mode==='escort'){
  const p=a.points[0],surv=a.cargo.filter(u=>!u.dead),arr=surv.filter(u=>near(u,p,130));
  goal('Эвакуировано '+arr.length+'/3 · Выжило '+surv.length+'/5','Выберите беженцев и прикажите им двигаться к выходу под защитой армии.');
  if(surv.length<3)a.failed=true;else if(arr.length>=3&&near(h,p,170))a.done=true;
 }else if(mode==='retreat'){
  goal('Доберитесь до горного перевала','Эстон ослаблен. Сохраните героя и избегайте лишних боёв.');
  if(near(h,a.points[0],110))a.done=true;
 }else if(mode==='defend'){
  if(!hostile(a.base))a.clock+=dt;
  goal('Оборона '+Math.floor(a.clock)+'/150 с · Волны '+a.wave+'/'+(mode==='defend'?5:4),'Удерживайте убежище до завершения эвакуации.');
  if(a.clock>=150&&a.wave>=5&&!E.some(u=>!u.dead&&u.echoRaider))a.done=true;
 }else if(mode==='assault'){
  const left=E.filter(u=>!u.dead&&u.team===1&&(u.k==='b'||u.k==='u')).length;
  goal('Осталось противников и укреплений: '+left,'Уничтожьте сопротивление, сохранив героя.');if(!left)a.done=true;
 }else if(mode==='gather'){
  goal('Воскрешено '+a.raised+'/22 · Легион '+living().length+'/20','Соберите мертвецов для великого ритуала.');if(a.raised>=22&&living().length>=20)a.done=true;
 }else{
  for(const p of a.points){if(p.done)continue;const close=mode==='capture'?own.filter(u=>near(u,p,95)).length>=2:near(h,p,105);if(close&&!hostile(p)){p.hold+=dt;if(p.hold>=(mode==='scout'?3:mode==='research'?15:10)){p.done=true;toast('Задача выполнена: '+p.n);if(mode==='supply')gold[0]+=60;}}}
  const done=a.points.filter(p=>p.done).length;goal((mode==='research'?'Исследовано':mode==='supply'?'Припасы':mode==='capture'?'Захвачено':'Обследовано')+' '+done+'/'+a.points.length,'Подойдите к отметкам и удерживайте их без противников.');
  if(done===a.points.length)a.done=true;
 }
 if(['defend','sacrifice','ritual','interrupt'].includes(mode)&&t>=a.nextWave&&a.wave<(mode==='defend'?5:4)){a.wave++;a.nextWave=t+(mode==='defend'?30:40);for(let i=0;i<4+a.wave;i++){const u=guard(WW-120-i*35,150+(i%3)*45,i%3===0?1:0);u.echoRaider=true;u.echoHome={x:h.x,y:h.y};if(!eston){u.echoUndead=true;u.nm='Нежить'}}toast('Подходит вражеский отряд '+a.wave+'/'+(mode==='defend'?5:4))}
}
function drawLater(){
 const a=state;
 for(const p of [...a.points,...a.zones,...(a.checkpoints||[]),...(['scout','research','search','capture','supply'].includes(a.mode)&&a.points.every(q=>q.done)?[{...a.exit,n:'Выход отряда'}]:[])]){if(!p)continue;g.strokeStyle=p.done||p.owned?'#6fdcff':'#d6bd89';g.lineWidth=3;g.beginPath();g.arc(p.x,p.y,65,0,7);g.stroke();g.fillStyle=g.strokeStyle;g.font='bold 14px Arial';g.textAlign='center';g.fillText(p.n||'Узел силы',p.x,p.y-72)}
}

function midReached(a){if(a.chapter===1)return a.raised>=4;if(a.chapter===2||a.mode==='final')return a.zones.some(z=>z.owned);if(a.mode==='ritual'||a.mode==='sacrifice')return a.sacrificed>=Math.ceil(a.goal/2);if(a.mode==='interrupt')return a.target.hp<=a.target.mh*.55;if(a.mode==='defend')return a.wave>=1;if(a.mode==='escort'||a.mode==='retreat')return hero().x>WW*.45;if(a.mode==='gather')return a.raised>=14;if(a.mode==='assault')return E.filter(u=>!u.dead&&u.team===1).length<9;return a.points.some(p=>p.done)}
const oldCheck=chk;chk=function(){if(!active())return oldCheck();if(!run||state.finishing)return;const h=hero();if(!h||h.dead)return finish(false);if(state.chapter>2){if(state.failed)return finish(false);if(state.done)return finish(true);return}if(state.chapter===2){if(state.hold>=60&&living().length>=10&&state.structures.some(b=>!b.dead&&b.echoType==='citadel'))finish(true);return}if(state.raised>=12&&state.destroyed>=6&&state.relic&&living().length>=8&&near(h,state.exit,120))finish(true)};
const oldTick=tick;tick=function(dt){
 if(!active())return oldTick(dt);
 if(isEston(state.chapter)){const a=state,h=hero(),quiet=t-Math.max(a.lastCast??-99,a.lastCombat??-99)>=combatDelay;const threatened=E.some(u=>!u.dead&&u.team===1&&u.k==='u'&&near(u,h,210));if(quiet&&!threatened)a.mana=Math.min(manaCap(),a.mana+dt*aspect().regen*difficulty().regen);state.essence=Math.min(maxEssence,state.essence+dt*(1+state.zones.filter(z=>z.owned).length*.35));}
 if(state.chapter>2)laterTick(dt);
 if(!state.midTalk&&!state.finishing&&!state.done&&!state.failed&&midReached(state)){state.midTalk=true;const a=state;showTalk(echoStory[a.chapter-1][1],()=>{});return;}
 if(state.chapter===2)secondTick(dt);
 if(state.chapter===1&&!state.relic&&near(hero(),state.relicPos,85)&&state.relicGuards.every(u=>u.dead)){state.relic=true;state.essence=Math.min(maxEssence,state.essence+35);toast('Найден фрагмент древнего манускрипта. Север ждёт.')}
 return oldTick(dt);
};
const oldAbility=useAb;useAb=function(h,n){if(active()&&h===hero()&&isEston(state.chapter))return cast(n);return oldAbility(h,n)};
const oldInfo=abilityInfo;abilityInfo=function(h,n){if(active()&&h===hero()&&isEston(state.chapter))return n===0?'Воскрешение: до 4 тел, '+aspect().raise+' маны за бойца, радиус 180, откат 13 с.':'Ледяной удар: 42 маны, до 6 целей, откат 23 с.';return oldInfo(h,n)};

const echoStyle=document.createElement('style');echoStyle.textContent="body[data-race=eston]{--nm:'ЦАРСТВО МЁРТВЫХ';--bg:#101a25;--pn:#203445;--bd:#7fabc1;--ac:#a5eaff;--g1:#304e60;--g2:#101e2b;--g3:#426579;--glow:#66c8ff55;--buttonHi:#b9e8ff;--panelBorder:#6d9db3;--rim-hi:#b9dbe8;--rim-mid:#668c9f;--rim-lo:#152c3b;--plate:#294454;--well:#111e29;--panelMain:linear-gradient(180deg,#263f52,#111f2c)}body[data-race=eston] #top,body[data-race=eston] #pan,body[data-race=eston] #obj,body[data-race=eston] #heroProgress{background:linear-gradient(155deg,#263e50,#101b28)!important;border-color:#789fb4!important;color:#d9f3ff!important}body[data-race=eston] #factionPanel,body[data-race=eston] #factionButton,body[data-race=eston] #fic,body[data-race=eston] #wm,body[data-race=eston] #cmd button[hidden]{display:none!important}body[data-race=eston] #top::before{font-size:clamp(12px,1.3vw,20px)!important}body[data-race=eston] #cmd .b{color:#d8f3ff!important;background:linear-gradient(#355467,#172a3a)!important;border-color:#779cad!important}body[data-race=eston] #kwEchoBattle{top:calc(var(--topH,52px) + 10px)!important;width:min(470px,43vw)!important}";document.head.append(echoStyle);

const oldFactionUpdate=factionUpdate;factionUpdate=function(dt){if(active()&&isEston(state.chapter))return;return oldFactionUpdate(dt)};
const oldSay=say;say=function(id,...args){if(active()&&isEston(state.chapter)&&id?.startsWith('nov/'))return;return oldSay(id,...args)};
const assetRoot='img/dlc/undead/';const echoArt={};for(const k of ['eston','citadel','crypt','altar','obelisk','grave','dock']){const im=new Image();im.src=assetRoot+k+'.webp';echoArt[k]=im;}
 const oldPortrait=portrait;portrait=function(e,sz){if(active()&&e===hero()&&isEston(state.chapter)&&echoArt.eston.naturalWidth)return echoArt.eston.src;if(active()&&e.echoType&&echoArt[e.echoType]?.naturalWidth)return echoArt[e.echoType].src;if(active()&&isEston(state.chapter)&&e.team===0&&(e.echoUndead||e===hero()))return icon('echo-'+(e===hero()?'hero':e.echoKind),(x,q)=>drawU(x,e,q/2,q*.93,q/60,{ph:0,mv:0,sw:-1,fx:1}),sz);return oldPortrait(e,sz)};
const oldHud=hud;hud=function(){
 const r=oldHud();if(active()&&isEston(state.chapter)){const h=hero();document.body.dataset.race='eston';for(const id of ['factionButton','factionPanel','fic','wm']){const el=$(id);if(el)el.hidden=true}const gd=$('gd');if(gd?.previousSibling?.nodeType===3)gd.previousSibling.textContent='Эссенция ';const cmd=$('cmd');for(const b of cmd.querySelectorAll('button[data-a]')){const a=b.dataset.a;if(/^a[01]$/.test(a)){const i=+a[1];b.innerHTML=(i?'Ледяной удар':'Воскрешение')+(state.ready[i]>t?' '+Math.ceil(state.ready[i]-t)+' с':'');b.title=abilityInfo(h,i);b.disabled=state.mana<[aspect().raise,frostCost][i]||state.ready[i]>t||state.raised<(i?4:0)}else if(!['atk','stp','hld','magg','mdef','mhold','mpas'].includes(a))b.hidden=true}for(const b of cmd.querySelectorAll('button:not([data-a])'))b.hidden=true;hud.p='';}else{const gd=$('gd');if(gd?.previousSibling?.nodeType===3)gd.previousSibling.textContent='Золото ';}pane.hidden=!active()||!run||!!paused;if(pane.hidden)return r;
 const a=state,h=hero();ritualButton.style.display=['sacrifice','ritual'].includes(a.mode)?'inline-block':'none';pane.querySelector('b').textContent=titleFor(a.chapter).toUpperCase()+' · '+difficulty().name+(isEston(a.chapter)?' · '+aspect().name:'');extra.hidden=![2,26].includes(a.chapter);extra.style.display=extra.hidden?'none':'flex';actions.style.display=isEston(a.chapter)?'flex':'none';updateBuildButtons();pane.querySelector('[data-stat]').textContent=isEston(a.chapter)?'Мана '+Math.floor(a.mana)+'/'+manaCap()+(t-Math.max(a.lastCast??-99,a.lastCombat??-99)<combatDelay?' · восстановление заблокировано':'')+' · Эссенция '+Math.floor(a.essence)+'/100 · Армия '+living().length+'/'+armyLimit():a.status||'Выполните задачу главы';
 pane.querySelector('[data-energy]').style.width=(isEston(a.chapter)?a.mana/manaCap()*100:100)+'%';
 pane.querySelector('[data-hint]').textContent=a.raised<4?'Q — поднимайте отмеченные тела':a.raised<8?'E — ледяной удар; разрушайте здания':'R — усиление армии; ищите манускрипт';
 for(let i=0;i<3;i++){buttons[i].disabled=h.dead||t<a.ready[i]||a.mana<[aspect().raise,frostCost,commandCost][i]||a.raised<[0,4,8][i];buttons[i].textContent=['Q · Воскрешение '+aspect().raise+'/боец','E · Ледяной удар 42','R · Воля адмирала 55'][i]+(t<a.ready[i]?' ('+Math.ceil(a.ready[i]-t)+')':'')}
 if(a.chapter>2){if(isEston(a.chapter)){$('gd').textContent=Math.floor(a.essence);$('gd').title='Эссенция нежити';$('sp').textContent=living().length+'/'+armyLimit()}pane.querySelector('[data-hint]').textContent=a.hint||chapters[a.chapter-1][4];$('obj').innerHTML='<h4>'+titleFor(a.chapter)+'</h4><div>'+a.status+'</div>';return r}
 $('gd').textContent=Math.floor(a.essence);$('gd').title='Эссенция нежити';$('sp').textContent=living().length+'/'+armyLimit();
 if(a.chapter===2){$('obj').innerHTML='<h4>Ледяное царство</h4><div>Узлы силы: '+a.zones.filter(z=>z.owned).length+'/3</div><div>Цитадель: '+(a.structures.some(b=>!b.dead&&b.echoType==='citadel')?'✓':'нет')+'</div><div>Удержание: '+Math.floor(a.hold)+'/60 с</div><div>Армия: '+living().length+'/10 минимум</div>';return r}
 $('obj').innerHTML='<h4>Мёртвые улицы</h4><div>Воскресить 12: '+a.raised+'/12</div><div>Разрушить 6 зданий: '+a.destroyed+'/6</div><div>Найти манускрипт: '+(a.relic?'✓':'не найден')+'</div><div>Собрать 8 бойцов и выйти на юго-восток</div>';
 return r;
};
const priorDrawB=drawB;drawB=function(c,e,x,y,k,P){const im=echoArt[e.echoType];if(active()&&im?.naturalWidth){const w=e.r*3.1*k,h=w*im.naturalHeight/im.naturalWidth;c.save();c.drawImage(im,x-w/2,y-h*.85,w,h);c.restore();return}return priorDrawB(c,e,x,y,k,P)};
const oldDraw=draw;draw=function(){
 const r=oldDraw();if(!active()||!run)return r;
 g.save();g.setTransform(S*Z,0,0,S*Z,-cam.x*S*Z,-cam.y*S*Z);
 for(const c of state.corpses){if(c.used||ST.fog&&!ex[ci(c.x,c.y)])continue;g.strokeStyle='#86e7fa';g.lineWidth=2;g.beginPath();g.ellipse(c.x,c.y,13,7,0,0,7);g.stroke();g.fillStyle='#334a5a';g.fillRect(c.x-8,c.y-3,16,6);}
 for(const q of state.ruins){g.fillStyle='#4a606b99';g.fillRect(q.x-q.r,q.y-q.r*.35,q.r*2,q.r*.7)}
 if(state.chapter>2){drawLater();g.restore();return r}
 if(state.chapter===2){for(const z of state.zones){g.strokeStyle=z.owned?'#6fdcff':'#d6bd89';g.lineWidth=3;g.beginPath();g.arc(z.x,z.y,68,0,7);g.stroke();g.fillStyle=g.strokeStyle;g.font='bold 14px Arial';g.textAlign='center';g.fillText(z.owned?'Узел подчинён':'Узел силы '+Math.floor(z.capture)+'/10',z.x,z.y-75)}g.restore();return r}
 for(const [p,label,color] of [[state.relicPos,state.relic?'Манускрипт найден':'Манускрипт','#c3f5ff'],[state.exit,'Выход из города','#e9d29d']]){
  if(p===state.relicPos&&ST.fog&&!ex[ci(p.x,p.y)])continue;g.strokeStyle=color;g.lineWidth=3;g.beginPath();g.arc(p.x,p.y,25+Math.sin(t*3)*3,0,7);g.stroke();g.font='bold 14px Arial';g.textAlign='center';g.fillStyle=color;g.fillText(label,p.x,p.y-32);
 }g.restore();return r;
};
const oldMenu=menu;menu=function(...args){const gd=$('gd');if(gd?.previousSibling?.nodeType===3)gd.previousSibling.textContent='Золото ';if(active()){pane.hidden=true;state=null;mis.echo=false}return oldMenu(...args)};
const oldStart=start;start=function(...args){const gd=$('gd');if(gd?.previousSibling?.nodeType===3)gd.previousSibling.textContent='Золото ';if(active()){state=null;pane.hidden=true;mis.echo=false}return oldStart(...args)};
const oldPause=pauseMenu;pauseMenu=function(){if(!active())return oldPause();paused=1;pane.hidden=true;$('mw').innerHTML='<section class="pause-shell"><h1>ПАУЗА</h1><p>Эхо мёртвого моря · '+titleFor(state.chapter)+'</p><button class="b" data-r=1>Продолжить</button> <button class="b" data-echo-retry>Начать заново</button> <button class="b" data-echo-return>Меню DLC</button></section>';$('menu').hidden=false};
$('menu').addEventListener('click',e=>{const b=e.target.closest('[data-echo-retry],[data-echo-return],[data-echo-next]');if(!b)return;e.preventDefault();e.stopImmediatePropagation();if(b.hasAttribute('data-echo-next'))launch(lastChapter+1);else if(b.hasAttribute('data-echo-retry'))launch(lastChapter);else{menu('home');document.querySelector('[data-kw-echo]')?.click()}},true);
window.addEventListener('keydown',e=>{if(!active()||!isEston(state.chapter)||!run||paused||e.repeat||e.ctrlKey||e.altKey||e.metaKey||/INPUT|TEXTAREA|SELECT/.test(e.target?.tagName||''))return;const i=['KeyQ','KeyE','KeyR'].indexOf(e.code);if(i<0)return;e.preventDefault();e.stopImmediatePropagation();cast(i)},true);
})();
