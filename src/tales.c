#ifndef TALEYEARS
#define TALEYEARS

/*
Stories that go on for years. Every step is a row in one of the talebook files: who has to be around for it to start, what
they say, up to 3 things you can do, and what each one does. What it does is a short list of words, like "pay town+4 a+2
did:PIE >PIE2:3", which pays, makes the town like you, goes in the town's history and comes back as PIE2 in 3 years. The
people in it are real people from residents.c, and if one of them dies their kids are in it now.
A story starts because of how things are, or because of something that happened (tale_hook gets told about every deed). When
it's about people in town it doesn't need you: they do whatever they were going to do, and that's in the books too.

In the text: @ and # are the two people, % is the shop or the house, and
~t a thing, ~n an animal, ~l a place, ~o another town, ~f food, ~p something baked, ~k a drink, ~g hello, ~b goodbye, ~u a swear word,
~h your state, ~c a church, ~r the preacher, ~m the mayor, ~s the sheriff, ~i your wife, ~j one of your kids, ~y how many
years it's been, and ~d what happened back then, ~e the river and ~w the hill or whatever it is. {one/two/three} picks one, and it's the same one all through the story.
*/

#define TALEPICKS 3
#define TALETEXT 900

/* what has to be true. Up to 39 it's about the town, and after that it's about you */
#define WHENNEVER 0         /* only another step gets here */
#define WHENANY 1
#define WHENFOES 2
#define WHENPALS 3
#define WHENCOUPLE 4        /* @ and # are married */
#define WHENSINGLES 5       /* they aren't, and they could be */
#define WHENPARENT 6        /* # is the kid */
#define WHENSHOP 7          /* @ runs % */
#define WHENSALE 8          /* @ went broke in % and nobody bought it */
#define WHENPREACHER 9
#define WHENCHURCHES 10     /* two churches. @ preaches in one and # in the other */
#define WHENMAYOR 11
#define WHENSHERIFF 12
#define WHENDOCTOR 13
#define WHENEDITOR 14
#define WHENTEACHER 15
#define WHENOLD 16
#define WHENRICH 17
#define WHENPOOR 18
#define WHENHOUSE 19        /* % is @'s house, and it's about to fall down */
#define WHENEMPTY 20        /* nobody lives in % */
#define WHENTOWN 21         /* another town */
#define WHENHISTORY 22      /* something loud from at least 15 years back */
#define WHENGERMAN 23
#define WHENFRENCH 24
#define WHENIRISH 25
#define WHENPOLISH 26
#define WHENNORDIC 27
#define WHENENGLISH 28
#define WHENNATIVE 29
#define WHENBARKEEP 30
#define WHENSMITH 31
#define WHENSTORE 32
#define WHENUNDERTAKER 33
#define WHENMILLER 34
#define WHENJUDGE 35
#define WHENTEMPER 36
#define WHENRIVER 37        /* there's a river through town */
#define WHENHIGH 38         /* there's a hill or a swamp or something */
#define WHENLEAD 39         /* @ has lead in them */
#define WHENFARM 40         /* you, and whoever's around */
#define WHENWIFE 41
#define WHENMADWIFE 42
#define WHENKIDS 43
#define WHENCREW 44
#define WHENYOURICH 45
#define WHENYOUPOOR 46
#define WHENDRY 47
#define WHENWET 48
#define WHENWAR 49
#define WHENSTRESS 50
#define WHENLIKED 51
#define WHENHATED 52
#define WHENYOUROLD 53
#define WHENYOURSHOP 54     /* you own part of % */
#define WHENDEED 100        /* plus a deed */

struct tale_step { const char *name,*title,*scene;int when,first,last;const char* text;const char* pick[TALEPICKS]; };
#include "talebook1.c"
#include "talebook2.c"
#include "talebook3.c"
#include "talebook4.c"
#include "talebook5.c"
#include "talebook6.c"
#include "talebook7.c"
#include "talebook8.c"
#include "talebook9.c"
#include "talebook10.c"
#include "talebook11.c"
#define TALEBOOKS 11
const struct tale_step* const tale_books[TALEBOOKS]={ tale_book1,tale_book2,tale_book3,tale_book4,tale_book5,tale_book6,tale_book7,tale_book8,tale_book9,tale_book10,tale_book11 };
const int tale_sizes[TALEBOOKS]={ sizeof(tale_book1)/sizeof(struct tale_step),sizeof(tale_book2)/sizeof(struct tale_step),sizeof(tale_book3)/sizeof(struct tale_step),sizeof(tale_book4)/sizeof(struct tale_step),sizeof(tale_book5)/sizeof(struct tale_step),sizeof(tale_book6)/sizeof(struct tale_step),sizeof(tale_book7)/sizeof(struct tale_step),sizeof(tale_book8)/sizeof(struct tale_step),sizeof(tale_book9)/sizeof(struct tale_step),sizeof(tale_book10)/sizeof(struct tale_step),sizeof(tale_book11)/sizeof(struct tale_step) };

int tale_count() { int n,sum=0;for (n=0;n<TALEBOOKS;n++) { sum+=tale_sizes[n]; } return sum; }
const struct tale_step* tale_step_at(int n) { int k;for (k=0;k<TALEBOOKS;k++) { if (n<tale_sizes[k]) { return &tale_books[k][n]; } n-=tale_sizes[k]; } return &tale_books[0][0]; }
int name_ends(char c) { return c=='\0'||c==':'||c==' '||c==','||c=='|'; }
int same_name(const char* name,const char* in) { for (;*name&&*name==*in;name++,in++) { } return !*name&&name_ends(*in); }
int find_step(const char* name) { int n;for (n=0;n<tale_count();n++) { if (same_name(tale_step_at(n)->name,name)) { return n; } } return -1; }
int find_tale_line(const char* name) { int n;for (n=0;n<TALELINES;n++) { if (same_name(tale_lines[n].name,name)) { return n; } } return -1; }

/* ─── the words ─────────────────────────────────────────────────── */

