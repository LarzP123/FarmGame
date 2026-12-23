#ifndef TOWNLIFE
#define TOWNLIFE

/*
A year in the lives of the people in residents.c, and the things that happen between them and you.
Everything worth telling goes in the town's own book, so it doesn't push your own history out.
*/

int wait_for_pick(const char* prompt,int option_count,int* ans);
void portrait(int x,int y,int s,const struct person* p,int year,int bond);
void portrait_stand(int mid,int floor,int s,int most,const struct person* p,int year,int bond);
void portrait_tall(int x,int y,int s,const struct person* p,int year,int bond);

/* ─── the town's book ───────────────────────────────────────────── */

struct town_line* town_line_at(int n) { return &town.log[(town.log_first+n)%TOWNLOG]; }

void town_log(int year,unsigned int color,const char* text) {
    struct town_line *line;
    int n;
    if (town.log_count==TOWNLOG) { town.log_first=(town.log_first+1)%TOWNLOG;town.log_count--; }
    line=town_line_at(town.log_count++);
    line->year=year;line->color=color;
    for (n=0;text[n]&&n<TOWNLOGLEN-1;n++) { line->text[n]=text[n]; }
    line->text[n]='\0';
}

/* "@ called #'s hog ugly." @ is the first person and # is the second */
void town_story(char* text,const char* story,int a,int b) {
    for (;*story;story++) {
        if (*story=='@') { add_resident(text,a); }
        else if (*story=='#') { add_resident(text,b); }
        else { text_add_char(text,*story); }
    }
}
void town_tell(int year,unsigned int color,const char* story,int a,int b) {
    char text[300];
    text[0]='\0';town_story(text,story,a,b);
    town_log(year,color,text);
}

/* Begin comma spacing override so lots of rows fit on a line */
#define FEUDS 12
const char* feud_stories[FEUDS]={
    "@ called #'s prize hog ugly. They aren't speaking.",
    "@ and # both say the same fence is theirs.",
    "@ sold # a blind horse. It keeps walking into the church.",
    "@ sat in #'s pew. On purpose.",
    "@ laughed at #'s singing during the funeral.",
    "@ says # waters down the milk. # says @ waters down the truth.",
    "@ and # bet on a frog race and both frogs left.",
    "@ borrowed #'s ladder three years ago. It came up at supper.",
    "@ cut down #'s apple tree by accident. It took four hours.",
    "@ told everybody what # paid for that hat.",
    "@ and # argued about who shot the bear. The bear is fine.",
    "@ named a donkey after #."
};
#define FIGHTS 12
const char* fight_stories[FIGHTS]={
    "@ painted #'s cow blue.",
    "@ let #'s chickens out at midnight.",
    "@ and # fought behind the church. Both say they won.",
    "#'s haystack burned down. @ says it was lightning.",
    "@ put # in a poem. It isn't a nice poem.",
    "@ dug a ditch so the creek goes around #'s field.",
    "@ and # threw pies until there weren't any pies.",
    "@ taught a crow to say something about #.",
    "@ bought the lot next to # and put pigs on it.",
    "@ and # raced wagons down Main Street. The bakery is closed.",
    "@ nailed #'s door shut. # was on the porch.",
    "@ and # split the church down the middle with a chalk line."
};
#define PALS 8
const char* pal_stories[PALS]={
    "@ and # started a band. One of them can play.",
    "@ pulled # out of the river. # won't stop bringing over jam.",
    "@ and # built a boat in the barn. It doesn't fit through the door.",
    "@ and # go fishing every Saturday and come back with no fish.",
    "@ taught # to read. # is reading everything out loud now.",
    "@ sat up all night with #'s sick cow. The cow is fine.",
    "@ and # are digging for treasure. They have a map a stranger drew.",
    "@ and # won the three-legged race and haven't untied themselves."
};
#define ODDITIES 24
const char* odd_stories[ODDITIES]={
    "@ built a flying machine. It was a barn roof with hopes.",
    "@ grew a pumpkin the size of a calf.",
    "@ saw a light in the sky and won't talk about anything else.",
    "@ lost a bet and wore a barrel to church.",
    "@ taught a pig to count to four.",
    "@ found gold in the creek. It was a button.",
    "@ opened a hotel for cats.",
    "@ is writing a book about fence posts.",
    "@ went west to get rich and came back in two weeks.",
    "@ ate 31 pies at the fair.",
    "@ got hit by lightning and feels great.",
    "@ dug a well and hit another well.",
    "@ says the mill is haunted. The miller says it's just him.",
    "@ carved a statue of the President. It looks like a duck.",
    "@ married off three chickens in a real ceremony.",
    "@ sold the same mule to four people.",
    "@ hasn't said a word since spring, and says it's going well.",
    "@ walked to the next county backwards.",
    "@ caught a catfish with a wedding ring in it. Nobody's saying whose.",
    "@ invented a chair that rocks sideways.",
    "@ won a clock at cards and doesn't know how to make it stop.",
    "@ planted buttons. They're still waiting.",
    "@ rang the church bell at 3 in the morning to say they'd found their shoe.",
    "@ wrestled a bear at the fair. The bear got tired."
};
/* End comma spacing override */

