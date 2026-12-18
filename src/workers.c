#ifndef WORKERS
#define WORKERS

#include "economy.c"
#include "makers.c"

/*
The people who work your farms. Slavery is against the law where your farm is, so everyone who works here gets paid.

- Every farm needs HANDSAFARM hands. A Mechanical Reaper and a Steam Tractor each do one hand's work on every farm.
- The going wage follows how well the town's farmhands are doing. When fewer of them are around, the rival farms
  shrink, crops sell for more, and the hands who are left want more.
- You pick what you pay: less than the going wage, the going wage, or more. Pay less and the crew gets fed up. Pay more
  and they work harder and are easy to find.
- Morale goes from 0 to 100. When it's low, hands threaten to leave and the farms get less out of them.
- Your kids eat and need clothes from the day they're born. They help from 8, work like a full hand from 16, and
  leave when they grow up.
- labor.c moves hands in and out of town every year and has all the events. laborscreen.c has the Workers screen.

Running the farms used to cost $10 a farm, plus $1 a farm for every other farm. That $10 is now the wages of 4 hands
at $2.50, so at the going wage with no kids it costs the same as before.
*/

#define HANDSAFARM 4
#define BASEWAGE 250      /* hundredths of a dollar a hand gets a year, at 1800 prices */
#define PAYSTEPS 5
#define PAYGOING 2        /* pay_steps[PAYGOING] is the going wage */
#define MAXKIDS 10
#define KIDNAMES 40
#define KIDTRAITS 9
#define FARMERTRAITS 6
#define LABORYEARS GAMEYEARS
#define LABORPULLS 9
#define KIDCOST 100       /* hundredths of a dollar a kid costs a year, at 1800 prices */
#define TUITION 6         /* dollars a year of college, at 1800 prices */

#define KIDHOME 0
#define KIDGONE 1
#define KIDCOLLEGE 2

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
    "Ambrose","Tabitha","Gideon","Ophelia","Lemuel","Winifred","Barnabas","Cordelia","Ichabod","Florence"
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
    { "Charming",0,12,"The hands like working with them" }
};

struct farmer_trait {
    const char* name;
    int morale;       /* added to what the crew's morale heads for */
    int work;         /* percent more or less the farms get done */
    const char* about;
};

const struct farmer_trait farmer_traits[FARMERTRAITS]={
    { "Kindly",6,0,"The hands like you, so morale is higher." },
    { "Stern",-4,3,"The hands work harder, but they like you less." },
    { "Thrifty",-2,0,"Your kids cost a quarter less, but the hands think you're cheap." },
    { "Jolly",4,0,"Everybody likes a good joke. Morale is higher and parties cost less." },
    { "Stubborn",-1,0,"When the hands make demands and you say no, fewer of them walk off." },
    { "Pious",5,-2,"Nobody works on Sundays. A little less gets done, but morale is higher." }
};

const char* pull_names[LABORPULLS]={
    "Newcomers from Europe","Families leaving the slave states","People escaping slavery","Freed people looking for work",
    "Soldiers back from the war","Free land out west","Gold out west","Railroad jobs","Families blown off the Plains"
};

struct kid {
    int name;         /* spot in kid_names */
    int born;
    int trait;
    int status;
    int left;         /* the year they left home, or came back from college */
    int school;       /* years of school */
    int college;      /* 1: went to college */
    int place;        /* where they went, a spot in kid_places */
};

