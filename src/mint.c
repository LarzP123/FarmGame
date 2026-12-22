#ifndef MINT
#define MINT

/*
What a dollar is made of, and what the country sells to other countries.
- The money law says if a dollar is gold, gold or silver, or only paper. Every few years people vote on it. Gold only is
  how it mostly went, so world_levels in bank.c already has that in it, and everything here is what's different from that.
- With silver, the mint pays 16 ounces of silver for one of gold. Once silver is cheaper than that, everybody brings in
  silver and keeps their gold, so there's more money and prices go up.
- With paper there's more of it every year, until people have had enough and vote for something else.
- While a dollar is worth a set amount of gold, a pound always costs about $4.86, and gold goes on a boat when the country
  buys more than it sells. When it isn't, the price of a pound moves instead.
- Other countries put a tax on American crops when the tariff makes them mad.
*/

#define MONEYGOLD 0
#define MONEYSILVER 1
#define MONEYPAPER 2
#define PARTNERS 6
#define PARBRITAIN 0
#define PARFRANCE 1
#define PARGERMANY 2
#define PARCANADA 3
#define PARMEXICO 4
#define PARCUBA 5
#define POUNDPAR 486    /* cents for a pound when a dollar is gold */
#define COINMAX 20

const char* money_laws[3]={ "Gold only","Gold and silver","Paper" };

