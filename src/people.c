#ifndef PEOPLE
#define PEOPLE

#include "economy.c"

/* People: how they look and what they're like, their genes, who lives in town, and who works for you */

/* ═══ who works on your farms ═══════════════════════════════════════════ */

/*
The people who work your farms. Slavery is against the law where your farm is, so everyone who works here gets paid.

- You cover two of the four jobs on your first farm. A Mechanical Reaper and a Steam Tractor each do one job on every farm.
- The going wage follows how well the town's farmhands are doing. When fewer of them are around, the rival farms
  shrink, crops sell for more, and the hands who are left want more.
- You pick what you pay: less than the going wage, the going wage, or more. Pay less and the crew gets fed up. Pay more
  and they work harder.
- Morale goes from 0 to 100. When it's low, hands threaten to leave and the farms get less out of them.
- School and chores follow each child's plan. Chores can start at 5 and children can work full-time from 16.
- labor.c moves hands in and out of town every year and has all the events. tabs.c has the Workers screen.

Overhead keeps the old $1 per extra farm. Wages use only the actual paid crew.
*/

#define HANDSAFARM 4
#define OWNERWORK 20 /* a young farmer's work in tenths, across all farms */
#define CREWCAP 12 /* kids and hired hands share the same table */
#define HANDNAMES 26
#define HANDIDS (HANDNAMES*26)
#define BASEWAGE 250      /* hundredths of a dollar a hand gets a year, at 1800 prices */
#define PAYSTEPS 5
#define PAYGOING 2        /* pay_steps[PAYGOING] is the going wage */
#define MAXKIDS CREWCAP
#define KIDNAMES 136
#define KIDTRAITS 9
#define FARMERTRAITS 6
#define LABORYEARS GAMEYEARS
#define LABORPULLS 9
#define KIDCOST 100       /* hundredths of a dollar a kid costs a year, at 1800 prices */
#define TUITION 6         /* dollars a year of college, at 1800 prices */

#define KIDHOME 0
#define KIDGONE 1
#define KIDCOLLEGE 2
#define KIDWAR 3 /* in the army until the war's over */

#define TRAITHARD 0
#define TRAITLAZY 1
#define TRAITCLEVER 2
#define TRAITRESTLESS 3
#define TRAITHOMEBODY 4
#define TRAITSTRONG 5
#define TRAITBOOKISH 6
#define TRAITMISCHIEF 7
#define TRAITCHARMING 8

#define FARMERKIND 0
#define FARMERSTERN 1
#define FARMERTHRIFTY 2
#define FARMERJOLLY 3
#define FARMERSTUBBORN 4
#define FARMERPIOUS 5

/* why hands came to town or left it this year */
#define PULLEUROPE 0
#define PULLSLAVESTATES 1
#define PULLESCAPE 2
#define PULLFREED 3
#define PULLSOLDIERS 4
#define PULLWEST 5
#define PULLGOLD 6
#define PULLRAILROAD 7
#define PULLDUST 8

const int pay_steps[PAYSTEPS]={ 70,85,100,115,130 };

const char* kid_names[KIDNAMES]={
    "Ezekiel","Mabel","Jebediah","Clementine","Horace","Prudence","Thaddeus","Hattie","Amos","Mehitabel",
    "Obadiah","Lavinia","Cyrus","Euphemia","Rufus","Temperance","Elias","Philomena","Silas","Dorcas",
    "Hiram","Lucinda","Abner","Zillah","Moses","Adelaide","Enoch","Hepzibah","Jasper","Mirabel",
    "Ambrose","Tabitha","Gideon","Ophelia","Lemuel","Winifred","Barnabas","Cordelia","Ichabod","Florence",
    "Karl","Lena","Franz","Emma","Fritz","Hilda","Otto","Ilse","Hans","Heidi","Gustav","Frieda",
    "Josef","Ida","Johann","Mathilde","Kurt","Elise","Ludwig","Marta","Georg","Minna","Emil","Alma",
    "Patrick","Brigid","Sean","Kathleen","Daniel","Nora","Donal","Molly","Owen","Eileen","Liam","Mary",
    "Cormac","Rose","Brendan","Una","Hugh","Anne","Michael","Jane","Rory","Agnes","Brian","Moira",
    "Louis","Marie","Emile","Adele","Paul","Jeanne","Jean","Claire","Jules","Lucie","Henri","Yvonne",
    "Pierre","Colette","Albert","Elise","Rene","Suzanne","Antoine","Odette","Marcel","Louise","Luc","Agathe",
    "Jan","Zofia","Stefan","Wanda","Pawel","Halina","Piotr","Irena","Adam","Ewa","Tomasz","Maria",
    "Karol","Helena","Witold","Julia","Roman","Danuta","Leon","Olga","Antoni","Lucyna","Henryk","Jadwiga"
};

struct kid_trait {
    const char* name;
    int work;         /* tenths of a hand more or less, once they're old enough to help */
    int leave;        /* percent a year they leave home once they're 16 */
    const char* about;
};

const struct kid_trait kid_traits[KIDTRAITS]={
    { "Hard-working",3,10,"Works more than most" },
    { "Lazy",-3,10,"Naps in the hayloft" },
    { "Clever",0,12,"Finds better ways to do things. Farms make 2% more" },
    { "Restless",0,30,"Wants to see the world" },
    { "Homebody",0,3,"Never wants to leave home" },
    { "Strong",4,10,"Carries a calf over the fence" },
    { "Bookish",-1,12,"Reads the almanac for fun" },
    { "Mischievous",0,12,"Always up to something" },
    { "Charming",0,12,"The workers like working with them" }
};

struct farmer_trait {
    const char* name;
    int morale;       /* added to what the crew's morale heads for */
    int work;         /* percent more or less the farms get done */
    const char* about;
};

const struct farmer_trait farmer_traits[FARMERTRAITS]={
    { "Kindly",6,0,"The workers like you, so morale is higher." },
    { "Stern",-4,3,"The workers work harder, but they like you less." },
    { "Thrifty",-2,0,"Your kids cost a quarter less, but the workers think you're cheap." },
    { "Jolly",4,0,"Everybody likes a good joke. Morale is higher and parties cost less." },
    { "Stubborn",-1,0,"When the workers make demands and you say no, fewer of them walk off." },
    { "Pious",5,-2,"Nobody works on Sundays. A little less gets done, but morale is higher." }
};

const char* pull_names[LABORPULLS]={
    "Newcomers from Europe","Families leaving the slave states","People escaping slavery","Freed people looking for work",
    "Soldiers back from the war","Free land out west","Gold out west","Railroad jobs","Families blown off the Plains"
};

/* Keep the last shared story with the person, even if the roster shifts. */
#define MEMNONE 0
#define MEMVISIT 1
#define MEMPLAN 2
#define MEMDOCTOR 3
#define MEMREST 4
#define MEMCAKE 5
#define MEMCHICKENS 6
#define MEMSONG 7
#define MEMFAIR 8
#define MEMSTAY 9
#define MEMCOLLEGE 10
#define MEMBEDSIDE 11
#define MEMCOURT 12
#define MEMOBJECT 13
#define MEMCOUNT 14
struct friendship { int bond,memory,year; };

void remember(struct friendship* f,int year,int memory,int change) {
    f->bond=keep_between(f->bond+change,0,5);
    f->year=year;f->memory=memory;
}

/* ═══ what people are like ══════════════════════════════════════════════ */

/*
What people are like. Everybody has a few traits, and each one is a little picture you can hover over to read what it does.
- The main one goes with who they are: kid_traits for your kids, hand_traits for workers, farmer_traits for you.
- Everybody also has two quirks from quirk_table. Quirks work the same for everybody: some help the harvest, some cheer
  the crew up, and some make people likelier to stay or go. Kids get one of theirs from a parent.
- Sleep apnea isn't picked. It comes from the things people are born with, in people.c.
Nothing here is just for show. If a trait does something, its box says how much.
*/

#define ICONSUN 0
#define ICONLEAF 1
#define ICONHAMMER 2
#define ICONNOTE 3
#define ICONSMILE 4
#define ICONPOT 5
#define ICONDOVE 6
#define ICONCLOUD 7
#define ICONCRACK 8
#define ICONQUESTION 9
#define ICONSHIELD 10
#define ICONBOOT 11
#define ICONSTAR 12
#define ICONARM 13
#define ICONZZZ 14
#define ICONCANDLE 15
#define ICONCOMPASS 16
#define ICONHOUSE 17
#define ICONWEIGHT 18
#define ICONBOOK 19
#define ICONIMP 20
#define ICONFLOWER 21
#define ICONARROW 22
#define ICONPEOPLE 23
#define ICONANCHOR 24
#define ICONHEART 25
#define ICONFROWN 26
#define ICONCOIN 27
#define ICONROCK 28
#define ICONCROSS 29
#define ICONMOON 30
#define ICONFLAME 31
#define ICONBUBBLE 32
#define ICONMUSCLE 33
#define ICONFEATHER 34
#define ICONGLASS 35
#define ICONHAND 36
#define ICONSHORT 37
#define ICONEAR 38
#define ICONSPECS 39
#define ICONCANE 40
#define ICONLUNGS 41
#define ICONDROP 42
#define ICONBOLT 43
#define ICONLEAFLESS 44
#define ICONFACE 45
#define ICONCOUNT 46

/* 8x8, one byte a row */
const unsigned char trait_icons[ICONCOUNT][8]={
    /* sun */ { 153,60,126,255,255,126,60,153 },
    /* leaf */ { 7,31,61,123,118,108,88,128 },
    /* hammer */ { 126,126,126,24,24,24,24,24 },
    /* note */ { 31,17,17,17,17,119,255,102 },
    /* smile */ { 60,66,165,129,165,153,66,60 },
    /* pot */ { 36,18,255,126,126,126,126,60 },
    /* dove */ { 192,226,247,126,62,28,40,0 },
    /* cloud */ { 0,56,124,255,255,36,72,18 },
    /* crack */ { 126,153,137,153,177,145,137,126 },
    /* question */ { 60,102,6,12,24,24,0,24 },
    /* shield */ { 255,255,219,129,219,126,60,24 },
    /* boot */ { 120,120,120,120,124,126,127,99 },
    /* star */ { 24,24,255,126,60,126,102,129 },
    /* arm */ { 0,96,112,24,62,127,126,60 },
    /* zzz */ { 248,16,32,71,242,4,15,0 },
    /* candle */ { 16,48,48,16,60,60,60,126 },
    /* compass */ { 60,74,153,185,157,153,82,60 },
    /* house */ { 24,60,126,255,126,102,102,102 },
    /* weight */ { 0,66,195,255,255,195,66,0 },
    /* book */ { 0,231,153,153,153,153,231,24 },
    /* imp */ { 129,195,126,189,153,255,189,66 },
    /* flower */ { 36,126,102,60,126,36,24,24 },
    /* arrow */ { 24,60,126,255,24,24,24,24 },
    /* people */ { 102,102,0,255,255,255,102,102 },
    /* anchor */ { 24,36,24,126,24,153,219,126 },
    /* heart */ { 102,255,255,255,126,60,24,0 },
    /* frown */ { 195,102,0,36,0,60,66,0 },
    /* coin */ { 60,90,189,161,189,133,124,60 },
    /* rock */ { 0,28,62,126,127,255,255,126 },
    /* cross */ { 24,24,126,126,24,24,24,24 },
    /* moon */ { 28,48,96,96,97,51,30,0 },
    /* flame */ { 8,24,56,60,126,110,70,60 },
    /* bubble */ { 126,129,169,129,126,48,32,0 },
    /* arm */ { 96,112,48,48,54,127,126,60 },
    /* feather */ { 3,14,30,60,56,80,64,128 },
    /* hourglass */ { 255,126,60,24,24,60,126,255 },
    /* hand */ { 84,84,85,253,255,126,60,60 },
    /* short */ { 0,0,24,24,126,24,36,255 },
    /* ear */ { 60,66,90,74,18,36,40,16 },
    /* glasses */ { 0,0,102,153,255,153,102,0 },
    /* cane */ { 56,68,68,4,4,4,4,4 },
    /* lungs */ { 24,24,90,219,219,219,195,129 },
    /* drop */ { 16,16,56,124,254,254,124,56 },
    /* bolt */ { 14,28,56,126,28,24,48,64 },
    /* bare tree */ { 145,82,52,24,24,24,24,60 },
    /* eye patch */ { 60,66,255,241,241,129,90,60 }
};

#define QUIRKCOUNT 13
#define QUIRKSEACH 2
#define NOQUIRK -1

struct quirk {
    const char* name;
    int icon;
    unsigned int color;
    int harvest;      /* percent of a full harvest more or less */
    int morale;       /* added to what the crew's morale heads for */
    int leave;        /* 1 leaves twice as easily, -1 half as easily */
    const char* about;
};

const struct quirk quirk_table[QUIRKCOUNT]={
    { "Early riser",ICONSUN,YELLOW,1,0,0,"Up before the rooster." },
    { "Green thumb",ICONLEAF,GREEN,2,0,0,"Everything they plant comes up." },
    { "Handy",ICONHAMMER,GRAY,1,0,0,"Fixes the fence before anybody asks." },
    { "Singer",ICONNOTE,CYAN,0,2,0,"Sings while they hoe." },
    { "Joker",ICONSMILE,YELLOW,0,3,0,"Knows every joke about a cow." },
    { "Good cook",ICONPOT,ORANGE,0,2,0,"Their stew keeps everyone going." },
    { "Peacemaker",ICONDOVE,WHITE,0,3,0,"Talks people out of fights." },
    { "Grump",ICONCLOUD,GRAY,0,-3,0,"Complains about the weather, even when it is nice." },
    { "Clumsy",ICONCRACK,ORANGE,-1,0,0,"Breaks a hoe handle every spring." },
    { "Forgetful",ICONQUESTION,MAGENTA,-1,0,0,"Leaves the gate open." },
    { "Loyal",ICONSHIELD,GOLD,0,0,-1,"Sticks around when others leave." },
    { "Footloose",ICONBOOT,BROWN,0,0,1,"Always looking down the road." },
    { "Brave",ICONSTAR,GOLD,1,1,0,"Chased a wolf off with a broom." }
};

/* ─── being sick, and how people feel ───────────────────────────── */

#define ILLNESSES 17
#define ILLLEAD 16
#define ILLPICKS 7     /* the ones anybody can get any year. The rest need a reason */
#define ILLSHOT 9
struct illness {
    const char* name;
    int left;          /* percent of their work they still do */
    int years;         /* harvests it lasts */
    int odds;          /* out of 100 people who get sick */
    const char* about;
};
const struct illness illness_table[ILLNESSES]={
    { "A bad cold",80,1,26,"Sneezing all over the corn." },
    { "The ague",50,1,24,"Chills and fever from the swamp. Half the county has it." },
    { "A bad back",60,2,16,"They can walk, but not lift." },
    { "A broken arm",30,1,12,"It healed crooked last time." },
    { "Milk sickness",20,1,6,"A cow ate the wrong weeds." },
    { "Rheumatism",70,3,8,"Their knees know when it's going to rain." },
    { "Consumption",45,3,8,"A cough that won't quit. The doctor says to try the mountains." },
    { "Cholera",30,1,0,"Bad water. Half the town has it." },
    { "The flu",35,1,0,"Everybody's wearing a mask and nobody's shaking hands." },
    { "Shot",20,2,0,"The doctor got most of it out." },
    { "Smallpox",10,1,0,"Itching, and not allowed to." },
    { "The measles",45,1,0,"More dots than person." },
    { "Scarlet fever",35,1,0,"Red all over and mad about it." },
    { "Typhoid",25,1,0,"Somebody's well was too close to somebody's outhouse." },
    { "The strangles",30,1,0,"A sore throat that means it." },
    { "The hiccups",85,1,0,"Nine weeks now. They've tried everything, including the pond." },
    { "Lead colic",45,2,0,"A bellyache, shaky hands and a blue line on the gums. It's in the water." }
};

#define MOODLOW 30     /* under this they do less and think about leaving */
#define MOODAWFUL 14   /* and under this it can get dangerous */
#define MOODHIGH 75    /* over this they do more */
const char* feeling(int mood) {
    return mood<MOODAWFUL?"Furious":mood<MOODLOW?"Unhappy":mood<50?"Grumbling":mood<MOODHIGH?"Content":"Happy";
}

/* two different quirks. The first can come from a parent */
void pick_quirks(int* quirks,int first) {
    quirks[0]=(first!=NOQUIRK)?first:rand_range(0,QUIRKCOUNT-1);
    quirks[1]=(quirks[0]+rand_range(1,QUIRKCOUNT-1))%QUIRKCOUNT;
}

/* "+2% harvest. -3 morale." Nothing when both are 0 */
void text_add_effects(char* text,int harvest,int morale) {
    if (harvest) { text_add(text," ");text_add(text,harvest>0?"+":"");text_add_int(text,harvest);text_add(text,"% harvest."); }
    if (morale) { text_add(text," ");text_add(text,morale>0?"+":"");text_add_int(text,morale);text_add(text," crew morale."); }
}

/* what a quirk's box says */
void quirk_text(char* text,int quirk) {
    const struct quirk *info=&quirk_table[quirk];
    text[0]='\0';
    text_add(text,info->about);
    text_add_effects(text,info->harvest,info->morale);
    if (info->leave>0) { text_add(text," Twice as likely to leave."); }
    if (info->leave<0) { text_add(text," Half as likely to leave."); }
}

/* ═══ faces, families and genes ═════════════════════════════════════════ */

/* A playable approximation, not a medical model. Each side has one copy of
   each feature. The two low bits keep one ABO allele together. The other
   markers assort separately. No inherited state goes to the UI as text. */
#define RHBIT 4
#define WAXBIT 8
#define REDHAIR 16
#define CURL 32
#define FRECKLE 64
#define DIMPLE 128
#define EYES 8
#define HAIR 11
#define HEIGHT 14
#define SKIN 17
#define REST 20
#define MASK23 8388607
#define LOCALS 3
#define NOPERSON -1
#define LOCALFAMILY 0
#define GERMAN 1
#define IRISH 2
#define FRENCH 3
#define OJIBWE 4
#define LAKOTA 5
#define NORDIC 6      /* the last three only live in town. See people.c */
#define SLAVIC 7
#define BLACKFAMILY 8
#define FAMILIES 9
int is_native(int origin) { return origin==OJIBWE||origin==LAKOTA; }
int french_territory(void);
int near_chicago(int year);

/* ═══ who lives in town by where they're from ═══════════════════════════ */

/*
Whose families live in town, out of every 1000 people, back to 1750. Newcomers come in waves and every game's waves are
different sizes, so the town can start out speaking French and end up speaking German, or never change at all.
Anybody new you meet gets picked from this.
*/

#define PEOPLESTART 1750
#define PEOPLEYEARS (GAMEYEARS+50)
#define KINDENGLISH 0   /* the first four are the same as where a person's family is from */
#define KINDNATIVE 4
#define KINDBLACK 5
#define KINDNORDIC 6
#define KINDEAST 7
#define KINDS 8

const char* kind_names[KINDS]={ "English","German","Irish","French","Indian","Black","Swedish & Norwegian","Polish & Czech" };
const unsigned int kind_colors[KINDS]={ COLRGB(90,150,240),COLRGB(240,200,70),COLRGB(80,200,110),COLRGB(200,110,220),COLRGB(190,120,70),COLRGB(140,140,150),COLRGB(120,220,230),COLRGB(235,110,90) };
const char* kind_talk[KINDS]={
    "English now. The preacher says hello to everybody twice.","German now. The bakery got a lot better.","with a brogue now. The fiddler has work every night.",
    "French now. Supper takes three hours.","Ojibwe and Lakota more than anything else.","the way they did in Kentucky and Virginia. The church choir doubled.",
    "Swedish and Norwegian now. There's fish in everything.","Polish and Czech now. Somebody brought an accordion."
};

struct peoples {
    int share[KINDS];
    int wave[KINDS];      /* percent of the usual number who come, different every game */
    int top;
    short past[KINDS][PEOPLEYEARS];
};
struct peoples peoples;

/* how many of the newcomers in a year are from where, before the game's own luck */
int kind_wave(int kind,int year) {
    switch (kind) {
        case KINDENGLISH: { return year<1790?22:year<1850?50:28; }
        case 1: { return year<1800?6:year<1830?14:year<1895?46:16; }
        case 2: { return year<1820?6:year<1844?16:year<1870?44:12; }
        case 3: { return year<1765?40:year<1810?12:4; }
        case KINDNATIVE: { return year<1790?12:2; }
        case KINDBLACK: { return year<1860?4:year<1910?9:20; }
        case KINDNORDIC: { return year<1850?0:year<1910?26:8; }
        default: { return year<1870?0:year<1915?30:10; }
    }
}

int top_kind() {
    int n,top=0;
    for (n=1;n<KINDS;n++) { if (peoples.share[n]>peoples.share[top]) { top=n; } }
    return top;
}

void peoples_start() {
    int n,sum=0,french=french_territory()||rand_range(1,100)<=35;
    mem_set(&peoples,0,sizeof(peoples));
    peoples.share[KINDNATIVE]=rand_range(300,460);
    peoples.share[3]=french?rand_range(260,420):rand_range(20,90);
    peoples.share[1]=rand_range(20,90);peoples.share[2]=rand_range(10,50);peoples.share[KINDBLACK]=rand_range(10,30);
    for (n=1;n<KINDS;n++) { sum+=peoples.share[n]; }
    peoples.share[KINDENGLISH]=1000-sum;
    for (n=0;n<KINDS;n++) { peoples.wave[n]=rand_range(0,3)==0?rand_range(150,260):rand_range(40,130); }
    peoples.top=top_kind();
}

/* one year. Returns the new biggest group, or -1 when it's the same as before */
int peoples_year(int year) {
    int n,total=0,sum=0,odds[KINDS],coming,top,index=year-PEOPLESTART;
    coming=rand_range(12,34);
    if (rand_range(1,14)==1) { peoples.wave[rand_range(0,KINDS-1)]=rand_range(30,320); }
    for (n=0;n<KINDS;n++) { odds[n]=kind_wave(n,year)*peoples.wave[n];total+=odds[n]; }
    for (n=0;n<KINDS;n++) { peoples.share[n]=bigger(peoples.share[n]*(1000-coming)/1000+(int)part_of(coming,odds[n],bigger(total,1)),0);sum+=peoples.share[n]; }
    /* whatever rounding lost or made up goes to the biggest group */
    top=top_kind();
    peoples.share[top]+=1000-sum;
    if (index>=0&&index<PEOPLEYEARS) { for (n=0;n<KINDS;n++) { peoples.past[n][index]=(short)peoples.share[n]; } }
    if (top!=peoples.top&&peoples.share[top]>peoples.share[peoples.top]+15) { peoples.top=top;return top; }
    return -1;
}

/* where a new person's family is from: one of the first four, by how many there are */
int peoples_pick() {
    int n,total=0,roll;
    for (n=0;n<4;n++) { total+=peoples.share[n]; }
    if (total<=0) { return LOCALFAMILY; }
    roll=rand_range(1,total);
    for (n=0;n<3&&roll>peoples.share[n];n++) { roll-=peoples.share[n]; }
    return n;
}

/* how much each group counts when a family moves into town. Most Indian families keep to their own towns, so you
mostly meet the settlers even when there are more of them than anybody. Everybody else in town is from Europe */
int kind_weight(int kind) { return kind==KINDBLACK?0:kind==KINDNATIVE?peoples.share[kind]/6:peoples.share[kind]; }

/* ═══ faces, families and genes ═════════════════════════════════════════ */

int town_origin(int year) { return year<PEOPLESTART?LOCALFAMILY:peoples_pick(); }
#define MOREWORDS 12         /* ints it takes to hold one copy of the big set of genes. See people.c */
struct person {
    int born,female,side[2],style,scar,sensitized,origin;
    int quirks[QUIRKSEACH]; /* spots in quirk_table */
    int immune;             /* a bit for every sickness in visits.c they can't get again */
    int illness,sick_until; /* a spot in illness_table, and the last harvest it slows them down */
    int mood;               /* 0 to 100 */
    int gene[2];            /* what they were born with. See people.c */
    int hidden[2];          /* and what no page ever tells you about */
    int mark;               /* something about their face. A spot in mark_table, and nearly always 0 */
    int lead,dull;          /* how much lead is in them, 0 to 100, and what it did to their head when they were a kid, 0 to 5 */
    int rare[2];            /* the third set of genes. Most people never find out about theirs */
    int more[2][MOREWORDS]; /* and the big set, a bit for each of the 310 */
    int dads,moms;          /* which father's line and which mother's line they're the end of */
    int line;               /* their spot in the old families, or 0 */
};
struct contact {
    struct person person;
    int name,bond;
    int cousin;             /* 0, or one more than the id a cousin had */
    int support_start,child_name,pay_support;
    struct person child;
    int book,child_book;    /* their spots in the family book, or 0 */
};
#define ANIMALMOST 31 /* the last kind of animal there is, in familyscreens.c */
#define PENS 6
#define PENNAMES 32
#define COUSINS 4
/* the farmer's cousins. Their id is what their name goes by, and it stays the same when they come to work for you */
struct cousin {
    struct person person;
    int book;               /* their spot in the family book */
    int id,bond,here,wrote; /* the year they're in town, and the year you wrote to them */
};
struct family_story {
    int season,carry,ad,gear,meat,orchard,clubs,dad;
    int animal[PENS],age[PENS];
    int pen_name[PENS],pen_female[PENS];
    int pen_due[PENS];      /* seasons until there are more of them, or 0 */
    struct seed pen_seed[PENS],pen_mate[PENS]; /* what they're made of, two strands like everybody, and the father's */
    int ribbons,fair_year;
    int sold;               /* portions of meat you sold this season. The butcher pays less and less */
    struct cousin cousins[COUSINS];
    struct person self,applicant;
    struct contact town[LOCALS];
    int pending,trust,widowed,last_outing;
    int last_supper; /* the last year you spent an evening with your wife */
    int generation,heir;
    int line_ended;
    struct person other;    /* whose baby it is, from when it got started. Their born is 0 when there's nothing to say */
    struct person old[4];   /* your grandparents, your father's first */
    int other_man;          /* the year a baby comes that isn't yours, or 0 */
    int died_of;            /* what's about to get the farmer, or 0 when they're just old */
    int farm_from;          /* whose funeral it is when the farm just changed hands */
    int roomers;            /* who lives in the spare room. 1 is your father and 2 is your mother */
    int social_year;        /* the last year you went to something in town */
    int asked_in;           /* the last year anybody brought it up */
    int dad_hand;           /* one more than his id when your father works for you, or 0 */
    struct person parent[2],uncle,wife; /* your father, your mother, your father's brother, and the last woman you married */
};
struct family_story life;

