#ifndef BANKSCREEN
#define BANKSCREEN

#include "save.c"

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
#define BANKEXCHANGE (BANKVIEWS+1)
#define BANKOPTIONS (BANKVIEWS+2)

const char* bank_labels[BANKOPTIONS]={ "Back","MV = PQ","Money Supply","Inflation","Interest","Prices","Ledger","Exchange" };
const char* bank_abouts[BANKOPTIONS]={
    "Back to town",
    "Money x velocity = prices x output",
    "M0, M1, M2 and M3, and velocity",
    "The Phillips curve: prices and drifters",
    "Interest rates and the loan curves",
    "Prices in town and back east",
    "Where every cent came from and went",
    "Shares and futures"
};

/* "2.9" for 29, "-0.4" for -4 */
void text_add_tenths(char* text,int tenths) {
    if (tenths<0) { text_add(text,"-");tenths=-tenths; }
    text_add_int(text,tenths/10);text_add(text,".");text_add_int(text,tenths%10);
}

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

const char* mvpq_about="M is the money there was when the year started, and V is how many times every dollar of it got spent. P is how much prices are next to 1800, and Q is what everything people bought would have cost in 1800. M x V and P x Q are both what everybody spent, so they always come out the same.";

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
    text[0]='\0';text_add(text,tr("Lent this year"));text_add(text," ");text_add_cents(text,bank->new_loans);
    text_add(text,". ");text_add(text,tr("Owed to the bank"));text_add(text," ");text_add_cents(text,bank->loans);
    text_add(text,". ");text_add(text,tr("Bank failures"));text_add(text,": ");text_add_int(text,bank->failures);
    print_bank_line(text);
}

const char* prices_about="Prices is what the money in town can pay for: the money times how fast it gets spent, over how much the town makes. Every good's normal price goes up and down with it.";

void print_prices(struct bank* bank) {
    char text[200];
    int n;
    say("\nPrices in town and back east, with 1800 as 1.00\n");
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

/* a value up the side of a graph from low to high, for when the graph isn't years across */
void axis_labels(int low,int high,int tick,const char* unit) {
    int value,y,x;
    char num_buf[16];
    for (value=low;value<=high;value+=tick) {
        y=graph_y(value,low,high);
        for (x=GRAPHLEFT;x<GRAPHLEFT+GRAPHW;x+=4) { gfx_put_pixel(x,y,BLUE); }
        int_to_str(value,num_buf);text_add(num_buf,unit);
        gfx_draw_raw(GRAPHLEFT-8-8*(int)my_strlen(num_buf),y-4,num_buf,WHITE);
    }
}

/* across the bottom, from low to high */
void bottom_labels(int low,int high,const char* unit,const char* name) {
    int n,x,y;
    char num_buf[16];
    for (n=0;n<=4;n++) {
        x=GRAPHLEFT+n*(GRAPHW-1)/4;
        for (y=GRAPHTOP;y<GRAPHTOP+GRAPHH;y+=4) { gfx_put_pixel(x,y,BLUE); }
        num_buf[0]='\0';if (unit[0]=='$') { text_add(num_buf,"$"); }
        text_add_int(num_buf,low+(high-low)*n/4);
        if (unit[0]!='$') { text_add(num_buf,unit); }
        gfx_draw_raw(x-((n==4)?8*(int)my_strlen(num_buf):0),GRAPHTOP+GRAPHH+5,num_buf,WHITE);
    }
    /* between the first two numbers, if it has one */
    if (name[0]!='\0') { gfx_draw_string(GRAPHLEFT+24,GRAPHTOP+GRAPHH+5,name,GRAY); }
}

int scatter_x(int value,int low,int high) {
    return GRAPHLEFT+part_of(keep_between(value,low,high)-low,GRAPHW-1,bigger(high-low,1));
}

/* where a number goes on a scale from low to high that's 4 nice steps, with the step in tick */
void nice_range(int lowest,int highest,int* low,int* high,int* tick) {
    *tick=nice_step(bigger((highest-lowest+3)/4,1));
    *low=(lowest<0)?-((-lowest+*tick-1)/(*tick)*(*tick)):lowest/(*tick)*(*tick);
    *high=*low+*tick*4;
    while (*high<highest) { *high+=*tick; }
}

int gui_bank_note(int y,const char* text,unsigned int color) {
    return gfx_draw_wrapped(GRAPHLEFT,y,52,text,color);
}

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
    char across_text[40],up_text[40],area[40];

    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"MV = PQ: both boxes are what the town spent",WHITE);
    if (old<0) { return gui_bank_note(GRAPHTOP+10,"The bank's first year isn't over yet.",GRAY); }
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
    area[0]='\0';text_add_int(area,bank->past_year[old]);
    gfx_draw_raw(right_x+width-32,GRAPHTOP+GRAPHH-height-12,area,GRAY);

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
    legend_item(x,y,CYAN,"Q Output");
    y+=16;
    money_line(up_text,bank);gfx_draw_raw(GRAPHLEFT,y,up_text,WHITE);y+=12;
    output_line(up_text,bank);gfx_draw_raw(GRAPHLEFT,y,up_text,WHITE);y+=16;
    return gui_bank_note(y,mvpq_about,GRAY);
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
    gui_graph_frame(low,high,tick,"The money supply, and how fast it got spent","$",(count>0)?bank->past_year[count-1]:0,count);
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
    return gui_bank_note(y,kinds_about,GRAY);
}

