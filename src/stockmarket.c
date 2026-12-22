#ifndef STOCKMARKET
#define STOCKMARKET

#include "shipping.c"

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
#define FUTNEVER 9999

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

#endif
