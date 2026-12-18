#ifndef LABOR
#define LABOR

#include "politics.c"
#include "workers.c"

/*
Every year, before the other events: hands come to town or leave it, the kids grow up, you hire your crew, and the
crew decides how it feels about you.

Slavery is against the law where your farm is, but it's legal right across the river in Kentucky and Virginia, and it changes
who's looking for work here:
- Poor families from the slave states keep moving north, because it's hard to earn a living where planters use the
  unpaid work of enslaved people. There's less of that once Congress bans bringing enslaved people in from abroad.
- People escaping slavery come through on their way to Canada. Before the Fugitive Slave Act many stay and work here.
  After it, helping them can get you fined and most go all the way to Canada. If the South leaves the country, nobody
  here has to send anyone back, so more stay.
- Once slavery ends, some of the people freed come north looking for work.
The events about slavery are told plainly. There's no way to own anyone, and nothing pays you for turning anyone in.
*/

#define ONCEFSA 1
#define ONCEFREEDOM 2
#define ONCESOUTHFREE 4
#define ONCEEXODUS 8
#define ONCESHARE 16
#define ONCEUNION 32
#define ONCESCHOOL 64

#define PLACEANY 0
#define PLACEWEST 1
#define PLACEGOLD 2
#define PLACEWAR 3
#define KIDPLACES 13

struct kid_place {
    const char* went;   /* "Ezekiel moved to town to work at the mill." */
    const char* from;   /* "Ezekiel sent home $5 from the mill." */
    int first;
    int last;
    int needs;
};

const struct kid_place kid_places[KIDPLACES]={
    { "moved to town to work at the mill.","from the mill.",1800,LASTYEAR,PLACEANY },
    { "got married and started a farm down the road.","from down the road.",1800,LASTYEAR,PLACEANY },
    { "went west to claim land of their own.","from out west.",1800,LASTYEAR,PLACEWEST },
    { "went to California to look for gold.","from California.",1849,1856,PLACEGOLD },
    { "joined the army.","from the army.",1800,LASTYEAR,PLACEWAR },
    { "went to sea on a whaling ship.","from a whaling ship.",1800,1860,PLACEANY },
    { "got a job on the railroad.","from the railroad.",1830,LASTYEAR,PLACEANY },
    { "became a schoolteacher in the next county.","from the next county.",1800,LASTYEAR,PLACEANY },
    { "opened a pie shop in town.","from the pie shop.",1800,LASTYEAR,PLACEANY },
    { "ran off with a traveling circus.","from the circus.",1800,LASTYEAR,PLACEANY },
    { "moved to the big city back east.","from back east.",1800,LASTYEAR,PLACEANY },
    { "went to work on a riverboat.","from the river.",1811,LASTYEAR,PLACEANY },
    { "got a job building motor cars in a big factory.","from the motor car factory.",1908,LASTYEAR,PLACEANY }
};

#define CREWEVENTS 16
#define CREWRAILROAD 0
#define CREWHURT 1
#define CREWDANCE 2
#define CREWNAPPING 3
#define CREWBUNKHOUSE 4
#define CREWSUNDAYS 5
#define CREWNEWCOMERS 6
#define CREWWEDDING 7
#define CREWTHRESHING 8
#define CREWUNION 9
#define CREWBARN 10
#define CREWCHICKENS 11
#define CREWSINGING 12
#define CREWNEIGHBOR 13
#define CREWHEAT 14
#define CREWFISHING 15

struct crew_event {
    const char* name;
    unsigned int color;
    int weight;
    int first;
    int last;
};

const struct crew_event crew_events[CREWEVENTS]={
    { "Railroad Jobs",ORANGE,6,1830,1890 },
    { "Hurt Hand",RED,5,1800,LASTYEAR },
    { "Harvest Dance",YELLOW,5,1800,LASTYEAR },
    { "Napping Hands",BROWN,4,1800,LASTYEAR },
    { "Bunkhouse",BROWN,3,1800,LASTYEAR },
    { "Sundays Off",WHITE,3,1800,LASTYEAR },
    { "Newcomers",CYAN,5,1800,LASTYEAR },
    { "Wedding",MAGENTA,3,1800,LASTYEAR },
    { "Threshing Crew",GOLD,3,1850,LASTYEAR },
    { "Union",RED,3,1869,LASTYEAR },
    { "Barn Raising",GREEN,3,1800,LASTYEAR },
    { "Chicken Thief",ORANGE,2,1800,LASTYEAR },
    { "Singing Hand",YELLOW,2,1800,LASTYEAR },
    { "Rival Farmer",ORANGE,3,1800,LASTYEAR },
    { "Heat Wave",RED,3,1800,LASTYEAR },
    { "Fishing Day",BLUE,2,1800,LASTYEAR }
};

/* ─── helpers ───────────────────────────────────────────────────── */

void labor_event(struct event_info* shown,const char* name,unsigned int color) {
    nation_event(shown,name,color);
    shown->icon='*';
}

