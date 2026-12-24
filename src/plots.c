#ifndef PLOTSFILE
#define PLOTSFILE

/*
Every building in town, on a map of 12 by 5. People build a house when they get married and leave it to their kids, or to the
raccoons. Shops belong to whoever has the job, and they have a cash box, so somebody who's bad at it goes broke and the town
goes without. Fire goes from one wooden wall to the next one. Brick mostly stays.
*/

#define PLOTHOUSE 0
#define PLOTSMITHY 1
#define PLOTBANK 2
#define PLOTCHURCH 3
#define PLOTJAIL 4
#define PLOTDOCTOR 5
#define PLOTSCHOOL 6
#define PLOTSTORE 7
#define PLOTMILL 8
#define PLOTCOURT 9
#define PLOTTAVERN 10
#define PLOTCOFFINS 11
#define PLOTPAPER 12
#define PLOTASHES 13
#define PLOTTOWER 14
#define PLOTLIBRARY 15
#define PLOTTHEATER 16
#define PLOTSTATUE 17
#define PLOTBAND 18
#define PLOTWATER 19
#define PLOTKINDS 20
struct plot_info { const char* name;int job;int shop;unsigned int wall,roof; }; /* shop: 1 when it can go broke */
/* Begin comma spacing override so lots of rows fit on a line */
const struct plot_info plot_table[PLOTKINDS]={
    { "House",WORKHOME,0,COLRGB(190,150,110),COLRGB(120,70,50) },
    { "Smithy",WORKSMITH,1,COLRGB(110,110,120),COLRGB(60,60,70) },
    { "Bank",WORKBANKER,0,COLRGB(210,210,200),COLRGB(90,120,90) },
    { "Church",WORKPREACHER,0,COLRGB(240,240,236),COLRGB(90,90,110) },
    { "Jail",WORKSHERIFF,0,COLRGB(130,130,130),COLRGB(80,60,50) },
    { "Doctor's",WORKDOCTOR,1,COLRGB(225,225,235),COLRGB(170,60,60) },
    { "School",WORKTEACHER,0,COLRGB(190,60,50),COLRGB(90,50,40) },
    { "Store",WORKSTORE,1,COLRGB(100,140,190),COLRGB(60,70,110) },
    { "Mill",WORKMILLER,1,COLRGB(170,130,90),COLRGB(140,110,60) },
    { "Courthouse",WORKJUDGE,0,COLRGB(230,220,190),COLRGB(140,140,150) },
    { "Tavern",WORKBARKEEP,1,COLRGB(160,100,60),COLRGB(200,150,60) },
    { "Undertaker's",WORKUNDERTAKER,1,COLRGB(80,70,90),COLRGB(40,36,50) },
    { "Newspaper",WORKEDITOR,1,COLRGB(200,200,180),COLRGB(70,70,70) },
    { "Ashes",WORKHOME,0,COLRGB(60,56,56),COLRGB(40,36,36) },
    { "Clock tower",WORKHOME,0,COLRGB(170,170,160),COLRGB(80,70,60) },
    { "Library",WORKHOME,0,COLRGB(170,170,160),COLRGB(80,70,60) },
    { "Theater",WORKHOME,0,COLRGB(170,170,160),COLRGB(80,70,60) },
    { "Statue",WORKHOME,0,COLRGB(170,170,160),COLRGB(80,70,60) },
    { "Bandstand",WORKHOME,0,COLRGB(170,170,160),COLRGB(80,70,60) },
    { "Water tower",WORKHOME,0,COLRGB(170,170,160),COLRGB(80,70,60) }
};
/* End comma spacing override */

#include "culture.c"
#include "buildings.c"

