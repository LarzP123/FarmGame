#ifndef ITEMS
#define ITEMS

extern unsigned long my_strlen(const char* s);

#include "gfx.c"
#include "initfarmsetup.c"
#include "effects.c"
#include "economy.c"
#include "freight.c"

/*
Things you can buy at the General Store.
Every game is different: each item only has a chance of showing up, it shows up in a random year after it was invented,
and prices change a little bit. Some things never show up unless something makes them, like Pesticide after the Boll Weevils.
Some things are bought for one farm at a time, like an Aqueduct. Those are kept in the farm's upgrades.
To add an item: add a row to the items table, add its ITEM define, bump ITEMCOUNT, and give it something to do.
Items that just make harvests bigger or make a crop sell for more don't need any code, the table does it.
*/

#define ITEMCOUNT 28

#define ITEMSEEDDRILL 0
#define ITEMMULE 1
#define ITEMSTEELPLOW 2
#define ITEMREAPER 3
#define ITEMTRACTOR 4
#define ITEMTELEGRAPH 5
#define ITEMNITROGEN 6
#define ITEMPOTASH 7
#define ITEMCOMPOST 8
#define ITEMPESTICIDE 9
#define ITEMALMANAC 10
#define ITEMAQUEDUCT 11
#define ITEMWINDMILL 12
#define ITEMGREENHOUSE 13
#define ITEMDERRICK 14
#define ITEMSILO 15
#define ITEMGRISTMILL 16
#define ITEMFLOURMILL 17
#define ITEMCOTTONGIN 18
#define ITEMCANNINGJARS 19
#define ITEMPEANUTBUTTER 20
#define ITEMROOTCELLAR 21
#define ITEMPIESHOP 22
#define ITEMBEANCANNERY 23
#define ITEMGUARDDOG 24
#define ITEMBARBEDWIRE 25
#define ITEMLIGHTNINGROD 26
#define ITEMSCARECROW 27

#define AISLECOUNT 5
#define AISLETOOLS 0
#define AISLESOIL 1
#define AISLEBUILDINGS 2
#define AISLEKITCHEN 3
#define AISLEODDS 4
const char* aisle_names[AISLECOUNT]={ "Tools and Machines","Soil and Bugs","Farm Buildings","Mills and Kitchens","Odds and Ends" };

#define TRACTORCOAL 5  /* the Steam Tractor eats this much coal every year */
#define DERRICKOIL 50  /* an Oil Derrick pumps this much money every year */
#define TOPUP 5        /* fertilizers keep a mineral at least this high (50%) */

struct item_info {
    const char* name;
    char icon;
    unsigned int color;
    int aisle;
    int price;
    int first_year;    /* when it was invented */
    int chance;        /* percent chance a salesman brings it to town this game */
    int per_farm;      /* bought for one farm at a time */
    int harvest;       /* every harvest is this percent bigger */
    const char* crop;  /* a crop it needs. That crop sells for crop_bonus percent more */
    int crop_bonus;
    const char* about;
};

