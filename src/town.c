#ifndef TOWN
#define TOWN

#include "labor.c"

/* What the town does every year: friends, crimes, buildings, digging, the woods and the other towns */

/* ═══ you and the town ══════════════════════════════════════════════════ */

/*
A year in the lives of the people in people.c, and the things that happen between them and you.
Everything worth telling goes in the town's own book, so it doesn't push your own history out.
*/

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

int town_maiden=0; /* 1 while somebody's wife gets made, because she had her own last name */
int new_resident(int year,int age,int female,int family) {
    struct resident *r;
    int i=free_spot(),n,clash,tries=0;
    if (i==NOBODY) { return i; }
    r=&town.who[i];
    mem_set(r,0,sizeof(*r));
    want_last=town_maiden?-1:family;new_neighbor(&r->person,year-age,female,kind_origin(family_kind(family)));want_last=-1;
    r->used=1;r->family=family;
    do {
        r->name=rand_range(0,(kind_men[r->person.origin][0]!=NULL?KINDNAMES:TOWNNAMES)-1);clash=0;
        for (n=0;n<TOWNSPOTS;n++) { clash+=n!=i&&town.who[n].used&&town.who[n].family==family&&town.who[n].name==r->name&&town.who[n].person.female==female; }
    } while (clash&&(clash>1||++tries<80));
    line_named(&r->person,first_name(i));
    r->spouse=r->father=r->mother=r->foe=r->pal=NOBODY;
    r->bond=1;r->money=rand_range(5,40);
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
    int family=new_family(short_kind()),man=new_resident(year,rand_range(20,38),0,family),woman;
    town_maiden=1;woman=new_resident(year,rand_range(19,34),1,family);town_maiden=0;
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
            n=pick_resident(year,work_table[job].women&&rand_range(0,2)?2:1,NOBODY);
            if (n==NOBODY||resident_age(n,year)>60||work_table[town.who[n].job].one) { continue; }
            town.who[n].job=job;
            break;
        }
    }
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *r=&town.who[n];
        if (!r->used||r->job!=WORKHOME||resident_age(n,year)<18||resident_age(n,year)>=72) { continue; }
        if (!r->person.female) { job=rand_range(1,10);r->job=job<=6?WORKFARMER:job<=8?WORKCARPENTER:job==9?WORKHUNTER:WORKGAMBLER; }
    }
}

