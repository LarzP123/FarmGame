#ifndef SICKNESS
#define SICKNESS

/*
Sickness that goes from person to person. It comes to town on a boat, a wagon or a train, and then every week everybody
who has it can give it to somebody: people in the same house first, then the houses next to theirs, kids at school, and
anybody at church. Bad water runs down the river lots. Some people can't get some of them twice, so the town gets safer
after a bad year, and less safe as kids are born who never had it.
*/

#define SICKS 8
#define SICKWEEKS 30
#define SICKLOG 60
#define SICKHOME 24      /* the most people at your place we keep track of */
#define SICKPEOPLE (TOWNSPOTS+SICKHOME)
#define WAYWATER 0
#define WAYAIR 1
#define WAYSCHOOL 2
#define SICKCHOLERA 0
#define SICKFLU 1
#define SICKPOX 2
#define LOTSWIDE 11      /* houses in a row. The first row is on the river */

struct sick_info {
    const char* name;
    const char* died;    /* "died of @" */
    int way;
    int river,road;      /* how it likes to travel */
    int gives;           /* how many people one sick person gives it to when nobody's had it, in tenths */
    int weeks;
    int death;           /* out of 1000 who get it */
    int once;            /* 1: nobody gets it twice */
    int odds;            /* out of 1000 years */
    int first,last;
    int illness,cause;   /* spots in illness_table and cause_words */
    unsigned int color;
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct sick_info sick_table[SICKS]={
    { "Cholera","cholera",WAYWATER,9,2,21,2,210,0,8,1832,1875,ILLCHOLERA,CAUSECHOLERA,GREEN },
    { "The flu","the flu",WAYAIR,3,6,20,2,9,0,60,1750,1922,ILLFLU,CAUSEFLU,CYAN },
    { "Smallpox","smallpox",WAYAIR,4,6,38,3,170,1,38,1750,1899,10,CAUSEFEVER,RED },
    { "Measles","the measles",WAYSCHOOL,3,6,70,2,18,1,70,1750,1922,11,CAUSEFEVER,MAGENTA },
    { "Scarlet fever","scarlet fever",WAYSCHOOL,2,5,29,3,60,1,34,1790,1915,12,CAUSEFEVER,ORANGE },
    { "Typhoid","typhoid",WAYWATER,8,2,17,3,95,1,36,1780,1916,13,CAUSEFEVER,OLIVE },
    { "The strangles","the strangles",WAYSCHOOL,2,5,25,3,120,1,28,1760,1912,14,CAUSEFEVER,GOLD },
    { "The hiccups","the hiccups",WAYAIR,1,6,45,1,0,0,12,1800,1922,15,CAUSEFEVER,WHITE }
};
/* End comma spacing override */

struct outbreak { int year,kind,by,cases,dead,home; };
struct sick_town {
    int kind,year;             /* the last one that came, and when. year 0 is never */
    int weeks[SICKWEEKS];      /* how many had it every week */
    int house[TOWNSPOTS];      /* 0 empty, 1 fine, 2 sick, 3 somebody died */
    int home;                  /* the same for yours */
    int open;                  /* percent of the town that could catch it when it came */
    int spread;                /* how many the first ones gave it to, in tenths */
    int lost;                  /* percent of this harvest staying away from everybody costs */
    int count;
    struct outbreak log[SICKLOG];
};
struct sick_town sick;

void sick_start(void) { mem_set(&sick,0,sizeof(sick)); }

const char* sick_by(int by) { return by==0?"on a flatboat":by==1?"in a wagon":"on the train"; }

/* whose house somebody sleeps in: their husband's, their father's, or their own */
int sick_lot(int i,int year) {
    const struct resident *r=&town.who[i];
    if (r->spouse!=NOBODY&&r->person.female) { return r->spouse; }
    if (resident_age(i,year)<20&&r->father!=NOBODY&&town.who[r->father].used) { return r->father; }
    if (resident_age(i,year)<20&&r->mother!=NOBODY&&town.who[r->mother].used) { return r->mother; }
    return i;
}

struct patient {
    struct person *who;
    int lot;       /* TOWNSPOTS is your farm */
    int spot;      /* in the town, or in labor.kids, or in roster.people */
    int sort;      /* 0 town, 1 you, 2 your wife, 3 a kid, 4 a worker */
    int state;     /* 0 never had it, 1 and up weeks left, -1 over it, -2 died */
    int young;
    int gave;
    int danger;    /* percent of how likely somebody else would be to catch it */
};
struct patient patients[SICKPEOPLE];
int patient_count=0;

void patient_add(struct person* who,int lot,int spot,int sort,int year) {
    struct patient *p;
    if (patient_count>=SICKPEOPLE) { return; }
    p=&patients[patient_count++];
    p->who=who;p->lot=lot;p->spot=spot;p->sort=sort;p->state=0;p->gave=0;p->danger=100;
    p->young=year-who->born<15;
}
void find_patients(int year,int yours) {
    int n;
    patient_count=0;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { patient_add(&town.who[n].person,sick_lot(n,year),n,0,year); } }
    if (!yours) { return; }
    patient_add(&life.self,TOWNSPOTS,0,1,year);
    if (house.married) { patient_add(&life.town[house.partner].person,TOWNSPOTS,house.partner,2,year); }
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].status==KIDHOME) { patient_add(&labor.kids[n].person,TOWNSPOTS,n,3,year); } }
    for (n=0;n<roster.count;n++) { if (!roster.people[n].away) { patient_add(&roster.people[n].person,TOWNSPOTS,n,4,year); } }
}

