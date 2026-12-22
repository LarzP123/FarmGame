#ifndef MAKERS
#define MAKERS

#include "items.c"

/*
The machines in the Tools and Machines aisle get made right here in town out of Iron, Steel, Timber and Coal, so what
they cost goes up and down with what those cost. There are three makers, and each one builds with a different grade of
materials. Cheap stuff makes a cheap machine that breaks a lot, and the best stuff makes one that hardly ever breaks.
- A machine costs its materials at the grade the maker uses, plus the work, plus the maker's profit. A maker with a
  better reputation can take a bigger profit.
- The rival farms buy machines every year too, more from makers with a good reputation and low prices. When theirs
  break everybody hears about it, so a maker's reputation goes toward how often its machines break.
- Makers switch materials. When iron and steel get pricey a regular maker might start using cheap iron, and when a
  maker's reputation gets bad enough it goes back to better stuff.
- What you pay goes to the Iron Miners, Steelworkers, Lumberjacks and Coal Miners for the materials, and to the
  Blacksmiths for the work and the profit
- Every game gets different makers. There's always one that uses cheap stuff, one regular and one the best, but who they
  are and how they do business gets picked at the start: some are greedy, some never change, some cut corners
*/

#define WORKSHARE 80    /* the work on a machine costs this percent of what regular materials for it cost at normal prices.
                           It's mostly pay, so it goes with prices in town, not with what the materials cost this year */
#define RECIPECOUNT MACHINECOUNT
#define USEDYEARS 10    /* the rival farms keep a machine about this long, if it doesn't break first */
#define SETTLEYEARS 5  /* makers stick with their materials the first few years, while prices in town settle down */

const int grade_cost[GRADES]={ 70,100,145 }; /* percent of what the regular stuff costs */
const int grade_breaks[GRADES]={ 15,6,2 };   /* percent chance a year a machine made of it breaks */
const char* grade_names[GRADES]={ "cheap","regular","the best" };

/* Maker n likes to use grade n, so there's always a cheap one, a regular one and one that uses the best. Every game
picks one of the names for each grade. New names go on the end of their grade, so old saves still line up */
#define MAKERPOOL 4
#define MAKERWAYS 6
const char* maker_pool[GRADES*MAKERPOOL]={
    "Cut-Rate Clem's","Bargain Bertie's","Two-Bit Tobias & Co.","Jiffy Jack's",
    "Honest Abner's","Plainview Plow Works","Mabel Tidwell & Sons","Steady Eddie's",
    "Phineas & Daughters","Fairweather & Co.","Silverbrook Forge","Gilded Gideon's"
};
const unsigned int maker_colors[MAKERCOUNT]={ ORANGE,GREEN,MAGENTA };

/* how a maker does business */
struct maker_way {
    const char* name;
    const char* about;
    int profit;    /* percent more (or less) it takes on top */
    int switching; /* percent of the usual odds it switches materials */
    int scandals;  /* percent of the usual odds a whole batch of its cheap machines breaks */
    int ribbons;   /* percent of the usual odds its best machines win a ribbon */
    int tattle;    /* reputation it loses when one of your machines from it breaks */
};

const struct maker_way maker_ways[MAKERWAYS]={
    { "Plain","Does things the way everybody does.",0,100,100,100,3 },
    { "Greedy","Takes a big cut on everything.",12,100,100,100,3 },
    { "Stubborn","Never changes how it does things.",0,15,100,100,3 },
    { "Shifty","Cuts corners the minute iron gets pricey.",3,220,180,50,4 },
    { "Proud","Fusses over every bolt and loves a ribbon.",6,50,60,220,5 },
    { "Easygoing","Charges a little less and doesn't sweat it.",-4,100,100,100,2 }
};

const char* maker_name(struct items* items,int maker) {
    return maker_pool[maker*MAKERPOOL+keep_between(items->maker_pick[maker],0,MAKERPOOL-1)];
}

const struct maker_way* way_of(struct items* items,int maker) {
    return &maker_ways[keep_between(items->maker_way[maker],0,MAKERWAYS-1)];
}