/* one resident dies. why goes after their name */
void resident_dies(int i,int year,const char* why) {
    char text[300];
    text[0]='\0';add_resident(text,i);text_add(text,why);text_add(text," Age ");text_add_int(text,resident_age(i,year));text_add(text,".");
    town_log(year,GRAY,text);
    world.fate=FATEDEAD;world.now=year;line_died(&town.who[i].person,year);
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
    if (twin!=NOBODY&&town.who[twin].person.female==kid->person.female&&rand_range(1,3)==1) { kid->person=town.who[twin].person;line_twin(&kid->person); }
    kid->person.origin=father->origin; /* they go by their father's name, and dress like him */
    kid->father=mom->spouse;kid->mother=n;kid->money=0;line_named(&kid->person,first_name(i));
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

/* ═══ a year inside everybody's head ════════════════════════════════════ */

/*
A year inside everybody's head. They meet, like or can't stand each other, get good at things, get hurt, want things, tell
stories about each other, steal, go on trial (sometimes for what somebody else did), start clubs and walk out of them, and
once in a while somebody locks the barn and makes something with a name. It starts 50 years before you came, so the town
has a past already. Everything gets written down as a deed, and only the loud ones go in the town's book.
*/

int stache_of(const struct person* p,int year);

/* Begin comma spacing override so lots of rows fit on a line */
const char* nature_names[NATURES]={ "Brave","Greedy","Kind","Proud","Curious","Honest","Hot-headed","Religious" };
const char* nature_low[NATURES]={ "Hides from geese.","Would give you both shoes.","Would sell you a wet match.","Apologizes to furniture.","Has never asked a question.","Lies about the weather.","Has never raised their voice.","Sleeps through church." };
const char* nature_high[NATURES]={ "Would arm-wrestle a storm.","Counts your money too.","Feeds every cat there is.","Walks like there's a parade.","Took the clock apart. Twice.","Corrects the preacher.","Has fought a door.","Prays for the crops by name." };
const char* skill_names[SKILLS]={ "Farming","Smithing","Woodwork","Cooking","Shooting","Doctoring","Talking","Cards","Music","Sewing" };
const char* need_names[NEEDS]={ "Company","Church","A drink","Good work","Quiet","Family" };
#define WISHES 10
const char* wish_names[WISHES]={ "get married","have five kids","be the best at something","make something people remember","be rich","be the mayor","run a club","have one real friend","see the last of an animal with a name","live to be 80" };
#define WOUNDKINDS 9
const char* wound_names[WOUNDKINDS]={ "","a lost finger","a broken leg","a bad back","a burned hand","a bite","a missing ear","cracked ribs","a wooden leg" };
const int wound_stays[WOUNDKINDS]={ 0,1,0,1,0,0,1,0,1 };
#define MEMWED 1
#define MEMKID 2
#define MEMBURIED 3
#define MEMROBBED 4
#define MEMJAIL 5
#define MEMWRONG 6
#define MEMBEAST 7
#define MEMHURT 8
#define MEMMADE 9
#define MEMFRIEND 10
#define MEMLOVE 11
#define MEMSAVED 12
#define MEMWISH 13
#define MEMGIFT 14
#define MEMFELLOUT 15
#define MEMTALK 16
#define MEMTAUGHT 17
#define MEMFIRE 18
#define MEMTRIP 19
#define MEMKINDS 20
const char* memory_text[MEMKINDS]={ "","Thinks about the day they married @.","Remembers the night @ was born.","Misses @.","Knows @ stole from them.","Went to jail over @.",
    "Went to jail for something they never did.","Dreams about teeth.","Still feels the day they got hurt.","Made something with a name.","Is glad @ came to town.","Loved @ and never said so.",
    "Would be dead without @.","Got what they always wanted.","Smiles about something @ did for them.","Hasn't forgiven @.","Heard what people say about them.","Learned a trade from @.","Still smells smoke.","Went somewhere in a wagon with @." };
#define ADJECTIVES 30
const char* thing_words[ADJECTIVES]={ "Weeping","Patient","Crooked","Last","Midnight","Holy","Stubborn","Golden","Whispering","Hungry","Eternal","Lonesome","Forgiving","Thundering","Humble","Forbidden","Merciful","Second","Dreaming","Jealous",
    "Honest","Terrible","Blessed","Wandering","Silent","Burning","Ancient","Grateful","Unfinished","Laughing" };
const char* thing_nouns[THINGKINDS]={ "Shovel","Skillet","Quilt","Fiddle","Chair","Rifle","Almanac","Rug" };
const int thing_skill[THINGKINDS]={ SKILLSMITH,SKILLCOOK,SKILLSEW,SKILLMUSIC,SKILLWOOD,SKILLSHOOT,SKILLTALK,SKILLSHOOT };
void add_wild(char* text,int kind);
void add_dig(char* text,int kind);
void add_plot(char* text,int x);
void add_paper(char* text,int x);
int pack_sect(int n);
void add_idea(char* text,int kind);
void add_book(char* text,int n);
void add_coined(char* text,int n);
void add_site(char* text,int kind);
void add_gang(char* text,int n);
void add_ore(char* text,int x);
void add_pet(char* text,int x);
void add_order(char* text,int x);
int order_needs(int stuff);
int orders_fine();
void gang_drop(int rec);
int sites_fine();
int gang_fine();
int mine_fine();
int pets_fine();
int night_fine();
void maybe_coin(int kind,int rec);
int idea_help(int kind);
int idea_share(int kind);
void ideas_start(int year);
void ideas_pack(int i,int year);
void yard_start();
void debts_of_gone(int i,int died);
int ideas_fine();
int yard_fine();
int debts_fine();
int lingo_fine();
#define OWEFOOD 2
void add_sect_name(char* text,int x);
void add_feast_name(char* text,int x);
int sect_gives(int i,int need);
int feasts_kept();
int beliefs_fine();
int fights_fine();
int mind_fine();
int ghosts_fine();
int schemes_fine();
void ghost_maybe(int i);
void mind_start();
const char* quality_names[6]={ "Plain","Good","Fine","Beautiful","Perfect","Legendary" };
#define BEASTKINDS 9
#define BEASTNAMES 20
#define LAIRS 11
const char* beast_kinds[BEASTKINDS]={ "bear","wolf","catfish","wild boar","bull","goose","mountain lion","rattlesnake","badger" };
const int beast_bite[BEASTKINDS]={ 9,6,2,6,7,3,8,5,3 };
const char* beast_names[BEASTNAMES]={ "Old Hookjaw","Three Toes","The Deacon","Mother Thunder","Mister Biscuit","Half an Ear","The Tax Man","Sweet Agnes","Judge Whiskers","The Widow","Black Tuesday","Old Reliable","Crooked Pete","The Governor","Lady Regret","Nine Lives","Uncle Gravy","The Orphan","Big Apology","Smoke" };
const char* lair_names[LAIRS]={ "the old mill","the north woods","the deep bend in the river","the empty mine","Snake Hill","the swamp","the burned church","the sinkhole","the cane field","the covered bridge","the hole under your barn" };
#define CLUBKINDS 12
const char* club_names[CLUBKINDS]={ "Order of the Loud Goose","Sons of the Broken Wagon","Pickle League","Society for Knowing Better","Brotherhood of the Spoon","Friday Checkers Club","Anti-Whistling League","Philosophers' Porch","Three Tuba Band","Order of the Second Breakfast","Weather Guessers","Secret Society" };
#define CRIMEKINDS 6
const char* crime_names[CRIMEKINDS]={ "Chicken theft","Burglary","Burned haystack","Cheating at cards","Murder","Soap in a pie" };
const int crime_years[CRIMEKINDS]={ 1,2,2,1,0,1 };
#define CRIMEOPEN 0
#define CRIMETRIAL 1
#define CRIMEJAIL 2
#define CRIMELETGO 3
#define CRIMECOLD 4
#define CRIMETOLD 5
const char* crime_states[6]={ "Nobody was caught","Waiting for a jury","Found guilty","Found not guilty","Never solved","Confessed" };
#define RUMORKINDS 8
const char* rumor_names[RUMORKINDS]={ "waters the milk","buried money in the orchard","can't read","talks to a scarecrow","has another family in Ohio","is related to a king","never paid for that hat","saw a ghost and owes it money" };
const int rumor_bite[RUMORKINDS]={ -9,-2,-3,2,-14,5,-6,3 };

#define XNOTHING 0
#define XTHING 1
#define XBEAST 2
#define XSKILL 3
#define XWOUND 4
#define XCLUB 5
#define XWISH 6
#define XRUMOR 7
#define XLAIR 8
#define XWILD 9
#define XDIG 10
#define XPLOT 11
#define XPAPER 40
#define XNUMBER 12
#define XNEAR 13
#define XSECT 14
#define XFEAST 15
#define XSTREET 16
#define XPIPES 17
#define XIDEA 18
#define XBOOK 19
#define XWORD 20
#define XSITE 21
#define XGANG 22
#define XORE 23
#define XPET 24
#define XORDER 25
struct deed_info { const char* text;int what;int loud;unsigned int color; }; /* loud is how often the town's book gets it, in percent */
#define DEEDMADE 0
#define DEEDNOTHING 1
#define DEEDSOLD 2
#define DEEDLEFT 3
#define DEEDLOST 4
#define DEEDFOUND 5
#define DEEDSTOLE 6
#define DEEDTHEFT 7
#define DEEDFIRE 8
#define DEEDCHEAT 9
#define DEEDKILLED 10
#define DEEDSOAP 11
#define DEEDJAILED 12
#define DEEDWRONGED 13
#define DEEDFREED 14
#define DEEDLETGO 15
#define DEEDTOLD 16
#define DEEDRAID 17
#define DEEDBITE 18
#define DEEDEATEN 19
#define DEEDSLAIN 20
#define DEEDCAME 21
#define DEEDHURT 22
#define DEEDCLUB 23
#define DEEDSPLIT 24
#define DEEDCLUBEND 25
#define DEEDMASTER 26
#define DEEDROOF 27
#define DEEDCHAIRS 28
#define DEEDBARREL 29
#define DEEDFISH 30
#define DEEDWISH 31
#define DEEDRUMOR 32
#define DEEDSAVED 33
#define DEEDFELLOUT 34
#define DEEDLOVE 35
#define DEEDMUSTACHE 36
#define DEEDTAUGHT 37
#define DEEDWED 38
#define DEEDGAVE 39
#define DEEDJOINED 40
#define DEEDGONE 41
#define DEEDLASTONE 42
#define DEEDPRAIRIE 43
#define DEEDHOPPERS 44
#define DEEDPIGEONS 45
#define DEEDDUG 46
#define DEEDDOOR 47
#define DEEDCAVEIN 48
#define DEEDWELL 49
#define DEEDWELLHOLE 50
#define DEEDGREATFIRE 51
#define DEEDBUILT 52
#define DEEDOPENED 53
#define DEEDBROKE 54
#define DEEDFELLIN 55
#define DEEDBURNED 56
#define DEEDBURNEDFEW 57
#define DEEDCAMEFROM 58
#define DEEDWENTTO 59
#define DEEDRAN 60
#define DEEDCHURCH 61
#define DEEDSCHISM 62
#define DEEDCHURCHEND 63
#define DEEDREVIVAL 64
#define DEEDCONVERT 65
#define DEEDSONG 66
#define DEEDFEAST 67
#define DEEDFEASTEND 68
#define DEEDFOUGHT 69
#define DEEDHEIR 70
#define DEEDTRIP 71
#define DEEDDREAM 72
#define DEEDGHOST 73
#define DEEDREST 74
#define DEEDFADED 75
#define DEEDSCHEME 76              /* one for every kind of plan in town.c that worked */
#define DEEDCAUGHT 82              /* and one for every kind that didn't */
#define DEEDBOUGHT 88
#define DEEDTORN 89
#define DEEDREDONE 90
#define DEEDSTEEPLE 91
#define DEEDDIVORCE 92
#define DEEDAPART 93
#define DEEDPAPER 94
#define DEEDTALE 95
#define DEEDFOUNDED 96
#define DEEDLEFTYOU 97
#define DEEDNEWCHURCH 98
#define DEEDBRIDGEFELL 99
#define DEEDBRIDGESWAM 100
#define DEEDBRIDGETOOK 101
#define DEEDBRIDGEUP 102
#define DEEDFLOOD 103
#define DEEDLEADFOUND 104
#define DEEDLEADDIED 105
#define DEEDPIPES 106
#define DEEDDRAINED 107
#define DEEDLEVEE 108
#define DEEDIDEA 109
#define DEEDIDEACAME 110
#define DEEDIDEAAGAIN 111
#define DEEDIDEALOST 112
#define DEEDBOOK 113
#define DEEDHUNGRY 114
#define DEEDFEDTHEM 115
#define DEEDFAMINE 116
#define DEEDWINTER 117
#define DEEDDRYTOWN 118
#define DEEDCANTPAY 119
#define DEEDTOOKHOUSE 120
#define DEEDPANIC 121
#define DEEDWORD 122
#define DEEDLEGOFF 123
#define DEEDSITESTART 124
#define DEEDSITEDONE 125
#define DEEDSITETOOK 126
#define DEEDSITEQUIT 127
#define DEEDSITEGONE 128
#define DEEDSITEFELL 129
#define DEEDGANGCAUGHT 130
#define DEEDWAGONROBBED 131
#define DEEDHOUSEROBBED 132
#define DEEDBANKROBBED 133
#define DEEDSHOTSHERIFF 134
#define DEEDGANGOVER 135
#define DEEDMINEOPEN 136
#define DEEDMINESHUT 137
#define DEEDMINEEMPTY 138
#define DEEDMINEFELL 139
#define DEEDMINEGAS 140
#define DEEDSTRIKE 141
#define DEEDSTRIKEWON 142
#define DEEDSINKHOLE 143
#define DEEDKNOCKING 144
#define DEEDPETMOVED 145
#define DEEDDOGSAVED 146
#define DEEDPETDIED 147
#define DEEDCATHOUSE 148
#define DEEDPALE 149
#define DEEDBLAMED 150
#define DEEDFOUNDOUT 151
#define DEEDLEFTNIGHT 152
#define DEEDORDER 153
#define DEEDORDEROVER 154
#define DEEDORDERJAIL 155
#define DEEDKINDS 156
const struct deed_info deed_table[DEEDKINDS]={
    { "@ locked the barn for nine days and came out with %.",XTHING,100,GOLD },
    { "@ locked the barn for nine days and came out with nothing. Nobody asked.",XNOTHING,60,GRAY },
    { "@ sold % to #.",XTHING,10,WHITE },
    { "@ left % to #.",XTHING,35,WHITE },
    { "@ dropped % in the river.",XTHING,60,GRAY },
    { "@ found % in the mud by the river.",XTHING,80,GOLD },
    { "@ stole % from #.",XTHING,0,RED },
    { "@ stole #'s chickens, and the ladder to get them.",XNOTHING,0,RED },
    { "@ burned #'s haystack.",XNOTHING,0,RED },
    { "@ cheated # at cards with a fifth ace.",XNOTHING,0,ORANGE },
    { "@ killed # behind the mill.",XNOTHING,0,RED },
    { "@ put soap in #'s pie at the fair.",XNOTHING,0,ORANGE },
    { "@ went to jail for what happened to #.",XNOTHING,70,ORANGE },
    { "@ went to jail for what happened to #. It wasn't @.",XNOTHING,0,RED },
    { "@ got out of jail and walked home the long way.",XNOTHING,25,GRAY },
    { "The jury let @ go. # threw a hat.",XNOTHING,60,GRAY },
    { "@ couldn't sleep, and told the preacher what really happened to #.",XNOTHING,100,CYAN },
    { "% broke into @'s barn and ate everything but the door.",XBEAST,45,ORANGE },
    { "% got @. The doctor used all the thread.",XBEAST,90,RED },
    { "% ate @. They found the hat.",XBEAST,100,RED },
    { "@ got %. It took five men to carry.",XBEAST,100,GOLD },
    { "People saw % by the river, and then they saw it again closer.",XBEAST,70,YELLOW },
    { "@ has % now.",XWOUND,15,ORANGE },
    { "@ started the %. # was the only other member.",XCLUB,70,CYAN },
    { "@ walked out over a chair and started the %.",XCLUB,80,ORANGE },
    { "The % is over. @ kept the flag.",XCLUB,50,GRAY },
    { "Nobody in the county is better at % than @.",XSKILL,45,GREEN },
    { "@ sat on the church roof for two days and then came down.",XNOTHING,70,ORANGE },
    { "@ threw every chair out of the tavern window.",XNOTHING,70,ORANGE },
    { "@ bought a whole barrel and rolled it home.",XNOTHING,50,ORANGE },
    { "@ stood in the river and preached to the fish.",XNOTHING,70,ORANGE },
    { "@ always wanted to %. It finally happened.",XWISH,20,GREEN },
    { "Somebody says @ %.",XRUMOR,30,YELLOW },
    { "@ pulled # out of the river.",XNOTHING,70,GREEN },
    { "@ and # used to be friends. Then there was the thing with the ladder.",XNOTHING,40,ORANGE },
    { "@ loved #, and # married somebody else.",XNOTHING,0,MAGENTA },
    { "@ won the mustache contest. They used a ruler.",XNOTHING,100,GOLD },
    { "@ taught # everything about %.",XSKILL,15,GREEN },
    { "@ married #.",XNOTHING,0,GOLD },
    { "@ gave % to #.",XTHING,60,GREEN },
    { "@ joined the %.",XCLUB,0,CYAN },
    { "Nobody has seen % in years.",XBEAST,40,GRAY },
    { "@ saw % out by the river. Nobody ever saw another one.",XWILD,100,GRAY },
    { "The prairie burned for nine days. Forty rabbits moved in with @.",XNOTHING,90,ORANGE },
    { "Grasshoppers ate the corn, the fence and @'s hat.",XNOTHING,80,ORANGE },
    { "The pigeons flew over for two days, and @ lit a lamp at noon.",XNOTHING,60,CYAN },
    { "@ dug up % under the barn.",XTHING,100,GOLD },
    { "@ opened a door under the ground. Nobody in town believes a word of it.",XNOTHING,100,MAGENTA },
    { "@ dug a hole and wore it.",XNOTHING,60,ORANGE },
    { "@ dug a well and found % instead.",XDIG,60,CYAN },
    { "@ dug a well and fell in somebody's cave.",XNOTHING,70,ORANGE },
    { "The Great Fire. % buildings burned, and it started with a cigar or a cat.",XNUMBER,100,RED },
    { "@ opened %. There was cake.",XPLOT,55,CYAN },
    { "@ opened % again.",XPLOT,45,GREEN },
    { "@ went broke. There's a FOR SALE sign on % and a sad dog under it.",XPLOT,70,ORANGE },
    { "@'s house fell in. Slowly, over supper.",XNOTHING,50,ORANGE },
    { "@'s place burned down. Everybody saw it and nobody saw how.",XNOTHING,60,ORANGE },
    { "The fire at @'s place took the neighbors' too.",XNOTHING,80,RED },
    { "@ came here from %.",XNEAR,0,WHITE },
    { "@ moved to %.",XNEAR,0,GRAY },
    { "@ ran off to % the night before the trial.",XNEAR,90,ORANGE },
    { "@ stood on a barrel and started %.",XSECT,90,GOLD },
    { "@ walked out on #'s sermon and started %.",XSECT,100,ORANGE },
    { "Nobody came to % on Sunday, so that was that.",XSECT,70,GRAY },
    { "@ preached for eleven hours at %, and people cried and bought soap.",XSECT,45,GOLD },
    { "@ joined %.",XSECT,0,GOLD },
    { "@ wrote a song about #. It has eleven verses.",XNOTHING,40,CYAN },
    { "The town keeps % now, because of @.",XFEAST,90,MAGENTA },
    { "Nobody came to % this year. The drum's for sale.",XFEAST,60,GRAY },
    { "@ beat # in a fight by the pump. People still act it out.",XNOTHING,40,ORANGE },
    { "@ died, and the kids took over the feud with #.",XNOTHING,60,ORANGE },
    { "@ took a wagon to % and back.",XNEAR,30,CYAN },
    { "@ did the one thing they always wanted to do.",XNOTHING,60,GOLD },
    { "@ died, and came back as a ghost.",XNOTHING,90,CYAN },
    { "@'s ghost finally left, and the house got warm.",XNOTHING,80,GREEN },
    { "@ got bored of haunting and left. The chairs are back.",XNOTHING,50,GRAY },
    { "@ paid # for favors. It cost less than a horse.",XNOTHING,70,ORANGE },
    { "@ stole something out of #'s house.",XNOTHING,70,ORANGE },
    { "@ told everybody #'s shop had mice until it closed.",XNOTHING,70,ORANGE },
    { "# is in jail for something @ did.",XNOTHING,70,ORANGE },
    { "@ sold # nine acres of lake.",XNOTHING,70,ORANGE },
    { "@ is in #'s will now. # doesn't remember writing it.",XNOTHING,70,ORANGE },
    { "Everybody knows @ was paying #. They found it in a boot.",XNOTHING,90,GOLD },
    { "@ got caught halfway out of #'s window.",XNOTHING,90,GOLD },
    { "The mice in #'s shop were from @. They had little ribbons on.",XNOTHING,90,GOLD },
    { "The silver in #'s barn had @'s name on it.",XNOTHING,90,GOLD },
    { "# read the map, and @ is in jail.",XNOTHING,90,GOLD },
    { "# isn't that sick, and knows what @ is doing.",XNOTHING,90,GOLD },
    { "@ took the sign down. It's % now.",XPLOT,75,GREEN },
    { "Nobody ever bought %. They took it apart for the boards.",XPLOT,60,GRAY },
    { "@ fixed up the house. The whole street came to say the old door was better.",XNOTHING,40,CYAN },
    { "There's a real building for % now. Before that it was a barn with a hat on.",XSECT,70,GOLD },
    { "@ and # got divorced. The judge gave the goose to nobody.",XNOTHING,80,ORANGE },
    { "@ and # can't get divorced in their church, so there's a line down the middle of the house.",XNOTHING,70,ORANGE },
    { "@ changed the name of the paper to %.",XPAPER,60,CYAN },
    { "@ was in a story.",XNOTHING,60,GOLD },
    { "@ got tired of walking to the next town on Sundays and started %.",XSECT,90,GOLD },
    { "@ got divorced. The clock went too.",XNOTHING,60,ORANGE },
    { "They put up a real steeple on %. You can see it from the next town, and that was the point.",XSECT,75,GOLD },
    { "The % bridge fell in the river. @ had just gotten off it and is still shaking.",XSTREET,100,ORANGE },
    { "The % bridge fell in with @ on it. @ swam out holding a goose.",XSTREET,100,ORANGE },
    { "The % bridge fell in and took @ with it.",XSTREET,100,RED },
    { "There's a bridge on % now. @ was the first one across, on a dare.",XSTREET,70,CYAN },
    { "The river came into @'s house and stayed for supper. % buildings got wet.",XNUMBER,90,ORANGE },
    { "@ boiled the well water down to nothing, and there was lead in the pan. They shut the bad wells.",XNOTHING,100,GOLD },
    { "@ got tired, and then cross, and then blue around the gums, and died. It was the lead.",XNOTHING,60,GRAY },
    { "@ turned the first faucet in town. Everybody clapped. It's %.",XPIPES,100,CYAN },
    { "@ dug a ditch, and the swamp left. The frogs are in the church.",XNOTHING,100,GREEN },
    { "Everybody helped put up a wall by the river, and @ stood on it and yelled at the water.",XNOTHING,90,GREEN },
    { "@ worked out something new: %. Nobody believed it.",XIDEA,75,CYAN },
    { "@ came back from the next town over talking about %.",XIDEA,45,CYAN },
    { "@ worked out % all over again. Somebody used to know that.",XIDEA,60,CYAN },
    { "The last one in town who knew about % is gone, and nobody wrote it down.",XIDEA,80,GRAY },
    { "@ wrote a book. It's called \"%.\"",XBOOK,70,GOLD },
    { "There was nothing left at @'s house by February, and then they ate the belt.",XNOTHING,50,ORANGE },
    { "@ came over to #'s with a pot of something and didn't say why.",XNOTHING,40,GREEN },
    { "The hungry winter. % houses ran out, and the church gave away the candles to eat.",XNUMBER,95,RED },
    { "It was so cold that @'s words froze and nobody heard them until April.",XNOTHING,85,CYAN },
    { "The tavern ran out. @ looked into the last barrel for an hour.",XNOTHING,60,ORANGE },
    { "@ couldn't pay #. It was $%, and a lot of standing in the door.",XNUMBER,35,ORANGE },
    { "@ took #'s house for what they owed. They left the stove on.",XNOTHING,75,RED },
    { "Everybody wanted their money back on the same day. % people didn't have it.",XNUMBER,100,RED },
    { "Half the town says \"to %\" now. @'s family wishes they wouldn't.",XWORD,80,MAGENTA },
    { "@ took off #'s leg with a saw from the barn. # is fine, and the saw's back in the barn.",XNOTHING,60,ORANGE },
    { "@ wants to build %, and drew it on the store wall.",XSITE,60,CYAN },
    { "@ finished %. Everybody stood in front of it with their hats off, and it started to rain.",XSITE,95,GOLD },
    { "@ picked up the hammer where # left it. % isn't going to finish itself.",XSITE,50,CYAN },
    { "They took down what there was of %, and used it for fences.",XSITE,70,GRAY },
    { "% is gone, and @ keeps walking around where it was.",XSITE,85,RED },
    { "@ fell off %, onto somebody's lunch.",XSITE,45,ORANGE },
    { "# caught @ robbing people with a mask on. @ was with % the whole time.",XGANG,90,GOLD },
    { "% stopped the wagon at the bend and took everything but the driver's socks.",XGANG,60,ORANGE },
    { "% came in through @'s kitchen and wiped their feet first.",XGANG,55,ORANGE },
    { "% robbed the bank before lunch. They asked for small bills.",XGANG,90,RED },
    { "% shot #, and then somebody left soup on the step.",XGANG,80,RED },
    { "Nobody's seen % for a year. A few people in town have nice new boots.",XGANG,65,GRAY },
    { "@ hit something hard with a shovel. It was %, and now there's a mine.",XORE,90,GOLD },
    { "Nobody wanted the mine after @. There's still % in it.",XORE,60,GRAY },
    { "@ sent somebody down for the last of the %. They came up with a spoon.",XORE,75,ORANGE },
    { "The roof came down in @'s mine. People under it: %.",XNUMBER,85,RED },
    { "The bird stopped singing. @ said it was probably just tired.",XNOTHING,80,RED },
    { "@ put down the shovel and sat on it, and so did everybody. They told # about the roof.",XNOTHING,80,ORANGE },
    { "@ bought boards for the roof, and everybody went back down for the %.",XORE,70,GREEN },
    { "@'s house went into the ground on a Wednesday. You can hear the clock.",XNOTHING,95,RED },
    { "% rows down, @ heard knocking from the other side. They put the boards back.",XNUMBER,85,MAGENTA },
    { "% walked across town and moved in with @. Nobody asked @.",XPET,30,WHITE },
    { "% pulled @ out of the creek by the pants.",XPET,65,GREEN },
    { "% died, very old. @ said it was only an animal, and went to stand in the barn.",XPET,40,GRAY },
    { "There are % cats at @'s now. @ says there's one, and that it's quick.",XNUMBER,50,WHITE },
    { "@ woke up pale, with two little holes in the neck, and slept with the lamp on.",XNOTHING,50,MAGENTA },
    { "The town decided it was @ who bites people. It wasn't.",XNOTHING,85,RED },
    { "The town went to @'s door with garlic. There was only a coat, still warm.",XNOTHING,100,MAGENTA },
    { "@ moved away, looking exactly like the day they came. They'd be % by now.",XNUMBER,90,MAGENTA },
    { "@ put up a sign. From now on, %.",XORDER,65,CYAN },
    { "They took down the sign that said %. @ kept the nails.",XORDER,35,GRAY },
    { "@ went to jail for not listening. The sign says %.",XORDER,60,ORANGE }
};
/* End comma spacing override */

/* ─── names and stories ─────────────────────────────────────────── */

void add_record(char* text,int rec) {
    const struct record *r;
    if (rec==RECYOU) { text_add(text,"You");return; }
    if (rec<=0||rec>=RECORDS||!world.rec[rec].used) { text_add(text,"somebody");return; }
    r=&world.rec[rec];
    text_add(text,person_first(&r->person,r->name));text_add(text," ");text_add(text,surnames[r->family]);
}
void add_thing(char* text,int n) {
    if (n<0||n>=RELICS) { text_add(text,"something");return; }
    text_add(text,"The ");text_add(text,thing_words[world.thing[n].word]);text_add(text," ");text_add(text,thing_nouns[world.thing[n].kind]);
}
void add_beast(char* text,int n) {
    if (n<0||n>=BEASTS) { text_add(text,"something");return; }
    text_add(text,beast_names[world.beast[n].name]);text_add(text," the ");text_add(text,beast_kinds[world.beast[n].kind]);
}
/* what the last number of a deed is depends on the deed. Things and animals get packed with how they were called then, since
their spot can go to another one later */
int pack_thing(int n) { return world.thing[n].kind*100+world.thing[n].word; }
int pack_beast(int n) { return world.beast[n].kind*100+world.beast[n].name; }
void add_what(char* text,int what,int x) {
    int hi=x/100,lo=x%100;
    if (x<0) { return; }
    switch (what) {
        case XTHING: { if (hi<THINGKINDS&&lo<ADJECTIVES) { text_add(text,"the ");text_add(text,thing_words[lo]);text_add(text," ");text_add(text,thing_nouns[hi]); } break; }
        case XBEAST: { if (hi<BEASTKINDS&&lo<BEASTNAMES) { text_add(text,beast_names[lo]);text_add(text," the ");text_add(text,beast_kinds[hi]); } break; }
        case XSKILL: { if (x<SKILLS) { text_add_char(text,(char)(skill_names[x][0]+32));text_add(text,skill_names[x]+1); } break; }
        case XWOUND: { if (x<WOUNDKINDS) { text_add(text,wound_names[x]); } break; }
        case XCLUB: { if (x<CLUBKINDS) { text_add(text,club_names[x]); } break; }
        case XWISH: { if (x<WISHES) { text_add(text,wish_names[x]); } break; }
        case XRUMOR: { if (x<RUMORKINDS) { text_add(text,rumor_names[x]); } break; }
        case XSECT: { add_sect_name(text,x);break; }
        case XFEAST: { add_feast_name(text,x);break; }
        case XPLOT: { add_plot(text,x);break; }
        case XPAPER: { add_paper(text,x);break; }
        case XNUMBER: { text_add_int(text,x);break; }
        case XNEAR: { add_near(text,x);break; }
        case XSTREET: { const char* street[BRIDGES]={ "Top Street","Second Street","Main Street","Fourth Street","Bottom Street" };if (x<BRIDGES) { text_add(text,street[x]); } break; }
        case XPIPES: { text_add(text,x==1?"lead pipe the whole way":x==2?"iron pipe the whole way":"hollow logs, and it tastes like it");break; }
        case XORDER: { add_order(text,x);break; }
        case XSITE: { add_site(text,x);break; }
        case XGANG: { add_gang(text,x);break; }
        case XORE: { add_ore(text,x);break; }
        case XPET: { add_pet(text,x);break; }
        case XIDEA: { int from=(int)my_strlen(text);add_idea(text,x);if (text[from]>='A'&&text[from]<='Z') { text[from]=(char)(text[from]+32); } break; }
        case XBOOK: { if (x<BOOKS) { add_book(text,x); } break; }
        case XWORD: { if (x<WORDS) { add_coined(text,x); } break; }
        case XWILD: { add_wild(text,x);break; }
        case XDIG: { add_dig(text,x);break; }
        case XLAIR: { if (x<LAIRS) { text_add(text,lair_names[x]); } break; }
    }
}
/* "@" is the first person, "#" the second and "%" whatever else it's about. After a number it's only a percent */
/* names like "the Aunt Boys" get a big letter when a sentence starts with them */
void big_letters(char* text,int from) {
    int n;
    for (n=from;text[n];n++) {
        if (text[n]>='a'&&text[n]<='z'&&(n==0||(n>1&&text[n-1]==' '&&(text[n-2]=='.'||(n==from&&text[n-2]==':'))))) { text[n]=(char)(text[n]-32); }
    }
}
void world_story(char* text,const char* story,int a,int b,int what,int x) {
    char last=' ';
    const char* start=story;
    int from=(int)my_strlen(text);
    for (;*story;last=*story++) {
        if ((*story=='@'&&a==RECYOU)||(*story=='#'&&b==RECYOU)) { story=you_word(text,story,story==start); }
        else if (*story=='@') { add_record(text,a); }
        else if (*story=='#') { add_record(text,b); }
        else if (*story=='%'&&(last<'0'||last>'9')) { add_what(text,what,x); }
        else { text_add_char(text,*story); }
    }
    big_letters(text,from);
}

/* ═══ what people say about it ══════════════════════════════════════════ */

/* what goes in the town's books when a story from the talebooks does something */
struct tale_line { const char *name,*text; };
#define TALELINES 638
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_line tale_lines[TALELINES]={
    { "PIEWAR","@ and # stopped being polite about pie." },
    { "PIEWON","@ won the Great Pie Judging, and # wants it judged again." },
    { "PIELOST","# won the Great Pie Judging, and @ ate the evidence." },
    { "PIETIE","@ and # tied at pie, and both chased the judge." },
    { "PIEBEAST","@ and # share a very fat animal, and are friends about it." },
    { "PIECARD","@ found the old pie card, and # laughed for the first time in years." },
    { "RENTPAID","@ paid back every cent of the rent, and threw in a ham." },
    { "RENTKEPT","@ gave part of the shop away to say thank you." },
    { "RENTSAVED","@ almost lost the shop, and then didn't." },
    { "SALEBACK","@ took the FOR SALE sign down and used it for a table." },
    { "SQUAT","# moved into an empty shop, sold what was left in it, and then bought it from @." },
    { "HATDEED","The deed to a whole shop turned up in a hat, and # got it." },
    { "PARTNERS","@ and # went into business together. They hadn't decided what in." },
    { "BARRELS","@ and # got rich shipping barrels full of smaller barrels." },
    { "LINEGONE","Somebody painted over the line between @ and #, and that was the end of that." },
    { "MACHINE","@'s machine got out and went down the road wearing part of a fence." },
    { "PATENT","@ sold a man an idea, and nobody in town has ever understood which one." },
    { "BUCKET","@ was watched for a whole year in case another shop burned." },
    { "INSCAUGHT","@ burned down the shop for the insurance, and everybody could tell." },
    { "INSPAID","@'s shop burned down, and the insurance paid for it. Funny how the good clock was outside." },
    { "MATCH","@ almost burned down the shop for the insurance, and cleaned it instead." },
    { "FIRETOLD","@ finally admitted burning down the shop for the insurance money." },
    { "TONIC","@ made a medicine for everything, and people in three towns felt it." },
    { "TONICMOB","People came a long way to talk to @ about a bottle." },
    { "WOREOFF","@'s medicine ran out, and the town slept for two days." },
    { "BLUEBOTTLE","@ made a medicine that really worked, once, and never found out how." },
    { "SWORD","@ made a sword in a year with nobody to hit." },
    { "KNIGHT","@ knighted half the town, starting with #." },
    { "SWORDBACK","# borrowed the church sword down one trouser leg, and gave it back." },
    { "STONE","@ got a new millstone and gave it a name." },
    { "OLDSEED","There was a tin of old seeds under the millstone, and every one came up." },
    { "OLDTEETH","@ found great-grandfather's teeth under the millstone, with a note." },
    { "TABPAID","# finally owed @ nothing." },
    { "LISTGONE","@'s list of who owed what went in the stove, and the whole town was sorry about it, loudly." },
    { "DRYYEARS","# hadn't had a drink in years, and gave away a present over it." },
    { "PAINTER","@ quit drawing on the list of who owes what and drew on paper, and people paid for it." },
    { "STORECAT","@ sold the same cat six times." },
    { "CATKNOWS","The store cat was right about the harvest, and # started taking its advice." },
    { "CATVOTE","@'s store cat got its own chair at the town meetings." },
    { "CATGONE","The whole town came to bury @'s cat." },
    { "RICHSCHOOL","@ was going to build a tower and built a school, and they put it on the same spot." },
    { "LEANING","@'s tower leans, and people pay to stand next to it." },
    { "TOWERFELL","@'s tower came down. # was having soup." },
    { "SHOVEL","@ used to own a tower, and learned to shovel." },
    { "RICHAGAIN","@ got rich, got poor, got a shovel, and got rich again." },
    { "YSHOPUP","@ did the shop up, and # stood outside with an opinion." },
    { "PICKEDUP","@'s shop was down to one thing on the shelf, and lived." },
    { "TABLE","@ used to have nothing in the house, and then had everybody to supper." },
    { "HAM","@ took a ham and left a note, and it all worked out." },
    { "MOVEDIN","@ moved into the empty house at the end of the road." },
    { "WALLCLOCK","@ found a clock in the wall, still going, and somebody's savings behind it." },
    { "WALLHOLE","@'s wall was ticking, so they took it out, and it was the wrong one." },
    { "WALLTALK","@ has long talks with a wall." },
    { "COFFEE","Nobody lives in that house, and it still makes coffee for @." },
    { "ROOFUP","The town got up on @'s house and put the roof back." },
    { "TOOKIN","@'s house fell over, and @ lived in somebody else's kitchen until spring." },
    { "DRAWER","@ has a drawer in somebody else's house, and a key to nothing." },
    { "DUCK","@ sent # a drawing of a duck, and it worked." },
    { "SAIDNO","# said no to @, and @ chopped a great deal of wood." },
    { "STILL","@ and # have been married for years and still think it's funny." },
    { "CHANGEDMIND","# said no to @ once, and took it back years later beside a very large pile of wood." },
    { "NOTES","@ and # didn't talk for a month, and somebody fixed it with a pencil." },
    { "BARNLOVE","@ moved out to the barn, and # moved out to the barn after." },
    { "YARD","@ stood in the yard and said it all, and # came down." },
    { "ROAD","# left with a bag and somebody's money, and @ found out at breakfast." },
    { "STAYED","# was all packed to leave, and stayed." },
    { "HATLETTER","# wrote home from a long way off, and @ kept the letter." },
    { "LONGSUNDAY","@ preached until somebody dropped something, and it saved everybody." },
    { "WHALE","@ stopped believing in the whale, and preached better." },
    { "WHALETOLD","@ said something at night to a friend, and # told everybody by noon." },
    { "SHORTONE","@ gave the shortest sermon there ever was, and people still talk about it." },
    { "KEPT","They voted on @ and kept @, by one, and # still isn't sure why." },
    { "VOTEDOUT","They voted @ out, and @ thanked them all by name." },
    { "BELLS","@ and # agreed about bells, on paper, with witnesses." },
    { "PICNIC","@ and # put both churches on one blanket, and only the potato salad was hurt." },
    { "DEBATE","@ and # argued for three days about everything, and it was a draw." },
    { "ONEROOF","It snowed in @'s church, and # made room on the left." },
    { "MIXED","Two churches had one wedding in a barn, and the cake didn't make it." },
    { "RANOFF","A couple from two churches ran off, and @ and # blamed each other's windows." },
    { "TWICE","One baby got blessed twice, by @ and then by #, to be sure." },
    { "CHAIRWAR","@ built better chairs than #, on purpose." },
    { "HARDBENCH","@ and # both went back to hard benches, and people started listening again." },
    { "LIST","@ made a list of things to do before dying, and started with #." },
    { "LISTLONG","@ was nearly done with the list, and somebody wrote on it." },
    { "LISTDONE","@ did the last thing on the list, and it was about #." },
    { "BLANKLIST","@ gave somebody a box and wouldn't say what was in it." },
    { "SOUP","# made @ terrible soup until they got married." },
    { "BRUSHES","@ and # turned out to have the same grandfather. He sold brushes." },
    { "TORNPAGE","Somebody tore a page out of the church book, and it was about @ and #." },
    { "THREE","A stranger turned up with @'s nose and #'s ears, and stayed." },
    { "LETTERS","@ read somebody else's love letters at the kitchen table, and took one home." },
    { "WIFESHOP","There's a lady on the hill who sells hats out the back door, and @ has six." },
    { "SUNGOES","Somebody's kid told the whole school where the sun goes, and @ believed it." },
    { "KIDWROTE","A kid wrote @'s life story for the paper, and left in everything about #." },
    { "GOODBEAST","A kid's animal raised the alarm one night, and @ is alive because of it." },
    { "REMARRIED","@ and # got divorced, and then got married, and the same preacher did both." },
    { "CHALK","@ and # had a chalk line through the house for years, and then they washed the floor." },
    { "FENCEWALK","#'s fence walked four feet in the night, and @ measured it." },
    { "MOAT","@ and # had a moat between them, and geese in it." },
    { "LASTPOST","There was one fence post left between @ and #, and then there wasn't." },
    { "DUELNONE","@ and # fought a duel with nothing in the guns, and both of them fell over." },
    { "DUELOFF","@ and # called off a duel because nobody'd feed the animal." },
    { "DUELSHOT","@ and # fought a duel at dawn, and then somebody had to carry somebody." },
    { "DUELOVER","@ walked into the tavern where # was sitting, and it was fine." },
    { "TABLECLUB","Six people met under a table while @ and # looked at each other, and they still meet." },
    { "HOARD","They found where all the shoes went." },
    { "RING","@ got a mother's ring back from a hole in the ground." },
    { "GATE","A crowd came for @ one night, and somebody stood in the gate." },
    { "BLAMED","They blamed @ for the shoes, and it wasn't @." },
    { "SHOETRUTH","# told @ the truth about the shoes, years too late, in the rain." },
    { "HAMPARTY","# brought back all the hams at once, and nine families had to help." },
    { "LETTERSOUT","Everybody read their nasty letters out loud at the store, and that was the end of the letters." },
    { "WROTEBACK","The nasty letters stopped, because somebody finally wrote to #." },
    { "POSTBOX","It was # who wrote all those letters, and nobody's said good morning to # since." },
    { "LASTROW","# sat alone in the last row for years, and then one night somebody sat down too." },
    { "CHEST","@ and # put two halves of a map together and found money, a wig and an apology." },
    { "GOODHOLE","@ and # dug all night for treasure and got a very good hole." },
    { "WIGMAN","An old man came back for his treasure, and got his wig." },
    { "INWELL","@ went down the well on a rope, and doesn't talk about it." },
    { "DOWNTHERE","There's a room under the well, and @ has been in it." },
    { "CAMEUP","Somebody who'd lived under the well for years came up to look at a tree." },
    { "SLEEVE","@ saw what was up #'s sleeve, and so did the table, on its way over." },
    { "LAMP","Somebody knocked the lamp over at the biggest card game there ever was, and @ has never found out who." },
    { "BETFARM","@ bet the farm on one card against #, and kept it." },
    { "LOSTFARM","@ lost nearly everything to # on one card." },
    { "WALLBACK","@ and # broke the tavern, and then they built it back." },
    { "LOSTBACK","# won @'s farm at cards and spent a whole night trying to lose it back." },
    { "POSSE","@ went after a man with a posse of two." },
    { "JAILCHAIR","A man got out of jail and brought @ a chair he'd made in there." },
    { "GUILTY","A jury sent # away, and @ woke up in time to say so." },
    { "ELEVEN","One person on the jury said no, and by supper it was twelve, and # went home." },
    { "SORRYSO","They'd locked up # for nothing, and in the end somebody said so." },
    { "GATESHUT","@'s dead animal came back until somebody shut the gate." },
    { "TABLE2","@ had people in to talk to the dead, and one of them answered." },
    { "ASKEDNICE","Somebody asked @'s ghost to leave, politely, and it did." },
    { "STILLHERE","@ has a ghost that does the dishes." },
    { "SKYROCK","A rock came down out of the sky and through @'s roof, and # was there." },
    { "ROCKLINE","People came from all over to touch the rock that fell on @'s stove." },
    { "ONLYROCK","Somebody told a whole line of people it was only a rock, and @ sold them water on the way home." },
    { "HATCHED","The rock from @'s stove hatched." },
    { "SECRET","@ and # started a secret club, and everybody knows." },
    { "WINDHAMMER","Somebody fixed the bridge at night in robes, and @ says it was the wind." },
    { "BELLSAVED","@ rang the bell over nothing, and it wasn't nothing." },
    { "NIGHTSHIRT","@ rang the bell at three in the morning, and the whole town stood out in nightshirts and had a good time." },
    { "RAN","@ rang the bell twice, and the second time it was #'s barn, and somebody ran." },
    { "NOBODYCAME","@ rang the bell, and nobody got up, and #'s barn burned." },
    { "CROWSPOON","A crow took @'s good spoon and gave it to somebody it liked better." },
    { "CROWKEY","A crow brought somebody a key, and @ thinks it's for the church." },
    { "CROWPEACE","Somebody took off their hat to a crow in an empty field, and @ saw it." },
    { "CROWWAR","@ and # and every pot in town drove off the crows." },
    { "CROWFUNERAL","A hundred crows came to one farm on one evening, and left a hundred buttons." },
    { "PIGSUM","A pig did sums at the fair, and @ checked them." },
    { "PIGGONE","The counting pig left town on a train, by a window." },
    { "PIGSTAYS","A man offered good money for the counting pig, and the pig sat on the contract." },
    { "PIGDEAL","The pigs came to an agreement with a farmer, and it's held." },
    { "PIGWALK","Eleven pigs walked through town in order of size, and @ took off a hat." },
    { "PIGHOME","The pig that could count walked home four hundred miles, and @ gave a speech." },
    { "RAINMAN","A man was paid to make it rain, and it rained on exactly two farms." },
    { "CREEKBED","The creek went dry, and everything the town had ever lost was lying on the bottom." },
    { "STICKWELL","@'s stick pointed at the ground, and there was water under it." },
    { "STICKHOLE","@'s stick pointed at the ground, and it's a very deep hole now." },
    { "WASHTUB","@ and # were taken off a roof in a washtub." },
    { "RIVERMUD","The flood took @'s fence and left behind the best dirt anybody'd ever seen." },
    { "RIVERHOUSE","The river left a whole house in a field, and they found who it belonged to." },
    { "SITDOWN","The workers sat on a fence until things got better, and @ sat with them." },
    { "GOODWORKER","The best worker in the county went to work for @, and still sent jam." },
    { "GATEOPEN","Somebody left a gate open, and a whole farm walked by @'s window." },
    { "PEN","A man with a drum came through, and somebody hid @'s pen." },
    { "SOCKS","A whole company marched off from here in good socks." },
    { "THELIST","They put up a list by the pump, and it wasn't on it, and # sat down in the road." },
    { "BENCH","The ones who came back sat on a bench by the pump, and @ learned to just bring pie." },
    { "GATELINE","The line at the rich farmer's gate went past @'s house, and @ sold sandwiches." },
    { "NOTBROTHER","A man turned up saying he was somebody's brother. He wasn't, and he stayed, and @ was at the wedding." },
    { "SACK","Somebody left a sack of food on a poor farmer's step, and forgot to take @'s name off it." },
    { "SACKBACK","Years later there was a sack on @'s step, too." },
    { "YELLROCK","There's a rock by the river where people go and yell, and @ keeps it swept." },
    { "YELLWON","# won the yelling, and hadn't said much before that, and hasn't since." },
    { "PARADE","The town had a parade for one farmer, and @ played the drum." },
    { "HATPARADE","The town had a parade for somebody who hid, so they carried the hat." },
    { "STATUE","There's a statue of a farmer by the road, and it looks a lot like @." },
    { "NAMEBARN","Somebody painted the whole town's names on a barn, with something nice next to each. #'s says \"good at soup\"." },
    { "BARNSORRY","# painted a word on somebody's barn, and years later they painted the other side together." },
    { "KNEES","The whole town planned its weddings by a farmer's knees." },
    { "HOWITWAS","An old farmer told the children how it was, and @ held up a lamp so it wouldn't have to stop." },
    { "THEBEAR","An old farmer told everybody about a bear, and @ says there wasn't a bear." },
    { "PUMPRAID","They went to get the pump handle back in the night, and @ came home with a bench." },
    { "PUMPLETTER","Somebody wrote another town a letter so polite they gave the pump back." },
    { "TRADEBACK","Two towns traded @ for a bench, in the middle of the road, with a fiddle." },
    { "ROPEWON","After years of trying, they pulled the other town right over the line, and @ was on the end." },
    { "ROPELOST","The other town pulled everybody over the line, and @ is still picking out grass." },
    { "ROPECUT","Somebody cut the rope at the picnic, and both towns threw them in the creek together." },
    { "UPRIVER","A boat with nobody on it stopped in town, and then went back up the river." },
    { "CAPTAINHAT","# put on a dead captain's hat, and it took a very polite person to get it off." },
    { "CAPTAINBACK","# sailed off in a boat with nobody on it, and came back years later asking for pie." },
    { "BIGTHING","@, # and nine others went hunting for something big, and it wasn't impressed." },
    { "SHENODDED","A farmer and a bear met behind a barn, and both of them went home and told somebody." },
    { "CIRCLE","Something put a circle in a field of oats, and @ saw the lights." },
    { "LADDER","@'s animal went up a very small ladder one night, and came back fatter." },
    { "BOXMAN","A man left a box in a barn, and came back for it years later on a Thursday, and @ says he didn't have a shadow." },
    { "SAUSAGE","@ and # both made the best sausage, officially, and there was a parade about it." },
    { "SOCIETY","@ and # founded the Sausage Society, and rule nine is about @." },
    { "SIGNDOWN","They changed the sign on @'s hall to English, and kept the tuba." },
    { "SIGNUP","They wanted @ to change the sign, and @ couldn't find a ladder." },
    { "MAYPOLE","The next town stole the maypole, and @ bought it back the proper way, by the barrel." },
    { "MAYPOLE2","@ and the others stole the next town's maypole, and for a year there were two." },
    { "TREE","@ brought a whole tree indoors and set fire to it on purpose, and everybody wanted one." },
    { "BREAD","The new bread was soft, and @ went to bed over it until somebody did something." },
    { "HEARTLOAF","Somebody left bread on @'s step in the shape of a heart, and # had opinions." },
    { "CHAIRS","The whole road sat down on chairs to be against something, and @ brought the table." },
    { "SUNUP","They danced till sunup, and @ never did sit down." },
    { "WAKE","@'s uncle had a wake so good that he nearly came." },
    { "SATUP","@'s uncle sat up at his own wake, and asked for his coat back." },
    { "STONEOUT","Somebody pulled up the stone in @'s field, found a tiny shoe, and put it back." },
    { "MILKSTONE","Somebody leaves milk by the stone in @'s field, and gets their barn swept." },
    { "SORRYSTONE","Somebody told a rock in @'s field that they were sorry, and their luck came back." },
    { "PICTURE","The picture in @'s front room cried, and # confessed to a goose." },
    { "HAPPYNOW","The picture in @'s house stopped crying when they fixed the roof, and everybody was glad for it." },
    { "THREEDAY","A wedding went on so long that @ missed two Mondays." },
    { "DUMPLINGS","Somebody ate dumplings until the kitchen gave up, and @'s grandfather saluted." },
    { "BRASS","@'s brass band knows one song, and plays it at everything." },
    { "LYEFISH","@'s fish was ready, and everybody for a mile knew it." },
    { "QUIET","@ and # sat on a step all day and said one word, and it was plenty." },
    { "SKIS","@ came down the hill on two boards, through #'s washing, and out the other side." },
    { "SNOWMAIL","@ took the mail out an upstairs window on two boards in the worst snow there ever was, and came back." },
    { "QUEUE","@ went ahead of # in the line, and it took the whole town an hour to put right." },
    { "TEA","@ and # had tea in the rain, indoors, and somebody finally mentioned it." },
    { "COMMITTEE","@ formed a committee, and somebody else dug the drain." },
    { "REPORT","@ read out a report on the town, and everybody clapped at the wrong place on purpose." },
    { "HILLS","@ showed a farmer how to plant corn with beans and squash, and laughed the whole time." },
    { "NEWNAME","@'s grandmother gave a farmer a name, and everybody laughed, and nobody'll say what it means." },
    { "PEGS","A man came to draw a line through @'s land, and somebody kept moving his pegs." },
    { "LINE","They drew a line through @'s land. @'s family had been there since before there were lines." },
    { "SWAMP","The map says it's a swamp, and @'s family has lived there very dry for years." },
    { "FLAG","The town got a flag, and it has an animal on it, and @ saluted it." },
    { "FACEFLAG","The town put #'s face on its flag." },
    { "HAMVOTE","# painted @ the mayor with a very big nose, and somebody measured it." },
    { "FEETVOTE","# painted the whole town in one picture, and everybody has a big nose." },
    { "ELBOW","They built a straight road, and it goes round #'s kitchen." },
    { "KITCHEN","Sixty people picked up #'s kitchen and carried it over the road, and # didn't stop cooking." },
    { "WRONGPAPER","@ printed that a farmer was dead, and people brought flowers, and he kept them." },
    { "PRINTED","@ printed the truth about #, and everybody bought two copies." },
    { "PRINTED2","@ let # tell it in the paper, and nobody threw anything." },
    { "NOTPRINTED","@ had a story about #, and took the type apart letter by letter." },
    { "NOLETTERE","Somebody put porridge in @'s press, and the next paper came out without any E's." },
    { "SCHOOLWOOD","@ kept school all winter in a room with one stove, and nobody missed a day." },
    { "CAPITALS","One of @'s kids came back in a good coat and asked about the wood." },
    { "COFFIN","A farmer bought a coffin early and reads in it, and @ says it's good advertising." },
    { "DUG","It was a bad winter, and @ couldn't keep up, and # dug all night without being asked." },
    { "NINEVERSE","@ and # argued about the old days until somebody made it a song." },
    { "PLAY","The town put on a play about its own history, and # said everybody's lines." },
    { "PLAQUE","They put up a plaque about the old days, and it's got a word wrong, and @ goes by and winces." },
    { "TREEPLAQUE","They couldn't agree what to put on a plaque, so @ planted a tree." },
    { "TOLDALL","A stranger came asking about something old, and @ finally told it." },
    { "MUSTGO","@'s shop sold everything, down to the sign that said so." },
    { "EAR","@ hit somebody else's ear while explaining what happened to the shop." },
    { "WHOLIT","# knocked a lamp over in @'s house, and it took somebody asking." },
    { "FOURDOORS","They built @ a new house with a door on every side." },
    { "BUCKLE","@ found somebody else's belt buckle in the ashes of the house." },
    { "WINDOW","@ wrote from jail about a window, and # had it fixed." },
    { "THESTREET","@ came home from jail, and somebody walked down the street next to @." },
    { "MUSTWAR","# came after @'s mustache with lard and a comb." },
    { "HALFMUST","Somebody cut off half of @'s mustache in the night, and it was in lard." },
    { "HOLIDAY","@'s holiday got so big that it met itself coming the other way." },
    { "VERSE2","# wanted the second verse of @'s song taken out, and it's the only one anybody knows." },
    { "HEAD","@ got the beast, and then buried the head by lantern light, and wouldn't say why." },
    { "GAVEBACK","@ took the beast's head back out to where it came from, and walked home backwards." },
    { "HALL","@'s club built a hall, with a secret door, and there's a sign pointing to it." },
    { "STEEPLE1","They hung the bell in @'s new steeple, and it was heard in the next town, on purpose." },
    { "FIRSTDAY","@ opened the shop, and nobody came, and then somebody did." },
    { "FIRSTCOIN","@ was offered a fortune for the first coin the shop ever took, and thought about it for years." },
    { "CHAIRCREAK","@ got a house and a chair that somebody was still using." },
    { "MUDFIND","@ found something in the river mud with #'s name on the bottom." },
    { "PETJOB","@'s animal took over #'s job, and does it better." },
    { "PETSUNDAY","@'s animal lay down in the road until it got Sundays off, and so did everybody else." },
    { "THEHOLE","A hole opened up near town, and @ dropped things in it, and nobody heard them land." },
    { "HOLECLOSED","The hole gave everything back, polished, and shut." },
    { "HOLEFOOD","Somebody leaves supper by the hole on Fridays, and @ says it's only polite." },
    { "SLEEPWALK","@ got more done asleep than # does awake." },
    { "SAIDASLEEP","@ said the truth in a nightshirt in front of eleven people." },
    { "HAIRCUT","@ cut #'s hair badly after a long night, and it became the fashion." },
    { "THELOOK","A man came from the city about @'s haircuts." },
    { "WAGER","@ won a bet nobody thought anybody would take, and # is short a cow." },
    { "WAGERLOST","@ lost a bet to # by answering a simple question." },
    { "BETPAPER","@ and # had a bet going for years, until somebody burned the paper." },
    { "MOONBET","Somebody won the moon from @ and # in a bet, and has it in writing." },
    { "TOOTH","@'s bad tooth came out, and it took a friend or an animal." },
    { "TALLTALE","What @ said about # at the pump went round town and came back taller." },
    { "TELLSIT","The whole town told a lie about #, so # told it on stage and got rich on it." },
    { "STOREBABY","A baby was born on the store floor, and @ was no help at all." },
    { "COWNAME","A girl who was named after a cow went to meet the family." },
    { "LIBRARY","@ started a library with nine books, and # kept one until # could read it." },
    { "SIXPAGES","# wrote a book six pages long, and @ has read it forty times." },
    { "SNOWSTORE","Eleven people were snowed in at @'s shop, and the boots changed hands." },
    { "SNOWSECRET","Eleven people were snowed in at @'s shop and told each other everything." },
    { "OAK","@ went up the big oak when they came to cut it down, and wouldn't come out of it." },
    { "OAKSTANDS","The road bends round the big oak, because @ was in it." },
    { "OAKFELL","They cut down the big oak, with @ sitting at the bottom of it." },
    { "ACORN","There's a new oak coming up where the old one was, and @ put a fence round it." },
    { "FIDDLE","There was a fiddle in @'s window that played whoever picked it up." },
    { "FIDDLEGONE","Somebody came for the fiddle after dark and played it to the end, and # heard it too." },
    { "COWCOURT","# and a farmer let a cow decide whose cow it was, and @ was the judge." },
    { "SORRYCALF","The two farmers who fought over a cow shared the calf, and @ got to use the gavel." },
    { "PUMPKIN","Somebody grew a pumpkin so big it got its own tent, and @ held the rope." },
    { "PUMPKINBANG","A pumpkin went off in the night like a cannon, and @ found seeds in the church." },
    { "PUMPKINBOAT","Somebody went down the river in a pumpkin, and the whole town ran along the bank." },
    { "LATELETTER","@ got a letter forty years late. It said to come to the bridge on Sunday." },
    { "THEBRIDGE","@ went to the bridge on Sunday, forty years late, and somebody was there." },
    { "MOTORCAR","@ got a car, and gave # a ride, and # hasn't been the same." },
    { "CARRACE","@'s new car lost a race to an animal that didn't know about it." },
    { "TICKET","@ got the first speeding ticket in the county, and nobody knows how fast it was." },
    { "PARTYLINE","Nine houses shared one telephone wire, and @ found out the hard way." },
    { "NINEBREATHING","# rang everybody at once at two in the morning, and nobody hung up." },
    { "MOVIESTAR","A man made a moving picture in town, and @ died in it nine times." },
    { "THERAKE","@ was famous for a year, and then # wanted a rake back." },
    { "DUMBTAX","@ put in a tax so silly that people fished their hats out of the river to pay it." },
    { "TAXBACK","@ gave a tax back, by hand, out of a bucket." },
    { "SWINDLE","A man in clean gloves ran a bank here for nine days, and @ believed him." },
    { "VAULTPAINT","Somebody asked to see the vault, and it was a painting of one, and @ got the money back." },
    { "DISHES","They caught the man with the painted bank, and he's washing dishes until he's paid @ back." },
    { "LOTS","@ bought the opera house in a town that wasn't there." },
    { "FIRSTONE","@ set out for a town that wasn't there, and turned around, and # said nothing about it." },
    { "OPERA","@ went and built the town on the map, and it's got an opera house and a chicken." },
    { "COWSTOP","The train stops here now, because of a cow." },
    { "WEDSTOP","The train stops here now, because @ and # stood on the track in good clothes with a cake." },
    { "TUESDAYS","@ and # pretended to be married every Tuesday for the train, and then it was easier to be." },
    { "SPY","A man was drawing the bridge in wartime and said he liked birds, and @ asked him which." },
    { "BIRDMAN","The spy with the pencil sent a parcel after, and said the war was stupid." },
    { "BRIDGEFALL","@ went off the bridge in high water, and # jumped in and can't swim." },
    { "EVEN","The river gave back what it took from @, and they called it even." },
    { "BIGFISH","@ nearly got the fish under the ice, and it kept the stool." },
    { "LETGOFISH","@ caught the big fish at last, took out forty hooks, and put it back." },
    { "ATEFISH","@ caught the big fish at last, and it fed the whole town, and @ never went fishing again." },
    { "SWAPS","@ started with a button, and swapped it with #, and was up to a boat in a month." },
    { "SAMEBUTTON","@ swapped a boat, a house and a great deal more for the button @ started with." },
    { "CHECKERS","Somebody sneezed on a game of checkers that @ and # had been playing for years." },
    { "TALKED","@ and # had played checkers for years, and one day the game was gone, and they had to talk." },
    { "LUCKYHAT","A hat blew into town, and everybody who wore it was lucky, starting with @." },
    { "HATWIND","The wind came back for its hat, and @ let go." },
    { "ODDEGG","A farmer sold @ a very odd egg for $2, and it went up from there." },
    { "HATCHLING","An odd egg hatched with the whole road watching, and it picked its farmer." },
    { "WENTWEST","A thing that hatched in a farmer's hat grew up and went west, and @ saw two of them on the hill." },
    { "OUTHOUSE","@'s outhouse was up on a roof one morning, and nobody knows a thing." },
    { "GOOSEROOMS","@ woke up to a goose in every room, and laughed for a week, and is planning something." },
    { "DOLL","@ found a doll in the wall and somebody sewed it a new eye, and now it does the mending." },
    { "DOLLSTAYS","@'s doll walked a mile in the snow to have breakfast at somebody else's house." },
    { "CIRCUSLEFT","The circus went off without one of its own, and @ found it asleep in the barn." },
    { "STAYINROAD","The circus came back for what it had left, and the whole town stood in the road with @." },
    { "TOWNCLOCK","@ built the town a clock, and it's right now and then." },
    { "CLOCKKNEW","@'s clock stopped at a time that hadn't come yet, so the whole town waited up for it together." },
    { "BOTTLE","A letter in a bottle came up the river the wrong way, and @ says it was from a queen." },
    { "THEQUEEN","The queen from the bottle came up the river in a small boat and asked if that was @." },
    { "GOODNIGHT","@ says good night to every stalk of corn, by name, and it grows a foot higher." },
    { "CORNFAIR","It came down to a fly at the corn show, and @ got half a ribbon." },
    { "CORNLOST","@ won the corn show by the width of a fly." },
    { "ACEBACK","# and @ played the game with the fifth ace over again, with everybody's sleeves rolled up." },
    { "CHTEVEN","@ and # cheated each other all night and came out even." },
    { "LIARS","@ and # cheat at cards on a stage now, and people pay for it." },
    { "SHELF","Something of #'s was on @'s shelf for a while, and then it wasn't." },
    { "GIVER","@ gave everything in the house away, including the thing it started with." },
    { "LINEUP","#'s chickens walked home from @'s in a line, and nobody had to say anything." },
    { "ROADCOOP","There's a chicken coop in the middle of the road, and wagons go around it, because of @ and #." },
    { "HAYGIFT","Somebody filled #'s barn with hay the winter after the fire, and # never found out who." },
    { "HAYSMELL","They followed a smell of smoke all through town, and @ was at the end of it." },
    { "HAMS","# thanked @ every fall for hay @ never gave, until @ couldn't eat any more ham." },
    { "DOGKNEW","A dog growled at a funeral, and the sheriff asked @ one question." },
    { "KNOCKED","@ walked to the jail one night and knocked until they let @ in." },
    { "BUBBLE","There was soap in #'s pie at the fair, and the judges blew bubbles till dark." },
    { "PIESOAP","@ and # sell a soap that looks like a pie, and it started with a crime." },
    { "NINEMIN","Somebody got @ out of jail with a nine-minute speech, and forgot half of it." },
    { "FILECAKE","@ got out of jail by way of a file in the supper." },
    { "STOODTHERE","A letter came that said @ never did it, and the whole town stood at @'s gate with its hats off." },
    { "SAIDHI","@ came home from jail and stood in the road until somebody said hello." },
    { "NINESEC","The bank locked itself, and @ opened it in nine seconds, and nobody asked." },
    { "TWELVE","Twelve people who let @ go were very sorry about it, and brought # a pie each." },
    { "LIKEDAY","Everybody in town did what they liked for one day, to show @, and it was cows by noon." },
    { "TROUGH","Somebody sat up all night for the thing in @'s barn, and one of them fell asleep first." },
    { "TUESHAM","The town leaves a ham by the river every Tuesday for something with teeth, and it leaves the barns alone." },
    { "CHOIR","Something sat at the edge of the woods every night, and somebody sang to it." },
    { "STICK","@ went back to the river after almost drowning in it, and threw a stick at it." },
    { "PENNY","@ got bitten and has made more from it than from corn." },
    { "LEGBOOK","@'s leg is in a doctor's book, and it's gotten bigger every printing." },
    { "MASTERS","People came from three counties to learn from @, who didn't care for it." },
    { "SPOON","# got better than @ on a Wednesday, and @ gave # the spoon." },
    { "TUBA","@ loved #, and # married somebody else, and @ took up something loud." },
    { "LETTERHOUSE","@ mailed a love letter to the wrong house, and the whole store cried." },
    { "LETBENCH","Somebody walked here from another town over a letter @ wrote to somebody else." },
    { "SWIM","@ pulled # out of the river, and has been watching # like a hawk ever since." },
    { "HALFLADDER","@ and # sawed a ladder in half, and it took somebody else to get it back up." },
    { "STEP","@ finally got what @ always wanted, and sat down on the step to think about it." },
    { "RUMOUT","Somebody said the rumor about @ was really about them, and got teased for a year." },
    { "NETS","Somebody made up a bigger rumor so people would forget about @, and half the town fell for it." },
    { "STAIR","There's a stair under @'s barn, and nobody who ever lived here made it." },
    { "PROP","@ dug so much that they had to put posts under #, and # has a view now." },
    { "TABLE4","There's a light on some nights under @'s barn, and a plate that comes back clean." },
    { "NOTYET","They started @'s funeral with @ still talking in the hole." },
    { "BRICKS","After the Great Fire somebody paid for the first load of bricks, and @ laid them a bit crooked." },
    { "SOUPLINE","After the Great Fire everybody stood in one line for soup, and @ was at the front, twice." },
    { "CIGARCAT","Somebody found the cat after the Great Fire. It was on the church roof." },
    { "WALL","There's one black wall left from the Great Fire, and @ and # won't let anybody touch it." },
    { "CREEKSING","Two churches had one picnic with a creek down the middle, because of @ and #." },
    { "CAKE","@'s church and #'s church looked up what they split over, and it was cake." },
    { "PEWGOATS","There are animals in the pews of the old church, and @ still opens up on Sundays." },
    { "QUIETCHURCH","@ and somebody else sat in an empty church and nobody preached, and the week after there were four." },
    { "NINEGOOD","The whole town was good for nine days after @'s sermon, and then somebody dropped an anvil." },
    { "OVERCLUB","@'s club meets once a year to say it's over, and it's never been bigger." },
    { "OWL","@ sold the club's owl, and it knows everything." },
    { "TWOOFUS","Nobody came to @'s holiday but one, and they danced, and then you could hear doors." },
    { "ROPES","@ and # were going to fight again, with ropes and pie and seats." },
    { "THIRD","@ and # trained two years for a third fight, and then the bell rang for supper." },
    { "SMALLTHING","@ did the one thing, and then # went and did one too." },
    { "KNOCKTWO","The ghost at #'s finished what it came for and left, and # couldn't sleep for the quiet." },
    { "SCRUB","They caught @ at it, and painted a word on the wall, and # came with a brush." },
    { "SHAMPOO","Somebody wrote SHAM on @'s wall, and now @ sells shampoo." },
    { "GAPBENCH","There's a gap in the street with a bench in it, and @ is on the bench." },
    { "GAPCORN","Somebody planted corn where a shop used to be, and it came up fine." },
    { "ONEBIRD","One pigeon stayed behind out of all of them, and it got a barn to itself." },
    { "LASTBIRD","The last pigeon there ever was lived in a barn here, and ate a museum man's notes." },
    { "CRUNCH","The year of the grasshoppers they ate the grasshoppers, and @ said it was mostly crunch." },
    { "ENOUGH","The year of the grasshoppers one cellar went round the whole town, and @ still can't work out how." },
    { "RUG","Forty rabbits stayed at @'s after the prairie fire, and left all at once, like a rug." },
    { "FORTY","Every house in town has a rabbit called Forty, since the prairie fire." },
    { "HOOFPRINT","@ moved away, and everybody signed the letter, and so did a horse." },
    { "FIRSTSALE","@ opened a shop and moved one jar to the left all morning until somebody came in." },
    { "PENNYWAR","@ and # went down a penny each until they were paying you to come in." },
    { "POINTY","@ went up to finish the steeple and looked down, and had to be sent soup." },
    { "SHOUT","@ changed the name of the paper, and had to stand by the pump and shout it." },
    { "STEWWALL","# brought a stew to somebody who'd been left, and it was all right if they threw it." },
    { "CLOCKLETTER","Somebody wrote a letter about a clock to the wife who left, and she wrote back." },
    { "CATTUBA","@ marched backward into the river with a tuba." },
    { "COWBAND","Two bands had a contest here until the cows came down to listen." },
    { "BIRDWORD","@ made a clock with a bird that swears." },
    { "THIRTEEN","All of @'s clocks struck thirteen at once one night." },
    { "CANOE","An old trapper came out of the woods, and @ and # both said he was their grandfather." },
    { "BACKEND","The old trapper went back to the woods." },
    { "CHEESE","@ made a cheese so strong that people crossed the street." },
    { "BOOTCHEESE","A man came from Paris for @'s cheese, and the secret was #'s boots." },
    { "SMALLMAN","@ caught a leprechaun under a bucket, and # said it was a frog." },
    { "PIPE","A leprechaun came back to town for his pipe." },
    { "ROW","Nineteen of @'s family came over from Ireland hungry, and moved in." },
    { "FORTYONE","A girl came back with forty-one potatoes, because she'd counted them." },
    { "DUCKSOUP","@ made duck soup but couldn't kill the duck, so it swam in it." },
    { "DUCKWED","@'s duck got married, and fourteen aunts came from Poland for it." },
    { "WELLCHURCH","@ carved a church underground, like the one back home in Poland." },
    { "HOTBOX","@ built the town's first sauna, and people lay in the snow after." },
    { "HOTPEACE","Two towns settled a fight over a creek in @'s sauna, in nine minutes." },
    { "RUNE","@ found a rock with Viking writing on it, or carved one." },
    { "HILLSHIP","A storm blew down a tree, and there was a Viking ship under it." },
    { "LORD","@ turned out to be an English lord, with a castle full of debts." },
    { "JAM","There's a suit of armor in a barn here with a ghost in it, and it eats jam." },
    { "SEEDSTORY","@'s grandmother shares her old corn seeds with anybody who learns the story." },
    { "BLUEROW","In a year when all the corn died, only @'s grandmother's came up." },
    { "FELLSTAR","@ told the town the old stories about the stars, and one fell." },
    { "BALLOON","A balloon landed on a farm here, with a man and a sheep in it." },
    { "UPTHERE","Somebody from here went up in a balloon." },
    { "BUNKGHOST","There's a ghost in a bunkhouse near here that folds the shirts." },
    { "BOSSPLAY","Some farm workers put on a play about their boss, and @ played him." },
    { "FOXHILL","Somebody's wife went out every night to watch a family of foxes." },
    { "CRATE","Women stood on a crate by the pump and asked for the vote, and @ threw cabbages." },
    { "SHEVOTED","A woman here voted before it was allowed." },
    { "TINKER","A kid here took a clock apart to see how it worked, and then everything else." },
    { "WIRE","A kid ran a telegraph wire along the fence to @'s house." },
    { "TUB","A kid in town had a friend that only the kid and the dog could see." },
    { "TUBCHAIR","There's a chair at one farm that nobody sits in, and the dog brings it sticks." },
    { "FLATS","A man from a town that burned down long ago bought flour from @, and # went after him." },
    { "LASTDANCE","# heard the ghost town's fiddle one last time." },
    { "PLANK","Two towns built half a bridge each, and the halves didn't meet." },
    { "HANDS","A woman read @'s hand, and @ tore up the stairs looking for luck." },
    { "TENT","The fortune @ got came true, and the woman says she makes them up." },
    { "CANNON","@ ordered a cannon for the town, by mail." },
    { "BANDSTAND","The army came for the cannon, and went home without it." },
    { "LIGHTNING","@ gave the whole town electric shocks for their health, and # was too polite to complain." },
    { "PETE","@ got the whole town up at five to act out one perfect morning from sixty years ago." },
    { "SQUARE","@ sewed the wrong square into the town's quilt, on purpose." },
    { "EXTRALAMP","Some nights @ counts one more street lamp than the town has." },
    { "RIVERJUMP","@ went over the river in the air, and # sold tickets." },
    { "RIVERWET","@ tried to go over the river in the air and went in it instead." },
    { "RAMPVIEW","@ built a ramp so high that people just go up it to look at things." },
    { "RAMPFLY","@ left town by air and came back by wagon." },
    { "RAFTGONE","The raft got away with people on it, because of @ and # and a rope." },
    { "RAFTCAPTAIN","Somebody finally got the raft in while @ and # held the rope and yelled." },
    { "RAFTEND","@ owns one end of the raft and # owns the other." },
    { "RAFTMID","The middle of the raft doesn't belong to @ or #, and it's going fine." },
    { "RAFTHALF","@ and # sawed the raft in half, and both halves go in circles." },
    { "WHEELFISH","Something lived in the mill for a week, and @ named it." },
    { "WHEELBITE","Something in the mill bit somebody who was trying to help @." },
    { "JUSTWHEAT","@ went back to putting wheat in the mill." },
    { "FENCEFLOUR","@ ground up a fence, and pigs from three towns came to eat it." },
    { "BREADTRIAL","They put @'s bread on trial, and it wouldn't break." },
    { "OURFISH","@ knows a fish that's bigger than the boat, and they're on good terms." },
    { "FISHBOAT","Something in the river ate @'s boat." },
    { "FISHVOTE","There's a fish in the river with a tab at the store, and @ pays it." },
    { "FISHWAGON","# sold the fish in the river, and the fish got a wagon out of it." },
    { "HELDBELT","@ got through a Sunday in the river, and won't say how." },
    { "SWIMMER","@ learned to swim in one afternoon and nobody could stop it." },
    { "ICEOUT","@ walked home off the ice, in small steps." },
    { "ICELOST","What @ took out on the ice is still in the river." },
    { "MOVEDUP","@ went to live out at the edge of town to get away from everybody." },
    { "STAYEDDOWN","@ almost moved away from everybody, but somebody asked them not to." },
    { "WISEONE","People stand in line to ask @ things, and @ says \"I don't know.\"" },
    { "CAMEDOWN","@ came back to town for soup and stayed." },
    { "BATHOLE","@ blew a hole at the edge of town, and there are bats in it now." },
    { "BOOMROAD","@ blew up the street by accident, and it goes around that too now." },
    { "STRAIGHT","@ found out the road was straight the whole time if you tilt the map." },
    { "GRAYSEAM","Somebody looked down @'s well, and @ stopped yelling at spoons." },
    { "WELLFILLED","They filled in @'s well, and after a while @ could write again." },
    { "HOTWATER","@ went to the hot springs shaking and came home steady." },
    { "PUMPHANDLE","Somebody took the handle off the pump, and the kids on that street learned to add." },
    { "WOODBARREL","@ keeps the cider in wood now, and # knows what day it is." },
    { "GRAYBUTTON","They boiled @'s prize cider down to nothing, and there was a gray button in the cup." },
    { "SWEETCIDER","@'s cider is in stores now, and people who like it can't remember why." },
    { "RIVERSFAULT","They found out whose fault the bridge was. It was the river's." },
    { "HAMMERS","Everybody in town got a hammer and went at the bridge at once." },
    { "LONEBRIDGE","# built a whole bridge at night, and @ held the lamp." },
    { "GOOSEHERO","The goose that pulled @ out of the river has been thanked." },
    { "GOOSESTONE","There's a stone by the river for the goose that saved @." },
    { "GOOSEWELL","@'s goose got better, and the doctor has a scar." },
    { "NOTOLL","@ charged a penny to cross the bridge for one day." },
    { "BRIDGEBOOK","@ sits on the bridge and writes down everybody who crosses it." },
    { "BRIDGEHOUSE","You have to knock to cross the bridge, because @ lives on it." },
    { "PIANOHOME","The flood left a piano at @'s, and somebody rowed it home." },
    { "FISHPIANO","The flood left a piano at @'s, and there's a fish in the low notes." },
    { "PIANOWALL","After the flood @ gave # a piano for some firewood." },
    { "HIGHWATER","There's a line in town to show how high the water came, and it's too high, because of @ and #." },
    { "STOODBY","Somebody stood by @ over the lead, and then everybody did." },
    { "NEWWELLS","# dug all the new wells and said sorry to @ from the bottom of one." },
    { "LEADSTATUE","They put up a statue of @ for finding the lead. It was made of lead." },
    { "PUMPNAME","The new pump has @'s name on it." },
    { "PIPETALK","@ found out that what # says to the faucet comes out of @'s." },
    { "PIPESUPPER","@ and # have supper together, on account of the pipes." },
    { "FROGPOND","Somebody dug the frogs a pond, and they left @ alone." },
    { "SINKHOUSE","#'s house is on the old swamp, and it's a story shorter every spring." },
    { "HOLEWATCH","@ held the river back all night with whatever fit in the hole." },
    { "HOLESAT","# sat on the hole in the river wall and saved the town, laughing at @." },
    { "SMELLYBATH","People pay to sit in the water at @'s, and # won't get out of it." },
    { "SEASALT","The whole town ate salt from the sea, and @ took off the scarf." },
    { "SCARVES","Everybody wore a scarf in July, so nobody asked @ about the neck." },
    { "BELIEVED","Everybody started doing what @ said, and # said it was their idea." },
    { "PAMPHLET","There's a pamphlet of @'s under every short table leg in town." },
    { "CREDITED","@ got a certificate for being right first. It's in the outhouse, where everybody'll see it." },
    { "UNCREDITED","A man from somewhere else got famous for what @ said." },
    { "NODDER","A man was selling @'s idea, until @ had a word with him." },
    { "REMEMBERED","# remembered how to do a thing the whole town forgot, and it only cost an eyebrow." },
    { "NOTTHAT","# tried to bring back something the town forgot, and made something else." },
    { "ATTICLIST","A list of everybody somebody's mother didn't like got read out, and @ was on it twice." },
    { "LOUDLAUGH","Somebody laughed so loud at @'s book that it's in the next one." },
    { "BADREVIEW","@'s book got the worst review the paper ever printed, and sold out." },
    { "GOODREVIEW","The paper says @'s book is the best one ever. The paper forgot a word." },
    { "BECAMEBOOK","Half the town thinks somebody in @'s book is real, and says hello." },
    { "FORGOTFLOUR","Somebody forgot a sack of flour on @'s porch so loudly that people clapped." },
    { "BEANFIRST","@ brought one bean to supper, and it's the only thing anybody remembers." },
    { "POTROUND","One pot has been going back and forth from # to @ for years, and it's never been empty." },
    { "POTHID","Somebody hid the pot, and @ and # looked for it until they forgot why." },
    { "POTMONEY","Somebody left $3 in the pot @ and # pass back and forth, and neither one will touch it." },
    { "BURNEDLIST","# burned the list of who didn't share in the hungry winter." },
    { "READLIST","# read out who shared and who didn't in the hungry winter, with the dates." },
    { "SAIDFIRST","Everybody stood up and said what they'd hidden in the hungry winter, and then ate it." },
    { "WORDSRIVER","The whole winter's talk went down the river, and they still know about it downstream." },
    { "HEARDWORDS","@ heard in April what # said in January." },
    { "NICESNOW","Somebody said something nice into the snow, and # heard it in May." },
    { "YOURBARREL","The tavern ran dry, and somebody rolled in their own barrel and got sung to." },
    { "CHECKERSZ","The town was sober for a month, and all the checkers are in the creek." },
    { "BARNBREW","Somebody made whiskey behind a barn, and @ used it to clean the plow." },
    { "BARNBOOM","A barn door went over the church, and the tavern smelled it and got jealous." },
    { "SATDOWN","@ and # sat down and did the math, and shook on it." },
    { "NINEROWS","@ paid # back in rows of corn." },
    { "TWOMUSTACHES","@ hid from # behind a mustache for a year, and it helped." },
    { "RENTBACK","# pays eggs to live in the house @ took." },
    { "LEANHOUSE","# built a little house right next to the one @ took, and it leans on it." },
    { "BOUGHTBACK","Somebody bought #'s house back from @ and left the key in the door." },
    { "PAIDCOMPANY","@ pays people to sit in that house and make noise." },
    { "PUTIN","Everybody was taking their money out of the bank, and somebody walked in and put some in." },
    { "GOTCHAIR","The bank ran out of money and started giving out the chairs." },
    { "LINESOUP","People stood in line for their money all day and spent it on soup." },
    { "NEWWORD","Somebody fell in the pump on purpose so people would quit saying @." },
    { "SIGNWORD","There's a sign on the store explaining @'s name, and it doesn't help." },
    { "NICEWORD","@ got tired of being an insult and became a compliment." },
    { "LEGDRAWER","# has a wooden leg with a drawer in it, and nobody's allowed to ask." },
    { "LEGRACE","# won a race on a leg that used to be a table's." },
    { "RAINLEG","Half the county plants by #'s leg." },
    { "SANDWICH","They found @'s lunch inside the biggest thing in town." },
    { "NOTCLOSE","Everybody danced at the new building, but not too close." },
    { "YOURROCK","A rock from the old street is holding up the left side of what @ is building." },
    { "ELEVENFEET","# made them move the whole thing eleven feet, and was right." },
    { "HELDROPE","Somebody held the rope for @ and went up with it." },
    { "NOFILE","Somebody brought @ a pie in jail, and the sheriff ate it looking for the file." },
    { "UNDERBARN","The money from @'s robberies was under a barn the whole time, and somebody plowed around it." },
    { "BOOTS","The wagon money went for boots. People looked down, all over town." },
    { "FOLDEDLIST","# has a list of who else was in it, and hasn't unfolded it." },
    { "SHOTHAT","Somebody shot a hat off a robber, and it's on the wall at the tavern. Nobody's claimed it." },
    { "YOURSOCKS","The robbers got the wagon again, and now have a lot of socks." },
    { "DRIVERSOCKS","The wagon driver likes this town because of socks." },
    { "BANKERFACE","Everybody held up the drawing of the robber next to the banker." },
    { "NICEHORSE","There's a drawing of a very nice horse in the bank, where the robber should be." },
    { "SHAREDCELL","@ and # each got turned in for the bank, and came out friends." },
    { "SOUPSACK","The one who shot # was bringing the soup." },
    { "SOUPTRAIL","They caught one of the robbers by following a trail of soup from #'s step." },
    { "SOLDSHOVELS","Everybody dug for a fortune at @'s mine, and the one selling shovels made it." },
    { "POCKETPIECE","Somebody came up from @'s mine with one piece in a pocket, and never went back." },
    { "FOUNDBOTTOM","Somebody found the bottom of @'s mine the quick way." },
    { "SENTBOARDS","Somebody sent boards to hold up @'s mine without being asked. They're holding." },
    { "LAMPOUT","# sat outside all summer with a lamp from the mine, and then blew it out." },
    { "READPRICE","Somebody read the price tag on @'s flowers out loud, in the street." },
    { "LOWPART","The people from the mine sang at #'s window for nine days, in parts." },
    { "WINDOWSANDWICH","The fight at the mine ended because of a sandwich through #'s window." },
    { "BOTHSIDES","It rained on the strike, and somebody sold umbrellas to both sides." },
    { "CLOCKUP","Somebody went down the hole after @'s clock, and came up with a cat." },
    { "PUMPDOWN","The town pump is in the hole where @'s house was." },
    { "CLOCKPARK","People eat lunch by the hole where @ lived and listen to the clock." },
    { "YELLEDTIME","Somebody yelled the time down the hole, and @'s clock has been right since." },
    { "EXTRAVERSE","There's a verse of the song nobody up here wrote. @ sings it at weddings." },
    { "HAMMERED","They nailed the boards shut at the bottom of the mine, from both sides." },
    { "QUIETSUNDAY","Nobody stamps their feet on Sunday, because of who's under there. @ gets a fish." },
    { "SMELLSTOPPED","@ writes letters to whoever lives under the mine." },
    { "BETTERPAN","Somebody sent a pie down the mine, and @ got a better pan back." },
    { "DOGWON","The dog that saved @ got a statue, a sash and its own chair in the tavern." },
    { "DOGSECOND","The dog that saved @ got a statue." },
    { "NINETIMES","People pay to watch a dog pull @ out of the creek." },
    { "FOURHOME","Somebody took four cats off @'s hands, and @ didn't notice until fall." },
    { "CATPARADE","Every cat at @'s followed somebody with a can to the next town over." },
    { "YOUREACHAIR","Somebody went in to help @ with the cats and got sat on until Thursday." },
    { "TRYTHEDOOR","@ nailed the window shut and got a thank you note." },
    { "GARLICTOWN","The whole town smelled like garlic for a year, and # bought a horse." },
    { "VIENNA","@ woke up pale, and talked about Vienna, where @ has never been." },
    { "SATNEXT","Nobody would sit by @ in church, until somebody did." },
    { "SAIDSORRY","# stood up in church and told @ they were sorry, and it caught on." },
    { "OLDLETTERS","There were letters in the empty house to everybody's grandparents, and @ kept theirs." },
    { "VIOLETS","Somebody burned the letters from the empty house, and @ says it smelled like violets." },
    { "LOUDSIGN","Somebody did what @'s sign said so loudly that it turned into a parade." },
    { "SMALLSIGN","Somebody put a sign under @'s sign that said WHY." },
    { "ALLBADGES","Everybody in town got a badge, and they all wrote each other down for @." },
    { "ONECELL","Forty people went to jail at once for @, and there was one bed." },
    { "CELLMATES","@ had company in jail, and hasn't stopped talking about it." },
    { "WASWINNING","@ got bought out of jail and was mad about it." },
    { "GYPTRADE","The Gypsies came through and traded a horse for a hat. @ said it couldn't be done." },
    { "GYPSONG","A Gypsy named Mirela played the fiddle for the whole town, and @ was in the front." },
    { "GYPSUMMER","@ went off with the Gypsies for a summer to play the fiddle, and came home with a ring in one ear." },
    { "GYPSTAYED","@ got good at the fiddle and nearly left with the Gypsies." },
    { "GYPWINTER","The Gypsies stayed all winter. There wasn't a leaky pot left in town." }
};
/* End comma spacing override */

/* ═══ a year inside everybody's head ════════════════════════════════════ */

int in_range(int n,int size);
/* what a deed says. The ones from the talebooks have their words over there */
const char* deed_words(int kind,int x) { return kind==DEEDTALE?tale_lines[in_range(x,TALELINES)?x:0].text:deed_table[kind].text; }
void tale_hook(int kind,int a,int b,int thing);
int tales_fine();
void deed_text(char* text,const struct deed* d) {
    if (d->kind<0||d->kind>=DEEDKINDS) { return; }
    world_story(text,deed_words(d->kind,d->thing),d->a,d->b,deed_table[d->kind].what,d->thing);
}
/* the nth deed ever, or NULL when nobody remembers that far back */
struct deed* deed_at(int n) { return n<0||n>=world.deeds||n<world.deeds-DEEDS?NULL:&world.deed[n%DEEDS]; }
#define LOUDEST 4 /* lines in the town's book every year */
void deed_add(int kind,int a,int b,int x) {
    struct deed *d=&world.deed[world.deeds%DEEDS];
    char text[300];
    d->year=world.now;d->kind=kind;d->a=a;d->b=b;d->thing=x;world.deeds++;tale_hook(kind,a,b,x);maybe_coin(kind,a);
    if (deed_table[kind].loud==0||(world.loud>=LOUDEST&&deed_table[kind].loud<90)||rand_range(1,100)>deed_table[kind].loud) { return; }
    world.loud++;text[0]='\0';deed_text(text,d);town_log(world.now,deed_table[kind].color,text);
}

/* ─── who's who ─────────────────────────────────────────────────── */

int rec_of(int i) { return i==TOWNYOU?RECYOU:i<0?RECNONE:world.soul[i].rec; }
int spot_of(int rec) { int n;for (n=0;n<TOWNSPOTS&&rec>RECYOU;n++) { if (town.who[n].used&&world.soul[n].rec==rec) { return n; } } return NOBODY; }
void feel_add(int a,int b,int change) { if (a>=0&&b>=0&&a!=b) { world.feel[a][b]=(signed char)keep_between(world.feel[a][b]+change,-100,100); } }
void soul_memory(int i,int kind,int about,int weight) {
    struct soul *s;
    int n,at=0;
    if (i<0||!town.who[i].used||resident_age(i,world.now)<5) { return; }
    s=&world.soul[i];
    for (n=1;n<MEMORIES;n++) { if (abs_val(s->weight[n])<abs_val(s->weight[at])) { at=n; } }
    if (abs_val(s->weight[at])>abs_val(weight)) { return; }
    s->memory[at]=kind;s->about[at]=about;s->when[at]=world.now;s->weight[at]=weight;
}

/* the oldest one nobody tells stories about makes room */
int free_record() {
    int n,k,best=0;
    for (n=RECYOU+1;n<RECORDS;n++) { if (!world.rec[n].used) { return n; } }
    for (n=RECYOU+1;n<RECORDS;n++) { if (world.rec[n].fate!=FATEHERE&&(!best||world.rec[n].gone<world.rec[best].gone)) { best=n; } }
    for (n=0;n<RECORDS;n++) {
        struct record *r=&world.rec[n];
        if (r->father==best) { r->father=0; }
        if (r->mother==best) { r->mother=0; }
        if (r->spouse==best) { r->spouse=0; }
    }
    for (n=0;n<DEEDS;n++) { if (world.deed[n].a==best) { world.deed[n].a=0; } if (world.deed[n].b==best) { world.deed[n].b=0; } }
    for (n=0;n<RELICS;n++) { if (world.thing[n].maker==best) { world.thing[n].maker=0; } if (world.thing[n].owner==best) { world.thing[n].owner=0; } }
    for (n=0;n<BEASTS;n++) { if (world.beast[n].killer==best) { world.beast[n].killer=0; } }
    for (n=0;n<PLOTS;n++) { if (world.plot[n].owner==best) { world.plot[n].owner=0; } if (world.plot[n].ran==best) { world.plot[n].ran=0; } }
    for (n=0;n<SECTS;n++) { if (world.sect[n].founder==best) { world.sect[n].founder=0; } if (world.sect[n].preacher==best) { world.sect[n].preacher=0; } }
    for (n=0;n<SONGS;n++) { if (world.song[n].a==best) { world.song[n].a=0; } if (world.song[n].b==best) { world.song[n].b=0; } if (world.song[n].writer==best) { world.song[n].writer=0; } }
    for (n=0;n<FEASTS;n++) { if (world.feast[n].a==best) { world.feast[n].a=0; } if (world.feast[n].b==best) { world.feast[n].b=0; } }
    for (n=0;n<IDEAS;n++) { if (world.idea[n].first==best) { world.idea[n].first=0; } }
    for (n=0;n<BOOKS;n++) { struct book *b=&world.book[n];if (b->writer==best) { b->writer=0; } if (b->a==best) { b->a=0; } if (b->b==best) { b->b=0; } }
    for (n=0;n<DEBTS;n++) { if (world.debt[n].who==best||world.debt[n].to==best) { mem_set(&world.debt[n],0,sizeof(struct debt)); } }
    for (n=0;n<WORKSITES;n++) { if (world.site[n].boss==best) { world.site[n].boss=0; } if (world.site[n].who==best) { world.site[n].who=0; } }
    gang_drop(best);if (world.mine.owner==best) { world.mine.owner=0; }
    for (n=0;n<PETS;n++) { if (world.pet[n].owner==best) { world.pet[n].owner=0; } }
    if (world.decree.by==best) { world.decree.by=0; }
    if (world.night.rec==best) { world.night.rec=0; } if (world.night.blamed==best) { world.night.blamed=0; } for (n=0;n<4;n++) { if (world.night.guess[n]==best) { world.night.guess[n]=0; } }
    for (n=0;n<WORDS;n++) { if (world.word[n].rec==best) { world.word[n].rec=0; } }
    for (n=0;n<GHOSTS;n++) { if (world.ghost[n].used&&(world.ghost[n].rec==best||world.ghost[n].about==best)) { mem_set(&world.ghost[n],0,sizeof(struct ghost)); } }
    for (n=0;n<SCHEMES;n++) { if (world.scheme[n].boss==best||world.scheme[n].target==best||world.scheme[n].helper==best) { mem_set(&world.scheme[n],0,sizeof(struct scheme)); } }
    for (n=0;n<TALES;n++) { struct tale *t=&world.tale[n];if (t->a==best||t->b==best) { mem_set(t,0,sizeof(*t)); } if (t->from_a==best) { t->from_a=0; } if (t->from_b==best) { t->from_b=0; } }
    for (n=0;n<PAPERYEARS;n++) {
        int k;
        if (world.issue[n].editor==best) { world.issue[n].editor=0; }
        for (k=0;k<PAPERLEADS;k++) { if (world.issue[n].a[k]==best) { world.issue[n].a[k]=0; } if (world.issue[n].b[k]==best) { world.issue[n].b[k]=0; } }
    }
    for (n=0;n<FIGHTLOG;n++) { if (world.fight[n].a==best) { world.fight[n].a=0; } if (world.fight[n].b==best) { world.fight[n].b=0; } }
    for (n=0;n<CLUBS;n++) { if (world.club[n].founder==best) { world.club[n].founder=0; } if (world.club[n].leader==best) { world.club[n].leader=0; } }
    for (n=0;n<CRIMES;n++) { if (world.crime[n].who==best||world.crime[n].victim==best||world.crime[n].suspect==best) { mem_set(&world.crime[n],0,sizeof(struct crime)); } }
    for (n=0;n<RUMORS;n++) { if (world.rumor[n].about==best||world.rumor[n].from==best) { mem_set(&world.rumor[n],0,sizeof(struct rumor)); } }
    for (n=0;n<TOWNSPOTS;n++) {
        for (k=0;k<MEMORIES;k++) { if (world.soul[n].about[k]==best) { world.soul[n].about[k]=0; } }
        if (world.soul[n].love==best) { world.soul[n].love=0; }
    }
    mem_set(&world.rec[best],0,sizeof(struct record));
    return best;
}
void soul_clear(int i) {
    int n;
    mem_set(&world.soul[i],0,sizeof(struct soul));
    for (n=0;n<TOWNSPOTS;n++) { world.feel[i][n]=world.feel[n][i]=0; }
}
void soul_start(int i,int year) {
    struct soul *s=&world.soul[i];
    struct record *r;
    int n;
    soul_clear(i);world.now=year;
    s->rec=free_record();r=&world.rec[s->rec];
    r->used=1;r->name=town.who[i].name;r->family=town.who[i].family;r->person=town.who[i].person;
    for (n=0;n<NATURES;n++) { s->nature[n]=(rand_range(0,100)+rand_range(0,100))/2; }
    s->nature[NATURETEMPER]=keep_between(s->nature[NATURETEMPER]/2+hidden_sum(&r->person,HIDTEMPER)*12,0,100);
    for (n=0;n<NEEDS;n++) { s->need[n]=rand_range(40,80); }
    for (n=0;n<SKILLS;n++) { s->skill[n]=year-r->person.born<14?0:smaller(rand_range(0,9),rand_range(0,9)); }
    s->stress=rand_range(5,40);s->likes=rand_range(0,GOODCOUNT-1);s->hates=(s->likes+rand_range(1,GOODCOUNT-1))%GOODCOUNT;
    s->wish=rand_range(0,WISHES-1);s->pantry=rand_range(4,12);
    if (year-r->person.born>=14) { ideas_pack(i,year); }
}
/* kids are a mix of their parents, plus something nobody can explain */
void soul_inherit(int i) {
    const struct resident *kid=&town.who[i];
    struct soul *s=&world.soul[i];
    int n;
    if (kid->father<0||kid->mother<0) { return; }
    for (n=0;n<NATURES;n++) {
        if (n==NATURETEMPER) { continue; }
        s->nature[n]=keep_between((world.soul[kid->father].nature[n]+world.soul[kid->mother].nature[n])/2+rand_range(-24,24),0,100);
    }
    world.rec[s->rec].father=rec_of(kid->father);world.rec[s->rec].mother=rec_of(kid->mother);world.rec[s->rec].person=kid->person;
    world.feel[i][kid->father]=(signed char)rand_range(20,80);world.feel[i][kid->mother]=(signed char)rand_range(30,90);
    world.feel[kid->father][i]=(signed char)rand_range(40,95);world.feel[kid->mother][i]=(signed char)rand_range(50,95);
    soul_memory(kid->father,MEMKID,s->rec,40);soul_memory(kid->mother,MEMKID,s->rec,50);
}
void soul_undo(int i) { mem_set(&world.rec[world.soul[i].rec],0,sizeof(struct record));soul_clear(i); }
void soul_married(int a,int b,int year) {
    int n;
    if (year<=0) { return; }
    world.now=year;
    world.rec[rec_of(a)].spouse=rec_of(b);world.rec[rec_of(b)].spouse=rec_of(a);
    world.rec[rec_of(b)].family=town.who[b].family;
    world.feel[a][b]=(signed char)bigger(world.feel[a][b],rand_range(35,85));world.feel[b][a]=(signed char)bigger(world.feel[b][a],rand_range(35,85));
    deed_add(DEEDWED,rec_of(a),rec_of(b),-1);
    soul_memory(a,MEMWED,rec_of(b),45);soul_memory(b,MEMWED,rec_of(a),45);
    world.soul[a].love=world.soul[b].love=0;
    for (n=0;n<TOWNSPOTS;n++) {
        int who=town.who[n].used?world.soul[n].love:0;
        if (!who||(who!=rec_of(a)&&who!=rec_of(b))) { continue; }
        deed_add(DEEDLOVE,rec_of(n),who,-1);soul_memory(n,MEMLOVE,who,-60);world.soul[n].love=0;
        feel_add(n,who==rec_of(a)?b:a,-35);
    }
}

/* whoever they liked best gets their things. If they liked nobody, the river does */
void things_from(int i) {
    int n,k,heir,rec=rec_of(i);
    for (n=0;n<RELICS;n++) {
        struct thing *t=&world.thing[n];
        if (!t->used||t->owner!=rec) { continue; }
        heir=town.who[i].spouse;
        for (k=0;k<TOWNSPOTS&&heir==NOBODY;k++) { if (town.who[k].used&&k!=i&&(town.who[k].father==i||town.who[k].mother==i)) { heir=k; } }
        for (k=0;k<TOWNSPOTS&&heir==NOBODY;k++) { if (town.who[k].used&&k!=i&&world.feel[i][k]>=50) { heir=k; } }
        if (heir!=NOBODY&&heir!=i) { deed_add(DEEDLEFT,rec,rec_of(heir),pack_thing(n));t->owner=rec_of(heir); }
        else { deed_add(DEEDLOST,rec,0,pack_thing(n));t->owner=0; }
    }
}
void soul_gone(int i) {
    struct soul *s=&world.soul[i];
    struct record *r=&world.rec[s->rec];
    int n,best=0;
    if (!s->rec||!r->used) { return; }
    for (n=1;n<SKILLS;n++) { if (s->skill[n]>s->skill[best]) { best=n; } }
    debts_of_gone(i,world.fate==FATEDEAD);
    r->fate=world.fate==FATEHERE?FATELEFT:world.fate;r->gone=world.now;r->job=town.who[i].job;r->skill=best*100+s->skill[best];r->person=town.who[i].person;
    if (r->fate==FATEDEAD) {
        ghost_maybe(i);things_from(i);
        /* a good feud doesn't end just because somebody did */
        if (town.who[i].foe!=NOBODY&&rand_range(1,100)<=45) {
            int foe=town.who[i].foe;
            for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&(town.who[n].father==i||town.who[n].mother==i)&&resident_age(n,world.now)>=14&&town.who[n].foe==NOBODY&&town.who[n].spouse!=foe&&town.who[n].pal!=foe) { break; } }
            if (n<TOWNSPOTS) { town.who[n].foe=foe;town.who[foe].foe=n;feel_add(n,foe,-50);feel_add(foe,n,-30);deed_add(DEEDHEIR,s->rec,rec_of(foe),-1); }
        }
        for (n=0;n<TOWNSPOTS;n++) { if (n!=i&&town.who[n].used&&world.feel[n][i]>=45) { soul_memory(n,MEMBURIED,s->rec,-world.feel[n][i]*2/3); } }
    } else { for (n=0;n<RELICS;n++) { if (world.thing[n].used&&world.thing[n].owner==s->rec) { mem_set(&world.thing[n],0,sizeof(struct thing)); } } } /* it went with them */
    for (n=0;n<CLUBS;n++) { if (world.club[n].used&&world.club[n].leader==s->rec) { world.club[n].leader=0; } }
    for (n=0;n<RUMORS;n++) {
        world.rumor[n].heard[i/22]&=~(1<<(i%22));
        if (world.rumor[n].about==s->rec) { mem_set(&world.rumor[n],0,sizeof(struct rumor)); }
    }
    for (n=0;n<CRIMES;n++) { if (world.crime[n].used&&world.crime[n].suspect==s->rec&&world.crime[n].state==CRIMETRIAL) { world.crime[n].state=CRIMECOLD; } }
    world.fate=FATELEFT;
    soul_clear(i);
}
void wild_start();
void dig_start();
int wild_fine();
int dig_fine();
void near_start(int year);
int near_fine();
int plots_fine();
int land_fine();
int plot_open(int kind);
int home_plot(int i);
void plot_arson(int victim);
void world_start(int year) {
    mem_set(&world,0,sizeof(world));
    world.now=year;world.fate=FATELEFT;world.rec[RECYOU].used=1;
    wild_start();dig_start();near_start(year);mind_start();ideas_start(year);yard_start();
}