int sick_gene(int kind) { return kind==SICKFLU?HIDFLU:sick_table[kind].way==WAYWATER?HIDCHOLERA:kind==SICKPOX||kind==6?HIDLUNGS:NOGENE; }
int is_safe(const struct person* p,int kind) { return sick_table[kind].once&&((p->immune>>kind)&1); }

/* how close two people are, for a sickness that goes this way. The farm is a ride away from everybody */
int sick_near(const struct patient* a,const struct patient* b,int way) {
    int far,near=1;
    if (a->lot==b->lot) { return 34; }
    if (a->lot==TOWNSPOTS||b->lot==TOWNSPOTS) { return way==WAYSCHOOL&&a->young&&b->young?5:1; }
    far=abs_val(a->lot%LOTSWIDE-b->lot%LOTSWIDE)+abs_val(a->lot/LOTSWIDE-b->lot/LOTSWIDE);
    near+=far==1?6:far==2?2:0;
    if (a->young&&b->young) { near+=way==WAYSCHOOL?9:3; }
    /* it goes to church too, and it stays away from people who can't stand each other */
    if (a->sort==0&&b->sort==0&&way!=WAYWATER) {
        const struct soul *s=&world.soul[a->spot],*q=&world.soul[b->spot];
        near+=(s->faith&&s->faith==q->faith?1:0)+(s->club&&s->club==q->club?2:0)+(town.who[a->spot].pal==b->spot?4:0)-(town.who[a->spot].foe==b->spot?near-1:0);
    }
    if (way==WAYWATER&&world.land.river&&a->lot/LOTSWIDE==0&&b->lot/LOTSWIDE==0) { near+=6; }
    return near;
}

/* percent of the town that can't get it */
int safe_share(int kind) {
    int n,all=0,safe=0;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { all++;safe+=is_safe(&town.who[n].person,kind); } }
    return safe*100/bigger(all,1);
}
/* percent that has to be safe before it dies out on its own */
int safe_enough(int kind) { return 100-1000/bigger(sick_table[kind].gives,10); }

/* which one comes to town this year, or -1 */
int sick_comes(int year) {
    int n,kind,odds,going=epidemic(year);
    if (going) { return going==ILLCHOLERA?SICKCHOLERA:SICKFLU; }
    for (n=0;n<SICKS;n++) {
        kind=(year+n*3)%SICKS;
        if (year<sick_table[kind].first||year>sick_table[kind].last) { continue; }
        odds=sick_table[kind].odds*(year>=1890?6:year>=1850?12:10)/10; /* trains bring more of everything, and then somebody invents soap */
        if (rand_range(1,1000)<=odds) { return kind; }
    }
    return -1;
}