int plot_kind(int n) { return world.plot[n].used-1; }
int find_plot(int kind) { int n;for (n=0;n<PLOTS;n++) { if (plot_kind(n)==kind) { return n; } } return -1; }
/* 1 when there's one in town and the door's open */
void add_sect(char* text,int n);
int sect_here(int n);
int sect_members(int n);
/* what's on the sign. The words are whatever most of the town spoke when they painted it */
#define TITLES 4
#define SHOPWORDS 12
/* Begin comma spacing override so lots of rows fit on a line */
const char* tavern_firsts[SHOPWORDS]={ "Crooked","Thirsty","Honest","Limping","Golden","Second","Quiet","Wet","Singing","Lonesome","Sideways","Last" };
const char* tavern_seconds[SHOPWORDS]={ "Goose","Mule","Bucket","Bishop","Boot","Rooster","Widow","Badger","Lantern","Pig","Judge","Pickle" };
/* End comma spacing override */
void sign_text(char* text,int kind,int family,int title) {
    const char* word=kind>=1&&kind<=PLACEWORDS?place_words[title/TITLES%KINDS][kind-1]:plot_table[kind].name;
    if (kind==PLOTTAVERN&&title%TITLES>=2) { text_add(text,"The ");text_add(text,tavern_firsts[family%SHOPWORDS]);text_add(text," ");text_add(text,tavern_seconds[(family/SHOPWORDS+title)%SHOPWORDS]);return; }
    text_add(text,surnames[family%SURNAMES]);
    text_add(text,title%TITLES==1?" & Sons ":title%TITLES==2?" Family ":"'s ");text_add(text,word);
}
/* a deed keeps the whole sign, so it's still right after somebody else paints over it */
int pack_plot(int n) { const struct building *p=&world.plot[n];return plot_table[p->used-1].shop?p->used-1+100*(p->family+1)+100000*p->title:p->used-1; }
void add_plot(char* text,int x) {
    int kind=x%100;
    if (x<0||kind>=PLOTKINDS) { return; }
    if (x>=100) { sign_text(text,kind,x/100%1000-1,x/100000); } else { text_add(text,"the ");text_add(text,plot_table[kind].name); }
}
void plot_name(char* text,int n) {
    const struct building *p=&world.plot[n];
    int kind=p->used-1;
    if (kind<0) { text_add(text,"An empty lot"); }
    else if (kind==PLOTHOUSE) { text_add(text,"The ");text_add(text,p->owner?surnames[world.rec[p->owner].family]:"empty");text_add(text," house"); }
    else if (kind==PLOTCHURCH) { if (p->sect) { add_sect(text,p->sect-1); } else { text_add(text,"The empty church"); } }
    else if (plot_table[kind].shop) { add_plot(text,pack_plot(n)); }
    else { text_add(text,plot_table[kind].name); }
}
void name_shop(struct building* p,int rec,int year) {
    p->family=rec>RECYOU?world.rec[rec].family:rand_range(0,SURNAMES-1);
    p->title=word_kind(year)*TITLES+rand_range(0,TITLES-1);
}
int shop_price(const struct building* p) { return bigger(5,town_dollars(10+p->shape/6+(p->brick?6:0))); }

