#ifndef ECONSCREEN
#define ECONSCREEN

/*
The Economy screens, for how the whole town is doing. More has a button for them. Every line comes from what everybody in
town really made, bought and borrowed. bank.c writes it all down every year.
- Cost of Living: what it costs to get by, what people with a job make, and what that pay really buys.
- Rich & Poor: the Lorenz curve and the Gini number.
- Tax Curve: the Laffer curve. What the tariff would bring in at every rate.
- Short & Long Loans: the yield curve, and when it's upside down.
- Supply & Demand: the same curves, for the whole town at once.
- Interest & Output: IS and LM, which cross at the interest rate and how much gets made.
- Why It Grew: the Solow model. More people, more machines, or better ways to do it.
- Cobweb: when everybody plants whatever was pricey last year.
*/

#define ECONVIEWS 10
#define ECONLIVING 1
#define ECONGINI 2
#define ECONTAX 3
#define ECONLOANS 4
#define ECONWHOLE 5
#define ECONISLM 6
#define ECONGROWTH 7
#define ECONCOBWEB 8
#define ECONMINT 9
#define ECONABROAD 10
#define ECONOPTIONS (ECONVIEWS+1)

const char* econ_labels[ECONOPTIONS]={ "Back","Cost of Living","Rich & Poor","Tax Curve","Short & Long Loans","Whole Economy","Interest & Output","Why It Grew","Cobweb","Gold & Paper","Trade Abroad" };
int econ_view=ECONLIVING;

/* turns a line of the history around, so it goes from old to new */
void econ_years(const int* from,int count,int* out) {
    int n;
    for (n=0;n<count;n++) { out[n]=from[count-1-n]; }
}
int econ_note(int y,const char* text,unsigned int color) { return gfx_draw_wrapped(TABLEX,y,59,text,color)+5; }

/* ─── what it costs to live ─────────────────────────────────────── */

void gui_living(struct county* county) {
    struct economy *eco=&county->bank.eco;
    int values[3*ECONOMYYEARS],n,x,y,count=eco->count,cost,rest=eco->living[0],most=1,real;
    unsigned int colors[3];
    char t[260];
    colors[0]=RED;colors[1]=GOLD;colors[2]=GREEN;
    for (n=0;n<count;n++) {
        x=count-1-n;
        values[n]=per_hundred(eco->living[x],eco->living[count-1]);
        values[count+n]=per_hundred(eco->pay[x],eco->pay[count-1]);
        values[2*count+n]=values[count+n]*100/bigger(values[n],1);
    }
    real=values[3*count-1];
    x=legend_item(GRAPHLEFT-20,GRAPHTOP-15,RED,"Cost of living");x=legend_item(x,GRAPHTOP-15,GOLD,"Pay");legend_item(x,GRAPHTOP-15,GREEN,"What the pay buys");
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,190,values,3,count,colors,eco->year[count-1],"",0);
    y=GRAPHTOP+216;
    t[0]='\0';text_add(t,"100 is ");text_add_int(t,eco->year[count-1]);text_add(t,". Pay buys ");text_add_int(t,abs_val(real-100));
    text_add(t,real>=100?"% more than it did then.":"% less than it did then.");
    y=econ_note(y,t,real>=100?GREEN:ORANGE);
    t[0]='\0';text_add(t,"100 people need ");text_add_dollars(t,eco->living[0]);text_add(t," a year to get by. 100 people with a job make ");text_add_dollars(t,eco->pay[0]);text_add(t,".");
    y=econ_note(y,t,WHITE)+4;
    gfx_draw_raw(TABLEX,y,"Where it goes",GOLD);gfx_draw_raw(612,y,"Price next to normal",GRAY);y+=15;
    for (n=0;n<NEEDCOUNT;n++) {
        if (!county->have[need_table[n].good]) { continue; }
        rest-=need_for(n,CLASSPOOR)*county->price[need_table[n].good];
    }
    for (n=-1;n<NEEDCOUNT;n++) {
        int good=n<0?NOGOOD:need_table[n].good,pct;
        cost=n<0?rest:county->have[good]?need_for(n,CLASSPOOR)*county->price[good]:0;
        if (cost<=0) { continue; }
        most=bigger(most,rest);
        gfx_draw_raw(TABLEX,y,n<0?"Food":good_table[good].name,n<0?GREEN:good_table[good].color);
        gfx_rect_fill(TABLEX+100,y,smaller(part_of(cost,180,most),180),9,n<0?GREEN:good_table[good].color);
        t[0]='\0';text_add_int(t,per_hundred(cost,bigger(eco->living[0],1)));text_add(t,"%");gfx_draw_raw(TABLEX+288,y,t,WHITE);
        if (n>=0) { pct=county->price[good]*100/normal_price(good);t[0]='\0';text_add_int(t,pct);text_add(t,"%");gfx_draw_raw(700,y,t,pct>120?RED:pct<80?CYAN:GRAY); }
        y+=14;
    }
}

/* ─── who has how much ──────────────────────────────────────────── */

const char* gini_word(int gini) { return gini<150?"Pretty even":gini<300?"Some have more":gini<500?"A big gap":gini<750?"A few have most of it":"A few have nearly all of it"; }

