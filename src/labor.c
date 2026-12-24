#ifndef LABOR
#define LABOR

#include "politics.c"

/* Hiring, pay, your kids and the family book */

/* these come later */
int courtship(struct game* g,struct kid* k,int* ans);
void expect_baby(int year);
void welcome_baby(struct game* g,int* ans);
void tavern_baby(struct game* g,int* ans);
void pay_support(struct game* g);
void people_year(struct game* g,int* ans);
void native_visit(struct game* g,int* ans);
void war_year(struct game* g,int* ans);
void propane_year(struct game* g,int* ans);
void town_year(struct game* g,int* ans);
int tales_year(struct game* g,int* ans);
void land_fever(struct game* g,int* ans);
int sick_work();

/* ═══ hiring, pay and the kids ══════════════════════════════════════════ */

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

/* ═══ supply and demand for workers ═════════════════════════════════════ */

void legend_wrap(int* x,int* y,unsigned int color,const char* name);

/*
Where the going wage comes from. The farms around town want fewer workers the more they cost: that's demand. More people
look for farm work the more it pays: that's supply. There are two supplies, white workers and Black workers, and added
up they make the whole supply. The wage is where that crosses demand.
- Everybody does the same work and wants the same pay, so the two supplies are the same shape. The only difference is
  how many people there are. Most Black workers near here got away from slavery or came north after it ended, and
  labor.black goes up when they do.
- People who are still enslaved aren't in the supply. Nobody pays them or lets them pick. What they're forced to grow
  for nothing undersells the farms here, so the farms here can't pay as much.
- The farms' demand goes up and down with how well the farms around here are doing.
*/

#define SUPPLYPOINTS 12
const int wage_steps[SUPPLYPOINTS]={ 80,120,150,180,210,240,270,300,340,390,450,540 }; /* hundredths of a dollar */

#define GROUPBLACK 0
#define GROUPWHITE 1
#define GROUPALL 2

/* farmhands around town, in tenths of a person */
int work_seekers(struct county* county,int group) {
    int all=county->people[JOBFARMHANDS],black=part_of(all,labor.black,1000);
    return group==GROUPBLACK?black:group==GROUPWHITE?all-black:all;
}

/* how many of a group want farm work at a wage. At the usual wage it's all of them */
int labor_supply(struct county* county,int group,int wage) {
    if (group==GROUPALL) { return labor_supply(county,GROUPBLACK,wage)+labor_supply(county,GROUPWHITE,wage); }
    return part_of(work_seekers(county,group),keep_between(30+70*wage/BASEWAGE,0,170),100);
}

/* how many the farms around here want at a wage */
#define JOBSARIVAL 178 /* tenths of a farmhand every other farm in the county has work for at the usual wage */
int labor_demand(int wage) {
    int farms=(guess_market==NULL)?36:guess_market->rival_total;
    int value=labor.farm_value-smaller(10,slave_regions()*2/3);
    return part_of(part_of(farms*JOBSARIVAL,value,100),BASEWAGE*100/bigger(wage,1),100);
}

/* where the two cross */
int market_wage(struct county* county) {
    int wage=60;
    while (wage<800&&labor_demand(wage)>labor_supply(county,GROUPALL,wage)) { wage+=2; }
    return wage;
}

/* the going wage heads for where the curves cross, but takes a few years to get there */
void going_wage(struct county* county) {
    int doing=keep_between(county->wealth[JOBFARMHANDS]*100/start_wealth[CLASSPOOR],60,190);
    int came=labor.pull[PULLESCAPE]+labor.pull[PULLFREED];
    /* the pulls are tenths of a percent of everybody. In the 1910s a lot of people leave the South for the North */
    if (guess_year>=1916) { came+=10; }
    labor.black=keep_between((labor.black+came)*1000/bigger(1000+pull_total(),500),20,500);
    labor.farm_value=(labor.farm_value*2+doing)/3;
    labor.going=(labor.going*2+market_wage(county))/3;
}

/* ─── the chart ─────────────────────────────────────────────────── */

void supply_line(struct county* county,int group,int most,int top,unsigned int color,int dot) {
    int n,workers[SUPPLYPOINTS];
    for (n=0;n<SUPPLYPOINTS;n++) { workers[n]=(group<0)?labor_demand(wage_steps[n]):labor_supply(county,group,wage_steps[n]); }
    draw_points(workers,wage_steps,SUPPLYPOINTS,most,top,color,dot);
}

int gui_labor_market(struct county* county) {
    const unsigned int black_color=COLRGB(190,120,255);
    int n,x,y,wage=market_wage(county),workers=labor_supply(county,GROUPALL,wage),most,tick,top=600;
    char text[260];
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"Farm workers around here: supply and demand",WHITE);
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,GRAPHH,WHITE);
    tick=nice_step((workers*2/10+3)/4);most=tick*4*10;
    for (n=0;n<=4;n++) {
        x=GRAPHLEFT+n*(GRAPHW-1)/4;
        for (y=GRAPHTOP;y<GRAPHTOP+GRAPHH;y+=4) { gfx_put_pixel(x,y,BLUE); }
        int_to_str(n*tick,text);gfx_draw_raw(x-(n==4?8*(int)my_strlen(text):0),GRAPHTOP+GRAPHH+5,text,WHITE);
    }
    gfx_draw_raw(GRAPHLEFT+24,GRAPHTOP+GRAPHH+5,"workers",GRAY);
    for (n=0;n<=top;n+=100) {
        y=graph_y(n,0,top);
        for (x=GRAPHLEFT;x<GRAPHLEFT+GRAPHW;x+=4) { gfx_put_pixel(x,y,BLUE); }
        text[0]='\0';text_add_cost(text,n);gfx_draw_raw(GRAPHLEFT-8-8*(int)my_strlen(text),y-4,text,WHITE);
    }
    supply_line(county,GROUPBLACK,most,top,black_color,3);
    supply_line(county,GROUPWHITE,most,top,CYAN,3);
    supply_line(county,GROUPALL,most,top,WHITE,5);
    supply_line(county,-1,most,top,ORANGE,5);
    /* where they cross, and lines from it to both sides */
    x=curve_x(workers,most);y=graph_y(keep_between(wage,0,top),0,top);
    for (n=GRAPHLEFT+2;n<x;n+=6) { gfx_hline(n,n+2,y,YELLOW); }
    for (n=y;n<GRAPHTOP+GRAPHH-2;n+=6) { gfx_vline(x,n,n+2,YELLOW); }
    gfx_rect_fill(x-4,y-4,9,9,YELLOW);
    text[0]='\0';text_add_cost(text,wage);gfx_draw_raw(x+10,y-12,text,YELLOW);
    y=GRAPHTOP+GRAPHH+20;x=GRAPHLEFT;
    legend_wrap(&x,&y,ORANGE,"Farms want");
    legend_wrap(&x,&y,WHITE,"All workers");
    legend_wrap(&x,&y,CYAN,"White workers");
    legend_wrap(&x,&y,black_color,"Black workers");
    y+=16;
    text[0]='\0';text_add(text,"The curves cross at ");text_add_cost(text,wage);text_add(text,". The going wage is ");text_add_cost(text,labor.going);
    text_add(text," and heads there over a few years. You pay ");text_add_cost(text,pay_rate());text_add(text,".");
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,GOLD)+4;
    text[0]='\0';text_add(text,"White workers: ");text_add_int(text,labor_supply(county,GROUPWHITE,wage)/10);
    text_add(text,"   Black workers: ");text_add_int(text,labor_supply(county,GROUPBLACK,wage)/10);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    if (slave_regions()>0) {
        return gfx_draw_wrapped(GRAPHLEFT,y,52,"Slavery is still legal down south. People there are forced to work for nothing, which undersells farms here and holds wages down. Anyone who gets away and works here is paid like everybody else.",GRAY);
    }
    return gfx_draw_wrapped(GRAPHLEFT,y,52,"More people looking for work push the wage down. Good crop prices push it up, since farms want more workers.",GRAY);
}

/* ═══ hiring, pay and the kids ══════════════════════════════════════════ */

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

