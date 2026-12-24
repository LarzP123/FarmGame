#ifndef FREIGHT
#define FREIGHT

#include "economy.c"

/*
How a harvest gets to the city, and what that costs. Everything here is in hundredths of a dollar for one farm's harvest,
at 1800 prices, so it can be next to the price of a crop.
- Routes: a wagon road back east, flatboats down the river to New Orleans, steamboats, the canal to Lake Erie, and the
  railroad. Each one opens in its own year, a little different every game, and some years a route is shut.
- Part of what a route costs is fuel or feed: corn for horses and mules, timber, coal, and gasoline at the very end.
  That part goes up and down with what those cost in town.
- Your team hauls the harvest to the landing, or all the way back east on the wagon road: horses, oxen, mules, a steam
  wagon or a motor wagon. Steam and motor wagons get better every year after they come out.
- A crop sells for the most it can: the town price, or the city price after the freight and whatever spoils on the way.
- Merchants ship things in and out of town past a price band. The band is as wide as freight makes it: 180% and 60% of
  the price back east in 1800, and narrower as the cheapest way gets cheaper.
shipping.c runs the year and the events, and shipscreen.c has the Shipping screens.
*/

#define FREIGHTYEARS GAMEYEARS
#define ROUTES 5
#define ROUTEWAGON 0
#define ROUTEFLATBOAT 1
#define ROUTESTEAMBOAT 2
#define ROUTECANAL 3
#define ROUTERAIL 4
#define NOROUTE -1
#define SHIPBEST 0          /* freight.how: the best way for every crop */
#define SHIPTOWN 1          /* sell it all in town */
#define SHIPROUTE 2         /* 2 and up: always this route, when it beats the town price */
#define TEAMS 5
#define HORSEMOST 12
#define TEAMHORSES 0
#define TEAMOXEN 1
#define TEAMMULES 2
#define TEAMSTEAM 3
#define TEAMMOTOR 4
#define PROPANEODDS 3 /* out of 1000 games, how many have a jug that starts hissing */
#define FUELS 4
#define FUELCORN 0
#define FUELTIMBER 1
#define FUELCOAL 2
#define FUELGAS 3
#define FUELBOAT 4          /* a route whose fuel is timber before the woods run out and coal after */
#define ROADTOLLS 500       /* inns and tolls on the wagon road */
#define ROADHAULS 9         /* the wagon road back east is this many hauls to the landing */
#define REFCOST 1850        /* the cheapest way in 1800: a flatboat and the haul to the river */
#define BANDIN 80
#define BANDOUT 40
#define BANDLOW 40          /* the band never gets narrower than 40% of 1800's, or wider than 125% */
#define BANDHIGH 125
#define RAILNAMES 12
#define MOTORNAMES 6
#define SPOILCROPS 10
#define CITYDEPTH 4         /* percent less the city pays for every harvest of the same crop you already shipped this year */

struct route_info {
    const char* name;
    int cost;          /* in 1800, before fuel */
    int fuel_pct;      /* how much of that is fuel or feed */
    int fuel;
    int weeks;         /* on the way */
    int risk;          /* tenths of a percent of the harvest lost on the way, in a normal year */
    unsigned int color;
};

const struct route_info route_table[ROUTES]={
    { "Wagon road",ROADTOLLS,0,FUELCORN,5,10,BROWN },
    { "Flatboat",1500,40,FUELTIMBER,8,60,ORANGE },
    { "Steamboat",1300,40,FUELBOAT,2,15,WHITE },
    { "Canal",700,25,FUELCORN,3,10,CYAN },
    { "Railroad",600,30,FUELBOAT,1,5,YELLOW }
};

struct team_info {
    const char* name;
    int haul;          /* to the landing, in 1800 */
    int fuel_pct;
    int fuel;
    int weeks;         /* slower than horses */
    int price;         /* dollars at 1800 prices */
    int start;         /* percent of the haul in the first year it's sold. Steam and motor wagons get better */
    int better;        /* percent less every year after that */
    const char* about;
};

