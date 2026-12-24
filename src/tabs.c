#ifndef TABS
#define TABS

#include "map.c"

/* The tabs: bank, stocks, workers, shipping, charts, farms and history */

/* ═══ the Bank tab ══════════════════════════════════════════════════════ */

/*
The Bank screens: where the town's money is and what it's doing. The Town menu has a Bank button, and so do the tabs.
- MV = PQ: two boxes with the same area, everything the town spent. One is the money times how many times it got
  spent, the other is prices times how much got bought.
- Money Supply: M0, M1, M2 and M3 every year, and how fast the money went around.
- Inflation: the Phillips curve. A dot for every year at how much prices went up and how many people were drifting.
- Interest: what everybody wanted to borrow and what the bank would lend at a dozen rates. The rate is where they cross.
- Prices: prices in town and back east since you showed up.
- Ledger: where every cent that came into town or left it went this year.
Exchange goes to the Exchange screen, for shares and futures.
*/

#define BANKVIEWS 6
#define BANKMONEY 1
#define BANKSUPPLY 2
#define BANKINFLATION 3
#define BANKINTEREST 4
#define BANKPRICES 5
#define BANKLEDGER 6
#define BANKOPTIONS (BANKVIEWS+1)

const char* bank_labels[BANKOPTIONS]={ "Back","MV = PQ","Money Supply","Inflation","Interest","Prices","Ledger" };

/* "+3.1%" for 31 tenths of a percent */
void text_add_change(char* text,int tenths) {
    if (tenths>=0) { text_add(text,"+"); }
    text_add_tenths(text,tenths);text_add(text,"%");
}

/* "1.04" for a price level of 1040 */
void text_add_level(char* text,int level) {
    text_add_int(text,level/1000);text_add(text,".");
    if (level%1000<100) { text_add(text,"0"); }
    text_add_int(text,(level%1000)/10);
}

/* "$1234" for cents */
void text_add_cents(char* text,int cents) {
    if (cents<0) { text_add(text,"-");cents=-cents; }
    text_add(text,"$");text_add_int(text,cents/100);
}

/* "Money $512 x Velocity 2.9 = Spending $1484" */
void money_line(char* text,struct bank* bank) {
    text[0]='\0';
    text_add(text,tr("Money"));text_add(text," ");text_add_cents(text,bank->start_money);
    text_add(text," x ");text_add(text,tr("Velocity"));text_add(text," ");text_add_tenths(text,bank->velocity/10);
    text_add(text," = ");text_add(text,tr("Spending"));text_add(text," ");text_add_cents(text,bank->spending);
}

/* "Spending $1484 = Prices 1.04 x Output $1427" */
void output_line(char* text,struct bank* bank) {
    text[0]='\0';
    text_add(text,tr("Spending"));text_add(text," ");text_add_cents(text,bank->spending);
    text_add(text," = ");text_add(text,tr("Prices"));text_add(text," ");text_add_level(text,bank->level);
    text_add(text," x ");text_add(text,tr("Output"));text_add(text," $");text_add_int(text,bank->output);
}

/* "Interest rate 6.5%. Deposits pay 1.3%. After inflation 4.5%" */
void rate_line(char* text,struct bank* bank) {
    text[0]='\0';
    text_add(text,tr("Interest rate"));text_add(text," ");text_add_tenths(text,bank->rate);text_add(text,"%. ");
    text_add(text,tr("Deposits pay"));text_add(text," ");text_add_tenths(text,bank->deposit_rate);text_add(text,"%. ");
    text_add(text,tr("After inflation"));text_add(text," ");text_add_tenths(text,bank->rate-bank->expected);text_add(text,"%");
}

/* "Prices +3.1% this year. Everybody expects +2.0% next year. Drifters 4.5%" */
void inflation_line(char* text,struct bank* bank) {
    text[0]='\0';
    text_add(text,tr("Prices"));text_add(text," ");text_add_change(text,bank->inflation);text_add(text," ");text_add(text,tr("this year"));
    text_add(text,". ");text_add(text,tr("Everybody expects"));text_add(text," ");text_add_change(text,bank->expected);
    text_add(text," ");text_add(text,tr("next year"));text_add(text,". ");text_add(text,tr("Drifters"));text_add(text," ");
    text_add_tenths(text,bank->past_drifters[0]);text_add(text,"%");
}

/* prices going up while more people drift: a supply shock, or the money's going up faster than everything else */
int stagflation(struct bank* bank) {
    return bank->past_count>=2&&bank->inflation>=30&&bank->past_drifters[0]>bank->past_drifters[1]+5;
}

/* ─── terminal ──────────────────────────────────────────────────── */

void print_bank_line(char* text) {
    print_text(text);say("\n");
}

const char* mvpq_about="The equation of exchange. M is the money supply when the year started and V is its velocity, how many times each dollar got spent. P is the price level and Q is real output bought. M x V and P x Q both equal nominal spending, so the boxes always have the same area.";

void print_money(struct bank* bank) {
    char text[200];
    say("\nMV = PQ\n");
    money_line(text,bank);print_bank_line(text);
    output_line(text,bank);print_bank_line(text);
    say(tr(mvpq_about));say("\n");
}

/* what the money got spent like this year, start being what it was when the year started. "M1 $904 got spent 2.6 times" */
void velocity_text(char* text,const char* name,int start,int spending) {
    text_add(text,name);text_add(text," $");text_add_int(text,start);text_add(text," ");text_add(text,tr("got spent"));
    text_add(text," ");text_add_tenths(text,(start>0)?spending/100*10/start:0);text_add(text," ");text_add(text,tr("times"));
}

/* the M's this year started with. The oldest year started with about what it ended with */
int m_start(const int* past,int count) {
    return past[(count>1)?1:0];
}

/* "Coins in pockets $210, checking $380, savings $600, certificates $90. Coins in the vault $260" */
void kinds_line(char* text,struct bank* bank) {
    text[0]='\0';
    text_add(text,tr("Coins in pockets"));text_add(text," ");text_add_cents(text,bank->coins);
    text_add(text,", ");text_add(text,tr("checking"));text_add(text," ");text_add_cents(text,bank->checking);
    text_add(text,", ");text_add(text,tr("savings"));text_add(text," ");text_add_cents(text,bank->savings);
    text_add(text,", ");text_add(text,tr("certificates"));text_add(text," ");text_add_cents(text,bank->certificates);
    text_add(text,". ");text_add(text,tr("Coins in the vault"));text_add(text," ");text_add_cents(text,bank->vault);
}

/* "Spending $2310: M1 $904 got spent 2.6 times, M2 $1270 got spent 1.8 times, M3 $1443 got spent 1.6 times" */
void spent_line(char* text,struct bank* bank) {
    int count=bank->past_count;
    text[0]='\0';
    text_add(text,tr("Spending"));text_add(text," ");text_add_cents(text,bank->spending);text_add(text,": ");
    velocity_text(text,"M1",m_start(bank->past_m1,count),bank->spending);text_add(text,", ");
    velocity_text(text,"M2",m_start(bank->past_m2,count),bank->spending);text_add(text,", ");
    velocity_text(text,"M3",bank->start_money/100,bank->spending);
}

const char* kinds_about="M0 is all the coins, in pockets and in the bank's vault. M1 is coins in pockets and checking. M2 adds savings and M3 adds certificates. A loan puts new money in checking without new coins, so M3 is bigger than M0.";

void print_supply(struct bank* bank) {
    char text[300];
    int n;
    say("\nThe money supply, a row for every year\n");
    print_column("Year",6);print_column("M0",8);print_column("M1",8);print_column("M2",8);print_column("M3",8);say("Velocity\n");
    for (n=bank->past_count-1;n>=0;n--) {
        text[0]='\0';text_add_int(text,bank->past_year[n]);print_raw_column(text,6);
        text[0]='\0';text_add(text,"$");text_add_int(text,bank->past_m0[n]);print_raw_column(text,8);
        text[0]='\0';text_add(text,"$");text_add_int(text,bank->past_m1[n]);print_raw_column(text,8);
        text[0]='\0';text_add(text,"$");text_add_int(text,bank->past_m2[n]);print_raw_column(text,8);
        text[0]='\0';text_add(text,"$");text_add_int(text,bank->past_money[n]);print_raw_column(text,8);
        text[0]='\0';text_add_tenths(text,bank->past_velocity[n]/10);print_bank_line(text);
    }
    kinds_line(text,bank);print_bank_line(text);
    spent_line(text,bank);print_bank_line(text);
    say(tr(kinds_about));say("\n");
}

void print_inflation(struct bank* bank) {
    char text[200];
    int n;
    say("\nThe Phillips curve, a row for every year\n");
    print_column("Year",6);print_column("Prices",10);print_column("Drifters",10);say("Interest\n");
    for (n=bank->past_count-1;n>=0;n--) {
        text[0]='\0';text_add_int(text,bank->past_year[n]);print_raw_column(text,6);
        text[0]='\0';text_add_change(text,bank->past_inflation[n]);print_raw_column(text,10);
        text[0]='\0';text_add_tenths(text,bank->past_drifters[n]);text_add(text,"%");print_raw_column(text,10);
        text[0]='\0';text_add_tenths(text,bank->past_rate[n]);text_add(text,"%");print_bank_line(text);
    }
    inflation_line(text,bank);print_bank_line(text);
    if (stagflation(bank)) { say("Stagflation! Prices are going up and so is the number of drifters.\n"); }
}

/* what it lent, what it's owed and how often it failed */
void loans_line(char* text,struct bank* bank) {
    text[0]='\0';text_add(text,tr("Lent this year"));text_add(text," ");text_add_cents(text,bank->new_loans);
    text_add(text,". ");text_add(text,tr("Owed to the bank"));text_add(text," ");text_add_cents(text,bank->loans);
    text_add(text,". ");text_add(text,tr("Bank failures"));text_add(text,": ");text_add_int(text,bank->failures);
}

void print_interest(struct bank* bank) {
    char text[200];
    int n;
    say("\nLoans: what everybody would borrow and what the bank would lend at every rate\n");
    print_column("Rate",8);print_column("Demand",10);say("Supply\n");
    for (n=0;n<RATEPOINTS;n++) {
        text[0]='\0';text_add_tenths(text,rate_points[n]);text_add(text,"%");print_raw_column(text,8);
        text[0]='\0';text_add_cents(text,bank->curve_want[n]);print_raw_column(text,10);
        text[0]='\0';text_add_cents(text,bank->curve_offer[n]);print_bank_line(text);
    }
    rate_line(text,bank);print_bank_line(text);
    loans_line(text,bank);
    print_bank_line(text);
}

const char* prices_about="Prices is what the money in town can pay for: the money times how fast it gets spent, over how much the town makes. Every good's normal price goes up and down with it.";

void print_prices(struct bank* bank) {
    char text[200];
    int n;
    say("\nTown and back east prices, 1.00 is what they were at the start\n");
    print_column("Year",6);print_column("Town",8);say("Back east\n");
    for (n=bank->past_count-1;n>=0;n--) {
        text[0]='\0';text_add_int(text,bank->past_year[n]);print_raw_column(text,6);
        text[0]='\0';text_add_level(text,bank->past_level[n]);print_raw_column(text,8);
        text[0]='\0';text_add_level(text,bank->past_world[n]);print_bank_line(text);
    }
    say(prices_about);say("\n");
}

void print_ledger(struct bank* bank) {
    char text[200];
    int n;
    say("\nWhere every cent came from and went this year\n");
    print_column("Money last year",26);text[0]='\0';text_add_cents(text,bank->start_money);print_bank_line(text);
    for (n=0;n<LEDGERLINES;n++) {
        if (bank->ledger[n]==0) { continue; }
        print_column(ledger_names[n],26);
        text[0]='\0';if (bank->ledger[n]>0) { text_add(text,"+"); }
        text_add_cents(text,bank->ledger[n]);print_bank_line(text);
    }
    print_column("Money now",26);text[0]='\0';text_add_cents(text,bank->money);print_bank_line(text);
}

void print_bank_view(struct bank* bank,int view) {
    switch (view) {
        case BANKMONEY: { print_money(bank);break; }
        case BANKSUPPLY: { print_supply(bank);break; }
        case BANKINFLATION: { print_inflation(bank);break; }
        case BANKINTEREST: { print_interest(bank);break; }
        case BANKPRICES: { print_prices(bank);break; }
        default: { print_ledger(bank);break; }
    }
}

/* ─── GUI ───────────────────────────────────────────────────────── */

/* a box drawn with dots */
void dotted_rect(int left_x,int top_y,int width,int height,unsigned int color) {
    int n;
    for (n=0;n<width;n+=3) { gfx_put_pixel(left_x+n,top_y,color);gfx_put_pixel(left_x+n,top_y+height-1,color); }
    for (n=0;n<height;n+=3) { gfx_put_pixel(left_x,top_y+n,color);gfx_put_pixel(left_x+width-1,top_y+n,color); }
}

/* one MV = PQ box sitting on the bottom: as wide as dollars and as tall as times or prices, which are both thousandths.
The number under it, the one beside it and what it all came to in the middle */
void mvpq_box(int left_x,int width,int height,unsigned int color,const char* across,const char* up,int up_x,unsigned int up_color,const char* area) {
    int bottom=GRAPHTOP+GRAPHH-1,top_y=bottom-height+1;
    gfx_rect_hatch(left_x,top_y,width,height,color,4);
    gfx_rect(left_x,top_y,width,height,color);
    gfx_draw_raw(left_x,bottom+5,across,color);
    gfx_draw_raw(up_x,top_y+height/2-4,up,up_color);
    if (width>8*(int)my_strlen(area)+4&&height>14) { gfx_draw_raw(left_x+(width-8*(int)my_strlen(area))/2,top_y+height/2-4,area,WHITE); }
    else { gfx_draw_raw(left_x,top_y-12,area,WHITE); }
}

/* MV = PQ as two boxes with the same area, what the town spent. The left box is the money across and velocity up,
the right one is output across and prices up. The dotted boxes are the oldest year */
int gui_bank_money(struct bank* bank) {
    int old=bank->past_count-1,money,velocity,output,level,old_money,old_velocity,old_output,old_level;
    int widest,tallest,across,up,right_x,y,x,width,height;
    char across_text[60],up_text[160],area[60];

    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"MV = PQ: both boxes are what the town spent",WHITE);
    if (old<0) { return graph_note(GRAPHTOP+10,"The bank's first year isn't over yet.",GRAY); }
    money=bank->start_money/100;velocity=bank->velocity*10;output=bank->output;level=bank->level;
    old_velocity=bigger(bank->past_velocity[old]*10,1);old_output=bank->past_output[old];old_level=bank->past_level[old];
    old_money=part_of(part_of(old_output,old_level,LEVELONE),1000,old_velocity);
    /* dollars across and thousandths up go the same number of pixels in both boxes, so the same area is the same spending */
    across=GRAPHW-130;up=GRAPHH-40;
    widest=bigger(bigger(money,old_money)+bigger(output,old_output),1);
    tallest=bigger(bigger(bigger(velocity,old_velocity),bigger(level,old_level)),1);
    right_x=GRAPHLEFT+48+part_of(bigger(money,old_money),across,widest)+40;

    width=part_of(old_money,across,widest);height=part_of(old_velocity,up,tallest);
    dotted_rect(GRAPHLEFT+48,GRAPHTOP+GRAPHH-height,bigger(width,1),bigger(height,1),GRAY);
    width=part_of(old_output,across,widest);height=part_of(old_level,up,tallest);
    dotted_rect(right_x,GRAPHTOP+GRAPHH-height,bigger(width,1),bigger(height,1),GRAY);

    area[0]='\0';text_add_cents(area,bank->spending);
    across_text[0]='\0';text_add(across_text,"M $");text_add_int(across_text,money);
    up_text[0]='\0';text_add(up_text,"V ");text_add_tenths(up_text,velocity/100);
    width=bigger(part_of(money,across,widest),2);height=bigger(part_of(velocity,up,tallest),2);
    mvpq_box(GRAPHLEFT+48,width,height,GREEN,across_text,up_text,GRAPHLEFT,YELLOW,area);
    x=GRAPHLEFT+48+width+(right_x-GRAPHLEFT-48-width)/2-4;
    y=height;
    across_text[0]='\0';text_add(across_text,"Q $");text_add_int(across_text,output);
    up_text[0]='\0';text_add(up_text,"P ");text_add_level(up_text,level);
    width=bigger(part_of(output,across,widest),2);height=bigger(part_of(level,up,tallest),2);
    mvpq_box(right_x,width,height,CYAN,across_text,up_text,right_x+width+6,RED,area);
    /* the = halfway up the shorter box */
    gfx_draw_raw(x,GRAPHTOP+GRAPHH-smaller(y,height)/2-4,"=",WHITE);

    y=GRAPHTOP+GRAPHH+20;
    x=legend_item(GRAPHLEFT,y,GREEN,"M Money");
    x=legend_item(x,y,YELLOW,"V Velocity");
    x=legend_item(x,y,RED,"P Prices");
    x=legend_item(x,y,CYAN,"Q Output");
    area[0]='\0';text_add_int(area,bank->past_year[old]);
    dotted_rect(x,y,9,9,GRAY);gfx_draw_raw(x+12,y,area,GRAY);
    y+=16;
    money_line(up_text,bank);gfx_draw_raw(GRAPHLEFT,y,up_text,WHITE);y+=12;
    output_line(up_text,bank);gfx_draw_raw(GRAPHLEFT,y,up_text,WHITE);y+=16;
    return graph_note(y,mvpq_about,GRAY);
}

/* M1, M2 and M3 piled up in a bar for every year, M0 as a line, and velocity as a line that goes by the numbers on the right */
int gui_bank_supply(struct bank* bank) {
    int values[2*MONEYYEARS];
    int n,i,count=bank->past_count,low,high,tick,steps,v_tick,v_top=1,x,y,last_x=0,last_y=0,bar_w,m1_y,m2_y,m3_y,bottom;
    char text[300];

    for (i=0;i<count;i++) {
        n=count-1-i;
        values[i]=bank->past_money[n];
        values[count+i]=bank->past_m0[n];
        v_top=bigger(v_top,bank->past_velocity[n]/10);
    }
    graph_range(values,count*2,&low,&high,&tick);
    gui_graph_frame(low,high,tick,"The money supply and its velocity","$",(count>0)?bank->past_year[count-1]:0,count);
    /* velocity goes by its own numbers on the right, a nice step for every line across */
    steps=bigger((high-low)/bigger(tick,1),1);
    v_tick=nice_step((v_top+steps-1)/steps);
    for (n=0;n<=steps;n++) {
        y=graph_y(low+n*tick,low,high);
        gfx_hline(GRAPHLEFT+GRAPHW-1,GRAPHLEFT+GRAPHW+4,y,ORANGE);
        text[0]='\0';
        if (v_tick%10==0) { text_add_int(text,n*v_tick/10); } else { text_add_tenths(text,n*v_tick); }
        gfx_draw_raw(GRAPHLEFT+GRAPHW+6,y-4,text,ORANGE);
    }
    bottom=GRAPHTOP+GRAPHH-1;
    bar_w=keep_between((GRAPHW-1)/bigger(count,1)-3,2,12);
    for (i=0;i<count;i++) {
        n=count-1-i;
        x=graph_x(i,count)-bar_w/2;
        if (i==0) { x=graph_x(i,count); }
        if (i==count-1&&count>1) { x=graph_x(i,count)-bar_w+1; }
        m1_y=graph_y(bank->past_m1[n],low,high);m2_y=graph_y(bank->past_m2[n],low,high);m3_y=graph_y(bank->past_money[n],low,high);
        gfx_rect_fill(x,m1_y,bar_w,bottom-m1_y+1,GREEN);
        gfx_rect_fill(x,m2_y,bar_w,m1_y-m2_y,CYAN);
        gfx_rect_fill(x,m3_y,bar_w,m2_y-m3_y,MAGENTA);
    }
    for (i=0;i<count;i++) {
        n=count-1-i;
        x=graph_x(i,count);y=graph_y(bank->past_m0[n],low,high);
        if (i>0) { gfx_line(last_x,last_y,x,y,GOLD); }
        gfx_rect_fill(x-2,y-2,5,5,GOLD);
        last_x=x;last_y=y;
    }
    for (i=0;i<count;i++) {
        n=count-1-i;
        x=graph_x(i,count);
        y=bottom-part_of(keep_between(bank->past_velocity[n]/10,0,v_tick*steps),GRAPHH-1,bigger(v_tick*steps,1));
        if (i>0) { gfx_line(last_x,last_y,x,y,ORANGE); }
        gfx_rect_fill(x-1,y-1,3,3,ORANGE);
        last_x=x;last_y=y;
    }
    y=GRAPHTOP+GRAPHH+20;
    x=legend_item(GRAPHLEFT,y,GOLD,"M0");
    x=legend_item(x,y,GREEN,"M1");
    x=legend_item(x,y,CYAN,"M2");
    x=legend_item(x,y,MAGENTA,"M3");
    legend_item(x,y,ORANGE,"Velocity, on the right");
    y+=16;
    if (count>0) {
        kinds_line(text,bank);y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
        spent_line(text,bank);y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    }
    return graph_note(y,kinds_about,GRAY);
}

/* the Phillips curve: a dot for every year at how many people were drifting and how much prices went up, joined up in order */
int gui_bank_inflation(struct bank* bank) {
    int n,x,y,last_x=0,last_y=0,low,high,tick,x_low,x_high,x_tick,lowest=0,highest=10,fewest=1000,most=0,at_x,at_y,old_x=-99,old_y=-99;
    char text[200];
    unsigned int color;

    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"The Phillips curve: a dot for every year",WHITE);
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,GRAPHH,WHITE);
    if (bank->past_count==0) { return graph_note(GRAPHTOP+GRAPHH+20,"The dots show up after the first harvest.",GRAY); }
    for (n=0;n<bank->past_count;n++) {
        lowest=smaller(lowest,(bank->past_inflation[n]<0)?(bank->past_inflation[n]-9)/10:0);
        highest=bigger(highest,(bank->past_inflation[n]+9)/10);
        fewest=smaller(fewest,bank->past_drifters[n]/10);
        most=bigger(most,(bank->past_drifters[n]+9)/10);
    }
    nice_range(lowest,highest,&low,&high,&tick);
    axis_labels(low,high,tick,"%");
    nice_range(fewest,bigger(most,fewest+4),&x_low,&x_high,&x_tick);
    bottom_labels(x_low,x_high,"%","");
    y=graph_y(0,low,high);
    gfx_hline(GRAPHLEFT,GRAPHLEFT+GRAPHW-1,y,GRAY);
    for (n=bank->past_count-1;n>=0;n--) {
        x=scatter_x(bank->past_drifters[n],x_low*10,x_high*10);
        y=graph_y(keep_between(bank->past_inflation[n],low*10,high*10),low*10,high*10);
        color=(n==0)?WHITE:YELLOW;
        if (n<bank->past_count-1) { gfx_line(last_x,last_y,x,y,GRAY); }
        gfx_rect_fill(x-2,y-2,(n==0)?6:5,(n==0)?6:5,color);
        if (n==0||n==bank->past_count-1) {
            text[0]='\0';text_add_int(text,bank->past_year[n]);
            at_x=smaller(x+5,GRAPHLEFT+GRAPHW-34);at_y=n?smaller(y+6,GRAPHTOP+GRAPHH-10):bigger(y-12,GRAPHTOP+2);
            if (abs_val(at_x-old_x)<34&&abs_val(at_y-old_y)<10) { at_x=old_x>GRAPHLEFT+40?old_x-36:old_x+36; }
            gfx_draw_raw(at_x,at_y,text,color);old_x=at_x;old_y=at_y;
        }
        last_x=x;last_y=y;
    }
    y=GRAPHTOP+GRAPHH+20;
    y=graph_note(y,"X axis: unemployment rate (drifters). Y axis: inflation rate.",GRAY)+4;
    inflation_line(text,bank);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    if (stagflation(bank)) { y=graph_note(y,"Stagflation! Prices are going up and so is the number of drifters.",RED)+4; }
    return graph_note(y,"Inflation above expectations lowers real wages, so businesses hire and unemployment falls. Once expectations catch up, the short-run Phillips curve shifts and unemployment goes back to its natural rate.",GRAY);
}

/* what everybody would borrow and what the bank would lend at every rate, the rate it ended up at, and past years */
int gui_bank_interest(struct bank* bank) {
    int dollars[RATEPOINTS],rates[RATEPOINTS];
    int n,x,y,last_x=0,last_y=0,most=1,top=250,tick,top_pct,pct_tick;
    char text[200];

    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"Loans: supply and demand at every interest rate",WHITE);
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,GRAPHH,WHITE);
    for (n=0;n<RATEPOINTS;n++) {
        dollars[n]=bank->curve_want[n]/100;rates[n]=rate_points[n];
        most=bigger(most,smaller(dollars[n],bank->curve_offer[n]/100*2));
        most=bigger(most,bank->curve_offer[n]/100);
    }
    for (n=0;n<bank->past_count;n++) {
        most=bigger(most,bank->past_loans[n]);
        top=bigger(top,bank->past_rate[n]);
    }
    tick=nice_step((most+3)/4);
    most=tick*4;
    bottom_labels(0,most,"$","lent");
    pct_tick=nice_step((top/10+4)/5);
    top_pct=(top/10+pct_tick-1)/pct_tick*pct_tick;
    axis_labels(0,top_pct,pct_tick,"%");
    top=top_pct*10;
    for (n=0;n<RATEPOINTS;n++) {
        x=scatter_x(dollars[n],0,most);y=graph_y(rates[n],0,top);
        if (n>0) { gfx_line(last_x,last_y,x,y,CYAN); }
        gfx_rect_fill(x-1,y-1,3,3,CYAN);
        last_x=x;last_y=y;
    }
    for (n=0;n<RATEPOINTS;n++) {
        x=scatter_x(bank->curve_offer[n]/100,0,most);y=graph_y(rates[n],0,top);
        if (n>0) { gfx_line(last_x,last_y,x,y,ORANGE); }
        gfx_rect_fill(x-1,y-1,3,3,ORANGE);
        last_x=x;last_y=y;
    }
    for (n=bank->past_count-1;n>=0;n--) {
        x=scatter_x(bank->past_loans[n],0,most);y=graph_y(bank->past_rate[n],0,top);
        gfx_rect_fill(x-2,y-2,5,5,(n==0)?WHITE:YELLOW);
    }
    if (bank->past_count>0) {
        text[0]='\0';text_add_tenths(text,bank->rate);text_add(text,"%");
        gfx_draw_raw(scatter_x(bank->past_loans[0],0,most)+6,bigger(graph_y(bank->past_rate[0],0,top)-10,GRAPHTOP+2),text,WHITE);
    }
    y=GRAPHTOP+GRAPHH+20;
    x=legend_item(GRAPHLEFT,y,CYAN,"Demand");
    x=legend_item(x,y,ORANGE,"Supply");
    x=legend_item(x,y,YELLOW,"Past years");
    legend_item(x,y,WHITE,"This year");
    y+=16;
    rate_line(text,bank);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    loans_line(text,bank);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    return graph_note(y,"People borrow more when their job pays well and when the rate is low next to how fast prices are going up.",GRAY);
}

