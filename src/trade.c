#ifndef TRADE
#define TRADE

#include "tales.c"

/* Getting the harvest to market, the stock market and the store */

/* ═══ the propane car ═══════════════════════════════════════════════════ */

/*
Once in a long while you invent something. A jug of gasoline hisses at you, a chemist writes back, you catch the gas in a
steel bottle and then you try to drive to town on it. Every step is a year, and you can quit at any of them.
propane.step is what happens next: 1 the jug, 2 the letter, 3 the bottle, 4 the drive, 5 the oil company, 0 nothing.
*/

int propane_pay(struct game* g,int cost) {
    if (g->money<cost) { return 0; }
    g->money-=cost;town_pay(JOBBLACKSMITHS,cost);book_add("Propane car",-cost);
    return 1;
}
/* "Send him $6" */
void propane_option(char* text,const char* words,int cost) { copy_string(text,words);text_add(text," $");text_add_int(text,cost); }

void propane_jug(int* ans) {
    struct event_info e;
    const char* options[3]={ "Find out why","Pour it in the ditch","Tell your wife about it" };
    int pick;
    if (!house.married) { options[2]="Tell the dog about it"; }
    labor_event(&e,"The hissing jug",ORANGE);
    pick=show_event(&e,"You bought a jug of gasoline and left it in the warm shed. It's hissing. Every time you open it there's less gasoline, and the air over it burns blue.",options,3,ans);
    if (pick==2) { propane.step=0;remember_home("You poured the jug in the ditch. The frogs moved.",GRAY);return; }
    propane.step=2;propane.skill=pick==1?1:0;
    remember_home(pick==1?"Something in the gasoline keeps trying to leave. You wrote to a chemist.":house.married?"She said to write to a chemist and get it out of the shed. You did the first one.":"The dog left the shed. You took that seriously and wrote to a chemist.",CYAN);
}

void propane_letter(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Build one out of a milk can","Forget the whole thing" };
    char pay[60];
    int cost=bigger(3,town_dollars(8)),pick;
    propane_option(pay,"Order his steel bottle",cost);options[0]=pay;
    labor_event(&e,"A letter about gas",CYAN);
    pick=show_event(&e,"Professor Thistlewick wrote back, nine pages. There's a gas hiding in gasoline called propane. Squeeze it hard enough and it turns to water. Let it out and it's gas again. He sells a bottle that can hold it. He used to have eyebrows, he says.",options,3,ans);
    if (pick==3) { propane.step=0;remember_home("You lit the stove with the letter. It burned fine without propane.",GRAY);return; }
    propane.step=3;
    if (pick==1&&propane_pay(g,cost)) { propane.skill+=2;remember_home("A steel bottle came on the train. It weighs as much as a calf.",GREEN);return; }
    if (rand_range(1,100)<=35+gene_sum(&life.self,GENEWITS)*8) { propane.skill+=1;remember_home("The milk can held. You're as surprised as anybody.",GREEN);return; }
    life.self.scar=1;labor.bonus-=4;
    remember_home("The milk can went through the roof and landed in the next county. You have a new scar and a better idea of what not to do. -4% harvest.",RED);
}

void propane_bottle(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Hook it to the kitchen stove","Sell the bottle for scrap" };
    char pay[60];
    int own=freight.team==TEAMMOTOR,cost=bigger(4,town_dollars(own?6:30)),pick;
    propane_option(pay,own?"Put it on your motor wagon":"Buy a worn-out car for it",cost);options[0]=pay;
    labor_event(&e,"The steel bottle",YELLOW);
    pick=show_event(&e,"You caught it. There's a bottle of propane on the workbench, and it's just sitting there being cold. It burns clean, with no smoke at all. An engine wouldn't know the difference. Probably.",options,3,ans);
    if (pick==1&&propane_pay(g,cost)) { propane.step=4;remember_home("You spent the winter under a car with a hose, a bottle and a lot of string.",CYAN);return; }
    if (pick==1) { remember_home("You couldn't pay for it this year. The bottle can wait.",GRAY);return; }
    propane.step=0;
    if (pick==2) { life.self.mood=smaller(100,life.self.mood+15);standing_add(6);remember_home("You have the only stove in the county with a blue flame. People come over to watch soup.",GREEN);return; }
    g->money+=town_dollars(3);town_pay(JOBBLACKSMITHS,-town_dollars(3));book_add("Scrap",town_dollars(3));
    remember_home("The blacksmith took the bottle. He asked what it was for and you said nothing.",GRAY);
}

void propane_drive(int* ans) {
    struct event_info e;
    const char* options[3]={ "Drive it to town","Work on it one more year","Give up" };
    int pick;
    labor_event(&e,"The propane car",GREEN);
    pick=show_event(&e,propane.tries?"It's running again. It sounds like a goose in a barrel, but a happy one. The whole town heard about last time and they brought chairs.":
        "It's a car with a steel bottle tied on the back. No smoke comes out. Your neighbors are standing behind a wall. Town is four miles away.",options,3,ans);
    if (pick==3) { propane.step=0;remember_home("The chickens live in the car now. They like it.",GRAY);return; }
    if (pick==2) { propane.skill++;labor.bonus-=3;remember_home("You tightened everything and then loosened half of it. -3% harvest, and it'll go better next year.",CYAN);return; }
    propane.tries++;
    if (rand_range(1,100)<=25+propane.skill*13+gene_sum(&life.self,GENEWITS)*4+propane.tries*6) {
        propane.step=5;propane.works=1;freight.team=TEAMMOTOR;
        standing_add(15);life.self.mood=100;
        remember_home("You drove to town and back on propane! Nobody has ever done that before. The paper spelled your name wrong. Your car hauls the harvest now, and the fuel costs half.",GOLD);
        return;
    }
    if (rand_range(1,3)==1) { life.self.scar=1;labor.bonus-=5;remember_home("It got to the bridge and caught fire. You got out and the creek did the rest. -5% harvest while you heal up.",RED); }
    else { remember_home("It went forty feet, sneezed and rolled into the pond. You know what you did wrong. You'll try again next year.",ORANGE); }
    propane.skill++;
}

void propane_offer(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Build them yourself in the barn","Tell everybody how it works" };
    char pay[60];
    int price=town_dollars(rand_range(180,320)),pick;
    propane_option(pay,"Sell him the idea for",price);options[0]=pay;propane.step=0;
    labor_event(&e,"The oil company",GOLD);
    pick=show_event(&e,"A man from an oil company walks around your car three times. They've been throwing propane away because they didn't know what it was for. He'd like to buy the idea, and he'd like you to stop telling people about it.",options,3,ans);
    if (pick==1) { g->money+=price;town_pay(JOBRICHFOLKS,-price);book_add("Propane idea",price);remember_home("You sold it. He burned nothing on the way out, which was a little sad.",GOLD); }
    else if (pick==2) { propane.kits=1;remember_home("There's a sign on the barn now. You put propane in other people's cars, a few a year.",GREEN); }
    else { standing_add(25);kin_log(g->year,GOLD,"@ built a car that ran on propane and told everybody how, for nothing.",kin.self,0,0);remember_home("You nailed the drawings to the church door. By spring there were four of them, and one of them worked. Everybody in town likes you a lot.",GOLD); }
}

void propane_year(struct game* g,int* ans) {
    int amount;
    if (propane.kits) {
        amount=town_dollars(rand_range(8,26));
        g->money+=amount;town_pay(JOBRICHFOLKS,-amount);book_add("Propane cars",amount);
    }
    if (!propane.step||turn_events||g->year<propane.when||farmer_age(g->year)<18) { return; }
    propane.when=g->year+1;
    switch (propane.step) {
        case 1: { propane_jug(ans);break; }
        case 2: { propane_letter(g,ans);break; }
        case 3: { propane_bottle(g,ans);break; }
        case 4: { propane_drive(ans);break; }
        case 5: { propane_offer(g,ans);break; }
    }
}

/* ═══ shipping the harvest ══════════════════════════════════════════════ */

/*
The shipping year. economy.c has the routes, the teams and what they cost. This has what happens every year:
- Fuel and feed prices from town, and gasoline back east.
- The river shuts when New Orleans isn't ours and Spain closes it, or when the South holds it in a war.
- News when a way opens: the National Road, the Erie Canal, your state's canal, steamboats, the railroad, refrigerator cars,
  steam wagons and motor wagons. Railroads fight, join into a trust, and get their rates limited by law.
- Events before the harvest about your team and the roads, and after it about what you shipped.
*/

#define SHIPEVENTS 19
#define SHIPHORSETHIEF 0
#define SHIPWHEEL 1
#define SHIPTOLLROAD 2
#define SHIPBRIDGE 3
#define SHIPSNOW 4
#define SHIPLOWWATER 5
#define SHIPFROZEN 6
#define SHIPCANALBREAK 7
#define SHIPRATEHIKE 8
#define SHIPGRANGE 9
#define SHIPCOW 10
#define SHIPSPARKS 11
#define SHIPSCARE 12
#define SHIPBREAKDOWN 13
#define SHIPCOALSTRIKE 14
#define SHIPSICKTEAM 15
#define SHIPCARSALE 16
#define SHIPFLATTIRE 17
#define SHIPSPEEDTRAP 18
#define CARGOEVENTS 9
#define CARGOSNAG 0
#define CARGOPIRATES 1
#define CARGOGLUT 2
#define CARGOBOILER 3
#define CARGORACE 4
#define CARGOCANAL 5
#define CARGOWRECK 6
#define CARGOTIPPED 7
#define CARGOMERCHANT 8

struct ship_event_info {
    const char* name;
    char icon;
    unsigned int color;
    int weight;
};

const struct ship_event_info ship_events[SHIPEVENTS]={
    { "Horse Thief",'H',RED,4 },
    { "Broken Wheel",'O',BROWN,5 },
    { "Plank Road",'=',BROWN,3 },
    { "Bridge Out",'~',BLUE,3 },
    { "Snowed In",'*',WHITE,3 },
    { "Low Water",'~',ORANGE,4 },
    { "River Frozen",'~',CYAN,3 },
    { "Canal Break",'~',RED,3 },
    { "Rate Hike",'=',RED,4 },
    { "The Grange",'G',GREEN,5 },
    { "Train Hits Cow",'=',YELLOW,3 },
    { "Sparks",'=',ORANGE,3 },
    { "Spooked Horses",'!',YELLOW,4 },
    { "Breakdown",'!',GRAY,6 },
    { "Coal Strike",'C',GRAY,3 },
    { "Sick Team",'H',MAGENTA,4 },
    { "Car Salesman",'@',CYAN,4 },
    { "Flat Tire",'O',GRAY,4 },
    { "Speed Trap",'!',YELLOW,3 }
};

const struct ship_event_info cargo_events[CARGOEVENTS]={
    { "Snag",'~',RED,0 },
    { "River Pirates",'~',RED,0 },
    { "Glut in New Orleans",'~',ORANGE,0 },
    { "Boiler Explosion",'~',RED,0 },
    { "Steamboat Race",'~',WHITE,0 },
    { "Muddy Towpath",'~',BROWN,0 },
    { "Train Wreck",'=',RED,0 },
    { "Tipped Over",'O',BROWN,0 },
    { "Commission Merchant",'$',YELLOW,0 }
};

/* ─── helpers ───────────────────────────────────────────────────── */

void ship_shown(struct event_info* shown,const struct ship_event_info* info) {
    nation_event(shown,info->name,info->color);
    shown->icon=info->icon;
}