/* the events about slavery get no icon */
void freedom_event(struct event_info* shown,const char* name) {
    nation_event(shown,name,WHITE);
    shown->icon=' ';
}

void add_kid_name(char* text,const struct kid* kid) {
    text_add(text,kid_names[kid->name]);text_add(text," ");
}

void morale_add(int amount) {
    labor.morale=keep_between(labor.morale+amount,0,100);
}

/* some of the crew walks off */
void hands_quit(int tenths) {
    tenths=smaller(tenths,labor.hired);
    labor.hired-=tenths;labor.quit+=tenths;
}

/* hands who join partway through. They get paid like everyone else */
void hands_join(int tenths) {
    labor.hired+=tenths;
}

int hired_hands() {
    return labor.hired/10;
}

/* a big war takes hands from every farm. The frontier wars don't */
int draft_war_going() {
    int n;
    for (n=0;n<nation.conflict_count;n++) {
        if (nation.conflict_end[n]==0&&conflict_table[nation.conflict_kind[n]].hands>=2) { return 1; }
    }
    return 0;
}

/* slavery is legal right across the river */
int slavery_next_door() {
    int n,regions[2]={ REGKY,REGVA };
    for (n=0;n<2;n++) {
        if (nation.slave[regions[n]]&&(nation.owner[regions[n]]==OWNERUS||nation.owner[regions[n]]==OWNERSOUTH)) { return 1; }
    }
    return 0;
}

/* the South got away, and Kentucky or Virginia went with it. The law here doesn't send anybody back across a border */
int south_abroad() {
    return nation.owner[REGKY]==OWNERSOUTH||nation.owner[REGVA]==OWNERSOUTH;
}

/* the Fugitive Slave Act makes helping anybody escape a crime here */
int fugitive_act() {
    return nation.happened[THINGCOMP1850]>0&&!south_abroad()&&!nation.happened[THINGFREEDOM];
}

int slave_regions() {
    int n,count=0;
    for (n=0;n<REGIONS;n++) {
        if (nation.slave[n]&&nation.status[n]==STATUSSTATE&&nation.part_of[n]==NOREGION
            &&(nation.owner[n]==OWNERUS||nation.owner[n]==OWNERSOUTH)) { count++; }
    }
    return count;
}

int event_slot(const char* name) {
    int n;
    for (n=0;n<EVENTCOUNT;n++) { if (same_text(events[n].name,name)) { return n; } }
    return -1;
}

/* ─── hands coming and going ────────────────────────────────────── */

void labor_pulls(struct game* game) {
    int n,year=game->year,slave,free_year,wave,gold=event_slot("Gold Rush");
    mem_set(labor.pull,0,sizeof(labor.pull));

    /* newcomers from Europe come in waves: after the wars with Napoleon, in the 1830s, after the potato famine and
    1848, after the Civil War, and in the 1880s */
    wave=2;
    if (year>=1816&&year<=1819) { wave=5; }
    if (year>=1830&&year<=1837) { wave=7; }
    if (year>=1846&&year<=1854) { wave=15; }
    if (year>=1866&&year<=1873) { wave=12; }
    if (year>=1880&&year<=1893) { wave=14; }
    if (draft_war_going()) { wave/=2; }
    labor.pull[PULLEUROPE]=wave*labor.wave/100;

    /* families who can't make a living next to slavery move north */
    slave=slave_regions();
    if (slave>0) {
        labor.pull[PULLSLAVESTATES]=slave*8/bigger(slave+count_states(0),1);
        if (!nation.happened[THINGIMPORTS]) { labor.pull[PULLSLAVESTATES]+=2; }
    }

    /* people escaping slavery. Before the Fugitive Slave Act some stay. After it, most go on to Canada */
    if (slavery_next_door()) {
        if (south_abroad()) { labor.pull[PULLESCAPE]=3; }
        else if (!nation.happened[THINGCOMP1850]) { labor.pull[PULLESCAPE]=1; }
    }

    /* freed people looking for work, from the US or from a Confederacy that got away */
    free_year=nation.happened[THINGFREEDOM];
    if (free_year>0&&year>free_year&&year-free_year<=15) { labor.pull[PULLFREED]=3; }
    free_year=nation.happened[THINGSOUTHFREE];
    if (free_year>0&&south_abroad()&&year>free_year&&year-free_year<=15) { labor.pull[PULLFREED]+=3; }
    if (year==1879&&nation.happened[THINGFREEDOM]) { labor.pull[PULLFREED]+=2; }

    /* the armies coming home */
    for (n=0;n<nation.conflict_count;n++) {
        if (nation.conflict_end[n]==year-1&&conflict_table[nation.conflict_kind[n]].hands>=2) { labor.pull[PULLSOLDIERS]+=10; }
    }
    labor.pull[PULLSOLDIERS]=smaller(labor.pull[PULLSOLDIERS],15);

    /* free land pulls hands west, and the Homestead Act gives it away */
    if (nation.happened[THINGHOMESTEAD]>0&&year-nation.happened[THINGHOMESTEAD]<30) { labor.pull[PULLWEST]=-8; }
    else { labor.pull[PULLWEST]=-count_frontier()/6; }

    /* gold */
    if (gold>=0&&game->event_counts[gold]>0&&year>=1849&&year<=1852) { labor.pull[PULLGOLD]=-15; }
    if (year>=1859&&year<=1860) { labor.pull[PULLGOLD]=-4; }
    if (year>=1897) { labor.pull[PULLGOLD]=-4; }

    /* the railroads are always hiring */
    /* railroads are going up all over from the 1830s, and the most hands go while this game's is being built here */
    if (year>=1830) { labor.pull[PULLRAILROAD]=-2; }
    if (railroad_building(year)) { labor.pull[PULLRAILROAD]=-4; }
    /* the dust storms blow families off the Plains, and some of them end up here */
    if (weather.dust>0) { labor.pull[PULLDUST]=8; }
}

