#ifndef LANDFILE
#define LANDFILE

/*
What the town's built on, and what's in the water. Most towns have a river down through the middle, so there are bridges, and
bridges fall down. Now and then there's a hill, a mountain, a lake or a swamp in the way too. The wells taste like whatever is
under them. Lead doesn't taste like anything, so people drink it for years, and kids have it the worst. Hard water leaves a
crust inside a lead pipe and soft water eats it.
*/

#define LANDFLAT 0
#define LANDRIVER 1
#define LANDHIGH 2
#define HIGHHILL 1
#define HIGHMOUNTAIN 2
#define HIGHLAKE 3
#define HIGHSWAMP 4
#define HIGHNAMES 6
#define RIVERNAMES 16
#define SPANLOGS 1
#define SPANCOVERED 2
#define SPANSTONE 3
#define SPANIRON 4
#define SPANCONCRETE 5
#define SPANS 6
#define WATERLIME 0
#define WATERIRON 1
#define WATERSALT 2
#define WATERSULFUR 3
#define WATERIODINE 4
#define WATERFLUORIDE 5
#define WATERLEAD 6
#define PIPESNONE 0
#define PIPESLEAD 1
#define PIPESIRON 2
#define PIPESLOGS 3
#define LEADTIRED 30        /* cross and tired all the time */
#define LEADSHAKES 50       /* their hands hang */
#define LEADDEADLY 72
struct water_info { const char* name;unsigned int color;int taste;const char *little,*lots; }; /* taste: 1 when you can tell without a test */
struct span_info { const char* name;int wear,risk; }; /* what a year does to it, and how much more likely it is to fall, in percent */
/* Begin comma spacing override so lots of rows fit on a line */
const char* river_names[RIVERNAMES]={ "Goose Elbow River","the Little Damp","Broken Spoon River","Wrong Way River","the Big Maybe","Pickle River","Lost Boot River","the Slow Molly","Nine Hat River","Turnip River","the Loud Water","Frying Pan River","the Second River","Sock River","Aunt River","the Muddy Bishop" };
const char* high_names[5][HIGHNAMES]={
    { "the hill","the hill","the hill","the hill","the hill","the hill" },
    { "Biscuit Hill","the Lump","Sore Foot Hill","Hat Hill","Goat Hill","Uphill" },
    { "Mount Maybe","Mount Aunt Ruth","the Big Tooth","Mount Disappointment","Turnaround Mountain","Mount No" },
    { "Lake Perhaps","Soup Lake","Lake Goose","Lost Ladder Lake","Cold Lake","Lake Agnes" },
    { "the Squelch","Boot Swamp","the Long Wet","Frog Church","Mosquito Hall","the Bad Pasture" }
};
const struct span_info span_table[SPANS]={ { "No bridge",0,0 }, { "Log bridge",4,170 }, { "Covered bridge",2,90 }, { "Stone bridge",1,25 }, { "Iron bridge",2,75 }, { "Concrete bridge",1,30 } };
const char* pipe_names[4]={ "Everybody has a well","Lead pipes","Iron pipes","Hollow log pipes" };
const struct water_info water_table[WATERS]={
    { "Lime",COLRGB(220,216,196),1,"Soft water. Soap works, and so do lead pipes, and that's bad.","The kettle's full of rock. Good for corn, and it coats a lead pipe." },
    { "Iron",COLRGB(206,110,60),1,"White shirts stay white.","Orange shirts. Nobody's tired." },
    { "Salt",COLRGB(240,240,250),1,"Tastes like water.","The cows love it and the garden doesn't." },
    { "Sulfur",COLRGB(220,210,80),1,"Smells like water.","Smells like an egg with a grudge. Bugs won't come near you." },
    { "Iodine",COLRGB(170,100,210),0,"Necks swell up. People tie a scarf over it.","Everybody has a regular neck." },
    { "Fluoride",COLRGB(110,190,220),0,"The tooth man comes twice a year.","Nobody loses a tooth. They're all brown." },
    { "Lead",COLRGB(130,140,170),0,"Nothing to worry about.","Tired, cross, a bellyache and a blue line on the gums." }
};
/* End comma spacing override */