/* prices in town and back east, with 1800 as 100 */
int gui_bank_prices(struct bank* bank) {
    int values[2*MONEYYEARS];
    unsigned int colors[2];
    int n,i,count=bank->past_count,y=GRAPHTOP+GRAPHH+20,x;

    colors[0]=RED;colors[1]=ORANGE;
    for (i=0;i<count;i++) {
        n=count-1-i;
        values[i]=bank->past_level[n]/10;
        values[count+i]=bank->past_world[n]/10;
    }
    gui_line_graph(values,2,count,colors,"Prices in town and back east. They started at 100","",(count>0)?bank->past_year[count-1]:0);
    x=legend_item(GRAPHLEFT,y,RED,"Town");
    legend_item(x,y,ORANGE,"Back east");
    y=graph_note(y+16,prices_about,GRAY);
    return graph_note(y+4,"Merchants come from back east. When prices here are higher, people buy from back east and money leaves town until prices come back down.",GRAY);
}

/* where every cent went this year */
int gui_bank_ledger(struct bank* bank) {
    char text[40];
    int n,x,y=GRAPHTOP,most=1,top=GRAPHTOP+TABLEROW+4;
    for (n=0;n<LEDGERLINES;n++) { most=bigger(most,abs_val(bank->ledger[n])); }
    gfx_draw_string(TABLEX,GRAPHTOP-15,"Where every cent came from and went this year",WHITE);
    gfx_draw_string(TABLEX,y,"Money last year",WHITE);
    text[0]='\0';text_add_cents(text,bank->start_money);gfx_draw_raw(TABLEX+260,y,text,WHITE);
    y+=TABLEROW+4;
    for (n=0;n<LEDGERLINES;n++) {
        gfx_draw_string(TABLEX+8,y,ledger_names[n],(bank->ledger[n]==0)?GRAY:WHITE);
        text[0]='\0';if (bank->ledger[n]>0) { text_add(text,"+"); }
        text_add_cents(text,bank->ledger[n]);
        gfx_draw_raw(TABLEX+260,y,text,(bank->ledger[n]>0)?GREEN:((bank->ledger[n]<0)?RED:GRAY));
        x=part_of(abs_val(bank->ledger[n]),66,most);
        gfx_rect_fill(bank->ledger[n]>0?700:700-x,y,x,9,bank->ledger[n]>0?GREEN:RED);
        y+=TABLEROW;
    }
    gfx_vline(700,top,y-2,WHITE);
    y+=4;
    gfx_draw_string(TABLEX,y,"Money now",WHITE);
    text[0]='\0';text_add_cents(text,bank->money);gfx_draw_raw(TABLEX+260,y,text,YELLOW);
    y+=TABLEROW*2;
    gfx_draw_string(TABLEX,y,"Owed to the bank",WHITE);
    text[0]='\0';text_add_cents(text,bank->loans);gfx_draw_raw(TABLEX+260,y,text,WHITE);y+=TABLEROW;
    gfx_draw_string(TABLEX,y,"The bank's own money",WHITE);
    text[0]='\0';text_add_cents(text,bank->capital);gfx_draw_raw(TABLEX+260,y,text,(bank->capital<0)?RED:WHITE);y+=TABLEROW+8;
    return gfx_draw_wrapped(TABLEX,y,61,"A new loan is brand new money. Paying one back makes it go away. Money only comes into town or leaves it on these lines.",GRAY);
}

void gui_bank_view(struct county* county,int view) {
    struct bank *bank=&county->bank;
    switch (view) {
        case BANKMONEY: { gui_bank_money(bank);break; }
        case BANKSUPPLY: { gui_bank_supply(bank);break; }
        case BANKINFLATION: { gui_bank_inflation(bank);break; }
        case BANKINTEREST: { gui_bank_interest(bank);break; }
        case BANKPRICES: { gui_bank_prices(bank);break; }
        default: { gui_bank_ledger(bank);break; }
    }
}

/* ─── the Bank screen ───────────────────────────────────────────── */

/* "Golden Sheaf Savings is Careful. Keeps a lot in the vault and lends out less." */
void bank_line(char* text,struct county* county) {
    text[0]='\0';
    text_add(text,bank_name(county));text_add(text," ");text_add(text,tr("is"));text_add(text," ");text_add(text,tr(bank_way_of(county)->name));
    text_add(text,". ");text_add(text,tr(bank_way_of(county)->about));
}

/* which bank it is, under the buttons */
void gui_bank_name(struct county* county,int y) {
    char text[200];
    y=gfx_draw_wrapped(UILEFT,y,UIBUTTONW/8,bank_name(county),GOLD);
    text[0]='\0';
    text_add(text,tr(bank_way_of(county)->name));text_add(text,". ");text_add(text,tr(bank_way_of(county)->about));
    gfx_draw_wrapped(UILEFT,y+4,UIBUTTONW/8,text,GRAY);
}

void gui_bank(struct county* county,int view) {
    int n;
    if (!gfx_ready()) { return; }
    ui_screen("Bank",GOLD);
    for (n=0;n<BANKOPTIONS;n++) { ui_button(UITOP,n,bank_labels[n],NULL,view==n); }
    gui_bank_view(county,view);
    gui_bank_name(county,UITOP+BANKOPTIONS*UIROW+8);
    ui_hint("Every number here comes from everybody in town buying, selling, borrowing and paying back.");
}

/* the Bank, from the Town menu. You stay until you pick Back */
void bank_menu(struct game* game,int* ans) {
    struct county *county=&game->market->county;
    char prompt[300];
    int view=BANKMONEY;

    say("\n=== ");say("Bank");say(" ===\n");
    bank_line(prompt,county);print_text(prompt);say("\n");
    print_bank_view(&county->bank,view);
    options_prompt(prompt,bank_labels,BANKOPTIONS);
    gui_bank(county,view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans<1||*ans>BANKOPTIONS) {
            feedback_update("That number isn't one of the choices.\n");
        } else {
            view=*ans-1;
            print_bank_view(&county->bank,view);
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_bank(county,view);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

/* ═══ the Exchange ══════════════════════════════════════════════════════ */

/*
The Futures Market, from More at the farmhouse. You stay until you pick Back.
- Goods: a picture of every good to click, its price every year, what people will pay now for next harvest, and buttons
  to buy or sell loads of it ahead.
- Companies: every company on the exchange, what a share costs, what it paid this year and what yours are worth. Click one
  to see its price every year.
The view-only tab shows the same pages without the buttons to trade.
*/

#define EXCHGOODS 1
#define EXCHSHARES 2
#define EXCHBUY 3
#define EXCHBUYMORE 4
#define EXCHSELL 5
#define EXCHSELLMORE 6
#define EXCHCLOSE 7
#define EXCHOPTIONS 8
#define EXCHNAMELEN 25
#define STOCKCODE 200   /* clicking a company */

const char* exch_labels[EXCHOPTIONS]={ "Back","Goods","Companies","Buy 1","Buy 10","Sell 1","Sell 10","Close this trade" };
const char* stock_labels[EXCHOPTIONS]={ "Back","Goods","Companies","Buy 10 shares","Buy 50 shares","Sell 10 shares","Sell 50 shares","Sell all of these" };

const char* shares_about="A share is worth what it pays over what the bank pays, and more for a company that's growing. People pay more than that after a few good years, until the bubble pops. A bank panic knocks every share down, and a bank that fails takes its shares with it. The broker in town takes 2%.";

/* "$12.34" from cents */
void text_add_price(char* text,int cents) {
    if (cents<0) { text_add(text,"-");cents=-cents; }
    text_add(text,"$");text_add_int(text,cents/100);text_add(text,".");
    if (cents%100<10) { text_add(text,"0"); }
    text_add_int(text,cents%100);
}

/* the company Next Company would go to after this one, on the exchange */
void next_stock() {
    int n;
    for (n=1;n<=STOCKCOUNT;n++) {
        if (exchange.open[(exchange.pick_stock+n)%STOCKCOUNT]) { exchange.pick_stock=(exchange.pick_stock+n)%STOCKCOUNT;return; }
    }
}

/* "Railroad: The Great Lakes Line. It paid $0.80 a share, 6.1% of the price. People are paying 23% more than it's worth" */
void stock_line(char* text,struct game* game,int stock) {
    char name[60];
    int yield=exchange.dividend[stock]*1000/bigger(exchange.price[stock],1);
    stock_name(name,game,stock);
    text[0]='\0';
    text_add(text,tr(stock_table[stock].kind));text_add(text,": ");text_add(text,name);text_add(text,text[my_strlen(text)-1]=='.'?" ":". ");
    text_add(text,tr("It paid"));text_add(text," ");text_add_price(text,exchange.dividend[stock]);text_add(text," ");
    text_add(text,tr("a share, which is"));text_add(text," ");text_add_tenths(text,yield);text_add(text,"% ");
    text_add(text,tr("of the price."));text_add(text," ");
    if (stock_mood(stock)>=10) {
        text_add(text,tr("People are paying"));text_add(text," ");text_add_int(text,stock_mood(stock));text_add(text,"% ");
        text_add(text,tr("more than it's worth."));
    } else if (stock_mood(stock)<=-10) {
        text_add(text,tr("People are paying"));text_add(text," ");text_add_int(text,-stock_mood(stock));text_add(text,"% ");
        text_add(text,tr("less than it's worth."));
    } else {
        text_add(text,tr("People are paying about what it's worth."));
    }
}

/* "Your shares are worth $340. They paid you $42 so far, and futures made $12" */
void exchange_totals(char* text) {
    text[0]='\0';
    text_add(text,tr("Your shares are worth"));text_add(text," $");text_add_int(text,shares_worth());text_add(text,". ");
    text_add(text,tr("Dividends so far"));text_add(text,": $");text_add_int(text,exchange.dividends);text_add(text,". ");
    text_add(text,tr("Futures so far"));text_add(text,": ");text_add(text,(exchange.futures_made<0)?"-$":"$");
    text_add_int(text,abs_val(exchange.futures_made));text_add(text,".");
}

/* "Next harvest: $42 a load. Everybody has heard it'll be a dry year." */
void futures_line(char* text,struct game* game,int good) {
    int price=futures_price(game,good),now=spot_price(game,good);
    text[0]='\0';
    if (!future_open(game,good)) {
        if (now<=0) { text_add(text,"Nobody around here has any ");text_add(text,tr(good_table[good].name));text_add(text," yet, so nobody trades it."); }
        else {
            text_add(text,"The Board of Trade adds ");text_add(text,tr(good_table[good].name));
            text_add(text," in ");text_add_int(text,fut_first[good]);text_add(text,".");
        }
        return;
    }
    text_add(text,"It went for $");text_add_int(text,now);text_add(text," a load this year. ");
    if (game->year<FUTURESYEAR) { text_add(text,"A merchant pays $");text_add_int(text,price);text_add(text," for next harvest's.");return; }
    text_add(text,"For next harvest people pay $");text_add_int(text,price);text_add(text,".");
    if (good_table[good].is_crop&&weather_known(game)) {
        if (game->market->next_weather<=92) { text_add(text," The word is it'll be a bad year for crops."); }
        else if (game->market->next_weather>=108) { text_add(text," The word is it'll be a great year for crops."); }
        else { text_add(text," The word is the weather will be normal."); }
    } else if (good_table[good].is_crop) { text_add(text," Nobody knows the weather yet."); }
}

/* "You bought 10 loads at $42. You've made $30 so far, and put up $105." or what trading it takes */
void position_line(char* text,struct game* game,int good) {
    int spot=find_future(good),price=futures_price(game,good),gain;
    text[0]='\0';
    if (watching||(!future_open(game,good)&&spot<0)) { return; }
    if (spot<0) {
        text_add(text,"You put up $");text_add_int(text,margin_a_load(good,price));text_add(text," a load and get it back at the harvest. ");
        text_add(text,(game->year<FUTURESYEAR)?"":"Buy if you think it'll go for more than that. ");
        text_add(text,"Sell if you think it'll go for less.");
        return;
    }
    gain=future_gain(spot,price);
    text_add(text,(exchange.fut_loads[spot]>0)?"You bought ":"You sold ");text_add_int(text,abs_val(exchange.fut_loads[spot]));
    text_add(text,(abs_val(exchange.fut_loads[spot])==1)?" load at $":" loads at $");text_add_int(text,exchange.fut_price[spot]);
    text_add(text,". Closing now makes ");text_add(text,(gain<0)?"-$":"$");text_add_int(text,abs_val(gain));
    text_add(text,", and you get your $");text_add_int(text,exchange.fut_margin[spot]);text_add(text," margin back. Every $1 the price goes ");
    text_add(text,(exchange.fut_loads[spot]>0)?"up":"down");text_add(text," makes you $");text_add_int(text,abs_val(exchange.fut_loads[spot]));text_add(text,".");
}

/* ─── terminal ──────────────────────────────────────────────────── */

void print_exchange_shares(struct game* game) {
    char text[300],name[60];
    int n;
    say("Company                   Price    Paid   You own  Worth\n");
    for (n=0;n<STOCKCOUNT;n++) {
        if (!exchange.open[n]) { continue; }
        stock_name(name,game,n);
        text[0]='\0';text_add(text,(n==exchange.pick_stock)?"> ":"  ");
        text_add(text,name);
        while (my_strlen(text)<26) { text_add(text," "); }
        text_add_price(text,exchange.price[n]);text_add(text,"  ");
        text_add_price(text,exchange.dividend[n]);text_add(text,"  ");
        text_add_int(text,exchange.owned[n]);text_add(text,"  $");text_add_int(text,exchange.owned[n]*exchange.price[n]/100);
        text_add(text,"\n");print_text(text);
    }
    if (stock_open_count()>0) { stock_line(text,game,exchange.pick_stock);print_text(text);say("\n"); }
    exchange_totals(text);print_text(text);say("\n");
}

void print_exchange_goods(struct game* game) {
    char text[NEWSLEN*3];
    int good,spot;
    for (good=0;good<GOODCOUNT;good++) {
        if (!future_open(game,good)) { continue; }
        spot=find_future(good);
        text[0]='\0';text_add_int(text,ICONCODE+good);text_add(text,(good==exchange.pick_good)?"> ":"  ");
        text_add(text,tr(good_table[good].name));text_add(text,": this year $");text_add_int(text,spot_price(game,good));
        text_add(text,", next harvest $");text_add_int(text,futures_price(game,good));
        if (spot>=0) { text_add(text,(exchange.fut_loads[spot]>0)?", you bought ":", you sold ");text_add_int(text,abs_val(exchange.fut_loads[spot]));text_add(text," at $");text_add_int(text,exchange.fut_price[spot]); }
        text_add(text,"\n");print_text(text);
    }
    if (exchange.pick_good<GOODCOUNT) {
        futures_line(text,game,exchange.pick_good);print_text(text);print_text("\n");
        position_line(text,game,exchange.pick_good);print_text(text);print_text("\n");
    }
    print_text("Type a good's number to pick it.\n");
}

void print_exchange_view(struct game* game,int view) {
    if (view==EXCHSHARES) { print_exchange_shares(game);print_text("Type 200 for the first company, 201 for the next and so on.\n"); }
    else { print_exchange_goods(game); }
}

/* ─── GUI ───────────────────────────────────────────────────────── */

/* which line of the table a company is on */
int stock_row(int stock) {
    int n,row=0;
    for (n=0;n<stock;n++) { row+=exchange.open[n]; }
    return row;
}

int gui_exchange_shares(struct game* game,int y) {
    char text[300],name[60];
    int n;
    unsigned int color;
    gfx_draw_string(TABLEX,y,"Company",GRAY);
    gfx_draw_string(TABLEX+216,y,"Price",GRAY);
    gfx_draw_string(TABLEX+280,y,"Paid",GRAY);
    gfx_draw_string(TABLEX+336,y,"Yours",GRAY);
    gfx_draw_string(TABLEX+392,y,"Worth",GRAY);
    y+=TABLEROW+2;
    for (n=0;n<STOCKCOUNT;n++) {
        if (!exchange.open[n]) { continue; }
        color=(n==exchange.pick_stock)?YELLOW:stock_table[n].color;
        stock_name(name,game,n);
        if (n==exchange.pick_stock) { gfx_draw_raw(TABLEX-10,y,">",YELLOW); }
        name[EXCHNAMELEN]='\0';
        gfx_draw_raw(TABLEX,y,name,color);
        text[0]='\0';text_add_price(text,exchange.price[n]);gfx_draw_raw(TABLEX+216,y,text,color);
        text[0]='\0';text_add_price(text,exchange.dividend[n]);gfx_draw_raw(TABLEX+280,y,text,color);
        text[0]='\0';text_add_int(text,exchange.owned[n]);gfx_draw_raw(TABLEX+336,y,text,(exchange.owned[n]>0)?WHITE:GRAY);
        text[0]='\0';text_add(text,"$");text_add_int(text,exchange.owned[n]*exchange.price[n]/100);
        gfx_draw_raw(TABLEX+392,y,text,(exchange.owned[n]>0)?WHITE:GRAY);
        y+=TABLEROW;
    }
    y+=8;
    if (stock_open_count()>0) {
        stock_line(text,game,exchange.pick_stock);
        y=gfx_draw_wrapped(TABLEX,y,62,text,WHITE)+4;
    }
    exchange_totals(text);
    y=gfx_draw_wrapped(TABLEX,y,62,text,GREEN)+4;
    if (exchange.crash_year>0) {
        text[0]='\0';text_add(text,tr("The last crash was in"));text_add(text," ");text_add_int(text,exchange.crash_year);text_add(text,".");
        y=gfx_draw_wrapped(TABLEX,y,62,text,RED)+4;
    }
    return gfx_draw_wrapped(TABLEX,y,62,tr(shares_about),GRAY);
}

/* a price every year with a line through it, in cents. The last dashed bit goes to what people pay for next year */
#define CHARTYEARS 40
void price_chart(const int* cents,int count,int first_year,int next,unsigned int color,const char* title) {
    char num_buf[16];
    int n,x,y,most=100,tick,top,last_x=0,last_y=0,drawn=0,points=count+((next>0)?1:0),step=(points>25)?10:5;
    for (n=0;n<count;n++) { most=bigger(most,cents[n]); }
    most=bigger(most,next);
    tick=nice_step((most/100+4)/4);top=tick*4*100;
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,title,WHITE);
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,CURVEHIGH,WHITE);
    for (n=0;n<=4;n++) {
        y=graph_y(n*tick*100,0,top);
        for (x=GRAPHLEFT;x<GRAPHLEFT+GRAPHW;x+=4) { gfx_put_pixel(x,y,BLUE); }
        num_buf[0]='$';int_to_str(n*tick,num_buf+1);
        gfx_draw_raw(GRAPHLEFT-8-8*(int)my_strlen(num_buf),y-4,num_buf,WHITE);
    }
    for (n=0;n<points;n++) {
        x=GRAPHLEFT+8+((points>1)?n*(GRAPHW-24)/(points-1):0);
        if ((first_year+n)%step==0) {
            for (y=GRAPHTOP+2;y<GRAPHTOP+CURVEHIGH-1;y+=4) { gfx_put_pixel(x,y,BLUE); }
            if (x<GRAPHLEFT+GRAPHW-30) { int_to_str(first_year+n,num_buf);gfx_draw_raw(x-16,GRAPHTOP+CURVEHIGH+5,num_buf,WHITE); }
        }
        if (n==count) { break; }
        if (cents[n]<=0) { drawn=0;continue; }
        y=graph_y(cents[n],0,top);
        if (drawn) { gfx_line(last_x,last_y,x,y,color); }
        gfx_rect_fill(x-1,y-1,3,3,color);
        last_x=x;last_y=y;drawn=1;
    }
    if (next>0&&drawn) {
        x=GRAPHLEFT+GRAPHW-16;y=graph_y(next,0,top);
        for (n=0;n<=5;n++) { gfx_rect_fill(last_x+(x-last_x)*n/5-1,last_y+(y-last_y)*n/5-1,2,2,WHITE); }
        gfx_rect_fill(x-3,y-3,7,7,GOLD);
        num_buf[0]='$';int_to_str((next+50)/100,num_buf+1);
        gfx_draw_raw(x-4-8*(int)my_strlen(num_buf),(y>GRAPHTOP+16)?y-13:y+8,num_buf,GOLD);
    }
}

/* the trades you have, down the left under the buttons. code picks one, like the pictures do */
void gui_your_trades(struct game* game,int y) {
    char text[80];
    int n,gain,any=0;
    gfx_draw_string(UILEFT,y,"Your trades",GOLD);y+=15;
    for (n=0;n<FUTURES&&y<UIHINTY-30;n++) {
        if (exchange.fut_good[n]==NOGOOD) { continue; }
        any=1;
        gain=future_gain(n,futures_price(game,exchange.fut_good[n]));
        add_hitbox(UILEFT,y-3,UIBUTTONW,13,icon_code(exchange.fut_good[n]));
        draw_icon(exchange.fut_good[n],UILEFT,y-1,1,0);
        text[0]='\0';text_add(text,(exchange.fut_loads[n]>0)?"Bought ":"Sold ");text_add_int(text,abs_val(exchange.fut_loads[n]));
        text_add(text," at $");text_add_int(text,exchange.fut_price[n]);
        gfx_draw_raw(UILEFT+16,y,text,WHITE);
        text[0]='\0';text_add(text,(gain<0)?"-$":"+$");text_add_int(text,abs_val(gain));
        gfx_draw_raw(UILEFT+UIBUTTONW-8*(int)my_strlen(text),y,text,(gain<0)?RED:GREEN);
        y+=14;
    }
    if (!any) { gfx_draw_string(UILEFT,y,"None",GRAY);y+=14; }
    y+=4;
    text[0]='\0';text_add(text,"Margin put up: $");text_add_int(text,margins_held());gfx_draw_raw(UILEFT,y,text,GRAY);y+=13;
    text[0]='\0';text_add(text,"Trades made so far: ");text_add(text,(exchange.futures_made<0)?"-$":"$");text_add_int(text,abs_val(exchange.futures_made));gfx_draw_raw(UILEFT,y,text,GRAY);
}

/* the page for a good: prices, what you can do, and the pictures */
void gui_exchange_goods(struct game* game) {
    int cents[CHARTYEARS],n,y,good=exchange.pick_good,count=0,first=0;
    char text[NEWSLEN*3];
    graph_high=CURVEHIGH;
    if (is_machine(good)) {
        gfx_draw_wrapped(GRAPHLEFT,GRAPHTOP+20,52,"Nobody trades machines ahead. You can buy shares in the companies that make them under Companies.",GRAY);
    } else {
        for (n=CHARTYEARS-1;n>=0;n--) {
            if (count==0&&past_spot(game,good,n)<=0) { continue; }
            if (count==0) { first=game->year-n; }
            cents[count]=past_spot(game,good,n)*100;count++;
        }
        text[0]='\0';text_add(text,tr(good_table[good].name));text_add(text,", dollars a load");
        price_chart(cents,count,first,future_open(game,good)?futures_price(game,good)*100:0,good_table[good].color,text);
        futures_line(text,game,good);
        y=gfx_draw_wrapped(LINKLEFT,GRAPHTOP+CURVEHIGH+18,58,text,future_open(game,good)?GOLD:GRAY);
        position_line(text,game,good);
        gfx_draw_wrapped(LINKLEFT,LINKTOP+2,58,text,WHITE);
    }
    graph_high=GRAPHH;
    gui_icon_grid(&game->market->county,good,icon_code(0),(ui_tab==TABHOME)?1:-1);
    /* a line under the ones you can trade, and a dot on the ones you have */
    for (n=0;n<GOODCOUNT;n++) {
        y=GRIDTOP+(n/GRIDCOLS)*GRIDHIGH;
        if (future_open(game,n)) { gfx_hline(GRIDLEFT+(n%GRIDCOLS)*GRIDWIDE+2,GRIDLEFT+(n%GRIDCOLS)*GRIDWIDE+GRIDWIDE-7,y+GRIDHIGH-4,GREEN); }
        if (find_future(n)>=0) { gfx_rect_fill(GRIDLEFT+(n%GRIDCOLS)*GRIDWIDE+3,y+3,6,6,future_loads(n)>0?GREEN:RED); }
    }
    gfx_draw_raw(LINKLEFT,UIHINTY-14,watching?"Green line: people trade it.":"Green line: you can trade it. Square: you own some.",GRAY);
}

/* the page for the companies: a list to click and the price of the one you picked */
void gui_exchange_companies(struct game* game) {
    int cents[GAMEYEARS],n,y,stock=exchange.pick_stock,count=0,first=0,last=keep_between(game->year-1800,0,GAMEYEARS-1);
    char text[NEWSLEN*3],name[60];
    if (stock_open_count()==0) {
        gfx_draw_wrapped(GRAPHLEFT,GRAPHTOP+20,52,"No company has shares for sale yet. The first ones start after a harvest.",GRAY);
        return;
    }
    for (n=0;n<=last;n++) {
        if (count==0&&exchange.past_price[stock][n]<=0) { continue; }
        if (count==0) { first=1800+n; }
        cents[count]=exchange.past_price[stock][n];count++;
    }
    graph_high=CURVEHIGH;
    stock_name(name,game,stock);
    text[0]='\0';text_add(text,name);text_add(text,", dollars a share");
    price_chart(cents,count,first,0,stock_table[stock].color,text);
    graph_high=GRAPHH;
    y=GRAPHTOP+CURVEHIGH+22;
    for (n=0;n<STOCKCOUNT;n++) {
        if (exchange.open[n]) { add_hitbox(TABLEX-10,y+TABLEROW+2+stock_row(n)*TABLEROW-3,450,TABLEROW,(ui_tab==TABHOME)?STOCKCODE+n:VIEWCODE-10-n); }
    }
    gui_exchange_shares(game,y);
}

void gui_exchange_view(struct game* game,int view) {
    if (view==EXCHSHARES) { gui_exchange_companies(game); } else { gui_exchange_goods(game); }
}