/* everybody anybody comes from. The old ones are made up from a seed when a game starts, the same ones every time, and
everybody who shows up after that goes on the end. The names, the towns and how it's all made are further down */
#define LINENEW 5200        /* room for people who show up during a game */
#define LINEOLD 38000       /* and for the old families */
#define LINENAME 14
struct line {
    struct person person;
    int father,mother,died,last; /* last is what their father was called */
    int took[2];
    char name[LINENAME];    /* nothing here when it goes by their number */
};
struct lines { int seed,old,count;struct line who[LINEOLD+LINENEW]; }; /* spot 0 is nobody */
struct lines lines;

/* ═══ genes ═════════════════════════════════════════════════════════════ */

/*
What people are born with, besides their looks. Everybody has two copies of every gene, one from each parent.
- Strength, wits, health and long life come from three genes each. More good copies, more of it.
- Deafness, weak eyes, a club foot, a weak chest and fits only show up when both copies have it. Somebody with one copy
  never knows, but they can pass it on. Bleeding sits on the mother's side of a son, so sons get it from mothers who don't.
- Being very short or having six fingers takes one copy.
- Going bald, how a beard grows in and how broad somebody is built run in families too. Only the first two are for men.
- How full a grown woman's figure is comes from both parents too. Men carry it and pass it on, but it never shows on them.
- Everybody carries a couple of small flaws that do nothing alone. Get both copies of enough of them and you're frail.
Genes next to each other on the same chromosome mostly get passed on together. Now and then one changes on its own.
- There's a second set that no page ever shows: temper, good cheer, itchy feet, big families, going gray early, a heart
  that gives out, noses, ears, eyebrows, gap teeth, left hands, a green thumb, telling red from green, drink, twins, the shape of a face, who the
  cholera, the ague, the flu and consumption leave alone, and how hard a body fights. A body that fights hard gets sick
  less, but it can also turn on a baby whose blood isn't like the mother's.
  You can only guess at those from how people look and what they do.
- And there's a third set, for things most families never see. Being tall comes from six genes a little at a time. Some take
  two copies, like blue skin. Some take one, like a white streak or a chin with a dent. Two of them only count when they
  came from the father. One of them hides another one: somebody can have fits in both copies and never have one, because
  of a gene somewhere else. There are two different genes for being deaf, so two deaf parents can have kids who hear fine.
  Some don't show up until somebody is over 40, and by then they already have kids.
- Then there's the big set. It's 310 things that run in families, and each has a gene of its own. About half are on the lists
  that doctors keep. How common they are and what they do to somebody's work is only for the game. Most are harmless, like how your thumb bends. Some take one copy, some take two, some sit on the X so
  sons get them from their mothers, two only count from one parent and a few only come down the mothers or the fathers.
  Things that really come from a lot of genes at once only have one here, and it doesn't always show.
- A father's line goes from father to son and never changes, and a mother's line goes from her to all of her kids.
- The older a father is, the more likely something changes on its way to the baby.
Only beards go by where somebody's family is from. Nothing about health or work does. It's a game, not a medical book.
*/

#define GENEMUSCLE 0  /* three of each of these in a row */
#define GENEWITS 3
#define GENEHARDY 6
#define GENELONG 9
#define GENEDEAF 12
#define GENEEYES 13
#define GENEFOOT 14
#define GENECHEST 15
#define GENEBLOOD 16
#define GENEFITS 17
#define GENESHORT 18
#define GENEFINGERS 19
#define GENEFLAWS 20  /* seven of these */
#define FLAWS 7
#define GENEFIGURE 27
#define GENEBALD 28
#define GENEBEARD 29
#define GENEBUILD 30
#define GENECOUNT 31
#define MASKGENE 2147483647
#define CHROMOSOMES 4
#define NOGENE -1

/* the order they sit in, a chromosome a line */
const int gene_order[GENECOUNT+CHROMOSOMES]={
    0,20,12,1,30,2,21,NOGENE,
    3,13,22,4,17,5,23,NOGENE,
    6,15,7,24,28,14,8,25,NOGENE,
    9,18,10,26,19,11,27,29,16,NOGENE
};

/* how many people out of 1000 founders' copies have it, for the ones that aren't common */
const int gene_odds[GENECOUNT]={
    450,450,450,400,400,400,500,500,500,400,400,400,
    50,170,45,50,25,40,4,8,
    275,275,275,275,275,275,275,450,
    300,550,450
};

int new_gene_side() {
    int n,side=0;
    for (n=0;n<GENECOUNT;n++) { if (rand_range(1,1000)<=gene_odds[n]) { side|=1<<n; } }
    return side;
}

/* one copy of everything from a parent. It switches between the parent's two sides now and then along the way. took gets
a bit for every gene that came off the second side. odds is how many babies there are for every one with a change in it */
int passed_genes(const struct person* p,int odds,int* took) {
    int n,side=rand_range(0,1),out=0;
    *took=0;
    for (n=0;n<GENECOUNT+CHROMOSOMES;n++) {
        if (gene_order[n]==NOGENE) { side=rand_range(0,1);continue; }
        if (rand_range(1,100)<=12) { side=!side; }
        out|=p->gene[side]&(1<<gene_order[n]);
        if (side) { *took|=1<<gene_order[n]; }
    }
    if (rand_range(1,odds)==1) { out^=1<<rand_range(GENEDEAF,GENECOUNT-1); }
    return out;
}

int passed_hidden(const struct person* p);
int passed_rare(const struct person* p,int odds);
void passed_more(const struct person* p,int baby_female,int odds,int* out);
#define HIDCOLORS 21   /* like bleeding, sons get it from their mothers */
#define LINEKINDS 12   /* kinds of father's lines, and of mother's lines */
#define NEWDADS 500    /* one son in this many starts a father's line of his own */
#define NEWMOMS 400
/* a father over 25 has more mistakes in what he passes on, every year */
int father_odds(int age) { return keep_between(400-(age-25)*8,120,400); }
void inherit_genes(struct person* baby,const struct person* father,const struct person* mother,int* took) {
    int odds=father_odds(baby->born-father->born);
    baby->gene[0]=passed_genes(father,odds,&took[0]);baby->gene[1]=passed_genes(mother,400,&took[1]);
    baby->rare[0]=passed_rare(father,odds);baby->rare[1]=passed_rare(mother,400);
    passed_more(father,baby->female,odds,baby->more[0]);passed_more(mother,baby->female,400,baby->more[1]);
    baby->dads=father->dads;baby->moms=mother->moms;
    if (rand_range(1,NEWDADS)==1) { baby->dads=rand_range(0,LINEKINDS-1); }
    if (rand_range(1,NEWMOMS)==1) { baby->moms=rand_range(0,LINEKINDS-1); }
    /* a man only has the one from his mother. His daughters all get it and his sons never do */
    baby->gene[0]&=~(1<<GENEBLOOD);took[0]&=~(1<<GENEBLOOD);
    if (baby->female) { baby->gene[0]|=father->gene[1]&(1<<GENEBLOOD);took[0]|=1<<GENEBLOOD; }
    baby->hidden[0]=passed_hidden(father);baby->hidden[1]=passed_hidden(mother);
    baby->hidden[0]&=~(1<<HIDCOLORS);
    if (baby->female) { baby->hidden[0]|=father->hidden[1]&(1<<HIDCOLORS); }
}

/* the hidden set. Three in a row add up, and the rest say how many copies it takes */
#define HIDTEMPER 0
#define HIDCHEER 3
#define HIDROAM 6
#define HIDTHUMB 9
#define HIDKIDS 12     /* two of these */
#define HIDGRAY 14     /* one copy */
#define HIDHEART 15    /* one copy */
#define HIDNOSE 16     /* one copy */
#define HIDEARS 17     /* two */
#define HIDBROWS 18    /* two */
#define HIDGAP 19      /* two */
#define HIDLEFT 20     /* two */
#define HIDDRINK 22    /* two */
#define HIDTWINS 23    /* only counts in the mother */
#define HIDFACE 24     /* two of these. Narrow to wide */
#define HIDCHOLERA 26  /* one copy helps, two help a lot */
#define HIDAGUE 27
#define HIDFLU 28
#define HIDLUNGS 29
#define HIDDEFENSE 30  /* the same, for everything */
#define HIDCOUNT 31
#define HIDCHROMOSOME 6 /* this many in a row get passed on together, mostly */
const int hidden_odds[HIDCOUNT]={
    500,500,500,500,500,500,500,500,500,450,450,450,
    500,500,140,70,170,450,480,400,320,80,350,
    200,500,500,280,300,300,260,300
};
int new_hidden_side() {
    int n,side=0;
    for (n=0;n<HIDCOUNT;n++) { if (rand_range(1,1000)<=hidden_odds[n]) { side|=1<<n; } }
    return side;
}
int passed_hidden(const struct person* p) {
    int n,side=0,out=0;
    for (n=0;n<HIDCOUNT;n++) {
        if (n%HIDCHROMOSOME==0) { side=rand_range(0,1); } else if (rand_range(1,100)<=12) { side=!side; }
        out|=p->hidden[side]&(1<<n);
    }
    if (rand_range(1,400)==1) { out^=1<<rand_range(0,HIDCOUNT-1); }
    return out;
}
/* the third set. The first six add up, and the rest say how many copies it takes */
#define RARETALL 0
#define RARETALLS 6
#define RAREBLUE 6     /* two */
#define RAREPALE 7     /* two, and then it doesn't matter what color their hair was going to be */
#define RARESTREAK 8   /* one */
#define RAREODDEYE 9   /* one, and it still only shows on about half of them */
#define RARECHIN 10    /* one */
#define RAREPEAK 11    /* one */
#define RAREJAW 12     /* two */
#define RARESHAKES 13  /* one, and not until they're over 40 */
#define RARESWEET 14   /* two, the same */
#define RARENIGHT 15   /* two */
#define RAREPLAGUE 16  /* helps against anything that goes around. There used to be fewer people with it */
#define RAREEATER 17   /* one, but only from the father */
#define RARECALM 18    /* one, but only from the father */
#define RARENOFITS 19  /* one copy, and fits never show */
#define RAREDEAF 20    /* two. The other gene for being deaf */
#define RARETOES 21    /* one */
#define RAREEARLY 22   /* two */
#define RARECOUNT 23
#define RAREGENE 100   /* where these start in the gene column of born_table */
#define DADSEARS 7     /* the father's line with the ears */
#define MOMSTIRED 5    /* the mother's line that's always tired */
#define MOMSLONG 2     /* and the one that gets old */
const int rare_odds[RARECOUNT]={ 500,500,500,500,500,500,45,40,8,14,220,260,260,3,110,130,180,200,300,250,30,14,300 };
int new_rare_side(void) {
    int n,side=0;
    for (n=0;n<RARECOUNT;n++) { if (rand_range(1,1000)<=rare_odds[n]) { side|=1<<n; } }
    return side;
}
int passed_rare(const struct person* p,int odds) {
    int n,side=0,out=0;
    for (n=0;n<RARECOUNT;n++) {
        if (n%HIDCHROMOSOME==0) { side=rand_range(0,1); } else if (rand_range(1,100)<=12) { side=!side; }
        out|=p->rare[side]&(1<<n);
    }
    if (rand_range(1,odds)==1) { out^=1<<rand_range(0,RARECOUNT-1); }
    return out;
}
int rare_copies(const struct person* p,int gene) { return ((p->rare[0]>>gene)&1)+((p->rare[1]>>gene)&1); }
/* percent taller or shorter */
int rare_tall(const struct person* p) { int n,sum=0;for (n=0;n<RARETALLS;n++) { sum+=rare_copies(p,RARETALL+n); } return sum-RARETALLS; }

int hidden_copies(const struct person* p,int gene) { return ((p->hidden[0]>>gene)&1)+((p->hidden[1]>>gene)&1); }
int hidden_sum(const struct person* p,int first) { return hidden_copies(p,first)+hidden_copies(p,first+1)+hidden_copies(p,first+2); }
/* a man only has the one from his mother */
int mixes_colors(const struct person* p) { return p->female?hidden_copies(p,HIDCOLORS)==2:(p->hidden[1]>>HIDCOLORS)&1; }
/* percent more or less somebody gets done, that nobody can explain */
int hidden_work(const struct person* p) { return hidden_sum(p,HIDTHUMB)-3-2*mixes_colors(p); }
/* and how happy they are for no reason at all */
int hidden_mood(const struct person* p) { return (hidden_sum(p,HIDCHEER)-3)*3-(hidden_copies(p,HIDDRINK)==2?5:0)+((p->rare[0]>>RARECALM)&1)*2; }
int gray_age(const struct person* p) { return rare_copies(p,RAREPALE)==2?0:hidden_copies(p,HIDGRAY)?42:65; }
/* how likely somebody is to catch something in percent of the usual. gene is the one that helps against it, or NOGENE */
int sickle_copy(const struct person* p);
int catches(const struct person* p,int gene) {
    int odds=100-15*hidden_copies(p,HIDDEFENSE)-6*rare_copies(p,RAREPLAGUE);
    /* blood the ague can't live in */
    if (gene==HIDAGUE&&(sickle_copy(p))) { odds/=3; }
    if (gene!=NOGENE) { odds=odds*(hidden_copies(p,gene)==2?15:hidden_copies(p,gene)?50:100)/100; }
    return odds;
}
/* out of 1000 births */
int twin_odds(const struct person* mother) { return hidden_copies(mother,HIDTWINS)==2?90:hidden_copies(mother,HIDTWINS)?30:10; }
/* how likely a baby is in percent of the usual */
int big_family(const struct person* mother) { return 70+15*(hidden_copies(mother,HIDKIDS)+hidden_copies(mother,HIDKIDS+1)); }

int gene_copies(const struct person* p,int gene) { return ((p->gene[0]>>gene)&1)+((p->gene[1]>>gene)&1); }
int gene_sum(const struct person* p,int first) { return gene_copies(p,first)+gene_copies(p,first+1)+gene_copies(p,first+2); }
/* 0 never went bald, 1 thin on top, 2 only the sides are left */
int baldness(const struct person* p,int age) {
    int two=gene_copies(p,GENEBALD);
    if (p->female||!two) { return 0; }
    if (two==2) { return age>=42?2:age>=28?1:0; }
    return age>=66?2:age>=46?1:0;
}
#define FACEBARE 0
#define FACEMUSTACHE 1
#define FACEBEARD 2
int face_hair(const struct person* p,int age) {
    int grows=gene_copies(p,GENEBEARD);
    if (p->female||age<20||!grows||p->style%5==0) { return FACEBARE; }
    if (p->born<1745&&p->origin!=SLAVIC&&p->style%6) { return FACEBARE; } /* everybody shaved in the 1700s */
    if (p->origin==FRENCH) { return FACEMUSTACHE; }
    if (p->origin==GERMAN) { return age<24?FACEMUSTACHE:FACEBEARD; }
    return (grows==1||age<26||p->style%5==1)?FACEMUSTACHE:FACEBEARD;
}
/* grown people are slim, average or broad */
int body_build(const struct person* p,int age) { return age<18?1:smaller(gene_copies(p,GENEBUILD)+((p->rare[0]>>RAREEATER)&1),2); }

/* how full a grown woman's figure is, 0 to 2. Always 0 for men and for anybody under 18 */
int figure(const struct person* p,int age) { return (!p->female||age<18)?0:gene_copies(p,GENEFIGURE); }

int gene_flaws(const struct person* p) {
    int n,count=0;
    for (n=0;n<FLAWS;n++) { count+=gene_copies(p,GENEFLAWS+n)==2; }
    return count;
}

#define BORNSTRONG 0
#define BORNSLIGHT 1
#define BORNCLEVER 2
#define BORNHARDY 3
#define BORNLONG 4
#define BORNFINGERS 5
#define BORNSHORT 6
#define BORNDEAF 7
#define BORNEYES 8
#define BORNFOOT 9
#define BORNCHEST 10
#define BORNBLOOD 11
#define BORNFITS 12
#define BORNFRAIL 13
#define BORNBLUE 14
#define BORNPALE 15
#define BORNSTREAK 16
#define BORNODDEYE 17
#define BORNSHAKES 18
#define BORNSWEET 19
#define BORNNIGHT 20
#define BORNTOES 21
#define BORNEARS 22
#define BORNTIRED 23
#define BORNEARLY 24
#define BORNMORE 25 /* the big set starts here */
#define BORNLASHES 25
#define BORNDROOP 27
#define BORNNORING 39
#define BORNPOINTS 50
#define BORNJUGEARS 51
#define BORNCOWLICK 64
#define BORNWOOLLY 68
#define BORNHAIRLESS 71
#define BORNHAIRY 74
#define BORNLIPS 81
#define BORNOVERBITE 90
#define BORNSPLITLIP 91
#define BORNSMALLCHIN 106
#define BORNMOLES 111
#define BORNCOFFEE 112
#define BORNPATCHES 119
#define BORNPIEBALD 120
#define BORNROSY 128
#define BORNBRITTLE 181
#define BORNSMALL 195
#define BORNGIANT 196
#define BORNSICKLE 221
#define BORNTHINBLOOD 222
#define BORNGOITER 248
#define BORNLOOSE 330
#define BORNBLUEEYES 331
#define BORNCOUNT 335
#define MOREGENE 200           /* where the big set starts in the gene column of born_table */
#define MOREX 10               /* the int with the X in it. The ones before it are the other chromosomes */
#define MOREOWN 11             /* and the one that goes down the fathers or down the mothers */

/* how a gene in the big set works */
#define HOWOLD 0
#define HOWONE 1       /* one copy */
#define HOWRUNS 2      /* one copy, and it doesn't always show. It just runs in the family */
#define HOWTWO 3
#define HOWX 4         /* on the X, and it takes all of them you have */
#define HOWXONE 5
#define HOWMOTHERS 6   /* mother to all of her kids */
#define HOWFATHERS 7   /* father to son */
#define HOWDADS 8      /* one copy, but only from the father */
#define HOWMOMS 9
#define HOWMEN 10      /* one copy, and it only shows on men */
#define HOWWOMEN 11
const char* how_text[HOWWOMEN+1]={
    "","It takes one copy.","It runs in families.","It takes a copy from both parents.","Sons get it from their mothers.","It's on the X, and one copy is enough.",
    "It goes from a mother to all of her kids.","It goes from father to son.","It only shows when it came from the father.","It only shows when it came from the mother.",
    "Women can pass it on.","Men can pass it on."
};