void gui_lorenz(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int across[JOBCOUNT+1],up[JOBCOUNT+1],values[2*ECONOMYYEARS],order[JOBCOUNT],n,k,y,x,count=eco->count,shown=0;
    unsigned int colors[2];
    char t[260];
    colors[0]=GOLD;colors[1]=CYAN;
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=216;p.high=196;p.x_low=0;p.x_high=1000;p.y_low=0;p.y_high=1000;
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Everybody lined up from poor to rich, and how much they have",WHITE);
    plot_frame(&p,"%",10,"%",10);
    plot_line(&p,0,0,1000,1000,GRAY,1);
    for (k=0;k<2;k++) {
        lorenz(k?eco->cash:eco->earned,eco->people,across,up);
        for (n=1;n<=JOBCOUNT;n++) {
            plot_line(&p,across[n-1],up[n-1],across[n],up[n],colors[k],0);
            plot_dot(&p,across[n],up[n],4,colors[k]);
        }
    }
    gfx_draw_raw(p.left+8,p.top+10,"Everybody even",GRAY);
    /* the top and the bottom of the line */
    x=592;y=GRAPHTOP;
    gfx_draw_raw(x,y,"Made per person",GOLD);y+=16;
    line_up_jobs(eco->earned,eco->people,order);
    for (n=JOBCOUNT-1;n>=0&&shown<12;n--) {
        if (eco->people[order[n]]<=0) { continue; }
        draw_cut(x,y,job_table[order[n]].name,15,WHITE);
        t[0]='\0';text_add_dollars(t,part_of(bigger(eco->earned[order[n]],0),10,eco->people[order[n]]));
        gfx_draw_raw(770-8*(int)my_strlen(t),y,t,GOLD);y+=15;shown++;
    }
    y=GRAPHTOP+226;
    x=legend_item(GRAPHLEFT,y,GOLD,"Gini for pay");legend_item(x,y,CYAN,"Gini for savings");y+=14;
    econ_years(eco->gini,count,values);econ_years(eco->gini_cash,count,values+count);
    graph_tenths=1;small_graph(GRAPHLEFT,y,GRAPHW,90,values,2,count,colors,eco->year[count-1],"",0);graph_tenths=0;
    y+=112;
    t[0]='\0';text_add(t,"Pay: Gini ");text_add_tenths(t,eco->gini[0]);text_add(t,". ");text_add(t,gini_word(eco->gini[0]));text_add(t,". Savings: Gini ");
    text_add_tenths(t,eco->gini_cash[0]);text_add(t,". ");text_add(t,gini_word(eco->gini_cash[0]));text_add(t,".");
    y=econ_note(y,t,WHITE);
    econ_note(y,"0 means everybody has the same. 100 means one person has it all. The further a line hangs under the dots, the bigger the gap. Everybody with the same job counts the same, so the real gap is a bit bigger.",GRAY);
}

/* ─── the tax curve ─────────────────────────────────────────────── */

void gui_tax_curve(int year) {
    struct plot p;
    int take[TAXPOINTS],trade[TAXPOINTS],n,x,y,best=0,now,rate=nation.tariff,spot;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"What the country's tariff would bring in at every rate",WHITE);
    if (!tariff_curve(year,take,trade)) { econ_note(GRAPHTOP,"Nothing gets in from other countries this year, so no tariff would bring anything in.",GRAY);return; }
    for (n=0;n<TAXPOINTS;n++) { if (take[n]>take[best]) { best=n; } }
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=250;p.x_low=0;p.x_high=(TAXPOINTS-1)*TAXSTEP;p.y_low=0;p.y_high=1000;
    plot_frame(&p,"%",1,"%",10);
    for (n=1;n<TAXPOINTS;n++) {
        plot_line(&p,(n-1)*TAXSTEP,trade[n-1],n*TAXSTEP,trade[n],CYAN,0);
        plot_line(&p,(n-1)*TAXSTEP,take[n-1],n*TAXSTEP,take[n],GOLD,0);
        plot_dot(&p,n*TAXSTEP,take[n],4,GOLD);
    }
    spot=smaller(rate/TAXSTEP,TAXPOINTS-2);
    now=take[spot]+(take[spot+1]-take[spot])*(smaller(rate,(TAXPOINTS-1)*TAXSTEP)-spot*TAXSTEP)/TAXSTEP;
    plot_line(&p,best*TAXSTEP,0,best*TAXSTEP,1000,GREEN,1);plot_dot(&p,best*TAXSTEP,take[best],7,GREEN);
    plot_line(&p,rate,0,rate,now,WHITE,1);plot_dot(&p,rate,now,7,WHITE);
    y=GRAPHTOP+274;
    x=legend_item(GRAPHLEFT-40,y,GOLD,"Government gets");x=legend_item(x,y,CYAN,"Trade left");x=legend_item(x,y,GREEN,"The most");legend_item(x,y,WHITE,"Now");
    y+=18;
    t[0]='\0';text_add(t,"The tariff is ");text_add_int(t,rate);text_add(t,"%, and it brings in ");text_add_int(t,now/10);text_add(t,"% of the most it could. That would be at about ");
    text_add_int(t,best*TAXSTEP);text_add(t,"%.");
    y=econ_note(y,t,WHITE);
    y=econ_note(y,rate>=(best+1)*TAXSTEP?"It's past that, so a lower tariff would bring in more. Some people in Congress like it high anyway, since it keeps other countries' things out.":
        rate<=(best-1)*TAXSTEP?"There's room to raise it before it scares everybody off.":"That's about as much as anybody could get out of it.",rate>=(best+1)*TAXSTEP?ORANGE:GOLD);
    econ_note(y,"At 0% there's nothing to collect. When it's too high merchants stop coming, and there's nothing to collect either. Somewhere in the middle is the most. That's the Laffer curve. The numbers up the side are out of the most.",GRAY);
}

