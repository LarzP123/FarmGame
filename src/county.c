#ifndef COUNTY
#define COUNTY

#include "gfx.c"

/* The town as an economy: what everybody makes, buys and earns, prices, and the bank */

/* ═══ graphs and the Year Report ════════════════════════════════════════ */

extern unsigned long get_rand(void);
extern void set_rand(unsigned long seed);
extern void swap_rand(void);

/* ═══ text, and things that last a while ════════════════════════════════ */

/*
Effects are things that last a while after a random event, like a drought or a bank loan.
They're kept in a linked list and every year their duration ticks down until they go away.
target says what they hit: a farm's letter, a crop's spot in the crop list, or ALLTARGETS for everything.
Percent effects stack by multiplying, so two 50% harvests makes a 25% harvest.
Effects that last EFFECTFOREVER years never tick down. Something has to end them, like buying an Aqueduct.
*/

#define ALLTARGETS -1
#define EFFECTFOREVER 999
#define EFFECTWAR 99    /* lasts as long as a war goes. politics.c puts it back to 99 every year until the war's over */

/* farm effects. target is a farm's letter */
#define EFFECTDROUGHT 0   /* the farm makes $0 */
#define EFFECTHARVEST 1   /* the farm makes magnitude percent of normal */
/* crop effects. target is the crop's spot in the list */
#define EFFECTBUGS 2      /* nobody can plant it, and rivals only harvest half */
#define EFFECTBLIGHT 3    /* it rots in the field. Your farms make $0 from it and rivals only harvest half */
#define EFFECTDEMAND 4    /* townsfolk want magnitude percent of what they normally do */
#define EFFECTCRASH 5     /* it sells for $0 */
#define EFFECTRIVALS 6    /* rivals and merchants bring in magnitude percent of what they normally do */
/* everything effects */
#define EFFECTLOAN 7      /* pay magnitude every year */
#define EFFECTLANDPRICE 8 /* farms cost magnitude more to buy and sell */
#define EFFECTWEATHER 9   /* everybody's harvest weather is magnitude percent of normal */
#define EFFECTEXPENSES 10 /* every farm costs magnitude more to run each year */
/* another farm effect. It's like a drought, but an Aqueduct fixes it */
#define EFFECTNOWATER 11  /* the farm makes $0 */

#define EFFECTNAMELEN 32

struct effect {
    int category;
    int duration;  /* years left */
    int magnitude;
    int target;
    char name[EFFECTNAMELEN]; /* a copy, not a pointer, so it can be saved and loaded */
    struct effect* next_effect;
};

/* ─── text building, used for event and effect text ─────────────── */

void text_add(char* text,const char* add) {
    copy_string(text+my_strlen(text),(char*)add);
}

void text_add_int(char* text,int num) {
    char num_buf[12];
    int_to_str(num,num_buf);
    text_add(text,num_buf);
}

void text_add_char(char* text,char add) {
    char char_buf[2];
    char_buf[0]=add;char_buf[1]='\0';
    text_add(text,char_buf);
}

/* builds "1-New Game, 2-How to Play. What do: " */
void options_prompt(char* prompt,const char** options,int option_count) {
    int n;
    prompt[0]='\0';
    for (n=0;n<option_count;n++) {
        if (n>0) { text_add(prompt,", "); }
        text_add_int(prompt,n+1);text_add(prompt,"-");text_add(prompt,tr(options[n]));
    }
    text_add(prompt,". ");text_add(prompt,tr("What do"));text_add(prompt,": ");
}

/* ─── effects ──────────────────────────────────────────────────── */

struct effect* add_effect(struct effect* effects,int category,int duration,int magnitude,int target,const char* name) {
    struct effect *new_effect;
    /* the same thing twice just lasts longer. The creek can't dry up while it's dry */
    for (new_effect=effects;new_effect!=NULL;new_effect=new_effect->next_effect) {
        if (new_effect->category!=category||new_effect->target!=target||new_effect->magnitude!=magnitude||!same_text(new_effect->name,name)) { continue; }
        if (new_effect->duration!=EFFECTFOREVER&&(duration==EFFECTFOREVER||duration>new_effect->duration)) { new_effect->duration=duration; }
        return effects;
    }
    new_effect=(struct effect*)mem_alloc(sizeof(struct effect));
    new_effect->category=category;
    new_effect->duration=duration;
    new_effect->magnitude=magnitude;
    new_effect->target=target;
    if (my_strlen(name)<EFFECTNAMELEN) { copy_string(new_effect->name,(char*)name); } else { copy_string(new_effect->name,"Something"); }
    new_effect->next_effect=effects;
    return new_effect;
}

int effect_hits(struct effect* effect,int category,int target) {
    return effect->category==category&&(effect->target==target||effect->target==ALLTARGETS||target==ALLTARGETS);
}

int effect_active(struct effect* effects,int category,int target) {
    while (effects!=NULL) {
        if (effect_hits(effects,category,target)) { return 1; }
        effects=effects->next_effect;
    }
    return 0;
}

int effect_total(struct effect* effects,int category,int target) {
    int total=0;
    while (effects!=NULL) {
        if (effect_hits(effects,category,target)) { total+=effects->magnitude; }
        effects=effects->next_effect;
    }
    return total;
}

int effect_percent(struct effect* effects,int category,int target,int value) {
    while (effects!=NULL) {
        if (effect_hits(effects,category,target)) { value=value*effects->magnitude/100; }
        effects=effects->next_effect;
    }
    return value;
}

int effect_targets_farm(int category) {
    return category==EFFECTDROUGHT||category==EFFECTHARVEST||category==EFFECTNOWATER;
}

int effect_targets_crop(int category) {
    return category>=EFFECTBUGS&&category<=EFFECTRIVALS;
}

struct crop* crop_at(struct crop* crops,int index) {
    while (crops!=NULL&&index-->0) { crops=crops->next_crop; }
    return crops;
}