struct partner_info {
    const char* name;
    int buys[3];        /* the crops it buys the most of */
    int share;          /* percent of what the country sells */
    int plain;          /* the tax it puts on crops when nobody's mad */
    int temper;         /* how much of a high tariff it gives right back, in tenths */
    unsigned int color;
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct partner_info partner_table[PARTNERS]={
    { "Britain", { GOODCOTTON,GOODWHEAT,GOODTOBACCO },48,8,6,RED },
    { "France", { GOODCOTTON,GOODTOBACCO,GOODWHEAT },14,12,11,CYAN },
    { "Germany", { GOODWHEAT,GOODTOBACCO,GOODCORN },13,9,13,GOLD },
    { "Canada", { GOODCORN,GOODCOTTON,GOODPOTATOES },12,7,10,GREEN },
    { "Mexico", { GOODCORN,GOODCOTTON,GOODBEANS },6,14,8,ORANGE },
    { "Cuba", { GOODWHEAT,GOODCORN,GOODBEANS },7,16,7,MAGENTA }
};
/* End comma spacing override */

struct mint {
    int law,since;
    int extra;              /* prices next to how they'd be with gold only, out of 1000 */
    int gold;               /* how much gold the country has next to what it needs, 1000 is enough */
    int silver;             /* tenths of an ounce of silver for an ounce of gold. The mint says 16 */
    int backing;            /* percent of the paper money there's a coin for */
    int pound;              /* cents for a pound */
    int sold,bought;        /* what the country sold and bought abroad, 1000 is a normal year */
    int corn_law;           /* the year Britain quit taxing wheat, or 0 */
    int scare;              /* 1 when the Treasury almost ran out this year */
    int duty[PARTNERS],mad[PARTNERS]; /* the tax on American crops in percent, and the year they last got mad */
    int past_extra[NATIONYEARS],past_pound[NATIONYEARS],past_silver[NATIONYEARS],past_law[NATIONYEARS];
    int past_sold[NATIONYEARS],past_bought[NATIONYEARS],past_duty[NATIONYEARS],past_gold[NATIONYEARS];
};
struct mint mint;

void mint_start(void) {
    int n;
    mem_set(&mint,0,sizeof(mint));
    mint.law=MONEYSILVER;mint.since=1792;mint.gold=1000;mint.silver=155;mint.backing=70;mint.pound=POUNDPAR;mint.sold=mint.bought=1000;
    for (n=0;n<PARTNERS;n++) { mint.duty[n]=partner_table[n].plain; }
    mint.duty[PARBRITAIN]=28;mint_extra=0;
}

/* 1 when nobody will give you gold for a dollar, so the price of a pound moves */
int paper_now(void) { return mint.law==MONEYPAPER||nation.war_extra>=150||mint.backing<25; }
/* percent more than $10 a $10 gold coin goes for */
int gold_premium(void) { return paper_now()?bigger((nation.war_extra+mint.extra)/10,0):0; }
int coin_price(void) { return bigger(10*(100+gold_premium())/100,1); }

/* in millions of dollars, what a normal year of trade was worth */
int trade_millions(int year) {
    const int years[9]={ 1800,1820,1840,1860,1880,1900,1913,1919,1922 },worth[9]={ 70,70,125,330,830,1400,2450,5200,4100 };
    int n;
    for (n=1;n<9;n++) { if (year<=years[n]) { return worth[n-1]+(worth[n]-worth[n-1])*(year-years[n-1])/(years[n]-years[n-1]); } }
    return worth[8];
}

/* what the countries that buy a crop take for letting it in, in percent */
int crop_duty(int good) {
    int n,i,sum=0,weight=0,part;
    for (n=0;n<PARTNERS;n++) {
        for (i=0;i<3;i++) { if (partner_table[n].buys[i]==good) { part=partner_table[n].share*(3-i);sum+=mint.duty[n]*part;weight+=part; } }
    }
    return weight?sum/weight:12;
}
int partner_duty(int place) { return place==1?mint.duty[PARCUBA]:place==2?mint.duty[PARCANADA]:place==3?mint.duty[PARMEXICO]:(mint.duty[PARBRITAIN]*2+mint.duty[PARFRANCE]+mint.duty[PARGERMANY])/4; }
int duty_total(void) { int n,sum=0;for (n=0;n<PARTNERS;n++) { sum+=mint.duty[n]*partner_table[n].share; } return sum/100; }

/* how many people want each kind of money. Rising prices make people want gold, and falling ones make them want anything else */
void money_sides(int rate,int* side) {
    int early=history_year<1861?6:0; /* the last paper money is still in everybody's trunk, and it's worth nothing */
    side[0]=keep_between(38+early+rate*2+(mint.law==MONEYPAPER?8:0),6,84);
    side[1]=keep_between(30+early+(mint.silver>=180?6:0)-(rate>0?rate:0),6,94-side[0]);
    side[2]=100-side[0]-side[1];
}

int money_vote_due(int year,int rate) {
    if (year%4||year<1804||year-mint.since<6) { return 0; }
    return rand_range(1,100)<=18+abs_val(rate)*3+(year>=1872&&year<=1900?30:0)+(mint.law==MONEYPAPER?20:0);
}

/* push is how much you helped side along. Returns the law that won */
int money_vote_count(int year,int rate,int side,int push) {
    int share[3],odds[3],n,roll;
    const char* told[3]={
        "Gold won. Only gold is money now. There's less of it around, so prices go down and what you owe gets harder to pay.",
        "Silver won. The mint makes a US dollar out of silver for anybody who brings it 16 ounces for one of gold. More money, and prices go up some.",
        "Paper won. The government is printing US dollars with nothing behind them. Prices go up every year, and so does what you get for crops."
    };
    money_sides(rate,share);
    if (side>=0) { share[side]+=push; }
    for (n=0,roll=0;n<3;n++) { odds[n]=share[n]*share[n];roll+=odds[n]; }
    roll=rand_range(1,roll);
    for (n=0;n<2&&roll>odds[n];n++) { roll-=odds[n]; }
    if (n==mint.law) { nation_say("The money vote",GOLD,0,"The money vote changed nothing. A US dollar is still ",mint.law==MONEYGOLD?"gold":mint.law==MONEYSILVER?"gold or silver":"paper",".",NULL);return n; }
    mint.law=n;mint.since=year;
    nation_say("The money vote",GOLD,1,told[n],NULL,NULL,NULL);
    return n;
}

void partners_year(int year) {
    int n,target,high=bigger(nation.tariff-20,0);
    char num[12];
    if (!mint.corn_law&&year>=1838&&rand_range(1,100)<=(year>=1846?35:9)) {
        mint.corn_law=year;
        nation_say("Cheap bread in London",GREEN,0,"Britain quit taxing wheat. Every loaf in London wants American flour now.",NULL,NULL,NULL);
    }
    for (n=0;n<PARTNERS;n++) {
        target=partner_table[n].plain+high*partner_table[n].temper/10+(n==PARBRITAIN&&!mint.corn_law?20:0)+(n==PARBRITAIN&&mint.corn_law?-4:0);
        if (n==PARCANADA&&american_canada()) { target=0; }
        if (n==PARCUBA&&nation.cuba==2) { target=0; }
        if (nation.tariff>nation.past_tariff[keep_between(year-1801,0,NATIONYEARS-1)]+3&&high>4&&target>mint.duty[n]+7&&year-mint.mad[n]>8&&rand_range(1,100)<=30) {
            mint.duty[n]=target+rand_range(3,9);mint.mad[n]=year;
            int_to_str(mint.duty[n],num);
            nation_say("Mad about the tariff",ORANGE,0,partner_table[n].name," put a ",num,"% tax on American crops. They say Congress started it.");
        } else { mint.duty[n]+=(target-mint.duty[n])/4+(target>mint.duty[n])-(target<mint.duty[n]); }
        mint.duty[n]=keep_between(mint.duty[n],0,75);
    }
}

/* one year of the country's money and trade */
void mint_year(int year) {
    int rel,edge,target,flow,index=year-1800,comp;
    if (nation_history) { mint_extra=0;return; }
    partners_year(year);
    /* what silver costs. Mines out West and Germany selling its silver make it cheaper after 1873 */
    mint.silver+=rand_range(-2,2)+(year>=1873?(year<1900?7:2):0)+(mint.silver<152?2:0)-(year<1870&&mint.silver>158?2:0);
    mint.silver=keep_between(mint.silver,150,400);
    if (mint.law==MONEYGOLD) { target=year<1873?-45:0;mint.extra+=keep_between((target-mint.extra)/7,-55,30);mint.backing+=(85-mint.backing)/5; }
    else if (mint.law==MONEYSILVER) {
        target=mint.silver<=165?0:smaller((mint.silver-165)*2+20,420);
        mint.extra+=keep_between((target-mint.extra)/6,-55,45);mint.backing+=((mint.silver<=165?75:38)-mint.backing)/6;
    } else { mint.extra+=rand_range(14,50)+(year-mint.since>8?15:0);mint.backing-=mint.backing/6+1; }
    /* people dig up more of it some years */
    if ((year>=1849&&year<=1856)||(year>=1897&&year<=1903)) { mint.gold+=25; }
    rel=1000+nation.war_extra+mint.extra;
    edge=keep_between((mint.bought-mint.sold)/60,-6,6);
    if (paper_now()) { mint.pound+=(POUNDPAR*rel/1000-mint.pound)*6/10; } else { mint.pound+=(POUNDPAR+edge-mint.pound)*7/10; }
    /* how good a deal American things are for somebody with a pound */
    comp=mint.pound*1000/POUNDPAR*1000/bigger(rel,1);
    mint.sold=1000+(comp-1000)*12/10-(duty_total()-12)*9+(europe_at_war()?350:0)+rand_range(-70,70)-(nation.embargo>0?750:0);
    mint.bought=1000-(comp-1000)*12/10-(nation.tariff-22)*8+rand_range(-70,70)-(nation.embargo>0?650:0);
    mint.sold=keep_between(mint.sold,120,2200);mint.bought=keep_between(mint.bought,120,2200);
    /* what they didn't sell enough to pay for goes on a boat as gold, and money gets tight at home. London sends some of it back as loans */
    flow=(mint.sold-mint.bought)/(paper_now()?12:4)+rand_range(-15,25);
    mint.gold=keep_between(mint.gold+flow-(mint.gold-1000)/8,300,1900);
    if (mint.law!=MONEYPAPER) { mint.backing=keep_between(mint.backing+flow/20,5,100); }
    mint.backing=keep_between(mint.backing,2,100);
    mint.scare=0;
    if (mint.law!=MONEYPAPER&&nation.war_extra<150&&mint.backing<30&&rand_range(1,100)<=35) {
        mint.scare=1;mint.backing+=22;mint.gold+=90;
        nation_say("The gold ran low",RED,0,"The Treasury almost ran out of gold. A rich man named Barnaby Goldfinch lent it some, and he won't stop telling people.",NULL,NULL,NULL);
    }
    mint.extra=keep_between(mint.extra,-160,900);
    mint_extra=keep_between(mint.extra+(mint.gold-1000)/14,-200,950);
    if (index>=0&&index<NATIONYEARS) {
        mint.past_extra[index]=mint_extra;mint.past_pound[index]=mint.pound;mint.past_silver[index]=mint.silver;mint.past_law[index]=mint.law;
        mint.past_sold[index]=mint.sold;mint.past_bought[index]=mint.bought;mint.past_duty[index]=duty_total();mint.past_gold[index]=mint.gold;
    }
}

/* what taxes in other countries do to what crops go for back east */
void mint_prices(void) {
    int good;
    for (good=0;good<GOODCOUNT;good++) { if (good_table[good].is_crop) { east_extra[good]-=keep_between(crop_duty(good)-12,-9,36)/3; } }
}

#endif