int pull_total() {
    int n,total=0;
    for (n=0;n<LABORPULLS;n++) { total+=labor.pull[n]; }
    return total;
}

/* the hands that come move in with nothing, so no money gets made. The ones that leave town take nothing either */
void move_town_hands(struct county* county) {
    int moving=part_of(county->people[JOBFARMHANDS],pull_total(),1000);
    if (moving>=0) { county_add_folks(county,JOBFARMHANDS,moving);return; }
    moving=smaller(-moving,county->people[JOBFARMHANDS]/4);
    county->people[JOBFARMHANDS]-=moving;
    county->moved[JOBFARMHANDS]-=moving;
}

/* the big moves get a headline the year they start */
void pull_news(int* before) {
    if (labor.pull[PULLEUROPE]>=10&&before[PULLEUROPE]<10) { add_early_news(tr("Ships full of newcomers from Europe are landing. Hands are easy to find.")); }
    if (labor.pull[PULLSOLDIERS]>0&&before[PULLSOLDIERS]==0) { add_early_news(tr("The soldiers are home from the war and looking for work. Hands are easy to find.")); }
    if (labor.pull[PULLWEST]<=-8&&before[PULLWEST]>-8) { add_early_news(tr("Hands are leaving to claim free land out west. Wages are going up.")); }
    if (labor.pull[PULLGOLD]<0&&before[PULLGOLD]==0) { add_early_news(tr("Hands are running off to dig for gold. Wages are going up.")); }
    if (labor.pull[PULLRAILROAD]<=-4&&before[PULLRAILROAD]>-4) { add_early_news(tr("The railroads are hiring every hand they can get.")); }
}

/* the going wage follows how well the town's farmhands are getting by */
void going_wage(struct county* county) {
    int ratio=keep_between(county->wealth[JOBFARMHANDS]*100/start_wealth[CLASSPOOR],60,200);
    labor.going=(labor.going*2+BASEWAGE*ratio/100)/3;
}

/* ─── kids ──────────────────────────────────────────────────────── */

int place_ok(int place,int year) {
    const struct kid_place *info=&kid_places[place];
    if (year<info->first||year>info->last) { return 0; }
    switch (info->needs) {
        case PLACEWEST: { return count_frontier()>0; }
        case PLACEWAR: { return draft_war_going(); }
        default: { return 1; }
    }
}

int pick_place(const struct kid* kid,int year) {
    int place,tries;
    for (tries=0;tries<30;tries++) {
        place=rand_range(0,KIDPLACES-1);
        if (kid->trait==TRAITRESTLESS&&tries<10&&place!=2&&place!=3&&place!=5&&place!=9) { continue; }
        if (place_ok(place,year)) { return place; }
    }
    return 0;
}

void kid_news(struct game* game,const char* name,unsigned int color,const char* text,int* ans) {
    struct event_info shown;
    labor_event(&shown,name,color);
    tell_event(&shown,text,ans);
}

const char* mischief_text[6]={
    "let the pigs out. They ate the neighbor's pies, and you paid for them.",
    "put a frog in the preacher's hat. You paid for a new hat.",
    "painted the cow blue. The paint cost money and the cow is not happy.",
    "tried to ride the mule backwards and fell in the pond. You paid the doctor.",
    "traded your good boots for a jar of tadpoles. You bought new boots.",
    "taught the rooster to crow at midnight. Nobody slept, and you bought earplugs."
};

const char* option_college[2]={ "Send them to college","Not this year" };

void ask_college(struct game* game,struct kid* kid,int* ans) {
    struct event_info shown;
    char text[EVENTTEXTLEN];
    labor_event(&shown,"College",CYAN);
    text[0]='\0';add_kid_name(text,kid);
    text_add(text,tr("wants to go to college. It costs $"));text_add_int(text,town_dollars(TUITION));text_add(text," ");
    text_add(text,tr("a year for 4 years. They'd come back knowing all the latest farming, and the farms would make 5% more."));
    if (show_event(&shown,text,option_college,2,ans)==1) {
        kid->status=KIDCOLLEGE;kid->left=game->year;
    }
}