/* yes is 1, no is 2 */
int ship_ask(const struct ship_event_info* info,const char* text,const char* yes,const char* no,int* ans) {
    struct event_info shown;
    const char *options[2];
    options[0]=yes;options[1]=no;
    ship_shown(&shown,info);
    return show_event(&shown,text,options,2,ans);
}

void ship_tell(const struct ship_event_info* info,const char* text,int* ans) {
    struct event_info shown;
    ship_shown(&shown,info);
    tell_event(&shown,text,ans);
}

/* news about a way opening or the railroads, in the year's news */
void ship_news(const char* name,unsigned int color,const char* text,int* ans) {
    struct event_info shown;
    nation_event(&shown,name,color);
    shown.icon='=';
    tell_event(&shown,text,ans);
}

/* part of what you shipped this year, lost on the way. It never got to town, so the town's money doesn't change */
int cargo_lose(struct game* game,int route,int pct) {
    int lost=part_of(freight.shipped[route],pct,100);
    if (lost<=0) { return 0; }
    lost=smaller(lost,bigger(game->money,0));
    game->money-=lost;
    freight.lost+=lost;
    year_cost_add("Lost on the way",lost);
    return lost;
}

int price_pct(struct county* county,int good) {
    return keep_between(county->price[good]*100/normal_price(good),50,250);
}

/* ─── horses ────────────────────────────────────────────────────── */

int horse_price() { return bigger(1,town_dollars(team_table[TEAMHORSES].price)/2); }
/* every horse past the first two pulls a second plow */
int horse_help() { return keep_between(freight.horses-2,0,4); }
void horses_add(int n) { freight.horses=keep_between(freight.horses+n,0,HORSEMOST); }

int animal_team() { return freight.team<=TEAMMULES; }

int river_route_open(int year) { return route_open(ROUTEFLATBOAT,year)||route_open(ROUTESTEAMBOAT,year); }

int any_drought(struct game* game) {
    struct farm *farm;
    for (farm=game->farms;farm!=NULL;farm=farm->next_farm) {
        if (effect_active(game->effects,EFFECTDROUGHT,farm->name)||effect_active(game->effects,EFFECTNOWATER,farm->name)) { return 1; }
    }
    return 0;
}

/* ─── news ──────────────────────────────────────────────────────── */

void railroad_arrives(struct game* game,int* ans) {
    const struct ship_event_info info={ "The Railroad",'=',YELLOW,0 };
    char text[EVENTTEXTLEN],name[60];
    int pay=town_dollars(15);
    name[0]='\0';rail_name_text(name,freight.rail_name);
    text[0]='\0';text_add(text,tr("The"));text_add(text," ");text_add(text,name);text_add(text," ");
    text_add(text,tr("Railroad is coming to town, and it wants to run its tracks across one of your farms."));text_add(text," ");
    text_cost(text,"It'll pay you $",pay);text_add(text," ");
    text_add(text,tr("Trains take a harvest to the city faster and cheaper than anything, and new people and farmers will pour in."));
    if (ship_ask(&info,text,"Sell them the strip","Make them go around",ans)==1) { game->money+=pay; }
    /* a save from before shipping may have had the old Railroad Comes to Town already, and that brought people in */
    if (event_slot("Railroad Comes to Town")>=0&&game->event_counts[event_slot("Railroad Comes to Town")]>0) { return; }
    game->market->population+=game->market->population/5;
    game->market->rival_total+=5;
}

void milestone_news(struct game* game,int* ans) {
    int year=game->year;
    char text[EVENTTEXTLEN],name[60];
    if (year==freight.road_year&&my_home()->far<=2&&!home_canada()) {
        ship_news("National Road",BROWN,tr("The National Road reached the county. Hauling a harvest back east by wagon costs a quarter less."),ans);
    } else if (year==freight.road_year) {
        ship_news("New Road",BROWN,tr("A graded wagon road reached the county from the river. Hauling a harvest back east by wagon costs a quarter less."),ans);
    }
    if (year==freight.paved_year) {
        ship_news("Good Roads",BROWN,tr("The state paved the road back east so motor wagons don't sink in the mud. Hauling a harvest by road costs a quarter less."),ans);
    }
    if (year==freight.erie_year) {
        ship_news("Erie Canal",CYAN,tr("The Erie Canal opened in New York. Boats can go from Lake Erie to New York City, and farms all along it are growing more."),ans);
        game->effects=add_effect(game->effects,EFFECTRIVALS,40,115,ALLTARGETS,"Erie Canal");
    }
    if (year==freight.canal_vote) {
        text[0]='\0';text_add(text,tr(my_home()->name));text_add(text," ");
        text_add(text,tr("voted to dig a canal from the river to the Great Lakes. It'll take a few years."));
        ship_news("Canal Vote",CYAN,text,ans);
    }
    if (year==freight.canal_year) {
        text[0]='\0';text_add(text,tr(my_home()->name));text_add(text," ");
        if (freight.erie_year>0&&year>=freight.erie_year) {
            text_add(text,tr("opened its canal! Boats pulled by mules take a harvest to the lakes and on to New York for a lot less than a wagon."));
        } else {
            text_add(text,tr("opened its canal, but there's no canal across New York yet, so it only goes as far as the lakes."));
        }
        ship_news("The Canal",CYAN,text,ans);
    }
    if (year==freight.erie_year&&freight.canal_year>0&&year>freight.canal_year) {
        text[0]='\0';text_add(text,tr("Now that New York has its canal, the canal from"));text_add(text," ");text_add(text,tr(my_home()->name));
        text_add(text," ");text_add(text,tr("goes all the way to New York City."));
        ship_news("The Canal",CYAN,text,ans);
    }
    if (year==freight.steam_year) {
        text[0]='\0';text_add(text,tr("The first steamboat came up the"));text_add(text," ");text_add(text,my_home()->river);text_add(text,". ");
        text_add(text,tr("It goes upstream too, and it's a lot faster than a flatboat."));
        ship_news("Steamboats",WHITE,text,ans);
    }
    if (year==freight.coal_year) {
        ship_news("Woods Cut Down",GRAY,tr("The woods along the river are all cut down. Steamboats and trains burn coal now, so they cost more when coal is pricey."),ans);
    }
    if (year==freight.rail_year) { railroad_arrives(game,ans); }
    if (year==freight.rail2_year) {
        name[0]='\0';rail_name_text(name,freight.rail2_name);
        text[0]='\0';text_add(text,tr("The"));text_add(text," ");text_add(text,name);text_add(text," ");
        text_add(text,tr("Railroad built a second line to town. The two railroads are fighting over freight, so rates are coming down."));
        ship_news("Rate War",GREEN,text,ans);
        freight.markup=bigger(freight.markup-25,100);
    }
    if (year==freight.trust_year) {
        ship_news("Railroad Trust",RED,tr("The railroads joined into one big trust. Now there's nobody to compete with, and freight rates went up."),ans);
        freight.markup+=25;
    }
    if (year==freight.granger_year) {
        text[0]='\0';text_add(text,tr("Farmers in the Grange got"));text_add(text," ");text_add(text,tr(home_name()));text_add(text," ");
        text_add(text,tr("to pass a law limiting what railroads charge."));
        ship_news("Granger Laws",GREEN,text,ans);
    }
    if (year==freight.icc_year) {
        ship_news("Interstate Commerce",GREEN,tr(home_foreign()?"Parliament passed a law that railroad rates have to be fair, and set up a commission to watch them.":"Congress passed a law that railroad rates have to be fair, and set up a commission to watch them."),ans);
    }
    if (year==freight.reefer_year&&freight.rail_year>0) {
        ship_news("Refrigerator Cars",CYAN,tr("Refrigerator cars packed with ice keep fruit and vegetables fresh on the train. Less spoils on the way."),ans);
    }
    if (year==freight.flat_last+1) {
        ship_news("No More Flatboats",ORANGE,tr("Nobody builds flatboats anymore. The trains and steamboats are faster."),ans);
    }
    if (year==freight.steamwagon_year) {
        ship_news("Steam Wagons",GRAY,tr("A steam wagon is for sale in town. It hauls a harvest on coal instead of corn, and gets better every year."),ans);
    }
    if (year==freight.motor_year) {
        text[0]='\0';text_add(text,tr("The"));text_add(text," ");text_add(text,motor_names[freight.motor_name]);text_add(text," ");
        text_add(text,tr("Company is selling a horseless motor wagon that runs on gasoline!"));
        ship_news("Motor Wagons",MAGENTA,text,ans);
    }
}

/* the railroad's rates go up and down with competition and the law */
void railroad_rates(int year) {
    if (freight.granger_year>0&&year>=freight.granger_year) { freight.markup=smaller(freight.markup,125); }
    if (freight.icc_year>0&&year>=freight.icc_year) { freight.markup=smaller(freight.markup,115); }
    freight.markup=keep_between(freight.markup,100,200);
}

/* New Orleans is somebody else's, or the South has it in a war */
void river_year(struct game* game,int* ans) {
    int year=game->year,foreign=nation.owner[REGLA]!=OWNERUS&&nation.owner[REGLA]!=OWNERSOUTH,held;
    held=(nation.owner[REGLA]==OWNERSOUTH||nation.owner[REGMS]==OWNERSOUTH);
    if (foreign&&year<=1810&&!(freight.river_closed>=year-1)&&roll_pct(15)) {
        freight.river_closed=year;
        ship_news("New Orleans Closed",RED,tr("Spain closed New Orleans to American boats. Nothing can go down the river to the sea this year."),ans);
    }
    if (held&&war_going(CCIVIL)>=0) {
        if (freight.river_closed<year-1) {
            ship_news("River Closed",RED,tr("The war shut the Mississippi. No boats can get to New Orleans until it's over."),ans);
        }
        freight.river_closed=year;
    } else if (held) {
        /* New Orleans is in another country now, and it charges duties on everything going through */
        freight.extra[ROUTEFLATBOAT]+=20;freight.extra[ROUTESTEAMBOAT]+=20;
    }
}

/* fuel and feed this year, next to what they normally cost */
void fuel_year(struct county* county,int year) {
    freight.fuel[FUELCORN]=price_pct(county,GOODCORN);
    freight.fuel[FUELTIMBER]=price_pct(county,GOODTIMBER);
    freight.fuel[FUELCOAL]=price_pct(county,GOODCOAL);
    /* gasoline is left over from making lamp oil, and it's cheap until motor wagons want it */
    if (year>=1860) { freight.gas=keep_between(freight.gas+rand_range(-8,6),50,160); }
    freight.fuel[FUELGAS]=freight.gas;
}

/* after loading a game: fuel at today's prices and last year's band, the way they'd be if you never left */
void freight_loaded(struct county* county,int year) {
    int index=year-1801;
    /* prices people expect don't move until the harvest, so they're still last year's */
    if (county->bank.past_count>1) { town_level=keep_between(county->bank.past_level[1],LEVELONE/5,LEVELONE*8); }
    freight.fuel[FUELCORN]=price_pct(county,GOODCORN);
    freight.fuel[FUELTIMBER]=price_pct(county,GOODTIMBER);
    freight.fuel[FUELCOAL]=price_pct(county,GOODCOAL);
    freight.fuel[FUELGAS]=freight.gas;
    if (index>=0&&index<FREIGHTYEARS&&freight.past_band[index]>0) {
        ship_in_pct=100+BANDIN*freight.past_band[index]/100;
        ship_out_pct=100-BANDOUT*freight.past_band[index]/100;
    }
}