/* every number that points at something has to point at something */
int in_range(int n,int most) { return n>=0&&n<most; }
int world_fine() {
    int n,k;
    if (!world.rec[RECYOU].used) { return 0; }
    for (n=0;n<TOWNSPOTS;n++) {
        const struct soul *s=&world.soul[n];
        if (!in_range(s->rec,RECORDS)||(town.who[n].used!=0)!=(s->rec!=0)||!in_range(s->likes,GOODCOUNT)||!in_range(s->hates,GOODCOUNT)||!in_range(s->wish,WISHES)||!in_range(s->club,CLUBS+1)||!in_range(s->love,RECORDS)) { return 0; }
        for (k=0;k<NATURES;k++) { if (!in_range(s->nature[k],101)) { return 0; } }
        for (k=0;k<SKILLS;k++) { if (!in_range(s->skill[k],SKILLMOST+1)) { return 0; } }
        for (k=0;k<NEEDS;k++) { if (!in_range(s->need[k],101)) { return 0; } }
        for (k=0;k<WOUNDS;k++) { if (!in_range(s->wound[k],WOUNDKINDS)) { return 0; } }
        for (k=0;k<MEMORIES;k++) { if (!in_range(s->memory[k],MEMKINDS)||!in_range(s->about[k],RECORDS)) { return 0; } }
    }
    for (n=0;n<RECORDS;n++) {
        const struct record *r=&world.rec[n];
        if (!in_range(r->name,TOWNNAMES)||!in_range(r->family,SURNAMES)||!in_range(r->job,WORKCOUNT)||!in_range(r->father,RECORDS)||!in_range(r->mother,RECORDS)||!in_range(r->spouse,RECORDS)||!in_range(r->fate,4)||!in_range(r->skill,SKILLS*100)||
            !in_range(r->person.origin,FAMILIES)||!in_range(r->person.mark,MARKS)||!in_range(r->person.style,256)) { return 0; }
    }
    for (n=0;n<RELICS;n++) { const struct thing *t=&world.thing[n];if (!in_range(t->kind,THINGKINDS)||!in_range(t->word,ADJECTIVES)||!in_range(t->maker,RECORDS)||!in_range(t->owner,RECORDS)||!in_range(t->quality,6)) { return 0; } }
    for (n=0;n<BEASTS;n++) { const struct beast *b=&world.beast[n];if (!in_range(b->kind,BEASTKINDS)||!in_range(b->name,BEASTNAMES)||!in_range(b->lair,LAIRS)||!in_range(b->killer,RECORDS)) { return 0; } }
    for (n=0;n<CRIMES;n++) { const struct crime *c=&world.crime[n];if (!in_range(c->kind,CRIMEKINDS)||!in_range(c->who,RECORDS)||!in_range(c->victim,RECORDS)||!in_range(c->suspect,RECORDS)||!in_range(c->state,6)) { return 0; } }
    for (n=0;n<RUMORS;n++) { const struct rumor *q=&world.rumor[n];if (!in_range(q->kind,RUMORKINDS)||!in_range(q->about,RECORDS)||!in_range(q->from,RECORDS)) { return 0; } }
    for (n=0;n<CLUBS;n++) { const struct club *c=&world.club[n];if (!in_range(c->name,CLUBKINDS)||!in_range(c->leader,RECORDS)||!in_range(c->founder,RECORDS)) { return 0; } }
    for (n=0;n<DEEDS;n++) { if (!in_range(world.deed[n].kind,DEEDKINDS)||!in_range(world.deed[n].a,RECORDS)||!in_range(world.deed[n].b,RECORDS)) { return 0; } }
    return wild_fine()&&dig_fine()&&near_fine()&&plots_fine()&&land_fine()&&beliefs_fine()&&fights_fine()&&mind_fine()&&ghosts_fine()&&schemes_fine()&&tales_fine()&&ideas_fine()&&yard_fine()&&debts_fine()&&lingo_fine()&&sites_fine()&&gang_fine()&&mine_fine()&&pets_fine()&&night_fine()&&orders_fine();
}

/* ─── one person's year ─────────────────────────────────────────── */

int job_skill(int job) {
    switch (job) {
        case WORKSMITH: { return SKILLSMITH; }
        case WORKCARPENTER: case WORKUNDERTAKER: { return SKILLWOOD; }
        case WORKHUNTER: case WORKSHERIFF: { return SKILLSHOOT; }
        case WORKDOCTOR: { return SKILLDOCTOR; }
        case WORKGAMBLER: { return SKILLCARDS; }
        case WORKBARKEEP: case WORKSTORE: case WORKBANKER: case WORKPREACHER: case WORKJUDGE: case WORKTEACHER: case WORKEDITOR: { return SKILLTALK; }
        case WORKHOME: { return SKILLCOOK; }
    }
    return SKILLFARM;
}
int best_skill(int i) { int n,best=0;for (n=1;n<SKILLS;n++) { if (world.soul[i].skill[n]>world.soul[i].skill[best]) { best=n; } } return best; }
/* the best one in town, or NOBODY */
int best_at(int skill) {
    int n,best=NOBODY;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&!world.soul[n].jail&&resident_age(n,world.now)>=16&&(best==NOBODY||world.soul[n].skill[skill]>world.soul[best].skill[skill])) { best=n; } }
    return best;
}
void learn(int i,int skill,int odds) {
    struct soul *s=&world.soul[i];
    odds=odds*(100-town.who[i].person.dull*11)/100;if (town.who[i].person.lead>=50) { odds/=2; }
    if (s->skill[skill]>=SKILLMOST||rand_range(1,100)>odds*(SKILLMOST+2-s->skill[skill])/SKILLMOST) { return; }
    s->skill[skill]++;
    if (s->skill[skill]==SKILLMASTER&&best_at(skill)==i) { deed_add(DEEDMASTER,s->rec,0,skill); }
}
void hurt_person(int i,int kind,int how_bad) {
    struct soul *s=&world.soul[i];
    int n,at=0;
    for (n=0;n<WOUNDS;n++) { if (s->hurt[n]<s->hurt[at]) { at=n; } }
    s->wound[at]=kind;s->hurt[at]=how_bad;
    if (!s->rot&&(kind==1||kind==2||kind==4||kind==5)&&rand_range(1,100)<=14) { s->rot=rand_range(30,60); }
    deed_add(DEEDHURT,s->rec,0,kind);soul_memory(i,MEMHURT,0,-how_bad/2);
}
int pain(int i) { int n,sum=0;for (n=0;n<WOUNDS;n++) { sum+=world.soul[i].hurt[n]; } return smaller(sum,100); }
int family_here(int i) {
    int n,count=town.who[i].spouse!=NOBODY?2:0;
    for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&(town.who[n].father==i||town.who[n].mother==i||town.who[i].father==n||town.who[i].mother==n); }
    return count;
}
int kids_of(int rec) { int n,count=0;for (n=0;n<RECORDS;n++) { count+=world.rec[n].used&&(world.rec[n].father==rec||world.rec[n].mother==rec); } return count; }

int wish_came_true(int i) {
    const struct soul *s=&world.soul[i];
    int n;
    switch (s->wish) {
        case 0: { return town.who[i].spouse!=NOBODY; }
        case 1: { return kids_of(s->rec)>=5; }
        case 2: { return s->skill[best_skill(i)]>=SKILLMASTER&&best_at(best_skill(i))==i; }
        case 3: { for (n=0;n<RELICS;n++) { if (world.thing[n].used&&world.thing[n].maker==s->rec) { return 1; } } return 0; }
        case 4: { return town.who[i].money>=80; }
        case 5: { return town.mayor==i; }
        case 6: { return s->club&&world.club[s->club-1].leader==s->rec; }
        case 7: { return town.who[i].pal!=NOBODY; }
        case 8: { for (n=0;n<BEASTS;n++) { if (world.beast[n].used&&world.beast[n].gone==world.now&&world.beast[n].killer) { return 1; } } return 0; }
    }
    return resident_age(i,world.now)>=80;
}

/* when it gets to be too much. What they do goes by who they are */
void breaks_down(int i) {
    struct soul *s=&world.soul[i];
    int kind=s->nature[NATUREFAITH]>=60?DEEDFISH:s->nature[NATURETEMPER]>=60?DEEDCHAIRS:s->need[NEEDDRINK]<40?DEEDBARREL:DEEDROOF,n;
    deed_add(kind,s->rec,0,-1);s->stress-=50;
    if (kind==DEEDBARREL) { town.who[i].money=bigger(town.who[i].money-8,0);s->need[NEEDDRINK]=100; }
    if (kind==DEEDFISH) { s->need[NEEDCHURCH]=100; }
    if (kind==DEEDCHAIRS) { for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&rand_range(1,3)==1) { feel_add(n,i,-8); } } }
    if (kind==DEEDROOF) { s->need[NEEDQUIET]=100;if (rand_range(1,5)==1) { hurt_person(i,2,60); } }
}