/* one kid's year. Returns 1 if there was news */
int kid_year(struct game* game,struct kid* kid,int* ans) {
    char text[EVENTTEXTLEN];
    int age=kid_age(kid,game->year),odds,amount;
    text[0]='\0';
    if (kid->status==KIDCOLLEGE) {
        if (game->year-kid->left<4) { return 0; }
        kid->status=KIDHOME;kid->college=1;kid->left=game->year;
        add_kid_name(text,kid);text_add(text,tr("came home from college with a diploma and big ideas. The farms make 5% more."));
        kid_news(game,"Back from College",CYAN,text,ans);
        return 1;
    }
    if (kid->status==KIDGONE) {
        if (game->year-kid->left<2||game->year-kid->left>25||rand_range(1,100)>5) { return 0; }
        amount=town_dollars(rand_range(3,12));
        game->money+=amount;
        add_kid_name(text,kid);text_add(text,tr("sent home $"));text_add_int(text,amount);text_add(text," ");
        text_add(text,tr(kid_places[kid->place].from));
        kid_news(game,"Letter Home",GREEN,text,ans);
        return 1;
    }
    if (kid_in_school(kid,game->year)) { kid->school++; }
    /* growing up and leaving home */
    if (age>=16) {
        odds=kid_traits[kid->trait].leave;
        if (age>=25) { odds*=2; }
        if (rand_range(1,100)<=odds) {
            kid->status=KIDGONE;kid->left=game->year;kid->place=pick_place(kid,game->year);
            add_kid_name(text,kid);text_add(text,tr(kid_places[kid->place].went));
            kid_news(game,"Grown Up",GREEN,text,ans);
            return 1;
        }
        if (age<=18&&!kid->college&&(kid->trait==TRAITBOOKISH||kid->school>=4)&&rand_range(1,100)<=25
            &&game->money>=town_dollars(TUITION)*2) {
            ask_college(game,kid,ans);
            return 1;
        }
    }
    if (age<16&&rand_range(1,100)<=3) {
        amount=town_dollars(rand_range(2,5));
        game->money-=amount;
        year_cost_add("The doctor",amount);
        town_pay(JOBSHOPKEEPERS,amount);
        add_kid_name(text,kid);text_add(text,tr("came down with the measles. The doctor cost $"));text_add_int(text,amount);text_add(text,".");
        kid_news(game,"Sick Kid",RED,text,ans);
        return 1;
    }
    if (age>=8&&age<18&&rand_range(1,100)<=4) {
        amount=town_dollars(rand_range(2,6));
        game->money+=amount;
        add_kid_name(text,kid);text_add(text,tr("won a blue ribbon at the county fair for the biggest pumpkin. The prize was $"));
        text_add_int(text,amount);text_add(text,".");
        kid_news(game,"County Fair",GOLD,text,ans);
        return 1;
    }
    if (kid->trait==TRAITMISCHIEF&&age>=5&&age<16&&rand_range(1,100)<=20) {
        amount=bigger(town_dollars(rand_range(1,3)),1);
        game->money-=amount;
        year_cost_add("Mischief",amount);
        town_pay(JOBSHOPKEEPERS,amount);
        add_kid_name(text,kid);text_add(text,tr(mischief_text[rand_range(0,5)]));
        text_add(text," (-$");text_add_int(text,amount);text_add(text,")");
        kid_news(game,"Mischief",MAGENTA,text,ans);
        return 1;
    }
    return 0;
}

/* a kid who's been gone a long time makes room for a new one */
void reuse_kid_slots(int year) {
    int n,m;
    for (n=0;n<labor.kid_count;n++) {
        if (labor.kids[n].status!=KIDGONE||year-labor.kids[n].left<=25) { continue; }
        for (m=n;m<labor.kid_count-1;m++) { labor.kids[m]=labor.kids[m+1]; }
        labor.kid_count--;
        return;
    }
}

int youngest_age(int year) {
    int n,youngest=99;
    for (n=0;n<labor.kid_count;n++) {
        if (labor.kids[n].status==KIDHOME) { youngest=smaller(youngest,kid_age(&labor.kids[n],year)); }
    }
    return youngest;
}