void gui_exchange(struct game* game,int view) {
    static char texts[4][60];
    int n,dollars,stock=exchange.pick_stock,good=exchange.pick_good,shares[4]={ 1,5,1,5 };
    if (!gfx_ready()) { return; }
    ui_screen("Futures Market",GOLD);
    for (n=0;n<EXCHOPTIONS;n++) {
        if (n<EXCHBUY||n==EXCHCLOSE) { ui_button(UITOP,n,(view==EXCHSHARES)?stock_labels[n]:exch_labels[n],NULL,view==n);continue; }
        copy_string(texts[n-EXCHBUY],(view==EXCHSHARES)?stock_labels[n]:exch_labels[n]);
        if (view==EXCHSHARES) {
            dollars=lot_dollars(stock)*shares[n-EXCHBUY]+((n<EXCHSELL)?1:-1)*broker_fee(lot_dollars(stock))*shares[n-EXCHBUY];
            text_add(texts[n-EXCHBUY],(n<EXCHSELL)?" -$":" +$");text_add_int(texts[n-EXCHBUY],dollars);
        } else if (!is_machine(good)&&future_open(game,good)) {
            text_add(texts[n-EXCHBUY],(n==EXCHBUY||n==EXCHSELL)?" load at $":" loads at $");text_add_int(texts[n-EXCHBUY],futures_price(game,good));
        }
        ui_button(UITOP,n,texts[n-EXCHBUY],NULL,0);
    }
    gui_your_trades(game,UITOP+EXCHOPTIONS*UIROW+8);
    gui_exchange_view(game,view);
    ui_hint((view==EXCHSHARES)?"Shares pay what the company really made.":"Buy low and sell high. It all settles at the harvest.");
}

/* buys or sells some lots of 10 shares. Returns how many lots it could */
int trade_shares(struct game* game,int stock,int lots) {
    int done=0;
    while (done<abs_val(lots)&&((lots>0)?buy_shares(game,stock):sell_shares(game,stock))) { done++; }
    return done;
}

/* does what a button says, tells you what happened and puts it in the History */
void exchange_trade(struct game* game,int view,int pick) {
    const int sizes[EXCHOPTIONS]={ 0,0,0,1,10,-1,-10,0 };
    char text[200],name[60];
    const char *why;
    int good=exchange.pick_good,stock=exchange.pick_stock,loads=sizes[pick],lots,price;
    text[0]='\0';
    if (view==EXCHSHARES) {
        lots=(pick==EXCHCLOSE)?-exchange.owned[stock]/LOTSHARES:(loads>0?1:-1)*((abs_val(loads)==10)?5:1);
        price=exchange.price[stock];
        loads=(lots==0)?0:trade_shares(game,stock,lots);
        if (loads==0) { feedback_update((lots>0)?"Can't buy those shares.\n":"You don't have 10 of those shares.\n");return; }
        stock_name(name,game,stock);
        text_add(text,(lots>0)?"Bought ":"Sold ");text_add_int(text,loads*LOTSHARES);text_add(text," shares of ");text_add(text,name);
        text_add(text," at ");text_add_price(text,price);
        history_add((lots>0)?CYAN:ORANGE,text);
    } else {
        if (is_machine(good)) { feedback_update("Nobody trades machines ahead.\n");return; }
        if (pick==EXCHCLOSE) { loads=-future_loads(good); }
        if (loads==0) { feedback_update("You don't have a trade in that.\n");return; }
        price=futures_price(game,good);
        why=trade_future(game,good,loads);
        if (why!=NULL) { copy_string(text,why);text_add(text,"\n");feedback_update(text);return; }
        text_add(text,(loads>0)?"Bought ":"Sold ");text_add_int(text,abs_val(loads));text_add(text,(abs_val(loads)==1)?" load of ":" loads of ");
        text_add(text,tr(good_table[good].name));text_add(text," ahead at $");text_add_int(text,price);
        history_add((loads>0)?CYAN:ORANGE,text);
    }
    print_text(text);print_text("\n");
}