/* ─── events before the harvest ─────────────────────────────────── */

int ship_event_ok(struct game* game,int n) {
    int year=game->year;
    switch (n) {
        case SHIPHORSETHIEF: { return freight.horses>0; }
        case SHIPWHEEL: { return freight.team!=TEAMMOTOR; }
        case SHIPTOLLROAD: { return year>=1840&&year<1870; }
        case SHIPLOWWATER: { return river_route_open(year); }
        case SHIPFROZEN: { return river_route_open(year)||route_open(ROUTECANAL,year); }
        case SHIPCANALBREAK: { return route_open(ROUTECANAL,year); }
        case SHIPRATEHIKE: { return route_open(ROUTERAIL,year)&&!(freight.icc_year>0&&year>=freight.icc_year); }
        case SHIPGRANGE: { return year>=1867&&route_open(ROUTERAIL,year)&&!freight.grange; }
        case SHIPCOW: { return route_open(ROUTERAIL,year); }
        case SHIPSPARKS: { return route_open(ROUTERAIL,year)&&game->farms!=NULL; }
        case SHIPSCARE: { return !animal_team(); }
        case SHIPBREAKDOWN: { return !animal_team(); }
        case SHIPCOALSTRIKE: { return year>=1870; }
        case SHIPSICKTEAM: { return animal_team()&&(freight.team!=TEAMHORSES||freight.horses>0); }
        case SHIPCARSALE: { return freight.team!=TEAMMOTOR&&year>=freight.motor_year+10; }
        case SHIPFLATTIRE: { return !animal_team()&&year>=1905; }
        case SHIPSPEEDTRAP: { return freight.team==TEAMMOTOR&&year>=1905; }
        default: { return 1; }
    }
}

int pick_ship_event(struct game* game) {
    int n,total=0,roll;
    for (n=0;n<SHIPEVENTS;n++) { if (ship_event_ok(game,n)) { total+=ship_events[n].weight; } }
    if (total==0) { return -1; }
    roll=rand_range(1,total);
    for (n=0;n<SHIPEVENTS;n++) {
        if (!ship_event_ok(game,n)) { continue; }
        roll-=ship_events[n].weight;
        if (roll<=0) { return n; }
    }
    return -1;
}

void run_ship_event(struct game* game,int n,int* ans) {
    const struct ship_event_info *info=&ship_events[n];
    char text[EVENTTEXTLEN];
    struct farm *farm;
    int amount;
    text[0]='\0';
    switch (n) {
        case SHIPHORSETHIEF: {
            int taken=smaller(rand_range(1,2),freight.horses);
            text_add(text,"You had ");text_add_int(text,freight.horses);text_add(text,freight.horses==1?" horse":" horses");horses_add(-taken);
            text_add(text,", and a horse thief took ");text_add_int(text,taken);text_add(text," in the night. ");
            if (freight.team!=TEAMHORSES||freight.horses>=2) { text_add(text,"You have ");text_add_int(text,freight.horses);text_add(text," left.");ship_tell(info,text,ans);break; }
            amount=horse_price()*(2-freight.horses);
            text_add(text,"It takes 2 to pull your wagon, and buying what you're missing costs $");text_add_int(text,amount);text_add(text,". Or you can make do with a neighbor's old oxen.");
            if (ship_ask(info,text,"Buy horses","Make do with oxen",ans)!=1||!pay_for(game,"Horses",amount,JOBFARMHANDS)) { freight.team=TEAMOXEN; } else { freight.horses=2; }
            break;
        }
        case SHIPWHEEL: {
            amount=bigger(town_dollars(2),1);
            text_add(text,tr("A wagon wheel broke on the way to the landing. The wheelwright wants $"));text_add_int(text,amount);text_add(text,". ");
            text_add(text,tr("Or you can tie it up with rope and go slow."));
            if (ship_ask(info,text,"Pay the wheelwright","Rope it up",ans)!=1||!pay_for(game,"Wheelwright",amount,JOBBLACKSMITHS)) { freight.team_extra+=30; }
            break;
        }
        case SHIPTOLLROAD: {
            amount=bigger(town_dollars(1),1);
            text_add(text,tr("A company built a plank road to the landing. It's smooth and quick, and the toll is $"));text_add_int(text,amount);
            text_add(text,tr(" this year. The old road is mud up to the axles."));
            if (ship_ask(info,text,"Pay the toll","Take the mud road",ans)==1&&pay_for(game,"Toll road",amount,JOBSHOPKEEPERS)) { freight.team_extra-=20; }
            else { freight.team_extra+=10; }
            break;
        }
        case SHIPBRIDGE: {
            ship_tell(info,tr("The covered bridge washed out in a flood. The long way around costs more this year."),ans);
            freight.team_extra+=25;freight.extra[ROUTEWAGON]+=25;
            break;
        }
        case SHIPSNOW: {
            ship_tell(info,tr("A blizzard snowed the roads in. Wagons are stuck until spring, and it costs more to haul anything."),ans);
            freight.extra[ROUTEWAGON]+=30;freight.delay+=1;
            break;
        }
        case SHIPLOWWATER: {
            ship_tell(info,any_drought(game)?tr("The drought dried the river down to a trickle. Boats can only carry half a load, so they cost more."):
                tr("The river's low this year. Boats keep getting stuck on sandbars, so they cost more."),ans);
            freight.extra[ROUTEFLATBOAT]+=40;freight.extra[ROUTESTEAMBOAT]+=40;
            break;
        }
        case SHIPFROZEN: {
            ship_tell(info,tr("The river and the canal froze solid early. Boats are late, and more of a harvest spoils on the way."),ans);
            freight.delay+=2;
            break;
        }
        case SHIPCANALBREAK: {
            ship_tell(info,tr("A flood broke through the canal bank and drained a whole stretch of it. The canal is shut this year."),ans);
            freight.canal_closed=game->year;
            break;
        }
        case SHIPRATEHIKE: {
            text_add(text,tr("The railroad raised its freight rates. It says coal costs more. Coal says it doesn't."));
            ship_tell(info,text,ans);
            freight.markup+=10;
            break;
        }
        case SHIPGRANGE: {
            amount=bigger(town_dollars(1),1);
            text_add(text,tr("Farmers are starting a Grange. Members ship together and get better railroad rates. Dues are $"));text_add_int(text,amount);text_add(text,".");
            if (ship_ask(info,text,"Join the Grange","Not interested",ans)==1&&pay_for(game,"Grange dues",amount,JOBSHOPKEEPERS)) { freight.grange=1; }
            break;
        }
        case SHIPCOW: {
            amount=bigger(town_dollars(2),1);
            if (roll_pct(50)) {
                text_add(text,tr("A train hit one of your cows. The railroad paid you $"));text_add_int(text,amount);text_add(text,".");
                game->money+=amount;
            } else {
                text_add(text,tr("A train hit one of your cows. The railroad says it was the cow's fault."));
            }
            ship_tell(info,text,ans);
            break;
        }
        case SHIPSPARKS: {
            farm=random_farm(game);
            text_add(text,tr("Sparks from a train set the fields on fire next to the tracks. Farm"));text_add(text," ");
            text_add_char(text,farm->name);text_add(text," ");text_add(text,tr("will grow half as much this year."));
            ship_tell(info,text,ans);
            game->effects=add_effect(game->effects,EFFECTHARVEST,1,50,farm->name,"Sparks");
            break;
        }
        case SHIPSCARE: {
            amount=bigger(town_dollars(2),1);
            text_add(text,tr("Your"));text_add(text," ");text_add(text,tr(team_table[freight.team].name));text_add(text," ");
            text_add(text,tr("spooked a neighbor's cows and they ran through his fence. He wants $"));text_add_int(text,amount);text_add(text,".");
            if (ship_ask(info,text,"Pay him","Tell him to get a mule",ans)==1) { pay_for(game,"Neighbor's fence",amount,JOBFARMHANDS); }
            break;
        }
        case SHIPBREAKDOWN: {
            amount=bigger(town_dollars(3),1);
            text_add(text,tr("Your"));text_add(text," ");text_add(text,tr(team_table[freight.team].name));text_add(text," ");
            text_add(text,tr("broke down. The blacksmith can fix it for $"));text_add_int(text,amount);text_add(text,". ");
            text_add(text,freight.horses>=2?"Or your horses can do the hauling this year.":"Or you can borrow a neighbor's oxen this year.");
            if (ship_ask(info,text,"Fix it",freight.horses>=2?"Use the horses":"Borrow oxen",ans)!=1||!pay_for(game,"Repairs",amount,JOBBLACKSMITHS)) { freight.team_extra+=freight.horses>=2?20:50; }
            break;
        }
        case SHIPCOALSTRIKE: {
            ship_tell(info,tr("The coal miners went on strike. Coal is scarce, so anything that burns it costs more this year."),ans);
            freight.fuel[FUELCOAL]=smaller(freight.fuel[FUELCOAL]*3/2,250);
            break;
        }
        case SHIPSICKTEAM: {
            amount=bigger(town_dollars(1),1);
            if (freight.team==TEAMHORSES) { text_add(text,"One of your ");text_add_int(text,freight.horses);text_add(text," horses"); }
            else { text_add(text,"Your ");text_add(text,freight.team==TEAMOXEN?"oxen":"mules"); }
            text_add(text," ate something, and it's lying down and won't get up. The animal doctor wants $");text_add_int(text,amount);text_add(text,".");
            if (ship_ask(info,text,"Pay the animal doctor","Let it rest",ans)!=1||!pay_for(game,"Animal doctor",amount,JOBSHOPKEEPERS)) {
                freight.team_extra+=40;
                if (freight.team==TEAMHORSES&&freight.horses>2&&roll_pct(30)) { horses_add(-1);ship_tell(info,"The horse didn't make it.",ans); }
            }
            break;
        }
        case SHIPCARSALE: {
            amount=bigger(town_dollars(team_table[TEAMMOTOR].price)*4/5,1);
            text_add(text,tr("A salesman from"));text_add(text," ");text_add(text,motor_names[freight.motor_name]);text_add(text," ");
            text_add(text,tr("drove a shiny motor wagon up to the barn and honked at the chickens. He'll take your old team as part of the price, so it's only $"));
            text_add_int(text,amount);text_add(text,".");
            if (ship_ask(info,text,"Buy the motor wagon","Keep the team",ans)==1&&pay_for(game,"Motor Wagon",amount,JOBBLACKSMITHS)) {
                if (freight.team==TEAMHORSES) { horses_add(-2); }
                freight.team=TEAMMOTOR;
                ship_tell(info,tr("You honked at the chickens too. They still haven't forgiven you."),ans);
            }
            break;
        }
        case SHIPFLATTIRE: {
            amount=bigger(town_dollars(1),1);
            text_add(text,tr("A horseshoe nail on the road gave your"));text_add(text," ");text_add(text,tr(team_table[freight.team].name));text_add(text," ");
            text_add(text,tr("a flat tire. You walked to town for a new one. $"));text_add_int(text,amount);text_add(text,".");
            if (!pay_for(game,"Flat tire",amount,JOBBLACKSMITHS)) { freight.team_extra+=20; }
            ship_tell(info,text,ans);
            break;
        }
        case SHIPSPEEDTRAP: {
            amount=bigger(town_dollars(1),1);
            text_add(text,tr("The constable in the next town hid behind a billboard and fined you for going 15 miles an hour. $"));text_add_int(text,amount);text_add(text,".");
            if (!pay_for(game,"Speeding fine",amount,JOBRICHFOLKS)) { freight.team_extra+=20; }
            ship_tell(info,text,ans);
            break;
        }
    }
}