const struct item_info items_table[ITEMCOUNT]={
    /* Begin comma spacing override so the columns of the table line up */
    /* name                 icon color   aisle          price year chance farm harvest crop  bonus about */
    { "Seed Drill",         'S',GREEN,  AISLETOOLS,     30,1800,60,0, 5,"",0,        "Plants seeds in neat little rows. Every harvest is 5% bigger." },
    { "Mule",               'M',BROWN,  AISLETOOLS,     25,1800,80,0, 5,"",0,        "Stubborn, but strong. Every harvest is 5% bigger." },
    { "Steel Plow",         'P',GRAY,   AISLETOOLS,     60,1837,60,0,10,"",0,        "Cuts right through the sod. Every harvest is 10% bigger." },
    { "Mechanical Reaper",  'R',RED,    AISLETOOLS,     90,1834,100,0,10,"",0,       "Saves one job per farm. Every harvest is 10% bigger." },
    { "Steam Tractor",      'T',ORANGE, AISLETOOLS,    200,1868,100,0,25,"",0,       "Saves one job per farm. +25% harvest, $5 a year for coal." },
    { "Telegraph",          'T',WHITE,  AISLETOOLS,     60,1844,50,0, 5,"",0,        "Wire the big city to find the best buyer. Harvests sell 5% higher." },
    { "Nitrogen Fertilizer",'N',RED,    AISLESOIL,      80,1840,45,0, 0,"",0,        "Every farm gets topped up to 50% N every year." },
    { "Potash",             'K',GREEN,  AISLESOIL,      60,1800,45,0, 0,"",0,        "Every farm gets topped up to 50% K every year." },
    { "Compost Heap",       'C',BROWN,  AISLESOIL,      25,1800,60,0, 0,"",0,        "Every farm gets 10% more of its lowest mineral every year." },
    { "Pesticide",          '!',MAGENTA,AISLESOIL,      70,1867,30,0, 0,"",0,        "You can plant crops even while bugs are eating them." },
    { "Farmers Almanac",    'A',YELLOW, AISLESOIL,      15,1800,70,0, 0,"",0,        "Tells you how good the growing weather will be next year." },
    { "Aqueduct",           '~',BLUE,   AISLEBUILDINGS, 80,1800,40,1, 0,"",0,        "One farm never runs out of water again." },
    { "Windmill",           'W',WHITE,  AISLEBUILDINGS, 40,1854,50,1,10,"",0,        "Pumps water all day. One farm's harvest is 10% bigger." },
    { "Greenhouse",         'G',CYAN,   AISLEBUILDINGS,120,1850,35,1, 0,"",0,        "Bad weather can't knock one farm's harvest under 75%." },
    { "Oil Derrick",        'O',GRAY,   AISLEBUILDINGS,100,1859, 0,1, 0,"",0,        "Pumps $50 of oil a year out of a farm that has oil." },
    { "Silo",               'S',YELLOW, AISLEBUILDINGS,100,1873,50,0, 0,"",0,        "Wait out bad prices. Crops never sell for under half the normal price." },
    { "Grist Mill",         'M',YELLOW, AISLEKITCHEN,   50,1800,50,0, 0,"Corn",25,   "Grind your own cornmeal. Corn sells for 25% more." },
    { "Flour Mill",         'F',GOLD,   AISLEKITCHEN,   60,1800,60,0, 0,"Wheat",30,  "Grind your own flour. Wheat sells for 30% more." },
    { "Cotton Gin",         'G',WHITE,  AISLEKITCHEN,   70,1800,70,0, 0,"Cotton",50, "Pulls the seeds out for you. Cotton sells for 50% more." },
    { "Canning Jars",       'J',MAGENTA,AISLEKITCHEN,   40,1858,60,0, 0,"Tomatoes",30,"Tomatoes keep all winter. They sell for 30% more." },
    { "Peanut Butter Press",'P',BROWN,  AISLEKITCHEN,   40,1880,70,0, 0,"Peanuts",50,"Turns Peanuts into Peanut Butter. They sell for 50% more." },
    { "Root Cellar",        'R',CYAN,   AISLEKITCHEN,   35,1800,50,0, 0,"Potatoes",30,"Potatoes stay fresh until spring. They sell for 30% more." },
    { "Pie Shop",           'P',ORANGE, AISLEKITCHEN,   45,1800,50,0, 0,"Pumpkins",40,"Everybody loves pie. Pumpkins sell for 40% more." },
    { "Baked Bean Cannery", 'B',GREEN,  AISLEKITCHEN,   45,1810,50,0, 0,"Beans",25,  "Beans in a can! Beans sell for 25% more." },
    { "Guard Dog",          'D',BROWN,  AISLEODDS,      25,1800,70,0, 0,"",0,        "Bandits and pickpockets don't stand a chance." },
    { "Barbed Wire",        '#',GRAY,   AISLEODDS,      40,1874,60,0, 0,"",0,        "Keeps the pigs in and the squatters out." },
    { "Lightning Rod",      '/',YELLOW, AISLEODDS,      20,1800,60,0, 0,"",0,        "Barns don't burn down anymore." },
    { "Scarecrow",          'X',ORANGE, AISLEODDS,      10,1800,80,0, 0,"",0,        "A really scary one. Crows stay away." }
    /* End comma spacing override */
};

/* the machines get made in town by MAKERCOUNT makers. makers.c has who they are */
#define MAKERCOUNT 3
#define MAKERYEARS 30   /* years of reputations the makers screen shows */
#define NOMAKER -1      /* a salesman brought it */
#define GRADES 3
#define GRADECHEAP 0
#define GRADEREGULAR 1
#define GRADEBEST 2

struct items {
    int arrive_year[ITEMCOUNT]; /* when a salesman brings it to the General Store. 0 if one never does this game */
    int price[ITEMCOUNT];       /* prices are a little different every game */
    int in_stock[ITEMCOUNT];
    int owned[ITEMCOUNT];       /* things bought one farm at a time are in the farms' upgrades instead */
    int made_by[ITEMCOUNT];     /* the maker of the one you own, or NOMAKER */
    int made_grade[ITEMCOUNT];  /* and what grade of materials it's made of */
    int rep[MAKERCOUNT];        /* every maker's reputation, 0 to 100 */
    int grade[MAKERCOUNT];      /* the grade of materials it's using right now */
    int in_use[MAKERCOUNT];     /* tenths of the machines it made that the rival farms are using */
    int sold[MAKERCOUNT];       /* tenths of machines it sold this year */
    int broke[MAKERCOUNT];      /* and that broke this year */
    int past_count;
    int past_year[MAKERYEARS];             /* newest first */
    int past_rep[MAKERCOUNT*MAKERYEARS];
    int maker_pick[MAKERCOUNT];  /* which of the names for its grade each maker got this game */
    int maker_way[MAKERCOUNT];   /* and how it does business */   /* MAKERYEARS of reputations for each maker */
};