#define TALETHINGS 24
#define TALEANIMALS 16
#define TALEPLACES 16
/* Begin comma spacing override so lots of rows fit on a line */
const char* tale_things[TALETHINGS]={ "ladder","pumpkin","clock","left boot","tuba","quilt","barrel of nails","stove","rocking chair","wheelbarrow","false teeth","church bell rope","fence post","umbrella","butter churn","stuffed owl","accordion","bathtub","weather vane","chess set","good spoon","wooden leg","pickle jar","painting of a cow" };
const char* tale_animals[TALEANIMALS]={ "goose","mule","pig","rooster","one-eyed cat","goat","skunk","turkey","old dog","raccoon","bull","duck","blind horse","crow","badger","hen" };
const char* tale_places[TALEPLACES]={ "the mill pond","the crooked bridge","the old well","Snake Hill","the swamp","the hay barn","the back of the church","the empty mine","the river bend","the graveyard","the big oak","the covered bridge","the chicken yard","the crossroads","the ice house","the third row of the corn" };
/* End comma spacing override */

const char* add_first(int rec) { return rec==RECYOU?"you":rec?person_first(&world.rec[rec].person,world.rec[rec].name):"nobody"; }
const char* wife_name() { return house.married?local_name(house.partner):"your wife"; }
void add_job_holder(char* text,int job,const char* nobody) { int n;for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].job==job) { add_resident(text,n);return; } } text_add(text,nobody); }
int tale_church(const struct tale* t) {
    int i=spot_of(t->a),n;
    if (i!=NOBODY&&world.soul[i].faith) { return world.soul[i].faith-1; }
    for (n=0;n<SECTS;n++) { if (sect_here(n)) { return n; } }
    return -1;
}
/* all of it the first time you hear about them, and then what you'd call them. 1 is @ and 2 is # */
int names_said=0;
void tale_name(char* text,const struct tale* t,int which) {
    int rec=which==1?t->a:t->b;
    if (!rec||!(names_said&which)||(t->a&&t->b&&same_text(add_first(rec),add_first(which==1?t->b:t->a)))) { add_record(text,rec);names_said|=which;return; }
    text_add(text,add_first(rec));
}
void tale_word(char* text,char c,const struct tale* t) {
    int n,k;
    switch (c) {
        case 't': { text_add(text,tale_things[t->seed%TALETHINGS]);break; }
        case 'n': { text_add(text,tale_animals[t->seed/7%TALEANIMALS]);break; }
        case 'l': { text_add(text,tale_places[t->seed/3%TALEPLACES]);break; }
        case 'o': { for (n=0,k=t->seed%(NEARS-1)+1;n<NEARS&&!near_here(k);n++) { k=k%(NEARS-1)+1; } text_add(text,near_here(k)?near_name(k):"the next town");break; }
        case 'f': { text_add(text,town_word(SAYFOOD,world.now));break; }
        case 'p': { text_add(text,town_word(SAYPIE,world.now));break; }
        case 'k': { text_add(text,town_word(SAYDRINK,world.now));break; }
        case 'g': { text_add(text,town_word(SAYHELLO,world.now));break; }
        case 'b': { text_add(text,town_word(SAYBYE,world.now));break; }
        case 'u': { text_add(text,town_word(SAYOATH,world.now));break; }
        case 'a': { text_add(text,town_word(SAYDANCE,world.now));break; }
        case 'h': { text_add(text,my_home()->name);break; }
        case 'c': { n=tale_church(t);if (n<0) { text_add(text,"the church"); } else { add_the_sect(text,n); } break; }
        case 'r': { n=tale_church(t);if (n<0||spot_of(world.sect[n].preacher)==NOBODY) { text_add(text,"the preacher"); } else { text_add(text,creed_table[world.sect[n].creed].preacher);text_add(text," ");text_add(text,surnames[world.rec[world.sect[n].preacher].family]); } break; }
        case 'm': { if (town.mayor==TOWNYOU||town.mayor==NOBODY) { text_add(text,"the town clerk"); } else { text_add(text,town_word(SAYMAYOR,world.now));text_add(text," ");text_add(text,surnames[town.who[town.mayor].family]); } break; }
        case 's': { add_job_holder(text,WORKSHERIFF,"the sheriff's dog");break; }
        case 'e': { text_add(text,world.land.river?river_name():"the creek");break; }
        case 'w': { text_add(text,high_name());break; }
        case 'i': { text_add(text,wife_name());break; }
        case 'j': { text_add(text,labor.kid_count?kid_names[labor.kids[t->seed%labor.kid_count].name]:"the neighbor's kid");break; }
        case 'y': { text_add_int(text,bigger(world.now-t->began,1));break; }
        case 'd': { if (t->year) { text_add(text,"In ");text_add_int(text,t->year);text_add(text,": ");copied_deed(text,t->kind,t->from_a,t->from_b,t->thing); } else { text_add(text,"Nobody wrote it down."); } break; }
    }
}
/* "{one/two/three}". which is how many of these there have been already. Returns where it ends */
const char* tale_choice(char* text,const char* in,int which,const struct tale* t) {
    const char* p;
    int count=1,want;
    for (p=in;*p&&*p!='}';p++) { count+=*p=='/'; }
    want=(t->seed/(which*2+1)+which)%count;
    for (p=in;*p&&*p!='}';p++) {
        if (*p=='/') { want--;continue; }
        if (want) { continue; }
        if (*p=='~'&&p[1]) { tale_word(text,p[1],t);p++; } else if (*p=='@') { tale_name(text,t,1); } else if (*p=='#') { tale_name(text,t,2); } else { text_add_char(text,*p); }
    }
    return p;
}
/* stops at the end or at a | */
void tale_story(char* text,const char* in,const struct tale* t) {
    int which=0;
    for (;*in&&*in!='|';in++) {
        if (*in=='@') { tale_name(text,t,1); }
        else if (*in=='#') { tale_name(text,t,2); }
        else if (*in=='%') { if (t->plot>=0) { char name[90];name[0]='\0';plot_name(name,t->plot);if (t->was) { name[0]='\0';add_plot(name,t->was); } text_add(text,name); } else { text_add(text,"the shop"); } }
        else if (*in=='~'&&in[1]) { in++;tale_word(text,*in,t); }
        else if (*in=='{') { in=tale_choice(text,in+1,which++,t);if (!*in) { return; } }
        else { text_add_char(text,*in); }
    }
}
const char* tale_field(const char* pick,int n) { for (;n>0&&*pick;pick++) { n-=*pick=='|'; } return pick; }
int tale_fields(const char* pick) { int n=1;for (;*pick;pick++) { n+=*pick=='|'; } return n; }