void exchange_menu(struct game* game,int* ans) {
    char prompt[300];
    int view=EXCHGOODS,pick;

    if (!exchange.open[exchange.pick_stock]) { next_stock(); }
    say("\n=== ");print_text("Futures Market");say(" ===\n");
    print_exchange_view(game,view);
    options_prompt(prompt,exch_labels,EXCHOPTIONS);
    gui_exchange(game,view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        pick=*ans-1;
        if (*ans>=ICONCODE&&*ans<ICONCODE+THINGCOUNT) { exchange.pick_good=*ans-ICONCODE;view=EXCHGOODS; }
        else if (*ans>=STOCKCODE&&*ans<STOCKCODE+STOCKCOUNT&&exchange.open[*ans-STOCKCODE]) { exchange.pick_stock=*ans-STOCKCODE;view=EXCHSHARES; }
        else if (*ans<1||*ans>EXCHOPTIONS) { feedback_update("That number isn't one of the choices.\n");*ans=0;say(prompt);continue; }
        else if (pick<EXCHBUY) { view=pick; }
        print_exchange_view(game,view);
        free_buttons();
        if (pick>=EXCHBUY&&pick<=EXCHCLOSE) { exchange_trade(game,view,pick); }
        gui_basic_utils(game->money,game->year);
        gui_exchange(game,view);
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

/* ═══ the Workers screens ═══════════════════════════════════════════════ */

/*
The Workers screens. The Town menu has a Workers button, and so do the tabs.
- Crew: how many hands the farms need, who's doing the work, what you pay, morale, and why hands came to town or left.
- Family: your kids, how old they are, what they're like and what they do.
- Wages: the going wage and what you pay over the years, and how many hands worked your farms.
Pay Less and Pay More change what you pay. Your wife opens the page about her.
*/

#define WORKERSVIEWS 3
#define WORKERSCREW 1
#define WORKERSFAMILY 2
#define WORKERSWAGES 3
#define WORKERSPAYLESS 4
#define WORKERSPAYMORE 5
#define WORKERSKIDS 6
#define WORKERSSCHOOL 7
#define WORKERSOPTIONS 8
#define CREWLINES 30

const char* workers_labels[WORKERSOPTIONS]={ "Back","Crew","Family","Wages","Pay Less","Pay More","Your wife","School & work" };

const char* kid_where[KIDPLACES]={
    "At the mill","Down the road","Out west","In California","In the army","At sea","On the railroad",
    "Teaching school","Pie shop","With the circus","Back east","On a riverboat","At the car factory","At a tavern"
};

/* "2.5" for 25 tenths of a hand */
void text_add_hands(char* text,int tenths) {
    text_add_tenths(text,tenths);text_add(text," ");text_add(text,tr((tenths==10)?"worker":"workers"));
}

/* dollars and cents at town prices from hundredths at 1800 prices */
void text_add_cost(char* text,int hundredths) {
    int cents=town_dollars(hundredths);
    text_add(text,"$");text_add_int(text,cents/100);text_add(text,".");
    if (cents%100<10) { text_add(text,"0"); }
    text_add_int(text,cents%100);
}

const char* mood_word() {
    if (labor.morale>=75) { return "Happy"; }
    if (labor.morale>=50) { return "Fine"; }
    if (labor.morale>=35) { return "Grumbling"; }
    return "Fed up";
}

unsigned int mood_color() {
    if (labor.morale>=75) { return GREEN; }
    if (labor.morale>=50) { return WHITE; }
    if (labor.morale>=35) { return YELLOW; }
    return RED;
}

/* one line of the Crew screen, the same in the terminal and the window. Returns 0 past the last line */
int crew_line(struct game* game,int line,char* text,unsigned int* color) {
    int farms=count_farms(game->farms),jobs=hands_a_farm(&game->items),year=game->year+(ui_step!=0);
    int short_by=bigger(0,farms*jobs*10-owner_work(year)-family_tenths(year)-crew_tenths(year)),row=0,n;
    text[0]='\0';*color=WHITE;
    if (line==row++) {
        text_add_int(text,farms*jobs);text_add(text," jobs in all, ");text_add_int(text,jobs);text_add(text," per farm. You cover ");text_add_tenths(text,owner_work(year));
        return 1;
    }
    if (line==row++) {
        text_add(text,"The reaper and tractor each save one job per farm.");
        *color=GRAY;
        return 1;
    }
    if (line==row++) {
        text_add(text,"Your family covers ");text_add_tenths(text,family_tenths(year));text_add(text," jobs. Hired workers cover ");
        text_add_tenths(text,crew_tenths(year));text_add(text,". Payroll $");text_add_int(text,wage_bill(labor.hired));text_add(text,".");
        return 1;
    }
    if (line==row++) {
        if (short_by>0) {
            text_add_tenths(text,short_by);text_add(text," jobs have nobody doing them");
            text_add(text,crew_space()?". See Workers to plan your crew.":". Crew full. Try machinery.");*color=YELLOW;
        } else { text_add(text,"All jobs covered.");*color=GREEN; }
        return 1;
    }
    if (line==row++) {
        if (labor.quit>0) { text_add_hands(text,labor.quit);text_add(text," ");text_add(text,tr("walked off this year."));*color=RED; }
        else if (labor.drafted>0) { text_add_hands(text,labor.drafted);text_add(text," ");text_add(text,tr("away in the army."));*color=RED; }
        return 1;
    }
    if (line==row++) {
        text_add(text,tr("The going wage is"));text_add(text," ");text_add_cost(text,labor.going);text_add(text," ");
        text_add(text,tr("a worker. You pay"));text_add(text," ");text_add_cost(text,pay_rate());
        text_add(text," (");text_add_int(text,pay_steps[labor.pay]);text_add(text,"%).");
        return 1;
    }
    if (line==row++) {
        int work=forecast_work(&game->items,farms,year,0);
        text_add(text,"About ");text_add_int(text,work);text_add(text,"% of the work gets done.");
        if (crew_bonds(year)>0) { text_add(text," Good friends add ");text_add_int(text,crew_bonds(year));text_add(text,"% of it."); }
        *color=work>=100?GREEN:YELLOW;
        return 1;
    }
    if (line==row++) {
        if (!labor.hired) { text_add(text,"No workers on duty.");return 1; }
        text_add(text,tr("Morale"));text_add(text," ");text_add_int(text,labor.morale);text_add(text,": ");text_add(text,tr(mood_word()));
        *color=mood_color();
        return 1;
    }
    if (line==row++) {
        text_add(text,tr("You are"));text_add(text," ");text_add(text,tr(farmer_traits[labor.farmer].name));text_add(text,". ");
        text_add(text,tr(farmer_traits[labor.farmer].about));
        *color=CYAN;
        return 1;
    }
    if (line==row++) {
        if (labor.bunkhouse) { text_add(text,tr("The workers have a bunkhouse."));text_add(text," "); }
        if (labor.union_deal) { text_add(text,tr("They work ten-hour days."));text_add(text," "); }
        if (labor.helped>0) {
            text_add(text,tr("You helped"));text_add(text," ");text_add_int(text,labor.helped);text_add(text," ");
            text_add(text,tr("people on their way to freedom."));
        }
        return 1;
    }
    if (line==row++) { text_add(text,tr("Slavery is against the law here. Everyone who works here gets paid."));return 1; }
    if (line==row++) {
        if (nation.happened[THINGFREEDOM]&&!south_abroad()) { text_add(text,tr("Slavery is over in the country.")); }
        else if (slave_regions()>0) {
            text_add(text,tr("Slavery is legal in"));text_add(text," ");text_add_int(text,slave_regions());text_add(text," ");
            text_add(text,tr((slavery_next_door())?"states, right across the river in Kentucky and Virginia too.":"states."));
        }
        *color=GRAY;
        return 1;
    }
    if (line==row++) {
        if (slave_regions()>0&&!nation.happened[THINGFREEDOM]) {
            text_add(text,tr(nation.happened[THINGIMPORTS]?"Since Congress banned bringing in enslaved people from abroad, slavery spreads more slowly and fewer families leave the slave states.":"Planters can still bring in enslaved people from abroad, so slavery keeps spreading and more families leave the slave states."));
        }
        if (fugitive_act()) { text_add(text," ");text_add(text,tr("Under the Fugitive Slave Act, helping anyone escape can get you fined.")); }
        *color=GRAY;
        return 1;
    }
    if (line==row++) { return 1; }
    if (line==row++) { text_add(text,tr("Workers who came to town or left this year:"));return 1; }
    for (n=0;n<LABORPULLS;n++) {
        if (labor.pull[n]==0) { continue; }
        if (line==row++) {
            text_add(text,(labor.pull[n]>0)?"+":"-");text_add_tenths(text,abs_val(labor.pull[n]));text_add(text,"% ");
            text_add(text,tr(pull_names[n]));
            *color=(labor.pull[n]>0)?GREEN:RED;
            return 1;
        }
    }
    if (line==row++) {
        text_add(text,tr("More workers in town means lower wages, and more rival farms."));
        *color=GRAY;
        return 1;
    }
    return 0;
}

/* what a kid's doing, for the Family screen */
void kid_doing(const struct kid* kid,int year,char* text) {
    int work=kid_tenths(kid,year);
    text[0]='\0';
    if (kid->status==KIDWAR) { text_add(text,"Away at war");return; }
    if (kid->status==KIDCOLLEGE) { text_add(text,tr("Away at college"));return; }
    if (kid->status==KIDGONE) { text_add(text,tr(kid_where[kid->place]));text_add(text,", ");text_add_int(text,kid->left);return; }
    if (kid_age(kid,year)<14) {
        text_add(text,kid->farm_age?"Own plan":"Family");
        text_add(text,"   Farm at ");text_add_int(text,farm_age(kid));
    } else {
        text_add_tenths(text,work);text_add(text," jobs");
        if (kid->college) { text_add(text,", ");text_add(text,tr("college")); }
    }
}

const char* family_about="School & work sets the family plan. Choose a child in Workers to set a different age. Early chores start at 5. Four school years improve work later.";

void family_line(char* text) {
    text[0]='\0';
    if (house.bond) {
        text_add(text,house.married?spouse_role():"Courting");text_add(text," ");text_add(text,local_name(house.partner));text_add(text,". ");
    }
    if (house.married&&family_chance(history_year)) { text_add_int(text,family_chance(history_year));text_add(text,"% chance of a baby this year. "); }
    text_add(text,"Family plan - farm at ");text_add_int(text,labor.farm_age);text_add(text,". ");
    text_add(text,tr("Food and clothes cost $"));text_add_int(text,family_cost());text_add(text," ");text_add(text,tr("a year."));
    if (labor.baby_due) { text_add(text," ");text_add(text,tr("A baby is on the way!")); }
}

/* ─── terminal ──────────────────────────────────────────────────── */

void print_workers_crew(struct game* game) {
    char text[300];
    unsigned int color;
    int line;
    for (line=0;line<CREWLINES&&crew_line(game,line,text,&color);line++) {
        if (text[0]!='\0') { print_text(text);say("\n"); }
    }
}

void print_workers_family(struct game* game) {
    char text[300];
    int n,str_len;
    const struct kid *kid;
    family_line(text);print_text(text);say("\n");
    if (labor.kid_count==0) { say("No kids yet.\n"); }
    for (n=0;n<labor.kid_count;n++) {
        kid=&labor.kids[n];
        str_len=print_text(kid_names[kid->name]);
        while (str_len++<12) { say(" "); }
        str_len=print_int(kid_age(kid,game->year));
        while (str_len++<4) { say(" "); }
        str_len=say(kid_traits[kid->trait].name);
        while (str_len++<14) { say(" "); }
        kid_doing(kid,game->year,text);print_text(text);say("\n");
    }
}

void print_workers_wages(struct game* game) {
    char text[100];
    int year,index;
    say("Year  Going   You pay  Crew  Morale\n");
    for (year=bigger(1800,game->year-9);year<=game->year;year++) {
        index=year-1800;
        if (index<0||index>=LABORYEARS||labor.past_going[index]==0) { continue; }
        text[0]='\0';
        text_add_int(text,year);text_add(text,"  ");text_add_cost(text,labor.past_going[index]);text_add(text,"   ");
        text_add_cost(text,labor.past_paid[index]);text_add(text,"    ");text_add_tenths(text,labor.past_crew[index]);
        text_add(text,"   ");text_add_int(text,labor.past_morale[index]);
        print_text(text);say("\n");
    }
}

void print_workers_view(struct game* game,int view) {
    switch (view) {
        case WORKERSFAMILY: { print_workers_family(game);break; }
        case WORKERSWAGES: { print_workers_wages(game);break; }
        default: { print_workers_crew(game);break; }
    }
}

/* ─── GUI ───────────────────────────────────────────────────────── */

/* who does the farm's jobs, in one bar */
void crew_bar(struct game* game,int y) {
    const char* names[4]={ "You","Kids","Hired","Nobody" };
    const unsigned int colors[4]={ GOLD,MAGENTA,GREEN,COLRGB(90,30,30) };
    int year=game->year+(ui_step!=0),need=bigger(hands_a_farm(&game->items)*count_farms(game->farms)*10,1),part[4],n,x=TABLEX,wide,left=need;
    char t[60];
    part[0]=owner_work(year);part[1]=family_tenths(year);part[2]=crew_tenths(year);
    for (n=0;n<3;n++) { part[n]=smaller(part[n],left);left-=part[n]; }
    part[3]=left;
    left=100;
    gfx_draw_raw(TABLEX,y,"Who does the work",GOLD);y+=16;
    for (n=0;n<4;n++) { wide=part[n]*470/need;gfx_rect_fill(x,y,wide,20,colors[n]);x+=wide; }
    gfx_rect(TABLEX,y,470,20,WHITE);y+=28;
    for (n=0,x=TABLEX;n<4;n++) {
        copy_string(t,names[n]);text_add(t," ");text_add_int(t,n==3?left:part[n]*100/need);text_add(t,"%");left-=part[n]*100/need;
        gfx_rect_fill(x,y,8,8,colors[n]);x=gfx_draw_raw(x+12,y,t,WHITE)+18;
    }
}

/* a regular kid on a plan, to see what one does */
void plan_kid(struct kid* kid,int plan) {
    mem_set(kid,0,sizeof(*kid));
    kid->status=KIDHOME;kid->trait=TRAITCLEVER;kid->farm_age=plan;kid->person.mood=60;
    kid->person.hidden[0]=7<<HIDTHUMB;
    kid->person.gene[0]=(1<<GENEMUSCLE)|(1<<GENEWITS)|(1<<GENEHARDY)|(1<<GENELONG);
}

#define PLANFIRST 5
#define PLANLAST 18
#define PLANS 5
/* what a kid does at every age on your plan, and what every plan comes to. Returns the y under it */
int gui_school_plans(int y) {
    const int plans[PLANS]={ 14,12,10,8,5 };
    const char* names[PLANS]={ "School through 13","Farm from 12","Farm from 10","Farm from 8","Farm from 5" };
    struct kid kid;
    int n,age,work,x,high=88,bar,school,sum,now=labor.farm_age;
    char t[60];
    gfx_draw_raw(TABLEX,y,"What one kid gets done, by age",GOLD);
    x=legend_item(TABLEX+256,y,CYAN,"In school");legend_item(x,y,GREEN,"On the farm");
    y+=16;
    gfx_rect(TABLEX+36,y,434,high,WHITE);
    for (n=0;n<=2;n++) {
        t[0]='\0';text_add_tenths(t,n*5);gfx_draw_raw(TABLEX+4,y+high-8-n*(high-10)/2,t,WHITE);
        for (x=TABLEX+38;x<TABLEX+468;x+=4) { gfx_put_pixel(x,y+high-2-n*(high-10)/2,BLUE); }
    }
    plan_kid(&kid,now);
    for (age=PLANFIRST;age<=PLANLAST;age++) {
        kid.born=kid.person.born=history_year-age;
        work=kid_tenths(&kid,history_year);bar=work*(high-10)/10;
        x=TABLEX+42+(age-PLANFIRST)*30;
        gfx_rect_fill(x,y+high-1-bar,22,bar,kid_in_school(&kid,history_year)?CYAN:GREEN);
        int_to_str(age,t);gfx_draw_raw(x+(age<10?7:3),y+high+5,t,WHITE);
    }
    y+=high+24;
    gfx_draw_raw(TABLEX,y,"Plan",GRAY);gfx_draw_raw(TABLEX+152,y,"School",GRAY);gfx_draw_raw(TABLEX+224,y,"Jobs, 5 to 15",GRAY);gfx_draw_raw(TABLEX+344,y,"Once they're 13",GRAY);
    y+=15;
    for (n=0;n<PLANS;n++) {
        plan_kid(&kid,plans[n]);school=0;sum=0;
        for (age=PLANFIRST;age<16;age++) {
            kid.born=kid.person.born=history_year-age;
            school+=kid_in_school(&kid,history_year);sum+=kid_tenths(&kid,history_year);
        }
        if (plans[n]==now) { gfx_rect_fill(TABLEX-3,y-3,476,14,COLRGB(20,70,30)); }
        gfx_draw_raw(TABLEX,y,names[n],plans[n]==now?GREEN:WHITE);
        t[0]='\0';text_add_int(t,school);text_add(t," years");gfx_draw_raw(TABLEX+152,y,t,WHITE);
        t[0]='\0';text_add_tenths(t,sum);gfx_draw_raw(TABLEX+224,y,t,WHITE);
        t[0]='\0';school=(school>=4)+(school>=8);
        if (school) { text_add(t,"+");text_add_int(t,school);text_add(t,"% harvest"); } else { text_add(t,"-"); }
        gfx_draw_raw(TABLEX+344,y,t,school?GREEN:GRAY);
        y+=15;
    }
    t[0]='\0';text_add(t,"Food and clothes for one kid cost about $");text_add_int(t,bigger(town_dollars(labor.farmer==FARMERTHRIFTY?KIDCOST*3/4:KIDCOST)/100,1));text_add(t," a year.");
    gfx_draw_raw(TABLEX,y+5,t,GRAY);
    return y+20;
}

void gui_workers_crew(struct game* game) {
    char text[300];
    unsigned int color;
    int line,y=GRAPHTOP-15;
    gfx_draw_string(TABLEX,y,"Your crew",WHITE);
    y+=18;
    for (line=0;line<CREWLINES&&crew_line(game,line,text,&color);line++) {
        if (text[0]=='\0') { y+=6;continue; }
        y=gfx_draw_wrapped(TABLEX,y,59,text,color)+2;
        if (y>SCREENH-60) { break; }
    }
    if (y<UIHINTY-84) { crew_bar(game,y+12); }
}

void gui_workers_family(struct game* game) {
    char text[300];
    int n,y=GRAPHTOP-15;
    const struct kid *kid;
    gfx_draw_string(TABLEX,y,"Your family",WHITE);
    y+=18;
    family_line(text);
    y=gfx_draw_wrapped(TABLEX,y,59,text,WHITE)+8;
    if (labor.kid_count==0) { gfx_draw_string(TABLEX,y,"No kids yet.",GRAY);y+=TABLEROW; }
    for (n=0;n<labor.kid_count;n++) {
        kid=&labor.kids[n];
        gfx_draw_raw(TABLEX,y,kid_names[kid->name],(kid->status==KIDHOME)?WHITE:GRAY);
        text[0]='\0';text_add_int(text,kid_age(kid,game->year));
        gfx_draw_raw(TABLEX+96,y,text,WHITE);
        gui_cut(TABLEX+128,y,kid_traits[kid->trait].name,13,CYAN);
        kid_doing(kid,game->year,text);
        gui_cut(TABLEX+240,y,text,31,(kid->status==KIDHOME)?GREEN:GRAY);
        y+=TABLEROW+2;
    }
    y+=8;
    for (n=0;n<labor.kid_count;n++) {
        kid=&labor.kids[n];
        if (kid->status!=KIDHOME) { continue; }
        text[0]='\0';text_add(text,kid_names[kid->name]);text_add(text,": ");text_add(text,tr(kid_traits[kid->trait].about));
        y=gfx_draw_wrapped(TABLEX,y,59,text,GRAY)+2;
        if (y>SCREENH-140) { break; }
    }
    y=gfx_draw_wrapped(TABLEX,y+4,59,family_about,GRAY)+12;
    if (y<UIHINTY-236) { gui_school_plans(y); }
}

/* a line on the wages graph. Old saves have no workers before they were loaded, so it starts at the first year there's a record */
void workers_series(const int* values,int count,int first,int top,unsigned int color) {
    int i,x,y,last_x=0,last_y=0;
    for (i=first;i<count;i++) {
        x=graph_x(i,count);
        y=graph_y(keep_between(values[i],0,top),0,bigger(top,1));
        if (i>first) { gfx_line(last_x,last_y,x,y,color); }
        if (count-first<=40||i==count-1) { gfx_rect_fill(x-1,y-1,3,3,color); }
        last_x=x;last_y=y;
    }
}

void gui_workers_wages(struct game* game) {
    int count=nation_points(game->year),i,highest=300,low,high,tick,top=10,x,y,first=0;
    while (first<count&&labor.past_going[first]==0) { first++; }
    for (i=first;i<count;i++) {
        highest=bigger(highest,bigger(labor.past_going[i],labor.past_paid[i]));
        top=bigger(top,labor.past_crew[i]);
    }
    nice_range(0,highest,&low,&high,&tick);
    gui_graph_frame(low,high,tick,"Wages and your crew","",1800,count);
    top=right_axis(bigger((high-low)/bigger(tick,1),1),top,WHITE,1);
    workers_series(labor.past_going,count,first,high,YELLOW);
    workers_series(labor.past_paid,count,first,high,GREEN);
    workers_series(labor.past_crew,count,first,top,WHITE);
    workers_series(labor.past_family,count,first,top,MAGENTA);
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    legend_wrap(&x,&y,YELLOW,"Going wage");
    legend_wrap(&x,&y,GREEN,"What you pay");
    legend_wrap(&x,&y,WHITE,"Workers on duty");
    legend_wrap(&x,&y,MAGENTA,"Your family");
    y+=14;
    graph_note(y,"Wages go by the cents a year on the left, with price changes taken out. Workers go by the numbers on the right.",GRAY);
}

void gui_workers_view(struct game* game,int view) {
    switch (view) {
        case WORKERSFAMILY: { gui_workers_family(game);break; }
        case WORKERSWAGES: { gui_workers_wages(game);break; }
        default: { gui_workers_crew(game);break; }
    }
}

/* the crew in a few numbers, under the buttons */
void gui_workers_numbers(struct game* game,int y) {
    char text[100];
    int year=game->year+(ui_step!=0),jobs=hands_a_farm(&game->items)*count_farms(game->farms);
    int covered=owner_work(year)+family_tenths(year)+crew_tenths(year);
    text[0]='\0';text_add(text,"Jobs ");text_add_tenths(text,smaller(covered,jobs*10));
    text_add(text,"/");text_add_int(text,jobs);
    gfx_draw_raw(UILEFT,y,text,covered>=jobs*10?WHITE:YELLOW);y+=14;
    text[0]='\0';text_add(text,tr("Pay"));text_add(text," ");text_add_int(text,pay_steps[labor.pay]);text_add(text,"% ");
    text_add(text,tr("of going"));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Morale"));text_add(text," ");text_add_int(text,labor.morale);
    gfx_draw_raw(UILEFT,y,labor.hired?text:"No paid workers on duty",labor.hired?mood_color():WHITE);y+=14;
    if (house.married) { text[0]='\0';text_add(text,"Baby chance ");text_add_int(text,family_chance(year));text_add(text,"%");gfx_draw_raw(UILEFT,y,text,WHITE);y+=14; }
    text[0]='\0';text_add(text,"Family plan - farm at ");text_add_int(text,labor.farm_age);
    gfx_draw_raw(UILEFT,y,text,WHITE);
}

void gui_workers(struct game* game,int view) {
    int n;
    if (!gfx_ready()) { return; }
    ui_screen("Pay & school",GREEN);
    for (n=0;n<WORKERSOPTIONS;n++) { ui_button(UITOP,n,workers_labels[n],NULL,view==n); }
    gui_workers_view(game,view);
    gui_workers_numbers(game,UITOP+WORKERSOPTIONS*UIROW+8);
    ui_hint("School & work sets the family plan. Open Workers at the Farmhouse to set one child's plan.");
}

/* what pressing one of the change buttons did, in the terminal */
void say_workers_change(int pick) {
    char text[100];
    text[0]='\0';
    if (pick==WORKERSPAYLESS||pick==WORKERSPAYMORE) {
        text_add(text,tr("You'll pay"));text_add(text," ");text_add_int(text,pay_steps[labor.pay]);text_add(text,"% ");
        text_add(text,tr("of the going wage."));
    }
    print_text(text);say("\n");
    history_add(GREEN,text);
}

/* Both menus use the same choices. Preview each plan with the current
   machinery and crew, then restore the existing setting before waiting. */
int choose_school_plan(struct game* g,struct kid* kid,int* ans,char* result) {
    const int ages[]={ 14,12,10,8,5,0 };
    const char* options[]={ "Back","School through 13","Farm from age 12","Farm from age 10","Farm from age 8","No school, farm from 5","Use family plan" };
    const char* notes[7]={ "Keep the current plan." };
    char detail[6][110],text[600];
    int n,pick,year=g->year+1,farms=count_farms(g->farms),count=kid?6:5;
    int *setting=kid?&kid->farm_age:&labor.farm_age,old=*setting;
    text[0]='\0';
    if (kid) {
        text_add(text,kid_names[kid->name]);text_add(text,"   Age next year ");text_add_int(text,kid_age(kid,year));
        text_add(text,"   School years completed ");text_add_int(text,kid->school);
        text_add(text,"\nThis choice only affects ");text_add(text,kid_names[kid->name]);text_add(text,". It doesn't use your visit.");
    } else {
        text_add(text,"This is the plan for all your kids, born or not. A plan you set for one kid in Workers beats it.");
    }
    text_add(text,"\n\nSchool starts at 6. From 8 on they can help for part of the day. Kids of 5 to 7 on the farm only do small chores.");
    text_add(text,"\nYou can send them back to school any time before 14. Four years of it makes them better workers from 13 on, and eight makes them better again.");
    text_add(text,"\n\nNext harvest with each plan");
    for (n=0;n<count;n++) {
        char *t=detail[n];
        *setting=ages[n];t[0]='\0';
        if (kid) {
            text_add(t,kid_in_school(kid,year)?"School  ":!kid_tenths(kid,year)?"At home ":kid_age(kid,year)<8?"Chores  ":"Farm    ");
            text_add_tenths(t,kid_tenths(kid,year));text_add(t," jobs");
        } else {
            text_add(t,"Your family covers ");text_add_tenths(t,family_tenths(year));text_add(t," jobs");
        }
        text_add(t,"    Harvest ");text_add_int(t,forecast_work(&g->items,farms,year,0));text_add(t,"%");
        if (!ages[n]) { text_add(t,"   Farm at ");text_add_int(t,labor.farm_age); }
        if (*setting==old) { text_add(t,"   Current"); }
        notes[n+1]=t;
    }
    *setting=old;
    pick=menu_screen("School & work",text,options,notes,count+1,ans);
    if (pick==1||ages[pick-2]==old) { return 0; }
    *setting=ages[pick-2];
    result[0]='\0';text_add(result,kid?kid_names[kid->name]:"Family plan");text_add(result,"   ");
    text_add(result,options[pick-1]);text_add(result,"   The next harvest would be ");
    text_add_int(result,forecast_work(&g->items,farms,year,0));text_add(result,"%.");
    return 1;
}

/* the Workers screen, from the Town menu. You stay until you pick Back */
void household_detail(struct game* g,int* ans);
void workers_menu(struct game* game,int* ans) {
    char prompt[300],result[100];
    int view=WORKERSCREW,pick;

    say("\n=== ");say("Pay & school");say(" ===\n");
    print_workers_view(game,view);
    options_prompt(prompt,workers_labels,WORKERSOPTIONS);
    gui_workers(game,view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans<1||*ans>WORKERSOPTIONS) {
            feedback_update("That number isn't one of the choices.\n");
        } else {
            pick=*ans-1;
            if (pick<=WORKERSVIEWS) { view=pick; }
            if (pick==WORKERSPAYLESS&&labor.pay>0) { labor.pay--; }
            if (pick==WORKERSPAYMORE&&labor.pay<PAYSTEPS-1) { labor.pay++; }
            if (pick==WORKERSKIDS&&!house.bond) {
                feedback_update("You aren't married. Meet someone in Town first.\n");*ans=0;continue;
            }
            if (pick==WORKERSKIDS) { free_buttons();household_detail(game,ans);view=WORKERSFAMILY; }
            if (pick==WORKERSSCHOOL) {
                free_buttons();
                if (choose_school_plan(game,NULL,ans,result)) {
                    history_add(GREEN,result);say(result);say("\n");copy_string(town_note,result);
                }
                view=WORKERSFAMILY;
            } else if (pick>WORKERSVIEWS&&pick!=WORKERSKIDS) { say_workers_change(pick); }
            print_workers_view(game,view);
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_workers(game,view);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

/* ═══ the Shipping screens ══════════════════════════════════════════════ */

/*
The Shipping screens. The Town menu has a Shipping button, and so do the tabs.
- Routes: every way to get a harvest to the city, what it costs and how long it takes, and the merchants' price band.
- Crops: what every crop brings in town and shipped, and the best way to send it.
- Costs: what every way cost over the years.
- Team: what hauls your harvest, and what else you could buy.
Ship How? goes through Best Way, In Town, and every way that's running. Next Team and Buy It pick a new team.
*/

#define SHIPVIEWS 4
#define SHIPVIEWROUTES 1
#define SHIPVIEWCROPS 2
#define SHIPVIEWCOSTS 3
#define SHIPVIEWTEAM 4
#define SHIPHOW 5
#define SHIPNEXTTEAM 6
#define SHIPBUY 7
#define SHIPOPTIONS 8
#define SHIPLINES 30

const char* ship_labels[SHIPOPTIONS]={ "Back","Routes","Crops","Costs","Team","Ship How?","Next Team","Buy It" };

int ship_look_team=TEAMHORSES; /* the team Buy It would buy */

void ship_how_text(char* text) {
    if (freight.how==SHIPBEST) { text_add(text,tr("The best way for every crop"));return; }
    if (freight.how==SHIPTOWN) { text_add(text,tr("Sell it all in town"));return; }
    text_add(text,tr("Always by"));text_add(text," ");text_add(text,tr(route_table[freight.how-SHIPROUTE].name));
}

/* why a way isn't running */
const char* route_shut(int route,int year) {
    switch (route) {
        case ROUTEFLATBOAT: { return (year>freight.flat_last)?"nobody builds them anymore":"the river is shut this year"; }
        case ROUTESTEAMBOAT: { return (year<freight.steam_year)?"not on the river yet":"the river is shut this year"; }
        case ROUTECANAL: {
            if (freight.canal_gone>0&&year>=freight.canal_gone) { return "the railroad shut it"; }
            if (freight.canal_year==0||year<freight.canal_year) { return "not built yet"; }
            if (freight.erie_year==0||year<freight.erie_year) { return "only goes to the lake"; }
            return "shut this year";
        }
        default: { return "not built yet"; }
    }
}

/* one line of the Routes screen, the same in the terminal and the window. Returns 0 past the last line */
int route_line(struct game* game,int line,char* text,unsigned int* color) {
    int year=game->year,row=0,route,total=0,n;
    text[0]='\0';*color=WHITE;
    if (line==row++) { text_add(text,tr("How you ship"));text_add(text,": ");ship_how_text(text);*color=GREEN;return 1; }
    if (line==row++) {
        text_add(text,tr("Your team"));text_add(text,": ");text_add(text,tr(team_table[freight.team].name));text_add(text,". ");
        text_add(text,tr("Hauling a harvest to the landing costs"));text_add(text," ");text_add_cost(text,team_haul(freight.team,year));text_add(text,".");
        return 1;
    }
    if (line==row++) { return 1; }
    for (route=0;route<ROUTES;route++) {
        if (line==row++) {
            text_add(text,tr(route_table[route].name));text_add(text,": ");
            if (route_open(route,year)) {
                text_add_cost(text,route_cost(route,year));text_add(text," ");text_add(text,tr("a harvest"));text_add(text,", ");
                text_add_int(text,route_weeks(route));text_add(text," ");text_add(text,route_weeks(route)==1?"week":tr("weeks"));
                if (freight.extra[route]>0) { text_add(text,", +");text_add_int(text,freight.extra[route]);text_add(text,"% ");text_add(text,tr("this year")); }
                *color=route_table[route].color;
            } else {
                text_add(text,tr(route_shut(route,year)));
                *color=GRAY;
            }
            return 1;
        }
    }
    if (line==row++) {
        if (freight.rail_year>0&&year>=freight.rail_year) {
            text_add(text,tr("The"));text_add(text," ");rail_name_text(text,freight.rail_name);text_add(text," ");
            text_add(text,tr("charges"));text_add(text," ");text_add_int(text,freight.markup);text_add(text,"% ");text_add(text,tr("of what it costs to run."));
            if (freight.grange) { text_add(text," ");text_add(text,tr("You're in the Grange, so you pay 15% less.")); }
            *color=YELLOW;
        }
        return 1;
    }
    if (line==row++) {
        text_add(text,tr("Feed and fuel next to normal"));text_add(text,": ");
        for (n=0;n<FUELS;n++) {
            if (n==FUELGAS&&year<freight.motor_year) { continue; }
            if (n>0) { text_add(text,", "); }
            text_add(text,tr(fuel_names[n]));text_add(text," ");text_add_int(text,freight.fuel[n]);text_add(text,"%");
        }
        *color=GRAY;
        return 1;
    }
    if (line==row++) { return 1; }
    if (line==row++) {
        text_add(text,tr("Merchants ship things in once they cost"));text_add(text," ");text_add_int(text,ship_in_pct);text_add(text,"% ");
        text_add(text,tr("of the price back east, and buy them up to ship out under"));text_add(text," ");text_add_int(text,ship_out_pct);text_add(text,"%.");
        return 1;
    }
    if (line==row++) {
        text_add(text,tr("The cheaper it is to ship, the closer prices in town stay to the city's. Merchants keep a cut, so shipping it yourself can pay when prices here are low."));
        *color=GRAY;
        return 1;
    }
    if (line==row++) {
        for (route=0;route<ROUTES;route++) { total+=freight.shipped[route]; }
        if (total>0) {
            text_add(text,tr("This year you shipped $"));text_add_int(text,total);text_add(text," ");text_add(text,tr("of harvest"));
            if (freight.lost>0) { text_add(text," ");text_add(text,tr("and lost $"));text_add_int(text,freight.lost);text_add(text," ");text_add(text,tr("on the way")); }
            text_add(text,".");
            *color=(freight.lost>0)?YELLOW:GREEN;
        }
        return 1;
    }
    return 0;
}

/* where a crop sells best this year: in town, or a way */
const char* crop_way(struct crop* crop,int year,int* net) {
    int good=good_for_crop(crop),route;
    int town=ship_or_sell(good,crop->price,year);
    route=sold_by;
    *net=town;
    return (route==NOROUTE)?"In town":route_table[route].name;
}

const char* crops_about="Shipped is what a harvest brings in the city after freight and what spoils on the way. Each extra harvest of one crop you ship in a year gets 4% less. Tomatoes and squash spoil fast.";

/* ─── terminal ──────────────────────────────────────────────────── */

void print_ship_routes(struct game* game) {
    char text[300];
    unsigned int color;
    int line;
    for (line=0;line<SHIPLINES&&route_line(game,line,text,&color);line++) {
        if (text[0]!='\0') { print_text(text);say("\n"); }
    }
}

void print_ship_crops(struct game* game) {
    struct crop *crop;
    int net,str_len,best,good;
    say("Crop        Town  Shipped  Best way\n");
    for (crop=game->crops;crop!=NULL;crop=crop->next_crop) {
        good=good_for_crop(crop);
        str_len=say(crop->name);
        while (str_len++<12) { say(" "); }
        str_len=say("$");str_len+=print_int(crop->price);
        while (str_len++<6) { say(" "); }
        best=best_route(good,game->year,&net);
        str_len=say("$");str_len+=print_int((best==NOROUTE)?0:net);
        while (str_len++<9) { say(" "); }
        say(crop_way(crop,game->year,&net));say("\n");
    }
}

void print_ship_costs(struct game* game) {
    int year,index,route,str_len;
    char text[20];
    say("Year  Wagon   Flatboat Steam   Canal   Railroad\n");
    for (year=bigger(1800,game->year-9);year<=game->year;year++) {
        index=year-1800;
        if (index<0||index>=FREIGHTYEARS) { continue; }
        str_len=print_int(year);
        while (str_len++<6) { say(" "); }
        for (route=0;route<ROUTES;route++) {
            text[0]='\0';
            if (freight.past_cost[route][index]>0) { text_add_cost(text,freight.past_cost[route][index]); } else { text_add(text,"-"); }
            str_len=print_text(text);
            while (str_len++<8) { say(" "); }
        }
        say("\n");
    }
}

void team_line(char* text,int team,int year) {
    text[0]='\0';
    text_add(text,tr(team_table[team].name));text_add(text,": $");text_add_int(text,team_price(team));text_add(text,", ");
    text_add(text,tr("hauls for"));text_add(text," ");text_add_cost(text,team_haul(team,year));text_add(text,". ");
    if (team==freight.team) { text_add(text,tr("You have this one."));text_add(text," "); }
    if (team==TEAMHORSES) { text_add(text,"You own ");text_add_int(text,freight.horses);text_add(text,freight.horses==1?" horse. ":" horses. "); }
    else if (!team_for_sale(team,year)) { text_add(text,tr("Not for sale yet."));text_add(text," "); }
    text_add(text,tr(team==TEAMMOTOR&&propane.works?"Yours runs on propane, so the fuel costs half.":team_table[team].about));
}

void print_ship_team(struct game* game) {
    char text[300];
    int team;
    for (team=0;team<TEAMS;team++) {
        if (team==TEAMMOTOR&&!team_for_sale(team,game->year)) { continue; }
        team_line(text,team,game->year);print_text(text);say("\n");
    }
    say("Looking at: ");say(team_table[ship_look_team].name);say("\n");
}

void print_ship_view(struct game* game,int view) {
    switch (view) {
        case SHIPVIEWCROPS: { print_ship_crops(game);break; }
        case SHIPVIEWCOSTS: { print_ship_costs(game);break; }
        case SHIPVIEWTEAM: { print_ship_team(game);break; }
        default: { print_ship_routes(game);break; }
    }
}

/* ─── GUI ───────────────────────────────────────────────────────── */

/* one bar for each thing, so you can see which is the cheapest. values are hundredths at 1800 prices */
int freight_bars(int y,const char** names,const int* values,const unsigned int* colors,int count,const char* title) {
    int n,most=1;
    char t[30];
    for (n=0;n<count;n++) { most=bigger(most,values[n]); }
    gfx_draw_raw(TABLEX,y,title,GOLD);y+=18;
    for (n=0;n<count;n++) {
        gfx_draw_string(TABLEX,y+2,names[n],colors[n]);
        gfx_rect_fill(TABLEX+110,y,280,12,NAVY);gfx_rect_fill(TABLEX+110,y,part_of(values[n],280,most),12,colors[n]);
        t[0]='\0';text_add_cost(t,values[n]);gfx_draw_raw(TABLEX+398,y+2,values[n]?t:"Shut",values[n]?WHITE:GRAY);
        y+=18;
    }
    return y;
}

void gui_ship_routes(struct game* game) {
    char text[300];
    unsigned int color;
    const char *names[ROUTES];
    unsigned int colors[ROUTES];
    int line,y=GRAPHTOP-15,costs[ROUTES];
    gfx_draw_string(TABLEX,y,"Getting a harvest to the city",WHITE);
    y+=18;
    for (line=0;line<SHIPLINES&&route_line(game,line,text,&color);line++) {
        if (text[0]=='\0') { y+=6;continue; }
        y=gfx_draw_wrapped(TABLEX,y,59,text,color)+2;
        if (y>SCREENH-60) { break; }
    }
    for (line=0;line<ROUTES;line++) { names[line]=route_table[line].name;colors[line]=route_table[line].color;costs[line]=route_open(line,game->year)?route_cost(line,game->year):0; }
    if (y<UIHINTY-34-ROUTES*18) { freight_bars(y+14,names,costs,colors,ROUTES,"What a harvest costs to ship, each way"); }
}

void gui_ship_crops(struct game* game) {
    struct crop *crop;
    char text[40];
    const char *way;
    int y=GRAPHTOP-15,net,best,good,n,most=1;
    gfx_draw_string(TABLEX,y,"What every crop brings",WHITE);
    y+=18;
    gfx_draw_string(TABLEX,y,"Crop",GRAY);gfx_draw_string(TABLEX+112,y,"Town",GRAY);
    gfx_draw_string(TABLEX+176,y,"Shipped",GRAY);gfx_draw_string(TABLEX+256,y,"Best way",GRAY);
    y+=TABLEROW+4;
    for (crop=game->crops;crop!=NULL;crop=crop->next_crop) {
        good=good_for_crop(crop);
        gfx_draw_string(TABLEX,y,crop->name,crop->color);
        text[0]='\0';text_add(text,"$");text_add_int(text,crop->price);gfx_draw_raw(TABLEX+112,y,text,WHITE);
        best=best_route(good,game->year,&net);
        text[0]='\0';
        if (best==NOROUTE) { text_add(text,"-"); } else { text_add(text,net<0?"-$":"$");text_add_int(text,abs_val(net)); }
        gfx_draw_raw(TABLEX+176,y,text,WHITE);
        way=crop_way(crop,game->year,&net);
        gfx_draw_string(TABLEX+256,y,way,(sold_by==NOROUTE)?GRAY:route_table[sold_by].color);
        y+=TABLEROW+2;
    }
    y=gfx_draw_wrapped(TABLEX,y+8,59,crops_about,GRAY)+14;
    for (crop=game->crops,n=0;crop!=NULL;crop=crop->next_crop,n++) {
        if (best_route(good_for_crop(crop),game->year,&net)==NOROUTE) { net=0; }
        most=bigger(most,bigger(crop->price,net));
    }
    if (y+30+n*24>UIHINTY-10) { return; }
    gfx_draw_raw(TABLEX,y,"In town next to shipped",GOLD);y+=18;
    for (crop=game->crops;crop!=NULL;crop=crop->next_crop) {
        if (best_route(good_for_crop(crop),game->year,&net)==NOROUTE) { net=0; }
        gfx_draw_string(TABLEX,y+5,crop->name,crop->color);
        n=part_of(crop->price,280,most);gfx_rect_fill(TABLEX+80,y,n,8,GREEN);
        if (crop->price>=net) { gfx_draw_raw(TABLEX+88+n,y,"Town",GREEN); }
        n=part_of(net,280,most);gfx_rect_fill(TABLEX+80,y+9,n,8,CYAN);
        if (crop->price<net) { gfx_draw_raw(TABLEX+88+n,y+9,"Ship it",CYAN); }
        y+=24;
    }
}

void gui_ship_costs(struct game* game) {
    int count=nation_points(game->year),i,route,highest=10,low,high,tick,x,y;
    for (route=0;route<ROUTES;route++) {
        for (i=0;i<count;i++) { highest=bigger(highest,(freight.past_cost[route][i]+99)/100); }
    }
    nice_range(0,highest,&low,&high,&tick);
    gui_graph_frame(low,high,tick,"What it costs to ship a harvest","$",1800,count);
    for (route=0;route<ROUTES;route++) { year_series(freight.past_cost[route],count,high*100,route_table[route].color,1); }
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    for (route=0;route<ROUTES;route++) { legend_wrap(&x,&y,route_table[route].color,route_table[route].name); }
    y+=14;
    graph_note(y,"Dollars for one farm's harvest, with price changes taken out, with your team hauling it to the landing. A gap means that way wasn't running.",GRAY);
}

void gui_ship_team(struct game* game) {
    char text[300];
    const char *names[TEAMS];
    unsigned int color,colors[TEAMS];
    int team,n,y=GRAPHTOP-15,costs[TEAMS];
    gfx_draw_string(TABLEX,y,"Your team",WHITE);
    y+=18;
    for (team=0;team<TEAMS;team++) {
        if (team==TEAMMOTOR&&!team_for_sale(team,game->year)) { continue; }
        team_line(text,team,game->year);
        color=(team==freight.team)?GREEN:(team_for_sale(team,game->year)?WHITE:GRAY);
        if (team==ship_look_team&&team!=freight.team) { color=YELLOW; }
        y=gfx_draw_wrapped(TABLEX,y,59,text,color)+6;
    }
    y=gfx_draw_wrapped(TABLEX,y+6,59,"Your team hauls every harvest you ship to the landing, or all the way back east on the wagon road. Next Team picks one to look at, and Buy It buys it.",GRAY);
    for (team=0,n=0;team<TEAMS;team++) {
        if (!team_for_sale(team,game->year)&&team!=freight.team) { continue; }
        names[n]=team_table[team].name;colors[n]=team==freight.team?GREEN:WHITE;costs[n++]=team_haul(team,game->year);
    }
    if (y<UIHINTY-50-n*18) { freight_bars(y+16,names,costs,colors,n,"What hauling a harvest costs, by team"); }
}

void gui_ship_view(struct game* game,int view) {
    switch (view) {
        case SHIPVIEWCROPS: { gui_ship_crops(game);break; }
        case SHIPVIEWCOSTS: { gui_ship_costs(game);break; }
        case SHIPVIEWTEAM: { gui_ship_team(game);break; }
        default: { gui_ship_routes(game);break; }
    }
}

/* shipping in a few words, under the buttons */
void gui_ship_numbers(struct game* game,int y) {
    char text[100];
    int net,route=best_route(GOODCORN,game->year,&net);
    text[0]='\0';text_add(text,tr("Team"));text_add(text,": ");text_add(text,tr(team_table[freight.team].name));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Corn shipped"));text_add(text,": ");
    if (route==NOROUTE) { text_add(text,"-"); } else { text_add(text,net<0?"-$":"$");text_add_int(text,abs_val(net)); }
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Ship in past"));text_add(text," ");text_add_int(text,ship_in_pct);text_add(text,"%");
    gfx_draw_raw(UILEFT,y,text,GRAY);y+=14;
    text[0]='\0';text_add(text,tr("Buy up under"));text_add(text," ");text_add_int(text,ship_out_pct);text_add(text,"%");
    gfx_draw_raw(UILEFT,y,text,GRAY);
}

void gui_shipping(struct game* game,int view) {
    int n;
    if (!gfx_ready()) { return; }
    ui_screen("Shipping",CYAN);
    for (n=0;n<SHIPOPTIONS;n++) { ui_button(UITOP,n,ship_labels[n],NULL,view==n); }
    gui_ship_view(game,view);
    gui_ship_numbers(game,UITOP+SHIPOPTIONS*UIROW+8);
    ui_hint("Cheap freight means better prices for what you grow, and cheaper goods from the city.");
}

/* ─── the menu ──────────────────────────────────────────────────── */

/* Ship How? goes to the next choice: Best Way, In Town, then every way that's running */
void next_ship_how(int year) {
    int n;
    for (n=0;n<ROUTES+2;n++) {
        freight.how=(freight.how+1)%(ROUTES+SHIPROUTE);
        if (freight.how<SHIPROUTE||route_open(freight.how-SHIPROUTE,year)) { return; }
    }
}

void next_look_team(int year) {
    int n;
    for (n=0;n<TEAMS;n++) {
        ship_look_team=(ship_look_team+1)%TEAMS;
        if (ship_look_team!=freight.team&&team_for_sale(ship_look_team,year)) { return; }
    }
}

void say_ship_change(struct game* game,int pick,int bought) {
    char text[200];
    text[0]='\0';
    if (pick==SHIPHOW) { text_add(text,tr("How you ship"));text_add(text,": ");ship_how_text(text); }
    if (pick==SHIPNEXTTEAM) { text_add(text,tr("Looking at"));text_add(text,": ");team_line(text+my_strlen(text),ship_look_team,game->year); }
    if (pick==SHIPBUY) {
        if (bought) { text_add(text,tr("You bought"));text_add(text," ");text_add(text,tr(team_table[freight.team].name));text_add(text,"."); }
        else { text_add(text,tr("You can't buy that one now.")); }
    }
    print_text(text);say("\n");
    if (pick!=SHIPNEXTTEAM&&(pick!=SHIPBUY||bought)) { history_add(CYAN,text); }
}

/* the Shipping screen, from the Town menu. You stay until you pick Back */
void shipping_menu(struct game* game,int* ans) {
    char prompt[300];
    int view=SHIPVIEWROUTES,pick,bought;

    if (ship_look_team==freight.team||!team_for_sale(ship_look_team,game->year)) { next_look_team(game->year); }
    say("\n=== ");say("Shipping");say(" ===\n");
    print_ship_view(game,view);
    options_prompt(prompt,ship_labels,SHIPOPTIONS);
    gui_shipping(game,view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans<1||*ans>SHIPOPTIONS) {
            feedback_update("That number isn't one of the choices.\n");
        } else {
            pick=*ans-1;
            bought=0;
            if (pick<=SHIPVIEWS) { view=pick; }
            if (pick==SHIPHOW) { next_ship_how(game->year); }
            if (pick==SHIPNEXTTEAM) { next_look_team(game->year);view=SHIPVIEWTEAM; }
            if (pick==SHIPBUY) { bought=buy_team(game,ship_look_team);view=SHIPVIEWTEAM;if (bought) { next_look_team(game->year); } }
            if (pick>SHIPVIEWS) { say_ship_change(game,pick,bought); }
            print_ship_view(game,view);
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_shipping(game,view);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

/* ═══ the tabs ══════════════════════════════════════════════════════════ */

/*
The tabs you can look at from any screen in a game: This Year, Farms, Market, Bank, Economy, Nation and History.
They only look. Nothing you click in them changes the game, so the screen you came from is
right where you left it when you click its tab again. gfx.c does the clicking, this draws them.
*/

#define HISTORYPAGE 36 /* lines on one page of the History tab */
#define FARMCOLGROW 210
#define FARMCOLMINERALS 400
#define FARMCOLBUILT 590

struct game* tab_game=NULL; /* the game the tabs are showing. play_game sets it */

/* ═══ who grows what ════════════════════════════════════════════════════ */

/*
What grows on the land, as a pie, in your town and around the country. In town it's a count of farms. Everywhere else it
comes from how many people farm there, what grows well there (place_makes) and how much land each crop takes.
*/

#define PIEX 398
#define PIEY 168
#define PIER 92
#define SMALLPIEY 356
#define SMALLPIER 26
#define LANDCOLS 67

struct crop_land { int good;int amount;int yours; };

/* acres for every 1000 people in the country. Nothing for what doesn't grow in a field */
int land_need(int good) {
    switch (good) {
        case GOODCORN: { return 1240; }
        case GOODWHEAT: { return 700; }
        case GOODCOTTON: { return 320; }
        case GOODPOTATOES: { return 60; }
        case GOODBEANS: { return 40; }
        case GOODTOMATOES: { return 10; }
    }
    return 25;
}

/* thousands of acres of a crop in a place */
int place_acres(int place,int good,int year) {
    int n,people,all=0,sum=0,mine=0,made;
    for (n=0;n<PLACES;n++) {
        people=place_people(n,year);all+=people;
        if (people<20) { continue; }
        made=(smaller(people,FARMCAP)+bigger(people-FARMCAP,0)/8)*(place_makes[good][n]-'0')/8;
        sum+=made;if (n==place) { mine=made; }
    }
    return part_of(part_of(all,land_need(good),1000),mine,bigger(sum,1));
}

/* fills in what's growing somewhere, the most first. Returns how many crops there are */
int land_list(int spot,struct crop* crops,int year,struct crop_land* list) {
    struct crop *crop;
    struct farm *farm;
    struct crop_land move;
    int n,m,count=0;
    if (spot==0) {
        for (crop=crops,n=0;crop!=NULL&&count<MAXCROPS;crop=crop->next_crop,n++) {
            list[count].good=good_for_crop(crop);list[count].yours=0;
            for (farm=tab_game!=NULL&&!watching?tab_game->farms:NULL;farm!=NULL;farm=farm->next_farm) { list[count].yours+=farm->current_crop==n; }
            list[count].amount=crop->rival_farms+list[count].yours;
            if (list[count].good!=NOGOOD&&list[count].amount>0) { count++; }
        }
    } else {
        for (n=0;n<GOODCOUNT&&count<MAXCROPS;n++) {
            if (!good_table[n].is_crop) { continue; }
            list[count].good=n;list[count].yours=0;list[count].amount=place_acres(curve_places[spot],n,year);
            if (list[count].amount>0) { count++; }
        }
    }
    for (n=0;n<count;n++) { for (m=n+1;m<count;m++) { if (list[m].amount>list[n].amount) { move=list[n];list[n]=list[m];list[m]=move; } } }
    return count;
}

int land_total(const struct crop_land* list,int count) { int n,total=0;for (n=0;n<count;n++) { total+=list[n].amount; } return total; }

void land_pie(int x,int y,int radius,const struct crop_land* list,int count) {
    int values[MAXCROPS],n;
    unsigned int colors[MAXCROPS];
    if (!count) { gfx_circle(x,y,radius,GRAY);return; }
    for (n=0;n<count;n++) { values[n]=list[n].amount;colors[n]=good_table[list[n].good].color; }
    gfx_pie(x,y,radius,values,count,colors);
}

/* "44%  16 farms, 2 yours" or "71%  1.2 million acres" */
void land_amount(char* t,const struct crop_land* crop,int total,int spot) {
    int percent=part_of(crop->amount,100,bigger(total,1));
    if (percent<1) { text_add(t,"under 1%"); } else { text_add_int(t,percent);text_add(t,"%"); }
    text_add(t,"  ");
    if (spot==0) {
        text_add_int(t,crop->amount);text_add(t,crop->amount==1?" farm":" farms");
        if (crop->yours) { text_add(t,", ");text_add_int(t,crop->yours);text_add(t," yours"); }
    } else if (crop->amount>=1000) { text_add_tenths(t,crop->amount/100);text_add(t," million acres"); }
    else { text_add_int(t,crop->amount);text_add(t,",000 acres"); }
}

const char* land_place(int spot) { return spot==0?spot_town():places[curve_places[spot]].name; }

void gui_crop_land(struct crop* crops,int year) {
    struct crop_land list[MAXCROPS];
    int n,x,y,count,total;
    char t[160];
    count=land_list(curve_spot,crops,year,list);total=land_total(list,count);
    x=gfx_draw_string(GRIDLEFT,GRAPHTOP-15,"What grows on the farmland:",WHITE);
    gfx_draw_string(x+8,GRAPHTOP-15,land_place(curve_spot),YELLOW);
    land_pie(PIEX,PIEY+14,PIER,list,count);
    if (!count) { gfx_draw_raw(PIEX-60,PIEY+10,"No farms here yet",GRAY); }
    for (n=0;n<count;n++) {
        y=GRAPHTOP+8+n*19;
        gfx_rect_fill(504,y,10,10,good_table[list[n].good].color);
        gfx_draw_string(520,y+1,good_table[list[n].good].name,good_table[list[n].good].color);
        t[0]='\0';land_amount(t,&list[n],total,curve_spot);gfx_draw_raw(600,y+1,t,WHITE);
    }
    gfx_draw_string(GRIDLEFT,SMALLPIEY-60,"Click a place to see it up close",GRAY);
    for (n=0;n<CURVESPOTS;n++) {
        x=GRIDLEFT+LANDCOLS*n;
        count=land_list(n,crops,year,list);
        gfx_rect_fill(x,SMALLPIEY-42,LANDCOLS-4,88,n==curve_spot?COLRGB(70,64,20):NAVY);
        gfx_rect(x,SMALLPIEY-42,LANDCOLS-4,88,n==curve_spot?YELLOW:BLUE);
        land_pie(x+LANDCOLS/2-2,SMALLPIEY-10,SMALLPIER,list,count);
        copy_string(t,n==0?"Town":n==1?"East":tr(curve_spot_names[n]));if (my_strlen(t)>9) { t[7]='\0'; }
        gfx_draw_raw(x+LANDCOLS/2-2-3*(int)my_strlen(t)-(int)my_strlen(t),SMALLPIEY+28,t,n==curve_spot?YELLOW:WHITE);
        add_hitbox(x,SMALLPIEY-42,LANDCOLS-4,88,ui_tab==TABHOME?SPOTCODE+n:CURVESPOTCODE-n);
    }
    gfx_draw_wrapped(GRIDLEFT,SMALLPIEY+60,58,curve_spot==0?
        "Every farm in town and what it's planting next year. Rival farmers chase whatever paid the best, so a crop with a big slice usually gets cheap. Plant the small slice.":
        "Out of the land with crops on it. What a place grows depends on its soil and weather, and there's more of it once more people move there.",WHITE);
}

void print_crop_land(struct crop* crops,int year) {
    struct crop_land list[MAXCROPS];
    int spot,n,count,total;
    char t[160];
    print_text("\nWhat grows on the farmland\n");
    for (spot=0;spot<CURVESPOTS;spot++) {
        count=land_list(spot,crops,year,list);total=land_total(list,count);
        print_text(land_place(spot));print_text(count?":\n":": no farms yet\n");
        for (n=0;n<count;n++) { copy_string(t,"  ");text_add(t,good_table[list[n].good].name);text_add(t," ");land_amount(t,&list[n],total,spot);text_add(t,"\n");print_text(t); }
    }
}

/* ═══ lines and piles ═══════════════════════════════════════════════════ */

/*
The report pages that need more than one line on a graph: where people work and where they're from, what you're worth,
what's making food expensive, what every crop would pay on every farm, and the wars on a timeline.
*/

#define CHARTYEARSBACK 30
int graph_tenths=0; /* 1 when the numbers on small_graph are tenths, like 45 for 4.5 */
/* every fifth year gets its number under it, or every tenth, twentieth or fiftieth when there's no room */
int year_fits(int year,int count,int wide) {
    int gap=wide*5/bigger(count-1,1);
    return year%(gap>=40?5:gap>=20?10:gap>=10?20:50)==0;
}
/* a graph of any size with a line for every series. The left has $0, the middle and the top on it */
void small_graph(int left,int top,int wide,int high,const int* values,int series,int count,const unsigned int* colors,int first_year,const char* unit,int least) {
    int n,s,x,y,most=least+1,last_x=0,last_y=0,step;
    char t[20];
    for (n=0;n<series*count;n++) { most=bigger(most,values[n]);least=smaller(least,values[n]); }
    step=nice_step(bigger((most-least+1)/2,1));most=least+step*2;
    gfx_rect(left,top,wide,high,WHITE);
    for (n=0;n<3;n++) {
        y=top+high-2-n*(high-4)/2;
        for (x=left;x<left+wide;x+=4) { gfx_put_pixel(x,y,BLUE); }
        t[0]='\0';if (least+n*step<0) { text_add(t,"-"); } text_add(t,unit);if (graph_tenths) { text_add_tenths(t,abs_val(least+n*step)); } else { text_add_int(t,abs_val(least+n*step)); }
        gfx_draw_raw(left-6-8*(int)my_strlen(t),y-4,t,WHITE);
    }
    for (n=0;n<count;n++) {
        if ((first_year+n)%(count>20?10:5)) { continue; }
        x=left+4+n*(wide-8)/bigger(count-1,1);
        for (y=top+2;y<top+high;y+=4) { gfx_put_pixel(x,y,BLUE); }
        int_to_str(first_year+n,t);if (x>left+12&&x<left+wide-12&&year_fits(first_year+n,count,wide-8)) { gfx_draw_raw(x-16,top+high+4,t,WHITE); }
    }
    for (s=0;s<series;s++) {
        for (n=0;n<count;n++) {
            x=left+4+n*(wide-8)/bigger(count-1,1);
            y=top+high-2-part_of(values[s*count+n]-least,high-4,most-least);
            if (n>0) { gfx_line(last_x,last_y,x,y,colors[s]); }
            gfx_rect_fill(x-1,y-1,3,3,colors[s]);last_x=x;last_y=y;
        }
    }
}

/* ─── population ────────────────────────────────────────────────── */

#define PIEJOBS 7

void gui_population(struct market* market) {
    struct county *county=&market->county;
    int values[MAXCROPS*GRAPHYEARS],order[JOBCOUNT],slices[PIEJOBS+1],n,m,swap,count,x,y,total=0,left,people;
    const unsigned int colors[PIEJOBS+1]={ YELLOW,CYAN,GREEN,ORANGE,MAGENTA,WHITE,RED,GRAY };
    unsigned int line[1];
    char t[160];
    line[0]=CYAN;
    count=market_history(market,FIELDPOPULATION,values);
    t[0]='\0';text_add(t,"Town population: ");text_add_int(t,market->population);
    if (count>10) { text_add(t,". Ten years ago: ");text_add_int(t,values[count-11]); }
    gfx_draw_raw(TABLEX,GRAPHTOP-15,t,WHITE);
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,120,values,1,count,line,first_graph_year(market,count),"",0);
    for (n=0;n<JOBCOUNT;n++) { order[n]=n;total+=county->people[n]; }
    for (n=0;n<JOBCOUNT;n++) { for (m=n+1;m<JOBCOUNT;m++) { if (county->people[order[m]]>county->people[order[n]]) { swap=order[n];order[n]=order[m];order[m]=swap; } } }
    for (n=0,left=total;n<PIEJOBS;n++) { slices[n]=county->people[order[n]];left-=slices[n]; }
    slices[PIEJOBS]=bigger(left,0);
    y=GRAPHTOP+146;
    gfx_draw_raw(TABLEX,y,"What people do",GOLD);gfx_draw_raw(556,y,"People",GRAY);gfx_draw_raw(620,y,"Moved",GRAY);gfx_draw_raw(684,y,"Pay",GRAY);
    gfx_pie(TABLEX+52,y+70,50,slices,PIEJOBS+1,colors);
    for (n=0;n<=PIEJOBS;n++) {
        m=y+16+n*14;
        gfx_rect_fill(412,m,8,8,colors[n]);
        gfx_draw_raw(426,m,n==PIEJOBS?"Everybody else":job_table[order[n]].name,colors[n]);
        people=slices[n]/10;t[0]='\0';text_add_int(t,people);gfx_draw_raw(556,m,t,WHITE);
        if (n==PIEJOBS) { continue; }
        x=county->moved[order[n]]/10;t[0]='\0';if (x>0) { text_add(t,"+"); } text_add_int(t,x);
        gfx_draw_raw(620,m,x?t:"-",x>0?GREEN:x<0?RED:GRAY);
        x=county->pay[order[n]];t[0]='\0';text_add_int(t,x);text_add(t,x>=100?"% good":"%");
        gfx_draw_raw(684,m,t,x>=100?GREEN:x<60?RED:WHITE);
    }
    gfx_draw_raw(412,y+132,"Pay is out of every $100 it costs to live.",GRAY);
    y+=160;
    gfx_draw_raw(TABLEX,y,"Where their families are from",GOLD);
    for (n=0,x=TABLEX;n<KINDS;n++) {
        m=peoples.share[n]*474/1000;
        gfx_rect_fill(x,y+14,m,18,kind_colors[n]);x+=m;
    }
    for (n=0,m=0,x=TABLEX,y+=40;n<KINDS;n++) {
        if (peoples.share[n]<10) { continue; }
        gfx_rect_fill(x,y,8,8,kind_colors[n]);
        t[0]='\0';text_add(t,kind_names[n]);text_add(t," ");text_add_int(t,peoples.share[n]/10);text_add(t,"%");gfx_draw_raw(x+12,y,t,WHITE);
        if (++m%2) { x+=240; } else { x=TABLEX;y+=14; }
    }
    y+=(m%2)?20:6;
    t[0]='\0';text_add(t,market->growth>=0?"The town grew by ":"The town shrank by ");text_add_tenths(t,abs_val(market->growth));
    text_add(t,"% this year. Cheap food and good pay bring people in. Food past 150% of normal drives them out.");
    gfx_draw_wrapped(TABLEX,y,59,t,market->growth>=0?GREEN:ORANGE);
}

/* ─── your money ────────────────────────────────────────────────── */

/* right after the harvest. play_game puts the costs in again once the planting money's spent */
void money_record(struct game* game) {
    int parts[WORTHPARTS],index=keep_between(game->year-1800,0,GAMEYEARS-1);
    money_past.in[index]=this_year.income;money_past.out[index]=this_year.expenses;money_past.worth[index]=worth_parts(game,parts);
}

void gui_your_money(struct market* market) {
    int values[2*CHARTYEARSBACK],cash[MAXCROPS*GRAPHYEARS],parts[WORTHPARTS]={ 0,0,0,0,0 },n,x,y,high,count,all,first,last,most=1,total=0,good_years=0,wide;
    unsigned int line[2];
    char t[160];
    last=(market->history!=NULL)?market->history->year-1800:0; /* this year's isn't in until the harvest is */
    line[0]=GOLD;line[1]=GREEN;
    if (tab_game!=NULL) { total=worth_parts(tab_game,parts); }
    all=market_history(market,FIELDMONEY,cash);
    count=smaller(all,CHARTYEARSBACK);
    first=bigger(last-count+1,0);
    if (count<1) { gfx_draw_raw(GRAPHLEFT,GRAPHTOP,"Nothing yet. Come back after your first harvest.",GRAY);return; }
    for (n=0;n<count;n++) { values[n]=money_past.worth[smaller(first+n,GAMEYEARS-1)];values[count+n]=cash[all-count+n]; }
    x=legend_item(GRAPHLEFT,GRAPHTOP-15,GOLD,"What you're worth");legend_item(x,GRAPHTOP-15,GREEN,"Cash");
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,120,values,2,count,line,1800+first,"$",0);
    /* what came in and what went out, side by side */
    y=GRAPHTOP+158;high=76;
    x=legend_item(GRAPHLEFT,y-14,GREEN,"Income");legend_item(x,y-14,RED,"Costs");
    for (n=0;n<count;n++) { most=bigger(most,bigger(money_past.in[first+n],money_past.out[first+n]));good_years+=money_past.in[first+n]>money_past.out[first+n]; }
    gfx_rect(GRAPHLEFT,y,GRAPHW,high,WHITE);
    t[0]='\0';text_add(t,"$");text_add_int(t,most);gfx_draw_raw(GRAPHLEFT-6-8*(int)my_strlen(t),y,t,WHITE);
    gfx_draw_raw(GRAPHLEFT-22,y+high-8,"$0",WHITE);
    wide=smaller((GRAPHW-8)/count,30);
    for (n=0;n<count;n++) {
        x=GRAPHLEFT+4+n*(GRAPHW-8)/count;
        all=part_of(money_past.in[first+n],high-4,most);gfx_rect_fill(x,y+high-1-all,wide/2-1,all,GREEN);
        all=part_of(money_past.out[first+n],high-4,most);gfx_rect_fill(x+wide/2,y+high-1-all,wide/2-1,all,RED);
        if (year_fits(1800+first+n,count,GRAPHW-8)&&x>GRAPHLEFT+12) { int_to_str(1800+first+n,t);gfx_draw_raw(x-10,y+high+4,t,WHITE); }
    }
    y+=high+28;
    t[0]='\0';text_add(t,"You're worth $");text_add_int(t,total);gfx_draw_raw(TABLEX,y,t,GOLD);y+=16;
    for (n=0,most=1;n<WORTHPARTS;n++) { most=bigger(most,abs_val(parts[n])); }
    for (n=0;n<WORTHPARTS;n++) {
        gfx_draw_raw(TABLEX,y,worth_names[n],parts[n]?WHITE:GRAY);
        t[0]='\0';text_add_money(t,parts[n]);gfx_draw_raw(TABLEX+190,y,t,parts[n]<0?RED:parts[n]?WHITE:GRAY);
        gfx_rect_fill(TABLEX+260,y,part_of(abs_val(parts[n]),210,most),9,parts[n]<0?RED:worth_colors[n]);
        y+=16;
    }
    t[0]='\0';text_add(t,"You made more than you spent in ");text_add_int(t,good_years);text_add(t," of the last ");text_add_int(t,count);text_add(t,count==1?" year.":" years.");
    gfx_draw_wrapped(TABLEX,y+6,59,t,GRAY);
}

/* ─── food prices ───────────────────────────────────────────────── */

void gui_food_prices(struct market* market,struct crop* crops) {
    int values[MAXCROPS*GRAPHYEARS],count,n,y,pct,good,x,have,want;
    unsigned int line[1];
    struct crop *crop;
    char t[200];
    line[0]=RED;
    count=market_history(market,FIELDFOOD,values);
    t[0]='\0';text_add(t,"Food costs ");text_add_int(t,market->food_index);text_add(t,"% of normal");
    gfx_draw_raw(TABLEX,GRAPHTOP-15,t,market->food_index>140?RED:market->food_index<80?CYAN:WHITE);
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,130,values,1,count,line,first_graph_year(market,count),"",0);
    y=GRAPHTOP+160;
    gfx_draw_raw(TABLEX,y,"Which crops",GOLD);gfx_draw_raw(412,y,"Price next to normal",GRAY);gfx_draw_raw(620,y,"Grown / wanted",GRAY);
    y+=18;
    for (crop=crops,n=0;crop!=NULL&&n<MAXCROPS;crop=crop->next_crop,n++) {
        good=good_for_crop(crop);if (good==NOGOOD) { continue; }
        pct=crop->price*100/bigger(normal_price(good),1);
        gfx_draw_raw(TABLEX,y,crop->name,crop->color);
        gfx_rect_fill(412,y-1,150,10,NAVY);x=smaller(pct,200)*3/4;
        gfx_rect_fill(412,y-1,x,10,pct>120?RED:pct<80?CYAN:GREEN);
        gfx_vline(487,y-3,y+10,WHITE);
        t[0]='\0';text_add_int(t,pct);text_add(t,"%");gfx_draw_raw(570,y,t,WHITE);
        have=market->county.made[good];want=market->county.wanted[good];
        t[0]='\0';text_add_tenths(t,have/10);text_add(t," / ");text_add_tenths(t,want/10);
        gfx_draw_raw(620,y,t,have<want?ORANGE:GRAY);
        y+=17;
    }
    y+=8;
    t[0]='\0';
    text_add(t,market->food_index>140?"Food is dear, so rivals are plowing new land and people are moving out. Good time to grow it, bad time to feed a crew.":
        market->food_index<80?"Food is cheap, so people are moving in and some rivals are giving up. Hold crops back in the barn if you can.":
        "Food is about where it should be. Past 150% people start moving out. Under 80% more of them move in.");
    y=gfx_draw_wrapped(TABLEX,y,59,t,WHITE)+6;
    gfx_draw_wrapped(TABLEX,y,59,"The white mark is the normal price. Orange means the town wanted more than got grown. In loads.",GRAY);
}

/* ─── every crop on every farm ──────────────────────────────────── */

void gui_farm_choices(struct game* game,int y) {
    struct farm *farm;
    struct crop *crop;
    int n,x,row,best,pay[MAXCROPS],count=count_farms(game->farms),wide;
    char t[40];
    if (y+46+count*16>UIHINTY-20||watching||game->year>=game->last_year) { return; }
    for (crop=game->crops,n=0;crop!=NULL&&n<MAXCROPS;crop=crop->next_crop) { n++; }
    wide=smaller(690/bigger(n,1),84);
    gfx_draw_raw(UILEFT,y,"What every crop would pay on every farm next year",GOLD);y+=18;
    gfx_draw_raw(UILEFT,y,"Farm",GRAY);
    for (crop=game->crops,n=0;crop!=NULL&&n<MAXCROPS;crop=crop->next_crop,n++) { draw_cut(UILEFT+50+n*wide,y,crop->name,wide/8-1,crop->color); }
    y+=16;
    for (farm=game->farms;farm!=NULL;farm=farm->next_farm) {
        best=-1;
        for (crop=game->crops,n=0;crop!=NULL&&n<MAXCROPS;crop=crop->next_crop,n++) {
            pay[n]=can_plant(&game->items,game->effects,farm,crop,n)?crop_estimate(&game->items,game->effects,count,farm,farm,crop,n):-1;
            if (pay[n]>=0&&(best<0||pay[n]>pay[best])) { best=n; }
        }
        t[0]='\0';text_add_char(t,farm->name);gfx_draw_raw(UILEFT+8,y,t,WHITE);
        for (row=0;row<n;row++) {
            x=UILEFT+50+row*wide;
            if (row==best) { gfx_rect_fill(x-4,y-3,wide-6,14,COLRGB(20,70,30)); }
            t[0]='\0';text_add(t,"$");text_add_int(t,pay[row]);
            gfx_draw_raw(x,y,pay[row]<0?"no":t,pay[row]<0?GRAY:row==best?GREEN:WHITE);
        }
        y+=16;
    }
    gfx_draw_wrapped(UILEFT,y+8,90,"Green is the best one for that farm. \"no\" means its soil is out of what the crop needs, or bugs are waiting for it. If you plant the same thing everywhere, the price drops.",GRAY);
}

/* ─── wars on a timeline ────────────────────────────────────────── */

/* the tension line with a red stripe for every year of a war */
void gui_war_timeline(int y,int year) {
    int n,x,x_2,count=keep_between(year-1800+1,1,NATIONYEARS),high=86,wide=440,left=TABLEX+30,values[NATIONYEARS];
    unsigned int line[1];
    if (y+high+48>UIHINTY-14||count<2) { return; }
    gfx_draw_raw(TABLEX,y,"How tense the country was",GOLD);
    gfx_rect_fill(TABLEX+230,y,8,8,COLRGB(110,20,20));gfx_draw_raw(TABLEX+242,y,"War years",WHITE);
    y+=16;
    for (n=0;n<nation.conflict_count;n++) {
        x=left+4+(nation.conflict_start[n]-1800)*(wide-8)/(count-1);
        x_2=left+4+((nation.conflict_end[n]?nation.conflict_end[n]:year)-1800)*(wide-8)/(count-1);
        gfx_rect_fill(keep_between(x,left,left+wide-3),y,bigger(keep_between(x_2,left,left+wide-1)-x,2),high,COLRGB(110,20,20));
    }
    for (n=0;n<count;n++) { values[n]=nation.past_tension[n]; }
    line[0]=YELLOW;
    small_graph(left,y,wide,high,values,1,count,line,1800,"",0);
}

/* ═══ the Economy charts ════════════════════════════════════════════════ */

/*
The Economy screens, for how the whole town is doing. More has a button for them. Every line comes from what everybody in
town really made, bought and borrowed. county.c writes it all down every year.
- Real Wages: what it costs to get by, what people with a job make, and what that pay really buys.
- Lorenz Curve: the Lorenz curve and the Gini number.
- Laffer Curve: what the tariff would bring in at every rate.
- Yield Curve: long loans and short ones, and when it's upside down.
- Supply & Demand: the same curves, for the whole town at once.
- IS-LM Model: IS and LM, which cross at the interest rate and how much gets made.
- Solow Growth Model: More people, more machines, or better ways to do it.
- Cobweb: when everybody plants whatever was pricey last year.
- More Curves has a second page of them, for the ones with somebody's name on it: Engel, Kuznets, Okun, Beveridge, the
  possibilities curve, indifference curves, isoquants, a monopoly, the Keynesian cross, the J-curve and Malthus.
*/

#define ECONVIEWS 21
#define ECONPAGE 10     /* how many are on the first page */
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
#define ECONENGEL 11     /* the second page */
#define ECONKUZNETS 12
#define ECONOKUN 13
#define ECONBEVERIDGE 14
#define ECONPOSSIBLE 15
#define ECONTASTE 16
#define ECONISOQUANT 17
#define ECONMONOPOLY 18
#define ECONCROSS 19
#define ECONJCURVE 20
#define ECONMALTHUS 21
#define ECONSWITCH (ECONVIEWS+1) /* the button for the other page */
#define ECONROWS 13

const char* econ_labels[ECONVIEWS+1]={ "Back","Real Wages","Lorenz Curve","Laffer Curve","Yield Curve","AD-AS Model","IS-LM Model","Solow Growth Model","Cobweb Model","Monetary Standard","Balance of Trade",
    "Engel Curve","Kuznets Curve","Okun's Law","Beveridge Curve","Production Possibilities","Indifference Curves","Isoquants & Isocost","Monopoly Pricing","Keynesian Cross","J-Curve","Malthusian Trap" };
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
    x=legend_item(GRAPHLEFT-20,GRAPHTOP-15,RED,"Cost of living");x=legend_item(x,GRAPHTOP-15,GOLD,"Nominal wage");legend_item(x,GRAPHTOP-15,GREEN,"Real wage");
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,190,values,3,count,colors,eco->year[count-1],"",0);
    y=GRAPHTOP+216;
    t[0]='\0';text_add(t,"100 is ");text_add_int(t,eco->year[count-1]);text_add(t,". The real wage is ");text_add_int(t,abs_val(real-100));
    text_add(t,real>=100?"% higher than it was then.":"% lower than it was then.");
    y=econ_note(y,t,real>=100?GREEN:ORANGE);
    t[0]='\0';text_add(t,"The basket of goods 100 people live on costs ");text_add_dollars(t,eco->living[0]);text_add(t," a year. The average wage for 100 workers is ");text_add_dollars(t,eco->pay[0]);text_add(t,".");
    y=econ_note(y,t,WHITE)+4;
    gfx_draw_raw(TABLEX,y,"In the basket",GOLD);gfx_draw_raw(612,y,"Price next to normal",GRAY);y+=15;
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

const char* gini_word(int gini) { return gini<150?"Very low inequality":gini<300?"Low inequality":gini<500?"High inequality":gini<750?"Very high inequality":"Extreme inequality"; }

void gui_lorenz(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int across[JOBCOUNT+1],up[JOBCOUNT+1],values[2*ECONOMYYEARS],order[JOBCOUNT],n,k,y,x,count=eco->count,shown=0;
    unsigned int colors[2];
    char t[260];
    colors[0]=GOLD;colors[1]=CYAN;
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=216;p.high=196;p.x_low=0;p.x_high=1000;p.y_low=0;p.y_high=1000;
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Lorenz curve: cumulative share of income and of wealth",WHITE);
    plot_frame(&p,"%",10,"%",10);
    plot_line(&p,0,0,1000,1000,GRAY,1);
    for (k=0;k<2;k++) {
        lorenz(k?eco->cash:eco->earned,eco->people,across,up);
        for (n=1;n<=JOBCOUNT;n++) {
            plot_line(&p,across[n-1],up[n-1],across[n],up[n],colors[k],0);
            plot_dot(&p,across[n],up[n],4,colors[k]);
        }
    }
    gfx_draw_raw(p.left+8,p.top+10,"Perfect equality",GRAY);
    /* the top and the bottom of the line */
    x=592;y=GRAPHTOP;
    gfx_draw_raw(x,y,"Income per person",GOLD);y+=16;
    line_up_jobs(eco->earned,eco->people,order);
    for (n=JOBCOUNT-1;n>=0&&shown<12;n--) {
        if (eco->people[order[n]]<=0) { continue; }
        draw_cut(x,y,job_table[order[n]].name,15,WHITE);
        t[0]='\0';text_add_dollars(t,part_of(bigger(eco->earned[order[n]],0),10,eco->people[order[n]]));
        gfx_draw_raw(770-8*(int)my_strlen(t),y,t,GOLD);y+=15;shown++;
    }
    y=GRAPHTOP+226;
    x=legend_item(GRAPHLEFT,y,GOLD,"Income Gini");legend_item(x,y,CYAN,"Wealth Gini");y+=14;
    econ_years(eco->gini,count,values);econ_years(eco->gini_cash,count,values+count);
    graph_tenths=1;small_graph(GRAPHLEFT,y,GRAPHW,90,values,2,count,colors,eco->year[count-1],"",0);graph_tenths=0;
    y+=112;
    t[0]='\0';text_add(t,"Income Gini ");text_add_tenths(t,eco->gini[0]);text_add(t,". ");text_add(t,gini_word(eco->gini[0]));text_add(t,". Wealth Gini ");
    text_add_tenths(t,eco->gini_cash[0]);text_add(t,". ");text_add(t,gini_word(eco->gini_cash[0]));text_add(t,".");
    y=econ_note(y,t,WHITE);
    econ_note(y,"The Gini coefficient is the area between the Lorenz curve and the line of perfect equality, as a percent of everything under that line. 0 is perfect equality and 100 is perfect inequality. It only counts the gaps between jobs, so the real one is a bit higher.",GRAY);
}

/* ─── the tax curve ─────────────────────────────────────────────── */

void gui_tax_curve(int year) {
    struct plot p;
    int take[TAXPOINTS],trade[TAXPOINTS],n,x,y,best=0,now,rate=nation.tariff,spot;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Laffer curve: tariff revenue at every tariff rate",WHITE);
    if (!tariff_curve(year,take,trade)) { econ_note(GRAPHTOP,"There are no imports this year, so there's no tariff revenue at any rate.",GRAY);return; }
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
    x=legend_item(GRAPHLEFT-40,y,GOLD,"Revenue");x=legend_item(x,y,CYAN,"Imports");x=legend_item(x,y,GREEN,"Revenue-maximizing");legend_item(x,y,WHITE,"Now");
    y+=18;
    t[0]='\0';text_add(t,"The tariff is ");text_add_int(t,rate);text_add(t,"%, and revenue is ");text_add_int(t,now/10);text_add(t,"% of the maximum. The revenue-maximizing rate is about ");
    text_add_int(t,best*TAXSTEP);text_add(t,"%.");
    y=econ_note(y,t,WHITE);
    y=econ_note(y,rate>=(best+1)*TAXSTEP?"This is the prohibitive range: a lower tariff would raise revenue. Protectionists in Congress like it high anyway, since it keeps imports out.":
        rate<=(best-1)*TAXSTEP?"A higher tariff would still raise revenue, because the tax base shrinks slower than the rate goes up.":"That's about the peak of the curve.",rate>=(best+1)*TAXSTEP?ORANGE:GOLD);
    econ_note(y,"Revenue is the rate times the tax base, which is imports. A higher rate shrinks the base, and how fast depends on the price elasticity of imports. At 0% there's no rate and at a prohibitive rate there's no base. The y axis is percent of the maximum.",GRAY);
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
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Yield curve: the interest rate by loan maturity",WHITE);
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=150;p.x_low=0;p.x_high=20;p.y_low=0;p.y_high=most+10;
    plot_frame(&p,"",1,"%",10);
    for (n=0;n<YIELDPOINTS;n++) {
        if (n) { plot_line(&p,yield_years[n-1],then[n-1],yield_years[n],then[n],GRAY,1);plot_line(&p,yield_years[n-1],now[n-1],yield_years[n],now[n],eco->flipped[0]?RED:GOLD,0); }
        plot_dot(&p,yield_years[n],now[n],6,eco->flipped[0]?RED:GOLD);
    }
    y=GRAPHTOP+170;
    x=legend_item(GRAPHLEFT,y,eco->flipped[0]?RED:GOLD,"This year");legend_item(x,y,GRAY,"Last year");
    y+=24;
    x=legend_item(GRAPHLEFT,y,ORANGE,"1 year rate");x=legend_item(x,y,CYAN,"10 year rate");legend_item(x,y,RED,"Inverted");y+=14;
    for (n=0;n<count;n++) {
        if (!eco->flipped[count-1-n]) { continue; }
        flips++;
        x=GRAPHLEFT+4+n*(GRAPHW-8)/bigger(count-1,1);x_2=GRAPHLEFT+4+(n+1)*(GRAPHW-8)/bigger(count-1,1);
        gfx_rect_fill(x,y,smaller(x_2,GRAPHLEFT+GRAPHW-1)-x,120,COLRGB(110,20,20));
    }
    econ_years(eco->short_rate,count,values);econ_years(eco->long_rate,count,values+count);
    graph_tenths=1;small_graph(GRAPHLEFT,y,GRAPHW,120,values,2,count,colors,eco->year[count-1],"",0);graph_tenths=0;
    y+=142;
    t[0]='\0';text_add(t,"The 1 year rate is ");text_add_tenths(t,eco->short_rate[0]);text_add(t,"% and the 10 year rate is ");text_add_tenths(t,eco->long_rate[0]);text_add(t,"%. ");
    text_add(t,eco->flipped[0]?"The yield curve is inverted! Banks lend less next year, and a recession often follows.":"The curve is normal, with a positive term premium.");
    y=econ_note(y,t,eco->flipped[0]?RED:WHITE);
    t[0]='\0';text_add(t,"Lenders usually want a term premium for longer maturities. Tight credit raises short rates more than long ones, and that inverts the curve. It was inverted in ");
    text_add_int(t,flips);text_add(t," of the last ");text_add_int(t,count);text_add(t," years. Mortgages use the 10 year rate.");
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
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Aggregate demand and aggregate supply",WHITE);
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
    x=legend_item(GRAPHLEFT-40,y,CYAN,"AD");x=legend_item(x,y,ORANGE,"SRAS");x=legend_item(x,y,GREEN,"LRAS");x=legend_item(x,y,GRAY,"Last year");legend_item(x,y,YELLOW,"Past years");
    y+=18;
    more=per_mille(eco->bought[0]-eco->bought[last],bigger(eco->bought[last],1));off=per_mille(eco->level[0]-eco->hoped[0],bigger(eco->hoped[0],1));
    t[0]='\0';text_add(t,"Real spending is ");text_add_more(t,more,"higher","lower");text_add(t,"last year, and the price level is ");text_add_more(t,off,"higher","lower");text_add(t,"expected.");
    y=econ_note(y,t,WHITE);
    y=econ_note(y,abs_val(more)<=15?"Close to last year's equilibrium.":
        more<0&&off<0?"Negative demand shock: AD shifted left, so output and the price level both fell.":
        more<0?"Negative supply shock: SRAS shifted left, like after a bad harvest, so output fell while prices rose.":
        off<0?"Positive supply shock: SRAS shifted right, so output rose while prices fell.":
        "Positive demand shock: AD shifted right, so output and the price level both rose.",abs_val(more)<=15?GRAY:more<0?ORANGE:GREEN);
    econ_note(y,"X axis: real output. Y axis: the price level. Short-run aggregate supply (SRAS) slopes up because wages are set on expected prices, so surprise inflation makes hiring cheap. Long-run aggregate supply (LRAS) is potential output, which only depends on labor, capital and technology.",GRAY);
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
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"IS-LM: equilibrium interest rate and output",WHITE);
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
    x=legend_item(GRAPHLEFT-40,y,CYAN,"IS");x=legend_item(x,y,ORANGE,"LM");x=legend_item(x,y,YELLOW,"Past years");legend_item(x,y,WHITE,"Now");
    y+=18;
    point=output_at(bank,bank->rate+10,0)-eco->bought[0];
    t[0]='\0';text_add(t,"The interest rate is ");text_add_tenths(t,bank->rate);text_add(t,"% and real output demanded is $");text_add_int(t,eco->bought[0]);text_add(t,". ");
    if (point<0) { text_add(t,"A rate 1 point higher would crowd out about $");text_add_int(t,-point);text_add(t," of it."); }
    else { text_add(t,"Investment is almost perfectly interest-inelastic now, so IS is nearly vertical."); }
    y=econ_note(y,t,WHITE);
    y=econ_note(y,"IS is goods market equilibrium (investment = saving). It slopes down because lower rates raise investment.",CYAN);
    y=econ_note(y,"LM is money market equilibrium (liquidity preference = money supply). It slopes up because more output raises money demand.",ORANGE);
    econ_note(y,"They cross at the equilibrium. A bigger money supply shifts LM right. More autonomous investment shifts IS right.",GRAY);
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
    const char* names[3]={ "Labor","Capital","Productivity (TFP) & weather" };
    const unsigned int colors[3]={ CYAN,ORANGE,GREEN };
    int bars[GROWTHBARS][3],count=eco->count,n,k,x,y,up,down,most=50,least=0,top=GRAPHTOP,high=130,wide,zero,tall,bars_shown,total;
    int each,made,saved=0,sum_made=0,years,need,spot,last_made=0,last_spot=0,steady=0;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Growth accounting: what output growth came from, by decade",WHITE);
    if (count<GROWTHYEARS+1) { econ_note(GRAPHTOP,"This needs 10 years of data.",GRAY);return; }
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
    gfx_draw_raw(TABLEX,y,"Output per 100 workers",WHITE);gfx_draw_raw(560,y,"Investment, break-even",WHITE);y+=14;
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
    x=legend_item(GRAPHLEFT-40,y,GREEN,"Output");x=legend_item(x,y,ORANGE,"Investment");x=legend_item(x,y,RED,"Break-even investment");legend_item(x,y,WHITE,"Now");
    y+=15;
    t[0]='\0';text_add(t,"The savings rate is ");text_add_tenths(t,saved);text_add(t,"%. ");
    text_add(t,steady>1150?"Investment beats depreciation, so capital per worker is growing toward the steady state.":steady<870?"Investment is under break-even, so capital per worker is shrinking toward the steady state.":"Capital per worker is at the steady state.");
    text_add(t," X axis: capital per 100 workers. Capital has diminishing returns, so long-run growth only comes from productivity.");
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
        gfx_draw_raw(TABLEX,GRAPHTOP-15,"Cobweb model: no crop has had a price cycle yet",WHITE);
        y=econ_note(y,"With adaptive expectations, farmers plant based on last year's price. A high price brings a surplus, the surplus crashes the price, and the low price brings a shortage. The path spirals around the equilibrium like a cobweb. It shows up here when it happens.",GRAY)+6;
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
    t[0]='\0';text_add(t,eco->cob_left?"has been in a cobweb cycle since ":"had a cobweb cycle from ");text_add_int(t,eco->cob_start);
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
    x=legend_item(GRAPHLEFT,y,YELLOW,"Price and quantity");if (eco->cob_left) { legend_item(x,y,CYAN,"Demand this year"); }
    y+=18;
    t[0]='\0';text_add(t,"X axis: quantity in loads. Y axis: price. ");
    if (eco->cob_left) { text_add(t,"It has about ");text_add_int(t,eco->cob_left);text_add(t,eco->cob_left==1?" year left. ":" years left. "); }
    text_add(t,county->price[good]>=normal_price(good)?"The price is above equilibrium, so ":"The price is below equilibrium, so ");
    text_add(t,county->price[good]>=normal_price(good)?"farmers overplant next and it falls.":"farmers underplant next and it rises.");
    if (eco->cob_left) { y=econ_note(y,t,GOLD);y=econ_note(y,"Plant it when the price is low, and sell into the shortage.",GREEN); }
    else { y=econ_note(y,"X axis: quantity in loads. Y axis: price. The cycle converged, so it's back at equilibrium.",GOLD); }
    t[0]='\0';text_add(t,"This has happened ");text_add_int(t,eco->cob_count);text_add(t,eco->cob_count==1?" time":" times");
    text_add(t," here. The cycle is damped when demand is more elastic than supply.");
    econ_note(y,t,GRAY);
}

/* ─── the Economy screen ────────────────────────────────────────── */

/* ═══ gold and silver charts ════════════════════════════════════════════ */

/* the money page and the trade page. Economy has a button for both */

/* the last 60 years there are numbers for. Returns how many */
int mint_years(int year,int* first) {
    int count=keep_between(year-1800+1,1,NATIONYEARS);
    if (count>1&&!mint.past_pound[count-1]) { count--; }
    *first=1800+bigger(count-60,0);
    return count-(*first-1800);
}

void gui_mint(int year) {
    int first,count=mint_years(year,&first),n,y,side[3],line[NATIONYEARS*2],x;
    const unsigned int law_colors[3]={ GOLD,WHITE,GREEN };
    unsigned int colors[2];
    char t[300];
    line[0]=0;
    for (n=0;n<count;n++) { line[n]=100+mint.past_extra[first-1800+n]/10;line[count+n]=100+(mint.past_extra[first-1800+n]+nation.past_war[first-1800+n])/10; }
    colors[0]=GREEN;colors[1]=RED;
    x=legend_item(GRAPHLEFT-20,GRAPHTOP-15,GREEN,"Price level from money");legend_item(x,GRAPHTOP-15,RED,"plus wars");
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,120,line,2,count,colors,first,"",80);
    /* which money it was, every year */
    for (n=0;n<count;n++) { gfx_rect_fill(GRAPHLEFT+4+n*(GRAPHW-8)/count,GRAPHTOP+137,(GRAPHW-8)/count+1,8,law_colors[mint.past_law[first-1800+n]]); }
    y=GRAPHTOP+150;
    x=legend_item(GRAPHLEFT-20,y,GOLD,"Gold");x=legend_item(x,y,WHITE,"Bimetallic");x=legend_item(x,y,GREEN,"Fiat");gfx_draw_raw(x,y,"100 = gold standard",GRAY);
    for (n=0;n<count;n++) { line[n]=mint.past_silver[first-1800+n];line[count+n]=160; }
    colors[0]=WHITE;colors[1]=GOLD;
    y=GRAPHTOP+180;
    x=legend_item(GRAPHLEFT-20,y-14,WHITE,"Market gold-silver ratio");legend_item(x,y-14,GOLD,"Mint ratio");
    graph_tenths=1;small_graph(GRAPHLEFT,y,GRAPHW,70,line,2,count,colors,first,"",120);graph_tenths=0;
    y+=92;
    t[0]='\0';text_add(t,"The US has been on ");text_add(t,mint.law==MONEYGOLD?"the gold standard":mint.law==MONEYSILVER?"a bimetallic standard":"fiat money");text_add(t," since ");text_add_int(t,mint.since);
    text_add(t,". Specie reserves back ");text_add_int(t,mint.backing);text_add(t,"% of the paper money. A $10 gold coin costs $");text_add_int(t,coin_price());text_add(t,".");
    y=econ_note(y,t,WHITE);
    t[0]='\0';
    if (mint.law==MONEYSILVER&&mint.silver>165) { text_add(t,"Gresham's law: the mint overvalues silver, so silver gets coined and gold gets hoarded. The money supply grows and so do prices."); }
    else if (mint.law==MONEYSILVER) { text_add(t,"The mint ratio is close to the market ratio, so both metals circulate."); }
    else if (mint.law==MONEYGOLD) { text_add(t,"Gold stock limits the money supply. When output grows faster than gold mining, there's deflation."); }
    else { text_add(t,"There's no convertibility to limit the money supply. Inflation helps debtors and hurts savers."); }
    y=econ_note(y,t,GRAY)+2;
    gfx_draw_raw(TABLEX,y,"Which standard people want",GOLD);y+=14;
    money_sides(price_change_rate(),side);
    for (n=0;n<3;n++) {
        gfx_draw_raw(TABLEX,y,money_laws[n],law_colors[n]);gfx_rect_fill(TABLEX+130,y,side[n]*2,9,law_colors[n]);
        t[0]='\0';text_add_int(t,side[n]);text_add(t,"%");if (n==mint.law) { text_add(t,"  now"); } gfx_draw_raw(TABLEX+140+side[n]*2,y,t,WHITE);y+=13;
    }
    econ_note(y+2,"Inflation makes people want gold. Deflation raises the real burden of debt, so then they want silver or fiat money.",GRAY);
}