/* ─── short and long loans ──────────────────────────────────────── */

void gui_yields(struct county* county) {
    struct bank *bank=&county->bank;
    struct economy *eco=&bank->eco;
    struct plot p;
    int now[YIELDPOINTS],then[YIELDPOINTS],values[2*ECONOMYYEARS],n,x,y,x_2,count=eco->count,usual,most=60,flips=0;
    unsigned int colors[2];
    char t[300];
    colors[0]=ORANGE;colors[1]=CYAN;
    /* what the rate had been last year, from last year's long loans */
    n=smaller(1,count-1);
    usual=(eco->long_rate[n]-yield_extra[4]-part_of(eco->short_rate[n],yield_now[4],100))*100/(100-yield_now[4]);
    for (x=0;x<YIELDPOINTS;x++) {
        now[x]=yield_for(bank,x);then[x]=part_of(eco->short_rate[n],yield_now[x],100)+part_of(usual,100-yield_now[x],100)+yield_extra[x];
        most=bigger(most,bigger(now[x],then[x]));
    }
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"What a loan costs a year, by how many years it's for",WHITE);
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=150;p.x_low=0;p.x_high=20;p.y_low=0;p.y_high=most+10;
    plot_frame(&p,"",1,"%",10);
    for (n=0;n<YIELDPOINTS;n++) {
        if (n) { plot_line(&p,yield_years[n-1],then[n-1],yield_years[n],then[n],GRAY,1);plot_line(&p,yield_years[n-1],now[n-1],yield_years[n],now[n],eco->flipped[0]?RED:GOLD,0); }
        plot_dot(&p,yield_years[n],now[n],6,eco->flipped[0]?RED:GOLD);
    }
    y=GRAPHTOP+170;
    x=legend_item(GRAPHLEFT,y,eco->flipped[0]?RED:GOLD,"This year");legend_item(x,y,GRAY,"Last year");
    y+=24;
    x=legend_item(GRAPHLEFT,y,ORANGE,"1 year loan");x=legend_item(x,y,CYAN,"10 year loan");legend_item(x,y,RED,"Upside down");y+=14;
    for (n=0;n<count;n++) {
        if (!eco->flipped[count-1-n]) { continue; }
        flips++;
        x=GRAPHLEFT+4+n*(GRAPHW-8)/bigger(count-1,1);x_2=GRAPHLEFT+4+(n+1)*(GRAPHW-8)/bigger(count-1,1);
        gfx_rect_fill(x,y,smaller(x_2,GRAPHLEFT+GRAPHW-1)-x,120,COLRGB(110,20,20));
    }
    econ_years(eco->short_rate,count,values);econ_years(eco->long_rate,count,values+count);
    graph_tenths=1;small_graph(GRAPHLEFT,y,GRAPHW,120,values,2,count,colors,eco->year[count-1],"",0);graph_tenths=0;
    y+=142;
    t[0]='\0';text_add(t,"A 1 year loan costs ");text_add_tenths(t,eco->short_rate[0]);text_add(t,"% and a 10 year one ");text_add_tenths(t,eco->long_rate[0]);text_add(t,"%. ");
    text_add(t,eco->flipped[0]?"It's upside down! The bank lends less next year, and that often puts people out of work.":"That's the right way up.");
    y=econ_note(y,t,eco->flipped[0]?RED:WHITE);
    t[0]='\0';text_add(t,"Waiting longer usually costs more. When money is tight right now, the short one costs more instead. It was like that in ");
    text_add_int(t,flips);text_add(t," of the last ");text_add_int(t,count);text_add(t," years. A mortgage goes by the 10 year one.");
    econ_note(y,t,GRAY);
}

/* ─── the whole town's supply and demand ────────────────────────── */

/* tenths of a percent more or less gets made when prices come in at level instead of what everybody thought. It's how
county_jobs hires and lets people go */
int supply_push(struct bank* bank,int level,int hoped) {
    int off=per_mille(level-hoped,bigger(hoped,1));
    if (off<-20) { return -smaller((-off-20)/3,40); }
    if (off>20) { return part_of(bank->past_drifters[0],smaller((off-20)*6,500),1000); }
    return 0;
}