void kid_news(const char* name,unsigned int color,const char* text,int* ans) {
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
        kid_news("Back from College",CYAN,text,ans);
        return 1;
    }
    if (kid->status==KIDGONE) {
        if (game->year-kid->left<2||game->year-kid->left>25||rand_range(1,100)>5) { return 0; }
        amount=town_dollars(rand_range(3,12));
        game->money+=amount;
        add_kid_name(text,kid);text_add(text,tr("sent home $"));text_add_int(text,amount);text_add(text," ");
        text_add(text,tr(kid_places[kid->place].from));
        kid_news("Letter Home",GREEN,text,ans);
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
            kid_news("Grown Up",GREEN,text,ans);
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
        kid_news("County Fair",GOLD,text,ans);
        return 1;
    }
    if (kid->trait==TRAITMISCHIEF&&age>=5&&age<16&&rand_range(1,100)<=20) {
        amount=bigger(town_dollars(rand_range(1,3)),1);
        game->money-=amount;
        year_cost_add("Mischief",amount);
        town_pay(JOBSHOPKEEPERS,amount);
        add_kid_name(text,kid);text_add(text,tr(mischief_text[rand_range(0,5)]));
        text_add(text," (-$");text_add_int(text,amount);text_add(text,")");
        kid_news("Mischief",MAGENTA,text,ans);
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
        kid_news("School Board",WHITE,text,ans);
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

void ask_freed(int* ans) {
    struct event_info shown;
    freedom_event(&shown,"Looking for Work");
    if (show_event(&shown,tr("A family freed from slavery came north looking for farm work. They'd work for the same pay as everyone else."),option_freed,2,ans)==1) {
        hands_join(2);
    }
}

void freedom_news(const char* name,const char* text,int* ans) {
    struct event_info shown;
    freedom_event(&shown,name);
    tell_event(&shown,tr(text),ans);
}

void freedom_year(struct game* game,int* ans) {
    int year=game->year,free_year=nation.happened[THINGFREEDOM];
    if (!(labor.once&ONCEFSA)&&nation.happened[THINGCOMP1850]>0&&!south_abroad()&&!free_year) {
        labor.once|=ONCEFSA;
        freedom_news("Fugitive Slave Act","The new Fugitive Slave Act says anyone up north who helps a person escaping slavery can be fined or jailed. Most people escaping slavery now go all the way to Canada.",ans);
    }
    if (!(labor.once&ONCEFREEDOM)&&free_year>0&&year>free_year) {
        labor.once|=ONCEFREEDOM;
        freedom_news("Freedom","About four million people were freed from slavery. Most stayed in the South, working for wages or for a share of the crop. Some came north looking for work.",ans);
    }
    if (!(labor.once&ONCESOUTHFREE)&&nation.happened[THINGSOUTHFREE]>0&&south_abroad()&&year>nation.happened[THINGSOUTHFREE]) {
        labor.once|=ONCESOUTHFREE;
        freedom_news("Freedom","Slavery ended in the Confederate States too. Some of the people freed there came north looking for work.",ans);
    }
    if (!(labor.once&ONCEEXODUS)&&year==1879&&free_year>0) {
        labor.once|=ONCEEXODUS;
        freedom_news("Exodusters","Thousands of Black families left the South for Kansas, looking for land of their own and safety from violence.",ans);
    }
    if (!(labor.once&ONCESHARE)&&free_year>0&&year>=free_year+5&&count_owned(OWNERSOUTH)==0) {
        labor.once|=ONCESHARE;
        freedom_news("Sharecropping","In the South, many freed families ended up sharecropping: farming a landowner's fields for a share of the crop, and often falling into debt to them.",ans);
    }
    if (!home_canada()&&slave_regions()>0&&slavery_next_door()&&year>=1805&&year-labor.news_year>=15&&rand_range(1,100)<=25) {
        labor.news_year=year;
        freedom_news("Moving North","More families from Kentucky and Virginia moved north. Many said they couldn't earn a living where planters used the unpaid work of enslaved people.",ans);
    }
    if (slavery_next_door()&&(!free_year||south_abroad())&&!nation.happened[THINGSOUTHFREE]&&year>=1810&&rand_range(1,100)<=10) {
        ask_escape(game,ans);
    }
    if (crew_space()>=2&&free_year>0&&year>free_year&&year-free_year<=30&&rand_range(1,100)<=8) {
        ask_freed(ans);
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
int pay_for(struct game* game,const char* name,int amount,int job) {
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
            if (pick==1&&pay_for(game,"The doctor",amount,JOBSHOPKEEPERS)) {
                morale_add(6);hand_story(game->year,MEMDOCTOR,2," got back on their feet with your help.");
            } else {
                labor.bonus-=6;hand_story(game->year,MEMREST,1," rested while you did the chores. -6% harvest.");
            }
            break;
        }
        case CREWDANCE: {
            amount=bigger(town_dollars((labor.farmer==FARMERJOLLY)?1:2),1);
            text_add(text,tr("The workers want a dance after the harvest."));text_add(text," ");text_cost(text,"A fiddler and a pig roast cost $",amount);
            if (crew_ask(info,text,"Throw the dance","No dance",ans)==1&&pay_for(game,"Harvest dance",amount,JOBSHOPKEEPERS)) { morale_add(10); }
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
            if (crew_ask(info,text,"Build the bunkhouse","The cows don't mind",ans)==1&&pay_for(game,"Bunkhouse",amount,JOBLUMBERJACKS)) { labor.bunkhouse=1;morale_add(8); }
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
            if (crew_ask(info,text,"Bake a cake  (+2 bond)","No cake",ans)==1&&pay_for(game,"Wedding cake",amount,JOBSHOPKEEPERS)) {
                morale_add(5);hand_story(game->year,MEMCAKE,2," saved you the first slice of wedding cake.");
            }
            else { morale_add(-3); }
            break;
        }
        case CREWTHRESHING: {
            amount=town_dollars(count_farms(game->farms)*2);
            text_add(text,tr("A threshing crew with a steam thresher came by. They'll do all your threshing, so the workers can get other work done."));
            text_add(text," ");text_cost(text,"They want $",amount);
            if (crew_ask(info,text,"Hire the crew","Thresh it by hand",ans)==1&&pay_for(game,"Threshing crew",amount,JOBFARMHANDS)) { labor.bonus+=5; }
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

void labor_year(struct game* game,int* ans) {
    struct county *county=&game->market->county;
    int before[LABORPULLS],needed,staffed,n,event;
    for (n=0;n<LABORPULLS;n++) { before[n]=labor.pull[n]; }
    this_year.evening=house.evening;
    this_year.helper=house.helper;
    this_year.visit=roster.visit_bonus;
    labor.bonus=planned_work_bonus()+roster.visit_bonus;
    labor.bonus-=sick_work();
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

/* ═══ the family book ═══════════════════════════════════════════════════ */

/*
The family book. Everybody you're related to is in it, alive or dead, with who their parents were, who they married, what
they did all day, who they can't stand and what they'd rather you didn't know. Nobody ever gets taken out, so a spot in it is
always the same person. Spot 0 is nobody.
The ones on the farm and your four closest cousins get copied in every year. Everybody else lives their own life in here:
they marry, have kids, go broke, start grudges and die, and you hear about it when they write.
*/

int final_year_of_life(const struct person* p,int year);

#define RELATIVES 420
#define KINROOM 60          /* spots kept for the people on your own farm */
#define KINCROWD 34         /* relatives far off slow down having kids past this many */
#define KINLOG 600
#define KINLOGLEN 118
#define KINNAME 14
#define HEIRLOOMS 14
#define KINYEARS (GAMEYEARS+1800-KINSTART)
#define KINSTART 1750
#define KINTHREADS 10       /* family trouble that isn't over yet */
#define DRAMAS 48           /* kinds of trouble. The table is in farmhouse.c */
#define PARTYQUEUE 12

#define LIVEFAR 0
#define LIVEYOU 1
#define LIVEHOME 2          /* on the farm, or a kid in town */
#define LIVECOUSIN 3        /* one of the four on the tree */
#define LIVECOURTED 4

/* ─── what they do and where ────────────────────────────────────── */

struct kin_job { const char* name;int first,last;int women;int pay; };
#define KINJOBS 30
/* Begin comma spacing override so lots of rows fit on a line */
const struct kin_job kin_jobs[KINJOBS]={
    { "At home",0,2000,1,0 }, { "Farmer",0,2000,0,2 }, { "Ferry owner",0,1890,0,3 }, { "Tanner",0,1900,0,3 }, { "Sailor",0,2000,0,1 },
    { "Preacher",0,2000,0,1 }, { "Peddler",0,1910,0,2 }, { "Hat maker",0,1915,0,3 }, { "Fiddler",0,2000,0,0 }, { "Beekeeper",0,2000,0,1 },
    { "Barmaid",0,2000,2,2 }, { "Whaler",0,1870,0,4 }, { "Clock mender",0,2000,0,3 }, { "Lawyer",0,2000,0,8 }, { "Smuggler",0,1865,0,6 },
    { "Mill worker",1822,1922,0,1 }, { "Riverboat pilot",1816,1890,0,7 }, { "Canal digger",1817,1850,0,1 }, { "Schoolteacher",0,2000,1,2 }, { "Railroad man",1838,2000,0,3 },
    { "Gold digger",1849,1899,0,-1 }, { "Telegraph clerk",1850,2000,0,3 }, { "Photographer",1858,2000,0,3 }, { "Cowboy",1866,1900,0,1 }, { "Steelworker",1870,2000,0,2 },
    { "Oil driller",1862,2000,0,5 }, { "Circus acrobat",1840,2000,0,1 }, { "Office clerk",1885,2000,0,3 }, { "Car salesman",1908,2000,0,6 }, { "Moving picture pianist",1905,2000,0,2 }
};
#define KINPLACES 20
const char* kin_places[KINPLACES]={
    "Philadelphia","Boston","New York","Baltimore","Vermont","Virginia","Kentucky","Cincinnati","Pittsburgh","New Orleans",
    "Tennessee","Quebec","Ohio","the next county","a valley with no name","Buffalo","St. Louis","Chicago","Texas","California"
};
const int kin_place_from[KINPLACES]={ 0,0,0,0,0,0,1780,1795,1770,1804,1790,0,0,1790,1790,1810,1808,1835,1836,1849 };

/* what's on their mind. Nobody has all of these, everybody has three */
#define KINLIKES 24
/* what somebody likes. at is 0 to 2, and it's never the same thing twice */
const char* kin_likes[KINLIKES]={
    "pie","mules","the color brown","other people's business","sharp knives","quiet","thunderstorms","being right","ducks","old hats",
    "coffee you can stand a spoon in","long sermons","strong cheese","a good fence","card tricks","the smell of rain","turnips","a clean floor","gossip","fishing",
    "fires","counting things","arguing with the almanac","sad songs"
};
const char* kin_like(int style,int at) {
    int a=style%KINLIKES,b=(style/3+7)%KINLIKES,c=(style/5+14)%KINLIKES;
    if (b==a) { b=(b+1)%KINLIKES; }
    while (c==a||c==b) { c=(c+1)%KINLIKES; }
    return kin_likes[at==0?a:at==1?b:c];
}
#define KINHATES 16
const char* kin_hates[KINHATES]={
    "geese","lawyers","wet socks","being called short","the neighbors","banjos","Tuesdays","cold soup","people who whistle","the river",
    "being told what to do","tight collars","cats","anything new","advice","how people hold a fork"
};

/* ─── grudges ───────────────────────────────────────────────────── */

/* @ is the one who's mad and # is who they're mad at */
#define GRUDGES 26
#define GRUDGEWILL 0
#define GRUDGEFARM 1
#define GRUDGESECRET 2
#define GRUDGEMONEY 3
#define GRUDGEPARTY 4
#define GRUDGECOURT 5
#define GRUDGECHILD 6
#define GRUDGERANDOM 7      /* from here on they can come out of nowhere */
const char* grudge_table[GRUDGES]={
    "@ says # took too much of the will.",
    "@ thinks the farm should've gone to them and not #.",
    "@ hasn't forgiven # for telling everybody.",
    "@ lent # money and never saw it again.",
    "@ says # ruined the party on purpose.",
    "@ can't stand who # picked.",
    "@ says # never once wrote back.",
    "@ says # sold them a blind horse.",
    "@ heard what # said about the potato salad.",
    "@ still talks about the time # lost the good boat.",
    "@ named a pig after # and # found out.",
    "@ says # broke grandma's bowl and blamed the cat.",
    "@ won't sit in a room with # since the election.",
    "@ says # cheats at checkers.",
    "@ thinks # laughed at the funeral.",
    "@ and # both wanted the same rocking chair.",
    "@ says # taught the baby a bad word.",
    "@ was not invited, and # knows why.",
    "@ says # cut down the wrong tree.",
    "@ hasn't spoken to # since the thing with the ham.",
    "@ thinks # reads other people's mail.",
    "@ says # told the preacher.",
    "@ says # copied the name of their dog.",
    "@ blames # for the wagon. Everybody blames # for the wagon.",
    "@ never got the ladder back from #.",
    "@ says # snores loud enough to be rude."
};

/* ─── secrets ───────────────────────────────────────────────────── */

#define SECRETS 28
#define SECRETNONE 0
#define SECRETFATHER 1      /* this one is real. The genes say so */
#define SECRETRANDOM 2
struct kin_secret { const char* text;int adult;int bad; }; /* bad: how mad somebody gets when it comes out, 0 to 100 */
const struct kin_secret secret_table[SECRETS]={
    { "",0,0 },
    { "@ doesn't look much like the rest of the family. There was a farm worker with the same ears.",0,90 },
    { "@ has a whole other family in Ohio.",25,95 },
    { "@ can't read, and nods a lot when you hand over a letter.",14,30 },
    { "@ lost the family Bible in a card game and wrote a new one from memory.",18,60 },
    { "@ wasn't in the war. @ was in a barn with a book.",25,70 },
    { "@ has $ buried under the henhouse.",20,20 },
    { "@ never buys the pies. No, @ always buys the pies. They were never homemade.",18,50 },
    { "@ was married once before, for nine days.",20,65 },
    { "@ burned down the old barn. It wasn't lightning.",12,80 },
    { "@ writes the angry letters in the newspaper under another name.",18,35 },
    { "@ is wanted in Kentucky for something about a horse.",20,70 },
    { "@ sold the same land to two people.",22,75 },
    { "@ has been wearing a wig since Christmas.",25,25 },
    { "@ owes $ to a man called Shorty.",18,45 },
    { "@ is scared of cows, and has forty cows.",16,20 },
    { "@ waters down the milk.",16,55 },
    { "@ voted for the other party. Twice, on the same day.",21,50 },
    { "@ made up the story about the bear.",14,30 },
    { "@ took the money from the church roof and meant to put it back.",20,85 },
    { "@ sings in the well at night. That's what the ghost is.",12,10 },
    { "@ is five years older than everybody thinks.",25,25 },
    { "@ can't swim, and owns a ferry ride's worth of stories about swimming.",14,15 },
    { "@ wrote love letters to the judge.",18,55 },
    { "@ poisoned the neighbor's prize pumpkin.",16,60 },
    { "@ found gold once and never told anybody where.",20,15 },
    { "@ hates everybody's cooking and feeds it to the dog. The dog hates it too.",10,40 },
    { "@ used to be a spy. Nobody knows who for, and @ doesn't either.",28,35 }
};

/* ─── things that happen far away ───────────────────────────────── */

struct kin_news { const char* text;int adult;int money;int mood;int scar; };
#define KINNEWS 44
const struct kin_news kin_news[KINNEWS]={
    { "@ was kicked by a mule and bought the mule.",12,-3,0,1 },
    { "@ lost everything on a silver mine. It was a hole with a sign.",20,-25,-10,0 },
    { "@ won a house in a raffle. It was in a tree.",18,15,8,0 },
    { "@ fell in the canal and came up with a watch.",10,3,0,0 },
    { "@ opened an inn. The first guest never left.",22,9,0,0 },
    { "@ wrote a hymn. They sing it when they want people to go home.",16,2,4,0 },
    { "@ got into a fight about cheese.",16,0,-3,1 },
    { "@ was struck by lightning and says it helped with the knee.",14,0,0,0 },
    { "@ ran for sheriff and lost to a man who had died.",25,-6,-6,0 },
    { "@ invented a better mousetrap. The mice like it too.",18,8,4,0 },
    { "@ went over a waterfall by accident and got paid for it.",16,12,6,0 },
    { "@ spent the winter snowed in with a goat. They're still friends.",14,0,0,0 },
    { "@ found a tooth as big as a loaf of bread and sold it to a professor.",10,10,4,0 },
    { "@ ate a bad oyster and saw the future. It was mostly oysters.",16,0,-2,0 },
    { "@ sold a painting of a cow to a rich man who thought it was his wife.",18,14,6,0 },
    { "@ got lost on the way to church and came back in June.",12,0,0,0 },
    { "@ stood up in church and said sorry for something. Nobody knows what.",16,0,3,0 },
    { "@ was robbed on the road and got the robber to carry the bags.",18,-4,2,0 },
    { "@ planted an orchard upside down.",18,-5,-3,0 },
    { "@ taught a parrot to pray. It prays for crackers.",10,0,4,0 },
    { "@ bought a bridge from a man in a nice hat.",20,-18,-8,0 },
    { "@ was bitten by a preacher's dog and stopped going.",10,0,-4,1 },
    { "@ got a medal for pulling two people out of a river, and a fine for the boat.",16,-1,8,0 },
    { "@ slept through a tornado and woke up in the next field.",8,-3,0,0 },
    { "@ and a cousin don't talk about the boat.",16,-6,-2,0 },
    { "@ lost a finger at the mill and named it.",16,0,-6,1 },
    { "@ was in the newspaper. They spelled it wrong.",14,0,5,0 },
    { "@ saw the President and said the wrong name.",12,0,0,0 },
    { "@ made a fortune in buttons and lost it in zippers.",30,-10,0,0 },
    { "@ grew a beard down to the belt. It counts as a coat now.",30,0,3,0 },
    { "@ gave up drinking for the third time this year.",22,3,-4,0 },
    { "@ inherited eleven cats from somebody they'd never met.",18,0,3,0 },
    { "@ bet the wagon on a frog.",18,-9,-5,0 },
    { "@ bet the wagon on a frog, and now has two wagons.",18,9,7,0 },
    { "@ dug a well and hit a cellar with somebody else in it.",18,0,0,0 },
    { "@ sat for a portrait and the painter cried.",16,-2,-4,0 },
    { "@ was in jail for one night for singing.",18,-2,1,0 },
    { "@ walked 200 miles to give somebody their hat back.",18,0,6,0 },
    { "@ got the whole town sick with a chowder.",20,-3,-6,0 },
    { "@ read every book in the house. It was one book. It was about ferns.",8,0,4,0 },
    { "@ saw something in the woods and moved.",14,-2,-6,0 },
    { "@ caught the fish everybody's been after and let it go. Nobody believes it.",10,0,6,0 },
    { "@ took up boxing. It lasted nine seconds.",17,0,-3,1 },
    { "@ was asked to leave the choir.",12,0,-5,0 }
};

/* what the old people say happened before anybody wrote it down */
#define LEGENDS 16
const char* legend_table[LEGENDS]={
    "The first of the family came over in a barrel. Not on purpose.",
    "Somebody in the family sold a king a horse that was two men.",
    "A great-great-uncle was swallowed by a pig, or it was the other way around.",
    "The family used to have a castle. It was more of a chimney.",
    "The two oldest brothers fought about a spoon for 40 years. The spoon was tin.",
    "A woman in the family put out a fire with soup and got a village named after her.",
    "Somebody crossed the ocean to get away from a goose, and the goose was on the boat.",
    "One of us was hanged by mistake. They apologized to the hat.",
    "The family name was spelled wrong at the dock. Nobody remembers what it was.",
    "Six brothers went looking for gold and found each other.",
    "A great-aunt wrestled a bear for a ham. The bear got the ham.",
    "Somebody hid the family money so well that this is why you're a farmer.",
    "One of us taught a cardinal to whistle. The bird, not the priest. Then the priest.",
    "The family was asked to leave three towns. It was the same year.",
    "Somebody walked across a frozen sea to pay back nine cents.",
    "The oldest thing anybody remembers is a cow, and that the cow was angry."
};

/* ─── heirlooms ─────────────────────────────────────────────────── */

#define HEIRLOOMKINDS 20
struct heirloom_kind { const char* name;const char* about;int worth; };
const struct heirloom_kind heirloom_table[HEIRLOOMKINDS]={
    { "The Crooked Clock","It runs backwards on Sundays.",9 },
    { "Grandpa's Good Fiddle","Three strings and a bullet hole.",8 },
    { "The Black Skillet","It has never been washed and nobody is allowed to say so.",3 },
    { "The Bear Quilt","There's a picture of a man hitting a bear with a ham. The bear looks sorry.",6 },
    { "The Long Rifle","It shoots a little to the left of everything.",10 },
    { "The Family Bible","Births, deaths and one recipe.",5 },
    { "The Ring With No Stone","Everybody has a story about the stone.",7 },
    { "The Silver Spoon","It's one of a set of one.",6 },
    { "The War Hat","There's a hole in the front and no hole in the back.",4 },
    { "The Blue Teapot","It pours when it wants to.",5 },
    { "The Pig Painting","Its eyes follow you, and so does the smell.",11 },
    { "The Rocking Chair","It rocks on its own. It's the floor. It's probably the floor.",6 },
    { "The Pocket Compass","It points at the farm. Always the farm.",7 },
    { "The Wooden Tooth","Nobody will say whose.",2 },
    { "The Music Box","Half a song. The other half is in Virginia.",9 },
    { "The Iron Goose","It was a doorstop, and then it was a weapon, and then it was a doorstop.",4 },
    { "The Wedding Shoes","Four brides, two feet.",3 },
    { "The Map to Somewhere","Somewhere is not marked.",8 },
    { "The Christmas Ham Hook","No ham has ever fallen off of it.",3 },
    { "The Sad Mirror","It adds ten pounds and takes away ten years.",7 }
};
/* End comma spacing override */

struct heirloom {
    int kind;
    int made;       /* the year, or 0 when there isn't one */
    int maker;      /* who had it first */
    int owner;      /* a spot in the book, or 0 when it's lost */
    int since;      /* the year the owner got it */
    int hands;      /* how many people have had it */
    int stolen;     /* 1: the owner took it without asking */
};

/* ─── the book ──────────────────────────────────────────────────── */

#define CAUSEAGE 1
#define CAUSEFEVER 2
#define CAUSEBIRTH 3
#define CAUSEWAR 4
#define CAUSEGUN 5
#define CAUSEACCIDENT 6
#define CAUSECHOLERA 7
#define CAUSEFLU 8
#define CAUSELUNGS 9
#define CAUSETONIC 10
#define CAUSELEAD 11
#define CAUSES 12
const char* cause_words[CAUSES]={ "","peacefully in bed","of a fever","having a baby","in the war","from a gunshot","in an accident","of cholera","of the flu","of consumption","from a mystery tonic","of the water" };
const char* cause_names[CAUSES]={ "","Old age","Fever","Having a baby","War","Shot","Accident","Cholera","The flu","Consumption","Tonic","Lead" };

struct relative {
    struct person person;
    char name[KINNAME];
    int hand;               /* the id they'd work under, or -1 when they have a farm kid's name */
    int last;               /* a spot in surnames */
    int father,mother,spouse;
    int wed;                /* the year they got married */
    int died,cause;
    int live;
    int job,place;
    int money;              /* in dollars at 1800 prices */
    int bond;               /* with you, 0 to 5 */
    int mood;
    int grudge,why,mad;     /* who they can't stand, a spot in grudge_table, and since when */
    int secret,known;       /* known: 1 you know it, 2 everybody does */
    int kids;
};
struct kin_line { int year;unsigned int color;int a,b;char text[KINLOGLEN]; };
struct kin_thread { int drama,a,b,year; };

struct kin_book {
    int count,self;
    struct relative who[RELATIVES];
    int log_first,log_count;
    struct kin_line log[KINLOG];
    struct heirloom things[HEIRLOOMS];
    struct kin_thread threads[KINTHREADS];
    int alive[KINYEARS],born[KINYEARS],gone[KINYEARS];
    int funeral;            /* somebody close who still has to be buried, for when it happens at the end of the year */
    int last_drama[3];      /* so the same thing doesn't happen twice in a row */
    int parties,secrets_told;
};
struct kin_book kin;

/* weddings and funerals this year. Somebody in town is copied, since they might be gone by the time you get there */
#define PARTYWEDDING 1
#define PARTYFUNERAL 2
struct party {
    int kind,a,b;           /* spots in the book, or 0 for somebody in town */
    int close;              /* how much it matters to you. The biggest one is the one you get asked to */
    int cause;
    struct person who[2];
    char name[2][40];
};
struct party parties[PARTYQUEUE];
int party_count=0;

/* ─── names ─────────────────────────────────────────────────────── */

struct relative* kin_at(int i) { return &kin.who[i>0&&i<=kin.count?i:0]; }
int kin_alive(int i) { return i>0&&i<=kin.count&&!kin.who[i].died; }
int kin_age(int i,int year) { return (kin_at(i)->died?kin_at(i)->died:year)-kin_at(i)->person.born; }
void kin_full(char* text,int i) {
    text_add(text,kin_at(i)->name);text_add(text," ");text_add(text,surnames[kin_at(i)->last]);
}

/* how many generations up from i somebody is, or -1. The closest way counts */
int kin_up(int i,int who,int deep) {
    int a,b;
    if (i==who) { return 0; }
    if (i<=0||deep<=0) { return -1; }
    a=kin_up(kin.who[i].father,who,deep-1);b=kin_up(kin.who[i].mother,who,deep-1);
    if (a<0) { return b<0?-1:b+1; }
    return (b<0||a<=b?a:b)+1;
}

/* who's in the way between two people: up from a and up from b to the closest person they both come from. Returns 0 when they
aren't family */
int kin_steps(int a,int b,int* up_a,int* up_b) {
    int list[62],at[62],n=0,count=1,best=99,x,y;
    list[0]=a;at[0]=0;
    for (;n<count;n++) {
        x=list[n];
        y=kin_up(b,x,5);
        if (y>=0&&y+at[n]<best) { best=y+at[n];*up_a=at[n];*up_b=y; }
        if (at[n]>=4) { continue; }
        if (kin.who[x].father&&count<62) { list[count]=kin.who[x].father;at[count++]=at[n]+1; }
        if (kin.who[x].mother&&count<62) { list[count]=kin.who[x].mother;at[count++]=at[n]+1; }
    }
    return best<99;
}

/* "cousin", "great-aunt", "sister" and so on, for somebody who's blood */
void blood_word(char* text,int up_you,int up_them,int female) {
    int n;
    const char* sorts[3]={ "cousin","second cousin","third cousin" };
    if (!up_you&&!up_them) { text_add(text,"self");return; }
    if (!up_you||!up_them) {
        n=up_you+up_them;
        for (;n>2;n--) { text_add(text,"great-"); }
        if (n==2) { text_add(text,"grand"); }
        text_add(text,up_you?(female?"mother":"father"):(n==2||up_them>2?(female?"daughter":"son"):(female?"daughter":"son")));return;
    }
    if (up_you==1&&up_them==1) { text_add(text,female?"sister":"brother");return; }
    if (up_you==1) { for (n=up_them;n>2;n--) { text_add(text,"great-"); } text_add(text,female?"niece":"nephew");return; }
    if (up_them==1) { for (n=up_you;n>2;n--) { text_add(text,"great-"); } text_add(text,female?"aunt":"uncle");return; }
    text_add(text,sorts[keep_between(smaller(up_you,up_them)-2,0,2)]);
}
/* what somebody is to somebody else, like "your cousin's husband" without the "your" */
void kin_word(char* text,int from,int i) {
    int a=0,b=0;
    struct relative *r=kin_at(i);
    if (from==i) { text_add(text,"self");return; }
    if (kin.who[from].spouse==i) { text_add(text,r->person.female?"wife":"husband");return; }
    if (kin_steps(from,i,&a,&b)) { blood_word(text,a,b,r->person.female);return; }
    if (r->spouse&&kin_steps(from,r->spouse,&a,&b)) {
        if (a==1&&b==1) { text_add(text,r->person.female?"sister-in-law":"brother-in-law");return; }
        if (!a&&b==1) { text_add(text,r->person.female?"daughter-in-law":"son-in-law");return; }
        blood_word(text,a,b,kin_at(r->spouse)->person.female);text_add(text,r->person.female?"'s wife":"'s husband");return;
    }
    if (kin.who[from].spouse&&kin_steps(kin.who[from].spouse,i,&a,&b)) { blood_word(text,a,b,r->person.female);text_add(text,"-in-law");return; }
    /* once, a long time ago, and there are kids who look like both of you */
    if (r->wed) { for (a=1;a<=kin.count;a++) { if ((kin.who[a].father==from&&kin.who[a].mother==i)||(kin.who[a].mother==from&&kin.who[a].father==i)) { text_add(text,r->person.female?"ex-wife":"ex-husband");return; } } }
    text_add(text,"family friend");
}
int kin_close(int i) {
    int a=0,b=0;
    if (!i) { return 0; }
    if (i==kin.self||kin.who[kin.self].spouse==i) { return 12; }
    if (kin_steps(kin.self,i,&a,&b)) { return bigger(11-(a+b)*2-(a&&b&&a+b>2?1:0),0)+kin.who[i].bond; }
    if (kin.who[i].spouse&&kin_steps(kin.self,kin.who[i].spouse,&a,&b)) { return bigger(8-(a+b)*2,0)+kin.who[i].bond; }
    return kin.who[i].bond;
}

/* "you" where a name would go, with the word after it changed to fit: "you say", "you are", "your". story is on the @ and
it comes back on the last letter that got used up */
const char* you_word(char* text,const char* story,int big) {
    char verb[24];
    int n;
    text_add(text,big?"You":"you");
    if (story[1]=='\''&&story[2]=='s') { text_add(text,"r");return story+2; }
    if (story[1]!=' ') { return story; }
    for (n=0;n<20&&story[n+2]>='a'&&story[n+2]<='z';n++) { verb[n]=story[n+2]; }
    verb[n]='\0';
    if (same_text(verb,"is")) { text_add(text," are"); }
    else if (same_text(verb,"was")) { text_add(text," were"); }
    else if (same_text(verb,"wasn")) { text_add(text," weren"); }
    else if (same_text(verb,"isn")) { text_add(text," aren"); }
    else if (same_text(verb,"has")) { text_add(text," have"); }
    else if (same_text(verb,"hasn")) { text_add(text," haven"); }
    else if (same_text(verb,"does")) { text_add(text," do"); }
    else if (same_text(verb,"doesn")) { text_add(text," don"); }
    else if (same_text(verb,"goes")) { text_add(text," go"); }
    else if (n>2&&verb[n-1]=='s'&&verb[n-2]!='s') { verb[n-1]='\0';text_add(text," ");text_add(text,verb); }
    else { return story; }
    return story+n+1;
}
/* "@ says # snores." @ is the first person and # the second. % and ^ are what they are to you, and $ is money */
int book_names=0;    /* 1 writes your name where it would say "you" */
void kin_story(char* text,const char* story,int a,int b,int money) {
    for (;*story;story++) {
        if (*story=='@'||*story=='#') {
            int i=*story=='@'?a:b;
            if (i==kin.self&&!book_names) { story=you_word(text,story,0); } else { text_add(text,kin_at(i)->name); }
        } else if (*story=='~'||*story=='^') { kin_word(text,kin.self,*story=='~'?a:b); }
        else if (*story=='$') { text_add(text,"$");text_add_int(text,money); }
        else { text_add_char(text,*story); }
    }
}
/* the same, but with everybody's real name, for the book */
void kin_log(int year,unsigned int color,const char* story,int a,int b,int money) {
    struct kin_line *line;
    char text[400];
    int n;
    book_names=1;text[0]='\0';kin_story(text,story,a,b,money);book_names=0;
    if (kin.log_count==KINLOG) { kin.log_first=(kin.log_first+1)%KINLOG;kin.log_count--; }
    line=&kin.log[(kin.log_first+kin.log_count++)%KINLOG];
    line->year=year;line->color=color;line->a=a;line->b=b;
    for (n=0;text[n]&&n<KINLOGLEN-1;n++) { line->text[n]=text[n]; }
    line->text[n]='\0';
}
struct kin_line* kin_line_at(int n) { return &kin.log[(kin.log_first+n)%KINLOG]; }
int name_part(const char* text,char look) { for (;*text;text++) { if (*text==look) { return 1; } } return 0; }
/* your year's news, and the book, unless it says what somebody is to you */
void kin_tell(int year,unsigned int color,const char* story,int a,int b,int money) {
    char text[400];
    if (!name_part(story,'~')&&!name_part(story,'^')) { kin_log(year,color,story,a,b,money); }
    text[0]='\0';kin_story(text,story,a,b,money);
    if (text[0]>='a'&&text[0]<='z') { text[0]-=32; }
    remember_home(text,color);
}

/* ─── putting people in ─────────────────────────────────────────── */

int family_surname(int origin) {
    const int polish[7]={ 0,2,4,6,8,10,11 }; /* the other ones in that row are Czech */
    int kind=origin_kind(origin);
    if (origin==SLAVIC) { return ENGLISHSURNAMES+(kind-1)*KINDNAMES+polish[rand_range(0,6)]; }
    return (kind==KINDENGLISH?0:ENGLISHSURNAMES+(kind-1)*KINDNAMES)+rand_range(0,(kind==KINDENGLISH?ENGLISHSURNAMES:KINDNAMES)-1);
}
int hand_for(int female) {
    int id;
    do { id=rand_range(0,HANDIDS-1); } while (worker_female(id)!=female);
    return id;
}
void kin_named(struct relative* r,const char* name) {
    int n;
    for (n=0;name[n]&&n<KINNAME-1;n++) { r->name[n]=name[n]; }
    r->name[n]='\0';
}
/* somebody in the family who's still around has this first name */
int kin_named_that(const char* name) {
    int k;
    for (k=1;k<=kin.count;k++) { if (!kin.who[k].died&&same_text(kin.who[k].name,name)) { return 1; } }
    return 0;
}
/* Returns the new spot, or 0 when the book is full */
int kin_add(const struct person* p,const char* name,int hand,int last,int father,int mother) {
    struct relative *r;
    int n,k;
    if (kin.count>=RELATIVES-1) { return 0; }
    /* old names for the old ones, and not one somebody already has if there's another */
    for (n=0;n<OLDNAMES&&name==NULL&&old_name(p,0)!=NULL;n++) {
        for (k=1;k<=kin.count&&!same_text(kin.who[k].name,old_name(p,p->style+n));k++) { }
        if (k>kin.count||n==OLDNAMES-1) { name=old_name(p,p->style+n); }
    }
    /* a name nobody alive in the family has, if there's one left */
    for (n=0;name==NULL&&n<60;n++) {
        if (!kin_named_that(hand_first_name(hand,p->origin))) { break; }
        hand=hand_for(p->female);
    }
    /* or at least nobody with the same last name */
    for (n=0;name==NULL&&n<40;n++) {
        for (k=1;k<=kin.count&&(kin.who[k].last!=last||kin.who[k].person.female!=p->female||!same_text(kin.who[k].name,hand_first_name(hand,p->origin)));k++) { }
        if (k>kin.count) { break; }
        hand=hand_for(p->female);
    }
    /* and brothers and sisters never share one */
    for (n=0;name==NULL&&father&&n<40;n++) {
        for (k=1;k<=kin.count&&kin.who[k].hand!=hand&&(kin.who[k].father!=father||!same_text(kin.who[k].name,hand_first_name(hand,p->origin)));k++) { }
        if (k>kin.count) { break; }
        hand=hand_for(p->female);
    }
    r=&kin.who[++kin.count];
    mem_set(r,0,sizeof(*r));
    r->person=*p;r->hand=hand;r->last=last;r->father=father;r->mother=mother;r->bond=1;r->mood=60;
    kin_named(r,name!=NULL?name:hand_first_name(hand,p->origin));line_named(p,r->name);
    kin.who[father].kids+=father>0;kin.who[mother].kids+=mother>0;
    r->place=father?kin.who[father].place:0;
    r->money=rand_range(4,20);
    return kin.count;
}
void kin_marry(int a,int b,int year) {
    int man=kin.who[a].person.female?b:a,woman=man==a?b:a;
    if (!a||!b) { return; }
    kin.who[a].spouse=b;kin.who[b].spouse=a;kin.who[a].wed=kin.who[b].wed=year;
    kin.who[woman].last=kin.who[man].last;
    if (rand_range(1,10)<=9) { kin.who[woman].job=0; }
    if (kin.who[a].live==LIVEFAR) { kin.who[b].place=kin.who[a].place; } else { kin.who[a].place=kin.who[b].place; }
}
/* somebody from outside the family. name can be NULL */
int kin_stranger(int born,int female,int origin,const char* name) {
    struct person p;
    new_neighbor(&p,born,female,origin);
    return kin_add(&p,name,hand_for(female),lines.who[p.line].last,0,0);
}
int kin_child(int year,int father,int mother,int female) {
    struct person p;
    int i;
    inherit_person(&p,&kin.who[father].person,&kin.who[mother].person,year,female);
    p.mood=60;
    i=kin_add(&p,NULL,hand_for(female),kin.who[father].last,father,mother);
    return i;
}
/* women teach, or they work at a bar, or they're at home. Nobody hires them for anything else, and a wife mostly stays home */
int kin_job_for(int i,int year) {
    int tries,job;
    if (kin.who[i].person.female&&rand_range(1,100)<=(kin.who[i].spouse&&kin_alive(kin.who[i].spouse)?90:60)) { return 0; }
    for (tries=0;tries<40;tries++) {
        job=rand_range(0,3)?rand_range(1,KINJOBS-1):1;
        if (year<kin_jobs[job].first||year>kin_jobs[job].last) { continue; }
        if (kin.who[i].person.female?!kin_jobs[job].women:kin_jobs[job].women==2) { continue; }
        return job;
    }
    return 1;
}
/* what the book says somebody does all day */
const char* kin_job_name(int i) {
    const struct relative *r=kin_at(i);
    if (r->job||!r->person.female) { return kin_jobs[r->job].name; }
    if (r->spouse&&!kin_alive(r->spouse)) { return "Widow"; }
    return r->kids&&r->spouse?"Mom at home":"At home";
}
int kin_place_for(int year) {
    int place;
    do { place=rand_range(0,KINPLACES-1); } while (year<kin_place_from[place]);
    return place;
}

void party_add(int kind,int a,int b,int close,int cause) {
    struct party *p;
    if (party_count>=PARTYQUEUE||(kind==PARTYFUNERAL&&a==kin.funeral)) { return; }
    p=&parties[party_count++];
    mem_set(p,0,sizeof(*p));
    p->kind=kind;p->a=a;p->b=b;p->close=close;p->cause=cause;
}
/* somebody in town got married or died, and you know them */
void party_town(int kind,int a,int b,int year,int cause) {
    int bond=bigger(town.who[a].bond,b>=0?town.who[b].bond:0);
    struct party *p;
    if (year<1800||watching||bond<(kind==PARTYWEDDING&&rand_range(0,2)==0?1:2)||party_count>=PARTYQUEUE) { return; }
    p=&parties[party_count];
    party_add(kind,0,0,bond,cause);
    p->who[0]=town.who[a].person;add_resident(p->name[0],a);
    if (b>=0) { p->who[1]=town.who[b].person;add_resident(p->name[1],b); }
}

/* ─── grudges, secrets and heirlooms ────────────────────────────── */

void kin_bond(int i,int change) {
    int n;
    struct relative *r=kin_at(i);
    if (!i||i==kin.self) { return; }
    r->bond=keep_between(r->bond+change,0,5);
    for (n=0;n<COUSINS;n++) { if (life.cousins[n].book==i) { life.cousins[n].bond=r->bond; } }
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].book==i) { labor.kids[n].friend.bond=r->bond; } }
    if (house.married&&life.town[house.partner].book==i) { house.bond=life.town[house.partner].bond=bigger(r->bond,1); }
}
void kin_mood(int i,int change) {
    int n;
    if (i==kin.self) { life.self.mood=keep_between(life.self.mood+change,0,100);return; }
    kin_at(i)->mood=keep_between(kin_at(i)->mood+change,0,100);
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].book==i) { labor.kids[n].person.mood=keep_between(labor.kids[n].person.mood+change,0,100); } }
}
/* a gets mad at b. A grudge doesn't change hands while the old one is still good */
int kin_grudge(int a,int b,int why,int year) {
    if (!kin_alive(a)||!kin_alive(b)||a==b||kin.who[a].grudge) { return 0; }
    kin.who[a].grudge=b;kin.who[a].why=why;kin.who[a].mad=year;
    if (b==kin.self) { kin_bond(a,-2); }
    kin_log(year,ORANGE,grudge_table[why],a,b,0);
    return 1;
}
void kin_forgive(int a,int year) {
    int b=kin.who[a].grudge;
    if (!b) { return; }
    kin.who[a].grudge=0;
    if (kin.who[b].grudge==a) { kin.who[b].grudge=0; }
    kin_log(year,GREEN,"@ and # made up.",a,b,0);
}
int kin_feuds() { int n,count=0;for (n=1;n<=kin.count;n++) { count+=kin.who[n].grudge&&!kin.who[n].died; } return count; }