/* builds something like "Drought on Farm B (2 years left)" */
void effect_description(char* text,struct effect* effect,struct crop* crops) {
    struct crop *target_crop;
    text[0]='\0';
    text_add(text,effect->name);
    if (effect->target!=ALLTARGETS&&effect_targets_farm(effect->category)) {
        text_add(text," ");text_add(text,tr("on Farm"));text_add(text," ");
        text_add_char(text,(char)effect->target);
    }
    target_crop=crop_at(crops,effect->target);
    if (effect->target!=ALLTARGETS&&effect_targets_crop(effect->category)&&target_crop!=NULL) {
        text_add(text," (");text_add(text,tr(target_crop->name));text_add(text,")");
    }
    if (effect->category==EFFECTLOAN) { text_add(text,": $");text_add_int(text,effect->magnitude);text_add(text," ");text_add(text,tr("a year")); }
    if (effect->category==EFFECTLANDPRICE) {
        text_add(text,": ");text_add(text,tr("farms"));text_add(text,(effect->magnitude>=0)?" +$":" -$");text_add_int(text,abs_val(effect->magnitude));
    }
    if (effect->category==EFFECTEXPENSES) {
        text_add(text,": ");text_add(text,(effect->magnitude>=0)?"+$":"-$");text_add_int(text,abs_val(effect->magnitude));text_add(text," ");text_add(text,tr("per farm"));
    }
    if (effect->category==EFFECTDEMAND||effect->category==EFFECTRIVALS||effect->category==EFFECTWEATHER) {
        text_add(text,effect->category==EFFECTDEMAND?": people want ":effect->category==EFFECTRIVALS?": other farms bring in ":": harvests are ");
        text_add_int(text,effect->magnitude);text_add(text,"% of normal");
    }
    if (effect->duration>=EFFECTFOREVER) {
        text_add(text," - ");text_add(text,tr("until you do something about it"));
    } else if (effect->duration>=EFFECTWAR-1) {
        text_add(text," - ");text_add(text,tr("while the war goes on"));
    } else if (effect->duration==1) {
        text_add(text," - ");text_add(text,tr("this year"));
    } else {
        text_add(text," - ");text_add_int(text,effect->duration);text_add(text," ");text_add(text,tr("years left"));
    }
}

void print_effects(struct effect* effects,struct crop* crops) {
    char text[200];
    if (effects!=NULL) { say("Ongoing:\n"); }
    while (effects!=NULL) {
        effect_description(text,effects,crops);
        say(" ~ ");say(text);say("\n");
        effects=effects->next_effect;
    }
}

/* every effect gets one year closer to ending. Returns the new start of the list */
struct effect* tick_effects(struct effect* effects) {
    struct effect *effect_iter=effects,*prev_effect=NULL,*next;
    while (effect_iter!=NULL) {
        next=effect_iter->next_effect;
        if (effect_iter->duration<EFFECTFOREVER) { effect_iter->duration--; }
        if (effect_iter->duration<=0) {
            if (effect_iter->duration==0) {
                say(effect_iter->name);say(" is over.\n");
            }
            if (prev_effect==NULL) { effects=next; } else { prev_effect->next_effect=next; }
            mem_free(effect_iter);
        } else {
            prev_effect=effect_iter;
        }
        effect_iter=next;
    }
    return effects;
}

/* gets rid of every effect in a category that hits target. Returns the new start of the list */
struct effect* remove_effects(struct effect* effects,int category,int target) {
    struct effect *effect_iter=effects,*prev_effect=NULL,*next;
    while (effect_iter!=NULL) {
        next=effect_iter->next_effect;
        if (effect_iter->category==category&&effect_iter->target==target) {
            if (prev_effect==NULL) { effects=next; } else { prev_effect->next_effect=next; }
            mem_free(effect_iter);
        } else {
            prev_effect=effect_iter;
        }
        effect_iter=next;
    }
    return effects;
}

/* a farm got sold or wrecked. Its letter might get used again, so nothing should stick around for it */
struct effect* forget_farm(struct effect* effects,char name) {
    effects=remove_effects(effects,EFFECTDROUGHT,name);
    effects=remove_effects(effects,EFFECTHARVEST,name);
    return remove_effects(effects,EFFECTNOWATER,name);
}

/* forever effects in a category start counting down. Returns how many there were */
int end_forever_effects(struct effect* effects,int category,int duration) {
    int count=0;
    for (;effects!=NULL;effects=effects->next_effect) {
        if (effects->category==category&&effects->duration>=EFFECTFOREVER) { effects->duration=duration;count++; }
    }
    return count;
}

/* ═══ the town's economy ════════════════════════════════════════════════ */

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
economy numbers get worked out by economy_record in county.c. It's all ints, and save.c counts on that */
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
    int openings[ECONOMYYEARS]; /* tenths of a percent: jobs with nobody in them, out of every job there is */
    int drifters[ECONOMYYEARS]; /* tenths of a percent of people without one */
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
as what things cost in 1800. county.c runs it */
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

int roll_pct(int pct) { return rand_range(1,100)<=pct; }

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

/* ═══ the bank ══════════════════════════════════════════════════════════ */

/*
The town's money and its bank.
- Money: every job has cash, in their pockets or in the bank. Every year they spend some of what they have. Poor people
  spend it fast since they live hand to mouth, and rich people sit on more of it. How many times a dollar gets spent in a
  year is the velocity of money. The money supply times the velocity is everything people bought, and that's the prices
  times what they got (MV = PQ). More money going around than there is to buy and prices go up: inflation. Less, and
  they come down: deflation.
- Prices: the price level is what the money in town can pay for: the money times how fast it gets spent, over how much
  the town makes. Every good's normal price goes with it, and then every good goes above or below normal with how much
  of it there is. Everybody expects prices to keep going about how they've been going.
- The bank: people keep some of their money in the bank, and the bank pays them interest on it. It lends to anybody who
  wants to build, and to anybody who spent more than they had. A loan is brand new money. Paying it back makes the money
  go away again. Loans get paid back over LOANYEARS years, plus interest.
- Interest: the rate is wherever what everybody wants to borrow matches what the bank will lend. People want to borrow more
  when their job pays well, and when the rate is low next to how fast they think prices are going up. Borrowing at 6% when
  prices go up 5% a year is almost free. The bank lends more at a higher rate, as long as it has the deposits and enough
  of its own money to back it.
- Defaults: when somebody can't pay back a loan, the bank loses money. If its own money runs out, it fails and people lose
  part of what they had in it. That money is just gone. People get scared and hoard what they have left, so they spend less,
  prices fall, and loans in dollars are worth more than when people borrowed them, so more people can't pay. That's a
  depression.
- Back east: merchants come from back east, so prices back east decide what's pricey or cheap to them. When prices in town
  are higher than back east, people buy from back east instead and money leaves town until prices come back down. When
  they're lower, back east buys from town and money comes in. Prices back east go about like prices around the country did
  in the 1800s: mostly down, except they go way up in wars (politics.c) and take years to come back down.
- Every cent is counted. The ledger says where every cent that came into town or left it went, and the money supply at
  the end of the year is always what it was plus the ledger.
- Jobs: county_jobs in county.c. Pay doesn't come down as fast as prices, so prices coming in lower than everybody
  expected costs people their jobs. That's the Phillips curve.
*/