const struct team_info team_table[TEAMS]={
    { "Horses",350,60,FUELCORN,0,8,100,0,"Quick and steady. They eat a lot of corn." },
    { "Oxen",280,60,FUELCORN,1,6,100,0,"Cheap to feed, slow as molasses. A week longer on the way." },
    { "Mules",320,60,FUELCORN,0,10,100,0,"Stubborn, but they don't get sick or stolen as much." },
    { "Steam Wagon",320,60,FUELCOAL,0,60,120,3,"Burns coal and scares the neighbors. Gets better every year." },
    { "Motor Wagon",300,50,FUELGAS,0,90,150,8,"Runs on gasoline and breaks down a lot. Gets better fast." }
};

const char* fuel_names[FUELS]={ "Corn","Timber","Coal","Gasoline" };

/* tenths of a percent of a harvest that spoils every week on the way, for the crops in crop order */
const int spoil_rates[SPOILCROPS]={ 5,5,50,20,5,120,2,10,30,5 };

const char* rail_first[RAILNAMES]={ "Great Muskrat","Prairie Molasses","Thunder Bucket","Pickle Junction","Great Lakes Gravy","Big Turnip",
    "Hog Valley","Grand Doodle","Upper Sassafras","Fiddlesticks","Pumpkin Ridge","Mighty Walrus" };
const char* rail_last[RAILNAMES]={ "and Western","Line","and Gulf","Air Line","and Southern","Short Line","Express","and Pacific",
    "Railway","Central","and Northern","Fast Freight" };
const char* motor_names[MOTORNAMES]={ "Puttering Brothers","Zephyr Horseless Carriage","Dingle and Sons","Clatterbuck","Wheezy Motor","Sputter-Kelley" };

struct freight {
    int how;               /* SHIPBEST, SHIPTOWN, or SHIPROUTE and a route */
    int team;
    int horses;            /* how many you own. Two of them pull the wagon, when that's your team */
    int grange;            /* 1 once you've joined. Your railroad freight costs 15% less */
    int road_year;         /* the National Road gets here */
    int erie_year;         /* the Erie Canal opens in New York. 0 if it never does */
    int canal_vote;        /* your state votes to build a canal. 0 if it doesn't */
    int canal_year;        /* and it opens */
    int canal_gone;        /* the year the railroad bought the canal and shut it */
    int steam_year;        /* steamboats on your river */
    int coal_year;         /* the woods by the river run out, so steamboats and trains burn coal */
    int flat_last;         /* the last year anybody builds a flatboat */
    int rail_year;         /* the railroad gets here */
    int rail2_year;        /* a second one, and a rate war. 0 if not */
    int trust_year;        /* the railroads join up and charge more. 0 if not */
    int granger_year;      /* your state limits what railroads charge. 0 if not */
    int icc_year;          /* so does Congress */
    int reefer_year;       /* refrigerator cars */
    int steamwagon_year;
    int motor_year;
    int paved_year;        /* the roads get paved for motor wagons */
    int markup;            /* percent of its costs the railroad charges */
    int rail_name;         /* rail_first and rail_last, picked once */
    int rail2_name;
    int motor_name;
    int river_closed;      /* the river is shut through this year */
    int canal_closed;      /* the canal is shut through this year */
    int gas;               /* percent of normal for gasoline */
    int epizootic;         /* the year the horses all got sick */
    int fuel[FUELS];       /* this year's fuel and feed in percent of normal */
    int extra[ROUTES];     /* percent more a route costs this year, from low water and snow */
    int team_extra;        /* percent more your team costs this year */
    int delay;             /* weeks late this year */
    int shipped[ROUTES];   /* dollars of harvest that went this way this year */
    int lost;              /* dollars of it lost on the way */
    int past_cost[ROUTES][FREIGHTYEARS]; /* what it cost, 0 when it wasn't running */
    int past_band[FREIGHTYEARS];         /* the merchants' band in percent of 1800's */
};

