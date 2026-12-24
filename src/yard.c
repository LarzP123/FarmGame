#ifndef YARD
#define YARD

/*
The yard behind the store. Trees turn into boards, hides turn into shoes and grain turns into flour and then into whiskey, and
all of it takes somebody who knows how. Everybody needs some every year. When there isn't enough the price goes up, wagons bring
it from a town that has too much, and if they don't make it people go without. Then it's winter.
*/

#define STUFFLOGS 0
#define STUFFBOARDS 1
#define STUFFFIREWOOD 2
#define STUFFIRON 3
#define STUFFTOOLS 4
#define STUFFHIDES 5
#define STUFFLEATHER 6
#define STUFFSHOES 7
#define STUFFCLOTH 8
#define STUFFGRAIN 9
#define STUFFFLOUR 10
#define STUFFMEAT 11
#define STUFFBARRELS 12
#define STUFFWHISKEY 13
#define STUFFSALT 14
#define STUFFCOAL 15
/* need is tenths of a wagon a year for every ten people. cost is dollars a wagon at the usual price, and seller is the kind of town that has it */
struct stuff_info { const char* name;const char* from;int need,cost,seller,rots;unsigned int color; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct stuff_info stuff_table[STUFFS]={
    { "Logs","Trees, and somebody to argue with them",0,1,4,5,COLRGB(120,80,48) },
    { "Boards","Logs and a carpenter",5,2,4,3,COLRGB(200,160,100) },
    { "Firewood","Logs. Everybody needs it at once",22,1,4,5,COLRGB(230,110,50) },
    { "Iron","A mine or a wagon",0,4,2,0,COLRGB(150,150,166) },
    { "Tools","Iron, firewood and a smith",3,7,1,5,COLRGB(110,130,160) },
    { "Hides","Cows and hunters",0,2,0,12,COLRGB(170,110,70) },
    { "Leather","Hides, and a smell",2,4,0,3,COLRGB(140,70,40) },
    { "Shoes","Leather and somebody who can sew",4,8,1,8,COLRGB(90,60,60) },
    { "Cloth","Sheep, a wheel and all winter",5,5,1,5,COLRGB(120,150,220) },
    { "Grain","Farmers and rain",0,2,0,14,COLRGB(240,200,80) },
    { "Flour","Grain and the mill",18,3,1,18,COLRGB(236,232,216) },
    { "Meat","Cows, pigs and whatever was in the woods",9,3,0,45,COLRGB(210,80,80) },
    { "Barrels","Boards, iron and patience",1,3,3,4,COLRGB(160,110,60) },
    { "Whiskey","Grain and a barrel",4,6,3,0,COLRGB(220,150,40) },
    { "Salt","It comes on a boat",3,5,3,0,COLRGB(240,240,250) },
    { "Coal","A mine or a train",0,2,2,0,COLRGB(80,80,90) }
};
#define YARDJOBS 12
/* each is what one good person gets done in a year. all is what every ten people get done between them without it being their job */
struct yard_job { int makes,out,uses,in,uses_2,in_2,skill,job,each,all; };
const struct yard_job yard_jobs[YARDJOBS]={
    { STUFFLOGS,1,-1,0,-1,0,SKILLWOOD,WORKFARMER,9,14 },
    { STUFFBOARDS,2,STUFFLOGS,1,-1,0,SKILLWOOD,WORKCARPENTER,11,1 },
    { STUFFFIREWOOD,2,STUFFLOGS,1,-1,0,SKILLFARM,WORKHOME,14,6 },
    { STUFFTOOLS,2,STUFFIRON,1,STUFFFIREWOOD,1,SKILLSMITH,WORKSMITH,16,0 },
    { STUFFHIDES,1,-1,0,-1,0,SKILLSHOOT,WORKHUNTER,14,8 },
    { STUFFLEATHER,1,STUFFHIDES,1,-1,0,SKILLFARM,WORKHOME,2,1 },
    { STUFFSHOES,2,STUFFLEATHER,1,-1,0,SKILLSEW,WORKHOME,2,0 },
    { STUFFCLOTH,1,-1,0,-1,0,SKILLSEW,WORKHOME,3,0 },
    { STUFFGRAIN,1,-1,0,-1,0,SKILLFARM,WORKFARMER,13,20 },
    { STUFFFLOUR,1,STUFFGRAIN,1,-1,0,SKILLTALK,WORKMILLER,80,2 },
    { STUFFMEAT,1,-1,0,-1,0,SKILLSHOOT,WORKFARMER,5,5 },
    { STUFFBARRELS,3,STUFFBOARDS,1,-1,0,SKILLWOOD,WORKCARPENTER,2,1 }
};
/* End comma spacing override */

void yard_start() { int n;for (n=0;n<STUFFS;n++) { world.yard.price[n]=100;world.yard.have[n]=stuff_table[n].need*3; } world.yard.have[STUFFGRAIN]=60;world.yard.have[STUFFLOGS]=40;world.yard.have[STUFFIRON]=10; }
int town_needs(int kind) {
    int need=stuff_table[kind].need*town_count()/10;
    if (kind==STUFFFIREWOOD) { need=need*(60+world.yard.winter)/100;need=need*(200-idea_help(IDEASTOVE))/200; }
    if (kind==STUFFWHISKEY&&law_on(LAWSUNDAY)) { need=need*3/4; }
    if (kind==STUFFSALT) { need=need*(200-idea_help(IDEASMOKE))/200; }
    /* these are only for making other things with */
    if (kind==STUFFLOGS) { need=town_count(); }
    if (kind==STUFFGRAIN) { need=town_needs(STUFFFLOUR)+4; }
    if (kind==STUFFIRON||kind==STUFFHIDES) { need=5; }
    need=need*order_needs(kind)/100;
    return bigger(need,1);
}
/* how much work goes into it: everybody with the job, and everybody at home who can */
int crew_for(const struct yard_job* r) {
    int n,sum=0;
    for (n=0;n<TOWNSPOTS;n++) {
        if (!town.who[n].used||world.soul[n].jail||resident_age(n,world.now)<13||town.who[n].job!=r->job) { continue; }
        sum+=r->each*(8+world.soul[n].skill[r->skill])*(100-pain(n)/2)/1400;
    }
    return sum;
}
int stuff_dollars(int kind,int tenths) { return stuff_table[kind].cost*tenths*world.yard.price[kind]/1000; }
int people_make(const struct yard_job* r) {
    struct yard *y=&world.yard;
    int most=crew_for(r)+r->all*town_count()/10,kind=r->makes,rain=weather.rain[home_area()];
    if (kind==STUFFLOGS) { most=most*smaller(world.wild.now[WILDTREES]+80,600)/500; }
    if (kind==STUFFHIDES) { most=most*smaller(world.wild.now[WILDDEER]+world.wild.now[WILDBUFFALO]+120,700)/500+town_count()/9; }
    if (kind==STUFFGRAIN) {
        most=most*(rain<80?55:rain<92?80:rain>130?70:100)/100;
        most=most*(100+idea_help(IDEATURNS)/4+idea_help(IDEAFISH)/8+idea_help(IDEAMOON)/12)/100;
        if (y->have[STUFFTOOLS]<=0) { most=most*3/4; }
    }
    if (kind==STUFFMEAT) { most=most*(world.wild.now[WILDDEER]>200?11:9)/10; }
    if (kind==STUFFFLOUR&&!plot_open(8)) { most=town_count(); } /* with two rocks */
    if (kind==STUFFTOOLS&&!plot_open(1)) { most=0; }
    /* nobody makes more of it than they can sell */
    most=smaller(most,bigger(town_needs(kind)*2-y->have[kind],kind==STUFFGRAIN?town_count():0)/bigger(r->out,1)+1);
    if (r->uses>=0) { most=smaller(most,bigger(y->have[r->uses]/r->in,0));y->have[r->uses]-=most*r->in;y->used[r->uses]+=most*r->in; }
    if (r->uses_2>=0) { y->have[r->uses_2]=bigger(y->have[r->uses_2]-most*r->in_2/3,0); }
    y->have[kind]+=most*r->out;y->made[kind]+=most*r->out;
    return most;
}

/* the wagons go where there's money in it. A road, the river and the railroad all help */
int wagons_out() {
    int n,sum=0;
    for (n=1;n<NEARS;n++) { if (near_here(n)&&world.near[n].feel[NEARHOME]>-60) { sum+=1+(world.near[n].road!=0)+(world.near[n].rail&&world.near[NEARHOME].rail?2:0); } }
    return smaller(sum+(world.land.river?1:0),12);
}
void wagons_year() {
    struct yard *y=&world.yard;
    int n,k,kind,best,much,score,trips=wagons_out();
    y->wagons=trips;
    for (n=0;n<trips;n++) {
        /* bring whatever people are paying the most for */
        for (kind=-1,best=0,k=0;k<STUFFS;k++) { score=(town_needs(k)*3/2-y->have[k])*stuff_table[k].cost*10/bigger(town_needs(k),1);if (score>best&&y->have[k]<town_needs(k)) { best=score;kind=k; } }
        if (kind>=0) {
            for (much=8,k=1;k<NEARS;k++) { if (near_here(k)&&world.near[k].kind==stuff_table[kind].seller) { much=22; } }
            y->have[kind]+=much;y->came[kind]+=much;
        }
        /* and take what's piled up */
        for (kind=-1,best=0,k=0;k<STUFFS;k++) { score=y->have[k]-town_needs(k)*2;if (score>best) { best=score;kind=k; } }
        if (kind>=0) { much=smaller(best,20);y->have[kind]-=much;y->went[kind]+=much; }
    }
}

/* everybody at home eats out of the same pantry. A kid's is their father's */
int pantry_of(int i) { const struct resident *r=&town.who[i];return resident_age(i,world.now)<18?(r->father!=NOBODY?r->father:r->mother!=NOBODY?r->mother:i):r->person.female&&r->spouse!=NOBODY?r->spouse:i; }
int mouths(int i) { int n,count=0;for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&pantry_of(n)==i; } return count; }
/* percent of what people wanted that they got */
int eat_up(int kind) {
    struct yard *y=&world.yard;
    int need=town_needs(kind),got=smaller(need,bigger(y->have[kind],0));
    y->have[kind]-=got;y->used[kind]+=got;
    return got*100/bigger(need,1);
}
int borrow(int who,int dollars,int why);
void hungry_house(int i,int year) {
    struct soul *s=&world.soul[i];
    int n,help=NOBODY;
    world.yard.hungry++;
    /* a friend, somebody kind, the store's book, or somebody's chickens */
    if (town.who[i].pal!=NOBODY&&world.soul[pantry_of(town.who[i].pal)].pantry>=8) { help=town.who[i].pal; }
    for (n=0;n<5&&help==NOBODY;n++) { help=pick_resident(year,0,i);if (help!=NOBODY&&(world.soul[pantry_of(help)].pantry<8||pantry_of(help)==i||world.soul[help].nature[NATUREKIND]+world.feel[help][i]<62)) { help=NOBODY; } }
    if (help!=NOBODY&&s->nature[NATUREPROUD]<85) { world.soul[pantry_of(help)].pantry-=5;s->pantry=5;feel_add(i,help,30);feel_add(help,i,6);soul_memory(i,MEMGIFT,rec_of(help),45);if (rand_range(1,100)<=25) { deed_add(DEEDFEDTHEM,rec_of(help),s->rec,-1); } return; }
    if (borrow(i,4,OWEFOOD)) { s->pantry=5;return; }
    if (s->nature[NATUREHONEST]<45&&rand_range(0,2)) {
        n=pick_resident(year,0,i);
        if (n!=NOBODY&&!close_kin(n,i)&&town.who[i].spouse!=n) { s->pantry=4;new_crime(0,i,n,-1);deed_add(DEEDTHEFT,s->rec,rec_of(n),-1);return; }
    }
    s->stress=smaller(s->stress+18,100);s->need[NEEDFAMILY]=bigger(s->need[NEEDFAMILY]-15,0);s->pantry=0;
    if (rand_range(1,100)<=30) { deed_add(DEEDHUNGRY,s->rec,0,-1); }
    if (rand_range(1,100)<=5) { for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&pantry_of(n)==i&&(resident_age(n,year)<8||resident_age(n,year)>62)) { world.yard.hunger_year=year;resident_dies(n,year," died in the hungry winter.");break; } } }
}
void yard_year(int year) {
    struct yard *y=&world.yard;
    int n,k,got[STUFFS],flour,meat,food,cold,want;
    for (n=0;n<STUFFS;n++) { y->made[n]=y->used[n]=y->came[n]=y->went[n]=0; }
    y->winter=keep_between(45+rand_range(-30,30)+(rand_range(1,100)<=9?rand_range(15,35):0),0,100);y->hungry=y->cold=0;
    for (n=0;n<YARDJOBS;n++) { people_make(&yard_jobs[n]); }
    if (y->have[STUFFBARRELS]>0&&plot_open(10)&&y->have[STUFFWHISKEY]<town_needs(STUFFWHISKEY)*2) { k=smaller(bigger(y->have[STUFFGRAIN]-10,0)/2,14);y->have[STUFFGRAIN]-=k;y->used[STUFFGRAIN]+=k;y->have[STUFFWHISKEY]+=k;y->made[STUFFWHISKEY]+=k;y->have[STUFFBARRELS]-=smaller(k/4+1,y->have[STUFFBARRELS]); }
    wagons_year();
    /* the price goes by how much there is for how many people */
    for (n=0;n<STUFFS;n++) {
        want=stuff_table[n].need?town_needs(n):town_needs(n)/2+1;k=keep_between(100*(want*2)/bigger(y->have[n]+want/2,1),25,400);
        y->price[n]=(y->price[n]+k)/2;if (in_range(year-WILDFIRST,YARDYEARS)) { y->past[n][year-WILDFIRST]=y->price[n]; }
    }
    for (n=0;n<STUFFS;n++) { got[n]=stuff_table[n].need?eat_up(n):100; }
    if (y->have[STUFFCOAL]>0&&got[STUFFFIREWOOD]<100) { k=smaller(y->have[STUFFCOAL],town_needs(STUFFFIREWOOD)/3);y->have[STUFFCOAL]-=k;y->used[STUFFCOAL]+=k;got[STUFFFIREWOOD]=smaller(got[STUFFFIREWOOD]+k*300/town_needs(STUFFFIREWOOD),100); }
    flour=got[STUFFFLOUR];meat=got[STUFFMEAT]*(got[STUFFSALT]<50&&idea_help(IDEASMOKE)<30?70:100)/100;
    for (n=0;n<TOWNSPOTS;n++) {
        struct soul *s=&world.soul[n];
        const struct resident *r=&town.who[n];
        if (!r->used) { continue; }
        /* the ones who can cook stretch it, farmers eat first and money eats before that */
        if (pantry_of(n)==n) {
            food=(flour*8+meat*4)/100+(r->job==WORKFARMER?3:0)+(r->money>=20?2:r->money<5?-2:0)+(knows(n,IDEACANS)?2:0)+(law_on(LAWGRANARY)?2:0)-bigger(mouths(n)-4,0);
            if (r->spouse!=NOBODY) { food+=world.soul[r->spouse].skill[SKILLCOOK]/5; }
            food+=rand_range(-2,2);
            s->pantry=keep_between(s->pantry+food-11-(y->winter>=80?2:0),-6,24);
            if (s->pantry<0) { hungry_house(n,year);if (!town.who[n].used) { continue; } }
        }
        cold=100-got[STUFFFIREWOOD]-(r->money>=20?30:0)+(y->winter-50)/2;
        if (cold>=35) {
            y->cold++;s->stress=smaller(s->stress+cold/8,100);
            if ((resident_age(n,year)<4||resident_age(n,year)>66)&&rand_range(1,1000)<=cold/3) { resident_dies(n,year," didn't get warm again after the winter.");continue; }
        }
        if (got[STUFFSHOES]<40&&rand_range(1,100)<=4) { hurt_person(n,2,40); }
        s->stress=keep_between(s->stress+(got[STUFFCLOTH]<50?2:0)+(got[STUFFWHISKEY]<40&&resident_age(n,year)>=18?3:0),0,100);
        if (got[STUFFWHISKEY]<40) { s->need[NEEDDRINK]=bigger(s->need[NEEDDRINK]-8,0); }
    }
    if (y->hungry>=8) { deed_add(DEEDFAMINE,0,0,y->hungry); }
    if (y->winter>=88) { deed_add(DEEDWINTER,rec_of(pick_resident(year,0,NOBODY)),0,-1); }
    if (got[STUFFWHISKEY]<50&&rand_range(1,100)<=30) { deed_add(DEEDDRYTOWN,rec_of(pick_resident(year,0,NOBODY)),0,-1); }
    /* whatever's left over sits there. Mice live in it */
    for (n=0;n<STUFFS;n++) { k=stuff_table[n].rots;if (n==STUFFMEAT&&idea_help(IDEASMOKE)>50) { k/=2; } if (n==STUFFGRAIN||n==STUFFFLOUR) { k+=world.wild.now[WILDMICE]/60;if (law_on(LAWGRANARY)) { k/=2; } } y->have[n]=keep_between(y->have[n]*(100-k)/100,0,999); }
}
int yard_fine() {
    int n;
    const struct yard *y=&world.yard;
    for (n=0;n<STUFFS;n++) { if (!in_range(y->have[n],1000)||!in_range(y->price[n],401)||!in_range(y->yours[n],1000)) { return 0; } }
    return in_range(y->winter,101)&&in_range(y->wagons,20);
}

#endif
