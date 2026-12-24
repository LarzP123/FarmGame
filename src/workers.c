#ifndef WORKERS
#define WORKERS

#include "economy.c"
#include "makers.c"

/*
The people who work your farms. Slavery is against the law where your farm is, so everyone who works here gets paid.

- You cover two of the four jobs on your first farm. A Mechanical Reaper and a Steam Tractor each do one job on every farm.
- The going wage follows how well the town's farmhands are doing. When fewer of them are around, the rival farms
  shrink, crops sell for more, and the hands who are left want more.
- You pick what you pay: less than the going wage, the going wage, or more. Pay less and the crew gets fed up. Pay more
  and they work harder.
- Morale goes from 0 to 100. When it's low, hands threaten to leave and the farms get less out of them.
- School and chores follow each child's plan. Chores can start at 5 and children can work full-time from 16.
- labor.c moves hands in and out of town every year and has all the events. laborscreen.c has the Workers screen.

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

#include "people.c"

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
int family_name(int origin) {
    int n,tries,base,count,start,name,taken;
    origin=origin==SLAVIC?4:origin>FRENCH?0:origin; /* the Polish names are the last ones */
    base=origin?40+(origin-1)*24:0;count=origin?24:40;start=rand_range(0,count-1);
    for (tries=0;tries<count;tries++) {
        name=base+(start+2*(tries%(count/2))+tries/(count/2))%count;
        taken=life.heir>=0&&same_text(kid_names[name],kid_names[life.heir]);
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
void labor_defaults(int kids) {
    int n;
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
    for (n=0;n<kids;n++) { add_kid(1800-rand_range(0,6)); }
}

void labor_start() {
    labor_defaults(0);
    { int i;for(i=0;i<26;i++) { wetness[i]=60; } }
    mem_set(&house,0,sizeof(house));
    roster.next=next_hand_id(rand_range(0,HANDNAMES-1));
    new_applicant(roster.next,1800);
    
}

#endif