/* the Phillips curve: a dot for every year at how many people were drifting and how much prices went up, joined up in order */
int gui_bank_inflation(struct bank* bank) {
    int n,x,y,last_x=0,last_y=0,low,high,tick,x_low,x_high,x_tick,lowest=0,highest=10,fewest=1000,most=0;
    char text[200];
    unsigned int color;

    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"The Phillips curve: a dot for every year",WHITE);
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,GRAPHH,WHITE);
    if (bank->past_count==0) { return gui_bank_note(GRAPHTOP+GRAPHH+20,"The dots show up after the first harvest.",GRAY); }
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
            gfx_draw_raw(x+5,y-10,text,color);
        }
        last_x=x;last_y=y;
    }
    y=GRAPHTOP+GRAPHH+20;
    y=gui_bank_note(y,"Up the side is how much prices went up. Across is how much of the town was drifting.",GRAY)+4;
    inflation_line(text,bank);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    if (stagflation(bank)) { y=gui_bank_note(y,"Stagflation! Prices are going up and so is the number of drifters.",RED)+4; }
    return gui_bank_note(y,"When prices come in higher than people expected, pay can't keep up, so businesses hire more and drifters go down. When they come in lower, businesses let people go.",GRAY);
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
        gfx_draw_raw(scatter_x(bank->past_loans[0],0,most)+6,graph_y(bank->past_rate[0],0,top)-10,text,WHITE);
    }
    y=GRAPHTOP+GRAPHH+20;
    x=legend_item(GRAPHLEFT,y,CYAN,"Demand");
    x=legend_item(x,y,ORANGE,"Supply");
    x=legend_item(x,y,YELLOW,"Past years");
    legend_item(x,y,WHITE,"This year");
    y+=16;
    rate_line(text,bank);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    text[0]='\0';text_add(text,tr("Lent this year"));text_add(text," ");text_add_cents(text,bank->new_loans);
    text_add(text,". ");text_add(text,tr("Owed to the bank"));text_add(text," ");text_add_cents(text,bank->loans);
    text_add(text,". ");text_add(text,tr("Bank failures"));text_add(text,": ");text_add_int(text,bank->failures);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    return gui_bank_note(y,"People borrow more when their job pays well and when the rate is low next to how fast prices are going up.",GRAY);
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
    gui_line_graph(values,2,count,colors,"Prices in town and back east, with 1800 as 100","",(count>0)?bank->past_year[count-1]:0);
    x=legend_item(GRAPHLEFT,y,RED,"Town");
    legend_item(x,y,ORANGE,"Back east");
    y=gui_bank_note(y+16,prices_about,GRAY);
    return gui_bank_note(y+4,"Merchants come from back east. When prices here are higher, people buy from back east and money leaves town until prices come back down.",GRAY);
}

/* where every cent went this year */
int gui_bank_ledger(struct bank* bank) {
    char text[40];
    int n,y=GRAPHTOP;
    gfx_draw_string(TABLEX,GRAPHTOP-15,"Where every cent came from and went this year",WHITE);
    gfx_draw_string(TABLEX,y,"Money last year",WHITE);
    text[0]='\0';text_add_cents(text,bank->start_money);gfx_draw_raw(TABLEX+260,y,text,WHITE);
    y+=TABLEROW+4;
    for (n=0;n<LEDGERLINES;n++) {
        gfx_draw_string(TABLEX+8,y,ledger_names[n],(bank->ledger[n]==0)?GRAY:WHITE);
        text[0]='\0';if (bank->ledger[n]>0) { text_add(text,"+"); }
        text_add_cents(text,bank->ledger[n]);
        gfx_draw_raw(TABLEX+260,y,text,(bank->ledger[n]>0)?GREEN:((bank->ledger[n]<0)?RED:GRAY));
        y+=TABLEROW;
    }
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
    if (!gfx_present()) { return; }
    ui_screen("Bank",GOLD);
    for (n=0;n<BANKOPTIONS;n++) { ui_button(UITOP,n,bank_labels[n],NULL,view==n); }
    gui_bank_view(county,view);
    gui_bank_name(county,UITOP+BANKOPTIONS*UIROW+8);
    ui_hint("Every number here comes from everybody in town buying, selling, borrowing and paying back.");
}

void exchange_menu(struct game* game,int* ans); /* in exchangescreen.c, which comes after this */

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
            feedback_update("Num too large.\n");
        } else {
            if (*ans-1==BANKEXCHANGE) { free_buttons();gui_basic_utils(game->money,game->year);exchange_menu(game,ans);say("\n=== ");say("Bank");say(" ===\n"); }
            else { view=*ans-1; }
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

#endif
