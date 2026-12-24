#ifndef ECONOMY
#define ECONOMY

extern unsigned long get_rand(void);
extern int print_int(int num);
extern int print_char(char* c);
extern unsigned long my_strlen(const char* s);

#include "gfx.c"
#include "initfarmsetup.c"
#include "effects.c"
#include "bank.c"
#include "thisyear.c"
#include "history.c"
#include "weather.c"
#include "barn.c"

/*
How the market works:
- The whole county buys and sells. Townsfolk eat crops, and workshops buy them to make things: Corn goes into Whiskey,
  Wheat into Flour and then Bread, and so on. county.c has all of it. The town tries prices until what folks want matches
  what got grown, and that's the price you get.
- Rival farmers and your farms grow crops. That is the supply. The more farmhands in town, the more rival farms there are.
- Prices never go under 1/5 or over 3x the normal price. Merchants from the city ship crops in when they get way too pricey and buy up gluts.
- After every harvest rival farmers look at the prices. About half of them switch to whatever paid the best (price squared, so they really chase it).
  They always chase last year's price, so if everybody piles into Corn the Corn price crashes the next year.
- If food gets too expensive folks switch to other crops and people move away. Cheap food makes the town boom.
- The weather changes how much everybody harvests. weather.c has the rain all over the country and El Nino.
- Random events can mess with all of it (see effects.c and events.c).
If you watch the graphs you can see where the rivals are going and plant the other thing.
*/

#define GRAPHYEARS 30
#define GRAPHROWS 11
#define GRAPHLEFT 350
#define GRAPHTOP 84
#define GRAPHW 420
#define GRAPHH 300
#define MAXCROPS 8
#define MAXNEWS 12

#define FIELDPRICE 0
#define FIELDSUPPLY 1
#define FIELDDEMAND 2
#define FIELDRIVALS 3
#define FIELDPOPULATION 4
#define FIELDMONEY 5
#define FIELDFOOD 6

/* One year of the whole town. Kept newest first like the crop years */
struct market_year {
    int year;
    int population;
    int money;
    int food_index;
    int rival_total;
    struct market_year* next_year;
};

struct market {
    int population;
    int growth;      /* townsfolk per 1000 that moved in this year */
    int weather;     /* percent of a normal harvest */
    int next_weather; /* what next year's weather is going to be. Only the Almanac knows */
    int food_index;  /* 100 means food costs what it normally does */
    int rival_total; /* how many farms the rival farmers have */
    int news_count;
    char news[MAXNEWS][NEWSLEN];
    struct market_year* history;
    struct county county;  /* everybody in town and everything they make */
};

const char* news_shortage[]={
    " shortage! People are lining up at the general store.",
    " ran short. The mayor is blaming the weather.",
    " prices soar. Grandma is hiding hers in the cellar.",
    " prices went so high that the bank takes sacks instead of money.",
    " ran out on every shelf in town. Riots are being considered."
};
const char* news_glut[]={
    " glut! The pigs are eating most of the crop.",
    " prices crashed. There's a pile outside the church.",
    " piled up everywhere. Kids are throwing some at each other.",
    " got so cheap that the general store gives some away with nails.",
    " went for less than the price of the barrel."
};
const char* news_rush[]={
    "Rival farmers are rushing to plant ",
    "Word around town is everybody wants to grow ",
    "The seed store sold out of seeds for "
};
const char* news_flee[]={
    "Rival farmers are giving up on ",
    "Nobody at the tavern wants to grow ",
    "The seed store can't give away seeds for "
};

/* the county the planting screen reads its price guesses off of. There's only ever one game going */
struct county* guess_county=NULL;
struct market* guess_market=NULL; /* the game's town, for the Curves screen's machines */

struct market* create_market() {
    struct market *market=(struct market*)mem_alloc(sizeof(struct market));
    market->population=1000;
    market->growth=20;
    market->weather=100;
    weather_start();
    market->next_weather=harvest_from_rain(weather.next_rain[home_area()]);
    market->food_index=100;
    market->rival_total=36;
    market->news_count=0;
    market->history=NULL;
    mem_set(&market->county,0,sizeof(struct county));
    guess_county=&market->county;
    guess_market=market;
    return market;
}

/* headlines from before the harvest, like what Congress did. market_harvest puts them first */
int early_count=0;
char early_news[MAXNEWS][NEWSLEN];

/* "the Red Rock Ore Co.. Prices" only needs one of those */
void one_dot(char* text) {
    int n,at=0;
    for (n=0;text[n];n++) { if (text[n]!='.'||text[n+1]!='.'||text[n+2]=='.'||(n>0&&text[n-1]=='.')) { text[at++]=text[n]; } }
    text[at]='\0';
}
void add_early_news(const char* text) {
    int n;
    if (early_count>=MAXNEWS) { return; }
    for (n=0;text[n]!='\0'&&n<NEWSLEN-1;n++) { early_news[early_count][n]=text[n]; }
    early_news[early_count][n]='\0';
    early_count++;
}

void add_news(struct market* market,const char* part_1,const char* part_2,const char* part_3) {
    char whole[NEWSLEN*3];
    char* line;
    int n;
    if (market->news_count>=MAXNEWS) { return; }
    line=market->news[market->news_count++];
    /* NEWSLEN is long enough for the longest headline + crop name. Anything longer gets cut off */
    whole[0]='\0';
    text_add(whole,part_1);
    text_add(whole,part_2);
    text_add(whole,part_3);
    one_dot(whole);
    for (n=0;whole[n]!='\0'&&n<NEWSLEN-1;n++) { line[n]=whole[n]; }
    line[n]='\0';
}

int player_farms_growing(struct farm* farms,int crop_n,struct effect* effects) {
    int count=0;
    while (farms!=NULL) {
        if (farms->current_crop==crop_n&&!effect_active(effects,EFFECTDROUGHT,farms->name)&&!effect_active(effects,EFFECTNOWATER,farms->name)) { count++; }
        farms=farms->next_farm;
    }
    return count;
}

int count_crops(struct crop* crops) {
    int count=0;
    while (crops!=NULL) { count++;crops=crops->next_crop; }
    return count;
}