/* one year's demand and supply. ago is how many years back */
void whole_town_lines(const struct plot* p,struct bank* bank,int ago,unsigned int want_color,unsigned int make_color) {
    struct economy *eco=&bank->eco;
    int n,level,want,make,last_want=0,last_make=0,last_level=0,push=supply_push(bank,eco->level[ago],eco->hoped[ago]);
    for (n=0;n<=40;n++) {
        level=bigger(p->y_low+(p->y_high-p->y_low)*n/40,1);
        want=part_of(eco->bought[ago],eco->level[ago],level);
        make=part_of(eco->bought[ago],1000+supply_push(bank,level,eco->hoped[ago])-push,1000);
        if (n) { plot_line(p,last_want,last_level,want,level,want_color,ago);plot_line(p,last_make,last_level,make,level,make_color,ago); }
        last_want=want;last_make=make;last_level=level;
    }
}

/* "7.4% more than" */
void text_add_more(char* text,int tenths,const char* more,const char* less) {
    text_add_tenths(text,abs_val(tenths));text_add(text,"% ");text_add(text,tenths>=0?more:less);text_add(text," than ");
}

void gui_whole_town(struct county* county) {
    struct bank *bank=&county->bank;
    struct economy *eco=&bank->eco;
    struct plot p;
    int n,x,y,last=smaller(1,eco->count-1),low,high,more,off,wide,usual,bought=0,made=0;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Everything the town makes and buys, on one graph",WHITE);
    /* what the town makes most years, in what people buy. They buy things from back east too, so it isn't the same number */
    for (n=0;n<smaller(eco->count,10);n++) { bought+=eco->bought[n];made+=eco->made[n]; }
    usual=part_of(eco->usual[0],per_mille(bought,bigger(made,1)),1000);
    low=smaller(smaller(eco->bought[0],eco->bought[last]),usual);high=bigger(bigger(eco->bought[0],eco->bought[last]),usual);
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=270;
    p.x_low=part_of(low,92,100);p.x_high=part_of(high,108,100);
    low=smaller(eco->level[0],eco->level[last]);high=bigger(eco->level[0],eco->level[last]);wide=bigger(high/12,30);
    p.y_low=bigger(low-wide,0);p.y_high=high+wide;
    plot_frame(&p,"$",1,"",10);
    plot_line(&p,usual,p.y_low,usual,p.y_high,GREEN,0);
    if (last) { whole_town_lines(&p,bank,last,GRAY,GRAY); }
    whole_town_lines(&p,bank,0,CYAN,ORANGE);
    for (n=smaller(eco->count,8)-1;n>=0;n--) { plot_dot(&p,eco->bought[n],eco->level[n],n?5:7,n?YELLOW:WHITE); }
    y=GRAPHTOP+292;
    x=legend_item(GRAPHLEFT-40,y,CYAN,"Demand");x=legend_item(x,y,ORANGE,"Supply");x=legend_item(x,y,GREEN,"Most years");x=legend_item(x,y,GRAY,"Last year");legend_item(x,y,YELLOW,"Before");
    y+=18;
    more=per_mille(eco->bought[0]-eco->bought[last],bigger(eco->bought[last],1));off=per_mille(eco->level[0]-eco->hoped[0],bigger(eco->hoped[0],1));
    t[0]='\0';text_add(t,"The town bought ");text_add_more(t,more,"more","less");text_add(t,"last year, and prices came in ");text_add_more(t,off,"higher","lower");text_add(t,"people thought.");
    y=econ_note(y,t,WHITE);
    y=econ_note(y,abs_val(more)<=15?"About the same as last year.":
        more<0&&off<0?"People spent less, so stores sold less and prices came in low. That's a demand problem.":
        more<0?"There was less to buy and it cost more. That's a supply problem, like a bad harvest.":
        off<0?"The town got better at making things, so there was more to buy and it cost less.":
        "People spent more, so stores sold more and could charge more for it.",abs_val(more)<=15?GRAY:more<0?ORANGE:GREEN);
    econ_note(y,"Across is how much people bought, with price changes taken out. Up is what things cost. When prices come in higher than people thought, businesses hire, but the town can't make more than its people and machines can for long. That's the green line.",GRAY);
}

/* ─── interest and output ───────────────────────────────────────── */

/* how fast people spend at a rate, next to 1000. The same as in bank_after */
int rate_speed(int rate) { return 1000+keep_between((rate-60)*2,-50,100); }

/* cents people want to borrow at a rate, between the points of the curve */
int wanted_at(struct bank* bank,int rate) {
    int n;
    for (n=0;n<RATEPOINTS;n++) {
        if (rate>rate_points[n]) { continue; }
        if (!n) { return bank->curve_want[0]; }
        return bank->curve_want[n-1]+part_of(bank->curve_want[n]-bank->curve_want[n-1],rate-rate_points[n-1],rate_points[n]-rate_points[n-1]);
    }
    return bank->curve_want[RATEPOINTS-1];
}

/* dollars the town would buy at a rate: from what gets borrowed and spent, or from how fast the money goes around */
int output_at(struct bank* bank,int rate,int money) {
    int out=bank->eco.bought[0],loans;
    if (money) { return part_of(out,rate_speed(rate),rate_speed(bank->rate)); }
    loans=part_of((wanted_at(bank,rate)-wanted_at(bank,bank->rate))/100,BUILDSHARE,100);
    return out+part_of(part_of(loans,bank->velocity,100),LEVELONE,bigger(bank->level,1));
}