/* the Great Epizootic: the horses all get the flu one year in the 1870s */
void epizootic_year(struct game* game,int* ans) {
    if (freight.epizootic!=0||game->year<1870||game->year>1874||!roll_pct(35)) { return; }
    freight.epizootic=game->year;
    ship_news("Great Epizootic",MAGENTA,freight.team==TEAMHORSES||freight.team==TEAMMULES?"Nearly every horse and mule in the country has the flu, and so do yours. Hauling costs 3 times as much this year. Oxen are fine.":"Nearly every horse and mule in the country has the flu. Yours aren't pulling anything, so it isn't your problem.",ans);
    if (freight.team==TEAMHORSES||freight.team==TEAMMULES) { freight.team_extra+=200; }
}

/* the railroad buys the canal and shuts it, some years after it gets here */
void canal_year(struct game* game,int* ans) {
    if (freight.canal_gone>0||!route_open(ROUTECANAL,game->year)||freight.rail_year==0) { return; }
    if (game->year<freight.rail_year+20||!roll_pct(8)) { return; }
    freight.canal_gone=game->year;
    ship_news("Canal Shut",RED,tr("The railroad bought the canal and shut it down. Now it's the only way to ship anything cheap."),ans);
}

/* ─── the year ──────────────────────────────────────────────────── */

void freight_year(struct game* game,int* ans) {
    struct county *county=&game->market->county;
    int n,year=game->year,event;
    for (n=0;n<ROUTES;n++) { freight.extra[n]=0;freight.shipped[n]=0; }
    freight.team_extra=0;freight.delay=0;freight.lost=0;
    fuel_year(county,year);
    river_year(game,ans);
    milestone_news(game,ans);
    canal_year(game,ans);
    epizootic_year(game,ans);
    railroad_rates(year);
    if (roll_pct(30)&&turn_open(TURNFARM)) {
        event=pick_ship_event(game);
        if (event>=0) { run_ship_event(game,event,ans); }
    }
    railroad_rates(year);
    book_rest("Shipping");outcome_show(ans);
    freight.team_extra=keep_between(freight.team_extra,-50,300);
    set_ship_band(year);
    freight_record(year);
}

/* ─── after the harvest: what happened to what you shipped ──────── */

int main_route() {
    int route,best=NOROUTE;
    for (route=0;route<ROUTES;route++) {
        if (freight.shipped[route]>0&&(best==NOROUTE||freight.shipped[route]>freight.shipped[best])) { best=route; }
    }
    return best;
}

void cargo_lost_text(char* text,int lost) {
    text_add(text," ");text_cost(text,"You lost $",lost);
}

void cargo_event(struct game* game,int route,int* ans) {
    const struct ship_event_info *info;
    char text[EVENTTEXTLEN];
    int lost,amount,year=game->year;
    text[0]='\0';
    switch (route) {
        case ROUTEFLATBOAT: {
            if (year<1816&&roll_pct(8)) {
                info=&cargo_events[CARGOPIRATES];
                text_add(text,tr("River pirates stopped your flatboat on the"));text_add(text," ");text_add(text,my_home()->river);text_add(text,". ");
                text_add(text,tr("They want a tenth of the cargo to let it pass."));
                if (ship_ask(info,text,"Fight them off","Pay them",ans)!=1) { cargo_lose(game,route,10);return; }
                text[0]='\0';
                if (roll_pct(50)) {
                    lost=cargo_lose(game,route,40);text_add(text,tr("They won."));cargo_lost_text(text,lost);
                } else { text_add(text,tr("You ran them off and kept everything.")); }
                ship_tell(info,text,ans);
                return;
            }
            if (roll_pct(6)) {
                info=&cargo_events[CARGOSNAG];
                text_add(text,tr("Your flatboat hit a snag, a big dead tree under the water, and a third of the load went in the river."));
                cargo_lost_text(text,cargo_lose(game,route,33));ship_tell(info,text,ans);
                return;
            }
            if (roll_pct(6)) {
                info=&cargo_events[CARGOGLUT];
                text_add(text,tr("Every flatboat on the river got to New Orleans the same week, and the buyers knew it."));
                cargo_lost_text(text,cargo_lose(game,route,12));ship_tell(info,text,ans);
            }
            return;
        }
        case ROUTESTEAMBOAT: {
            if (roll_pct(2)) {
                info=&cargo_events[CARGOBOILER];
                text_add(text,tr("The steamboat carrying your harvest blew a boiler and sank. The crew swam to shore, but the cargo didn't."));
                cargo_lost_text(text,cargo_lose(game,route,40));ship_tell(info,text,ans);
                return;
            }
            if (roll_pct(6)) {
                info=&cargo_events[CARGORACE];
                text_add(text,tr("The captain wants to race another steamboat to New Orleans. The first one there gets the best prices, but racing is hard on the boilers."));
                if (ship_ask(info,text,"Race!","Tell him to take it easy",ans)==1) {
                    amount=rand_range(1,10);
                    text[0]='\0';
                    if (amount<=6) {
                        amount=part_of(freight.shipped[route],10,100);
                        text_add(text,tr("You won the race and got the best prices."));text_add(text," +$");text_add_int(text,amount);
                        game->money+=amount;
                    } else if (amount<=9) {
                        text_add(text,tr("You lost the race, but at least you got there."));
                    } else {
                        text_add(text,tr("The boiler blew up halfway there."));cargo_lost_text(text,cargo_lose(game,route,50));
                    }
                    ship_tell(info,text,ans);
                }
            }
            return;
        }
        case ROUTECANAL: {
            if (roll_pct(5)) {
                info=&cargo_events[CARGOCANAL];
                text_add(text,tr("The mules got stuck in the mud on the towpath for a week and the canal boat sat there. Some of the load went bad."));
                cargo_lost_text(text,cargo_lose(game,route,8));ship_tell(info,text,ans);
            }
            return;
        }
        case ROUTERAIL: {
            if (roll_pct(2)) {
                info=&cargo_events[CARGOWRECK];
                text_add(text,tr("The train carrying your harvest jumped the tracks. The railroad paid back half of what was lost."));
                cargo_lost_text(text,cargo_lose(game,route,10));ship_tell(info,text,ans);
            }
            return;
        }
        default: {
            if (roll_pct(5)) {
                info=&cargo_events[CARGOTIPPED];
                text_add(text,tr("A wagon tipped over in a ditch on the way back east."));
                cargo_lost_text(text,cargo_lose(game,route,15));ship_tell(info,text,ans);
            }
            return;
        }
    }
}

/* the commission merchant in the city sells it for you and takes a little extra if nobody's watching */
void merchant_event(struct game* game,int route,int* ans) {
    const struct ship_event_info *info=&cargo_events[CARGOMERCHANT];
    char text[EVENTTEXTLEN];
    int amount=bigger(town_dollars(2),1);
    text[0]='\0';
    text_add(text,"A merchant wants an extra 5% of this shipment. Let it go and lose $");
    text_add_int(text,smaller(part_of(freight.shipped[route],5,100),bigger(game->money,0)));
    text_add(text," once. A lawyer blocks this fee for $");text_add_int(text,amount);
    text_add(text,". If you cannot afford the lawyer, the merchant takes the fee.");
    if (ship_ask(info,text,"Hire a lawyer","Let it go",ans)!=1||!pay_for(game,"Lawyer",amount,JOBSHOPKEEPERS)) { cargo_lose(game,route,5); }
}

void ship_season(struct game* game,int* ans) {
    int route=main_route();
    if (route==NOROUTE||!turn_open(TURNFARM)) { return; }
    if (roll_pct(5)) { merchant_event(game,route,ans);return; }
    cargo_event(game,route,ans);
}

/* ─── buying a team ─────────────────────────────────────────────── */

/* if you already own enough horses, you only have to hitch them up */
int team_price(int team) { return team==TEAMHORSES?horse_price()*bigger(2-freight.horses,0): bigger(town_dollars(team_table[team].price),1); }

/* 1 if it went through */
int buy_team(struct game* game,int team) {
    if (team==freight.team||!team_for_sale(team,game->year)) { return 0; }
    if (team_price(team)&&!pay_for(game,team_table[team].name,team_price(team),(team>=TEAMSTEAM)?JOBBLACKSMITHS:JOBFARMHANDS)) { return 0; }
    if (team==TEAMHORSES) { freight.horses=bigger(freight.horses,2); }
    freight.team=team;
    return 1;
}

/* ═══ stocks and deals ahead ════════════════════════════════════════════ */

/*
The Exchange: shares in companies, and crops sold ahead of the harvest. The Bank screen has an Exchange button.
- Shares: the bank in town, the railroad, the 3 machine makers, and later a steel company, an oil company and a motor car
  company. Every company pays a dividend out of what it really made this year:
  - the bank out of what it paid its owners,
  - the railroad out of its markup and how long it's been running,
  - the makers out of their markup and their reputation,
  - steel out of how big the business has gotten and the war in Europe,
  - oil out of the price of gasoline and how many people drive,
  - and motor cars out of how many people drive and the paved roads.
- A share is worth its usual dividend over what the bank's charged the last few years, plus a little for the risk, and
  more for a company that's growing. What people pay swings above and below that with their mood. Every company has its own mood and they all
  share the whole market's: a few good years make people pay more and more, until a bubble pops. A bank panic knocks
  every share down, and a bank that fails takes its shares to $0.
- When everything is way up all at once, the whole exchange can crash. A crash scares people about the bank too, so the
  next year the bank in town can have a run on it, and that takes money out of the whole town.
- Shares in the bank in town come from the rich people in town and its dividends come out of what the bank paid them,
  so that money stays in the town's ledger. Everything else is back east. The broker in town takes 2%.
- Futures: buy or sell loads of a good now at next harvest's price, without ever seeing them. You put up a margin, and at the
  harvest you get the margin back and the difference: if you bought you make money when the price goes up, and if you
  sold you make money when it goes down. You can also close a trade early, since the price moves when the news about next
  year's weather gets out.
- Before 1848 only a merchant will make a deal ahead, and only to buy your crops for a little less. Then the Board of Trade
  opens with crops, and more goods get on it over the years.
- The price is the best guess anybody can make from the last few years, so on average nobody makes money for nothing. Only
  the Almanac knows the weather early.
*/

#define STOCKCOUNT 8
#define STOCKBANK 0
#define STOCKRAIL 1
#define STOCKMAKER 2    /* 2, 3 and 4 are the 3 makers */
#define STOCKSTEEL 5
#define STOCKOIL 6
#define STOCKMOTOR 7
#define BANKSHARES 100  /* the bank in town has 100 shares, and you can only own half */
#define LOTSHARES 10    /* you buy and sell 10 at a time */
#define FUTURES 12      /* goods you can have trades in at once */
#define MOODMAX 120
#define MOODMIN -70
#define BROKERFEE 2     /* percent the broker in town takes */
#define BUBBLE 35       /* a company's own mood where its bubble can pop */
#define CRASHMOOD 35    /* when the whole market's mood is this far up, the whole exchange can crash */
#define FUTURESYEAR 1848 /* the Board of Trade opens */
#define STEELNAMES 4
#define OILNAMES 4

struct stock_info {
    const char* kind;
    int first_year;
    unsigned int color;
    int risk;       /* tenths of a percent more than the bank rate people want for owning it */
    int growth;     /* percent more people pay for a company that's going to keep getting bigger */
};