void text_add_millions(char* t,int millions) { text_add(t,"$");if (millions>=1000) { text_add_tenths(t,millions/100);text_add(t," billion"); } else { text_add_int(t,millions);text_add(t," million"); } }

void gui_abroad(int year) {
    int first,count=mint_years(year,&first),n,i,y,line[NATIONYEARS*2],x,base=trade_millions(year),gap;
    unsigned int colors[2];
    char t[300];
    line[0]=0;
    for (n=0;n<count;n++) { line[n]=mint.past_sold[first-1800+n]/10;line[count+n]=mint.past_bought[first-1800+n]/10; }
    colors[0]=GREEN;colors[1]=ORANGE;
    x=legend_item(GRAPHLEFT-20,GRAPHTOP-15,GREEN,"Exports");x=legend_item(x,GRAPHTOP-15,ORANGE,"Imports");gfx_draw_raw(x,GRAPHTOP-15,"100 is a normal year",GRAY);
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,96,line,2,count,colors,first,"",0);
    for (n=0;n<count;n++) { line[n]=mint.past_pound[first-1800+n]/10; }
    colors[0]=CYAN;y=GRAPHTOP+132;
    n=coin;coin=COINDOLLARS;legend_item(GRAPHLEFT-20,y-14,CYAN,"Exchange rate: US dollars per British pound");
    graph_tenths=1;small_graph(GRAPHLEFT,y,GRAPHW,70,line,1,count,colors,first,"$",30);graph_tenths=0;coin=n;
    y+=92;
    gap=base*(mint.sold-mint.bought)/1000;
    t[0]='\0';text_add(t,"Exports are ");text_add_millions(t,base*mint.sold/1000);text_add(t," and imports are ");text_add_millions(t,base*mint.bought/1000);text_add(t,". ");
    if (paper_now()) { text_add(t,"US dollars aren't convertible to gold, so the exchange rate floats."); }
    else if (gap<0) { text_add(t,"That's a trade deficit. Gold flows out to settle it, and the money supply shrinks."); }
    else { text_add(t,"That's a trade surplus. Gold flows in to settle it, and the price level rises."); }
    y=econ_note(y,t,WHITE)+2;
    gfx_draw_raw(TABLEX,y,"Buyer",GOLD);gfx_draw_raw(TABLEX+76,y,"Share",GRAY);gfx_draw_raw(TABLEX+130,y,"Tariff on crops",GRAY);gfx_draw_raw(TABLEX+276,y,"Mostly wants",GRAY);y+=14;
    for (n=0;n<PARTNERS;n++) {
        gfx_draw_raw(TABLEX,y,partner_table[n].name,partner_table[n].color);
        t[0]='\0';text_add_int(t,partner_table[n].share);text_add(t,"%");gfx_draw_raw(TABLEX+76,y,t,WHITE);
        gfx_rect_fill(TABLEX+130,y,100,9,NAVY);gfx_rect_fill(TABLEX+130,y,smaller(mint.duty[n]*2,100),9,mint.duty[n]>=30?RED:mint.duty[n]>=18?ORANGE:GREEN);
        t[0]='\0';text_add_int(t,mint.duty[n]);text_add(t,"%");gfx_draw_raw(TABLEX+236,y,t,WHITE);
        t[0]='\0';for (i=0;i<2;i++) { if (i) { text_add(t,", "); } text_add(t,good_table[partner_table[n].buys[i]].name); }
        gfx_draw_raw(TABLEX+276,y,t,GRAY);
        if (mint.mad[n]&&year-mint.mad[n]<=8) { gfx_draw_raw(TABLEX+424,y,"Mad",RED); }
        y+=13;
    }
    t[0]='\0';text_add(t,"Our tariff is ");text_add_int(t,nation.tariff);text_add(t,"%. When it goes over 20%, they tax our crops back, and crops sell for less back east.");
    if (mint.corn_law) { text_add(t," Britain repealed its Corn Laws in ");text_add_int(t,mint.corn_law);text_add(t,"."); }
    econ_note(y+2,t,GRAY);
}