/* what something in the store costs when it comes from back east. Machines made in town go by makers.c instead */
int item_east_price(struct items* items,int item) {
    return bigger(east_dollars(items->price[item]),1);
}

struct items* guess_items=NULL; /* the game's, for the Curves screen. create_items sets it */

void create_items(struct items* items) {
    int n,first_year;
    guess_items=items;
    for (n=0;n<ITEMCOUNT;n++) {
        first_year=(items_table[n].first_year<1800)?1800:items_table[n].first_year;
        items->arrive_year[n]=(rand_range(1,100)<=items_table[n].chance)?first_year+rand_range(0,20):0;
        if (n==ITEMREAPER||n==ITEMTRACTOR) { items->arrive_year[n]=first_year; }
        items->price[n]=items_table[n].price*rand_range(80,120)/100;
        items->in_stock[n]=0;
        items->owned[n]=0;
        items->made_by[n]=NOMAKER;
        items->made_grade[n]=GRADEREGULAR;
    }
    for (n=0;n<MAKERCOUNT;n++) {
        items->rep[n]=35+n*20;
        items->grade[n]=n; /* maker n starts out with grade n. They're in that order */
        items->in_use[n]=200;
        items->sold[n]=0;items->broke[n]=0;
    }
    items->past_count=0;
}

/* makes sure an item shows up within a few years, even if it wasn't going to this game */
void rush_item(struct items* items,int item,int year) {
    int rushed_year=year+rand_range(1,4);
    if (items->in_stock[item]) { return; }
    if (items->arrive_year[item]==0||items->arrive_year[item]>rushed_year) { items->arrive_year[item]=rushed_year; }
}

int has_crop(struct crop* crops,const char* name) {
    for (;crops!=NULL;crops=crops->next_crop) {
        if (same_text(crops->name,name)) { return 1; }
    }
    return 0;
}

int farm_has(struct farm* farm,int item) {
    return (farm->upgrades&(1<<item))!=0;
}

/* do you have this item anywhere */
int has_item(struct items* items,struct farm* farms,int item) {
    if (!items_table[item].per_farm) { return items->owned[item]; }
    for (;farms!=NULL;farms=farms->next_farm) {
        if (farm_has(farms,item)) { return 1; }
    }
    return 0;
}

/* farms that an item could still go on */
int farms_without(struct farm* farms,int item) {
    int count=0;
    for (;farms!=NULL;farms=farms->next_farm) {
        if (farm_has(farms,item)) { continue; }
        if (item==ITEMDERRICK&&!farms->has_oil) { continue; }
        count++;
    }
    return count;
}

/* can the item be sold here yet. Things for a crop need that crop to be around */
int item_ready(struct items* items,struct crop* crops,struct farm* farms,int item) {
    if (items_table[item].crop[0]!='\0'&&!has_crop(crops,items_table[item].crop)) { return 0; }
    if (item==ITEMDERRICK&&farms_without(farms,ITEMDERRICK)==0) { return 0; }
    return 1;
}

/* can you buy it right now */
int item_for_sale(struct items* items,struct crop* crops,struct farm* farms,int item) {
    if (!items->in_stock[item]||!item_ready(items,crops,farms,item)) { return 0; }
    if (items_table[item].per_farm) { return farms_without(farms,item)>0; }
    return !items->owned[item];
}

/* you got an item. Farm is the farm it goes on, for things bought one farm at a time. Returns the new start of the effects list */
struct effect* give_item(struct items* items,struct farm* farm,int item,struct effect* effects) {
    if (!items_table[item].per_farm) {
        items->owned[item]=1;
        return effects;
    }
    farm->upgrades|=1<<item;
    if (item==ITEMAQUEDUCT) { effects=remove_effects(effects,EFFECTNOWATER,farm->name); }
    return effects;
}

/* ─── what items do ───────────────────────────────────────────── */

/* percent of a full crew's work your farms get this year. labor.c sets it every year */
int work_percent=100;