int plot_open(int kind) { int n=find_plot(kind);return n>=0&&!world.plot[n].closed; }
int house_owned(int rec) { int n;for (n=0;n<PLOTS;n++) { if (rec&&plot_kind(n)==PLOTHOUSE&&world.plot[n].owner==rec) { return n; } } return -1; }
/* where somebody sleeps, or -1 */
int home_plot(int i) {
    const struct resident *r=&town.who[i];
    int n=house_owned(world.soul[i].rec);
    if (n<0&&r->spouse!=NOBODY) { n=house_owned(world.soul[r->spouse].rec); }
    if (n<0&&r->father!=NOBODY) { n=house_owned(world.soul[r->father].rec); }
    if (n<0&&r->mother!=NOBODY) { n=house_owned(world.soul[r->mother].rec); }
    return n;
}
int plot_land(int n);
int site_done(int kind);
int river_side(int n);
int mill_luck(int n);
/* the emptiest spot closest to the middle, more or less. A mill goes by the river if there is one */
int free_plot(int kind) {
    int n,best=-1,score,most=9999;
    for (n=0;n<PLOTS;n++) {
        if (plot_land(n)||(world.plot[n].used&&plot_kind(n)!=PLOTASHES)) { continue; }
        score=abs_val(n%PLOTSWIDE*2-PLOTSWIDE+1)*3+abs_val(n/PLOTSWIDE-2)*9+rand_range(0,16)-(kind==PLOTMILL&&river_side(n)?200:0);
        if (score<most) { most=score;best=n; }
    }
    return best;
}
int build_plot(int kind,int owner,int brick) {
    int n=free_plot(kind);
    struct building *p;
    if (n<0) { return n; }
    p=&world.plot[n];mem_set(p,0,sizeof(*p));
    p->used=kind+1;p->owner=owner;p->built=world.now;p->shape=rand_range(75,100);p->brick=brick;p->cash=10;
    p->style=style_now(world.now);
    /* somebody whose family was here first builds like it, for a while. Nobody else does, even when they're nearly alone */
    if (kind==PLOTHOUSE&&owner>RECYOU&&is_native(world.rec[owner].person.origin)) { p->style=KINDNATIVE*110+era_of(world.now);if (world.now<1850&&style_era(p->style)==1&&rand_range(0,1)) { p->style--; } }
    if (native_home(p->style)) { p->brick=0; }
    if (kind!=PLOTHOUSE) { name_shop(p,owner,world.now); }
    /* four wagons of boards or it's mostly tarp */
    if (world.yard.have[1]>=4) { world.yard.have[1]-=4; } else if (!brick) { p->shape-=20; }
    return n;
}
int brick_odds(int year) { return year<1800?3:year<1850?12:year<1880?28:45; }

/* burns the one you give it and whatever it gets to. help is how much a line of buckets does, in percent. Returns how many */
int plots_burn(int first,int help) {
    int list[PLOTS],count=0,at,n,k,next,odds,x,y,rain=weather.rain[home_area()],hit[PLOTS];
    const int way_x[4]={ 1,-1,0,0 },way_y[4]={ 0,0,1,-1 };
    for (n=0;n<PLOTS;n++) { hit[n]=0; }
    if (first<0||!world.plot[first].used||plot_kind(first)==PLOTASHES) { return 0; }
    odds=(law_on(LAWWATCH)?20:32)+(rain<85?14:rain>120?-10:0);odds=odds*(100-help)/100*(200-idea_help(13))/200*(site_done(5)?70:100)/100;
    list[count++]=first;hit[first]=1;
    for (at=0;at<count;at++) {
        x=list[at]%PLOTSWIDE;y=list[at]/PLOTSWIDE;
        for (k=0;k<4;k++) {
            if (x+way_x[k]<0||x+way_x[k]>=PLOTSWIDE||y+way_y[k]<0||y+way_y[k]>=PLOTS/PLOTSWIDE) { continue; }
            next=(y+way_y[k])*PLOTSWIDE+x+way_x[k];
            if (hit[next]||!world.plot[next].used||plot_kind(next)==PLOTASHES) { continue; }
            if (rand_range(1,100)<=(world.plot[next].brick?odds/5:odds)) { hit[next]=1;list[count++]=next; }
        }
    }
    for (at=0;at<count;at++) {
        struct building *p=&world.plot[list[at]];
        n=spot_of(p->owner);
        if (n!=NOBODY) { town.who[n].money=bigger(town.who[n].money-8,0);world.soul[n].stress=smaller(world.soul[n].stress+20,100);soul_memory(n,MEMFIRE,0,-45); }
        if (p->yours) { char text[200];text[0]='\0';plot_name(text,list[at]);text_add(text," burned down, and part of it was yours. You got a hinge.");remember_home(text,RED); }
        mem_set(p,0,sizeof(*p));p->used=PLOTASHES+1;p->built=world.now;
    }
    if (count>=5) { world.great_fire=world.now;world.great_size=count;deed_add(DEEDGREATFIRE,0,0,count); }
    return count;
}