/* a new game's makers */
void makers_draw(struct items* items) {
    int n;
    for (n=0;n<MAKERCOUNT;n++) {
        items->maker_pick[n]=rand_range(0,MAKERPOOL-1);
        items->maker_way[n]=rand_range(0,MAKERWAYS-1);
        items->rep[n]=keep_between(items->rep[n]+rand_range(-10,10),5,95);
    }
}

/* the makers every game had before they got picked at random. Saves from back then get these */
void makers_classic(struct items* items) {
    int n;
    for (n=0;n<MAKERCOUNT;n++) { items->maker_pick[n]=0;items->maker_way[n]=0; }
}

/* what a machine is made of: up to 3 materials and how many bushels of each */
struct recipe {
    int item;
    int good_1;
    int per_1;
    int good_2;
    int per_2;
    int good_3;
    int per_3;
};

const struct recipe recipe_table[RECIPECOUNT]={
    { ITEMSEEDDRILL,GOODTIMBER,31,GOODIRON,12,NOGOOD,0 },
    { ITEMSTEELPLOW,GOODSTEEL,16,GOODTIMBER,19,NOGOOD,0 },
    { ITEMREAPER,GOODIRON,47,GOODSTEEL,8,GOODTIMBER,28 },
    { ITEMTRACTOR,GOODSTEEL,39,GOODIRON,54,GOODCOAL,23 },
    { ITEMTELEGRAPH,GOODIRON,39,GOODTIMBER,34,NOGOOD,0 }
};

/* what every grade of every material gets called, cheap to best */
const char* material_names[4][GRADES]={
    { "Bog iron","Pig iron","Swedish iron" },
    { "Blister steel","Cast steel","Crucible steel" },
    { "Green pine","Seasoned ash","Seasoned oak" },
    { "Slack coal","Lump coal","Anthracite" }
};

const char* material_name(int good,int grade) {
    if (good==GOODIRON) { return material_names[0][grade]; }
    if (good==GOODSTEEL) { return material_names[1][grade]; }
    if (good==GOODTIMBER) { return material_names[2][grade]; }
    return material_names[3][grade];
}

const char* makers_about="A maker's reputation goes toward how often its machines break. Machines made of cheap stuff break about 15% of years, regular stuff about 6% and the best stuff about 2%. A good reputation lets a maker charge more, and the rival farms buy more from makers with a good reputation and a low price.";

/* the job that makes a material */
int material_job(int good) {
    if (good==GOODIRON) { return JOBIRONMINERS; }
    if (good==GOODSTEEL) { return JOBSTEELWORKERS; }
    if (good==GOODTIMBER) { return JOBLUMBERJACKS; }
    return JOBCOALMINERS;
}

/* the recipe for a machine, or -1 if it isn't made in town */
int recipe_of(int item) {
    int n;
    for (n=0;n<RECIPECOUNT;n++) {
        if (recipe_table[n].item==item) { return n; }
    }
    return -1;
}

/* the materials in a recipe, NOGOOD past the end */
int recipe_good(int recipe,int n) {
    if (n==0) { return recipe_table[recipe].good_1; }
    return (n==1)?recipe_table[recipe].good_2:recipe_table[recipe].good_3;
}

int recipe_per(int recipe,int n) {
    if (n==0) { return recipe_table[recipe].per_1; }
    return (n==1)?recipe_table[recipe].per_2:recipe_table[recipe].per_3;
}

/* cents a bushel of a material costs in town. When nobody in town makes it, it comes from back east */
int material_price(int good) {
    if (guess_county==NULL||!guess_county->have[good]||guess_county->price[good]<=0) { return world_price(good); }
    return guess_county->price[good];
}

/* cents of one material in a machine, at a grade */
int material_cost(int recipe,int n,int grade) {
    return part_of(recipe_per(recipe,n)*material_price(recipe_good(recipe,n)),grade_cost[grade],100);
}

/* the work on a machine, in cents. It's the same whatever it's made of */
int work_cost(int recipe) {
    int n,total=0;
    for (n=0;n<3;n++) {
        if (recipe_good(recipe,n)!=NOGOOD) { total+=recipe_per(recipe,n)*normal_price(recipe_good(recipe,n)); }
    }
    return part_of(total,WORKSHARE,100);
}