#define LEDGERSOLD 0      /* merchants paid for what they shipped out */
#define LEDGERBOUGHT 1    /* and got paid for what they shipped in */
#define LEDGEREAST 2      /* trade with back east */
#define LEDGERTOYOU 3     /* the town paid you for crops */
#define LEDGERFROMYOU 4   /* you paid the town */
#define LEDGERLENT 5
#define LEDGERREPAID 6
#define LEDGERINTEREST 7  /* interest people paid the bank */
#define LEDGERDEPOSITS 8  /* interest the bank paid on deposits */
#define LEDGERDIVIDENDS 9 /* the bank paid its owners */
#define LEDGERLOST 10     /* lost when a bank failed */
#define LEDGERNEWBANK 11  /* rich people put into a new bank */

#define LOANYEARS 5
#define DEBTYEARS 3       /* the bank writes off what anybody owes over this many years of what they make */
#define LENDSHARE 80      /* percent of its deposits a steady bank will lend out. A careful one lends less and a bold one more */
#define CAPITALTIMES 10   /* and it lends at most this many times its own money */
#define BANKCAPITAL 10    /* percent of its deposits the bank keeps of its own money. It pays the rest to its owners */
#define USURY 120         /* the law won't let the bank charge you more than 12% */
#define DEPOSITPAY 20     /* percent of the loan rate the bank pays on deposits */
#define BUILDSHARE 80     /* percent of a loan that goes into timber, iron and tools */
#define EASTPULL 250      /* how fast money comes or goes from back east: tenths of a percent of the money a year for every percent prices are off */
#define FAILLOSS 35       /* percent of their deposits people lose when a bank fails */
#define WORLDPOINTS 27
#define HOLDYEARS 2       /* years of what they make rich people keep. They put the rest into workshops and shops */
#define DEPOSITCUT 75     /* percent of the interest it got the bank can pay out on deposits, at most */

const int spend_rate[FOLKCLASSES]={ 400,300,180 }; /* percent of what they have each class spends in a year */
const int deposit_share[FOLKCLASSES]={ 20,50,70 }; /* percent of their money each class keeps in the bank */
const int rate_points[RATEPOINTS]={ 15,25,35,45,55,65,80,100,125,150,200,250 }; /* the loan curves, in tenths of a percent */
const int build_goods[3]={ GOODTIMBER,GOODIRON,GOODTOOLS };
const int build_shares[3]={ 40,25,35 };

const char* ledger_names[LEDGERLINES]={
    "Sold to merchants","Bought from merchants","Trade with back east","Paid to you for crops","Paid by you","New loans",
    "Loans paid back","Interest paid","Interest on deposits","Bank dividends","Lost in bank failures","Put into a new bank"
};

int reserve_on=0;
int panic_year=0; /* the year of the last bank panic. The exchange crashes with it. Not saved, it only matters that year */ /* 1 once there's a Federal Reserve. politics.c sets it */

/* about what prices did around the country in the 1800s, with 1000 as 1800, without the wars. politics.c puts the wars
on top with war_level. It goes in a straight line between these */
const int world_years[WORLDPOINTS]={ 1800,1809,1814,1816,1819,1821,1830,1837,1839,1843,1847,1849,1854,1857,1861,1864,1865,1869,1873,1879,1882,1886,1890,1896,1899,1910,1913 };
const int world_levels[WORLDPOINTS]={ 1000,930,900,880,850,790,710,830,840,580,690,640,840,860,690,700,700,720,740,700,800,640,640,520,580,700,690 };

/* prices back east in a year */
int world_level_for(int year) {
    int n;
    if (year<=world_years[0]) { return world_levels[0]; }
    for (n=1;n<WORLDPOINTS;n++) {
        if (year<=world_years[n]) {
            return world_levels[n-1]+(world_levels[n]-world_levels[n-1])*(year-world_years[n-1])/(world_years[n]-world_years[n-1]);
        }
    }
    return world_levels[WORLDPOINTS-1];
}

int mint_extra=0; /* how much higher prices are because of what a dollar is made of, out of 1000. politics.c sets it */
/* with the wars and the money law on top */
int east_level(int year) { return part_of(part_of(world_level_for(year),war_level,EASTWAR),1000+mint_extra,1000); }

int money_total(struct county* county) {
    int n,total=0;
    for (n=0;n<JOBCOUNT;n++) { total+=county->bank.cash[n]; }
    return total;
}

int loans_total(struct county* county) {
    int n,total=county->bank.player_lent;
    for (n=0;n<JOBCOUNT;n++) { total+=county->bank.debt[n]; }
    return total;
}

/* what everybody has in the bank */
int deposits(struct county* county) {
    int n,total=0;
    for (n=0;n<JOBCOUNT;n++) { total+=part_of(bigger(county->bank.cash[n],0),deposit_share[job_table[n].folk_class],100); }
    return total;
}

/* the bank gives up on dollars of what you owe. What it really lent you comes out of its own money */
void bank_forgive(struct county* county,int dollars) {
    struct bank *bank=&county->bank;
    int lost=smaller(bank->player_lent,dollars*100);
    bank->capital-=lost;
    bank->player_lent-=lost;
}

/* what you owe right now, after the bank sold a farm or wrote some off */
void bank_player_owes(struct county* county,int money) {
    county->bank.player_debt=(money<0)?-money*100:0;
    county->bank.player_lent=smaller(county->bank.player_lent,county->bank.player_debt);
}