int secret_money(int i) { return bigger(town_dollars(20+kin.who[i].person.style%40),1); }
/* everybody finds out */
void secret_out(int i,int year,int teller) {
    struct relative *r=kin_at(i);
    int hurt=r->spouse&&kin_alive(r->spouse)?r->spouse:r->father&&kin_alive(r->father)?r->father:0;
    if (!r->secret||r->known==2) { return; }
    r->known=2;kin.secrets_told++;
    kin_tell(year,MAGENTA,secret_table[r->secret].text,i,0,secret_money(i));
    kin_mood(i,-secret_table[r->secret].bad/5);
    if (r->secret==SECRETFATHER) { hurt=r->father;i=r->mother;if (!kin_alive(i)) { return; } }
    if (hurt&&hurt!=kin.self&&rand_range(1,100)<=secret_table[r->secret].bad) { kin_grudge(hurt,i,GRUDGESECRET,year); }
    if (teller&&rand_range(1,100)<=60+secret_table[r->secret].bad/3) { kin_grudge(i,teller,GRUDGESECRET,year); }
}

int heirlooms_of(int i) { int n,count=0;for (n=0;n<HEIRLOOMS;n++) { count+=i>0&&kin.things[n].made&&kin.things[n].owner==i; } return count; }
const char* heirloom_name(int n) { return heirloom_table[kin.things[n].kind].name; }
void heirloom_to(int n,int who,int year,int stolen) {
    struct heirloom *h=&kin.things[n];
    h->owner=who;h->since=year;h->hands+=who>0;h->stolen=stolen;
}

