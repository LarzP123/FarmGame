#ifndef OUTLAWS
#define OUTLAWS

/*
Somebody in town robs wagons at night and says good morning to you after. They pick up other people who need money and don't
mind, they get braver, and then the sheriff does or doesn't work it out.
*/

/* Begin comma spacing override so lots of rows fit on a line */
#define GANGNAMES 14
const char* gang_names[GANGNAMES]={ "the Tuesday Gang","the Wet Boot Boys","the Polite Gang","the Hill Cousins","the Potato Sack Gang","the Seven","the Other Seven","the Barn Door Gang","the Whistlers","the Aunt Boys","the Mostly Harmless","the Soup Gang","the Gentlemen of the Ditch","the No Hats" };
/* End comma spacing override */
void add_gang(char* text,int n) { if (in_range(n,GANGNAMES)) { text_add(text,gang_names[n]); } }
int in_gang(int rec) { int n;if (!world.gang.used||!rec) { return 0; } if (world.gang.boss==rec) { return 1; } for (n=0;n<GANGMOST;n++) { if (world.gang.member[n]==rec) { return 1; } } return 0; }
int gang_size() { int n,sum=world.gang.used&&world.gang.boss;for (n=0;n<GANGMOST;n++) { sum+=world.gang.member[n]!=0; } return sum; }
void gang_drop(int rec) {
    struct gang *g=&world.gang;
    int n;
    for (n=0;n<GANGMOST;n++) { if (g->member[n]==rec) { g->member[n]=0;g->known&=~(2<<n); } }
    if (g->boss==rec) { g->boss=0;g->known&=~1;for (n=0;n<GANGMOST&&!g->boss;n++) { if (g->member[n]) { g->boss=g->member[n];g->member[n]=0;if (g->known&2<<n) { g->known|=1; } g->known&=~(2<<n); } } }
}
/* one of them's caught. Whoever's left goes home and hides the hats */
void gang_caught(int rec,int by,int year) {
    int i=spot_of(rec);
    if (i==NOBODY) { gang_drop(rec);return; }
    deed_add(DEEDGANGCAUGHT,rec,by,world.gang.name);world.soul[i].jail=year+rand_range(4,9);world.soul[i].stress=smaller(world.soul[i].stress+20,100);
    town.who[i].money/=3;gang_drop(rec);world.gang.heat/=2;
}
void gang_ends(int year) { world.gang.used=0;world.gang.gone=year;world.gang.boss=0;mem_set(world.gang.member,0,sizeof(world.gang.member));world.gang.known=0; }