const char* river_name() { return river_names[world.land.river_name%RIVERNAMES]; }
const char* high_name() { return high_names[world.land.high][world.land.high_name%HIGHNAMES]; }
/* what's on a spot on the town's map */
int plot_land(int n) {
    int x=n%PLOTSWIDE,y=n/PLOTSWIDE;
    const struct land *l=&world.land;
    if (l->river&&x==l->river-1) { return LANDRIVER; }
    return l->high&&x>=l->high_x&&x<l->high_x+l->high_w&&y>=l->high_y&&y<l->high_y+2?LANDHIGH:LANDFLAT;
}
/* -1 when the river's right on its left, 1 on its right, or 0 */
int river_side(int n) {
    int x=n%PLOTSWIDE;
    if (n<0||!world.land.river) { return 0; }
    return x==world.land.river?-1:x==world.land.river-2?1:0;
}

int bridges_up() { int n,count=0;for (n=0;n<BRIDGES;n++) { count+=world.land.bridge[n].kind&&!world.land.bridge[n].down; } return count; }
int bridge_down() { int n;for (n=0;n<BRIDGES;n++) { if (world.land.bridge[n].kind&&world.land.bridge[n].down) { return n; } } return -1; }
/* percent more to ship things. A river helps until the bridge is in it */
int land_freight() {
    const struct land *l=&world.land;
    int more=l->high==HIGHMOUNTAIN?5:l->high==HIGHHILL?2:0;
    if (l->river) { more+=bridges_up()?-3:bridge_down()>=0?7:0; }
    return more;
}

/* before anybody's here. The river has to be where the county's map says it is */
void land_start() {
    struct land *l=&world.land;
    struct near *t=&world.near[NEARHOME];
    int n,k,roll=rand_range(1,100),here;
    const int columns[6]={ 3,4,5,8,9,10 };
    mem_set(l,0,sizeof(*l));
    l->river_name=rand_range(0,RIVERNAMES-1);l->high_name=rand_range(0,HIGHNAMES-1);
    if (rand_range(1,100)<=70) { l->river=columns[rand_range(0,5)]; }
    l->high=roll<=12?HIGHHILL:roll<=15?HIGHMOUNTAIN:roll<=20?HIGHLAKE:roll<=25?HIGHSWAMP:0;
    if (l->high) {
        l->high_w=l->high==HIGHMOUNTAIN?3:2;l->high_y=rand_range(0,1)*3;l->high_x=rand_range(0,1)?PLOTSWIDE-l->high_w:0;
        if (l->river&&l->river-1>=l->high_x&&l->river-1<l->high_x+l->high_w) { l->high_x=l->high_x?0:PLOTSWIDE-l->high_w; }
    }
    /* the two bends next to town */
    k=keep_between(t->y*(NEARBENDS-1)/100,0,NEARBENDS-2);
    here=world.bends[k]+(world.bends[k+1]-world.bends[k])*(t->y*(NEARBENDS-1)-k*100)/100;
    if (l->river) { for (n=0;n<NEARBENDS;n++) { world.bends[n]=keep_between(world.bends[n]+(n==k||n==k+1?t->x-world.bends[n]+(n==k?-3:3):(t->x-here)/2),4,96); } }
    else if (abs_val(here-t->x)<20) { for (n=0;n<NEARBENDS;n++) { world.bends[n]=n==k||n==k+1?(here<t->x?t->x-22:t->x+22):world.bends[n]; } }
    /* the ground */
    l->water[WATERLIME]=rand_range(15,95);l->water[WATERIRON]=rand_range(0,90);l->water[WATERSALT]=rand_range(0,60)*rand_range(2,10)/10;
    l->water[WATERSULFUR]=rand_range(0,75)*rand_range(2,10)/10;l->water[WATERFLUORIDE]=rand_range(0,80);
    /* there's hardly any iodine by the big lakes */
    l->water[WATERIODINE]=home_area()==AREANORTHWEST?rand_range(0,45):rand_range(20,80);
    l->water[WATERLEAD]=rand_range(1,100)<=30?rand_range(45,95):rand_range(0,14);
    for (n=0;n<WATERS;n++) { l->spot[n]=rand_range(0,PLOTS-1); }
    l->well_at=rand_range(3,DIGCOLS-4);l->well_deep=6;
}