const struct stock_info stock_table[STOCKCOUNT]={
    { "Bank",1800,GREEN,15,0 },
    { "Railroad",1830,ORANGE,25,30 },
    { "Maker 1",1800,GRAY,40,0 },
    { "Maker 2",1800,WHITE,30,0 },
    { "Maker 3",1800,YELLOW,25,0 },
    { "Steel",1856,CYAN,25,30 },
    { "Oil",1859,BROWN,40,50 },
    { "Motor Cars",1896,MAGENTA,50,120 }
};

const char* steel_names[STEELNAMES]={ "Consolidated Anvil Steel","Ajax Crucible Works","Smokestack Steel","Iron Horseshoe Steel" };
const char* oil_names[OILNAMES]={ "Rock Oil and Lamp","Slippery Rock Petroleum","Gusher Brothers Oil","Black Gold Kerosene" };

struct exchange {
    int price[STOCKCOUNT];     /* cents a share */
    int dividend[STOCKCOUNT];  /* cents a share it paid this year */
    int mood[STOCKCOUNT];      /* percent more (or less) than it's worth people will pay, on top of the whole market's */
    int market;                /* how the whole market feels. Good years feed on themselves until it crashes */
    int long_rate;             /* tenths of a percent: the bank rate over about the last 5 years */
    int steady[STOCKCOUNT];    /* cents a share: the dividend over the last few years, which is what people go by */
    int owned[STOCKCOUNT];     /* your shares */
    int paid[STOCKCOUNT];      /* dollars you paid for the ones you have */
    int open[STOCKCOUNT];      /* 1 once it's on the exchange */
    int steel_name;
    int oil_name;
    int crash_year;            /* the last time the whole exchange crashed */
    int dividends;             /* dollars of dividends you got, all game */
    int futures_made;          /* dollars futures made (or lost), all game */
    int pick_stock;            /* what the Exchange screen has picked */
    int pick_good;
    int fut_good[FUTURES];     /* the good, or NOGOOD for an empty spot */
    int fut_loads[FUTURES];    /* less than 0 when you sold */
    int fut_price[FUTURES];    /* dollars a load */
    int fut_margin[FUTURES];   /* dollars you put up, which you get back */
    int fut_year[FUTURES];     /* the harvest it's for */
    int past_price[STOCKCOUNT][GAMEYEARS];
};
struct exchange exchange;

/* ─── the companies ─────────────────────────────────────────────── */

void stock_name(char* text,struct game* game,int stock) {
    text[0]='\0';
    switch (stock) {
        case STOCKBANK: { text_add(text,bank_name(&game->market->county));break; }
        case STOCKRAIL: { rail_name_text(text,freight.rail_name);break; }
        case STOCKSTEEL: { text_add(text,steel_names[keep_between(exchange.steel_name,0,STEELNAMES-1)]);break; }
        case STOCKOIL: { text_add(text,oil_names[keep_between(exchange.oil_name,0,OILNAMES-1)]);break; }
        case STOCKMOTOR: { text_add(text,motor_names[keep_between(freight.motor_name,0,MOTORNAMES-1)]);break; }
        default: { text_add(text,maker_name(&game->items,stock-STOCKMAKER));break; }
    }
}

/* the year a company goes on the exchange. The railroad sells shares a while before it gets here */
int stock_first(int stock) {
    if (stock==STOCKRAIL&&freight.rail_year>0) { return keep_between(freight.rail_year-15,1830,1860); }
    if (stock==STOCKMOTOR&&freight.motor_year>0) { return keep_between(freight.motor_year-5,1893,1915); }
    return stock_table[stock].first_year;
}

/* cents a share a company pays this year, out of what it made */
int stock_dividend(struct game* game,int stock,int year) {
    struct bank *bank=&game->market->county.bank;
    struct items *items=&game->items;
    int age=bigger(year-stock_first(stock),0),cents,maker;
    switch (stock) {
        case STOCKBANK: {
            return bigger(bank->ledger[LEDGERDIVIDENDS],0)/BANKSHARES;
        }
        case STOCKRAIL: {
            cents=30+smaller(age*2,90);
            cents=cents*freight.markup/130;
            if (freight.rail_year>0&&year>=freight.rail_year) { cents+=20; }
            break;
        }
        case STOCKSTEEL: {
            cents=30+smaller(age*2,90);
            if (europe_at_war()) { cents=cents*3/2; }
            break;
        }
        case STOCKOIL: {
            cents=(20+smaller(age,60))*freight.gas/100;
            if (freight.motor_year>0&&year>freight.motor_year) { cents+=smaller((year-freight.motor_year)*3,120); }
            break;
        }
        case STOCKMOTOR: {
            cents=5+smaller(age*age/2,250);
            if (freight.paved_year>0&&year>=freight.paved_year) { cents=cents*3/2; }
            break;
        }
        default: {
            maker=stock-STOCKMAKER;
            cents=maker_profit(items,maker)*(50+items->rep[maker])/50;
            break;
        }
    }
    /* nobody pays much in a panic */
    if (panic_year==year) { cents/=2; }
    return bigger(cents,0);
}

/* cents a share is worth, from its steady dividend and the bank rate over the last few years, since nobody prices a
company off one year. The bank in town is also worth what it has */
int stock_value(struct game* game,int stock) {
    struct bank *bank=&game->market->county.bank;
    int want=keep_between(exchange.long_rate+stock_table[stock].risk,40,160),value;
    value=exchange.steady[stock]*1000/want;
    value=value*(100+stock_table[stock].growth)/100;
    /* a bank's shares go for about what the bank has, since its dividends come in lumps */
    if (stock==STOCKBANK) { value=(value+3*(bigger(bank->capital,0)/BANKSHARES))/4; }
    return bigger(value,5);
}

/* how much more (or less) than it's worth people pay: its own mood and the whole market's */
int stock_mood(int stock) {
    return keep_between(exchange.mood[stock]+exchange.market,MOODMIN,MOODMAX);
}

int stock_open_count() {
    int n,count=0;
    for (n=0;n<STOCKCOUNT;n++) { count+=exchange.open[n]; }
    return count;
}

/* dollars your shares would sell for */
int shares_worth() {
    int n,cents=0;
    for (n=0;n<STOCKCOUNT;n++) { cents+=exchange.owned[n]*exchange.price[n]/100; }
    return cents;
}

/* dollars a lot of 10 shares costs, without the broker, to the nearest dollar */
int lot_dollars(int stock) {
    return bigger((exchange.price[stock]*LOTSHARES+50)/100,1);
}

/* the broker's 2%, to the nearest dollar, so a cheap lot costs nothing extra */
int broker_fee(int dollars) {
    return (dollars*BROKERFEE+50)/100;
}

/* ─── the year on the exchange ──────────────────────────────────── */

void exchange_start() {
    int n;
    mem_set(&exchange,0,sizeof(exchange));
    for (n=0;n<FUTURES;n++) { exchange.fut_good[n]=NOGOOD; }
    exchange.steel_name=rand_range(0,STEELNAMES-1);
    exchange.oil_name=rand_range(0,OILNAMES-1);
}

/* you lose every share of the bank in town when it fails */
void stock_wiped(struct game* game,int stock) {
    char text[200];
    if (exchange.owned[stock]>0) {
        text[0]='\0';text_add(text,tr("The bank failed, and your"));text_add(text," ");text_add_int(text,exchange.owned[stock]);
        text_add(text," ");text_add(text,tr("shares in it are worth nothing now."));
        history_add(RED,text);
        add_news(game->market,text,"","");
    }
    exchange.owned[stock]=0;exchange.paid[stock]=0;
    exchange.mood[stock]=0;
}

/* a big move, up or down, makes the news */
void stock_news(struct game* game,int stock,int was) {
    char text[NEWSLEN],name[60];
    int change=(exchange.price[stock]-was)*100/bigger(was,1);
    if (change>-30&&change<40) { return; }
    stock_name(name,game,stock);
    text[0]='\0';
    text_add(text,name);text_add(text," ");text_add(text,tr((change<0)?"shares fell":"shares went up"));text_add(text," ");
    text_add_int(text,abs_val(change));text_add(text,"% ");text_add(text,tr("this year."));
    add_news(game->market,text,"","");
}

/* every company pays its dividend, then the price moves with what it's worth and how people feel */
void stock_year(struct game* game,int stock,int index) {
    struct county *county=&game->market->county;
    int year=game->year,last,before,momentum,dollars;
    if (!exchange.open[stock]) {
        if (year<stock_first(stock)) { return; }
        exchange.open[stock]=1;
        exchange.dividend[stock]=stock_dividend(game,stock,year);
        exchange.steady[stock]=exchange.dividend[stock];
        exchange.mood[stock]=rand_range(0,20); /* everybody wants in on something new */
        exchange.price[stock]=stock_value(game,stock)*(100+stock_mood(stock))/100;
        exchange.past_price[stock][index]=exchange.price[stock];
        return;
    }
    if (stock==STOCKBANK&&county->bank.failed) { stock_wiped(game,stock); }
    exchange.dividend[stock]=stock_dividend(game,stock,year);
    exchange.steady[stock]=(exchange.steady[stock]*2+exchange.dividend[stock])/3;
    /* your dividend. The bank's comes out of what it paid the rich people in town */
    dollars=exchange.owned[stock]*exchange.dividend[stock]/100;
    if (dollars>0) {
        game->money+=dollars;
        if (stock==STOCKBANK) { town_pay(JOBRICHFOLKS,-dollars); }
        exchange.dividends+=dollars;
        year_exchange_add(dollars);
    }
    /* last year's price and the year before's */
    before=exchange.price[stock];
    last=(index>1&&exchange.past_price[stock][index-2]>0)?exchange.past_price[stock][index-2]:before;
    momentum=(before-last)*100/bigger(last,1);
    exchange.mood[stock]=exchange.mood[stock]*6/10+keep_between(momentum,-60,60)/4+rand_range(-10,10);
    if ((panic_year==year||county->bank.failed)&&stock==STOCKBANK) { exchange.mood[stock]-=15; }
    if (nation.happened[THINGEUROPE]==year) {
        if (stock==STOCKSTEEL) { exchange.mood[stock]+=25; }
        if (stock==STOCKOIL) { exchange.mood[stock]+=15; }
        if (stock==STOCKRAIL) { exchange.mood[stock]+=10; }
    }
    if (weather.dust>0&&(stock==STOCKBANK||stock==STOCKRAIL)) { exchange.mood[stock]-=6; }
    /* a bubble pops */
    if (exchange.mood[stock]>BUBBLE&&rand_range(1,100)<=25) { exchange.mood[stock]=-30; }
    exchange.mood[stock]=keep_between(exchange.mood[stock],MOODMIN,MOODMAX);
    if (stock==STOCKBANK&&county->bank.failed) { exchange.mood[stock]=0; }
    exchange.price[stock]=bigger((before+2*(stock_value(game,stock)*(100+stock_mood(stock))/100))/3,5);
    if (stock==STOCKBANK&&county->bank.failed) { exchange.price[stock]=stock_value(game,stock); }
    exchange.past_price[stock][index]=exchange.price[stock];
    if (!(stock==STOCKBANK&&county->bank.failed)) { stock_news(game,stock,before); }
}