/* somebody fixes it up, and it comes out looking like whatever everybody's building now */
void fix_up(struct building* p,int year) {
    if (p->used-1!=PLOTCHURCH) { p->style=p->owner>RECYOU&&is_native(world.rec[p->owner].person.origin)&&p->used-1==PLOTHOUSE?KINDNATIVE*110+bigger(era_of(year),year<1840?0:1):style_now(year); }
    p->shape=90;p->redone=year;
}
/* her husband stands behind the counter, or some man who isn't doing anything better. Teaching and tending bar she can do herself */
int who_runs_it(int n,int i,int year) {
    int k,man;
    if (i==NOBODY||!town.who[i].person.female||work_table[plot_table[plot_kind(n)].job].women) { return i; }
    man=town.who[i].spouse;
    if (man!=NOBODY&&resident_age(man,year)>=18&&!work_table[town.who[man].job].one) { return man; }
    for (k=0;k<20;k++) { man=pick_resident(year,1,NOBODY);if (man!=NOBODY&&resident_age(man,year)<=62&&!work_table[town.who[man].job].one) { return man; } }
    return NOBODY;
}
/* the shop goes to somebody else, with whatever's still on the shelves */
void sell_shop(int n,int i,int year) {
    struct building *p=&world.plot[n];
    int was=p->ran;
    i=who_runs_it(n,i,year);
    p->closed=0;p->cash=16;p->owner=rec_of(i);p->ran=0;p->shape=bigger(p->shape,50);
    if (i<0) { return; }
    town.who[i].money=bigger(town.who[i].money-8,0);town.who[i].job=plot_table[p->used-1].job;
    if (rand_range(1,100)<=75) { name_shop(p,p->owner,year); }
    deed_add(DEEDBOUGHT,p->owner,was==p->owner?0:was,pack_plot(n));
}
void shop_fails(int n,int year) {
    struct building *p=&world.plot[n];
    int i=spot_of(p->owner);
    p->closed=year;p->cash=0;p->ran=p->owner;
    if (i!=NOBODY) { town.who[i].money/=2;town.who[i].job=WORKHOME;world.soul[i].stress=smaller(world.soul[i].stress+18,100); }
    deed_add(DEEDBROKE,p->owner,0,pack_plot(n));
}
/* there's nobody to do the job while the shop's for sale */
int job_closed(int job) { int n;for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&world.plot[n].closed&&plot_table[plot_kind(n)].shop&&plot_table[plot_kind(n)].job==job) { return 1; } } return 0; }