void gui_islm(struct county* county) {
    struct bank *bank=&county->bank;
    struct economy *eco=&bank->eco;
    struct plot p;
    int n,k,x,y,rate,top=keep_between(bank->rate*3/2,120,250),low=eco->bought[0],high=eco->bought[0],at,last=0,point;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"The interest rate and how much the town buys",WHITE);
    for (rate=10;rate<=top;rate+=10) {
        for (k=0;k<2;k++) { at=output_at(bank,rate,k);low=smaller(low,bigger(at,eco->bought[0]*3/4));high=bigger(high,smaller(at,eco->bought[0]*5/4)); }
    }
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=270;p.x_low=part_of(low,98,100);p.x_high=part_of(high,102,100);p.y_low=0;p.y_high=top;
    plot_frame(&p,"$",1,"%",10);
    for (k=0;k<2;k++) {
        for (rate=10;rate<=p.y_high;rate+=5) {
            at=output_at(bank,rate,k);
            if (rate>10) { plot_line(&p,last,rate-5,at,rate,k?ORANGE:CYAN,0); }
            last=at;
        }
    }
    for (n=smaller(eco->count,10)-1;n>=0;n--) {
        plot_dot(&p,eco->bought[n],eco->short_rate[n],n?5:7,n?YELLOW:WHITE);
    }
    y=GRAPHTOP+292;
    x=legend_item(GRAPHLEFT-40,y,CYAN,"Borrowing (IS)");x=legend_item(x,y,ORANGE,"Money (LM)");x=legend_item(x,y,YELLOW,"Before");legend_item(x,y,WHITE,"Now");
    y+=18;
    point=output_at(bank,bank->rate+10,0)-eco->bought[0];
    t[0]='\0';text_add(t,"The rate is ");text_add_tenths(t,bank->rate);text_add(t,"% and the town bought $");text_add_int(t,eco->bought[0]);text_add(t,", with price changes taken out. ");
    if (point<0) { text_add(t,"If the rate was 1% higher, people would borrow less and buy about $");text_add_int(t,-point);text_add(t," less."); }
    else { text_add(t,"Hardly anybody is borrowing, so the rate doesn't change much."); }
    y=econ_note(y,t,WHITE);
    y=econ_note(y,"IS goes down: when loans are cheap, people borrow, build and spend more.",CYAN);
    y=econ_note(y,"LM goes up: when the town buys more with the same money, there's less to lend and the rate goes up.",ORANGE);
    econ_note(y,"The rate settles where they cross. More money in town moves LM to the right. More people wanting to build moves IS to the right.",GRAY);
}

/* ─── why the town grew ─────────────────────────────────────────── */

#define GROWTHYEARS 10
#define GROWTHBARS 5

/* the average of three years, so one bad harvest doesn't count for everything */
int three_years(const int* line,int spot,int count) {
    int n,sum=0,years=0;
    for (n=spot-1;n<=spot+1;n++) { if (n>=0&&n<count) { sum+=line[n]/3+(line[n]%3)/3;years++; } }
    return sum*3/bigger(years,1);
}

/* tenths of a percent a line grew from one year to a later one, a year at a time so ups and downs add up right */
int grew(const int* line,int from,int until,int count) {
    int n,sum=0,a,b;
    for (n=from;n>until;n--) { a=three_years(line,n,count);b=three_years(line,n-1,count);sum+=part_of(b-a,10000,bigger((a+b)/2,1)); }
    return sum/10;
}

/* what made the town make more between two years: people, machines, and whatever's left. In tenths of a percent. A third
of it comes from machines and two thirds from people, like in the Solow model */
void growth_parts(struct economy* eco,int from,int until,int* parts) {
    parts[0]=grew(eco->workers,from,until,eco->count)*2/3;
    parts[1]=grew(eco->machines,from,until,eco->count)/3;
    parts[2]=grew(eco->made,from,until,eco->count)-parts[0]-parts[1];
}

/* 794 times the cube root of a number out of 1000 */
int cube_root(int thousandths) {
    int low=0,high=1290,mid;
    while (low<high) { mid=(low+high+1)/2;if (mid*mid/1000*mid/500<=thousandths) { low=mid; } else { high=mid-1; } }
    return low;
}