/* the kids they still have, oldest first */
int kin_children(int i,int* list,int most,int living) {
    int n,count=0;
    for (n=1;n<=kin.count&&count<most;n++) {
        if ((kin.who[n].father!=i&&kin.who[n].mother!=i)||(living&&kin.who[n].died)) { continue; }
        list[count++]=n;
    }
    return count;
}

/* what they owned goes to whoever's left: the husband or wife, then the kids. The oldest gets the heirlooms and somebody else
gets mad about it. Your own part of a will is read to you at the funeral */
void kin_divide(int i,int year) {
    int list[16],n,k=0,count,left=kin.who[i].spouse,share,thing;
    char text[160];
    count=kin_children(i,list,16,1);
    if (left&&kin_alive(left)) { kin.who[left].money+=kin.who[i].money;kin.who[i].money=0; }
    share=count?kin.who[i].money/count:0;
    for (n=0;n<count;n++) { if (list[n]!=kin.self) { kin.who[list[n]].money+=share; } }
    for (thing=0;thing<HEIRLOOMS;thing++) {
        if (!kin.things[thing].made||kin.things[thing].owner!=i) { continue; }
        if (!count&&!(left&&kin_alive(left))) {
            if (rand_range(0,1)) { heirloom_to(thing,0,year,0);continue; }
            /* nobody close is left, so it goes to whoever shows up first */
            for (n=0;n<60;n++) { k=rand_range(1,kin.count);if (kin_alive(k)&&kin_age(k,year)>=18) { break; } }
            heirloom_to(thing,kin_alive(k)?k:0,year,0);continue;
        }
        k=count?list[rand_range(0,2)?0:rand_range(0,count-1)]:left;
        heirloom_to(thing,k,year,0);
        copy_string(text,"@ got ");text_add(text,heirloom_name(thing));text_add(text," from #.");kin_log(year,GOLD,text,k,i,0);
        if (count>1&&rand_range(1,100)<=35) { n=list[rand_range(0,count-1)];if (n!=k&&n!=kin.self) { kin_grudge(n,k,GRUDGEWILL,year); } }
    }
}