/* ─── the wells ─────────────────────────────────────────────────── */

/* how much of it comes out of the well at one spot in town, 0 to 100 */
int town_water(int n,int kind) {
    const struct land *l=&world.land;
    int far,sum,base=l->water[kind],x=n%PLOTSWIDE,y=n/PLOTSWIDE,sx=l->spot[kind]%PLOTSWIDE,sy=l->spot[kind]/PLOTSWIDE,rain=weather.rain[home_area()];
    far=abs_val(x-sx)+abs_val(y-sy)*2;
    if (y>sy) { far-=(y-sy); } /* water goes down the map, and takes things along */
    sum=base-far*(kind==WATERLEAD?9:kind==WATERSALT||kind==WATERSULFUR?5:2);
    if (kind==WATERLEAD&&l->shut) { sum/=4; }
    if (l->pipes) { sum=bigger(sum,0)/3+(kind==WATERLEAD?(l->pipes==PIPESLEAD?bigger(70-l->water[WATERLIME]*7/10,6):0):base/3); }
    if (rain<85) { sum=sum*5/4; } /* there's less water, and just as much of everything else */
    return keep_between(sum,0,100);
}
/* yours comes out of the ground under the barn, so it's the same ground you dig in */
int well_water(int at,int deep,int kind) {
    const struct land *l=&world.land;
    int r,c,k,near,sum=0;
    if (kind==WATERIRON||kind==WATERIODINE||kind==WATERFLUORIDE) { return keep_between(l->water[kind]*(deep>8?11:9)/10+(at*7+kind*5)%13-6,0,100); }
    for (r=0;r<DIGROWS;r++) {
        for (c=0;c<DIGCOLS;c++) {
            near=7-abs_val(r-deep)-abs_val(c-at);k=dig_kind(r,c);
            if (near<=0) { continue; }
            if (kind==WATERLIME) { sum+=k==DIGLIME?near:0; }
            if (kind==WATERSALT) { sum+=k==DIGSALT?near*5:0; }
            if (kind==WATERSULFUR) { sum+=k==DIGGAS?near*5:k==DIGCOAL?near:0; }
            if (kind==WATERLEAD) { sum+=k==DIGLEAD?near*(dig_open(r,c)?5:2):0; } /* it's worse when somebody's been digging in it */
        }
    }
    return keep_between(sum,0,100);
}
int home_water(int kind) {
    int sum=well_water(world.land.well_at,world.land.well_deep,kind);
    if (weather.rain[home_area()]<85) { sum=sum*5/4; }
    return smaller(world.land.barrel?sum*3/10:sum,100);
}
/* what it does to your harvest and to everybody's mood */
int water_harvest() { return (home_water(WATERLIME)>=65?1:0)+(home_water(WATERIRON)>=60?1:0)-(home_water(WATERSALT)>=45?2:0)-(home_water(WATERIODINE)<12?1:0); }
int water_mood() { return (world.land.high==HIGHLAKE?2:0)+(home_water(WATERFLUORIDE)>=45?1:0)-(home_water(WATERSULFUR)>=45?3:0)-(home_water(WATERIODINE)<12?2:0); }

/* a year of drinking it. Kids soak it up, and it takes about nine years for half of it to go away */
void lead_year(struct person* p,int level,int year) {
    int age=year-p->born;
    p->lead=keep_between((p->lead*92+level*(age<14?15:8)+rand_range(0,99))/100,0,100);
    /* what it does to a kid's head doesn't go away */
    if (age<14&&p->lead>=LEADTIRED&&p->dull<5&&rand_range(1,100)<=35) { p->dull++; }
}
int lead_sick() { int n,count=0;for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&town.who[n].person.lead>=LEADTIRED; } return count; }