/* Where the money is. Everybody keeps about 3 months of what they spend in checking to pay with, and the rest of what
they have in the bank is savings. Middle and rich people lock some of their savings up in certificates for a year, more
when the bank pays more. The bank keeps coins in its vault for whatever it didn't lend out.
- M0 is all the coins there are: in pockets and in the vault
- M1 is what people can pay with right now: coins in pockets and checking
- M2 is M1 and savings
- M3 is M2 and certificates, which is all the money there is
A loan puts new money in checking without any new coins, which is why M1 and M2 are more than M0 */
void money_kinds(struct county* county) {
    struct bank *bank=&county->bank;
    int n,have,in_bank,pay_with,locked;
    bank->coins=0;bank->checking=0;bank->savings=0;bank->certificates=0;
    for (n=0;n<JOBCOUNT;n++) {
        have=bigger(bank->cash[n],0);
        in_bank=part_of(have,deposit_share[job_table[n].folk_class],100);
        pay_with=smaller(in_bank,bigger(county->spent[n],0)/4);
        locked=part_of(in_bank-pay_with,keep_between(bank->rate/4,0,30)*job_table[n].folk_class,100);
        bank->coins+=have-in_bank;
        bank->checking+=pay_with;
        bank->certificates+=locked;
        bank->savings+=in_bank-pay_with-locked;
    }
    bank->vault=bigger(deposits(county)+bank->capital-loans_total(county),0);
}

/* the prices everybody expects this year, and prices back east. normal_price and world_price go by these */
void bank_levels(struct county* county) {
    town_level=keep_between(county->bank.level,LEVELONE/5,LEVELONE*8);
    world_level=county->bank.world;
}

/* Every game has a different bank, and when it fails a new one opens with a new name. New names go on the end */
#define BANKPOOL 10
#define BANKWAYS 3
const char* bank_pool[BANKPOOL]={
    "Farmers & Drovers Bank","Second National Bank","Golden Sheaf Savings","Thrifty Thaddeus Savings","Merchants & Millers Bank",
    "The Copper Kettle Bank","Plowshare Savings & Loan","Old Stone Bank","Honest Penny Savings","Mutual Haystack Bank"
};

struct bank_way {
    const char* name;
    const char* about;
    int lend_share; /* percent of its deposits it lends out */
};

const struct bank_way bank_ways[BANKWAYS]={
    { "Steady","Lends out most of what's in it, like banks do.",LENDSHARE },
    { "Careful","Keeps a lot in the vault and lends out less.",68 },
    { "Bold","Lends out almost everything it has.",88 }
};

const char* bank_name(struct county* county) { return bank_pool[keep_between(county->bank_pick,0,BANKPOOL-1)]; }
const struct bank_way* bank_way_of(struct county* county) { return &bank_ways[keep_between(county->bank_way,0,BANKWAYS-1)]; }
int lend_share(struct county* county) { return bank_way_of(county)->lend_share; }

/* a new bank opens, never with the same name as the one before */
void bank_draw(struct county* county) {
    int old=county->bank_pick;
    county->bank_pick=rand_range(0,BANKPOOL-1);
    if (county->bank_pick==old) { county->bank_pick=(old+1)%BANKPOOL; }
    county->bank_way=rand_range(0,BANKWAYS-1);
}

/* Before you show up, everybody has about as much money as they spend in a few months, and workshops and farmers owe the
bank a little for what they built. Prices are 1800 prices */
void bank_settle(struct county* county,int year) {
    struct bank *bank=&county->bank;
    int price[GOODCOUNT],weights[GOODCOUNT],base_need[FOLKCLASSES];
    int n,good,folk_class,income,owed=0,lent;

    mem_set(bank,0,sizeof(struct bank));
    county->bank_pick=-1;
    bank_draw(county);
    bank->level=LEVELONE;
    bank->world=east_level(year);
    bank->confidence=100;
    bank->rate=60;
    bank->deposit_rate=bank->rate*DEPOSITPAY/100;
    bank_levels(county);
    for (good=0;good<GOODCOUNT;good++) { price[good]=normal_price(good); }
    food_weights(county,price,weights);
    for (n=0;n<FOLKCLASSES;n++) { base_need[n]=need_cost(county,n,price,food_price(price,weights)); }
    for (n=0;n<JOBCOUNT;n++) {
        folk_class=job_table[n].folk_class;
        income=part_of(base_need[folk_class]*county->wealth[n]/100,county->people[n],1000);
        bank->cash[n]=part_of(income,100,spend_rate[folk_class]);
        bank->last_earned[n]=income;
        if (n!=JOBRICHFOLKS&&n!=JOBDRIFTERS) { owed+=income; }
    }
    /* the bank has lent out half of what it can, split up by how much every job makes */
    lent=part_of(deposits(county),lend_share(county)/2,100);
    for (n=0;n<JOBCOUNT;n++) {
        if (n!=JOBRICHFOLKS&&n!=JOBDRIFTERS) { bank->debt[n]=part_of(lent,per_mille(bank->last_earned[n],bigger(owed,1)),1000); }
    }
    bank->money=money_total(county);
    bank->start_money=bank->money;
    bank->loans=loans_total(county);
    bank->capital=part_of(deposits(county),BANKCAPITAL,100);
    bank->velocity=300;
}

/* ─── borrowing ─────────────────────────────────────────────────── */

/* what a job wants to borrow this year at rate, to build with. They want more when their job pays well, and when the
rate is low next to how fast they think prices are going up */
int loan_want(struct county* county,int job,int rate) {
    struct bank *bank=&county->bank;
    int start=start_wealth[job_table[job].folk_class],earned=bigger(bank->last_earned[job],0),returns;
    if (job==JOBDRIFTERS||!county->open[job]||county->people[job]==0) { return 0; }
    if (bank->debt[job]>earned) { return 0; } /* they owe too much already */
    /* what building more would pay a year, in tenths of a percent */
    returns=70+(county->pay[job]-start)*60/start;
    return part_of(earned/20,keep_between((returns-(rate-bank->expected))*1000/40,0,1000),1000);
}

int loans_wanted(struct county* county,int rate) {
    int n,total=0;
    for (n=0;n<JOBCOUNT;n++) { total+=loan_want(county,n,rate); }
    return total;
}

/* ─── short and long loans ──────────────────────────────────────── */

#define YIELDPOINTS 6
const int yield_years[YIELDPOINTS]={ 1,2,3,5,10,20 };
const int yield_now[YIELDPOINTS]={ 100,85,73,56,33,18 };  /* percent of it that goes by this year's rate. The rest goes by what it's been */
const int yield_extra[YIELDPOINTS]={ 0,3,6,10,15,18 };      /* tenths of a percent more for waiting that long */

/* What a loan costs a year by how long it is. The bank thinks the rate goes back to about what it's been, so a 10 year
loan costs about what the short ones will cost on average, and a little more for the wait. When money is tight right now,
a short one costs more than a long one. That's upside down, and then the bank gets careful */
int yield_for(struct bank* bank,int point) {
    return part_of(bank->rate,yield_now[point],100)+part_of(bank->eco.rate_trend/10,100-yield_now[point],100)+yield_extra[point];
}
int long_rate(struct bank* bank) { return bank->eco.rate_trend?yield_for(bank,4):bank->rate+15; }
#define FLIPCUT 85 /* percent of what it would've lent that a bank lends the year after they flip */