void gui_growth(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p,q;
    const char* names[3]={ "More workers","More machines","Better ways & weather" };
    const unsigned int colors[3]={ CYAN,ORANGE,GREEN };
    int bars[GROWTHBARS][3],count=eco->count,n,k,x,y,up,down,most=50,least=0,top=GRAPHTOP,high=130,wide,zero,tall,bars_shown,total;
    int each,made,saved=0,sum_made=0,years,need,spot,last_made=0,last_spot=0,steady=0;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Why the town makes more than it did 10 years before",WHITE);
    if (count<GROWTHYEARS+1) { econ_note(GRAPHTOP,"Come back after 10 years.",GRAY);return; }
    bars_shown=smaller((count-1)/GROWTHYEARS,GROWTHBARS);
    for (n=0;n<bars_shown;n++) {
        growth_parts(eco,(n+1)*GROWTHYEARS,n*GROWTHYEARS,bars[n]);
        for (k=0,up=0,down=0;k<3;k++) { if (bars[n][k]>0) { up+=bars[n][k]; } else { down+=bars[n][k]; } }
        most=bigger(most,up);least=smaller(least,down);
    }
    p.left=GRAPHLEFT;p.top=top;p.wide=GRAPHW;p.high=high;p.x_low=0;p.x_high=1;p.y_low=least;p.y_high=most;
    k=nice_step(bigger((most-least+3)/4,1));p.y_low=least<0?-((-least+k-1)/k*k):0;p.y_high=p.y_low+((most-p.y_low+k-1)/k)*k;
    for (n=p.y_low;n<=p.y_high;n+=k) {
        y=plot_y(&p,n);for (x=p.left;x<p.left+p.wide;x+=4) { gfx_put_pixel(x,y,BLUE); }
        plot_number(t,n,"%",10);gfx_draw_raw(p.left-6-8*(int)my_strlen(t),y-4,t,WHITE);
    }
    gfx_rect(p.left,p.top,p.wide,p.high,WHITE);
    wide=(GRAPHW-10)/bars_shown;zero=plot_y(&p,0);gfx_hline(p.left,p.left+p.wide-1,zero,WHITE);
    for (n=0;n<bars_shown;n++) {
        x=p.left+8+(bars_shown-1-n)*wide;up=zero;down=zero+1;total=0;
        for (k=0;k<3;k++) {
            tall=abs_val(plot_y(&p,bars[n][k])-zero);total+=bars[n][k];
            if (bars[n][k]>0) { up-=tall;gfx_rect_fill(x,up,wide-12,tall,colors[k]); } else { gfx_rect_fill(x,down,wide-12,tall,colors[k]);down+=tall; }
        }
        t[0]='\0';text_add_int(t,eco->year[n*GROWTHYEARS]-GROWTHYEARS);text_add(t,"-");
        if ((eco->year[n*GROWTHYEARS])%100<10) { text_add(t,"0"); } text_add_int(t,eco->year[n*GROWTHYEARS]%100);
        gfx_draw_raw(x+(wide-12)/2-28,top+high+5,t,WHITE);
        t[0]='\0';text_add_change(t,total);gfx_draw_raw(x+(wide-12)/2-4*(int)my_strlen(t),top+high+17,t,total>=0?GREEN:RED);
    }
    y=top+high+34;
    for (k=0,x=GRAPHLEFT-40;k<3;k++) { x=legend_item(x,y,colors[k],names[k]); }

    /* the Solow model: what 100 workers make with more or less machines, what the town puts into new ones out of that, and
    what it takes just to keep up with wear and new workers */
    years=GROWTHYEARS;
    for (n=0;n<years;n++) { saved+=eco->built[n];sum_made+=eco->made[n]; }
    saved=per_mille(saved,bigger(sum_made,1));
    need=bigger(MACHINEWEAR*10+grew(eco->workers,years,0,count)/years,10);
    each=part_of(eco->machines[0],1000,bigger(eco->workers[0],1));made=part_of(three_years(eco->made,0,count),1000,bigger(eco->workers[0],1));
    each=bigger(each,1);
    /* where they cross: out of 1000 of the machines they have now */
    for (spot=20;spot<=8000;spot+=20) { if (part_of(part_of(made,cube_root(smaller(spot,4000)),794),saved,1000)<part_of(part_of(each,spot,1000),need,1000)) { break; } steady=spot; }
    y+=16;
    gfx_draw_raw(TABLEX,y,"What 100 workers make",WHITE);gfx_draw_raw(570,y,"New machines and wear",WHITE);y+=14;
    p.left=GRAPHLEFT-10;p.top=y;p.wide=196;p.high=126;p.x_low=0;p.x_high=bigger(part_of(each,keep_between(steady*13/10,1500,4000),1000),4);p.y_low=0;p.y_high=part_of(made,13,10);
    plot_frame(&p,"$",1,"$",1);
    /* on its own graph, since it's a lot less than what they make */
    q=p;q.left=590;q.wide=180;q.x_high=p.x_high;
    q.y_high=bigger(part_of(q.x_high,need,100),part_of(part_of(made,cube_root(smaller(per_mille(q.x_high,each),4000)),794),saved,100));
    plot_frame(&q,"$",1,"$",10);
    for (n=0;n<=40;n++) {
        int machines=part_of(p.x_high,n,40),makes;
        makes=part_of(made,cube_root(smaller(per_mille(machines,each),4000)),794);
        if (n) {
            plot_line(&p,last_spot,last_made,machines,makes,GREEN,0);
            plot_line(&q,last_spot,part_of(last_made,saved,100),machines,part_of(makes,saved,100),ORANGE,0);
            plot_line(&q,last_spot,part_of(last_spot,need,100),machines,part_of(machines,need,100),RED,0);
        }
        last_spot=machines;last_made=makes;
    }
    plot_line(&p,each,0,each,made,WHITE,1);plot_dot(&p,each,made,7,WHITE);plot_line(&q,each,0,each,q.y_high,WHITE,1);
    y=p.top+p.high+20;
    x=legend_item(GRAPHLEFT-40,y,GREEN,"They make");x=legend_item(x,y,ORANGE,"New machines");x=legend_item(x,y,RED,"Wears out");legend_item(x,y,WHITE,"Now");
    y+=15;
    t[0]='\0';text_add(t,"The town puts ");text_add_tenths(t,saved);text_add(t,"% of what it makes into new machines. ");
    text_add(t,steady>1150?"That's more than wears out, so workers keep getting more to work with.":steady<870?"That's less than it takes to keep up, so every worker has less to work with.":"That's just enough to keep up.");
    text_add(t," Across is what their machines are worth. In the long run only better ways to do things keep it growing.");
    econ_note(y,t,GRAY);
}