/* everybody who dies in the family goes through here. Somebody who isn't in the book is 0 */
void kin_dies(int i,int year,int cause) {
    char text[200];
    int n;
    struct relative *r=kin_at(i);
    if (!i||r->died) { return; }
    r->died=year;r->cause=cause;r->grudge=0;line_died(&r->person,year);
    kin.gone[keep_between(year-KINSTART,0,KINYEARS-1)]++;
    copy_string(text,"@ died ");text_add(text,cause_words[cause]);text_add(text,", age ");text_add_int(text,year-r->person.born);text_add(text,".");
    kin_log(year,GRAY,text,i,0,0);
    for (n=1;n<=kin.count;n++) { if (kin.who[n].grudge==i) { kin.who[n].grudge=0;if (!kin.who[n].died) { kin.who[n].mood=bigger(kin.who[n].mood-8,0); } } }
    if (i==kin.self) { return; }
    n=kin_close(i);
    if (n>=5) {
        /* one funeral a year. Whoever it isn't gets divided up without you */
        if (!kin.funeral) { kin.funeral=i; }
        else if (kin_close(kin.funeral)<n) { kin_divide(kin.funeral,year);kin.funeral=i; }
        if (r->live==LIVEFAR||r->live==LIVECOUSIN) {
            text[0]='\0';kin_story(text,"A letter came. Your ~ @ died ",i,0,0);text_add(text,cause_words[cause]);text_add(text,".");remember_home(text,GRAY);
        }
    }
    if (kin.funeral!=i) { kin_divide(i,year); }
}

/* ─── keeping up with the people on the farm ────────────────────── */

void kin_copy(int book,const struct person* p,int bond,int live) {
    struct relative *r=kin_at(book);
    if (!book||r->died) { return; }
    r->person=*p;r->live=live;r->mood=p->mood;if (bond>=0) { r->bond=bond; }
}
void kin_moves_out(int book,int year,const char* husband,int origin);
/* a kid in the house who isn't in the book yet, with whoever's married to you as the mother */
void kin_sync(int year) {
    int n,wife=house.married?life.town[house.partner].book:0;
    for (n=1;n<=kin.count;n++) { kin.who[n].live=LIVEFAR; }
    kin_copy(kin.self,&life.self,-1,LIVEYOU);
    if (house.bond&&life.town[house.partner].book) { kin_copy(life.town[house.partner].book,&life.town[house.partner].person,house.bond,house.married?LIVEHOME:LIVECOURTED); }
    for (n=0;n<labor.kid_count;n++) {
        struct kid *k=&labor.kids[n];
        if (!k->book) {
            k->book=kin_add(&k->person,kid_names[k->name],-1,kin.who[kin.self].last,kin.self,wife?wife:kin.who[kin.self].spouse);
            if (k->book) {
                kin.born[keep_between(year-KINSTART,0,KINYEARS-1)]++;
                kin_log(k->person.born,GREEN,"@ was born on the farm.",k->book,0,0);
                if (life.other_man==k->person.born) { kin.who[k->book].secret=SECRETFATHER; }
            }
        }
        kin_copy(k->book,&k->person,k->friend.bond,k->status==KIDGONE?LIVEFAR:LIVEHOME);
        if (k->book&&k->status==KIDGONE&&!kin.who[k->book].job&&year-k->person.born>=18) { kin_moves_out(k->book,year,NULL,0); }
    }
    for (n=0;n<COUSINS;n++) { kin_copy(life.cousins[n].book,&life.cousins[n].person,life.cousins[n].bond,hand_index(life.cousins[n].id)>=0?LIVEHOME:LIVECOUSIN); }
    for (n=0;n<LOCALS;n++) {
        struct contact *c=&life.town[n];
        if (!c->support_start) { continue; }
        if (!c->book) { c->book=kin_add(&c->person,local_name(n),-1,lines.who[c->person.line].last,0,0); }
        if (!c->child_book) { c->child_book=kin_add(&c->child,kid_names[c->child_name],-1,kin_at(c->book)->last,kin.self,c->book); }
        kin_copy(c->book,&c->person,c->bond,LIVEHOME);kin_copy(c->child_book,&c->child,-1,LIVEHOME);
    }
    /* a cousin who used to work for you and isn't one of the four any more still works for you */
    for (n=0;n<roster.count;n++) { int i;for (i=1;i<=kin.count;i++) { if (kin.who[i].hand==roster.people[n].id&&!kin.who[i].died&&kin.who[i].person.born==roster.people[n].person.born) { kin.who[i].live=LIVEHOME; } } }
    /* what everybody's really called goes in with the old families */
    for (n=1;n<=kin.count;n++) {
        struct line *at=line_at(kin.who[n].person.line);
        if (!kin.who[n].person.line||at->person.born!=kin.who[n].person.born) { continue; }
        line_named(&kin.who[n].person,kin.who[n].name);
        if (!kin.who[n].person.female) { at->last=kin.who[n].last; }
        if (kin.who[n].died) { at->died=kin.who[n].died; }
    }
    for (n=0;n<roster.count;n++) { line_named(&roster.people[n].person,hand_first_name(roster.people[n].id,roster.people[n].person.origin)); }
    for (n=0;n<LOCALS;n++) { line_named(&life.town[n].person,local_name(n)); }
}
void kin_wife(int i,int year) {
    struct contact *c=&life.town[i];
    if (!c->book) { c->book=kin_add(&c->person,local_name(i),-1,lines.who[c->person.line].last,0,0); }
    if (!c->book) { return; }
    kin_marry(kin.self,c->book,year);kin.who[c->book].live=LIVEHOME;
    kin_log(year,GOLD,"@ and # got married.",kin.self,c->book,0);
}
/* one of yours leaves and marries somebody by that name */
void kin_moves_out(int book,int year,const char* husband,int origin) {
    int man;
    if (!book) { return; }
    if (husband!=NULL) {
        man=kin_stranger(kin.who[book].person.born-rand_range(0,6),0,origin,husband);
        kin.who[man].place=kin_place_for(year);kin.who[man].job=kin_job_for(man,year);kin.who[book].live=LIVEFAR;
        kin_marry(man,book,year);
        kin_log(year,GOLD,"@ and # got married.",book,man,0);
        party_add(PARTYWEDDING,book,man,14,0);
    } else { kin.who[book].place=kin_place_for(year);kin.who[book].job=kin_job_for(book,year);kin_log(year,WHITE,"@ left the farm.",book,0,0); }
}

