#ifndef COUNTY
#define COUNTY

extern unsigned long get_rand(void);

#include "gfx.c"
#include "initfarmsetup.c"
#include "effects.c"

/*
The county. Everybody in town has a job, and every job makes something or buys something.
- Goods: the crops, plus Milk, Fish, Timber, Coal, Iron and Wool that folks dig up or raise, plus things workshops make out of them.
  Millers grind Wheat into Flour, Bakers bake Flour into Bread, Moonshiners turn Corn into Whiskey, and so on down job_table.
- Folks: kept by job, in tenths of a person so little jobs can grow and shrink smoothly. Poor, middle and rich folks want
  different things (need_table). Everybody eats first, buys everyday things like Clothes and Coal next, and fun things last.
  Rich folks with lots of money buy a lot more of the fun things.
- Prices: every good starts at its normal price. The town tries prices until what folks want about matches what there is.
  Merchants from the city ship in what's way too pricey and buy up what's way too cheap, so prices don't get stuck.
  Crops normally sell for a bit more than their base price (FARMPREMIUM), or nobody would bother farming.
- Give: how much folks cut back when something gets pricey. Folks buy Coal and Tobacco whatever they cost, but
  they only buy Cigars and Peanut Brittle when they're cheap. Food all together hardly gives at all, since folks have to eat,
  but they switch between foods a lot.
- Monopolies: now and then one company buys out everybody making something. They make less of it on purpose so it sells
  for more, until merchants ship enough in to stop them or the governor busts them up.
- Curves: after the year, the town works out what folks would have bought and what there'd have been at a dozen other
  prices for every good. Those are the demand and supply curves on the Curves screen, and where they cross is the price.
- Money: everything that's made gets sold. Farmhands get paid for the rival farms' crops, miners for their coal, and
  workshops get what they sold for minus what they paid for the stuff they made it out of. Rich folks own the workshops
  and the land, so they take a cut of both. The general store takes a cut of everything.
- Wealth: how a job has been doing for a few years. 100 means they make just enough to get by. Folks spend more when they're
  doing well, and they slowly switch from jobs that pay worse than average to jobs that pay better.
- Rival farms follow the farmhands. More farmhands means more rival farms.
Before you show up, county_settle works out how much each job makes and how many folks do each one so the town starts
out about even. Then you show up with your farms and mess it all up.
*/

#define GOODCOUNT 27
#define JOBCOUNT 21
#define NEEDCOUNT 10
#define FOLKCLASSES 3
#define NOGOOD -1
#define TOWNNEWS 6
#define NEWSLEN 200
#define CURVEPOINTS 12
#define PASTYEARS 60

#define TIERFOOD 0
#define TIEREVERY 1
#define TIERFUN 2
#define TIERINPUT 3

#define CLASSPOOR 0
#define CLASSMIDDLE 1
#define CLASSRICH 2

#define GIVENONE 0   /* folks buy the same whatever it costs */
#define GIVELITTLE 1
#define GIVESOME 2
#define GIVELOTS 3
#define GIVEALL 4    /* folks only buy it when it's cheap */

#define SHOPCUT 6       /* percent of what every job makes that the general store keeps */
#define OWNERCUT 25     /* percent of a workshop's profit the rich folks who own it keep */
#define RENTCUT 10      /* percent of what the rival farms sell their crops for that goes to the rich folks who own the land */
#define MONOPOLYCUT 50  /* percent of what a monopoly's workers make that the company keeps */
#define MONOPOLYWAGE 40 /* percent of the normal price a monopoly saves on wages for every bushel it doesn't make */
#define MAXMONOPOLIES 2
#define FARMPREMIUM 125 /* percent of the base price crops normally sell for */
#define PRICEFLOOR 20   /* percent of the base price. Same as crops always had */
#define PRICECAP 300
#define SHIPIN 180      /* percent of the normal price where merchants start shipping more in, in 1800 */
#define EASTWAR 1000    /* war_level with no war going */
#define SHIPOUT 60      /* and where they start buying it up to ship out */
#define CLEARROUNDS 40
#define MAXFOLKS 100000 /* the town stops growing here. It's a city by then */
#define MONEYYEARS 30   /* years of money history the Bank screens show */
#define RATEPOINTS 12   /* interest rates the loan curves get worked out at */
#define LEDGERLINES 12  /* ways money comes into town or leaves it */
#define LEVELONE 1000   /* a price level of 1000 is what things cost in 1800 */

#define GOODCORN 0
#define GOODBEANS 1
#define GOODSQUASH 2
#define GOODPOTATOES 3
#define GOODWHEAT 4
#define GOODTOMATOES 5
#define GOODCOTTON 6
#define GOODPEANUTS 7
#define GOODPUMPKINS 8
#define GOODTOBACCO 9
#define GOODMILK 10
#define GOODFISH 11
#define GOODTIMBER 12
#define GOODCOAL 13
#define GOODIRON 14
#define GOODWOOL 15
#define GOODFLOUR 16
#define GOODBREAD 17
#define GOODPIE 18
#define GOODWHISKEY 19
#define GOODCLOTHES 20
#define GOODFURNITURE 21
#define GOODTOOLS 22
#define GOODCIGARS 23
#define GOODCANNED 24
#define GOODBRITTLE 25
#define GOODSTEEL 26 /* new goods go on the end so older saves still line up */

#define JOBFARMHANDS 0
#define JOBLUMBERJACKS 3
#define JOBCOALMINERS 4
#define JOBIRONMINERS 5
#define JOBBLACKSMITHS 13
#define JOBSHOPKEEPERS 17
#define JOBRICHFOLKS 18
#define JOBDRIFTERS 19
#define JOBSTEELWORKERS 20 /* new jobs go on the end too */
#define BESSEMERYEAR 1864 /* the first Bessemer converter in the country. Steel takes a lot less iron and coal after that */

struct good_info {
    const char* name;
    int base_price; /* $ a load, the same as crops. 100 bushels is a load, so it's also cents a bushel */
    int tier;
    int is_crop;    /* grown on farms. The crop with the same name is the one you plant */
    int taste;      /* how much folks like it as food when it isn't a crop. Crops have their own taste */
    int give;       /* how much folks cut back when it's pricey, GIVENONE to GIVEALL */
    unsigned int color;
};

const struct good_info good_table[GOODCOUNT]={
    { "Corn",50,TIERFOOD,1,0,GIVESOME,YELLOW },
    { "Beans",30,TIERFOOD,1,0,GIVELITTLE,GREEN },
    { "Squash",35,TIERFOOD,1,0,GIVELOTS,RED },
    { "Potatoes",45,TIERFOOD,1,0,GIVELITTLE,CYAN },
    { "Wheat",45,TIERINPUT,1,0,GIVESOME,GOLD },
    { "Tomatoes",50,TIERFOOD,1,0,GIVELOTS,MAGENTA },
    { "Cotton",60,TIERINPUT,1,0,GIVESOME,WHITE },
    { "Peanuts",40,TIERFOOD,1,0,GIVELOTS,BROWN },
    { "Pumpkins",35,TIERFOOD,1,0,GIVEALL,ORANGE },
    { "Tobacco",65,TIERFUN,1,0,GIVENONE,OLIVE },
    { "Milk",35,TIERFOOD,0,8,GIVESOME,WHITE },
    { "Fish",35,TIERFOOD,0,8,GIVELOTS,CYAN },
    { "Timber",25,TIERINPUT,0,0,GIVESOME,BROWN },
    { "Coal",30,TIEREVERY,0,0,GIVENONE,GRAY },
    { "Iron",50,TIERINPUT,0,0,GIVESOME,GRAY },
    { "Wool",40,TIERINPUT,0,0,GIVESOME,WHITE },
    { "Flour",70,TIERINPUT,0,0,GIVESOME,WHITE },
    { "Bread",60,TIERFOOD,0,12,GIVELITTLE,GOLD },
    { "Pie",80,TIERFUN,0,0,GIVELOTS,ORANGE },
    { "Whiskey",90,TIERFUN,0,0,GIVELITTLE,GOLD },
    { "Clothes",100,TIEREVERY,0,0,GIVELITTLE,MAGENTA },
    { "Furniture",110,TIEREVERY,0,0,GIVELOTS,BROWN },
    { "Tools",120,TIEREVERY,0,0,GIVELITTLE,GRAY },
    { "Cigars",130,TIERFUN,0,0,GIVEALL,OLIVE },
    { "Canned Goods",80,TIERFUN,0,0,GIVELOTS,RED },
    { "Peanut Brittle",75,TIERFUN,0,0,GIVEALL,BROWN },
    { "Steel",150,TIERINPUT,0,0,GIVESOME,CYAN }
};

/* the order the Goods table goes in, so Steel is next to Iron */
const int good_order[GOODCOUNT]={ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,26,15,16,17,18,19,20,21,22,23,24,25 };

struct job_info {
    const char* name;
    int makes;       /* the good they make, or NOGOOD */
    int input;       /* what a workshop makes it out of, or NOGOOD if they dig it up or raise it */
    int input_per;   /* bushels of it for every 100 bushels made */
    int other;       /* they can use this instead of input, whichever's cheaper */
    int other_per;
    int input_2;     /* and they need this too */
    int input_2_per;
    int folk_class;
};