/* ─── who's in it ───────────────────────────────────────────────── */

int any_worker(int job) { int n;for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].job==job&&resident_age(n,world.now)>=18) { return n; } } return NOBODY; }
int kind_town(int kind) { return town_culture(world.now)==kind; }
int near_pick_any() { int n;for (n=0;n<NEARS;n++) { if (n!=NEARHOME&&near_here(n)) { return 1; } } return 0; }
/* a random plot like that, or -1. 0 any open shop, 1 one for sale, 2 a house falling down with somebody in it, 3 an empty house, 4 one of yours */
int tale_plot(int sort) {
    int n,k,at,at_shop;
    for (k=0,n=rand_range(0,PLOTS-1);k<PLOTS;k++) {
        const struct building *p;
        n=(n+1)%PLOTS;p=&world.plot[n];if (!p->used||plot_kind(n)==PLOTASHES) { continue; }
        at=spot_of(p->closed?p->ran:p->owner);at_shop=plot_table[plot_kind(n)].shop;
        if (sort==0?at_shop&&!p->closed&&at!=NOBODY:sort==1?at_shop&&p->closed&&at!=NOBODY:sort==2?plot_kind(n)==PLOTHOUSE&&at!=NOBODY&&p->shape<55:sort==3?plot_kind(n)==PLOTHOUSE&&!p->owner:at_shop&&!p->closed&&at!=NOBODY&&p->yours) { return n; }
    }
    return -1;
}
int tale_cast(const struct tale_step* s,struct tale* t,const struct game* g) {
    int i=NOBODY,j=NOBODY,k,n,year=world.now;
    if ((s->first&&year<s->first)||(s->last&&year>s->last)) { return 0; }
    for (k=0;k<12&&i==NOBODY;k++) {
        n=pick_resident(year,0,NOBODY);if (n==NOBODY) { return 0; }
        switch (s->when) {
            case WHENFOES: { if (town.who[n].foe!=NOBODY) { i=n;j=town.who[n].foe; } break; }
            case WHENPALS: { if (town.who[n].pal!=NOBODY) { i=n;j=town.who[n].pal; } break; }
            case WHENCOUPLE: { if (town.who[n].spouse!=NOBODY) { i=n;j=town.who[n].spouse; } break; }
            case WHENSINGLES: {
                j=pick_resident(year,town.who[n].person.female?1:2,n);
                if (town.who[n].spouse==NOBODY&&j!=NOBODY&&town.who[j].spouse==NOBODY&&!close_kin(n,j)&&resident_age(n,year)<=44&&resident_age(j,year)<=44) { i=n; } else { j=NOBODY; }
                break;
            }
            case WHENPARENT: { for (j=TOWNSPOTS-1;j>=0;j--) { if (town.who[j].used&&(town.who[j].father==n||town.who[j].mother==n)&&resident_age(j,year)>=5&&resident_age(j,year)<=16) { i=n;break; } } if (j<0) { j=NOBODY; } break; }
            case WHENOLD: { if (resident_age(n,year)>=65) { i=n; } break; }
            case WHENRICH: { if (town.who[n].money>=28) { i=n; } break; }
            case WHENPOOR: { if (town.who[n].money<=2) { i=n; } break; }
            case WHENTEMPER: { if (world.soul[n].nature[NATURETEMPER]>=66) { i=n; } break; }
            case WHENPREACHER: { k=20;for (n=0;n<SECTS;n++) { if (sect_here(n)&&spot_of(world.sect[n].preacher)!=NOBODY&&(i==NOBODY||rand_range(0,1))) { i=spot_of(world.sect[n].preacher); } } break; }
            case WHENCHURCHES: { k=20;for (n=0;n<SECTS;n++) { if (sect_here(n)&&spot_of(world.sect[n].preacher)!=NOBODY) { if (i==NOBODY) { i=spot_of(world.sect[n].preacher); } else if (spot_of(world.sect[n].preacher)!=i) { j=spot_of(world.sect[n].preacher); } } } if (j==NOBODY) { return 0; } break; }
            case WHENMAYOR: { i=town.mayor;if (i<0) { return 0; } break; }
            case WHENSHERIFF: { i=any_worker(WORKSHERIFF);k=20;break; }
            case WHENDOCTOR: { i=any_worker(WORKDOCTOR);k=20;break; }
            case WHENEDITOR: { i=paper_editor();k=20;break; }
            case WHENTEACHER: { i=any_worker(WORKTEACHER);k=20;break; }
            case WHENBARKEEP: { i=any_worker(WORKBARKEEP);k=20;break; }
            case WHENSMITH: { i=any_worker(WORKSMITH);k=20;break; }
            case WHENSTORE: { i=any_worker(WORKSTORE);k=20;break; }
            case WHENUNDERTAKER: { i=any_worker(WORKUNDERTAKER);k=20;break; }
            case WHENMILLER: { i=any_worker(WORKMILLER);k=20;break; }
            case WHENJUDGE: { i=any_worker(WORKJUDGE);k=20;break; }
            case WHENSHOP: case WHENSALE: case WHENHOUSE: case WHENEMPTY: case WHENYOURSHOP: {
                t->plot=tale_plot(s->when==WHENSHOP?0:s->when==WHENSALE?1:s->when==WHENHOUSE?2:s->when==WHENEMPTY?3:4);if (t->plot<0) { return 0; }
                i=s->when==WHENEMPTY?n:spot_of(s->when==WHENSALE?world.plot[t->plot].ran:world.plot[t->plot].owner);break;
            }
            case WHENTOWN: { if (!near_pick_any()) { return 0; } i=n;break; }
            case WHENGERMAN: { if (!kind_town(GERMAN)) { return 0; } i=n;break; }
            case WHENFRENCH: { if (!kind_town(FRENCH)) { return 0; } i=n;break; }
            case WHENIRISH: { if (!kind_town(IRISH)) { return 0; } i=n;break; }
            case WHENPOLISH: { if (!kind_town(KINDEAST)) { return 0; } i=n;break; }
            case WHENNORDIC: { if (!kind_town(KINDNORDIC)) { return 0; } i=n;break; }
            case WHENENGLISH: { if (!kind_town(KINDENGLISH)) { return 0; } i=n;break; }
            case WHENNATIVE: { if (is_native(town.who[n].person.origin)) { i=n; } break; }
            case WHENHISTORY: {
                n=good_story(15,90,60);if (n<0) { return 0; }
                k=20;t->kind=deed_at(n)->kind;t->from_a=deed_at(n)->a;t->from_b=deed_at(n)->b;t->thing=deed_at(n)->thing;t->year=deed_at(n)->year;
                i=spot_of(t->from_a);if (i==NOBODY||resident_age(i,year)<18) { i=pick_resident(year,0,NOBODY); }
                break;
            }
            case WHENRIVER: { if (!world.land.river) { return 0; } i=n;break; }
            case WHENHIGH: { if (!world.land.high) { return 0; } i=n;break; }
            case WHENLEAD: { if (town.who[n].person.lead>=LEADTIRED) { i=n; } break; }
            case WHENANY: { i=n;break; }
            default: {
                if (g==NULL) { return 0; }
                i=n;
                if (s->when==WHENWIFE&&!house.married) { return 0; }
                if (s->when==WHENMADWIFE&&(!house.married||life.trust>1)) { return 0; }
                if (s->when==WHENKIDS&&!labor.kid_count) { return 0; }
                if (s->when==WHENCREW&&!labor.hired) { return 0; }
                if (s->when==WHENYOURICH&&g->money<bigger(40,town_dollars(160))) { return 0; }
                if (s->when==WHENYOUPOOR&&g->money>bigger(4,town_dollars(14))) { return 0; }
                if (s->when==WHENDRY&&weather.rain[home_area()]>=85) { return 0; }
                if (s->when==WHENWET&&weather.rain[home_area()]<=118) { return 0; }
                if (s->when==WHENWAR&&!draft_war_going()) { return 0; }
                if (s->when==WHENSTRESS&&world.mind.stress<55) { return 0; }
                if (s->when==WHENLIKED&&town.standing<60) { return 0; }
                if (s->when==WHENHATED&&town.standing>25) { return 0; }
                if (s->when==WHENYOUROLD&&farmer_age(year)<56) { return 0; }
            }
        }
    }
    if (i==NOBODY||i<0||resident_age(i,year)<16||world.soul[i].jail) { return 0; }
    if (j==NOBODY) { for (k=0;k<12&&j==NOBODY;k++) { j=pick_resident(year,0,i);if (j!=NOBODY&&(town.who[i].spouse==j||close_kin(i,j)||world.soul[j].jail)) { j=NOBODY; } } }
    if (j==NOBODY) { return 0; }
    t->a=rec_of(i);t->b=rec_of(j);
    if (t->plot<0) { for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&world.plot[n].owner==t->a&&plot_table[plot_kind(n)].shop) { t->plot=n;break; } } }
    if (t->plot<0) { t->plot=home_plot(i); }
    if (t->plot>=0) { t->built=world.plot[t->plot].built;t->was=plot_table[plot_kind(t->plot)].shop?pack_plot(t->plot):0; }
    return 1;
}
/* somebody left or died. Their kids carry on with it, or it's over. Returns 0 when it's over */
int tale_goes_on(struct tale* t) {
    int n,k,*who;
    for (k=0;k<2;k++) {
        who=k?&t->b:&t->a;
        if (spot_of(*who)!=NOBODY) { continue; }
        for (n=0;n<TOWNSPOTS;n++) { if (*who&&town.who[n].used&&resident_age(n,world.now)>=16&&(world.rec[world.soul[n].rec].father==*who||world.rec[world.soul[n].rec].mother==*who)&&world.soul[n].rec!=(k?t->a:t->b)) { break; } }
        if (n==TOWNSPOTS) { return 0; }
        *who=world.soul[n].rec;
    }
    if (t->plot>=0&&(!world.plot[t->plot].used||world.plot[t->plot].built!=t->built)) { return 0; }
    return 1;
}