void soul_start(int i,int year);
void soul_undo(int i);
void soul_gone(int i);
void soul_married(int a,int b,int year);
void soul_inherit(int i);
void souls_year(int year);
void world_start(int year);

int near_move(int people);
void moved_to(int i,int place);
void moved_from(int i,int place);
void add_near(char* text,int name);

/* ─── who's who ─────────────────────────────────────────────────── */

int town_count() { int n,count=0;for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used; } return count; }
int free_spot() { int n;for (n=0;n<TOWNSPOTS;n++) { if (!town.who[n].used) { return n; } } return NOBODY; }

/* somebody grown up, picked at random. men: 1 only men, 2 only women, 0 anybody. never is somebody it can't be */
int pick_resident(int year,int men,int never) {
    int n,count=0,list[TOWNSPOTS];
    for (n=0;n<TOWNSPOTS;n++) {
        if (!town.who[n].used||n==never||resident_age(n,year)<18) { continue; }
        if ((men==1&&town.who[n].person.female)||(men==2&&!town.who[n].person.female)) { continue; }
        list[count++]=n;
    }
    return count?list[rand_range(0,count-1)]:NOBODY;
}

int new_resident(int year,int age,int female,int family) {
    struct resident *r;
    int i=free_spot(),n,clash;
    if (i==NOBODY) { return i; }
    r=&town.who[i];
    mem_set(r,0,sizeof(*r));
    new_neighbor(&r->person,year-age,female,kind_origin(family_kind(family)));
    r->used=1;r->family=family;
    do {
        r->name=rand_range(0,(kind_men[r->person.origin][0]!=NULL?KINDNAMES:TOWNNAMES)-1);clash=0;
        for (n=0;n<TOWNSPOTS;n++) { clash+=n!=i&&town.who[n].used&&town.who[n].family==family&&town.who[n].name==r->name&&town.who[n].person.female==female; }
    } while (clash>1);
    r->spouse=r->father=r->mother=r->foe=r->pal=NOBODY;
    r->bond=1;r->money=rand_range(5,40);r->party=rand_range(0,PARTIES-1);
    soul_start(i,year);
    return i;
}

/* whoever the town is shortest on, next to how many of them live around here */
int short_kind() {
    int n,k,best=KINDENGLISH,total=0,people=0,here[KINDS],gap,most=-1000;
    for (k=0;k<KINDS;k++) { here[k]=0;total+=kind_weight(k); }
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { here[origin_kind(town.who[n].person.origin)]++;people++; } }
    for (k=0;k<KINDS;k++) {
        if (!kind_weight(k)) { continue; }
        gap=kind_weight(k)*(people+2)*10/bigger(total,1)-here[k]*10;
        if (gap>most) { most=gap;best=k; }
    }
    return best;
}

void resident_gone(int i) {
    int n;
    soul_gone(i);
    town.who[i].used=0;
    if (town.mayor==i) { town.mayor=NOBODY; }
    for (n=0;n<COUNCIL;n++) { if (town.council[n]==i) { town.council[n]=NOBODY; } }
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *r=&town.who[n];
        if (r->spouse==i) { r->spouse=NOBODY; }
        if (r->father==i) { r->father=NOBODY; }
        if (r->mother==i) { r->mother=NOBODY; }
        if (r->foe==i) { r->foe=NOBODY; }
        if (r->pal==i) { r->pal=NOBODY; }
    }
}

/* a family whose old neighbors have mostly moved on goes after them, kids and all. Nobody you're close to leaves */
void family_leaves(int year) {
    int n,k,gap[KINDS],total=0,people=0,man=NOBODY;
    for (k=0;k<KINDS;k++) { gap[k]=0;total+=kind_weight(k); }
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { gap[origin_kind(town.who[n].person.origin)]++;people++; } }
    for (k=0;k<KINDS;k++) { gap[k]=gap[k]*10-kind_weight(k)*people*10/bigger(total,1); }
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *r=&town.who[n];
        if (!r->used||r->person.female||r->spouse==NOBODY||r->bond>=3||n==town.mayor||r->spouse==town.mayor||town.who[r->spouse].bond>=3||r->owes) { continue; }
        k=origin_kind(r->person.origin);
        if (gap[k]>=25&&(man==NOBODY||gap[k]>gap[origin_kind(town.who[man].person.origin)])) { man=n; }
    }
    if (man==NOBODY) { return; }
    n=town.who[man].spouse;
    k=near_move(2);
    if (k>0) {
        char text[200];
        text[0]='\0';town_story(text,"@ and # sold the house and went to live by their cousins in ",man,n);add_near(text,world.near[k].name);text_add(text,".");town_log(year,GRAY,text);
        moved_to(man,k);moved_to(n,k);
    } else { town_tell(year,GRAY,"@ and # sold the house and went to live by their cousins.",man,n); }
    for (k=0;k<TOWNSPOTS;k++) { if (town.who[k].used&&resident_age(k,year)<18&&(town.who[k].father==man||town.who[k].mother==n)) { resident_gone(k); } }
    resident_gone(n);resident_gone(man);
}