void family_year(struct game* game,int* ans) {
    char text[EVENTTEXTLEN];
    int n,news=0,slot;
    reuse_kid_slots(game->year);
    if (labor.baby_due==game->year) {
        labor.baby_due=0;
        slot=add_kid(game->year);
        if (slot>=0) {
            text[0]='\0';
            text_add(text,tr("A baby was born! You named the baby"));text_add(text," ");text_add(text,kid_names[labor.kids[slot].name]);
            text_add(text,". ");text_add(text,tr("Babies don't work, but they sure eat."));
            kid_news(game,"New Baby",MAGENTA,text,ans);
            news++;
        }
    } else if (labor.more_kids&&labor.baby_due==0&&labor.kid_count<MAXKIDS&&youngest_age(game->year)>=2&&rand_range(1,100)<=30) {
        labor.baby_due=game->year+1;
        add_early_news(tr("A baby is on the way!"));
    }
    for (n=0;n<labor.kid_count&&news<2;n++) { news+=kid_year(game,&labor.kids[n],ans); }
    /* Ohio made young kids go to school part of the year in 1877, give or take, and the rest of the Midwest about then */
    if (!labor.school_law&&game->year>=1870&&rand_range(1,100)<=15) {
        labor.school_law=game->year;
        text[0]='\0';text_add(text,tr(region_name(home_region())));text_add(text," ");
        text_add(text,tr("passed a law that young kids have to go to school part of every year. They'll help less on the farm, but they'll learn more."));
        kid_news(game,"School Law",WHITE,text,ans);
    }
}

/* ─── slavery and freedom ───────────────────────────────────────── */

const char* option_escape_safe[3]={ "Hide them and help them north","Offer them paid work","Stay out of it" };
const char* option_escape_law[2]={ "Hide them and help them north","Stay out of it" };

void ask_escape(struct game* game,int* ans) {
    struct event_info shown;
    char text[EVENTTEXTLEN];
    int size=rand_range(2,6),fine=town_dollars(40),food=bigger(town_dollars(2),1),pick,law=fugitive_act();
    freedom_event(&shown,"Underground Railroad");
    text[0]='\0';
    text_add(text,tr("Late one night a family of"));text_add(text," ");text_add_int(text,size);text_add(text," ");
    text_add(text,tr("escaping slavery came to your door. They are trying to reach Canada."));text_add(text," ");
    if (law) {
        text_add(text,tr("Under the Fugitive Slave Act, anyone caught helping them can be fined $"));text_add_int(text,fine);text_add(text,".");
        pick=show_event(&shown,text,option_escape_law,2,ans);
        if (pick==2) { pick=3; }
    } else {
        text_add(text,tr("Many people who make it this far north stay and work here."));
        pick=show_event(&shown,text,option_escape_safe,3,ans);
    }
    if (pick==3) { return; }
    labor.helped+=size;
    if (pick==2) {
        hands_join(20);
        return;
    }
    game->money-=food;
    year_cost_add("Food and a wagon ride",food);
    town_pay(JOBSHOPKEEPERS,food);
    if (law&&rand_range(1,100)<=15) {
        game->money-=fine;
        year_cost_add("Fugitive Slave Act fine",fine);
        freedom_event(&shown,"Fined");
        tell_event(&shown,tr("A marshal found out you helped a family escape slavery. You paid the fine."),ans);
    }
}

const char* option_freed[2]={ "Hire them","No work for them now" };

void ask_freed(struct game* game,int* ans) {
    struct event_info shown;
    freedom_event(&shown,"Looking for Work");
    if (show_event(&shown,tr("A family freed from slavery came north looking for farm work. They'd work for the same pay as everyone else."),option_freed,2,ans)==1) {
        hands_join(20);
    }
}

void freedom_news(struct game* game,const char* name,const char* text,int* ans) {
    struct event_info shown;
    freedom_event(&shown,name);
    tell_event(&shown,tr(text),ans);
}

void freedom_year(struct game* game,int* ans) {
    int year=game->year,free_year=nation.happened[THINGFREEDOM];
    if (!(labor.once&ONCEFSA)&&nation.happened[THINGCOMP1850]>0&&!south_abroad()&&!free_year) {
        labor.once|=ONCEFSA;
        freedom_news(game,"Fugitive Slave Act","The new Fugitive Slave Act says anyone up north who helps a person escaping slavery can be fined or jailed. Most people escaping slavery now go all the way to Canada.",ans);
    }
    if (!(labor.once&ONCEFREEDOM)&&free_year>0&&year>free_year) {
        labor.once|=ONCEFREEDOM;
        freedom_news(game,"Freedom","About four million people were freed from slavery. Most stayed in the South, working for wages or for a share of the crop. Some came north looking for work.",ans);
    }
    if (!(labor.once&ONCESOUTHFREE)&&nation.happened[THINGSOUTHFREE]>0&&south_abroad()&&year>nation.happened[THINGSOUTHFREE]) {
        labor.once|=ONCESOUTHFREE;
        freedom_news(game,"Freedom","Slavery ended in the Confederate States too. Some of the people freed there came north looking for work.",ans);
    }
    if (!(labor.once&ONCEEXODUS)&&year==1879&&free_year>0) {
        labor.once|=ONCEEXODUS;
        freedom_news(game,"Exodusters","Thousands of Black families left the South for Kansas, looking for land of their own and safety from violence.",ans);
    }
    if (!(labor.once&ONCESHARE)&&free_year>0&&year>=free_year+5&&count_owned(OWNERSOUTH)==0) {
        labor.once|=ONCESHARE;
        freedom_news(game,"Sharecropping","In the South, many freed families ended up sharecropping: farming a landowner's fields for a share of the crop, and often falling into debt to them.",ans);
    }
    if (slave_regions()>0&&slavery_next_door()&&year>=1805&&year-labor.news_year>=15&&rand_range(1,100)<=25) {
        labor.news_year=year;
        freedom_news(game,"Moving North","More families from Kentucky and Virginia moved north. Many said they couldn't earn a living where planters used the unpaid work of enslaved people.",ans);
    }
    if (slavery_next_door()&&(!free_year||south_abroad())&&!nation.happened[THINGSOUTHFREE]&&year>=1810&&rand_range(1,100)<=10) {
        ask_escape(game,ans);
    }
    if (free_year>0&&year>free_year&&year-free_year<=30&&rand_range(1,100)<=8) {
        ask_freed(game,ans);
    }
}