/* when every share is way up at once, the whole exchange can crash. People get scared about the bank in town too */
void exchange_crash(struct game* game) {
    struct county *county=&game->market->county;
    int n;
    if (stock_open_count()<3||exchange.market<CRASHMOOD||rand_range(1,100)>35) { return; }
    exchange.market=-50;
    for (n=0;n<STOCKCOUNT;n++) {
        if (!exchange.open[n]) { continue; }
        exchange.price[n]=bigger(exchange.price[n]/2,5);
        exchange.past_price[n][keep_between(game->year-1800,0,GAMEYEARS-1)]=exchange.price[n];
    }
    exchange.crash_year=game->year;
    county->bank.confidence=keep_between(county->bank.confidence-15,40,100);
    add_news(game->market,tr("Crash on the exchange! Every share fell by half, and people are pulling money out of the bank."),"","");
    history_add(RED,tr("Crash on the exchange"));
    /* scared people line up at the bank next year */
    if (rand_range(1,100)<=40) { county->bank.panic=1; }
}

/* ─── futures ───────────────────────────────────────────────────── */

struct crop* crop_for_good(struct crop* crops,int good) {
    for (;crops!=NULL;crops=crops->next_crop) { if (good_for_crop(crops)==good) { return crops; } }
    return NULL;
}

#define FUTSOON 5       /* percent less a merchant pays for a deal ahead, before the Board of Trade */
#define FUTMOST 200     /* loads of one good you can be in for */

/* the year each good gets on the Board of Trade, and how many percent of the way back to its 5 year average its price
usually goes in a year. Crop prices keep drifting the way they were going instead */
const int fut_first[GOODCOUNT]={ 1848,1848,1851,1848,1848,1889,1870,1880,1851,1860,1898,1905,1868,1883,1872,1866,1855,1910,1914,1866,1902,1907,1886,1914,1895,1919,1896 };
const int fut_revert[GOODCOUNT]={ 0,0,0,0,0,0,0,0,0,0,10,10,70,85,65,50,40,40,40,80,95,10,80,40,40,40,50 };

/* dollars a load a good goes for right now. Crops go for what farmers get */
int spot_price(struct game* game,int good) {
    struct crop *crop=good_table[good].is_crop?crop_for_good(game->crops,good):NULL;
    if (good_table[good].is_crop) { return crop!=NULL?crop->price:0; }
    return game->market->county.have[good]?game->market->county.price[good]:0;
}

/* what it went for some years ago, and 0 when there wasn't any */
int past_spot(struct game* game,int good,int ago) {
    struct county *county=&game->market->county;
    struct crop *crop;
    struct crop_year *past;
    if (good_table[good].is_crop) {
        crop=crop_for_good(game->crops,good);
        if (crop==NULL) { return 0; }
        for (past=crop->history;past!=NULL&&ago>0;past=past->next_year) { ago--; }
        return past!=NULL?past->price:0;
    }
    return ago<county->past_count?county->past_price[ago][good]:0;
}

/* the season the news about next harvest's weather gets out: 0 to 3, or 4 when nobody knows until the harvest */
int news_season(int year) { return (year*7+year/3+freight.rail_name+exchange.steel_name*2+exchange.oil_name)%5; }
int weather_known(struct game* game) { return life.season>=news_season(game->year); }

/* dollars a load for next harvest. It's the best guess from the last few years, and the weather once that gets out */
int futures_price(struct game* game,int good) {
    int now=spot_price(game,good),last=past_spot(game,good,1),n,past,sum=0,count=0,guess;
    if (now<=0) { return 0; }
    if (last<=0) { last=now; }
    for (n=0;n<5;n++) { past=past_spot(game,good,n);if (past>0) { sum+=past;count++; } }
    if (good_table[good].is_crop) {
        guess=now*100+(now-last)*20;
        if (weather_known(game)) { guess-=now*(game->market->next_weather-100)*28/100; }
    } else {
        guess=now*100+(count>0?sum*100/count-now*100:0)*fut_revert[good]/100;
    }
    if (game->year<FUTURESYEAR) { guess=guess*(100-FUTSOON)/100; }
    return bigger((guess+50)/100,1);
}

/* can this good be traded ahead yet? Merchants make deals for crops before the Board of Trade opens */
int future_open(struct game* game,int good) {
    if (spot_price(game,good)<=0) { return 0; }
    return good_table[good].is_crop?(game->year<FUTURESYEAR||game->year>=fut_first[good]):game->year>=fut_first[good];
}

/* dollars a load you have to put up. Everything but crops jumps around a lot more */
int margin_a_load(int good,int price) { return bigger(price*(good_table[good].is_crop?25:60)/100,1); }

/* the trade you have in a good for next harvest, or -1 */
int find_future(int good) {
    int n;
    for (n=0;n<FUTURES;n++) { if (exchange.fut_good[n]==good&&good!=NOGOOD) { return n; } }
    return -1;
}

/* loads you're in for: more than 0 when you bought, less when you sold */
int future_loads(int good) {
    int spot=find_future(good);
    return spot<0?0:exchange.fut_loads[spot];
}

int futures_loads() {
    int n,loads=0;
    for (n=0;n<FUTURES;n++) { if (exchange.fut_good[n]!=NOGOOD) { loads+=abs_val(exchange.fut_loads[n]); } }
    return loads;
}

/* dollars you've put up */
int margins_held() {
    int n,sum=0;
    for (n=0;n<FUTURES;n++) { if (exchange.fut_good[n]!=NOGOOD) { sum+=exchange.fut_margin[n]; } }
    return sum;
}

/* what a trade has made (or lost) at a price */
int future_gain(int spot,int price) {
    return (price-exchange.fut_price[spot])*exchange.fut_loads[spot];
}

/* the broker takes a dollar for every 100 dollars of goods */
int future_fee(int price,int loads) { return (price*loads+50)/100; }

/* gives back part of a trade's margin along with what those loads made */
int future_out(struct game* game,int spot,int loads,int price) {
    int held=abs_val(exchange.fut_loads[spot]),sign=exchange.fut_loads[spot]<0?-1:1;
    int margin=exchange.fut_margin[spot]*loads/held,gain=(price-exchange.fut_price[spot])*loads*sign;
    game->money+=margin+gain;
    exchange.futures_made+=gain;
    year_exchange_add(gain);
    exchange.fut_margin[spot]-=margin;
    exchange.fut_loads[spot]-=loads*sign;
    if (exchange.fut_loads[spot]==0) { exchange.fut_good[spot]=NOGOOD;exchange.fut_margin[spot]=0; }
    return gain;
}

/* loads more than 0 buys and less than 0 sells. Going the other way closes what you have first. Returns NULL when it
worked and why not when it didn't */
const char* trade_future(struct game* game,int good,int loads) {
    int price=futures_price(game,good),spot=find_future(good),size=abs_val(loads),out=0,held,margin,fee,n,room;
    if (!future_open(game,good)) { return "Nobody trades that ahead yet."; }
    held=future_loads(good);
    if (held!=0&&(held<0)!=(loads<0)) { out=smaller(size,abs_val(held)); }
    size-=out;
    if (size>0&&loads>0&&game->year<FUTURESYEAR) { return "Merchants only buy ahead. You can buy once the Board of Trade opens in 1848."; }
    if (size>0&&game->year<FUTURESYEAR) {
        room=count_farms(game->farms)*2-futures_loads();
        if (size>room) { return "A merchant only takes 2 loads ahead for every farm you have."; }
    }
    if (size>0&&abs_val(held)-out+size>FUTMOST) { return "The Board won't let anybody trade more than 200 loads of one good."; }
    margin=margin_a_load(good,price)*size;fee=future_fee(price,size+out);
    if (size>0&&game->money<margin+fee) { return "Not enough money to put up the margin."; }
    if (size>0&&spot<0) {
        for (n=0;n<FUTURES&&spot<0;n++) { if (exchange.fut_good[n]==NOGOOD) { spot=n; } }
        if (spot<0) { return "You're already in too many trades. Close one first."; }
    }
    if (out>0) { future_out(game,spot,out,price); }
    if (size>0) {
        if (exchange.fut_good[spot]==NOGOOD) {
            exchange.fut_good[spot]=good;exchange.fut_loads[spot]=0;exchange.fut_margin[spot]=0;exchange.fut_price[spot]=price;
        }
        /* two trades at different prices turn into one at the price in between */
        held=abs_val(exchange.fut_loads[spot]);
        exchange.fut_price[spot]=(exchange.fut_price[spot]*held+price*size+(loads>0?held+size-1:0))/(held+size);
        exchange.fut_loads[spot]+=(loads<0)?-size:size;
        exchange.fut_margin[spot]+=margin;
        exchange.fut_year[spot]=game->year+1;
        game->money-=margin;
    }
    game->money-=fee;
    year_exchange_add(-fee);exchange.futures_made-=fee;
    if (fee>0) { town_pay(JOBSHOPKEEPERS,fee); }
    return NULL;
}

/* at the harvest every trade for this year pays the difference */
void futures_settle(struct game* game) {
    char text[200];
    int n,gain,good,price,loads;
    for (n=0;n<FUTURES;n++) {
        good=exchange.fut_good[n];
        if (good==NOGOOD||exchange.fut_year[n]>game->year) { continue; }
        price=spot_price(game,good);
        if (price<=0) { price=exchange.fut_price[n]; }
        loads=exchange.fut_loads[n];
        text[0]='\0';
        text_add(text,tr(good_table[good].name));text_add(text," futures: ");
        text_add_int(text,abs_val(loads));text_add(text,(abs_val(loads)==1)?" load ":" loads ");
        text_add(text,(loads>0)?"bought at $":"sold at $");text_add_int(text,exchange.fut_price[n]);
        text_add(text,", the harvest went for $");text_add_int(text,price);
        gain=future_out(game,n,abs_val(loads),price);
        text_add(text,": ");text_add(text,(gain>=0)?"+$":"-$");text_add_int(text,abs_val(gain));
        history_add((gain>=0)?GREEN:RED,text);
        if (abs_val(gain)>=20) { add_news(game->market,text,"",""); }
    }
}

/* the Board of Trade opening, and the goods that get on it */
void futures_news(struct game* game) {
    char text[NEWSLEN];
    int good;
    if (game->year==FUTURESYEAR) { add_news(game->market,"The Board of Trade opened. You can buy and sell crops ahead now, from More at the farmhouse.","",""); }
    for (good=0;good<GOODCOUNT;good++) {
        if (fut_first[good]!=game->year||game->year==FUTURESYEAR||spot_price(game,good)<=0) { continue; }
        text[0]='\0';text_add(text,"The Board of Trade added ");text_add(text,tr(good_table[good].name));text_add(text,". You can trade it ahead now.");
        add_news(game->market,text,"","");
    }
}

/* how the whole market feels. Last year's prices going up makes people want more, so good years feed on themselves.
In a Monte Carlo that comes to about 2 crashes in a long game, and the whole market moving about 17% a year */
void market_mood(struct game* game,int index) {
    struct county *county=&game->market->county;
    int n,count=0,sum=0;
    for (n=0;n<STOCKCOUNT;n++) {
        if (!exchange.open[n]||index<2||exchange.past_price[n][index-2]<=0) { continue; }
        sum+=keep_between((exchange.past_price[n][index-1]-exchange.past_price[n][index-2])*100/exchange.past_price[n][index-2],-40,40);
        count++;
    }
    exchange.market=exchange.market*8/10+((count>0)?sum/count:0)*45/100+rand_range(-16,16);
    if (panic_year==game->year||county->bank.failed) { exchange.market-=35; }
    exchange.market=keep_between(exchange.market,MOODMIN,MOODMAX);
}