void wells_year(int year) {
    struct land *l=&world.land;
    int n,at,doctor=NOBODY,bad=0;
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *r=&town.who[n];
        if (!r->used) { continue; }
        at=home_plot(n);lead_year(&r->person,at<0?l->water[WATERLEAD]/(l->shut?12:4):town_water(at,WATERLEAD),year);
        if (r->job==WORKDOCTOR) { doctor=n; }
        if (r->person.lead<LEADTIRED) { continue; }
        bad++;world.soul[n].stress=smaller(world.soul[n].stress+r->person.lead/12,100);
        if (rand_range(0,2)==0) { world.soul[n].nature[NATURETEMPER]=smaller(world.soul[n].nature[NATURETEMPER]+1,100); }
        if (r->person.lead>=LEADDEADLY&&rand_range(1,100)<=3) {
            deed_add(DEEDLEADDIED,rec_of(n),0,-1);resident_dies(n,year,l->told?" died of the lead in the water.":" died of something in the water.");
        }
    }
    /* somebody puts it together in the end */
    if (!l->told&&bad>=3&&rand_range(1,100)<=(doctor==NOBODY||year<1835?1:3+world.soul[doctor].skill[SKILLDOCTOR]/3)+(year>=1890?6:0)) {
        if (doctor==NOBODY) { doctor=pick_resident(year,0,NOBODY); }
        if (doctor!=NOBODY) { lead_found(doctor); }
    }
    if (l->told&&l->pipes==PIPESLEAD&&rand_range(1,100)<=15) { l->pipes=PIPESIRON;l->pipe_year=year;deed_add(DEEDPIPES,rec_of(pick_resident(year,0,NOBODY)),0,PIPESIRON); }
    /* a town big enough for a water tower votes on pipes, and lead ones bend so nicely */
    if (!l->pipes&&year>=1880&&rand_range(1,100)<=4) { pipes_laid(!l->told&&rand_range(1,100)<=60?PIPESLEAD:PIPESIRON,year); }
}
void lead_found(int who) { world.land.told=world.now;world.land.shut=world.now;deed_add(DEEDLEADFOUND,rec_of(who),0,-1); }
void pipes_laid(int kind,int year) { world.land.pipes=kind;world.land.pipe_year=year;deed_add(DEEDPIPES,rec_of(pick_resident(year,0,NOBODY)),0,kind); }

/* ─── bridges ───────────────────────────────────────────────────── */