const struct job_info job_table[JOBCOUNT]={
    { "Farm workers",NOGOOD,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSPOOR },
    { "Dairy Maids",GOODMILK,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSPOOR },
    { "Fishermen",GOODFISH,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSPOOR },
    { "Lumberjacks",GOODTIMBER,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSPOOR },
    { "Coal Miners",GOODCOAL,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSPOOR },
    { "Iron Miners",GOODIRON,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSPOOR },
    { "Shepherds",GOODWOOL,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSPOOR },
    { "Millers",GOODFLOUR,GOODWHEAT,100,NOGOOD,0,NOGOOD,0,CLASSMIDDLE },
    { "Bakers",GOODBREAD,GOODFLOUR,60,NOGOOD,0,NOGOOD,0,CLASSMIDDLE },
    { "Pie Ladies",GOODPIE,GOODPUMPKINS,60,NOGOOD,0,GOODFLOUR,30,CLASSMIDDLE },
    { "Moonshiners",GOODWHISKEY,GOODCORN,100,NOGOOD,0,NOGOOD,0,CLASSMIDDLE },
    { "Seamstresses",GOODCLOTHES,GOODWOOL,80,GOODCOTTON,50,NOGOOD,0,CLASSMIDDLE },
    { "Carpenters",GOODFURNITURE,GOODTIMBER,120,NOGOOD,0,NOGOOD,0,CLASSMIDDLE },
    { "Blacksmiths",GOODTOOLS,GOODIRON,80,GOODSTEEL,30,GOODCOAL,40,CLASSMIDDLE },
    { "Cigar Rollers",GOODCIGARS,GOODTOBACCO,80,NOGOOD,0,NOGOOD,0,CLASSMIDDLE },
    { "Canners",GOODCANNED,GOODTOMATOES,50,NOGOOD,0,GOODBEANS,50,CLASSMIDDLE },
    { "Candy Makers",GOODBRITTLE,GOODPEANUTS,80,NOGOOD,0,NOGOOD,0,CLASSMIDDLE },
    { "Shopkeepers",NOGOOD,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSMIDDLE },
    { "Rich People",NOGOOD,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSRICH },
    { "Drifters",NOGOOD,NOGOOD,0,NOGOOD,0,NOGOOD,0,CLASSPOOR },
    { "Steelworkers",GOODSTEEL,GOODIRON,120,NOGOOD,0,GOODCOAL,80,CLASSMIDDLE }
};

/* the order jobs go in: the Jobs table, and the order workshops make things in. The Steelworkers go right after the
Iron Miners, so there's Steel by the time the Blacksmiths need it */
const int job_order[JOBCOUNT]={ 0,1,2,3,4,5,20,6,7,8,9,10,11,12,13,14,15,16,17,18,19 };

/* the big companies that could buy out everybody else doing a job, TRUSTPOOL for every job. Every game picks one of them
for each job, or none, so a job that got a trust last game might not this time. New names go on the end of a job's row */
#define TRUSTPOOL 3
#define TRUSTWAYS 4
#define NOTRUST -1
#define TRUSTCHANCE 75 /* percent chance a job has a company that could take it over, this game */
const char* trust_pool[JOBCOUNT*TRUSTPOOL]={
    NULL,NULL,NULL,
    "Big Bessie Dairy Co.","The Milk Ring","Cud & Udder Inc.",
    "The Codfish Combine","Old Salt's Fish Trust","The Herring Syndicate",
    "Timber Tom's Lumber Trust","The Sawdust Combine","Mighty Oak Lumber Co.",
    "The Coal Company","Black Diamond Coal Co.","The Lump & Shovel Trust",
    "Consolidated Iron & Rust","The Iron Ring","Red Rock Ore Co.",
    "The Wool Ring","Baa Baa Brothers","The Fleece Syndicate",
    "The Great Flour Trust","Grindstone & Co.","The Millrace Combine",
    "Loaf Brothers Bread Co.","The Crust Trust","Upper Crust Baking Co.",
    "Granny Mae's Pie Empire","The Pie Ring","Aunt Hattie's Pie Co.",
    "The Whiskey Ring","Holler Hooch Co.","The Still & Jug Trust",
    "The Button Syndicate","Thimble & Thread Co.","The Petticoat Trust",
    "Chair & Sons Furniture","The Rocking Chair Ring","Dovetail & Co.",
    "Anvil Jack's Tool Concern","The Hammer Trust","Horseshoe Hal & Co.",
    "The Cigar Syndicate","Smoky Joe's Cigar Co.","The Stogie Ring",
    "The Tin Can Trust","Sealed Tight Canning Co.","The Mason Jar Ring",
    "Sugar Baron Pete","The Brittle Ring","Sweet Tooth & Co.",
    NULL,NULL,NULL,
    NULL,NULL,NULL,
    NULL,NULL,NULL,
    "Big Bertha's Steel Trust","The Crucible Combine","Ironclad Steel Co."
};

/* how a trust runs things once it has them */
struct trust_way {
    const char* about;
    int lowest_hold; /* the least it'll make, in percent of what it could */
    int bust;        /* percent of the usual odds the governor busts it up */
};

const struct trust_way trust_ways[TRUSTWAYS]={
    { "holds some back to keep the price up",40,100 },
    { "holds back a little and stays out of trouble",70,70 },
    { "has the governor in its pocket",55,50 },
    { "holds back all it can and makes everybody mad",40,200 }
};

const char* give_text[5]={
    "Very inelastic demand, about 0.1. People buy about the same amount whatever it costs.",
    "Inelastic demand, about 0.25. People cut back a little when it gets pricey.",
    "Inelastic demand, about 0.5. People buy less when it's pricey and more when it's cheap.",
    "Unit elastic demand, about 1. People really cut back when it gets pricey.",
    "Elastic demand, about 1.5. People hardly buy any unless it's cheap."
};

/* the prices the curves get worked out at, in percent of the base price. From the lowest price to the highest */
const int curve_pct[CURVEPOINTS]={ 20,30,40,50,65,80,100,125,150,190,240,300 };

/* what 100 folks of each class want in a year, in bushels. Food is any mix of the food goods */
const int food_need[FOLKCLASSES]={ 400,420,480 };
const int start_wealth[FOLKCLASSES]={ 110,130,300 };

struct need_info {
    int good;
    int poor;
    int middle;
    int rich;
};

const struct need_info need_table[NEEDCOUNT]={
    { GOODCLOTHES,15,25,60 },
    { GOODCOAL,20,30,50 },
    { GOODFURNITURE,0,15,50 },
    { GOODTOOLS,6,8,10 },
    { GOODWHISKEY,12,15,40 },
    { GOODPIE,0,15,40 },
    { GOODCIGARS,0,10,60 },
    { GOODCANNED,0,15,30 },
    { GOODBRITTLE,8,12,25 },
    { GOODTOBACCO,6,0,0 }
};

/* bushels of a need 100 folks of a class want */
int dry_pct=100; /* percent of the usual Whiskey people buy. Prohibition makes it a lot less */
int need_for(int need,int folk_class) {
    int want=need_table[need].rich;
    if (folk_class==CLASSPOOR) { want=need_table[need].poor; }
    else if (folk_class==CLASSMIDDLE) { want=need_table[need].middle; }
    if (need_table[need].good==GOODWHISKEY) { want=want*dry_pct/100; }
    return want;
}

/* What the Economy charts need: a number a year for 60 years, newest first, and what every job had this year.
economy numbers get worked out by economy_record in bank.c. It's all ints, and save.c counts on that */
#define ECONOMYYEARS 60
struct economy {
    int count;
    int year[ECONOMYYEARS];
    int living[ECONOMYYEARS];   /* cents for 100 poor people to live a year */
    int pay[ECONOMYYEARS];      /* cents 100 people with a job made */
    int gini[ECONOMYYEARS];     /* thousandths: 0 is everybody makes the same, 1000 is one person makes it all */
    int gini_cash[ECONOMYYEARS]; /* the same for what they have saved up */
    int short_rate[ECONOMYYEARS]; /* tenths of a percent, for a loan of a year */
    int long_rate[ECONOMYYEARS];  /* and of 10 years */
    int flipped[ECONOMYYEARS];  /* 1 when the short one cost more */
    int machines[ECONOMYYEARS]; /* dollars at 1800 prices: every building, tool and machine that isn't worn out yet */
    int workers[ECONOMYYEARS];  /* tenths of a person with a job */
    int made[ECONOMYYEARS];     /* dollars at 1800 prices of everything grown and made */
    int usual[ECONOMYYEARS];    /* and what the town makes most years */
    int built[ECONOMYYEARS];    /* dollars at 1800 prices that went into new machines and buildings */
    int bought[ECONOMYYEARS];   /* dollars at 1800 prices of everything people bought */
    int level[ECONOMYYEARS];    /* the price level */
    int hoped[ECONOMYYEARS];    /* and what everybody thought it'd be */
    int people[JOBCOUNT];       /* tenths of a person, when everybody got paid */
    int earned[JOBCOUNT];       /* cents */
    int cash[JOBCOUNT];
    int rate_trend;             /* hundredths of a percent: about what the short rate has been */
    int cob_good;               /* the crop going around in circles, or the last one that did. 0 is Corn, so look at cob_start */
    int cob_start;              /* the year it started, or 0 */
    int cob_left;               /* years to go */
    int cob_farms;              /* how many farms grew it before */
    int cob_count;              /* times it's happened */
};