struct freight freight;

int sold_by=NOROUTE; /* how the last crop_sale went: a route, or NOROUTE for in town */

/* ─── when things open ──────────────────────────────────────────── */

int river_open(int year) { return freight.river_closed<year; }

int route_open(int route,int year) {
    switch (route) {
        case ROUTEFLATBOAT: { return year<=freight.flat_last&&river_open(year); }
        case ROUTESTEAMBOAT: { return year>=freight.steam_year&&river_open(year); }
        case ROUTECANAL: {
            if (freight.canal_year==0||freight.erie_year==0) { return 0; }
            if (freight.canal_gone>0&&year>=freight.canal_gone) { return 0; }
            return year>=freight.canal_year&&year>=freight.erie_year&&freight.canal_closed<year;
        }
        case ROUTERAIL: { return freight.rail_year>0&&year>=freight.rail_year; }
        default: { return 1; }
    }
}

/* the railroad is being built through the county, and hiring every hand it can */
int railroad_building(int year) {
    return freight.rail_year>0&&year>=freight.rail_year-3&&year<freight.rail_year+20;
}

/* a steam or motor wagon is for sale */
int team_for_sale(int team,int year) {
    if (team==TEAMSTEAM) { return year>=freight.steamwagon_year; }
    if (team==TEAMMOTOR) { return year>=freight.motor_year; }
    return 1;
}

/* ─── what things cost ──────────────────────────────────────────── */

/* steamboats and trains burn timber until the woods by the river run out */
int route_fuel(int route,int year) {
    if (route_table[route].fuel==FUELBOAT) { return (year>=freight.coal_year)?FUELCOAL:FUELTIMBER; }
    return route_table[route].fuel;
}

/* the part that isn't fuel, plus the fuel at this year's price */
int with_fuel(int cost,int fuel_pct,int fuel) {
    return part_of(cost,100-fuel_pct,100)+part_of(part_of(cost,fuel_pct,100),freight.fuel[fuel],100);
}

/* a route before fuel, at 1800 prices. Steamboats and railroads get cheaper as they get bigger */
int route_base(int route,int year) {
    int cost=route_table[route].cost,years;
    if (route==ROUTESTEAMBOAT) {
        years=keep_between(year-freight.steam_year,0,30);
        cost-=500*years/30;
    }
    if (route==ROUTERAIL) {
        years=keep_between(year-freight.rail_year,0,40);
        cost=(cost-250*years/40)*freight.markup/100;
    }
    return cost;
}

/* percent of its first year's haul a steam or motor wagon needs by now */
int team_efficiency(int team,int year) {
    const struct team_info *info=&team_table[team];
    int first=(team==TEAMSTEAM)?freight.steamwagon_year:freight.motor_year;
    if (info->better==0) { return 100; }
    return bigger(info->start-info->better*bigger(year-first,0),60);
}

/* the car that runs on propane. propane.c has how it goes */
struct propane_car { int step,when,skill,tries,works,kits; };
struct propane_car propane;

/* your team hauling one harvest to the landing */
int team_haul(int team,int year) {
    const struct team_info *info=&team_table[team];
    int cost=with_fuel(info->haul,info->fuel_pct,info->fuel);
    if (team==TEAMMOTOR&&propane.works) { cost-=part_of(cost,info->fuel_pct/2,100); }
    cost=cost*team_efficiency(team,year)/100;
    return part_of(cost,100+freight.team_extra,100);
}

/* the same with horses at 1800 prices, which is what merchants count on */
int standard_haul() { return team_table[TEAMHORSES].haul; }