/* what you do about it. The answer changes how likely your house is to catch it, and maybe the town */
void sick_choice(struct game* g,int kind,int by,int* farm,int* road,int* shut,int* ans) {
    struct event_info e;
    char text[EVENTTEXTLEN],a[60],b[60],shot[60];
    const char* options[4];
    int count=3,cost=bigger(1,town_dollars(kind==SICKPOX?5:2)),pick,n;
    const struct sick_info *info=&sick_table[kind];
    labor_event(&e,info->name,info->color);
    copy_string(text,info->name);text_add(text," came to town ");text_add(text,sick_by(by));text_add(text,". ");
    text_add_int(text,sick.open);text_add(text,"% of the town could get it. One sick person usually gives it to ");
    text_add_int(text,(info->gives+5)/10);text_add(text," more. ");
    if (info->death>=5) { text_add(text,"About ");text_add_int(text,bigger(info->death/10,1));text_add(text," out of 100 who get it die."); }
    else { text_add(text,"Nobody ever died of it. Some of them wanted to."); }
    copy_string(a,"Stay on the farm, -5% harvest");
    copy_string(b,info->way==WAYWATER?"Boil all the water, -2% harvest":"Go to town like always");
    copy_string(shot,kind==SICKPOX&&g->year>=1802?"Scratch everybody with cowpox $":"Soap, vinegar and open windows $");text_add_int(shot,cost);
    options[0]=a;options[1]=b;options[2]=shot;
    if (town.mayor==TOWNYOU||town.standing>=55) { options[count++]="Get the town to shut its doors"; }
    pick=show_event(&e,text,options,count,ans);
    if (pick==1) { *road=15;sick.lost=5; }
    else if (pick==2&&info->way==WAYWATER) { *farm=35;sick.lost=2; }
    else if (pick==3&&g->money>=cost) {
        g->money-=cost;year_cost_add("Medicine",cost);town_pay(JOBSHOPKEEPERS,cost);
        if (kind==SICKPOX&&g->year>=1802) {
            for (n=0;n<patient_count;n++) { if (patients[n].sort) { patients[n].who->immune|=1<<SICKPOX; } }
            remember_home("Everybody on the farm has a sore arm and can't get smallpox anymore.",GREEN);
        } else { *farm=60; }
    } else if (pick==4) { *shut=50;*road=60;standing_add(-4);remember_home("The town shut its doors for a month. The storekeeper isn't speaking to you.",GRAY); }
}

/* the ones who didn't make it at your place. From the back, so nobody's spot moves before we get to them */
void sick_home_deaths(struct game* g,int kind,int* ans) {
    int n,i;
    char text[200];
    const struct sick_info *info=&sick_table[kind];
    for (n=patient_count-1;n>=0;n--) {
        struct patient *p=&patients[n];
        if (p->state!=-2||!p->sort) { continue; }
        i=p->spot;text[0]='\0';
        if (p->sort==2) { lose_wife(g,info->cause,ans);continue; }
        if (p->sort==3) {
            add_kid_name(text,&labor.kids[i]);text_add(text,"died of ");text_add(text,info->died);text_add(text,". Age ");text_add_int(text,kid_age(&labor.kids[i],g->year));text_add(text,".");
            kin_dies(labor.kids[i].book,g->year,info->cause);remove_child(i);
            life.self.mood=bigger(life.self.mood-20,0);history_add(ORANGE,text);
        } else {
            int c;
            add_hand_name(text,roster.people[i].id);text_add(text," died of ");text_add(text,info->died);text_add(text,". You buried them on the hill.");
            c=cousin_with_id(roster.people[i].id);
            if (life.dad_hand&&roster.people[i].id+1==life.dad_hand) { kin_dies(kin.who[kin.self].father,g->year,info->cause); }
            release_hand(i);if (c>=0) { kin_dies(life.cousins[c].book,g->year,info->cause);new_cousin(c,g->year); }
        }
        remember_home(text,ORANGE);
    }
}

