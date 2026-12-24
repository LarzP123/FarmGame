#ifndef SHIPPING
#define SHIPPING

#include "labor.c"

/*
The shipping year. freight.c has the routes, the teams and what they cost. This has what happens every year:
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

/* paid to somebody in town */
int ship_spend(struct game* game,const char* name,int amount,int job) {
    if (game->money<amount) { return 0; }
    game->money-=amount;
    year_cost_add(name,amount);
    town_pay(job,amount);
    return 1;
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
const char* barn_animal() { return freight.horses?"horse":"dog"; }

int animal_team() { return freight.team<=TEAMMULES; }

int river_route_open(int year) { return route_open(ROUTEFLATBOAT,year)||route_open(ROUTESTEAMBOAT,year); }

/* "$12." */
void text_money(char* text,const char* before,int amount) {
    text_add(text,tr(before));text_add_int(text,amount);text_add(text,".");
}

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
    text_money(text,"It'll pay you $",pay);text_add(text," ");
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
            if (ship_ask(info,text,"Buy horses","Make do with oxen",ans)!=1||!ship_spend(game,"Horses",amount,JOBFARMHANDS)) { freight.team=TEAMOXEN; } else { freight.horses=2; }
            break;
        }
        case SHIPWHEEL: {
            amount=bigger(town_dollars(2),1);
            text_add(text,tr("A wagon wheel broke on the way to the landing. The wheelwright wants $"));text_add_int(text,amount);text_add(text,". ");
            text_add(text,tr("Or you can tie it up with rope and go slow."));
            if (ship_ask(info,text,"Pay the wheelwright","Rope it up",ans)!=1||!ship_spend(game,"Wheelwright",amount,JOBBLACKSMITHS)) { freight.team_extra+=30; }
            break;
        }
        case SHIPTOLLROAD: {
            amount=bigger(town_dollars(1),1);
            text_add(text,tr("A company built a plank road to the landing. It's smooth and quick, and the toll is $"));text_add_int(text,amount);
            text_add(text,tr(" this year. The old road is mud up to the axles."));
            if (ship_ask(info,text,"Pay the toll","Take the mud road",ans)==1&&ship_spend(game,"Toll road",amount,JOBSHOPKEEPERS)) { freight.team_extra-=20; }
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
            if (ship_ask(info,text,"Join the Grange","Not interested",ans)==1&&ship_spend(game,"Grange dues",amount,JOBSHOPKEEPERS)) { freight.grange=1; }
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
            if (ship_ask(info,text,"Pay him","Tell him to get a mule",ans)==1) { ship_spend(game,"Neighbor's fence",amount,JOBFARMHANDS); }
            break;
        }
        case SHIPBREAKDOWN: {
            amount=bigger(town_dollars(3),1);
            text_add(text,tr("Your"));text_add(text," ");text_add(text,tr(team_table[freight.team].name));text_add(text," ");
            text_add(text,tr("broke down. The blacksmith can fix it for $"));text_add_int(text,amount);text_add(text,". ");
            text_add(text,freight.horses>=2?"Or your horses can do the hauling this year.":"Or you can borrow a neighbor's oxen this year.");
            if (ship_ask(info,text,"Fix it",freight.horses>=2?"Use the horses":"Borrow oxen",ans)!=1||!ship_spend(game,"Repairs",amount,JOBBLACKSMITHS)) { freight.team_extra+=freight.horses>=2?20:50; }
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
            if (ship_ask(info,text,"Pay the animal doctor","Let it rest",ans)!=1||!ship_spend(game,"Animal doctor",amount,JOBSHOPKEEPERS)) {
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
            if (ship_ask(info,text,"Buy the motor wagon","Keep the team",ans)==1&&ship_spend(game,"Motor Wagon",amount,JOBBLACKSMITHS)) {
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
            if (!ship_spend(game,"Flat tire",amount,JOBBLACKSMITHS)) { freight.team_extra+=20; }
            ship_tell(info,text,ans);
            break;
        }
        case SHIPSPEEDTRAP: {
            amount=bigger(town_dollars(1),1);
            text_add(text,tr("The constable in the next town hid behind a billboard and fined you for going 15 miles an hour. $"));text_add_int(text,amount);text_add(text,".");
            if (!ship_spend(game,"Speeding fine",amount,JOBRICHFOLKS)) { freight.team_extra+=20; }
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
    text_add(text," ");text_money(text,"You lost $",lost);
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
    if (ship_ask(info,text,"Hire a lawyer","Let it go",ans)!=1||!ship_spend(game,"Lawyer",amount,JOBSHOPKEEPERS)) { cargo_lose(game,route,5); }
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
    if (team_price(team)&&!ship_spend(game,team_table[team].name,team_price(team),(team>=TEAMSTEAM)?JOBBLACKSMITHS:JOBFARMHANDS)) { return 0; }
    if (team==TEAMHORSES) { freight.horses=bigger(freight.horses,2); }
    freight.team=team;
    return 1;
}

#endif