/* percent a maker takes on top. A good reputation lets it take more */
int maker_profit(struct items* items,int maker) {
    return bigger(5+items->rep[maker]/4+way_of(items,maker)->profit,1);
}

/* what a maker charges for a machine, in dollars, and how much of it is materials and work */
int maker_price_parts(struct items* items,int item,int maker,int* materials,int* work) {
    int recipe=recipe_of(item),n,cents=0;
    *materials=0;*work=0;
    if (recipe<0) { return item_east_price(items,item); }
    for (n=0;n<3;n++) {
        if (recipe_good(recipe,n)!=NOGOOD) { cents+=material_cost(recipe,n,items->grade[maker]); }
    }
    *materials=cents;
    *work=work_cost(recipe);
    return bigger(part_of(cents+*work,100+maker_profit(items,maker),100)/100,1);
}

int maker_price(struct items* items,int item,int maker) {
    int materials,work;
    return maker_price_parts(items,item,maker,&materials,&work);
}

/* what something in the store costs. Machines made in town go by the cheapest maker, everything else comes from back east */
int item_price(struct items* items,int item) {
    int n,price,best=0;
    if (recipe_of(item)<0) { return item_east_price(items,item); }
    for (n=0;n<MAKERCOUNT;n++) {
        price=maker_price(items,item,n);
        if (best==0||price<best) { best=price; }
    }
    return best;
}

/* "$1.40" for 140 cents */
void text_add_dollars(char* text,int cents) {
    text_add(text,"$");text_add_int(text,cents/100);text_add(text,".");
    if (cents%100<10) { text_add(text,"0"); }
    text_add_int(text,cents%100);
}

/* "Swedish iron 16 x $0.72 = $11, Seasoned oak 40 x $0.36 = $14, work $9, profit $8" */
void maker_breakdown(char* text,struct items* items,int item,int maker) {
    int recipe=recipe_of(item),n,good,grade=items->grade[maker],materials,work,price;
    text[0]='\0';
    if (recipe<0) { return; }
    for (n=0;n<3;n++) {
        good=recipe_good(recipe,n);
        if (good==NOGOOD) { continue; }
        if (n>0) { text_add(text,", "); }
        text_add(text,tr(material_name(good,grade)));text_add(text," ");text_add_int(text,recipe_per(recipe,n));
        text_add(text," x ");text_add_dollars(text,part_of(material_price(good),grade_cost[grade],100));
        text_add(text," = $");text_add_int(text,material_cost(recipe,n,grade)/100);
    }
    price=maker_price_parts(items,item,maker,&materials,&work);
    text_add(text,", ");text_add(text,tr("work"));text_add(text," $");text_add_int(text,work/100);
    text_add(text,", ");text_add(text,tr("profit"));text_add(text," $");text_add_int(text,price-(materials+work)/100);
}

/* "Reputation 62, Greedy. Uses regular materials, breaks 6% of years" */
void maker_summary(char* text,struct items* items,int maker) {
    text[0]='\0';
    text_add(text,tr("Reputation"));text_add(text," ");text_add_int(text,items->rep[maker]);text_add(text,", ");
    text_add(text,tr(way_of(items,maker)->name));text_add(text,". ");
    text_add(text,tr("Uses"));text_add(text," ");text_add(text,tr(grade_names[items->grade[maker]]));text_add(text," ");
    text_add(text,tr("materials"));text_add(text,", ");text_add(text,tr("breaks"));text_add(text," ");
    text_add_int(text,grade_breaks[items->grade[maker]]);text_add(text,"% ");text_add(text,tr("of years"));
}