void soul_one_year(int i) {
    struct soul *s=&world.soul[i];
    const struct resident *r=&town.who[i];
    int n,age=resident_age(i,world.now),sum=0,grief=0,doctor=best_at(SKILLDOCTOR),fill[NEEDS],family;
    if (s->jail&&s->jail<=world.now) { s->jail=0;deed_add(DEEDFREED,s->rec,0,-1); }
    if (age<6) { return; }
    family=family_here(i);
    fill[NEEDCOMPANY]=12+(r->pal!=NOBODY)*14+(s->club!=0)*12;
    fill[NEEDCHURCH]=(r->job==WORKPREACHER?40:law_on(LAWSUNDAY)?24:19)-s->nature[NATUREFAITH]/7+4;
    fill[NEEDDRINK]=age<18?20:r->job==WORKBARKEEP?35:law_on(LAWSUNDAY)?16:21;
    fill[NEEDWORK]=13+s->skill[job_skill(r->job)];
    fill[NEEDQUIET]=24-family*2-(r->job==WORKBARKEEP||r->job==WORKTEACHER)*6;
    fill[NEEDFAMILY]=6+family*5+(r->spouse!=NOBODY?world.feel[i][r->spouse]/8:0);
    for (n=0;n<NEEDS;n++) { fill[n]+=sect_gives(i,n); }
    fill[NEEDCOMPANY]+=smaller(feasts_kept(),3);
    if (world.now>world.near[0].since+1) {
        if (!plot_open(3)||world.bell) { fill[NEEDCHURCH]-=2; }
        if (!plot_open(10)) { fill[NEEDDRINK]-=7; }
        if (home_plot(i)<0) { fill[NEEDQUIET]-=6; }
        if (!plot_open(5)) { doctor=NOBODY; }
    }
    for (n=0;n<NEEDS;n++) { s->need[n]=keep_between(s->need[n]-20+(s->jail?4:fill[n])+rand_range(-8,8),0,100);sum+=s->need[n]; }
    for (n=0;n<MEMORIES;n++) { grief-=s->weight[n];s->weight[n]=s->weight[n]*5/6; }
    for (n=0;n<WOUNDS;n++) {
        if (!s->wound[n]) { continue; }
        s->hurt[n]=bigger(s->hurt[n]-25-(doctor==NOBODY?0:world.soul[doctor].skill[SKILLDOCTOR]),wound_stays[s->wound[n]]?5:0);
        if (!s->hurt[n]) { s->wound[n]=0; }
    }
    /* cuts go bad unless whoever sews them up washed first */
    if (s->rot) {
        s->rot+=rand_range(-24,30)-(doctor==NOBODY?0:world.soul[doctor].skill[SKILLDOCTOR]*(world.soul[doctor].ideas&1?2:1)/2)-(world.now>=1870?8:0);s->stress=smaller(s->stress+6,100);
        if (s->rot<=0) { s->rot=0; }
        else if (s->rot>=70) {
            if (doctor!=NOBODY&&doctor!=i&&rand_range(1,100)<=55+world.soul[doctor].skill[SKILLDOCTOR]*2) { s->rot=0;for (n=0;n<WOUNDS;n++) { s->wound[n]=s->hurt[n]=0; } s->wound[0]=8;s->hurt[0]=70;deed_add(DEEDLEGOFF,rec_of(doctor),s->rec,-1);feel_add(i,doctor,-10); }
            else { resident_dies(i,world.now," died of a scratch that went bad.");return; }
        }
    }
    s->stress=keep_between((s->stress*2+75-sum/NEEDS+grief/3+pain(i)/3+(s->jail?25:0)-(s->nature[NATUREBRAVE]-50)/8+rand_range(-12,12))/3+s->stress/12,0,100);
    if (age<14) { return; }
    learn(i,job_skill(r->job),34);learn(i,rand_range(0,SKILLS-1),14);
    if (r->person.female) { learn(i,rand_range(0,1)?SKILLSEW:SKILLCOOK,20); }
    if (age>=70&&rand_range(1,4)==1&&!(s->ideas>>12&1)) { n=rand_range(0,SKILLS-1);s->skill[n]=bigger(s->skill[n]-1,0); }
    if (rand_range(1,1000)<=24-idea_help(11)/12) { hurt_person(i,rand_range(1,WOUNDKINDS-1),rand_range(40,90)); }
    if (!s->wish_year&&age>=18&&wish_came_true(i)) { s->wish_year=world.now;deed_add(DEEDWISH,s->rec,0,s->wish);soul_memory(i,MEMWISH,0,70); }
    if (s->stress>=82&&!s->jail) { breaks_down(i); }
}

/* ─── each other ────────────────────────────────────────────────── */

/* 0 is the same person twice */
int unlike(int a,int b) { int n,sum=0;for (n=0;n<NATURES;n++) { sum+=abs_val(world.soul[a].nature[n]-world.soul[b].nature[n]); } return sum/NATURES; }
void two_meet(int a,int b) {
    const struct soul *s=&world.soul[a],*q=&world.soul[b];
    int change=25-unlike(a,b),luck=rand_range(-12,12);
    if (s->faith&&q->faith) { change+=s->faith==q->faith?2:-3; }
    if (s->likes==q->likes) { change+=5; }
    if (s->likes==q->hates||s->hates==q->likes) { change-=6; }
    feel_add(a,b,change+luck+(q->nature[NATUREKIND]-50)/12-(q->nature[NATUREPROUD]-50)/14);
    feel_add(b,a,change+luck+(s->nature[NATUREKIND]-50)/12-(s->nature[NATUREPROUD]-50)/14);
}
void everybody_meets() {
    int n,k,i,a,b;
    for (n=0;n<TOWNSPOTS;n++) {
        if (!town.who[n].used||resident_age(n,world.now)<6||world.soul[n].jail) { continue; }
        for (k=0;k<4;k++) {
            i=pick_resident(world.now,0,n);
            if (i!=NOBODY&&!world.soul[i].jail) { two_meet(n,i); }
        }
        i=town.who[n].spouse;if (i!=NOBODY) { two_meet(n,i);feel_add(n,i,3); }
        if (town.who[n].foe!=NOBODY) { world.feel[n][town.who[n].foe]=(signed char)smaller(world.feel[n][town.who[n].foe],-45); }
        if (town.who[n].pal!=NOBODY) { world.feel[n][town.who[n].pal]=(signed char)bigger(world.feel[n][town.who[n].pal],45); }
    }
    for (a=0;a<TOWNSPOTS;a++) {
        for (b=0;b<TOWNSPOTS;b++) {
            if (world.feel[a][b]&&rand_range(1,12)==1) { world.feel[a][b]=(signed char)(world.feel[a][b]*9/10); }
            if (b<=a||!town.who[a].used||!town.who[b].used||resident_age(a,world.now)<16||resident_age(b,world.now)<16) { continue; }
            n=world.feel[a][b]+world.feel[b][a];
            if (n<=-150&&rand_range(1,3)==1) {
                if (town.who[a].pal==b) { town.who[a].pal=town.who[b].pal=NOBODY;deed_add(DEEDFELLOUT,rec_of(a),rec_of(b),-1);soul_memory(a,MEMFELLOUT,rec_of(b),-35);soul_memory(b,MEMFELLOUT,rec_of(a),-35); }
                else if (!close_kin(a,b)) { start_feud(a,b,world.now); }
            }
            if (n>=150&&town.who[a].pal==NOBODY&&town.who[b].pal==NOBODY&&town.who[a].foe!=b&&town.who[a].spouse!=b) {
                town.who[a].pal=b;town.who[b].pal=a;soul_memory(a,MEMFRIEND,rec_of(b),30);soul_memory(b,MEMFRIEND,rec_of(a),30);
            }
        }
    }
    /* somebody they never say anything to */
    for (a=0;a<TOWNSPOTS;a++) {
        if (!town.who[a].used||resident_age(a,world.now)<18||town.who[a].spouse!=NOBODY||world.soul[a].love) { continue; }
        b=pick_resident(world.now,town.who[a].person.female?1:2,a);
        if (b==NOBODY||town.who[b].spouse!=NOBODY||close_kin(a,b)||world.feel[a][b]<15||abs_val(resident_age(a,world.now)-resident_age(b,world.now))>14) { continue; }
        world.soul[a].love=rec_of(b);
    }
    a=pick_resident(world.now,0,NOBODY);b=pick_resident(world.now,0,a);
    if (b!=NOBODY&&rand_range(1,100)<=8) { deed_add(DEEDSAVED,rec_of(a),rec_of(b),-1);soul_memory(b,MEMSAVED,rec_of(a),70);feel_add(b,a,70);feel_add(a,b,20); }
    /* the old ones teach the young ones */
    a=pick_resident(world.now,0,NOBODY);
    if (a!=NOBODY&&world.soul[a].skill[best_skill(a)]>=11) {
        b=pick_resident(world.now,0,a);n=best_skill(a);
        if (b!=NOBODY&&resident_age(b,world.now)<35&&world.soul[b].skill[n]<8&&world.feel[a][b]>0) { world.soul[b].skill[n]+=4;feel_add(b,a,25);soul_memory(b,MEMTAUGHT,rec_of(a),25);deed_add(DEEDTAUGHT,rec_of(a),rec_of(b),n); }
    }
}

/* ─── things with names ─────────────────────────────────────────── */

int thing_worth(int quality) { return 5+quality*quality*5; }
int new_thing(int kind,int maker,int owner,int skill) {
    int n,at=0,tries,k;
    struct thing *t;
    for (n=0;n<RELICS;n++) {
        if (!world.thing[n].used) { at=n;break; }
        if (world.thing[at].owner==RECYOU||(world.thing[n].owner!=RECYOU&&world.thing[n].quality<world.thing[at].quality)) { at=n; }
    }
    t=&world.thing[at];mem_set(t,0,sizeof(*t));
    for (tries=0;tries<30;tries++) {
        t->word=rand_range(0,ADJECTIVES-1);
        for (k=0,n=0;n<RELICS;n++) { k+=world.thing[n].used&&n!=at&&world.thing[n].kind==kind&&world.thing[n].word==t->word; }
        if (!k) { break; }
    }
    t->used=1;t->kind=kind;t->maker=maker;t->owner=owner;t->year=world.now;
    t->quality=keep_between(skill/5+rand_range(-1,2),1,5);t->worth=thing_worth(t->quality);
    t->shows=t->quality>=2&&world.deeds>0?rand_range(bigger(world.deeds-DEEDS/2,0),world.deeds-1):-1;
    return at;
}
/* somebody gets an idea and locks the barn */
int make_thing(int i) {
    int kind,best=0,n;
    for (kind=1;kind<THINGKINDS-1;kind++) { if (world.soul[i].skill[thing_skill[kind]]>world.soul[i].skill[thing_skill[best]]||(world.soul[i].skill[thing_skill[kind]]==world.soul[i].skill[thing_skill[best]]&&rand_range(0,1))) { best=kind; } }
    n=new_thing(best,rec_of(i),rec_of(i),world.soul[i].skill[thing_skill[best]]+4);
    deed_add(DEEDMADE,rec_of(i),0,pack_thing(n));soul_memory(i,MEMMADE,0,60);
    world.soul[i].need[NEEDWORK]=100;world.soul[i].stress=bigger(world.soul[i].stress-30,0);
    return n;
}
void things_year() {
    int n,i,owner;
    if (rand_range(1,100)<=9) {
        i=pick_resident(world.now,0,NOBODY);
        if (i!=NOBODY&&!world.soul[i].jail) {
            if (rand_range(1,100)<=40+world.soul[i].nature[NATUREWONDER]/2) { make_thing(i); }
            else { deed_add(DEEDNOTHING,rec_of(i),0,-1);world.soul[i].stress=smaller(world.soul[i].stress+30,100); }
        }
    }
    for (n=0;n<RELICS;n++) {
        struct thing *t=&world.thing[n];
        if (!t->used||t->owner==RECYOU) { continue; }
        if (!t->owner) {
            if (rand_range(1,100)<=5) { i=pick_resident(world.now,0,NOBODY);t->owner=rec_of(i);deed_add(DEEDFOUND,t->owner,0,pack_thing(n)); }
            continue;
        }
        owner=spot_of(t->owner);
        if (owner==NOBODY) { t->owner=0;continue; }
        if (rand_range(1,100)<=(town.who[owner].money<8?25:2)) {
            i=pick_resident(world.now,0,owner);
            if (i!=NOBODY&&town.who[i].money>=t->worth&&town.who[i].foe!=owner) { town.who[i].money-=t->worth;town.who[owner].money+=t->worth;deed_add(DEEDSOLD,t->owner,rec_of(i),pack_thing(n));t->owner=rec_of(i); }
        }
    }
}

/* ─── animals with names ────────────────────────────────────────── */

void beast_dies(int n,int killer,int i) {
    struct beast *b=&world.beast[n];
    b->gone=world.now;b->killer=killer;
    deed_add(DEEDSLAIN,killer,0,pack_beast(n));
    if (i!=NOBODY) { learn(i,SKILLSHOOT,100);new_thing(THINGRUG,killer,killer,8+b->kills*3); }
}
int beast_here() { int n,list[BEASTS],count=0;for (n=0;n<BEASTS;n++) { if (world.beast[n].used&&!world.beast[n].gone) { list[count++]=n; } } return count?list[rand_range(0,count-1)]:-1; }
int beast_ready(int kind);
int beast_hunger(int kind);
/* lair is where, or -1 for anywhere but under your barn */
int new_beast(int year,int lair) {
    int n,at=0,tries;
    struct beast *b;
    for (n=0;n<BEASTS;n++) {
        if (!world.beast[n].used) { at=n;break; }
        if (!world.beast[at].gone||(world.beast[n].gone&&world.beast[n].gone<world.beast[at].gone)) { at=n; }
    }
    b=&world.beast[at];mem_set(b,0,sizeof(*b));
    for (tries=0;tries<8;tries++) { b->kind=rand_range(0,BEASTKINDS-1);if (beast_ready(b->kind)) { break; } }
    b->used=1;b->name=rand_range(0,BEASTNAMES-1);b->lair=lair<0?rand_range(0,LAIRS-2):lair;b->came=year;b->size=rand_range(1,5);
    deed_add(DEEDCAME,0,0,pack_beast(at));
    return at;
}
void beasts_year() {
    int n,i,alive=0;
    struct beast *b;
    for (n=0;n<BEASTS;n++) { alive+=world.beast[n].used&&!world.beast[n].gone; }
    if (alive<3&&rand_range(1,100)<=13) { new_beast(world.now,-1); }
    for (n=0;n<BEASTS;n++) {
        b=&world.beast[n];
        if (!b->used||b->gone) { continue; }
        if (world.now-b->came>rand_range(8,40)) { b->gone=world.now;deed_add(DEEDGONE,0,0,pack_beast(n));continue; }
        if (rand_range(1,100)<=34+beast_hunger(b->kind)-idea_help(6)/6) {
            i=pick_resident(world.now,0,NOBODY);if (i==NOBODY) { continue; }
            b->raids++;
            if (rand_range(1,100)>beast_bite[b->kind]*2) { deed_add(DEEDRAID,rec_of(i),0,pack_beast(n));town.who[i].money=bigger(town.who[i].money-4,0); }
            else if (rand_range(1,100)>beast_bite[b->kind]) { deed_add(DEEDBITE,rec_of(i),0,pack_beast(n));hurt_person(i,5,80);soul_memory(i,MEMBEAST,0,-60); }
            else { b->kills++;deed_add(DEEDEATEN,rec_of(i),0,pack_beast(n));resident_dies(i,world.now," met something in the woods."); }
        }
        i=rand_range(0,1)?best_at(SKILLSHOOT):pick_resident(world.now,0,NOBODY);
        if (i!=NOBODY&&world.soul[i].nature[NATUREBRAVE]+b->kills*20+b->raids*3>=60&&rand_range(1,100)<=2+world.soul[i].skill[SKILLSHOOT]) { beast_dies(n,rec_of(i),i); }
    }
}

/* ─── crime ─────────────────────────────────────────────────────── */

int town_opinion(int i) { int n,sum=0,count=0;for (n=0;n<TOWNSPOTS;n++) { if (n!=i&&town.who[n].used) { sum+=world.feel[n][i];count++; } } return sum/bigger(count,1); }
int sheriff_spot() { int n;for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].job==WORKSHERIFF) { return n; } } return NOBODY; }
/* puts it on the list, and the sheriff goes to look */
void new_crime(int kind,int who,int victim,int thing) {
    int n,at=0,sheriff=sheriff_spot(),clever,tries,i,suspect=NOBODY;
    struct crime *c;
    for (n=0;n<CRIMES;n++) {
        if (!world.crime[n].used) { at=n;break; }
        if (world.crime[n].year<world.crime[at].year) { at=n; }
    }
    c=&world.crime[at];mem_set(c,0,sizeof(*c));
    c->used=1;c->year=world.now;c->kind=kind;c->who=rec_of(who);c->victim=rec_of(victim);c->thing=thing;c->seen=smaller(rand_range(0,3),rand_range(0,2));
    clever=sheriff==NOBODY||sheriff==who?0:30+world.soul[sheriff].nature[NATUREWONDER]/4+world.soul[sheriff].nature[NATUREHONEST]/8;
    if (rand_range(1,100)<=clever+c->seen*20) { suspect=who; }
    else if (sheriff!=NOBODY&&rand_range(1,100)<=45) {
        for (tries=0;tries<6;tries++) {
            i=pick_resident(world.now,1,victim);
            if (i!=NOBODY&&i!=who&&i!=sheriff&&!world.soul[i].jail&&(suspect==NOBODY||town_opinion(i)<town_opinion(suspect))) { suspect=i; }
        }
    }
    if (suspect!=NOBODY) { c->suspect=rec_of(suspect);c->state=CRIMETRIAL; }
}
void trial_ends(struct crime* c,int guilty) {
    int i=spot_of(c->suspect),v=spot_of(c->victim);
    if (i==NOBODY) { c->state=CRIMECOLD;return; }
    if (!guilty) { c->state=CRIMELETGO;deed_add(DEEDLETGO,c->suspect,c->victim,-1);feel_add(v,i,-20);return; }
    c->state=CRIMEJAIL;
    deed_add(c->suspect==c->who?DEEDJAILED:DEEDWRONGED,c->suspect,c->victim,-1);
    soul_memory(i,c->suspect==c->who?MEMJAIL:MEMWRONG,c->victim,-60);feel_add(i,sheriff_spot(),-50);
    if (c->kind==4) { world.fate=FATEPRISON;town_tell(world.now,RED,"@ went to the state prison for good.",i,NOBODY);resident_gone(i); }
    else { world.soul[i].jail=world.now+crime_years[c->kind]; }
}
void crime_year() {
    int n,i,v,bad,k,thing=-1,kind;
    struct soul *s;
    for (n=0;n<CRIMES;n++) {
        struct crime *c=&world.crime[n];
        if (!c->used||c->year>=world.now) { continue; }
        if (c->state==CRIMETRIAL) {
            i=spot_of(c->suspect);
            /* some of them don't wait for it */
            if (i!=NOBODY&&town.who[i].spouse==NOBODY&&i!=town.mayor&&rand_range(1,100)<=(c->suspect==c->who?22:9)) {
                k=near_move(1);
                if (k>0) { world.rec[c->suspect].went=k+1;c->state=CRIMECOLD;deed_add(DEEDRAN,c->suspect,0,world.near[k].name);resident_gone(i);continue; }
            }
            trial_ends(c,i!=NOBODY&&rand_range(1,100)<=58+c->seen*8-town_opinion(i)); }
        if (c->state==CRIMEOPEN&&world.now-c->year>=3) { c->state=CRIMECOLD; }
        i=spot_of(c->who);
        if (i!=NOBODY&&c->kind!=4&&(c->state==CRIMECOLD||(c->state==CRIMEJAIL&&c->suspect!=c->who))&&world.now-c->year<12&&rand_range(1,1000)<=(world.soul[i].nature[NATUREFAITH]+world.soul[i].nature[NATUREHONEST])/4) {
            c->state=CRIMETOLD;deed_add(DEEDTOLD,c->who,c->victim,-1);world.soul[i].stress=bigger(world.soul[i].stress-25,0);
            v=spot_of(c->suspect);if (v!=NOBODY&&v!=i) { world.soul[v].jail=0;feel_add(v,i,-60); }
        }
    }
    for (n=0;n<TOWNSPOTS;n++) {
        s=&world.soul[n];
        if (!town.who[n].used||s->jail||resident_age(n,world.now)<15||resident_age(n,world.now)>75) { continue; }
        bad=s->nature[NATUREGREED]-s->nature[NATUREHONEST]+(100-s->nature[NATUREKIND])/3+(town.who[n].money<6?25:0)+s->stress/4;
        if (bad<48||rand_range(1,1000)>(law_on(LAWWATCH)?bad/4:bad/2)) { continue; }
        v=town.who[n].foe!=NOBODY&&rand_range(0,1)?town.who[n].foe:pick_resident(world.now,0,n);
        if (v==NOBODY||v==town.who[n].spouse||close_kin(n,v)) { continue; }
        kind=world.feel[n][v]<=-50?(rand_range(1,100)<=(s->nature[NATURETEMPER]>=60&&s->stress>=50?14:3)?4:rand_range(0,1)?2:5):s->skill[SKILLCARDS]>=7?3:0;
        if (kind==4&&resident_age(v,world.now)<18) { kind=2; }
        if (kind==0) { for (k=0;k<RELICS;k++) { if (world.thing[k].used&&world.thing[k].owner==rec_of(v)) { kind=1;thing=k; } } }
        new_crime(kind,n,v,kind==1?pack_thing(thing):-1);
        switch (kind) {
            case 0: { deed_add(DEEDTHEFT,s->rec,rec_of(v),-1);break; }
            case 1: { deed_add(DEEDSTOLE,s->rec,rec_of(v),pack_thing(thing));world.thing[thing].owner=s->rec;break; }
            case 2: { deed_add(DEEDFIRE,s->rec,rec_of(v),-1);plot_arson(v);break; }
            case 3: { deed_add(DEEDCHEAT,s->rec,rec_of(v),-1);break; }
            case 4: { deed_add(DEEDKILLED,s->rec,rec_of(v),-1);town_tell(world.now,RED,"Somebody killed @ behind the mill.",v,NOBODY);resident_dies(v,world.now," is buried on the hill.");break; }
            default: { deed_add(DEEDSOAP,s->rec,rec_of(v),-1); }
        }
        if (kind==4) { continue; }
        k=smaller(town.who[v].money,6);town.who[v].money-=k;if (kind!=2&&kind!=5) { town.who[n].money+=k; }
        for (k=0;k<CRIMES;k++) { if (world.crime[k].used&&world.crime[k].year==world.now&&world.crime[k].who==s->rec&&world.crime[k].suspect==s->rec) { feel_add(v,n,-60);soul_memory(v,MEMROBBED,s->rec,-35); } }
    }
}

/* ─── talk ──────────────────────────────────────────────────────── */

int rumor_heard(const struct rumor* r,int i) { return (r->heard[i/22]>>(i%22))&1; }
int rumor_count(const struct rumor* r) { int n,count=0;for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&rumor_heard(r,n); } return count; }
void rumors_year() {
    int n,i,k,at,about;
    struct rumor *r;
    if (rand_range(1,100)<=38) {
        for (at=0,n=0;n<RUMORS;n++) { if (!world.rumor[n].used) { at=n;break; } if (world.rumor[n].year<world.rumor[at].year) { at=n; } }
        i=pick_resident(world.now,0,NOBODY);about=pick_resident(world.now,0,i);
        for (k=0;k<4&&about!=NOBODY&&world.feel[i][about]>-10;k++) { about=pick_resident(world.now,0,i); } /* it's mostly about somebody they don't like */
        if (i!=NOBODY&&about!=NOBODY) {
            r=&world.rumor[at];mem_set(r,0,sizeof(*r));
            r->used=1;r->year=world.now;r->kind=rand_range(0,RUMORKINDS-1);r->about=rec_of(about);r->from=rec_of(i);r->truth=rand_range(1,100)<=20+world.soul[i].nature[NATUREHONEST]/2;
            r->heard[i/22]|=1<<(i%22);
            deed_add(DEEDRUMOR,r->about,0,r->kind);
        }
    }
    for (n=0;n<RUMORS;n++) {
        r=&world.rumor[n];
        if (!r->used) { continue; }
        about=spot_of(r->about);
        if (world.now-r->year>4||about==NOBODY) { mem_set(r,0,sizeof(*r));continue; }
        for (i=0;i<TOWNSPOTS;i++) {
            if (!town.who[i].used||!rumor_heard(r,i)) { continue; }
            k=pick_resident(world.now,0,i);
            if (k==NOBODY||rumor_heard(r,k)||rand_range(1,100)>35+world.soul[i].skill[SKILLTALK]*3) { continue; }
            if (k==about) { soul_memory(about,MEMTALK,0,rumor_bite[r->kind]*2);feel_add(about,spot_of(r->from),-15); }
            else { r->heard[k/22]|=1<<(k%22);feel_add(k,about,rumor_bite[r->kind]); }
        }
    }
}

/* ─── clubs ─────────────────────────────────────────────────────── */

int club_members(int n) { int i,count=0;for (i=0;i<TOWNSPOTS;i++) { count+=town.who[i].used&&world.soul[i].club==n+1; } return count+(world.your_club==n+1); }
int new_club(int leader,int second,int after) {
    int n,at=-1,name,tries,k;
    for (n=0;n<CLUBS;n++) { if (!world.club[n].used) { at=n;break; } if (world.club[n].gone&&(at<0||world.club[n].gone<world.club[at].gone)) { at=n; } }
    if (at<0) { return -1; }
    for (tries=0;tries<30;tries++) {
        name=rand_range(0,CLUBKINDS-1);
        for (k=0,n=0;n<CLUBS;n++) { k+=world.club[n].used&&!world.club[n].gone&&world.club[n].name==name; }
        if (!k) { break; }
    }
    mem_set(&world.club[at],0,sizeof(struct club));
    world.club[at].used=1;world.club[at].name=name;world.club[at].leader=world.club[at].founder=rec_of(leader);world.club[at].year=world.now;world.club[at].after=after+1;
    world.soul[leader].club=at+1;if (second!=NOBODY) { world.soul[second].club=at+1; }
    deed_add(after>=0?DEEDSPLIT:DEEDCLUB,rec_of(leader),rec_of(second),name);
    return at;
}
void clubs_year() {
    int n,i,k,lead,best;
    if (rand_range(1,100)<=16) {
        i=pick_resident(world.now,0,NOBODY);k=pick_resident(world.now,0,i);
        if (k!=NOBODY&&!world.soul[i].club&&!world.soul[k].club&&world.feel[i][k]>=0) { new_club(i,k,-1); }
    }
    for (n=0;n<CLUBS;n++) {
        struct club *c=&world.club[n];
        if (!c->used||c->gone) { continue; }
        lead=spot_of(c->leader);
        if (lead==NOBODY||world.soul[lead].club!=n+1) {
            for (best=NOBODY,i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&world.soul[i].club==n+1&&(best==NOBODY||world.soul[i].skill[SKILLTALK]>world.soul[best].skill[SKILLTALK])) { best=i; } }
            lead=best;c->leader=rec_of(best);
        }
        if (club_members(n)<2) {
            c->gone=world.now;deed_add(DEEDCLUBEND,c->leader,0,c->name);if (world.your_club==n+1) { world.your_club=0; }
            for (i=0;i<TOWNSPOTS;i++) { if (world.soul[i].club==n+1) { world.soul[i].club=0; } }
            continue;
        }
        if (lead==NOBODY) { continue; }
        i=pick_resident(world.now,0,lead);
        if (i==NOBODY) { continue; }
        if (!world.soul[i].club&&world.feel[i][lead]>=10) { world.soul[i].club=n+1;deed_add(DEEDJOINED,rec_of(i),0,c->name); }
        else if (world.soul[i].club==n+1&&world.feel[i][lead]<=-25) {
            /* they don't leave quietly */
            world.soul[i].club=0;
            for (k=0,best=NOBODY;k<TOWNSPOTS;k++) { if (town.who[k].used&&k!=lead&&world.soul[k].club==n+1&&world.feel[k][i]>=20) { best=k; } }
            if (best!=NOBODY) { new_club(i,best,n); }
        }
    }
}

void mustache_contest() {
    int n,list[TOWNSPOTS],count=0,i;
    if (world.now<1850||world.now%5) { return; }
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&!world.soul[n].jail&&stache_of(&town.who[n].person,world.now)) { list[count++]=n; } }
    world.contest=0;
    if (!watching&&farmer_age(world.now)>=20&&stache_of(&life.self,world.now)&&rand_range(0,count)==0) {
        world.contest=world.now;deed_add(DEEDMUSTACHE,RECYOU,0,-1);standing_add(8);life.self.mood=smaller(100,life.self.mood+20);return;
    }
    if (!count) { return; }
    i=list[rand_range(0,count-1)];deed_add(DEEDMUSTACHE,rec_of(i),0,-1);
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { feel_add(n,i,4); } }
}

/* ═══ the woods ═════════════════════════════════════════════════════════ */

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

/* ═══ under the barn ════════════════════════════════════════════════════ */

/*
Under the barn. There's soil, then clay, then gravel with water in it, then limestone with holes in it, then shale with coal
in it, and then granite, and nobody knows what's under the granite. Every game's ground is different. Dig too wide without
timber and it comes down. Dig into the wet gravel and the water comes with you. Dig into the wrong hole and something's home.
*/

#define DIGSOIL 0
#define DIGCLAY 1
#define DIGGRAVEL 2
#define DIGSPRING 3
#define DIGLIME 4
#define DIGSHALE 5
#define DIGGRANITE 6
#define DIGCOAL 7
#define DIGLEAD 8
#define DIGSALT 9
#define DIGBONES 10
#define DIGARROWS 11
#define DIGCHEST 12
#define DIGCAVE 13
#define DIGGAS 14
#define DIGDEEPDOOR 15
#define DIGKINDS 16
struct dig_info { const char* name;unsigned int color,dots;const char* about; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct dig_info dig_table[DIGKINDS]={
    { "Soil",COLRGB(112,78,48),0,"Soft. It comes down if you dig it wide." },
    { "Clay",COLRGB(160,96,64),0,"Holds itself up, mostly." },
    { "Gravel",COLRGB(140,130,116),COLRGB(110,100,90),"Comes down a lot." },
    { "Wet gravel",COLRGB(96,120,140),COLRGB(80,150,230),"There's water in it, and it would like to come in." },
    { "Limestone",COLRGB(196,190,170),0,"Good rock. You could live in it." },
    { "Shale",COLRGB(86,88,100),0,"Breaks into plates. So does the roof." },
    { "Granite",COLRGB(120,112,122),COLRGB(200,150,150),"Takes two." },
    { "Coal",COLRGB(86,88,100),COLRGB(20,20,24),"Burns, and it's worth something." },
    { "Lead",COLRGB(196,190,170),COLRGB(70,80,120),"Heavy and gray. The gun shop buys it." },
    { "Salt",COLRGB(196,190,170),COLRGB(255,255,255),"Keeps meat. The store buys it." },
    { "Something white",COLRGB(160,96,64),COLRGB(244,240,220),"It isn't a rock." },
    { "Something sharp",COLRGB(112,78,48),COLRGB(220,220,230),"Somebody made it." },
    { "Something square",COLRGB(160,96,64),COLRGB(230,180,60),"Nothing down here is square on its own." },
    { "A hole",COLRGB(30,24,40),0,"It goes back further than the lamp does." },
    { "Bad air",COLRGB(86,88,100),COLRGB(150,210,90),"It smells like nothing. That's the bad part." },
    { "A door",COLRGB(120,112,122),COLRGB(200,120,40),"There's a door down here." }
};
/* End comma spacing override */

int dig_kind(int r,int c) { return world.digs.ground[r][c]/DIGSTATES; }
int dig_state(int r,int c) { return world.digs.ground[r][c]%DIGSTATES; }
void dig_set(int r,int c,int kind,int state) { world.digs.ground[r][c]=kind*DIGSTATES+state; }
int dig_open(int r,int c) { return r>=0&&r<DIGROWS&&c>=0&&c<DIGCOLS&&dig_state(r,c)!=DIGNOTDUG; }
int dig_next(int r,int c) { return dig_open(r-1,c)||dig_open(r+1,c)||dig_open(r,c-1)||dig_open(r,c+1); }
/* you can stand next to it with dry feet */
int dig_dry(int r,int c) { return dig_open(r,c)&&dig_state(r,c)!=DIGWET; }
int can_dig(int r,int c) { return !dig_open(r,c)&&(dig_dry(r-1,c)||dig_dry(r+1,c)||dig_dry(r,c-1)||dig_dry(r,c+1)); }

/* n lumps of something that only comes in one kind of rock */
void dig_lumps(int kind,int in,int lumps,int size) {
    int n,k,r,c,tries;
    for (n=0;n<lumps;n++) {
        for (tries=0;tries<200;tries++) { r=rand_range(1,DIGROWS-1);c=rand_range(0,DIGCOLS-1);if (dig_kind(r,c)==in) { break; } }
        if (tries==200) { return; }
        for (k=0;k<size;k++) {
            if (r>0&&r<DIGROWS&&c>=0&&c<DIGCOLS&&dig_kind(r,c)==in) { dig_set(r,c,kind,DIGNOTDUG); }
            if (rand_range(0,3)==0) { r+=rand_range(0,1)*2-1; } else { c+=rand_range(0,1)*2-1; }
            r=keep_between(r,1,DIGROWS-1);c=keep_between(c,0,DIGCOLS-1);
        }
    }
}
void dig_start() {
    const int layers[5]={ DIGSOIL,DIGCLAY,DIGGRAVEL,DIGLIME,DIGSHALE };
    const int floors[5]={ 2,5,7,10,14 };
    int r,c,n,tilt=rand_range(-1,1),bump=0;
    for (c=0;c<DIGCOLS;c++) {
        if (rand_range(1,4)==1) { bump=keep_between(bump+rand_range(-1,1),-1,1); }
        for (r=0;r<DIGROWS;r++) {
            for (n=0;n<5&&r>=floors[n]+(n?bump+tilt*(c-DIGDOOR)/12:0);n++) { }
            dig_set(r,c,n==5||r==DIGROWS-1?DIGGRANITE:layers[n],DIGNOTDUG);
        }
    }
    dig_lumps(DIGSPRING,DIGGRAVEL,3,6);dig_lumps(DIGCAVE,DIGLIME,rand_range(1,3),7);
    dig_lumps(DIGCOAL,DIGSHALE,4,9);dig_lumps(DIGGAS,DIGSHALE,3,1);dig_lumps(DIGLEAD,DIGLIME,3,4);dig_lumps(DIGSALT,DIGLIME,2,3);
    dig_lumps(DIGBONES,DIGCLAY,2,3);dig_lumps(DIGARROWS,DIGSOIL,3,1);if (rand_range(0,2)) { dig_lumps(DIGCHEST,DIGCLAY,1,1); }
    dig_set(DIGROWS-1,rand_range(2,DIGCOLS-3),DIGDEEPDOOR,DIGNOTDUG);
    dig_set(0,DIGDOOR,DIGSOIL,DIGWOOD);
}

/* dry squares near the top, where it's cool. That's a cellar */
int cellar_size() { int r,c,n=0;for (r=1;r<5;r++) { for (c=0;c<DIGCOLS;c++) { n+=dig_dry(r,c); } } return n; }
/* what rots in the barn every year, in percent, before the town's granary */
int barn_rot() { return bigger(12-cellar_size(),3); }
/* a hole full of water is a well */
int dig_well() { int r,c,n=0;for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { n+=dig_state(r,c)==DIGWET; } } return smaller(n*3,18); }

/* water goes down first, and then sideways. Returns how many squares it got */
int dig_flood() {
    int r,c,got=0,go[DIGROWS][DIGCOLS];
    for (r=0;r<DIGROWS;r++) {
        for (c=0;c<DIGCOLS;c++) {
            go[r][c]=0;
            if (!dig_dry(r,c)||r==0) { continue; }
            if (r>0&&dig_state(r-1,c)==DIGWET) { go[r][c]=1; }
            if ((c>0&&dig_state(r,c-1)==DIGWET&&!dig_dry(r+1,c-1))||(c<DIGCOLS-1&&dig_state(r,c+1)==DIGWET&&!dig_dry(r+1,c+1))) { go[r][c]=1; }
        }
    }
    for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { if (go[r][c]) { world.digs.ground[r][c]+=DIGWET-dig_state(r,c);got++; } } }
    return got;
}
/* how wide the room is there without anything holding it up */
int dig_span(int r,int c) {
    int left=c,right=c;
    while (left>0&&dig_state(r,left-1)==DIGOPEN) { left--; }
    while (right<DIGCOLS-1&&dig_state(r,right+1)==DIGOPEN) { right++; }
    return right-left+1;
}
int dig_soft(int kind) { return kind==DIGSOIL||kind==DIGGRAVEL||kind==DIGSPRING?16:kind==DIGSHALE||kind==DIGCOAL||kind==DIGGAS?11:kind==DIGLIME||kind==DIGGRANITE||kind==DIGCAVE?2:7; }

/* people in town dig wells, and wells find things */
void dig_town(int year) {
    int i,n;
    if (rand_range(1,100)>4) { return; }
    i=pick_resident(year,0,NOBODY);if (i==NOBODY) { return; }
    n=rand_range(0,2)?DIGLEAD+rand_range(0,3):DIGCAVE;
    deed_add(n==DIGCAVE?DEEDWELLHOLE:DEEDWELL,rec_of(i),0,n==DIGCAVE?-1:n);
    if (n==DIGCAVE) { hurt_person(i,2,60); } else { town.who[i].money+=6; }
}

int dig_fine() {
    int r,c;
    const struct digs *d=&world.digs;
    for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { if (!in_range(d->ground[r][c],DIGKINDS*DIGSTATES)) { return 0; } } }
    return in_range(d->picks,20)&&in_range(d->bird,2)&&in_range(d->door,2);
}

/* ═══ the other towns ═══════════════════════════════════════════════════ */

/*
The other towns in the county. They start with one wagon like yours did, and then they grow, burn, flood, find lead, run out of
lead, fight over the county seat, steal each other's bells and sometimes disappear. People who leave your town go to one of
them, and people who come are from one of them, so it matters who's mad at who.
*/