/* ─── the start of the book ─────────────────────────────────────── */

/* the great-grandparents, when both sides of the family have the same ones. They go in first, because a save wants
everybody's parents ahead of them. at gets their spots, or 0 for the ones there isn't any use for */
void circle_book(int* at,int last,int other) {
    int n;
    if (circle==3) { at[4]=kin_add(&roots_old[4],NULL,hand_for(0),last,0,0);at[5]=kin_add(&roots_old[5],NULL,hand_for(1),last,0,0);kin_marry(at[4],at[5],1697); }
    for (n=0;n<(circle>1?4:2);n++) {
        at[n]=kin_add(&roots_old[n],NULL,hand_for(n%2),n<2?last:other,n==0||n==3?at[4]:0,n==0||n==3?at[5]:0);
    }
    kin_marry(at[0],at[1],1726);if (circle>1) { kin_marry(at[2],at[3],1729); }
}

void kin_start() {
    struct person p;
    int n,i,j,at[ROOTSOLD],last,order[HEIRLOOMKINDS],dad_pa,dad_ma,mom_pa,mom_ma,pa,ma,uncle,aunt,uncle_wife,aunt_man,origin=life.self.origin;
    mem_set(&kin,0,sizeof(kin));party_count=0;
    for (n=0;n<5;n++) { kin_log(1590+n*37+rand_range(0,20),CYAN,legend_table[(life.self.style+n*3)%LEGENDS],0,0,0); }
    for (n=0;n<ROOTSOLD;n++) { at[n]=0; }
    last=lines.who[(circle?roots_old[0]:life.old[0]).line].last;
    if (circle&&circle<4) { circle_book(at,last,lines.who[roots_old[2].line].last); }
    dad_pa=kin_add(&life.old[0],NULL,hand_for(0),last,at[0],at[1]);dad_ma=kin_add(&life.old[1],NULL,hand_for(1),last,at[2],at[3]);
    if (circle==4) { at[0]=dad_pa;at[1]=dad_ma; }
    mom_pa=circle==5?0:kin_add(&life.old[2],NULL,hand_for(0),circle?last:lines.who[life.old[2].line].last,at[0],at[1]);mom_ma=kin_add(&life.old[3],NULL,hand_for(1),mom_pa?kin.who[mom_pa].last:last,at[2],at[3]);
    kin_marry(dad_pa,dad_ma,circle>3?1733:1753);if (mom_pa) { kin_marry(mom_pa,mom_ma,1756); }
    pa=kin_add(&life.parent[0],NULL,hand_for(0),kin.who[dad_pa].last,dad_pa,dad_ma);
    if (!mom_pa) { mom_pa=pa;kin_marry(pa,mom_ma,1756); }
    ma=kin_add(&life.parent[1],NULL,hand_for(1),kin.who[mom_pa].last,mom_pa,mom_ma);
    if (circle!=5) { kin_marry(pa,ma,1780);kin_log(1780,GOLD,circle?"@ and # got married. Nobody had to be introduced.":"@ and # got married. It rained on the pie.",pa,ma,0); }
    uncle=kin_add(&life.uncle,NULL,hand_for(0),kin.who[dad_pa].last,dad_pa,dad_ma);
    inherit_person(&p,&life.old[2],&life.old[3],1760,1);aunt=kin_add(&p,NULL,hand_for(1),kin.who[mom_pa].last,mom_pa,mom_ma);
    uncle_wife=kin_stranger(1759,1,origin,NULL);aunt_man=kin_stranger(1756,0,origin,NULL);
    kin_marry(uncle,uncle_wife,1778);kin_marry(aunt_man,aunt,1779);
    for (n=1;n<=kin.count;n++) { kin.who[n].place=n==uncle||n==uncle_wife?rand_range(3,5):n==aunt||n==aunt_man?2:rand_range(0,1);kin.who[n].job=kin_job_for(n,1785); }
    kin.self=kin_add(&life.self,NULL,hand_for(0),kin.who[pa].last,pa,ma);
    kin_log(1782,GREEN,"@ was born. #'s hat was on fire at the time.",kin.self,pa,0);
    /* the four cousins, half from each side */
    for (n=0;n<COUSINS;n++) {
        struct cousin *c=&life.cousins[n];
        int side=n%2&&circle!=5; /* her sister's kids would be your nieces in that one */
        inherit_person(&c->person,&kin.who[side?aunt_man:uncle].person,&kin.who[side?aunt:uncle_wife].person,c->person.born,worker_female(c->id));
        c->person.mood=60;
        c->book=kin_add(&c->person,NULL,c->id,kin.who[side?aunt_man:uncle].last,side?aunt_man:uncle,side?aunt:uncle_wife);
        c->id=kin.who[c->book].hand;kin.who[c->book].bond=c->bond;
    }
    /* a sister or brother who stayed back east */
    for (n=0;n<2&&circle!=5;n++) {
        i=kin_child(1784+n*3+rand_range(0,1),pa,ma,rand_range(0,1));
        kin_log(kin.who[i].person.born,GREEN,"@ was born.",i,0,0);
        if (n&&rand_range(0,1)) { kin_dies(i,kin.who[i].person.born+2,CAUSEFEVER); }
        else { kin.who[i].bond=3; }
    }
    if (rand_range(0,2)) { kin_dies(dad_pa,rand_range(1785,1798),CAUSEAGE); }
    kin_dies(rand_range(0,1)&&circle!=5?mom_pa:mom_ma,rand_range(1786,1799),rand_range(1,2));
    for (n=ROOTSOLD-1;n>=0;n--) { if (at[n]&&circle<4) { kin_dies(at[n],n>3?KINSTART:rand_range(1762,1779),CAUSEAGE); } }
    if (circle>3) { kin_dies(dad_pa,rand_range(1777,1788),CAUSEAGE);kin_dies(dad_ma,rand_range(1779,1795),CAUSEAGE); }
    kin.funeral=0;
    for (n=0;n<HEIRLOOMKINDS;n++) { order[n]=n; }
    for (n=0;n<8;n++) {
        i=rand_range(n,HEIRLOOMKINDS-1);j=order[n];order[n]=order[i];order[i]=j;
        kin.things[n].kind=order[n];kin.things[n].made=rand_range(1690,1770);kin.things[n].maker=rand_range(dad_pa,mom_ma);
        kin.things[n].hands=1+(1800-kin.things[n].made)/40;
        do { i=rand_range(1,kin.count); } while (!kin_alive(i)||i==kin.self||kin_age(i,1800)<18);
        kin.things[n].owner=i;kin.things[n].since=rand_range(1790,1799);
    }
    for (n=0;n<3;n++) { kin_grudge(rand_range(pa,kin.count),rand_range(pa,kin.count),rand_range(GRUDGERANDOM,GRUDGES-1),1796+n); }
    for (n=1;n<=kin.count;n++) { if (kin_alive(n)&&n!=kin.self&&kin_age(n,1800)>=16&&rand_range(1,100)<=40) { kin.who[n].secret=rand_range(SECRETRANDOM,SECRETS-1); } }
    for (n=1;n<=kin.count;n++) { for (i=0;i<=1799-KINSTART;i++) { if (kin.who[n].person.born<=KINSTART+i&&(!kin.who[n].died||kin.who[n].died>KINSTART+i)) { kin.alive[i]++; } } }
}

/* somebody in the book who could be one of the four cousins on the tree now: grown, far off and not too far from your age */
int kin_next_cousin(int year) {
    int n,a=0,b=0,list[RELATIVES],count=0,age;
    if (!kin.count) { return 0; }
    for (n=1;n<=kin.count;n++) {
        struct relative *r=&kin.who[n];
        age=year-r->person.born;
        if (r->died||r->live!=LIVEFAR||r->hand<0||age<17||age>48||n==kin.self||name_taken(r->hand)||cousin_with_id(r->hand)>=0) { continue; }
        if (!kin_steps(kin.self,n,&a,&b)||a<2||b<2||a+b>7||(r->spouse&&kin_alive(r->spouse)&&rand_range(0,3))) { continue; }
        list[count++]=n;
    }
    return count?list[rand_range(0,count-1)]:0;
}

/* there's always one more. A cousin nobody mentioned, from a side of the family nobody mentioned */
int kin_lost_cousin(int id,int year) {
    int pa=kin.who[kin.self].father,man,wife,i,born=keep_between(kin.who[kin.self].person.born+rand_range(-6,7),year-50,year-17);
    if (!kin.count||kin.count>=RELATIVES-4) { return 0; }
    man=kin_child(born-28,kin.who[pa].father,kin.who[pa].mother,0);wife=kin_stranger(born-26,1,life.self.origin,NULL);
    if (!man||!wife) { return 0; }
    if (!kin.who[pa].father||!kin.who[pa].mother) { new_neighbor(&kin.who[man].person,born-28,0,life.self.origin);kin.who[man].last=kin.who[kin.self].last; }
    kin.who[man].job=kin_job_for(man,year);kin.who[man].place=kin.who[wife].place=kin_place_for(year);kin_marry(man,wife,born-1);
    i=kin_child(born,man,wife,worker_female(id));if (!i) { return 0; }
    kin.who[i].hand=id;kin_named(&kin.who[i],hand_first_name(id,kin.who[i].person.origin));line_named(&kin.who[i].person,kin.who[i].name);
    return i;
}
void kin_cousin_is(struct cousin* c,int book) {
    mem_set(c,0,sizeof(*c));
    c->book=book;c->id=kin.who[book].hand;c->person=kin.who[book].person;c->bond=kin.who[book].bond;c->person.mood=kin.who[book].mood;
    kin.who[book].live=LIVECOUSIN;
}
void kin_clear(void) { mem_set(&kin,0,sizeof(kin));party_count=0; }

/* ─── a year far away ───────────────────────────────────────────── */

/* how likely two people are to have the same gene from the same ancestor, out of 1024. Parents always come before their kids
in the book, so the later one is always the one to look up from */
int kin_shared(int a,int b,int deep) {
    int swap;
    if (!a||!b||deep<=0) { return 0; }
    if (a==b) { return (1024+kin_shared(kin.who[a].father,kin.who[a].mother,deep-1))/2; }
    if (a<b) { swap=a;a=b;b=swap; }
    if (!kin.who[a].father&&!kin.who[a].mother) { return 0; }
    return (kin_shared(kin.who[a].father,b,deep-1)+kin_shared(kin.who[a].mother,b,deep-1))/2;
}

void kin_have_baby(int mother,int year) {
    int father=kin.who[mother].spouse,i;
    if (kin.count>=RELATIVES-KINROOM) { return; }
    i=kin_child(year,father,mother,rand_range(0,1));
    if (!i) { return; }
    if (pregnancy_loss(&kin.who[mother].person,&kin.who[i].person)) {
        kin.count--;kin.who[father].kids--;kin.who[mother].kids--;
        kin_mood(mother,-12);kin_mood(father,-8);
        if (kin_close(mother)>=6) { kin_tell(year,GRAY,"@ and # lost a baby.",mother,father,0); }
        return;
    }
    kin.born[keep_between(year-KINSTART,0,KINYEARS-1)]++;
    kin_log(year,GREEN,"@ was born. # is the mother.",i,mother,0);
    if (kin_close(mother)>=8) { kin_tell(year,GREEN,"@ was born. Your ^ # wrote you four pages about it.",i,mother,0); }
    if (rand_range(1,250)<=1) { kin_dies(mother,year,CAUSEBIRTH); }
}