/* a family name nobody has, if there is one */
int new_family(int kind) {
    int n,tries,family=0,first=kind==KINDENGLISH?0:ENGLISHSURNAMES+(kind-1)*KINDNAMES;
    for (tries=0;tries<40;tries++) {
        family=first+rand_range(0,(kind==KINDENGLISH?ENGLISHSURNAMES:KINDNAMES)-1);
        for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].family==family) { break; } }
        if (n==TOWNSPOTS) { return family; }
    }
    return family;
}

void marry_residents(int a,int b) {
    int man=town.who[a].person.female?b:a,woman=man==a?b:a;
    town.who[a].spouse=b;town.who[b].spouse=a;
    if (town.who[woman].foe==man) { town.who[woman].foe=NOBODY; }
    if (town.who[man].foe==woman) { town.who[man].foe=NOBODY; }
    town.who[woman].family=town.who[man].family;
    soul_married(man,woman,world.now);
}

/* from one of the other towns, or from back east */
void came_from(int man,int woman,int tell,int year) {
    int from=near_move(-2);
    char text[200];
    if (from>0) {
        moved_from(man,from);moved_from(woman,from);
        if (tell) { text[0]='\0';town_story(text,"@ and # came from ",man,woman);add_near(text,world.near[from].name);text_add(text," with one wagon and a lot of pans.");town_log(year,CYAN,text); }
    } else if (tell) { town_tell(year,CYAN,"@ and # came to town with one wagon and a lot of pans.",man,woman); }
}
/* a couple moves to town */
void new_couple(int year,int tell) {
    int family=new_family(short_kind()),man=new_resident(year,rand_range(20,38),0,family),woman=new_resident(year,rand_range(19,34),1,family);
    if (man==NOBODY||woman==NOBODY) { if (man!=NOBODY) { soul_undo(man);town.who[man].used=0; } return; }
    marry_residents(man,woman);
    came_from(man,woman,tell,year);
}

/* brothers and sisters, or a parent and a kid */
int close_kin(int a,int b) {
    const struct resident *p=&town.who[a],*q=&town.who[b];
    return p->father==b||p->mother==b||q->father==a||q->mother==a||(p->father!=NOBODY&&p->father==q->father)||(p->mother!=NOBODY&&p->mother==q->mother);
}

int job_closed(int job);
void town_jobs(int year) {
    int n,job,holder[WORKCOUNT],pick;
    for (job=0;job<WORKCOUNT;job++) { holder[job]=NOBODY; }
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *r=&town.who[n];
        if (!r->used) { continue; }
        if (resident_age(n,year)>=72&&r->job!=WORKHOME&&r->job!=WORKJUDGE) { r->job=WORKHOME; }
        holder[r->job]=n;
    }
    for (job=1;job<WORKCOUNT;job++) {
        if (!work_table[job].one||holder[job]!=NOBODY||job_closed(job)) { continue; }
        /* whoever is home first, or a farmer who's tired of it. Kids of the trade would be nice but they never want it */
        for (pick=0;pick<12;pick++) {
            n=pick_resident(year,work_table[job].women&&rand_range(0,2)==0?0:1,NOBODY);
            if (n==NOBODY||resident_age(n,year)>60||work_table[town.who[n].job].one) { continue; }
            town.who[n].job=job;
            if (rand_range(0,1)) { town.who[n].party=work_table[job].party; }
            break;
        }
    }
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *r=&town.who[n];
        if (!r->used||r->job!=WORKHOME||resident_age(n,year)<18||resident_age(n,year)>=72) { continue; }
        if (r->person.female) { if (rand_range(1,100)<=6) { r->job=WORKFARMER; } }
        else { job=rand_range(1,10);r->job=job<=6?WORKFARMER:job<=8?WORKCARPENTER:job==9?WORKHUNTER:WORKGAMBLER; }
    }
}

/* one resident dies. why goes after their name */
void resident_dies(int i,int year,const char* why) {
    char text[300];
    text[0]='\0';add_resident(text,i);text_add(text,why);text_add(text," Age ");text_add_int(text,resident_age(i,year));text_add(text,".");
    town_log(year,GRAY,text);
    world.fate=FATEDEAD;world.now=year;
    party_town(PARTYFUNERAL,i,NOBODY,year,name_has(why,"cholera")?CAUSECHOLERA:name_has(why,"flu")?CAUSEFLU:name_has(why,"consumption")?CAUSELUNGS:name_has(why,"fever")||name_has(why,"smallpox")||name_has(why,"measles")||name_has(why,"typhoid")||name_has(why,"strangles")?CAUSEFEVER:name_has(why,"water")?CAUSELEAD:name_has(why,"sleep")?CAUSEAGE:name_has(why,"hill")?CAUSEGUN:CAUSEACCIDENT);
    resident_gone(i);
}