/* ─── the cobweb ────────────────────────────────────────────────── */

void gui_cobweb(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int n,x,y,good=eco->cob_good,first=-1,last_n=-1,price,buy,last_price=0,last_buy=0,shown=0,placed=0,year_x[COBYEARS+2],year_y[COBYEARS+2];
    char t[300];
    y=GRAPHTOP;
    if (!eco->cob_start) {
        gfx_draw_raw(TABLEX,GRAPHTOP-15,"No crop has gone around in circles yet",WHITE);
        y=econ_note(y,"Now and then all the farmers plant whatever was pricey last year. Then there's way too much of it, the price drops, and next year nobody plants it. Around and around it goes. It shows up here when it happens.",GRAY)+6;
        gfx_draw_raw(TABLEX,y,"Could start with",GOLD);gfx_draw_raw(520,y,"Price next to normal",GRAY);y+=16;
        for (good=0;good<GOODCOUNT;good++) {
            if (!good_table[good].is_crop||!county->have[good]) { continue; }
            n=county->price[good]*100/normal_price(good);
            gfx_draw_raw(TABLEX,y,good_table[good].name,good_table[good].color);
            gfx_rect_fill(TABLEX+100,y,smaller(n,200)/2,9,n>=COBPRICEY?RED:GRAY);
            t[0]='\0';text_add_int(t,n);text_add(t,"%");gfx_draw_raw(600,y,t,n>=COBPRICEY?RED:WHITE);y+=16;
        }
        return;
    }
    for (n=0;n<county->past_count;n++) {
        if (county->past_year[n]<eco->cob_start) { break; }
        if (county->past_year[n]>eco->cob_start+COBYEARS||county->past_price[n][good]<=0) { continue; }
        if (last_n<0) { last_n=n; }
        first=n;
    }
    x=gfx_draw_raw(TABLEX,GRAPHTOP-15,good_table[good].name,good_table[good].color)+8;
    t[0]='\0';text_add(t,eco->cob_left?"has been going around in circles since ":"went around in circles from ");text_add_int(t,eco->cob_start);
    if (!eco->cob_left) { text_add(t," to ");text_add_int(t,eco->cob_start+COBYEARS); }
    gfx_draw_raw(x,GRAPHTOP-15,t,WHITE);
    if (first<0) { econ_note(y,"That was too long ago to draw.",GRAY);return; }
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=270;
    p.x_low=p.x_high=county->past_sold[first][good];p.y_low=p.y_high=county->past_price[first][good];
    for (n=last_n;n<=first;n++) {
        if (county->past_price[n][good]<=0) { continue; }
        p.x_low=smaller(p.x_low,county->past_sold[n][good]);p.x_high=bigger(p.x_high,county->past_sold[n][good]);
        p.y_low=smaller(p.y_low,county->past_price[n][good]);p.y_high=bigger(p.y_high,county->past_price[n][good]);
    }
    p.x_low=p.x_low*9/10;p.x_high=p.x_high*11/10+10;p.y_low=p.y_low*9/10;p.y_high=p.y_high*11/10+1;
    plot_frame(&p,"",100,"$",1);
    if (eco->cob_left) {
        for (n=0;n<CURVEPOINTS;n++) {
            if (n) { plot_line(&p,county->curve_buy[good][n-1],curve_price(good,n-1),county->curve_buy[good][n],curve_price(good,n),CYAN,0); }
        }
    }
    /* last year's price goes across to how much got grown because of it, and then up or down to what that sold for */
    for (n=first;n>=last_n;n--) {
        price=county->past_price[n][good];buy=county->past_sold[n][good];
        if (price<=0) { continue; }
        if (shown++) { plot_line(&p,last_buy,last_price,buy,last_price,YELLOW,0);plot_line(&p,buy,last_price,buy,price,YELLOW,0); }
        last_price=price;last_buy=buy;
    }
    for (n=first;n>=last_n;n--) {
        price=county->past_price[n][good];buy=county->past_sold[n][good];
        if (price<=0) { continue; }
        plot_dot(&p,buy,price,7,n==last_n?WHITE:good_table[good].color);
        /* the year next to its dot, unless another year is already sitting there */
        x=smaller(plot_x(&p,buy)+6,p.left+p.wide-34);price=(first-n)%4>1?smaller(plot_y(&p,price)+6,p.top+p.high-10):bigger(plot_y(&p,price)-11,p.top+2);
        for (buy=0;buy<placed&&(abs_val(year_x[buy]-x)>34||abs_val(year_y[buy]-price)>9);buy++) { }
        if (buy<placed||placed>=COBYEARS+2) { continue; }
        year_x[placed]=x;year_y[placed++]=price;
        int_to_str(county->past_year[n],t);
        gfx_draw_raw(x,price,t,n==last_n?WHITE:GRAY);
    }
    y=GRAPHTOP+292;
    x=legend_item(GRAPHLEFT,y,YELLOW,"The web");if (eco->cob_left) { legend_item(x,y,CYAN,"Demand this year"); }
    y+=18;
    t[0]='\0';text_add(t,"Across is loads and up is the price of a load. ");
    if (eco->cob_left) { text_add(t,"It has about ");text_add_int(t,eco->cob_left);text_add(t,eco->cob_left==1?" year left. ":" years left. "); }
    text_add(t,county->price[good]>=normal_price(good)?"It's pricey now, so ":"It's cheap now, so ");
    text_add(t,county->price[good]>=normal_price(good)?"everybody else plants it next and the price drops.":"everybody else gives up on it and the price goes back up.");
    if (eco->cob_left) { y=econ_note(y,t,GOLD);y=econ_note(y,"Plant it when they're quitting, not when they're bragging.",GREEN); }
    else { y=econ_note(y,"Across is loads and up is the price of a load. The farmers stopped guessing, so it calmed down.",GOLD); }
    t[0]='\0';text_add(t,"This has happened ");text_add_int(t,eco->cob_count);text_add(t,eco->cob_count==1?" time":" times");
    text_add(t," here. It's only one crop at a time and it can only swing so far, so the rest of them stay about where they were.");
    econ_note(y,t,GRAY);
}