/* what the bank will lend this year at rate. Not more than it has in deposits, or than its own money can back.
It's pickier after loans go bad, and a scared bank hardly lends at all */
int loan_offer(struct county* county,int rate) {
    struct bank *bank=&county->bank;
    int room=smaller(part_of(deposits(county),lend_share(county),100),bigger(bank->capital,0)*CAPITALTIMES)-bank->loans;
    int cost=20+bank->defaults;
    room=part_of(bigger(room,0),bank->confidence,100);
    if (bank->eco.count&&bank->eco.flipped[0]) { room=part_of(room,FLIPCUT,100); }
    return part_of(room,keep_between((rate-cost)*1000/60,0,1000),1000);
}

/* the rate is the lowest one where the bank will lend everything people want. Then everybody borrows and buys timber,
iron and tools to build with. The curves get worked out at every one of rate_points */
void loan_market(struct county* county) {
    struct bank *bank=&county->bank;
    int low=10,high=300,mid,step,n,want,lent,loan;

    for (step=0;step<12;step++) {
        mid=(low+high)/2;
        if (loans_wanted(county,mid)>loan_offer(county,mid)) { low=mid; } else { high=mid; }
    }
    /* nobody wants to borrow: the rate is what lending costs the bank. The bank can't lend: it stays where it was */
    if (loans_wanted(county,high)==0) { high=keep_between(20+bank->defaults,10,300); }
    else if (loan_offer(county,300)==0) { high=bank->rate; }
    bank->rate=high;
    bank->deposit_rate=high*DEPOSITPAY/100;
    for (n=0;n<RATEPOINTS;n++) {
        bank->curve_want[n]=loans_wanted(county,rate_points[n]);
        bank->curve_offer[n]=loan_offer(county,rate_points[n]);
    }
    want=loans_wanted(county,high);
    lent=smaller(want,loan_offer(county,high));
    for (n=0;n<JOBCOUNT;n++) {
        county->invest_job[n]=0;
        loan=(want>0)?part_of(loan_want(county,n,high),per_mille(lent,want),1000):0;
        if (loan<=0) { continue; }
        bank->cash[n]+=loan;
        bank->debt[n]+=loan;
        bank->ledger[LEDGERLENT]+=loan;
        county->invest_job[n]=part_of(loan,BUILDSHARE,100);
    }
    bank->new_loans=bank->ledger[LEDGERLENT];
}

/* rich people keep a couple of years of what they make, and put the rest into the workshops and shops that make the most.
Those build with it, and hire */
void bank_equity(struct county* county) {
    struct bank *bank=&county->bank;
    int weights[JOBCOUNT];
    int n,extra,total=0;
    extra=bank->cash[JOBRICHFOLKS]-bigger(bank->last_earned[JOBRICHFOLKS],0)*HOLDYEARS;
    bank->equity=0;
    if (extra<=0) { return; }
    for (n=0;n<JOBCOUNT;n++) {
        weights[n]=0;
        if (n==JOBRICHFOLKS||n==JOBDRIFTERS||!county->open[n]||county->people[n]==0) { continue; }
        if (is_workshop(n)||n==JOBSHOPKEEPERS) { weights[n]=bigger(bank->last_earned[n],0);total+=weights[n]; }
    }
    if (total==0) { return; }
    for (n=0;n<JOBCOUNT;n++) {
        if (weights[n]==0) { continue; }
        county->invest_job[n]+=part_of(extra,per_mille(weights[n],total),1000);
        bank->cash[n]+=part_of(extra,per_mille(weights[n],total),1000);
        bank->equity+=part_of(extra,per_mille(weights[n],total),1000);
    }
    bank->cash[JOBRICHFOLKS]-=bank->equity;
}

/* what all the building this year buys: timber, iron and tools */
void bank_building(struct county* county) {
    int n,k,building=0;
    for (n=0;n<JOBCOUNT;n++) { building+=bigger(county->invest_job[n],0); }
    for (n=0;n<GOODCOUNT;n++) { county->invest_cash[n]=0; }
    for (k=0;k<3;k++) { county->invest_cash[build_goods[k]]=part_of(building,build_shares[k],100); }
}

/* ─── a year of money ───────────────────────────────────────────── */

/* what 100 of every job spend this year. Everybody spends about what they think they'll make: what it costs them to live
at this year's prices, times how well their job has been paying. Then some of what they have over what they like to
keep on hand, or less when they have less than that. Poor people keep about 3 months of what they make, and rich people
more. Scared people keep more, and people who think prices are going up keep less, since it's worth less every day they
sit on it. Money for building isn't for spending */
void bank_budgets(struct county* county) {
    struct bank *bank=&county->bank;
    int price[GOODCOUNT],weights[GOODCOUNT],need[FOLKCLASSES];
    int n,good,keep,income,have,total;
    for (good=0;good<GOODCOUNT;good++) { price[good]=normal_price(good); }
    food_weights(county,price,weights);
    for (n=0;n<FOLKCLASSES;n++) { need[n]=need_cost(county,n,price,food_price(price,weights)); }
    for (n=0;n<JOBCOUNT;n++) {
        income=part_of(need[job_table[n].folk_class]*county->wealth[n]/100,county->people[n],1000);
        keep=part_of(income,100,spend_rate[job_table[n].folk_class]);
        keep=part_of(part_of(keep,100,bigger(bank->confidence,10)),1000,1000+keep_between(bank->expected,-50,100));
        have=bank->cash[n]-county->invest_job[n];
        /* nobody can spend more than they have plus about what they made last year */
        total=keep_between(income+(have-keep)/2,0,bigger(have+bigger(bank->last_earned[n],0),0));
        county->budget[n]=(county->people[n]>0)?part_of(total,1000,county->people[n]):0;
    }
}