/* a baby for somebody in town. twin is the one who came first. NOBODY if it doesn't live */
int town_baby(int n,int year,int twin) {
    struct resident *mom=&town.who[n],*kid;
    const struct person *father=&town.who[mom->spouse].person;
    int i=new_resident(year,0,rand_range(0,1),mom->family);
    if (i==NOBODY) { return i; }
    kid=&town.who[i];
    inherit_person(&kid->person,father,&mom->person,year,kid->person.female);
    if (twin!=NOBODY&&town.who[twin].person.female==kid->person.female&&rand_range(1,3)==1) { kid->person=town.who[twin].person; }
    kid->person.origin=father->origin; /* they go by their father's name, and dress like him */
    kid->father=mom->spouse;kid->mother=n;kid->money=0;
    kid->party=rand_range(1,100)<=70?town.who[rand_range(0,1)?n:mom->spouse].party:rand_range(0,PARTIES-1);
    if (pregnancy_loss(&mom->person,&kid->person)) { soul_undo(i);resident_gone(i);return NOBODY; }
    soul_inherit(i);
    return i;
}

void town_births(int year) {
    int n,i,age,chance,twin;
    struct resident *mom;
    for (n=0;n<TOWNSPOTS;n++) {
        mom=&town.who[n];age=resident_age(n,year);
        if (!mom->used||!mom->person.female||mom->spouse==NOBODY||age<18||age>43) { continue; }
        chance=town_count()<32?20:town_count()<38?11:4;
        if (town_count()>=TOWNSPOTS-1||rand_range(1,100)>chance*big_family(&mom->person)/100) { continue; }
        i=town_baby(n,year,NOBODY);
        if (i==NOBODY) { town_tell(year,GRAY,"@ and # lost a baby. The whole town brought soup.",n,mom->spouse);continue; }
        if (rand_range(1,1000)<=twin_odds(&mom->person)) { twin=town_baby(n,year,i); } else { twin=NOBODY; }
        if (twin!=NOBODY) { town_tell(year,GREEN,"@ and # are twins. The preacher had to do it twice.",i,twin); }
        else { town_tell(year,GREEN,"@ was born. # is telling everybody.",i,mom->spouse); }
    }
}

void town_weddings(int year) {
    int tries,a,b;
    for (tries=0;tries<10;tries++) {
        a=pick_resident(year,1,NOBODY);b=pick_resident(year,2,NOBODY);
        if (a==NOBODY||b==NOBODY||town.who[a].spouse!=NOBODY||town.who[b].spouse!=NOBODY||close_kin(a,b)) { continue; }
        if (abs_val(resident_age(a,year)-resident_age(b,year))>14||resident_age(b,year)>55||rand_range(1,100)>keep_between(55+(world.feel[a][b]+world.feel[b][a])/4,15,95)) { continue; }
        if (town.who[a].person.origin!=town.who[b].person.origin&&rand_range(1,100)<=60) { continue; } /* most people marry somebody from their own church */
        if (town.who[a].foe!=NOBODY&&town.who[town.who[a].foe].family==town.who[b].family) {
            town_tell(year,GOLD,"@ and # got married, and both families came to the church with rocks. Nobody threw one.",a,b);
            town.who[town.who[a].foe].foe=NOBODY;town.who[a].foe=NOBODY;
        } else { town_tell(year,GOLD,"@ and # got married. The cake fell over.",a,b); }
        party_town(PARTYWEDDING,a,b,year,0);
        marry_residents(a,b);
    }
}

void start_feud(int a,int b,int year) {
    if (a==NOBODY||b==NOBODY||a==b||town.who[a].foe!=NOBODY||town.who[b].foe!=NOBODY||town.who[a].spouse==b) { return; }
    town.who[a].foe=b;town.who[b].foe=a;
    if (town.who[a].pal==b) { town.who[a].pal=NOBODY; }
    if (town.who[b].pal==a) { town.who[b].pal=NOBODY; }
    town_tell(year,ORANGE,feud_stories[rand_range(0,FEUDS-1)],a,b);
}

/* out of two people, the one with the shorter fuse */
int pick_hothead(int year) {
    int a=pick_resident(year,0,NOBODY),b=pick_resident(year,0,NOBODY);
    if (a==NOBODY||b==NOBODY) { return a; }
    return hidden_sum(&town.who[b].person,HIDTEMPER)>hidden_sum(&town.who[a].person,HIDTEMPER)?b:a;
}

void town_feuds(int year) {
    int a,b,roll;
    if (rand_range(1,100)<=(law_on(LAWWATCH)?16:26)) { start_feud(pick_hothead(year),pick_hothead(year),year); }
    for (a=0;a<TOWNSPOTS;a++) {
        b=town.who[a].used?town.who[a].foe:NOBODY;
        if (b==NOBODY||b<a) { continue; }
        roll=rand_range(1,100);
        if (roll<=2&&!town.who[a].person.female&&!town.who[b].person.female) {
            /* the stronger one is no better at this. It's all nerves */
            if (rand_range(0,1)) { roll=a;a=b;b=roll; }
            town_tell(year,RED,"@ and # met at dawn by the mill. Only @ came back.",a,b);
            resident_dies(b,year," is buried on the hill.");
            return;
        }
        if (roll<=(law_on(LAWWATCH)?16:26)) { town_tell(year,ORANGE,fight_stories[rand_range(0,FIGHTS-1)],a,b); }
        else if (roll<=44) {
            town_tell(year,GREEN,"@ and # shook hands. The preacher cried.",a,b);
            town.who[a].foe=town.who[b].foe=NOBODY;
        }
    }
}