/* the county works out who does what before the first year. Old saves that don't have a county do it when they load */
void market_settle(struct market* market,struct crop* crops) {
    struct crop *crop_iter;
    int good;
    town_level=LEVELONE;world_level=LEVELONE;
    county_settle(&market->county,crops,&market->population,&market->rival_total);
    bank_settle(&market->county,1800);
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        good=good_for_crop(crop_iter);
        if (good==NOGOOD) { continue; }
        crop_iter->demand=bigger(1,(market->county.wanted[good]+50)/100);
        crop_iter->supply=crop_iter->rival_farms;
    }
}

/* you paid a job in town some dollars, or got paid by one when it's less than 0 */
void town_pay(int job,int dollars) {
    bank_player_pays(guess_county,job,dollars);
}

/* dollars at 1800 prices, at the prices in town this year */
int town_dollars(int dollars) {
    return part_of(dollars,town_level,LEVELONE);
}

/* and at the prices back east, for things that come from there */
int east_dollars(int dollars) {
    return part_of(dollars,world_level,LEVELONE);
}

/* the bank pays interest on your money, or charges it on what you owe, and you lose part of it when the bank fails.
It shows up in This Year */
int bank_interest(struct market* market,int money) {
    int lost=bank_player_lost(&market->county,money),interest;
    if (lost>0) { year_cost_add("Bank failure",lost); }
    interest=bank_player_interest(&market->county,money-lost);
    if (interest>0) { year_interest_add(interest); }
    if (interest<0) { year_cost_add("Bank interest",-interest); }
    return interest-lost;
}

/* about what a crop sells for if this many farms grow it, read off the town's demand curve. -1 before the first harvest */
int market_guess(struct crop* crop,int farms) {
    if (guess_county==NULL) { return -1; }
    return county_guess(guess_county,good_for_crop(crop),farms*100);
}

/* the headlines the county came up with, starting at first */
void add_county_news(struct market* market,int first) {
    int n;
    for (n=first;n<market->county.news_count;n++) { add_news(market,market->county.news[n],"",""); }
}

/* Every crop gets sold. The whole county's supply and demand set this year's prices */
/* Events such as hail already penalize individual farms via EFFECTHARVEST.
   Use the unmodified season here to avoid charging for them twice. */
int growing_percent=100;
void market_harvest(struct market* market,struct farm* farms,struct crop* crops,struct effect* effects,int year) {
    struct county *county=&market->county;
    struct crop *crop_iter;
    struct crop_year *new_year;
    int grown[GOODCOUNT],rival_grown[GOODCOUNT],demand_pct[GOODCOUNT];
    int crop_n=0,index_acc=0,old_price,rival_supply,good;

    market->news_count=0;
    for (crop_n=0;crop_n<early_count;crop_n++) { add_news(market,early_news[crop_n],"",""); }
    early_count=0;crop_n=0;
    growing_percent=market->next_weather;
    market->weather=effect_percent(effects,EFFECTWEATHER,ALLTARGETS,market->next_weather);
    /* next year gets decided now, all over the country. Only the Almanac knows */
    weather_plan();
    market->next_weather=harvest_from_rain(weather.next_rain[home_area()]);
    if (market->weather>=110) { add_news(market,"Great growing weather! Everybody harvested extra.","",""); }
    if (market->weather<=90) { add_news(market,"A rough growing season. Harvests came in light.","",""); }

    /* what every farm grew, in bushels. 100 bushels is a farm's worth */
    if (!county->settled) { market_settle(market,crops); }
    for (good=0;good<GOODCOUNT;good++) { grown[good]=0;rival_grown[good]=0;demand_pct[good]=100; }
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop,crop_n++) {
        good=good_for_crop(crop_iter);
        if (good==NOGOOD) { continue; }
        rival_supply=effect_percent(effects,EFFECTRIVALS,crop_n,crop_iter->rival_farms*(market->weather+rand_range(-10,10)));
        if (effect_active(effects,EFFECTBUGS,crop_n)||effect_active(effects,EFFECTBLIGHT,crop_n)) { rival_supply/=2; }
        rival_grown[good]=rival_supply;
        grown[good]=rival_supply+player_farms_growing(farms,crop_n,effects)*(100-barn.keep)+barn.sold[good];
        demand_pct[good]=effect_percent(effects,EFFECTDEMAND,crop_n,100);
    }
    mem_set(barn.sold,0,sizeof(barn.sold));
    county->bessemer=(year>=BESSEMERYEAR);
    bank_before(county,year);
    county_year(county,crops,grown,rival_grown,demand_pct,market->population,year);
    if (year==BESSEMERYEAR) { county_news(county,"The first Bessemer converter fired up. Steel takes a lot less iron and coal to make now.","","",""); }
    bank_after(county,year);

    crop_n=0;
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        old_price=crop_iter->price;
        good=good_for_crop(crop_iter);
        if (good!=NOGOOD) {
            crop_iter->price=old_price>0?(old_price*3+county->price[good]+2)/4:county->price[good];
            crop_iter->supply=bigger(1,(county->made[good]+50)/100);
            crop_iter->demand=bigger(1,(county->wanted[good]+50)/100);
        }
        if (effect_active(effects,EFFECTCRASH,crop_n)) { crop_iter->price=0; }
        /* next to what's normal at this year's prices, so plain inflation doesn't look like a shortage */
        index_acc+=crop_iter->price*100/((good!=NOGOOD)?normal_price(good):crop_iter->base_price*FARMPREMIUM/100);
        old_price=part_of(old_price,1000+county->bank.inflation,1000);

        if (crop_iter->price>=old_price*13/10) { add_news(market,crop_iter->name,news_shortage[rand_range(0,4)],""); }
        if (crop_iter->price<=old_price*7/10) { add_news(market,crop_iter->name,news_glut[rand_range(0,4)],""); }

        new_year=(struct crop_year*)mem_alloc(sizeof(struct crop_year));
        new_year->year=year;
        new_year->price=crop_iter->price;
        new_year->supply=crop_iter->supply;
        new_year->demand=crop_iter->demand;
        new_year->rival_farms=crop_iter->rival_farms;
        new_year->next_year=crop_iter->history;
        crop_iter->history=new_year;
        crop_n++;
    }
    market->food_index=index_acc/crop_n;
    add_county_news(market,0);
}

/* ─── the cobweb ────────────────────────────────────────────────── */

#define COBODDS 3     /* out of 100 years one starts, when some crop is pricey enough */
#define COBYEARS 7
#define COBPRICEY 112 /* percent of normal it has to cost to get everybody going */
const int cob_most[COBYEARS]={ 8,14,21,27,32,36,40 }; /* the most percent the farms swing with this many years to go, so it calms down */