const char* bridge_name(char* t,int n) {
    const char* where[BRIDGES]={ "Top Street","Second Street","Main Street","Fourth Street","Bottom Street" };
    const struct bridge *b=&world.land.bridge[n];
    t[0]='\0';text_add(t,where[n]);text_add(t,b->kind?" bridge":" ford");return t;
}
int new_span(int year) {
    if (rand_range(1,100)<=(town_culture(year)==GERMAN?22:9)) { return SPANSTONE; }
    return year<1812?SPANLOGS:year<1866?SPANCOVERED:year<1904?SPANIRON:SPANCONCRETE;
}
void build_bridge(int n,int year,int who) {
    struct bridge *b=&world.land.bridge[n];
    b->kind=new_span(year);b->built=year;b->shape=rand_range(85,100);b->down=0;b->rec=rec_of(who);
    deed_add(DEEDBRIDGEUP,b->rec,0,n);
}
void bridge_falls(int n,int year) {
    struct bridge *b=&world.land.bridge[n];
    int who=rand_range(1,100)<=45?pick_resident(year,0,NOBODY):NOBODY;
    b->down=year;b->shape=0;world.land.falls++;
    if (who==NOBODY) { deed_add(DEEDBRIDGEFELL,rec_of(pick_resident(year,0,NOBODY)),0,n); }
    else if (rand_range(1,100)<=25&&who!=town.mayor) { deed_add(DEEDBRIDGETOOK,rec_of(who),0,n);resident_dies(who,year," went down with the bridge."); }
    else { deed_add(DEEDBRIDGESWAM,rec_of(who),0,n);hurt_person(who,rand_range(2,3),40); }
}
/* out of 1000 */
int bridge_risk(int n,int rain) {
    const struct bridge *b=&world.land.bridge[n];
    return (b->shape<25?34:b->shape<50?12:3)*span_table[b->kind].risk/100*(200-idea_help(7))/200+(rain>125?(world.land.levee?6:16)*span_table[b->kind].risk/100:0);
}
void bridges_year(int year) {
    const int order[BRIDGES]={ 2,1,3,0,4 };
    int n,k,up=0,want=year<world.near[NEARHOME].since+8?0:1+(year>=1815)+(year>=1870),rain=weather.rain[home_area()];
    if (!world.land.river) { return; }
    for (n=0;n<BRIDGES;n++) {
        struct bridge *b=&world.land.bridge[n];
        if (!b->kind) { continue; }
        up++;
        if (b->down) { if (year>b->down&&rand_range(1,100)<=38) { build_bridge(n,year,pick_resident(year,1,NOBODY)); } continue; }
        b->shape=keep_between(b->shape-rand_range(0,span_table[b->kind].wear),0,100);
        if (rand_range(1,1000)<=bridge_risk(n,rain)) { bridge_falls(n,year);continue; }
        if (b->shape<45&&rand_range(1,100)<=22) { b->shape+=40; }
    }
    for (k=0;k<BRIDGES&&up<want;k++) {
        n=order[k];if (world.land.bridge[n].kind) { continue; }
        if (rand_range(1,100)<=14) { build_bridge(n,year,pick_resident(year,1,NOBODY)); }
        return;
    }
}

/* the river comes to visit whoever lives next to it */
void flood_year(int year) {
    int n,k=0,who=NOBODY;
    if (!world.land.river||weather.rain[home_area()]<=118||rand_range(1,100)>(world.land.levee?7:30)) { return; }
    world.land.flood=year;
    for (n=0;n<PLOTS;n++) {
        struct building *p=&world.plot[n];
        if (!p->used||!river_side(n)||plot_kind(n)==PLOTASHES) { continue; }
        p->shape=bigger(p->shape-rand_range(10,p->brick?20:35),5);p->cash=p->cash>0?p->cash/2:p->cash;k++;
        if (spot_of(p->owner)!=NOBODY) { who=spot_of(p->owner);world.soul[who].stress=smaller(world.soul[who].stress+12,100); }
    }
    if (k&&who!=NOBODY) { deed_add(DEEDFLOOD,rec_of(who),0,k); }
}

void town_ground_year(int year) { flood_year(year);bridges_year(year);wells_year(year); }

/* how the mill does this year. A wheel in the river is free, until there's no river to speak of. Sails are up to the wind */
int mill_luck(int n) { int rain=weather.rain[home_area()];return river_side(n)?(rain<80?-5:rain>125?-1:2):rand_range(-1,1); }

int land_fine() {
    int n;
    const struct land *l=&world.land;
    if (!in_range(l->river,PLOTSWIDE+1)||!in_range(l->high,5)||!in_range(l->pipes,4)||!in_range(l->high_x,PLOTSWIDE)||!in_range(l->high_y,4)||!in_range(l->well_at,DIGCOLS)||!in_range(l->well_deep,DIGROWS)||!in_range(l->river_name,RIVERNAMES)||!in_range(l->high_name,HIGHNAMES)) { return 0; }
    for (n=0;n<WATERS;n++) { if (!in_range(l->water[n],101)||!in_range(l->spot[n],PLOTS)) { return 0; } }
    for (n=0;n<BRIDGES;n++) { if (!in_range(l->bridge[n].kind,SPANS)||!in_range(l->bridge[n].shape,141)||!in_range(l->bridge[n].rec,RECORDS)) { return 0; } }
    for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&plot_land(n)!=LANDFLAT) { return 0; } }
    return 1;
}

#endif
