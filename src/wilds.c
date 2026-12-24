#ifndef WILDSFILE
#define WILDSFILE

/*
The woods, the prairie and the river. Everything out there eats something else that's out there, so when there are a lot
of rabbits there are a lot of foxes a few years later, and then there aren't a lot of rabbits. People plow the grass, cut
the trees and shoot the rest. It runs from 1750 whether anybody's looking or not. What's left of it eats your corn, goes
in your net, pays the hunters and decides what kind of animal gets a name.
*/

struct wild_info {
    const char* name;
    int eats[3];      /* spots in this table, or -1 */
    int holds;        /* how many there can be next to their food, in percent */
    int grows;        /* percent a year when there's plenty */
    int least;        /* there are always this many hiding somewhere. 0: they can all go */
    unsigned int color;
    const char* about;
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct wild_info wild_table[WILDS]={
    { "Grass", { -1,-1,-1 },100,0,1,COLRGB(120,200,90),"Rain makes it and plows end it. Half of everything out there eats it." },
    { "Trees", { -1,-1,-1 },100,0,1,COLRGB(60,140,80),"They take 50 years to come back and a day to cut." },
    { "Rabbits", { WILDGRASS,-1,-1 },120,95,30,COLRGB(210,190,160),"They eat the garden first, and everything eats them." },
    { "Deer", { WILDGRASS,WILDTREES,-1 },95,38,25,COLRGB(200,130,70),"Good to eat, and they feel the same about your beans." },
    { "Buffalo", { WILDGRASS,-1,-1 },80,16,0,COLRGB(120,80,50),"It takes them a day to walk by. There won't always be a day of them." },
    { "Beaver", { WILDTREES,-1,-1 },85,24,0,COLRGB(150,100,70),"Everybody back east wants one on his head." },
    { "Pigeons", { WILDTREES,-1,-1 },115,34,0,COLRGB(150,170,220),"They only do well when there are too many of them." },
    { "Mice", { WILDGRASS,-1,-1 },95,120,40,COLRGB(170,170,170),"They live in the corn, under the corn and in the bread." },
    { "Fish", { -1,-1,-1 },85,45,40,COLRGB(100,170,240),"When there are more of them, a day at the river pays more." },
    { "Wolves", { WILDDEER,WILDBUFFALO,WILDRABBITS },85,24,0,COLRGB(190,190,210),"No wolves, more deer. More deer, less corn." },
    { "Foxes", { WILDRABBITS,WILDMICE,-1 },90,45,25,COLRGB(240,130,50),"They keep the rabbits down and the chickens nervous." },
    { "Bears", { WILDFISH,WILDDEER,WILDTREES },60,14,0,COLRGB(110,90,150),"A hungry one comes to the barn. Ask anybody." },
    { "Hawks & owls", { WILDMICE,WILDRABBITS,-1 },85,32,25,COLRGB(230,210,120),"One owl is worth two cats and never asks for milk." },
    { "Bees", { WILDGRASS,WILDTREES,-1 },95,42,40,COLRGB(250,200,40),"More bees, more squash. Nobody thanks them." },
    { "Grasshoppers", { WILDGRASS,-1,-1 },70,110,30,COLRGB(140,230,60),"In a dry year they eat the crops, and then the fence." },
    { "Crows", { WILDMICE,WILDHOPPERS,WILDGRASS },90,40,40,COLRGB(120,110,200),"They know which day you plant." }
};
/* End comma spacing override */

/* what one of them is worth in the pantry, in portions, and how many you get in a good year */
int wild_meat(int kind) { return kind==WILDBUFFALO?9:kind==WILDDEER?4:kind==WILDBEARS?5:kind==WILDBEAVER||kind==WILDRABBITS||kind==WILDFISH||kind==WILDPIGEONS; }
int wild_most(int kind) { return kind==WILDBUFFALO||kind==WILDBEARS?2:kind==WILDDEER?4:kind==WILDWOLVES||kind==WILDFOXES||kind==WILDBEAVER?6:14; }

/* 0 when nobody lived out here, 100 when it's all farms */
int settled(int year) { return keep_between((year-1782)*7/8,0,100); }
int wild_eats(int who,int what) { int n;for (n=0;n<3;n++) { if (wild_table[who].eats[n]==what) { return 1; } } return 0; }

/* what people take every year, in percent, without you */
int people_take(int kind,int year) {
    int far=settled(year);
    switch (kind) {
        case WILDDEER: { return far/12; }
        case WILDBUFFALO: { return far/3; }
        case WILDBEAVER: { return year<1845?8+far/6:3; }
        case WILDPIGEONS: { return year<1840?2:smaller(8+(year-1840)/2,30); }
        case WILDFISH: { return far/10; }
        case WILDWOLVES: { return far/5; }
        case WILDBEARS: { return far/9; }
        case WILDCROWS: { return law_on(LAWCROWS)?14:3; }
        case WILDFOXES: case WILDHAWKS: { return far/20; }
    }
    return 0;
}

/* percent of your harvest, up or down. It's about nothing in a normal year */
int wild_harvest() {
    const int *now=world.wild.now;
    return keep_between((now[WILDBEES]*2-now[WILDCROWS]*2-now[WILDMICE]-now[WILDDEER]-now[WILDRABBITS]-now[WILDHOPPERS]*3+1900)/450,-6,3);
}
int wild_chores() { int n,count=0;for (n=0;n<WILDS;n++) { count+=world.wild.rule[n]!=RULELEAVE; } return count; }

void wild_start() {
    int n;
    for (n=0;n<WILDS;n++) { world.wild.now[n]=wild_table[n].holds*rand_range(50,75)/10; }
    world.wild.now[WILDGRASS]=850;world.wild.now[WILDTREES]=900;world.wild.now[WILDHOPPERS]=250;
}

void wild_year(int year) {
    struct wild *w=&world.wild;
    int was[WILDS],n,k,food,count,change,eaten,rain=weather.rain[home_area()],far=settled(year),who=rec_of(pick_resident(year,0,NOBODY));
    for (n=0;n<WILDS;n++) { was[n]=w->now[n]; }
    for (n=0;n<WILDS;n++) {
        int take=people_take(n,year);
        if (w->gone[n]) { w->now[n]=0;continue; }
        if (n==WILDGRASS) { w->now[n]=keep_between((was[n]+900-far*5+(rain-100)*4)/2,80,1000);continue; }
        if (n==WILDTREES) { w->now[n]=keep_between(was[n]+(950-far*7-was[n])/10,60,1000);continue; }
        if (n==WILDFISH) { food=smaller(700+(rain-100)*3,1000); }
        else {
            for (k=0,food=0,count=0;k<3;k++) { if (wild_table[n].eats[k]>=0) { food+=was[wild_table[n].eats[k]];count++; } }
            food/=bigger(count,1);
        }
        food=food*wild_table[n].holds/100;
        if (n==WILDHOPPERS) { food=food*keep_between(230-rain*3/2,30,190)/100; }
        if (n==WILDPIGEONS&&was[n]<170) { food=0; } /* a few of them don't know what to do */
        for (k=0,eaten=0;k<WILDS;k++) { if (k>=WILDWOLVES&&k!=WILDBEES&&k!=WILDCROWS&&k!=WILDHOPPERS&&wild_eats(k,n)) { eaten+=was[k]/(k==WILDBEARS?160:60); } }
        w->bag[n]=0;
        if (w->rule[n]==RULEHUNT) {
            take+=14;w->bag[n]=wild_most(n)*was[n]*rand_range(70,130)/60000;
            life.meat=smaller(life.meat+w->bag[n]*wild_meat(n),100);
        }
        if (w->rule[n]==RULEKEEP) { take=take/2;food+=80; }
        change=was[n]*wild_table[n].grows/100*keep_between(food-was[n],-900,900)/1000-was[n]*(eaten+take)/100+was[n]*rand_range(-7,7)/100;
        w->now[n]=keep_between(was[n]+change,wild_table[n].least,1000);
        if (!wild_table[n].least&&w->now[n]<=14) { w->now[n]=0;w->gone[n]=year;w->rule[n]=RULELEAVE;deed_add(DEEDLASTONE,who,0,n); }
    }
    if (rain<78&&w->now[WILDGRASS]>380&&rand_range(1,100)<=22) { w->now[WILDTREES]=w->now[WILDTREES]*3/4;w->now[WILDRABBITS]=w->now[WILDRABBITS]*2/3+20;deed_add(DEEDPRAIRIE,who,0,-1); }
    if (w->now[WILDHOPPERS]>=560&&was[WILDHOPPERS]<560) { deed_add(DEEDHOPPERS,who,0,-1); }
    if (w->now[WILDPIGEONS]>=640&&rand_range(1,14)==1) { deed_add(DEEDPIGEONS,who,0,-1); }
    if (year>=WILDFIRST&&year<WILDFIRST+WILDYEARS) { for (n=0;n<WILDS;n++) { w->past[n][year-WILDFIRST]=w->now[n]; } }
    /* what the hunters bring home */
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].job==WORKHUNTER) { town.who[n].money=bigger(town.who[n].money+(w->now[WILDDEER]+w->now[WILDBEAVER]+w->now[WILDPIGEONS]-600)/300,0); } }
}
/* how often one with a name comes from out there */
int beast_ready(int kind) {
    const int *now=world.wild.now;
    int many=kind==0?now[WILDBEARS]*2:kind==1?now[WILDWOLVES]*2:kind==2?now[WILDFISH]:kind==6?now[WILDDEER]:kind==8?now[WILDMICE]:600;
    return rand_range(1,900)<=many+60;
}
/* and how hungry they are, in percent more raids */
int beast_hunger(int kind) {
    const int *now=world.wild.now;
    return kind==0||kind==1||kind==6?keep_between((420-(now[WILDDEER]+now[WILDRABBITS])/2)/10,-14,25):0;
}

int wild_fine() {
    int n,k;
    for (n=0;n<WILDS;n++) {
        if (!in_range(world.wild.now[n],1001)||!in_range(world.wild.rule[n],3)) { return 0; }
        for (k=0;k<WILDYEARS;k++) { if (!in_range(world.wild.past[n][k],1001)) { return 0; } }
    }
    return 1;
}

#endif