/* Every now and then all the rival farmers plant whatever was pricey last year, all at once. Then there's way too much of
it and the price drops, so next year nobody plants it and it's pricey again. On the supply and demand graph it goes around
like a spider web. It's only ever one crop, it can only swing so far, and it stops after a few years */
void cobweb_year(struct market* market,struct crop* crops) {
    struct economy *eco=&market->county.bank.eco;
    struct crop *crop,*picked=NULL;
    int good,pct,found=0,most;
    if (!market->county.past_count) { return; }
    if (!eco->cob_left) {
        if (rand_range(1,100)>COBODDS) { return; }
        for (crop=crops;crop!=NULL;crop=crop->next_crop) {
            good=good_for_crop(crop);
            if (good==NOGOOD||crop->rival_farms<4||market->county.price[good]*100/normal_price(good)<COBPRICEY) { continue; }
            if (rand_range(1,++found)==1) { picked=crop; }
        }
        if (picked==NULL) { return; }
        eco->cob_good=good_for_crop(picked);eco->cob_start=market->county.past_year[0];eco->cob_left=COBYEARS;
        eco->cob_farms=picked->rival_farms;eco->cob_count++;
        add_news(market,"Everybody saw the price of ",picked->name,", and now everybody wants to plant some.");
    }
    for (crop=crops;crop!=NULL&&good_for_crop(crop)!=eco->cob_good;crop=crop->next_crop) { }
    if (crop==NULL) { eco->cob_left=0;return; }
    eco->cob_left--;
    most=cob_most[eco->cob_left];
    pct=market->county.price[eco->cob_good]*100/normal_price(eco->cob_good);
    crop->rival_farms=bigger(part_of(eco->cob_farms,100+keep_between((pct-100)*2,-most,most),100),1);
    if (!eco->cob_left) { add_news(market,"The price of ",crop->name," should stop jumping up and down so much now."); }
}

/* People move in or out and switch jobs, rival farmers decide what to plant next year, and tastes change */
void market_plan_next_year(struct market* market,struct crop* crops) {
    struct county *county=&market->county;
    struct crop *crop_iter;
    int weight_sum=0,target,old_rivals,old_population=market->population,first_news=county->news_count,farms;

    /* the town grows about like it always did. Pricey food and hungry folks slow it down */
    market->growth=rand_range(10,30);
    if (market->food_index>150) { market->growth-=25;add_news(market,"Food is too expensive. People are moving away.","",""); }
    if (market->food_index<80) { market->growth+=10;add_news(market,"Food is cheap! The town is booming.","",""); }
    if (county_hungry(county)>15) {
        market->growth-=county_hungry(county);
        add_news(market,"People are going hungry. Some of them packed up and left.","","");
    }
    county_plan(county,market->growth,&market->population,&market->rival_total);
    add_county_news(market,first_news);

    /* high prices bring in new farmers with their farmhands, and low ones bust some */
    if (market->food_index>140) {
        farms=rand_range(1,3);
        market->rival_total+=farms;
        county_add_folks(county,JOBFARMHANDS,farms*county->farmhands_per_farm);
        add_news(market,"Food prices are so high new farmers are moving to town.","","");
    }
    if (market->food_index<70&&market->rival_total>10) {
        farms=rand_range(1,3);
        market->rival_total-=farms;
        county_add_folks(county,JOBFARMHANDS,-farms*county->farmhands_per_farm);
        add_news(market,"Food prices are so low some rival farmers went bust.","","");
    }
    market->population=county_total(county)/10;

    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        weight_sum+=crop_iter->price*crop_iter->price/crop_iter->base_price+1;
    }
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        old_rivals=crop_iter->rival_farms;
        target=market->rival_total*(crop_iter->price*crop_iter->price/crop_iter->base_price+1)/weight_sum;
        crop_iter->rival_farms=(crop_iter->rival_farms+target)/2+rand_range(-1,1);
        if (crop_iter->rival_farms<1) { crop_iter->rival_farms=1; }
        if (crop_iter->rival_farms>=old_rivals+3) { add_news(market,news_rush[rand_range(0,2)],crop_iter->name,"."); }
        if (crop_iter->rival_farms<=old_rivals-3) { add_news(market,news_flee[rand_range(0,2)],crop_iter->name,"."); }

        /* expensive food makes folks eat something else, cheap food makes them eat more. Sometimes there's just a fad */
        if (crop_iter->price>crop_iter->base_price*FARMPREMIUM/100*3/2&&rand_range(0,1)) { crop_iter->taste--; }
        if (crop_iter->price<crop_iter->base_price*FARMPREMIUM/100*2/3&&rand_range(0,1)) { crop_iter->taste++; }
        if (rand_range(1,12)==1) {
            crop_iter->taste+=rand_range(0,1)?2:-2;
            add_news(market,crop_iter->name,(crop_iter->taste>10)?" got popular in town, so people buy more.":" went out of style in town, so people buy less.","");
        }
        if (crop_iter->taste<4) { crop_iter->taste=4; }
        if (crop_iter->taste>20) { crop_iter->taste=20; }
    }
    county_tastes(county,crops);
    cobweb_year(market,crops);

    if (market->population/1000!=old_population/1000) {
        add_news(market,market->population>old_population?"The town grew past another 1000 people!":"The town shrank below another 1000 people.","","");
    }
}

void market_record_year(struct market* market,int money,int year) {
    struct market_year *new_year=(struct market_year*)mem_alloc(sizeof(struct market_year));
    new_year->year=year;
    new_year->population=market->population;
    new_year->money=money;
    new_year->food_index=market->food_index;
    new_year->rival_total=market->rival_total;
    new_year->next_year=market->history;
    market->history=new_year;
}

/* Fills out[] oldest to newest with up to GRAPHYEARS years of a crop. Returns how many years */
int crop_history(struct crop* crop,int field,int* out) {
    struct crop_year *year_iter=crop->history;
    int count=0,i;
    while (year_iter!=NULL&&count<GRAPHYEARS) { count++;year_iter=year_iter->next_year; }
    year_iter=crop->history;
    for (i=count-1;i>=0;i--) {
        switch (field) {
            case FIELDPRICE: { out[i]=year_iter->price;break; }
            case FIELDSUPPLY: { out[i]=year_iter->supply;break; }
            case FIELDDEMAND: { out[i]=year_iter->demand;break; }
            default: { out[i]=year_iter->rival_farms;break; }
        }
        year_iter=year_iter->next_year;
    }
    return count;
}

