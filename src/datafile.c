#ifndef DATAFILE
#define DATAFILE

#include "mainmenu.c"

extern void* file_open(const char* path,int mode);
extern int file_read(void* file,char* buf,int size);
extern int file_write(void* file,const char* buf,int size);
extern void file_close(void* file);

/*
The data file. Every year of a game goes into farmgame_data.csv as one row, with a column for just about everything:
your money and farms, the town, every crop, every good and job, the bank and the machine makers. Open it in a
spreadsheet or have a program read it. It works like the log: every save gets a copy of it, and loading a game
brings that copy back, so the rows always go with the game you're playing.
Money is in dollars, prices are $ a load like the Goods table, amounts are bushels and rates are percents.
*/

#define FILEREAD 0
#define FILEWRITE 1
#define FILEAPPEND 2
#define DATALINE 16000

#define DATAINT 0
#define DATATENTHS 1     /* 25 is 2.5 */
#define DATAHUNDREDTHS 2 /* 1234 cents is 12.34 dollars */

const char* data_path="farmgame_data.csv";

/* one cell, with a comma in front of it unless it's the first one */
void data_cell(char* line,const char* text) {
    if (line[0]!='\0') { text_add(line,","); }
    text_add(line,text);
}

/* a number cut into its whole part and its tenths or hundredths */
void data_number(char* line,int value,int kind) {
    int one=(kind==DATAHUNDREDTHS)?100:10;
    data_cell(line,"");
    if (kind==DATAINT) { text_add_int(line,value);return; }
    if (value<0) { text_add(line,"-");value=-value; }
    text_add_int(line,value/one);text_add(line,".");
    if (kind==DATAHUNDREDTHS&&value%100<10) { text_add(line,"0"); }
    text_add_int(line,value%one);
}

/* one column. The header gets "Wheat Price", every row after it gets the number */
void data_column(char* line,int names,const char* name,const char* what,int kind,int value) {
    if (!names) { data_number(line,value,kind);return; }
    data_cell(line,name);
    if (what[0]!='\0') { text_add(line," ");text_add(line,what); }
}