#include "soulyear.c"

/* everybody's year. This runs in the years before you came and when you're just watching too */
void town_life_year(int year) {
    int n,a,b;
    world.now=year;
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *r=&town.who[n];
        if (!r->used) { continue; }
        r->money=bigger(r->money+work_table[r->job].pay+rand_range(-3,3)-(resident_age(n,year)<18?0:1),0);
        if (r->job==WORKGAMBLER) { r->money=bigger(r->money+rand_range(-9,10),0); }
        if (final_year_of_life(&r->person,year)) { resident_dies(n,year," passed away in their sleep."); }
        else if (resident_age(n,year)>=15&&rand_range(1,10000)<=35*catches(&r->person,HIDLUNGS)/100) { resident_dies(n,year," died of consumption."); }
        else if (rand_range(1,1000)<=bigger(5+born_sick(&r->person)/2,1)) { resident_dies(n,year,resident_age(n,year)<12?" died of a fever.":world.land.river?" went through the ice on the river.":" went through the ice on the pond."); }
        else if (resident_age(n,year)>=20&&r->spouse==NOBODY&&r->bond<3&&n!=town.mayor&&rand_range(1,300)<=2*hidden_sum(&r->person,HIDROAM)) {
            a=near_move(1);
            if (a>0) { moved_to(n,a);resident_gone(n); }
            else { town_tell(year,GRAY,"@ packed up and went west.",n,NOBODY);resident_gone(n); }
        }
    }
    town_weddings(year);town_births(year);
    if (rand_range(1,100)<=30) { family_leaves(year); }
    if (town_count()<38&&rand_range(1,100)<=14) { new_couple(year,1); }
    while (town_count()<30) { new_couple(year,town_count()<28||rand_range(0,1)); }
    town_jobs(year);
    town_feuds(year);
    souls_year(year);
    if (rand_range(1,100)<=30) {
        a=pick_resident(year,0,NOBODY);b=pick_resident(year,0,a);
        if (b!=NOBODY&&town.who[a].foe!=b&&town.who[a].pal==NOBODY&&town.who[b].pal==NOBODY) {
            town.who[a].pal=b;town.who[b].pal=a;
            town_tell(year,CYAN,pal_stories[rand_range(0,PALS-1)],a,b);
        }
    }
    if (rand_range(1,100)<=55) { a=pick_resident(year,0,NOBODY);town_tell(year,WHITE,odd_stories[rand_range(0,ODDITIES-1)],a,NOBODY); }
}

/* the first families, 50 years before you */
void town_start(int year) {
    int n;
    mem_set(&town,0,sizeof(town));
    world_start(year);
    town.mayor=NOBODY;town.standing=30;
    for (n=0;n<COUNCIL;n++) { town.council[n]=NOBODY; }
    town_log(year,GOLD,"Nine wagons stopped here because the first one broke. That was the town.");
    for (n=0;n<11;n++) { new_couple(year,0); }
    town_jobs(year);
}

void standing_add(int change) { town.standing=keep_between(town.standing+change,0,100); }
void bond_add(int i,int change) { if (i>=0) { town.who[i].bond=keep_between(town.who[i].bond+change,0,5); } }

/* ─── things that happen to you ─────────────────────────────────── */

const char* hair_words[5]={ "yellow hair","red hair","light brown hair","dark brown hair","black hair" };

void town_event(struct event_info* e,const char* name,unsigned int color) { labor_event(e,name,color); }