/* everything that happens before the harvest: what you paid the town, what prices everybody expects, who borrows, and
what everybody's going to spend */
void bank_before(struct county* county,int year) {
    struct bank *bank=&county->bank;
    int n,paid=0,borrowed,room,scale=1000,part;
    for (n=0;n<LEDGERLINES;n++) { bank->ledger[n]=0; }
    bank->failed=0;
    bank->start_money=money_total(county);
    bank->world=east_level(year);
    bank_levels(county);
    /* what you paid the town since the last harvest. When you paid with money you didn't have, the bank lent it to you,
    as far as it had room to. What it couldn't lend, the town never got */
    for (n=0;n<JOBCOUNT;n++) { paid+=bigger(bank->player_in[n],0); }
    /* interest just piles onto what you owe. It isn't money anybody got, so it doesn't need any room */
    borrowed=smaller(bigger(bank->player_debt-bank->player_debt_last-bank->player_charged*100,0),paid);
    bank->player_lent=smaller(bank->player_lent,bank->player_debt);
    if (borrowed>0) {
        room=bigger(part_of(deposits(county),lend_share(county),100)-loans_total(county),0);
        scale=per_mille(paid-(borrowed-smaller(borrowed,room)),paid);
        bank->player_lent+=smaller(borrowed,room);
    }
    bank->player_debt_last=bank->player_debt;
    bank->player_charged=0;
    for (n=0;n<JOBCOUNT;n++) {
        part=(bank->player_in[n]>0)?part_of(bank->player_in[n],scale,1000):bank->player_in[n];
        bank->cash[n]+=part;
        bank->ledger[LEDGERFROMYOU]+=part;
        bank->player_in[n]=0;
    }
    loan_market(county);
    bank_equity(county);
    bank_building(county);
    bank_budgets(county);
}

/* amount split between every job, by how much of weights[] each has. Every cent goes to somebody */
void split_money(struct county* county,int amount,const int* weights,int line) {
    int n,total=0,given=0,part,last=NOGOOD;
    for (n=0;n<JOBCOUNT;n++) { total+=bigger(weights[n],0); }
    if (total==0||amount==0) { return; }
    for (n=0;n<JOBCOUNT;n++) {
        if (weights[n]<=0) { continue; }
        part=part_of(amount,per_mille(weights[n],total),1000);
        county->bank.cash[n]+=part;
        given+=part;
        last=n;
    }
    county->bank.cash[last]+=amount-given;
    county->bank.ledger[line]+=amount;
}

/* the bank failed. People lose part of what they had in it, everybody gets scared, and rich people put up the money for
a new bank to take over the old one's loans */
void bank_fail(struct county* county) {
    struct bank *bank=&county->bank;
    int n,lost,capital;
    for (n=0;n<JOBCOUNT;n++) {
        lost=part_of(part_of(bigger(bank->cash[n],0),deposit_share[job_table[n].folk_class],100),FAILLOSS,100);
        bank->cash[n]-=lost;
        bank->ledger[LEDGERLOST]-=lost;
    }
    bank->confidence=keep_between(bank->confidence-30,40,100);
    bank->failures++;
    bank->failed=1;
    capital=smaller(part_of(deposits(county),BANKCAPITAL,100),bigger(bank->cash[JOBRICHFOLKS],0)/2);
    bank->cash[JOBRICHFOLKS]-=capital;
    bank->ledger[LEDGERNEWBANK]-=capital;
    bank->capital=capital;
    bank->panic=0;
    county_news(county,bank_name(county)," failed! People got back 65% of what they had in it.","","");
    bank_draw(county);
    county_news(county,bank_name(county)," opened up and took over its loans. It's ",bank_way_of(county)->name,".");
}

/* ─── the Economy charts ────────────────────────────────────────── */

#define MACHINEWEAR 8 /* percent of the machines and buildings that wear out every year */

/* every job in order from who has the least a person to who has the most */
void line_up_jobs(const int* have,const int* people,int* order) {
    int n,m,swap;
    for (n=0;n<JOBCOUNT;n++) { order[n]=n; }
    for (n=0;n<JOBCOUNT;n++) {
        for (m=n+1;m<JOBCOUNT;m++) {
            if (part_of(bigger(have[order[m]],0),100,bigger(people[order[m]],1))<part_of(bigger(have[order[n]],0),100,bigger(people[order[n]],1))) { swap=order[n];order[n]=order[m];order[m]=swap; }
        }
    }
}

/* The Lorenz curve: line everybody up from poor to rich. across is how many of them you've counted and up is how much they
have, both out of 1000. Both have a 0 in front, so there's room for JOBCOUNT+1. Returns the Gini number, which is how far
the curve hangs under a straight line. Everybody with the same job counts as having the same */
int lorenz(const int* have,const int* people,int* across,int* up) {
    int order[JOBCOUNT],n,total=0,heads=0,sum=0,head=0,under=0;
    line_up_jobs(have,people,order);
    for (n=0;n<JOBCOUNT;n++) { if (people[n]>0) { total+=bigger(have[n],0);heads+=people[n]; } }
    across[0]=0;up[0]=0;
    for (n=0;n<JOBCOUNT;n++) {
        if (people[order[n]]>0) { sum+=bigger(have[order[n]],0);head+=people[order[n]]; }
        across[n+1]=per_mille(head,bigger(heads,1));up[n+1]=per_mille(sum,bigger(total,1));
        under+=(across[n+1]-across[n])*(up[n+1]+up[n]);
    }
    return keep_between(1000-under/1000,0,1000);
}