/* ─── what it does ──────────────────────────────────────────────── */

int number_at(const char* p) { int n=0,minus=0;if (*p=='-'||*p=='+') { minus=*p=='-';p++; } for (;*p>='0'&&*p<='9';p++) { n=n*10+*p-'0'; } return minus?-n:n; }
int is_word(const char* p,const char* word) { for (;*word;word++,p++) { if (*p!=*word) { return 0; } } return *p=='\0'||*p=='|'||*p==' '||*p=='+'||*p=='-'||*p==':'; }
int word_number(const char* p) { for (;*p&&*p!=' '&&*p!='|';p++) { if (*p=='+'||*p=='-') { return number_at(p); } } return 0; }
struct tale* free_tale() { int n;for (n=0;n<TALES;n++) { if (!world.tale[n].used) { return &world.tale[n]; } } return NULL; }

/* one word. g is NULL when you aren't there. Returns 0 for a word nobody knows, so a test can find it */
int tale_does(struct game* g,struct tale* t,const char* p,int cost,int* ans) {
    int n=word_number(p),i=spot_of(t->a),j=spot_of(t->b),you=g!=NULL;
    struct building *plot=t->plot>=0?&world.plot[t->plot]:NULL;
    if (i==NOBODY||j==NOBODY) { return 1; }
    if (is_word(p,"pay")) { if (you&&cost) { pay_town(g,cost,"Things in town"); } }
    else if (is_word(p,"money")) { if (you) { n=n<0?-bigger(1,town_dollars(-n)):bigger(1,town_dollars(n));if (n<0) { n=-smaller(-n,g->money); } g->money+=n;if (n) { book_add("Things in town",n);town_pay(JOBSHOPKEEPERS,-n); } } }
    else if (is_word(p,"harvest")) { if (you) { labor.bonus+=n; } }
    else if (is_word(p,"town")) { if (you) { standing_add(n>0?(n+1)/2:n); } }
    else if (is_word(p,"a")) { if (you) { bond_add(i,n>0?(n+2)/4:(n-2)/4); } }
    else if (is_word(p,"b")) { if (you) { bond_add(j,n>0?(n+2)/4:(n-2)/4); } }
    else if (is_word(p,"calm")) { if (you) { mind_calm(n); } }
    else if (is_word(p,"mood")) { if (you) { life.self.mood=keep_between(life.self.mood+n,0,100); } }
    else if (is_word(p,"trust")) { if (you&&house.married) { life.trust=keep_between(life.trust+n,0,5); } }
    else if (is_word(p,"morale")) { if (you&&labor.hired) { labor.morale=keep_between(labor.morale+n,0,100); } }
    else if (is_word(p,"learn")) { if (you) { mind_learn(keep_between(n,0,SKILLS-1),80); } }
    else if (is_word(p,"hurtyou")) { if (you) { world.mind.hurt=keep_between(world.mind.hurt+bigger(n,10),0,100); } }
    else if (is_word(p,"fightyou")) { if (you) { brawl(TOWNYOU,i); } }
    else if (is_word(p,"horse")) { if (you) { horses_add(n); } }
    else if (is_word(p,"divorce")) { if (you&&house.married) { outcome_more();divorce_talk(g,1,ans); } }
    else if (is_word(p,"near")) { for (n=0;n<NEARS;n++) { if (n!=NEARHOME&&world.near[n].used) { world.near[n].feel[NEARHOME]=keep_between(world.near[n].feel[NEARHOME]+word_number(p),-100,100); } } }
    else if (is_word(p,"ab")) { feel_add(i,j,n);feel_add(j,i,n); }
    else if (is_word(p,"sa")) { world.soul[i].stress=keep_between(world.soul[i].stress+n,0,99); }
    else if (is_word(p,"sb")) { world.soul[j].stress=keep_between(world.soul[j].stress+n,0,99); }
    else if (is_word(p,"cash")) { town.who[i].money=bigger(town.who[i].money+n,0); }
    else if (is_word(p,"cashb")) { town.who[j].money=bigger(town.who[j].money+n,0); }
    else if (is_word(p,"teach")) { learn(i,keep_between(n,0,SKILLS-1),100); }
    else if (is_word(p,"shop")) { if (plot!=NULL) { plot->cash=keep_between(plot->cash+n,-9,90); } }
    else if (is_word(p,"close")) { if (plot!=NULL&&plot_table[plot_kind(t->plot)].shop&&!plot->closed) { shop_fails(t->plot,world.now); } }
    else if (is_word(p,"reopen")) { if (plot!=NULL&&plot->closed&&plot_table[plot_kind(t->plot)].shop) { sell_shop(t->plot,i,world.now); } }
    else if (is_word(p,"sell")) { if (plot!=NULL&&plot->closed&&plot_table[plot_kind(t->plot)].shop) { sell_shop(t->plot,j,world.now); } }
    else if (is_word(p,"share")) { if (you&&plot!=NULL&&plot_table[plot_kind(t->plot)].shop) { plot->yours=1; } }
    else if (is_word(p,"burn")) { if (plot!=NULL) { plots_burn(t->plot,60); } }
    else if (is_word(p,"fix")) { if (plot!=NULL) { fix_up(plot,world.now); } }
    else if (is_word(p,"roof")) { if (plot!=NULL) { plot->shape=keep_between(plot->shape+n,5,100); } }
    else if (is_word(p,"movein")) { if (plot!=NULL&&plot_kind(t->plot)==PLOTHOUSE&&!plot->owner) { plot->owner=t->a; } }
    else if (is_word(p,"wed")) { if (town.who[i].spouse==NOBODY&&town.who[j].spouse==NOBODY&&!close_kin(i,j)&&town.who[i].person.female!=town.who[j].person.female&&resident_age(i,world.now)>=18&&resident_age(j,world.now)>=18) { marry_residents(i,j); } }
    else if (is_word(p,"part")) { if (town.who[i].spouse==j) { town.who[i].spouse=town.who[j].spouse=NOBODY;deed_add(DEEDDIVORCE,t->a,t->b,-1); } }
    else if (is_word(p,"dies")) { resident_dies(i,world.now," didn't make it home."); }
    else if (is_word(p,"leaves")) { town_tell(world.now,GRAY,"@ packed up and left without saying where.",i,NOBODY);resident_gone(i); }
    else if (is_word(p,"hurt")) { hurt_person(i,rand_range(1,WOUNDKINDS-1),bigger(n,25)); }
    else if (is_word(p,"hurtb")) { hurt_person(j,rand_range(1,WOUNDKINDS-1),bigger(n,25)); }
    else if (is_word(p,"jail")) { if (i!=town.mayor) { world.soul[i].jail=world.now+bigger(n,1);soul_memory(i,MEMWRONG,0,-40); } }
    else if (is_word(p,"jailb")) { if (j!=town.mayor) { world.soul[j].jail=world.now+bigger(n,1);soul_memory(j,MEMWRONG,0,-40); } }
    else if (is_word(p,"fight")) { brawl(i,j); }
    else if (is_word(p,"feud")) { start_feud(i,j,world.now);feel_add(i,j,-30);feel_add(j,i,-30); }
    else if (is_word(p,"peace")) { if (town.who[i].foe==j) { town.who[i].foe=town.who[j].foe=NOBODY; } feel_add(i,j,30);feel_add(j,i,30); }
    else if (is_word(p,"pals")) { if (town.who[i].pal==NOBODY&&town.who[j].pal==NOBODY&&town.who[i].foe!=j) { town.who[i].pal=j;town.who[j].pal=i; } feel_add(i,j,30);feel_add(j,i,30); }
    else if (is_word(p,"song")) { write_song(i); }
    else if (is_word(p,"make")) { make_thing(i); }
    else if (is_word(p,"gift")) { n=make_thing(i);if (you) { world.thing[n].owner=RECYOU; } else { world.thing[n].owner=t->b; } }
    else if (is_word(p,"join")) { if (world.soul[j].faith) { world.soul[i].faith=world.soul[j].faith; } }
    else if (is_word(p,"quitchurch")) { world.soul[i].faith=0; }
    else if (is_word(p,"beast")) { new_beast(world.now,-1); }
    else if (is_word(p,"bridge")) { int at=bridge_down();if (n>0) { if (at>=0) { build_bridge(at,world.now,j); } } else { for (at=0;at<BRIDGES;at++) { world.land.bridge[at].shape=keep_between(world.land.bridge[at].shape+n,0,100); } } }
    else if (is_word(p,"lead")) { town.who[i].person.lead=keep_between(town.who[i].person.lead+n,0,100); }
    else if (is_word(p,"leadb")) { town.who[j].person.lead=keep_between(town.who[j].person.lead+n,0,100); }
    else if (is_word(p,"mayor")) { if (town.mayor!=TOWNYOU) { town.mayor=i; } }
    else if (is_word(p,"did")) { for (;*p&&*p!=':';p++) { } n=find_tale_line(p+1);if (n<0) { return 0; } deed_add(DEEDTALE,t->a,t->b,n); }
    else { return 0; }
    return 1;
}
/* the whole list. The next step, if there's one, goes in t. Returns 0 when the story's over */
int tale_effects(struct game* g,struct tale* t,const char* p,int cost,int* ans) {
    int next=-1,wait=1,n,count;
    for (;*p&&*p!='|';) {
        if (*p==' ') { p++;continue; }
        if (*p=='>') {
            /* ">ONE,TWO:3" is either of them, in 3 years */
            const char* q;
            for (q=p+1,count=1;*q&&*q!=':'&&*q!=' '&&*q!='|';q++) { count+=*q==','; }
            wait=*q==':'?number_at(q+1):1;n=rand_range(1,count);
            for (q=p+1;n>1;q++) { n-=*q==','; }
            next=find_step(q);if (next<0) { print_text("NO STEP "); }
        } else if (!tale_does(g,t,p,cost,ans)) { print_text("NO WORD ");print_text(p);print_text("\n"); }
        while (*p&&*p!=' '&&*p!='|') { p++; }
    }
    if (next<0||!t->used) { mem_set(t,0,sizeof(*t));return 0; }
    t->used=next+1;t->due=world.now+wait;
    return 1;
}