/* what you pay to ship one harvest a way, haul and all */
int route_cost(int route,int year) {
    int cost;
    if (route==ROUTEWAGON) {
        cost=ROADTOLLS+ROADHAULS*team_haul(freight.team,year);
        if (year>=freight.road_year) { cost=cost*3/4; }
        if (freight.paved_year>0&&year>=freight.paved_year) { cost=cost*3/4; }
    } else {
        cost=with_fuel(route_base(route,year),route_table[route].fuel_pct,route_fuel(route,year));
        if (route==ROUTERAIL&&freight.grange) { cost=cost*85/100; }
        cost+=team_haul(freight.team,year);
    }
    return part_of(part_of(cost,100+freight.extra[route],100),home_freight(),100);
}

/* what merchants pay: horses, no Grange, fuel at its normal price */
int merchant_cost(int route,int year) {
    int cost;
    if (route==ROUTEWAGON) {
        cost=ROADTOLLS+ROADHAULS*standard_haul();
        if (year>=freight.road_year) { cost=cost*3/4; }
        if (freight.paved_year>0&&year>=freight.paved_year) { cost=cost*3/4; }
        return part_of(cost,home_freight(),100);
    }
    return part_of(route_base(route,year)+standard_haul(),home_freight(),100);
}

int cheapest_route(int year) {
    int route,best=merchant_cost(ROUTEWAGON,year);
    for (route=1;route<ROUTES;route++) {
        if (route_open(route,year)) { best=smaller(best,merchant_cost(route,year)); }
    }
    return best;
}

/* the merchants' band in percent of 1800's. It only moves when a way opens, shuts, or gets cheaper */
int freight_band(int year) {
    return keep_between(cheapest_route(year)*100/REFCOST,BANDLOW,BANDHIGH);
}

void set_ship_band(int year) {
    int band=freight_band(year);
    ship_in_pct=100+BANDIN*band/100;
    ship_out_pct=100-BANDOUT*band/100;
}

/* ─── what a crop sells for ─────────────────────────────────────── */

int route_weeks(int route) {
    return route_table[route].weeks+team_table[freight.team].weeks+freight.delay;
}

/* tenths of a percent of the harvest that spoils on the way */
int spoil_tenths(int good,int route,int year) {
    int rate=(good>=0&&good<SPOILCROPS)?spoil_rates[good]:5;
    if (route==ROUTERAIL&&freight.reefer_year>0&&year>=freight.reefer_year) { rate=rate/3; }
    return smaller(rate*route_weeks(route),1000);
}

/* dollars a harvest of the good brings shipped this way, after freight and spoiling. Shipping costs town prices */
/* how many harvests of this crop already went to the city this year. Whoever asks what a harvest brings sets it */
int ships_before=0;

int route_net(int good,int route,int year) {
    int city=part_of(world_price(good)*100,100,100+CITYDEPTH*ships_before),net;
    net=city-part_of(city,spoil_tenths(good,route,year),1000)-town_dollars(route_cost(route,year));
    return bigger(net,0)/100;
}

/* the same, counting what usually gets lost on the way. This is how Best Way picks */
int route_expect(int good,int route,int year) {
    return part_of(route_net(good,route,year),1000-route_table[route].risk,1000);
}

/* the best way to ship this good, or NOROUTE if you'd never ship it. Fills in what it brings */
int best_route(int good,int year,int* net) {
    int route,best=NOROUTE,best_expect=-1,expect;
    *net=0;
    if (good==NOGOOD||freight.how==SHIPTOWN) { return NOROUTE; }
    for (route=0;route<ROUTES;route++) {
        if (!route_open(route,year)) { continue; }
        if (freight.how>=SHIPROUTE&&route!=freight.how-SHIPROUTE) { continue; }
        expect=route_expect(good,route,year);
        if (expect>best_expect) { best_expect=expect;best=route;*net=route_net(good,route,year); }
    }
    return best;
}

/* the most a load of a crop sells for, in town or shipped. sold_by says which */
int ship_or_sell(int good,int town,int year) {
    int net,route=best_route(good,year,&net);
    sold_by=NOROUTE;
    if (route==NOROUTE) { return town; }
    if (part_of(net,1000-route_table[route].risk,1000)<=town) { return town; }
    sold_by=route;
    return net;
}