/* ─── the crew ──────────────────────────────────────────────────── */

const char* option_threat_raise[4]={ "Give them a raise","Pay them a bonus","Talk them round","Say no" };
const char* option_threat[3]={ "Pay them a bonus","Talk them round","Say no" };

/* when they're fed up they say so */
void ask_threat(struct game* game,int* ans) {
    struct event_info shown;
    char text[EVENTTEXTLEN];
    int bonus=bigger(town_dollars(hired_hands()),1),pick,can_raise=labor.pay<PAYSTEPS-1,odds;
    labor.threat_year=game->year;
    labor_event(&shown,"Walking Off",RED);
    text[0]='\0';
    text_add(text,tr("Your hands are fed up. They say they'll walk off unless things get better."));text_add(text," ");
    if (pay_steps[labor.pay]<100) { text_add(text,tr("You pay less than the going wage.")); }
    else { text_add(text,tr("There aren't enough of them to do all the work.")); }
    text_add(text," ");text_add(text,tr("A bonus would cost $"));text_add_int(text,bonus);text_add(text,".");
    if (can_raise) { pick=show_event(&shown,text,option_threat_raise,4,ans); }
    else { pick=show_event(&shown,text,option_threat,3,ans)+1; }
    switch (pick) {
        case 1: { labor.pay++;morale_add(15);break; }
        case 2: {
            if (game->money<bonus) { hands_quit(labor.hired/3);break; }
            game->money-=bonus;year_cost_add("Bonus",bonus);town_pay(JOBFARMHANDS,bonus);
            morale_add(12);
            break;
        }
        case 3: {
            odds=(labor.farmer==FARMERKIND||labor.farmer==FARMERJOLLY)?70:45;
            if (rand_range(1,100)<=odds) { morale_add(8); }
            else { morale_add(-5);hands_quit(labor.hired/4); }
            break;
        }
        default: {
            hands_quit(labor.hired*((labor.farmer==FARMERSTUBBORN)?20:40)/100);
            morale_add(6); /* the ones who stayed weren't the grumblers */
            break;
        }
    }
}

int crew_event_ok(struct game* game,int n) {
    const struct crew_event *info=&crew_events[n];
    if (game->year<info->first||game->year>info->last) { return 0; }
    switch (n) {
        case CREWRAILROAD: { return railroad_building(game->year)&&labor.hired>=10&&labor.pay<=PAYGOING; }
        case CREWNEIGHBOR: { return labor.hired>=10&&labor.pay<=PAYGOING; }
        case CREWHURT: case CREWWEDDING: case CREWCHICKENS: case CREWSINGING: { return labor.hired>=10; }
        case CREWNAPPING: { return labor.hired>=20; }
        case CREWBUNKHOUSE: { return !labor.bunkhouse&&count_farms(game->farms)>=2; }
        case CREWSUNDAYS: { return labor.farmer!=FARMERPIOUS; }
        case CREWNEWCOMERS: { return labor.pull[PULLEUROPE]>=7; }
        case CREWUNION: { return !(labor.once&ONCEUNION)&&labor.hired>=20; }
        default: { return 1; }
    }
}

int pick_crew_event(struct game* game) {
    int n,total=0,roll;
    for (n=0;n<CREWEVENTS;n++) { if (crew_event_ok(game,n)) { total+=crew_events[n].weight; } }
    if (total==0) { return -1; }
    roll=rand_range(1,total);
    for (n=0;n<CREWEVENTS;n++) {
        if (!crew_event_ok(game,n)) { continue; }
        roll-=crew_events[n].weight;
        if (roll<=0) { return n; }
    }
    return -1;
}

/* pay for something in town. Returns 0 if you can't afford it */
int labor_spend(struct game* game,const char* name,int amount,int job) {
    if (game->money<amount) { return 0; }
    game->money-=amount;
    year_cost_add(name,amount);
    town_pay(job,amount);
    return 1;
}

/* a two-way choice: yes is 1, no is 2 */
int crew_ask(const struct crew_event* info,const char* text,const char* yes,const char* no,int* ans) {
    struct event_info shown;
    const char *options[2];
    options[0]=yes;options[1]=no;
    labor_event(&shown,info->name,info->color);
    return show_event(&shown,text,options,2,ans);
}