/* The town's money and its bank. Money is in cents, rates are in tenths of a percent, and price levels have LEVELONE
as what things cost in 1800. bank.c runs it */
struct bank {
    int cash[JOBCOUNT];        /* everything every job has, in their pockets or in the bank */
    int debt[JOBCOUNT];        /* what every job owes the bank */
    int last_earned[JOBCOUNT]; /* what every job made last year */
    int player_in[JOBCOUNT];   /* what you paid each job since the last harvest */
    int capital;               /* the bank's own money. Below 0 it fails */
    int player_debt;           /* what you owe the bank, in cents */
    int player_debt_last;      /* and what you owed the harvest before */
    int player_lent;           /* the part of what you owe that the bank really lent out, to pay the town */
    int player_charged;        /* dollars of interest the bank put on what you owe this year */
    int rate;                  /* what the bank charges a year */
    int deposit_rate;          /* what it pays on deposits */
    int level;                 /* the prices the money in town can pay for. Every good's normal price goes by this */
    int output_price;          /* cents people spent the first year for every 1000 cents it would have cost in 1800 */
    int norm_velocity;         /* percent: how fast people spent their money the first year */
    int real_trend;            /* dollars of 1800 prices: about how much the town makes and buys in a year */
    int expected;              /* how much everybody thinks prices will go up next year */
    int inflation;             /* how much prices went up this year */
    int surprise;              /* tenths of a percent prices came out over (or under) what everybody expected */
    int world;                 /* prices back east */
    int confidence;            /* percent. Bank failures make people hoard their money */
    int velocity;              /* percent: how many times every dollar got spent this year */
    int money;                 /* the money supply: everybody's cash and deposits */
    int start_money;           /* and what it was before this year */
    int loans;                 /* everything everybody owes the bank */
    int new_loans;             /* what the bank lent out this year */
    int equity;                /* what rich people put into workshops and shops this year */
    int spending;              /* everything people in town bought this year */
    int output;                /* what everything they bought would have cost in 1800 */
    int defaults;              /* tenths of a percent of the loans that went bad this year */
    int failures;              /* banks that have failed */
    int panic;                 /* 1 when a panic is coming this year */
    int failed;                /* 1 when the bank failed this year */
    int east_share;            /* tenths of a percent of what people spend that goes back east for things the town doesn't make */
    int coins;                 /* cents in everybody's pockets */
    int checking;              /* cents in the bank that people pay with */
    int savings;               /* cents in the bank they're keeping */
    int certificates;          /* cents locked up in the bank for a year */
    int vault;                 /* cents in coins the bank has in its vault, the part of the deposits it didn't lend out */
    int ledger[LEDGERLINES];   /* where money came from and went this year */
    int curve_want[RATEPOINTS];  /* cents everybody would borrow at each of rate_points */
    int curve_offer[RATEPOINTS]; /* and the bank would lend */
    int past_count;
    int past_year[MONEYYEARS];     /* newest first */
    int past_level[MONEYYEARS];
    int past_inflation[MONEYYEARS];
    int past_drifters[MONEYYEARS]; /* tenths of a percent of the town drifting */
    int past_rate[MONEYYEARS];
    int past_money[MONEYYEARS];    /* dollars */
    int past_velocity[MONEYYEARS];
    int past_output[MONEYYEARS];   /* dollars at 1800 prices */
    int past_loans[MONEYYEARS];    /* dollars lent out that year */
    int past_world[MONEYYEARS];
    int past_m0[MONEYYEARS];       /* dollars of coins, in pockets and in the vault */
    int past_m1[MONEYYEARS];       /* dollars of coins in pockets and checking */
    int past_m2[MONEYYEARS];       /* and savings. All of it with certificates is M3, which is past_money */
    struct economy eco;
};

struct county {
    int settled;
    int price[GOODCOUNT];
    int last_price[GOODCOUNT];
    int made[GOODCOUNT];      /* bushels grown or made in town this year */
    int wanted[GOODCOUNT];    /* bushels folks and workshops in town wanted */
    int shipped[GOODCOUNT];   /* bushels merchants shipped in (more than 0) or out (less than 0) */
    int taste[GOODCOUNT];
    int have[GOODCOUNT];
    int people[JOBCOUNT];     /* tenths of a person */
    int wealth[JOBCOUNT];     /* 100 means they make just enough to get by */
    int output[JOBCOUNT];     /* bushels 100 of them make in a year */
    int run[JOBCOUNT];        /* percent of what a workshop could make that it did make */
    int fed[JOBCOUNT];        /* percent of the food they wanted that they got */
    int fun[JOBCOUNT];        /* percent of the fun things they could afford. Rich folks go way over 100 */
    int pay[JOBCOUNT];        /* what they made this year for every 100 it costs them to live */
    int moved[JOBCOUNT];      /* tenths of a person that came (more than 0) or left (less than 0) this year */
    int open[JOBCOUNT];
    int monopoly[JOBCOUNT];   /* years one company has done all of it, or 0 */
    int hold[JOBCOUNT];       /* percent of what they could make that they do make. A monopoly holds back */
    int farmhands_per_farm;   /* tenths */
    int bessemer;             /* 1 once the Bessemer process gets here */
    int trust_pick[JOBCOUNT]; /* which company could take over each job this game, or NOTRUST */
    int trust_way[JOBCOUNT];  /* and how it'd run things */
    int bank_pick;            /* which bank is in town. A new one opens when it fails */
    int bank_way;             /* and how it lends */
    int base_food_cost;       /* cents for 100 bushels of the usual food at normal prices */
    int curves_ready;         /* 0 until there's been a harvest to work the curves out from */
    int curve_buy[GOODCOUNT][CURVEPOINTS];  /* bushels the town and the city would buy at each of curve_pct */
    int curve_sell[GOODCOUNT][CURVEPOINTS]; /* and bushels there'd be to buy, made here or shipped in */
    int round_price[GOODCOUNT][CLEARROUNDS]; /* every price the town tried this year */
    int round_buy[GOODCOUNT][CLEARROUNDS];   /* and what folks wanted at it */
    int past_count;
    int past_year[PASTYEARS];               /* newest first */
    int past_price[PASTYEARS][GOODCOUNT];
    int past_sold[PASTYEARS][GOODCOUNT];
    int past_east[PASTYEARS][GOODCOUNT];    /* what it cost back east */
    int news_count;
    char news[TOWNNEWS][NEWSLEN];
    int budget[JOBCOUNT];       /* cents 100 of them spend this year. The bank works it out from their money */
    int spent[JOBCOUNT];        /* cents each job spent this year, all of them together */
    int earned[JOBCOUNT];       /* and made, after every cut */
    int invest_cash[GOODCOUNT]; /* cents of building stuff the bank's loans buy */
    int invest_job[JOBCOUNT];   /* cents each job borrowed to build with */
    int invest_spent[JOBCOUNT]; /* and what they got to build with */
    int bought[GOODCOUNT];      /* bushels people in town bought for themselves */
    int exports;                /* cents merchants paid for what they shipped out */
    int imports;                /* cents merchants got for what they shipped in */
    int player_out;             /* cents the town paid you for crops */
    int poor_need;              /* cents for 100 poor people to live a year at this year's prices */
    struct bank bank;
};

/* ─── little helpers ────────────────────────────────────────────── */

int rand_range(int low,int high) {
    return low+(int)(get_rand()%(unsigned long)(high-low+1));
}

int keep_between(int value,int low,int high) {
    if (value<low) { return low; }
    if (value>high) { return high; }
    return value;
}

int bigger(int a,int b) { return (a>b)?a:b; }
int smaller(int a,int b) { return (a<b)?a:b; }

/* value*times/per without going past what an int holds. Keep per small, like 100 or 1000 */
int part_of(int value,int times,int per) {
    if (per==0) { return 0; }
    return value/per*times+value%per*times/per;
}

/* amount*part/whole when part is no bigger than whole, like a share of something */
int share_of(int amount,int part,int whole) {
    if (whole<1) { return 0; }
    if (amount<46000&&part<46000&&amount>-46000) { return amount*part/whole; }
    return part_of(amount,part_of(part,1000,whole),1000);
}

/* the next price to try: up when folks want more than there is, down when there's more than they want */
int next_try(int price,int buying,int selling) {
    while (buying+selling>5000000) { buying/=10;selling/=10; }
    selling=bigger(selling,1);
    return price*(buying+selling)/(2*selling);
}

/* part for every 100 of whole, even when part is huge */
int per_hundred(int part,int whole) {
    if (whole<1) { whole=1; }
    if (part<20000000&&part>-20000000) { return part*100/whole; }
    return part/bigger(whole/100,1);
}

/* part for every 1000 of whole, even when part is huge */
int per_mille(int part,int whole) {
    if (whole<1) { return 0; }
    if (part<2000000&&part>-2000000) { return part*1000/whole; }
    return part/bigger(whole/1000,1);
}

int is_workshop(int job) {
    return job_table[job].input!=NOGOOD;
}

int town_level=LEVELONE;  /* what everybody in town expects prices to be this year. The bank works it out */
int world_level=LEVELONE; /* prices back east, where the merchants come from */

/* cents at a price level */
int at_level(int cents,int level) { return part_of(cents,level,LEVELONE); }

/* what a good sells for in 1800 when there's just enough of it */
int base_normal(int good) {
    return good_table[good].base_price*(good_table[good].is_crop?FARMPREMIUM:100)/100;
}

/* what a good sells for when there's just enough of it, at the prices everybody expects this year */
/* what the country is doing to prices. politics.c sets these every year */
int war_level=EASTWAR;     /* per mille prices back east are up from wars */
int tariff_pct=0;          /* percent more something has to cost before merchants ship it in, for everything but crops */
int ship_in_pct=SHIPIN;    /* percent of the price back east where merchants ship more in. Freight moves it every year */
int ship_out_pct=SHIPOUT;  /* and where they buy it up to ship out */
int east_extra[GOODCOUNT]; /* percent more (or less) one good goes for back east, like Cotton in a blockade */

int normal_price(int good) { return bigger(at_level(base_normal(good),town_level),1); }
/* and what it goes for back east */
int world_price(int good) { return bigger(part_of(at_level(base_normal(good),world_level),100+east_extra[good],100),1); }

