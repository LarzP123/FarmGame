#ifndef BANK
#define BANK

#include "county.c"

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

int mint_extra=0; /* how much higher prices are because of what a dollar is made of, out of 1000. mint.c sets it */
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

/* the bank every game had before they got picked at random */
void bank_classic(struct county* county) {
    county->bank_pick=0;county->bank_way=0;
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
    int *lines[16],n,k,working=0,paid=0,built=0,across[JOBCOUNT+1],up[JOBCOUNT+1];
    lines[0]=eco->year;lines[1]=eco->living;lines[2]=eco->pay;lines[3]=eco->gini;lines[4]=eco->gini_cash;lines[5]=eco->short_rate;
    lines[6]=eco->long_rate;lines[7]=eco->flipped;lines[8]=eco->machines;lines[9]=eco->workers;lines[10]=eco->made;lines[11]=eco->usual;
    lines[12]=eco->built;lines[13]=eco->bought;lines[14]=eco->level;lines[15]=eco->hoped;
    for (k=0;k<16;k++) { for (n=ECONOMYYEARS-1;n>0;n--) { lines[k][n]=lines[k][n-1]; } }
    for (n=0;n<JOBCOUNT;n++) {
        eco->people[n]=county->people[n];eco->earned[n]=county->earned[n];eco->cash[n]=bank->cash[n];
        built+=bigger(county->invest_spent[n],0);
        if (n==JOBDRIFTERS||n==JOBRICHFOLKS) { continue; }
        working+=county->people[n];paid+=bigger(county->earned[n],0);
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

/* the ledger adds up to what the money supply did. 0 means every cent is counted */
int ledger_off(struct county* county) {
    int n,total=county->bank.start_money;
    for (n=0;n<LEDGERLINES;n++) { total+=county->bank.ledger[n]; }
    return county->bank.money-total;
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