void crew_news(const struct crew_event* info,const char* text,int* ans) {
    struct event_info shown;
    labor_event(&shown,info->name,info->color);
    tell_event(&shown,text,ans);
}

/* "The doctor wants $4." */
void text_cost(char* text,const char* before,int amount) {
    text_add(text,tr(before));text_add_int(text,amount);text_add(text,".");
}

void run_crew_event(struct game* game,int n,int* ans) {
    const struct crew_event *info=&crew_events[n];
    char text[EVENTTEXTLEN];
    int amount;
    text[0]='\0';
    switch (n) {
        case CREWRAILROAD: {
            if (crew_ask(info,tr("The railroad is hiring track layers, and it pays more than you do. Some of your hands want to go."),
                "Match the railroad's pay","Let them go",ans)==1) { labor.pay++;morale_add(5); }
            else { hands_quit(10); }
            break;
        }
        case CREWHURT: {
            amount=town_dollars(rand_range(2,4));
            text_add(text,tr("A hand got kicked by a mule."));text_add(text," ");text_cost(text,"The doctor wants $",amount);
            if (crew_ask(info,text,"Pay the doctor","Tell him to walk it off",ans)==1&&labor_spend(game,"The doctor",amount,JOBSHOPKEEPERS)) { morale_add(6); }
            else { morale_add(-12); }
            break;
        }
        case CREWDANCE: {
            amount=bigger(town_dollars((labor.farmer==FARMERJOLLY)?1:2),1);
            text_add(text,tr("The hands want a dance after the harvest."));text_add(text," ");text_cost(text,"A fiddler and a pig roast cost $",amount);
            if (crew_ask(info,text,"Throw the dance","No dance",ans)==1&&labor_spend(game,"Harvest dance",amount,JOBSHOPKEEPERS)) { morale_add(10); }
            else { morale_add(-4); }
            break;
        }
        case CREWNAPPING: {
            if (crew_ask(info,tr("You found three hands asleep in the hayloft at noon. One of them was snoring so loud the chickens left."),
                "Dock their pay","Let it slide",ans)==1) { morale_add(-8);labor.bonus+=1; }
            else { morale_add(2); }
            break;
        }
        case CREWBUNKHOUSE: {
            amount=town_dollars(20);
            text_add(text,tr("The hands are sleeping in the barn with the cows."));text_add(text," ");text_cost(text,"A bunkhouse would cost $",amount);
            if (crew_ask(info,text,"Build the bunkhouse","The cows don't mind",ans)==1&&labor_spend(game,"Bunkhouse",amount,JOBLUMBERJACKS)) { labor.bunkhouse=1;morale_add(8); }
            break;
        }
        case CREWSUNDAYS: {
            if (crew_ask(info,tr("The hands want Sundays off. They say they'll work harder the other six days."),
                "Give them Sundays off","Sunday is a work day",ans)==1) { morale_add(8);labor.bonus-=2; }
            else { morale_add(-5); }
            break;
        }
        case CREWNEWCOMERS: {
            if (crew_ask(info,tr("A family just off the boat from Europe asked for work. They farmed back home and know what they're doing."),
                "Hire them","No room for them",ans)==1) { hands_join(15);labor.bonus+=2; }
            break;
        }
        case CREWWEDDING: {
            amount=bigger(town_dollars(1),1);
            text_add(text,tr("Your best hand is getting married. He wants the day off and a cake."));text_add(text," ");text_cost(text,"The cake costs $",amount);
            if (crew_ask(info,text,"Bake a cake","No cake",ans)==1&&labor_spend(game,"Wedding cake",amount,JOBSHOPKEEPERS)) { morale_add(5); }
            else { morale_add(-3); }
            break;
        }
        case CREWTHRESHING: {
            amount=town_dollars(count_farms(game->farms)*2);
            text_add(text,tr("A threshing crew with a steam thresher came by. They'll do all your threshing, so the hands can get other work done."));
            text_add(text," ");text_cost(text,"They want $",amount);
            if (crew_ask(info,text,"Hire the crew","Thresh it by hand",ans)==1&&labor_spend(game,"Threshing crew",amount,JOBFARMHANDS)) { labor.bonus+=5; }
            break;
        }
        case CREWUNION: {
            labor.once|=ONCEUNION;
            if (crew_ask(info,tr("The hands joined a labor union. They want ten-hour days, and they say they'll stick together."),
                "Agree to ten-hour days","Refuse",ans)==1) { labor.union_deal=1;morale_add(12); }
            else { morale_add(-12); }
            break;
        }
        case CREWBARN: {
            labor.bonus+=3;morale_add(3);
            crew_news(info,tr("The neighbors came for a barn raising. Lots of hands, lots of pie. The farms get more done this year."),ans);
            break;
        }
        case CREWCHICKENS: {
            if (crew_ask(info,tr("One of your hands was caught selling your chickens in town."),"Fire him","Make him pay for them",ans)==1) {
                hands_quit(10);morale_add(2);
            } else {
                game->money+=town_dollars(2);morale_add(-2);
            }
            break;
        }
        case CREWSINGING: {
            morale_add(4);
            crew_news(info,tr("One of your hands sings while he works. He says it makes the cows give more milk. It doesn't, but everybody's happier."),ans);
            break;
        }
        case CREWNEIGHBOR: {
            if (crew_ask(info,tr("A rival farmer is offering your hands more money to come work for him."),"Pay them more","Let them go",ans)==1) {
                labor.pay++;morale_add(5);
            } else {
                hands_quit(10);
            }
            break;
        }
        case CREWHEAT: {
            if (crew_ask(info,tr("It's as hot as an oven. The hands want to rest in the shade at noon."),"Let them rest","Keep working",ans)==1) {
                morale_add(4);labor.bonus-=2;
            } else {
                morale_add(-8);
            }
            break;
        }
        default: {
            amount=bigger(town_dollars(1),1);
            game->money+=amount;
            morale_add(3);labor.bonus-=1;
            text_add(text,tr("The hands snuck off to go fishing and came back with a barrel of catfish."));text_add(text," ");
            text_cost(text,"You sold it for $",amount);
            crew_news(info,text,ans);
            break;
        }
    }
}