int lowest_price(int good) { return bigger(at_level(good_table[good].base_price*PRICEFLOOR/100,town_level),1); }
int highest_price(int good) { return bigger(at_level(good_table[good].base_price*PRICECAP/100,town_level),2); }
int curve_price(int good,int point) { return bigger(at_level(good_table[good].base_price*curve_pct[point]/100,town_level),1); }

/* how much of something folks buy at this price for every 100 they'd buy at the normal price */
int price_response(int normal,int price,int give) {
    int f=part_of(200,normal,bigger(normal+price,1));
    switch (give) {
        case GIVENONE: { return (f+300)/4; }
        case GIVELITTLE: { return (f+100)/2; }
        case GIVESOME: { return f; }
        case GIVELOTS: { return f*f/100; }
        default: { return smaller(f*f/100*f/100,400); }
    }
}

/* what merchants from the city ship in when it's pricey, out of what people want. Pricey means pricey next to back east */
int ship_in_at(int good,int price,int wanted,int freight,int tariff) {
    int pct=price*100/world_price(good);
    if (pct<=freight+(good_table[good].is_crop?0:tariff)) { return 0; }
    /* the tariff comes out of what the merchants make, so they bring less when it's high */
    return part_of(wanted,smaller(pct-freight-(good_table[good].is_crop?0:tariff),120),240);
}
int ship_in(int good,int price,int wanted) { return ship_in_at(good,price,wanted,ship_in_pct,tariff_pct); }

int county_total(struct county* county) {
    int n,total=0;
    for (n=0;n<JOBCOUNT;n++) { total+=county->people[n]; }
    return total;
}

/* which good a crop is, or NOGOOD if the county doesn't know it */
int good_for_crop(struct crop* crop) {
    int good;
    for (good=0;good<GOODCOUNT;good++) {
        if (good_table[good].is_crop&&same_text(good_table[good].name,crop->name)) { return good; }
    }
    return NOGOOD;
}

void county_news(struct county* county,const char* part_1,const char* part_2,const char* part_3,const char* part_4) {
    char whole[NEWSLEN*4];
    char *line;
    int n;
    if (county->news_count>=TOWNNEWS) { return; }
    line=county->news[county->news_count++];
    /* every part on its own, since the business names in between are different every game */
    whole[0]='\0';
    text_add(whole,tr(part_1));
    text_add(whole,tr(part_2));
    text_add(whole,tr(part_3));
    /* "Mudge & Co." already ends in a dot */
    n=(int)my_strlen(whole);
    text_add(whole,tr(part_4)+(n>0&&whole[n-1]=='.'&&part_4[0]=='.'));
    /* the business names are different every game, so anything too long gets cut off */
    for (n=0;whole[n]!='\0'&&n<NEWSLEN-1;n++) { line[n]=whole[n]; }
    line[n]='\0';
}

/* the company that could take over a job this game, or NULL if nobody could */
const char* trust_name(struct county* county,int job) {
    if (county->trust_pick[job]==NOTRUST) { return NULL; }
    return trust_pool[job*TRUSTPOOL+keep_between(county->trust_pick[job],0,TRUSTPOOL-1)];
}

const struct trust_way* trust_of(struct county* county,int job) {
    return &trust_ways[keep_between(county->trust_way[job],0,TRUSTWAYS-1)];
}

/* who could take over what, for a new game */
void trusts_draw(struct county* county) {
    int n;
    for (n=0;n<JOBCOUNT;n++) {
        county->trust_pick[n]=(trust_pool[n*TRUSTPOOL]!=NULL&&rand_range(1,100)<=TRUSTCHANCE)?rand_range(0,TRUSTPOOL-1):NOTRUST;
        county->trust_way[n]=rand_range(0,TRUSTWAYS-1);
    }
}

/* the companies every game had before they got picked at random. Saves from back then get these */
void trusts_classic(struct county* county) {
    int n;
    for (n=0;n<JOBCOUNT;n++) {
        county->trust_pick[n]=(trust_pool[n*TRUSTPOOL]!=NULL)?0:NOTRUST;
        county->trust_way[n]=0;
    }
}

/* ─── what's around ─────────────────────────────────────────────── */

/* crops show up, and so do the workshops that need them. Flour is only around if the mill runs.
With seed, a workshop that just opened gets its first workers, and one that lost what it needs closes */
void county_open_up(struct county* county,struct crop* crops,int seed) {
    int was_open[JOBCOUNT];
    int n,good,loop,has_input,moving;
    const struct job_info *job;

    for (good=0;good<GOODCOUNT;good++) { county->have[good]=!good_table[good].is_crop; }
    for (;crops!=NULL;crops=crops->next_crop) {
        good=good_for_crop(crops);
        if (good!=NOGOOD) { county->have[good]=1; }
    }
    for (n=0;n<JOBCOUNT;n++) {
        was_open[n]=county->open[n];
        if (is_workshop(n)) { county->have[job_table[n].makes]=0; }
    }
    /* three times around, so a workshop that needs another workshop's goods gets to see them */
    for (loop=0;loop<3;loop++) {
        for (n=0;n<JOBCOUNT;n++) {
            job=&job_table[n];
            if (!is_workshop(n)) { county->open[n]=1;continue; }
            has_input=county->have[job->input]||(job->other!=NOGOOD&&county->have[job->other]);
            county->open[n]=has_input&&(job->input_2==NOGOOD||county->have[job->input_2]);
            county->have[job->makes]=county->open[n];
        }
    }
    if (!seed) { return; }
    for (n=0;n<JOBCOUNT;n++) {
        if (county->open[n]&&!was_open[n]) {
            /* some farmhands give the new workshop a try */
            moving=smaller(bigger(50,county_total(county)*8/1000),county->people[JOBFARMHANDS]/4);
            county->people[JOBFARMHANDS]-=moving;
            county->people[n]+=moving;
            county->moved[n]+=moving;
            county->wealth[n]=start_wealth[job_table[n].folk_class];
            county_news(county,"The first ",job_table[n].name," opened shop in town.","");
        }
        if (!county->open[n]&&was_open[n]&&county->people[n]>0) {
            county->people[JOBDRIFTERS]+=county->people[n];
            county->people[n]=0;
            county_news(county,"The ",job_table[n].name," closed up. There's nothing left to make anything out of.","");
            county->monopoly[n]=0;county->hold[n]=100;
        }
    }
}

/* how much folks like each food. Crops have a taste that events and fads change */
void county_tastes(struct county* county,struct crop* crops) {
    int good;
    for (good=0;good<GOODCOUNT;good++) { county->taste[good]=good_table[good].taste; }
    for (;crops!=NULL;crops=crops->next_crop) {
        good=good_for_crop(crops);
        if (good!=NOGOOD) { county->taste[good]=crops->taste; }
    }
}

/* ─── prices and costs ──────────────────────────────────────────── */

/* percent of a workshop's first input it gets from its other choice instead. More of whichever is cheaper */
int other_share(struct county* county,int job,const int* price) {
    const struct job_info *info=&job_table[job];
    int first,other;
    if (info->other==NOGOOD||!county->have[info->other]) { return 0; }
    if (!county->have[info->input]) { return 100; }
    first=price[info->input]*info->input_per/10;
    other=price[info->other]*info->other_per/10;
    return first*first/bigger(first*first/100+other*other/100,1);
}

/* everything a workshop uses: goods[] and how many bushels of each per 100 it makes. Returns how many */
int job_inputs(struct county* county,int job,const int* price,int* goods,int* per) {
    const struct job_info *info=&job_table[job];
    int count=0,share;
    if (!is_workshop(job)) { return 0; }
    share=other_share(county,job,price);
    if (share<100) { goods[count]=info->input;per[count]=info->input_per*(100-share)/100;count++; }
    if (share>0) { goods[count]=info->other;per[count]=info->other_per*share/100;count++; }
    if (info->input_2!=NOGOOD) { goods[count]=info->input_2;per[count]=info->input_2_per;count++; }
    if (job==JOBSTEELWORKERS&&county->bessemer) { per[0]=per[0]*105/120;per[count-1]=per[count-1]*30/80; }
    return count;
}

/* cents of stuff a workshop needs to make 100 bushels */
int input_cost(struct county* county,int job,const int* price) {
    int goods[3],per[3];
    int n,count=job_inputs(county,job,price,goods,per),cost=0;
    for (n=0;n<count;n++) { cost+=price[goods[n]]*per[n]; }
    return cost;
}

/* how hard a workshop runs at these prices. Full speed if it keeps 20 cents of every dollar, not at all if it loses money */
int run_for(struct county* county,int job,const int* price) {
    int out=price[job_table[job].makes]*100;
    int margin=(out-input_cost(county,job,price))*100/bigger(out,1);
    if (margin>=20) { return 100; }
    return bigger(margin*5,0);
}

/* folks eat more of whatever's cheap. Some foods they switch away from a lot more than others */
void food_weights(struct county* county,const int* price,int* weights) {
    int good;
    for (good=0;good<GOODCOUNT;good++) {
        weights[good]=0;
        if (good_table[good].tier!=TIERFOOD||!county->have[good]) { continue; }
        weights[good]=county->taste[good]*price_response(normal_price(good),price[good],good_table[good].give)/10+1;
    }
}

/* cents for 100 bushels of the usual mix of food */
int food_price(const int* price,const int* weights) {
    int good,total=0,weight_sum=0;
    for (good=0;good<GOODCOUNT;good++) {
        total+=weights[good]*price[good];
        weight_sum+=weights[good];
    }
    return part_of(total,100,bigger(weight_sum,1));
}