/* one more year for every chart */
void economy_record(struct county* county,int year,int made) {
    struct bank *bank=&county->bank;
    struct economy *eco=&bank->eco;
    int *lines[18],n,k,working=0,openings=0,paid=0,built=0,across[JOBCOUNT+1],up[JOBCOUNT+1];
    lines[0]=eco->year;lines[1]=eco->living;lines[2]=eco->pay;lines[3]=eco->gini;lines[4]=eco->gini_cash;lines[5]=eco->short_rate;
    lines[6]=eco->long_rate;lines[7]=eco->flipped;lines[8]=eco->machines;lines[9]=eco->workers;lines[10]=eco->made;lines[11]=eco->usual;
    lines[12]=eco->built;lines[13]=eco->bought;lines[14]=eco->level;lines[15]=eco->hoped;lines[16]=eco->openings;lines[17]=eco->drifters;
    for (k=0;k<18;k++) { for (n=ECONOMYYEARS-1;n>0;n--) { lines[k][n]=lines[k][n-1]; } }
    for (n=0;n<JOBCOUNT;n++) {
        eco->people[n]=county->people[n];eco->earned[n]=county->earned[n];eco->cash[n]=bank->cash[n];
        built+=bigger(county->invest_spent[n],0);
        if (n==JOBDRIFTERS||n==JOBRICHFOLKS) { continue; }
        working+=county->people[n];paid+=bigger(county->earned[n],0);
        /* a job that pays a lot more than it costs to live is looking for more people. They could use up to a third more */
        if (county->open[n]) { openings+=part_of(county->people[n],keep_between(county->pay[n]-105,0,133),400); }
    }
    eco->year[0]=year;
    eco->living[0]=county->poor_need;
    eco->pay[0]=part_of(paid,1000,bigger(working,1));
    eco->gini[0]=lorenz(eco->earned,eco->people,across,up);
    eco->gini_cash[0]=lorenz(eco->cash,eco->people,across,up);
    eco->rate_trend=eco->rate_trend?eco->rate_trend+(bank->rate*10-eco->rate_trend)/8:bank->rate*10;
    eco->short_rate[0]=bank->rate;
    eco->long_rate[0]=long_rate(bank);
    eco->flipped[0]=eco->short_rate[0]>eco->long_rate[0];
    eco->workers[0]=working;
    eco->openings[0]=per_mille(openings,bigger(working+openings,1));
    eco->drifters[0]=per_mille(county->people[JOBDRIFTERS],bigger(working+county->people[JOBDRIFTERS],1));
    eco->made[0]=part_of(made/100,bank->output_price,1000);
    eco->usual[0]=part_of(bank->real_trend/100,bank->output_price,1000);
    eco->built[0]=part_of(built/100,LEVELONE,bigger(bank->level,1));
    eco->machines[0]=eco->count?eco->machines[1]-part_of(eco->machines[1],MACHINEWEAR,100)+eco->built[0]:eco->made[0]/4;
    eco->bought[0]=bank->output;
    eco->level[0]=bank->level;
    eco->hoped[0]=part_of(bank->level,1000,1000+bank->inflation);
    eco->hoped[0]+=part_of(eco->hoped[0],bank->inflation-bank->surprise,1000);
    eco->count=smaller(eco->count+1,ECONOMYYEARS);
    if (eco->flipped[0]&&(eco->count<2||!eco->flipped[1])) { county_news(county,"A 1 year loan costs more than a 10 year one now. The bank is getting careful.","","",""); }
}