/* ─── the year ──────────────────────────────────────────────────── */

/* how much of a full crew's work the farms get. Short-handed farms grow less */
int crew_work(int needed,int crew,int year) {
    int work=smaller(per_hundred(crew,bigger(needed,1)),100);
    if (labor.morale>=80) { work+=5; } else if (labor.morale>=65) { work+=2; }
    if (labor.morale<=20) { work-=6; } else if (labor.morale<=35) { work-=3; }
    work+=farmer_traits[labor.farmer].work+kid_bonus(year)+labor.bonus;
    if (labor.union_deal) { work-=1; }
    return keep_between(work,20,125);
}

/* what the crew's morale heads for */
int morale_target(int staffed,int year) {
    int n,target=50+(pay_steps[labor.pay]-100)*6/5+farmer_traits[labor.farmer].morale,charm=0;
    if (labor.bunkhouse) { target+=8; }
    if (labor.union_deal) { target+=4; }
    for (n=0;n<labor.kid_count;n++) {
        if (labor.kids[n].status==KIDHOME&&labor.kids[n].trait==TRAITCHARMING&&kid_age(&labor.kids[n],year)>=13) { charm+=4; }
    }
    target+=smaller(charm,8);
    if (staffed<100) { target-=(100-staffed)/2; }
    return keep_between(target,0,100);
}

/* find hands. Paying more gets you more of them. When hands are leaving town, they're hard to find */
void hire_crew(struct game* game) {
    int needed=crew_needed(count_farms(game->farms)),avail,scarce=0;
    labor.wanted=bigger(needed-family_tenths(game->year),0);
    if (pull_total()<0) { scarce=smaller(-pull_total()/2,30); }
    if (draft_war_going()) { scarce+=10; }
    avail=100+(pay_steps[labor.pay]-100)*2-scarce;
    if (labor.morale<50) { avail-=(50-labor.morale)/4; }
    labor.hired=part_of(labor.wanted,keep_between(avail,0,100),100);
    labor.hired=bigger(labor.hired-labor.drafted,0);
    labor.quit=0;
}

void labor_record(int year) {
    int index=year-1800,family=family_tenths(year);
    if (index<0||index>=LABORYEARS) { return; }
    labor.past_going[index]=labor.going;
    labor.past_paid[index]=pay_rate();
    labor.past_family[index]=family;
    labor.past_crew[index]=family+labor.hired;
    labor.past_morale[index]=labor.morale;
}

void labor_year(struct game* game,int* ans) {
    struct county *county=&game->market->county;
    int before[LABORPULLS],needed,staffed,n,event;
    for (n=0;n<LABORPULLS;n++) { before[n]=labor.pull[n]; }
    labor.bonus=0;
    labor.per_farm=hands_a_farm(&game->items);
    if (!draft_war_going()) { labor.drafted=0; }

    labor_pulls(game);
    move_town_hands(county);
    pull_news(before);
    going_wage(county);

    family_year(game,ans);
    hire_crew(game);

    needed=crew_needed(count_farms(game->farms));
    staffed=per_hundred(family_tenths(game->year)+labor.hired,bigger(needed,1));
    labor.morale=keep_between((labor.morale*2+morale_target(staffed,game->year))/3,0,100);

    if (labor.morale<35&&labor.hired>=10&&game->year-labor.threat_year>=2&&rand_range(1,100)<=70) { ask_threat(game,ans); }
    else if (rand_range(1,100)<=45) {
        event=pick_crew_event(game);
        if (event>=0) { run_crew_event(game,event,ans); }
    }
    freedom_year(game,ans);

    labor.work=crew_work(needed,family_tenths(game->year)+labor.hired,game->year);
    work_percent=labor.work;
    labor_record(game->year);
}

#endif