/* how much of a need 100 folks want this year. Rich folks buy more fun things, and everybody buys less of what's pricey */
int need_amount(struct county* county,int need,int folk_class,int fun_scale,const int* price) {
    int good=need_table[need].good,amount=need_for(need,folk_class);
    if (!county->have[good]||amount==0) { return 0; }
    if (good_table[good].tier==TIERFUN) { amount=amount*fun_scale/100; }
    if (good_table[good].is_crop) { amount=amount*county->taste[good]/10; } /* Tobacco catches on as folks get used to it */
    return amount*price_response(normal_price(good),price[good],good_table[good].give)/100;
}

/* cents for 100 folks of a class to get everything they need */
int need_cost(struct county* county,int folk_class,const int* price,int food_cost) {
    int n,cost=food_need[folk_class]*food_cost/100;
    for (n=0;n<NEEDCOUNT;n++) {
        if (county->have[need_table[n].good]) { cost+=need_for(n,folk_class)*price[need_table[n].good]; }
    }
    return cost;
}

/* what 100 folks with this job buy with budget cents: food first, then everyday things, then fun things.
want[] is in bushels. fed and fun say how much of the food and fun things they could get */
void folk_wants(struct county* county,int job,int budget,const int* price,const int* weights,int food_cost,int* want,int* fed,int* fun) {
    int folk_class=job_table[job].folk_class;
    int good,n,tier,weight_sum=0,appetite,food_amount,cost,got,left,fun_scale,amount;

    for (good=0;good<GOODCOUNT;good++) { want[good]=0;weight_sum+=weights[good]; }
    /* cheap food, folks eat a little more. Pricey food, they tighten their belts a little. They have to eat */
    appetite=keep_between(price_response(county->base_food_cost,food_cost,GIVELITTLE),70,150);
    food_amount=food_need[folk_class]*appetite/100;
    cost=food_amount*food_cost/100;
    got=(cost<=budget)?100:budget*100/bigger(cost,1);
    for (good=0;good<GOODCOUNT;good++) {
        if (weights[good]>0) { want[good]=food_amount*got/100*weights[good]/bigger(weight_sum,1); }
    }
    left=budget-cost*got/100;
    *fed=smaller(100,got*appetite/100);
    *fun=0;
    /* people with more money than usual buy more nice things, and less when they're short */
    cost=need_cost(county,folk_class,price,food_cost);
    fun_scale=keep_between((county->wealth[job]+((cost>0)?per_hundred(budget,cost):county->wealth[job]))/2,100,400);
    for (tier=TIEREVERY;tier<=TIERFUN;tier++) {
        cost=0;
        for (n=0;n<NEEDCOUNT;n++) {
            if (good_table[need_table[n].good].tier==tier) { cost+=need_amount(county,n,folk_class,fun_scale,price)*price[need_table[n].good]; }
        }
        got=(cost<=left)?100:bigger(left,0)*100/bigger(cost,1);
        for (n=0;n<NEEDCOUNT;n++) {
            if (good_table[need_table[n].good].tier!=tier) { continue; }
            amount=need_amount(county,n,folk_class,fun_scale,price);
            want[need_table[n].good]+=amount*got/100;
        }
        left-=cost*got/100;
        if (tier==TIERFUN) { *fun=got*fun_scale/100; }
    }
}

/* ─── one try at prices ─────────────────────────────────────────── */

/* what everybody wants at these prices, what workshops make, and what merchants ship in or out.
grown[] is what farms grew and miners dug up. supply[] comes back with what workshops made added */
void county_try(struct county* county,const int* price,const int* budget,const int* grown,const int* demand_pct,int* supply,int* demand,int* out,int* shipped) {
    int weights[GOODCOUNT],want[GOODCOUNT],input_want[GOODCOUNT],plan[JOBCOUNT],goods[3],per[3];
    int good,n,row,k,count,food_cost,fed,fun,fill,pct;

    food_weights(county,price,weights);
    food_cost=food_price(price,weights);
    for (good=0;good<GOODCOUNT;good++) { demand[good]=0;input_want[good]=0;shipped[good]=0;supply[good]=grown[good]; }
    for (n=0;n<JOBCOUNT;n++) {
        out[n]=0;plan[n]=0;
        if (county->people[n]==0) { continue; }
        folk_wants(county,n,budget[n],price,weights,food_cost,want,&fed,&fun);
        for (good=0;good<GOODCOUNT;good++) { demand[good]+=part_of(want[good],county->people[n],1000); }
    }
    for (n=0;n<JOBCOUNT;n++) {
        if (!is_workshop(n)||!county->open[n]) { continue; }
        plan[n]=part_of(county->people[n],county->output[n],1000)*run_for(county,n,price)/100*county->hold[n]/100;
        count=job_inputs(county,n,price,goods,per);
        for (k=0;k<count;k++) { input_want[goods[k]]+=plan[n]*per[k]/100; }
    }
    for (good=0;good<GOODCOUNT;good++) {
        demand[good]=part_of(demand[good]+input_want[good],demand_pct[good],100)+county->invest_cash[good]/bigger(price[good],1);
        input_want[good]=part_of(input_want[good],demand_pct[good],100);
        if (county->have[good]) { shipped[good]=ship_in(good,price[good],demand[good]); }
    }
    /* workshops make what their stuff lets them. The mill goes before the bakery so there's flour */
    for (row=0;row<JOBCOUNT;row++) {
        n=job_order[row];
        if (plan[n]==0) { continue; }
        fill=100;
        count=job_inputs(county,n,price,goods,per);
        for (k=0;k<count;k++) {
            if (input_want[goods[k]]>supply[goods[k]]+shipped[goods[k]]) {
                fill=smaller(fill,(supply[goods[k]]+shipped[goods[k]])*100/bigger(input_want[goods[k]],1));
            }
        }
        out[n]=plan[n]*fill/100;
        supply[job_table[n].makes]+=out[n];
    }
    /* merchants from the city ship in what's pricey and buy up what's cheap */
    for (good=0;good<GOODCOUNT;good++) {
        if (!county->have[good]) { continue; }
        pct=price[good]*100/world_price(good);
        shipped[good]=ship_in(good,price[good],demand[good]);
        if (pct<ship_out_pct) { shipped[good]=-part_of(supply[good],(ship_out_pct-pct)*2,100); }
    }
}

/* what the town and the city would buy of good at price p, what there'd be of it here, and what merchants would ship in.
Everything else stays at price[] */
void county_point(struct county* county,int good,int p,const int* price,const int* budget,const int* grown,const int* demand_pct,int* buying,int* local,int* imports) {
    int try_price[GOODCOUNT],supply[GOODCOUNT],demand[GOODCOUNT],shipped[GOODCOUNT],out[JOBCOUNT];
    int n;
    for (n=0;n<GOODCOUNT;n++) { try_price[n]=price[n]; }
    try_price[good]=p;
    county_try(county,try_price,budget,grown,demand_pct,supply,demand,out,shipped);
    *buying=demand[good]+((shipped[good]<0)?-shipped[good]:0);
    *local=supply[good];
    *imports=(shipped[good]>0)?shipped[good]:0;
}

/* everything a monopoly could make if it made all it can */
int full_output(struct county* county,int job,const int* price) {
    int most=part_of(county->people[job],county->output[job],1000);
    return is_workshop(job)?most*run_for(county,job,price)/100:most;
}

/* A company that does all of a job picks how much to make. Making less means it sells for more, but merchants ship
more in when it gets pricey, and folks buy less of anything that gives */
void monopoly_plan(struct county* county,int job,const int* price,const int* budget,const int* grown,const int* demand_pct) {
    const int holds[5]={ 100,85,70,55,40 };
    int lowest=trust_of(county,job)->lowest_hold;
    int good=job_table[job].makes,h,step,low,high,mid,buying,local,imports,full,sold,cost,profit,best_profit=0,best_hold=100;

    county->hold[job]=100;
    full=full_output(county,job,price);
    /* what it costs them to make a bushel: what it's made of, plus wages they don't pay when they make less */
    cost=input_cost(county,job,price)/100+normal_price(good)*MONOPOLYWAGE/100;
    for (h=0;h<5&&holds[h]>=lowest;h++) {
        sold=full*holds[h]/100;
        /* the price folks would pay for just that much, once merchants ship in their part */
        low=bigger(normal_price(good)*ship_out_pct/100,lowest_price(good));
        high=highest_price(good);
        for (step=0;step<8;step++) {
            mid=(low+high)/2;
            county_point(county,good,mid,price,budget,grown,demand_pct,&buying,&local,&imports);
            if (buying-imports>sold) { low=mid; } else { high=mid; }
        }
        profit=sold/10*((low+high)/2-cost);
        if (h==0||profit>best_profit) { best_profit=profit;best_hold=holds[h]; }
    }
    county->hold[job]=best_hold;
}

/* ─── the year ──────────────────────────────────────────────────── */

/* events can move folks in or out of town. New folks show up looking for work */
void county_match_population(struct county* county,int population) {
    int n,want=smaller(population,MAXFOLKS)*10,have=county_total(county);
    if (want>have) { county->people[JOBDRIFTERS]+=want-have;return; }
    for (n=0;n<JOBCOUNT&&have>0;n++) {
        county->people[n]-=smaller(share_of(county->people[n],have-want,have),county->people[n]);
    }
}

