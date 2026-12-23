#ifndef WORKSFILE
#define WORKSFILE

/*
Big things the town builds. Somebody proud wants one, everybody chips in, and it takes years. It runs out of money, the boss dies
or the boards don't come, and then it stands there half done for the birds. Every one that gets finished does something.
*/

#define SITETOWER 0
#define SITELIBRARY 1
#define SITETHEATER 2
#define SITESTATUE 3
#define SITEBAND 4
#define SITEWATER 5
#define SITEKINDS 6
struct site_info { const char* name;const char* does;int cost,boards,first; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct site_info site_table[SITEKINDS]={
    { "clock tower","Everybody's on time, so the shops do better.",70,8,1790 },
    { "library","Ideas get around quicker, and books last.",60,8,1800 },
    { "theater","There's somewhere to go and cry on purpose.",65,10,1830 },
    { "statue","People stand next to it and feel taller.",35,0,1780 },
    { "bandstand","Tubas, every Sunday. Nobody's as worried.",25,6,1840 },
    { "water tower","Fires don't get as far.",60,8,1870 }
};
/* End comma spacing override */

int site_plot(int kind) { return PLOTASHES+1+kind; }
int site_at(int plot) { int n;for (n=0;n<WORKSITES;n++) { if (world.site[n].used&&world.site[n].plot==plot) { return n; } } return -1; }
/* 1 when there's a finished one in town */
int site_done(int kind) { int n;for (n=0;n<WORKSITES;n++) { if (world.site[n].used==kind+1&&world.site[n].done) { return 1; } } return 0; }
int site_going() { int n;for (n=0;n<WORKSITES;n++) { if (world.site[n].used&&!world.site[n].done) { return n; } } return -1; }
void add_site(char* text,int kind) { if (in_range(kind,SITEKINDS)) { text_add(text,"the ");text_add(text,site_table[kind].name); } }

void site_start(int year) {
    int k,n,kind,i=NOBODY,at,free=-1,plot;
    for (n=0;n<WORKSITES;n++) { if (!world.site[n].used) { free=n; } }
    kind=rand_range(0,SITEKINDS-1);
    for (k=0;k<4;k++) { n=pick_resident(year,0,NOBODY);if (n!=NOBODY&&!world.soul[n].jail&&(i==NOBODY||world.soul[n].nature[NATUREPROUD]>world.soul[i].nature[NATUREPROUD])) { i=n; } }
    if (free<0||i==NOBODY||year<site_table[kind].first||town_count()<20) { return; }
    for (n=0;n<WORKSITES;n++) { if (world.site[n].used==kind+1) { return; } }
    for (plot=0,at=0;plot<PLOTS;plot++) { at+=!world.plot[plot].used&&!plot_land(plot); }
    if (at<8||(plot=free_plot(PLOTASHES))<0) { return; }
    mem_set(&world.plot[plot],0,sizeof(struct building));world.plot[plot].used=site_plot(kind)+1;world.plot[plot].owner=rec_of(i);world.plot[plot].built=year;world.plot[plot].shape=90;world.plot[plot].style=style_now(year);
    mem_set(&world.site[free],0,sizeof(struct worksite));world.site[free].used=kind+1;world.site[free].plot=plot;world.site[free].boss=rec_of(i);world.site[free].start=year;
    if (kind==SITESTATUE) {
        /* it's of whoever they still talk about the most */
        for (n=0;n<60;n++) { const struct deed *d=deed_at(rand_range(bigger(world.deeds-DEEDS+1,0),world.deeds-1));if (d->a>RECYOU&&world.rec[d->a].used&&deed_table[d->kind].loud>=70&&(world.rec[d->a].fate==FATEDEAD||n>40)) { world.site[free].who=d->a;break; } }
        if (!world.site[free].who) { world.site[free].who=rec_of(i); }
    }
    deed_add(DEEDSITESTART,rec_of(i),0,kind);
}
void sites_year(int year) {
    int n,i,k,gave,work;
    for (n=0;n<WORKSITES;n++) {
        struct worksite *s=&world.site[n];
        if (!s->used) { continue; }
        if (plot_kind(s->plot)!=site_plot(s->used-1)) { deed_add(DEEDSITEGONE,s->boss,0,s->used-1);mem_set(s,0,sizeof(*s));continue; } /* it burned, or something fell on it */
        if (s->done) { world.plot[s->plot].shape=bigger(world.plot[s->plot].shape,45);continue; }
        i=spot_of(s->boss);
        if (i==NOBODY) {
            s->stuck++;
            for (k=0;k<3&&i==NOBODY;k++) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY&&(resident_age(i,year)<25||world.soul[i].jail||world.soul[i].nature[NATUREPROUD]+world.soul[i].skill[SKILLWOOD]*3<65)) { i=NOBODY; } }
            if (i==NOBODY&&s->stuck<8) { continue; }
            if (i!=NOBODY) { deed_add(DEEDSITETOOK,rec_of(i),s->boss,s->used-1);s->boss=rec_of(i);world.plot[s->plot].owner=s->boss; }
        }
        if (s->stuck>=8) { deed_add(DEEDSITEQUIT,s->boss,0,s->used-1);mem_set(&world.plot[s->plot],0,sizeof(struct building));mem_set(s,0,sizeof(*s));continue; }
        for (k=0;k<TOWNSPOTS;k++) {
            if (!town.who[k].used||town.who[k].money<14) { continue; }
            gave=1+(town.who[k].money>=30)+(k==i?2:0);if (k!=i&&town_opinion(i)+world.soul[k].nature[NATUREKIND]/4<rand_range(0,55)) { continue; }
            town.who[k].money-=gave;s->money+=gave;
        }
        work=smaller(6+world.soul[i].skill[SKILLWOOD]*2,s->money*100/site_table[s->used-1].cost);
        if (site_table[s->used-1].boards&&world.yard.have[1]<1) { work/=2; } else { world.yard.have[1]=bigger(world.yard.have[1]-site_table[s->used-1].boards/4,0); }
        if (work<=1) { s->stuck++; } else { s->stuck=0; }
        s->money=bigger(s->money-work*site_table[s->used-1].cost/100,0);s->share=smaller(s->share+work,100);
        if (rand_range(1,100)<=7) { k=pick_resident(year,1,NOBODY);if (k!=NOBODY) { hurt_person(k,rand_range(0,1)*3,50);s->hurt++;deed_add(DEEDSITEFELL,rec_of(k),0,s->used-1); } }
        if (s->share>=100) {
            s->done=year;deed_add(DEEDSITEDONE,s->boss,0,s->used-1);world.soul[i].need[NEEDWORK]=100;soul_memory(i,MEMMADE,0,90);
            for (k=0;k<TOWNSPOTS;k++) { if (town.who[k].used) { world.soul[k].stress=bigger(world.soul[k].stress-12,0);feel_add(k,i,10); } }
        }
    }
    if (site_going()<0&&year>world.near[NEARHOME].since+6&&rand_range(1,100)<=6) { site_start(year); }
    /* and what they're good for */
    for (i=0;i<TOWNSPOTS;i++) {
        struct soul *q=&world.soul[i];
        if (!town.who[i].used) { continue; }
        if (site_done(SITETHEATER)) { q->need[NEEDCOMPANY]=smaller(q->need[NEEDCOMPANY]+8,100); }
        if (site_done(SITEBAND)) { q->stress=bigger(q->stress-2,0); }
        if (site_done(SITESTATUE)) { q->need[NEEDWORK]=smaller(q->need[NEEDWORK]+4,100); }
        if (site_done(SITELIBRARY)) { k=rand_range(0,IDEAS-1);if (in_a_book(k)&&!knows(i,k)&&resident_age(i,year)>=8&&rand_range(1,100)<=20) { q->ideas|=1<<k; } }
    }
}
int sites_fine() { int n;for (n=0;n<WORKSITES;n++) { const struct worksite *s=&world.site[n];if (!in_range(s->used,SITEKINDS+1)||!in_range(s->plot,PLOTS)||!in_range(s->boss,RECORDS)||!in_range(s->who,RECORDS)||!in_range(s->share,101)) { return 0; } } return 1; }