/* Fills values[] with every crop's history, one crop after another. Returns how many years each crop has */
#define NOPOINT -999999 /* a year a line on a graph has nothing for */

/* A crop that showed up later has fewer years, so the years before it came are NOPOINT, and nothing gets drawn there */
int all_crop_history(struct crop* crops,int field,int* values,int* series_count) {
    int temp[GRAPHYEARS];
    struct crop *crop_iter;
    int count=0,most=0,i;
    for (crop_iter=crops,i=0;crop_iter!=NULL&&i<MAXCROPS;crop_iter=crop_iter->next_crop,i++) { most=bigger(most,crop_history(crop_iter,field,temp)); }
    *series_count=0;
    while (crops!=NULL&&*series_count<MAXCROPS) {
        count=crop_history(crops,field,temp);
        for (i=0;i<most;i++) { values[*series_count*most+i]=(i<most-count)?NOPOINT:temp[i-(most-count)]; }
        (*series_count)++;
        crops=crops->next_crop;
    }
    return most;
}

int market_history(struct market* market,int field,int* out) {
    struct market_year *year_iter=market->history;
    int count=0,i;
    /* your money only goes back to when you got here. The town goes back before that */
    while (year_iter!=NULL&&count<GRAPHYEARS&&(field!=FIELDMONEY||year_iter->year>=1800)) { count++;year_iter=year_iter->next_year; }
    year_iter=market->history;
    for (i=count-1;i>=0;i--) {
        switch (field) {
            case FIELDPOPULATION: { out[i]=year_iter->population;break; }
            case FIELDMONEY: { out[i]=year_iter->money;break; }
            default: { out[i]=year_iter->food_index;break; }
        }
        year_iter=year_iter->next_year;
    }
    return count;
}

int first_graph_year(struct market* market,int count) {
    struct market_year *year_iter=market->history;
    if (year_iter==NULL) { return 0; }
    return year_iter->year-count+1;
}

/* picks a round number to step the graph's labels by so there are about 5 of them */
int nice_tick(int range) {
    int step=1,raw=(range+4)/5;
    if (raw<1) { raw=1; }
    while (step*10<=raw) { step*=10; }
    if (step>=raw) { return step; }
    if (step*2>=raw) { return step*2; }
    if (step>=10&&step*5/2>=raw) { return step*5/2; }
    if (step*5>=raw) { return step*5; }
    return step*10;
}

void graph_range(int* values,int count,int* low,int* high,int* tick) {
    int i,min_val=0,max_val=1;
    for (i=0;i<count;i++) {
        if (values[i]==NOPOINT) { continue; }
        if (values[i]<min_val) { min_val=values[i]; }
        if (values[i]>max_val) { max_val=values[i]; }
    }
    *tick=nice_tick(max_val-min_val);
    *high=(max_val+*tick-1)/(*tick)*(*tick);
    *low=(min_val<0)?-((-min_val+*tick-1)/(*tick)*(*tick)):0;
}

/* ─── terminal graphs ────────────────────────────────────────────── */

void print_padded_int(int num,int width) {
    int str_len=print_int(num);
    while (str_len++<width) say(" ");
}

void print_ascii_graph(int* values,int series_count,int point_count,const char* symbols,int first_year,const char* unit) {
    int low,high,tick,row,i,series,level,str_len;
    char symbol;

    graph_range(values,series_count*point_count,&low,&high,&tick);
    for (row=GRAPHROWS;row>=1;row--) {
        str_len=0;
        if ((row-1)%2==0) {
            str_len=say(unit);
            str_len+=print_int(low+(high-low)*(row-1)/(GRAPHROWS-1)); /* 11 rows means every other row is a tick */
        }
        while (str_len++<8) say(" ");
        say("|");
        for (i=0;i<point_count;i++) {
            symbol=' ';
            for (series=0;series<series_count;series++) {
                if (values[series*point_count+i]==NOPOINT) { continue; }
                level=((values[series*point_count+i]-low)*(GRAPHROWS-1)*2+(high-low))/(2*(high-low))+1;
                if (level==row) { symbol=(symbol==' ')?symbols[series]:'*'; }
            }
            print_char(&symbol);
        }
        say("\n");
    }
    say("        +");
    for (i=0;i<point_count;i++) say("-");
    say("\n         ");
    print_int(first_year);
    for (i=8;i<point_count;i++) say(" ");
    if (point_count>=8) { print_int(first_year+point_count-1); }
    say("\n");
}

void print_ascii_bars(const char* label,int value,int max_val,char symbol) {
    int i,str_len;
    str_len=say(label);
    while (str_len++<10) say(" ");
    for (i=0;i<value*40/max_val;i++) print_char(&symbol);
    say(" ");print_int(value);say("\n");
}

/* bushels as loads with one number after the dot, like 12.3. With with_sign it gets a + when it's more than 0 */
/* "2.9" for 29, "-0.4" for -4 */
void text_add_tenths(char* text,int tenths) {
    if (tenths<0) { text_add(text,"-");tenths=-tenths; }
    text_add_int(text,tenths/10);text_add(text,".");text_add_int(text,tenths%10);
}

void loads_text(char* out,int bushels,int with_sign) {
    char num_buf[12];
    out[0]='\0';
    if (bushels<0) { text_add(out,"-");bushels=-bushels; } else if (with_sign&&bushels>0) { text_add(out,"+"); }
    bushels=(bushels+5)/10; /* tenths of a load */
    int_to_str(bushels/10,num_buf);
    text_add(out,num_buf);
    text_add_char(out,'.');
    text_add_char(out,(char)('0'+bushels%10));
}

/* prints text in the current language and spaces after it out to width. Always at least one space */
void print_column(const char* text,int width) {
    int len=say(text);
    do { say(" "); } while (++len<width);
}

void print_raw_column(const char* text,int width) {
    int len=print_text(text);
    do { print_text(" "); } while (++len<width);
}

void print_percent_column(int value,int width) {
    int len=print_int(value);
    len+=print_text("%");
    do { print_text(" "); } while (++len<width);
}

/* what happened to a good's price since last year, like +5 or -12 */
void price_change_text(char* out,int now,int before) {
    out[0]='\0';
    if (now>before) { text_add_char(out,'+'); }
    text_add_int(out,now-before);
}

