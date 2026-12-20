static int branch25;
static float opening25,learn25;
static const W *const branches25[6][4]={
 {L"Снайпер",L"На 12% меньше разброс за ранг",L"Штурмовик",L"На 10% меньше отдача за ранг"},
 {L"Оружейник",L"Перезарядка короче на 7% за ранг",L"Сапёр",L"Урон осколков растёт на 16% за ранг"},
 {L"Боксёр",L"Удар ключом быстрее на 9% за ранг",L"Санитар",L"Аптечка лечит ещё 12 здоровья за ранг"},
 {L"Бегун",L"Бег расходует на 12% меньше сил за ранг",L"Акробат",L"Подкат дешевле на 4 единицы за ранг"},
 {L"Кладовщик",L"Ещё 2 патрона в тайнике за ранг",L"Разборщик",L"Ещё 1 деталь в тайнике за ранг"},
 {L"Радист",L"Союзники прикрывают ещё одну волну за ранг",L"Разведчик",L"Ещё 4 патрона по рации за ранг"}
};
static int level25(int i,int side){return G25.fork[i]==side?G25.rank[i]:0;}
static int talentCost25(int i){return 9+6*G25.rank[i];}
static int talentStock25(int i){return arena20?0:1+G25.rank[i];}
static int allowed25(int i){return *rank24(i)>=2&&G25.rank[i]<3&&(!G25.fork[i]||G25.fork[i]==branch25);}
static int train25(int i){return allowed25(i)&&BTL.parts>=talentCost25(i)&&s.essence>=talentStock25(i);}
static void training25(int i){
 if(!train25(i)){sound(17);return;}
 BTL.parts-=talentCost25(i);s.essence-=talentStock25(i);
 G25.fork[i]=branch25;G25.rank[i]++;learn25=1;sound(4);
}