/* ─── the Economy screen ────────────────────────────────────────── */

#include "mintscreen.c"

void gui_econ_view(struct county* county,int view) {
    if (!county->bank.eco.count) { gfx_draw_raw(TABLEX,GRAPHTOP,"Nothing yet. Come back after the first harvest.",GRAY);return; }
    switch (view) {
        case ECONGINI: { gui_lorenz(county);break; }
        case ECONTAX: { gui_tax_curve(history_year);break; }
        case ECONLOANS: { gui_yields(county);break; }
        case ECONWHOLE: { gui_whole_town(county);break; }
        case ECONISLM: { gui_islm(county);break; }
        case ECONGROWTH: { gui_growth(county);break; }
        case ECONCOBWEB: { gui_cobweb(county);break; }
        case ECONMINT: { gui_mint(history_year);break; }
        case ECONABROAD: { gui_abroad(history_year);break; }
        default: { gui_living(county);break; }
    }
}

/* the town in a few numbers, one to a line. The terminal gets the same ones */
#define ECONLINES 5
void econ_line(char* t,struct economy* eco,int n) {
    int last=eco->count-1;
    t[0]='\0';
    if (last<0) { return; }
    if (n==0) { text_add(t,"Pay buys ");text_add_int(t,per_hundred(eco->pay[0],eco->living[0]));text_add(t,"% of getting by"); }
    if (n==1) { text_add(t,"Gini ");text_add_tenths(t,eco->gini[0]);text_add(t," for pay"); }
    if (n==2) { text_add(t,"Loans ");text_add_tenths(t,eco->short_rate[0]);text_add(t,"% / ");text_add_tenths(t,eco->long_rate[0]);text_add(t,"%"); }
    if (n==3) { text_add(t,"Makes $");text_add_int(t,eco->made[0]);text_add(t," a year"); }
    if (n==4) { text_add(t,"Machines worth $");text_add_int(t,eco->machines[0]); }
}
void gui_econ_numbers(struct county* county,int y) {
    struct economy *eco=&county->bank.eco;
    char t[80];
    int n;
    for (n=0;n<ECONLINES;n++) { econ_line(t,eco,n);gfx_draw_raw(UILEFT,y+n*14,t,n==2&&eco->flipped[0]?RED:WHITE); }
}

void gui_econ(struct county* county,int view) {
    int n;
    if (!gfx_ready()) { return; }
    ui_screen("Economy",GOLD);
    for (n=0;n<ECONOPTIONS;n++) { ui_button(UITOP,n,econ_labels[n],NULL,view==n); }
    gui_econ_view(county,view);
    gui_econ_numbers(county,UITOP+ECONOPTIONS*UIROW+8);
}

/* the Economy, from More at the farmhouse. You stay until you pick Back */
void economy_menu(struct game* game,int* ans) {
    struct county *county=&game->market->county;
    char prompt[300],t[80];
    int n;
    say("\n=== ");say("Economy");say(" ===\n");
    for (n=0;n<ECONLINES;n++) { econ_line(t,&county->bank.eco,n);print_text(t);print_text("\n"); }
    options_prompt(prompt,econ_labels,ECONOPTIONS);
    gui_econ(county,econ_view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans<1||*ans>ECONOPTIONS) { feedback_update("Num too large.\n"); }
        else {
            econ_view=*ans-1;
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_econ(county,econ_view);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

#endif