void print_goods_table(struct county* county) {
    char text[20];
    int good,n;
    say("\nEverything bought and sold in town this year. Loads, and $ a load\n");
    print_column("Good",16);print_column("Price",8);print_column("Normal",8);print_column("Made",9);print_column("Wanted",9);print_column("Shipped",9);say("+/-\n");
    for (n=0;n<GOODCOUNT;n++) {
        good=good_order[n];
        if (!county->have[good]) { continue; }
        print_column(good_table[good].name,16);
        text[0]='\0';text_add_char(text,'$');text_add_int(text,county->price[good]);print_raw_column(text,8);
        print_percent_column(county->price[good]*100/normal_price(good),8);
        loads_text(text,county->made[good],0);print_raw_column(text,9);
        loads_text(text,county->wanted[good],0);print_raw_column(text,9);
        loads_text(text,county->shipped[good],1);print_raw_column(text,9);
        price_change_text(text,county->price[good],county->last_price[good]);print_text(text);
        say("\n");
    }
    say("Shipped is what merchants from the city brought in (+) or bought up and took away (-).\n");
}

void print_townsfolk_table(struct county* county) {
    char text[20];
    int n,row;
    say("\nEvery job in town and how it's doing\n");
    print_column("Job",16);print_column("People",8);print_column("Pay",7);print_column("Fed",7);print_column("Fun",7);print_column("Moved",8);say("Busy\n");
    for (row=0;row<JOBCOUNT;row++) {
        n=job_order[row];
        if (county->people[n]<10&&!(is_workshop(n)&&county->open[n])) { continue; }
        print_column(job_table[n].name,16);
        text[0]='\0';text_add_int(text,county->people[n]/10);print_raw_column(text,8);
        print_percent_column(county->pay[n],7);
        print_percent_column(county->fed[n],7);
        print_percent_column(county->fun[n],7);
        text[0]='\0';
        if (county->moved[n]>=10) { text_add_char(text,'+'); }
        if (county->moved[n]>=10||county->moved[n]<=-10) { text_add_int(text,county->moved[n]/10); }
        print_raw_column(text,8);
        if (is_workshop(n)) { print_int(county->run[n]);print_text("%"); }
        say("\n");
    }
    say("Pay is what they made for every $100 it costs them to live. Fun is how many of the nice things they could afford.\n");
    say("Busy is how hard the workshop ran. Workshops slow down when what they make sells for less than what it's made of.\n");
}

/* which good the Curves screen shows */
#define MACHINECOUNT 5 /* the machines the makers in town make, makers.c's recipes */
#define THINGCOUNT (GOODCOUNT+MACHINECOUNT) /* every good, then every machine. The Curves screen has a page for each */
#define ICONCODE 100 /* clicking a good's picture on the Year Report's Curves gives ICONCODE plus which one */
#define CURVEICONCODE (VIEWCODE-61) /* and in the Market tab, CURVEICONCODE minus which one */

struct crop* shown_crops=NULL; /* the crops on the last graph, for what a farm gets paid */
int curve_good=GOODCORN; /* the page the Curves screen is on, a good or GOODCOUNT and up for a machine */

/* the goods page is in goods.c, after the machines */
void print_curve_table(struct county* county);
int gui_curve_graph(struct county* county);
int curve_spot_pick(int code);


/* moves the Curves screen to the next good in town, or the one before with step -1 */
/* how much folks care what it costs */
const char* give_about(int good) {
    if (good_table[good].tier==TIERINPUT) { return "Derived demand. Workshops buy it to make things, so demand depends on what those sell for."; }
    return give_text[good_table[good].give];
}

void print_crop_land(struct crop* crops,int year);
void print_market_graph(struct market* market,struct crop* crops,int graph) {
    int values[MAXCROPS*GRAPHYEARS];
    char symbols[MAXCROPS+1];
    struct crop *crop_iter;
    int series=0,count=0,max_val=1;

    for (crop_iter=crops;crop_iter!=NULL&&series<MAXCROPS;crop_iter=crop_iter->next_crop) {
        symbols[series]=crop_iter->name[0];
        if (crop_iter->supply>max_val) { max_val=crop_iter->supply; }
        if (crop_iter->demand>max_val) { max_val=crop_iter->demand; }
        series++;
    }

    switch (graph) {
        case 2: {
            say("\nCrop Prices (each crop is its first letter, * is more than one)\n");
            count=all_crop_history(crops,FIELDPRICE,values,&series);
            print_ascii_graph(values,series,count,symbols,first_graph_year(market,count),"$");
            break;
        }
        case 3: { print_curve_table(&market->county);break; }
        case 4: {
            print_crop_land(crops,history_year);
            break;
        }
        case 5: {
            say("\nTown Population\n");
            count=market_history(market,FIELDPOPULATION,values);
            print_ascii_graph(values,1,count,"P",first_graph_year(market,count),"");
            break;
        }
        case 6: {
            say("\nYour Money\n");
            count=market_history(market,FIELDMONEY,values);
            print_ascii_graph(values,1,count,"$",first_graph_year(market,count),"$");
            break;
        }
        case 8: { print_goods_table(&market->county);break; }
        case 9: { print_townsfolk_table(&market->county);break; }
        default: {
            say("\nFood Price Index (100 is normal)\n");
            count=market_history(market,FIELDFOOD,values);
            print_ascii_graph(values,1,count,"F",first_graph_year(market,count),"");
            break;
        }
    }
}

void print_market_report(struct market* market,struct crop* crops,struct effect* effects,int year,int money) {
    struct crop *crop_iter;
    int i,old_price;

    say("\n=== ");say("Year Report");say(" ===\n");
    if (!watching) { print_year_summary(year,money); }
    say("Town Population: ");print_int(market->population);
    say("  Growth: ");print_int(market->growth/10);say(".");print_int(abs_val(market->growth%10));say("%");
    say("  Harvest: ");print_int(market->weather);say("%");
    say("  Food Prices: ");print_int(market->food_index);say("\n");
    say("Crop      Price  Change  Supply  Demand  Rivals Next Year\n");
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        old_price=(crop_iter->history->next_year!=NULL)?crop_iter->history->next_year->price:crop_iter->base_price;
        i=say(crop_iter->name);
        do { say(" "); } while (++i<10); /* always at least one space, even for long names in other languages */
        i=say("$");i+=print_int(crop_iter->price);
        while (i++<7) say(" ");
        i=say((crop_iter->price>=old_price)?"+":"");i+=print_int(crop_iter->price-old_price);
        while (i++<8) say(" ");
        print_padded_int(crop_iter->supply,8);
        print_padded_int(crop_iter->demand,8);
        print_int(crop_iter->rival_farms);say("\n");
    }
    if (market->news_count>0) { say("Headlines:\n"); }
    for (i=0;i<market->news_count;i++) {
        say(" * ");say(market->news[i]);say("\n");
    }
    print_effects(effects,crops);
}