void shops_year(int year) {
    int n,i,k,at,kind;
    struct building *p;
    for (kind=1;kind<PLOTASHES;kind++) {
        if (kind==PLOTCHURCH) { continue; }
        at=find_plot(kind);
        if (at>=0&&world.plot[at].closed) {
            /* it sits there with a sign on it until somebody else thinks they can do better */
            p=&world.plot[at];
            for (k=0;k<6;k++) {
                i=pick_resident(year,work_table[plot_table[kind].job].women?0:1,spot_of(p->ran));
                if (i==NOBODY||resident_age(i,year)<21||resident_age(i,year)>62||town.who[i].money<10||(town.who[i].job!=WORKHOME&&town.who[i].job!=WORKFARMER&&town.who[i].job!=WORKCARPENTER)) { continue; }
                if (rand_range(1,100)<=7+world.soul[i].nature[NATUREGREED]/14) { sell_shop(at,i,year); }
                break;
            }
            if (p->closed&&spot_of(p->ran)!=NOBODY&&rand_range(1,100)<=5) { sell_shop(at,spot_of(p->ran),year); }
            if (p->closed&&year-p->closed>=12) { deed_add(DEEDTORN,p->ran,0,pack_plot(at));mem_set(p,0,sizeof(*p)); }
            continue;
        }
        for (i=NOBODY,n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].job==plot_table[kind].job) { i=n; } }
        if (at<0) {
            if (i==NOBODY) { continue; }
            at=build_plot(kind,rec_of(i),rand_range(1,100)<=brick_odds(year)+15);
            if (at>=0&&year>world.near[NEARHOME].since) { deed_add(DEEDBUILT,rec_of(i),0,pack_plot(at)); }
            continue;
        }
        p=&world.plot[at];
        if (i!=NOBODY&&p->owner!=rec_of(i)) {
            /* the kids keep the sign. Anybody else usually paints it over */
            if (world.rec[rec_of(i)].family!=p->family&&rand_range(1,100)<=60) { name_shop(p,rec_of(i),year); }
        }
        p->owner=i==NOBODY?0:rec_of(i);
        if (!plot_table[kind].shop) { continue; }
        if (i==NOBODY) { continue; }
        p->cash=smaller(p->cash+3+world.soul[i].skill[job_skill(town.who[i].job)]/3+town_opinion(i)/10-rand_range(1,10)+(world.soul[i].ideas>>10&1)+(site_done(0)?1:0)+(kind==PLOTMILL?mill_luck(at):0),90);
        if (p->cash>40) { town.who[i].money+=3;p->cash-=3; }
        if (p->cash<-10) { shop_fails(at,year); }
    }
}
/* every church that lasts a year in somebody's barn gets its own roof. When they give up on each other it stands empty */
void churches_built(int year) {
    int n,k,at,empty;
    for (n=0;n<PLOTS;n++) {
        struct building *p=&world.plot[n];
        if (plot_kind(n)!=PLOTCHURCH) { continue; }
        if (p->sect&&!sect_here(p->sect-1)) { p->sect=0;p->closed=year; }
        if (p->sect) { p->owner=world.sect[p->sect-1].preacher; } else { p->owner=0; }
        /* the log one was only ever until they could afford a steeple */
        if (p->sect&&p->style%10!=CREEDOWN&&year>=1815&&bigger(p->built,p->redone)<1815&&sect_members(p->sect-1)>=5&&rand_range(1,100)<=15) { p->redone=year;p->shape=95;p->brick=rand_range(1,100)<=brick_odds(year)+30;deed_add(DEEDNEWCHURCH,p->owner,0,pack_sect(p->sect-1)); }
    }
    for (k=0;k<SECTS;k++) {
        struct sect *s=&world.sect[k];
        if (!sect_here(k)||(year-s->year<1&&year>world.near[NEARHOME].since+1)) { continue; }
        for (at=empty=-1,n=0;n<PLOTS;n++) { if (plot_kind(n)==PLOTCHURCH) { if (world.plot[n].sect==k+1) { at=n; } else if (!world.plot[n].sect) { empty=n; } } }
        if (at>=0) { continue; }
        at=empty>=0?empty:build_plot(PLOTCHURCH,s->preacher,rand_range(1,100)<=brick_odds(year)+20);if (at<0) { continue; }
        world.plot[at].sect=k+1;world.plot[at].closed=0;world.plot[at].owner=s->preacher;world.plot[at].style=s->folk*10+s->creed;world.plot[at].shape=bigger(world.plot[at].shape,70);
        deed_add(DEEDSTEEPLE,s->preacher,0,pack_sect(k));
    }
}