/* percent of a normal harvest a farm brings in from all the tools you own */
int harvest_bonus(struct items* items,struct farm* farm) {
    int n,percent=100;
    for (n=0;n<ITEMCOUNT;n++) {
        if (items_table[n].per_farm?farm_has(farm,n):items->owned[n]) { percent+=items_table[n].harvest; }
    }
    return percent;
}

/* percent of the price a crop sells for after mills and kitchens */
int crop_bonus(struct items* items,struct crop* crop) {
    int n,percent=100;
    for (n=0;n<ITEMCOUNT;n++) {
        if (items->owned[n]&&items_table[n].crop[0]!='\0'&&same_text(items_table[n].crop,crop->name)) { percent+=items_table[n].crop_bonus; }
    }
    return percent;
}

/* what one farm makes this year. The market price, then the Silo, then the mills, the soil, the tools and the crew, then
the weather */
int farm_profit(struct items* items,struct effect* effects,struct farm* farm,struct crop* crop,int growing,int work) {
    int profit=crop->price,before_weather;
    const struct seed *seed=crop_seed(crop);
    if (items->owned[ITEMSILO]&&profit<crop->base_price/2) { profit=crop->base_price/2; }
    /* a load sells in town or gets shipped, whichever brings more. Cheap Imports make it worth nothing anywhere */
    sold_by=NOROUTE;
    if (crop->price>0) { profit=ship_or_sell(good_for_crop(crop),profit,history_year); }
    profit=profit*crop_bonus(items,crop)/100;
    profit=profit*soil_percent(farm,crop)/100;
    profit=profit*harvest_bonus(items,farm)/100;
    profit=profit*work/100;
    if (seed!=NULL) {
        profit=part_of(profit,100+seed_yield(seed),100);
        if (growing<100) { growing+=(100-growing)*seed_dry(seed)/100; }
    }
    before_weather=profit;
    profit=part_of(profit,growing,100);
    profit=effect_percent(effects,EFFECTHARVEST,farm->name,profit);
    if (farm_has(farm,ITEMGREENHOUSE)&&profit<before_weather*3/4) { profit=before_weather*3/4; }
    return profit;
}

/* fertilizer and compost, after the harvest every year */
void feed_soil(struct items* items,struct farm* farm) {
    int n,lowest=0;
    if (items->owned[ITEMNITROGEN]&&farm->minerals[0]<TOPUP) { farm->minerals[0]=TOPUP; }
    if (items->owned[ITEMPOTASH]&&farm->minerals[1]<TOPUP) { farm->minerals[1]=TOPUP; }
    if (items->owned[ITEMCOMPOST]) {
        for (n=1;n<MINERALCOUNT;n++) {
            if (farm->minerals[n]<farm->minerals[lowest]) { lowest=n; }
        }
        add_mineral(farm,lowest,1);
    }
}

/* the Almanac puts next year's weather in the news */
void almanac_news(struct items* items,struct market* market) {
    if (!items->owned[ITEMALMANAC]) { return; }
    if (market->next_weather>=108) {
        add_news(market,"Your Almanac says next year will have great growing weather. Rivals will harvest a lot.","","");
    } else if (market->next_weather<=92) {
        add_news(market,"Your Almanac says next year will be a rough season. Rivals won't harvest much.","","");
    } else {
        add_news(market,"Your Almanac says next year's weather will be pretty normal.","","");
    }
    if (weather.next_enso>=ENSOON&&weather.enso<ENSOON) { add_news(market,tr("Your Almanac says El Nino is coming next year. Wet in the South and the West."),"",""); }
    if (weather.next_enso<=-ENSOON&&weather.enso>-ENSOON) { add_news(market,tr("Your Almanac says La Nina is coming next year. The Plains could go dry."),"",""); }
}

/* builds a list of everything you own, like "Mule, Steel Plow, Aqueduct (Farm A B)" */
void owned_list(char* text,int text_size,struct items* items,struct farm* farms) {
    int n,first=1,letters;
    struct farm *farm_iter;
    text[0]='\0';
    for (n=0;n<ITEMCOUNT;n++) {
        if (!has_item(items,farms,n)) { continue; }
        if ((int)my_strlen(text)+60>text_size) { text_add(text,", and more");return; }
        if (!first) { text_add(text,", "); }
        first=0;
        text_add(text,items_table[n].name);
        if (items_table[n].per_farm) {
            text_add(text," (Farm");
            letters=0;
            for (farm_iter=farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
                if (!farm_has(farm_iter,n)) { continue; }
                if (letters<8) { text_add_char(text,' ');text_add_char(text,farm_iter->name); }
                letters++;
            }
            if (letters>8) { text_add(text," ..."); }
            text_add(text,")");
        }
    }
    if (first) { text_add(text,tr("Nothing yet")); }
}

#endif