/* somebody took your things. Three people could have, and somebody saw their hair or something else about them */
void town_thief(struct game* g,int* ans) {
    int who[3],n,m,thief,pick,clue,kind,tries,right,lost=bigger(1,town_dollars(4)),y=UITOP;
    char text[400],line[80];
    for (tries=0;tries<60;tries++) {
        who[0]=pick_resident(g->year,1,NOBODY);who[1]=pick_resident(g->year,1,who[0]);who[2]=pick_resident(g->year,1,who[0]);
        if (who[0]==NOBODY||who[1]==NOBODY||who[2]==NOBODY||who[1]==who[2]) { continue; }
        thief=rand_range(0,2);kind=rand_range(0,1);
        clue=kind?eye_color(&town.who[who[thief]].person):hair_color(&town.who[who[thief]].person);
        right=1;
        for (m=0;m<3;m++) {
            if (resident_age(who[m],g->year)>=62) { right=0; }
            if (m!=thief&&(kind?eye_color(&town.who[who[m]].person):hair_color(&town.who[who[m]].person))==clue) { right=0; }
        }
        if (right) { break; }
    }
    if (tries==60||g->money<lost) { return; }
    outcome_show(ans);
    g->money-=lost;book_add("Stolen",-lost);
    text[0]='\0';text_add(text,"Somebody took $");text_add_int(text,lost);text_add(text," and a good ham from your kitchen. Your neighbor saw a man with ");
    text_add(text,kind?(clue==0?"blue eyes":clue==1?"green eyes":clue==2?"hazel eyes":"brown eyes"):hair_words[clue]);
    text_add(text," climb out the window. The sheriff has three men on the porch. Look at their faces. Who did it?");
    gui_basic_utils(g->money,g->year);
    print_text("\n*** Who took the ham? ***\n");print_text(text);print_text("\n");
    if (gfx_present()) {
        ui_screen("Who took the ham?",ORANGE);
        y=gfx_draw_wrapped(UILEFT,UITOP+4,90,text,WHITE);
    }
    for (n=0;n<3;n++) {
        const struct person *p=&town.who[who[n]].person;
        line[0]='\0';add_resident(line,who[n]);
        print_int(n+1);print_text("-");print_text(line);print_text(", ");print_text(hair_words[hair_color(p)]);print_text("\n");
        if (gfx_present()) {
            gfx_rect_fill(UILEFT+n*250,y+20,234,200,NAVY);gfx_rect(UILEFT+n*250,y+20,234,200,WHITE);
            portrait_tall(UILEFT+n*250+49,y+36,8,p,g->year,1);
            add_hitbox(UILEFT+n*250,y+20,234,200,n+1);
            add_button(UILEFT+n*250,y+230,234,32,line,n+1,0,0);
        }
    }
    print_text("4-Let it go\n");
    if (gfx_present()) { add_button(UILEFT,y+282,234,32,"Let it go",4,0,0); }
    pick=wait_for_pick("Who did it? ",4,ans);*ans=0;
    if (pick==4) { remember_home("You let the ham go. Somebody in town eats well.",GRAY);return; }
    text[0]='\0';
    if (pick-1==thief) {
        town_story(text,"It was @. He paid you back double and the sheriff made him sing in church.",who[thief],NOBODY);
        g->money+=lost*2;book_add("Paid back",lost*2);standing_add(6);bond_add(who[thief],-1);
        remember_home(text,GREEN);town_log(g->year,ORANGE,text);
    } else {
        town_story(text,"It wasn't @. He was at the dentist and he has the tooth. The town thinks less of you.",who[pick-1],NOBODY);
        standing_add(-8);bond_add(who[pick-1],-2);remember_home(text,RED);
    }
}

void pay_town(struct game* g,int amount,const char* what) {
    g->money-=amount;town_pay(JOBSHOPKEEPERS,amount);book_add(what,-amount);
}

