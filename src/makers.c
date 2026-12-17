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
*/

#define WORKSHARE 80    /* the work on a machine costs this percent of what regular materials for it cost at normal prices.
                           It's mostly pay, so it goes with prices in town, not with what the materials cost this year */
#define RECIPECOUNT 5
#define USEDYEARS 10    /* the rival farms keep a machine about this long, if it doesn't break first */
#define SETTLEYEARS 5  /* makers stick with their materials the first few years, while prices in town settle down */

const int grade_cost[GRADES]={ 70,100,145 }; /* percent of what the regular stuff costs */
const int grade_breaks[GRADES]={ 15,6,2 };   /* percent chance a year a machine made of it breaks */
const char* grade_names[GRADES]={ "cheap","regular","the best" };

struct maker_info {
    const char* name;
    int usual;           /* the grade it likes to use */
    unsigned int color;
    const char* about;
};

const struct maker_info maker_table[MAKERCOUNT]={
    { "Cut-Rate Clem's",GRADECHEAP,ORANGE,"Clem buys whatever iron is cheapest and paints over the cracks." },
    { "Honest Abner's",GRADEREGULAR,GREEN,"Abner uses regular stuff and charges a fair price." },
    { "Phineas & Daughters",GRADEBEST,MAGENTA,"Only the finest iron and seasoned oak. Priced like it." }
};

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
    return 5+items->rep[maker]/4;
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

/* "Reputation 62. Uses regular materials, breaks 6% of years" */
void maker_summary(char* text,struct items* items,int maker) {
    text[0]='\0';
    text_add(text,tr("Reputation"));text_add(text," ");text_add_int(text,items->rep[maker]);text_add(text,". ");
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
    text_add(text,maker_table[maker].name);text_add(text," ");text_add(text,tr(why));
    add_news(market,text,"","");
}

/* Every year the rival farms buy machines, some of the old ones break, everybody talks about whose broke, and the makers
change their materials if they have to */
void makers_year(struct items* items,struct market* market,int year) {
    int n,broke,wanted,total_pull=0,pull[MAKERCOUNT],seen,target,costs,back;
    char text[NEWSLEN*3];
    struct county *county=&market->county;

    for (n=0;n<MAKERCOUNT;n++) { items->sold[n]=0;items->broke[n]=0; }
    /* how pricey iron and steel are next to normal */
    costs=(material_price(GOODIRON)*100/normal_price(GOODIRON)+material_price(GOODSTEEL)*100/normal_price(GOODSTEEL))/2;
    wanted=market->rival_total*10*3/10; /* tenths of machines a year */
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

    /* now and then something happens to a maker */
    for (n=0;n<MAKERCOUNT;n++) {
        if (items->grade[n]==GRADECHEAP&&rand_range(1,100)<=6) {
            items->rep[n]=bigger(items->rep[n]-25,0);
            text[0]='\0';text_add(text,tr("A whole batch of machines from"));text_add(text," ");text_add(text,maker_table[n].name);
            text_add(text," ");text_add(text,tr("broke in the first frost."));
            add_news(market,text,"","");
        }
        if (items->grade[n]==GRADEBEST&&rand_range(1,100)<=4) {
            items->rep[n]=smaller(items->rep[n]+10,100);
            text[0]='\0';text_add(text,maker_table[n].name);text_add(text," ");text_add(text,tr("won a blue ribbon at the county fair."));
            add_news(market,text,"","");
        }
    }

    /* makers change their materials */
    for (n=0;n<MAKERCOUNT&&year>=1800+SETTLEYEARS;n++) {
        /* a maker that went cheaper goes back once it costs too much reputation, or the materials got cheap again */
        back=(maker_table[n].usual==GRADEBEST)?(items->rep[n]<60):(items->rep[n]<40||costs<115);
        if (items->grade[n]<maker_table[n].usual&&back) {
            maker_switch(market,items,n,maker_table[n].usual,"went back to its usual materials.");
        } else if (items->grade[n]==maker_table[n].usual) {
            if (items->grade[n]==GRADECHEAP&&items->rep[n]<25&&rand_range(1,100)<=50) {
                maker_switch(market,items,n,GRADEREGULAR,"swore off cheap iron after its reputation hit rock bottom.");
            } else if (items->grade[n]==GRADEREGULAR&&costs>=135&&rand_range(1,100)<=40) {
                maker_switch(market,items,n,GRADECHEAP,"started using cheap iron to keep its prices down.");
            } else if (items->grade[n]==GRADEBEST&&items->sold[n]*8<wanted&&rand_range(1,100)<=20) {
                maker_switch(market,items,n,GRADEREGULAR,"started using regular materials so it could sell more.");
            }
        } else if (items->grade[n]>maker_table[n].usual&&items->rep[n]>=55&&rand_range(1,100)<=30) {
            maker_switch(market,items,n,maker_table[n].usual,"went back to its old ways. Cheap iron is cheaper.");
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