/* ─── showing it ────────────────────────────────────────────────── */

int tale_luck=-1;                /* a test can set it to 0 or 1 */
const char* tale_letters="fswcgdtkme"; /* the skills, in order */
int tale_odds(const char* field,int* skill) {
    int n=number_at(field),k;
    for (;*field>='0'&&*field<='9';field++) { }
    for (*skill=-1,k=0;k<SKILLS;k++) { if (*field==tale_letters[k]) { *skill=k; } }
    return *skill<0?n:keep_between(n-15+world.mind.skill[*skill]*3,5,95);
}
/* "Buy it $8" costs what 8 dollars in 1800 is now. Returns how much */
int tale_label(char* out,const char* pick,const struct tale* t) {
    int cost=0,skill,at;
    char raw[200];
    raw[0]='\0';tale_story(raw,pick,t);
    for (at=0;raw[at];at++) {
        if (raw[at]!='$') { text_add_char(out,raw[at]);continue; }
        cost=bigger(1,town_dollars(number_at(raw+at+1)));text_add(out,"$");text_add_int(out,cost);while (raw[at+1]>='0'&&raw[at+1]<='9') { at++; }
    }
    if (tale_fields(pick)>=6) { text_add(out," (");text_add_int(out,tale_odds(tale_field(pick,1),&skill));text_add(out,"%)"); }
    return cost;
}
int has_word(const char* p,const char* word,int sign) { for (;*p&&*p!='|';p++) { if (is_word(p,word)) { return !sign||word_number(p)*sign>0; } while (*p&&*p!='|'&&*p!=' ') { p++; } if (*p!=' ') { return 0; } } return 0; }
/* what a list of words does, for people */
void tale_notes(const struct tale* t,const char* p,int on) {
    const char *a=add_first(t->a),*b=add_first(t->b);
    char x[200];
    int n;
    for (n=0;n<2;n++) {
        x[0]='\0';text_add(x,n?b:a);
        if (has_word(p,n?"b":"a",1)) { text_add(x," likes you more.");outcome_note(x,GREEN); } else if (has_word(p,n?"b":"a",-1)) { text_add(x," likes you less.");outcome_note(x,RED); }
    }
    x[0]='\0';text_add(x,a);text_add(x," and ");text_add(x,b);
    if (has_word(p,"wed",0)&&spot_of(t->a)!=NOBODY&&town.who[spot_of(t->a)].spouse!=NOBODY&&town.who[spot_of(t->a)].spouse==spot_of(t->b)) { text_add(x," are married.");outcome_note(x,GOLD); }
    else if (has_word(p,"part",0)) { text_add(x," are divorced.");outcome_note(x,ORANGE); }
    else if (has_word(p,"feud",0)||has_word(p,"ab",-1)) { text_add(x," get on worse now.");outcome_note(x,ORANGE); }
    else if (has_word(p,"ab",1)||has_word(p,"peace",0)||has_word(p,"pals",0)) { text_add(x," get on better now.");outcome_note(x,GREEN); }
    if (has_word(p,"near",0)) { outcome_note(has_word(p,"near",1)?"The other towns like yours more.":"The other towns like yours less.",has_word(p,"near",1)?GREEN:RED); }
    if (has_word(p,"did",0)) { outcome_note("It's in the town's book now.",CYAN); }
    if (on) { outcome_note("This isn't over.",YELLOW); }
}
/* what happened the last time, for when it's been a few years. how is the pick times 3 plus how it went, and one more, or 0 when you weren't in it */
void tale_before(const struct tale* t) {
    const struct tale_step* s;
    int how=t->how-1;
    event_before[0]='\0';
    if (!t->last) { return; }
    s=tale_step_at(t->last-1);
    copy_string(event_before,"Before this, \"");names_said=3;tale_story(event_before,s->title,t);text_add(event_before,"\": ");names_said=0;
    if (how<0) { tale_story(event_before,s->text,t); }
    else { tale_story(event_before,tale_field(s->pick[how/3],how%3==2?1:how%3?2:4),t); }
}
/* one step, with you in it. Returns 1 when it goes on */
int tale_ask(struct game* g,struct tale* t,int* ans) {
    const struct tale_step *s=tale_step_at(t->used-1);
    struct event_info e;
    char text[TALETEXT],title[90],label[TALEPICKS][200],line[TALETEXT];
    const char* options[TALEPICKS];
    struct tale was;
    int cost[TALEPICKS],count,n,pick,win=2,skill,on,i=spot_of(t->a),j=spot_of(t->b);
    tale_before(t);text[0]=title[0]='\0';names_said=0;tale_story(text,s->text,t);names_said=3;tale_story(title,s->title,t);
    for (count=0;count<TALEPICKS&&s->pick[count]!=NULL;count++) { label[count][0]='\0';cost[count]=tale_label(label[count],s->pick[count],t);options[count]=label[count]; }
    if (!count) { mem_set(t,0,sizeof(*t));return 0; }
    town_event(&e,title,count==1?CYAN:GOLD);scene_now=s->scene;
    if (name_part(s->text,'@')&&i!=NOBODY) { event_faces[0]=&town.who[i].person;event_names[0]=first_name(i);if (name_part(s->text,'#')&&j!=NOBODY) { event_faces[1]=&town.who[j].person;event_names[1]=first_name(j); } }
    pick=show_event(&e,text,count==1?option_ok:options,count,ans)-1;
    event_faces[0]=event_faces[1]=NULL;scene_now=NULL;event_before[0]='\0';
    if (cost[pick]&&cant_pay(g,cost[pick])) { mem_set(t,0,sizeof(*t));return 0; }
    n=tale_fields(s->pick[pick]);line[0]='\0';
    if (n>=6) { win=rand_range(1,100)<=tale_odds(tale_field(s->pick[pick],1),&skill);if (tale_luck>=0) { win=tale_luck; } if (skill>=0) { mind_learn(skill,40); } }
    tale_story(line,tale_field(s->pick[pick],win==2?1:win?2:4),t);
    if (line[0]) {
        /* the History and the news say what it's about too */
        history_tell(line);
        if (my_strlen(title)+my_strlen(line)<HISTORYLEN-4) { char whole[HISTORYLEN];copy_string(whole,title);text_add(whole,": ");text_add(whole,line);history_add_year(history_year,win==1?GREEN:win==0?ORANGE:CYAN,whole); }
        else { history_add_year(history_year,win==1?GREEN:win==0?ORANGE:CYAN,line); }
    }
    was=*t;on=tale_effects(g,t,tale_field(s->pick[pick],win==2?2:win?3:5),cost[pick],ans);
    if (on) { t->last=was.used;t->how=pick*3+win+1; }
    tale_notes(&was,tale_field(s->pick[pick],win==2?2:win?3:5),on);
    return on;
}
/* one step without you. They pick for themselves, and nobody asks who paid */
int tale_alone(struct tale* t) {
    const struct tale_step *s=tale_step_at(t->used-1);
    int count=0,pick,win,ans=1,n;
    while (count<TALEPICKS&&s->pick[count]!=NULL) { count++; }
    if (!count) { mem_set(t,0,sizeof(*t));return 0; }
    /* it's something to talk about, and that helps */
    if (spot_of(t->a)!=NOBODY) { world.soul[spot_of(t->a)].stress=bigger(world.soul[spot_of(t->a)].stress-15,0); }
    if (spot_of(t->b)!=NOBODY) { world.soul[spot_of(t->b)].stress=bigger(world.soul[spot_of(t->b)].stress-15,0); }
    pick=rand_range(0,count-1);win=tale_luck>=0?tale_luck:rand_range(0,1);
    n=t->used;
    if (!tale_effects(NULL,t,tale_field(s->pick[pick],tale_fields(s->pick[pick])<6?2:win?3:5),0,&ans)) { return 0; }
    t->last=n;t->how=0;
    return 1;
}
void tale_begins(struct tale* t,const struct tale* made,int step,int wait) { *t=*made;t->used=step+1;t->began=world.now;t->due=world.now+wait;world.told[step]=world.now; }
/* finds one that fits how things are now, one that hasn't been told for the longest time. most is WHENFARM for town ones only */
int tale_new(const struct game* g,struct tale* made,int most) {
    int tries,n,best=-1;
    struct tale t;
    for (tries=0;tries<60;tries++) {
        const struct tale_step *s;
        n=rand_range(0,tale_count()-1);s=tale_step_at(n);
        if (s->when==WHENNEVER||s->when>=most||(world.told[n]&&world.now-world.told[n]<30)||(best>=0&&world.told[n]>=world.told[best])) { continue; }
        mem_set(&t,0,sizeof(t));t.plot=-1;t.seed=rand_range(0,99999);
        if (!tale_cast(s,&t,g)) { continue; }
        best=n;*made=t;if (!world.told[n]&&tries>=6) { break; }
    }
    return best;
}
/* every deed comes through here. Some of them have consequences */
void tale_hook(int kind,int a,int b,int thing) {
    int n,k,count=0,list[16];
    struct tale *t=free_tale(),made;
    int i=spot_of(a);
    /* the hungry winter happened to everybody, whoever got found out is already gone, and a word belongs to the whole family */
    if (kind>=DEEDIDEA&&(a==0||kind==DEEDFOUNDOUT)) { n=i;i=pick_resident(world.now,0,spot_of(b));if (i==n) { i=NOBODY; } }
    if (kind==DEEDWORD&&i==NOBODY) { for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].family==world.rec[a].family&&resident_age(n,world.now)>=18) { i=n; } } }
    if (kind>=DEEDIDEA&&i!=NOBODY) { a=rec_of(i); }
    /* while you live here there are only a few going at a time, so you can keep up */
    if (!watching&&history_year>=1800&&farmer_age(history_year)>=18) { for (n=0;n<TALES;n++) { if (world.tale[n].used) { count++; } } if (count>=3) { return; } count=0; }
    if (kind==DEEDTALE||t==NULL||i==NOBODY||resident_age(i,world.now)<18||world.soul[i].jail||rand_range(1,100)>35) { return; }
    for (n=0;n<tale_count()&&count<16;n++) { if (tale_step_at(n)->when==WHENDEED+kind&&(!world.told[n]||world.now-world.told[n]>=15)) { list[count++]=n; } }
    if (!count) { return; }
    mem_set(&made,0,sizeof(made));made.plot=-1;made.seed=rand_range(0,99999);made.a=a;made.b=b;made.kind=kind;made.from_a=a;made.from_b=b;made.thing=thing;made.year=world.now;
    if (spot_of(b)==NOBODY) { for (k=0;k<12;k++) { n=pick_resident(world.now,0,i);if (n!=NOBODY&&town.who[i].spouse!=n&&!close_kin(i,n)) { made.b=rec_of(n);break; } } if (k==12) { return; } }
    for (k=0;k<PLOTS;k++) { if (world.plot[k].used&&plot_table[plot_kind(k)].shop&&(world.plot[k].owner==a||world.plot[k].ran==a)) { made.plot=k; } }
    if (made.plot<0) { made.plot=home_plot(i); }
    if (made.plot>=0) { made.built=world.plot[made.plot].built;made.was=plot_table[plot_kind(made.plot)].shop?pack_plot(made.plot):0; }
    tale_begins(t,&made,list[rand_range(0,count-1)],rand_range(1,3));
}