/* what people call a new town: the one they left, New and the one they left, or whatever they saw first when they got there */
#define OLDTOWNS 90
#define TOWNCOLORS 12
#define TOWNTHINGS 16
#define NEARNAMES (1+OLDTOWNS*2+TOWNCOLORS*TOWNTHINGS)
/* Begin comma spacing override so lots of rows fit on a line */
const char* old_towns[OLDTOWNS]={ "Hamburg","Bremen","Hanover","Berlin","Dresden","Potsdam","Leipzig","Lubeck","Kiel","Oldenburg","Heidelberg","Weimar","Cassel","Frankfort","Baden","Ulm","Minden","Rostock",
    "Paris","Versailles","Marseilles","Lyons","Calais","Nantes","Rouen","Verdun","Cherbourg","Toulon","Vichy","Montpellier","Sedan","Dijon","Limerick","Dublin","Belfast","Cork","Galway","Waterford","Tipperary","Kildare",
    "Warsaw","Krakow","Lublin","Posen","Radom","Danzig","Oxford","Cambridge","Bristol","Bath","Plymouth","Dover","Chester","Lancaster","Manchester","Bedford","Exeter","Windsor","Richmond","Norwich","Durham","Glasgow","Edinburgh","Aberdeen","Dundee",
    "Bergen","Stockholm","Upsala","Malmo","Viborg","Christiania","Stavanger","Vienna","Prague","Pilsen","Geneva","Zurich","Lucerne","Lausanne","Rome","Milan","Naples","Florence","Venice","Verona","Lisbon","Madrid","Cadiz","Moscow","Odessa" };
const char* town_colors[TOWNCOLORS]={ "Red","White","Black","Blue","Green","Yellow","Gray","Silver","Golden","Clear","Big","Little" };
const char* town_things[TOWNTHINGS]={ "Creek","River","Lake","Oak","Rock","Springs","Prairie","Bluff","Pine","Fork","Hill","Grove","Falls","Elm","Valley","Bend" };
/* End comma spacing override */
/* the name for a number. It's good until four more of them have been asked for */
const char* near_title(int n) {
    static char made[4][30];
    static int next=0;
    char* t;
    if (n<=0||n>=NEARNAMES) { return "Your town"; }
    if (n<=OLDTOWNS) { return old_towns[n-1]; }
    next=(next+1)%4;t=made[next];t[0]='\0';
    if (n<=OLDTOWNS*2) { text_add(t,"New ");text_add(t,old_towns[n-OLDTOWNS-1]);return t; }
    n-=OLDTOWNS*2+1;text_add(t,town_colors[n/TOWNTHINGS]);text_add(t," ");text_add(t,town_things[n%TOWNTHINGS]);
    return t;
}
int new_near_name() {
    int roll=rand_range(1,100);
    return roll<=40?rand_range(1,OLDTOWNS):roll<=70?rand_range(OLDTOWNS+1,OLDTOWNS*2):rand_range(OLDTOWNS*2+1,NEARNAMES-1);
}
/* Begin comma spacing override so lots of rows fit on a line */
#define NEARKINDS 7
const char* near_kinds[NEARKINDS]={ "Farm town","Mill town","Lead mine","River landing","Sawmill town","College town","Hot springs" };
#define NEWSFOUNDED 0
#define NEWSFLOOD 1
#define NEWSFIRE 2
#define NEWSLEAD 3
#define NEWSEMPTY 4
#define NEWSBOSS 5
#define NEWSMAD 6
#define NEWSFRIENDS 7
#define NEWSBELL 8
#define NEWSBELLBACK 9
#define NEWSSEAT 10
#define NEWSRAIL 11
#define NEWSNORAIL 12
#define NEWSGHOST 13
#define NEWSBALL 14
#define NEWSPIE 15
#define NEWSCOLLEGE 16
#define NEWSSICK 17
#define NEWSTREES 18
#define NEWSROAD 19
#define NEWSSTATUE 20
#define NEWSCIRCUS 21
#define NEWSKINDS 22
struct news_info { const char* text;int loud;unsigned int color; };
const struct news_info news_table[NEWSKINDS]={
    { "Somebody's wagon broke, and now there's a town called @.",100,GOLD },
    { "The river came through @. They named the new pond.",35,CYAN },
    { "@ burned down to the pump. They're putting it back closer to the pump.",50,ORANGE },
    { "They found lead under @. Everybody there bought a hat.",60,GOLD },
    { "The mine in @ is empty. So are the hats.",60,GRAY },
    { "@ has somebody new in charge. The first law was about ducks.",12,WHITE },
    { "@ and # aren't speaking. It's about a sign.",35,ORANGE },
    { "@ and # had a picnic and nobody got hurt.",20,GREEN },
    { "Somebody from @ stole the bell from #.",80,ORANGE },
    { "# has its bell back from @. It's a little flat now.",70,GREEN },
    { "@ took the county seat from #. They came at night with nine wagons and took the desks.",100,GOLD },
    { "The railroad came to @. The mayor hugged the engine and it was hot.",90,CYAN },
    { "The railroad went around @. They can hear it.",60,GRAY },
    { "The last people left @. One of them locked it.",100,GRAY },
    { "@ beat # at baseball, 41 to 38.",22,WHITE },
    { "@ won the county pie contest. # says there was a thumb in it.",25,GOLD },
    { "@ built a college. It has one book and they're proud of it.",70,CYAN },
    { "There's a fever in @. The road's closed.",45,ORANGE },
    { "@ cut down its last tree and is looking around for another one.",60,ORANGE },
    { "There's a real road between @ and # now.",70,GREEN },
    { "@ put up a statue of its mayor. The mayor paid for it and posed for it and wrote the plaque.",40,WHITE },
    { "A circus got stuck in @. Some of it stayed.",40,MAGENTA }
};
/* End comma spacing override */

/* a new mayor and a pie contest happen all the time, so they don't always read the same */
#define NEARWAYS 6
const char* near_bosses[NEARWAYS]={ "@ has somebody new in charge. The first law was about ducks.","@ has a new mayor. The old one won't give back the chair.",
    "@ picked a new mayor by who could stand on a barrel longest.","The new mayor of @ painted the town hall. Only the front.",
    "@ has a new mayor, and everybody there says it was somebody else's idea.","The mayor of @ quit to raise geese. The new one's scared of geese." };
const char* near_pies[NEARWAYS]={ "@ won the county pie contest. # says there was a thumb in it.","@ won the county pie contest, and # wants to see the pie.",
    "@ beat # in the pie contest by one slice.","@ won the tug of war against #. It ended in the river.","@ grew the biggest pumpkin in the county. # says it's two pumpkins.",
    "@ won the plowing contest. The man from # plowed the judge's hat." };
const char* near_words(const struct near_news* d) {
    if (d->kind==NEWSBOSS) { return near_bosses[in_range(d->b,NEARWAYS)?d->b:0]; }
    if (d->kind==NEWSPIE) { return near_pies[d->year%NEARWAYS]; }
    return news_table[d->kind].text;
}

const char* near_name(int n) { return n<0||n>=NEARS||!world.near[n].used?"another town":near_title(world.near[n].name); }
int near_here(int n) { return in_range(n,NEARS)&&world.near[n].used&&!world.near[n].gone; }
/* one that's still there and isn't yours, or -1 */
int pick_near(int never) {
    int n,count=0,list[NEARS];
    for (n=1;n<NEARS;n++) { if (near_here(n)&&n!=never) { list[count++]=n; } }
    return count?list[rand_range(0,count-1)]:-1;
}
void near_story(char* text,const char* story,int a,int b) {
    const char* start=story;
    int from=(int)my_strlen(text);
    for (;*story;story++) {
        if (*story=='@'||*story=='#') { int who=*story=='@'?a:b;text_add(text,who==NEARHOME&&story!=start?"your town":near_name(who)); }
        else { text_add_char(text,*story); }
    }
    big_letters(text,from);
}
void near_tell(int kind,int a,int b) {
    struct near_news *d=&world.near_log[world.near_told%NEARNEWS];
    char text[300];
    d->year=world.now;d->kind=kind;d->a=a;d->b=b;world.near_told++;
    if (rand_range(1,100)>news_table[kind].loud||(world.loud>=LOUDEST&&news_table[kind].loud<100)) { return; }
    world.loud++;text[0]='\0';near_story(text,near_words(d),a,b);town_log(world.now,news_table[kind].color,text);
}
void near_feel(int a,int b,int change) {
    if (a<0||b<0||a==b) { return; }
    world.near[a].feel[b]=keep_between(world.near[a].feel[b]+change,-100,100);
    world.near[b].feel[a]=keep_between(world.near[b].feel[a]+change*3/4,-100,100);
}
void near_boss(struct near* t) { t->first=rand_range(0,TOWNNAMES-1);t->family=rand_range(0,ENGLISHSURNAMES-1); }

void near_new(int year) {
    int n,k,tries,at=-1;
    struct near *t;
    for (n=1;n<NEARS;n++) { if (!world.near[n].used) { at=n;break; } }
    if (at<0) { return; }
    t=&world.near[at];mem_set(t,0,sizeof(*t));
    for (tries=0;tries<40;tries++) {
        t->name=new_near_name();
        for (k=0,n=0;n<NEARS;n++) { k+=n!=at&&world.near[n].used&&world.near[n].name==t->name; }
        if (!k) { break; }
    }
    /* not on top of another one */
    for (tries=0;tries<60;tries++) {
        t->x=rand_range(6,94);t->y=rand_range(8,92);
        for (k=0,n=0;n<NEARS;n++) { k+=n!=at&&world.near[n].used&&abs_val(world.near[n].x-t->x)+abs_val(world.near[n].y-t->y)<26; }
        if (!k) { break; }
    }
    t->used=1;t->kind=rand_range(0,NEARKINDS-1);if (t->kind==5&&year<1820) { t->kind=0; }
    t->people=rand_range(25,70);t->money=40;t->since=year;near_boss(t);
    for (n=0;n<NEARS;n++) { if (world.near[n].used) { t->feel[n]=rand_range(-20,20);world.near[n].feel[at]=rand_range(-20,20); } }
    near_tell(NEWSFOUNDED,at,-1);
}
void land_start();
void near_start(int year) {
    int n;
    struct near *t=&world.near[NEARHOME];
    t->used=1;t->people=22;t->money=40;t->since=year;t->x=rand_range(42,58);t->y=rand_range(40,60);
    for (n=0;n<NEARBENDS;n++) { world.bends[n]=keep_between((n?world.bends[n-1]:rand_range(20,80))+rand_range(-16,16),8,92); }
    world.seat=NEARHOME;world.bell=NEARHOME;land_start();near_new(year);near_new(year);
}

/* people move to and from towns in proportion to how big they are. Returns where, or -1 for out west */
int near_move(int people) {
    int n,sum=0,pick;
    if (people<0&&rand_range(1,100)<=30) { return -1; }
    for (n=1;n<NEARS;n++) { sum+=near_here(n)?world.near[n].people:0; }
    if (sum<=0) { return -1; }
    pick=rand_range(1,sum);
    for (n=1;n<NEARS;n++) {
        if (!near_here(n)) { continue; }
        pick-=world.near[n].people;
        if (pick<=0) { world.near[n].people=bigger(world.near[n].people+people,1);return n; }
    }
    return -1;
}

int near_growth(const struct near* t,int year) {
    switch (t->kind) {
        case 1: { return year<1890?1:-1; }
        case 2: { return t->money>0?5:-7; }
        case 3: { return year<1850?3:t->rail?1:-2; }
        case 4: { return world.wild.now[WILDTREES]>420?3:-4; }
        case 5: { return 2; }
        case 6: { return year>=1860?2:0; }
    }
    return 1;
}

void near_year(int year) {
    int n,k,rate,rich,roll,rain=weather.rain[home_area()];
    struct near *t;
    world.near[NEARHOME].people=town_count()*(10+settled(year)/2)/10;
    if (law_on(LAWRAILROAD)&&!world.near[NEARHOME].rail) { world.near[NEARHOME].rail=year; }
    for (n=0,k=0;n<NEARS;n++) { k+=near_here(n); }
    if (k<NEARS&&year<1880&&rand_range(1,100)<=5) { near_new(year); }
    for (n=1;n<NEARS;n++) {
        t=&world.near[n];
        if (!near_here(n)) { continue; }
        rate=near_growth(t,year)+(t->rail?2:year>=1865?-2:0)+(world.seat==n?2:0)+rand_range(-3,3)-(t->people>2500?2:0)-(t->people>6000?3:0);
        t->people=keep_between(t->people+t->people*rate/100+rand_range(-2,3),0,12000);
        t->money=keep_between(t->money+rand_range(-4,6)+(t->rail?2:0)-(t->kind==2?7:0),-40,400);
        if (t->kind==2&&t->money<=0) { t->kind=0;near_tell(NEWSEMPTY,n,-1);t->people=t->people*7/10; }
        if (t->people<14) { t->gone=year;near_tell(NEWSGHOST,n,-1);if (world.seat==n) { world.seat=NEARHOME; } if (world.bell==n) { world.bell=NEARHOME; } continue; }
        k=pick_near(n);if (rand_range(1,4)==1||k<0) { k=NEARHOME; }
        roll=rand_range(1,1000);
        if (roll<=12+(rain>125?40:0)&&t->kind==3) { t->people=t->people*92/100;near_tell(NEWSFLOOD,n,-1); }
        else if (roll<=26) { t->people=t->people*85/100;t->money-=20;near_tell(NEWSFIRE,n,-1); }
        else if (roll<=32&&t->kind==0&&year<1880) { t->kind=2;t->money=rand_range(80,260);near_tell(NEWSLEAD,n,-1); }
        else if (roll<=60) { near_boss(t);near_tell(NEWSBOSS,n,world.near_told%NEARWAYS); }
        else if (roll<=90) { near_feel(n,k,-rand_range(20,45));near_tell(NEWSMAD,n,k); }
        else if (roll<=125) { near_feel(n,k,rand_range(15,35));near_tell(NEWSFRIENDS,n,k); }
        else if (roll<=150&&k!=NEARHOME&&t->feel[k]<=-30) { near_feel(n,k,-25);near_tell(NEWSBELL,n,k); }
        else if (roll<=172&&year>=1867) { near_feel(n,k,-6);near_tell(NEWSBALL,n,k); }
        else if (roll<=195) { near_feel(n,k,-4);near_tell(NEWSPIE,n,k); }
        else if (roll<=203&&year>=1820&&t->people>400&&t->kind!=5) { t->kind=5;near_tell(NEWSCOLLEGE,n,-1); }
        else if (roll<=215) { t->people=t->people*93/100;near_tell(NEWSSICK,n,-1); }
        else if (roll<=222&&t->money>120) { t->money-=60;near_tell(NEWSSTATUE,n,-1); }
        else if (roll<=230&&year>=1810) { near_tell(NEWSCIRCUS,n,-1); }
        else if (roll<=300&&t->kind==4&&world.wild.now[WILDTREES]<420) { t->kind=0;near_tell(NEWSTREES,n,-1); }
        if (year>=1848&&!t->rail) {
            rich=t->people/120+t->money/40+(year-1848)/8;
            if (rand_range(1,100)<=smaller(rich,14)) { t->rail=year;near_tell(NEWSRAIL,n,-1); }
            else if (rand_range(1,300)==1) { near_tell(NEWSNORAIL,n,-1);t->people=t->people*9/10; }
        }
        /* the biggest one wants the courthouse */
        if (world.seat!=n&&t->people>world.near[world.seat].people*3/2+30&&year>=1800&&rand_range(1,100)<=5) {
            near_tell(NEWSSEAT,n,world.seat);near_feel(n,world.seat,-60);world.seat=n;
        }
        for (k=0;k<NEARS;k++) { if (rand_range(1,10)==1) { t->feel[k]=t->feel[k]*9/10; } }
    }
}

/* percent more for land around here */
int near_land() { int n,sum=world.seat==NEARHOME?4:-1;for (n=1;n<NEARS;n++) { sum+=near_here(n)&&world.near[n].road?2:0; } return sum; }

int near_fine() {
    int n,k;
    if (!in_range(world.seat,NEARS)||!in_range(world.bell,NEARS)||world.near_told<0||!world.near[NEARHOME].used) { return 0; }
    for (n=0;n<NEARBENDS;n++) { if (!in_range(world.bends[n],101)) { return 0; } }
    for (n=0;n<NEARS;n++) {
        const struct near *t=&world.near[n];
        if (!in_range(t->name,NEARNAMES)||!in_range(t->kind,NEARKINDS)||!in_range(t->first,TOWNNAMES)||!in_range(t->family,SURNAMES)||!in_range(t->x,101)||!in_range(t->y,101)||!in_range(t->people,20001)) { return 0; }
        for (k=0;k<NEARS;k++) { if (abs_val(t->feel[k])>100) { return 0; } }
    }
    for (n=0;n<NEARNEWS;n++) { if (!in_range(world.near_log[n].kind,NEWSKINDS)) { return 0; } }
    return 1;
}

/* ═══ buildings and who owns them ═══════════════════════════════════════ */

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
    { "Coffin shop",WORKUNDERTAKER,1,COLRGB(80,70,90),COLRGB(40,36,50) },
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

/* ═══ how each culture builds and talks ═════════════════════════════════ */

/*
What the town's like, from who lives in it (people.c). The biggest group from Europe decides how everything looks and what
it's called, and the second one gets the trim. It goes by the year something was built, so an old French street stays French
after everybody on it speaks German. Around 1900 it all starts turning into America, whoever they are.
*/

#define KINDAMERICA 8
#define LOOKKINDS 9
#define LOOKERAS 3

/* how many out of 1000, that year */
int town_share(int kind,int year) {
    int at=keep_between(year-PEOPLESTART,0,PEOPLEYEARS-1),n,sum=0;
    for (n=0;n<KINDS;n++) { sum+=peoples.past[n][at]; }
    return sum?peoples.past[kind][at]:peoples.share[kind];
}
/* the two biggest groups who build houses the way they do back in Europe. The second is -1 when there's hardly any */
void town_mix(int year,int* first,int* second) {
    int n;
    *first=*second=-1;
    for (n=0;n<KINDS;n++) {
        if (n==KINDNATIVE||n==KINDBLACK) { continue; }
        if (*first<0||town_share(n,year)>town_share(*first,year)) { *second=*first;*first=n; }
        else if (*second<0||town_share(n,year)>town_share(*second,year)) { *second=n; }
    }
    if (town_share(*second,year)*3<town_share(*first,year)) { *second=-1; }
}
int town_culture(int year) { int first,second;town_mix(year,&first,&second);return first; }
int native_town(int year) { return town_share(KINDNATIVE,year)>town_share(town_culture(year),year); }
int american(int year) { return keep_between((year-1896)*4,0,95); } /* percent of new things that look like a catalog */

/* ─── how a building looks ──────────────────────────────────────── */

/* whose, whose trim and when, in one number: 0 is English before 1830 */
int style_kind(int style) { return style/100; }
int style_trim(int style) { return style/10%10; }
int style_era(int style) { return style%10; }
int era_of(int year) { return year<1830?0:year<1875?1:2; }
int style_now(int year) {
    int first,second;
    if (rand_range(1,100)<=american(year)) { return KINDAMERICA*100+KINDAMERICA*10+rand_range(0,LOOKERAS-1); }
    town_mix(year,&first,&second);
    if (second>=0&&rand_range(1,1000)*2<=town_share(second,year)) { int swap=first;first=second;second=swap; }
    return first*100+(second<0?first:second)*10+era_of(year);
}
int style_fine(int style) { return style>=0&&style_kind(style)<LOOKKINDS&&style_trim(style)<LOOKKINDS&&style_era(style)<LOOKERAS; }
int native_home(int style) { return style_kind(style)==KINDNATIVE&&!style_era(style); }

/* Begin comma spacing override so lots of rows fit on a line */
const char* look_names[LOOKKINDS][LOOKERAS]={
    { "English saltbox","House with Greek columns","English cottage, too many corners" },
    { "German timber frame","German stone house","German stepped gable" },
    { "Irish thatched cottage","Irish stone cottage","Irish row house" },
    { "French posts and a long porch","French cottage, blue shutters","French roof with windows in it" },
    { "Bark lodge","Log cabin","Log cabin, painted door" },
    { "Log cabin","Board house, gable first","Shotgun house, bright porch" },
    { "Log house, grass on the roof","Red house, white corners","Swedish yellow, white corners" },
    { "Polish log house, big roof","Polish log house, carved","Polish house with painted flowers" },
    { "Bungalow from a catalog","Square house from a catalog","White box from a catalog" }
};
/* the name already says what it's made of, like a log cabin or a stone house */
int own_walls(int style) {
    const char* name=look_names[style_kind(style)][style_era(style)];
    for (;*name;name++) { if (starts_with(name,"stone")||starts_with(name,"Log ")||starts_with(name,"log ")||starts_with(name,"Board")||starts_with(name,"timber")) { return 1; } }
    return 0;
}
/* what they call things. In the order of the PLOT numbers in town.c, from the smithy to the paper */
#define PLACEWORDS 12
const char* place_words[KINDS][PLACEWORDS]={
    { "Smithy","Bank","Church","Jail","Medicine","School","Store","Mill","Courthouse","Tavern","Coffin Shop","Newspaper" },
    { "Schmiede","Bank","Kirche","Jail","Doktor","Schule","Kaufladen","Muehle","Courthouse","Gasthaus","Sargmacher","Zeitung" },
    { "Forge","Bank","Chapel","Jail","Medicine","Schoolhouse","Shop","Mill","Courthouse","Public House","Wakes & Coffins","Paper" },
    { "Forge","Banque","Eglise","Prison","Docteur","Ecole","Magasin","Moulin","Tribunal","Taverne","Cercueils","Gazette" },
    { "Smithy","Bank","Church","Jail","Medicine","School","Trading Post","Mill","Courthouse","Tavern","Coffin Shop","Newspaper" },
    { "Smithy","Bank","Church","Jail","Medicine","Academy","Store","Mill","Courthouse","Parlor","Funeral Home","Newspaper" },
    { "Smedja","Bank","Kyrka","Jail","Doktor","Skola","Handelsbod","Kvarn","Courthouse","Krog","Kistmakare","Tidning" },
    { "Kuznia","Bank","Kosciol","Jail","Doktor","Szkola","Sklep","Mlyn","Courthouse","Karczma","Trumny","Gazeta" }
};
/* the small things people say and eat. Everything that wants to sound like the town reads this */
#define SAYHELLO 0
#define SAYBYE 1
#define SAYOATH 2
#define SAYFOOD 3
#define SAYDRINK 4
#define SAYDANCE 5
#define SAYMAYOR 6
#define SAYPIE 7
#define SAYINGS 8
const char* culture_words[KINDS][SAYINGS]={
    { "Good day","Mind the step","Good heavens","mutton pie","cider","reel","Mayor","apple pie" },
    { "Guten Tag","Auf Wiedersehen","Donnerwetter","sausage","beer","polka","Buergermeister","plum cake" },
    { "God save all here","Safe home","Saints above","boiled cabbage","whiskey","jig","Mayor","soda bread" },
    { "Bonjour","Adieu","Sacrebleu","onion soup","wine","quadrille","Monsieur le Maire","sugar pie" },
    { "Boozhoo","See you again","Oh my","wild rice","maple tea","round dance","Mayor","maple cake" },
    { "How do","Go easy","Lord have mercy","smoked ham","sweet tea","ring dance","Mayor","sweet potato pie" },
    { "God dag","Farvel","Uff da","dried fish","coffee","waltz","Borgmester","almond ring" },
    { "Dzien dobry","Do widzenia","O rety","dumplings","plum brandy","mazurka","Burmistrz","poppy seed cake" }
};
/* End comma spacing override */

/* what the town calls it. After the first war with Germany everybody's sign is in English */
int word_kind(int year) { int k=town_culture(year);return year>=1917?KINDENGLISH:k; }
const char* town_word(int what,int year) {
    if (what==SAYMAYOR&&(year>=1917||town_culture(year)==KINDENGLISH)) { return home_foreign()?"Reeve":"Mayor"; } /* what they have up north */
    return culture_words[town_culture(year)][what];
}

/* Begin comma spacing override so lots of rows fit on a line */
/* the flags on a string over anything in town: two colors, and what's behind them */
const unsigned int town_flags[KINDS][2]={
    { COLRGB(190,40,50),COLRGB(230,230,230) }, { COLRGB(220,170,40),COLRGB(60,60,60) }, { COLRGB(40,140,70),COLRGB(230,140,40) }, { COLRGB(50,80,180),COLRGB(230,230,230) },
    { COLRGB(180,70,40),COLRGB(60,150,150) }, { COLRGB(140,70,150),COLRGB(230,180,50) }, { COLRGB(50,90,170),COLRGB(240,200,60) }, { COLRGB(230,230,230),COLRGB(210,50,60) }
};
const unsigned int tavern_walls[KINDS]={ COLRGB(43,21,20),COLRGB(50,34,14),COLRGB(18,40,26),COLRGB(24,28,56),COLRGB(43,30,20),COLRGB(48,20,44),COLRGB(20,34,50),COLRGB(56,22,24) };
const char* kind_adjective[KINDS]={ "English","German","Irish","French","Indian","Black","Nordic","Polish" };
/* End comma spacing override */
void town_flag_colors(int year,unsigned int* one,unsigned int* two) {
    int first,second;
    town_mix(year,&first,&second);
    *one=town_flags[first][0];*two=second<0?town_flags[first][1]:town_flags[second][0];
    if (year>=1917) { *one=home_foreign()?COLRGB(200,40,40):COLRGB(200,50,60);*two=home_foreign()?WHITE:COLRGB(60,80,180); }
}
/* a string of flags over the top of the screen. It's up in town, wherever you go */
void town_bunting(int year) {
    int n,row;
    unsigned int c[2];
    town_flag_colors(year,&c[0],&c[1]);
    gfx_hline(0,SCREENW-1,51,GRAY);
    for (n=0;n<40;n++) { for (row=0;row<8;row++) { gfx_hline(n*20+3+row*7/8,n*20+17-row*7/8,52+row,c[n%2]); } }
}
/* "Guten Tag! Mostly German, some French." */
void town_greeting(char* text,int year) {
    int first,second;
    town_mix(year,&first,&second);
    text_add(text,town_word(SAYHELLO,year));text_add(text,"! Mostly ");text_add(text,kind_adjective[native_town(year)?KINDNATIVE:first]);
    if (second>=0||native_town(year)) { text_add(text,", some ");text_add(text,kind_adjective[native_town(year)?first:second]); }
    text_add(text,".");
}

/* ═══ drawing the buildings ═════════════════════════════════════════════ */

/* Draws one building in its style, any size. Flat walls, straight roofs. Everything counts up from the middle of the front step */