/* you bought a machine. The money goes to whoever made the materials and the rest to the Blacksmiths */
void maker_sell(struct items* items,int item,int maker) {
    int recipe=recipe_of(item),n,good,dollars,paid=0,price=maker_price(items,item,maker);
    for (n=0;n<3;n++) {
        good=recipe_good(recipe,n);
        if (good==NOGOOD) { continue; }
        dollars=smaller(material_cost(recipe,n,items->grade[maker])/100,price-paid);
        /* whatever the town doesn't make came from back east */
        if (guess_county!=NULL&&guess_county->have[good]) { town_pay(material_job(good),dollars); }
        paid+=dollars;
    }
    town_pay(JOBBLACKSMITHS,price-paid);
    items->made_by[item]=maker;
    items->made_grade[item]=items->grade[maker];
    items->sold[maker]+=10;
    items->in_use[maker]+=10;
}

/* how much the rival farms want a maker's machines: a lot more when its reputation is good, and a lot less when it's pricey */
int maker_pull(struct items* items,int maker) {
    int rep=items->rep[maker]+10,cost=part_of(grade_cost[items->grade[maker]]+WORKSHARE,100+maker_profit(items,maker),100);
    return rep*rep*100/bigger(cost*cost,1);
}

/* a maker switches materials, with a line in the news */
void maker_switch(struct market* market,struct items* items,int maker,int grade,const char* why) {
    char text[NEWSLEN*3];
    items->grade[maker]=grade;
    text[0]='\0';
    text_add(text,maker_name(items,maker));text_add(text," ");text_add(text,tr(why));
    add_news(market,text,"","");
}

/* ─── the market for machines ───────────────────────────────────── */

#define NORMALPROFIT 20 /* about what a maker takes on top */

/* dollars a machine goes for with regular materials at normal prices and the usual profit */
int machine_normal_price(int recipe) {
    int n,cents=0;
    for (n=0;n<3;n++) {
        if (recipe_good(recipe,n)!=NOGOOD) { cents+=recipe_per(recipe,n)*normal_price(recipe_good(recipe,n)); }
    }
    return bigger(part_of(cents+work_cost(recipe),100+NORMALPROFIT,100)/100,1);
}

/* what the rival farms paid for one on average, since they buy more from the makers they like */
int machine_price(struct items* items,int recipe) {
    int n,pull,total=0,sum=0;
    for (n=0;n<MAKERCOUNT;n++) {
        pull=maker_pull(items,n);
        total+=pull;sum+=pull*maker_price(items,recipe_table[recipe].item,n);
    }
    return (total>0)?sum/total:item_price(items,recipe_table[recipe].item);
}

/* Tenths of one kind of machine the rival farms buy in a year at a price, not counting the ones to replace what broke.
Every farm gets one about every USEDYEARS years, and fewer when they're pricey */
int machine_wanted(int rival_farms,int recipe,int price) {
    return part_of(rival_farms*10/USEDYEARS,price_response(machine_normal_price(recipe),price,GIVESOME),100);
}

int machine_invented(int recipe,int year) {
    return items_table[recipe_table[recipe].item].first_year<=year;
}

/* the year the makers last sold, for the Curves screen */
int machine_year() {
    return (guess_items!=NULL&&guess_items->past_year[0]>0)?guess_items->past_year[0]:1800;
}