/* everything that happens after the harvest: everybody gets paid and pays, money comes and goes from back east, loans get
paid back or don't, and the bank pays interest. Then the price level, inflation and velocity get worked out */
void bank_after(struct county* county,int year) {
    struct bank *bank=&county->bank;
    int weights[JOBCOUNT];
    int n,good,interest,principal,due,paying,paid_interest,unpaid,written=0,loans_before,flow,gap,dividend,took_in=0,owed,pay_out;
    int last_level=bank->level,spending=0,total=county_total(county),real=0,speed,target;

    for (n=0;n<JOBCOUNT;n++) {
        bank->cash[n]+=county->earned[n]-county->spent[n];
        bank->last_earned[n]=county->earned[n];
        spending+=county->spent[n];
    }
    bank->ledger[LEDGERSOLD]=county->exports;
    bank->ledger[LEDGERBOUGHT]=-county->imports;
    bank->ledger[LEDGERTOYOU]=-county->player_out;

    /* the money merchants pay for what the town ships out mostly goes back east again, for coffee, sugar, cloth and
    everything else the town doesn't make. The first year says how much of what people spend that is. On top of that,
    money comes in from back east when it's cheaper here, and leaves when it's pricier. Whoever's buying pays for what
    comes from back east, and whoever's selling gets paid for what goes there */
    if (bank->past_count==0) { bank->east_share=keep_between(per_mille(county->exports-county->imports,bigger(spending,1)),0,300); }
    gap=per_mille(bank->world-bank->level,bank->level);
    flow=part_of(money_total(county),keep_between(gap*EASTPULL/1000,-300,300),1000)-part_of(spending,bank->east_share,1000);
    for (n=0;n<JOBCOUNT;n++) { weights[n]=(flow<0)?bank->cash[n]:county->earned[n]; }
    split_money(county,flow,weights,LEDGEREAST);

    /* loans: interest and a fifth of what they owe, or what they can pay. What they can't pay they still owe, until they
    owe more than they make in DEBTYEARS years, or there's nobody left in the job. Then the bank writes it off */
    loans_before=loans_total(county);
    for (n=0;n<JOBCOUNT;n++) {
        if (bank->debt[n]<=0) { continue; }
        interest=part_of(bank->debt[n],bank->rate,1000);
        principal=(bank->debt[n]<1000)?bank->debt[n]:bank->debt[n]/LOANYEARS;
        due=interest+principal;
        paying=smaller(due,bigger(bank->cash[n],0)*2/3);
        paid_interest=smaller(paying,interest);
        bank->cash[n]-=paying;
        bank->debt[n]-=paying-paid_interest;
        bank->capital+=paid_interest;
        took_in+=paid_interest;
        bank->ledger[LEDGERINTEREST]-=paid_interest;
        bank->ledger[LEDGERREPAID]-=paying-paid_interest;
        bank->debt[n]+=interest-paid_interest;
        unpaid=(county->people[n]==0)?bank->debt[n]:bigger(bank->debt[n]-bigger(county->earned[n],0)*DEBTYEARS,0);
        bank->debt[n]-=unpaid;
        bank->capital-=unpaid;
        written+=unpaid;
    }
    bank->defaults=keep_between(per_mille(written,bigger(loans_before,1)),0,500);

    /* interest on what people have in the bank, and loans for anybody who spent more than they had. The bank can't pay out
    more than it took in on loans, so when it lends hardly anything, deposits hardly pay anything */
    owed=part_of(deposits(county),bank->deposit_rate,1000);
    pay_out=smaller(owed,part_of(took_in,DEPOSITCUT,100));
    if (owed>0&&pay_out<owed) { bank->deposit_rate=part_of(bank->deposit_rate,per_mille(pay_out,owed),1000); }
    for (n=0;n<JOBCOUNT;n++) {
        interest=part_of(part_of(bigger(bank->cash[n],0),deposit_share[job_table[n].folk_class],100),bank->deposit_rate,1000);
        bank->cash[n]+=interest;
        bank->capital-=interest;
        bank->ledger[LEDGERDEPOSITS]+=interest;
        if (bank->cash[n]<0) {
            bank->debt[n]-=bank->cash[n];
            bank->ledger[LEDGERLENT]-=bank->cash[n];
            bank->new_loans-=bank->cash[n];
            bank->cash[n]=0;
        }
    }
    /* the bank pays its owners what it doesn't need to keep */
    bank->loans=loans_total(county);
    if (bank->capital>part_of(bigger(deposits(county),bank->loans),BANKCAPITAL+3,100)) {
        dividend=(bank->capital-part_of(bigger(deposits(county),bank->loans),BANKCAPITAL,100))/2;
        bank->capital-=dividend;
        bank->cash[JOBRICHFOLKS]+=dividend;
        bank->ledger[LEDGERDIVIDENDS]+=dividend;
    }
    /* the Federal Reserve stops a run on a bank that's still good for its money, but not one that's broke */
    if (bank->panic&&reserve_on&&bank->capital>=0) {
        bank->panic=0;
        county_news(county,"The Federal Reserve lent ",bank_name(county)," cash, so the run on it stopped.","");
    }
    if (bank->capital<0||bank->panic) { bank_fail(county); }

    bank->money=money_total(county);
    bank->loans=loans_total(county);
    bank->velocity=per_hundred(spending,bigger(bank->start_money,1));
    bank->spending=spending;

    /* The price level is MV = PQ turned around: what the money can pay for is the money times how fast people spend it,
    over what the town makes. What the town makes is counted at 1800 prices, so it's just how much of everything got
    grown and made. People spend faster when they think prices are going up and when the bank pays more, and slower when they're
    scared. A bad harvest doesn't count for much, since the town goes by about what it makes most years. Prices go a
    third of the way to that every year, and every good's normal price goes with them. Then every good goes above or below its
    normal price with how much of it there is */
    for (good=0;good<GOODCOUNT;good++) { real+=county->made[good]*base_normal(good)/10; }
    real=bigger(real,1);
    if (bank->past_count==0) {
        bank->norm_velocity=keep_between(bank->velocity,50,600);
        bank->real_trend=real;
        bank->output_price=per_mille(spending,real);
    }
    bank->real_trend=bigger((bank->real_trend*3+real)/4,1);
    speed=part_of(bank->norm_velocity*bank->confidence/100,1000+keep_between(bank->expected/2,-50,100),1000);
    speed=part_of(speed,1000+keep_between((bank->rate-60)*2,-50,100),1000);
    target=part_of(part_of(bank->money/100,speed,100),LEVELONE,bigger(part_of(bank->real_trend/100,bank->output_price,1000),1));
    bank->level=keep_between(last_level+(target-last_level)/3,LEVELONE/5,LEVELONE*8);
    bank->inflation=per_mille(bank->level-last_level,last_level);
    bank->output=part_of(spending/100,LEVELONE,bank->level);
    /* how much prices went up next to what everybody expected. Next year they expect about what's been happening */
    bank->surprise=bank->inflation-bank->expected;
    bank->expected=keep_between((bank->expected*6+bank->inflation*4)/10,-150,300);
    bank->confidence=smaller(bank->confidence+5,100);

    if (bank->inflation>=80) { county_news(county,"Prices went up a lot this year. Pay is having a hard time keeping up.","","",""); }
    if (bank->inflation<=-80) { county_news(county,"Prices fell a lot this year. Dollars buy more, but loans are harder to pay back.","","",""); }
    if (bank->defaults>=60) { county_news(county,"Loans are going bad all over town. The bank is getting nervous.","","",""); }

    /* this year, for the Bank graphs. county_jobs puts in the drifters once everybody who lost their job has */
    for (n=MONEYYEARS-1;n>0;n--) {
        bank->past_year[n]=bank->past_year[n-1];
        bank->past_level[n]=bank->past_level[n-1];
        bank->past_inflation[n]=bank->past_inflation[n-1];
        bank->past_drifters[n]=bank->past_drifters[n-1];
        bank->past_rate[n]=bank->past_rate[n-1];
        bank->past_money[n]=bank->past_money[n-1];
        bank->past_velocity[n]=bank->past_velocity[n-1];
        bank->past_output[n]=bank->past_output[n-1];
        bank->past_loans[n]=bank->past_loans[n-1];
        bank->past_world[n]=bank->past_world[n-1];
        bank->past_m0[n]=bank->past_m0[n-1];
        bank->past_m1[n]=bank->past_m1[n-1];
        bank->past_m2[n]=bank->past_m2[n-1];
    }
    bank->past_year[0]=year;
    bank->past_level[0]=bank->level;
    bank->past_inflation[0]=bank->inflation;
    bank->past_drifters[0]=per_mille(county->people[JOBDRIFTERS],bigger(total,1));
    bank->past_rate[0]=bank->rate;
    bank->past_money[0]=bank->money/100;
    bank->past_velocity[0]=bank->velocity;
    bank->past_output[0]=bank->output;
    bank->past_loans[0]=bank->new_loans/100;
    bank->past_world[0]=bank->world;
    money_kinds(county);
    bank->past_m0[0]=(bank->coins+bank->vault)/100;
    bank->past_m1[0]=(bank->coins+bank->checking)/100;
    bank->past_m2[0]=(bank->coins+bank->checking+bank->savings)/100;
    bank->past_count=smaller(bank->past_count+1,MONEYYEARS);
    economy_record(county,year,real);
}

/* ─── you and the bank ──────────────────────────────────────────── */

/* you paid dollars to a job in town, or got paid by one if it's less than 0 */
void bank_player_pays(struct county* county,int job,int dollars) {
    if (county==NULL) { return; }
    county->bank.player_in[job]+=dollars*100;
}

/* the dollars you lost when the bank failed this year, like everybody else */
int bank_player_lost(struct county* county,int money) {
    if (county==NULL||!county->bank.failed||money<=0) { return 0; }
    return money*FAILLOSS/100;
}

/* the dollars of interest the bank pays you on what you have, or charges you if you owe it. Owing costs 2% more than
the bank charges everybody else, but the law won't let it go over 12%. What you owe is a loan like anybody else's */
int bank_player_interest(struct county* county,int money) {
    int interest;
    if (county==NULL||county->bank.money==0) { return 0; }
    county->bank.player_debt=(money<0)?-money*100:0;
    if (money>0) { interest=money*county->bank.deposit_rate/1000; }
    else { interest=-((-money)*smaller(county->bank.rate+20,USURY)+999)/1000;county->bank.player_charged-=interest; }
    /* interest on what you have comes out of the bank's own money. Interest on what you owe just goes on what you owe */
    if (interest>0) { county->bank.capital-=interest*100; }
    return interest;
}

#endif