struct born_trait {
    const char* name;
    int icon;
    unsigned int color;
    int from;         /* how old they are when it starts */
    int gene;         /* the one behind it, for the ones that take two copies */
    int work;         /* percent more or less they get done */
    int sick;         /* out of 100, how much more often they get sick */
    const char* about;
    /* the rest is only for the big set */
    const char* real; /* what doctors call it now */
    int how;
    int odds;         /* how many copies out of 10000 have it, in people nobody knows the parents of */
    int show;         /* percent of the ones who should have it that do */
    int years;        /* how much older or younger their body is */
    int usual;        /* 1 when it's nothing special, so it's only on the genes page */
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct born_trait born_table[BORNCOUNT]={
    { "Strong build",ICONMUSCLE,GREEN,0,NOGENE,10,0,"Lifts a barrel like it's a hat." },
    { "Slight build",ICONFEATHER,GRAY,0,NOGENE,-6,0,"The wind has opinions about where they go." },
    { "Sharp mind",ICONCANDLE,YELLOW,0,NOGENE,6,0,"Works out a faster way to do it, then does it that way." },
    { "Hardy",ICONSHIELD,GREEN,0,NOGENE,0,-4,"Hasn't been sick since the time with the oysters." },
    { "Long-lived family",ICONGLASS,GOLD,0,NOGENE,0,0,"Half the family made it past 80. They age slower than most." },
    { "Six fingers",ICONHAND,CYAN,0,NOGENE,2,0,"One extra on each hand. Handy for counting to 12." },
    { "Very short",ICONSHORT,CYAN,0,NOGENE,0,0,"Under four and a half feet. Finds everything that rolls under the porch." },
    { "Deaf",ICONEAR,ORANGE,0,GENEDEAF,-4,0,"Talks with their hands. The whole family learned to." },
    { "Weak eyes",ICONSPECS,ORANGE,0,GENEEYES,-8,0,"Can't tell a cow from a bush past the fence. Glasses help." },
    { "Club foot",ICONCANE,ORANGE,0,GENEFOOT,-15,0,"Walks with a cane and gets there anyway." },
    { "Weak chest",ICONLUNGS,ORANGE,0,GENECHEST,-15,8,"Runs out of breath and coughs all winter." },
    { "Bleeder",ICONDROP,RED,0,GENEBLOOD,-8,4,"A small cut bleeds for days, so no axes. Runs through mothers to sons." },
    { "Fits",ICONBOLT,ORANGE,0,GENEFITS,-10,2,"Has a fit now and then. Everybody knows to move the chairs." },
    { "Frail",ICONLEAFLESS,RED,0,NOGENE,-14,10,"Always been poorly. Gets sick a lot and ages early." },
    { "Blue skin",ICONDROP,CYAN,0,RAREGENE+RAREBLUE,0,0,"Blue all over, like a plum. Feels fine. It takes the same thing from both parents." },
    { "White hair",ICONSUN,WHITE,0,RAREGENE+RAREPALE,-4,0,"White hair and pale eyes since the day they were born. Can't stay in the sun long." },
    { "White streak",ICONFEATHER,WHITE,0,NOGENE,0,0,"One white lock in front. Some grandparent had it too." },
    { "Two-colored eyes",ICONFACE,CYAN,0,NOGENE,0,0,"One of each. Nobody can agree on which one is the good one." },
    { "The shakes",ICONBOLT,RED,42,NOGENE,-25,8,"Their hands started shaking after 40, like one of their parents' did. It doesn't stop." },
    { "Sweet blood",ICONDROP,ORANGE,45,RAREGENE+RARESWEET,-10,6,"Always thirsty and always tired. The doctor says it's sweet blood, and that there's no cure." },
    { "Night-blind",ICONMOON,GRAY,0,RAREGENE+RARENIGHT,-3,0,"Can't see a thing after sundown. Walks into the same gate every night." },
    { "Webbed toes",ICONBOOT,CYAN,0,NOGENE,0,0,"Two toes on each foot are stuck together. Swims very well." },
    { "Hairy ears",ICONEAR,GRAY,40,NOGENE,0,0,"It comes from his father's father's father, all the way back." },
    { "Tired blood",ICONZZZ,ORANGE,0,NOGENE,-5,1,"Worn out by noon. It goes from a mother to all of her kids, and never from a father." },
    { "Early riser",ICONSUN,YELLOW,0,RAREGENE+RAREEARLY,3,0,"Wide awake at four in the morning. Nobody taught them to." },
    { "Long eyelashes",ICONSPECS,CYAN,0,MOREGENE+0,0,0,"So long they bump into their glasses. The cows are jealous.","Trichomegaly",HOWONE,90,100,0,0 },
    { "Double eyelashes",ICONSPECS,CYAN,0,MOREGENE+31,0,0,"Two rows of them on each lid. One row was already plenty.","Distichiasis",HOWONE,40,100,0,0 },
    { "Droopy eyelid",ICONSPECS,CYAN,0,MOREGENE+62,0,0,"One lid hangs lower. They look sleepy even when they aren't.","Ptosis",HOWONE,70,100,0,0 },
    { "Dancing eyes",ICONSPECS,ORANGE,0,MOREGENE+310,-2,0,"Their eyes never quite hold still. The room does, to them.","Infantile nystagmus",HOWX,50,100,0,0 },
    { "Sees no colors",ICONSPECS,ORANGE,0,MOREGENE+93,-6,0,"Everything's gray, and the sun hurts. They hoe best at dusk.","Achromatopsia",HOWTWO,180,100,0,0 },
    { "Narrowing sight",ICONSPECS,ORANGE,25,MOREGENE+124,-8,0,"They see less from the edges in, a little more every year.","Retinitis pigmentosa",HOWTWO,200,100,0,0 },
    { "Cataracts early",ICONSPECS,ORANGE,30,MOREGENE+155,-6,0,"Their eyes cloud over 30 years before anybody else's do.","Hereditary cataract",HOWONE,6,100,0,0 },
    { "Glaucoma",ICONSPECS,ORANGE,38,MOREGENE+186,-6,0,"Pressure in the eyes. The sides go dark first.","Primary open-angle glaucoma",HOWRUNS,15,60,0,0 },
    { "Blurry middle",ICONSPECS,ORANGE,15,MOREGENE+217,-6,0,"They can see around whatever they look at, but not the thing itself.","Stargardt disease",HOWTWO,200,100,0,0 },
    { "Crossed eyes",ICONSPECS,CYAN,0,MOREGENE+248,0,0,"Each eye has its own plans.","Strabismus",HOWTWO,900,70,0,0 },
    { "Farsighted",ICONSPECS,GRAY,0,MOREGENE+279,0,0,"Reads a sign across the river and not the book in their lap.","Hyperopia",HOWRUNS,500,100,0,1 },
    { "Bent eyes",ICONSPECS,GRAY,0,MOREGENE+1,0,0,"Straight fences look a bit wavy. So do some that aren't straight.","Astigmatism",HOWONE,1500,100,0,1 },
    { "Pointed corneas",ICONSPECS,ORANGE,18,MOREGENE+32,-3,0,"The front of the eye turns into a cone, and lamps grow halos.","Keratoconus",HOWONE,25,60,0,0 },
    { "Keyhole pupils",ICONSPECS,ORANGE,0,MOREGENE+63,-1,0,"Their pupils are shaped like keyholes. Nobody's found the key.","Coloboma",HOWONE,8,80,0,0 },
    { "No color ring",ICONSPECS,ORANGE,0,MOREGENE+94,-6,0,"Their eyes are nearly all pupil, so bright days are hard.","Aniridia",HOWONE,3,100,0,0 },
    { "Sneezes at the sun",ICONSPECS,GRAY,0,MOREGENE+125,0,0,"Steps outside, sneezes. Every morning since they were born.","Photic sneeze reflex",HOWONE,1200,100,0,1 },
    { "Wide-set eyes",ICONSPECS,CYAN,0,MOREGENE+156,0,0,"Set far apart. They see trouble a little sooner.","Hypertelorism",HOWONE,80,100,0,0 },
    { "Freckled eyes",ICONSPECS,GRAY,10,MOREGENE+187,0,0,"Little brown specks in the color of their eyes.","Iris freckles",HOWONE,1600,100,0,1 },
    { "Uneven pupils",ICONSPECS,GRAY,0,MOREGENE+218,0,0,"One pupil is a bit bigger. The doctor gets excited every time.","Physiologic anisocoria",HOWONE,700,100,0,1 },
    { "Two-ringed eyes",ICONSPECS,GRAY,0,MOREGENE+249,0,0,"A gold ring in the middle and another color around it.","Central heterochromia",HOWONE,500,100,0,1 },
    { "Blind spot late",ICONSPECS,ORANGE,62,MOREGENE+280,-4,0,"After 60 the middle of everything they look at goes gray.","Macular degeneration",HOWRUNS,160,50,0,0 },
    { "Sudden dim sight",ICONSPECS,RED,22,MOREGENE+341,-12,0,"One eye went dim, and then the other one a month later.","Leber hereditary optic neuropathy",HOWMOTHERS,15,40,0,0 },
    { "Heavy lids",ICONSPECS,GRAY,45,MOREGENE+2,0,0,"Their eyelids are slowly coming down, like shades.","Dermatochalasis",HOWONE,1500,100,0,1 },
    { "Attached earlobes",ICONEAR,GRAY,0,MOREGENE+33,0,0,"Their earlobes go straight into the side of their head.","",HOWTWO,4500,100,0,1 },
    { "Ear pits",ICONEAR,CYAN,0,MOREGENE+64,0,0,"A tiny hole in front of each ear. They're not for anything.","Preauricular pits",HOWONE,70,100,0,0 },
    { "Pointed ears",ICONEAR,GRAY,0,MOREGENE+95,0,0,"A little point on the rim of the ear, left over from something.","Darwin's tubercle",HOWONE,600,60,0,1 },
    { "Stick-out ears",ICONEAR,GRAY,0,MOREGENE+126,0,0,"They catch the wind. Hats stay on very well, though.","Prominent ears",HOWONE,400,100,0,1 },
    { "Dry earwax",ICONEAR,CYAN,0,MOREGENE+157,0,0,"It's flaky and not sticky. It's also why they don't smell.","ABCC11 dry earwax",HOWTWO,1300,100,0,0 },
    { "Perfect pitch",ICONEAR,CYAN,5,MOREGENE+188,0,0,"Knows what note the gate squeaks in. It's a flat B.","Absolute pitch",HOWONE,30,60,0,0 },
    { "Tone-deaf",ICONEAR,CYAN,5,MOREGENE+219,0,0,"Sings every hymn on the same note, and loudly.","Congenital amusia",HOWONE,110,100,0,0 },
    { "Dizzy spells",ICONEAR,ORANGE,42,MOREGENE+250,-6,0,"The room spins for an hour and one ear roars.","Meniere disease",HOWRUNS,15,50,0,0 },
    { "Stiff ear bones",ICONEAR,ORANGE,30,MOREGENE+281,-3,0,"Three tiny bones in the ear grew together. You have to shout.","Otosclerosis",HOWONE,35,40,0,0 },
    { "Hard of hearing late",ICONEAR,ORANGE,66,MOREGENE+3,-2,0,"Says \"What?\" and then answers a different question.","Presbycusis",HOWRUNS,330,100,0,0 },
    { "Wiggles their ears",ICONEAR,GRAY,6,MOREGENE+34,0,0,"Can move both ears without touching them. It's their whole act.","Ear wiggling",HOWONE,900,100,0,1 },
    { "Deaf and dim-sighted",ICONEAR,RED,0,MOREGENE+65,-12,0,"Born deaf, and their sight narrows later. The family signs into their hand.","Usher syndrome",HOWTWO,110,100,0,0 },
    { "Folded ears",ICONEAR,CYAN,0,MOREGENE+96,0,0,"The tops fold over, like the corner of a page.","Lop ear",HOWONE,80,100,0,0 },
    { "Hates chewing noises",ICONEAR,GRAY,8,MOREGENE+127,0,0,"Eats supper on the porch. It isn't you. It's also you.","Misophonia",HOWRUNS,700,100,0,1 },
    { "Creased earlobes",ICONEAR,GRAY,42,MOREGENE+158,0,0,"A line across each lobe, like it was folded to fit an envelope.","Diagonal earlobe crease",HOWONE,700,100,0,1 },
    { "Deaf after medicine",ICONEAR,ORANGE,30,MOREGENE+342,-3,0,"Went hard of hearing young, all at once.","MT-RNR1 hearing loss",HOWMOTHERS,25,50,0,0 },
    { "Cowlick",ICONFEATHER,GRAY,0,MOREGENE+189,0,0,"One bit of hair has never once done what it was told.","Frontal hair upsweep",HOWONE,900,100,0,1 },
    { "Two hair whorls",ICONFEATHER,CYAN,0,MOREGENE+220,0,0,"Their hair spins around two spots. Combing it is a debate.","Double hair whorl",HOWONE,260,100,0,0 },
    { "Backwards whorl",ICONFEATHER,GRAY,0,MOREGENE+251,0,0,"The hair on the back of their head turns to the left.","Counterclockwise whorl",HOWTWO,2900,100,0,1 },
    { "Uncombable hair",ICONFEATHER,CYAN,1,MOREGENE+282,0,0,"It stands straight out, like a dandelion. Combs have broken.","Uncombable hair syndrome",HOWTWO,300,100,0,0 },
    { "Woolly hair",ICONFEATHER,CYAN,0,MOREGENE+4,0,0,"Tight little curls and nobody knows from where. The sheep stare.","Autosomal dominant woolly hair",HOWONE,20,100,0,0 },
    { "Beaded hair",ICONFEATHER,CYAN,1,MOREGENE+35,0,0,"Every hair looks like a string of beads, and it snaps like one.","Monilethrix",HOWONE,6,100,0,0 },
    { "Twisted hair",ICONFEATHER,CYAN,1,MOREGENE+66,0,0,"Every hair is twisted flat like a ribbon, so it glitters.","Pili torti",HOWTWO,200,100,0,0 },
    { "No hair at all",ICONFEATHER,CYAN,2,MOREGENE+97,0,0,"Not a hair anywhere. No lashes, no brows. Never needs a barber.","Alopecia universalis",HOWTWO,210,100,0,0 },
    { "Bald patches",ICONFEATHER,CYAN,18,MOREGENE+128,0,0,"Round bare spots that show up and then fill back in.","Alopecia areata",HOWRUNS,70,50,0,0 },
    { "Wispy hair",ICONFEATHER,CYAN,3,MOREGENE+159,0,0,"What they have, you could count.","Hypotrichosis simplex",HOWTWO,220,100,0,0 },
    { "Hairy all over",ICONFEATHER,CYAN,0,MOREGENE+311,0,0,"Hair on the cheeks, the nose and the forehead. Warm in January.","X-linked hypertrichosis",HOWXONE,3,100,0,0 },
    { "Hairy knuckles",ICONFEATHER,GRAY,12,MOREGENE+190,0,0,"A little hair on the middle of each finger.","Mid-digital hair",HOWONE,3300,100,0,1 },
    { "Hairy elbows",ICONFEATHER,CYAN,2,MOREGENE+221,0,0,"Long hair on the elbows and nowhere else you'd expect.","Hypertrichosis cubiti",HOWONE,22,100,0,0 },
    { "Low hairline",ICONFEATHER,GRAY,0,MOREGENE+252,0,0,"Their hair starts early and there isn't much forehead.","Low anterior hairline",HOWONE,300,100,0,1 },
    { "Thick hair",ICONFEATHER,GRAY,0,MOREGENE+283,0,0,"Hair like a horse's tail. It takes a day to dry.","EDAR variant",HOWONE,900,100,0,1 },
    { "Hairy back",ICONFEATHER,GRAY,24,MOREGENE+5,0,0,"Goes swimming in what looks like a vest.","Back hair",HOWMEN,1800,100,0,1 },
    { "Soft baby hair",ICONFEATHER,CYAN,0,MOREGENE+36,0,0,"It never grows past the ears. They've never had a haircut.","Short anagen syndrome",HOWONE,15,100,0,0 },
    { "Full lips",ICONFACE,GRAY,0,MOREGENE+67,0,0,"Their lips are on the big side.","",HOWONE,2400,100,0,1 },
    { "Thin top lip",ICONFACE,GRAY,0,MOREGENE+98,0,0,"The top one's hardly there. It makes them look like they know something.","Thin upper lip",HOWTWO,3000,100,0,1 },
    { "No wisdom teeth",ICONFACE,GRAY,18,MOREGENE+129,0,0,"They never came in. That's four fewer trips to the barber.","Third molar agenesis",HOWONE,1100,100,0,1 },
    { "Teeth never came",ICONFACE,CYAN,8,MOREGENE+160,0,0,"A few of the baby ones fell out and nobody replaced them.","Hypodontia",HOWRUNS,260,80,0,0 },
    { "One tooth too many",ICONFACE,CYAN,8,MOREGENE+191,0,0,"An extra tooth behind the other ones. It's a spare.","Hyperdontia",HOWONE,80,80,0,0 },
    { "Thin enamel",ICONFACE,ORANGE,6,MOREGENE+222,-1,0,"Their teeth are yellow and wear down fast. Hot coffee's a gamble.","Amelogenesis imperfecta",HOWONE,7,100,0,0 },
    { "Glassy teeth",ICONFACE,CYAN,4,MOREGENE+253,0,0,"Blue-gray teeth you can nearly see through.","Dentinogenesis imperfecta",HOWONE,6,100,0,0 },
    { "One front tooth",ICONFACE,CYAN,7,MOREGENE+284,0,0,"One big one, right in the middle.","Solitary median incisor",HOWONE,3,60,0,0 },
    { "Peg teeth",ICONFACE,CYAN,8,MOREGENE+6,0,0,"Two of their front teeth are little points.","Peg-shaped incisors",HOWONE,100,80,0,0 },
    { "Overbite",ICONFACE,GRAY,6,MOREGENE+37,0,0,"The top teeth got there first.","Class II malocclusion",HOWRUNS,1100,100,0,1 },
    { "Split lip",ICONFACE,ORANGE,0,MOREGENE+68,0,1,"Born with a split in the lip. It was sewn up and left a line.","Cleft lip",HOWTWO,320,60,0,0 },
    { "Split uvula",ICONFACE,CYAN,0,MOREGENE+99,0,0,"The thing that hangs in the back of the throat has two ends.","Bifid uvula",HOWONE,80,100,0,0 },
    { "Big gums",ICONFACE,CYAN,8,MOREGENE+130,0,0,"Their gums keep growing over the teeth.","Gingival fibromatosis",HOWONE,5,100,0,0 },
    { "Lip dots",ICONFACE,CYAN,0,MOREGENE+161,0,0,"Two small pits in the bottom lip, side by side.","Van der Woude syndrome",HOWONE,3,90,0,0 },
    { "Grooved tongue",ICONFACE,GRAY,10,MOREGENE+192,0,0,"Deep lines in the tongue, like a plowed field.","Fissured tongue",HOWONE,300,100,0,1 },
    { "Map on the tongue",ICONFACE,CYAN,4,MOREGENE+223,0,0,"Pink patches that move around. This week it looks like Ohio.","Geographic tongue",HOWONE,120,100,0,0 },
    { "Rolls their tongue",ICONFACE,GRAY,4,MOREGENE+254,0,0,"Into a tube. Schoolteachers love to ask about it.","Tongue rolling",HOWONE,4300,100,0,1 },
    { "Folds their tongue",ICONFACE,CYAN,6,MOREGENE+285,0,0,"Can fold the tip straight back. Nobody asked them to.","Tongue folding",HOWTWO,1700,100,0,0 },
    { "Tongue to nose",ICONFACE,GRAY,6,MOREGENE+7,0,0,"Can touch their nose with their tongue. Can, and does.","Gorlin sign",HOWONE,500,100,0,1 },
    { "Tongue-tied",ICONFACE,CYAN,0,MOREGENE+38,0,0,"Their tongue is tied down short. Says \"th\" the hard way.","Ankyloglossia",HOWONE,220,100,0,0 },
    { "Turned-up nose",ICONFACE,GRAY,0,MOREGENE+69,0,0,"It points up a little. Rain is a problem.","Upturned nasal tip",HOWTWO,2500,100,0,1 },
    { "High cheekbones",ICONFACE,GRAY,12,MOREGENE+100,0,0,"Good shadows. The painter in town noticed.","",HOWONE,2400,100,0,1 },
    { "Lopsided smile",ICONFACE,CYAN,0,MOREGENE+131,0,0,"One side goes down and the other one doesn't.","Asymmetric depressor muscle",HOWONE,60,100,0,0 },
    { "Big forehead",ICONFACE,CYAN,0,MOREGENE+162,0,0,"There's a lot of it. Good place to set a hat.","Frontal bossing",HOWONE,100,100,0,0 },
    { "Big head",ICONFACE,CYAN,0,MOREGENE+193,0,0,"Hats have to be ordered. The whole family's like that.","Benign familial macrocephaly",HOWONE,170,100,0,0 },
    { "Small chin",ICONFACE,CYAN,0,MOREGENE+224,0,0,"The face just sort of stops.","Micrognathia",HOWONE,120,100,0,0 },
    { "Split nose tip",ICONFACE,CYAN,0,MOREGENE+255,0,0,"A dent down the end of the nose.","Bifid nasal tip",HOWONE,240,100,0,0 },
    { "Small cheekbones",ICONFACE,ORANGE,0,MOREGENE+286,-1,0,"Small cheekbones, small ears and eyes that slant down.","Treacher Collins syndrome",HOWONE,3,100,0,0 },
    { "Early-set skull",ICONFACE,ORANGE,0,MOREGENE+8,-1,1,"The skull closed too early, so their eyes sit far forward.","Crouzon syndrome",HOWONE,3,100,0,0 },
    { "Stork bite",ICONARM,GRAY,0,MOREGENE+39,0,0,"A pink patch on the back of the neck, under the hair.","Nevus simplex",HOWONE,2000,100,0,1 },
    { "Lots of moles",ICONARM,GRAY,14,MOREGENE+70,0,0,"You could connect them and get a horse.","Multiple nevi",HOWRUNS,1100,100,0,1 },
    { "Coffee spots",ICONARM,GRAY,0,MOREGENE+101,0,0,"Flat brown spots, like somebody spilled a cup.","Cafe-au-lait spots",HOWONE,500,100,0,1 },
    { "Skin lumps",ICONARM,ORANGE,12,MOREGENE+132,-4,0,"Soft bumps along the nerves, more of them every year.","Neurofibromatosis type 1",HOWONE,4,100,5,0 },
    { "Fish-scale skin",ICONARM,CYAN,1,MOREGENE+163,0,0,"Dry skin that flakes like a fish. It's worse in winter.","Ichthyosis vulgaris",HOWONE,28,90,0,0 },
    { "Dark scales",ICONARM,CYAN,1,MOREGENE+312,0,0,"Brown scales on the arms and legs.","X-linked ichthyosis",HOWX,18,100,0,0 },
    { "Chicken skin",ICONARM,GRAY,5,MOREGENE+194,0,0,"Little bumps on the backs of the arms, like a plucked hen.","Keratosis pilaris",HOWONE,2200,100,0,1 },
    { "Eczema",ICONARM,ORANGE,1,MOREGENE+225,-1,1,"Itchy red skin in the bends of the arms. Hay makes it worse.","Atopic dermatitis",HOWRUNS,500,70,0,1 },
    { "Psoriasis",ICONARM,ORANGE,22,MOREGENE+256,-1,0,"Silver patches on the elbows and knees. It isn't catching.","",HOWRUNS,140,60,0,0 },
    { "White patches",ICONARM,CYAN,18,MOREGENE+287,0,0,"The color is leaving their skin, one patch at a time.","Vitiligo",HOWRUNS,70,60,0,0 },
    { "Piebald",ICONARM,CYAN,0,MOREGENE+9,0,0,"White patches and a white lock since birth. The horse has it too.","Piebaldism",HOWONE,3,100,0,0 },
    { "Blisters easily",ICONARM,ORANGE,0,MOREGENE+40,-6,1,"Their skin blisters wherever it gets rubbed. A shovel is the worst.","Epidermolysis bullosa simplex",HOWONE,4,100,0,0 },
    { "Leather palms",ICONARM,GREEN,3,MOREGENE+71,1,0,"Thick skin on the palms and soles. Picks up hot pans.","Palmoplantar keratoderma",HOWONE,10,100,0,0 },
    { "Sweats buckets",ICONARM,CYAN,13,MOREGENE+102,0,0,"Their hands drip in January. Nobody shakes them twice.","Primary hyperhidrosis",HOWONE,140,100,0,0 },
    { "Can't sweat",ICONARM,ORANGE,0,MOREGENE+313,-9,1,"Few teeth, thin hair and no sweat, so summer is dangerous.","Hypohidrotic ectodermal dysplasia",HOWX,10,100,0,0 },
    { "Stretchy skin",ICONARM,ORANGE,0,MOREGENE+133,-4,0,"Skin that pulls out like dough, joints that slip, and thin scars.","Ehlers-Danlos syndrome",HOWONE,7,100,0,0 },
    { "Proud scars",ICONARM,CYAN,10,MOREGENE+164,0,0,"Small cuts heal into big shiny ridges.","Keloids",HOWONE,170,100,0,0 },
    { "Red after one drink",ICONARM,CYAN,16,MOREGENE+195,0,0,"One sip and they're the color of a beet.","ALDH2 alcohol flush",HOWONE,160,100,0,0 },
    { "Rosy nose",ICONARM,GRAY,32,MOREGENE+226,0,0,"Red cheeks and nose. People think it's whiskey.","Rosacea",HOWRUNS,600,60,0,1 },
    { "Sun burns inside",ICONARM,ORANGE,2,MOREGENE+257,-8,0,"Ten minutes of sun hurts like fire for two days.","Erythropoietic protoporphyria",HOWTWO,200,100,0,0 },
    { "Sun blisters",ICONARM,ORANGE,20,MOREGENE+288,-4,1,"Blisters on the backs of the hands, and awful stomach aches.","Variegate porphyria",HOWONE,5,50,0,0 },
    { "Can't have any sun",ICONARM,RED,1,MOREGENE+10,-12,4,"Every bit of sun does damage that never heals. They work at night.","Xeroderma pigmentosum",HOWTWO,130,100,15,0 },
    { "Blushes",ICONARM,GRAY,5,MOREGENE+41,0,0,"Goes red when anybody says their name.","Easy blushing",HOWONE,1400,100,0,1 },
    { "Hives from the cold",ICONARM,ORANGE,0,MOREGENE+72,-4,1,"A cold wind gives them a rash, a fever and sore joints.","Familial cold urticaria",HOWONE,4,100,0,0 },
    { "Skin you can write on",ICONARM,CYAN,12,MOREGENE+103,0,0,"Scratch them and it stays up for an hour. Good for lists.","Dermatographia",HOWONE,260,100,0,0 },
    { "No fingerprints",ICONARM,CYAN,0,MOREGENE+134,0,0,"Perfectly smooth fingertips. The sheriff has thoughts about it.","Adermatoglyphia",HOWONE,3,100,0,0 },
    { "Shoulder dimples",ICONARM,CYAN,0,MOREGENE+165,0,0,"A dimple on the back of each shoulder.","Supraspinous dimples",HOWONE,25,100,0,0 },
    { "Never tans",ICONARM,CYAN,2,MOREGENE+196,0,0,"Red in June, peeling in July and white again in August.","MC1R variant",HOWTWO,1600,100,0,0 },
    { "Skin tags",ICONARM,GRAY,40,MOREGENE+227,0,0,"Little flaps on the neck. The hens peck at them.","Acrochordons",HOWONE,900,100,0,1 },
    { "Fatty lumps",ICONARM,CYAN,30,MOREGENE+258,0,0,"Soft lumps under the skin of the arms. They don't hurt.","Familial multiple lipomatosis",HOWONE,18,100,0,0 },
    { "Loose skin",ICONARM,ORANGE,0,MOREGENE+289,-1,1,"It hangs like somebody else's coat. They looked 60 when they were 6.","Cutis laxa",HOWTWO,170,100,0,0 },
    { "Boils",ICONARM,ORANGE,16,MOREGENE+11,-3,1,"Sore lumps that come back in the same places.","Hidradenitis suppurativa",HOWONE,22,70,0,0 },
    { "Hitchhiker's thumb",ICONHAND,GRAY,0,MOREGENE+42,0,0,"The end of the thumb bends way back.","Distal hyperextensibility",HOWTWO,4800,100,0,1 },
    { "Stub thumbs",ICONHAND,CYAN,0,MOREGENE+73,0,0,"Short, wide thumbs. They fit thimbles that nobody else can use.","Brachydactyly type D",HOWONE,150,90,0,0 },
    { "Short fingers",ICONHAND,CYAN,0,MOREGENE+104,0,0,"Every finger is missing a bit in the middle.","Brachydactyly type A1",HOWONE,14,100,0,0 },
    { "Crooked pinkies",ICONHAND,CYAN,0,MOREGENE+135,0,0,"The little fingers lean in, like they're listening.","Clinodactyly",HOWONE,260,100,0,0 },
    { "Bent pinkies",ICONHAND,CYAN,10,MOREGENE+166,0,0,"The little fingers never straighten out. They look polite at tea.","Camptodactyly",HOWONE,70,70,0,0 },
    { "Joined fingers",ICONHAND,ORANGE,0,MOREGENE+197,-1,0,"Two fingers grew together, so mittens work better.","Syndactyly",HOWONE,15,80,0,0 },
    { "Extra thumb",ICONHAND,CYAN,0,MOREGENE+228,0,0,"Two thumbs on one hand. All three of them work.","Preaxial polydactyly",HOWONE,8,80,0,0 },
    { "Split hands",ICONHAND,ORANGE,0,MOREGENE+259,-3,0,"The middle fingers aren't there. They hold a rake better than you.","Ectrodactyly",HOWONE,3,70,0,0 },
    { "Long ring finger",ICONHAND,GRAY,0,MOREGENE+290,0,0,"The ring finger is longer than the pointing one.","Digit ratio",HOWONE,3600,100,0,1 },
    { "One line on the palm",ICONHAND,CYAN,0,MOREGENE+12,0,0,"Just one line all the way across. The fortune teller gave up.","Single palmar crease",HOWONE,170,100,0,0 },
    { "Curled fingers",ICONHAND,ORANGE,52,MOREGENE+43,-2,0,"The last two fingers curl into the palm and stay there.","Dupuytren contracture",HOWRUNS,260,50,0,0 },
    { "Spoon nails",ICONHAND,CYAN,2,MOREGENE+74,0,0,"Their nails dip in the middle. They'd hold a drop of water.","Hereditary koilonychia",HOWONE,25,100,0,0 },
    { "White nails",ICONHAND,CYAN,0,MOREGENE+105,0,0,"Every nail is white as milk.","Hereditary leukonychia",HOWONE,6,100,0,0 },
    { "No nails",ICONHAND,ORANGE,0,MOREGENE+136,-1,0,"No fingernails and no toenails. Can't pick up a dime.","Anonychia congenita",HOWTWO,160,100,0,0 },
    { "No kneecaps",ICONHAND,ORANGE,0,MOREGENE+167,-4,0,"Tiny nails, and kneecaps that are small or missing.","Nail-patella syndrome",HOWONE,3,100,2,0 },
    { "Thick nails",ICONHAND,ORANGE,1,MOREGENE+198,-3,0,"Nails like horn, and sore feet to go with them.","Pachyonychia congenita",HOWONE,4,100,0,0 },
    { "Drumstick fingers",ICONHAND,CYAN,14,MOREGENE+229,0,0,"Round, wide fingertips. The doctor listened to their chest for an hour.","Familial digital clubbing",HOWONE,20,100,0,0 },
    { "Double-jointed",ICONHAND,GRAY,0,MOREGENE+260,0,0,"Puts a foot behind their head at parties.","Joint hypermobility",HOWONE,700,100,0,1 },
    { "Shaky hands",ICONHAND,ORANGE,42,MOREGENE+291,-3,0,"Their hands shake when they pour. A drink helps, so they say.","Essential tremor",HOWONE,130,80,0,0 },
    { "Mirror hands",ICONHAND,ORANGE,0,MOREGENE+13,-1,0,"What one hand does, the other one does too. Milking goes fast.","Congenital mirror movements",HOWONE,4,70,0,0 },
    { "White fingers",ICONHAND,CYAN,15,MOREGENE+44,0,0,"Their fingers go white and numb when it's cold out.","Raynaud phenomenon",HOWRUNS,260,70,0,0 },
    { "Left thumb on top",ICONHAND,GRAY,0,MOREGENE+75,0,0,"When they fold their hands, the left thumb's on top. Try it the other way.","Hand clasping",HOWONE,3000,100,0,1 },
    { "Left arm on top",ICONHAND,GRAY,0,MOREGENE+106,0,0,"When they cross their arms, the left one goes over.","Arm folding",HOWONE,3300,100,0,1 },
    { "Short ring finger",ICONHAND,ORANGE,3,MOREGENE+137,-3,0,"Short, round-faced and gets cramps.","Pseudohypoparathyroidism type 1A",HOWMOMS,6,100,0,0 },
    { "Flat feet",ICONBOOT,GRAY,4,MOREGENE+168,0,0,"Their footprints are the whole foot. The army wouldn't care.","Pes planus",HOWONE,900,100,0,1 },
    { "High arches",ICONBOOT,GRAY,8,MOREGENE+199,0,0,"You could run a mouse under there.","Pes cavus",HOWONE,400,100,0,1 },
    { "Long second toe",ICONBOOT,GRAY,0,MOREGENE+230,0,0,"It sticks out past the big one and gets stubbed first.","Morton's toe",HOWONE,1100,100,0,1 },
    { "Sandal gap",ICONBOOT,CYAN,0,MOREGENE+261,0,0,"A wide space after the big toe. Good for holding a pencil.","Hallucal gap",HOWONE,210,100,0,0 },
    { "Bunions",ICONBOOT,ORANGE,40,MOREGENE+292,-1,0,"The big toe leans over on the other ones. Boots are the enemy.","Hallux valgus",HOWRUNS,900,70,0,1 },
    { "Restless legs",ICONBOOT,ORANGE,32,MOREGENE+14,-1,0,"Their legs want to get up and walk as soon as they lie down.","Restless legs syndrome",HOWRUNS,350,70,0,0 },
    { "Bowlegs",ICONBOOT,ORANGE,2,MOREGENE+314,-4,0,"Soft bones that bent when they started walking. Cod liver oil doesn't help.","X-linked hypophosphatemia",HOWXONE,4,100,0,0 },
    { "Knock-knees",ICONBOOT,GRAY,4,MOREGENE+45,0,0,"Their knees say hello with every step.","Genu valgum",HOWONE,300,100,0,1 },
    { "Walks on their toes",ICONBOOT,CYAN,2,MOREGENE+76,0,0,"Always has. Very quiet in a house.","Idiopathic toe walking",HOWONE,130,100,0,0 },
    { "Curly toes",ICONBOOT,GRAY,2,MOREGENE+107,0,0,"The little toes are tucked under the ones next to them.","Curly toe deformity",HOWONE,400,100,0,1 },
    { "Varicose veins",ICONBOOT,ORANGE,42,MOREGENE+138,-1,0,"Blue ropes down the legs. They know when it's going to rain.","",HOWRUNS,1300,60,0,1 },
    { "Swollen legs",ICONBOOT,ORANGE,0,MOREGENE+169,-4,1,"Their legs have been swollen since they were born.","Milroy disease",HOWONE,3,90,0,0 },
    { "Loose hips",ICONBOOT,ORANGE,0,MOREGENE+200,-3,0,"A hip that never sat right, so they sway when they walk.","Hip dysplasia",HOWRUNS,45,80,0,0 },
    { "Slipping kneecaps",ICONBOOT,ORANGE,12,MOREGENE+231,-2,0,"A kneecap wanders off, and they push it back.","Familial patellar dislocation",HOWONE,40,70,0,0 },
    { "Thin ankles",ICONBOOT,ORANGE,16,MOREGENE+262,-7,0,"The nerves to the feet and hands get weak. They step high so they don't trip.","Charcot-Marie-Tooth disease",HOWONE,15,100,0,0 },
    { "Brittle bones",ICONCANE,RED,0,MOREGENE+293,-12,1,"Bones break from almost nothing. The whites of their eyes are blue.","Osteogenesis imperfecta",HOWONE,4,100,3,0 },
    { "Heavy bones",ICONCANE,GREEN,0,MOREGENE+15,3,0,"Never broke one. Sinks like an anvil.","LRP5 high bone mass",HOWONE,9,100,0,0 },
    { "Crooked spine",ICONCANE,ORANGE,11,MOREGENE+46,-3,0,"Their back curves to the side. Shirts hang funny.","Scoliosis",HOWRUNS,160,80,0,0 },
    { "Round back",ICONCANE,ORANGE,14,MOREGENE+77,-2,0,"It started in school, and it wasn't from slouching.","Scheuermann disease",HOWONE,130,90,0,0 },
    { "Stiff spine",ICONCANE,ORANGE,26,MOREGENE+108,-7,0,"The bones of their back are growing together. Mornings are the worst.","Ankylosing spondylitis",HOWRUNS,70,40,2,0 },
    { "Bad joints",ICONCANE,ORANGE,56,MOREGENE+139,-3,0,"Knees that sound like gravel.","Osteoarthritis",HOWRUNS,1100,60,0,0 },
    { "Swollen joints",ICONCANE,ORANGE,40,MOREGENE+170,-8,2,"Hot, swollen hands every morning. Some months are better.","Rheumatoid arthritis",HOWRUNS,100,50,3,0 },
    { "Gout",ICONCANE,ORANGE,42,MOREGENE+201,-4,0,"A big toe that hurts so much the bedsheet's too heavy.","Hyperuricemia",HOWRUNS,220,50,1,0 },
    { "Bony bumps",ICONCANE,ORANGE,6,MOREGENE+232,-2,0,"Hard knobs near the ends of their bones.","Hereditary multiple osteochondromas",HOWONE,5,100,0,0 },
    { "No collarbones",ICONCANE,ORANGE,0,MOREGENE+263,-2,0,"Can touch their shoulders together in front. Fits down any chimney.","Cleidocranial dysplasia",HOWONE,4,100,0,0 },
    { "Sunken chest",ICONCANE,CYAN,2,MOREGENE+294,0,0,"There's a dip in the middle. You could eat soup out of it.","Pectus excavatum",HOWONE,100,100,0,0 },
    { "Pigeon chest",ICONCANE,CYAN,10,MOREGENE+16,0,0,"The breastbone sticks out like the front of a boat.","Pectus carinatum",HOWONE,45,100,0,0 },
    { "Extra rib",ICONCANE,CYAN,0,MOREGENE+47,0,0,"One more than everybody else, up by the neck.","Cervical rib",HOWONE,60,100,0,0 },
    { "Short neck",ICONCANE,ORANGE,0,MOREGENE+78,-2,0,"Some neck bones grew together. They turn all of themselves to look.","Klippel-Feil syndrome",HOWONE,4,80,0,0 },
    { "Small all over",ICONCANE,ORANGE,3,MOREGENE+109,-4,0,"Never got big, but everything's the right shape. Rides any pony.","Growth hormone deficiency",HOWTWO,180,100,0,0 },
    { "Giant",ICONCANE,GREEN,16,MOREGENE+140,4,1,"Still growing at 25. Ducks under every door in town.","Familial acromegaly",HOWONE,3,60,10,0 },
    { "Bad back",ICONCANE,ORANGE,45,MOREGENE+171,-2,0,"Picked up a bucket in 40 different ways, and none of them were right.","Lumbar disc disease",HOWRUNS,800,60,0,0 },
    { "Thin bones",ICONCANE,ORANGE,66,MOREGENE+202,-2,0,"Getting shorter every year. A fall is serious now.","Osteoporosis",HOWRUNS,330,100,1,0 },
    { "Stuck forearms",ICONCANE,ORANGE,0,MOREGENE+233,-1,0,"Can't turn their palms up. Bad at getting change.","Radioulnar synostosis",HOWONE,5,100,0,0 },
    { "Double muscle",ICONBOLT,GREEN,0,MOREGENE+264,8,0,"Twice the muscle since they were a baby. Never once lifted a thing for it.","Myostatin-related muscle hypertrophy",HOWONE,9,100,0,0 },
    { "Slow to let go",ICONBOLT,ORANGE,3,MOREGENE+295,-3,0,"Their muscles lock up when they start. Handshakes go on a while.","Myotonia congenita",HOWTWO,220,100,0,0 },
    { "Weak hips",ICONBOLT,RED,20,MOREGENE+17,-13,0,"Their hips and shoulders get weaker every year.","Limb-girdle muscular dystrophy",HOWTWO,200,100,4,0 },
    { "Weak legs",ICONBOLT,RED,14,MOREGENE+315,-13,1,"The muscles in the legs wear away slowly.","Becker muscular dystrophy",HOWX,14,100,14,0 },
    { "Weakening hands",ICONBOLT,RED,26,MOREGENE+48,-10,1,"Weak hands that won't open quickly, and a tired face.","Myotonic dystrophy",HOWONE,4,90,8,0 },
    { "Can't move mornings",ICONBOLT,ORANGE,13,MOREGENE+79,-4,0,"Wakes up some days and can't move until noon. Big suppers bring it on.","Hypokalemic periodic paralysis",HOWONE,5,80,0,0 },
    { "Losing their balance",ICONBOLT,RED,12,MOREGENE+110,-18,2,"Unsteady since they were 12, and it only goes one way.","Friedreich ataxia",HOWTWO,120,100,20,0 },
    { "Unsteady late",ICONBOLT,RED,38,MOREGENE+141,-13,1,"Walks like the ground is a boat. One of their parents did too.","Spinocerebellar ataxia",HOWONE,3,100,6,0 },
    { "Stiff legs",ICONBOLT,ORANGE,27,MOREGENE+172,-9,0,"Legs that get stiffer each year. They walk with two canes.","Hereditary spastic paraplegia",HOWONE,4,90,0,0 },
    { "Twisting cramps",ICONBOLT,ORANGE,12,MOREGENE+203,-7,0,"A foot or a neck that turns by itself and holds there.","Dystonia",HOWONE,7,40,0,0 },
    { "Tics",ICONBOLT,CYAN,7,MOREGENE+234,0,0,"Blinks, sniffs and says a word now and then. It's not on purpose.","Tourette syndrome",HOWRUNS,70,70,0,0 },
    { "Feels no pain",ICONBOLT,ORANGE,0,MOREGENE+265,-2,4,"Never has. They have to check themselves for cuts every night.","Congenital insensitivity to pain",HOWTWO,150,100,6,0 },
    { "Wasting nerves",ICONBOLT,RED,52,MOREGENE+296,-28,5,"Their muscles are giving out, and their mind isn't.","Amyotrophic lateral sclerosis",HOWONE,3,80,20,0 },
    { "Slow and shaky",ICONBOLT,RED,61,MOREGENE+18,-14,2,"Small steps, a still face and one hand that shakes at rest.","Parkinson disease",HOWRUNS,30,50,5,0 },
    { "Numb hands",ICONBOLT,ORANGE,20,MOREGENE+49,-2,0,"Leans on an elbow and loses the hand for a week.","Pressure palsies",HOWONE,6,90,0,0 },
    { "Tingling hands",ICONBOLT,ORANGE,42,MOREGENE+80,-2,0,"Shakes their hands awake every night.","Carpal tunnel syndrome",HOWRUNS,160,70,0,0 },
    { "Migraines",ICONBOLT,ORANGE,14,MOREGENE+111,-1,0,"Sees zigzags and then lies in the dark for a day.","Migraine",HOWRUNS,700,70,0,1 },
    { "Long-distance legs",ICONBOLT,GRAY,6,MOREGENE+142,0,0,"Can't sprint at all. Can walk to Kansas.","ACTN3 deficiency",HOWTWO,4200,100,0,1 },
    { "Jumps at noises",ICONBOLT,ORANGE,0,MOREGENE+173,-1,0,"A dropped spoon knocks them flat. Goes stiff as a board.","Hereditary hyperekplexia",HOWONE,6,100,0,0 },
    { "Gets a second wind",ICONBOLT,ORANGE,12,MOREGENE+204,-5,0,"Cramps up in ten minutes of work. Then it stops and they're fine.","McArdle disease",HOWTWO,200,100,0,0 },
    { "No ether",ICONBOLT,ORANGE,0,MOREGENE+235,0,0,"Ether could kill them. They won't know until somebody tries it.","Malignant hyperthermia",HOWONE,6,100,1,0 },
    { "Sickle cells",ICONDROP,RED,1,MOREGENE+266,-12,5,"Blood cells bent like a sickle, and days of bad pain. One copy keeps the ague away.","Sickle cell disease",HOWTWO,170,100,10,0 },
    { "Thin blood",ICONDROP,ORANGE,1,MOREGENE+297,-8,3,"Pale and worn out from the start.","Beta thalassemia",HOWTWO,150,100,7,0 },
    { "Beans make them ill",ICONDROP,CYAN,1,MOREGENE+316,0,0,"Broad beans turn them yellow for a week. It's one bean and not the others.","G6PD deficiency",HOWX,180,100,0,0 },
    { "Round blood cells",ICONDROP,ORANGE,2,MOREGENE+19,-4,1,"Goes yellow and tired when they catch a cold.","Hereditary spherocytosis",HOWONE,8,90,0,0 },
    { "Bruises easily",ICONDROP,ORANGE,2,MOREGENE+50,-1,0,"Nosebleeds that last through breakfast.","Von Willebrand disease",HOWONE,60,70,0,0 },
    { "Clots",ICONDROP,ORANGE,36,MOREGENE+81,-1,1,"Their blood clots too well. Long wagon rides are bad for them.","Factor V Leiden",HOWRUNS,250,30,3,0 },
    { "Too much iron",ICONDROP,ORANGE,42,MOREGENE+112,-4,1,"Their body keeps all the iron it eats. The skin goes bronze.","Hereditary hemochromatosis",HOWTWO,650,60,5,0 },
    { "Yellow eyes at times",ICONDROP,GRAY,14,MOREGENE+143,0,0,"The whites of their eyes go yellow when they skip lunch. It's harmless.","Gilbert syndrome",HOWTWO,2700,100,0,1 },
    { "Bleeds after cuts",ICONDROP,ORANGE,2,MOREGENE+174,-1,0,"A pulled tooth bleeds for two days.","Factor XI deficiency",HOWTWO,210,100,0,0 },
    { "Leg clots",ICONDROP,ORANGE,24,MOREGENE+205,-1,1,"A leg swells up and they have to lie down for a month.","Protein C deficiency",HOWONE,10,50,4,0 },
    { "Strong red blood",ICONDROP,GREEN,10,MOREGENE+236,5,0,"Red in the face and never out of breath.","Primary familial polycythemia",HOWONE,9,100,0,0 },
    { "Gray platelets",ICONDROP,ORANGE,1,MOREGENE+267,-2,0,"Big purple bruises from nothing much.","Gray platelet syndrome",HOWTWO,130,100,0,0 },
    { "Iron won't stay",ICONDROP,ORANGE,2,MOREGENE+298,-6,1,"Pale however much liver they eat. They've eaten a lot of liver.","Iron-refractory anemia",HOWTWO,160,100,0,0 },
    { "Fatty blood",ICONDROP,RED,32,MOREGENE+20,-1,0,"Yellow lumps by the eyes. The family's hearts give out around 50.","Familial hypercholesterolemia",HOWONE,20,100,10,0 },
    { "Clean arteries",ICONDROP,GREEN,0,MOREGENE+51,0,0,"Eats a pound of butter a week and nothing happens.","Hypobetalipoproteinemia",HOWONE,60,100,-4,0 },
    { "Pale and sore-tongued",ICONDROP,ORANGE,52,MOREGENE+82,-8,1,"A red tongue, numb feet and no strength. Raw liver helps, oddly.","Pernicious anemia",HOWRUNS,45,50,6,0 },
    { "Nosebleeds",ICONDROP,ORANGE,13,MOREGENE+113,-3,1,"Tiny red spots on the lips and a nosebleed every day.","Hereditary hemorrhagic telangiectasia",HOWONE,6,90,3,0 },
    { "Milk makes them ill",ICONPOT,GRAY,7,MOREGENE+144,0,0,"One glass and they're in bed. Cheese is all right.","Lactose intolerance",HOWTWO,3700,100,0,1 },
    { "Bread makes them ill",ICONPOT,ORANGE,3,MOREGENE+175,-4,1,"Wheat flattens them. Corn's fine.","Celiac disease",HOWRUNS,70,50,1,0 },
    { "Kidney stones",ICONPOT,ORANGE,20,MOREGENE+206,-4,0,"Says it's like giving birth to a brick.","Cystinuria",HOWTWO,210,100,0,0 },
    { "Kidney cysts",ICONPOT,RED,38,MOREGENE+237,-5,1,"Kidneys full of bubbles that get bigger every year.","Polycystic kidney disease",HOWONE,10,100,9,0 },
    { "Gallstones",ICONPOT,ORANGE,42,MOREGENE+268,-1,0,"One plate of bacon and they're on the floor.","",HOWRUNS,600,50,0,1 },
    { "Hernia",ICONPOT,ORANGE,22,MOREGENE+299,-3,0,"Something's poking out that should be in. They wear a truss.","Inguinal hernia",HOWRUNS,350,50,0,0 },
    { "Black water",ICONPOT,ORANGE,28,MOREGENE+21,-2,0,"What's in the chamber pot turns black by morning. Their back aches too.","Alkaptonuria",HOWTWO,210,100,0,0 },
    { "Red after beets",ICONPOT,GRAY,2,MOREGENE+52,0,0,"One beet and they think they're dying.","Beeturia",HOWTWO,3300,100,0,1 },
    { "Copper eyes",ICONPOT,RED,16,MOREGENE+83,-8,2,"A copper ring around each eye, shaky hands and a bad liver.","Wilson disease",HOWTWO,150,100,10,0 },
    { "Rough gut",ICONPOT,ORANGE,18,MOREGENE+114,-5,2,"Bad weeks and good weeks. They know every outhouse in the county.","Crohn disease",HOWRUNS,45,40,3,0 },
    { "Goiter",ICONPOT,ORANGE,28,MOREGENE+145,-1,0,"A swelling in the neck the size of an apple.","Familial goiter",HOWONE,100,80,0,0 },
    { "Racing blood",ICONPOT,ORANGE,30,MOREGENE+176,-3,1,"Thin, hot and jumpy, with eyes that stick out.","Graves disease",HOWRUNS,70,50,2,0 },
    { "Slow blood",ICONPOT,ORANGE,36,MOREGENE+207,-4,0,"Always cold and always tired. Wears a coat in July.","Hashimoto thyroiditis",HOWRUNS,140,50,0,0 },
    { "Belly pains",ICONPOT,ORANGE,19,MOREGENE+238,-5,1,"Days of awful pain, and their water goes the color of wine.","Acute intermittent porphyria",HOWONE,7,30,1,0 },
    { "Sweets make them ill",ICONPOT,CYAN,1,MOREGENE+269,0,0,"One bite of cake and they're sick. Best teeth in town.","Hereditary fructose intolerance",HOWTWO,210,100,0,0 },
    { "Drinks a bucket a day",ICONPOT,ORANGE,0,MOREGENE+317,-3,1,"Always thirsty, and always looking for a tree.","Arginine vasopressin resistance",HOWX,6,100,0,0 },
    { "Fever every month",ICONPOT,ORANGE,6,MOREGENE+300,-4,2,"Three days of fever and belly pain, and then it's gone again.","Familial Mediterranean fever",HOWTWO,190,100,0,0 },
    { "Bad pancreas",ICONPOT,ORANGE,13,MOREGENE+22,-6,1,"Pain straight through to the back after a big meal.","Hereditary pancreatitis",HOWONE,4,80,6,0 },
    { "Everything's backwards",ICONPOT,CYAN,0,MOREGENE+53,0,0,"Heart on the right and liver on the left. Works fine.","Situs inversus",HOWTWO,190,50,0,0 },
    { "Wagon-sick",ICONPOT,GRAY,3,MOREGENE+84,0,0,"Green by the end of the driveway.","Motion sickness",HOWRUNS,1300,100,0,1 },
    { "Burning hands",ICONPOT,RED,10,MOREGENE+318,-5,1,"Burning pain in the hands and feet, and little red dots.","Fabry disease",HOWX,6,100,12,0 },
    { "Big belly",ICONPOT,ORANGE,20,MOREGENE+115,-6,1,"A swollen spleen, sore bones and easy bruises.","Gaucher disease",HOWTWO,180,100,4,0 },
    { "Stomach ulcers",ICONPOT,ORANGE,32,MOREGENE+146,-2,0,"Milk helps. Whiskey doesn't, but they keep checking.","Peptic ulcer",HOWRUNS,350,50,1,0 },
    { "Polyps",ICONPOT,RED,26,MOREGENE+177,-3,1,"The family dies of the bowel before 50, one after another.","Familial adenomatous polyposis",HOWONE,3,100,18,0 },
    { "Smells of fish",ICONPOT,CYAN,1,MOREGENE+208,0,0,"Washes twice a day and still smells like a pier.","Trimethylaminuria",HOWTWO,230,100,0,0 },
    { "Can't burp",ICONPOT,CYAN,0,MOREGENE+239,0,0,"Never has. It gurgles instead. You can hear it in church.","Cricopharyngeal dysfunction",HOWONE,40,100,0,0 },
    { "Swells up",ICONPOT,ORANGE,9,MOREGENE+270,-3,1,"A lip, a hand or the throat swells for three days.","Hereditary angioedema",HOWONE,4,90,3,0 },
    { "Asthma",ICONHEART,ORANGE,3,MOREGENE+301,-3,2,"Wheezes in the hayloft, and in the cold, and at the cat.","Allergic asthma",HOWRUNS,350,60,0,0 },
    { "Hay fever",ICONHEART,GRAY,6,MOREGENE+23,0,0,"A farmer who sneezes at farms.","Allergic rhinitis",HOWRUNS,900,80,0,1 },
    { "High blood pressure",ICONHEART,ORANGE,46,MOREGENE+54,-1,0,"Feels fine. That's what makes it dangerous.","Essential hypertension",HOWRUNS,900,60,4,1 },
    { "Skipping heart",ICONHEART,ORANGE,54,MOREGENE+85,-3,0,"Their pulse has no idea what song it's playing.","Atrial fibrillation",HOWRUNS,70,60,3,0 },
    { "Thick heart",ICONHEART,RED,20,MOREGENE+116,-3,0,"The heart muscle's too thick. Running is a bad idea.","Hypertrophic cardiomyopathy",HOWONE,20,70,9,0 },
    { "Drops down fainting",ICONHEART,ORANGE,9,MOREGENE+147,-1,0,"A fright or a cold swim can stop their heart for a second.","Long QT syndrome",HOWONE,7,60,7,0 },
    { "Faints at blood",ICONHEART,GRAY,6,MOREGENE+178,0,0,"One look at a cut finger and they're on the floor.","Vasovagal syncope",HOWONE,450,100,0,1 },
    { "Clicking heart",ICONHEART,CYAN,16,MOREGENE+209,0,0,"The doctor can hear a little click. It doesn't mean much.","Mitral valve prolapse",HOWONE,160,90,0,0 },
    { "Tight lungs",ICONHEART,RED,32,MOREGENE+240,-14,2,"Out of breath from buttoning a shirt.","Pulmonary arterial hypertension",HOWONE,3,60,14,0 },
    { "Weak artery",ICONHEART,RED,36,MOREGENE+271,0,0,"The big artery by the heart is stretched thin. Nobody knows yet.","Familial aortic aneurysm",HOWONE,6,80,9,0 },
    { "Small strokes",ICONHEART,RED,46,MOREGENE+302,-8,1,"Bad headaches, then little strokes. Their mother had them too.","CADASIL",HOWONE,2,100,9,0 },
    { "Weak lungs late",ICONHEART,ORANGE,37,MOREGENE+24,-7,4,"Short of breath by 40. Pipe smoke makes it much worse.","Alpha-1 antitrypsin deficiency",HOWTWO,230,100,7,0 },
    { "Slow strong heart",ICONHEART,GREEN,14,MOREGENE+55,2,0,"Fifty beats a minute. The doctor checked twice.","Low resting heart rate",HOWRUNS,180,100,0,0 },
    { "Big lungs",ICONHEART,GREEN,14,MOREGENE+86,2,0,"Can hold a note until the preacher sits down.","High lung capacity",HOWRUNS,220,100,0,0 },
    { "Fathers' heart",ICONHEART,ORANGE,50,MOREGENE+343,0,0,"The men have heart attacks early, one after another.","Haplogroup I",HOWFATHERS,1500,100,2,1 },
    { "Tastes bitter things",ICONFLOWER,GRAY,3,MOREGENE+117,0,0,"Turnip greens taste terrible to them. They aren't being difficult.","TAS2R38 tasting",HOWONE,4300,100,0,1 },
    { "Sweet tooth",ICONFLOWER,GRAY,2,MOREGENE+148,0,0,"The sugar's been moved to a higher shelf.","FGF21 variant",HOWONE,1900,100,0,1 },
    { "Cilantro is soap",ICONFLOWER,GRAY,4,MOREGENE+179,0,0,"One leaf in the soup and it tastes like wash day.","OR6A2 variant",HOWTWO,3500,100,0,1 },
    { "Can't smell",ICONFLOWER,CYAN,0,MOREGENE+210,0,0,"Never smelled a thing. Gets sent to clean the pigpen.","Congenital anosmia",HOWONE,6,100,0,0 },
    { "Smells the asparagus",ICONFLOWER,GRAY,4,MOREGENE+241,0,0,"Knows who had it for supper.","Asparagus odor detection",HOWONE,3300,100,0,1 },
    { "Can't smell violets",ICONFLOWER,GRAY,3,MOREGENE+272,0,0,"To them it's just a small purple weed.","Beta-ionone anosmia",HOWTWO,5800,100,0,1 },
    { "Can't smell pigs",ICONFLOWER,GRAY,3,MOREGENE+303,0,0,"One of the smells in a boar isn't there for them. Lucky, out here.","Androstenone anosmia",HOWTWO,5200,100,0,1 },
    { "Can't smell skunks",ICONFLOWER,CYAN,3,MOREGENE+25,0,0,"The dog sleeps in their room when nobody else will have it.","Butyl mercaptan anosmia",HOWTWO,350,100,0,0 },
    { "Likes it hot",ICONFLOWER,GRAY,8,MOREGENE+56,0,0,"Puts pepper on pie.","TRPV1 variant",HOWONE,700,100,0,1 },
    { "Salts everything",ICONFLOWER,GRAY,6,MOREGENE+87,0,0,"Salts it, tastes it and salts it.","SCN salt preference",HOWONE,1300,100,0,1 },
    { "Coffee does nothing",ICONFLOWER,GRAY,14,MOREGENE+118,0,0,"Two cups at ten at night, and then sleeps like a log.","CYP1A2 fast metabolism",HOWTWO,6300,100,0,1 },
    { "Coffee keeps them up",ICONFLOWER,GRAY,14,MOREGENE+149,0,0,"One cup at noon and they'll be counting beams all night.","ADORA2A variant",HOWTWO,3900,100,0,1 },
    { "Can't smell almonds",ICONFLOWER,GRAY,3,MOREGENE+180,0,0,"Cyanide smells like bitter almonds, and they'd never know.","Cyanide anosmia",HOWTWO,4300,100,0,1 },
    { "Needs little sleep",ICONZZZ,GREEN,10,MOREGENE+211,5,0,"Four hours a night and wide awake. The barn has been painted twice.","Familial natural short sleep",HOWONE,14,100,0,0 },
    { "Night owl",ICONZZZ,GRAY,14,MOREGENE+242,0,0,"Useless until ten. Does their best thinking at midnight.","Delayed sleep phase",HOWONE,500,100,0,1 },
    { "Sleepwalks",ICONZZZ,CYAN,4,MOREGENE+273,0,0,"They found them in the corn again.","Somnambulism",HOWONE,400,70,0,0 },
    { "Talks in their sleep",ICONZZZ,GRAY,3,MOREGENE+304,0,0,"Mostly prices.","Somniloquy",HOWONE,700,100,0,1 },
    { "Grinds their teeth",ICONZZZ,GRAY,5,MOREGENE+26,0,0,"You can hear it through the wall.","Bruxism",HOWONE,600,100,0,1 },
    { "Falls asleep",ICONZZZ,ORANGE,15,MOREGENE+57,-6,0,"Laughs hard and falls over asleep. It's better not to be funny.","Narcolepsy",HOWRUNS,7,60,0,0 },
    { "Can't sleep anymore",ICONZZZ,RED,48,MOREGENE+88,-28,8,"They stopped sleeping, and there's nothing that helps.","Fatal familial insomnia",HOWONE,1,100,25,0 },
    { "Snores",ICONZZZ,GRAY,28,MOREGENE+119,0,0,"The horses moved to the far side of the barn.","Habitual snoring",HOWRUNS,1500,100,0,1 },
    { "Night terrors",ICONZZZ,GRAY,3,MOREGENE+150,0,0,"Screams at two in the morning and doesn't remember it.","Sleep terrors",HOWONE,280,100,0,1 },
    { "Sleeps through it",ICONZZZ,GRAY,2,MOREGENE+181,0,0,"The barn burned down once. They heard about it at breakfast.","Deep sleep",HOWTWO,2900,100,0,1 },
    { "Wakes up frozen",ICONZZZ,GRAY,14,MOREGENE+212,0,0,"Awake, but can't move, and sure there's somebody in the room.","Sleep paralysis",HOWONE,400,100,0,1 },
    { "Letters move around",ICONCANDLE,GRAY,6,MOREGENE+243,0,0,"Reading's slow work. Ask them to fix a clock, though.","Dyslexia",HOWRUNS,380,100,0,1 },
    { "Can't tell faces",ICONCANDLE,CYAN,4,MOREGENE+274,0,0,"Knows you by your walk and your hat. Don't change hats.","Prosopagnosia",HOWONE,120,100,0,0 },
    { "Words have colors",ICONCANDLE,CYAN,5,MOREGENE+305,0,0,"Tuesday is green. It always has been.","Synesthesia",HOWONE,220,100,0,0 },
    { "No pictures in mind",ICONCANDLE,CYAN,6,MOREGENE+27,0,0,"Told to picture a horse, they just think the word horse.","Aphantasia",HOWONE,200,100,0,0 },
    { "Stutters",ICONCANDLE,CYAN,4,MOREGENE+58,0,0,"Not when they sing.","Developmental stuttering",HOWONE,190,70,0,0 },
    { "Black moods",ICONCANDLE,ORANGE,17,MOREGENE+89,-4,1,"Weeks when getting out of bed is the whole day's work.","Major depression",HOWRUNS,500,50,0,0 },
    { "Highs and lows",ICONCANDLE,ORANGE,20,MOREGENE+120,-3,0,"Builds half a barn in a week, and then can't look at it for a month.","Bipolar disorder",HOWRUNS,110,60,0,0 },
    { "Can't sit still",ICONCANDLE,GRAY,5,MOREGENE+151,0,0,"Starts nine things and finishes three. They're good ones.","Attention deficit hyperactivity",HOWRUNS,500,80,0,1 },
    { "Knows one thing well",ICONCANDLE,CYAN,3,MOREGENE+182,0,0,"Ask about trains. Clear your afternoon first.","Autism spectrum",HOWRUNS,130,80,0,0 },
    { "Checks it twice",ICONCANDLE,ORANGE,13,MOREGENE+213,-1,0,"The gate's shut. They've been back out to look four times.","Obsessive-compulsive disorder",HOWRUNS,130,70,0,0 },
    { "Hates high places",ICONCANDLE,GRAY,6,MOREGENE+244,0,0,"Somebody else does the roof.","Acrophobia",HOWRUNS,450,80,0,1 },
    { "Hates snakes",ICONCANDLE,GRAY,4,MOREGENE+275,0,0,"A piece of rope got them once.","Ophidiophobia",HOWRUNS,900,80,0,1 },
    { "Forgetting",ICONCANDLE,RED,69,MOREGENE+306,-14,2,"Asks where their mother is. It's kinder to say she's out back.","Alzheimer disease",HOWRUNS,420,50,4,0 },
    { "Winter gloom",ICONCANDLE,GRAY,16,MOREGENE+28,0,0,"Sad from November to the first robin.","Seasonal affective disorder",HOWRUNS,400,80,0,1 },
    { "Always lost",ICONCANDLE,CYAN,7,MOREGENE+59,0,0,"Has been late to their own house.","Topographical disorientation",HOWONE,140,100,0,0 },
    { "Never forgets",ICONCANDLE,GREEN,7,MOREGENE+90,2,0,"Knows what you said four winters ago, and what you were wearing.","Exceptional memory",HOWRUNS,150,100,0,0 },
    { "Numbers move around",ICONCANDLE,GRAY,7,MOREGENE+121,0,0,"Counts the change three times and gets three answers.","Dyscalculia",HOWRUNS,300,100,0,1 },
    { "Built to last",ICONSHIELD,GREEN,0,MOREGENE+152,0,0,"Their grandmother buried three doctors.","FOXO3 longevity variant",HOWTWO,2200,100,-4,0 },
    { "Old at 30",ICONSHIELD,RED,26,MOREGENE+183,-8,2,"Gray hair and cataracts at 30. Their body is in a hurry.","Werner syndrome",HOWTWO,130,100,16,0 },
    { "Catches everything",ICONSHIELD,ORANGE,3,MOREGENE+214,-3,12,"If it's going around, it's going around to them.","Common variable immunodeficiency",HOWONE,9,80,5,0 },
    { "Poison ivy? Fine.",ICONSHIELD,GRAY,3,MOREGENE+245,0,0,"Pulls it out bare-handed and won't stop bringing it up.","Urushiol tolerance",HOWTWO,3500,100,0,1 },
    { "Many cancers",ICONSHIELD,RED,30,MOREGENE+276,-2,1,"Lumps, young, in every generation of the family.","Li-Fraumeni syndrome",HOWONE,2,80,14,0 },
    { "Bowel cancer family",ICONSHIELD,RED,46,MOREGENE+307,-2,1,"Uncles and aunts all went the same way, around 50.","Lynch syndrome",HOWONE,16,60,8,0 },
    { "Breast cancer family",ICONSHIELD,RED,42,MOREGENE+29,-2,1,"Breast cancer, early, in a lot of the women in the family.","Hereditary breast and ovarian cancer",HOWWOMEN,18,60,8,0 },
    { "Stomach bugs skip them",ICONSHIELD,GREEN,0,MOREGENE+60,0,-1,"Everybody was sick after the church supper but them.","FUT2 nonsecretor",HOWTWO,4500,100,0,1 },
    { "Mosquitoes love them",ICONSHIELD,GRAY,2,MOREGENE+91,0,0,"Stand next to them in June and you'll be fine.","Mosquito attraction",HOWRUNS,1700,100,0,1 },
    { "Tall and loose",ICONSHIELD,RED,6,MOREGENE+122,-3,1,"Very tall, with long thin fingers and a weak heart.","Marfan syndrome",HOWONE,8,100,11,0 },
    { "Blue eyes, deaf ear",ICONSHIELD,ORANGE,0,MOREGENE+153,-2,0,"Bright blue eyes, a white lock, and one ear that doesn't work.","Waardenburg syndrome",HOWONE,5,80,0,0 },
    { "Lump in the neck",ICONSHIELD,ORANGE,32,MOREGENE+184,-1,0,"It grows slowly and it doesn't hurt.","Hereditary paraganglioma",HOWDADS,8,90,2,0 },
    { "Twitches and tires",ICONSHIELD,RED,16,MOREGENE+344,-10,1,"Jerking arms and weak legs.","Myoclonic epilepsy, ragged-red fibers",HOWMOTHERS,6,60,8,0 },
    { "Deaf and sweet",ICONSHIELD,ORANGE,36,MOREGENE+345,-6,2,"Sweet blood and bad hearing together.","Maternal diabetes and deafness",HOWMOTHERS,9,80,4,0 }
};
/* End comma spacing override */

/* where each part of the body starts in it */
#define GENEGROUPS 16
struct gene_group { const char* name;int from; };
const struct gene_group gene_groups[GENEGROUPS]={
    { "Eyes",25 },
    { "Ears",48 },
    { "Hair",64 },
    { "Face and mouth",81 },
    { "Skin",110 },
    { "Hands and nails",142 },
    { "Legs and feet",166 },
    { "Bones and joints",181 },
    { "Muscles and nerves",200 },
    { "Blood",221 },
    { "Insides",238 },
    { "Heart and lungs",265 },
    { "Taste and smell",280 },
    { "Sleep",293 },
    { "Mind",304 },
    { "Health",321 }
};

/* copies of the gene behind a trait, whichever set it's in */
int trait_copies(const struct person* p,int gene) {
    if (gene>=MOREGENE) { gene-=MOREGENE;return ((p->more[0][gene/31]>>gene%31)&1)+((p->more[1][gene/31]>>gene%31)&1); }
    return gene>=RAREGENE?rare_copies(p,gene-RAREGENE):gene_copies(p,gene);
}
int sickle_copy(const struct person* p) { return trait_copies(p,born_table[BORNSICKLE].gene)||trait_copies(p,born_table[BORNTHINBLOOD].gene); }
/* the big set. born_table says how many copies it takes and who from */
int more_with(const struct person* p,int trait) {
    const struct born_trait *info=&born_table[trait];
    int spot=(info->gene-MOREGENE)/31,bit=(info->gene-MOREGENE)%31,dad=(p->more[0][spot]>>bit)&1,mom=(p->more[1][spot]>>bit)&1,has=dad||mom;
    if (!has) { return 0; }
    switch (info->how) {
        case HOWTWO: { has=dad&&mom;break; }
        case HOWX: { has=mom&&(dad||!p->female);break; }
        case HOWDADS: { has=dad;break; }
        case HOWMOMS: { has=mom;break; }
        case HOWMEN: { has=!p->female;break; }
        case HOWWOMEN: { has=p->female;break; }
    }
    return has&&(p->style*37+trait*61)%100<info->show;
}
/* everything somebody starts with when nobody knows who their parents were */
void new_more(struct person* p) {
    int n,side,spot,bit;
    mem_set(p->more,0,sizeof(p->more));
    for (n=BORNMORE;n<BORNCOUNT;n++) {
        spot=(born_table[n].gene-MOREGENE)/31;bit=1<<(born_table[n].gene-MOREGENE)%31;
        for (side=0;side<2;side++) {
            if (rand_range(1,10000)>born_table[n].odds) { continue; }
            if (!side&&!p->female&&spot==MOREX) { continue; } /* a man only has the one X */
            if (spot==MOREOWN&&side!=(born_table[n].how==HOWMOTHERS)) { continue; }
            if (!side&&spot==MOREOWN&&p->female) { continue; }
            p->more[side][spot]|=bit;
        }
    }
}
/* one copy of the big set from a parent. Each int is a chromosome, and it switches sides once along the way or not at all */
void passed_more(const struct person* p,int baby_female,int odds,int* out) {
    int n,cut,side,mask;
    for (n=0;n<MOREX;n++) {
        side=rand_range(0,1);cut=rand_range(1,62);mask=cut>30?MASKGENE:(1<<cut)-1;
        out[n]=(p->more[side][n]&mask)|(p->more[!side][n]&~mask&MASKGENE);
    }
    if (rand_range(1,odds)==1) { out[rand_range(0,MOREX-1)]^=1<<rand_range(0,30); }
    if (p->female) {
        side=rand_range(0,1);cut=rand_range(1,30);mask=(1<<cut)-1;
        out[MOREX]=(p->more[side][MOREX]&mask)|(p->more[!side][MOREX]&~mask&MASKGENE);
        out[MOREOWN]=p->more[1][MOREOWN];
    } else {
        /* his only X goes to his daughters. His father's line goes to his sons */
        out[MOREX]=baby_female?p->more[1][MOREX]:0;
        out[MOREOWN]=baby_female?0:p->more[0][MOREOWN];
    }
}
int born_with(const struct person* p,int trait) {
    if (trait>=BORNMORE) { return more_with(p,trait); }
    switch (trait) {
        case BORNSTRONG: { return gene_sum(p,GENEMUSCLE)>=5; }
        case BORNSLIGHT: { return gene_sum(p,GENEMUSCLE)<=0; }
        case BORNCLEVER: { return gene_sum(p,GENEWITS)>=5; }
        case BORNHARDY: { return gene_sum(p,GENEHARDY)>=5; }
        case BORNLONG: { return gene_sum(p,GENELONG)>=5; }
        case BORNFINGERS: { return gene_copies(p,GENEFINGERS)>0; }
        case BORNSHORT: { return gene_copies(p,GENESHORT)>0; }
        case BORNFRAIL: { return gene_flaws(p)>=3; }
        case BORNDEAF: { return gene_copies(p,GENEDEAF)==2||rare_copies(p,RAREDEAF)==2; }
        case BORNFITS: { return gene_copies(p,GENEFITS)==2&&!rare_copies(p,RARENOFITS); }
        case BORNSTREAK: { return rare_copies(p,RARESTREAK)>0; }
        case BORNODDEYE: { return rare_copies(p,RAREODDEYE)==2||(rare_copies(p,RAREODDEYE)&&p->style%2); }
        case BORNSHAKES: { return rare_copies(p,RARESHAKES)>0; }
        case BORNTOES: { return rare_copies(p,RARETOES)>0; }
        case BORNEARS: { return !p->female&&p->dads==DADSEARS; }
        case BORNTIRED: { return p->moms==MOMSTIRED; }
        case BORNBLOOD: { return p->female?gene_copies(p,GENEBLOOD)==2:(p->gene[1]>>GENEBLOOD)&1; }
    }
    return trait_copies(p,born_table[trait].gene)==2;
}
/* and is it bothering them yet? */
int born_shows(const struct person* p,int trait,int year) { return year-p->born>=born_table[trait].from&&born_with(p,trait); }

int born_work(const struct person* p,int year) {
    int n,work=0;
    for (n=0;n<BORNCOUNT;n++) { if (born_shows(p,n,year)) { work+=born_table[n].work; } }
    /* nearly everybody has some small thing in the big set, and more of them later on, so that's what normal is */
    return bigger(work+1+(year-p->born>=45)+hidden_work(p),-45);
}
int born_sick(const struct person* p,int year) {
    int n,sick=0;
    for (n=0;n<BORNCOUNT;n++) { if (born_shows(p,n,year)) { sick+=born_table[n].sick; } }
    return sick;
}
/* how old their body is. Some families wear out later */
int body_age(const struct person* p,int year) {
    int n,age=year-p->born,more=0;
    if (age<30) { return age; }
    for (n=BORNMORE;n<BORNCOUNT;n++) { if (born_table[n].years&&born_shows(p,n,year)) { more+=born_table[n].years; } }
    return age+smaller(more,25)-(gene_sum(p,GENELONG)-2)*2+gene_flaws(p)+(age>=45&&hidden_copies(p,HIDHEART)?9:0)+(born_shows(p,BORNSHAKES,year)?12:0)-(p->moms==MOMSLONG?3:0);
}
void born_text(char* text,int trait) {
    const struct born_trait *info=&born_table[trait];
    text[0]='\0';text_add(text,info->about);
    if (info->real&&info->real[0]) { text_add(text," (");text_add(text,info->real);text_add(text,")"); }
    if (info->from>=12) { text_add(text," Starts around ");text_add_int(text,info->from);text_add(text,"."); }
    if (info->work) { text_add(text," Does ");text_add_int(text,abs_val(info->work));text_add(text,info->work>0?"% more work.":"% less work."); }
    if (info->sick) { text_add(text,info->sick>0?" Gets sick more often.":" Gets sick less often."); }
}

/* ═══ faces, families and genes ═════════════════════════════════════════ */

const char* hand_first_name(int id,int origin);
int family_surname(int origin);
const char* local_names[][12]={
    { "Clara","Ruth","Nell","June","Pearl","Alice","Helen","Daisy","Ivy","Mae","Louisa","Ada" },
    { "Greta","Lotte","Anna","Marta","Klara","Elsa","Luise","Frieda","Ida","Johanna","Bertha","Hanna" },
    { "Brigid","Nora","Molly","Maeve","Kathleen","Eileen","Rose","Una","Agnes","Peggy","Nell","Moira" },
    { "Jeanne","Marie","Lucie","Yvonne","Louise","Cecile","Rose","Adele","Camille","Odette","Agathe","Colette" }
};
/* what people got called when the 1700s were most of what they knew. Men first, then women */
#define OLDNAMES 14
#define OLDNAMEYEAR 1765 /* anybody born before this has one */
const char* old_names[5][2][OLDNAMES]={
    { { "Ezekiel","Jedediah","Obadiah","Nathaniel","Ebenezer","Josiah","Zebulon","Hezekiah","Silas","Thaddeus","Elijah","Barnabas","Increase","Amos" },
      { "Prudence","Patience","Mehitable","Abigail","Deborah","Submit","Thankful","Dorcas","Bathsheba","Keziah","Hepzibah","Charity","Mercy","Tabitha" } },
    { { "Gottlieb","Balthasar","Johann","Wendelin","Ulrich","Kaspar","Matthias","Leopold","Heinrich","Melchior","Christoph","Valentin","Gottfried","Sebastian" },
      { "Kunigunde","Ursula","Apollonia","Barbara","Walburga","Margarete","Dorothea","Sibylla","Ottilie","Gertrud","Magdalena","Veronika","Regina","Katharina" } },
    { { "Cormac","Fergus","Turlough","Diarmuid","Phelim","Eoghan","Cathal","Lorcan","Murtagh","Tadhg","Conor","Malachy","Niall","Art" },
      { "Grainne","Sorcha","Fionnuala","Siobhan","Sadhbh","Honora","Deirdre","Aoife","Orla","Nuala","Bridget","Ailis","Sile","Roisin" } },
    { { "Etienne","Guillaume","Baptiste","Antoine","Jacques","Toussaint","Hyacinthe","Philibert","Nicolas","Gaspard","Bastien","Ambroise","Honore","Mathurin" },
      { "Margot","Genevieve","Therese","Madeleine","Angelique","Perrine","Catherine","Francoise","Charlotte","Gabrielle","Elisabeth","Veronique","Victoire","Perpetue" } },
    { { "Bogumil","Kazimierz","Wladyslaw","Stanislaw","Zbigniew","Mikolaj","Jedrzej","Wawrzyn","Bartosz","Maciej","Szymon","Ignacy","Walenty","Jacek" },
      { "Jadwiga","Zofia","Agnieszka","Katarzyna","Kunegunda","Barbara","Apolonia","Elzbieta","Marianna","Regina","Salomea","Petronela","Brygida","Dorota" } }
};
/* NULL when they're too young for one, or when nobody here wrote those names down */
const char* old_name(const struct person* p,int n) {
    if (p->born>=OLDNAMEYEAR||(p->origin>FRENCH&&p->origin!=SLAVIC)) { return NULL; }
    return old_names[p->origin==SLAVIC?4:p->origin][p->female!=0][n%OLDNAMES];
}
const char* local_traits[]={ "Spirited","Musical","Quick-witted" };
const char* local_name(int i) {
    if (life.town[i].cousin) { return hand_first_name(life.town[i].cousin-1,life.town[i].person.origin); }
    return local_names[life.town[i].person.origin][life.town[i].name];
}

/* things that just happen to some faces. Nobody gets these from their parents */
#define MARKNONE 0
#define MARKROUND 1
#define MARKCLOUDY 2
#define MARKPATCH 3
#define MARKUNIBROW 4
#define MARKCROOKED 5
#define MARKTEETH 6
#define MARKRASH 7
#define MARKSTAIN 8
#define MARKLAZY 9
#define MARKS 10
struct face_mark { const char* name;int from;const char* about; }; /* from is the age it starts to show */
/* Begin comma spacing override so lots of rows fit on a line */
const struct face_mark mark_table[MARKS]={
    { "",0,"" },
    { "Moon face",12,"Swelled up one winter and stayed that way. The doctor says it's glands. He says that about everything." },
    { "Cloudy eye",20,"One eye went white. They say it can still see the weather." },
    { "Eye patch",18,"Lost an eye. The story is different every time." },
    { "One eyebrow",14,"It goes all the way across. It's very good at being surprised." },
    { "Crooked mouth",16,"Half of their face stopped listening one morning. They still whistle." },
    { "Missing teeth",25,"The barber pulled some and a mule got the rest." },
    { "Skin rash",3,"Red and itchy. It comes and goes, and no soap helps." },
    { "Birthmark",0,"Shaped like Ohio, if you squint." },
    { "Lazy eye",4,"One eye looks at you and the other one watches the door." }
};
/* End comma spacing override */
/* about one person in 11 has something */
int roll_mark(void) { return rand_range(1,100)<=9?rand_range(1,MARKS-1):MARKNONE; }
int odd_face(void) { const int odd[4]={ MARKUNIBROW,MARKCROOKED,MARKTEETH,MARKLAZY };return odd[rand_range(0,3)]; }
/* what you can see this year. A rash comes and goes */
int face_mark(const struct person* p,int year) {
    if (year-p->born<mark_table[p->mark].from||(p->mark==MARKRASH&&(year+p->style)%5>2)) { return MARKNONE; }
    return p->mark;
}

int new_side(void) {
    int v=rand_range(0,4095)*2048+rand_range(0,2047),abo=rand_range(0,9);
    return (v&~3)|(abo<5?0:abo<8?1:2);
}

void new_person(struct person* p,int born,int female) {
    p->born=born;p->female=female;
    p->side[0]=new_side();p->side[1]=new_side();
    p->gene[0]=new_gene_side();p->gene[1]=new_gene_side();
    p->hidden[0]=new_hidden_side();p->hidden[1]=new_hidden_side();
    new_more(p);p->rare[0]=new_rare_side();p->rare[1]=new_rare_side();p->dads=rand_range(0,LINEKINDS-1);p->moms=rand_range(0,LINEKINDS-1);p->line=0;
    p->style=rand_range(0,255);p->scar=rand_range(1,9)==1;
    p->sensitized=0;p->origin=LOCALFAMILY;p->mark=roll_mark();
    pick_quirks(p->quirks,NOQUIRK);
    p->illness=0;p->sick_until=0;p->mood=60;p->immune=0;p->lead=0;p->dull=0;
}

/* how often a copy of a looks gene is the darker, curlier, taller, hairier one, in percent. It only changes looks */
struct family_looks { int hair,eyes,red,freckle,curl,tall,beard; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct family_looks family_looks[FAMILIES]={
    { 48,45,16,15,40,50,45 }, { 24,22,6,10,20,60,92 }, { 34,25,90,88,60,45,60 }, { 74,72,4,10,50,38,75 },
    { 95,95,0,0,5,50,10 }, { 95,95,0,0,5,55,10 }, { 8,8,6,20,15,72,75 }, { 52,45,4,10,25,52,70 }, { 98,96,0,3,100,55,60 }
};
/* End comma spacing override */

int gene_leans(int bits,int bit,int odds) { return rand_range(1,100)<=odds?bits|bit:bits&~bit; }

/* somebody whose parents nobody wrote down */
void fresh_person(struct person* p,int born,int female,int origin) {
    const struct family_looks *looks=&family_looks[origin];
    int i,n;
    new_person(p,born,female);
    p->origin=origin;
    for (i=0;i<2;i++) {
        for (n=0;n<3;n++) {
            p->side[i]=gene_leans(p->side[i],1<<(HAIR+n),looks->hair);
            p->side[i]=gene_leans(p->side[i],1<<(EYES+n),looks->eyes);
            p->side[i]=gene_leans(p->side[i],1<<(HEIGHT+n),looks->tall);
        }
        p->side[i]=gene_leans(p->side[i],REDHAIR,looks->red);
        p->side[i]=gene_leans(p->side[i],FRECKLE,looks->freckle);
        p->side[i]=gene_leans(p->side[i],CURL,looks->curl);
        p->gene[i]=gene_leans(p->gene[i],1<<GENEBEARD,looks->beard);
    }
}

int passed_side(const struct person* p) {
    int mask=rand_range(0,4095)*2048+rand_range(0,2047);
    mask=(mask&~3)|((mask&1)?3:0);
    return (p->side[0]&mask)|(p->side[1]&~mask);
}

/* took is which of their parents' two sides every gene came from */
void mix_person(struct person* baby,const struct person* a,const struct person* b,int born,int female,int* took) {
    baby->born=born;baby->female=female;
    baby->side[0]=passed_side(a);baby->side[1]=passed_side(b);
    inherit_genes(baby,a,b,took);baby->line=0;
    baby->style=rand_range(0,255);baby->scar=0;baby->sensitized=0;baby->mark=roll_mark();
    /* both sides too much alike, and it shows on some of them */
    if (!baby->mark&&gene_flaws(baby)>=3&&rand_range(1,4)==1) { baby->mark=odd_face(); }
    /* they go by their father's name, and talk and dress like his side */
    baby->origin=a->origin;baby->immune=0;baby->illness=0;baby->sick_until=0;baby->mood=70;baby->dull=0;baby->lead=b->lead/2;
    /* they pick up one habit from a parent, and the other is all their own */
    pick_quirks(baby->quirks,(rand_range(0,1)?a:b)->quirks[rand_range(0,QUIRKSEACH-1)]);
}

/* somebody who was born where their parents are in the game. line_add writes down who they were */
int line_add(const struct person* p,int father,int mother,const int* took);
void inherit_person(struct person* baby,const struct person* a,const struct person* b,int born,int female) {
    int took[2];
    struct person kid; /* the baby can be the same spot as a parent */
    mix_person(&kid,a,b,born,female,took);
    kid.line=line_add(&kid,a->line,b->line,took);*baby=kid;
}
/* a stranger. Their parents are in the old families, so they come from somewhere too */
void new_neighbor(struct person* p,int born,int female,int origin);

int copies(const struct person* p,int bit) {
    return ((p->side[0]&bit)!=0)+((p->side[1]&bit)!=0);
}
int feature(const struct person* p,int shift) {
    return copies(p,1<<shift)+copies(p,2<<shift)+copies(p,4<<shift);
}
int eye_color(const struct person* p) {
    int depth=feature(p,EYES)+copies(p,1<<EYES);
    if (is_native(p->origin)||p->origin==BLACKFAMILY) { return 3; }
    return depth<3?0:depth<4?1:depth<5?2:3;
}
int hair_color(const struct person* p) {
    int tone=feature(p,HAIR);
    if (is_native(p->origin)||p->origin==BLACKFAMILY) { return 4; }
    if (copies(p,REDHAIR)==2&&tone<5) { return 1; }
    return tone<2?0:tone<4?2:tone<5?3:4;
}
int poor_sleep(const struct person* p) {
    return feature(p,REST)>=5&&(p->style%3)!=0;
}
/* does the mother's blood fight the baby's? Somebody with type O fights A and B */
int blood_clash(const struct person* mother,const struct person* baby) {
    return !(mother->side[0]&3)&&!(mother->side[1]&3)&&((baby->side[0]&3)||(baby->side[1]&3));
}
int pregnancy_loss(struct person* mother,const struct person* baby) {
    /* A mother without the Rh marker can learn to fight a baby who has it. The first baby is mostly safe and the later
       ones aren't. How hard her body fights is in her genes. When their blood types clash too, hers cleans up the
       baby's cells before it learns anything. All odds here are for game balance. */
    int loss=0,fight=hidden_copies(mother,HIDDEFENSE),clash=blood_clash(mother,baby);
    if (!copies(mother,RHBIT)&&copies(baby,RHBIT)) {
        if (mother->sensitized) { loss=rand_range(1,100)<=18+12*fight; }
        if (rand_range(1,100)<=(clash?6:24+14*fight)) { mother->sensitized=1; }
    }
    if (clash&&rand_range(1,100)<=1+2*fight) { loss=1; }
    /* a baby who gets both copies of a lot of flaws might not make it */
    if (gene_flaws(baby)>=4&&rand_range(1,100)<=30) { loss=1; }
    if (mother->lead>=30&&rand_range(1,100)<=mother->lead/4) { loss=1; }
    return loss;
}
int quirk_harvest(const struct person* p) { return quirk_table[p->quirks[0]].harvest+quirk_table[p->quirks[1]].harvest; }
int quirk_morale(const struct person* p) { return quirk_table[p->quirks[0]].morale+quirk_table[p->quirks[1]].morale; }
int quirk_leave(const struct person* p) { return quirk_table[p->quirks[0]].leave+quirk_table[p->quirks[1]].leave; }
int is_sick(const struct person* p,int year) { return p->sick_until>=year; }

/* how much of a normal day's work somebody does, in percent. Being sick and being unhappy both slow you down */
int work_share(const struct person* p,int year) {
    int share=is_sick(p,year)?illness_table[p->illness].left:100;
    share=share*(100+born_work(p,year))/100;
    if (p->lead>=30) { share-=share*p->lead/250; }
    if (p->mood<MOODLOW) { share-=share/5; }
    if (p->mood>=MOODHIGH) { share+=share/10; }
    return share;
}
int farmer_age(int year) { return bigger(0,year-life.self.born); }
int owner_work(int year) {
    int age=farmer_age(year);
    if (age<18) { return 10; } /* one caretaker works the land */
    return bigger(1,(keep_between(OWNERWORK-bigger(0,age-40)/3,5,OWNERWORK)*work_share(&life.self,year)+50)/100);
}

void new_contact(int i,int year,int name) {
    struct contact* c=&life.town[i];
    int origin=town_origin(year);
    if (i==0&&french_territory()) { origin=FRENCH; }
    if (i==1&&near_chicago(year)) { origin=IRISH; }
    if (i==2) { origin=GERMAN; }
    mem_set(c,0,sizeof(*c));c->name=name;
    new_neighbor(&c->person,year-rand_range(18,25),1,origin);
}
int worker_female(int id) {
    const char* sex="01010010101010101010100101";
    return sex[id%HANDNAMES]=='1';
}
void new_applicant(int id,int year) {
    int origin=town_origin(year);
    new_neighbor(&life.applicant,year-rand_range(18,38),worker_female(id),origin);
}

/* does a cousin already go by this name? */
int cousin_with_id(int id) {
    int i;
    for (i=0;i<COUSINS;i++) { if (life.cousins[i].id==id) { return i; } }
    return NOPERSON;
}
int hand_index(int id);
int name_taken(int id);
int kin_next_cousin(int year);
int kin_lost_cousin(int id,int year);
void kin_cousin_is(struct cousin* c,int book);
void new_cousin(int i,int year) {
    struct cousin* c=&life.cousins[i];
    struct person aunt;
    int id,book=kin_next_cousin(year),born=keep_between(life.self.born+rand_range(-6,7),year-50,year-17);
    if (book) { kin_cousin_is(c,book);return; }
    do { id=rand_range(0,HANDNAMES*26-1); } while (name_taken(id)||cousin_with_id(id)>=0);
    book=kin_lost_cousin(id,year);
    if (book) { kin_cousin_is(c,book);return; }
    mem_set(c,0,sizeof(*c));
    c->id=id;c->bond=rand_range(0,2);
    /* your uncle's kid, so some of what you got from your father they got too */
    new_neighbor(&aunt,born-26,1,life.self.origin);
    inherit_person(&c->person,&life.uncle,&aunt,born,worker_female(id));
    c->person.mood=60;
}
/* the next name for somebody looking for work, that nobody has yet. Only men do */
int next_hand_id(int id) {
    do { id=(id+1)%(HANDNAMES*26); } while (worker_female(id)||hand_index(id)>=0||cousin_with_id(id)>=0);
    return id;
}

void kin_clear(void);
void kin_start();
void lines_start(int seed);
/* about one game in 25, the family tree goes around in a circle. How much of one:
1 your grandfathers were brothers
2 and your grandmothers were sisters, so there are only four great-grandparents
3 and those four were cousins of each other already, sort of. One pair of them were brother and sister
4 your mother is your father's niece, so his parents are your grandparents and your great-grandparents
5 your father is your mother's father too. Everybody is grown in all of these */
#define CIRCLEODDS 25
#define ROOTSOLD 6
struct person roots_old[ROOTSOLD]; /* two couples, and the couple one of each came from. kin_start puts them in the book */
int circle=0;
/* what somebody was born with that makes a farm harder */
int born_bad(const struct person* p) {
    int n,count=0;
    for (n=BORNDEAF;n<=BORNFRAIL;n++) { count+=born_with(p,n)!=0; }
    return count;
}
void circle_start(int origin) {
    struct person* r=roots_old;
    int n,k,tries,mark,bad=rand_range(1,100)<=85;
    const int odd_born[8]={ 1715,1718,1704,1737,1708,1711,1704,1737 }; /* in 4 and 5 */
    n=rand_range(1,10);circle=n<=3?1:n<=5?2:n<=7?3:n<=9?4:5;
    for (n=0;n<ROOTSOLD;n++) { new_neighbor(&r[n],n<4?circle>3?odd_born[(circle-4)*4+n]:1700+n*2:1668+n,n%2,origin); }
    /* everybody carries something. Usually you only get one copy */
    for (n=0;n<ROOTSOLD;n++) { for (k=0;k<2;k++) { r[n].gene[k]|=1<<rand_range(GENEDEAF,GENEFITS);r[n].gene[k]|=1<<rand_range(GENEFLAWS,GENEFLAWS+FLAWS-1); } }
    if (circle==3) { inherit_person(&r[0],&r[4],&r[5],1700,0);inherit_person(&r[3],&r[4],&r[5],1706,1); }
    if (circle>3) {
        /* the generations don't line up in these, so they're made one at a time */
        life.old[0]=r[0];life.old[1]=r[1];life.old[3]=r[3];
        mark=lines.count;
        for (tries=0;tries<80;tries++) {
            lines.count=mark;
            inherit_person(&life.parent[0],&life.old[0],&life.old[1],circle==4?1752:1735,0);
            if (circle==4) { inherit_person(&life.old[2],&life.old[0],&life.old[1],1736,0); } else { life.old[2]=life.parent[0]; }
            inherit_person(&life.parent[1],&life.old[2],&life.old[3],1757,1);
            inherit_person(&life.self,&life.parent[0],&life.parent[1],1782,0);
            if (!bad||born_bad(&life.self)) { break; }
        }
    }
    mark=lines.count;
    for (tries=0;tries<80&&circle<4;tries++) {
        lines.count=mark;
        inherit_person(&life.old[0],&r[0],&r[1],1728,0);inherit_person(&life.old[2],&r[0],&r[1],1732,0);
        if (circle>1) { inherit_person(&life.old[1],&r[2],&r[3],1731,1);inherit_person(&life.old[3],&r[2],&r[3],1735,1); }
        inherit_person(&life.parent[0],&life.old[0],&life.old[1],1755,0);
        inherit_person(&life.parent[1],&life.old[2],&life.old[3],1758,1);
        inherit_person(&life.self,&life.parent[0],&life.parent[1],1782,0);
        if (!bad||born_bad(&life.self)) { break; }
    }
    if (bad&&!life.self.mark&&rand_range(0,1)) { life.self.mark=odd_face(); }
    inherit_person(&life.uncle,&life.old[0],&life.old[1],circle>3?1747:1757,0);
    life.wife=life.parent[1];life.self.mood=60;
}

/* where your family's from. Mostly Germany */
int family_start(void) {
    int roll=rand_range(1,100);
    return roll<=80?GERMAN:roll<=85?FRENCH:roll<=90?LOCALFAMILY:roll<=95?SLAVIC:IRISH;
}

/* a neighbor who carries something they might not know about */
void carrier(struct person* p,int born,int female,int origin) {
    int tries,mark=lines.count,all=(1<<(GENEFITS+1))-(1<<GENEDEAF);
    for (tries=0;tries<30;tries++) {
        lines.count=mark;new_neighbor(p,born,female,origin);
        if ((p->gene[0]|p->gene[1])&all) { return; }
    }
}

void story_start(int year,int applicant) {
    struct person grandpa,grandma;
    int i;
    mem_set(&life,0,sizeof(life));kin_clear();
    lines_start(rand_range(1,2000000000));
    life.pending=NOPERSON;life.heir=NOPERSON;life.trust=3;
    life.dad=rand_range(0,2);
    /* the town's first 50 years of who lives there */
    peoples_start();
    for (i=PEOPLESTART;i<1800;i++) { peoples_year(i); }
    i=family_start();
    /* every family has something in it, and it came from somewhere */
    carrier(&grandpa,1728,0,i);carrier(&grandma,1731,1,i);
    inherit_person(&life.parent[0],&grandpa,&grandma,1755,0);inherit_person(&life.uncle,&grandpa,&grandma,1757,0);
    life.old[0]=grandpa;life.old[1]=grandma;
    new_neighbor(&life.old[2],1732,0,i);new_neighbor(&life.old[3],1735,1,i);
    inherit_person(&life.parent[1],&life.old[2],&life.old[3],1758,1);life.wife=life.parent[1];
    inherit_person(&life.self,&life.parent[0],&life.parent[1],1782,0);life.self.mood=60;
    circle=0;
    if (rand_range(1,CIRCLEODDS)==1) { circle_start(life.self.origin); }
    for (i=0;i<LOCALS;i++) { new_contact(i,year,i+3*rand_range(0,3)); }
    new_applicant(applicant,year);
    for (i=0;i<COUSINS;i++) { new_cousin(i,year); }
    kin_start();
}

/* ═══ everybody in town ═════════════════════════════════════════════════ */

/*
About 35 people in town with names. Where their families are from follows people.c. They're a sample of the county: they get born, marry, take jobs, feud, make up and
die whether you're watching or not, starting 50 years before you came. The men at the tavern, the people running for
mayor all come from this list. town.c runs their years and visits.c is who runs the town.
*/

#define TOWNSPOTS 44
#define NOBODY -1
#define TOWNYOU -2            /* you, where a spot in the list would go */
#define TOWNLOG 160
#define TOWNLOGLEN 124
#define TOWNNAMES 30
#define SURNAMES 120       /* 36 English ones and 12 for everybody else */
#define ENGLISHSURNAMES 36
#define KINDNAMES 12

const char* town_men[TOWNNAMES]={
    "Ezra","Silas","Amos","Rufus","Caleb","Jethro","Enoch","Virgil","Homer","Barnaby","Cyrus","Ephraim","Gus","Hiram","Ike",
    "Jonah","Levi","Milo","Noah","Orville","Percy","Quincy","Reuben","Seth","Tobias","Ulysses","Vernon","Wendell","Zeke","Linus"
};
const char* town_women[TOWNNAMES]={
    "Abigail","Bertha","Constance","Dorcas","Edith","Fanny","Gertrude","Harriet","Inez","Josephine","Keziah","Lavinia","Mercy","Nettie","Olive",
    "Patience","Queenie","Rhoda","Sadie","Thelma","Ursula","Viola","Wilma","Zelda","Augusta","Beulah","Cora","Delia","Etta","Flora"
};
const char* surnames[SURNAMES]={
    "Turnipseed","Crabtree","Drinkwater","Grubb","Mudge","Snodgrass","Thistle","Applegate","Boggs","Clutterbuck","Gudgeon","Hobnail",
    "Kettle","Longbottom","Mutton","Nutter","Oatfield","Plunkett","Quimby","Ramsbottom","Sprout","Tubbs","Underhill","Whiffle",
    "Zook","Birdsong","Goodnight","Toothaker","Peabody","Stubbs","Winterbottom","Pickle","Hogwood","Fishback","Outhouse","Lovejoy",
    "Krautwurst","Dinkelmann","Butterbaum","Zwiebel","Strudelmeyer","Kesselring","Hasenpfeffer","Schnurrbart","Apfelbaum","Pretzler","Grubenhauer","Kuchenbecker",
    "O'Malarkey","McGillicutty","O'Rafferty","Muldoon","Flanagan","O'Hoolihan","McSweeney","Finnegan","Brannigan","O'Dooley","Shaughnessy","McSpuddin",
    "Beaubouton","LaFromage","Croissant","Bellefontaine","DuBois","Chapeau","Grandbois","LaRue","Baguette","Moutarde","Petitpont","Boulanger",
    "Whitebird","Redwing","Stillday","Kingbird","Beaulieu","Warren","Northbird","Bellanger","Morningstar","Goodwater","Longhill","Summerday",
    "Freeman","Carter","Booker","Banks","Fairweather","Bellamy","Goodwin","Whitlock","Merriweather","Hightower","Sweetwater","Hopewell",
    "Lutefisk","Halvorson","Snorrason","Fjordheim","Lindqvist","Smorgas","Tollefson","Bjornstad","Sunderlund","Haystrom","Knutson","Elgstrom",
    "Pierogowski","Kolachek","Dumplinski","Novotny","Kapusta","Zelenka","Wisniewski","Hrbacek","Kielbasa","Cermak","Baranek","Ogorek"
};

/* first names for the families that brought their own, by where they're from. The empty ones use the lists above */
/* Begin comma spacing override so lots of rows fit on a line */
const char* kind_men[FAMILIES][KINDNAMES]={
    { NULL },
    { "Otto","Fritz","Gustav","Heinrich","Karl","Ludwig","Wilhelm","Konrad","Helmut","Anton","Johann","Dieter" },
    { "Seamus","Liam","Finn","Colm","Rory","Declan","Cormac","Brendan","Fergus","Donal","Eamon","Cian" },
    { "Jacques","Pierre","Etienne","Gaston","Luc","Marcel","Henri","Antoine","Baptiste","Claude","Rene","Olivier" },
    { NULL }, { NULL },
    { "Arvid","Sven","Olaf","Nils","Anders","Gunnar","Erik","Leif","Bjorn","Knut","Torsten","Magnus" },
    { "Stanislaw","Vaclav","Kazimir","Jan","Josef","Pavel","Tomas","Wojciech","Ludvik","Marek","Antonin","Zygmunt" },
    { NULL }
};
const char* kind_women[FAMILIES][KINDNAMES]={
    { NULL },
    { "Greta","Liesel","Hilda","Frieda","Gerda","Ilse","Klara","Marta","Trudi","Elsa","Lotte","Bertha" },
    { "Brigid","Maeve","Nora","Kathleen","Siobhan","Moira","Fiona","Eileen","Una","Deirdre","Sheila","Roisin" },
    { "Colette","Margot","Odette","Celeste","Simone","Yvette","Genevieve","Adele","Camille","Lucie","Manon","Elise" },
    { NULL }, { NULL },
    { "Ingrid","Astrid","Sigrid","Karin","Solveig","Helga","Britta","Linnea","Signe","Freja","Kristin","Gudrun" },
    { "Zofia","Halina","Ludmila","Wanda","Bozena","Jadwiga","Milena","Danuta","Zdenka","Hana","Irena","Ruzena" },
    { NULL }
};
/* End comma spacing override */
const char* family_words[FAMILIES]={ "English","German","Irish","French","Ojibwe","Lakota","Swedish","Polish","Black" };
const char* family_hello[FAMILIES]={ "Good day to you.","Guten Tag!","Top of the morning!","Bonjour, mon ami !","Boozhoo!","H\202u!","God dag!","Dzien dobry!","Good morning, neighbor." };

#define WORKHOME 0
#define WORKFARMER 1
#define WORKSMITH 2
#define WORKBANKER 3
#define WORKPREACHER 4
#define WORKSHERIFF 5
#define WORKDOCTOR 6
#define WORKTEACHER 7
#define WORKSTORE 8
#define WORKMILLER 9
#define WORKJUDGE 10
#define WORKBARKEEP 11
#define WORKCARPENTER 12
#define WORKGAMBLER 13
#define WORKHUNTER 14
#define WORKUNDERTAKER 15
#define WORKEDITOR 16
#define WORKCOUNT 17

struct work_info {
    const char* name;
    int one;          /* 1: the town only has one */
    int pay;          /* what they put away or lose in a year, in dollars */
    int women;        /* 1: a woman can get it. That's teaching and tending bar */
};
const struct work_info work_table[WORKCOUNT]={
    { "At home",0,0,1 },
    { "Farmer",0,2,0 },
    { "Smith",1,4,0 },
    { "Banker",1,9,0 },
    { "Preacher",1,1,0 },
    { "Sheriff",1,3,0 },
    { "Doctor",1,6,0 },
    { "Teacher",1,2,1 },
    { "Storekeeper",1,6,0 },
    { "Miller",1,4,0 },
    { "Judge",1,7,0 },
    { "Barkeep",1,4,1 },
    { "Carpenter",0,3,0 },
    { "Gambler",0,0,0 },
    { "Hunter",0,1,0 },
    { "Undertaker",1,4,0 },
    { "Newspaper editor",1,3,0 }
};

struct resident {
    struct person person;
    int used;
    int name,family;       /* spots in the name lists */
    int job;
    int spouse,father,mother,foe,pal; /* spots in the town, or NOBODY */
    int bond;              /* how much they like you, 0 to 5 */
    int money;             /* in dollars at 1800 prices */
    int owes,due;          /* dollars they borrowed from you, and the year they pay it back */
};

struct town_line { int year;unsigned int color;char text[TOWNLOGLEN]; };

/* ─── the laws a mayor can make ─────────────────────────────────── */

#define LAWROADS 0
#define LAWSCHOOL 1
#define LAWDOCTOR 2
#define LAWSUNDAY 3
#define LAWFENCE 4
#define LAWGRANARY 5
#define LAWTENHOURS 6
#define LAWRAILROAD 7
#define LAWCROWS 8
#define LAWSPIT 9
#define LAWWATCH 10
#define LAWCOUNT 11

struct law_info {
    const char* name;
    const char* about;
    int harvest;      /* percent of a full harvest */
    int tax;          /* dollars a farm every year, at 1800 prices */
    int morale;
    int land;         /* percent more or less for land */
    int first_year;
    int like;         /* how much a mayor usually wants it, in percent */
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct law_info law_table[LAWCOUNT]={
    { "Road crew","Six men with shovels fill the holes. Wagons stop losing half the corn.",3,2,0,5,0,63 },
    { "Schoolhouse","One room, one stove, one teacher. People pay more to live near it.",0,1,2,8,0,62 },
    { "Town doctor","The doctor charges half as much and people get sick less.",0,1,1,0,0,62 },
    { "Dry Sundays","No drinks on Sunday. More gets done on Monday, and everybody's cranky.",1,0,-4,0,0,52 },
    { "Fence law","Whoever owns the cow pays for the fence. Fewer cows in the corn.",2,1,0,0,0,57 },
    { "Town granary","A stone barn for everybody. Crops you store there don't rot and there's no fee.",0,1,0,2,0,62 },
    { "Ten-hour day","Nobody has to work past ten hours. The workers love it.",-3,0,8,0,1835,45 },
    { "Railroad bonds","The town borrows money so the tracks come here and not to the next town.",0,2,0,20,1845,58 },
    { "Crow bounty","A penny for every crow. Somebody is raising crows.",2,1,0,0,0,52 },
    { "No spitting","Not in church, not in the store, not on the judge's porch.",0,0,-1,1,0,52 },
    { "Night watch","Two men and a lantern. Fewer burned haystacks.",0,1,1,3,0,63 }
};
/* End comma spacing override */

struct town {
    struct resident who[TOWNSPOTS];
    int mayor;                  /* a spot in who, TOWNYOU or NOBODY */
    int laws[LAWCOUNT];         /* the year it started, or 0 */
    int standing;               /* what the town thinks of you, 0 to 100 */
    int asked;                  /* the last year they asked you to be the mayor */
    int law_year;               /* and the last year you changed a law */
    int log_first,log_count;
    struct town_line log[TOWNLOG];
};
struct town town;

int law_on(int law) { return town.laws[law]!=0; }
int law_harvest() { int n,sum=0;for (n=0;n<LAWCOUNT;n++) { if (town.laws[n]) { sum+=law_table[n].harvest; } } return sum; }
int law_morale() { int n,sum=0;for (n=0;n<LAWCOUNT;n++) { if (town.laws[n]) { sum+=law_table[n].morale; } } return sum; }
int law_land() { int n,sum=0;for (n=0;n<LAWCOUNT;n++) { if (town.laws[n]) { sum+=law_table[n].land; } } return sum; }
int law_tax() { int n,sum=0;for (n=0;n<LAWCOUNT;n++) { if (town.laws[n]) { sum+=law_table[n].tax; } } return sum; }

/* farmers who like you a lot come over and help at harvest */
int neighbor_help() {
    int n,count=0;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].bond>=4&&town.who[n].job==WORKFARMER) { count++; } }
    return smaller(count,3);
}
int friend_doctor() {
    int n;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].bond>=4&&town.who[n].job==WORKDOCTOR) { return 1; } }
    return 0;
}