void plots_year(int year) {
    int n,k,i,at;
    struct building *p;
    shops_year(year);churches_built(year);
    /* houses go to somebody, or they fall down */
    for (n=0;n<PLOTS;n++) {
        p=&world.plot[n];
        if (!p->used) { continue; }
        if (plot_kind(n)==PLOTASHES) { if (p->built<year-1) { mem_set(p,0,sizeof(*p)); } continue; }
        i=spot_of(p->owner);if (plot_kind(n)>PLOTASHES) { continue; }
        p->shape=keep_between(p->shape-rand_range(0,p->brick?2:4)+(i==NOBODY?-5:town.who[i].money>=10||world.soul[i].skill[SKILLWOOD]>=8?3:0),0,100);
        if (plot_kind(n)==PLOTHOUSE&&i==NOBODY&&p->owner) {
            int rec=p->owner;
            p->owner=0;
            for (k=0;k<TOWNSPOTS;k++) {
                if (!town.who[k].used||resident_age(k,year)<16||house_owned(world.soul[k].rec)>=0) { continue; }
                if (world.rec[world.soul[k].rec].father==rec||world.rec[world.soul[k].rec].mother==rec||world.rec[rec].spouse==world.soul[k].rec) { p->owner=world.soul[k].rec;break; }
            }
        }
        /* a worn out one with money in it gets redone, and so does the odd good one, to show off */
        if (i!=NOBODY&&!p->closed&&year-bigger(p->built,p->redone)>=12&&((p->shape<55&&town.who[i].money>=9&&rand_range(1,4)==1)||(town.who[i].money>=26&&rand_range(1,100)<=4+world.soul[i].nature[NATUREPROUD]/20))) {
            town.who[i].money-=7;fix_up(p,year);if (plot_kind(n)==PLOTHOUSE) { deed_add(DEEDREDONE,p->owner,0,-1); }
        }
        if (p->shape<=0) {
            if (plot_kind(n)==PLOTHOUSE||(plot_kind(n)==PLOTCHURCH&&!p->sect)) { if (p->owner) { deed_add(DEEDFELLIN,p->owner,0,-1); } mem_set(p,0,sizeof(*p)); } else { p->shape=60; }
        }
    }
    /* and whoever doesn't have one takes an empty one or builds */
    for (i=0;i<TOWNSPOTS;i++) {
        const struct resident *r=&town.who[i];
        if (!r->used||resident_age(i,year)<20||(r->person.female&&r->spouse!=NOBODY)||home_plot(i)>=0) { continue; }
        for (at=-1,n=0;n<PLOTS;n++) { if (plot_kind(n)==PLOTHOUSE&&!world.plot[n].owner&&world.plot[n].shape>20&&(!native_home(world.plot[n].style)||is_native(r->person.origin))) { at=n; } }
        if (at>=0) { world.plot[at].owner=world.soul[i].rec; }
        else { build_plot(PLOTHOUSE,world.soul[i].rec,rand_range(1,100)<=brick_odds(year)); }
    }
    if (rand_range(1,1000)<=50-idea_help(4)/5) {
        for (k=0,n=rand_range(0,PLOTS-1);k<PLOTS&&(!world.plot[n].used||plot_kind(n)==PLOTASHES);k++) { n=(n+1)%PLOTS; }
        i=world.plot[n].owner;k=plots_burn(n,0);
        if (k>0&&k<5) { deed_add(k==1?DEEDBURNED:DEEDBURNEDFEW,i,0,-1); }
    }
}
/* somebody burned somebody else's house on purpose */
void plot_arson(int victim) { int n=home_plot(victim);if (n>=0&&rand_range(1,100)<=30) { plots_burn(n,30); } }

int plots_fine() {
    int n;
    for (n=0;n<PLOTS;n++) {
        const struct building *p=&world.plot[n];
        if (!in_range(p->used,PLOTKINDS+1)||!in_range(p->owner,RECORDS)||!in_range(p->shape,101)||!in_range(p->brick,2)||!in_range(p->yours,2)||!in_range(p->sect,SECTS+1)||!in_range(p->family,SURNAMES)||!in_range(p->title,TITLES*KINDS)||!in_range(p->ran,RECORDS)) { return 0; }
        if (p->used-1==PLOTCHURCH?p->style%10>=CREEDS||!in_range(p->style,KINDS*10):!style_fine(p->style)) { return 0; }
    }
    return 1;
}

#endif
