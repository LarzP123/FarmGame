#ifndef SCHEMESFILE
#define SCHEMESFILE

/*
Somebody who's greedy enough, or mad enough, and not honest enough gets a plan. They need a helper, they need a target, and it
takes them a few years. Every year a little more of it gets out. When all of it's out they go to jail, and if it works first
then it really worked: the money's gone, the shop's closed, or somebody else has the thing with the name.
*/

#define SCHEMEMAYOR 0
#define SCHEMETHING 1
#define SCHEMESHOP 2
#define SCHEMEBLAME 3
#define SCHEMELAND 4
#define SCHEMEWILL 5
#define SCHEMEKINDS 6
struct scheme_info { const char* plan;const char* done;const char* caught;int steps; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct scheme_info scheme_table[SCHEMEKINDS]={
    { "@ is paying Mayor # for favors.","Mayor # does what @ says now. It cost less than a horse.","Everybody found out @ was paying Mayor #. The money was in a boot.",3 },
    { "@ wants something that belongs to #, and drew a map of the house.","@ has something that used to be in #'s house.","@ got caught halfway out of #'s window.",2 },
    { "@ is telling everybody that #'s shop has mice.","@ said it so often that #'s shop closed.","The mice in #'s shop were from @. They had little ribbons on.",3 },
    { "@ hid some silver in #'s barn, and is waiting.","# is in jail for something @ did.","The silver in #'s barn had @'s name on it.",2 },
    { "@ is selling land to #. The land is a lake.","@ sold # nine acres of lake.","# read the map, and @ is in jail.",2 },
    { "@ is very nice to # lately, and keeps asking about the will.","@ is in #'s will now. # doesn't remember writing it.","# isn't that sick, and knows what @ is doing.",3 } };
/* End comma spacing override */

int schemer(int i) { const int *n=world.soul[i].nature;return n[NATUREGREED]+(100-n[NATUREHONEST])+n[NATUREPROUD]/2+world.soul[i].stress/3; }
/* everything that makes sense for them to want, or 0 */
int scheme_target(int kind,int boss) {
    int n,i,list[TOWNSPOTS],count=0;
    if (kind==SCHEMEMAYOR) { return town.mayor>=0&&town.mayor!=boss?rec_of(town.mayor):0; }
    if (kind==SCHEMEBLAME) { return town.who[boss].foe!=NOBODY?rec_of(town.who[boss].foe):0; }
    if (kind==SCHEMETHING) {
        for (n=0;n<RELICS;n++) { i=world.thing[n].used?spot_of(world.thing[n].owner):NOBODY;if (i!=NOBODY&&i!=boss&&i!=town.who[boss].spouse&&count<TOWNSPOTS) { list[count++]=i; } }
    } else {
        for (i=0;i<TOWNSPOTS;i++) {
            if (!town.who[i].used||i==boss||i==town.who[boss].spouse||i==town.who[boss].pal||resident_age(i,world.now)<20) { continue; }
            if (kind==SCHEMESHOP) { for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&plot_table[plot_kind(n)].shop&&!world.plot[n].closed&&world.plot[n].owner==world.soul[i].rec) { list[count++]=i;break; } } }
            else if (kind==SCHEMEWILL?resident_age(i,world.now)>=60&&town.who[i].money>=8:town.who[i].money>=15) { list[count++]=i; }
        }
    }
    return count?world.soul[list[rand_range(0,count-1)]].rec:0;
}
void scheme_works(int n) {
    struct scheme *s=&world.scheme[n];
    int boss=spot_of(s->boss),target=spot_of(s->target),k,pay;
    if (boss==NOBODY||target==NOBODY) { return; }
    pay=town.who[target].money/2;
    switch (s->kind) {
        case SCHEMEMAYOR: { town.who[boss].money+=12;town.who[target].money+=4;for (k=0;k<4;k++) { feel_add(pick_resident(world.now,0,target),target,-6); } break; }
        case SCHEMETHING: { for (k=0;k<RELICS;k++) { if (world.thing[k].used&&world.thing[k].owner==s->target) { world.thing[k].owner=s->boss;break; } } break; }
        case SCHEMESHOP: { for (k=0;k<PLOTS;k++) { if (world.plot[k].used&&plot_table[plot_kind(k)].shop&&world.plot[k].owner==s->target) { shop_fails(k,world.now);break; } } break; }
        case SCHEMEBLAME: { if (!world.soul[target].jail&&target!=town.mayor) { world.soul[target].jail=world.now+2; } break; }
        default: { town.who[target].money-=pay;town.who[boss].money+=pay; }
    }
    world.soul[target].stress=smaller(world.soul[target].stress+20,100);
    deed_add(DEEDSCHEME+s->kind,s->boss,s->target,-1);
    if (s->helper) { feel_add(boss,spot_of(s->helper),10); }
}
/* everybody knows */
void scheme_caught(int n) {
    struct scheme *s=&world.scheme[n];
    int boss=spot_of(s->boss),helper=spot_of(s->helper),target=spot_of(s->target),k;
    deed_add(DEEDCAUGHT+s->kind,s->boss,s->target,-1);
    if (boss!=NOBODY) {
        if (boss!=town.mayor) { world.soul[boss].jail=world.now+rand_range(2,4); }
        for (k=0;k<8;k++) { int i=pick_resident(world.now,0,boss);if (i!=NOBODY) { feel_add(i,boss,-20); } }
        if (target!=NOBODY) { feel_add(target,boss,-60);if (town.who[target].foe==NOBODY&&town.who[boss].foe==NOBODY&&town.who[target].spouse!=boss&&town.who[target].pal!=boss) { town.who[target].foe=boss;town.who[boss].foe=target; } }
        if (helper!=NOBODY) { feel_add(boss,helper,-30);for (k=0;k<4;k++) { int i=pick_resident(world.now,0,helper);if (i!=NOBODY) { feel_add(i,helper,-12); } } }
    }
    mem_set(s,0,sizeof(*s));
}
void schemes_year(int year) {
    int n,i,k,at=-1,boss,helper,most,target;
    for (n=0;n<SCHEMES;n++) {
        struct scheme *s=&world.scheme[n];
        if (!s->used) { at=n;continue; }
        boss=spot_of(s->boss);helper=spot_of(s->helper);
        if (boss==NOBODY||spot_of(s->target)==NOBODY||world.soul[boss].jail) { mem_set(s,0,sizeof(*s));at=n;continue; }
        if (helper==NOBODY) { s->helper=0; }
        k=best_at(SKILLTALK);i=0;for (most=0;most<TOWNSPOTS;most++) { if (town.who[most].used&&town.who[most].job==WORKSHERIFF) { i=world.soul[most].nature[NATUREHONEST]/8; } }
        s->known=smaller(s->known+rand_range(2,14)+i+(helper!=NOBODY?(100-world.soul[helper].nature[NATUREHONEST])/12+(world.feel[helper][boss]<0?25:0):0)-(k==boss?8:0),100);
        if (s->known>=100) { scheme_caught(n);at=n;continue; }
        if (rand_range(1,100)<=60+(helper!=NOBODY?20:0)) { s->step++; }
        if (s->step>=scheme_table[s->kind].steps) { scheme_works(n);mem_set(s,0,sizeof(*s));at=n; }
    }
    if (at<0||rand_range(1,100)>28) { return; }
    for (boss=NOBODY,most=150,k=0;k<8;k++) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY&&!world.soul[i].jail&&schemer(i)>most) { most=schemer(i);boss=i; } }
    if (boss==NOBODY) { return; }
    for (n=0;n<SCHEMES;n++) { if (world.scheme[n].used&&world.scheme[n].boss==world.soul[boss].rec) { return; } }
    k=rand_range(0,SCHEMEKINDS-1);target=scheme_target(k,boss);if (!target) { return; }
    for (helper=NOBODY,most=10,i=0;i<TOWNSPOTS;i++) {
        if (!town.who[i].used||i==boss||resident_age(i,year)<16||world.soul[i].rec==target||world.soul[i].jail) { continue; }
        if (world.feel[i][boss]-world.soul[i].nature[NATUREHONEST]/3>most) { most=world.feel[i][boss]-world.soul[i].nature[NATUREHONEST]/3;helper=i; }
    }
    world.scheme[at].used=1;world.scheme[at].kind=k;world.scheme[at].boss=world.soul[boss].rec;world.scheme[at].helper=helper==NOBODY?0:world.soul[helper].rec;world.scheme[at].target=target;world.scheme[at].year=year;world.scheme[at].known=rand_range(0,15);
}
int schemes_fine() {
    int n;
    for (n=0;n<SCHEMES;n++) { const struct scheme *s=&world.scheme[n];if (!in_range(s->used,2)||!in_range(s->kind,SCHEMEKINDS)||!in_range(s->boss,RECORDS)||!in_range(s->helper,RECORDS)||!in_range(s->target,RECORDS)||!in_range(s->known,101)) { return 0; } }
    return 1;
}

#endif