/* Every year the rival farms buy machines, some of the old ones break, everybody talks about whose broke, and the makers
change their materials if they have to */
void makers_year(struct items* items,struct market* market,int year) {
    int n,broke,wanted,total_pull=0,pull[MAKERCOUNT],seen,target,costs,back;
    const struct maker_way *way;
    char text[NEWSLEN*3];
    struct county *county=&market->county;

    for (n=0;n<MAKERCOUNT;n++) { items->sold[n]=0;items->broke[n]=0; }
    /* how pricey iron and steel are next to normal */
    costs=(material_price(GOODIRON)*100/normal_price(GOODIRON)+material_price(GOODSTEEL)*100/normal_price(GOODSTEEL))/2;
    wanted=0; /* tenths of machines a year, of every kind there is */
    for (n=0;n<RECIPECOUNT;n++) {
        if (machine_invented(n,year)) { wanted+=machine_wanted(market->rival_total,n,machine_price(items,n)); }
    }
    for (n=0;n<MAKERCOUNT;n++) {
        broke=part_of(items->in_use[n],grade_breaks[items->grade[n]]*rand_range(60,140),10000);
        items->broke[n]+=broke;
        items->in_use[n]-=broke+items->in_use[n]/USEDYEARS;
        wanted+=broke;
    }
    for (n=0;n<MAKERCOUNT;n++) { pull[n]=maker_pull(items,n);total_pull+=pull[n]; }
    for (n=0;n<MAKERCOUNT;n++) {
        items->sold[n]+=share_of(wanted,pull[n],bigger(total_pull,1));
        items->in_use[n]+=share_of(wanted,pull[n],bigger(total_pull,1));
        /* the reputation goes a quarter of the way to what everybody saw break */
        seen=per_mille(items->broke[n],bigger(items->in_use[n]+items->broke[n],1));
        target=keep_between(100-seen*4/10,5,98);
        items->rep[n]=keep_between((items->rep[n]*3+target)/4+rand_range(-3,3),0,100);
    }

    /* now and then something happens to a maker. How likely depends on how it does business */
    for (n=0;n<MAKERCOUNT;n++) {
        way=way_of(items,n);
        if (items->grade[n]==GRADECHEAP&&rand_range(1,1000)<=60*way->scandals/100) {
            items->rep[n]=bigger(items->rep[n]-25,0);
            text[0]='\0';text_add(text,tr("A whole batch of machines from"));text_add(text," ");text_add(text,maker_name(items,n));
            text_add(text," ");text_add(text,tr("broke in the first frost."));
            add_news(market,text,"","");
        }
        if (items->grade[n]==GRADEBEST&&rand_range(1,1000)<=40*way->ribbons/100) {
            items->rep[n]=smaller(items->rep[n]+10,100);
            text[0]='\0';text_add(text,maker_name(items,n));text_add(text," ");text_add(text,tr("won a blue ribbon at the county fair."));
            add_news(market,text,"","");
        }
    }

    /* makers change their materials. Maker n usually uses grade n */
    for (n=0;n<MAKERCOUNT&&year>=1800+SETTLEYEARS;n++) {
        way=way_of(items,n);
        /* a maker that went cheaper goes back once it costs too much reputation, or the materials got cheap again */
        back=(n==GRADEBEST)?(items->rep[n]<60):(items->rep[n]<40||costs<115);
        if (items->grade[n]<n&&back) {
            maker_switch(market,items,n,n,"went back to its usual materials.");
        } else if (items->grade[n]==n) {
            /* one that switches a lot does it when iron is only a little pricey, one that never does waits for a lot */
            if (n==GRADECHEAP&&items->rep[n]<25&&rand_range(1,100)<=smaller(50*way->switching/100,100)) {
                maker_switch(market,items,n,GRADEREGULAR,"swore off cheap iron after its reputation hit rock bottom.");
            } else if (n==GRADEREGULAR&&costs>=135-(way->switching-100)/8&&rand_range(1,100)<=smaller(40*way->switching/100,100)) {
                maker_switch(market,items,n,GRADECHEAP,"started using cheap iron to keep its prices down.");
            } else if (n==GRADEBEST&&items->sold[n]*8<wanted&&rand_range(1,100)<=smaller(20*way->switching/100,100)) {
                maker_switch(market,items,n,GRADEREGULAR,"started using regular materials so it could sell more.");
            }
        } else if (items->grade[n]>n&&items->rep[n]>=55&&rand_range(1,100)<=smaller(30*way->switching/100,100)) {
            maker_switch(market,items,n,n,"went back to its old ways. Cheap iron is cheaper.");
        }
    }
    if (county->bessemer&&year==BESSEMERYEAR) { add_news(market,tr("Steel is a lot cheaper now, so the machines made of it are too."),"",""); }

    /* this year, for the makers screen */
    for (n=MAKERYEARS-1;n>0;n--) { items->past_year[n]=items->past_year[n-1]; }
    for (n=MAKERCOUNT*MAKERYEARS-1;n>=MAKERCOUNT;n--) { items->past_rep[n]=items->past_rep[n-MAKERCOUNT]; }
    items->past_year[0]=year;
    for (n=0;n<MAKERCOUNT;n++) { items->past_rep[n]=items->rep[n]; }
    items->past_count=smaller(items->past_count+1,MAKERYEARS);
}

#endif