/* ─── GUI graphs ─────────────────────────────────────────────────── */

int graph_high=GRAPHH; /* the goods page makes its graph shorter for a while, to fit all the icons under it */

int graph_y(int value,int low,int high) {
    return GRAPHTOP+graph_high-1-(value-low)*(graph_high-1)/(high-low);
}

int graph_least=1; /* graphs that start in 1800 have room for this many years, so they don't squeeze together as the years go by */

int graph_x(int i,int point_count) {
    if (point_count<graph_least) { point_count=graph_least; }
    return GRAPHLEFT+((point_count>1)?i*(GRAPHW-1)/(point_count-1):0);
}

void gui_graph_frame(int low,int high,int tick,const char* title,const char* unit,int first_year,int point_count) {
    int value,y,x,label_x,year,year_step,label_step;
    char num_buf[12];

    graph_least=(first_year==1800&&point_count>0)?GRAPHYEARS:1;
    if (point_count<graph_least) { point_count=graph_least; }
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,title,WHITE);
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,GRAPHH,WHITE);
    for (value=low;value<=high;value+=tick) {
        y=graph_y(value,low,high);
        for (x=GRAPHLEFT;x<GRAPHLEFT+GRAPHW;x+=4) { gfx_put_pixel(x,y,BLUE); }
        gfx_hline(GRAPHLEFT-5,GRAPHLEFT,y,WHITE);
        int_to_str(value,num_buf);
        label_x=GRAPHLEFT-8-8*(int)(my_strlen(num_buf)+my_strlen(unit));
        gfx_draw_string(gfx_draw_string(label_x,y-4,unit,WHITE),y-4,num_buf,WHITE);
    }
    if (point_count>2) {
        /* a dotted line every 5 or 10 years, with the year under it if it has room. Long graphs only label every 20 */
        year_step=(point_count<=21)?5:10;
        label_step=(point_count<=60)?year_step:20;
        for (year=first_year+1;year<first_year+point_count-1;year++) {
            if (year%year_step!=0) { continue; }
            x=graph_x(year-first_year,point_count);
            for (y=GRAPHTOP+2;y<GRAPHTOP+GRAPHH-1;y+=4) { gfx_put_pixel(x,y,BLUE); }
            gfx_vline(x,GRAPHTOP+GRAPHH,GRAPHTOP+GRAPHH+3,WHITE);
            if (year%label_step==0&&x>GRAPHLEFT+48&&x<GRAPHLEFT+GRAPHW-56) {
                int_to_str(year,num_buf);
                gfx_draw_string(x-16,GRAPHTOP+GRAPHH+5,num_buf,GRAY);
            }
        }
    }
    if (point_count>0) {
        int_to_str(first_year,num_buf);
        gfx_draw_string(GRAPHLEFT,GRAPHTOP+GRAPHH+5,num_buf,WHITE);
        int_to_str(first_year+point_count-1,num_buf);
        gfx_draw_string(GRAPHLEFT+GRAPHW-32,GRAPHTOP+GRAPHH+5,num_buf,WHITE);
    }
}

void gui_line_graph(int* values,int series_count,int point_count,const unsigned int* colors,const char* title,const char* unit,int first_year) {
    int low,high,tick,series,i,x,y,last_x=0,last_y=0;

    graph_range(values,series_count*point_count,&low,&high,&tick);
    gui_graph_frame(low,high,tick,title,unit,first_year,point_count);
    for (series=0;series<series_count;series++) {
        for (i=0;i<point_count;i++) {
            if (values[series*point_count+i]==NOPOINT) { continue; }
            x=graph_x(i,point_count);
            y=graph_y(values[series*point_count+i],low,high);
            if (i>0&&values[series*point_count+i-1]!=NOPOINT) { gfx_line(last_x,last_y,x,y,colors[series]); }
            gfx_rect_fill(x-1,y-1,3,3,colors[series]);
            last_x=x;last_y=y;
        }
    }
}

/* returns the y of its last line */
int gui_crop_legend(struct crop* crops,int y) {
    int x=GRAPHLEFT;
    while (crops!=NULL) {
        if (x+12+8*(int)my_strlen(tr(crops->name))>SCREENW-UILEFT) { x=GRAPHLEFT;y+=12; }
        gfx_rect_fill(x,y,8,8,crops->color);
        x=gfx_draw_string(x+12,y,crops->name,crops->color)+16;
        crops=crops->next_crop;
    }
    return y;
}


/* the pies of what's planted where, in cropland.c */
void gui_crop_land(struct crop* crops,int year);
/* and these are in charts.c */
void gui_population(struct market* market);
void gui_your_money(struct market* market);
void gui_food_prices(struct market* market,struct crop* crops);

/* the Year Report has these views. This Year is the summary, and the rest are graphs */
#define REPORTVIEWS 10
#define VIEWTHISYEAR 2
int watch_report_view=VIEWTHISYEAR;
#define VIEWGOODS 9
#define VIEWTOWNSFOLK 10
#define VIEWLAND 5
#define VIEWCURVES 4 /* Supply & Demand, in goods.c */
const char* report_labels[REPORTVIEWS]={ "Continue","This Year","Crop Prices","Supply & Demand","Crop Land","Population","Your Money","Food Prices","Goods","Jobs" };

/* headlines and ongoing effects, wrapped to fit. Returns the y under them */
int gui_headlines(struct market* market,struct crop* crops,struct effect* effects,int x,int y,int chars,int max_y) {
    char effect_text[200];
    int n;
    if (market->news_count>0&&y<max_y) { gfx_draw_string(x,y,"Headlines",WHITE);y+=14; }
    for (n=0;n<market->news_count&&y<max_y;n++) {
        if (y+12*wrapped_lines(market->news[n],chars)>max_y) { break; }
        y=gfx_draw_wrapped(x+8,y,chars,market->news[n],YELLOW);
    }
    if (effects!=NULL&&y<max_y-16) { y+=4;gfx_draw_string(x,y,"Ongoing",WHITE);y+=14; }
    for (;effects!=NULL&&y<max_y;effects=effects->next_effect) {
        effect_description(effect_text,effects,crops);
        if (y+12*wrapped_lines(effect_text,chars)>max_y) { break; }
        y=gfx_draw_wrapped(x+8,y,chars,effect_text,CYAN);
    }
    return y;
}