#define ROOFLOW 0
#define ROOFSTEEP 1
#define ROOFWIDE 2      /* sticks out over a porch */
#define ROOFWINDOWS 3   /* steep sides and a flat top */
#define ROOFFRONT 4     /* the triangle faces the street */
#define ROOFSTEPS 5
#define ROOFLEAN 6      /* long in the back */
#define ROOFFLAT 7
#define ROOFDOME 8
#define ROOFCONE 9
#define WALLPLAIN 0
#define WALLBOARDS 1
#define WALLBEAMS 2
#define WALLPOSTS 3
#define WALLLOGS 4
#define WALLSTONE 5
#define BITPORCH 1
#define BITCHIMNEY 2
#define BITCHIMNEYS 4
#define BITSHUTTERS 8
#define BITCORNERS 16
#define BITCOLUMNS 32
#define BITFLOWERS 64
struct look { int roof,wall,rise,peak;unsigned int color,top,trim;int bits; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct look look_table[LOOKKINDS][LOOKERAS]={
    { { ROOFLEAN,WALLBOARDS,14,12,COLRGB(170,150,120),COLRGB(86,70,58),COLRGB(230,224,206),BITCHIMNEY },
      { ROOFFRONT,WALLBOARDS,16,10,COLRGB(236,236,230),COLRGB(80,84,92),COLRGB(250,250,250),BITCOLUMNS },
      { ROOFSTEEP,WALLBOARDS,16,14,COLRGB(120,150,146),COLRGB(92,60,70),COLRGB(240,226,190),BITCHIMNEY+BITPORCH+BITCORNERS } },
    { { ROOFSTEEP,WALLBEAMS,15,15,COLRGB(236,226,200),COLRGB(150,70,50),COLRGB(84,54,34),BITCHIMNEY },
      { ROOFSTEEP,WALLSTONE,16,13,COLRGB(196,184,152),COLRGB(120,64,50),COLRGB(80,110,80),BITSHUTTERS+BITCHIMNEY },
      { ROOFSTEPS,WALLSTONE,18,12,COLRGB(196,132,84),COLRGB(110,60,48),COLRGB(236,226,200),BITSHUTTERS } },
    { { ROOFLOW,WALLPLAIN,12,8,COLRGB(240,240,234),COLRGB(204,172,92),COLRGB(190,50,40),BITCHIMNEYS },
      { ROOFLOW,WALLSTONE,13,8,COLRGB(160,162,160),COLRGB(84,92,104),COLRGB(40,120,70),BITCHIMNEYS },
      { ROOFLOW,WALLBOARDS,19,6,COLRGB(196,206,190),COLRGB(70,80,76),COLRGB(40,130,70),BITCHIMNEYS } },
    { { ROOFWIDE,WALLPOSTS,12,12,COLRGB(226,214,186),COLRGB(126,96,66),COLRGB(110,76,48),BITPORCH },
      { ROOFWIDE,WALLPLAIN,13,11,COLRGB(240,236,224),COLRGB(106,84,74),COLRGB(70,120,190),BITPORCH+BITSHUTTERS },
      { ROOFWINDOWS,WALLPLAIN,16,11,COLRGB(226,212,190),COLRGB(84,98,124),COLRGB(240,236,224),BITCHIMNEYS } },
    { { ROOFDOME,WALLPLAIN,0,20,COLRGB(158,124,82),COLRGB(110,82,52),COLRGB(80,58,38),0 },
      { ROOFLOW,WALLLOGS,12,8,COLRGB(140,102,66),COLRGB(116,88,58),COLRGB(80,58,38),BITCHIMNEYS },
      { ROOFLOW,WALLLOGS,12,8,COLRGB(150,112,74),COLRGB(90,76,62),COLRGB(40,150,170),BITCHIMNEY } },
    { { ROOFLOW,WALLLOGS,12,8,COLRGB(136,100,66),COLRGB(96,74,54),COLRGB(90,60,40),BITCHIMNEYS },
      { ROOFFRONT,WALLBOARDS,14,10,COLRGB(196,186,166),COLRGB(92,84,78),COLRGB(150,60,50),BITPORCH },
      { ROOFFRONT,WALLBOARDS,15,9,COLRGB(110,186,190),COLRGB(80,80,90),COLRGB(240,200,80),BITPORCH+BITCORNERS } },
    { { ROOFLOW,WALLLOGS,12,9,COLRGB(130,92,60),COLRGB(92,150,70),COLRGB(236,232,220),BITCHIMNEY },
      { ROOFSTEEP,WALLBOARDS,14,12,COLRGB(160,48,42),COLRGB(76,70,70),COLRGB(244,244,240),BITCORNERS+BITCHIMNEY },
      { ROOFSTEEP,WALLBOARDS,16,12,COLRGB(230,196,96),COLRGB(130,62,52),COLRGB(248,248,244),BITCORNERS+BITPORCH } },
    { { ROOFSTEEP,WALLLOGS,11,18,COLRGB(150,106,62),COLRGB(100,78,56),COLRGB(214,176,110),0 },
      { ROOFSTEEP,WALLLOGS,12,18,COLRGB(170,120,66),COLRGB(90,72,58),COLRGB(236,206,130),BITPORCH },
      { ROOFSTEEP,WALLLOGS,13,17,COLRGB(96,140,186),COLRGB(92,70,60),COLRGB(248,244,226),BITSHUTTERS+BITFLOWERS } },
    { { ROOFWIDE,WALLBOARDS,12,8,COLRGB(150,160,124),COLRGB(84,72,62),COLRGB(240,236,220),BITPORCH },
      { ROOFWINDOWS,WALLPLAIN,19,7,COLRGB(214,204,170),COLRGB(84,104,84),COLRGB(248,246,236),BITPORCH },
      { ROOFLOW,WALLBOARDS,17,7,COLRGB(244,244,242),COLRGB(60,70,90),COLRGB(40,90,70),BITSHUTTERS } }
};
/* End comma spacing override */

int pen_x,pen_y,pen_s;
void pen_box(int x,int y,int w,int h,unsigned int color) { gfx_rect_fill(pen_x+x*pen_s,pen_y+y*pen_s,w*pen_s,h*pen_s,color); }
unsigned int tone(unsigned int color,int percent) { return COLRGB((int)((color>>16)&255)*percent/100,(int)((color>>8)&255)*percent/100,(int)(color&255)*percent/100); }
/* a triangle, as wide as w at the bottom and top wide on top */
void pen_roof(int mid,int y,int w,int top,int h,unsigned int color) { int n,wide;for (n=0;n<h;n++) { wide=w-(w-top)*n/bigger(h-1,1);pen_box(mid-wide/2,y-1-n,wide,1,color); } }

void draw_wall(int left,int rise,int w,int wall,unsigned int color,unsigned int trim) {
    int n,k;
    unsigned int dark=tone(color,82);
    pen_box(left,-rise,w,rise,color);
    if (wall==WALLBOARDS) { for (n=3;n<rise;n+=3) { pen_box(left,-n,w,1,tone(color,90)); } }
    if (wall==WALLLOGS) { for (n=1;n<rise;n+=3) { pen_box(left-1,-n-1,w+2,1,dark); } }
    if (wall==WALLPOSTS) { for (n=0;n<w;n+=4) { pen_box(left+n,-rise,1,rise,trim); } }
    if (wall==WALLSTONE) { for (n=1;n<rise;n+=3) { for (k=n%2*3;k<w-2;k+=6) { pen_box(left+k,-n-1,3,1,dark); } } }
    if (wall==WALLBEAMS) {
        for (n=0;n<=4;n++) { pen_box(left+(w-1)*n/4,-rise,1,rise,trim); }
        pen_box(left,-rise,w,1,trim);pen_box(left,-rise/2,w,1,trim);
        for (n=0;n<rise/2;n++) { pen_box(left+n*(w/4)/(rise/2),-rise+n,1,1,trim);pen_box(left+w-1-n*(w/4)/(rise/2),-rise+n,1,1,trim); }
    }
}
/* what hangs over the door of a shop, 9 by 6 */
void draw_shop_sign(int kind,int x,int y) {
    pen_box(x-6,y-1,12,8,plot_table[kind].roof);pen_box(x-5,y,10,6,plot_table[kind].wall);
    switch (kind) {
        case PLOTSMITHY: { pen_box(x-3,y+1,6,2,BLACK);pen_box(x-1,y+3,2,2,BLACK);break; }
        case PLOTBANK: { pen_box(x-2,y+1,4,4,GOLD);break; }
        case PLOTDOCTOR: { pen_box(x-1,y,2,6,RED);pen_box(x-3,y+2,6,2,RED);break; }
        case PLOTSTORE: { pen_box(x-3,y+1,6,4,COLRGB(150,100,50));pen_box(x-3,y+2,6,1,BLACK);break; }
        case PLOTMILL: { pen_box(x-3,y+1,2,4,GOLD);pen_box(x,y+1,2,4,GOLD);break; }
        case PLOTTAVERN: { pen_box(x-2,y+1,4,4,COLRGB(250,210,80));pen_box(x-2,y+1,4,1,WHITE);pen_box(x+2,y+2,1,2,WHITE);break; }
        case PLOTCOFFINS: { pen_box(x-1,y+1,3,4,COLRGB(170,120,80));break; }
        case PLOTPAPER: { pen_box(x-3,y+1,6,4,WHITE);pen_box(x-2,y+2,4,1,BLACK);pen_box(x-2,y+4,3,1,BLACK);break; }
    }
}
/* two boards on a post, since one doesn't fit the words */
void draw_for_sale(int x) {
    int size=bigger(pen_s*2/5,1);
    pen_box(x-1,-14,2,14,COLRGB(110,80,50));
    gfx_rect_fill(pen_x+x*pen_s-18*size,pen_y-24*pen_s,36*size,20*size,WHITE);gfx_rect(pen_x+x*pen_s-18*size,pen_y-24*pen_s,36*size,20*size,RED);
    if (size>1) { gfx_draw_big_string(pen_x+x*pen_s-12*size,pen_y-24*pen_s+2*size,"FOR",size,RED);gfx_draw_big_string(pen_x+x*pen_s-16*size,pen_y-24*pen_s+11*size,"SALE",size,RED);return; }
    gfx_draw_raw(pen_x+x*pen_s-12,pen_y-24*pen_s+2,"FOR",RED);gfx_draw_raw(pen_x+x*pen_s-16,pen_y-24*pen_s+11,"SALE",RED);
}
void draw_cross(int x,int y,unsigned int color) { pen_box(x,y-7,1,7,color);pen_box(x-2,y-5,5,1,color); }
void draw_ashes() { int n;for (n=0;n<8;n++) { pen_box(-18+n*5,-7-(n*7%5),6,7+(n*7%5),n%2?COLRGB(50,46,46):COLRGB(90,84,80)); } }

/* a wheel when it's on the river and sails when it isn't. wide is how far out the wall is */
int river_side(int n);
void draw_mill(const struct building* p,int wide,int top) {
    int n,side=river_side((int)(p-world.plot));
    const unsigned int wood=COLRGB(126,90,56),dark=COLRGB(90,62,40);
    if (side) {
        side=side<0?-wide-5:wide+5;
        for (n=0;n<15;n++) { int w=n<5?5+n*2:n>9?5+(14-n)*2:14;pen_box(side-w/2,-14+n,w,1,wood); }
        pen_box(side-1,-14,2,15,dark);pen_box(side-7,-7,14,2,dark);return;
    }
    for (n=2;n<13;n++) { pen_box(n,top-n,2,2,wood);pen_box(-n-1,top-n,2,2,wood);pen_box(n,top+n-1,2,2,wood);pen_box(-n-1,top+n-1,2,2,wood); }
    pen_box(-1,top-1,3,3,dark);
}

/* a church goes by what they believe and where they're from. The small ones out of logs are the early ones */
void draw_church(const struct building* p) {
    const struct sect *s=p->sect?&world.sect[p->sect-1]:NULL;
    int creed=p->style%10,folk=p->style/10%10,n,w=28,rise=17,early=bigger(p->built,p->redone)<1815;
    unsigned int stone=COLRGB(150,152,150),white=COLRGB(240,240,236),brick=COLRGB(168,74,58),wall,roof=COLRGB(86,86,104);
    if (early||creed==CREEDOWN) {
        /* one room, and the cross is two sticks */
        wall=creed==CREEDOWN?COLRGB(150,60,50):COLRGB(144,104,68);
        draw_wall(-13,14,26,creed==CREEDOWN?WALLBOARDS:WALLLOGS,wall,white);pen_roof(0,-14,30,2,12,COLRGB(90,74,60));
        if (creed!=CREEDREFORMED) { draw_cross(0,-25,creed==CREEDOWN?GOLD:COLRGB(60,40,26)); } else { pen_box(-3,-31,6,6,white); }
        pen_box(-3,-9,6,9,COLRGB(70,44,30));pen_box(-10,-10,4,5,COLRGB(250,220,110));pen_box(6,-10,4,5,COLRGB(250,220,110));
    } else if (creed==CREEDCATHOLIC&&folk==KINDEAST) {
        /* two towers with green onions on */
        wall=brick;draw_wall(-10,20,20,WALLSTONE,wall,white);pen_roof(0,-20,22,2,9,COLRGB(92,120,100));
        for (n=-1;n<=1;n+=2) {
            draw_wall(n*14-4,27,8,WALLSTONE,wall,white);pen_box(n*14-5,-29,10,2,white);pen_box(n*14-4,-33,8,4,COLRGB(80,150,120));pen_box(n*14-5,-32,10,2,COLRGB(80,150,120));
            pen_box(n*14-2,-35,4,2,COLRGB(80,150,120));draw_cross(n*14-1,-35,GOLD);pen_box(n*14-1,-22,2,6,COLRGB(250,220,110));
        }
        pen_box(-3,-17,6,6,COLRGB(250,200,90));pen_box(-3,-9,6,9,COLRGB(60,40,30));
    } else if (creed==CREEDCATHOLIC&&folk==IRISH) {
        draw_wall(-15,17,22,WALLSTONE,stone,white);pen_roof(-4,-17,26,2,13,COLRGB(74,84,96));draw_wall(6,26,9,WALLSTONE,tone(stone,94),white);pen_roof(10,-26,11,1,11,COLRGB(74,84,96));
        draw_cross(10,-36,white);pen_box(9,-42,1,1,white);pen_box(11,-42,1,1,white);pen_box(9,-40,1,1,white);pen_box(11,-40,1,1,white);
        for (n=0;n<3;n++) { pen_box(-13+n*6,-12,2,7,n%2?COLRGB(90,180,110):COLRGB(250,220,110)); }
        pen_box(8,-9,5,9,COLRGB(40,90,60));
    } else if (creed==CREEDCATHOLIC) {
        /* French, or a mission: white, and the little tower sits on the roof */
        wall=folk==GERMAN?COLRGB(214,190,140):white;draw_wall(-14,rise,w,folk==GERMAN?WALLSTONE:WALLPLAIN,wall,white);pen_roof(0,-rise,34,4,14,COLRGB(120,70,60));
        pen_box(-3,-39,6,10,wall);pen_box(-1,-37,2,4,COLRGB(60,60,80));pen_roof(0,-39,10,1,6,COLRGB(120,70,60));draw_cross(0,-44,GOLD);
        pen_box(-2,-24,4,4,COLRGB(110,170,230));pen_box(-3,-10,6,10,COLRGB(90,50,36));for (n=0;n<2;n++) { pen_box(-11+n*18,-12,4,7,COLRGB(250,220,110)); }
    } else if (creed==CREEDLUTHERAN&&folk==KINDNORDIC) {
        /* roofs on roofs on roofs */
        wall=COLRGB(112,72,48);draw_wall(-14,11,w,WALLPOSTS,wall,tone(wall,80));pen_roof(0,-11,34,22,6,COLRGB(66,52,46));pen_box(-8,-23,16,7,wall);pen_roof(0,-22,24,10,7,COLRGB(66,52,46));
        pen_box(-3,-34,6,6,wall);pen_roof(0,-33,12,1,10,COLRGB(66,52,46));draw_cross(0,-42,GOLD);pen_box(-3,-8,6,8,COLRGB(200,60,50));pen_box(-11,-8,4,4,COLRGB(250,220,110));pen_box(7,-8,4,4,COLRGB(250,220,110));
    } else if (creed==CREEDLUTHERAN) {
        /* brick, and one steeple you can see from the next town */
        draw_wall(-14,rise,w,WALLSTONE,brick,white);pen_roof(0,-rise,32,2,10,roof);draw_wall(-5,27,10,WALLSTONE,tone(brick,92),white);pen_box(-6,-28,12,1,white);pen_roof(0,-28,11,1,17,COLRGB(70,110,96));
        draw_cross(0,-44,GOLD);pen_box(-2,-25,5,5,white);pen_box(0,-24,1,2,BLACK);pen_box(0,-23,2,1,BLACK);pen_box(-3,-9,6,9,COLRGB(60,40,30));
        for (n=0;n<2;n++) { pen_box(-12+n*20,-13,4,8,COLRGB(250,220,110)); }
    } else if (creed==CREEDANGLICAN) {
        /* a square tower, in case of knights */
        draw_wall(-16,15,24,WALLSTONE,stone,white);pen_roof(-4,-15,27,6,9,COLRGB(110,70,60));draw_wall(4,29,12,WALLSTONE,tone(stone,94),white);
        for (n=0;n<4;n+=1) { pen_box(4+n*3+(n>1),-32,2,3,tone(stone,94)); }
        pen_box(9,-42,1,10,BLACK);pen_box(10,-42,7,5,WHITE);pen_box(13,-42,1,5,RED);pen_box(10,-40,7,1,RED);
        pen_box(7,-9,6,9,COLRGB(70,44,30));pen_box(8,-24,4,6,COLRGB(110,170,230));for (n=0;n<3;n++) { pen_box(-14+n*6,-11,3,6,COLRGB(110,170,230)); }
    } else if (creed==CREEDBAPTIST) {
        draw_wall(-12,17,24,WALLBOARDS,white,white);pen_roof(0,-17,26,2,10,COLRGB(70,74,92));draw_wall(-17,21,8,WALLBOARDS,white,white);draw_wall(9,26,8,WALLBOARDS,white,white);
        pen_roof(-13,-21,10,1,6,COLRGB(70,74,92));pen_roof(13,-26,10,1,8,COLRGB(70,74,92));draw_cross(13,-33,COLRGB(60,60,70));pen_box(-4,-10,8,10,RED);pen_box(0,-10,1,10,tone(RED,60));
        pen_box(-3,-19,6,5,COLRGB(170,110,220));pen_box(-15,-14,4,6,COLRGB(250,220,110));pen_box(11,-14,4,6,COLRGB(250,220,110));
    } else {
        /* no cross and no color. There was a meeting about the clock */
        draw_wall(-14,18,w,WALLBOARDS,white,white);pen_roof(0,-18,32,2,9,COLRGB(80,84,92));for (n=0;n<4;n++) { pen_box(-13+n*8,-18,2,18,COLRGB(250,250,250));pen_box(-11+n*8,-18,1,18,COLRGB(200,204,206)); }
        pen_box(-5,-35,10,9,white);pen_box(-2,-33,4,4,GRAY);pen_box(-6,-36,12,1,COLRGB(80,84,92));pen_box(-3,-41,6,5,white);pen_roof(0,-41,8,1,3,COLRGB(80,84,92));pen_box(0,-48,1,5,BLACK);pen_box(-2,-47,5,1,GOLD);
        pen_box(-3,-10,6,10,COLRGB(40,60,50));
    }
    if (s==NULL) { pen_box(-5,-7,10,2,COLRGB(130,90,50));pen_box(-5,-4,10,2,COLRGB(130,90,50)); }
}

/* brick is yellow where Germans built it and red everywhere else */
unsigned int wall_color(const struct building* p,const struct look* l) {
    return p->brick&&l->wall!=WALLBEAMS?(style_kind(p->style)==GERMAN?COLRGB(206,176,120):COLRGB(168,74,58)):l->color;
}

void draw_town_house(const struct building* p) {
    const struct look *l=&look_table[style_kind(p->style)][style_era(p->style)];
    int kind=p->used-1,n,w=kind==PLOTHOUSE?28:38,rise=l->rise+(kind==PLOTHOUSE?0:4),left=-w/2,roof=l->roof,peak=l->peak,dark=p->closed||!p->owner,light=dark?COLRGB(40,40,50):COLRGB(250,220,110),mid=0;
    unsigned int wall=wall_color(p,l),trim=look_table[style_trim(p->style)][style_era(p->style)].trim;
    if (style_trim(p->style)==style_kind(p->style)) { trim=l->trim; }
    if (roof==ROOFDOME&&kind!=PLOTHOUSE) { roof=ROOFLOW;rise=14;peak=8; }
    if (roof==ROOFDOME&&home_area()==AREAPLAINS) { roof=ROOFCONE; }
    if (roof==ROOFDOME) {
        for (n=0;n<18;n++) { int wide=30-n*n*22/324;pen_box(-wide/2,-1-n,wide,1,n%5==4?tone(wall,78):wall); }
        for (n=-10;n<=10;n+=5) { pen_box(n,-14,1,14,tone(wall,78)); }
        pen_box(-3,-9,6,9,COLRGB(50,36,26));pen_box(-2,-22,3,3,COLRGB(170,170,170));return;
    }
    if (roof==ROOFCONE) {
        wall=COLRGB(214,190,150);pen_roof(0,0,26,3,30,wall);pen_box(-3,-34,1,5,COLRGB(90,60,40));pen_box(0,-35,1,6,COLRGB(90,60,40));pen_box(2,-34,1,5,COLRGB(90,60,40));
        for (n=-1;n<=1;n++) { pen_box(n*6-1,-6,3,2,RED); }
        pen_box(-2,-9,4,9,COLRGB(50,36,26));return;
    }
    /* shops in English towns put up a big flat front and hope nobody walks around it */
    if (plot_table[kind].shop&&(style_kind(p->style)==KINDENGLISH||style_kind(p->style)==KINDAMERICA)&&p->built>=1840) { roof=ROOFFLAT; }
    if (kind==PLOTCOURT||kind==PLOTBANK) { wall=p->brick?wall:COLRGB(230,226,210);roof=kind==PLOTCOURT?ROOFFRONT:ROOFFLAT; }
    draw_wall(left,rise,w,p->brick&&l->wall!=WALLBEAMS?WALLSTONE:kind==PLOTCOURT||kind==PLOTBANK?WALLPLAIN:l->wall,wall,l->wall==WALLBEAMS||l->wall==WALLPOSTS?l->trim:trim);
    if (roof==ROOFSTEEP||roof==ROOFLOW) { pen_roof(0,-rise,w+4,roof==ROOFLOW?w-8:2,peak,l->top); }
    if (roof==ROOFWIDE) { pen_roof(0,-rise+2,w+10,w-12,peak,l->top); }
    if (roof==ROOFLEAN) { mid=-4;for (n=0;n<peak;n++) { pen_box(left-2+n*(w/2-3)/peak,-rise-1-n,w+4-n*(w/2-3)/peak-n*(w/2+3)/peak,1,l->top); } }
    if (roof==ROOFWINDOWS) {
        pen_roof(0,-rise,w+4,w-6,peak,l->top);pen_box(-w/2+2,-rise-peak-1,w-4,1,tone(l->top,70));
        for (n=-1;n<=1;n+=2) { pen_box(n*8-2,-rise-peak+2,5,peak-4,trim);pen_box(n*8-1,-rise-peak+3,3,peak-6,light); }
    }
    if (roof==ROOFFRONT) { pen_roof(0,-rise,w+4,2,peak,l->top);pen_roof(0,-rise,w-2,2,peak-2,tone(wall,94)); }
    if (roof==ROOFSTEPS) { for (n=0;n<4;n++) { pen_box(left+n*4,-rise-3-n*3,w-n*8,3,n%2?tone(wall,94):wall);pen_box(left+n*4,-rise-3-n*3,w-n*8,1,trim); } }
    if (roof==ROOFFLAT) { pen_box(left-1,-rise-8,w+2,8,wall);pen_box(left-2,-rise-9,w+4,2,trim); }
    if (l->bits&BITCHIMNEY&&roof!=ROOFFLAT) { pen_box(mid-2,-rise-peak-3,4,6,COLRGB(120,70,60)); }
    if (l->bits&BITCHIMNEYS&&roof!=ROOFFLAT) { pen_box(left+1,-rise-peak-1,3,5,COLRGB(110,104,100));pen_box(-left-4,-rise-peak-1,3,5,COLRGB(110,104,100)); }
    if (l->bits&BITCORNERS) { pen_box(left,-rise,1,rise,trim);pen_box(-left-1,-rise,1,rise,trim); }
    /* windows, one floor or two */
    for (n=rise>=17?0:1;n<2;n++) {
        int k,top=n?-10:-rise+2;
        for (k=-1;k<=1;k+=2) {
            int at=k*(w/2-6)-2;
            if (l->bits&BITSHUTTERS) { pen_box(at-2,top,8,5,trim); }
            pen_box(at,top,4,5,light);if (dark) { pen_box(at-1,top+1,6,1,COLRGB(130,90,50));pen_box(at-1,top+3,6,1,COLRGB(130,90,50)); }
            if (l->bits&BITFLOWERS) { pen_box(at-1,top+5,2,1,RED);pen_box(at+2,top+5,2,1,GOLD); }
        }
    }
    pen_box(-3,-9,6,9,tone(trim,62));pen_box(1,-5,1,1,GOLD);
    if (l->bits&BITPORCH||(kind==PLOTTAVERN&&!(l->bits&BITCOLUMNS))) { pen_box(left-3,-12,w+6,2,roof==ROOFWIDE?l->top:tone(trim,90));for (n=0;n<4;n++) { pen_box(left-2+n*(w+2)/3,-10,1,10,trim); } }
    if (l->bits&BITCOLUMNS||kind==PLOTCOURT||kind==PLOTBANK) { for (n=0;n<4;n++) { pen_box(left+1+n*(w-4)/3,-rise,2,rise,COLRGB(250,250,246)); } }
    if (kind==PLOTCOURT) { pen_box(-4,-rise-peak-6,8,8,COLRGB(236,232,216));pen_roof(0,-rise-peak-6,10,1,5,COLRGB(90,130,110));pen_box(0,-rise-peak-17,1,6,BLACK);pen_box(1,-rise-peak-17,6,3,coin==COINPOUNDS?RED:COLRGB(60,90,190)); }
    if (kind==PLOTSCHOOL) { pen_box(-4,-rise-peak-5,8,6,trim);pen_box(-1,-rise-peak-4,3,3,GOLD);pen_roof(0,-rise-peak-5,10,1,4,l->top); }
    if (kind==PLOTJAIL) { for (n=0;n<3;n++) { pen_box(left+4+n*2,-10,1,5,BLACK);pen_box(-left-8+n*2,-10,1,5,BLACK); } }
    if (kind==PLOTSMITHY&&!dark) { pen_box(-left-7,-rise-peak-4,4,12,COLRGB(70,70,76));pen_box(-left-6,-rise-peak-8,4,3,COLRGB(170,170,170)); }
    if (kind==PLOTMILL) { draw_mill(p,w/2,-rise-peak-2); }
    if (plot_table[kind].shop||kind==PLOTBANK) { draw_shop_sign(kind,0,roof==ROOFFLAT?-rise-6:-rise+1); }
    if (p->shape<40) { pen_box(left+5,-rise-4,5,3,COLRGB(50,56,50));pen_box(-left-8,-4,4,4,COLRGB(50,50,50)); }
    if (p->closed) { draw_for_sale(0); }
}

/* from across town: a wall, a roof, a door, and the one thing that tells you what it is */
void draw_plain_church(const struct building* p) {
    int creed=p->style%10,folk=p->style/10%10,n;
    unsigned int wall=COLRGB(240,240,236),roof=COLRGB(86,86,104),cross=GOLD;
    if (bigger(p->built,p->redone)<1815||creed==CREEDOWN) {
        pen_box(-12,-13,24,13,creed==CREEDOWN?COLRGB(150,60,50):COLRGB(144,104,68));pen_roof(0,-13,28,2,11,COLRGB(90,74,60));
        pen_box(-3,-8,6,8,COLRGB(70,44,30));if (creed!=CREEDREFORMED) { draw_cross(0,-23,creed==CREEDOWN?GOLD:COLRGB(60,40,26)); } return;
    }
    if (creed==CREEDCATHOLIC) { wall=folk==KINDEAST?COLRGB(168,74,58):folk==IRISH?COLRGB(150,152,150):folk==GERMAN?COLRGB(214,190,140):wall;roof=folk==KINDEAST?COLRGB(80,150,120):folk==IRISH?roof:COLRGB(120,70,60); }
    if (creed==CREEDLUTHERAN) { wall=folk==KINDNORDIC?COLRGB(112,72,48):COLRGB(168,74,58);roof=folk==KINDNORDIC?COLRGB(66,52,46):COLRGB(70,110,96); }
    if (creed==CREEDANGLICAN) { wall=COLRGB(150,152,150);roof=COLRGB(110,70,60); }
    pen_box(-13,-15,26,15,wall);pen_roof(0,-15,30,4,9,roof);
    if (creed==CREEDCATHOLIC&&folk==KINDEAST) { for (n=-1;n<=1;n+=2) { pen_box(n*13-4,-26,8,26,wall);pen_box(n*13-4,-31,8,5,roof);draw_cross(n*13-1,-31,cross); } }
    else if (creed==CREEDANGLICAN) { pen_box(4,-28,11,28,wall);pen_box(4,-31,3,3,wall);pen_box(12,-31,3,3,wall); }
    else if (creed==CREEDREFORMED) { pen_box(-4,-34,8,14,wall);pen_roof(0,-34,10,1,4,roof); }
    else { pen_box(-4,-28,8,28,wall);pen_roof(0,-28,10,1,creed==CREEDLUTHERAN?12:7,roof);draw_cross(0,creed==CREEDLUTHERAN?-39:-34,cross); }
    pen_box(-3,-8,6,8,COLRGB(70,44,30));
}
void draw_plain_house(const struct building* p) {
    const struct look *l=&look_table[style_kind(p->style)][style_era(p->style)];
    int kind=p->used-1,n,w=kind==PLOTHOUSE?26:36,rise=kind==PLOTHOUSE?12:16,peak=smaller(l->peak,12),roof=l->roof;
    unsigned int wall=wall_color(p,l);
    if (roof==ROOFDOME&&kind==PLOTHOUSE) {
        if (home_area()==AREAPLAINS) { pen_roof(0,0,24,2,28,COLRGB(214,190,150)); } else { pen_roof(0,0,28,14,16,l->color); }
        pen_box(-2,-8,5,8,COLRGB(50,36,26));return;
    }
    if (kind==PLOTCOURT||kind==PLOTBANK) { wall=p->brick?wall:COLRGB(230,226,210); }
    pen_box(-w/2,-rise,w,rise,wall);
    if (kind==PLOTBANK) { pen_box(-w/2-1,-rise-7,w+2,7,tone(wall,86)); }
    else if (roof==ROOFSTEPS) { for (n=0;n<3;n++) { pen_box(-w/2+n*5,-rise-4-n*4,w-n*10,4,wall); } }
    else { pen_roof(0,-rise,w+(roof==ROOFWIDE?8:4),roof==ROOFWINDOWS||roof==ROOFLOW||roof==ROOFWIDE?w-10:2,roof==ROOFSTEEP?peak:smaller(peak,9),l->top); }
    pen_box(-3,-8,6,8,tone(l->trim,60));
    if (kind==PLOTHOUSE) { for (n=-1;n<=1;n+=2) { pen_box(n*8-2,-8,4,4,p->closed||!p->owner?COLRGB(40,40,50):COLRGB(250,220,110)); } }
    if (kind==PLOTCOURT) { pen_box(0,-rise-20,1,12,BLACK);pen_box(1,-rise-20,8,5,coin==COINPOUNDS?RED:COLRGB(60,90,190)); }
    if (kind==PLOTSCHOOL) { pen_box(-4,-rise-14,8,7,wall);pen_box(-1,-rise-12,3,3,GOLD); }
    if (kind==PLOTMILL) { draw_mill(p,w/2,-rise-12); }
    if (plot_table[kind].shop) { draw_shop_sign(kind,0,-rise+1); }
    if (p->closed) { draw_for_sale(0); }
}

void draw_worksite(const struct building* p);
/* x is the middle and y is the ground. s is how big. In the town they're plain, and up close they've got everything */
void draw_building(int x,int y,int s,const struct building* p) {
    pen_x=x;pen_y=y;pen_s=s;
    if (p->used-1==PLOTASHES) { draw_ashes(); } else if (p->used-1>PLOTASHES) { draw_worksite(p); } else if (s==1&&p->used-1==PLOTCHURCH) { draw_plain_church(p); } else if (s==1) { draw_plain_house(p); } else if (p->used-1==PLOTCHURCH) { draw_church(p); } else { draw_town_house(p); }
}

/* ═══ buildings and who owns them ═══════════════════════════════════════ */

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

/* a building picked at random that hasn't burned down, or -1 if there aren't any */
int any_building() {
    int k,n;
    for (k=0,n=rand_range(0,PLOTS-1);k<PLOTS&&(!world.plot[n].used||plot_kind(n)==PLOTASHES);k++) { n=(n+1)%PLOTS; }
    return k<PLOTS?n:-1;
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
        n=any_building();if (n<0) { return; }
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

/* ═══ a year inside everybody's head ════════════════════════════════════ */

void lead_found(int who);
void pipes_laid(int kind,int year);

/* ═══ rivers, hills and water ═══════════════════════════════════════════ */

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

/* ═══ churches, songs and holidays ══════════════════════════════════════ */

/*
What people in town believe, sing and celebrate. Nobody wrote any of it ahead of time. A church is a name and three rules, and
when somebody can't stand the preacher they start one with a different rule. A song is about something that happened, and
people sing it until they forget who it was about. A holiday is the same thing with food.
*/

#define SECTFIRSTS 14
#define SECTSECONDS 12
/* Begin comma spacing override so lots of rows fit on a line */
const char* sect_firsts[SECTFIRSTS]={ "First","Second","Quiet","Loud","True","Truer","Upright","Unpainted","Slow","Regular","Improved","Original","Barefoot","Everlasting" };
const char* sect_seconds[SECTSECONDS]={ "Church of the Open Window","Meeting of the Long Hymn","Brethren of the Soup","Chapel of Good Posture","Assembly of Wet Boots","Fellowship of the Crooked Pew","Church of the Second Helping","Order of Plain Butter","Gathering in the Barn","Congregation of the Hill","Friends of the Bell","Meeting of the Early Risers" };
struct tenet_info { const char* text;int need,amount; };
#define TENETKINDS 20
const struct tenet_info tenet_table[TENETKINDS]={
    { "Supper after every service",NEEDCOMPANY,4 },
    { "No talking until noon",NEEDQUIET,4 },
    { "No drinking, not even at weddings",NEEDDRINK,-6 },
    { "One small glass is medicine",NEEDDRINK,3 },
    { "Everybody sings, even Amos",NEEDCHURCH,3 },
    { "The sermon ends when the candle does",NEEDCHURCH,2 },
    { "The sermon ends when somebody cries",NEEDCHURCH,4 },
    { "Buttons are for showing off",NEEDCOMPANY,-2 },
    { "Fish can hear you",NEEDQUIET,2 },
    { "Families sit together",NEEDFAMILY,4 },
    { "Men on the left, women on the right, geese outside",NEEDFAMILY,-3 },
    { "Work is a kind of praying",NEEDWORK,4 },
    { "Resting is a kind of praying",NEEDWORK,-3 },
    { "The left pew is holy",NEEDCHURCH,1 },
    { "No pie on Tuesdays",NEEDCOMPANY,-1 },
    { "Everybody confesses out loud",NEEDCOMPANY,3 },
    { "Nobody confesses anything",NEEDQUIET,3 },
    { "The bell rings at four in the morning",NEEDQUIET,-4 },
    { "Hats stay on",NEEDCHURCH,1 },
    { "Hats come off",NEEDCHURCH,1 }
};
#define SONGTITLES 8
const char* song_titles[SONGTITLES]={ "The Ballad of @","What @ Did","Oh, @","@ Down by the River","Don't Be Like @","Forty Verses on @","@ Never Said Goodbye","Goodnight, @" };
#define SONGTUNES 8
const char* song_starts[SONGTUNES]={ "Come gather round the stove, my dears, and somebody hold the dog,","Oh, the moon was up and the milk was sour and the rooster had it wrong,","I'll tell it once and I'll tell it slow, and then I'll tell it twice,","It was cold that night, or it was hot. My grandmother says both.",
    "Now some of you were there that day, and some of you owe me money,","Hey ho, the wagon broke, and nobody knew the way,","There's a stone out there by the crooked tree, and nobody reads the thing,","Sing it soft or sing it loud, but sing it before the pie," };
const char* song_ends[SONGTUNES]={ "And the river went on by, by, by, and the river went on by.","And that's why we don't, why we don't, why we don't anymore.","And if you see them, tell them so, and ask about the ladder.","And everybody cried but the goose, the goose, and everybody cried but the goose.",
    "So pass the potatoes and close the door, there's eleven more verses to go.","And the bell rang once for the ones who left, and twice for the ones who stayed.","Oh, it wasn't me and it wasn't you, but it might have been your brother.","And we never did find the hat, my dears. We never did find the hat." };
const char* month_names[12]={ "January","February","March","April","May","June","July","August","September","October","November","December" };
/* End comma spacing override */

/* The real ones. Who goes where comes from where their families are from, and only some of them let you get divorced */
struct creed_info { const char* name;const char* preacher;int divorce; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct creed_info creed_table[CREEDS]={ { "Homemade","Preacher",1 }, { "Catholic","Father",0 }, { "Lutheran","Pastor",1 }, { "Anglican","Vicar",0 }, { "Reformed","Reverend",1 }, { "Baptist","Reverend",1 } };
#define CHURCHNAMES 48
#define CHURCHGROUP 6
const char* church_names[CHURCHNAMES]={
    "Saint Genevieve","Notre Dame of the Mud","Saint Louis","Sacred Heart","Saint Denis with the Head","Our Lady of the Long Lunch",
    "Saint Patrick's","Saint Brigid's","Saint Brendan's","Our Lady of the Wet Hill","Saint Columba's","Holy Redeemer",
    "Saint Stanislaus","Saint Casimir","Saint Hedwig","Saint Wenceslaus","Holy Trinity","Saint Florian of the Buckets",
    "Saint Boniface","Saint Joseph","Saint Hubert of the Deer","Saint Walburga","Saint Ulrich","Holy Cross",
    "Zion Lutheran","Trinity Lutheran","Saint John's Lutheran","Immanuel Lutheran","Old Zion Lutheran","Reformation Lutheran",
    "Our Savior's Lutheran","Nidaros Lutheran","Saint Olaf's Lutheran","Bethlehem Lutheran","Elim Lutheran","Long Winter Lutheran",
    "Christ Church","Saint George's","Saint Swithin's","All Saints","Saint Alban's","Holy Innocents",
    "First Presbyterian","Bethel A.M.E.","Second Presbyterian","Mount Zion Baptist","First Congregational","Shiloh Baptist"
};
/* End comma spacing override */
int creed_of(int origin,int family) {
    switch (origin_kind(origin)) {
        case FRENCH: case IRISH: case KINDEAST: { return CREEDCATHOLIC; }
        case GERMAN: { return family%4==0?CREEDCATHOLIC:CREEDLUTHERAN; }
        case KINDNORDIC: { return CREEDLUTHERAN; }
        case KINDBLACK: { return CREEDBAPTIST; }
        case KINDNATIVE: { return CREEDOWN; }
    }
    return family%2?CREEDANGLICAN:CREEDREFORMED;
}
int own_creed(int i) { return creed_of(town.who[i].person.origin,town.who[i].family); }
int church_name(int creed,int folk) {
    int row=creed==CREEDCATHOLIC?folk==IRISH?1:folk==KINDEAST?2:folk==GERMAN?3:0:creed==CREEDLUTHERAN?folk==KINDNORDIC?5:4:creed==CREEDANGLICAN?6:7,n,k,used,tries;
    for (tries=0;tries<30;tries++) {
        n=row<7?rand_range(0,CHURCHGROUP-1):rand_range(0,2)*2+(creed==CREEDBAPTIST);n+=row*CHURCHGROUP;
        for (k=0,used=0;k<SECTS;k++) { used+=world.sect[k].used&&world.sect[k].name==n+1; }
        if (!used) { break; }
    }
    return n+1;
}
/* yours, or whatever your family was if you don't go */
int your_creed() { return world.your_sect?world.sect[world.your_sect-1].creed:world.left_church?CREEDOWN:creed_of(life.self.origin,kin.who[kin.self].last); }

void add_sect(char* text,int n) { if (!in_range(n,SECTS)) { text_add(text,"no church");return; } if (world.sect[n].name) { text_add(text,church_names[world.sect[n].name-1]);return; } text_add(text,sect_firsts[world.sect[n].first]);text_add(text," ");text_add(text,sect_seconds[world.sect[n].second]); }
/* in the middle of a sentence */
void add_the_sect(char* text,int n) { if (in_range(n,SECTS)&&!world.sect[n].name) { text_add(text,"the "); } add_sect(text,n); }
void add_sect_name(char* text,int x) { if (x>=10000&&x-10000<CHURCHNAMES) { text_add(text,church_names[x-10000]);return; } if (x<0||x/100>=SECTFIRSTS||x%100>=SECTSECONDS) { return; } text_add(text,"the ");text_add(text,sect_firsts[x/100]);text_add(text," ");text_add(text,sect_seconds[x%100]); }
int pack_sect(int n) { return world.sect[n].name?9999+world.sect[n].name:world.sect[n].first*100+world.sect[n].second; }
int sect_members(int n) { int i,count=0;for (i=0;i<TOWNSPOTS;i++) { count+=town.who[i].used&&world.soul[i].faith==n+1; } return count+(world.your_sect==n+1); }
int sect_here(int n) { return world.sect[n].used&&!world.sect[n].gone; }
/* what their church does for a need every year */
int sect_gives(int i,int need) {
    int k,n=world.soul[i].faith-1,sum=0;
    if (n<0) { return 0; }
    for (k=0;k<TENETS;k++) { if (tenet_table[world.sect[n].tenet[k]].need==need) { sum+=tenet_table[world.sect[n].tenet[k]].amount; } }
    return need==NEEDCHURCH?sum/2:sum;
}

/* after is the one they walked out of, or -1. Returns its spot, or -1 */
int new_sect(int founder,int after,int creed) {
    int n,k,at=-1,tries;
    struct sect *s;
    for (n=0;n<SECTS;n++) { if (!world.sect[n].used) { at=n;break; } if (world.sect[n].gone&&(at<0||world.sect[n].gone<world.sect[at].gone)) { at=n; } }
    if (at<0) { return -1; }
    s=&world.sect[at];mem_set(s,0,sizeof(*s));
    for (tries=rand_range(0,3);tries<30;tries++) {
        s->first=rand_range(0,SECTFIRSTS-1);s->second=after>=0&&tries<2?world.sect[after].second:rand_range(0,SECTSECONDS-1);
        for (k=0,n=0;n<SECTS;n++) { k+=n!=at&&world.sect[n].used&&world.sect[n].first==s->first&&world.sect[n].second==s->second; }
        if (!k) { break; }
    }
    for (k=0;k<TENETS;k++) { s->tenet[k]=after>=0?world.sect[after].tenet[k]:rand_range(k*7,smaller(k*7+6,TENETKINDS-1)); }
    if (after>=0) { k=rand_range(0,TENETS-1);do { s->tenet[k]=rand_range(k*7,smaller(k*7+6,TENETKINDS-1)); } while (s->tenet[k]==world.sect[after].tenet[k]); }
    s->used=1;s->founder=rec_of(founder);s->preacher=town.who[founder].person.female?0:s->founder;s->year=world.now;s->after=after+1;
    for (n=0;n<TOWNSPOTS;n++) { if (world.soul[n].faith==at+1) { world.soul[n].faith=0; } }
    if (world.your_sect==at+1) { world.your_sect=0; }
    world.soul[founder].faith=at+1;s->folk=origin_kind(town.who[founder].person.origin);
    if (after>=0&&world.sect[after].creed!=CREEDCATHOLIC&&rand_range(0,1)) { s->creed=world.sect[after].creed; }
    if (creed) { s->creed=creed;s->name=church_name(creed,s->folk); }
    deed_add(creed?DEEDFOUNDED:after>=0?DEEDSCHISM:DEEDCHURCH,rec_of(founder),after>=0?world.sect[after].preacher:0,pack_sect(at));
    return at;
}

/* when there are enough of them they stop walking to the next town. Poles and Irish both want their own, and it's the same church */
void real_churches(int year) {
    int creed,folk,n,i,count,lead,k,have,here;
    for (creed=1;creed<CREEDS;creed++) {
        for (folk=0;folk<KINDS;folk++) {
            for (have=here=0,n=0;n<SECTS;n++) { here+=sect_here(n);if (sect_here(n)&&world.sect[n].creed==creed&&!world.sect[n].after) { have=bigger(have,world.sect[n].folk==folk?2:1); } }
            for (count=0,lead=NOBODY,i=0;i<TOWNSPOTS;i++) {
                if (!town.who[i].used||resident_age(i,year)<18||own_creed(i)!=creed||origin_kind(town.who[i].person.origin)!=folk) { continue; }
                count++;if (lead==NOBODY||world.soul[i].nature[NATUREFAITH]>world.soul[lead].nature[NATUREFAITH]) { lead=i; }
            }
            if (have==2||here>=SECTS-1||count<(have?8:4)||rand_range(1,100)>(have?12:40)) { continue; }
            k=new_sect(lead,-1,creed);if (k<0) { return; }
            world.sect[k].preacher=0;
            for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&own_creed(i)==creed&&(!world.soul[i].faith||origin_kind(town.who[i].person.origin)==folk)&&world.soul[i].nature[NATUREFAITH]>=22) { world.soul[i].faith=k+1; } }
        }
    }
}
/* people who can't stand each other anymore. What happens next is up to their church */
void couples_year(int year) {
    int i,j,k;
    for (i=0;i<TOWNSPOTS;i++) {
        j=town.who[i].spouse;
        if (!town.who[i].used||j==NOBODY||j<i||world.feel[i][j]+world.feel[j][i]>-20||rand_range(1,100)>20) { continue; }
        k=world.soul[i].faith?world.sect[world.soul[i].faith-1].creed:own_creed(i);
        if (creed_table[k].divorce||year>1915) {
            town.who[i].spouse=town.who[j].spouse=NOBODY;world.soul[i].stress=smaller(world.soul[i].stress+20,100);world.soul[j].stress=smaller(world.soul[j].stress+20,100);
            deed_add(DEEDDIVORCE,rec_of(i),rec_of(j),-1);
        } else { deed_add(DEEDAPART,rec_of(i),rec_of(j),-1);world.soul[i].need[NEEDQUIET]=world.soul[j].need[NEEDQUIET]=100;world.feel[i][j]=world.feel[j][i]=15; }
    }
}

void sects_year(int year) {
    int n,i,k,here=0,lead,best,score,left=0,tries;
    real_churches(year);
    for (n=0;n<SECTS;n++) { here+=sect_here(n); }
    if (here<2&&rand_range(1,100)<=(here?2:12)) {
        for (best=NOBODY,i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&resident_age(i,year)>=22&&!world.soul[i].jail&&(best==NOBODY||world.soul[i].nature[NATUREFAITH]+world.soul[i].skill[SKILLTALK]*2>world.soul[best].nature[NATUREFAITH]+world.soul[best].skill[SKILLTALK]*2)) { best=i; } }
        /* and their friends come along */
        k=best==NOBODY?-1:new_sect(best,-1,0);
        if (k>=0) { for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&(town.who[i].spouse==best||(!world.soul[i].faith&&here)||world.feel[i][best]>=20)) { world.soul[i].faith=k+1; } } }
    }
    /* kids go where their parents go, until they don't */
    for (i=0;i<TOWNSPOTS;i++) {
        struct soul *s=&world.soul[i];
        const struct resident *r=&town.who[i];
        if (!r->used||s->faith||s->nature[NATUREFAITH]<22) { continue; }
        k=r->mother!=NOBODY?world.soul[r->mother].faith:0;if (!k&&r->father!=NOBODY) { k=world.soul[r->father].faith; } if (!k&&r->spouse!=NOBODY) { k=world.soul[r->spouse].faith; }
        if (!k) {
            for (best=-1,score=-999,n=0;n<SECTS;n++) {
                if (!sect_here(n)) { continue; }
                lead=spot_of(world.sect[n].preacher);left=(lead==NOBODY?0:world.feel[i][lead])+smaller(sect_members(n),12)+(world.sect[n].creed&&world.sect[n].creed==own_creed(i)?70:0)+rand_range(-30,30);
                if (left>score) { score=left;best=n; }
            }
            k=best+1;
        }
        s->faith=k;
    }
    for (n=0;n<SECTS;n++) {
        struct sect *s=&world.sect[n];
        if (!sect_here(n)) { continue; }
        lead=spot_of(s->preacher);
        if (lead==NOBODY||world.soul[lead].faith!=n+1) {
            for (best=NOBODY,i=0;i<TOWNSPOTS;i++) {
                if (!town.who[i].used||town.who[i].person.female||world.soul[i].faith!=n+1||resident_age(i,year)<20) { continue; }
                score=world.soul[i].skill[SKILLTALK]*4+world.soul[i].nature[NATUREFAITH]+(town.who[i].job==WORKPREACHER?60:0);
                /* Rome wants him home alone */
                if (s->creed==CREEDCATHOLIC&&town.who[i].spouse!=NOBODY) { score-=200; }
                if (best==NOBODY||score>left) { best=i;left=score; }
            }
            lead=best;s->preacher=rec_of(best);
        }
        if (sect_members(n)<3&&(year-s->year>=4||lead==NOBODY)) {
            s->gone=year;deed_add(DEEDCHURCHEND,s->founder,0,pack_sect(n));if (world.your_sect==n+1) { world.your_sect=0; }
            for (i=0;i<TOWNSPOTS;i++) { if (world.soul[i].faith==n+1) { world.soul[i].faith=0; } }
            continue;
        }
        if (lead==NOBODY) { continue; } /* they read out loud to each other until somebody comes */
        if (rand_range(1,100)<=3) {
            deed_add(DEEDREVIVAL,s->preacher,0,pack_sect(n));
            for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&world.soul[i].faith==n+1) { world.soul[i].need[NEEDCHURCH]=100;world.soul[i].stress=bigger(world.soul[i].stress-10,0); } }
        }
        for (tries=0,i=NOBODY;tries<4;tries++) { i=pick_resident(year,0,lead);if (i!=NOBODY&&world.soul[i].faith==n+1&&world.feel[i][lead]<=-20) { break; } }
        if (tries==4) { continue; }
        if (world.soul[i].nature[NATUREFAITH]>=52&&sect_members(n)>=7&&here<SECTS-1&&rand_range(1,100)<=30) {
            /* everybody who likes them better than the preacher goes along, and the rest are mad about the chairs */
            k=new_sect(i,n,0);if (k<0) { continue; }
            here++;
            for (left=0;left<TOWNSPOTS;left++) {
                if (!town.who[left].used||left==i||left==lead||world.soul[left].faith!=n+1) { continue; }
                if (world.feel[left][i]>world.feel[left][lead]||town.who[left].spouse==i) { world.soul[left].faith=k+1;feel_add(left,lead,-25); } else { feel_add(left,i,-20); }
            }
        } else if (rand_range(1,3)==1) { world.soul[i].faith=0; }
    }
}

