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
#define KIDPLACES 14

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
    { "got a job building motor cars in a big factory.","from the motor car factory.",1908,LASTYEAR,PLACEANY },
    { "went to pour drinks at a bar in the next town.","from the bar.",1800,LASTYEAR,PLACEANY }
};

#define CREWEVENTS 17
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
#define CREWILLNESS 16

struct crew_event {
    const char* name;
    unsigned int color;
    int weight;
    int first;
    int last;
};

const struct crew_event crew_events[CREWEVENTS]={
    { "Railroad Jobs",ORANGE,6,1830,1890 },
    { "Hurt Worker",RED,5,1800,LASTYEAR },
    { "Harvest Dance",YELLOW,5,1800,LASTYEAR },
    { "Napping Workers",BROWN,4,1800,LASTYEAR },
    { "Bunkhouse",BROWN,3,1800,LASTYEAR },
    { "Sundays Off",WHITE,3,1800,LASTYEAR },
    { "Newcomers",CYAN,5,1800,LASTYEAR },
    { "Wedding",MAGENTA,3,1800,LASTYEAR },
    { "Threshing Crew",GOLD,3,1850,LASTYEAR },
    { "Union",RED,3,1869,LASTYEAR },
    { "Barn Raising",GREEN,3,1800,LASTYEAR },
    { "Chicken Thief",ORANGE,2,1800,LASTYEAR },
    { "Singing Worker",YELLOW,2,1800,LASTYEAR },
    { "Rival Farmer",ORANGE,3,1800,LASTYEAR },
    { "Heat Wave",RED,3,1800,LASTYEAR },
    { "Fishing Day",BLUE,2,1800,LASTYEAR },
    { "Dysentery",RED,5,1800,LASTYEAR }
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

/* Losing a job removes a real hand, including from next season's payroll. */
void hands_quit(int tenths) {
    int count=smaller((tenths+9)/10,labor.hired/10),index,i;
    char t[80];
    while (count-->0) {
        index=active_hand(labor.hired/10-1);
        for (i=0;i<roster.count;i++) {
            /* the ones who like you least go first. Loyal people hold on longer and footloose ones don't */
            if (!roster.people[i].away&&roster.people[i].friend.bond-2*quirk_leave(&roster.people[i].person)
                <roster.people[index].friend.bond-2*quirk_leave(&roster.people[index].person)) { index=i; }
        }
        t[0]='\0';add_hand_name(t,roster.people[index].id);text_add(t," left the crew.");
        history_add(ORANGE,t);add_early_news(t);
        release_hand(index);
        labor.quit+=10;
    }
}

/* Job offers accepted during a harvest start immediately. */
void hands_join(int count) {
    char t[80];
    while (count-->0&&hire_hand(history_year)) {
        t[0]='\0';add_hand_name(t,roster.people[roster.count-1].id);text_add(t," joined the crew.");
        history_add(GREEN,t);add_early_news(t);
    }
}

int hired_hands() {
    return labor.hired/10;
}

/* a big war takes hands from every farm. The frontier wars don't */
int draft_war_going() {
    int n;
    /* Canada sits out the wars that are only the US's, and it's in the one in Europe from the first day */
    if (home_foreign()) {
        for (n=0;n<nation.conflict_count;n++) { if (nation.conflict_end[n]==0&&war_up_north(nation.conflict_kind[n])&&conflict_table[nation.conflict_kind[n]].hands>=2) { return 1; } }
        return europe_at_war();
    }
    for (n=0;n<nation.conflict_count;n++) {
        if (nation.conflict_end[n]==0&&conflict_table[nation.conflict_kind[n]].hands>=2) { return 1; }
    }
    return 0;
}

/* slavery is legal right across the river */
int slavery_next_door() {
    int n,regions[2]={ REGKY,REGVA };
    if (home_canada()&&!home_ontario()) { return 0; } /* nobody walks to Saskatchewan */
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
    return !home_foreign()&&nation.happened[THINGCOMP1850]>0&&!south_abroad()&&!nation.happened[THINGFREEDOM];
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

int guess_year=1800; /* the year it is, for the wage curves */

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
    if (labor.pull[PULLEUROPE]>=10&&before[PULLEUROPE]<10) { add_early_news(tr("Ships full of newcomers from Europe are landing. Workers are easy to find.")); }
    if (labor.pull[PULLSOLDIERS]>0&&before[PULLSOLDIERS]==0) { add_early_news(tr("The soldiers are home from the war and looking for work. Workers are easy to find.")); }
    if (labor.pull[PULLWEST]<=-8&&before[PULLWEST]>-8) { add_early_news(tr("Workers are leaving to claim free land out west. Wages are going up.")); }
    if (labor.pull[PULLGOLD]<0&&before[PULLGOLD]==0) { add_early_news(tr("Workers are running off to dig for gold. Wages are going up.")); }
    if (labor.pull[PULLRAILROAD]<=-4&&before[PULLRAILROAD]>-4) { add_early_news(tr("The railroads are hiring every worker they can get.")); }
}

#include "labormarket.c"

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

/* girls get married, teach, tend bar or go live with an aunt. Everything else is for the boys */
#define KIDBAR 13
int pick_place(const struct kid* kid,int year) {
    int place,tries;
    for (tries=0;tries<60;tries++) {
        place=rand_range(0,KIDPLACES-1);
        if (kid->person.female?place!=1&&place!=7&&place!=10&&place!=KIDBAR:place==KIDBAR) { continue; }
        if (kid->trait==TRAITRESTLESS&&tries<10&&place!=2&&place!=3&&place!=5&&place!=9) { continue; }
        if (place_ok(place,year)) { return place; }
    }
    return 1;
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
    kid_in_event=kid;
    if (show_event(&shown,text,option_college,2,ans)==1) {
        kid->status=KIDCOLLEGE;kid->left=game->year;
        outcome_say("They packed a trunk and left. You pay for it every year for 4 years, and they don't work on the farm until they're back.");
        remember(&kid->friend,game->year,MEMCOLLEGE,1);
    }
    kid_in_event=NULL;
}

void sick_child(struct game* game,struct kid* kid,int* ans) {
    struct event_info illness;
    const char* options[2]={ "Stay by their side  (+2 bond, -4% harvest)","Ask a neighbor to sit with them" };
    int amount=bigger(1,town_dollars(rand_range(2,5)));
    char text[EVENTTEXTLEN];
    game->money-=amount;
    year_cost_add("The doctor",amount);town_pay(JOBSHOPKEEPERS,amount);
    labor_event(&illness,"Sick Kid",RED);
    text[0]='\0';add_kid_name(text,kid);
    text_add(text,"came down with measles. The doctor charged $");text_add_int(text,amount);
    text_add(text,". Who will keep them company while they recover?");
    kid_in_event=kid;
    if (show_event(&illness,text,options,2,ans)==1) {
        remember(&kid->friend,game->year,MEMBEDSIDE,2);
        labor.bonus-=4;
        copy_string(text,"You stayed with ");text_add(text,kid_names[kid->name]);text_add(text," through the fever. -4% harvest.");
        history_add(GOLD,text);add_early_news(text);
    }
    kid_in_event=NULL;
}

#include "kinbook.c"
#include "kinship.c"
#include "townlife.c"
#include "sickness.c"
#include "mayor.c"
#include "barnyear.c"

/* one kid's year. Returns 1 if there was news */
int kid_year(struct game* game,struct kid* kid,int* ans) {
    char text[EVENTTEXTLEN];
    int age=kid_age(kid,game->year),odds,amount;
    text[0]='\0';
    if (kid->status==KIDWAR) { return 0; }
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
    if (courtship(game,kid,ans)) { return 1; }
    /* growing up and leaving home */
    if (age>=16) {
        odds=kid_traits[kid->trait].leave;
        if (age>=25) { odds*=2; }
        if (kid->friend.bond>=3) { odds=(odds+1)/2; }
        if (quirk_leave(&kid->person)>0) { odds*=2; }
        if (quirk_leave(&kid->person)<0) { odds=(odds+1)/2; }
        if (age>=18&&(age>=32||rand_range(1,100)<=odds)) {
            kid->status=KIDGONE;kid->left=game->year;kid->place=pick_place(kid,game->year);
            if (age<18&&kid->place==1) { kid->place=0; }
            if (kid->place==1&&game->money>=town_dollars(5)) {
                struct event_info wedding;
                const char* gifts[2]={ "Send a gift","Send good wishes" };
                amount=town_dollars(5);
                labor_event(&wedding,"Wedding",GOLD);
                add_kid_name(text,kid);
                text_add(text,"is getting married and moving down the road. Send $");
                text_add_int(text,amount);text_add(text," for the new farm?");
                if (show_event(&wedding,text,gifts,2,ans)==1) {
                    game->money-=amount;year_cost_add("Wedding gift",amount);
                    town_pay(JOBFARMHANDS,amount);morale_add(4);
                }
                return 1;
            }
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
        sick_child(game,kid,ans);
        return 1;
    }
    if (age>=8&&age<18&&rand_range(1,100)<=4) {
        amount=town_dollars(rand_range(2,6));
        game->money+=amount;
        add_kid_name(text,kid);text_add(text,tr("won a blue ribbon at the county fair for the biggest pumpkin. The prize was $"));
        remember(&kid->friend,game->year,MEMFAIR,1);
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
        if (!labor.kids[n].kin&&!labor.kids[n].person.female) { continue; }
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
    int n,news=0;
    reuse_kid_slots(game->year);
    if (labor.baby_due==game->year) {
        labor.baby_due=0;
        welcome_baby(game,ans);news++;
    }
    tavern_baby(game,ans);
    outcome_show(ans);
    pay_support(game);
    people_year(game,ans);
    if (life.line_ended) { return; }
    if (family_chance(game->year)&&youngest_age(game->year)>=2&&
        rand_range(1,100)<=family_chance(game->year)) { expect_baby(game->year); }
    for (n=0;n<labor.kid_count;n++) {
        if (kid_in_school(&labor.kids[n],game->year)) { labor.kids[n].school++; }
        if (news<2) { news+=kid_year(game,&labor.kids[n],ans);book_rest("The kids");outcome_show(ans); }
    }
    /* The reminder leaves the player's family and individual plans intact. */
    if (!labor.school_year&&game->year>=1870&&rand_range(1,100)<=15) {
        labor.school_year=game->year;
        text[0]='\0';text_add(text,tr(home_name()));text_add(text," ");
        text_add(text,"teachers are encouraging school through age 13. Four school years help with farming later. Choose a family plan in Pay & school or set one child's plan in Workers.");
        kid_news(game,"School Board",WHITE,text,ans);
    }
}

/* ─── slavery and freedom ───────────────────────────────────────── */

const char* option_escape_safe[3]={ "Hide them and help them north","Offer two paid jobs","Stay out of it" };
const char* option_escape_north[3]={ "Feed them and drive them to town","Offer two paid jobs","Stay out of it" };
const char* option_escape_law[2]={ "Hide them and help them north","Stay out of it" };

void ask_escape(struct game* game,int* ans) {
    const char* choices[2];
    struct event_info shown;
    char text[EVENTTEXTLEN];
    int size=rand_range(2,6),fine=town_dollars(40),food=bigger(town_dollars(2),1),pick,law=fugitive_act();
    freedom_event(&shown,"Underground Railroad");
    text[0]='\0';
    text_add(text,tr("Late one night a family of"));text_add(text," ");text_add_int(text,size);text_add(text," ");
    text_add(text,tr("escaping slavery came to your door."));text_add(text," ");
    text_add(text,home_foreign()?"They walked all the way to Canada, so nobody can take them back. They need supper and somewhere to go.":"They are trying to reach Canada.");text_add(text," ");
    if (law) {
        text_add(text,tr("Under the Fugitive Slave Act, anyone caught helping them can be fined $"));text_add_int(text,fine);text_add(text,".");
        pick=show_event(&shown,text,option_escape_law,2,ans);
        if (pick==2) { pick=3; }
    } else if (crew_space()<2) {
        choices[0]=home_foreign()?option_escape_north[0]:option_escape_law[0];choices[1]="Stay out of it";
        pick=show_event(&shown,text,choices,2,ans)==1?1:3;
    } else {
        text_add(text,tr("Many people who make it this far north stay and work here."));
        pick=show_event(&shown,text,home_foreign()?option_escape_north:option_escape_safe,3,ans);
    }
    if (pick==3) { return; }
    labor.helped+=size;
    if (pick==2) {
        hands_join(2);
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

const char* option_freed[2]={ "Hire two workers","No work for them now" };

void ask_freed(struct game* game,int* ans) {
    struct event_info shown;
    freedom_event(&shown,"Looking for Work");
    if (show_event(&shown,tr("A family freed from slavery came north looking for farm work. They'd work for the same pay as everyone else."),option_freed,2,ans)==1) {
        hands_join(2);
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
    if (!home_canada()&&slave_regions()>0&&slavery_next_door()&&year>=1805&&year-labor.news_year>=15&&rand_range(1,100)<=25) {
        labor.news_year=year;
        freedom_news(game,"Moving North","More families from Kentucky and Virginia moved north. Many said they couldn't earn a living where planters used the unpaid work of enslaved people.",ans);
    }
    if (slavery_next_door()&&(!free_year||south_abroad())&&!nation.happened[THINGSOUTHFREE]&&year>=1810&&rand_range(1,100)<=10) {
        ask_escape(game,ans);
    }
    if (crew_space()>=2&&free_year>0&&year>free_year&&year-free_year<=30&&rand_range(1,100)<=8) {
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
    text_add(text,tr("Your workers are fed up. They say they'll walk off unless things get better."));text_add(text," ");
    if (pay_steps[labor.pay]<100) { text_add(text,tr("You pay less than the going wage.")); }
    else { text_add(text,tr("There aren't enough of them to do all the work.")); }
    text_add(text," ");text_add(text,tr("A bonus would cost $"));text_add_int(text,bonus);text_add(text,".");
    if (can_raise) { pick=show_event(&shown,text,option_threat_raise,4,ans); }
    else { pick=show_event(&shown,text,option_threat,3,ans)+1; }
    switch (pick) {
        case 1: { labor.pay++;morale_add(15);outcome_say("They cheered, threw their hats in the air and went back to work.");break; }
        case 2: {
            if (game->money<bonus) { hands_quit(labor.hired/3);outcome_say("You didn't have the money for the bonus, and they noticed.");break; }
            game->money-=bonus;year_cost_add("Bonus",bonus);town_pay(JOBFARMHANDS,bonus);
            morale_add(12);outcome_say("Everybody got a bonus, so nobody walked off.");
            break;
        }
        case 3: {
            odds=(labor.farmer==FARMERKIND||labor.farmer==FARMERJOLLY)?70:45;
            if (rand_range(1,100)<=odds) { morale_add(8);outcome_say("You talked for an hour. They decided to stay."); }
            else { morale_add(-5);hands_quit(labor.hired/4);outcome_say("They didn't believe a word of it."); }
            break;
        }
        default: {
            hands_quit(labor.hired*((labor.farmer==FARMERSTUBBORN)?20:40)/100);
            outcome_say("The ones who meant it packed up.");
            morale_add(6); /* the ones who stayed weren't the grumblers */
            break;
        }
    }
}

int crew_event_ok(struct game* game,int n) {
    const struct crew_event *info=&crew_events[n];
    if (!labor.hired) { return 0; }
    if (game->year<info->first||game->year>info->last) { return 0; }
    switch (n) {
        case CREWRAILROAD: { return railroad_building(game->year)&&labor.hired>=10&&labor.pay<=PAYGOING; }
        case CREWNEIGHBOR: { return labor.hired>=10&&labor.pay<=PAYGOING; }
        case CREWHURT: case CREWWEDDING: case CREWCHICKENS: case CREWSINGING: { return labor.hired>=10; }
        case CREWNAPPING: { return labor.hired>=30; }
        case CREWBUNKHOUSE: { return !labor.bunkhouse&&count_farms(game->farms)>=2; }
        case CREWSUNDAYS: { return labor.farmer!=FARMERPIOUS; }
        case CREWNEWCOMERS: { return labor.pull[PULLEUROPE]>=7&&crew_space()>=2; }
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

void hand_story(int year,int memory,int change,const char* story) {
    struct hand* hand=&roster.people[hand_in_event];
    char t[96];
    remember(&hand->friend,year,memory,change);
    t[0]='\0';add_hand_name(t,hand->id);text_add(t,story);
    text_add(t,"  Bond ");text_add_int(t,hand->friend.bond);text_add(t,"/5");
    history_add(GOLD,t);add_early_news(t);
}

void run_crew_event(struct game* game,int n,int* ans) {
    const struct crew_event *info=&crew_events[n];
    char text[EVENTTEXTLEN];
    int amount,index=-1,pick;
    if (!crew_event_ok(game,n)) { return; }
    text[0]='\0';
    if (n==CREWHURT||n==CREWILLNESS||n==CREWCHICKENS||n==CREWSINGING||n==CREWWEDDING||n==CREWNEIGHBOR) {
        index=active_hand(rand_range(0,hired_hands()-1));
        hand_in_event=index;
        add_hand_name(text,roster.people[index].id);
    }
    switch (n) {
        case CREWRAILROAD: {
            if (crew_ask(info,tr("The railroad is hiring track layers, and it pays more than you do. Some of your workers want to go."),
                "Match the railroad's pay","Let them go",ans)==1) { labor.pay++;morale_add(5); }
            else { hands_quit(10); }
            break;
        }
        case CREWILLNESS: case CREWHURT: {
            amount=bigger(1,town_dollars(rand_range(2,4)));
            text_add(text,n==CREWILLNESS?" has dysentery and is too weak to work.":" took a kick from a mule and can't walk.");
            if (game->money>=amount) {
                text_add(text," The doctor asks for $");text_add_int(text,amount);
                text_add(text,". You can also cover the chores yourself while they recover.");
                pick=crew_ask(info,text,"Pay the doctor  (+2 bond)","Cover their chores  (+1 bond, -6% harvest)",ans);
            } else {
                text_add(text," You're short of the doctor's fee. You cover the chores. +1 bond, -6% this harvest.");
                crew_news(info,text,ans);pick=2;
            }
            if (pick==1&&labor_spend(game,"The doctor",amount,JOBSHOPKEEPERS)) {
                morale_add(6);hand_story(game->year,MEMDOCTOR,2," got back on their feet with your help.");
            } else {
                labor.bonus-=6;hand_story(game->year,MEMREST,1," rested while you did the chores. -6% harvest.");
            }
            break;
        }
        case CREWDANCE: {
            amount=bigger(town_dollars((labor.farmer==FARMERJOLLY)?1:2),1);
            text_add(text,tr("The workers want a dance after the harvest."));text_add(text," ");text_cost(text,"A fiddler and a pig roast cost $",amount);
            if (crew_ask(info,text,"Throw the dance","No dance",ans)==1&&labor_spend(game,"Harvest dance",amount,JOBSHOPKEEPERS)) { morale_add(10); }
            else { morale_add(-4); }
            break;
        }
        case CREWNAPPING: {
            if (crew_ask(info,tr("You found three workers asleep in the hayloft at noon. One of them was snoring so loud the chickens left."),
                "Dock their pay","Let it slide",ans)==1) { morale_add(-8);labor.bonus+=1; }
            else { morale_add(2); }
            break;
        }
        case CREWBUNKHOUSE: {
            amount=town_dollars(20);
            text_add(text,tr("The workers are sleeping in the barn with the cows."));text_add(text," ");text_cost(text,"A bunkhouse would cost $",amount);
            if (crew_ask(info,text,"Build the bunkhouse","The cows don't mind",ans)==1&&labor_spend(game,"Bunkhouse",amount,JOBLUMBERJACKS)) { labor.bunkhouse=1;morale_add(8); }
            break;
        }
        case CREWSUNDAYS: {
            if (crew_ask(info,tr("The workers want Sundays off. They say they'll work harder the other six days."),
                "Give them Sundays off","Sunday is a work day",ans)==1) { morale_add(8);labor.bonus-=2; }
            else { morale_add(-5); }
            break;
        }
        case CREWNEWCOMERS: {
            if (crew_ask(info,tr("A family just off the boat from Europe asked for work. They farmed back home and know what they're doing."),
                "Hire two workers","No room for them",ans)==1) { hands_join(2);labor.bonus+=2; }
            break;
        }
        case CREWWEDDING: {
            amount=bigger(town_dollars(1),1);
            text_add(text," is getting married. Could you bake the wedding cake? ");text_cost(text,"The cake costs $",amount);
            if (crew_ask(info,text,"Bake a cake  (+2 bond)","No cake",ans)==1&&labor_spend(game,"Wedding cake",amount,JOBSHOPKEEPERS)) {
                morale_add(5);hand_story(game->year,MEMCAKE,2," saved you the first slice of wedding cake.");
            }
            else { morale_add(-3); }
            break;
        }
        case CREWTHRESHING: {
            amount=town_dollars(count_farms(game->farms)*2);
            text_add(text,tr("A threshing crew with a steam thresher came by. They'll do all your threshing, so the workers can get other work done."));
            text_add(text," ");text_cost(text,"They want $",amount);
            if (crew_ask(info,text,"Hire the crew","Thresh it by hand",ans)==1&&labor_spend(game,"Threshing crew",amount,JOBFARMHANDS)) { labor.bonus+=5; }
            break;
        }
        case CREWUNION: {
            labor.once|=ONCEUNION;
            if (crew_ask(info,tr("The workers joined a labor union. They want ten-hour days, and they say they'll stick together."),
                "Agree to ten-hour days","Refuse",ans)==1) { labor.union_deal=1;morale_add(12); }
            else { morale_add(-12); }
            break;
        }
        case CREWBARN: {
            labor.bonus+=3;morale_add(3);
            crew_news(info,tr("The neighbors came for a barn raising. Lots of workers, lots of pie. The farms get more done this year."),ans);
            break;
        }
        case CREWCHICKENS: {
            text_add(text," was caught selling your chickens in town. Check Workers before deciding.");
            if (crew_ask(info,text,"Fire this worker","Make them pay for the chickens  (-1 bond)",ans)==1) {
                text[0]='\0';add_hand_name(text,roster.people[index].id);text_add(text," was fired for stealing chickens.");
                history_add(ORANGE,text);add_early_news(text);
                release_hand(index);labor.quit+=10;
                if (labor.hired) { morale_add(2); }
            } else {
                game->money+=town_dollars(2);morale_add(-2);
                hand_story(game->year,MEMCHICKENS,-1," paid for the stolen chickens.");
            }
            break;
        }
        case CREWSINGING: {
            morale_add(4);
            text_add(text," swears the cows give more milk to a tune. You join in. Same milk, happier crew. +4 morale, +1 bond.");
            crew_news(info,text,ans);
            hand_story(game->year,MEMSONG,1," sang with you in the milking shed.");
            break;
        }
        case CREWNEIGHBOR: {
            text_add(text," got a better offer from a neighbor.");
            if (roster.people[index].friend.bond>=3) {
                text_add(text," \"We've seen too many harvests together to walk away now.\" Your bond kept the crew together.");
                crew_news(info,text,ans);hand_story(game->year,MEMSTAY,1," turned down a better offer.");
            } else if (crew_ask(info,text,"Give the crew a raise  (+1 bond)","Let this worker go",ans)==1) {
                labor.pay++;morale_add(5);hand_story(game->year,MEMSTAY,1," stayed after a raise.");
            } else {
                text[0]='\0';add_hand_name(text,roster.people[index].id);text_add(text," took a job at the neighboring farm.");
                history_add(ORANGE,text);add_early_news(text);
                release_hand(index);labor.quit+=10;
            }
            break;
        }
        case CREWHEAT: {
            if (crew_ask(info,tr("It's as hot as an oven. The workers want to rest in the shade at noon."),"Let them rest","Keep working",ans)==1) {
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
            text_add(text,tr("The workers snuck off to go fishing and came back with a barrel of catfish."));text_add(text," ");
            text_cost(text,"You sold it for $",amount);
            crew_news(info,text,ans);
            break;
        }
    }
    hand_in_event=-1;
}

/* ─── the year ──────────────────────────────────────────────────── */

/* what the crew's morale heads for */
int morale_target(int staffed,int year) {
    int n,target=50+(pay_steps[labor.pay]-100)*6/5+farmer_traits[labor.farmer].morale,charm=0;
    if (labor.bunkhouse) { target+=8; }
    target+=law_morale();
    if (labor.union_deal) { target+=4; }
    for (n=0;n<labor.kid_count;n++) {
        if (labor.kids[n].status==KIDHOME&&labor.kids[n].trait==TRAITCHARMING&&kid_age(&labor.kids[n],year)>=13) { charm+=4; }
    }
    target+=smaller(charm,8)+crew_quirks(year,1);
    if (staffed<100) { target-=(100-staffed)/2; }
    return keep_between(target,0,100);
}

void labor_record(int year) {
    int index=year-1800,family=family_tenths(year);
    if (index<0||index>=LABORYEARS) { return; }
    labor.past_going[index]=labor.going;
    labor.past_paid[index]=pay_rate();
    labor.past_family[index]=family;
    labor.past_crew[index]=owner_work(year)+family+crew_tenths(year);
    labor.past_morale[index]=labor.morale;
}

void wellbeing_year(struct game* g,int* ans);
void family_events(struct game* g,int* ans);
void animal_fair(struct game* g,int* ans);

#include "visitors.c"
#include "wartime.c"
#include "propane.c"

void labor_year(struct game* game,int* ans) {
    struct county *county=&game->market->county;
    int before[LABORPULLS],needed,staffed,n,event;
    for (n=0;n<LABORPULLS;n++) { before[n]=labor.pull[n]; }
    this_year.evening=house.evening;
    this_year.helper=house.helper;
    this_year.visit=roster.visit_bonus;
    labor.bonus=planned_work_bonus()+roster.visit_bonus;
    labor.bonus-=sick.lost;
    life.carry=life.season=0;
    roster.visit_bonus=0;
    house.evening=0;house.helper=0;
    labor.per_farm=hands_a_farm(&game->items);
    if (labor.drafted&&!draft_war_going()) {
        for (n=0;n<roster.count;n++) { roster.people[n].away=0; }
    }
    sync_hands();
    labor.quit=0;

    labor_pulls(game);
    move_town_hands(county);
    pull_news(before);
    guess_year=game->year;
    going_wage(county);

    family_year(game,ans);
    outcome_show(ans);
    if (life.line_ended) { return; }
    if (life.dad&&life.generation==0&&!turn_events&&farmer_age(game->year)>=20&&farmer_age(game->year)<30&&rand_range(1,4)<=life.dad) {
        if (!house.bond) {
            struct event_info e;
            const char* options[]={ "Have supper together","Maybe another time" };
            char text[200];
            int i=rand_range(0,2);
            copy_string(text,"Father visits on Sunday. He wants you to meet ");text_add(text,local_name(i));
            text_add(text," from town. He offers to cook if you set the table.");
            labor_event(&e,"A visit from Father",GOLD);
            if (!life.town[i].support_start&&show_event(&e,text,options,2,ans)==1) {
                house.partner=i;house.bond=life.town[i].bond=2;
            }
        } else { labor.bonus+=3;remember_home("Father came by to mend the fence. +3% harvest.",GOLD); }
    }
    outcome_show(ans);
    if (!turn_events) { native_visit(game,ans); }
    outcome_show(ans);
    war_year(game,ans);
    outcome_show(ans);
    propane_year(game,ans);
    outcome_show(ans);
    town_year(game,ans);
    outcome_show(ans);
    tales_year(game,ans);
    outcome_show(ans);
    if (life.line_ended) { return; }
    family_events(game,ans);
    outcome_show(ans);
    if (turn_open(TURNFARM)) { animal_fair(game,ans); }
    outcome_show(ans);
    if (!turn_events) { land_fever(game,ans); }
    outcome_show(ans);
    if (life.line_ended) { return; }
    needed=crew_needed(count_farms(game->farms));
    labor.wanted=bigger(needed-owner_work(game->year)-family_tenths(game->year),0);
    needed=crew_needed(bigger(1,farms_planted(game->farms)));
    staffed=planned_coverage(needed,game->year,0);
    if (labor.hired) { labor.morale=keep_between((labor.morale*2+morale_target(staffed,game->year))/3,0,100); }

    if (labor.morale<35&&labor.hired>=10&&game->year-labor.threat_year>=2&&rand_range(1,100)<=70&&!turn_events) { ask_threat(game,ans); }
    else if (labor.hired&&rand_range(1,100)<=45&&turn_open(TURNFARM)) {
        event=pick_crew_event(game);
        if (event>=0) { run_crew_event(game,event,ans); }
    }
    outcome_show(ans);
    freedom_year(game,ans);
    outcome_show(ans);
    /* Pay requests are settled against the actual rate, even after changing
       it again in Workers. No extra popup during harvest. */
    if (house.request) {
        this_year.raise=(labor.pay>=house.request)?10:(house.lead==2?-4:-10);
        if (labor.pay>=house.request) {
            add_early_news("The crew got the raise. Spirits are high.");
        } else {
            add_early_news("The crew is disappointed about the raise.");
        }
        morale_add(this_year.raise);
        house.request=0;
    }
    if (labor.hired>0&&labor.pay<PAYSTEPS-1&&
        (labor.pay<PAYGOING||(game->year-1800)%(house.lead==0?3:5)==1)) {
        house.request=labor.pay+1;
        add_early_news("Your crew wants a raise. Open Workers at the Farmhouse.");
    }

    book_rest("The crew");
    labor.work=crew_output(crew_made(needed,game->year,0),game->year,labor.bonus,labor.hired);
    this_year.bonds=crew_bonds(game->year);
    work_percent=labor.work;
    labor_record(game->year);
    if (game->year<game->last_year) { wellbeing_year(game,ans);outcome_show(ans); }
}

#endif