/* ─── GUI tables ────────────────────────────────────────────────── */

#define TABLEX 295
#define TABLEROW 13

/* text in the current language, cut down to chars so it stays in its column */
void draw_cut(int x,int y,const char* text,int chars,unsigned int color) {
    char cut[24];
    const char *translated=tr(text);
    int n;
    for (n=0;n<chars&&n<23&&translated[n]!='\0';n++) { cut[n]=translated[n]; }
    cut[n]='\0';
    gfx_draw_raw(x,y,cut,color);
}

void draw_percent(int x,int y,int value,unsigned int color) {
    char text[16];
    text[0]='\0';
    text_add_int(text,value);
    text_add_char(text,'%');
    gfx_draw_raw(x,y,text,color);
}

/* every good in town, its price, and how much got made and wanted. Returns the y under it */
int gui_goods_table(struct county* county) {
    const int column[7]={ 0,120,176,240,304,368,432 };
    const char* headers[7]={ "Good","Price","Normal","Made","Wanted","Shipped","+/-" };
    char text[20];
    int good,n,y=GRAPHTOP,pct;
    unsigned int color;

    gfx_draw_string(TABLEX,GRAPHTOP-15,"Everything bought and sold in town this year",WHITE);
    for (n=0;n<7;n++) { draw_cut(TABLEX+column[n],y,headers[n],(n==0)?14:7,GRAY); }
    y+=TABLEROW+2;
    for (n=0;n<GOODCOUNT;n++) {
        good=good_order[n];
        if (!county->have[good]) { continue; }
        draw_cut(TABLEX,y,good_table[good].name,14,good_table[good].color);
        text[0]='\0';text_add_char(text,'$');text_add_int(text,county->price[good]);
        gfx_draw_raw(TABLEX+column[1],y,text,WHITE);
        pct=county->price[good]*100/normal_price(good);
        color=(pct>=150)?ORANGE:(pct<=60)?CYAN:WHITE;
        draw_percent(TABLEX+column[2],y,pct,color);
        loads_text(text,county->made[good],0);gfx_draw_raw(TABLEX+column[3],y,text,WHITE);
        loads_text(text,county->wanted[good],0);gfx_draw_raw(TABLEX+column[4],y,text,WHITE);
        if (county->shipped[good]/10!=0) {
            loads_text(text,county->shipped[good],1);
            gfx_draw_raw(TABLEX+column[5],y,text,(county->shipped[good]>0)?ORANGE:CYAN);
        }
        price_change_text(text,county->price[good],county->last_price[good]);
        gfx_draw_raw(TABLEX+column[6],y,text,(county->price[good]>county->last_price[good])?GREEN:(county->price[good]<county->last_price[good])?RED:GRAY);
        y+=TABLEROW;
    }
    y=gfx_draw_wrapped(TABLEX,y+4,60,"In loads, and $ a load. Shipped is what merchants from the city brought in (+) or bought up and took away (-).",GRAY);
    return y;
}

unsigned int job_color(int job) {
    if (job_table[job].makes!=NOGOOD) { return good_table[job_table[job].makes].color; }
    if (job==JOBFARMHANDS) { return YELLOW; }
    if (job==JOBSHOPKEEPERS) { return GREEN; }
    if (job==JOBRICHFOLKS) { return GOLD; }
    return GRAY;
}

/* every job in town and how it's doing. Returns the y under it */
int gui_townsfolk_table(struct county* county) {
    const int column[7]={ 0,120,176,232,288,344,408 };
    const char* headers[7]={ "Job","People","Pay","Fed","Fun","Moved","Busy" };
    char text[20];
    int n,row,y=GRAPHTOP;

    text[0]='\0';text_add_int(text,county_total(county)/10);
    gfx_draw_raw(gfx_draw_string(TABLEX,GRAPHTOP-15,"Every job in town. Population:",WHITE)+8,GRAPHTOP-15,text,YELLOW);
    for (n=0;n<7;n++) { draw_cut(TABLEX+column[n],y,headers[n],(n==0)?14:6,GRAY); }
    y+=TABLEROW+2;
    for (row=0;row<JOBCOUNT;row++) {
        n=job_order[row];
        if (county->people[n]<10&&!(is_workshop(n)&&county->open[n])) { continue; }
        draw_cut(TABLEX,y,job_table[n].name,14,job_color(n));
        text[0]='\0';text_add_int(text,county->people[n]/10);
        gfx_draw_raw(TABLEX+column[1],y,text,WHITE);
        draw_percent(TABLEX+column[2],y,county->pay[n],(county->pay[n]<80)?RED:(county->pay[n]>130)?GREEN:WHITE);
        draw_percent(TABLEX+column[3],y,county->fed[n],(county->fed[n]<90)?RED:WHITE);
        draw_percent(TABLEX+column[4],y,smaller(county->fun[n],999),WHITE);
        if (county->moved[n]>=10||county->moved[n]<=-10) {
            text[0]='\0';
            if (county->moved[n]>0) { text_add_char(text,'+'); }
            text_add_int(text,county->moved[n]/10);
            gfx_draw_raw(TABLEX+column[5],y,text,(county->moved[n]>0)?GREEN:RED);
        }
        if (is_workshop(n)) { draw_percent(TABLEX+column[6],y,county->run[n],(county->run[n]<50)?ORANGE:WHITE); }
        y+=TABLEROW;
    }
    y=gfx_draw_wrapped(TABLEX,y+4,60,"Pay is what they made for every $100 it costs them to live. Fun is how many of the nice things they could afford. Busy is how hard the workshop ran.",GRAY);
    return y;
}

/* ─── the Curves screen ─────────────────────────────────────────── */

int curve_x(int bushels,int most) {
    return GRAPHLEFT+part_of(keep_between(bushels,0,most),GRAPHW-1,bigger(most,1));
}

/* a dot for every point, joined up in order */
void draw_points(const int* bushels,const int* prices,int count,int most,int top,unsigned int color,int dot) {
    int n,x,y,last_x=0,last_y=0;
    for (n=0;n<count;n++) {
        x=curve_x(bushels[n],most);
        y=graph_y(keep_between(prices[n],0,top),0,top);
        if (n>0) { gfx_line(last_x,last_y,x,y,color); }
        gfx_rect_fill(x-dot/2,y-dot/2,dot,dot,color);
        last_x=x;last_y=y;
    }
}

