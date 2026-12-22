#ifndef BARNYEAR
#define BARNYEAR

/* what a year does to the barn, the land, the mortgage, the insurance and the seeds */

#define LANDYEARLOW 45
#define LANDYEARHIGH 260

/* what a farm should go for: what crops bring in next to usual, over what it costs to borrow. Like a share of anything */
int fair_land(struct market* market) {
    struct county *county=&market->county;
    int good,sum=0,count=0;
    for (good=0;good<GOODCOUNT;good++) {
        if (!good_table[good].is_crop||!county->have[good]) { continue; }
        sum+=county->price[good]*100/bigger(normal_price(good),1);count++;
    }
    return keep_between(100+law_land()+near_land()+(count?(sum/count-100)/2:0)+(60-county->bank.rate)*2/3+keep_between(market->growth/8,-6,8),50,190);
}

/* When it breaks, people who borrowed to buy can't pay. The bank writes that off out of its own money */
int land_loans_lost(struct bank* bank,int crowd) {
    int n,lost=0,part;
    for (n=0;n<JOBCOUNT;n++) {
        part=part_of(bank->debt[n],crowd,260);
        part=keep_between(part,0,bigger(bank->capital*6/10-lost,0));
        bank->debt[n]-=part;lost+=part;
    }
    bank->capital-=lost;
    return lost;
}

/* land goes toward what it's worth, and it goes on in the direction it was going, and that brings in people who only want
to sell it again. The more of them there are the further it gets from what it's worth, and then one year it doesn't */
void land_year(struct market* market,int year) {
    int index=year-LANDSTART,push,lost,over;
    char text[200];
    barn.worth=(barn.worth*2+fair_land(market))/3;
    push=(barn.worth-barn.land)/6+keep_between(barn.land_push,-14,16)*6/10+barn.crowd/9+rand_range(-5,5);
    over=barn.land*100/bigger(barn.worth,1);
    if (barn.crowd>=25&&over>=122&&rand_range(1,100)<=(over-110)/2+(panic_year==year?40:0)) {
        push=-(barn.land-barn.worth)-barn.crowd/5;
        lost=land_loans_lost(&market->county.bank,barn.crowd);
        market->county.bank.confidence=bigger(market->county.bank.confidence-barn.crowd/5,40);
        if (!watching&&year>=1800) {
            copy_string(text,"Land prices broke. Everybody who bought last year is very quiet.");
            if (lost>0) { text_add(text," The bank won't get a lot of its loans back."); }
            add_early_news(text);history_add(RED,"Land prices broke.");
            if (barn.lots&&rand_range(1,3)==1) { barn.lots=0;add_early_news("The town your lots are in turns out to be a pond. They're gone."); }
        }
        barn.crowd=0;barn.boom=year;push=keep_between(push,-90,-12);
    } else {
        barn.crowd=keep_between(barn.crowd+(push>4?push*3/2:-9)+(market->county.bank.rate<=45?3:0),0,100);
        if (year<1800) { barn.crowd=smaller(barn.crowd,30); }
    }
    barn.land_push=keep_between(push,-90,16);
    barn.land=keep_between(barn.land+barn.land_push,LANDYEARLOW,LANDYEARHIGH);
    if (index>=0&&index<LANDYEARS) { barn.past_land[index]=barn.land;barn.past_worth[index]=barn.worth; }
    if (barn.coins&&rand_range(1,100)<=3&&!watching) { barn.coins-=barn.coins/2+1;barn.coins=bigger(barn.coins,0);add_early_news("Something dug under the floor and some of your gold coins are gone. The dog looks sorry."); }
}

#define LOTMAX 10
/* nobody buys or sells a street that isn't there until enough people are only buying to sell */
int lots_wanted(void) { return barn.crowd>=12; }
int lot_price(void) { return bigger(town_dollars(6)*barn.land/100*(100+barn.crowd)/100,1); }

/* a man with a map. Once every time it gets going */
void land_fever(struct game* g,int* ans) {
    struct event_info e;
    char text[EVENTTEXTLEN],a[60];
    const char* options[3];
    const char* towns[6]={ "New Paris","Eden City","Port Prosper","Cairo Heights","Railroad Junction","Future Capital" };
    int cost=lot_price()*2,pick;
    if (barn.crowd<42||g->year-barn.boom<7) { return; }
    barn.boom=g->year;
    labor_event(&e,"Land fever",ORANGE);
    copy_string(text,"A man in a good coat has a map of ");text_add(text,towns[g->year%6]);text_add(text,". There's an opera house on the map. Land goes for ");
    text_add_int(text,barn.land*100/bigger(barn.worth,1));text_add(text,"% of what the crops on it are worth, and everybody's cousin is buying. Two lots cost $");text_add_int(text,cost);text_add(text,". You can sell them any year under Land & loans, as long as somebody wants them.");
    copy_string(a,"Buy two lots $");text_add_int(a,cost);
    options[0]="No thanks";options[1]=a;options[2]="Tell everybody it's a swamp";
    pick=show_event(&e,text,options,3,ans);
    if (pick==2&&barn.lots+2>LOTMAX) { remember_home("The clerk ran out of paper with your name on it.",GRAY); }
    else if (pick==2&&g->money>=cost) {
        g->money-=cost;year_cost_add("Town lots",cost);town_pay(JOBRICHFOLKS,cost);barn.lots+=2;barn.lot_paid+=cost;
        remember_home("You own two lots. One of them has a tree on the map.",GOLD);
    } else if (pick==3) { barn.crowd-=18;standing_add(rand_range(0,1)?-4:4);remember_home("Some people listened. The man in the good coat moved his table across the street.",GRAY); }
    else { remember_home("The man rolled up his map and went next door.",GRAY); }
}