/* one year of it. Without a game it's only the town */
void sickness_year(struct game* g,int year,int* ans) {
    int n,m,week,kind,by,farm=100,road=100,shut=100,now,cases=0,dead=0,first=0,firsts=0,total,home=0,home_dead=0,said=0,open,force,odds;
    int push[SICKPEOPLE];
    const struct sick_info *info;
    char text[400],who[200];
    sick.lost=0;
    /* the doctor scratches a few people with cowpox every year */
    if (year>=1804) {
        for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&rand_range(1,100)<=(law_on(LAWDOCTOR)?7:year>=1870?5:2)) { town.who[n].person.immune|=1<<SICKPOX; } }
    }
    kind=sick_comes(year);if (kind<0) { return; }
    info=&sick_table[kind];force=epidemic(year)!=0;
    by=year>=1855&&rand_range(1,10)<=6?2:rand_range(1,info->river+info->road)<=info->river&&world.land.river?0:1;
    find_patients(year,g!=NULL);
    for (n=0,open=0,total=0;n<patient_count;n++) { if (!patients[n].sort) { total++;open+=!is_safe(patients[n].who,kind); } }
    open=open*100/bigger(total,1);if (open<12&&!force) { return; } /* it came and went and nobody noticed */
    mem_set(sick.weeks,0,sizeof(sick.weeks));mem_set(sick.house,0,sizeof(sick.house));
    sick.kind=kind;sick.year=year;sick.open=open;sick.home=g!=NULL;sick.spread=0;
    if (g!=NULL) { sick_choice(g,kind,by,&farm,&road,&shut,ans); }
    for (n=0;n<patient_count;n++) {
        struct patient *p=&patients[n];
        if (!p->sort) { sick.house[p->lot]=1; }
        if (is_safe(p->who,kind)) { p->state=-1; }
        p->danger=catches(p->who,sick_gene(kind))*(p->sort?farm:law_on(LAWDOCTOR)?85:100)/100;
        /* it doesn't get down into a deep well, and it doesn't come out of a faucet much */
        if (info->way==WAYWATER&&(p->sort?world.land.well_deep>8:world.land.pipes)) { p->danger/=2; }
        if (info->way==WAYWATER) { p->danger=p->danger*(200-idea_help(1))/200; }
        /* you and yours do whatever you believe */
        if (p->sort) { p->danger=p->danger*(info->way==WAYWATER&&(world.your_ideas>>1&1)?50:100)/100*(kind==SICKPOX&&(world.your_ideas>>5&1)?25:100)/100*(100+(world.your_ideas>>15&1)*20+(world.your_ideas>>16&1)*12)/100; }
        if (kind==SICKPOX) { p->danger=p->danger*(200-idea_help(5))/200; }
        if (!p->sort) { p->danger=p->danger*(100+(world.soul[p->spot].ideas>>15&1)*20+(world.soul[p->spot].ideas>>16&1)*12)/100; }
        if (info->way==WAYSCHOOL&&!p->young) { p->danger=p->danger*6/10; }
    }
    /* two people get off the boat with it, or shake hands with whoever did. After that it's on its own */
    for (n=0;n<200&&first<(force?3:2);n++) {
        m=rand_range(0,patient_count-1);
        if (patients[m].sort||patients[m].state||(by==0&&patients[m].lot/LOTSWIDE>1)) { continue; }
        patients[m].state=info->weeks;first++;
    }
    for (week=0;week<SICKWEEKS;week++) {
        for (n=0;n<patient_count;n++) { push[n]=0; }
        for (m=0,now=0;m<patient_count;m++) {
            if (patients[m].state<=0) { continue; }
            now++;total=0;
            for (n=0;n<patient_count;n++) { if (n!=m) { total+=sick_near(&patients[n],&patients[m],info->way); } }
            for (n=0;n<patient_count;n++) {
                if (n==m||patients[n].state) { continue; }
                odds=sick_near(&patients[n],&patients[m],info->way)*info->gives*(force?13:10)*100/(bigger(total,1)*info->weeks);
                if (patients[n].lot!=patients[m].lot) { odds=odds*(patients[n].sort||patients[m].sort?road:shut)/100; }
                push[n]+=odds;
                if (week<4&&rand_range(1,10000)<=odds) { patients[m].gave++; }
            }
        }
        sick.weeks[week]=now;
        if (!now) { break; }
        for (n=0;n<patient_count;n++) {
            struct patient *p=&patients[n];
            if (p->state>0&&--p->state==0) {
                p->state=-1;cases++;p->who->immune|=1<<kind;
                /* small kids and old people have it worst. At your place somebody sits up with them */
                odds=info->death*(year-p->who->born<4||year-p->who->born>60?15:10)/10*(force&&kind==SICKFLU?9:1);
                if (p->sort) { home++;odds/=p->sort==4?2:4;if (p->sort==1) { odds=0; } if (p->sort==3&&!p->young) { odds/=2; } }
                if (rand_range(1,1000)<=odds) { p->state=-2;dead++;home_dead+=p->sort!=0; }
                if (!p->sort) { sick.house[p->lot]=bigger(sick.house[p->lot],p->state==-2?3:2); }
                if (p->sort&&p->state!=-2) { p->who->illness=info->illness;p->who->sick_until=year; }
            } else if (!p->state&&rand_range(1,10000)<=push[n]*p->danger/100) { p->state=info->weeks+1; }
        }
    }
    for (n=0;n<patient_count;n++) { if (patients[n].gave) { sick.spread+=patients[n].gave;firsts++; } }
    sick.spread=sick.spread*10/bigger(firsts,1);
    if (home) { sick.home=home_dead?3:2; }
    /* the book of it */
    if (sick.count==SICKLOG) { for (n=1;n<SICKLOG;n++) { sick.log[n-1]=sick.log[n]; } sick.count--; }
    sick.log[sick.count].year=year;sick.log[sick.count].kind=kind;sick.log[sick.count].by=by;sick.log[sick.count].cases=cases;sick.log[sick.count].dead=dead;sick.log[sick.count++].home=home;
    copy_string(text,info->name);text_add(text," came ");text_add(text,sick_by(by));text_add(text,". ");text_add_int(text,cases);text_add(text,cases==1?" person had it":" people had it");
    if (dead) { text_add(text," and ");text_add_int(text,dead);text_add(text," died."); } else { text_add(text," and everybody lived."); }
    town_log(year,info->color,text);
    if (g!=NULL) {
        who[0]='\0';
        for (n=0;n<patient_count;n++) {
            struct patient *p=&patients[n];
            if (!p->sort||p->who->illness!=info->illness||p->who->sick_until!=year||p->state==-2||said>=4) { continue; }
            if (said++) { text_add(who,", "); }
            if (p->sort==1) { text_add(who,"you"); } else if (p->sort==2) { text_add(who,local_name(p->spot)); }
            else if (p->sort==3) { text_add(who,kid_names[labor.kids[p->spot].name]); } else { add_hand_name(who,roster.people[p->spot].id); }
        }
        if (said) { text_add(text," At your place it got ");text_add(text,who);text_add(text,home>said?" and more.":"."); }
        else { text_add(text,home?"":" It never got to your farm."); }
        remember_home(text,dead?ORANGE:info->color);
    }
    for (n=0;n<patient_count;n++) {
        if (patients[n].state==-2&&!patients[n].sort&&town.who[patients[n].spot].used) {
            copy_string(who," died of ");text_add(who,info->died);text_add(who,".");resident_dies(patients[n].spot,year,who);
        }
    }
    if (g!=NULL) { sick_home_deaths(g,kind,ans); }
}

/* everybody at your place drinks it too */
void home_wells_year(struct game* g) {
    int n,level=home_water(WATERLEAD);
    find_patients(g->year,1);
    for (n=0;n<patient_count;n++) {
        struct patient *p=&patients[n];
        if (!p->sort) { continue; }
        lead_year(p->who,level,g->year);
        if (p->who->lead>=LEADSHAKES&&!is_sick(p->who,g->year+1)&&rand_range(1,100)<=20) { p->who->illness=ILLLEAD;p->who->sick_until=g->year+illness_table[ILLLEAD].years; }
    }
}

#endif