/* ─── songs ─────────────────────────────────────────────────────── */

void song_title(char* text,const struct song* s) {
    const char* t=song_titles[s->title];
    char name[80];
    name[0]='\0';
    if (deed_table[s->kind].what==XBEAST||deed_table[s->kind].what==XTHING) { add_what(name,deed_table[s->kind].what,s->x);if (name[0]>='a'&&name[0]<='z') { name[0]-=32; } } else { add_record(name,s->a); }
    for (;*t;t++) { if (*t=='@') { text_add(text,name); } else { text_add_char(text,*t); } }
}
void copied_deed(char* text,int kind,int a,int b,int x) { if (in_range(kind,DEEDKINDS)) { world_story(text,deed_words(kind,x),a,b,deed_table[kind].what,x); } }

/* something loud enough to remember, that had a person in it, or -1 */
int good_story(int newest,int oldest,int loud) {
    int tries,n,low=bigger(world.deeds-DEEDS,0);
    const struct deed *d;
    for (tries=0;tries<40&&world.deeds>low;tries++) {
        n=rand_range(low,world.deeds-1);d=deed_at(n);
        if (d->a&&deed_table[d->kind].loud>=loud&&d->kind!=DEEDSONG&&d->kind!=DEEDFEAST&&world.now-d->year>=newest&&world.now-d->year<=oldest) { return n; }
    }
    return -1;
}
int write_song(int i) {
    int n,k,at=0;
    const struct deed *d;
    struct song *s;
    n=good_story(0,25,50);if (n<0) { return -1; }
    for (k=0;k<SONGS;k++) { if (!world.song[k].used) { at=k;break; } if (world.song[k].known<world.song[at].known) { at=k; } }
    d=deed_at(n);s=&world.song[at];mem_set(s,0,sizeof(*s));
    s->used=1;s->kind=d->kind;s->a=d->a;s->b=d->b;s->x=d->thing;s->about=d->year;s->writer=rec_of(i);s->year=world.now;
    do { s->title=rand_range(0,SONGTITLES-1);for (k=0,n=0;n<SONGS;n++) { k+=n!=at&&world.song[n].used&&world.song[n].a==s->a&&world.song[n].title==s->title; } } while (k&&rand_range(0,9));
    s->tune=rand_range(0,SONGTUNES-1);s->known=5+world.soul[i].skill[SKILLMUSIC]*2;
    deed_add(DEEDSONG,s->writer,s->a,-1);
    return at;
}
void songs_year() {
    int n,i,k,subject;
    i=best_at(SKILLMUSIC);if (rand_range(0,1)) { i=pick_resident(world.now,0,NOBODY); }
    if (i!=NOBODY&&world.soul[i].skill[SKILLMUSIC]>=5&&!world.soul[i].jail&&rand_range(1,100)<=14) { write_song(i); }
    for (n=0;n<SONGS;n++) {
        struct song *s=&world.song[n];
        if (!s->used) { continue; }
        s->known=keep_between(s->known+rand_range(-7,8)+(world.now-s->year<10?4:-1),0,100);
        if (!s->known) { mem_set(s,0,sizeof(*s));continue; }
        subject=spot_of(s->a);
        if (subject!=NOBODY&&s->known>=30) { for (k=0;k<3;k++) { i=pick_resident(world.now,0,subject);feel_add(i,subject,deed_table[s->kind].color==RED||deed_table[s->kind].color==ORANGE?-3:4); } }
    }
}

/* ─── holidays ──────────────────────────────────────────────────── */

/* what it's called: 1000 and a thing, 2000 and an animal, or 3000 and a family */
void add_feast_name(char* text,int x) {
    int n=x%1000;
    if (x/1000==1&&n<THINGKINDS) { text_add(text,thing_nouns[n]);text_add(text," Day"); }
    else if (x/1000==2&&n<BEASTKINDS) { char t[40];copy_string(t,beast_kinds[n]);t[0]=(char)(t[0]-32);text_add(text,t);text_add(text," Night"); }
    else if (x/1000==3&&n<SURNAMES) { text_add(text,surnames[n]);text_add(text," Day"); }
    else { text_add(text,"the holiday"); }
}
int feasts_kept() { int n,count=0;for (n=0;n<FEASTS;n++) { count+=world.feast[n].used&&!world.feast[n].gone; } return count; }
void feasts_year() {
    int n,k,at=-1;
    if (feasts_kept()<5&&rand_range(1,100)<=6&&(n=good_story(4,40,90))>=0) {
        const struct deed *d=deed_at(n);
        struct feast *f;
        for (k=0;k<FEASTS;k++) { if (!world.feast[k].used) { at=k;break; } if (world.feast[k].gone&&(at<0||world.feast[k].gone<world.feast[at].gone)) { at=k; } }
        if (at<0) { return; }
        f=&world.feast[at];mem_set(f,0,sizeof(*f));
        f->used=1;f->kind=d->kind;f->a=d->a;f->b=d->b;f->x=d->thing;f->about=d->year;f->since=world.now;f->size=rand_range(25,60);f->month=rand_range(0,11);f->food=rand_range(0,GOODCOUNT-1);
        while ((good_table[f->food].is_crop==0||f->food==GOODCOTTON||f->food==GOODTOBACCO)&&f->food!=GOODPIE&&f->food!=GOODBREAD&&f->food!=GOODFISH) { f->food=rand_range(0,GOODCOUNT-1); }
        k=deed_table[f->kind].what;f->name=k==XTHING&&f->x>=0?1000+f->x/100:k==XBEAST&&f->x>=0?2000+f->x/100:3000+(f->a==RECYOU?SURNAMES:world.rec[f->a].family);
        if (f->a==RECYOU&&f->name>=3000) { f->name=0; }
        deed_add(DEEDFEAST,f->a,0,f->name);
    }
    for (n=0;n<FEASTS;n++) {
        struct feast *f=&world.feast[n];
        if (!f->used||f->gone) { continue; }
        f->size=keep_between(f->size+rand_range(-8,8)-(world.now-f->since>60?1:0),0,100);
        if (f->size<8) { f->gone=world.now;deed_add(DEEDFEASTEND,f->a,0,f->name); }
    }
}

int beliefs_fine() {
    int n,k;
    for (n=0;n<SECTS;n++) {
        const struct sect *s=&world.sect[n];
        if (!in_range(s->first,SECTFIRSTS)||!in_range(s->second,SECTSECONDS)||!in_range(s->preacher,RECORDS)||!in_range(s->founder,RECORDS)||!in_range(s->creed,CREEDS)||!in_range(s->folk,KINDS)||!in_range(s->name,CHURCHNAMES+1)) { return 0; }
        for (k=0;k<TENETS;k++) { if (!in_range(s->tenet[k],TENETKINDS)) { return 0; } }
    }
    for (n=0;n<SONGS;n++) { const struct song *s=&world.song[n];if (!in_range(s->kind,DEEDKINDS)||!in_range(s->a,RECORDS)||!in_range(s->b,RECORDS)||!in_range(s->writer,RECORDS)||!in_range(s->title,SONGTITLES)||!in_range(s->tune,SONGTUNES)) { return 0; } }
    for (n=0;n<FEASTS;n++) { const struct feast *f=&world.feast[n];if (!in_range(f->kind,DEEDKINDS)||!in_range(f->a,RECORDS)||!in_range(f->b,RECORDS)||!in_range(f->month,12)||!in_range(f->food,GOODCOUNT)) { return 0; } }
    for (n=0;n<TOWNSPOTS;n++) { if (!in_range(world.soul[n].faith,SECTS+1)) { return 0; } }
    return in_range(world.your_sect,SECTS+1);
}

/* ═══ fights ════════════════════════════════════════════════════════════ */

/*
Two people behind the tavern, one hit at a time. Everybody has a nose, two ears and a hat, and where it lands is what hurts
later. The last few fights get written down hit by hit, because somebody always remembers all of it.
*/

struct part_info { const char* name;int odds,hurts,wound; }; /* wound is a spot in wound_names, for a really good one */
#define PARTS 14
#define MOVES 12
/* Begin comma spacing override so lots of rows fit on a line */
const struct part_info part_table[PARTS]={
    { "nose",12,14,0 }, { "jaw",10,18,0 }, { "left ear",5,9,6 }, { "right ear",5,9,6 }, { "forehead",7,6,0 }, { "ribs",12,15,7 }, { "stomach",10,13,0 },
    { "shin",8,11,2 }, { "knee",6,16,2 }, { "back",6,12,3 }, { "hand",6,10,1 }, { "foot",4,7,0 }, { "hat",6,2,0 }, { "feelings",3,17,0 } };
struct move_info { const char* hit;const char* miss;int hurts,odds; };
const struct move_info move_table[MOVES]={
    { "@ punch|es #'s %.","@ punch|es the air next to #. The air had it coming.",10,70 },
    { "@ kick|s #'s %.","@ kick|s at # and lose|s a boot.",12,58 },
    { "@ headbutt|s #'s %.","@ headbutt|s the pump.",15,45 },
    { "@ bite|s #'s %.","@ bite|s a fence post.",9,50 },
    { "@ throw|s a chair at #'s %.","@ throw|s a chair through the window.",16,42 },
    { "@ hit|s #'s % with a ham.","@ swing|s the ham and a dog leaves with it.",11,60 },
    { "@ step|s on #'s %.","@ trip|s over the dog.",8,62 },
    { "@ slap|s #'s % with a hat.","@ slap|s the preacher by accident.",4,80 },
    { "@ run|s head first into #'s %.","@ run|s at # and keep|s going for a while.",17,40 },
    { "@ say|s something about #'s %. It's true.","@ say|s something clever and nobody hears it.",6,75 },
    { "@ poke|s #'s %.","@ poke|s # and hurt|s a finger.",5,72 },
    { "@ fall|s on #'s %. It might have been on purpose.","@ fall|s in the horse trough.",13,50 } };
#define BLOWWORDS 4
const char* blow_words[BLOWWORDS]={ " It barely counts."," That's going to be purple."," Everybody says ooh."," It makes a noise." };
/* End comma spacing override */

/* the part after a | is only for somebody who isn't you */
/* 6 digits: who hit, the move, where, and how well it landed. 0 to 3, or 9 for a miss */
int pack_blow(int who,int move,int part,int how) { return who*100000+move*1000+part*10+how; }
void blow_text(char* text,const struct fight* f,int blow) {
    int who=blow/100000,move=blow/1000%100,part=blow/10%100,how=blow%10,a=who?f->b:f->a,b=who?f->a:f->b;
    const char* s;
    if (move>=MOVES||part>=PARTS) { return; }
    for (s=how==9?move_table[move].miss:move_table[move].hit;*s;s++) {
        if (*s=='|') { while (s[1]>='a'&&s[1]<='z') { s++;if (a!=RECYOU) { text_add_char(text,*s); } } }
        else if (*s=='#'&&b==RECYOU) { text_add(text,s[1]=='\''?"your":"you");if (s[1]=='\'') { s+=2; } }
        else if (*s=='@') { add_record(text,a); } else if (*s=='#') { add_record(text,b); } else if (*s=='%') { text_add(text,part_table[part].name); } else { text_add_char(text,*s); }
    }
    if (how<BLOWWORDS) { text_add(text,blow_words[how]); }
}

const struct person* fighter(int i) { return i==TOWNYOU?&life.self:&town.who[i].person; }
/* how much they can take */
int fight_strength(int i) {
    int age=world.now-fighter(i)->born,brave=i==TOWNYOU?55:world.soul[i].nature[NATUREBRAVE];
    return bigger(40+gene_sum(fighter(i),GENEMUSCLE)*6+brave/5-(age>45?age-45:0)-(i==TOWNYOU?0:pain(i)/3),20);
}
struct fight* new_fight(int a,int b) {
    struct fight *f=&world.fight[world.fights++%FIGHTLOG];
    mem_set(f,0,sizeof(*f));f->used=world.now;f->a=rec_of(a);f->b=rec_of(b);
    return f;
}
/* one swing. Returns how much it hurt */
int one_blow(struct fight* f,int who,int hitter,int other,int move) {
    int part,roll=rand_range(1,100),how,hurt;
    for (part=0;part<PARTS-1&&roll>part_table[part].odds;part++) { roll-=part_table[part].odds; }
    how=rand_range(1,100)>move_table[move].odds+gene_sum(fighter(hitter),GENEMUSCLE)*2?9:rand_range(0,3);
    if (f->count<BLOWS) { f->blow[f->count++]=pack_blow(who,move,part,how); }
    if (how==9) { return 0; }
    hurt=(move_table[move].hurts+part_table[part].hurts)*(how+2)/7;
    if (how==3&&part_table[part].wound&&move_table[move].hurts>=9&&rand_range(1,100)<=22) {
        if (other==TOWNYOU) { life.self.scar=1;world.mind.hurt=bigger(world.mind.hurt,45); } else { hurt_person(other,part_table[part].wound,rand_range(40,75)); }
    }
    return hurt;
}
void fight_over(struct fight* f,int a,int b,int won) {
    int winner=won==1?a:b,loser=won==1?b:a;
    f->won=won;
    feel_add(loser,winner,-18);feel_add(winner,loser,-4);
    if (loser>=0) { world.soul[loser].stress=smaller(world.soul[loser].stress+12,100); }
    if (winner>=0) { world.soul[winner].stress=bigger(world.soul[winner].stress-10,0); }
    deed_add(DEEDFOUGHT,rec_of(winner),rec_of(loser),-1);
}
/* 1 when a wins */
int brawl(int a,int b) {
    struct fight *f=new_fight(a,b);
    int left[2],turn=rand_range(0,1),won;
    left[0]=fight_strength(a);left[1]=fight_strength(b);
    while (f->count<BLOWS&&left[0]>0&&left[1]>0) {
        left[!turn]-=one_blow(f,turn,turn?b:a,turn?a:b,rand_range(0,MOVES-1));
        if (rand_range(1,100)<=80) { turn=!turn; }
    }
    won=left[0]>=left[1]?1:2;fight_over(f,a,b,won);
    return won==1;
}
/* two people who can't stand each other, and one pump */
void fights_year() {
    int a=pick_resident(world.now,0,NOBODY),b,n;
    for (n=0;n<6&&a!=NOBODY&&town.who[a].foe==NOBODY;n++) { a=pick_resident(world.now,0,NOBODY); }
    if (a==NOBODY||rand_range(1,100)>45) { return; }
    b=town.who[a].foe;
    if (b==NOBODY||world.soul[a].jail||world.soul[b].jail||resident_age(b,world.now)<18||resident_age(b,world.now)>65||resident_age(a,world.now)>65||town.who[a].person.female!=town.who[b].person.female) { return; }
    if (world.soul[a].nature[NATURETEMPER]+world.soul[b].nature[NATURETEMPER]>=75) { brawl(a,b); }
}
int fights_fine() { int n;for (n=0;n<FIGHTLOG;n++) { const struct fight *f=&world.fight[n];if (!in_range(f->a,RECORDS)||!in_range(f->b,RECORDS)||!in_range(f->count,BLOWS+1)) { return 0; } } return world.fights>=0; }

/* ═══ the newspaper ═════════════════════════════════════════════════════ */

/*
The town paper. It's only ever about things that really happened, but the editor's a person in town, and it shows: people they
like did great and people they don't should be ashamed. If they aren't very honest there's also some news they made up.
*/

#define PAPERNAMES 6
#define PAPERROWS 11
#define PAPERNEXTDOOR (PAPERROWS*PAPERNAMES+1)
#define PAPERAMERICA 8
#define PAPERCANADA 9
#define PAPERPLACE 10
#define PAPERFAKES 12
#define PAPERADS 6
/* Begin comma spacing override so lots of rows fit on a line */
/* What it's called goes with what the town speaks. The second one is what that means. % is where you live */
const char* paper_names[PAPERROWS][PAPERNAMES][2]={
    { { "The Weekly Rooster","" }, { "The Town Yell","" }, { "The Honest Goose","" }, { "The Morning Mud","" }, { "The Plain Talker","" }, { "The Second Opinion","" } },
    { { "Der Laute Hahn","The Loud Rooster" }, { "Das Wurstblatt","The Sausage Sheet" }, { "Die Ehrliche Gans","The Honest Goose" }, { "Der Wochenbote","The Weekly Messenger" }, { "Die Neue Kartoffel","The New Potato" }, { "Der Grosse Zeigefinger","The Big Pointing Finger" } },
    { { "The Shamrock & Shovel","" }, { "The Freeman's Goat","" }, { "The Wet Harp","" }, { "The Nation of Brannigans","" }, { "The Wake Weekly","" }, { "The Tall Tale","And some short ones" } },
    { { "Le Canard Enrhume","The Duck with a Cold" }, { "La Grenouille Libre","The Free Frog" }, { "Le Petit Cri","The Small Shout" }, { "L'Oignon","The Onion Soup News" }, { "Le Coq du Village","The Village Rooster" }, { "La Moustache","The Mustache" } },
    { { "The Weekly Rooster","" }, { "The Town Yell","" }, { "The Honest Goose","" }, { "The Morning Mud","" }, { "The Plain Talker","" }, { "The Second Opinion","" } },
    { { "The Morning Star","" }, { "The Freeman's Lantern","" }, { "The True Bell","" }, { "The Sunday Hat","" }, { "The Open Door","" }, { "The Front Porch","" } },
    { { "Fjordposten","The Fjord Mail" }, { "Den Glade Elg","The Happy Moose" }, { "Fiskebladet","The Fish Paper" }, { "Nordlyset","The Northern Light" }, { "Kaffeposten","The Coffee Mail" }, { "Den Stille Uke","The Quiet Week" } },
    { { "Glos Kapusty","The Voice of Cabbage" }, { "Gazeta Pod Kogutem","Paper Under the Rooster" }, { "Dziennik Pierogi","The Dumpling Daily" }, { "Hlas Knedliku","The Voice of Dumplings" }, { "Nowy Buty","New Boots" }, { "Polski Bocian","The Polish Stork" } },
    { { "The Daily Automobile","" }, { "The Town Herald-Rooster","" }, { "The Modern Goose","" }, { "The Evening Telephone","" }, { "The Boosters' Bugle","" }, { "The Jazz & Livestock Report","" } },
    { { "The Dominion Goose","" }, { "The Royal Mud","" }, { "The Loyal Rooster","" }, { "The King's Second Paper","" }, { "The Northern Polite","" }, { "The Snow & Mail","" } },
    { { "The % Rooster","" }, { "The % Yell","" }, { "The % Goose","" }, { "The % Mud","" }, { "The % Plain Talker","" }, { "The % Opinion","" } }
};
/* the words on the front page, one row for each kind of town */
#define NEWSSHAME 0
#define NEWSGOOD 1
#define NEWSBAD 2
#define NEWSHUGE 3
#define NEWSHAPPENED 4
#define NEWSQUIET 5
#define NEWSNOTHING 6
#define NEWSCOUNTY 7
#define NEWSBUY 8
#define NEWSWORDS 9
const char* news_words[KINDS][NEWSWORDS]={
    { "SHAME! ","WELL DONE! ","DISGRACE","EVERYBODY'S TALKING","IT HAPPENED","QUIET WEEK","NOTHING HAPPENED","FROM THE COUNTY","BUY SOMETHING" },
    { "PFUI! ","BRAVO! ","EIN SKANDAL","ALLE REDEN DAVON","ES IST PASSIERT","RUHIGE WOCHE","NICHTS IST PASSIERT","AUS DER GEGEND","KAUFEN SIE ETWAS" },
    { "SHAME ON YOU! ","FAIR PLAY! ","A HOLY SHOW","YOU'LL NEVER GUESS","SO I'M TOLD","NOT A THING ON","NOT A THING AT ALL","FROM OVER THE HILL","BUY A ROUND" },
    { "HONTE! ","BRAVO! ","QUEL SCANDALE","TOUT LE MONDE EN PARLE","C'EST ARRIVE","SEMAINE CALME","RIEN DU TOUT","DE LA CAMPAGNE","ACHETEZ" },
    { "SHAME! ","WELL DONE! ","DISGRACE","EVERYBODY'S TALKING","IT HAPPENED","QUIET WEEK","NOTHING HAPPENED","FROM THE COUNTY","BUY SOMETHING" },
    { "SHAME! ","WELL DONE! ","WHAT WOULD MAMA SAY","EVERYBODY'S TALKING","IT'S TRUE","A QUIET ONE","NOTHING, THANK GOODNESS","FROM DOWN THE ROAD","BUY SOMETHING" },
    { "FY! ","BRA! ","EN SKANDALE","ALLE SNAKKER OM DET","DET SKJEDDE","STILLE UKE","INGENTING","FRA BYGDA","KJOP NOE" },
    { "WSTYD! ","BRAWO! ","CO ZA SKANDAL","WSZYSCY O TYM MOWIA","STALO SIE","SPOKOJNY TYDZIEN","NIC SIE NIE STALO","Z OKOLICY","KUP COS" }
};
/* two stripes under the name, in the colors of wherever they miss */
const unsigned int news_stripes[KINDS][2]={
    { COLRGB(40,36,30),COLRGB(40,36,30) }, { COLRGB(40,36,30),COLRGB(200,150,40) }, { COLRGB(30,130,70),COLRGB(220,120,40) }, { COLRGB(40,70,160),COLRGB(200,50,50) },
    { COLRGB(40,36,30),COLRGB(40,36,30) }, { COLRGB(120,60,130),COLRGB(200,150,40) }, { COLRGB(40,80,160),COLRGB(230,190,60) }, { COLRGB(200,50,50),COLRGB(200,50,50) }
};
const char* paper_fakes[PAPERFAKES]={ "LOCAL POTATO LOOKS LIKE PRESIDENT","MOON CLOSER THAN LAST WEEK, SAYS MAN ON ROOF","HAT FOUND. IT IS NOT MINE","COW GIVES ADVICE","RIVER RAN UPHILL TUESDAY WHILE YOU WERE AT CHURCH","SECOND SUN SEEN BEHIND FIRST ONE","GHOST WANTS ITS LADDER BACK","SCIENTISTS SAY BEANS","MAN WHO SLEPT NINE YEARS ASKS WHO WON","TREE WALKS HOME","LETTER FROM THE KING OF FROGS, PAGE TWO","YOUR NEIGHBOR KNOWS WHAT YOU DID" };
const char* paper_ads[PAPERADS]={ "is open, and it's warm in here.","will buy your spare teeth.","says you owe for the nails.","has a new sign. Come see the sign.","got a barrel in. Nobody knows of what.","does it cheaper than last year, and slower." };
/* End comma spacing override */

int paper_editor() { int n=find_plot(PLOTPAPER);return n<0||world.plot[n].closed?NOBODY:spot_of(world.plot[n].owner); }
/* -1 when the editor can't stand them, 1 when they're friends */
int paper_slant(int editor,int rec) {
    int n=spot_of(rec);
    if (editor==NOBODY) { return 0; }
    if (rec==RECYOU) { return town.who[editor].bond>=3||town.standing>=70?1:town.standing<25||town.who[editor].bond==0?-1:0; }
    return n==NOBODY||n==editor?0:world.feel[editor][n]<=-20?-1:world.feel[editor][n]>=30?1:0;
}
/* the language it's in. Everybody's is English after 1917 */
int paper_row(int year) {
    int k=town_culture(year);
    if (rand_range(1,100)<=american(year)||year>=1917) { return home_foreign()?PAPERCANADA:PAPERAMERICA; }
    if (k!=KINDENGLISH) { return k; }
    return home_foreign()&&rand_range(0,1)?PAPERCANADA:rand_range(0,2)?KINDENGLISH:PAPERPLACE;
}
/* the title's number is the row and the spot in it, plus 1 */
void add_paper(char* text,int title) {
    const char* t;
    if (title<=0||title>PAPERROWS*PAPERNAMES) { text_add(text,"The Paper from Next Door");return; }
    for (t=paper_names[(title-1)/PAPERNAMES][(title-1)%PAPERNAMES][0];*t;t++) { if (*t=='%') { text_add(text,my_home()->name); } else { text_add_char(text,*t); } }
}
const char* paper_means(int title) { return title<=0||title>PAPERROWS*PAPERNAMES?"":paper_names[(title-1)/PAPERNAMES][(title-1)%PAPERNAMES][1]; }
int paper_kind(int title) { int row=(title-1)/PAPERNAMES;return title<=0||row>=KINDS?KINDENGLISH:row; }
/* somebody new runs it, or nobody can read it anymore, and it gets another name */
void paper_named(int year,int editor) {
    int row=paper_row(year),old=world.paper_title,last=keep_between(year-1-PEOPLESTART,0,PAPERYEARS-1),same=old&&((old-1)/PAPERNAMES==row||(row==KINDENGLISH&&(old-1)/PAPERNAMES==PAPERPLACE)||(row==PAPERPLACE&&(old-1)/PAPERNAMES==KINDENGLISH));
    if (old&&rand_range(1,100)>(same?world.issue[last].editor!=rec_of(editor)?20:1:14)) { return; }
    do { world.paper_title=row*PAPERNAMES+rand_range(0,PAPERNAMES-1)+1; } while (world.paper_title==old);
    if (old) { deed_add(DEEDPAPER,rec_of(editor),0,world.paper_title); }
}
/* the loudest thing that year that isn't printed yet, or -1 */
int paper_next(int year,const int* used,int count) {
    int n,k,best=-1;
    for (n=bigger(world.deeds-DEEDS,0);n<world.deeds;n++) {
        const struct deed *d=deed_at(n);
        if (d->year!=year) { continue; }
        for (k=0;k<count&&used[k]!=n;k++) { }
        if (k==count&&(best<0||deed_table[d->kind].loud>deed_table[deed_at(best)->kind].loud)) { best=n; }
    }
    return best;
}
/* puts last year's away on the shelf, with its own copy of everything */
void paper_press(int year) {
    int at=year-PEOPLESTART,used[PAPERLEADS+1],n,k,editor=paper_editor();
    struct front *s;
    if (at<0||at>=PAPERYEARS) { return; }
    s=&world.issue[at];mem_set(s,0,sizeof(*s));
    /* when nobody here prints one the next town still writes about you, and they don't care who's nice */
    s->title=PAPERNEXTDOOR;if (editor!=NOBODY) { s->title=world.paper_title;s->editor=rec_of(editor); }
    for (n=0;n<PAPERLEADS;n++) {
        const struct deed *d;
        k=paper_next(year,used,n);if (k<0) { break; }
        used[n]=k;d=deed_at(k);s->kind[n]=d->kind+1;s->a[n]=d->a;s->b[n]=d->b;s->x[n]=d->thing;s->slant[n]=paper_slant(editor,d->a);
    }
}
/* what the paper says rubs off */
void paper_year(int year) {
    int editor=paper_editor(),n,i,k;
    if (editor==NOBODY) { return; }
    paper_named(year,editor);
    for (n=0;n<3;n++) {
        i=pick_resident(year,0,editor);if (i==NOBODY) { return; }
        k=world.feel[editor][i];if (abs_val(k)<30) { continue; }
        for (k=0;k<4;k++) { int j=pick_resident(year,0,i);if (j!=NOBODY&&j!=editor) { feel_add(j,i,world.feel[editor][i]>0?3:-4); } }
        if (world.feel[editor][i]<0) { feel_add(i,editor,-5); }
    }
}

/* ═══ ghosts ════════════════════════════════════════════════════════════ */

/*
Somebody who dies with something unfinished sometimes stays in the house. They aren't mean about it, but nobody there sleeps.
They go when somebody finishes it for them, when they get bored, or when the house burns down.
*/

#define GHOSTWISH 0
#define GHOSTFEUD 1
#define GHOSTLOVE 2
#define GHOSTTHING 3
#define GHOSTBILL 4
#define GHOSTWHYS 5
/* Begin comma spacing override so lots of rows fit on a line */
const char* ghost_whys[GHOSTWHYS]={ "never got to do what they wanted","isn't done being mad at #","never told #","wants to know who has their things","still owes the store for a ham" };
const char* ghost_signs[6]={ "The chairs are all facing the wall in the morning.","Something hums in the chimney, a little flat.","The dog won't go upstairs, and there's no upstairs.","The bread rises when nobody made any.","Every door is open at three, politely.","There's a cold spot by the stove, and it moves when you talk about it." };
/* End comma spacing override */

int ghost_here(int rec) { int n;for (n=0;n<GHOSTS;n++) { if (world.ghost[n].used&&world.ghost[n].rec==rec) { return n; } } return -1; }
int ghosts_now() { int n,count=0;for (n=0;n<GHOSTS;n++) { count+=world.ghost[n].used; } return count; }
/* called while they're still in their spot */
void ghost_maybe(int i) {
    const struct soul *s=&world.soul[i];
    const struct resident *r=&town.who[i];
    struct ghost *g;
    int n,why=-1,about=0;
    if (resident_age(i,world.now)<18||rand_range(1,100)>24) { return; }
    if (r->foe!=NOBODY&&rand_range(0,1)) { why=GHOSTFEUD;about=rec_of(r->foe); }
    else if (s->love&&spot_of(s->love)!=NOBODY) { why=GHOSTLOVE;about=s->love; }
    else if (!s->wish_year&&s->nature[NATUREWONDER]>=45) { why=GHOSTWISH; }
    else if (s->nature[NATUREGREED]>=60) { why=GHOSTTHING; }
    else if (r->money<4) { why=GHOSTBILL; }
    if (why<0) { return; }
    for (n=0;n<GHOSTS&&world.ghost[n].used;n++) { }
    if (n==GHOSTS) { return; }
    g=&world.ghost[n];g->used=1;g->rec=s->rec;g->why=why;g->about=about;g->since=world.now;
    deed_add(DEEDGHOST,s->rec,0,-1);
}
void ghost_goes(int n,int happy) { deed_add(happy?DEEDREST:DEEDFADED,world.ghost[n].rec,0,-1);mem_set(&world.ghost[n],0,sizeof(struct ghost)); }
/* the ones who live with it, or live closest */
int ghost_house(int n) {
    int i,rec=world.ghost[n].rec;
    for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&(world.rec[world.soul[i].rec].father==rec||world.rec[world.soul[i].rec].mother==rec||world.rec[rec].spouse==world.soul[i].rec)) { return i; } }
    for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&world.rec[world.soul[i].rec].family==world.rec[rec].family) { return i; } }
    return NOBODY;
}
void ghosts_year() {
    int n,i,k;
    for (n=0;n<GHOSTS;n++) {
        struct ghost *g=&world.ghost[n];
        if (!g->used) { continue; }
        if (((g->why==GHOSTFEUD||g->why==GHOSTLOVE)&&spot_of(g->about)==NOBODY)||rand_range(1,100)<=(world.now-g->since>25?16:5)) { ghost_goes(n,g->why==GHOSTLOVE||g->why==GHOSTFEUD);continue; }
        i=ghost_house(n);
        if (i!=NOBODY) { world.soul[i].stress=smaller(world.soul[i].stress+6,100);world.soul[i].need[NEEDQUIET]=bigger(world.soul[i].need[NEEDQUIET]-15,0);world.soul[i].need[NEEDCHURCH]=smaller(world.soul[i].need[NEEDCHURCH]+5,100); }
        if (g->why==GHOSTFEUD) { k=spot_of(g->about);if (k!=NOBODY) { world.soul[k].stress=smaller(world.soul[k].stress+10,100); } }
    }
}

int ghosts_fine() {
    int n;
    for (n=0;n<GHOSTS;n++) { if (!in_range(world.ghost[n].used,2)||!in_range(world.ghost[n].rec,RECORDS)||!in_range(world.ghost[n].about,RECORDS)||!in_range(world.ghost[n].why,GHOSTWHYS)||(world.ghost[n].used&&!world.rec[world.ghost[n].rec].used)) { return 0; } }
    return 1;
}

/* ═══ greedy plans ══════════════════════════════════════════════════════ */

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

/* ═══ what people know ══════════════════════════════════════════════════ */

/*
What people know. Somebody curious works something out, or it comes in on a wagon, and then it goes from friend to friend. Proud
people don't listen and religious ones ask the preacher first. Some of it is wrong. When the last person who knows a thing dies
it's gone, unless they wrote it down. The rest of the town asks idea_share() how many people do it that way.
*/

#define IDEAHANDS 0
#define IDEABOIL 1
#define IDEACANS 2
#define IDEATURNS 3
#define IDEAROD 4
#define IDEASCRATCH 5
#define IDEAWIRE 6
#define IDEATRUSS 7
#define IDEASTOVE 8
#define IDEASMOKE 9
#define IDEABOOKS 10
#define IDEASTRETCH 11
#define IDEAGLASSES 12
#define IDEABUCKETS 13
#define IDEAONION 14
#define IDEABLEED 15
#define IDEANIGHT 16
#define IDEAMOON 17
#define IDEAFISH 18
#define IDEATONIC 19
#define IDEAUNSURE 2     /* it's true in some games and not in others */
struct idea_info { const char* name;const char* about;const char* truth;int first,works,skill; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct idea_info idea_table[IDEAS]={
    { "Washing your hands","Before the doctor touches anything, and not only after.","Cuts don't go bad as much.",1795,1,SKILLDOCTOR },
    { "Boiling the water","It kills whatever's swimming in it.","Half as many people get sick from the water.",1780,1,SKILLCOOK },
    { "Canning","Cook it, put it in a jar and don't open it until February.","Food lasts the winter.",1812,1,SKILLCOOK },
    { "Turning the fields","Wheat, then turnips, then nothing, then wheat.","More grain from the same dirt, and yours gets some nitrogen back.",1750,1,SKILLFARM },
    { "Lightning rods","A long iron stick on the roof with its feet in the ground.","Fewer fires.",1755,1,SKILLSMITH },
    { "The cow scratch","Get a little sick from a cow and you won't get a lot sick from a person.","Smallpox goes around people who had it.",1798,1,SKILLDOCTOR },
    { "Wire with teeth","It's a fence, and it's angry.","Animals with names stay out of barns.",1868,1,SKILLSMITH },
    { "Triangles","A bridge made of triangles doesn't fold.","Bridges fall in half as often.",1820,1,SKILLWOOD },
    { "The iron stove","Put the fire in a box and the heat stays in the room.","Half as much firewood.",1770,1,SKILLSMITH },
    { "The smokehouse","Hang a pig in smoke for a month.","Meat keeps, even without salt.",1750,1,SKILLCOOK },
    { "Writing it down twice","Once for what came in and once for what went out.","Shops go broke less.",1765,1,SKILLTALK },
    { "Bending your knees","When you lift something. Not your back. Your knees.","Fewer people get hurt.",1800,1,SKILLWOOD },
    { "Glass on your nose","The letters come closer if you look through a window.","Old people don't forget how to do things.",1760,1,SKILLSEW },
    { "Standing in a line","With buckets, from the river to the fire.","Fires don't spread as far.",1760,1,SKILLTALK },
    { "An onion in your sock","It pulls the fever out through your foot.","Your sock smells. That's all it does.",1750,0,SKILLDOCTOR },
    { "Letting some blood out","There's too much of it, and that's why you're sick.","It makes sick people sicker.",1750,0,SKILLDOCTOR },
    { "Night air is poison","Shut every window and stuff the keyhole.","Everybody breathes on each other all night and gets sick.",1750,0,SKILLTALK },
    { "Planting by the moon","Roots when it's thin and corn when it's fat.","",1750,IDEAUNSURE,SKILLFARM },
    { "A fish under the corn","One fish for every hill of corn. The corn eats it.","",1750,IDEAUNSURE,SKILLFARM },
    { "A spoon of tonic","For your blood, your hair and your marriage.","",1815,IDEAUNSURE,SKILLTALK }
};
#define BOOKTITLES 10
const char* story_titles[BOOKTITLES]={ "The Year It Happened","I Was There","What Really Happened","A True Account","Nobody Asked Me","My Side of It","It Was Worse Than They Say","Remembering","A Warning","Everybody Lied" };
const char* idea_titles[BOOKTITLES]={ "How It's Done","Common Sense","The Plain Truth","A Word to Friends","Twelve Lessons","The Big Secret","A Mother's Book","Against the Doubters","A Short Word","An Extremely Long Word" };
/* End comma spacing override */

int knows(int i,int kind) { return i==TOWNYOU?(world.your_ideas>>kind)&1:(world.soul[i].ideas>>kind)&1; }
/* percent of the grown-ups in town who do it */
int idea_share(int kind) {
    int n,all=0,sum=0;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&resident_age(n,world.now)>=16) { all++;sum+=knows(n,kind); } }
    return sum*100/bigger(all,1);
}
/* the same, but only when there's anything to it */
int idea_help(int kind) { return world.idea[kind].works?idea_share(kind):0; }
int in_a_book(int kind) { int n;for (n=0;n<BOOKS;n++) { if (world.book[n].used&&world.book[n].idea==kind+1) { return 1; } } return 0; }
void add_idea(char* text,int kind) { if (in_range(kind,IDEAS)) { text_add(text,idea_table[kind].name); } }
void add_book(char* text,int n) {
    const struct book *b=&world.book[n];
    if (b->idea) { text_add(text,idea_titles[b->title]);text_add(text,": ");add_idea(text,b->idea-1); } else { text_add(text,story_titles[b->title]); }
}