int home_foreign(void);
/* what they do all day */
const char* resident_work(int i) {
    const struct resident *r=&town.who[i];
    int n,kids=0;
    if (r->person.female&&r->job==WORKBARKEEP) { return "Barmaid"; }
    if (r->person.female&&r->job==WORKHOME) {
        for (n=0;n<TOWNSPOTS;n++) { kids+=town.who[n].used&&town.who[n].mother==i; }
        return !kids?"At home":r->spouse==NOBODY?"Widow":"Mom at home";
    }
    return r->job==WORKHOME&&!r->person.female?"Retired":r->job==WORKSHERIFF&&home_foreign()?"Constable":work_table[r->job].name;
}
int native_origin(void);
/* the English names come first, and then 12 for everybody else in the same order as people.c */
int family_kind(int family) { return family<ENGLISHSURNAMES?KINDENGLISH:1+(family-ENGLISHSURNAMES)/KINDNAMES; }
int kind_origin(int kind) { return kind<KINDNATIVE?kind:kind==KINDNATIVE?native_origin():kind==KINDBLACK?BLACKFAMILY:kind==KINDNORDIC?NORDIC:SLAVIC; }
int origin_kind(int origin) { return is_native(origin)?KINDNATIVE:origin==BLACKFAMILY?KINDBLACK:origin==NORDIC?KINDNORDIC:origin==SLAVIC?KINDEAST:origin; }