/* before you came, and while you're a kid, they don't wait for you. rest: only the ones that are late */
void tales_alone(int year,int rest) {
    struct tale made,*t;
    int n,k;
    for (n=0;n<TALES;n++) {
        t=&world.tale[n];
        if (!t->used||t->due>year-rest) { continue; }
        for (k=0;k<6&&t->used&&t->due<=year-rest;k++) { if (!tale_goes_on(t)) { mem_set(t,0,sizeof(*t));break; } if (!tale_alone(t)) { break; } }
    }
    if (rest||rand_range(1,100)>60) { return; }
    t=free_tale();if (t==NULL) { return; }
    n=tale_new(NULL,&made,WHENFARM);
    if (n>=0) { tale_begins(t,&made,n,0); }
}
/* what kind of thing gets to ask you something this year. A story you're in the middle of comes first */
void turn_roll() {
    int n,roll=rand_range(1,100);
    turn_events=0;
    turn_kind=roll<=35?TURNTOWN:roll<=60?TURNTALE:roll<=82?TURNFAMILY:TURNFARM;
    for (n=0;n<TALES;n++) { if (world.tale[n].used&&world.tale[n].due<=history_year) { turn_kind=TURNTALE; } }
}
/* one step of a story, and any more of it that happens right away */
void tale_run(struct game* g,struct tale* t,int* ans) {
    int n;
    for (n=0;n<6&&t->used&&t->due<=g->year;n++) {
        if (n) { outcome_more(); }
        if (!tale_ask(g,t,ans)) { break; }
        if (t->used&&t->due<=g->year&&!tale_goes_on(t)) { mem_set(t,0,sizeof(*t)); }
    }
    outcome_show(ans);
}
/* the one that's been waiting longest, or a new one when none are going. One a year. Returns how many you had to decide about */
int tales_year(struct game* g,int* ans) {
    struct tale made,*t;
    int n,at=-1,going=0;
    if (farmer_age(g->year)<18) { tales_alone(g->year,0);return 0; }
    world.now=g->year;
    for (n=0;n<TALES;n++) {
        t=&world.tale[n];
        if (!t->used) { continue; }
        if (t->due<=g->year&&!tale_goes_on(t)) { mem_set(t,0,sizeof(*t));continue; }
        going++;
        if (t->due<=g->year&&(at<0||t->due<world.tale[at].due)) { at=n; }
    }
    if (at>=0) {
        if (!turn_open(TURNTALE)) { tales_alone(g->year,6);return 0; }
        tale_run(g,&world.tale[at],ans);return 1;
    }
    if (going>=2||!turn_open(TURNTALE)||(t=free_tale())==NULL) { return 0; }
    n=tale_new(g,&made,WHENDEED);if (n<0) { return 0; }
    tale_begins(t,&made,n,0);tale_run(g,t,ans);
    return 1;
}
int tales_fine() {
    int n;
    for (n=0;n<TALES;n++) { const struct tale *t=&world.tale[n];if (!in_range(t->used,tale_count()+1)||!in_range(t->a,RECORDS)||!in_range(t->b,RECORDS)||!in_range(t->from_a,RECORDS)||!in_range(t->from_b,RECORDS)||!in_range(t->kind,DEEDKINDS)||t->plot<-1||t->plot>=PLOTS||t->seed<0) { return 0; } }
    return tale_count()<=TALEMOST;
}

#endif