int could_rob(int i,int year) { const struct soul *s=&world.soul[i];return town.who[i].used&&!s->jail&&resident_age(i,year)>=17&&resident_age(i,year)<60&&town.who[i].job!=WORKSHERIFF&&town.who[i].job!=WORKPREACHER&&s->nature[NATUREHONEST]<40&&s->nature[NATUREBRAVE]+s->nature[NATUREGREED]+(town.who[i].money<6?25:0)+s->stress/4>=110; }
void outlaws_year(int year) {
    struct gang *g=&world.gang;
    int n,i,k,take,sheriff=sheriff_spot(),what;
    world.yard.robbed=0;
    if (!g->used) {
        if (year-g->gone<5||rand_range(1,100)>14) { return; }
        for (k=0;k<6;k++) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY&&could_rob(i,year)&&world.soul[i].nature[NATUREPROUD]>=35) { mem_set(g,0,sizeof(*g));g->used=1;g->boss=rec_of(i);g->name=rand_range(0,GANGNAMES-1);g->year=year;return; } }
        return;
    }
    if (g->boss&&spot_of(g->boss)==NOBODY) { gang_drop(g->boss); }
    for (n=0;n<GANGMOST;n++) { if (g->member[n]&&spot_of(g->member[n])==NOBODY) { gang_drop(g->member[n]); } }
    if (!g->boss) { gang_ends(year);return; }
    /* whoever's broke enough gets asked behind the barn */
    for (k=0;k<4;k++) {
        i=pick_resident(year,0,NOBODY);if (i==NOBODY||in_gang(rec_of(i))||!could_rob(i,year)) { continue; }
        for (n=0;n<GANGMOST&&g->member[n];n++) { }
        if (n<GANGMOST) { g->member[n]=rec_of(i);break; }
    }
    for (k=0;k<1+gang_size()/3;k++) {
        if (rand_range(1,100)>38+gang_size()*5) { continue; }
        what=rand_range(1,100);g->jobs++;
        if (what<=58) {
            for (n=0,take=0;n<STUFFS;n++) { i=world.yard.came[n]/4;world.yard.have[n]=bigger(world.yard.have[n]-i,0);take+=stuff_dollars(n,i); }
            world.yard.robbed++;take=bigger(smaller(take,14),3);g->heat+=6;if (g->jobs%3==1) { deed_add(DEEDWAGONROBBED,0,0,g->name); }
        } else if (what<=91) {
            i=pick_resident(year,0,NOBODY);if (i==NOBODY||in_gang(rec_of(i))) { continue; }
            take=smaller(town.who[i].money/2,12);town.who[i].money-=take;world.soul[i].stress=smaller(world.soul[i].stress+15,100);soul_memory(i,MEMROBBED,0,-35);g->heat+=8;
            if (rand_range(1,100)<=12) { hurt_person(i,1,55); }
            if (take>=5) { deed_add(DEEDHOUSEROBBED,rec_of(i),0,g->name); }
        } else {
            /* the bank. It hurts everybody a little */
            if (!plot_open(PLOTBANK)) { continue; }
            for (i=0,take=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&town.who[i].money>=20) { town.who[i].money-=2;take+=2; } }
            take=smaller(take,30);g->heat+=22;deed_add(DEEDBANKROBBED,0,0,g->name);
        }
        g->loot+=take;
    }
    /* everybody gets some, and the boss gets the most */
    for (n=0;n<=GANGMOST;n++) { i=spot_of(n==GANGMOST?g->boss:g->member[n]);if (i>=0&&(n==GANGMOST?g->boss:g->member[n])) { k=smaller(g->loot,n==GANGMOST?5:2);town.who[i].money+=k;g->loot-=k; } }
    if (g->you) { k=smaller(g->loot,2);world.purse+=k;g->loot-=k; }
    g->heat=keep_between(g->heat+(sheriff==NOBODY?-4:world.soul[sheriff].skill[SKILLSHOOT]/2+world.soul[sheriff].skill[SKILLTALK]/3)-8,0,100);
    if (sheriff!=NOBODY&&in_gang(rec_of(sheriff))) { g->heat=0; }
    else if (sheriff!=NOBODY&&rand_range(1,100)<=g->heat/2) {
        for (n=rand_range(0,GANGMOST-1),k=0;k<GANGMOST&&!g->member[n];k++) { n=(n+1)%GANGMOST; }
        k=g->member[n]&&rand_range(1,100)<=70?g->member[n]:g->boss;
        if (rand_range(1,100)<=18) { hurt_person(sheriff,1,70);deed_add(DEEDSHOTSHERIFF,0,rec_of(sheriff),g->name);g->heat/=2; } else { gang_caught(k,rec_of(sheriff),year); }
    }
    if (!g->boss||(gang_size()<=1&&year-g->year>=4&&rand_range(1,4)==1)||year-g->year>18) { deed_add(DEEDGANGOVER,0,0,g->name);gang_ends(year); }
}
int gang_fine() { const struct gang *g=&world.gang;int n;for (n=0;n<GANGMOST;n++) { if (!in_range(g->member[n],RECORDS)) { return 0; } } return in_range(g->boss,RECORDS)&&in_range(g->name,GANGNAMES)&&in_range(g->used,2)&&in_range(g->heat,101); }

#endif