const char* person_first(const struct person* p,int name) {
    if (is_native(p->origin)) {
        while (worker_female(name)!=p->female) { name++; }
        return hand_first_name(name,p->origin);
    }
    if (old_name(p,name)!=NULL) { return old_name(p,name); }
    if (kind_men[p->origin][0]!=NULL) { return (p->female?kind_women:kind_men)[p->origin][name%KINDNAMES]; }
    return p->female?town_women[name]:town_men[name];
}
const char* first_name(int i) { return person_first(&town.who[i].person,town.who[i].name); }
void add_resident(char* text,int i) {
    if (i==TOWNYOU) { text_add(text,"You");return; }
    if (i<0) { text_add(text,"nobody");return; }
    text_add(text,first_name(i));text_add(text," ");text_add(text,surnames[town.who[i].family]);
}
int resident_age(int i,int year) { return year-town.who[i].person.born; }

/* ═══ the old families ══════════════════════════════════════════════════ */

/*
Where everybody comes from, back to 1400. Every kind of family has its own couples in the old country, a row of them every
26 years. Each man's parents are mostly written down and each woman's mostly aren't, so some lines stop and some go all the
way. There are fewer couples the further back you go, so two strangers usually have somebody in common, just a long time ago.
Nobody's genes are made up in the middle. The first ones get theirs from nothing, and after that every gene in the game is
one somebody passed down. The plague helps pick who the parents are.
It's all made from one seed, so a save only needs the seed and whoever came after. Rolling it doesn't use up the game's dice.
*/