/* the smallest of 1, 2, 5, 10, 20, 50 and so on that's at least at_least */
int nice_step(int at_least) {
    int step=1;
    while (1) {
        if (step>=at_least) { return step; }
        if (step*2>=at_least) { return step*2; }
        if (step*5>=at_least) { return step*5; }
        step*=10;
    }
}

int legend_item(int x,int y,unsigned int color,const char* label) {
    gfx_rect_fill(x,y,8,8,color);
    return gfx_draw_string(x+12,y,label,color)+16;
}

/* one of the graphs, with the headlines under it. view is the same as the Year Report's buttons, 3 and up */
void gui_market_graph(struct market* market,struct crop* crops,struct effect* effects,int view) {
    int values[MAXCROPS*GRAPHYEARS];
    unsigned int colors[MAXCROPS];
    struct crop *crop_iter;
    int n,count=0,series=0,news_y=GRAPHTOP+GRAPHH+40;

    switch (view) {
        case 3: {
            count=all_crop_history(crops,FIELDPRICE,values,&series);
            for (crop_iter=crops,n=0;crop_iter!=NULL&&n<MAXCROPS;crop_iter=crop_iter->next_crop) { colors[n++]=crop_iter->color; }
            gui_line_graph(values,series,count,colors,"Crop Prices","$",first_graph_year(market,count));
            news_y=bigger(news_y,gui_crop_legend(crops,GRAPHTOP+GRAPHH+20)+18);
            break;
        }
        case VIEWLAND: { gui_crop_land(crops,history_year);return; }
        case 6: { gui_population(market);return; }
        case 7: { gui_your_money(market);return; }
        case VIEWGOODS: { news_y=bigger(news_y,gui_goods_table(&market->county)+8);break; }
        case VIEWTOWNSFOLK: { news_y=bigger(news_y,gui_townsfolk_table(&market->county)+8);break; }
        case VIEWCURVES: { shown_crops=crops;gui_curve_graph(&market->county);return; } /* takes up the whole side */
        default: { gui_food_prices(market,crops);return; }
    }
    /* to the right of the buttons, since there can be a lot of buttons */
    gui_headlines(market,crops,effects,TABLEX,news_y,57,UIHINTY-8);
}

/* in a Just Watch game, under the report buttons */
void gui_watch_buttons() {
    if (!watching||watch_final) { return; }
    add_plain_button(UILEFT,UITOP+REPORTVIEWS*UIROW,UIBUTTONW/2-4,UIBUTTONH,"Skip to End",ANSEND,0);
    add_plain_button(UILEFT+UIBUTTONW/2+4,UITOP+REPORTVIEWS*UIROW,UIBUTTONW/2-4,UIBUTTONH,"Main Menu",ANSMENU,0);
}

void gui_market_report(struct market* market,struct crop* crops,struct effect* effects,int view,int money) {
    int n,y,row=0;

    if (!gfx_ready()) { return; }
    ui_screen("Year Report",YELLOW);
    for (n=0;n<REPORTVIEWS;n++) {
        if(watching&&(n==6||(watch_final&&n==0))) { continue; }
        add_button(UILEFT,UITOP+row++*UIROW,UIBUTTONW,UIBUTTONH,(char*)(n==0?(watching?"Next Year":"Back"):watching&&n==1?"World news":report_labels[n]),n+1,0,view==n+1);
    }

    if (view==VIEWTHISYEAR) {
        /* everything that happened this year, then what folks in town are talking about */
        y=watching?UITOP:gui_year_summary(&this_year,UINOTEX+15,UITOP,UIHINTY-8,57);
        gui_headlines(market,crops,effects,UINOTEX+15,y,56,UIHINTY-8);
        if (watching) {
            ui_hint(watch_final?"Explore the final year. Click Finish below to leave.":"Click Next Year or hold Enter to advance. Your current chart or map stays open.");
        } else {
            ui_hint("The buttons on the left show graphs of how things have been going.");
        }
        gui_watch_buttons();
        return;
    }
    gui_market_graph(market,crops,effects,view);
    gui_watch_buttons();
}

void market_report_menu(struct market* market,struct crop* crops,struct effect* effects,int money,int year,int* ans) {
    char prompt[500];
    int view=watching?watch_report_view:VIEWTHISYEAR;

    print_market_report(market,crops,effects,year,money);
    /* skipping to the end, it only stops long enough to show the year */
    if (watching&&watch_to_end) {
        gui_market_report(market,crops,effects,view,money);
        ui_keep_alive();
        free_buttons();
        return;
    }
    options_prompt(prompt,report_labels,REPORTVIEWS);
    if (watching) {
        /* "1-Continue, ... 10-Jobs. Enter for the next year, end to skip to the end, menu for the main menu: " */
        prompt[my_strlen(prompt)-my_strlen(tr("What do"))-2]='\0';
        text_add(prompt,tr("Enter for the next year, end to skip to the end, menu for the main menu"));text_add(prompt,": ");
    }
    gui_market_report(market,crops,effects,view,money);
    if (watching&&watch_tab!=TABHOME&&but_iter) {
        watch_refreshing=1;
        ui_show_tab(watch_tab);
        watch_refreshing=0;
    }
    say(prompt);
    *ans=0;

    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { if (watching) { watch_report_view=view; } break; }
        if (*ans==ANSEND) { watch_to_end=1;break; }
        if (*ans==ANSMENU) { watch_quit=1;break; }
        /* a good's picture, or its number typed in */
        if (*ans>=ICONCODE&&*ans<ICONCODE+THINGCOUNT) { curve_good=*ans-ICONCODE;*ans=VIEWCURVES; }
        if (curve_spot_pick(*ans)) { *ans=view==VIEWLAND?VIEWLAND:VIEWCURVES; }
        if (*ans>REPORTVIEWS||*ans<0||(watching&&*ans==7)) {
            feedback_update("Num too large.\n");
        } else {
            view=*ans;
            if (view==VIEWTHISYEAR) { print_year_summary(year,money); } else { print_market_graph(market,crops,view-1); }
            free_buttons();
            gui_basic_utils(money,year);
            gui_market_report(market,crops,effects,view,money);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

#endif