/* one of the people in town has something to do with you this year */
void town_visits(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","","","" };
    char text[EVENTTEXTLEN],money[60],more[60],line[300];
    int a=pick_resident(g->year,0,NOBODY),b,pick,cost,n;
    struct resident *r;
    if (a==NOBODY) { return; }
    r=&town.who[a];text[0]='\0';money[0]='\0';more[0]='\0';line[0]='\0';
    switch (rand_range(0,13)) {
        case 0: case 1: { /* pick a side */
            for (n=0;n<TOWNSPOTS&&town.who[a].foe==NOBODY;n++) { a=(a+1)%TOWNSPOTS;while (!town.who[a].used) { a=(a+1)%TOWNSPOTS; } }
            b=town.who[a].foe;
            if (b==NOBODY) { return; }
            town_event(&e,"Pick a side",ORANGE);
            town_story(text,"@ and # are fighting again. They both came to your porch, and they both want you to say who's right.",a,b);
            add_resident(money,a);add_resident(more,b);
            options[0]=money;options[1]=more;options[2]="Tell them both to go home";options[3]="Make them shake hands";
            pick=show_event(&e,text,options,4,ans);
            if (pick==1||pick==2) {
                if (pick==2) { n=a;a=b;b=n; }
                bond_add(a,2);bond_add(b,-2);
                town_story(line,"You sided with @. # won't wave at you anymore.",a,b);
            } else if (pick==4&&rand_range(1,100)<=30+town.standing/2) {
                town.who[a].foe=town.who[b].foe=NOBODY;bond_add(a,1);bond_add(b,1);standing_add(8);
                town_story(line,"It worked. @ and # shook hands on your porch and stayed for supper.",a,b);town_log(g->year,GREEN,line);
            } else if (pick==4) { standing_add(-2);town_story(line,"@ shook hands with # and then didn't let go. It took four people.",a,b); }
            else { town_story(line,"They went home mad at each other and a little mad at you.",a,b); }
            remember_home(line,GOLD);return;
        }
        case 2: case 3: { /* barn raising */
            cost=bigger(1,town_dollars(4));
            town_event(&e,"A barn to raise",GOLD);
            town_story(text,"@'s barn fell down. It was a quiet night. Everybody is putting it back up on Saturday.",a,NOBODY);
            text_add(money,"Send $");text_add_int(money,cost);text_add(money," for nails");
            options[0]="Help all day (-3% harvest)";options[1]=money;options[2]="Stay home";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { labor.bonus-=3;bond_add(a,2);standing_add(7);remember_home("The barn went up by sundown. You got the good end of the ham.",GREEN); }
            else if (pick==2&&g->money>=cost) { pay_town(g,cost,"Nails for a barn");bond_add(a,1);standing_add(3);remember_home("They named a beam after you.",GREEN); }
            else { standing_add(-3);remember_home("Everybody asked where you were.",ORANGE); }
            return;
        }
        case 4: case 5: { /* a loan */
            cost=bigger(3,town_dollars(rand_range(6,16)));
            if (r->owes||g->money<cost) { return; }
            town_event(&e,"A neighbor needs money",YELLOW);
            town_story(text,"@ stands there with a hat in both hands. ",a,NOBODY);
            text_add(text,"They need $");text_add_int(text,cost);text_add(text," and say you'll get $");text_add_int(text,cost*6/5+1);text_add(text," back in two years. ");
            text_add(text,r->money>=30?"They have a good roof and pay the store on time.":r->money>=12?"They get by, most years.":"They're wearing one boot.");
            options[0]="Lend it";options[1]="Give them half and call it a gift";options[2]="Say no";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { g->money-=cost;town_pay(JOBFARMHANDS,cost);book_add("Lent to a neighbor",-cost);r->owes=cost;r->due=g->year+2;bond_add(a,1);remember_home("You shook on it. They pay you back in two years, if they can.",GOLD); }
            else if (pick==2) { pay_town(g,cost/2,"A gift");bond_add(a,2);standing_add(4);remember_home("They cried a little. So did you, but there was dust.",GREEN); }
            else { bond_add(a,-1);remember_home("They said they understood. They walked home slowly so you'd see.",ORANGE); }
            return;
        }
        case 6: { /* the fence */
            cost=bigger(1,town_dollars(3));
            town_event(&e,"Your fence",ORANGE);
            town_story(text,"@ measured, and says your fence is two feet over on their side. They measured with their own feet.",a,NOBODY);
            text_add(money,"Move it $");text_add_int(money,cost);
            options[0]=money;options[1]="Measure it again together";options[2]="Settle it with your fists";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1&&g->money>=cost) { pay_town(g,cost,"Moved a fence");bond_add(a,2);remember_home("You moved it. They brought over a pie with two feet of crust.",GREEN); }
            else if (pick==3) {
                bond_add(a,-2);standing_add(-3);
                if (brawl(TOWNYOU,a)) { remember_home("You won. The fence stays, and the whole town saw it.",GOLD); }
                else { labor.bonus-=3;remember_home("You lost, and then you moved the fence with one good eye. -3% harvest.",RED); }
            } else if (rand_range(1,100)<=45+gene_sum(&life.self,GENEWITS)*6) { bond_add(a,1);remember_home("It was one inch. You both laughed for a while.",GREEN); }
            else { labor.bonus-=1;remember_home("It was three feet. You moved it. -1% harvest.",ORANGE); }
            return;
        }
        case 7: case 8: { /* the pig */
            cost=bigger(1,town_dollars(3));
            town_event(&e,"A pig in the corn",ORANGE);
            town_story(text,"@'s pig got into your corn and brought friends. -2% of the harvest.",a,NOBODY);
            labor.bonus-=2;
            text_add(money,"Ask for $");text_add_int(money,cost);
            options[0]="Laugh about it";options[1]=money;options[2]="Keep the pig";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { bond_add(a,1);standing_add(2);remember_home("You carried the pig home yourself. It didn't want to go.",GREEN); }
            else if (pick==2) { g->money+=cost;town_pay(JOBFARMHANDS,-cost);book_add("Paid for by a pig",cost);bond_add(a,-1);remember_home("They paid, one coin at a time.",GOLD); }
            else { life.meat=smaller(life.meat+7,100);bond_add(a,-3);standing_add(-4);remember_home("You had pork all winter. 7 portions of meat. They know.",ORANGE);if (r->bond==0&&rand_range(0,1)) { town_tell(g->year,ORANGE,"@ hasn't forgiven # about the pig.",a,TOWNYOU); } }
            return;
        }
        case 9: { town_thief(g,ans);return; }
        case 10: { /* a house fire */
            cost=bigger(1,town_dollars(6));
            town_event(&e,"Fire on the hill",RED);
            town_story(text,"@'s house burned down. Everybody got out, and so did the piano somehow.",a,NOBODY);
            text_add(money,"Give $");text_add_int(money,cost);
            options[0]="Let them stay with you";options[1]=money;options[2]="Say you're sorry to hear it";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { bond_add(a,3);standing_add(10);labor.bonus+=2;remember_home("They stayed until the new house was done and helped in the field. +2% harvest.",GREEN); }
            else if (pick==2&&g->money>=cost) { pay_town(g,cost,"Helped after a fire");bond_add(a,2);standing_add(6);remember_home("It bought a door and most of a roof.",GREEN); }
            else { standing_add(-2);remember_home("They said thanks, in a way.",GRAY); }
            return;
        }
        case 11: { /* the paper */
            for (a=0;a<TOWNSPOTS&&(!town.who[a].used||town.who[a].job!=WORKEDITOR);a++) { }
            if (a==TOWNSPOTS) { return; }
            town_event(&e,"The paper wants a word",CYAN);
            town_story(text,"@ runs the newspaper and there's half a page empty. What should it say about you?",a,NOBODY);
            options[0]="Brag";options[1]="Tell a joke about yourself";options[2]="Talk about your neighbors";
            pick=show_event(&e,text,options,3,ans);
            bond_add(a,1);
            if (pick==1) { n=rand_range(1,100)<=40+gene_sum(&life.self,GENEWITS)*5;standing_add(n?10:-7);remember_home(n?"FARMER IS PRETTY GREAT, SAYS FARMER. People liked it.":"They printed all of it. All of it.",n?GREEN:RED); }
            else if (pick==2) { standing_add(5);remember_home("People read it out loud at the store. In a good way.",GREEN); }
            else { b=pick_resident(g->year,0,a);bond_add(b,-2);standing_add(2);town_story(line,"@ read what you said and folded the paper very small.",b,NOBODY);remember_home(line,ORANGE); }
            return;
        }
        case 12: { /* the preacher */
            for (a=0;a<TOWNSPOTS&&(!town.who[a].used||town.who[a].job!=WORKPREACHER);a++) { }
            if (a==TOWNSPOTS) { return; }
            town_event(&e,"The church roof",GOLD);
            cost=bigger(1,town_dollars(5));
            town_story(text,"@ says the church roof leaks on exactly one pew, and it's yours.",a,NOBODY);
            text_add(money,"Pay for the roof $");text_add_int(money,cost);
            options[0]=money;options[1]="Climb up and fix it";options[2]="Change pews";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1&&g->money>=cost) { pay_town(g,cost,"Church roof");standing_add(9);bond_add(a,2);remember_home("Your name is on a small brass plate. It's spelled almost right.",GREEN); }
            else if (pick==2&&rand_range(1,100)<=70) { standing_add(8);bond_add(a,2);labor.bonus-=1;remember_home("Fixed. You can see the whole county from up there. -1% harvest.",GREEN); }
            else if (pick==2) { labor.bonus-=4;standing_add(6);remember_home("You fell through the roof during a wedding. -4% harvest. They invited you to stay.",ORANGE); }
            else { standing_add(-1);remember_home("Now it leaks on somebody else.",GRAY); }
            return;
        }
        default: { /* somebody who can't stand you */
            for (n=0;n<TOWNSPOTS&&(!town.who[a].used||town.who[a].bond>0||resident_age(a,g->year)<18);n++) { a=(a+1)%TOWNSPOTS; }
            if (n==TOWNSPOTS) { return; }
            town_event(&e,"Somebody's mad at you",RED);
            town_story(text,"@ told the whole store what they think of you. It took 20 minutes and there was a drawing.",a,NOBODY);
            options[0]="Bring them supper";options[1]="Draw one back";options[2]="Ignore it";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { bond_add(a,2);standing_add(3);remember_home("They ate it standing up. Then they sat down.",GREEN); }
            else if (pick==2) { n=rand_range(0,1);standing_add(n?4:-5);remember_home(n?"Yours was better. The store hung it up.":"Yours looked like a potato. Everybody agrees.",n?GREEN:RED); }
            else { standing_add(-3);remember_home("The drawing is still up.",ORANGE); }
        }
    }
}