/* the demand and supply curves for every good, worked out at the prices the year ended at */
void county_curves(struct county* county,const int* price,const int* budget,const int* made,const int* demand_pct) {
    int good,point,buying,local,imports;
    for (good=0;good<GOODCOUNT;good++) {
        if (!county->have[good]) { continue; }
        for (point=0;point<CURVEPOINTS;point++) {
            county_point(county,good,curve_price(good,point),price,budget,made,demand_pct,&buying,&local,&imports);
            county->curve_buy[good][point]=buying;
            county->curve_sell[good][point]=local+imports;
        }
    }
    county->curves_ready=1;
}

/* about what a good would sell for if there were this many bushels of it, read off its demand curve */
int county_guess(struct county* county,int good,int bushels) {
    int point,buy,last_buy=0,last_price=0;
    if (!county->curves_ready||good==NOGOOD) { return -1; }
    for (point=0;point<CURVEPOINTS;point++) {
        /* what folks here would buy, not counting what merchants ship in */
        buy=county->curve_buy[good][point]-ship_in(good,curve_price(good,point),county->curve_buy[good][point]);
        if (buy<=bushels) {
            if (point==0) { return curve_price(good,0); }
            return last_price+part_of(curve_price(good,point)-last_price,last_buy-bushels,bigger(last_buy-buy,1));
        }
        last_buy=buy;last_price=curve_price(good,point);
    }
    return highest_price(good);
}

/* ─── who paid who ──────────────────────────────────────────────── */

/* the job that makes a good, or NOGOOD for crops */
int maker_of(int good) {
    int n;
    for (n=0;n<JOBCOUNT;n++) {
        if (job_table[n].makes==good) { return n; }
    }
    return NOGOOD;
}

/* Everything that got bought this year, to the cent. Workshops buy what they used, merchants buy what they ship out,
and people in town and the builders the bank lent to split up what's left. Every cent somebody paid, somebody got.
Sets spent[], earned[] before anybody's cut, bought[], exports, imports and what the town paid you for your crops */
void county_trade(struct county* county,const int* price,const int* budget,const int* grown,const int* rival_grown,const int* demand_pct,const int* supply,const int* out,const int* shipped) {
    int wants[JOBCOUNT][GOODCOUNT];
    int weights[GOODCOUNT],household[GOODCOUNT],used[GOODCOUNT],invest[GOODCOUNT],fill[GOODCOUNT],paid[GOODCOUNT],input_paid[JOBCOUNT],goods[3],per[3];
    int good,n,k,count,food_cost,fed,fun,exported,imported,room,sold,from_merchants,to_merchants,revenue,yours,amount,cost;
    int invest_paid=0,invest_total=0,given=0,last=NOGOOD;

    food_weights(county,price,weights);
    food_cost=food_price(price,weights);
    for (good=0;good<GOODCOUNT;good++) {
        household[good]=0;used[good]=0;paid[good]=0;county->bought[good]=0;
        invest[good]=county->invest_cash[good]/bigger(price[good],1);
    }
    for (n=0;n<JOBCOUNT;n++) {
        county->spent[n]=0;county->earned[n]=0;county->invest_spent[n]=0;input_paid[n]=0;
        for (good=0;good<GOODCOUNT;good++) { wants[n][good]=0; }
        if (county->people[n]>0) {
            folk_wants(county,n,budget[n],price,weights,food_cost,wants[n],&fed,&fun);
            for (good=0;good<GOODCOUNT;good++) {
                wants[n][good]=part_of(part_of(wants[n][good],county->people[n],1000),demand_pct[good],100);
                household[good]+=wants[n][good];
            }
        }
        if (is_workshop(n)&&out[n]>0) {
            count=job_inputs(county,n,price,goods,per);
            for (k=0;k<count;k++) {
                amount=out[n]*per[k]/100;
                used[goods[k]]+=amount;
                input_paid[n]+=amount*price[goods[k]];
                paid[goods[k]]+=amount*price[goods[k]];
            }
        }
        invest_total+=county->invest_job[n];
    }
    /* how much of what they wanted people got, in tenths of a percent */
    for (good=0;good<GOODCOUNT;good++) {
        exported=(shipped[good]<0)?-shipped[good]:0;
        imported=(shipped[good]>0)?shipped[good]:0;
        room=bigger(supply[good]-exported+imported-used[good],0);
        fill[good]=(household[good]+invest[good]>room)?per_mille(room,household[good]+invest[good]):1000;
    }
    for (n=0;n<JOBCOUNT;n++) {
        for (good=0;good<GOODCOUNT;good++) {
            if (wants[n][good]==0) { continue; }
            amount=part_of(wants[n][good],fill[good],1000);
            county->spent[n]+=amount*price[good];
            paid[good]+=amount*price[good];
            county->bought[good]+=amount;
        }
    }
    /* the timber, iron and tools the loans bought, split up by who borrowed to build */
    for (good=0;good<GOODCOUNT;good++) {
        cost=part_of(invest[good],fill[good],1000)*price[good];
        invest_paid+=cost;
        paid[good]+=cost;
    }
    for (n=0;n<JOBCOUNT;n++) {
        if (county->invest_job[n]<=0) { continue; }
        county->invest_spent[n]=part_of(invest_paid,per_mille(county->invest_job[n],invest_total),1000);
        given+=county->invest_spent[n];
        last=n;
    }
    if (last!=NOGOOD) { county->invest_spent[last]+=invest_paid-given; }
    for (n=0;n<JOBCOUNT;n++) { county->spent[n]+=county->invest_spent[n]; }

    /* whoever made it gets paid for it. Merchants get paid for what they shipped in, and pay for what they ship out */
    county->exports=0;county->imports=0;county->player_out=0;
    for (good=0;good<GOODCOUNT;good++) {
        exported=(shipped[good]<0)?-shipped[good]:0;
        imported=(shipped[good]>0)?shipped[good]:0;
        sold=used[good]+county->bought[good]+part_of(invest[good],fill[good],1000);
        from_merchants=smaller(imported,sold);
        to_merchants=part_of(paid[good],per_mille(from_merchants,sold),1000);
        revenue=paid[good]-to_merchants+exported*price[good];
        county->imports+=to_merchants;
        county->exports+=exported*price[good];
        if (good_table[good].is_crop) {
            /* your farms grew some of it, so you get your part */
            yours=part_of(revenue,per_mille(grown[good]-rival_grown[good],grown[good]),1000);
            county->player_out+=yours;
            county->earned[JOBFARMHANDS]+=revenue-yours;
        } else {
            n=maker_of(good);
            if (n!=NOGOOD) { county->earned[n]+=revenue; } else { county->imports+=revenue; }
        }
    }
    for (n=0;n<JOBCOUNT;n++) { county->earned[n]-=input_paid[n]; }
}

