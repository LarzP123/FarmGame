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
- Futures: sell a load of a crop now for next year's harvest at what the Grain Exchange thinks it'll sell for. At the
  harvest you get the difference if the price went down, and pay it if the price went up. The Grain Exchange reads the
  papers, so it knows about El Nino and La Nina, but only the Almanac knows next year's weather.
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
#define FUTURES 8       /* contracts you can have at once */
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
    int pick_crop;
    int fut_good[FUTURES];     /* the good, or NOGOOD for an empty spot */
    int fut_loads[FUTURES];
    int fut_price[FUTURES];    /* dollars a load */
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

/* dollars a load the Grain Exchange will pay now for next year's harvest. It guesses the last 5 years' price, since that's
right on average and misses by the least, and it reads about El Nino and La Nina in the papers */
int futures_price(struct crop* crop) {
    struct crop_year *past=crop->history;
    int sum=0,years=0,guess,good=good_for_crop(crop);
    for (;past!=NULL&&years<5;past=past->next_year) { sum+=past->price;years++; }
    guess=(years>0)?sum/years:crop->price;
    if (weather.next_enso<=-ENSOON&&(good==GOODWHEAT||good==GOODCORN)) { guess=guess*108/100; }
    if (weather.next_enso>=ENSOON&&(good==GOODWHEAT||good==GOODCORN)) { guess=guess*96/100; }
    return bigger(guess,1);
}

int futures_loads() {
    int n,loads=0;
    for (n=0;n<FUTURES;n++) { if (exchange.fut_good[n]!=NOGOOD) { loads+=exchange.fut_loads[n]; } }
    return loads;
}

/* how many loads you can sell ahead: one for every farm */
int futures_room(struct game* game) {
    return bigger(count_farms(game->farms)-futures_loads(),0);
}

/* sells a load of a crop for next year's harvest. Returns 0 if there's no room */
int sell_future(struct game* game,struct crop* crop) {
    int n,good=good_for_crop(crop),spot=-1;
    if (game->year<FUTURESYEAR||futures_room(game)<=0||good==NOGOOD) { return 0; }
    for (n=0;n<FUTURES;n++) {
        if (exchange.fut_good[n]==good&&exchange.fut_year[n]==game->year+1&&exchange.fut_price[n]==futures_price(crop)) { spot=n;break; }
        if (spot<0&&exchange.fut_good[n]==NOGOOD) { spot=n; }
    }
    if (spot<0) { return 0; }
    if (exchange.fut_good[spot]==NOGOOD) {
        exchange.fut_good[spot]=good;exchange.fut_loads[spot]=0;
        exchange.fut_price[spot]=futures_price(crop);exchange.fut_year[spot]=game->year+1;
    }
    exchange.fut_loads[spot]++;
    return 1;
}

/* at the harvest every contract for this year pays the difference */
void futures_settle(struct game* game) {
    struct crop *crop;
    char text[200];
    int n,gain;
    for (n=0;n<FUTURES;n++) {
        if (exchange.fut_good[n]==NOGOOD||exchange.fut_year[n]>game->year) { continue; }
        crop=crop_for_good(game->crops,exchange.fut_good[n]);
        gain=(crop!=NULL)?(exchange.fut_price[n]-crop->price)*exchange.fut_loads[n]:0;
        game->money+=gain;
        exchange.futures_made+=gain;
        year_exchange_add(gain);
        text[0]='\0';
        text_add(text,good_table[exchange.fut_good[n]].name);text_add(text," ");text_add(text,tr("futures"));text_add(text,": ");
        text_add_int(text,exchange.fut_loads[n]);text_add(text," ");text_add(text,tr((exchange.fut_loads[n]==1)?"load":"loads"));
        text_add(text," ");text_add(text,tr("sold at"));text_add(text," $");text_add_int(text,exchange.fut_price[n]);
        text_add(text,", ");text_add(text,tr("the harvest went for"));text_add(text," $");text_add_int(text,(crop!=NULL)?crop->price:0);
        text_add(text,": ");text_add(text,(gain>=0)?"+$":"-$");text_add_int(text,abs_val(gain));
        history_add((gain>=0)?GREEN:RED,text);
        exchange.fut_good[n]=NOGOOD;exchange.fut_loads[n]=0;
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

#endif