void kin_far_year(int i,int year,int crowd,int going) {
    struct relative *r=&kin.who[i];
    int age=year-r->person.born,mate,n;
    if (final_year_of_life(&r->person,year)) { kin_dies(i,year,CAUSEAGE);return; }
    if (going&&rand_range(1,100)<=(going==ILLCHOLERA?6:4)*catches(&r->person,going==ILLCHOLERA?HIDCHOLERA:HIDFLU)/100) { kin_dies(i,year,going==ILLCHOLERA?CAUSECHOLERA:CAUSEFLU);return; }
    if (rand_range(1,1000)<=(age<5?16:age<18?4:3)+bigger(born_sick(&r->person,year),0)/3) { kin_dies(i,year,age<18?CAUSEFEVER:rand_range(0,2)?CAUSEFEVER:CAUSEACCIDENT);return; }
    if (age>=16&&rand_range(1,10000)<=30*catches(&r->person,HIDLUNGS)/100) { kin_dies(i,year,CAUSELUNGS);return; }
    if (draft_war_going()&&!r->person.female&&age>=18&&age<=36&&rand_range(1,1000)<=14) { kin_dies(i,year,CAUSEWAR);return; }
    if (age==14||(age>18&&((!r->job&&!r->person.female)||rand_range(1,r->person.female?12:45)==1||year>kin_jobs[r->job].last))) { r->job=age==14?0:kin_job_for(i,year);if (age>18&&rand_range(0,2)==0) { r->place=kin_place_for(year); } }
    if (age>=74) { r->job=0; }
    r->money=keep_between(r->money+kin_jobs[r->job].pay+rand_range(-3,2)-(age<18?0:1),0,900);
    r->mood=keep_between(r->mood+(60-r->mood)/4+rand_range(-6,6),0,100);
    if (r->bond>1&&rand_range(1,14)==1) { r->bond--; }
    mate=r->spouse;
    if (mate&&kin.who[mate].died&&kin.who[mate].died<year-1&&age<50) { mate=0; }
    if (!mate&&age>=19&&age<=46&&rand_range(1,100)<=13&&kin.count<RELATIVES-KINROOM) {
        mate=kin_stranger(year-keep_between(age+rand_range(-5,5),18,60),!r->person.female,town_origin(year),NULL);
        kin.who[mate].place=r->place;kin.who[mate].job=kin_job_for(mate,year);
        kin_marry(i,mate,year);kin_log(year,GOLD,"@ and # got married.",i,mate,0);
        n=kin_close(i);if (n>=2) { party_add(PARTYWEDDING,i,mate,n,0); }
        return;
    }
    if (r->person.female&&mate&&kin_alive(mate)&&age>=18&&age<=43&&rand_range(1,100)<=(crowd<KINCROWD?22:crowd<KINCROWD+12?11:4)*big_family(&r->person)/100) { kin_have_baby(i,year);return; }
    if (age>=16&&!r->secret&&rand_range(1,100)<=2) { r->secret=rand_range(SECRETRANDOM,SECRETS-1);if (secret_table[r->secret].adult>age) { r->secret=0; } }
    if (rand_range(1,100)<=4) {
        n=rand_range(0,KINNEWS-1);
        if (kin_news[n].adult>age) { return; }
        r->money=bigger(r->money+kin_news[n].money,0);kin_mood(i,kin_news[n].mood);if (kin_news[n].scar) { r->person.scar=1; }
        if (kin_close(i)>=7&&rand_range(0,1)) { kin_tell(year,CYAN,kin_news[n].text,i,0,0); } else { kin_log(year,WHITE,kin_news[n].text,i,0,0); }
    }
    /* the ones with a temper go looking for it */
    if (age>=16&&!r->grudge&&rand_range(1,1000)<=6+hidden_sum(&r->person,HIDTEMPER)*4) {
        for (n=0;n<30;n++) { mate=rand_range(1,kin.count);if (kin_alive(mate)&&mate!=i&&kin_age(mate,year)>=14&&kin_close(mate)>=2) { break; } }
        if (n<30) { kin_grudge(i,mate,rand_range(GRUDGERANDOM,GRUDGES-1),year); }
    }
    if (r->grudge&&year-r->mad>=3&&rand_range(1,100)<=7) { kin_forgive(i,year); }
}

/* everybody in the book has their year. Before the people on the farm have theirs */
void kin_year(int year) {
    int n,crowd=0,at=keep_between(year-KINSTART,0,KINYEARS-1),last=kin.count,going=epidemic(year);
    if (!kin.count) { return; }
    kin_sync(year);
    for (n=1;n<=last;n++) { crowd+=!kin.who[n].died; }
    for (n=1;n<=last;n++) {
        if (kin.who[n].died||(kin.who[n].live!=LIVEFAR&&kin.who[n].live!=LIVECOUSIN)) { continue; }
        kin_far_year(n,year,crowd,going);
    }
    for (n=0,crowd=0;n<=kin.count;n++) { crowd+=n&&!kin.who[n].died; }
    kin.alive[at]=crowd;
    /* a cousin on the tree who died, or got old */
    for (n=0;n<COUSINS;n++) {
        struct cousin *c=&life.cousins[n];
        if (c->book&&kin.who[c->book].died&&hand_index(c->id)<0) { new_cousin(n,year); }
        else if (c->book) { c->person.mood=kin.who[c->book].mood;c->bond=kin.who[c->book].bond; }
    }
}

/* ═══ babies and courting ═══════════════════════════════════════════════ */

void mind_heir();

/* The roll belongs to the household, not to a menu. Remember the parent
   at conception even if a worker later leaves, is drafted or retires. */
void expect_baby(int year) {
    int i,n=0,possible[CREWCAP];
    struct person* parent=&life.self;
    for (i=0;i<roster.count;i++) {
        struct hand* h=&roster.people[i];
        if (!h->away&&!h->person.female&&year-h->person.born>=18) { possible[n++]=i; }
    }
    if (n&&rand_range(1,1000)<=(life.trust<=1?12:3)) {
        i=possible[rand_range(0,n-1)];parent=&roster.people[i].person;line_named(parent,hand_first_name(roster.people[i].id,parent->origin));
    }
    life.other_man=parent==&life.self?0:year+1;
    life.other=*parent;
    labor.baby_due=year+1;
    add_early_news("A baby is on the way!");
}

void your_wedding(struct game* g,int* ans);
void remember_home(const char* text,unsigned int color) {
    history_add(color,text);add_early_news(text);
}
/* cause is a spot in cause_words, or 0 when she was just old */
void lose_wife(struct game* g,int cause,int* ans) {
    int i=house.partner;
    char text[200];
    text[0]='\0';text_add(text,local_name(i));
    if (!cause||cause==CAUSEBIRTH) { text_add(text,cause?" died soon after the delivery. No one knows why.":" died in her sleep. The house feels very quiet."); }
    else { text_add(text," died ");text_add(text,cause_words[cause]);text_add(text,". The house feels very quiet."); }
    remember_home(text,ORANGE);kid_news("A death in the family",ORANGE,text,ans);
    kin_dies(life.town[i].book,g->year,cause?cause:CAUSEAGE);
    life.widowed=1;life.trust=0;house.married=0;house.bond=0;
    labor.baby_due=0;
    new_contact(i,g->year,(life.town[i].name+3)%12);
}

/* one baby for your house. twin is the one that came first, or -1. Returns its spot, or -1 if it didn't make it */
int born_at_home(struct game* g,struct person* father,struct person* mother,int twin) {
    int slot=add_kid(g->year);
    struct kid* kid;
    if (slot<0) { return -1; }
    kid=&labor.kids[slot];
    /* a third of twins are the same baby twice */
    if (twin>=0&&labor.kids[twin].name%2==kid->name%2&&rand_range(1,3)==1) { kid->person=labor.kids[twin].person;kid->person.mark=roll_mark();line_twin(&kid->person); }
    else { inherit_person(&kid->person,father,mother,g->year,kid->name%2); }
    kid->person.origin=life.self.origin; /* they get your name, whoever's they are */
    kid->trait=born_personality(&kid->person);
    if (pregnancy_loss(mother,&kid->person)) { labor.kid_count--;return -1; }
    return slot;
}

void welcome_baby(struct game* g,int* ans) {
    struct person* mother=&life.town[house.partner].person;
    struct person parent=life.other.born?life.other:life.self;
    char text[260];
    int slot,second=-1,twins=rand_range(1,1000)<=twin_odds(mother);
    labor.baby_due=0;
    if (!crew_space()||labor.kid_count>=MAXKIDS) { return; }
    if (crew_space()<2||labor.kid_count+1>=MAXKIDS) { twins=0; } /* only when there's room for both */
    life.other.born=0;
    slot=born_at_home(g,&parent,mother,-1);
    if (twins) { second=born_at_home(g,&parent,mother,slot); }
    if (slot<0) { slot=second;second=-1; }
    if (slot<0) {
        copy_string(text,"The baby did not survive the night. Nobody could tell the family why.");
        remember_home(text,ORANGE);kid_news("A loss at home",ORANGE,text,ans);
    } else if (second>=0) {
        copy_string(text,"Twins! You named them ");text_add(text,kid_names[labor.kids[slot].name]);text_add(text," and ");text_add(text,kid_names[labor.kids[second].name]);
        text_add(text,labor.kids[slot].person.hidden[0]==labor.kids[second].person.hidden[0]&&labor.kids[slot].person.side[1]==labor.kids[second].person.side[1]?". Nobody can tell them apart, and they know it.":". They don't look alike at all.");
        remember_home(text,GOLD);kid_news("New Baby",GOLD,text,ans);
    } else {
        copy_string(text,labor.kids[slot].person.female?"A daughter was born! You named her ":"A son was born! You named him ");
        text_add(text,kid_names[labor.kids[slot].name]);text_add(text,".");
        if (twins) { text_add(text," There were two. The other one didn't live."); }
        remember_home(text,GOLD);kid_news("New Baby",GOLD,text,ans);
    }
    if (rand_range(1,1000)<=(mother_age(g->year)>=38?18:7)) { lose_wife(g,CAUSEBIRTH,ans); }
}

/* Resolve a duel as a simultaneous three-way choice. A tell is usually
   reliable. The player can always settle without risking an injury. */
int showdown(int* ans) {
    const char* moves[]={ "Settle and pay support","Draw  (beats Feint)","Feint  (beats Wait)","Wait  (beats Draw)" };
    const char* signs[]={ "Draw","Feint","Wait" };
    struct event_info event;
    int guess=rand_range(0,2),move=rand_range(1,100)<=70?guess:(guess+rand_range(1,2))%3,pick;
    char text[260];
    labor_event(&event,"High noon",ORANGE);
    copy_string(text,"Her father calls you out behind the mill. The barkeep thinks he'll choose ");
    text_add(text,signs[guess]);text_add(text,". Win and he backs down. Tie and pay support. Lose and you also lose 12% of this harvest.");
    pick=show_event(&event,text,moves,4,ans)-2;
    if (pick<0) { return 1; }
    if ((pick+1)%3==move) {
        remember_home("You won the showdown. Her family refuses your money.",GOLD);return 0;
    }
    if (pick==move) { remember_home("A standoff. The sheriff made you agree to support.",ORANGE);return 1; }
    life.self.scar=1;labor.bonus-=12;
    remember_home("You were wounded at the mill. -12% harvest and support due.",RED);return 1;
}