/* Everything gets made, priced and sold. grown[] is what all the farms grew in bushels and rival_grown[] the rival
farms' part of it. demand_pct[] is 100 for every good unless an event changed how much folks want something */
void county_year(struct county* county,struct crop* crops,const int* grown,const int* rival_grown,const int* demand_pct,int population,int year) {
    int price[GOODCOUNT],made[GOODCOUNT],supply[GOODCOUNT],demand[GOODCOUNT],shipped[GOODCOUNT],weights[GOODCOUNT],want[GOODCOUNT];
    int budget[JOBCOUNT],out[JOBCOUNT],base_need[FOLKCLASSES],need_now[FOLKCLASSES];
    int *earned=county->earned;
    int good,n,round,buying,selling,new_price,food_cost,food_wanted=0,food_got=0,food_fill,fed,fun,capacity,cut,step;

    county->news_count=0;
    for (n=0;n<JOBCOUNT;n++) { county->moved[n]=0; }
    county_tastes(county,crops);
    county_open_up(county,crops,1);
    county_match_population(county,population);

    for (good=0;good<GOODCOUNT;good++) { price[good]=normal_price(good); }
    food_weights(county,price,weights);
    county->base_food_cost=food_price(price,weights);
    for (n=0;n<FOLKCLASSES;n++) { base_need[n]=need_cost(county,n,price,county->base_food_cost); }
    /* what everybody spends comes from the money they have. Before the bank opens it goes by how they've been doing */
    for (n=0;n<JOBCOUNT;n++) { budget[n]=(county->bank.money>0)?county->budget[n]:base_need[job_table[n].folk_class]*county->wealth[n]/100; }

    for (good=0;good<GOODCOUNT;good++) { made[good]=grown[good]; }
    for (n=0;n<JOBCOUNT;n++) {
        if (job_table[n].makes!=NOGOOD&&!is_workshop(n)) {
            made[job_table[n].makes]=part_of(county->people[n],county->output[n],1000)*rand_range(90,110)/100;
        }
    }
    for (good=0;good<GOODCOUNT;good++) {
        county->last_price[good]=county->price[good];
        price[good]=county->have[good]?county->price[good]:normal_price(good);
    }

    /* monopolies decide how much to hold back, going by last year's prices */
    for (n=0;n<JOBCOUNT;n++) {
        county->hold[n]=100;
        if (county->monopoly[n]&&county->open[n]&&county->people[n]>0) { monopoly_plan(county,n,price,budget,made,demand_pct); }
        if (job_table[n].makes!=NOGOOD&&!is_workshop(n)) { made[job_table[n].makes]=made[job_table[n].makes]*county->hold[n]/100; }
    }

    /* the town tries prices until what folks want about matches what there is */
    for (round=0;round<CLEARROUNDS;round++) {
        county_try(county,price,budget,made,demand_pct,supply,demand,out,shipped);
        for (good=0;good<GOODCOUNT;good++) {
            if (!county->have[good]) { continue; }
            buying=demand[good]+((shipped[good]<0)?-shipped[good]:0);
            selling=bigger(supply[good]+((shipped[good]>0)?shipped[good]:0),1);
            county->round_price[good][round]=price[good];
            county->round_buy[good][round]=buying;
            /* big jumps at first, then smaller and smaller so it settles down instead of bouncing */
            step=4+30*(CLEARROUNDS-1-round)/(CLEARROUNDS-1);
            new_price=keep_between(next_try(price[good],buying,selling),price[good]*100/(100+step),price[good]*(100+step)/100+1);
            price[good]=keep_between(new_price,lowest_price(good),highest_price(good));
        }
    }
    county_try(county,price,budget,made,demand_pct,supply,demand,out,shipped);

    /* everybody pays for what they got, to the cent */
    county_trade(county,price,budget,grown,rival_grown,demand_pct,supply,out,shipped);
    /* the rich people who own the land get rent from the rival farms */
    cut=bigger(part_of(earned[JOBFARMHANDS],RENTCUT,100),0);
    earned[JOBFARMHANDS]-=cut;earned[JOBRICHFOLKS]+=cut;
    for (n=0;n<JOBCOUNT;n++) {
        good=job_table[n].makes;
        if (good==NOGOOD) { continue; }
        if (is_workshop(n)) {
            /* and the rich people who own the workshops keep part of the profit */
            if (earned[n]>0) { cut=part_of(earned[n],OWNERCUT,100);earned[n]-=cut;earned[JOBRICHFOLKS]+=cut; }
            capacity=part_of(county->people[n],county->output[n],1000);
            county->run[n]=(capacity>0)?smaller(out[n]*100/capacity,100):0;
        } else {
            county->run[n]=county->hold[n];
        }
        /* the company keeps most of what a monopoly makes */
        if (county->monopoly[n]&&earned[n]>0) { cut=part_of(earned[n],MONOPOLYCUT,100);earned[n]-=cut;earned[JOBRICHFOLKS]+=cut; }
    }
    /* the general store takes its cut of what everybody makes, and the church gets the rich to feed the drifters a little */
    for (n=0;n<JOBCOUNT;n++) {
        if (n==JOBSHOPKEEPERS||earned[n]<=0) { continue; }
        cut=part_of(earned[n],SHOPCUT,100);earned[n]-=cut;earned[JOBSHOPKEEPERS]+=cut;
    }
    food_weights(county,price,weights);
    food_cost=food_price(price,weights);
    for (n=0;n<FOLKCLASSES;n++) { need_now[n]=need_cost(county,n,price,food_cost); }
    county->poor_need=need_now[CLASSPOOR];
    cut=smaller(part_of(need_now[CLASSPOOR],county->people[JOBDRIFTERS],1000)*30/100,bigger(earned[JOBRICHFOLKS],0)/3);
    earned[JOBRICHFOLKS]-=cut;earned[JOBDRIFTERS]+=cut;

    /* how much of the food folks wanted they could get */
    for (good=0;good<GOODCOUNT;good++) {
        if (good_table[good].tier!=TIERFOOD||!county->have[good]) { continue; }
        food_wanted+=demand[good];
        food_got+=smaller(demand[good],supply[good]+((shipped[good]>0)?shipped[good]:0));
    }
    food_fill=(food_wanted>0)?per_hundred(food_got,food_wanted):100;
    for (n=0;n<JOBCOUNT;n++) {
        folk_wants(county,n,budget[n],price,weights,food_cost,want,&fed,&fun);
        county->fed[n]=fed*food_fill/100;
        county->fun[n]=fun;
        if (county->people[n]>0) {
            county->pay[n]=per_hundred(earned[n],part_of(need_now[job_table[n].folk_class],county->people[n],1000));
            county->wealth[n]=keep_between((county->wealth[n]*2+county->pay[n])/3,20,400);
        }
    }
    for (good=0;good<GOODCOUNT;good++) {
        county->price[good]=price[good];
        county->made[good]=supply[good];
        county->wanted[good]=demand[good];
        county->shipped[good]=shipped[good];
    }
    county_curves(county,price,budget,made,demand_pct);

    /* where every good ended up this year, for the dots on the Curves screen */
    for (n=PASTYEARS-1;n>0;n--) {
        county->past_year[n]=county->past_year[n-1];
        for (good=0;good<GOODCOUNT;good++) {
            county->past_price[n][good]=county->past_price[n-1][good];
            county->past_east[n][good]=county->past_east[n-1][good];
            county->past_sold[n][good]=county->past_sold[n-1][good];
        }
    }
    county->past_year[0]=year;
    for (good=0;good<GOODCOUNT;good++) {
        county->past_price[0][good]=county->have[good]?price[good]:0;
        county->past_east[0][good]=world_price(good);
        county->past_sold[0][good]=supply[good]+((shipped[good]>0)?shipped[good]:0);
    }
    county->past_count=smaller(county->past_count+1,PASTYEARS);
}

/* ─── between years ─────────────────────────────────────────────── */

/* how hungry the town is, from 0 (everybody ate) to 100 */
int county_hungry(struct county* county) {
    int n,total=county_total(county),hungry=0;
    for (n=0;n<JOBCOUNT;n++) { hungry+=part_of(county->people[n],100-county->fed[n],100); }
    return per_hundred(hungry,total);
}

/* folks show up for a job, or leave it to drift around town. Less than 0 moves them to the Drifters */
void county_add_folks(struct county* county,int job,int tenths) {
    if (tenths<0) {
        tenths=smaller(-tenths,county->people[job]);
        county->people[job]-=tenths;county->people[JOBDRIFTERS]+=tenths;
        county->moved[job]-=tenths;
        return;
    }
    county->people[job]+=tenths;
    county->moved[job]+=tenths;
}

/* Big companies buy out everybody else doing a job, and the governor busts them up. Folks get mad a lot faster when it's
pricey, and some companies have the governor in their pocket */
void county_monopolies(struct county* county) {
    int n,good,angry,odds,count=0;
    for (n=0;n<JOBCOUNT;n++) {
        if (!county->monopoly[n]) { continue; }
        county->monopoly[n]++;
        good=job_table[n].makes;
        angry=county->price[good]*100/normal_price(good)>=160;
        odds=bigger((angry?250:70)*trust_of(county,n)->bust/100,10);
        if (!county->open[n]||county->people[n]==0||rand_range(1,1000)<=odds) {
            county->monopoly[n]=0;
            county->hold[n]=100;
            if (angry) { county_news(county,"People got fed up with ",trust_name(county,n),"'s prices. The governor busted it up.",""); }
            else { county_news(county,"The governor busted up ",trust_name(county,n),". Prices should come back down.",""); }
        } else {
            count++;
        }
    }
    if (count>=MAXMONOPOLIES||county->wealth[JOBRICHFOLKS]<150||rand_range(1,100)>14) { return; }
    n=rand_range(1,JOBSHOPKEEPERS);
    if (n==JOBSHOPKEEPERS) { n=JOBSTEELWORKERS; }
    if (trust_name(county,n)==NULL||!county->open[n]||county->people[n]<30||county->monopoly[n]) { return; }
    county->monopoly[n]=1;
    county_news(county,trust_name(county,n)," bought out all the other ",job_table[n].name,". Now they set the price.");
}

/* drifters take any job that pays all right, a few a year. Farm work has to pay better than all right since there's
always more of them. Some drifters give up and move on to the next town */
void county_hire_drifters(struct county* county) {
    int room[JOBCOUNT];
    int n,total_room=0,looking=county->people[JOBDRIFTERS]*30/100,hired;
    for (n=0;n<JOBCOUNT;n++) {
        room[n]=0;
        if (n==JOBRICHFOLKS||n==JOBDRIFTERS||!county->open[n]) { continue; }
        if (county->wealth[n]>=((n==JOBFARMHANDS)?110:95)) { room[n]=county->people[n]*4/100+10; }
        total_room+=room[n];
    }
    hired=smaller(looking,total_room);
    for (n=0;n<JOBCOUNT;n++) {
        if (room[n]==0) { continue; }
        county->people[n]+=share_of(room[n],hired,total_room);
        county->people[JOBDRIFTERS]-=share_of(room[n],hired,total_room);
    }
    county->people[JOBDRIFTERS]-=county->people[JOBDRIFTERS]*8/100;
}

/* moves tenths of a person from a job to the Drifters without counting it as moving yet. county_plan counts it */
void lay_off(struct county* county,int job,int tenths) {
    tenths=keep_between(tenths,0,county->people[job]);
    county->people[job]-=tenths;
    county->people[JOBDRIFTERS]+=tenths;
}

/* Jobs grow with what the bank lent to build with: a new job costs about 3 years of a poor person's living in timber,
iron and tools. Drifters get the new jobs first. Pay doesn't come down as fast as prices do, so when prices come in lower
than everybody expected, shops and workshops can't afford everybody and let some go. When prices come in higher, they
hire. That's the Phillips curve. Workshops that hardly have anything to work on let people go too */
void county_jobs(struct county* county) {
    int n,tenths,hired,total=0,surprise=county->bank.surprise,cost=bigger(county->poor_need*3/100,1);
    for (n=0;n<JOBCOUNT;n++) {
        if (n==JOBRICHFOLKS||n==JOBDRIFTERS||!county->open[n]||county->people[n]==0) { continue; }
        if (county->invest_spent[n]>0) {
            tenths=smaller(county->invest_spent[n]/cost*10,county->people[n]/5);
            hired=smaller(tenths,county->people[JOBDRIFTERS]);
            county->people[JOBDRIFTERS]-=hired;
            county->people[n]+=tenths;
        }
        if (surprise<-20) { lay_off(county,n,part_of(county->people[n],smaller((-surprise-20)/3,40),1000)); }
        if (is_workshop(n)&&county->run[n]<60) { lay_off(county,n,part_of(county->people[n],(60-county->run[n])/4,100)); }
        total+=county->people[n];
    }
    if (surprise>20&&total>0) {
        hired=part_of(county->people[JOBDRIFTERS],smaller((surprise-20)*6,500),1000);
        for (n=0;n<JOBCOUNT;n++) {
            if (n==JOBRICHFOLKS||n==JOBDRIFTERS||!county->open[n]) { continue; }
            tenths=share_of(hired,county->people[n],total);
            county->people[n]+=tenths;
            county->people[JOBDRIFTERS]-=tenths;
        }
    }
    /* the Phillips curve goes by the drifters after everybody got let go or hired */
    county->bank.past_drifters[0]=per_mille(county->people[JOBDRIFTERS],bigger(county_total(county),1));
}