#define LINEFIRST 1400
#define LINEYEARS 26
#define LINEROWS 19
#define LINEFULL 12         /* the row that has as many couples as there will ever be. It's the 1700s */
#define LINETOWNS 8
/* couples in a full row, by kind of family. Most games are about a German one */
const int line_couples[FAMILIES]={ 150,190,110,110,60,60,90,110,90 };
int line_from[FAMILIES][LINEROWS],line_end[FAMILIES][LINEROWS]; /* where each row starts, and the spot after it stops */

#define LONGAGO 1600 /* anybody born before this has one of these */
#define LONGNAMES 14
/* the last ones are for the 1400s to the 1600s in West Africa */
/* Begin comma spacing override so lots of rows fit on a line */
const char* long_names[7][2][LONGNAMES]={
    { { "Wat","Godfrey","Perkin","Hob","Osbert","Piers","Roland","Gervase","Aldous","Hamo","Ralf","Giles","Adkin","Lambert" },
      { "Alys","Maud","Isolde","Joan","Emmot","Sabina","Rohesia","Cecily","Avice","Mabel","Agnes","Eleanor","Thomasin","Ysolt" } },
    { { "Eberhard","Dietrich","Hartmann","Gerlach","Konrad","Wolfram","Siegfried","Burkhard","Albrecht","Ruprecht","Volkmar","Ulrich","Berthold","Gottschalk" },
      { "Mechthild","Kunigunde","Adelheid","Irmgard","Hedwig","Gisela","Jutta","Elsbeth","Walburga","Gerhild","Agnes","Richildis","Hiltrud","Ottilie" } },
    { { "Diarmait","Muiris","Tadhg","Conchobar","Aodh","Brian","Eoghan","Ruaidri","Domnall","Cathal","Fionn","Oisin","Maelruan","Fiachra" },
      { "Gormla","Derbail","Sadb","Mor","Grainne","Fionnuala","Lasair","Etain","Muirne","Nuala","Orlaith","Raghnailt","Caoimhe","Dubchobla" } },
    { { "Enguerrand","Thibault","Guillaume","Renaud","Gauthier","Amaury","Hugues","Geoffroy","Raoul","Foulques","Bertrand","Gilles","Perrin","Olivier" },
      { "Isabeau","Alienor","Mahaut","Perrette","Jehanne","Ermengarde","Yolande","Blanche","Guillemette","Aude","Heloise","Marguerite","Sibylle","Agnes" } },
    { { "Mieszko","Boleslaw","Zawisza","Dobrogost","Spytko","Jaroslaw","Przemysl","Bogdan","Swietoslaw","Radoslaw","Czeslaw","Wladyslaw","Msciwoj","Ziemowit" },
      { "Dobrawa","Swietoslawa","Rycheza","Bogna","Milka","Ludmila","Jadwiga","Wislawa","Stanislawa","Dobroslawa","Halszka","Katarzyna","Czcibora","Nawojka" } },
    { { "Asbjorn","Torgils","Sigurd","Haakon","Ragnvald","Eskil","Birger","Tore","Ulf","Sten","Inge","Halvard","Folke","Orm" },
      { "Ragnhild","Torunn","Gunnhild","Ingeborg","Aslaug","Thora","Estrid","Bergljot","Kristina","Margareta","Gyda","Hallgerd","Sigrid","Aud" } },
    { { "Kwame","Kofi","Kwabena","Adewale","Musa","Mamadou","Kwaku","Olumide","Ibrahima","Kojo","Bakari","Chukwu","Samba","Yaw" },
      { "Ama","Abena","Akosua","Yaa","Fatou","Efua","Ayo","Mariama","Folake","Adwoa","Nneka","Aminata","Esi","Oluchi" } }
};
const char* line_places[FAMILIES][LINETOWNS]={
    { "York","Norwich","Exeter","Lincoln","Bristol","Winchester","Chester","Canterbury" },
    { "Rothenburg","Augsburg","Ulm","Speyer","Bamberg","Freiburg","Trier","Lubeck" },
    { "Galway","Kilkenny","Cork","Sligo","Cashel","Derry","Ennis","Wexford" },
    { "Rouen","Dijon","Poitiers","Troyes","Amiens","Limoges","Avignon","Rennes" },
    /* these two moved over the years, so theirs go by when. The first ones are the oldest */
    { "the St. Lawrence River","the big lake in the east","Bawating","the north shore","Madeline Island","Red Lake","Leech Lake","Mille Lacs" },
    { "the head of the Mississippi","Mille Lacs","the Minnesota River","the pipestone quarry","the James River","the Missouri River","the Black Hills","the Powder River" },
    { "Uppsala","Bergen","Visby","Kalmar","Lund","Trondheim","Falun","Stavanger" },
    { "Krakow","Poznan","Torun","Lublin","Gdansk","Sandomierz","Plock","Wroclaw" },
    { "Benin City","Oyo","Ife","Kano","Timbuktu","Elmina","Djenne","Mbanza Kongo" }
};
const char* line_places_here[LINETOWNS]={ "Virginia","Carolina","Maryland","Georgia","Louisiana","Kentucky","Delaware","Alabama" };
/* End comma spacing override */
#define LINECROSSING 1700 /* about when the Black families were brought over */