int insurance_cost(int farms) { return bigger(1,town_dollars(3*farms)); }

/* after the harvest. They pay for most of what the year took from every farm, if they're still in town */
void insurance_pays(struct game* g) {
    struct farm *f;
    struct crop *c;
    int sum=0,lost;
    char text[200];
    if (!barn.insured) { return; }
    barn.insured=0;
    for (f=g->farms;f!=NULL;f=f->next_farm) {
        if (f->current_crop==FARMRESTING) { continue; }
        c=crop_at(g->crops,f->current_crop);
        if (c==NULL) { continue; }
        lost=bigger(90-growing_percent,0);
        if (effect_active(g->effects,EFFECTDROUGHT,f->name)||effect_active(g->effects,EFFECTNOWATER,f->name)||effect_active(g->effects,EFFECTBLIGHT,f->current_crop)) { lost=90; }
        sum+=c->price*lost*70/10000;
    }
    copy_string(text,insurer_names[barn.insurer]);
    if (sum>0&&rand_range(1,100)<=12) { text_add(text," left town the night before the harvest. The sign is still up.");remember_home(text,RED);barn.insurer=(barn.insurer+1)%INSURERS;return; }
    if (sum<=0) { text_add(text," says it was a fine year and thank you.");remember_home(text,GRAY);return; }
    g->money+=sum;town_pay(JOBRICHFOLKS,-sum);book_add("Crop insurance paid",sum);
    text_add(text," paid you $");text_add_int(text,sum);text_add(text," for the bad year.");remember_home(text,GREEN);
}

int mortgage_due() { return barn.debt<=0?0:barn.debt/bigger(barn.years,1)+part_of(barn.debt,barn.rate,1000)+1; }

void mortgage_year(struct game* g) {
    int due=mortgage_due(),interest;
    struct farm *gone;
    char text[200];
    if (!due) { return; }
    if (g->money>=due) {
        interest=part_of(barn.debt,barn.rate,1000)+1;
        g->money-=due;town_pay(JOBRICHFOLKS,due);book_add("Mortgage",-due);
        barn.debt=bigger(barn.debt-(due-interest),0);barn.years=bigger(barn.years-1,barn.debt?1:0);barn.missed=0;
        if (!barn.debt) { remember_home("You paid off the mortgage. You burned the paper in the stove and cooked an egg on it.",GREEN); }
        return;
    }
    barn.missed++;
    barn.debt+=part_of(barn.debt,barn.rate,1000)+1;
    if (barn.missed<2) { remember_home("You couldn't pay the mortgage. Miss another one and they take a farm.",RED);return; }
    barn.missed=0;
    if (g->farms->next_farm!=NULL) {
        gone=g->farms;
        copy_string(text,"You missed two payments. Farm ");text_add_char(text,gone->name);text_add(text," belongs to somebody with a gold watch now. The mortgage is gone.");
        g->farms=gone->next_farm;g->effects=forget_farm(g->effects,gone->name);mem_free(gone);
        barn.debt=0;barn.years=0;
        remember_home(text,RED);history_add(RED,text);
    } else {
        /* the last farm stays. They take what's in the barn and the good chairs, and wait */
        mem_set(barn.loads,0,sizeof(barn.loads));barn.years=smaller(barn.years+4,14);
        remember_home("You missed two payments. They took everything in the barn and gave you four more years.",RED);
    }
}

void barn_year() {
    int n,lost;
    for (n=0;n<GOODCOUNT;n++) {
        if (!law_on(LAWGRANARY)) { lost=(barn.loads[n]*barn_rot()+99)/100;barn.loads[n]-=lost; }
        /* saving seeds from the same field uses up what makes them different */
        if (rand_range(1,100)<=9) { barn.seeds[n]=cross_seeds(&barn.seeds[n],&barn.seeds[n]); }
    }
}

int town_tax(int farms) { return law_tax()?bigger(1,town_dollars(law_tax()*farms)):0; }
void pay_town_tax(struct game* g) {
    int tax=town_tax(count_farms(g->farms));
    if (!tax) { return; }
    g->money-=tax;town_pay(JOBSHOPKEEPERS,tax);year_cost_add("Town taxes",tax);
}

#endif