/* ═══ curves with somebody's name on them ═══════════════════════════════ */

/* Every dot is a year, or a job, that really happened in this town. They don't always line up like they do in the book */

/* the years as one line that wanders around. xs and ys are newest first. The older it is, the darker */
void year_path(const struct plot* p,const struct economy* eco,const int* xs,const int* ys,int count,unsigned int color) {
    int n,k,x,y,put=0,put_x[ECONOMYYEARS],put_y[ECONOMYYEARS];
    char t[12];
    for (n=count-1;n>=0;n--) {
        if (n<count-1) { plot_line(p,xs[n+1],ys[n+1],xs[n],ys[n],n>count/2?shade(shade(color)):n>5?shade(color):color,0); }
        plot_dot(p,xs[n],ys[n],n?4:7,n?color:WHITE);
    }
    for (n=0;n<count;n++) {
        if (n&&n!=count-1&&eco->year[n]%10) { continue; }
        x=keep_between(plot_x(p,xs[n])+6,p->left+2,p->left+p->wide-36);y=keep_between(plot_y(p,ys[n])-10,p->top+2,p->top+p->high-10);
        /* not on top of another one */
        for (k=0;k<put&&(abs_val(put_x[k]-x)>=36||abs_val(put_y[k]-y)>=10);k++) { }
        if (k<put) { continue; }
        put_x[put]=x;put_y[put++]=y;
        t[0]='\0';text_add_int(t,eco->year[n]);gfx_draw_raw(x,y,t,n?GRAY:WHITE);
    }
}
/* a box big enough for all of them, with a little room around it */
void plot_around(struct plot* p,const int* xs,const int* ys,int count) {
    int n,room;
    p->left=GRAPHLEFT;p->top=GRAPHTOP;p->wide=GRAPHW;p->high=270;
    p->x_low=p->x_high=xs[0];p->y_low=p->y_high=ys[0];
    for (n=1;n<count;n++) { p->x_low=smaller(p->x_low,xs[n]);p->x_high=bigger(p->x_high,xs[n]);p->y_low=smaller(p->y_low,ys[n]);p->y_high=bigger(p->y_high,ys[n]); }
    room=(p->x_high-p->x_low)/12+1;p->x_high+=room;p->x_low=p->x_low>=0?bigger(p->x_low-room,0):p->x_low-room;
    room=(p->y_high-p->y_low)/12+1;p->y_high+=room;p->y_low=p->y_low>=0?bigger(p->y_low-room,0):p->y_low-room;
}
/* The straight line that goes closest to all the dots. Returns how much y goes up for every 100 of x, and middle_x and
middle_y are on it */
int best_line(const int* xs,const int* ys,int count,int* middle_x,int* middle_y) {
    int n,dx,dy,top=0,under=0,scale=1,most=1,sum_x=0,sum_y=0;
    for (n=0;n<count;n++) { sum_x+=xs[n];sum_y+=ys[n]; }
    sum_x/=bigger(count,1);sum_y/=bigger(count,1);
    for (n=0;n<count;n++) { most=bigger(most,bigger(abs_val(xs[n]-sum_x),abs_val(ys[n]-sum_y))); }
    while (most/scale>1000) { scale*=2; } /* so the squares fit in an int */
    for (n=0;n<count;n++) { dx=(xs[n]-sum_x)/scale;dy=(ys[n]-sum_y)/scale;top+=dx*dy/8;under+=dx*dx/8; }
    *middle_x=sum_x;*middle_y=sum_y;
    if (under<1) { return 0; }
    return under>100000?top/(under/100):bigger(-1000,smaller(1000,top>20000000||top<-20000000?top/under*100:top*100/under));
}
void plot_slope(const struct plot* p,int slope,int x,int y,unsigned int color) {
    int n,at,last_x=0,last_y=0,to;
    for (n=0;n<=40;n++) {
        at=p->x_low+part_of(p->x_high-p->x_low,n,40);to=y+part_of(at-x,slope,100);
        if (n) { plot_line(p,last_x,last_y,at,to,color,1); }
        last_x=at;last_y=to;
    }
}
int curve_soon(const struct economy* eco,int years) {
    char t[80];
    if (eco->count>=years) { return 0; }
    t[0]='\0';text_add(t,"This one needs ");text_add_int(t,years);text_add(t," harvests to look back on.");econ_note(GRAPHTOP,t,GRAY);
    return 1;
}

/* ─── how much of it goes to food ───────────────────────────────── */