/* the year on the exchange, after the harvest */
void exchange_year(struct game* game) {
    int n,index=keep_between(game->year-1800,0,GAMEYEARS-1);
    futures_settle(game);
    futures_news(game);
    if (exchange.long_rate<=0) { exchange.long_rate=game->market->county.bank.rate; }
    exchange.long_rate=(exchange.long_rate*4+game->market->county.bank.rate)/5;
    market_mood(game,index);
    for (n=0;n<STOCKCOUNT;n++) { stock_year(game,n,index); }
    exchange_crash(game);
}

/* ─── buying and selling ────────────────────────────────────────── */

/* buys 10 shares. Returns 0 if you can't */
int buy_shares(struct game* game,int stock) {
    int cost=lot_dollars(stock),fee=broker_fee(lot_dollars(stock));
    if (!exchange.open[stock]||game->money<cost+fee) { return 0; }
    if (stock==STOCKBANK&&exchange.owned[stock]+LOTSHARES>BANKSHARES/2) { return 0; }
    game->money-=cost+fee;
    exchange.owned[stock]+=LOTSHARES;
    exchange.paid[stock]+=cost;
    /* the rich people in town sell you their shares in the bank. Everything else comes from back east */
    if (stock==STOCKBANK) { town_pay(JOBRICHFOLKS,cost); }
    if (fee>0) { town_pay(JOBSHOPKEEPERS,fee); }
    return 1;
}

int sell_shares(struct game* game,int stock) {
    int got=lot_dollars(stock),fee=broker_fee(lot_dollars(stock));
    if (exchange.owned[stock]<LOTSHARES) { return 0; }
    exchange.paid[stock]-=exchange.paid[stock]*LOTSHARES/exchange.owned[stock];
    exchange.owned[stock]-=LOTSHARES;
    game->money+=got-fee;
    if (stock==STOCKBANK) { town_pay(JOBRICHFOLKS,-got); }
    if (fee>0) { town_pay(JOBSHOPKEEPERS,fee); }
    return 1;
}

/* ─── what you're worth ─────────────────────────────────────────── */

#define WORTHPARTS 5

/* what came in, what went out and what you were worth every year, in dollars */
struct money_past { int in[GAMEYEARS],out[GAMEYEARS],worth[GAMEYEARS]; };
struct money_past money_past;

const char* worth_names[WORTHPARTS]={ "Cash","Farms at $50 each","Crops in the barn","Shares, bonds & margin","Mortgage" };
const unsigned int worth_colors[WORTHPARTS]={ GREEN,BROWN,YELLOW,CYAN,RED };

int worth_parts(struct game* game,int* parts) {
    struct crop *crop;
    int good,n,sum=0;
    parts[0]=game->money;parts[1]=50*count_farms(game->farms);parts[2]=0;
    for (crop=game->crops;crop!=NULL;crop=crop->next_crop) {
        good=good_for_crop(crop);
        if (good!=NOGOOD) { parts[2]+=part_of(barn.loads[good],crop->price,100); }
    }
    parts[3]=nation.bonds+shares_worth()+margins_held();parts[4]=-barn.debt;
    for (n=0;n<WORTHPARTS;n++) { sum+=parts[n]; }
    return sum;
}

/* ═══ the store ═════════════════════════════════════════════════════════ */

/*
The General Store. New things show up on its shelves as the years go by, and what shows up is different every game.
It's split up into aisles so everything fits on the screen.
*/

#define STOREROWS 30
#define STORELABELLEN 40
#define STORENOTELEN 120

/* new things showed up at the store this year. Tells you about all of them on one screen */
void stock_arrivals(struct game* game,int* ans) {
    struct event_info arrival;
    char text[EVENTTEXTLEN];
    int n,count=0,first=0,weevils_leaving=0;

    text[0]='\0';
    text_add(text,"The General Store just got in");
    for (n=0;n<ITEMCOUNT;n++) {
        if (game->items.in_stock[n]||game->items.arrive_year[n]==0||game->year<game->items.arrive_year[n]) { continue; }
        if (!item_ready(game->crops,game->farms,n)) { continue; } /* it waits until there's a crop or oil for it */
        game->items.in_stock[n]=1;
        if (n==ITEMPESTICIDE) { weevils_leaving=end_forever_effects(game->effects,EFFECTBUGS,rand_range(3,6)); }
        if (!items_table[n].per_farm&&game->items.owned[n]) { continue; } /* you already got one from a salesman */
        if (count==0) { first=n; }
        if (count<6) {
            text_add(text,(count==0)?" ":", ");
            text_add(text,items_table[n].name);text_add(text," ($");text_add_int(text,item_price(&game->items,n));text_add(text,")");
        }
        if (count==6) { text_add(text," and more"); }
        count++;
    }
    if (count==0&&!weevils_leaving) { return; }
    if (count==0) { text_add(text," more Pesticide");first=ITEMPESTICIDE; }
    text_add(text,". Stop by when you're buying farms.");
    if (weevils_leaving) { text_add(text," Rival farmers are going to buy Pesticide too, so the Boll Weevils will be gone in a few years."); }

    arrival.name="New at the General Store";
    arrival.icon=items_table[first].icon;
    arrival.color=items_table[first].color;
    arrival.weight=0;arrival.first_year=0;arrival.last_year=0;arrival.once=0;arrival.needs=NEEDNOTHING;
    arrival.happen=0;
    tell_event(&arrival,text,ans);
}

/* ─── drawing the store ─────────────────────────────────────────── */

void gui_store(const char* title,char labels[][STORELABELLEN],const char** abouts,const unsigned int* colors,int count,const char* note,const char* footer) {
    int n,x,y,width;

    if (!gfx_ready()) { return; }
    ui_screen(title,YELLOW);

    /* the sign out front, up next to the tabs if there's room */
    if (ui_tabs_end<SCREENW-UILEFT-180) {
        gfx_rect(SCREENW-UILEFT-170,TABY-2,170,32,ORANGE);
        gfx_rect_hatch(SCREENW-UILEFT-169,TABY-1,168,30,BROWN,4);
        gfx_draw_big_string(SCREENW-UILEFT-117,TABY+6,"OPEN",2,WHITE);
    }

    /* with lots of rows (like lots of farms) the buttons go in columns and there's no room to say anything about them */
    width=(count>10)?240:UIBUTTONW;
    for (n=0;n<count;n++) {
        x=UILEFT+(n/10)*250;
        y=UITOP+(n%10)*UIROW;
        add_button(x,y,width,UIBUTTONH,labels[n],n+1,0,0);
        if (count<=10&&abouts!=NULL) { gfx_draw_wrapped(UINOTEX,y+4,UINOTECHARS,abouts[n],colors[n]); }
    }

    if (note[0]!='\0') { gfx_draw_wrapped(UILEFT,UITOP+10*UIROW+8,92,note,GREEN); }
    gfx_draw_wrapped(UILEFT,UITOP+10*UIROW+36,92,footer,WHITE);
}

/* your money and what you own, along the bottom */
void store_footer(char* footer,struct game* game) {
    char owned[EVENTTEXTLEN-30];
    footer[0]='\0';
    text_add(footer,tr("Money"));text_add(footer,game->money<0?": -$":": $");text_add_int(footer,abs_val(game->money));
    owned_list(owned,sizeof(owned),&game->items,game->farms);
    text_add(footer,"\n");text_add(footer,tr("You own"));text_add(footer,": ");text_add(footer,owned);
}

/* shows a store screen in the terminal and the GUI. Row 1 is always Leave or Back. Returns what they picked */
int store_menu(struct game* game,const char* title,char labels[][STORELABELLEN],const char** abouts,const unsigned int* colors,int count,char* note,int* ans) {
    char footer[EVENTTEXTLEN+40];
    int n;
    store_footer(footer,game);

    say("\n=== ");say(title);say(" ===\n");
    if (note[0]!='\0') { say(note);say("\n"); }
    for (n=0;n<count;n++) {
        print_int(n+1);say("-");say(labels[n]);
        if (abouts!=NULL&&abouts[n][0]!='\0') { say(": ");say(abouts[n]); }
        say("\n");
    }
    say(footer);say("\n");

    gui_basic_utils(game->money,game->year);
    gui_store(title,labels,abouts,colors,count,note,footer);
    wait_for_pick("What do: ",count,ans);
    note[0]='\0'; /* they've seen it */
    return *ans;
}

/* for things that go on one farm. Returns NULL if they went back */
struct farm* pick_farm(struct game* game,int item,char* note,int* ans) {
    char labels[STOREROWS][STORELABELLEN];char title[STORELABELLEN+20];
    struct farm *row_farms[STOREROWS],*farm_iter;
    int count=1;

    copy_string(labels[0],"Back");
    for (farm_iter=game->farms;farm_iter!=NULL&&count<STOREROWS;farm_iter=farm_iter->next_farm) {
        if (farm_has(farm_iter,item)||(item==ITEMDERRICK&&!farm_iter->has_oil)) { continue; }
        labels[count][0]='\0';
        say_farm(labels[count],farm_iter);
        if (effect_active(game->effects,EFFECTNOWATER,farm_iter->name)) { text_add(labels[count]," (no water!)"); }
        row_farms[count++]=farm_iter;
    }
    title[0]='\0';
    text_add(title,"Where does the ");text_add(title,items_table[item].name);text_add(title," go?");
    count=store_menu(game,title,labels,NULL,NULL,count,note,ans);
    return (count==1)?NULL:row_farms[count-1];
}

/* ─── the makers ──────────────────────────────────────────────── */

#define MAKERROW 80   /* the maker rows go farther apart so there's room for what's in the machine */
#define MAKERTEXT 300

void gui_maker_menu(const char* title,char labels[][STORELABELLEN],char abouts[][MAKERTEXT],char parts[][MAKERTEXT],const char* note,const char* footer) {
    int n,y;
    if (!gfx_ready()) { return; }
    ui_screen(title,YELLOW);
    add_button(UILEFT,UITOP,UIBUTTONW,UIBUTTONH,labels[0],1,0,0);
    for (n=0;n<MAKERCOUNT;n++) {
        y=UITOP+UIROW+n*MAKERROW;
        add_button(UILEFT,y,UIBUTTONW,UIBUTTONH,labels[n+1],n+2,0,0);
        y=gfx_draw_wrapped(UINOTEX,y+4,UINOTECHARS,abouts[n+1],maker_colors[n])+14;
        gfx_draw_wrapped(UINOTEX,y,UINOTECHARS,parts[n+1],GRAY);
    }
    if (note[0]!='\0') { gfx_draw_wrapped(UILEFT,UITOP+10*UIROW+8,92,note,GREEN); }
    gfx_draw_wrapped(UILEFT,UITOP+10*UIROW+36,92,footer,WHITE);
}