/* The town grows by growth folks for every 1000. Then folks switch jobs and the rich get richer, or don't.
Sets the population and how many rival farms there are */
void county_plan(struct county* county,int growth,int* population,int* rival_total) {
    int leave[JOBCOUNT],room[JOBCOUNT],before[JOBCOUNT];
    int n,workers=0,average=0,gap,total_leave=0,total_room=0,moving,best=JOBFARMHANDS,target,change;

    if (county_total(county)/10>=MAXFOLKS&&growth>0) { growth=0; }
    for (n=0;n<JOBCOUNT;n++) {
        before[n]=county->people[n];
        county->people[n]+=part_of(county->people[n],growth,1000);
    }

    /* folks drift from jobs that pay worse than average toward ones that pay better */
    for (n=0;n<JOBCOUNT;n++) {
        leave[n]=0;room[n]=0;
        if (n==JOBRICHFOLKS||n==JOBDRIFTERS||!county->open[n]) { continue; }
        workers+=county->people[n];
        average+=part_of(county->people[n],county->wealth[n],100);
        if (county->wealth[n]>county->wealth[best]) { best=n; }
    }
    average=per_hundred(average,workers);
    for (n=0;n<JOBCOUNT;n++) {
        if (n==JOBRICHFOLKS||n==JOBDRIFTERS||!county->open[n]) { continue; }
        gap=(county->wealth[n]-average)*100/bigger(average,1);
        if (gap<-10) { leave[n]=county->people[n]*smaller(8,-gap/5)/100; }
        if (gap>10) { room[n]=county->people[n]*smaller(15,gap/4)/100+20; }
        total_leave+=leave[n];
        total_room+=room[n];
    }
    if (total_room==0) { room[best]=1;total_room=1; }
    moving=smaller(total_leave,total_room);
    for (n=0;n<JOBCOUNT;n++) {
        county->people[n]-=smaller(share_of(leave[n],moving,bigger(total_leave,1)),county->people[n]);
    }
    for (n=0;n<JOBCOUNT;n++) {
        county->people[n]+=share_of(room[n],moving,total_room);
    }
    county_hire_drifters(county);
    county_jobs(county);
    for (n=0;n<JOBCOUNT;n++) {
        change=county->people[n]-before[n];
        county->moved[n]+=change;
        if (n!=JOBDRIFTERS&&n!=JOBFARMHANDS&&change>bigger(100,before[n]/6)) {
            county_news(county,"Lots of people went to work as ",job_table[n].name," this year.","");
        }
    }

    /* rich folks who lost their money have to run a shop. Rich folks doing great have kids who stay rich */
    if (county->wealth[JOBRICHFOLKS]<150) {
        moving=county->people[JOBRICHFOLKS]*5/100;
        county->people[JOBRICHFOLKS]-=moving;county->people[JOBSHOPKEEPERS]+=moving;
        if (moving>=10) { county_news(county,"Some rich people went broke and had to go work at the general store.","","",""); }
    } else if (county->wealth[JOBRICHFOLKS]>350) {
        moving=smaller(county->people[JOBRICHFOLKS]*3/100,county->people[JOBSHOPKEEPERS]/10);
        county->people[JOBRICHFOLKS]+=moving;county->people[JOBSHOPKEEPERS]-=moving;
    }

    county_monopolies(county);

    *population=county_total(county)/10;
    /* rival farms follow the farmhands */
    target=county->people[JOBFARMHANDS]/bigger(county->farmhands_per_farm,1);
    if (*rival_total<target) { *rival_total+=smaller(3,target-*rival_total); }
    if (*rival_total>target) { *rival_total-=smaller(3,*rival_total-target); }
    if (*rival_total<1) { *rival_total=1; }
}

/* Before you show up the town has been going a while. Works out how much each job makes so it earns a living at normal
prices, and how many folks do each job so there's about enough of everything. Sets the rival farms to grow what the town eats */
void county_settle(struct county* county,struct crop* crops,int* population,int* rival_total) {
    int weights[GOODCOUNT],demand[GOODCOUNT],want[GOODCOUNT],goods[3],per[3],base_need[FOLKCLASSES];
    int n,row,k,good,loop,count,folk_class,pop=smaller(*population,MAXFOLKS)*10,total=1,wage,value,made,fed,fun,crop_count=0,crop_sum=0,scale;
    struct crop *crop_iter;

    mem_set(county,0,sizeof(struct county));
    for (good=0;good<GOODCOUNT;good++) { county->price[good]=normal_price(good);county->last_price[good]=county->price[good]; }
    for (n=0;n<JOBCOUNT;n++) {
        county->wealth[n]=start_wealth[job_table[n].folk_class];
        county->run[n]=100;county->fed[n]=100;county->fun[n]=100;county->pay[n]=county->wealth[n];county->hold[n]=100;
    }
    county_tastes(county,crops);
    county_open_up(county,crops,0);
    food_weights(county,county->price,weights);
    county->base_food_cost=food_price(county->price,weights);
    for (n=0;n<FOLKCLASSES;n++) { base_need[n]=need_cost(county,n,county->price,county->base_food_cost); }

    /* every job makes just enough to live at normal prices, a little more for the middle class */
    for (n=0;n<JOBCOUNT;n++) {
        good=job_table[n].makes;
        if (good==NOGOOD) { continue; }
        folk_class=job_table[n].folk_class;
        wage=base_need[folk_class]*start_wealth[folk_class]/100;
        value=normal_price(good)*100-input_cost(county,n,county->price);
        if (is_workshop(n)) { value=value*(100-OWNERCUT)/100; }
        value=value*(100-SHOPCUT)/100;
        county->output[n]=wage*100/bigger(value,1);
    }
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) { crop_sum+=crop_iter->base_price*FARMPREMIUM/100;crop_count++; }
    /* a farm's crops pay this many tenths of a farmhand */
    county->farmhands_per_farm=crop_sum/bigger(crop_count,1)*(100-SHOPCUT)*(100-RENTCUT)*10/bigger(base_need[CLASSPOOR]*start_wealth[CLASSPOOR]/100,1);

    county->people[JOBSHOPKEEPERS]=pop*40/1000;
    county->people[JOBRICHFOLKS]=pop*25/1000;
    county->people[JOBDRIFTERS]=pop*20/1000;
    for (loop=0;loop<30;loop++) {
        for (good=0;good<GOODCOUNT;good++) { demand[good]=0; }
        for (n=0;n<JOBCOUNT;n++) {
            folk_wants(county,n,base_need[job_table[n].folk_class]*county->wealth[n]/100,county->price,weights,county->base_food_cost,want,&fed,&fun);
            for (good=0;good<GOODCOUNT;good++) { demand[good]+=part_of(want[good],county->people[n],1000); }
        }
        /* the last workshops first, so what they need counts for the ones before them */
        for (row=JOBCOUNT-1;row>=0;row--) {
            n=job_order[row];
            good=job_table[n].makes;
            if (good==NOGOOD||!county->open[n]) { continue; }
            made=demand[good];
            county->people[n]=made*1000/bigger(county->output[n],1);
            count=job_inputs(county,n,county->price,goods,per);
            for (k=0;k<count;k++) { demand[goods[k]]+=made*per[k]/100; }
        }
        made=0;
        for (good=0;good<GOODCOUNT;good++) {
            if (good_table[good].is_crop) { made+=demand[good]; }
        }
        county->people[JOBFARMHANDS]=made*county->farmhands_per_farm/100;
        total=bigger(county_total(county),1);
        scale=part_of(pop,1000,total);
        for (n=0;n<JOBCOUNT;n++) {
            if (n!=JOBSHOPKEEPERS&&n!=JOBRICHFOLKS&&n!=JOBDRIFTERS) { county->people[n]=part_of(county->people[n],scale,1000); }
        }
    }
    *rival_total=0;
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        good=good_for_crop(crop_iter);
        if (good==NOGOOD) { continue; }
        county->wanted[good]=part_of(demand[good],scale,1000);
        county->made[good]=county->wanted[good];
        crop_iter->rival_farms=bigger(1,(county->wanted[good]+50)/100);
        *rival_total+=crop_iter->rival_farms;
    }
    /* you have the one farm, so the rivals leave room for it */
    if (crops->rival_farms>1) { crops->rival_farms--;(*rival_total)--; }
    county->farmhands_per_farm=bigger(county->people[JOBFARMHANDS]/bigger(*rival_total,1),1);
    for (good=0;good<GOODCOUNT;good++) {
        if (!good_table[good].is_crop) { county->wanted[good]=part_of(demand[good],scale,1000);county->made[good]=county->wanted[good]; }
    }
    *population=county_total(county)/10;
    trusts_draw(county);
    county->settled=1;
}

/* after loading a save: what's around and what folks like, which the save doesn't keep */
void county_refresh(struct county* county,struct crop* crops) {
    county_tastes(county,crops);
    county_open_up(county,crops,0);
}

#endif