/* cents one person's food costs, for a person who gets all of it */
int food_cents(const struct county* county) {
    int n,rest=county->bank.eco.living[0];
    for (n=0;n<NEEDCOUNT;n++) { if (county->have[need_table[n].good]) { rest-=need_for(n,CLASSPOOR)*county->price[need_table[n].good]; } }
    return bigger(rest/100,1);
}
void gui_engel(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int order[JOBCOUNT],n,job,count=0,x,y,xs[JOBCOUNT],ys[JOBCOUNT],jobs[JOBCOUNT],food=food_cents(county);
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Engel curve: food's share of the budget, by job",WHITE);
    line_up_jobs(county->spent,eco->people,order);
    for (n=0;n<JOBCOUNT;n++) {
        job=order[n];
        if (eco->people[job]<20||!county->fed[job]||part_of(county->spent[job],10,eco->people[job])<10) { continue; }
        x=part_of(county->spent[job],10,eco->people[job]);
        /* rich people eat a little better, and nobody can eat more than they paid for */
        y=per_mille(part_of(food,county->fed[job]*(job==JOBRICHFOLKS?120:100)/100,100),bigger(x,1));
        xs[count]=x/10;ys[count]=smaller(y,1000);jobs[count++]=job;
    }
    if (!count) { return; }
    plot_around(&p,xs,ys,count);p.x_low=0;p.y_low=0;p.y_high=1000;
    plot_frame(&p,"$",10,"%",10);
    for (n=0;n<count;n++) {
        if (n) { plot_line(&p,xs[n-1],ys[n-1],xs[n],ys[n],GOLD,0); }
        plot_dot(&p,xs[n],ys[n],6,job_color(jobs[n]));
        t[0]='\0';text_add_int(t,ys[n]/10);text_add(t,"% of what they spend goes to food.");
        add_tip(plot_x(&p,xs[n])-6,plot_y(&p,ys[n])-6,12,12,job_table[jobs[n]].name,t);
    }
    gfx_draw_raw(keep_between(plot_x(&p,xs[count-1])-8*(int)my_strlen(job_table[jobs[count-1]].name)-6,p.left+2,770),plot_y(&p,ys[count-1])+8,job_table[jobs[count-1]].name,WHITE);
    gfx_draw_raw(plot_x(&p,xs[0])+10,plot_y(&p,ys[0])+8,job_table[jobs[0]].name,WHITE);
    y=GRAPHTOP+300;
    y=econ_note(y,"X axis: total spending per person per year. Y axis: food's budget share. Point at a dot to see which job it is.",WHITE);
    t[0]='\0';text_add(t,"The lowest spenders have a food budget share of ");text_add_int(t,ys[0]/10);text_add(t,"%, and the highest have ");text_add_int(t,ys[count-1]/10);text_add(t,"%.");
    y=econ_note(y,t,GOLD);
    econ_note(y,"Engel's law (1857): food's income elasticity of demand is under 1, so its budget share falls as income rises. Food is a necessity, not a luxury good.",GRAY);
}

/* ─── richer and less even, and then more even again ────────────── */

void gui_kuznets(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int n,k,count=eco->count,xs[ECONOMYYEARS],y,rank,sum[3],many[3];
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Kuznets curve: inequality against output per worker",WHITE);
    if (curve_soon(eco,9)) { return; }
    for (n=0;n<count;n++) { xs[n]=part_of(eco->made[n],1000,bigger(eco->workers[n],1)); }
    plot_around(&p,xs,eco->gini,count);
    plot_frame(&p,"$",100,"",10);
    year_path(&p,eco,xs,eco->gini,count,GOLD);
    y=econ_note(GRAPHTOP+300,"X axis: real output per worker, in constant prices. Y axis: the income Gini coefficient.",WHITE);
    /* the years in three groups, by how much a worker made */
    for (k=0;k<3;k++) { sum[k]=many[k]=0; }
    for (n=0;n<count;n++) {
        for (k=0,rank=0;k<count;k++) { rank+=xs[k]<xs[n]||(xs[k]==xs[n]&&k<n); }
        sum[rank*3/count]+=eco->gini[n];many[rank*3/count]++;
    }
    for (k=0;k<3;k++) { sum[k]/=bigger(many[k],1); }
    t[0]='\0';text_add(t,"The average Gini is ");text_add_tenths(t,sum[0]);text_add(t," in low-output years, ");text_add_tenths(t,sum[1]);text_add(t," in middle ones and ");text_add_tenths(t,sum[2]);text_add(t," in high ones. ");
    text_add(t,sum[1]>=sum[0]+7&&sum[1]>=sum[2]+7?"That's an inverted U.":sum[2]>=sum[0]+7?"Inequality is still rising with output.":sum[0]>=sum[2]+7?"Inequality falls as output rises.":"There's no clear pattern here.");
    y=econ_note(y,t,GOLD);
    econ_note(y,"The Kuznets hypothesis is an inverted U. Industrialization raises returns to capital first, so inequality grows, and then labor moves to high-wage sectors and it falls. The evidence for it is mixed.",GRAY);
}

/* ─── work and growth ───────────────────────────────────────────── */

void gui_okun(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int n,count=eco->count-1,xs[ECONOMYYEARS],ys[ECONOMYYEARS],y,x,slope,mid_x,mid_y;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Okun's law: unemployment change against output growth",WHITE);
    if (curve_soon(eco,8)) { return; }
    for (n=0;n<count;n++) {
        xs[n]=keep_between(per_mille(eco->made[n]-eco->made[n+1],bigger(eco->made[n+1],1)),-400,400);
        ys[n]=eco->drifters[n]-eco->drifters[n+1];
    }
    slope=best_line(xs,ys,count,&mid_x,&mid_y);
    plot_around(&p,xs,ys,count);
    plot_frame(&p,"%",10,"%",10);
    plot_line(&p,p.x_low,0,p.x_high,0,GRAY,0);plot_line(&p,0,p.y_low,0,p.y_high,GRAY,0);
    plot_slope(&p,slope,mid_x,mid_y,GOLD);
    for (n=count-1;n>=0;n--) {
        plot_dot(&p,xs[n],ys[n],n?5:7,n?ys[n]>0?ORANGE:GREEN:WHITE);
        t[0]='\0';text_add_int(t,eco->year[n]);add_tip(plot_x(&p,xs[n])-5,plot_y(&p,ys[n])-5,10,10,t,ys[n]>0?"Unemployment rose this year.":"Unemployment fell or stayed flat this year.");
    }
    y=GRAPHTOP+300;
    x=legend_item(GRAPHLEFT-40,y,ORANGE,"Unemployment rose");x=legend_item(x,y,GREEN,"Fell or flat");legend_item(x,y,GOLD,"Trend line");
    y=econ_note(y+16,"X axis: real output growth. Y axis: change in the unemployment rate, in points. Drifters are the unemployed.",WHITE);
    t[0]='\0';
    if (slope<0) { text_add(t,"The trend: 10% output growth goes with an unemployment rate ");text_add_tenths(t,-slope);text_add(t," points lower."); }
    else if (!slope) { text_add(t,"The trend line is flat here, so output growth hardly moves unemployment."); }
    else { text_add(t,"The trend slopes the wrong way here. Growth brings in-migration, so the labor force grows faster than employment."); }
    y=econ_note(y,t,GOLD);
    econ_note(y,"Okun's law is an inverse relationship between output growth and unemployment. In farm towns harvests move output without moving employment, so the correlation is weak.",GRAY);
}

void gui_beveridge(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int count=smaller(eco->count,30),y;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Beveridge curve: vacancy rate against unemployment rate",WHITE);
    if (curve_soon(eco,4)) { return; }
    plot_around(&p,eco->drifters,eco->openings,count);
    plot_frame(&p,"%",10,"%",10);
    year_path(&p,eco,eco->drifters,eco->openings,count,CYAN);
    y=econ_note(GRAPHTOP+300,"X axis: unemployment rate. Y axis: vacancy rate. Vacancies are estimated from jobs that pay well above the cost of living, since a wage premium means a labor shortage.",WHITE);
    t[0]='\0';text_add(t,"Unemployment is ");text_add_tenths(t,eco->drifters[0]);text_add(t,"% and the vacancy rate is ");text_add_tenths(t,eco->openings[0]);text_add(t,"%. ");
    text_add(t,eco->openings[0]>eco->drifters[0]?"It's a tight labor market.":"It's a slack labor market.");
    y=econ_note(y,t,GOLD);
    econ_note(y,"Moving along the curve is the business cycle. An outward shift means structural unemployment: vacancies and unemployed workers at the same time, but a worse match between them.",GRAY);
}

/* ─── what the town could make ──────────────────────────────────── */

void gui_possible(struct county* county) {
    struct plot p;
    int n,good,crops=0,goods=0,could=0,farm=0,shop=0,last_x=0,last_y=0,x,y,share,root_farm,root_shop,part,run;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Production possibilities frontier (PPF)",WHITE);
    for (n=0;n<JOBCOUNT;n++) {
        good=job_table[n].makes;
        if (n==JOBDRIFTERS||n==JOBRICHFOLKS||county->people[n]<=0) { continue; }
        if (is_workshop(n)) {
            if (!county->open[n]||good<0) { continue; }
            run=keep_between(county->run[n],10,100);x=county->made[good]/100*normal_price(good);
            goods+=x;could+=part_of(x,100,run);shop+=county->people[n];
        } else { farm+=county->people[n]; }
    }
    for (good=0;good<GOODCOUNT;good++) { if (good_table[good].is_crop) { crops+=county->made[good]/100*normal_price(good); } }
    if (!farm||!shop||!crops||!could) { econ_note(GRAPHTOP,"There's no manufacturing in town yet, so there's no trade-off to draw.",GRAY);return; }
    /* two thirds of anything comes from the people doing it, the same as in the Solow model. share is out of 1000 */
    share=keep_between(per_mille(farm,farm+shop),20,980);root_farm=cube_root(share);root_shop=cube_root(1000-share);
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=270;p.x_low=p.y_low=0;
    p.x_high=part_of(part_of(crops,794,root_farm),794,root_farm);p.y_high=part_of(part_of(could,794,root_shop),794,root_shop);
    plot_frame(&p,"$",1,"$",1);
    for (n=0;n<=50;n++) {
        part=cube_root(n*20);x=part_of(part_of(crops,part,root_farm),part,root_farm);
        part=cube_root(1000-n*20);y=part_of(part_of(could,part,root_shop),part,root_shop);
        if (n) { plot_line(&p,last_x,last_y,x,y,GREEN,0); }
        last_x=x;last_y=y;
    }
    plot_line(&p,crops,0,crops,goods,WHITE,1);plot_line(&p,0,goods,crops,goods,WHITE,1);
    plot_dot(&p,crops,could,6,GREEN);plot_dot(&p,crops,goods,7,WHITE);
    y=econ_note(GRAPHTOP+300,"X axis: crop output. Y axis: workshop output. Both are at normal prices.",WHITE);
    t[0]='\0';run=per_hundred(goods,could);
    if (run>=97) { text_add(t,"The white dot is this year. It's on the frontier, so production is efficient and more of one good has an opportunity cost in the other."); }
    else { text_add(t,"The white dot is this year. Workshop capacity utilization is ");text_add_int(t,run);text_add(t,"%, so production is inside the frontier and inefficient."); }
    y=econ_note(y,t,GOLD);
    econ_note(y,"The slope is the marginal rate of transformation. It's bowed out because labor has diminishing marginal returns, so opportunity cost rises. More labor, capital or technology shifts the frontier out.",GRAY);
}

/* ─── what somebody would rather have ───────────────────────────── */

/* A curve through x and y where they'd be just as happy with anything on it. food is out of 100, how much of their money
they like to put in food */
void same_happy(const struct plot* p,int x,int y,int food,unsigned int color) {
    int way,at,up,step=bigger((p->x_high-p->x_low)/200,1),next;
    for (way=-1;way<=1;way+=2) {
        at=x*100;up=y*100;
        while (at>step*100&&at<p->x_high*100&&up<p->y_high*120&&up>0) {
            next=up-way*part_of(up,step*100*food/(100-food),bigger(at,1));
            if (next<=0) { break; }
            plot_line(p,at/100,up/100,at/100+way*step,next/100,color,0);
            at+=way*step*100;up=next;
        }
    }
}
void gui_taste(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int food=food_cents(county),other=bigger(eco->living[0]/100-food,1),pay=bigger(eco->pay[0]/100,1),was,x,y,share,line;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Indifference curves and the budget constraint",WHITE);
    /* both are out of 100, for what one person needs in a year. Food comes first, and what's left over is for the rest */
    share=keep_between(per_hundred(smaller(food,pay*85/100),pay),30,85);
    x=per_hundred(part_of(pay,share,100),food);y=per_hundred(part_of(pay,100-share,100),other);
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=270;p.x_low=p.y_low=0;p.x_high=per_hundred(pay,food)*11/10;p.y_high=per_hundred(pay,other)*11/10;
    plot_frame(&p,"%",1,"%",1);
    same_happy(&p,x*8/10,bigger(y*8/10,1),share,shade(CYAN));same_happy(&p,x,bigger(y,1),share,CYAN);same_happy(&p,x*12/10,y*12/10,share,shade(CYAN));
    line=per_hundred(pay,food);plot_line(&p,0,per_hundred(pay,other),line,0,GOLD,0);
    if (eco->count>1) { was=per_hundred(part_of(eco->pay[1],eco->living[0],bigger(eco->living[1],1))/100,pay);plot_line(&p,0,per_hundred(pay,other)*was/100,line*was/100,0,ORANGE,1); }
    plot_dot(&p,x,y,7,WHITE);
    y=GRAPHTOP+300;
    line=legend_item(GRAPHLEFT-40,y,GOLD,"Budget line");line=legend_item(line,y,ORANGE,"Last year");line=legend_item(line,y,CYAN,"Indifference");legend_item(line,y,WHITE,"Optimum");
    y=econ_note(y+16,"X axis: food. Y axis: all other goods. 100% is what one person needs for subsistence.",WHITE);
    t[0]='\0';text_add(t,"Subsistence food costs ");text_add_dollars(t,food);text_add(t," a year and other goods cost ");text_add_dollars(t,other);text_add(t,". The average wage is ");text_add_dollars(t,pay);text_add(t,".");
    y=econ_note(y,t,GOLD);
    econ_note(y,"Every bundle on one indifference curve has equal utility. Utility is maximized where the budget line is tangent to the highest curve it reaches. There the marginal rate of substitution equals the price ratio.",GRAY);
}

/* ─── people or machines ────────────────────────────────────────── */

void gui_isoquant(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int xs[ECONOMYYEARS],n,k,count=eco->count,x,y,last_x,last_y,people=bigger(eco->workers[0]/10,1),machines=bigger(eco->machines[0],1),part,steep,curve;
    const int more[3]={ 85,100,115 };
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Isoquants and isocost: labor against capital",WHITE);
    if (curve_soon(eco,3)) { return; }
    for (n=0;n<count;n++) { xs[n]=eco->workers[n]/10; }
    plot_around(&p,xs,eco->machines,count);
    p.x_low=0;p.y_low=0;p.x_high=bigger(p.x_high,people*17/10);p.y_high=bigger(p.y_high,machines*2);
    plot_frame(&p,"",1,"$",1);
    for (k=0;k<3;k++) {
        last_x=last_y=0;
        for (n=0;n<=60;n++) {
            /* machines count for a third, so with half the people it takes four times the machines */
            x=people*2/5+part_of(p.x_high-people*2/5,n,60);if (x<1) { continue; }
            part=per_hundred(people*more[k]/100,x);y=part_of(machines*more[k]/100,part*part,10000);
            if (last_x) { plot_line(&p,last_x,last_y,x,y,k==1?GREEN:shade(GREEN),0); }
            last_x=x;last_y=y;
        }
    }
    /* what else they could have for the same money. steep is how many dollars of machines a worker costs as much as, in
    hundredths. Machines cost the interest and the wear */
    steep=bigger(part_of(eco->pay[0]/bigger(eco->level[0],1),1000,eco->long_rate[0]+MACHINEWEAR*10),1);
    for (n=0;n<=40;n++) {
        if (steep/100>=p.y_high/bigger(p.x_high,1)) { y=part_of(p.y_high,n,40);x=people+part_of(machines-y,100,steep); }
        else { x=part_of(p.x_high,n,40);y=machines+part_of(people-x,steep,100); }
        if (n) { plot_line(&p,last_x,last_y,x,y,GOLD,1); }
        last_x=x;last_y=y;
    }
    year_path(&p,eco,xs,eco->machines,count,ORANGE);
    y=GRAPHTOP+300;
    x=legend_item(GRAPHLEFT-40,y,GREEN,"Isoquants");x=legend_item(x,y,GOLD,"Isocost line");legend_item(x,y,ORANGE,"Actual inputs");
    y=econ_note(y+16,"X axis: labor (employed workers). Y axis: the capital stock (machines and buildings).",WHITE);
    t[0]='\0';text_add(t,"The capital-labor ratio is ");text_add_dollars(t,part_of(machines,100,people));text_add(t," per worker. It was ");
    text_add_dollars(t,part_of(eco->machines[count-1],100,bigger(xs[count-1],1)));text_add(t," in ");text_add_int(t,eco->year[count-1]);text_add(t,".");
    curve=bigger(part_of(machines,200,people),1); /* how steep the isoquant is there */
    text_add(t,steep>curve*5/4?" The isocost line is steeper than the isoquant, so capital is cheap next to wages.":steep<curve*4/5?" The isocost line is flatter than the isoquant, so labor is cheap next to capital.":" The two are about tangent, so costs are minimized.");
    y=econ_note(y,t,GOLD);
    econ_note(y,"Output is constant along an isoquant. Costs are minimized where the isocost line is tangent to it, so the marginal rate of technical substitution equals the wage over the cost of capital (interest and depreciation). Higher wages cause capital deepening.",GRAY);
}

/* ─── one company that has all of it ────────────────────────────── */

/* what's left for the one company at a price, after merchants bring in theirs. price is in tenths of a dollar */
int left_for(struct county* county,int good,int tenths) {
    int wanted=town_curve(county,good,tenths,0);
    return bigger(wanted-bring_in(good,tenths,wanted,tariff_pct),0);
}
#define MONOSTEPS 60 /* how many prices it tries */
void gui_monopoly(struct county* county) {
    struct plot p;
    int n,job=-1,good,taken=0,cost,loads[MONOSTEPS],price[MONOSTEPS],count=0,x,y,gain,last_x=0,last_y=0,best=-1,fair=-1,held=0,least,low,high,big;
    char t[400];
    for (n=0;n<JOBCOUNT;n++) {
        if (county->trust_pick[n]==NOTRUST||!county->open[n]||county->people[n]<=0) { continue; }
        if (county->monopoly[n]&&!taken) { job=n;taken=1; }
        if (taken) { continue; }
        /* the one that can't just charge whatever it wants, out of the ones that sell enough to see */
        big=county->curve_buy[job_table[n].makes][CURVEPOINTS/2]>=300;
        if (job<0||(big&&(county->curve_buy[job_table[job].makes][CURVEPOINTS/2]<300||good_table[job_table[n].makes].give>good_table[job_table[job].makes].give))) { job=n; }
    }
    gfx_draw_raw(TABLEX,GRAPHTOP-15,taken?"Monopoly pricing: this market has one seller":"Monopoly pricing: if this market had one seller",WHITE);
    if (job<0||!county->curves_ready) { econ_note(GRAPHTOP,"No industry here is big enough to monopolize.",GRAY);return; }
    good=job_table[job].makes;cost=(input_cost(county,job,county->price)/100+normal_price(good)*MONOPOLYWAGE/100)*10;
    low=curve_price(good,0)*10;high=curve_price(good,CURVEPOINTS-1)*10;
    /* from the highest price down, so the loads go up */
    for (n=MONOSTEPS-1;n>=0;n--) {
        y=low+part_of(high-low,n,MONOSTEPS-1);x=left_for(county,good,y);
        if (x<=0||(count&&x<=loads[count-1])) { continue; }
        loads[count]=x;price[count++]=y;
    }
    if (count<4) { econ_note(GRAPHTOP,"Residual demand is perfectly inelastic here, so there's no profit-maximizing price.",GRAY);return; }
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=270;p.x_low=0;p.x_high=loads[count-1];p.y_low=0;p.y_high=price[0];
    plot_frame(&p,"",100,"$",10);
    /* The best spot is the one with the most left over after what it costs to make. It only shuts down so much of the place */
    least=part_of(full_output(county,job,county->price),trust_of(county,job)->lowest_hold,100);
    for (n=0;n<count;n++) {
        if (price[n]>=cost) { fair=n; }
        if (loads[n]<least&&n<count-1) { held=n+1;continue; }
        if (best<0||part_of(price[n]-cost,loads[n],1000)>part_of(price[best]-cost,loads[best],1000)) { best=n; }
    }
    /* the trades nobody makes: under what people would pay and over what it costs */
    for (n=best+1;n<=fair;n++) {
        for (x=(plot_x(&p,loads[n-1])+2)/3*3;x<plot_x(&p,loads[n]);x+=3) {
            y=price[n-1]+(price[n]-price[n-1])*(x-plot_x(&p,loads[n-1]))/bigger(plot_x(&p,loads[n])-plot_x(&p,loads[n-1]),1);
            if (y>cost) { gfx_vline(x,plot_y(&p,y),plot_y(&p,cost),COLRGB(130,40,50)); }
        }
    }
    for (n=1;n<count;n++) { plot_line(&p,loads[n-1],price[n-1],loads[n],price[n],CYAN,0); }
    /* what one more load brings in, since everybody else pays less for theirs too */
    for (n=6;n<count;n+=3) {
        gain=part_of(price[n],loads[n],loads[n]-loads[n-6])-part_of(price[n-6],loads[n-6],loads[n]-loads[n-6]);x=(loads[n]+loads[n-6])/2;
        if (n>6&&(gain>0||last_y>0)) { plot_line(&p,last_x,last_y,x,gain,MAGENTA,0); }
        last_x=x;last_y=gain;
    }
    plot_line(&p,0,cost,p.x_high,cost,ORANGE,0);
    plot_line(&p,loads[best],0,loads[best],price[best],WHITE,1);plot_line(&p,0,price[best],loads[best],price[best],WHITE,1);plot_dot(&p,loads[best],price[best],7,WHITE);
    if (fair>=0) { plot_dot(&p,loads[fair],price[fair],7,GREEN); }
    y=GRAPHTOP+300;
    x=legend_item(GRAPHLEFT-40,y,CYAN,"Residual demand");x=legend_item(x,y,MAGENTA,"MR");x=legend_item(x,y,ORANGE,"MC");legend_item(x,y,RED,"Deadweight loss");
    t[0]='\0';text_add(t,good_table[good].name);text_add(t,". X axis: quantity in loads, after imports. Y axis: price. ");
    if (taken) { text_add(t,trust_name(county,job));text_add(t," has had a monopoly for ");text_add_int(t,county->monopoly[job]);text_add(t,county->monopoly[job]==1?" year. ":" years. "); }
    text_add(t,"The market price is $");text_add_int(t,county->price[good]);text_add(t,".");
    y=econ_note(y+16,t,WHITE);
    t[0]='\0';text_add(t,"The most profitable monopoly price is about $");text_add_int(t,(price[best]+5)/10);text_add(t,". Under perfect competition price equals marginal cost, about $");text_add_int(t,(cost+5)/10);text_add(t,". ");
    text_add(t,best==count-1?"It can't sell enough to be worth holding any back.":best>held&&best>0?"The monopoly price is where MR equals MC.":best?"MR is under MC there, but it won't shut down any more of its capacity.":"MR is over MC there, but nobody buys at a higher price.");
    if (!best) { t[0]='\0';text_add(t,"Demand is inelastic all the way up, so the most profitable price is the highest one on this graph, $");text_add_int(t,(price[0]+5)/10);text_add(t,". Marginal cost is about $");text_add_int(t,(cost+5)/10);text_add(t,"."); }
    y=econ_note(y,t,GOLD);
    econ_note(y,"Marginal revenue (MR) is under demand because a lower price applies to every unit. While MR is under marginal cost (MC), making less earns more. Deadweight loss is the surplus lost on trades worth more than MC that never happen.",GRAY);
}

/* ─── what gets made gets spent ─────────────────────────────────── */

void gui_cross(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int count=eco->count,y,x,slope,mid_x,mid_y,cents;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Keynesian cross: aggregate expenditure against output",WHITE);
    if (curve_soon(eco,6)) { return; }
    slope=best_line(eco->made,eco->bought,count,&mid_x,&mid_y);
    plot_around(&p,eco->made,eco->bought,count);
    plot_frame(&p,"$",1,"$",1);
    x=bigger(p.x_low,p.y_low);y=smaller(p.x_high,p.y_high);
    if (y>x) { plot_line(&p,x,x,y,y,GRAY,1); }
    plot_slope(&p,slope,mid_x,mid_y,GOLD);
    year_path(&p,eco,eco->made,eco->bought,count,CYAN);
    y=GRAPHTOP+300;
    x=legend_item(GRAPHLEFT-40,y,CYAN,"Past years");x=legend_item(x,y,GOLD,"Expenditure (AE)");legend_item(x,y,GRAY,"45 degree line");
    y=econ_note(y+16,"X axis: real output (Y). Y axis: real aggregate expenditure (AE), imports included.",WHITE);
    cents=slope;t[0]='\0';
    if (cents<=0||cents>90) { text_add(t,"The slope is the marginal propensity to consume (MPC). It has to be between 0 and 1, and these years don't give a usable one."); }
    else {
        text_add(t,"The marginal propensity to consume (MPC) is about 0.");if (cents<10) { text_add(t,"0"); } text_add_int(t,cents);
        text_add(t,", from the slope of the line. The spending multiplier is 1/(1-MPC), or about ");text_add_tenths(t,1000/(100-cents));text_add(t,".");
    }
    y=econ_note(y,t,GOLD);
    econ_note(y,"Equilibrium is where expenditure equals output, on the 45 degree line. Above it the town runs a trade deficit. The paradox of thrift: if everybody saves more, income falls and total saving doesn't rise.",GRAY);
}

/* ─── worse before it gets better ───────────────────────────────── */