/* the header when names is 1, otherwise this year's row. Both go through the same list so they always line up */
void data_columns(char* line,struct game* game,int names) {
    struct county *county=&game->market->county;
    struct bank *bank=&county->bank;
    struct crop *crop;
    struct farm *farm;
    int n,good,job,crop_n,mine,newest=(bank->past_count>0),index,shipped;
    char maker_label[8]="Maker 1";

    line[0]='\0';
    data_column(line,names,"Year","",DATAINT,game->year);
    data_column(line,names,"Money","",DATAINT,game->money);
    data_column(line,names,"Net Worth","",DATAINT,net_worth(game));
    data_column(line,names,"Farms","",DATAINT,count_farms(game->farms));
    data_column(line,names,"You Owe the Bank","",DATAHUNDREDTHS,bank->player_debt);
    data_column(line,names,"Made This Year","",DATAINT,this_year.income);
    data_column(line,names,"Spent This Year","",DATAINT,this_year.expenses);
    data_column(line,names,"Town Population","",DATAINT,game->market->population);
    data_column(line,names,"Rival Farms","",DATAINT,game->market->rival_total);
    data_column(line,names,"Weather","",DATAINT,game->market->weather);
    data_column(line,names,"Food Prices","",DATAINT,game->market->food_index);
    data_column(line,names,"Price Level","",DATATENTHS,bank->level);
    data_column(line,names,"Prices Back East","",DATATENTHS,bank->world);
    data_column(line,names,"Inflation","",DATATENTHS,bank->inflation);
    data_column(line,names,"Bank Rate","",DATATENTHS,bank->rate);
    data_column(line,names,"Deposit Rate","",DATATENTHS,bank->deposit_rate);
    data_column(line,names,"M0","",DATAINT,newest?bank->past_m0[0]:0);
    data_column(line,names,"M1","",DATAINT,newest?bank->past_m1[0]:0);
    data_column(line,names,"M2","",DATAINT,newest?bank->past_m2[0]:0);
    data_column(line,names,"M3","",DATAINT,newest?bank->past_money[0]:0);
    data_column(line,names,"Velocity","",DATAHUNDREDTHS,bank->velocity);
    data_column(line,names,"Spending","",DATAHUNDREDTHS,bank->spending);
    data_column(line,names,"Output at 1800 Prices","",DATAINT,newest?bank->past_output[0]:0);
    data_column(line,names,"New Loans","",DATAHUNDREDTHS,bank->new_loans);
    data_column(line,names,"All Loans","",DATAHUNDREDTHS,bank->loans);
    data_column(line,names,"Bank Capital","",DATAHUNDREDTHS,bank->capital);
    data_column(line,names,"Loans Gone Bad","",DATATENTHS,bank->defaults);
    data_column(line,names,"Bank Failures","",DATAINT,bank->failures);
    data_column(line,names,"Confidence","",DATAINT,bank->confidence);
    data_column(line,names,"Long Rate","",DATATENTHS,newest?bank->eco.long_rate[0]:0);
    data_column(line,names,"Cost of Living","",DATAHUNDREDTHS,newest?bank->eco.living[0]/100:0);
    data_column(line,names,"Worker Pay","",DATAHUNDREDTHS,newest?bank->eco.pay[0]/100:0);
    data_column(line,names,"Gini Pay","",DATATENTHS,newest?bank->eco.gini[0]:0);
    data_column(line,names,"Gini Savings","",DATATENTHS,newest?bank->eco.gini_cash[0]:0);
    data_column(line,names,"Machines","",DATAINT,newest?bank->eco.machines[0]:0);
    data_column(line,names,"Cobweb Years Left","",DATAINT,bank->eco.cob_left);
    data_column(line,names,"Tension","",DATAINT,nation.tension);
    data_column(line,names,"Free States","",DATAINT,count_states(0));
    data_column(line,names,"Slave States","",DATAINT,count_states(1));
    data_column(line,names,"Territories","",DATAINT,count_frontier());
    data_column(line,names,"Seceded States","",DATAINT,count_owned(OWNERSOUTH)+count_owned(OWNERNORTH)+count_owned(OWNERPACIFIC));
    data_column(line,names,"Wars Going","",DATAINT,wars_going());
    data_column(line,names,"War Prices","",DATATENTHS,nation.war_extra);
    data_column(line,names,"Tariff","",DATAINT,nation.tariff);
    data_column(line,names,"Taxes a Farm","",DATATENTHS,nation.tax);
    data_column(line,names,"Going Wage","",DATAHUNDREDTHS,labor.going);
    data_column(line,names,"Your Pay","",DATAINT,pay_steps[labor.pay]);
    data_column(line,names,"Morale","",DATAINT,labor.morale);
    data_column(line,names,"Workers Hired","",DATATENTHS,labor.hired);
    data_column(line,names,"Family Workers","",DATATENTHS,family_tenths(game->year));
    data_column(line,names,"Crew Work","",DATAINT,labor.work);
    data_column(line,names,"Kids at Home","",DATAINT,kids_at_home());
    data_column(line,names,"Town Farm Workers","",DATATENTHS,game->market->county.people[JOBFARMHANDS]);
    data_column(line,names,"Farm Worker Wealth","",DATAINT,game->market->county.wealth[JOBFARMHANDS]);
    /* what shipping a harvest cost every way, at 1800 prices. 0 when it wasn't running */
    index=keep_between(game->year-1800,0,FREIGHTYEARS-1);
    for (n=0;n<ROUTES;n++) { data_column(line,names,route_table[n].name,"Freight",DATAHUNDREDTHS,freight.past_cost[n][index]); }
    data_column(line,names,"Ship How","",DATAINT,freight.how);
    data_column(line,names,"Team","",DATAINT,freight.team);
    data_column(line,names,"Ship In Percent","",DATAINT,ship_in_pct);
    data_column(line,names,"Ship Out Percent","",DATAINT,ship_out_pct);
    shipped=0;
    for (n=0;n<ROUTES;n++) { shipped+=freight.shipped[n]; }
    data_column(line,names,"Shipped","",DATAINT,shipped);
    data_column(line,names,"Lost Shipping","",DATAINT,freight.lost);

    /* every crop there could be, so the columns stay put when a new one shows up. One nobody has found yet is all 0 */
    for (good=0;good<GOODCOUNT;good++) {
        if (!good_table[good].is_crop) { continue; }
        for (crop=game->crops,crop_n=0;crop!=NULL&&!same_text(crop->name,good_table[good].name);crop=crop->next_crop) { crop_n++; }
        mine=0;
        for (farm=game->farms;farm!=NULL&&crop!=NULL;farm=farm->next_farm) {
            if (farm->current_crop==crop_n) { mine++; }
        }
        data_column(line,names,good_table[good].name,"Price",DATAINT,(crop!=NULL)?crop->price:0);
        data_column(line,names,good_table[good].name,"Supply",DATAINT,(crop!=NULL)?crop->supply:0);
        data_column(line,names,good_table[good].name,"Demand",DATAINT,(crop!=NULL)?crop->demand:0);
        data_column(line,names,good_table[good].name,"Rival Farms",DATAINT,(crop!=NULL)?crop->rival_farms:0);
        data_column(line,names,good_table[good].name,"Your Farms",DATAINT,mine);
    }
    for (n=0;n<GOODCOUNT;n++) {
        good=good_order[n];
        data_column(line,names,good_table[good].name,"Price",DATAINT,county->price[good]);
        data_column(line,names,good_table[good].name,"Made",DATAINT,county->made[good]);
        data_column(line,names,good_table[good].name,"Wanted",DATAINT,county->wanted[good]);
        data_column(line,names,good_table[good].name,"Shipped In",DATAINT,county->shipped[good]);
    }
    for (n=0;n<JOBCOUNT;n++) {
        job=job_order[n];
        data_column(line,names,job_table[job].name,"People",DATATENTHS,county->people[job]);
        data_column(line,names,job_table[job].name,"Pay",DATAINT,county->pay[job]);
        data_column(line,names,job_table[job].name,"Wealth",DATAINT,county->wealth[job]);
    }
    /* the makers are different every game, so they go by number: 1 usually uses cheap stuff, 2 regular and 3 the best */
    for (n=0;n<MAKERCOUNT;n++) {
        maker_label[6]=(char)('1'+n);
        data_column(line,names,maker_label,"Reputation",DATAINT,game->items.rep[n]);
        data_column(line,names,maker_label,"Materials",DATAINT,game->items.grade[n]);
        data_column(line,names,maker_label,"Profit",DATAINT,maker_profit(&game->items,n));
    }
    /* the weather around the country. El Nino is above 0, La Nina under. Rain is percent of a usual year */
    data_column(line,names,"El Nino","",DATAINT,weather.enso);
    data_column(line,names,"Money","Law",DATAINT,mint.law);
    data_column(line,names,"Money","Price Change From It",DATAINT,mint_extra);
    data_column(line,names,"Money","Gold Backing",DATAINT,mint.backing);
    data_column(line,names,"Money","Pound",DATAHUNDREDTHS,mint.pound);
    data_column(line,names,"Trade","Sold Abroad",DATAINT,mint.sold);
    data_column(line,names,"Trade","Bought Abroad",DATAINT,mint.bought);
    data_column(line,names,"Trade","Tax On Our Crops",DATAINT,duty_total());
    data_column(line,names,"Land","Price",DATAINT,barn.land);
    data_column(line,names,"Land","Worth",DATAINT,barn.worth);
    data_column(line,names,"Land","Speculators",DATAINT,barn.crowd);
    data_column(line,names,"Sickness","Cases",DATAINT,sick.count&&sick.log[sick.count-1].year==game->year?sick.log[sick.count-1].cases:0);
    data_column(line,names,"Sickness","Died",DATAINT,sick.count&&sick.log[sick.count-1].year==game->year?sick.log[sick.count-1].dead:0);
    data_column(line,names,"Family","Alive",DATAINT,kin.alive[keep_between(game->year-KINSTART,0,KINYEARS-1)]);
    data_column(line,names,"Family","Not Speaking",DATAINT,kin_feuds());
    data_column(line,names,"Family","Secrets Out",DATAINT,kin.secrets_told);
    for (n=0;n<AREAS;n++) { data_column(line,names,area_names[n],"Rain",DATAINT,weather.rain[n]); }
    data_column(line,names,"Plains Plowed","",DATAINT,weather.plowed);
    data_column(line,names,"Dust Storms","",DATAINT,weather.dust>0);
    /* the exchange. Companies go by what they are, since their names are different every game. 0 before it opens */
    for (n=0;n<STOCKCOUNT;n++) {
        data_column(line,names,stock_table[n].kind,"Share Price",DATAHUNDREDTHS,exchange.price[n]);
        data_column(line,names,stock_table[n].kind,"Dividend",DATAHUNDREDTHS,exchange.dividend[n]);
        data_column(line,names,stock_table[n].kind,"Your Shares",DATAINT,exchange.owned[n]);
    }
    data_column(line,names,"Shares Worth","",DATAINT,shares_worth());
    data_column(line,names,"Futures Loads","",DATAINT,futures_loads());
    data_column(line,names,"Exchange Crash","",DATAINT,exchange.crash_year==game->year);
    text_add(line,"\n");
}

void data_write(struct game* game,int names,int mode) {
    char line[DATALINE];
    void *file=file_open(data_path,mode);
    if (file==0) { return; }
    data_columns(line,game,names);
    file_write(file,line,(int)my_strlen(line));
    file_close(file);
}

/* a new data file with just the header, for a new game */
void data_start(struct game* game) {
    data_write(game,1,FILEWRITE);
}

/* this year's row, after the harvest */
void data_add_year(struct game* game) {
    data_write(game,0,FILEAPPEND);
}

#endif