struct line* line_at(int i) { return &lines.who[i>0&&i<lines.count?i:0]; }

const char* line_first(int i) {
    const struct line *l=line_at(i);
    const struct person *p=&l->person;
    int n=p->style,sort;
    if (l->name[0]) { return l->name; }
    if (is_native(p->origin)) { while (worker_female(n)!=p->female) { n++; } return hand_first_name(n,p->origin); }
    sort=p->origin==SLAVIC?4:p->origin==NORDIC?5:p->origin==BLACKFAMILY?6:p->origin;
    if (p->born<(p->origin==BLACKFAMILY?LINECROSSING:LONGAGO)) { return long_names[sort][p->female!=0][n%LONGNAMES]; }
    if (old_name(p,n)!=NULL) { return old_name(p,n); }
    if (kind_men[p->origin][0]!=NULL) { return (p->female?kind_women:kind_men)[p->origin][n%KINDNAMES]; }
    return p->female?town_women[n%TOWNNAMES]:town_men[n%TOWNNAMES];
}
/* the name they were born with. Not everybody had one */
const char* line_last(int i) {
    const struct person *p=&line_at(i)->person;
    if ((is_native(p->origin)&&p->born<1800)||(p->origin==BLACKFAMILY&&p->born<LINECROSSING)) { return ""; }
    return surnames[line_at(i)->last];
}
void line_full(char* t,int i) { text_add(t,line_first(i));if (line_last(i)[0]) { text_add(t," ");text_add(t,line_last(i)); } }
/* where they lived. Only for the old families, and neighbors in a row live in the same place */
const char* line_place(int i) {
    const struct person *p=&line_at(i)->person;
    int row,from,spot=0,home=p->origin;
    if (i<1||i>=lines.old) { return "America"; }
    if (is_native(p->origin)) { return line_places[p->origin][keep_between((p->born-1400)*LINETOWNS/480,0,LINETOWNS-1)]; }
    /* a wife from somewhere else lives with her husband */
    for (from=0;from<FAMILIES;from++) { for (row=0;row<LINEROWS;row++) { if (i>=line_from[from][row]&&i<line_end[from][row]) { spot=(i-line_from[from][row])*LINETOWNS/(line_end[from][row]-line_from[from][row]);home=from; } } }
    return p->origin==BLACKFAMILY&&p->born>=LINECROSSING-20?line_places_here[spot]:line_places[home][spot];
}

int line_add(const struct person* p,int father,int mother,const int* took) {
    struct line *l;
    if (lines.count>=LINEOLD+LINENEW) { return 0; }
    if (!lines.count) { lines.count=1; }
    l=&lines.who[lines.count];
    mem_set(l,0,sizeof(*l));
    l->person=*p;l->person.line=lines.count;l->father=father;l->mother=mother;l->last=lines.who[father].last;
    if (took!=NULL) { l->took[0]=took[0];l->took[1]=took[1]; }
    return lines.count++;
}
/* the game's own name for somebody, and how they really turned out */
void line_named(const struct person* p,const char* name) {
    struct line *l=line_at(p->line);
    int n;
    if (l==&lines.who[0]) { return; }
    l->person=*p;
    for (n=0;name[n]&&n<LINENAME-1;n++) { l->name[n]=name[n]; }
    l->name[n]='\0';
}
void line_died(const struct person* p,int year) { if (line_at(p->line)!=&lines.who[0]&&!line_at(p->line)->died) { line_at(p->line)->died=year; } }
/* the other one of two babies who came out the same. They need a spot of their own */
void line_twin(struct person* p) { const struct line *l=line_at(p->line);p->line=line_add(p,l->father,l->mother,l->took); }

/* would they have found somebody? The plague took more of the ones without the gene for it */
int line_marries(const struct person* p) {
    if (p->born<1680&&!rare_copies(p,RAREPLAGUE)&&rand_range(1,100)<=9) { return 0; }
    return !(gene_flaws(p)>=3||(gene_flaws(p)==2&&rand_range(0,1)))||rand_range(1,100)<=40;
}
/* a couple who could be somebody's parents. near is where they'd be in the row, or -1 when it doesn't matter. Returns the
father, and the mother is right after him */
int line_couple(int origin,int row,int near,int born,int last) {
    int tries,spot,at,wide=(line_end[origin][row]-line_from[origin][row])/2,reach=bigger(wide/7,3);
    for (tries=0;tries<90;tries++) {
        spot=near<0?rand_range(0,wide-1):(near+rand_range(-reach,reach)+wide)%wide;
        at=line_from[origin][row]+spot*2;
        if (last>=0&&tries<70&&lines.who[at].last!=last) { continue; }
        if (born&&(born-lines.who[at+1].person.born<17||born-lines.who[at+1].person.born>43||born-lines.who[at].person.born<18)) { continue; }
        if (born&&(lines.who[at+1].died<born||lines.who[at].died<born)) { continue; }
        if (tries<60&&(!line_marries(&lines.who[at].person)||!line_marries(&lines.who[at+1].person))) { continue; }
        return at;
    }
    return 0;
}
/* one more in the old families. father is 0 when nobody knows who they come from */
void line_make(int origin,int father,int mother,int born,int female) {
    struct person p;
    int took[2],i;
    if (!father) {
        fresh_person(&p,born,female,origin);
        i=line_add(&p,0,0,NULL);if (i) { lines.who[i].last=family_surname(origin); }
        return;
    }
    born=keep_between(born,lines.who[mother].person.born+18,lines.who[mother].person.born+42);
    born=bigger(born,lines.who[father].person.born+18);
    mix_person(&p,&lines.who[father].person,&lines.who[mother].person,born,female,took);
    line_add(&p,father,mother,took);
}
/* Back then people lived in the same little town for 300 years and there were only so many people to marry. These are out
of 100 couples */
#define LINECOUSINS 9    /* she's his cousin, so their kids have the same great grandfather on both sides */
#define LINEHALF 1       /* his father had another wife, and she's from that one. Then it's a grandfather */
#define LINETWICE 1      /* out of 100 men: his father is also his mother's father */
/* a couple in the row above where one of them is a brother or sister of one of this man's parents, or 0 */
int line_cousins(int man,int origin,int row) {
    int n,s,at,up,wide=(line_end[origin][row]-line_from[origin][row])/2,start=rand_range(0,wide-1),father=lines.who[man].father,mother=lines.who[man].mother;
    for (n=0;n<wide&&father;n++) {
        at=line_from[origin][row]+(start+n)%wide*2;
        if (at==father||at+1==mother) { continue; }
        for (s=0;s<2;s++) { up=lines.who[at+s].father;if (up&&(up==lines.who[father].father||up==lines.who[mother].father)) { return at; } }
    }
    return 0;
}
void lines_make(void) {
    int row,origin,n,k,wide,above,pair,mother,born,from,last,age,man,close,other;
    static short last_kid[LINEOLD];
    for (row=0;row<LINEROWS;row++) {
        for (origin=0;origin<FAMILIES;origin++) {
            wide=line_couples[origin]*(30+70*smaller(row,LINEFULL)/LINEFULL)/100;
            line_from[origin][row]=lines.count;
            for (n=0;n<wide;n++) {
                for (k=0;k<2;k++) {
                    born=LINEFIRST+row*LINEYEARS+(k?rand_range(-4,7):rand_range(-8,5));pair=0;from=origin;
                    if (row&&rand_range(1,100)<=(k?36:94)) {
                        /* now and then she's from somewhere else entirely */
                        if (k&&!is_native(origin)&&origin!=BLACKFAMILY&&rand_range(1,60)==1) { const int far[6]={ LOCALFAMILY,GERMAN,IRISH,FRENCH,NORDIC,SLAVIC };from=far[rand_range(0,5)]; }
                        above=(line_end[from][row-1]-line_from[from][row-1])/2;
                        pair=line_couple(from,row-1,n*above/wide,0,-1);
                        if (k&&pair&&pair==lines.who[lines.count-1].father) { pair=0;from=origin; } /* not his sister */
                    }
                    mother=pair?pair+1:0;man=lines.count-1;
                    if (k&&row>1&&lines.who[man].father) {
                        close=rand_range(1,100);
                        if (close<=LINEHALF) {
                            other=line_couple(origin,row-1,n*above/wide,0,-1);
                            if (other&&other!=lines.who[man].father&&other+1!=lines.who[man].mother&&lines.who[other+1].father!=lines.who[man].father) { from=origin;pair=lines.who[man].father;mother=other+1; }
                        } else if (close<=LINEHALF+LINECOUSINS) {
                            other=line_cousins(man,origin,row-1);
                            if (other) { from=origin;pair=other;mother=other+1; }
                        }
                    } else if (!k&&pair&&rand_range(1,100)<=LINETWICE) {
                        other=lines.who[mother].father;
                        if (other&&lines.who[mother].person.born+18<=born+8&&bigger(born,lines.who[mother].person.born+18)-lines.who[other].person.born<=62) { pair=other; }
                    }
                    line_make(from,pair,mother,born,k);
                }
            }
            line_end[origin][row]=lines.count;
        }
    }
    lines.old=lines.count;
    /* everybody lives until their last kid at least. Some of the mothers didn't get much further */
    for (n=0;n<lines.old;n++) { last_kid[n]=0; }
    for (n=1;n<lines.old;n++) {
        born=lines.who[n].person.born;
        last_kid[lines.who[n].father]=(short)bigger(last_kid[lines.who[n].father],born);last_kid[lines.who[n].mother]=(short)bigger(last_kid[lines.who[n].mother],born);
    }
    for (n=1;n<lines.old;n++) {
        struct line *l=&lines.who[n];
        born=l->person.born;last=bigger(last_kid[n],born+20);
        age=rand_range(0,2)?rand_range(48,82):rand_range(22,60);
        if (l->person.female&&last_kid[n]&&rand_range(1,14)==1) { age=0; }
        age-=2*gene_flaws(&l->person);
        l->died=bigger(last,born+age);
    }
}
void lines_start(int seed) {
    mem_set(&lines,0,sizeof(lines));
    lines.seed=seed;lines.count=1;
    swap_rand();set_rand((unsigned long)seed);
    lines_make();
    swap_rand();
}

/* the last name the next strangers have to have, or -1 */
int want_last=-1;
void new_neighbor(struct person* p,int born,int female,int origin) {
    int took[2],row=(born-LINEYEARS-LINEFIRST)/LINEYEARS,pair=0,tries;
    for (tries=0;tries<4&&!pair&&lines.old&&born>LINEFIRST+40;tries++) { pair=line_couple(origin,keep_between(row+(tries==1)-(tries==2),0,LINEROWS-1),-1,born,want_last); }
    if (!pair) { fresh_person(p,born,female,origin);p->line=line_add(p,0,0,NULL);if (p->line) { lines.who[p->line].last=want_last<0?family_surname(origin):want_last; } return; }
    mix_person(p,&lines.who[pair].person,&lines.who[pair+1].person,born,female,took);
    p->scar=rand_range(1,9)==1;p->mood=60;p->lead=0;p->origin=origin;
    p->line=line_add(p,pair,pair+1,took);
    if (want_last>=0&&!female) { line_at(p->line)->last=want_last; }
}

/* ═══ what's going on inside them ═══════════════════════════════════════ */

/*
What goes on inside the people in people.c, and everything the town remembers about anybody who ever lived in it.
A soul goes with a spot in town.who: what they're like, what they need, what they're good at, what hurts, what they want
out of life, what they keep thinking about and what they think of every other person in town. A record stays after they're
gone, so the legends can still tell about them. town.c runs all of it and townscreens.c shows it.
Records count from 1, and record 1 is always you.
*/

#define RECORDS 400
#define RECNONE 0
#define RECYOU 1
#define NATURES 8
#define SKILLS 10
#define NEEDS 6
#define WOUNDS 3
#define MEMORIES 6
#define DEEDS 2400
#define RELICS 48
#define BEASTS 10
#define CRIMES 40
#define RUMORS 14
#define CLUBS 8

#define NATUREBRAVE 0
#define NATUREGREED 1
#define NATUREKIND 2
#define NATUREPROUD 3
#define NATUREWONDER 4
#define NATUREHONEST 5
#define NATURETEMPER 6
#define NATUREFAITH 7

#define SKILLFARM 0
#define SKILLSMITH 1
#define SKILLWOOD 2
#define SKILLCOOK 3
#define SKILLSHOOT 4
#define SKILLDOCTOR 5
#define SKILLTALK 6
#define SKILLCARDS 7
#define SKILLMUSIC 8
#define SKILLSEW 9
#define SKILLMASTER 15
#define SKILLMOST 20

#define NEEDCOMPANY 0
#define NEEDCHURCH 1
#define NEEDDRINK 2
#define NEEDWORK 3
#define NEEDQUIET 4
#define NEEDFAMILY 5

/* these two only have ints in them, so the save writes them as one long list */
struct soul {
    int rec;                 /* their record */
    int nature[NATURES];     /* 0 to 100 */
    int skill[SKILLS];       /* 0 to SKILLMOST */
    int need[NEEDS];         /* 0 is starving for it and 100 is full */
    int stress;              /* 0 to 100 */
    int likes,hates;         /* goods */
    int wish,wish_year;      /* what they want out of life, and the year they got it, or 0 */
    int wound[WOUNDS],hurt[WOUNDS]; /* a spot in wound_table, and how much it still hurts */
    int memory[MEMORIES],about[MEMORIES],when[MEMORIES],weight[MEMORIES];
    int jail;                /* the year they get out, or 0 */
    int club;                /* one more than its spot, or 0 */
    int love;                /* the record of somebody they never told */
    int faith;               /* one more than their church, or 0 */
    int ideas;               /* a bit for everything in town.c they believe */
    int pantry;              /* months of food in the house */
    int rot;                 /* a cut that went bad, 0 to 100 */
};
#define SOULINTS ((int)(sizeof(struct soul)/sizeof(int)))
#define FATEHERE 0
#define FATEDEAD 1
#define FATELEFT 2
#define FATEPRISON 3
struct record { int used,name,family,job,fate,gone,father,mother,spouse,skill,from,went;struct person person; }; /* from and went are other towns, plus 1 */
#define RECORDINTS ((int)(sizeof(struct record)/sizeof(int)))
struct deed { int year,kind,a,b,thing; };
struct thing { int used,kind,word,maker,owner,year,quality,worth,shows; }; /* shows is a deed's number, counted from the first one ever, or -1 */
struct beast { int used,kind,name,lair,came,gone,killer,kills,raids,size; };
struct crime { int used,year,kind,who,victim,suspect,state,seen,thing; };
struct rumor { int used,year,kind,about,truth,from,heard[2]; };
struct club { int used,kind,name,leader,founder,year,gone,after; };
#define NEARBENDS 7

/* ═══ what else is in the world ═════════════════════════════════════════ */

/*
What's around the town and under it: the animals in the woods and who eats who, what's down there when you dig
under the barn, the other towns in the county and every building in this one. town.c runs it. It all goes in the world
down below, and there's nothing but ints in any of it.
*/

#define WILDS 16
#define WILDFIRST 1750
#define WILDYEARS 173
#define WILDGRASS 0
#define WILDTREES 1
#define WILDRABBITS 2
#define WILDDEER 3
#define WILDBUFFALO 4
#define WILDBEAVER 5
#define WILDPIGEONS 6
#define WILDMICE 7
#define WILDFISH 8
#define WILDWOLVES 9
#define WILDFOXES 10
#define WILDBEARS 11
#define WILDHAWKS 12
#define WILDBEES 13
#define WILDHOPPERS 14
#define WILDCROWS 15
#define RULELEAVE 0
#define RULEHUNT 1
#define RULEKEEP 2
struct wild {
    int now[WILDS];              /* 0 to 1000 */
    int rule[WILDS];             /* what you do about them */
    int gone[WILDS];             /* the year of the last one, or 0 */
    int bag[WILDS];              /* how many you shot or caught last year */
    int past[WILDS][WILDYEARS];
};

#define DIGROWS 16
#define DIGCOLS 30
#define DIGDOOR 15               /* the column you start in */
#define DIGNOTDUG 0
#define DIGOPEN 1
#define DIGWOOD 2                /* dug, with timber holding it up */
#define DIGWET 3                 /* dug, and full of water */
#define DIGSTATES 4
struct digs {
    int ground[DIGROWS][DIGCOLS]; /* what it is times DIGSTATES, plus what you did to it */
    int picks;                   /* how many more you can dig this season */
    int bird;                    /* 1: you have a canary */
    int found,caved,deepest;     /* things you found, times it came down, and the lowest row */
    int door;                    /* 1: you opened it */
};

#define NEARS 8
#define NEARNEWS 160
#define NEARHOME 0               /* your town goes first */
struct near {
    int used,name,kind,people,money;
    int first,family;            /* who runs it, in the name lists */
    int since,gone;
    int rail,road;               /* the year the tracks came, and 1 when there's a good road from your town */
    int x,y;                     /* on the map, in percent */
    int feel[NEARS];             /* what they think of the other ones, -100 to 100 */
};
#define NEARINTS ((int)(sizeof(struct near)/sizeof(int)))
struct near_news { int year,kind,a,b; };

#define PLOTS 60
#define PLOTSWIDE 12
struct building {
    int used;                    /* what it is, plus 1 */
    int owner;                   /* a record, or 0 when it's empty */
    int built,shape,brick;       /* shape is 0 to 100 */
    int cash,closed;             /* for shops. closed is the year it closed, or 0 */
    int yours;                   /* 1: you own part of it */
    int style,redone;            /* see town.c, and the year somebody fixed it up, or 0 */
    int sect;                    /* for a church. Whose it is, plus 1 */
    int family,title;            /* what the sign says: a last name and how it's put */
    int ran;                     /* the record of whoever went broke in it */
};
#define PLOTINTS ((int)(sizeof(struct building)/sizeof(int)))

/* what it's all built on, the bridges and what's in the water (town.c) */
#define BRIDGES 5                /* one for every street */
#define WATERS 7
struct bridge { int kind,built,shape,down,rec; }; /* down is the year it fell in, or 0 */
struct land {
    int river,river_name;        /* the column it runs down, plus 1, or 0 */
    int high,high_name,high_x,high_y,high_w; /* a hill or something, and where */
    int levee,flood,falls;       /* the year of the last flood, and how many bridges ever fell */
    int water[WATERS],spot[WATERS]; /* how much of everything is under town, and where it's worst */
    int pipes,pipe_year;
    int told,shut;               /* the year somebody found the lead, and the year they shut the bad wells */
    int well_at,well_deep;       /* your well, on the same map as town.c */
    int tested,barrel,asked;     /* the year you had it tested, 1 for a rain barrel, and what's come up already */
    struct bridge bridge[BRIDGES];
};
#define LANDINTS ((int)(sizeof(struct land)/sizeof(int)))

/* churches, songs and holidays (town.c), and who hit who with what (town.c) */
/* what a church is. The ones people make up themselves are 0 */
#define CREEDOWN 0
#define CREEDCATHOLIC 1
#define CREEDLUTHERAN 2
#define CREEDANGLICAN 3
#define CREEDREFORMED 4
#define CREEDBAPTIST 5
#define CREEDS 6
#define SECTS 8
#define TENETS 3
struct sect { int used,first,second,tenet[TENETS],preacher,founder,year,gone,after,creed,folk,name; }; /* name is a spot in church_names plus 1 */
#define SECTINTS ((int)(sizeof(struct sect)/sizeof(int)))
/* songs and holidays keep their own copy of the deed they're about, so they can outlive it */
#define SONGS 14
struct song { int used,kind,a,b,x,about,writer,year,title,tune,known; };
#define SONGINTS ((int)(sizeof(struct song)/sizeof(int)))
#define FEASTS 8
struct feast { int used,kind,a,b,x,about,name,month,food,since,size,gone; };
#define FEASTINTS ((int)(sizeof(struct feast)/sizeof(int)))
#define FIGHTLOG 12
#define BLOWS 12
struct fight { int used,a,b,won,count,blow[BLOWS]; }; /* used is the year. won is 1 for a and 2 for b */
#define FIGHTINTS ((int)(sizeof(struct fight)/sizeof(int)))

/* what goes on inside you (visits.c). The two lists are as long as everybody else's */
struct mind { int skill[10],need[6],fed[6],stress,hurt,wish,wish_year,trips,seen,wishes; }; /* seen has a bit for every town you've been to */
#define MINDINTS ((int)(sizeof(struct mind)/sizeof(int)))

/* the ones who didn't leave (town.c), and who's up to something (town.c). All of these are records but why, kind and step */
/* every year's paper (town.c), with its own copy of what was in it */
#define PAPERYEARS 173
#define PAPERLEADS 5
struct front { int title,editor,kind[PAPERLEADS],a[PAPERLEADS],b[PAPERLEADS],x[PAPERLEADS],slant[PAPERLEADS]; }; /* title is 0 when nobody printed one, and kind is a deed plus 1 */
#define ISSUEINTS ((int)(sizeof(struct front)/sizeof(int)))
/* a story from tales.c that isn't over yet */
#define TALES 20
#define TALEMOST 900
struct tale { int used,due,began,a,b,plot,built,was,seed,kind,from_a,from_b,thing,year,last,how; }; /* used is the step plus 1. from kind to year is what it's about, if it started with something that happened. last and how are the step before this one and what came of it */
#define TALEINTS ((int)(sizeof(struct tale)/sizeof(int)))
#define GHOSTS 6
struct ghost { int used,rec,why,about,since; }; /* used is 1 */
#define GHOSTINTS ((int)(sizeof(struct ghost)/sizeof(int)))
#define SCHEMES 6
struct scheme { int used,kind,boss,helper,target,year,step,known; }; /* known is 0 to 100. The town finds out at 100 */
#define SCHEMEINTS ((int)(sizeof(struct scheme)/sizeof(int)))

/* what people know (town.c). Everybody has a bit for every idea, true or not */
#define IDEAS 20
struct idea { int first,year,from,tested,works,lost; }; /* who had it first and when, the town it came from plus 1, the year you tested it, 1 when it's true, and how often it was forgotten */
#define IDEAINTS ((int)(sizeof(struct idea)/sizeof(int)))
#define BOOKS 14
struct book { int used,writer,year,idea,deed_kind,a,b,x,title,copies; }; /* idea is one more than the idea in it, or 0 when it's a story */
#define BOOKINTS ((int)(sizeof(struct book)/sizeof(int)))

/* what the town makes out of what, and what's left of it (town.c). It's counted in tenths of a wagon */
#define STUFFS 16
#define YARDYEARS 173
struct yard {
    int have[STUFFS],made[STUFFS],used[STUFFS],came[STUFFS],went[STUFFS],price[STUFFS],yours[STUFFS],paid[STUFFS];
    int past[STUFFS][YARDYEARS]; /* the price every year, in percent of what it usually is */
    int winter,hungry,cold,wagons,robbed,hunger_year; /* how bad the winter was, 0 to 100, and who went without */
};

/* who owes who (town.c). Both ends are records, and either one can be you */
#define DEBTS 48
struct debt { int used,who,to,amount,year,due,missed,why; }; /* used is 1 */
#define DEBTINTS ((int)(sizeof(struct debt)/sizeof(int)))

/* words the town made up about things that happened (town.c) */
#define WORDS 24
struct coined { int used,family,rec,kind,year,known,x; }; /* known is the percent of the town that says it */
#define WORDINTS ((int)(sizeof(struct coined)/sizeof(int)))

/* the clock tower and everything else the town starts and maybe finishes (town.c) */
#define WORKSITES 6
struct worksite { int used,plot,boss,start,done,share,money,stuck,hurt,who; }; /* used is the kind plus 1, share is percent done, and who is whoever the statue's of */
#define WORKSITEINTS ((int)(sizeof(struct worksite)/sizeof(int)))
/* the ones who rob wagons (town.c). Everybody in it has a house in town and waves at you */
#define GANGMOST 6
struct gang { int used,name,boss,member[GANGMOST],year,loot,heat,jobs,known,gone,you; }; /* heat is how close the sheriff is, and known is what you know, in bits */
#define GANGINTS ((int)(sizeof(struct gang)/sizeof(int)))
/* the hole somebody's getting rich out of (town.c) */
struct shaft { int used,ore,owner,year,deep,left,timber,gas,wet,crew,hurt,strike,closed,yours,paid,sank,sealed; };
#define SHAFTINTS ((int)(sizeof(struct shaft)/sizeof(int)))
/* cats and dogs (town.c) */
#define PETS 24
struct pet { int used,dog,name,color,born,owner,catches,saved; }; /* used is 1, owner is a record or 0 */
#define PETINTS ((int)(sizeof(struct pet)/sizeof(int)))
/* somebody in town who doesn't get any older (town.c) */
struct stranger { int rec,born,fed,since,left,blamed,tried,guess[4]; };
#define STRANGERINTS ((int)(sizeof(struct stranger)/sizeof(int)))

/* what the mayor's decided this time (town.c) */
struct decree { int used,year,until,by,broke,jailed,last; }; /* used is the order plus 1, and broke is how many people got fined */
#define DECREEINTS ((int)(sizeof(struct decree)/sizeof(int)))

/* ═══ what's going on inside them ═══════════════════════════════════════ */