struct labor {
    int pay;          /* spot in pay_steps */
    int morale;
    int farmer;       /* spot in farmer_traits. Random every game */
    int going;        /* the going wage, hundredths of a dollar a hand at 1800 prices */
    int per_farm;     /* hands every farm needs this year */
    int wanted;       /* tenths of hands you went looking for this year */
    int hired;        /* tenths of hands working for you this year */
    int quit;         /* tenths of hands that walked off this year */
    int drafted;      /* tenths of hands away in the army. Come back when the war's over */
    int work;         /* percent of a full crew's work your farms get this year */
    int bonus;        /* percent more or less the farms get done this year from events */
    int more_kids;    /* 1: you'd like more kids */
    int school;       /* 1: the kids go to school */
    int school_law;   /* the year Ohio made young kids go to school, or 0 */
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

/* ─── kids ──────────────────────────────────────────────────────── */

int kid_age(const struct kid* kid,int year) {
    return year-kid->born;
}

/* a name nobody in the family has yet */
int new_kid_name() {
    int n,tries,name=rand_range(0,KIDNAMES-1),taken;
    for (tries=0;tries<KIDNAMES;tries++) {
        taken=0;
        for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].name==name) { taken=1; } }
        if (!taken) { return name; }
        name=(name+1)%KIDNAMES;
    }
    return name;
}

/* a new baby. Returns its spot, or -1 if the family's full */
int add_kid(int born) {
    struct kid *kid;
    if (labor.kid_count>=MAXKIDS) { return -1; }
    kid=&labor.kids[labor.kid_count];
    kid->name=new_kid_name();
    kid->born=born;
    kid->trait=rand_range(0,KIDTRAITS-1);
    kid->status=KIDHOME;
    kid->left=0;kid->school=0;kid->college=0;kid->place=0;
    labor.kid_count++;
    return labor.kid_count-1;
}

/* school takes young kids out of the fields part of the year. Once it's the law, they have to go */
int kid_in_school(const struct kid* kid,int year) {
    int age=kid_age(kid,year);
    if (kid->status!=KIDHOME||age<6||age>=14) { return 0; }
    return labor.school||(labor.school_law>0&&year>=labor.school_law);
}

/* tenths of a hand a kid works */
int kid_tenths(const struct kid* kid,int year) {
    int age=kid_age(kid,year),tenths;
    if (kid->status!=KIDHOME||age<8) { return 0; }
    if (age<13) { tenths=4; } else if (age<16) { tenths=7; } else { tenths=10; }
    if (kid_in_school(kid,year)) { tenths/=2; }
    return bigger(tenths+kid_traits[kid->trait].work,1);
}

int family_tenths(int year) {
    int n,total=0;
    for (n=0;n<labor.kid_count;n++) { total+=kid_tenths(&labor.kids[n],year); }
    return total;
}

int kids_at_home() {
    int n,count=0;
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].status==KIDHOME) { count++; } }
    return count;
}

/* food and clothes for the kids at home, and college for the ones away. Dollars at town prices */
int family_cost() {
    int n,hundredths=0,dollars=0;
    for (n=0;n<labor.kid_count;n++) {
        if (labor.kids[n].status==KIDHOME) { hundredths+=KIDCOST; }
        if (labor.kids[n].status==KIDCOLLEGE) { dollars+=TUITION; }
    }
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

/* what it would cost to run that many farms this year with a full crew */
int full_crew_cost(struct effect* effects,int farm_count,int year) {
    return bigger(farm_overhead(effects,farm_count)+wage_bill(bigger(crew_needed(farm_count)-family_tenths(year),0)),0);
}

/* where things start in a new game, and in a save from before there were workers. A new game gets a couple of
little kids and a random farmer. Old saves get no kids, so they cost what they did */
void labor_defaults(int kids) {
    int n;
    mem_set(&labor,0,sizeof(labor));
    labor.pay=PAYGOING;
    labor.morale=60;
    labor.farmer=rand_range(0,FARMERTRAITS-1);
    labor.going=BASEWAGE;
    labor.per_farm=HANDSAFARM;
    labor.work=100;
    labor.more_kids=1;
    labor.wave=rand_range(50,150);
    for (n=0;n<kids;n++) { add_kid(1800-rand_range(0,6)); }
}

void labor_start() {
    labor_defaults(rand_range(0,2));
}

#endif