/* ─── starting out ──────────────────────────────────────────────── */

/* what happened to the railroad names in this game. "Great Muskrat and Western" */
void rail_name_text(char* text,int name) {
    text_add(text,rail_first[name/RAILNAMES]);text_add(text," ");text_add(text,rail_last[name%RAILNAMES]);
}

int roll_pct(int pct) { return rand_range(1,100)<=pct; }

void freight_defaults() {
    int n;
    mem_set(&freight,0,sizeof(freight));
    freight.how=SHIPBEST;
    freight.team=TEAMHORSES;freight.horses=2;
    freight.markup=130;
    for (n=0;n<FUELS;n++) { freight.fuel[n]=100; }
    freight.gas=100;
}

/* the way it really went, for old saves */
void freight_history() {
    freight_defaults();
    freight.road_year=1833;freight.erie_year=1825;freight.canal_vote=1825;freight.canal_year=1832;
    freight.steam_year=1817;freight.coal_year=1850;freight.flat_last=1862;freight.rail_year=1851;freight.rail2_year=1856;
    freight.granger_year=1874;freight.icc_year=1887;freight.reefer_year=1881;freight.steamwagon_year=1870;freight.motor_year=1895;
    freight.paved_year=1916;
    freight.rail_name=0;freight.rail2_name=RAILNAMES+1;
}

/* a new game: everything opens in its own year. The farther out your farm is, the later the road, the steamboats and
the railroad get there, and only states on the way to the lakes dig a canal */
void freight_start() {
    int far=my_home()->far;
    freight_defaults();
    mem_set(&propane,0,sizeof(propane));
    if (rand_range(1,1000)<=PROPANEODDS) { propane.step=1;propane.when=rand_range(1908,1912); } /* most games it never comes up */
    freight.road_year=rand_range(1828,1838)+far*3;
    freight.erie_year=roll_pct(95)?rand_range(1823,1827):0;
    freight.canal_vote=(my_home()->canal&&roll_pct(90))?rand_range(1822,1828)+far*4:0;
    freight.canal_year=(freight.canal_vote>0)?freight.canal_vote+rand_range(3,7):0;
    freight.steam_year=rand_range(1815,1820)+far*3;
    freight.coal_year=rand_range(1840,1855);
    freight.rail_year=rand_range(1848,1858)+far*4;
    freight.flat_last=freight.rail_year+rand_range(8,14);
    freight.rail2_year=roll_pct(70)?freight.rail_year+rand_range(5,15):0;
    freight.trust_year=roll_pct(35)?rand_range(1878,1892):0;
    freight.granger_year=roll_pct(80)?rand_range(1871,1877):0;
    freight.icc_year=roll_pct(90)?rand_range(1885,1889):0;
    freight.reefer_year=bigger(rand_range(1878,1886),freight.rail_year+3);
    freight.steamwagon_year=rand_range(1866,1874);
    freight.motor_year=rand_range(1892,1897);
    freight.markup=rand_range(110,160);
    freight.rail_name=rand_range(0,RAILNAMES*RAILNAMES-1);
    freight.rail2_name=(freight.rail_name+rand_range(1,RAILNAMES-1)*(RAILNAMES+1))%(RAILNAMES*RAILNAMES);
    freight.motor_name=rand_range(0,MOTORNAMES-1);
    freight.paved_year=rand_range(1911,1921);
}

/* what every way cost this year, for the graph */
void freight_record(int year) {
    int index=year-1800,route;
    if (index<0||index>=FREIGHTYEARS) { return; }
    for (route=0;route<ROUTES;route++) {
        freight.past_cost[route][index]=route_open(route,year)?route_cost(route,year):0;
    }
    freight.past_band[index]=freight_band(year);
}

/* old saves: what the ways cost before you loaded, with fuel at its normal price */
void freight_catch_up(int year) {
    int y;
    for (y=1800;y<year;y++) { freight_record(y); }
}

#endif