#define JBEFORE 2
#define JAFTER 8
void gui_jcurve(int year) {
    struct plot p;
    int first,count,n,at,best=-1,jump,most=0,x,y,last_x=0,last_y=0,gap,low=9999,low_year=0,base,high=-9999;
    char t[300];
    count=mint_years(year,&first)+first-1800;
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"J-curve: the trade balance after a depreciation",WHITE);
    /* the biggest drop there's been, with enough years after it to see */
    for (n=JBEFORE;n+3<count;n++) {
        jump=per_mille(mint.past_pound[n]-mint.past_pound[n-1],bigger(mint.past_pound[n-1],1));
        if (jump>most) { most=jump;best=n; }
    }
    if (best<0) { econ_note(GRAPHTOP,"The US dollar hasn't depreciated yet, or it just did. This needs a few years of data after it.",GRAY);return; }
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=270;p.x_low=1800+best-JBEFORE;p.x_high=1800+smaller(best+JAFTER,count-1);p.y_low=p.y_high=0;
    for (n=best-JBEFORE;n<=best+JAFTER&&n<count;n++) { gap=mint.past_sold[n]-mint.past_bought[n];p.y_low=smaller(p.y_low,gap);p.y_high=bigger(p.y_high,gap); }
    p.y_high+=10;p.y_low-=10;
    plot_frame(&p,"",1,"%",10);
    plot_line(&p,p.x_low,0,p.x_high,0,GRAY,0);plot_line(&p,1800+best,p.y_low,1800+best,p.y_high,ORANGE,1);
    base=mint.past_sold[best-1]-mint.past_bought[best-1];
    for (n=best-JBEFORE;n<=best+JAFTER&&n<count;n++) {
        x=1800+n;y=mint.past_sold[n]-mint.past_bought[n];
        if (n>best-JBEFORE) { plot_line(&p,last_x,last_y,x,y,GREEN,0); }
        if (n>=best&&y<low) { low=y;low_year=x; }
        if (n>=best&&x>=low_year) { high=bigger(high,y); }
        plot_dot(&p,x,y,6,GREEN);last_x=x;last_y=y;
    }
    y=GRAPHTOP+300;
    at=legend_item(GRAPHLEFT-40,y,GREEN,"Trade balance (exports - imports)");legend_item(at,y,ORANGE,"Depreciation");
    t[0]='\0';text_add(t,"In ");text_add_int(t,1800+best);text_add(t," the exchange rate rose ");text_add_tenths(t,most);text_add(t,"% in US dollars per pound, the biggest depreciation so far. Above the gray line is a trade surplus.");
    y=econ_note(y+16,t,WHITE);
    t[0]='\0';
    if (low<base&&high>base) { text_add(t,"The trade balance bottomed out in ");text_add_int(t,low_year);text_add(t,", then rose above where it started. That's the J shape."); }
    else if (low>=base) { text_add(t,"The trade balance improved right away, so there's no J shape this time."); }
    else { text_add(t,"The trade balance worsened and hasn't recovered."); }
    y=econ_note(y,t,GOLD);
    econ_note(y,"Import and export demand are inelastic in the short run, so a depreciation raises the import bill first. In the long run quantities adjust, and the balance improves if the elasticities add up to over 1 (the Marshall-Lerner condition).",GRAY);
}

/* ─── more people, less for everybody ───────────────────────────── */

void gui_malthus(struct county* county) {
    struct economy *eco=&county->bank.eco;
    struct plot p;
    int xs[ECONOMYYEARS],ys[ECONOMYYEARS],n,count=eco->count,y,slope,mid_x,mid_y;
    char t[300];
    gfx_draw_raw(TABLEX,GRAPHTOP-15,"Malthusian trap: real wage against the labor force",WHITE);
    if (curve_soon(eco,5)) { return; }
    for (n=0;n<count;n++) { xs[n]=eco->workers[n]/10;ys[n]=per_hundred(eco->pay[n],bigger(eco->living[n],1)); }
    slope=best_line(xs,ys,count,&mid_x,&mid_y);
    plot_around(&p,xs,ys,count);p.y_low=smaller(p.y_low,80);
    plot_frame(&p,"",1,"%",1);
    for (n=0;n<40;n++) { plot_line(&p,p.x_low+(p.x_high-p.x_low)*n/40,100,p.x_low+(p.x_high-p.x_low)*(n+1)/40,100,RED,1); }
    year_path(&p,eco,xs,ys,count,GREEN);
    y=GRAPHTOP+300;
    legend_item(legend_item(GRAPHLEFT-40,y,GREEN,"Past years"),y,RED,"Subsistence level");
    y=econ_note(y+16,"X axis: employed workers. Y axis: the real wage, as a percent of subsistence.",WHITE);
    t[0]='\0';text_add(t,ys[0]<=105?"The real wage is about at subsistence, which is the Malthusian equilibrium.":!slope?"The trend is flat: productivity growth is only keeping up with population growth.":slope<0?"The trend slopes down: labor has diminishing marginal returns on a fixed supply of land.":"The trend slopes up, so productivity growth is outrunning population growth. The town has escaped the trap so far.");
    y=econ_note(y,t,GOLD);
    econ_note(y,"Malthus (1798): when real wages are above subsistence, population grows until diminishing returns push them back down. Technology has to grow faster than population to break out.",GRAY);
}


/* ═══ the Economy charts ════════════════════════════════════════════════ */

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
        case ECONENGEL: { gui_engel(county);break; }
        case ECONKUZNETS: { gui_kuznets(county);break; }
        case ECONOKUN: { gui_okun(county);break; }
        case ECONBEVERIDGE: { gui_beveridge(county);break; }
        case ECONPOSSIBLE: { gui_possible(county);break; }
        case ECONTASTE: { gui_taste(county);break; }
        case ECONISOQUANT: { gui_isoquant(county);break; }
        case ECONMONOPOLY: { gui_monopoly(county);break; }
        case ECONCROSS: { gui_cross(county);break; }
        case ECONJCURVE: { gui_jcurve(history_year);break; }
        case ECONMALTHUS: { gui_malthus(county);break; }
        default: { gui_living(county);break; }
    }
}

/* the town in a few numbers, one to a line. The terminal gets the same ones */
#define ECONLINES 5
void econ_line(char* t,struct economy* eco,int n) {
    int last=eco->count-1;
    t[0]='\0';
    if (last<0) { return; }
    if (n==0) { text_add(t,"Real wage ");text_add_int(t,per_hundred(eco->pay[0],eco->living[0]));text_add(t,"% of subsistence"); }
    if (n==1) { text_add(t,"Income Gini ");text_add_tenths(t,eco->gini[0]); }
    if (n==2) { text_add(t,"1/10 yr rates ");text_add_tenths(t,eco->short_rate[0]);text_add(t,"% / ");text_add_tenths(t,eco->long_rate[0]);text_add(t,"%"); }
    if (n==3) { text_add(t,"Real output $");text_add_int(t,eco->made[0]); }
    if (n==4) { text_add(t,"Capital stock $");text_add_int(t,eco->machines[0]); }
}
/* what's on this page's buttons. Returns how many, and view gets what each one opens */
int econ_rows(int* view,const char** labels,int back) {
    int n,count=0,second=econ_view>ECONPAGE;
    if (back) { view[count]=0;labels[count++]="Back"; }
    for (n=second?ECONPAGE+1:1;n<=(second?ECONVIEWS:ECONPAGE);n++) { view[count]=n;labels[count++]=econ_labels[n]; }
    view[count]=ECONSWITCH;labels[count++]=second?"First Charts":"More Curves";
    return count;
}
void econ_pick(int view) { econ_view=view==ECONSWITCH?(econ_view>ECONPAGE?ECONLIVING:ECONENGEL):keep_between(view,1,ECONVIEWS); }
void gui_econ_numbers(struct county* county,int y) {
    struct economy *eco=&county->bank.eco;
    char t[80];
    int n;
    for (n=0;n<ECONLINES&&y+n*14<(ui_tab==TABHOME?SCREENH-10:UIHINTY-9);n++) { econ_line(t,eco,n);gfx_draw_raw(UILEFT,y+n*14,t,n==2&&eco->flipped[0]?RED:WHITE); }
}

void gui_econ(struct county* county,int view) {
    int n,views[ECONROWS],count;
    const char* labels[ECONROWS];
    if (!gfx_ready()) { return; }
    ui_screen("Economy",GOLD);
    count=econ_rows(views,labels,1);
    for (n=0;n<count;n++) { ui_button(UITOP,n,labels[n],NULL,view==views[n]); }
    gui_econ_view(county,view);
    gui_econ_numbers(county,UITOP+count*UIROW+4);
}

/* the Economy, from More at the farmhouse. You stay until you pick Back */
void economy_menu(struct game* game,int* ans) {
    struct county *county=&game->market->county;
    char prompt[600],t[80];
    int n,views[ECONROWS],count;
    const char* labels[ECONROWS];
    say("\n=== ");say("Economy");say(" ===\n");
    for (n=0;n<ECONLINES;n++) { econ_line(t,&county->bank.eco,n);print_text(t);print_text("\n"); }
    count=econ_rows(views,labels,1);options_prompt(prompt,labels,count);
    gui_econ(county,econ_view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans<1||*ans>count) { feedback_update("That number isn't one of the choices.\n"); }
        else {
            econ_pick(views[*ans-1]);count=econ_rows(views,labels,1);options_prompt(prompt,labels,count);
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_econ(county,econ_view);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

/* ═══ the tabs ══════════════════════════════════════════════════════════ */

int tab_market_view=3;      /* which graph the Market tab shows. Same numbers as the Year Report's buttons */
int tab_history_page=0;     /* 0 is the newest page */
int detail_spot=-1;
int tab_bank_view=BANKMONEY; /* which Bank screen the Bank tab shows */
int tab_nation_view=NATIONWEATHER;
int tab_workers_view=WORKERSCREW;
int tab_ship_view=SHIPVIEWROUTES;

/* during the events this year's harvest hasn't happened yet, so the tabs show last year's */
struct this_year* tab_summary() {
    return (ui_step==0)?&last_year:&this_year;
}

int tab_year_view=1; /* 1 is the money, 2 is the news and the harvest */
void tab_this_year(struct game* game) {
    struct this_year *summary=tab_summary();
    char text[60];
    int y;
    text[0]='\0';
    if (summary->year==0) {
        gfx_draw_string(UILEFT,UITOP,"Nothing has been harvested yet. Check back after the first harvest.",GRAY);
        return;
    }
    text_add_int(text,summary->year);
    if (summary==&last_year) { text_add(text,"  (");text_add(text,tr("last year"));text_add(text,")"); }
    gfx_draw_big_string(UILEFT,UITOP,text,2,YELLOW);
    add_plain_button(410,UITOP-6,176,26,"Income & costs",VIEWCODE-1,tab_year_view==1);
    add_plain_button(594,UITOP-6,176,26,"News & harvest",VIEWCODE-2,tab_year_view==2);
    if (tab_year_view==1) { gui_books(summary,game->money,UITOP+34);return; }
    /* what happened on the left, what folks in town are talking about on the right */
    gui_year_summary(summary,UILEFT,UITOP+26,UIHINTY-8,44);
    y=gui_headlines(game->market,game->crops,game->effects,410,UITOP+26,44,UIHINTY-8);
    if (y==UITOP+26) { gfx_draw_string(410,y,"No headlines",GRAY); }
}

/* what a farm made, like "Corn $54". Returns the color it goes in */
unsigned int farm_result_text(char* text,struct harvest_row* row) {
    text[0]='\0';
    if (row==NULL) { text_add(text,tr("New"));return GREEN; }
    if (row->crop==NULL) { text_add(text,tr("Resting"));return GRAY; }
    text_add(text,row->crop->name);
    if (row->ruined&&row->money<=0) { text_add(text," ");text_add(text,tr("Ruined"));return RED; }
    text_add(text," $");text_add_int(text,row->money);
    if (row->ruined) { return RED; }
    return row->crop->color;
}

/* what a farm is growing or going to grow. Returns the color it goes in */
unsigned int farm_crop_text(char* text,struct game* game,struct farm* farm,int known) {
    struct crop *crop;
    text[0]='\0';
    if (!known) { text_add(text,"-");return GRAY; }
    if (farm->current_crop==FARMRESTING) { text_add(text,tr("Rest"));return GRAY; }
    crop=crop_at(game->crops,farm->current_crop);
    text_add(text,crop->name);
    return crop->color;
}

/* every farm on one line each: what it made, what it's growing, its minerals and what's built on it */
void tab_farms(struct game* game) {
    struct farm *farm_iter;
    struct this_year *summary=tab_summary();
    char text[300];
    unsigned int color;
    int y,n,x,count=count_farms(game->farms),picked=1,legend=0;
    int row_h=(count>20)?16:17; /* a little tighter with lots of farms, so what the letters mean still fits under them */

    /* "5 farms. Upkeep $55 a year. Next farm $90" */
    text[0]='\0';
    text_add_int(text,count);text_add(text," ");text_add(text,tr((count==1)?"farm":"farms"));text_add(text,". ");
    text_add(text,"Wages and upkeep $");text_add_int(text,farm_upkeep(game->effects,count));text_add(text," ");text_add(text,tr("a year"));
    text_add(text,". ");text_add(text,tr("Next farm"));text_add(text," $");text_add_int(text,farm_price(game->effects,count));
    gfx_draw_raw(UILEFT,UITOP,text,WHITE);

    y=UITOP+22;
    gfx_draw_string(UILEFT,y,"Farm",WHITE);
    gfx_draw_string(UILEFT+50,y,(summary==&last_year)?"Last year":"This year",WHITE);
    gfx_draw_string(FARMCOLGROW,y,(ui_step==0)?"Growing":"Next year",WHITE);
    for (n=0;n<MINERALCOUNT;n++) { gfx_draw_raw(FARMCOLMINERALS+n*34,y,mineral_names[n],mineral_colors[n]); }
    gfx_draw_string(FARMCOLBUILT,y,"Built here",WHITE);
    y+=16;

    for (farm_iter=game->farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
        text[0]='\0';text_add_char(text,farm_iter->name);
        gfx_draw_raw(UILEFT+8,y,text,WHITE);

        color=farm_result_text(text,year_harvest_for(summary,farm_iter->name));
        gfx_draw_raw(UILEFT+50,y,text,color);

        /* while planting, the farms before the one that's picking have their crop for next year */
        if (farm_iter==ui_planting) { picked=0; }
        if (ui_step==3&&ui_planting!=NULL&&!picked) {
            gfx_draw_string(FARMCOLGROW,y,(farm_iter==ui_planting)?"Picking now":"Not yet",(farm_iter==ui_planting)?YELLOW:GRAY);
        } else {
            color=farm_crop_text(text,game,farm_iter,ui_step==0||ui_step==3);
            gfx_draw_raw(FARMCOLGROW,y,text,color);
        }

        /* little bars for the minerals. Full is 100% */
        for (n=0;n<MINERALCOUNT;n++) {
            x=FARMCOLMINERALS+n*34;
            gfx_rect(x,y,32,8,GRAY);
            if (farm_iter->minerals[n]>0) { gfx_rect_fill(x+1,y+1,3*farm_iter->minerals[n],6,mineral_colors[n]); }
        }

        x=FARMCOLBUILT;
        for (n=0;n<ITEMCOUNT;n++) {
            if (!items_table[n].per_farm||!farm_has(farm_iter,n)) { continue; }
            x=gfx_draw_char(x,y,items_table[n].icon,(items_table[n].color==BLUE)?CYAN:items_table[n].color)+8;
            legend=1;
        }
        if (farm_iter->has_oil&&!farm_has(farm_iter,ITEMDERRICK)) { gfx_draw_string(x,y,"oil",GOLD); }
        y+=row_h;
    }

    /* what the letters mean, and everything else you own */
    y+=8;
    if (legend&&y<UIHINTY-14) {
        x=UILEFT;
        for (n=0;n<ITEMCOUNT;n++) {
            if (!items_table[n].per_farm) { continue; }
            x=gfx_draw_char(x,y,items_table[n].icon,(items_table[n].color==BLUE)?CYAN:items_table[n].color)+8;
            x=gfx_draw_string(x,y,items_table[n].name,GRAY)+16;
        }
        y+=16;
    }
    if (y<UIHINTY-14) {
        owned_list(text,200,&game->items,game->farms);
        x=gfx_draw_string(UILEFT,y,"You own",WHITE)+16;
        /* only as many lines as there's room for */
        n=(SCREENW-UILEFT-x)/8*((UIHINTY-6-y)/12);
        if ((int)my_strlen(text)>n&&n>3) { text[n-3]='\0';text_add(text,"..."); }
        y=gfx_draw_wrapped(x,y,(SCREENW-UILEFT-x)/8,text,GRAY);
    }
    gui_farm_choices(game,y+18);
}

/* the graphs, with a button for each one down the left */
void tab_market(struct game* game) {
    int view,row=0;
    if (watching&&tab_market_view==7) { tab_market_view=3; }
    for (view=3;view<=REPORTVIEWS;view++) {
        if (watching&&view==7) { continue; } /* nobody's money to show */
        add_plain_button(UILEFT,UITOP+row++*UIROW,UIBUTTONW,UIBUTTONH,report_labels[view-1],VIEWCODE-view,view==tab_market_view);
    }
    if(tab_market_view==6||tab_market_view==60) {
        add_plain_button(UILEFT,UITOP+9*UIROW,UIBUTTONW,32,"Age pyramid",VIEWCODE-60,tab_market_view==60);
    }
    if(tab_market_view==60) {
        int i,y,size,share;
        char t[90];
        gfx_draw_raw(340,85,"Town age pyramid   /   estimated residents",GOLD);
        for(i=0;i<9;i++) {
            y=125+(8-i)*35;
            share=(9-i)*(i<2?10:9);
            size=share*2;
            gfx_rect_fill(554-size,y,size,22,NAVY);gfx_rect_fill(557,y,size,22,BROWN);
            int_to_str(i*10,t);text_add(t,i==8?"+":"-");if(i<8) { text_add_int(t,9+i*10); }
            gfx_draw_raw(304,y+6,t,WHITE);
            int_to_str(game->market->population*share/422,t);gfx_draw_raw(540,y+6,t,WHITE);
        }
        gfx_draw_wrapped(325,468,52,"Model estimate using a fixed age mix and current population. Each bar shows a ten-year cohort.",GRAY);
    } else { gui_market_graph(game->market,game->crops,game->effects,tab_market_view); }
}

/* the Futures Market without the buttons to trade */
int tab_trade_view=EXCHGOODS;
void tab_trade(struct game* game) {
    int view;
    if (watching) { gui_exchange_view(game,EXCHGOODS);return; }
    for (view=EXCHGOODS;view<=EXCHSHARES;view++) {
        add_plain_button(UILEFT,UITOP+(view-1)*UIROW,UIBUTTONW,UIBUTTONH,exch_labels[view],VIEWCODE-view,view==tab_trade_view);
    }
    gui_your_trades(game,UITOP+2*UIROW+8);
    gui_exchange_view(game,tab_trade_view);
}

/* the Bank screens, with a button for each one down the left */
void tab_bank(struct game* game) {
    int view;
    for (view=1;view<=BANKVIEWS;view++) {
        add_plain_button(UILEFT,UITOP+(view-1)*UIROW,UIBUTTONW,UIBUTTONH,bank_labels[view],VIEWCODE-view,view==tab_bank_view);
    }
    gui_bank_view(&game->market->county,tab_bank_view);
}

/* the Economy screens, with a button for each one down the left */
void tab_economy(struct game* game) {
    int n,views[ECONROWS],count;
    const char* labels[ECONROWS];
    count=econ_rows(views,labels,0);
    for (n=0;n<count;n++) { add_plain_button(UILEFT,UITOP+n*UIROW,UIBUTTONW,UIBUTTONH,labels[n],VIEWCODE-views[n],views[n]==econ_view); }
    gui_econ_view(&game->market->county,econ_view);
    gui_econ_numbers(&game->market->county,UITOP+count*UIROW+8);
}

/* the Nation screens, with a button for each one down the left */
void tab_nation(struct game* game) {
    int view;
    for (view=1;view<=NATIONVIEWS;view++) {
        add_plain_button(UILEFT,UITOP+(view-1)*UIROW,UIBUTTONW,UIBUTTONH,nation_labels[view],VIEWCODE-view,view==tab_nation_view);
    }
    add_plain_button(UILEFT,UITOP+NATIONVIEWS*UIROW,UIBUTTONW,UIBUTTONH,nation_labels[NATIONGOODS],VIEWCODE-NATIONGOODS,NATIONGOODS==tab_nation_view);
    gui_nation_view(tab_nation_view,game->year);
    gui_nation_numbers(UITOP+(NATIONVIEWS+1)*UIROW+8);
}

/* the Workers screens. The tabs are just for looking, so the pay and family buttons aren't here */
void tab_workers(struct game* game) {
    int view;
    for (view=1;view<=WORKERSVIEWS;view++) {
        add_plain_button(UILEFT,UITOP+(view-1)*UIROW,UIBUTTONW,UIBUTTONH,workers_labels[view],VIEWCODE-view,view==tab_workers_view);
    }
    add_plain_button(UILEFT,UITOP+WORKERSVIEWS*UIROW,UIBUTTONW,32,"Labor supply & demand",VIEWCODE-50,tab_workers_view==50);
    if(tab_workers_view==50) {
        gui_labor_market(&game->market->county);
    } else { gui_workers_view(game,tab_workers_view); }
    gui_workers_numbers(game,UITOP+(WORKERSVIEWS+1)*UIROW+8);
}

/* the Shipping screens, just for looking */
void tab_shipping(struct game* game) {
    int view;
    for (view=1;view<=SHIPVIEWS;view++) {
        add_plain_button(UILEFT,UITOP+(view-1)*UIROW,UIBUTTONW,UIBUTTONH,ship_labels[view],VIEWCODE-view,view==tab_ship_view);
    }
    gui_ship_view(game,tab_ship_view);
    gui_ship_numbers(game,UITOP+SHIPVIEWS*UIROW+8);
}

/* everything you've done, newest first. The year only shows on the first line of each year */
void tab_history() {
    struct history_line *line;
    char num_buf[12],shown[HISTORYLEN];
    int row,spot,last_year_shown=0,pages=(history_count+HISTORYPAGE-1)/HISTORYPAGE;

    if (detail_spot>=0&&detail_spot<history_count) {
        line=history_at(detail_spot);
        gfx_draw_wrapped(30,90,90,line->text,GOLD);
        gfx_draw_wrapped(30,128,88,line->detail,WHITE);
        add_plain_button(30,450,180,32,"Back to History",VIEWCODE-3,0);return;
    }
    if (history_count==0) {
        gfx_draw_string(UILEFT,UITOP,"Nothing yet. Everything you do shows up here.",GRAY);
        return;
    }
    if (tab_history_page>=pages) { tab_history_page=pages-1; }
    if (tab_history_page<0) { tab_history_page=0; }
    for (row=0;row<HISTORYPAGE;row++) {
        spot=history_count-1-tab_history_page*HISTORYPAGE-row;
        if (spot<0) { break; }
        line=history_at(spot);
        copy_string(shown,line->text);
        if (my_strlen(shown)>HISTORYWIDE) { copy_string(shown+HISTORYWIDE-3,"..."); }
        if (line->detail[0]||my_strlen(line->text)>HISTORYWIDE) {
            gfx_draw_raw(753,UITOP+row*12,">",GOLD);
            add_hitbox(30,UITOP+row*12-2,740,12,VIEWCODE-10-row);
        }
        if (line->year!=last_year_shown) {
            if (row>0) { gfx_hline(UILEFT,SCREENW-UILEFT,UITOP+row*12-2,NAVY); }
            int_to_str(line->year,num_buf);
            gfx_draw_raw(UILEFT,UITOP+row*12,num_buf,YELLOW);
            last_year_shown=line->year;
        }
        gfx_draw_raw(UILEFT+48,UITOP+row*12,shown,line->color);
    }
    if (tab_history_page<pages-1) { add_plain_button(UILEFT,UITOP+HISTORYPAGE*12+8,150,28,"Older",VIEWCODE-1,0); }
    if (tab_history_page>0) { add_plain_button(UILEFT+160,UITOP+HISTORYPAGE*12+8,150,28,"Newer",VIEWCODE-2,0); }
}

void gui_roster(struct game* game,int managing,const char* note);

/* gfx.c calls this to draw a tab. click is a button inside the tab, or 0 when the tab was just opened */
void draw_tab(int tab,int click) {
    if (tab_game==NULL) { return; }
    if (tab==TABMARKET&&click<=CURVEICONCODE&&click>CURVEICONCODE-THINGCOUNT) {
        curve_good=CURVEICONCODE-click; /* a good's picture */
        tab_market_view=VIEWCURVES;
    } else if (tab==TABMARKET&&curve_spot_pick(click)) {
        if (tab_market_view!=VIEWLAND) { tab_market_view=VIEWCURVES; }
    } else if (tab==TABMARKET&&click!=0) {
        tab_market_view=VIEWCODE-click;
    }
    if (tab==TABTHISYEAR&&(click==VIEWCODE-1||click==VIEWCODE-2)) { tab_year_view=VIEWCODE-click; }
    if (tab==TABTRADE&&click<=CURVEICONCODE&&click>CURVEICONCODE-THINGCOUNT) { exchange.pick_good=CURVEICONCODE-click;tab_trade_view=EXCHGOODS; }
    else if (tab==TABTRADE&&click<=VIEWCODE-10) { exchange.pick_stock=keep_between(VIEWCODE-10-click,0,STOCKCOUNT-1);tab_trade_view=EXCHSHARES; }
    else if (tab==TABTRADE&&click!=0) { tab_trade_view=VIEWCODE-click; }
    if (tab==TABBANK&&click!=0) { tab_bank_view=VIEWCODE-click; }
    if (tab==TABECONOMY&&click!=0) { econ_pick(VIEWCODE-click); }
    if (tab==TABNATION&&click<=CURVEICONCODE&&click>CURVEICONCODE-THINGCOUNT) { map_good=CURVEICONCODE-click;tab_nation_view=NATIONGOODS; }
    else if (tab==TABNATION&&!watch_refreshing) { tab_nation_view=click?VIEWCODE-click:NATIONWEATHER; }
    if (tab==TABLABOR&&click!=0) { tab_workers_view=VIEWCODE-click; }
    if (tab==TABSHIPPING&&click!=0) { tab_ship_view=VIEWCODE-click; }
    if (tab==TABHISTORY&&!watch_refreshing) {
        detail_spot=click<=VIEWCODE-10?history_count-1-tab_history_page*HISTORYPAGE-(VIEWCODE-10-click):-1;
        if (click==0) { tab_history_page=0; }
        if (click==VIEWCODE-1) { tab_history_page++; }
        if (click==VIEWCODE-2) { tab_history_page--; }
    }
    ui_view_screen();
    switch (tab) {
        case TABTHISYEAR: { tab_this_year(tab_game);break; }
        case TABFARMS: { tab_farms(tab_game);break; }
        case TABMARKET: { tab_market(tab_game);break; }
        case TABTRADE: { tab_trade(tab_game);break; }
        case TABBANK: { tab_bank(tab_game);break; }
        case TABECONOMY: { tab_economy(tab_game);break; }
        case TABNATION: { tab_nation(tab_game);break; }
        case TABLABOR: { tab_workers(tab_game);break; }
        case TABSHIPPING: { tab_shipping(tab_game);break; }
        case TABWORKERS: { gui_roster(tab_game,0,"");return; }
        default: { tab_history();break; }
    }
    gfx_draw_string(UILEFT,UIHINTY,tab_labels[tab],GOLD);
    gfx_draw_raw(UILEFT+152,UIHINTY,watch_final?"Explore the final year. Click Finish below to leave.":watching?"Next Year or Enter advances here. Esc returns to the report.":
        "View only. Click Back or press Esc to return.",GRAY);
}

#endif