void tavern_baby(struct game* g,int* ans) {
    int i=life.pending,pick,can_marry;
    struct contact* c;
    struct event_info event;
    const char* options[3]={ "Agree to support","Refuse and face her father","Agree to a hurried wedding" };
    char text[280];
    if (i<0) { return; }
    life.pending=NOPERSON;
    c=&life.town[i];
    if (house.married&&house.partner==i) {
        if (!labor.baby_due&&crew_space()&&labor.kid_count<MAXKIDS) { welcome_baby(g,ans); }
        return;
    }
    c->child_name=family_name(c->person.origin);
    inherit_person(&c->child,&life.self,&c->person,g->year,c->child_name%2);
    c->child.origin=c->person.origin; /* this one grows up at her house */
    if (pregnancy_loss(&c->person,&c->child)) {
        kid_news("A letter from town",ORANGE,"The baby did not survive. Nobody knows why.",ans);return;
    }
    can_marry=!house.married&&crew_space()&&labor.kid_count<MAXKIDS;
    text[0]='\0';
    if (c->person.origin==FRENCH) { text_add(text,"\"Il faut penser au bien de notre enfant. Tu vas nous aider ?\"\n"); }
    text_add(text,local_name(i));text_add(text," brought your ");
    text_add(text,c->child.female?"daughter ":"son ");text_add(text,kid_names[c->child_name]);
    text_add(text," to the farm. She asks for $");text_add_int(text,bigger(1,town_dollars(3)));
    text_add(text," a year at today's prices until age 18.");
    if (can_marry) { text_add(text," Her father insists on a wedding. She'll agree if you do."); }
    else { text_add(text," Her father is waiting outside."); }
    if (house.married) { life.trust=0;house.bond=1;life.town[house.partner].bond=1; }
    labor_event(&event,"A knock at the door",GOLD);
    pick=show_event(&event,text,options,can_marry?3:2,ans);
    if (pick==3) {
        int slot=add_kid(g->year);
        labor.kids[slot].name=c->child_name;labor.kids[slot].person=c->child;labor.kids[slot].trait=born_personality(&c->child);
        marry_contact(i);remember_home("A hurried wedding. Mother and baby moved to the farm.",GOLD);your_wedding(g,ans);
    } else {
        c->support_start=g->year;c->pay_support=pick==1||showdown(ans);
        if (!house.married&&house.partner==i) { house.bond=0;c->bond=0; }
        text[0]='\0';text_add(text,kid_names[c->child_name]);text_add(text," lives in town with ");text_add(text,local_name(i));
        text_add(text,".");remember_home(text,ORANGE);
    }
}
void pay_support(struct game* g) {
    int due=support_bill(g->year);
    if (due) {
        g->money-=due;year_cost_add("Child support",due);town_pay(JOBFARMHANDS,due);
    }
}

const char* suitors[]={ "Albert","Frank","George","Roy","James","Henry",
    "Hans","Ludwig","Wilhelm","Otto","Jakob","Ernst",
    "Patrick","Michael","Seamus","Brendan","Cormac","Owen",
    "Henri","Marcel","Pierre","Jean","Louis","Jules"};
int courtship(struct game* g,struct kid* k,int* ans) {
    struct event_info e;
    const char* options[]={ "Invite them to supper","Let her decide","Object to the match" };
    char text[260];
    int choice;
    if (k->kin||!k->person.female||kid_age(k,g->year)<18||k->suitor<0) { return 0; }
    if (k->suitor>0) {
        if (g->year<=k->asked) { return 0; }
        text[0]='\0';add_kid_name(text,k);
        if (rand_range(1,100)<=55) {
            k->status=KIDGONE;k->left=g->year;k->place=1;
            kin_moves_out(k->book,g->year,suitors[k->suitor-1],(k->suitor-1)/6);
            text_add(text,"married ");text_add(text,suitors[k->suitor-1]);text_add(text," and moved down the road.");
        } else { text_add(text,"called off the match and came home for harvest."); }
        k->suitor=-1;remember_home(text,GOLD);kid_news("News of your daughter",GOLD,text,ans);return 1;
    }
    if (rand_range(1,100)>35) { return 0; }
    k->suitor=town_origin(g->year)*6+1+rand_range(0,5);k->asked=g->year;
    text[0]='\0';
    if (k->suitor>18) { text_add(text,"\"Monsieur, puis-je inviter votre fille au bal dimanche ?\"\n"); }
    text_add(text,suitors[k->suitor-1]);text_add(text," asks to court your daughter ");
    text_add(text,kid_names[k->name]);text_add(text,". She's interested, but wants to hear what you think.");
    labor_event(&e,"A Sunday caller",GOLD);kid_in_event=k;
    choice=show_event(&e,text,options,3,ans);kid_in_event=NULL;
    if (choice==3) { k->suitor=-1;remember(&k->friend,g->year,MEMOBJECT,-1); }
    else { remember(&k->friend,g->year,MEMCOURT,choice==1?1:2); }
    return 1;
}

struct heir_option { int name,index;struct person* person; };
int select_heir(struct game* g,struct heir_option* sons,int count,int* ans);

int final_year_of_life(const struct person* p,int year) {
    int age=body_age(p,year);
    if (age<55) { return 0; }
    return age>=90||rand_range(1,1000)<=(age<65?12:age<75?42:age<83?110:240);
}

void remove_child(int idx) {
    int j;
    for (j=idx+1;j<labor.kid_count;j++) { labor.kids[j-1]=labor.kids[j]; }
    labor.kid_count--;
}

int list_sons(struct heir_option* sons) {
    int n=0,i;
    for (i=0;i<labor.kid_count;i++) {
        struct kid* k=&labor.kids[i];
        if (k->kin||k->person.female) { continue; }
        sons[n].index=i;sons[n].person=&k->person;sons[n++].name=k->name;
    }
    for (i=0;i<LOCALS;i++) {
        struct contact* c=&life.town[i];
        if (!c->support_start||c->child.female) { continue; }
        sons[n].index=-1-i;sons[n].person=&c->child;sons[n++].name=c->child_name;
    }
    return n;
}

void inherit_farm(struct game* g,int* ans) {
    struct heir_option sons[CREWCAP+LOCALS];
    struct person old=life.self,mother;
    int count=list_sons(sons),i,pick,was=kin.self,widow=house.married;
    char text[160];
    text[0]='\0';text_add(text,life.heir<0?"The first farmer":farmer_name());
    text_add(text," died at age ");text_add_int(text,farmer_age(g->year));text_add(text,".");
    remember_home(text,ORANGE);
    kin_sync(g->year);kin_dies(was,g->year,life.died_of?life.died_of:CAUSEAGE);life.died_of=0;
    if (!count) { life.line_ended=1;return; }
    pick=select_heir(g,sons,count,ans);
    /* everybody moves up a spot on the tree. Your brothers and sisters are the new farmer's aunts and uncles */
    mother=sons[pick].index>=0?life.wife:life.town[-1-sons[pick].index].person;
    inherit_person(&life.uncle,&life.parent[0],&life.parent[1],old.born+2,0);
    if (kin.funeral) { kin_divide(kin.funeral,g->year); }
    kin.self=sons[pick].index>=0?labor.kids[sons[pick].index].book:life.town[-1-sons[pick].index].child_book;
    kin.funeral=life.farm_from=was;
    life.self=*sons[pick].person;life.parent[0]=old;life.parent[1]=mother;life.wife=mother;life.heir=sons[pick].name;life.generation++;mind_heir();
    if (sons[pick].index>=0) { remove_child(sons[pick].index); }
    for (i=labor.kid_count-1;i>=0;i--) {
        struct kid* k=&labor.kids[i];
        if (k->status==KIDGONE) { remove_child(i);continue; }
        k->kin=1;k->suitor=0;
    }
    for (i=0;i<LOCALS;i++) { new_contact(i,g->year,(life.town[i].name+3)%12); }
    life.last_outing=0;life.trust=3;life.widowed=0;life.pending=NOPERSON;
    life.dad=0;life.dad_hand=0;life.asked_in=0;
    /* his widow stays right where she is */
    life.roomers=widow&&kin_alive(kin.who[kin.self].mother)&&kin.who[was].spouse==kin.who[kin.self].mother?2:0;
    house.partner=house.married=house.bond=0;
    /* their cousins are other people. The ones who work here stay as workers */
    kin_sync(g->year);
    for (i=0;i<COUSINS;i++) { if (hand_index(life.cousins[i].id)<0) { kin_at(life.cousins[i].book)->live=LIVEFAR; } }
    for (i=0;i<COUSINS;i++) { life.cousins[i].id=-1; }
    for (i=0;i<COUSINS;i++) { new_cousin(i,g->year); }
    labor.baby_due=labor.farmer=rand_range(0,FARMERTRAITS-1);
    text[0]='\0';text_add(text,farmer_name());text_add(text," inherited the farm.");
    if (farmer_age(g->year)<18) { text_add(text," A caretaker helps until age 18."); }
    remember_home(text,GOLD);gui_basic_utils(g->money,g->year);
}

/* cousins come through town now and then, and more when you write to them */
void cousin_night(struct game* g,int at,int* ans);
void cousins_year(struct game* g,int* ans) {
    int i,told=0;
    char text[170];
    for (i=0;i<COUSINS;i++) {
        struct cousin* c=&life.cousins[i];
        if (hand_index(c->id)>=0) { continue; }
        if (g->year-c->person.born>=58) { new_cousin(i,g->year);continue; }
        c->here=0;
        if (rand_range(1,100)>(c->wrote==g->year-1&&c->wrote?75:14+c->bond*3)) { continue; }
        c->here=g->year;
        text[0]='\0';text_add(text,"Your cousin ");add_hand_name(text,c->id);
        text_add(text,c->person.female?" is staying at the boarding house in town. Meet her under You & family.":" is staying at the boarding house in town. Meet him under You & family.");
        if (c->wrote==g->year-1||!told++) { remember_home(text,GOLD); } /* the ones you wrote to, and one more. The rest are in town too */
        cousin_night(g,i,ans);
    }
}

void people_year(struct game* g,int* ans) {
    int i,age,rested=1;
    char text[170];
    kin_year(g->year);
    for (i=roster.count-1;i>=0;i--) {
        struct hand* h=&roster.people[i];
        if (h->away) { continue; }
        if (g->year-h->person.born>=68) {
            text[0]='\0';add_hand_name(text,h->id);text_add(text," retired after ");
            text_add_int(text,g->year-h->since);text_add(text," years on your farm.");
            release_hand(i);remember_home(text,GOLD);
        } else if (rested&&poor_sleep(&h->person)&&rand_range(1,100)<=20) {
            text[0]='\0';add_hand_name(text,h->id);text_add(text," slept poorly. -2% this harvest.");
            labor.bonus-=2;rested=0;remember_home(text,ORANGE);
        }
    }
    if (g->year-life.applicant.born>=55) {
        roster.next=next_hand_id(roster.next);
        new_applicant(roster.next,g->year);
    }
    if (poor_sleep(&life.self)&&rand_range(1,100)<=18) {
        labor.bonus-=2;remember_home("A sleepless night. -2% this harvest.",ORANGE);
    }
    /* This tiny domestic detail never changes work, money or relationships. */
    if (rand_range(1,3000)==1) {
        add_early_news(copies(&life.self,WAXBIT)?"You noticed a little sticky earwax on the washcloth.":"A fleck of dry earwax fell on your collar.");
    }
    for (i=0;i<LOCALS;i++) {
        struct contact* c=&life.town[i];
        if (c->support_start&&final_year_of_life(&c->child,g->year)) {
            text[0]='\0';text_add(text,kid_names[c->child_name]);text_add(text," died in town.");
            remember_home(text,ORANGE);kin_dies(c->child_book,g->year,CAUSEAGE);c->support_start=0;c->pay_support=0;
        }
        if (c->support_start||life.pending==i||(house.bond&&house.partner==i)) { continue; }
        if (g->year-c->person.born>=50) { new_contact(i,g->year,(c->name+3)%12); }
    }
    for (i=labor.kid_count-1;i>=0;i--) {
        if (final_year_of_life(&labor.kids[i].person,g->year)) {
            text[0]='\0';add_kid_name(text,&labor.kids[i]);text_add(text,"passed away.");
            remember_home(text,ORANGE);kin_dies(labor.kids[i].book,g->year,CAUSEAGE);remove_child(i);
        }
    }
    if (house.bond&&final_year_of_life(&life.town[house.partner].person,g->year)) {
        if (house.married) { lose_wife(g,0,ans); }
        else {
            i=house.partner;house.bond=0;
            remember_home("The person you were courting passed away.",ORANGE);
            new_contact(i,g->year,(life.town[i].name+3)%12);
        }
    }
    cousins_year(g,ans);
    age=farmer_age(g->year);
    if (age==18&&life.generation) { remember_home("You turned 18. The farm is yours to run.",GOLD); }
    if (final_year_of_life(&life.self,g->year)) { inherit_farm(g,ans); }
}

#endif