/* who you buy a machine from. Every maker shows its price, what it builds with and what's in the price.
Returns the maker, or NOMAKER if they went back */
int maker_menu(struct game* game,int item,char* note,int* ans) {
    char labels[MAKERCOUNT+1][STORELABELLEN],abouts[MAKERCOUNT+1][MAKERTEXT],parts[MAKERCOUNT+1][MAKERTEXT];
    char title[STORELABELLEN+40],footer[EVENTTEXTLEN+40];
    int n;

    copy_string(labels[0],"Back");abouts[0][0]='\0';parts[0][0]='\0';
    for (n=0;n<MAKERCOUNT;n++) {
        labels[n+1][0]='\0';
        text_add(labels[n+1],maker_name(&game->items,n));text_add(labels[n+1]," $");text_add_int(labels[n+1],maker_price(&game->items,item,n));
        maker_summary(abouts[n+1],&game->items,n);
        maker_breakdown(parts[n+1],&game->items,item,n);
    }
    title[0]='\0';text_add(title,tr("Who should make the"));text_add(title," ");text_add(title,tr(items_table[item].name));text_add(title,"?");
    store_footer(footer,game);

    say("\n=== ");say(title);say(" ===\n");
    if (note[0]!='\0') { say(note);say("\n"); }
    say("1-");say(labels[0]);say("\n");
    for (n=1;n<=MAKERCOUNT;n++) {
        print_int(n+1);say("-");say(labels[n]);say(": ");say(abouts[n]);say(". ");say(parts[n]);say("\n");
    }
    say(footer);say("\n");

    gui_basic_utils(game->money,game->year);
    gui_maker_menu(title,labels,abouts,parts,note,footer);
    wait_for_pick("What do: ",MAKERCOUNT+1,ans);
    note[0]='\0';
    return (*ans==1)?NOMAKER:*ans-2;
}

void print_makers(struct items* items) {
    char text[MAKERTEXT];
    int n,i;
    say("\nWho makes the machines\n");
    for (n=0;n<MAKERCOUNT;n++) {
        say(maker_name(items,n));say(": ");maker_summary(text,items,n);say(text);say(". ");
        say(tr("Sold"));say(" ");print_int(items->sold[n]/10);say(", ");say(tr("broke"));say(" ");print_int(items->broke[n]/10);say(" ");say(tr("this year"));say(".\n   ");
        say(way_of(items,n)->about);say("\n");
    }
    print_column("Year",6);
    for (n=0;n<MAKERCOUNT;n++) { print_column(maker_name(items,n),22); }
    say("\n");
    for (i=items->past_count-1;i>=0;i--) {
        text[0]='\0';text_add_int(text,items->past_year[i]);print_raw_column(text,6);
        for (n=0;n<MAKERCOUNT;n++) { text[0]='\0';text_add_int(text,items->past_rep[i*MAKERCOUNT+n]);print_raw_column(text,22); }
        say("\n");
    }
    say(makers_about);say("\n");
}

void gui_makers(struct items* items) {
    int values[MAKERCOUNT*MAKERYEARS];
    unsigned int colors[MAKERCOUNT];
    char text[MAKERTEXT];
    int n,i,count=items->past_count,x,y;

    ui_screen("Who Makes the Machines",YELLOW);
    add_button(UILEFT,UITOP,UIBUTTONW,UIBUTTONH,"Back",1,0,0);
    for (n=0;n<MAKERCOUNT;n++) {
        colors[n]=maker_colors[n];
        for (i=0;i<count;i++) { values[n*count+i]=items->past_rep[(count-1-i)*MAKERCOUNT+n]; }
    }
    gui_line_graph(values,MAKERCOUNT,count,colors,"Every maker's reputation","",(count>0)?items->past_year[count-1]:0);
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    for (n=0;n<MAKERCOUNT;n++) {
        /* a name that doesn't fit goes on the next line */
        if (x+20+8*(int)my_strlen(maker_name(items,n))>SCREENW-8) { x=GRAPHLEFT;y+=16; }
        x=legend_item(x,y,maker_colors[n],maker_name(items,n));
    }
    gfx_draw_wrapped(GRAPHLEFT,y+20,52,makers_about,GRAY);
    /* the makers down the left, one after another since the names and ways are different lengths every game */
    y=UITOP+UIROW+4;
    for (n=0;n<MAKERCOUNT;n++) {
        y=gfx_draw_wrapped(UILEFT,y,34,maker_name(items,n),maker_colors[n]);
        maker_summary(text,items,n);
        y=gfx_draw_wrapped(UILEFT,y+4,34,text,WHITE);
        y=gfx_draw_wrapped(UILEFT,y+2,34,way_of(items,n)->about,GRAY);
        text[0]='\0';text_add(text,tr("Sold"));text_add(text," ");text_add_int(text,items->sold[n]/10);text_add(text,", ");
        text_add(text,tr("broke"));text_add(text," ");text_add_int(text,items->broke[n]/10);text_add(text," ");text_add(text,tr("this year"));
        y=gfx_draw_wrapped(UILEFT,y+2,34,text,GRAY)+16;
    }
}

/* every maker's reputation over the years */
void makers_screen(struct game* game,int* ans) {
    print_makers(&game->items);
    say("1-Back\n");
    gui_basic_utils(game->money,game->year);
    if (gfx_ready()) { gui_makers(&game->items); }
    wait_for_pick("What do: ",1,ans);
}

/* After the harvest every machine you own might break, more often when it's made of cheap stuff. Its maker hears
about it */
void tools_wear(struct game* game) {
    char text[HISTORYLEN*3];
    struct items *items=&game->items;
    int item,maker;
    for (item=0;item<ITEMCOUNT;item++) {
        if (!items->owned[item]||recipe_of(item)<0||rand_range(1,100)>grade_breaks[items->made_grade[item]]) { continue; }
        items->owned[item]=0;
        maker=items->made_by[item];
        text[0]='\0';text_add(text,tr("Your"));text_add(text," ");text_add(text,tr(items_table[item].name));text_add(text," ");
        if (maker!=NOMAKER) {
            text_add(text,tr("from"));text_add(text," ");text_add(text,maker_name(items,maker));text_add(text," ");
            items->broke[maker]+=10;
            items->rep[maker]=bigger(items->rep[maker]-way_of(items,maker)->tattle,0); /* you tell everybody */
        }
        text_add(text,tr("broke for good."));
        history_add(RED,text);
        add_news(game->market,text,"","");
        items->made_by[item]=NOMAKER;
    }
}

void buy_item(struct game* game,int item,char* note,int* ans) {
    char history_text[HISTORYLEN+40];
    struct farm *farm=NULL;
    int price=item_price(&game->items,item),was_dry,maker=NOMAKER;

    note[0]='\0';
    if (recipe_of(item)>=0) {
        maker=maker_menu(game,item,note,ans);
        if (maker==NOMAKER) { return; }
        price=maker_price(&game->items,item,maker);
    }
    if (game->money<price) {
        text_add(note,"You can't afford the ");text_add(note,items_table[item].name);text_add(note,". The shopkeeper is giving you a look.");
        return;
    }
    if (items_table[item].per_farm) {
        farm=pick_farm(game,item,note,ans);
        if (farm==NULL) { return; }
    }
    was_dry=(farm!=NULL)&&effect_active(game->effects,EFFECTNOWATER,farm->name);
    game->money-=price;book_rest("Tools and buildings");
    if (maker==NOMAKER) {
        town_pay(JOBSHOPKEEPERS,price/4); /* the shopkeeper's cut. The rest goes back east to whoever made it */
    } else {
        maker_sell(&game->items,item,maker);
    }
    game->effects=give_item(&game->items,farm,item,game->effects);
    text_add(note,"You bought the ");text_add(note,items_table[item].name);text_add(note," for $");text_add_int(note,price);text_add(note,"!");
    if (item==ITEMREAPER||item==ITEMTRACTOR) {
        text_add(note," Jobs per farm now ");text_add_int(note,hands_a_farm(&game->items));
        text_add(note,". Work ");text_add_int(note,forecast_work(&game->items,count_farms(game->farms),game->year+1,0));
        text_add(note,"%.");
    }
    if (farm!=NULL) { text_add(note," It's on ");say_farm(note,farm);text_add(note,"."); }
    /* "Bought Mule $40" or "Bought Aqueduct $90, Farm B" */
    history_text[0]='\0';
    text_add(history_text,tr("Bought"));text_add(history_text," ");text_add(history_text,tr(items_table[item].name));
    text_add(history_text," $");text_add_int(history_text,price);
    if (farm!=NULL) { text_add(history_text,", ");text_add(history_text,tr("Farm"));text_add(history_text," ");text_add_char(history_text,farm->name); }
    if (maker!=NOMAKER) { text_add(history_text,", ");text_add(history_text,maker_name(&game->items,maker)); }
    history_add(GOLD,history_text);
    if (item==ITEMAQUEDUCT&&was_dry) { text_add(note," Water is flowing again."); }
}

/* one aisle of the store. Stays in the aisle until they go back */
void store_aisle(struct game* game,int aisle,char* note,int* ans) {
    char labels[STOREROWS][STORELABELLEN];
    const char* abouts[STOREROWS];
    unsigned int colors[STOREROWS];
    int row_items[STOREROWS];
    int n,count,pick;

    while (1) {
        count=1;
        copy_string(labels[0],"Back");abouts[0]="";colors[0]=WHITE;
        for (n=0;n<ITEMCOUNT;n++) {
            if (items_table[n].aisle!=aisle||!item_for_sale(&game->items,game->crops,game->farms,n)) { continue; }
            labels[count][0]='\0';
            text_add(labels[count],items_table[n].name);text_add(labels[count],(recipe_of(n)>=0)?" from $":" $");text_add_int(labels[count],item_price(&game->items,n));
            abouts[count]=items_table[n].about;
            colors[count]=(game->money>=item_price(&game->items,n))?WHITE:GRAY;
            row_items[count++]=n;
        }
        if (count==1) {
            if (note[0]=='\0') { text_add(note,"There's nothing left in this aisle. The shopkeeper says to check back next year."); }
            return;
        }
        if (aisle==AISLETOOLS) {
            copy_string(labels[count],"Who Makes the Machines");abouts[count]="Every maker's reputation and what they build with";colors[count]=GREEN;
            row_items[count++]=NOMAKER;
        }
        pick=store_menu(game,aisle_names[aisle],labels,abouts,colors,count,note,ans);
        if (pick==1) { return; }
        if (row_items[pick-1]==NOMAKER) { makers_screen(game,ans);continue; }
        buy_item(game,row_items[pick-1],note,ans);
    }
}

void general_store(struct game* game,int* ans) {
    char labels[AISLECOUNT+1][STORELABELLEN];
    char about_text[AISLECOUNT+1][60];
    const char* abouts[AISLECOUNT+1];
    unsigned int colors[AISLECOUNT+1];
    char note[STORENOTELEN];
    int aisle,n,for_sale,pick;

    note[0]='\0';
    while (1) {
        copy_string(labels[0],"Leave the Store");abouts[0]="";colors[0]=WHITE;
        for (aisle=0;aisle<AISLECOUNT;aisle++) {
            for_sale=0;
            for (n=0;n<ITEMCOUNT;n++) {
                if (items_table[n].aisle==aisle&&item_for_sale(&game->items,game->crops,game->farms,n)) { for_sale++; }
            }
            copy_string(labels[aisle+1],(char*)aisle_names[aisle]);
            about_text[aisle+1][0]='\0';
            if (for_sale==0) {
                text_add(about_text[aisle+1],"Nothing for sale right now");
            } else {
                text_add_int(about_text[aisle+1],for_sale);text_add(about_text[aisle+1]," ");text_add(about_text[aisle+1],tr((for_sale==1)?"thing for sale":"things for sale"));
            }
            abouts[aisle+1]=about_text[aisle+1];
            colors[aisle+1]=(for_sale>0)?GREEN:GRAY;
        }
        pick=store_menu(game,"General Store",labels,abouts,colors,AISLECOUNT+1,note,ans);
        if (pick==1) { return; }
        store_aisle(game,pick-2,note,ans);
    }
}

#endif