void ideas_start(int year) {
    int n;
    for (n=0;n<IDEAS;n++) { world.idea[n].works=idea_table[n].works==IDEAUNSURE?rand_range(0,1):idea_table[n].works; }
    world.idea[IDEASMOKE].year=world.idea[IDEABLEED].year=world.idea[IDEANIGHT].year=year;
}
/* what somebody brings with them when they get here. The older the year, the less there is to know */
void ideas_pack(int i,int year) {
    int n;
    for (n=0;n<IDEAS;n++) {
        if (year<idea_table[n].first||(!world.idea[n].year&&rand_range(1,100)>3)) { continue; }
        if (rand_range(1,100)<=smaller(8+(year-idea_table[n].first)/3,45)) { world.soul[i].ideas|=1<<n;if (!world.idea[n].year) { world.idea[n].year=year;world.idea[n].first=world.soul[i].rec; } }
    }
}
/* 1 when they let somebody tell them something */
int listens(int i,int from,int kind) {
    const struct soul *s=&world.soul[i];
    int odds=20+s->nature[NATUREWONDER]/3-s->nature[NATUREPROUD]/4-(kind!=IDEANIGHT&&kind!=IDEAONION&&kind!=IDEABLEED?s->nature[NATUREFAITH]/8:-6);
    if (from>=0) { odds+=world.feel[i][from]/4+world.soul[from].skill[SKILLTALK]+(town.who[i].spouse==from?15:0); }
    return rand_range(1,100)<=keep_between(odds,2,80);
}
void idea_starts(int i,int kind,int from) {
    struct idea *d=&world.idea[kind];
    int again=d->lost>0;
    if (!d->year) { d->first=rec_of(i); }
    d->year=world.now;d->from=from;
    if (i==TOWNYOU) { world.your_ideas|=1<<kind; } else { world.soul[i].ideas|=1<<kind; }
    deed_add(from?DEEDIDEACAME:again?DEEDIDEAAGAIN:DEEDIDEA,rec_of(i),0,kind);
}
void write_book(int i,int kind) {
    int n,at=0;
    struct book *b;
    const struct deed *d=NULL;
    for (n=0;n<BOOKS;n++) { if (!world.book[n].used) { at=n;break; } if (world.book[n].copies<world.book[at].copies) { at=n; } }
    b=&world.book[at];
    if (kind<0) {
        for (n=0;n<20&&(d==NULL||deed_table[d->kind].loud<60||d->kind==DEEDBOOK);n++) { d=deed_at(rand_range(bigger(world.deeds-900,0),world.deeds-1)); }
        if (d==NULL||deed_table[d->kind].loud<60||d->kind==DEEDTALE||d->kind==DEEDBOOK) { return; }
    }
    mem_set(b,0,sizeof(*b));b->used=1;b->writer=rec_of(i);b->year=world.now;b->idea=kind+1;b->title=rand_range(0,BOOKTITLES-1);b->copies=rand_range(3,12);
    if (d!=NULL) { b->deed_kind=d->kind;b->a=d->a;b->b=d->b;b->x=d->thing; }
    deed_add(DEEDBOOK,rec_of(i),0,at);if (i>=0) { soul_memory(i,MEMMADE,0,45);world.soul[i].need[NEEDWORK]=100; }
}

void ideas_year(int year) {
    int n,i,k,kind,from;
    /* somebody figures something out. It takes a curious one, and it helps to be good at it */
    for (n=0;n<3;n++) {
        kind=rand_range(0,IDEAS-1);i=pick_resident(year,0,NOBODY);
        if (i==NOBODY||year<idea_table[kind].first||world.idea[kind].year||world.soul[i].jail) { continue; }
        if (rand_range(1,1000)<=world.soul[i].nature[NATUREWONDER]/3+world.soul[i].skill[idea_table[kind].skill]*3+(year-idea_table[kind].first)/3) { idea_starts(i,kind,0); }
    }
    /* and some of it comes with a wagon */
    if (rand_range(1,100)<=9) {
        kind=rand_range(0,IDEAS-1);i=pick_resident(year,0,NOBODY);from=pick_near(-1);
        if (i!=NOBODY&&from>0&&year>=idea_table[kind].first+10&&!knows(i,kind)&&idea_share(kind)<5) { idea_starts(i,kind,from+1); }
    }
    for (i=0;i<TOWNSPOTS;i++) {
        struct soul *s=&world.soul[i];
        if (!town.who[i].used||resident_age(i,year)<10) { continue; }
        kind=rand_range(0,IDEAS-1);
        /* parents, friends and whoever's standing around the store */
        for (k=0;k<3;k++) {
            from=k==0?town.who[i].father:k==1?town.who[i].pal:pick_resident(year,0,i);
            if (from!=NOBODY&&!knows(i,kind)&&knows(from,kind)&&listens(i,from,kind)) { s->ideas|=1<<kind;break; }
        }
        if (!knows(i,kind)&&in_a_book(kind)&&plot_open(6)&&rand_range(1,100)<=12) { s->ideas|=1<<kind; }
        /* what doesn't work wears off, slowly, and mostly on people who look at things */
        if (knows(i,kind)&&!world.idea[kind].works&&rand_range(1,100)<=2+s->nature[NATUREWONDER]/20+(world.idea[kind].tested?10:0)+(year>1870?5:0)) { s->ideas&=~(1<<kind); }
        if (s->skill[SKILLTALK]>=8&&resident_age(i,year)>=25&&rand_range(1,1000)<=13) {
            for (k=0,n=0;n<IDEAS;n++) { if (knows(i,n)&&!in_a_book(n)&&rand_range(0,2)==0) { k=n+1; } }
            write_book(i,rand_range(0,2)?k-1:-1);
        }
    }
    for (n=0;n<BOOKS;n++) { if (world.book[n].used) { world.book[n].copies=smaller(world.book[n].copies+rand_range(-3,3)/3,99);if (world.book[n].copies<=0) { mem_set(&world.book[n],0,sizeof(struct book)); } } }
    /* gone when the last one who knew it is */
    for (n=0;n<IDEAS;n++) {
        if (!world.idea[n].year||idea_share(n)>0||in_a_book(n)) { continue; }
        if (world.idea[n].year<year) { world.idea[n].lost++;if (idea_table[n].works==1) { deed_add(DEEDIDEALOST,0,0,n); } }
        world.idea[n].year=0;
    }
}
int ideas_fine() {
    int n;
    for (n=0;n<IDEAS;n++) { if (!in_range(world.idea[n].first,RECORDS)||!in_range(world.idea[n].from,NEARS+1)||!in_range(world.idea[n].works,2)) { return 0; } }
    for (n=0;n<BOOKS;n++) { const struct book *b=&world.book[n];if (!in_range(b->writer,RECORDS)||!in_range(b->idea,IDEAS+1)||!in_range(b->title,BOOKTITLES)||!in_range(b->a,RECORDS)||!in_range(b->b,RECORDS)||!in_range(b->deed_kind,DEEDKINDS)) { return 0; } }
    return 1;
}

/* ═══ what the town makes ═══════════════════════════════════════════════ */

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

/* ═══ who owes who ══════════════════════════════════════════════════════ */

/*
Who owes who. People borrow for a house, a shop, supper or a bad night at cards, from whoever has money and doesn't mind them.
They pay it off a bit at a time. When somebody can't, whoever they owe might not be able to pay either, and so on down the
street. It's all kept as records, since the money's still owed after somebody moves.
*/

/* Begin comma spacing override so lots of rows fit on a line */
#define OWEWHYS 6
const char* owe_whys[OWEWHYS]={ "a house","a shop","food for the winter","cards","a wagon","the doctor" };
#define OWEHOUSE 0
#define OWESHOP 1
#define OWECARDS 3
#define OWEWAGON 4
#define OWEDOCTOR 5
/* End comma spacing override */

int owed_by(int rec) { int n,sum=0;for (n=0;n<DEBTS;n++) { sum+=world.debt[n].used&&world.debt[n].who==rec?world.debt[n].amount:0; } return sum; }
int owed_to(int rec) { int n,sum=0;for (n=0;n<DEBTS;n++) { sum+=world.debt[n].used&&world.debt[n].to==rec?world.debt[n].amount:0; } return sum; }
int new_debt(int who,int to,int dollars,int why) {
    int n;
    struct debt *d;
    for (n=0;n<DEBTS&&world.debt[n].used;n++) { }
    if (n==DEBTS||who==to||!who||!to) { return -1; }
    d=&world.debt[n];mem_set(d,0,sizeof(*d));
    d->used=1;d->who=who;d->to=to;d->amount=dollars;d->year=world.now;d->due=world.now+bigger(3,dollars/2);d->why=why;
    return n;
}
/* finds somebody who'll lend it. 1 when they did */
int borrow(int who,int dollars,int why) {
    int n,k,to=NOBODY;
    if (owed_by(rec_of(who))>=26) { return 0; }
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&n!=who&&town.who[n].job==WORKBANKER&&town.who[n].money>=dollars+8&&town_opinion(who)>-14&&why!=OWECARDS) { to=n; } }
    for (k=0;k<8&&to==NOBODY;k++) { n=pick_resident(world.now,0,who);if (n!=NOBODY&&n!=town.who[who].spouse&&town.who[n].money>=dollars+6&&world.feel[n][who]+world.soul[n].nature[NATUREGREED]/4>=20) { to=n; } }
    if (to==NOBODY||new_debt(rec_of(who),rec_of(to),dollars+dollars*(town.who[to].job==WORKBANKER?25:10)/100,why)<0) { return 0; }
    town.who[to].money-=dollars;town.who[who].money+=dollars;
    return 1;
}
/* they can't pay it. depth is how far down the street this has gone already */
void debt_fails(int n,int depth) {
    struct debt *d=&world.debt[n];
    int who=spot_of(d->who),to=spot_of(d->to),k,house,left=d->amount;
    if (!d->used) { return; }
    world.failed++;
    house=house_owned(d->who);
    if (house>=0&&d->amount>=10&&to!=NOBODY&&who!=NOBODY) {
        world.plot[house].owner=house_owned(d->to)>=0?0:d->to;town.who[to].money+=6;left=0;
        deed_add(DEEDTOOKHOUSE,d->to,d->who,-1);soul_memory(who,MEMROBBED,d->to,-60);world.soul[who].stress=smaller(world.soul[who].stress+30,100);
    } else if (rand_range(1,100)<=35||d->to==RECYOU) { deed_add(DEEDCANTPAY,d->who,d->to,d->amount); }
    if (who!=NOBODY&&to!=NOBODY) { feel_add(to,who,-45);feel_add(who,to,-20);if (world.feel[to][who]<=-60&&rand_range(1,3)==1&&!close_kin(to,who)) { start_feud(to,who,world.now); } }
    mem_set(d,0,sizeof(*d));
    /* and now the one who was counting on it can't pay theirs */
    if (to==NOBODY||left<=0||depth>=6) { return; }
    world.soul[to].stress=smaller(world.soul[to].stress+left,100);town.who[to].money=bigger(town.who[to].money-left/2,0);
    for (k=0;k<DEBTS;k++) { if (world.debt[k].used&&world.debt[k].who==rec_of(to)&&town.who[to].money<world.debt[k].amount/3&&rand_range(1,100)<=55) { debt_fails(k,depth+1);return; } }
}
/* somebody died or left. Whatever they were owed goes to the family, and whatever they owed mostly doesn't get paid */
void debts_of_gone(int i,int died) {
    int n,rec=rec_of(i),heir=town.who[i].spouse,pay;
    for (n=0;n<TOWNSPOTS&&heir==NOBODY;n++) { if (town.who[n].used&&n!=i&&(town.who[n].father==i||town.who[n].mother==i)) { heir=n; } }
    for (n=0;n<DEBTS;n++) {
        struct debt *d=&world.debt[n];
        if (!d->used) { continue; }
        if (d->to==rec) { if (heir!=NOBODY&&died&&rec_of(heir)!=d->who) { d->to=rec_of(heir); } else { mem_set(d,0,sizeof(*d)); } }
        else if (d->who==rec) {
            pay=smaller(d->amount,town.who[i].money);town.who[i].money-=pay;
            if (d->to==RECYOU) { world.purse+=pay; } else if (spot_of(d->to)!=NOBODY) { town.who[spot_of(d->to)].money+=pay; }
            mem_set(d,0,sizeof(*d));
        }
    }
}
void debts_year(int year) {
    int n,i,to,pay;
    world.failed=0;
    for (i=0;i<TOWNSPOTS;i++) {
        struct resident *r=&town.who[i];
        if (!r->used||resident_age(i,year)<21||world.soul[i].jail) { continue; }
        if (r->job==WORKGAMBLER&&r->money<4&&rand_range(1,3)==1) { borrow(i,rand_range(3,9),OWECARDS); }
        else if (r->money<16&&!r->person.female&&resident_age(i,year)<50&&!owed_by(world.soul[i].rec)&&rand_range(1,100)<=9) { borrow(i,rand_range(9,14),OWEHOUSE); }
        else if (work_table[r->job].one&&r->money<14&&rand_range(1,100)<=24) { borrow(i,rand_range(7,14),OWESHOP); }
        else if (pain(i)>=60&&r->money<6&&rand_range(0,1)) { borrow(i,3,OWEDOCTOR); }
        else if (r->job==WORKFARMER&&r->money<18&&rand_range(1,100)<=9) { borrow(i,rand_range(5,9),OWEWAGON); }
    }
    for (n=0;n<DEBTS;n++) {
        struct debt *d=&world.debt[n];
        if (!d->used||d->year==year||d->who==RECYOU) { continue; }
        i=spot_of(d->who);to=spot_of(d->to);
        if (i==NOBODY||(to==NOBODY&&d->to!=RECYOU)) { mem_set(d,0,sizeof(*d));continue; }
        if (rand_range(1,100)<=30) { d->amount++; }
        pay=smaller(d->amount,bigger(year>=d->due?d->amount/2+1:d->amount/7+1,1));
        if (world.soul[i].jail||town.who[i].money<pay+1) { d->missed++;if (to!=NOBODY) { feel_add(to,i,-10); } world.soul[i].stress=smaller(world.soul[i].stress+5,100);if (d->missed>=2+(to!=NOBODY&&to==town.who[i].pal)||(year>d->due+2&&d->missed>1)) { debt_fails(n,0); } continue; }
        town.who[i].money-=pay;d->amount-=pay;
        if (d->to==RECYOU) { world.purse+=pay; } else { town.who[to].money+=pay; }
        if (d->amount<=0) { if (to!=NOBODY) { feel_add(to,i,10); } mem_set(d,0,sizeof(*d)); }
    }
    /* enough of those in one year and everybody wants theirs back at once */
    if (world.failed>=3&&year-world.panic>=8) {
        world.panic=year;deed_add(DEEDPANIC,0,0,world.failed);
        for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used) { town.who[i].money=town.who[i].money*4/5;world.soul[i].stress=smaller(world.soul[i].stress+10,100); } }
        for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&plot_table[plot_kind(n)].shop) { world.plot[n].cash-=8; } }
    }
}
int debts_fine() { int n;for (n=0;n<DEBTS;n++) { const struct debt *d=&world.debt[n];if (!in_range(d->used,2)||!in_range(d->who,RECORDS)||!in_range(d->to,RECORDS)||!in_range(d->why,OWEWHYS)||d->amount<0||(d->used&&(!d->who||!d->to))) { return 0; } } return 1; }

/* ═══ new words ═════════════════════════════════════════════════════════ */

/* When somebody does a thing nobody ever did before, the town names the thing after them. Some of it catches on */

struct saying { int kind;const char* means; };
/* Begin comma spacing override so lots of rows fit on a line */
#define TOWNSAYINGS 40
const struct saying saying_table[TOWNSAYINGS]={
    { DEEDNOTHING,"to work very hard on nothing" }, { DEEDLOST,"to drop something you can't get back" }, { DEEDTHEFT,"to take a chicken and also the ladder" }, { DEEDCHEAT,"to have one more than there is" },
    { DEEDSOAP,"to smile while somebody takes a bite" }, { DEEDWRONGED,"to get the blame for somebody else's goat" }, { DEEDTOLD,"to say it all at once, at night" }, { DEEDRAID,"to eat everything but the door" },
    { DEEDBITE,"to pet something you shouldn't" }, { DEEDSPLIT,"to leave a room over a chair" }, { DEEDROOF,"to go up somewhere and not come down" }, { DEEDCHAIRS,"to throw a chair, usually out" },
    { DEEDBARREL,"to buy all of it" }, { DEEDFISH,"to talk to somebody who isn't listening" }, { DEEDSAVED,"to grab somebody by the pants" }, { DEEDLOVE,"to not say it until it's too late" },
    { DEEDMUSTACHE,"to be proud of something you didn't do" }, { DEEDHOPPERS,"to come home without a hat" }, { DEEDCAVEIN,"to dig a hole and wear it" }, { DEEDBROKE,"to sell the sign last" },
    { DEEDFELLIN,"to come down slowly, over supper" }, { DEEDRAN,"to be somewhere else in the morning" }, { DEEDSCHISM,"to walk out in the middle of a word" }, { DEEDREVIVAL,"to go on for eleven hours" },
    { DEEDFOUGHT,"to win by the pump" }, { DEEDGHOST,"to not leave when it's over" }, { DEEDFADED,"to get bored of being angry" }, { DEEDDIVORCE,"to split a goose" },
    { DEEDAPART,"to draw a line down something" }, { DEEDBRIDGESWAM,"to come up holding a goose" }, { DEEDFLOOD,"to have wet floors" }, { DEEDLEADFOUND,"to look in the pan" },
    { DEEDCANTPAY,"to turn out your pockets" }, { DEEDTOOKHOUSE,"to end up with somebody's porch" }, { DEEDHUNGRY,"to eat the belt" }, { DEEDFEDTHEM,"to come over with a pot and not say why" },
    { DEEDBOOK,"to write down what everybody already knew" }, { DEEDIDEA,"to be right too early" }, { DEEDREDONE,"to fix the part that was fine" }, { DEEDMASTER,"to do it with your eyes shut" }
};
/* End comma spacing override */
const char* saying_of(int kind) { int n;for (n=0;n<TOWNSAYINGS;n++) { if (saying_table[n].kind==kind) { return saying_table[n].means; } } return NULL; }
/* "Crabtree" turns into "crabtree". Most names already sound like something you could do */
void add_coined(char* text,int n) {
    char name[40];
    int k;
    copy_string(name,surnames[world.word[n].family]);
    for (k=0;name[k];k++) { if (name[k]>='A'&&name[k]<='Z') { name[k]=(char)(name[k]+32); } }
    text_add(text,name);
}
/* deed_add tells this about everything */
void maybe_coin(int kind,int rec) {
    int n,at=-1;
    struct coined *w;
    if (rec<=RECYOU||saying_of(kind)==NULL||rand_range(1,100)>9) { return; }
    for (n=0;n<WORDS;n++) { if (world.word[n].used&&(world.word[n].kind==kind||world.word[n].family==world.rec[rec].family)) { return; } if (!world.word[n].used) { at=n; } }
    if (at<0) { return; }
    w=&world.word[at];w->used=1;w->family=world.rec[rec].family;w->rec=rec;w->kind=kind;w->year=world.now;w->known=rand_range(4,20);w->x=0;
}
void lingo_year(int year) {
    int n;
    for (n=0;n<WORDS;n++) {
        struct coined *w=&world.word[n];
        if (!w->used) { continue; }
        w->known=keep_between(w->known+rand_range(-9,9),0,100);
        if (w->known>=60&&!w->x) { w->x=year;deed_add(DEEDWORD,w->rec,0,n); }
        if (w->known<=0) { mem_set(w,0,sizeof(*w)); }
    }
}
/* one that most of the town says, or -1 */
int common_word(int seed) { int n,k=-1;for (n=0;n<WORDS;n++) { if (world.word[(n+seed)%WORDS].used&&world.word[(n+seed)%WORDS].known>=40) { k=(n+seed)%WORDS; } } return k; }
int lingo_fine() { int n;for (n=0;n<WORDS;n++) { const struct coined *w=&world.word[n];if (!in_range(w->family,SURNAMES)||!in_range(w->rec,RECORDS)||!in_range(w->kind,DEEDKINDS)||!in_range(w->known,101)||(w->used&&saying_of(w->kind)==NULL)) { return 0; } } return 1; }

/* ═══ big things the town builds ════════════════════════════════════════ */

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

/* ═══ outlaws ═══════════════════════════════════════════════════════════ */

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

/* ═══ the mine ══════════════════════════════════════════════════════════ */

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

/* ═══ pets ══════════════════════════════════════════════════════════════ */

/* Cats pick somebody and then live there. Dogs do too, but they tell you about it. Cats eat the mice that eat the grain */

/* Begin comma spacing override so lots of rows fit on a line */
#define PETNAMES 32
const char* pet_names[PETNAMES]={ "Gravy","Mister","Button","Colonel","Soup","Biscuit","Judge","Pepper","Barrel","Duchess","Turnip","Sunday","Noodle","Governor","Mud","Pickles",
    "Aunt Carol","Boots","Trouble","Deacon","Dumpling","Whiskers","Nobody","Sergeant","Ham","Potato","Lady","The Bishop","Crumb","Rascal","Not Ours","Steve" };
/* End comma spacing override */
void add_pet(char* text,int x) { if (in_range(x%100,PETNAMES)) { text_add(text,pet_names[x%100]);text_add(text,x>=100?" the dog":" the cat"); } }
int pack_pet(int n) { return world.pet[n].name+(world.pet[n].dog?100:0); }
int pets_of(int rec,int dog) { int n,sum=0;for (n=0;n<PETS;n++) { sum+=world.pet[n].used&&world.pet[n].owner==rec&&(dog<0||world.pet[n].dog==dog); } return sum; }
int cat_count() { int n,sum=0;for (n=0;n<PETS;n++) { sum+=world.pet[n].used&&!world.pet[n].dog; } return sum; }
int new_pet(int dog,int owner,int year) {
    int n;
    for (n=0;n<PETS&&world.pet[n].used;n++) { }
    if (n==PETS) { return -1; }
    mem_set(&world.pet[n],0,sizeof(struct pet));world.pet[n].used=1;world.pet[n].dog=dog;world.pet[n].name=rand_range(0,PETNAMES-1);world.pet[n].color=rand_range(0,4);world.pet[n].born=year;world.pet[n].owner=owner;
    return n;
}
void pets_year(int year) {
    int n,i,k,cats=cat_count(),caught=0,house;
    if (cats<2&&rand_range(0,1)) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY) { new_pet(0,rec_of(i),year); } }
    if (rand_range(1,100)<=18) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY&&!pets_of(rec_of(i),1)) { new_pet(1,rec_of(i),year); } }
    for (n=0;n<PETS;n++) {
        struct pet *p=&world.pet[n];
        if (!p->used) { continue; }
        i=spot_of(p->owner);
        /* nobody home. They walk around until somebody drops something */
        if (p->owner!=RECYOU&&i==NOBODY) {
            i=pick_resident(year,0,NOBODY);p->owner=0;
            if (i!=NOBODY&&world.soul[i].nature[NATUREKIND]>=35) { p->owner=rec_of(i);if (p->dog&&rand_range(1,4)==1) { deed_add(DEEDPETMOVED,rec_of(i),0,pack_pet(n)); } } else { i=NOBODY; }
        }
        if (!p->dog) { k=rand_range(2,9)+(year-p->born<9?3:0);p->catches+=k;caught+=k; }
        if (i!=NOBODY) {
            world.soul[i].stress=bigger(world.soul[i].stress-(p->dog?4:3),0);world.soul[i].need[NEEDCOMPANY]=smaller(world.soul[i].need[NEEDCOMPANY]+10,100);
            if (p->dog&&!p->saved&&rand_range(1,1000)<=6) { p->saved=year;deed_add(DEEDDOGSAVED,p->owner,0,pack_pet(n)); }
        } else if (p->owner==RECYOU) { world.mind.stress=bigger(world.mind.stress-3,0);world.mind.need[NEEDCOMPANY]=smaller(world.mind.need[NEEDCOMPANY]+8,100); }
        if (!p->dog&&cats<16&&year-p->born>=1&&rand_range(1,100)<=smaller(8+world.wild.now[WILDMICE]/40,24)) { for (k=rand_range(1,3);k>0;k--) { if (new_pet(0,k==1?p->owner:0,year)>=0) { cats++; } } }
        if (year-p->born>=rand_range(8,p->dog?15:18)) {
            if (i!=NOBODY) { world.soul[i].stress=smaller(world.soul[i].stress+7,100); }
            if (p->saved||p->catches>=110||(p->owner==RECYOU)) { deed_add(DEEDPETDIED,p->owner==0?0:p->owner,0,pack_pet(n)); }
            if (p->owner==RECYOU) { world.mind.stress=smaller(world.mind.stress+10,100); }
            mem_set(p,0,sizeof(*p));
        }
    }
    world.wild.now[WILDMICE]=bigger(world.wild.now[WILDMICE]-caught/2,20);
    for (n=0;n<PETS;n++) { house=world.pet[n].used?pets_of(world.pet[n].owner,0):0;if (house>=6&&world.pet[n].owner>RECYOU&&rand_range(1,60)==1) { deed_add(DEEDCATHOUSE,world.pet[n].owner,0,house);break; } }
}
int pets_fine() { int n;for (n=0;n<PETS;n++) { if (!in_range(world.pet[n].name,PETNAMES)||!in_range(world.pet[n].owner,RECORDS)||!in_range(world.pet[n].color,5)||!in_range(world.pet[n].dog,2)) { return 0; } } return 1; }

/* ═══ somebody who doesn't get older ════════════════════════════════════ */

/*
Once in a while somebody moves to town who doesn't get any older. They're polite. People wake up pale with two little holes and
no idea why. The Legends page has the year everybody was born, and nobody ever checks.
*/

void night_ends(int year) { world.night.rec=0;world.night.left=year; }
void night_year(int year) {
    struct stranger *s=&world.night;
    int i,k,n;
    if (!s->rec) {
        if (year-s->left<40||year<1770||rand_range(1,1000)>14) { return; }
        for (k=0;k<8;k++) { i=pick_resident(year,0,NOBODY);if (i!=NOBODY&&resident_age(i,year)>=28&&resident_age(i,year)<=40&&town.who[i].father==NOBODY&&town.who[i].mother==NOBODY) { n=s->left;mem_set(s,0,sizeof(*s));s->left=n;s->rec=rec_of(i);s->born=town.who[i].person.born;s->since=year;return; } }
        return;
    }
    i=spot_of(s->rec);
    if (i==NOBODY) { night_ends(year);return; }
    if (year>s->since) { town.who[i].person.born++; } /* another birthday, same number */
    world.soul[i].rot=0;
    k=pick_resident(year,0,i);
    if (k!=NOBODY&&resident_age(k,year)>=16&&rand_range(1,100)<=55) {
        s->fed++;world.soul[k].stress=smaller(world.soul[k].stress+9,100);world.soul[k].need[NEEDCHURCH]=bigger(world.soul[k].need[NEEDCHURCH]-10,0);
        if (s->fed%7==1) { deed_add(DEEDPALE,rec_of(k),0,-1); }
        /* nobody ever dies of it. They're polite */
        if (s->fed>=5&&rand_range(1,100)<=5&&!s->tried) {
            /* the town decides it's somebody. It's usually somebody they didn't like anyway */
            int bad=NOBODY,m;
            for (n=0;n<5;n++) { m=pick_resident(year,0,NOBODY);if (m!=NOBODY&&(bad==NOBODY||town_opinion(m)<town_opinion(bad))) { bad=m; } }
            if (bad!=NOBODY) { s->tried=year;s->blamed=rec_of(bad);deed_add(bad==i?DEEDFOUNDOUT:DEEDBLAMED,rec_of(bad),0,-1);world.soul[bad].stress=smaller(world.soul[bad].stress+30,100);if (bad==i) { resident_gone(i);night_ends(year);return; } for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { feel_add(n,bad,-15); } } }
        }
    }
    if (s->tried&&year-s->tried>=12) { s->tried=0; }
    if (year-s->since>=70) { deed_add(DEEDLEFTNIGHT,s->rec,0,year-s->born);resident_gone(i);night_ends(year); }
}
int night_fine() { return in_range(world.night.rec,RECORDS)&&in_range(world.night.blamed,RECORDS)&&in_range(world.night.guess[0],RECORDS); }

/* ═══ the mayor's signs ═════════════════════════════════════════════════ */

/*
A law needs a reason. A sign on a wall doesn't, and nobody's ever stopped a mayor from putting one up. What it says goes by what
the mayor's like. People follow it, mostly, and somebody makes a lot of money selling hats.
*/

struct order_info { const char* what;const char* why;int nature,high,stuff,more,stress,need,feeds; }; /* it takes a mayor with a lot of nature, or not much when high is 0. more is percent more of stuff that everybody needs */
/* Begin comma spacing override so lots of rows fit on a line */
#define ORDERS 16
const struct order_info order_table[ORDERS]={
    { "everybody wears a hat to the pump","A town's only as good as its hats.",NATUREPROUD,1,STUFFCLOTH,60,2,NEEDQUIET,-3 },
    { "every door gets painted blue","The mayor saw one once.",NATUREPROUD,1,STUFFBOARDS,25,2,NEEDWORK,3 },
    { "no whistling after supper","The mayor thinks it's about the mayor.",NATURETEMPER,1,-1,0,3,NEEDCOMPANY,-6 },
    { "everybody brings the mayor a pie on Mondays","It's for the town. The town's at the mayor's house.",NATUREGREED,1,STUFFFLOUR,25,4,NEEDFAMILY,-3 },
    { "nobody buys shoes from out of town","Why's our money going for a walk?",NATUREGREED,1,STUFFSHOES,50,2,NEEDWORK,4 },
    { "all geese walk on the left","There was an incident.",NATUREWONDER,1,-1,0,1,NEEDQUIET,4 },
    { "every house keeps a barrel of water by the door","It burned down once. It can do it again.",NATUREBRAVE,0,STUFFBARRELS,120,1,NEEDQUIET,2 },
    { "church twice on Sunday","Once didn't do it.",NATUREFAITH,1,STUFFFIREWOOD,8,3,NEEDCHURCH,14 },
    { "no church on Sunday","Sundays are for the mayor's nap.",NATUREFAITH,0,-1,0,3,NEEDCHURCH,-14 },
    { "everybody says something nice before noon","It has to be to a person.",NATUREKIND,1,-1,0,-5,NEEDCOMPANY,8 },
    { "the tavern shuts at eight","And opens at nine.",NATUREHONEST,1,STUFFWHISKEY,-25,3,NEEDDRINK,-12 },
    { "a free drink on the mayor's birthday","It's the mayor's birthday a lot.",NATUREHONEST,0,STUFFWHISKEY,50,-4,NEEDDRINK,14 },
    { "nobody says the word turnip","The mayor won't say why.",NATURETEMPER,1,-1,0,2,NEEDQUIET,-2 },
    { "every kid learns the tuba","It'll be over in ten years.",NATUREWONDER,1,STUFFIRON,60,6,NEEDQUIET,-14 },
    { "all lamps out by nine","The mayor likes the dark. The mayor was scared of it.",NATUREBRAVE,0,STUFFFIREWOOD,-12,1,NEEDFAMILY,6 },
    { "a statue's worth of iron goes to the mayor's fence","It's a very tall fence.",NATUREPROUD,1,STUFFIRON,150,3,NEEDWORK,-3 }
};
/* End comma spacing override */
void add_order(char* text,int x) { if (in_range(x,ORDERS)) { text_add(text,order_table[x].what); } }
/* what the sign does to how much of something everybody needs, in percent */
int order_needs(int stuff) { return world.decree.used&&order_table[world.decree.used-1].stuff==stuff?100+order_table[world.decree.used-1].more:100; }

void order_given(int kind,int by,int year) { int was=world.decree.last;mem_set(&world.decree,0,sizeof(world.decree));world.decree.last=was;world.decree.used=kind+1;world.decree.year=year;world.decree.until=year+rand_range(3,9);world.decree.by=by;deed_add(DEEDORDER,by,0,kind); }
void order_over(int year) { int kind=world.decree.used-1,by=world.decree.by;mem_set(&world.decree,0,sizeof(world.decree));world.decree.last=year;deed_add(DEEDORDEROVER,by,0,kind); }

void orders_year(int year) {
    struct decree *d=&world.decree;
    const struct order_info *o;
    int i,k,kind,mayor=town.mayor;
    if (!d->used) {
        if (mayor<0||year-d->last<3||rand_range(1,100)>13) { return; }
        for (k=0;k<6;k++) { kind=rand_range(0,ORDERS-1);i=world.soul[mayor].nature[order_table[kind].nature];if (order_table[kind].high?i>=60:i<=38) { order_given(kind,rec_of(mayor),year);return; } }
        return;
    }
    o=&order_table[d->used-1];
    /* nobody new wants the last one's sign up */
    if (year>=d->until||(mayor!=NOBODY&&rec_of(mayor)!=d->by&&rand_range(0,1))) { order_over(year);return; }
    for (i=0;i<TOWNSPOTS;i++) {
        struct soul *s=&world.soul[i];
        if (!town.who[i].used||i==mayor||resident_age(i,year)<8) { continue; }
        s->stress=keep_between(s->stress+o->stress,0,100);s->need[o->need]=keep_between(s->need[o->need]+o->feeds,0,100);
        if (mayor>=0&&o->stress>0) { feel_add(i,mayor,-o->stress); } else if (mayor>=0) { feel_add(i,mayor,3); }
        /* and there's always one */
        if (o->stress>0&&!s->jail&&resident_age(i,year)>=16&&rand_range(1,1000)<=6+s->nature[NATUREPROUD]/8+s->nature[NATURETEMPER]/8-s->nature[NATUREFAITH]/12) {
            k=smaller(town.who[i].money,2);town.who[i].money-=k;if (mayor>=0) { town.who[mayor].money+=k;feel_add(i,mayor,-20); } d->broke++;
            if (d->broke%5==4) { deed_add(DEEDORDERJAIL,s->rec,0,d->used-1);s->jail=year+1;d->jailed++;soul_memory(i,MEMJAIL,mayor>=0?rec_of(mayor):0,-35); }
        }
    }
}
int orders_fine() { const struct decree *d=&world.decree;return in_range(d->used,ORDERS+1)&&in_range(d->by,RECORDS); }

/* ═══ a year inside everybody's head ════════════════════════════════════ */

void add_near(char* text,int name) { if (in_range(name,NEARNAMES)) { text_add(text,near_title(name)); } }
void add_wild(char* text,int kind) { const char* one[WILDS]={ "grass","a tree","a rabbit","a deer","a buffalo","a beaver","a wild pigeon","a mouse","a fish","a wolf","a fox","a bear","an owl","a bee","a grasshopper","a crow" };if (in_range(kind,WILDS)) { text_add(text,one[kind]); } }
void add_dig(char* text,int kind) { text_add(text,kind==DIGLEAD?"lead":kind==DIGSALT?"salt":kind==DIGBONES?"the leg of something huge":kind==DIGARROWS?"a hundred arrowheads":"a rock"); }

void moved_to(int i,int place) { world.rec[world.soul[i].rec].went=place+1;deed_add(DEEDWENTTO,world.soul[i].rec,0,world.near[place].name); }
void moved_from(int i,int place) { world.rec[world.soul[i].rec].from=place+1;deed_add(DEEDCAMEFROM,world.soul[i].rec,0,world.near[place].name); }

void souls_year(int year) {
    int n;
    world.now=year;world.loud=0;world.fate=FATELEFT;paper_press(year-1);
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { soul_one_year(n); } }
    everybody_meets();
    things_year();beasts_year();crime_year();rumors_year();clubs_year();mustache_contest();
    wild_year(year);dig_town(year);near_year(year);sects_year(year);plots_year(year);town_ground_year(year);couples_year(year);
    songs_year();feasts_year();fights_year();paper_year(year);ghosts_year();schemes_year(year);
    ideas_year(year);yard_year(year);debts_year(year);lingo_year(year);
    sites_year(year);outlaws_year(year);mine_year(year);pets_year(year);night_year(year);orders_year(year);
}

/* ═══ you and the town ══════════════════════════════════════════════════ */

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
        else if (rand_range(1,1000)<=bigger(5+born_sick(&r->person,year)/2,1)) { resident_dies(n,year,resident_age(n,year)<12?" died of a fever.":world.land.river?" went through the ice on the river.":" went through the ice on the pond."); }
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
    if (gfx_ready()) {
        ui_screen("Who took the ham?",ORANGE);
        y=gfx_draw_wrapped(UILEFT,UITOP+4,90,text,WHITE);
    }
    for (n=0;n<3;n++) {
        const struct person *p=&town.who[who[n]].person;
        line[0]='\0';add_resident(line,who[n]);
        print_int(n+1);print_text("-");print_text(line);print_text(", ");print_text(hair_words[hair_color(p)]);print_text("\n");
        if (gfx_ready()) {
            gfx_rect_fill(UILEFT+n*250,y+20,234,200,NAVY);gfx_rect(UILEFT+n*250,y+20,234,200,WHITE);
            portrait_tall(UILEFT+n*250+49,y+36,8,p,g->year,1);person_strip(UILEFT+n*250+117,y+199,2,220,p,"",g->year);
            add_hitbox(UILEFT+n*250,y+20,234,200,n+1);
            add_button(UILEFT+n*250,y+230,234,32,line,n+1,0,0);
        }
    }
    print_text("4-Let it go\n");
    if (gfx_ready()) { add_button(UILEFT,y+282,234,32,"Let it go",4,0,0); }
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

#endif
