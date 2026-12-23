#ifndef MINETOWN
#define MINETOWN

/* Somebody hits something hard with a shovel, and then the town's got a mine. It needs boards to hold up the roof */

#define ORES 5
#define ORELEAD 3
struct ore_info { const char* name;int stuff,pays; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct ore_info ore_table[ORES]={ { "coal",STUFFCOAL,3 }, { "iron",STUFFIRON,4 }, { "salt",STUFFSALT,4 }, { "lead",-1,5 }, { "silver",-1,9 } };
/* End comma spacing override */
void add_ore(char* text,int x) { if (in_range(x,ORES)) { text_add(text,ore_table[x].name); } }

/* somebody poor enough to go down there */
int pick_miner(int year) { int n,k;for (k=0;k<12;k++) { n=pick_resident(year,1,NOBODY);if (n!=NOBODY&&!world.soul[n].jail&&resident_age(n,year)>=13&&resident_age(n,year)<60&&(town.who[n].job==WORKHOME||town.who[n].job==WORKFARMER)) { return n; } } return NOBODY; }
void mine_opens(int year) {
    int i=NOBODY,k,n;
    for (k=0;k<5;k++) { n=pick_resident(year,0,NOBODY);if (n!=NOBODY&&(i==NOBODY||world.soul[n].nature[NATUREGREED]>world.soul[i].nature[NATUREGREED])) { i=n; } }
    if (i==NOBODY) { return; }
    k=world.mine.sank;mem_set(&world.mine,0,sizeof(world.mine));world.mine.sank=k;
    k=rand_range(1,100);world.mine.used=1;world.mine.ore=k<=38?0:k<=66?1:k<=80?2:k<=95?ORELEAD:4;world.mine.owner=rec_of(i);world.mine.year=year;world.mine.deep=3;world.mine.left=rand_range(300,1100);world.mine.timber=70;world.mine.gas=rand_range(0,world.mine.ore==0?35:12);world.mine.wet=rand_range(0,20);
    deed_add(DEEDMINEOPEN,rec_of(i),0,world.mine.ore);
}
void mine_closes(int year,int how) { deed_add(how,world.mine.owner,0,world.mine.ore);world.mine.closed=year;world.mine.used=0;world.mine.crew=0; }
/* a house goes straight down. It's somebody's */
void mine_swallows(int year) {
    int n,k,i;
    for (n=rand_range(0,PLOTS-1),k=0;k<PLOTS&&(plot_kind(n)!=PLOTHOUSE||!world.plot[n].owner);k++) { n=(n+1)%PLOTS; }
    if (k==PLOTS) { return; }
    i=spot_of(world.plot[n].owner);deed_add(DEEDSINKHOLE,world.plot[n].owner,0,-1);world.mine.sank=year;
    if (i!=NOBODY) { world.soul[i].stress=smaller(world.soul[i].stress+35,100);soul_memory(i,MEMFIRE,0,-60); }
    mem_set(&world.plot[n],0,sizeof(struct building));
}
void mine_year(int year) {
    struct shaft *m=&world.mine;
    const struct ore_info *o=&ore_table[m->ore];
    int i=spot_of(m->owner),n,k,out,pay,hurt=0;
    if (!m->used) {
        if (m->closed&&!m->sank&&m->deep>=12&&rand_range(1,1000)<=15) { mine_swallows(year); }
        if (year>=1790&&year-m->closed>=12&&town_count()>=18&&rand_range(1,1000)<=(year<1840?10:20)) { mine_opens(year); }
        return;
    }
    if (i==NOBODY) {
        for (k=0;k<4&&i==NOBODY;k++) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY&&(town.who[i].money<16||world.soul[i].jail)) { i=NOBODY; } }
        if (i==NOBODY) { mine_closes(year,DEEDMINESHUT);return; }
        town.who[i].money-=8;m->owner=rec_of(i);
    }
    if (m->strike) {
        /* everybody sits on the hill and looks at the hole */
        town.who[i].money=bigger(town.who[i].money-4,0);
        if (world.soul[i].nature[NATUREKIND]>=45||town.who[i].money<6||rand_range(1,3)==1) { m->strike=0;m->timber=smaller(m->timber+35,100);m->hurt=0;deed_add(DEEDSTRIKEWON,m->owner,0,m->ore); } else { m->strike++; }
        return;
    }
    m->crew=smaller(3+town_count()/7,9);k=smaller(world.yard.have[STUFFBOARDS],2);world.yard.have[STUFFBOARDS]-=k;
    m->timber=keep_between(m->timber+k*5+world.soul[i].nature[NATUREKIND]/8-14-m->deep/6,0,100);
    out=smaller(m->crew*3+m->deep/3,m->left);if (m->wet>=60) { out/=2; }
    m->left-=out;m->deep=smaller(m->deep+1+(rand_range(0,2)==0),99);m->wet=keep_between(m->wet+rand_range(-3,5)-(year>=1850?1:0),0,100);m->gas=keep_between(m->gas+rand_range(-2,3),0,100);
    if (o->stuff>=0) { world.yard.have[o->stuff]=smaller(world.yard.have[o->stuff]+out,400);world.yard.made[o->stuff]+=out; }
    pay=out*o->pays/4;town.who[i].money+=pay/3;m->paid=m->yours?bigger(1,pay*m->yours/14):0;world.purse+=m->paid;
    for (k=0;k<m->crew;k++) { n=pick_miner(year);if (n!=NOBODY) { town.who[n].money+=1;world.soul[n].stress=smaller(world.soul[n].stress+3,100); } }
    if (m->ore==ORELEAD) { world.land.water[WATERLEAD]=smaller(world.land.water[WATERLEAD]+1,70); }
    /* and then the roof does what roofs do */
    if (rand_range(1,100)<=2+(60-m->timber)/7) {
        for (k=0;k<rand_range(1,3);k++) { n=pick_miner(year);if (n==NOBODY) { continue; } hurt++;if (rand_range(1,100)<=30) { resident_dies(n,year," didn't come up from the mine."); } else { hurt_person(n,rand_range(0,1)*3,60); } }
        if (hurt) { deed_add(DEEDMINEFELL,m->owner,0,hurt);m->hurt+=hurt;m->timber=bigger(m->timber,35); }
    } else if (m->gas>=30&&rand_range(1,100)<=3) {
        /* the bird stopped singing on Tuesday */
        n=pick_miner(year);if (n!=NOBODY) { deed_add(DEEDMINEGAS,rec_of(n),0,-1);m->hurt+=2;m->gas/=3;if (rand_range(0,1)) { resident_dies(n,year," didn't come up from the mine."); } else { hurt_person(n,4,65); } }
    }
    if (m->hurt>=2&&rand_range(1,100)<=22+m->hurt*6) { n=pick_miner(year);if (n!=NOBODY) { m->strike=1;deed_add(DEEDSTRIKE,rec_of(n),spot_of(m->owner)==n?0:m->owner,m->ore);feel_add(n,i,-30);return; } }
    if (m->deep>=34&&!m->sealed&&rand_range(1,100)<=8) { m->sealed=year;n=pick_miner(year);deed_add(DEEDKNOCKING,n==NOBODY?m->owner:rec_of(n),0,m->deep); }
    if (m->left<=0) { mine_closes(year,DEEDMINEEMPTY); }
}
int mine_fine() { const struct shaft *m=&world.mine;return in_range(m->used,2)&&in_range(m->ore,ORES)&&in_range(m->owner,RECORDS)&&in_range(m->timber,101)&&in_range(m->yours,8)&&m->left>=0; }

#endif