/* neighbors who owe you pay up, or don't */
void town_debts(struct game* g) {
    int n,back;
    char text[300];
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *r=&town.who[n];
        if (!r->used||!r->owes||r->due>g->year) { continue; }
        text[0]='\0';back=r->owes*6/5+1;
        if (rand_range(1,100)<=(r->money>=30?94:r->money>=12?78:52)+r->bond*3) {
            g->money+=back;town_pay(JOBFARMHANDS,-back);book_add("Neighbors paid you back",back);
            add_resident(text,n);text_add(text," paid you back $");text_add_int(text,back);text_add(text,".");
            remember_home(text,GREEN);
        } else { add_resident(text,n);text_add(text," can't pay you back. They left you a goose.");bond_add(n,-1);remember_home(text,ORANGE); }
        r->owes=0;
    }
}

#include "mind.c"
#include "trips.c"
#include "divorce.c"
#include "nearvisits.c"
#include "culturevisits.c"
#include "darkvisits.c"
#include "landvisits.c"
#include "deepvisits.c"
#include "townvisits.c"
#include "soulvisits.c"
#include "tales.c"

void mayor_visitors(struct game* g,int* ans);
void home_wells_year(struct game* g);
void deep_home_year(struct game* g);
void town_year(struct game* g,int* ans) {
    town_debts(g);shop_pay(g);mind_year(g);marriage_year(g);home_wells_year(g);deep_home_year(g);
    if (farmer_age(g->year)>=18&&(world.mind.stress>=70||rand_range(1,100)<=15)&&mind_visit(g,ans)) { outcome_show(ans);return; }
    if (house.married&&life.trust==0&&rand_range(1,100)<=30&&divorce_talk(g,1,ans)) { outcome_show(ans);return; }
    if (town.mayor==TOWNYOU&&rand_range(1,100)<=45) { mayor_visitors(g,ans);outcome_show(ans);return; }
    if (farmer_age(g->year)>=18&&land_visits(g,ans)) { outcome_show(ans);return; }
    if (farmer_age(g->year)>=18&&soul_visits(g,ans)) { outcome_show(ans);return; }
    if (farmer_age(g->year)>=18&&rand_range(1,100)<=50) { town_visits(g,ans);outcome_show(ans); }
}

#endif