struct world {
    struct soul soul[TOWNSPOTS];
    signed char feel[TOWNSPOTS][TOWNSPOTS]; /* what the first one thinks of the second, -100 to 100 */
    struct record rec[RECORDS];
    struct deed deed[DEEDS];
    int deeds;               /* how many there have ever been */
    struct thing thing[RELICS];
    struct beast beast[BEASTS];
    struct crime crime[CRIMES];
    struct rumor rumor[RUMORS];
    struct club club[CLUBS];
    int now,fate,loud;       /* this year, what happens to whoever leaves next, and how much the town book heard about */
    int your_club,contest;
    struct wild wild;
    struct digs digs;
    struct near near[NEARS];
    struct near_news near_log[NEARNEWS];
    int near_told;           /* how much news there's ever been */
    int seat,bell;           /* the town with the courthouse, and the one with your bell */
    int bends[NEARBENDS];    /* the river on the map */
    struct building plot[PLOTS];
    struct sect sect[SECTS];
    int your_sect,left_church; /* left_church: 1 when you walked out of the one your family had */
    struct song song[SONGS];
    struct feast feast[FEASTS];
    struct fight fight[FIGHTLOG];
    int fights;              /* how many there have ever been */
    struct mind mind;
    struct front issue[PAPERYEARS];
    struct tale tale[TALES];
    int told[TALEMOST];      /* the last year each step in the talebooks was used to start one */
    int paper_title;         /* what the paper's called now, or 0 */
    struct ghost ghost[GHOSTS];
    struct scheme scheme[SCHEMES];
    struct land land;
    struct idea idea[IDEAS];
    int your_ride;           /* the last year you sat in a ditch looking for robbers */
    int your_talk;           /* the last year you stood on the barrel */
    int your_ideas;          /* a bit for each one you know */
    struct book book[BOOKS];
    struct yard yard;
    struct debt debt[DEBTS];
    int purse,failed,panic;  /* what people paid you back since you looked, how many couldn't pay this year, and the year of the last panic */
    struct coined word[WORDS];
    struct worksite site[WORKSITES];
    struct gang gang;
    struct shaft mine;
    struct pet pet[PETS];
    struct stranger night;
    struct decree decree;
    int great_fire,great_size; /* the year of the last big one, and how many buildings it took */
};
struct world world;

/* what things do. Up to 3 good tools help with the harvest */
#define THINGTOOL 0
#define THINGPOT 1
#define THINGQUILT 2
#define THINGFIDDLE 3
#define THINGCHAIR 4
#define THINGGUN 5
#define THINGBOOK 6
#define THINGRUG 7
#define THINGKINDS 8
int your_things(int kind) {
    int n,count=0;
    for (n=0;n<RELICS;n++) { count+=world.thing[n].used&&world.thing[n].owner==RECYOU&&(kind<0||world.thing[n].kind==kind); }
    return count;
}
int tool_help() { return smaller(your_things(THINGTOOL),3); }

/* ═══ who works on your farms ═══════════════════════════════════════════ */

struct kid {
    struct person person;
    int kin,suitor,asked;
    int name;         /* spot in kid_names */
    int born;
    int trait;
    int status;
    int left;         /* the year they left home, or came back from college */
    int school;       /* years of school */
    int farm_age;     /* leave school for the farm at this age, 0 follows the family */
    int college;      /* 1: went to college */
    int place;        /* where they went, a spot in kid_places */
    struct friendship friend;
    int book;         /* their spot in the family book */
};

struct labor {
    int pay;          /* spot in pay_steps */
    int morale;
    int farmer;       /* spot in farmer_traits. Random every game */
    int going;        /* the going wage, hundredths of a dollar a hand at 1800 prices */
    int black;        /* Black workers out of every 1000 farmhands around here */
    int farm_value;   /* how well the farms around here do, 100 is normal. They want more workers when it's up */
    int per_farm;     /* hands every farm needs this year */
    int wanted;       /* tenths of hands you went looking for this year */
    int hired;        /* tenths of hands working for you this year */
    int quit;         /* tenths of hands that walked off this year */
    int drafted;      /* tenths of hands away in the army. Come back when the war's over */
    int work;         /* percent of a full crew's work your farms get this year */
    int bonus;        /* percent more or less the farms get done this year from events */
    int farm_age;     /* family plan, overridden on each child's profile */
    int school_year;  /* when the school board sends its reminder */
    int bunkhouse;
    int helped;       /* people you helped on their way to freedom */
    int threat_year;  /* the last time the hands threatened to walk off */
    int wave;         /* how many newcomers come from Europe this game, percent of normal */
    int baby_due;     /* the year a baby's coming, or 0 */
    int once;         /* bits for the news that only comes once */
    int news_year;    /* the last time families from the slave states were in the news */
    int union_deal;   /* 1: you agreed to the union's ten-hour days */
    int kid_count;
    struct kid kids[MAXKIDS];
    int pull[LABORPULLS];          /* tenths of a percent of the town's farmhands who came (or left) this year */
    int past_going[LABORYEARS];    /* hundredths of a dollar, at 1800 prices */
    int past_paid[LABORYEARS];
    int past_crew[LABORYEARS];     /* tenths of hands working, family and hired */
    int past_family[LABORYEARS];
    int past_morale[LABORYEARS];
};

struct labor labor;

/* Town choices last until the next harvest. A bond of 3 unlocks a proposal. */
struct household {
    int partner,bond,married,evening,helper,lead,request;
};
struct household house;

int wild_harvest();
int wild_chores();
int mind_harvest();
int water_harvest();
/* what you did last night does to the harvest */
int evening_work(void) { return house.evening==1?-8:house.evening>=4?-4:house.evening==2?2:0; }
int planned_work_bonus(void) {
    return life.carry+law_harvest()+neighbor_help()+tool_help()+wild_harvest()-wild_chores()+mind_harvest()+water_harvest()+house.helper*6+evening_work();
}
const char* spouse_role(void) { return "Wife"; }
const char* farmer_name(void) { return life.heir<0?"You":kid_names[life.heir]; }
/* Each regular hand has a stable name, trait and hire year. The earliest
   active hire leads the crew. The county economy still uses tenths. */
const char* hand_names[][HANDNAMES]={
    { "Eli","Ada","Ben","May","Will","Sam","Rose","Tom","Lucy","Otis","Kate","Isaac","Jane",
     "Cal","Molly","Ed","Grace","Joe","Annie","Hugh","Mary","Jack","Sid","Belle","Roy","Lily"},
    { "Otto","Ida","Hans","Anna","Karl","Emil","Lotte","Franz","Elsa","Kurt","Greta","Jakob","Eva",
     "Fritz","Marta","Georg","Alma","Felix","Lena","Josef","Minna","Arno","Paul","Hilda","Ernst","Dora"},
    { "Sean","Nora","Pat","Molly","Owen","Finn","Brigid","Hugh","Anne","Colm","Rose","Rory","Maeve",
     "Donal","Una","Cian","Mary","Liam","Nell","Seamus","Eileen","Brian","Aidan","Moira","Joe","Grace"},
    { "Jules","Adele","Louis","Marie","Luc","Paul","Lucie","Jean","Rose","Andre","Louise","Pierre","Jeanne",
     "Henri","Odette","Emile","Aline","Gaston","Claire","Rene","Agathe","Marcel","Alain","Anne","Leon","Berthe"},
    /* Ojibwe, then Lakota. Bear, Star, Eagle, Flower and so on, with women's names where worker_female says so */
    { "Makwa","Anang","Migizi","Waabigwan","Giizhig","Waabooz","Memengwaa","Bizhiw","Waaseya","Amik","Miskwaa","Ogimaa","Niibin",
     "Maang","Giizis","Animikii","Ziigwan","Benesi","Waaban","Ajijaak","Nibi","Mooz","Ode","Zaagaate","Noodin","Ishkode"},
    { "Mato","Wichahpi","Chetan","Zitkala","Wanbli","Mahpiya","Wachiwi","Tashunka","Wastewin","Hehaka","Zintkala","Cetan","Anpo",
     "Ohitika","Winona","Tatanka","Makawi","Sapa","Maka","Kangi","Hanwi","Sunka","Wichapi","Luta","Hota","Wanahca"},
    { "Sven","Ingrid","Olaf","Astrid","Nils","Erik","Karin","Leif","Helga","Knut","Signe","Lars","Britta",
     "Magnus","Solveig","Anders","Linnea","Gunnar","Kristin","Bjorn","Freja","Axel","Arvid","Sigrid","Rolf","Gudrun"},
    { "Jan","Zofia","Marek","Wanda","Josef","Pawel","Halina","Stefan","Hanna","Piotr","Irena","Adam","Ewa",
     "Tomasz","Maria","Karol","Helena","Witold","Julia","Roman","Danuta","Leon","Antoni","Olga","Henryk","Lucyna"},
    { "Eli","Ada","Ben","May","Will","Sam","Rose","Tom","Lucy","Otis","Kate","Isaac","Jane",
     "Cal","Molly","Ed","Grace","Joe","Annie","Hugh","Mary","Jack","Sid","Belle","Roy","Lily"}
};
const char* hand_first_name(int id,int origin) { return hand_names[origin][id%HANDNAMES]; }
const char* hand_traits[3]={ "Ambitious","Sociable","Steady" };
const char* lead_effects[3]={ "Asks for raises more often.","Crew nights give +16 morale.","A missed raise hurts less." };
struct hand {
    int id,since,away;
    struct person person;
    struct friendship friend;
};
struct hand_list {
    int count,next,visit_year,hire_year,visit_bonus,pass_year;
    struct hand people[CREWCAP];
};
struct hand_list roster;
int hand_in_event=-1;
struct kid* kid_in_event=NULL;

/* Drafted hands, students and expected babies keep their places. */
int crew_space(void) {
    int i,spaces=CREWCAP-roster.count-(labor.baby_due!=0);
    for (i=0;i<labor.kid_count;i++) { if (labor.kids[i].status!=KIDGONE) { spaces--; } }
    return bigger(0,spaces);
}

int dad_works(void) { return life.dad_hand&&hand_index(life.dad_hand-1)>=0; }
void add_hand_name(char* text,int id) {
    int i,origin=life.applicant.origin;
    if (life.dad_hand&&id+1==life.dad_hand) { text_add(text,"Dad");return; }
    for (i=0;i<roster.count;i++) {
        if (roster.people[i].id==id) { origin=roster.people[i].person.origin;break; }
    }
    if (cousin_with_id(id)>=0) { origin=life.cousins[cousin_with_id(id)].person.origin; }
    text_add(text,hand_names[origin][id%HANDNAMES]);
    if (cousin_with_id(id)>=0) { return; }
    if (is_native(origin)) { return; }
    text_add(text," ");
    text_add_char(text,'A'+(id*7+id/HANDNAMES)%26);text_add(text,".");
}

int hand_index(int id) {
    int i;
    for (i=0;i<roster.count;i++) { if (roster.people[i].id==id) { return i; } }
    return -1;
}
/* somebody on the farm or looking for work already has this name */
int name_taken(int id) { return hand_index(id)>=0||id==roster.next; }

int active_hand(int number) {
    int i;
    for (i=0;i<roster.count;i++) {
        if (!roster.people[i].away&&number--==0) { return i; }
    }
    return -1;
}

void sync_hands(void) {
    int i,lead=active_hand(0);
    labor.hired=labor.drafted=0;
    for (i=0;i<roster.count;i++) {
        if (roster.people[i].away) { labor.drafted+=10; }
        else { labor.hired+=10; }
    }
    house.lead=lead<0?0:roster.people[lead].id%3;
    if (lead<0) { house.request=0; }
    if (roster.count==0) { labor.morale=60;labor.union_deal=0; }
}

int hire_hand(int year) {
    struct hand *hand;
    if (!crew_space()) { return 0; }
    hand=&roster.people[roster.count++];
    hand->id=roster.next;hand->since=year;hand->away=0;
    hand->person=life.applicant;
    hand->friend.bond=0;hand->friend.memory=MEMNONE;hand->friend.year=year;
    roster.hire_year=year;
    life.ad=0;
    roster.next=next_hand_id(roster.next);
    new_applicant(roster.next,year);
    sync_hands();
    return 1;
}

void release_hand(int index) {
    int i;
    if (index<0||index>=roster.count||roster.people[index].away) { return; }
    for (i=index+1;i<roster.count;i++) { roster.people[i-1]=roster.people[i]; }
    roster.count--;
    sync_hands();
}

/* ─── kids ──────────────────────────────────────────────────────── */

int kid_age(const struct kid* kid,int year) {
    return year-kid->born;
}

/* a name nobody in the family has yet */
int kin_named_that(const char* name);
int family_name(int origin) {
    int n,tries,base,count,start,name,taken;
    origin=origin==SLAVIC?4:origin>FRENCH?0:origin; /* the Polish names are the last ones */
    base=origin?40+(origin-1)*24:0;count=origin?24:40;start=rand_range(0,count-1);
    /* the first time around it can't be anybody's name in the whole family, and the second time only not a brother's or sister's */
    for (tries=0;tries<count*2;tries++) {
        name=base+(start+2*(tries%(count/2))+tries%count/(count/2))%count;
        taken=(life.heir>=0&&same_text(kid_names[name],kid_names[life.heir]))||(tries<count&&kin_named_that(kid_names[name]));
        for (n=0;n<LOCALS;n++) {
            if (life.town[n].support_start&&same_text(kid_names[life.town[n].child_name],kid_names[name])) { taken=1; }
        }
        for (n=0;n<labor.kid_count;n++) { if (same_text(kid_names[labor.kids[n].name],kid_names[name])) { taken=1; } }
        if (!taken) { return name; }
    }
    return base+start;
}

/* a kid's personality comes out of their genes, with some luck. Two calm parents don't usually get a little devil */
int born_personality(const struct person* p) {
    int odds[KIDTRAITS],n,total=0,temper=hidden_sum(p,HIDTEMPER),cheer=hidden_sum(p,HIDCHEER),roam=hidden_sum(p,HIDROAM),wits=bigger(gene_sum(p,GENEWITS)-p->dull,0);
    odds[TRAITHARD]=4+gene_sum(p,GENEHARDY)*5;odds[TRAITLAZY]=4+(6-gene_sum(p,GENEHARDY))*4;
    odds[TRAITCLEVER]=2+wits*wits*2;odds[TRAITBOOKISH]=2+wits*wits*2;
    odds[TRAITRESTLESS]=2+roam*roam*2;odds[TRAITHOMEBODY]=2+(6-roam)*(6-roam)*2;
    odds[TRAITSTRONG]=2+gene_sum(p,GENEMUSCLE)*gene_sum(p,GENEMUSCLE)*2;
    odds[TRAITMISCHIEF]=2+temper*temper*2;odds[TRAITCHARMING]=2+cheer*cheer*2;
    for (n=0;n<KIDTRAITS;n++) { total+=odds[n]; }
    total=rand_range(1,total);
    for (n=0;n<KIDTRAITS-1&&total>odds[n];n++) { total-=odds[n]; }
    return n;
}

/* the years something terrible goes around: a spot in illness_table, or 0 */
#define ILLCHOLERA 7
#define ILLFLU 8
int epidemic(int year) { return year==1832||year==1849||year==1866?ILLCHOLERA:year==1918?ILLFLU:0; }

/* a new baby. Returns its spot, or -1 if the family's full */
int add_kid(int born) {
    struct kid *kid;
    if (labor.kid_count>=MAXKIDS||!crew_space()) { return -1; }
    kid=&labor.kids[labor.kid_count];
    mem_set(kid,0,sizeof(*kid));
    kid->name=family_name(life.self.origin);
    kid->born=born;
    inherit_person(&kid->person,&life.self,&life.town[house.partner].person,born,kid->name%2);
    kid->trait=born_personality(&kid->person);
    kid->status=KIDHOME;
    kid->left=0;kid->school=0;kid->farm_age=0;kid->college=0;kid->place=0;
    kid->friend.bond=1;kid->friend.memory=MEMNONE;kid->friend.year=born;
    labor.kid_count++;
    return labor.kid_count-1;
}

int valid_farm_age(int age) {
    return age==5||age==8||age==10||age==12||age==14;
}

int farm_age(const struct kid* kid) {
    return kid->farm_age?kid->farm_age:labor.farm_age;
}

/* The family can switch a child back to school before age 14. */
int kid_in_school(const struct kid* kid,int year) {
    int age=kid_age(kid,year);
    return kid->status==KIDHOME&&age>=6&&age<farm_age(kid);
}

/* tenths of a hand a kid works */
int kid_tenths(const struct kid* kid,int year) {
    int age=kid_age(kid,year),tenths;
    if (kid->status!=KIDHOME||age<5) { return 0; }
    /* Light chores only at 5-7. Older pupils help outside school hours. */
    if (age<8) {
        if (age<farm_age(kid)) { return 0; }
        return keep_between(2+kid_traits[kid->trait].work,1,3);
    }
    if (age<13) { tenths=4; } else if (age<16) { tenths=7; } else { tenths=10; }
    tenths=bigger(tenths+kid_traits[kid->trait].work,1);
    if (kid_in_school(kid,year)) { tenths=bigger(1,tenths/2); }
    return (tenths*work_share(&kid->person,year)+50)/100;
}

#define PARENTWORKS 66 /* too old to hire after this */
/* what your parents get done when they live with you */
int parent_tenths(int year) {
    int n,age,total=0;
    for (n=0;n<2;n++) {
        age=year-life.parent[n].born;
        if (life.roomers&(1<<n)) { total+=((age<60?7:age<70?4:age<80?2:1)*work_share(&life.parent[n],year)+50)/100; }
    }
    return total;
}
int family_tenths(int year) {
    int n,total=parent_tenths(year);
    for (n=0;n<labor.kid_count;n++) { total+=kid_tenths(&labor.kids[n],year); }
    return total;
}

int kids_at_home() {
    int n,count=0;
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].status==KIDHOME) { count++; } }
    return count;
}

int mother_age(int year) { return year-life.town[house.partner].person.born; }

int family_chance(int year) {
    int age=mother_age(year),chance;
    if (!house.married||!crew_space()||labor.kid_count>=MAXKIDS||
        labor.baby_due||age<18||age>=45||farmer_age(year)<18) { return 0; }
    /* two people who can't stand each other don't have many. Two who can't leave each other alone have a lot */
    chance=1+house.bond*6+life.trust*3+(this_year.evening==2?10:0);
    if (age>=35) { chance=chance*(46-age)/12; }
    return chance*big_family(&life.town[house.partner].person)/100;
}

int support_bill(int year) {
    int i,amount=0;
    for (i=0;i<LOCALS;i++) {
        int since=life.town[i].support_start;
        if (since>0&&life.town[i].pay_support&&year-since<18) { amount+=bigger(1,town_dollars(3)); }
    }
    return amount;
}

void kin_wife(int i,int year);
void marry_contact(int i) {
    kin_wife(i,history_year);
    life.wife=life.town[i].person;
    house.partner=i;house.married=1;house.bond=bigger(life.town[i].bond,3);
    life.town[i].bond=house.bond;life.trust=3;life.last_supper=history_year;life.widowed=0;
}

/* food and clothes for the kids at home, and college for the ones away. Dollars at town prices */
int family_cost() {
    int n,hundredths=0,dollars=0;
    for (n=0;n<labor.kid_count;n++) {
        if (labor.kids[n].status==KIDHOME) { hundredths+=KIDCOST; }
        if (labor.kids[n].status==KIDCOLLEGE) { dollars+=TUITION; }
    }
    hundredths+=KIDCOST*((life.roomers&1)+((life.roomers>>1)&1));
    if (labor.farmer==FARMERTHRIFTY) { hundredths=hundredths*3/4; }
    return town_dollars(hundredths)/100+town_dollars(dollars);
}

/* the bigger kids make the farms do better when they're clever, or went to school */
int kid_bonus(int year) {
    int n,bonus=0;
    const struct kid *kid;
    for (n=0;n<labor.kid_count;n++) {
        kid=&labor.kids[n];
        if (kid->status!=KIDHOME||kid_age(kid,year)<13) { continue; }
        if (kid->trait==TRAITCLEVER) { bonus+=2; }
        if (kid->school>=4) { bonus+=(kid->trait==TRAITBOOKISH)?3:1; }
        if (kid->school>=8) { bonus++; }
        if (kid->college) { bonus+=5; }
    }
    return smaller(bonus,10);
}

/* ─── hands and wages ───────────────────────────────────────────── */

/* the machines each do a hand's work on every farm */
int hands_a_farm(struct items* items) {
    int hands=HANDSAFARM;
    if (items->owned[ITEMREAPER]) { hands--; }
    if (items->owned[ITEMTRACTOR]) { hands--; }
    return hands;
}

/* tenths of hands it takes to run every farm */
int crew_needed(int farm_count) {
    return labor.per_farm*10*farm_count;
}

int crew_shortage(int farms,int per_farm,int year) {
    return bigger(0,per_farm*10*farms-owner_work(year)-family_tenths(year)-labor.hired);
}

/* tenths of a job one hired worker does */
int hand_tenths(const struct hand* hand,int year) {
    return hand->away?0:(10*work_share(&hand->person,year)+50)/100;
}

/* and the whole crew. Not everybody does a full job */
int crew_tenths(int year) {
    int n,total=0;
    for (n=0;n<roster.count;n++) { total+=hand_tenths(&roster.people[n],year); }
    return total;
}

int planned_coverage(int needed,int year,int extra) {
    return smaller(100,per_hundred(owner_work(year)+family_tenths(year)+bigger(crew_tenths(year)+extra,0),bigger(1,needed)));
}

/*
How much of a full harvest that much work brings in, both out of 1000. Two people get more done than one twice, since
somebody can hold the other end. After about half a crew every new worker adds less than the last one, a full crew gets
all of it, and past that they mostly get in each other's way.
*/
#define CREWMOST 1390
int crew_curve_made(int work) {
    int t=keep_between(work,0,CREWMOST),square=t*t/1000;
    return (857*t+551*square-408*(square*t/1000))/1000;
}
/* what one more worker's worth of work adds, at that point on the curve */
int crew_curve_next(int work) {
    int t=keep_between(work,0,CREWMOST);
    return 857+1102*t/1000-1224*(t*t/1000)/1000;
}
int work_there_is(int year,int extra) { return owner_work(year)+family_tenths(year)+bigger(crew_tenths(year)+extra,0); }
/* percent of a full harvest */
int crew_made(int needed,int year,int extra) { return (crew_curve_made(work_there_is(year,extra)*1000/bigger(1,needed))+5)/10; }

/* how many farms there's anybody to plant. A farm needs a bit more than half the workers it could use, and you can always
do one by yourself */
int farms_with_crew(struct items* items,int year,int extra) {
    int need=hands_a_farm(items)*10;
    return bigger(1,(2*work_there_is(year,extra)+need)/(2*need));
}
int farms_you_can_plant(struct items* items,int year) { return farms_with_crew(items,year,0); }
/* farms with something growing on them. Nobody works on an empty one */
int farms_planted(struct farm* farms) { int n=0;for (;farms!=NULL;farms=farms->next_farm) { n+=farms->current_crop!=FARMRESTING; } return n; }

#define QUIRKHARVESTMAX 8 /* the most everybody's quirks can add to the harvest, or take off */
#define QUIRKMORALEMAX 8

/* everybody who's working: you, your wife, the kids from 13 up and the crew */
int crew_quirks(int year,int morale) {
    int i,sum,most=morale?QUIRKMORALEMAX:QUIRKHARVESTMAX;
    const struct person *wife=&life.town[house.partner].person;
    sum=morale?quirk_morale(&life.self):quirk_harvest(&life.self);
    if (house.married) { sum+=morale?quirk_morale(wife):quirk_harvest(wife); }
    for (i=0;i<labor.kid_count;i++) {
        const struct kid *kid=&labor.kids[i];
        if (kid->status!=KIDHOME||kid_age(kid,year)<13) { continue; }
        sum+=morale?quirk_morale(&kid->person):quirk_harvest(&kid->person);
    }
    for (i=0;i<roster.count;i++) {
        if (roster.people[i].away) { continue; }
        sum+=morale?quirk_morale(&roster.people[i].person):quirk_harvest(&roster.people[i].person);
    }
    return keep_between(sum,-most,most);
}

int bond_work(int bond) {
    return bond==5?2:bond>=3?1:0;
}

int crew_bonds(int year) {
    int i,bonus=0;
    for (i=0;i<roster.count;i++) {
        if (!roster.people[i].away) { bonus+=bond_work(roster.people[i].friend.bond); }
    }
    for (i=0;i<labor.kid_count;i++) {
        if (kid_tenths(&labor.kids[i],year)>0) { bonus+=bond_work(labor.kids[i].friend.bond); }
    }
    return bonus;
}

/* Preview the actual work calculation with today's morale and known bookings. */
int crew_output(int coverage,int year,int bonus,int hired) {
    int work=coverage+farmer_traits[labor.farmer].work+kid_bonus(year)+crew_bonds(year)+crew_quirks(year,0)+bonus;
    if (hired) {
        /* how they feel already counts in how much each one does. See work_share */
        if (labor.union_deal) { work--; }
    }
    return keep_between(work,20,125);
}

int forecast_work(struct items* items,int farms,int year,int extra) {
    int needed=hands_a_farm(items)*10*smaller(farms,farms_with_crew(items,year,extra));
    return crew_output(crew_made(needed,year,extra),year,planned_work_bonus()+roster.visit_bonus,labor.hired+extra);
}

/* what you pay a hand a year, hundredths of a dollar at 1800 prices */
int pay_rate() {
    return labor.going*pay_steps[labor.pay]/100;
}

/* dollars at town prices for that many tenths of hands */
int wage_bill(int tenths) {
    return town_dollars(tenths*pay_rate()/10)/100;
}

/* the part of running the farms that isn't the hands: foremen, bookkeepers, fences and whatever events add. It was
the whole cost before there were wages, so the hands' $10 a farm comes off. It can go under $0 when events take
some off, like the Grange buying seed for everybody */
int farm_overhead(struct effect* effects,int farm_count) {
    int per_farm=town_dollars(10+(farm_count-1))+effect_total(effects,EFFECTEXPENSES,ALLTARGETS);
    /* rounded the same way as wage_bill, so a full crew at the going wage costs exactly what it used to */
    return bigger(per_farm,0)*farm_count-town_dollars(farm_count*HANDSAFARM*BASEWAGE)/100;
}

/* Only the farmer works on a new farm. */
void labor_defaults() {
    mem_set(&labor,0,sizeof(labor));
    mem_set(&roster,0,sizeof(roster));
    mem_set(&house,0,sizeof(house));
    story_start(1800,0);
    hand_in_event=-1;kid_in_event=NULL;
    labor.pay=PAYGOING;
    labor.farm_age=14;
    labor.morale=60;
    labor.farmer=rand_range(0,FARMERTRAITS-1);
    labor.going=BASEWAGE;
    labor.black=80;labor.farm_value=100;
    labor.per_farm=HANDSAFARM;
    labor.work=OWNERWORK*10/HANDSAFARM;
    labor.wave=rand_range(50,150);
}

void labor_start() {
    labor_defaults();
    { int i;for(i=0;i<26;i++) { wetness[i]=60; } }
    mem_set(&house,0,sizeof(house));
    roster.next=next_hand_id(rand_range(0,HANDNAMES-1));
    new_applicant(roster.next,1800);
}

#endif