/* up close and far away it's mostly boxes. A half done one has sticks around it */
void draw_site(int kind,int share) {
    const unsigned int stone=COLRGB(180,176,166),brick=COLRGB(168,74,58),wood=COLRGB(150,110,70),dark=COLRGB(70,54,44);
    int high=0;
    if (kind==SITETOWER) { high=44*share/100;pen_box(-7,-high,14,high,brick);if (share>=100) { pen_box(-5,-40,10,10,WHITE);pen_box(0,-38,1,4,BLACK);pen_box(0,-35,3,1,BLACK);pen_roof(0,-44,18,2,8,dark); } }
    else if (kind==SITELIBRARY) { high=18*share/100;pen_box(-19,-high,38,high,stone);if (share>=100) { pen_roof(0,-18,42,4,8,stone);pen_box(-14,-15,3,15,WHITE);pen_box(-6,-15,3,15,WHITE);pen_box(4,-15,3,15,WHITE);pen_box(12,-15,3,15,WHITE); } }
    else if (kind==SITETHEATER) { high=26*share/100;pen_box(-17,-high,34,high,brick);if (share>=100) { pen_box(-20,-28,40,3,GOLD);pen_box(-8,-12,16,12,dark);pen_box(-12,-22,24,7,WHITE);pen_box(-9,-20,18,1,RED);pen_box(-9,-18,12,1,RED); } }
    else if (kind==SITESTATUE) { pen_box(-7,-6,14,6,stone);high=6+18*share/100;if (share>=100) { pen_box(-3,-18,7,12,COLRGB(96,150,124));pen_box(-2,-23,5,5,COLRGB(96,150,124));pen_box(4,-22,2,8,COLRGB(96,150,124)); } else { pen_box(-3,-high,7,high-6,stone); } }
    else if (kind==SITEBAND) { high=6+12*share/100;pen_box(-14,-5,28,5,WHITE);if (share>=100) { pen_box(-12,-17,2,12,WHITE);pen_box(-2,-17,2,12,WHITE);pen_box(10,-17,2,12,WHITE);pen_roof(0,-17,34,4,8,COLRGB(80,130,90)); } }
    else { high=38*share/100;pen_box(-9,-high,2,high,wood);pen_box(7,-high,2,high,wood);pen_box(-9,-high/2,18,2,wood);if (share>=100) { pen_box(-11,-38,22,16,COLRGB(120,140,160));pen_roof(0,-38,24,2,6,dark); } }
    if (share<100) { pen_box(-19,-high-6,2,high+6,wood);pen_box(17,-high-6,2,high+6,wood);pen_box(-19,-high-4,38,2,wood);pen_box(8,-4,8,4,wood); }
}
void draw_worksite(const struct building* p) { int n=site_at((int)(p-world.plot));draw_site(p->used-2-PLOTASHES,n<0||world.site[n].done?100:world.site[n].share); }

#endif
