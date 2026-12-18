#ifndef EXCHANGESCREEN
#define EXCHANGESCREEN

#include "bankscreen.c"

/*
The Exchange screen, from the Exchange button on the Bank screen. You stay until you pick Back.
- Shares: every company on the exchange, what a share costs, what it paid this year and what yours are worth.
- Share Prices: every company's share price every year.
- Futures: what every crop sold for this year, what the Grain Exchange will pay now for a load at next year's harvest, and
  what you've sold ahead.
Next Company and Next Crop pick what Buy 10, Sell 10 and Sell a Load are about.
*/

#define EXCHVIEWS 3
#define EXCHSHARES 1
#define EXCHPRICES 2
#define EXCHFUTURES 3
#define EXCHNEXTSTOCK 4
#define EXCHBUY 5
#define EXCHSELL 6
#define EXCHNEXTCROP 7
#define EXCHFUTURE 8
#define EXCHOPTIONS 9
#define EXCHNAMELEN 25

const char* exch_labels[EXCHOPTIONS]={ "Back","Shares","Share Prices","Futures","Next Company","Buy 10","Sell 10","Next Crop","Sell a Load" };

const char* shares_about="A share is worth what it pays over what the bank pays, and more for a company that's growing. People pay more than that after a few good years, until the bubble pops. A bank panic knocks every share down, and a bank that fails takes its shares with it. The broker in town takes 2%.";
const char* futures_about="Sell a load of a crop now for next year's harvest. If it sells for less than that at the harvest you get the difference, and if it sells for more you pay it. You can sell a load ahead for every farm you have. The Grain Exchange reads about El Nino and La Nina in the papers, but only the Almanac knows next year's weather.";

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

struct crop* picked_crop(struct game* game) {
    struct crop *crop=game->crops;
    int n;
    exchange.pick_crop=keep_between(exchange.pick_crop,0,count_crops(game->crops)-1);
    for (n=0;n<exchange.pick_crop&&crop->next_crop!=NULL;n++) { crop=crop->next_crop; }
    return crop;
}

/* "Railroad: The Great Lakes Line. It paid $0.80 a share, 6.1% of the price. People are paying 23% more than it's worth" */
void stock_line(char* text,struct game* game,int stock) {
    char name[60];
    int yield=exchange.dividend[stock]*1000/bigger(exchange.price[stock],1);
    stock_name(name,game,stock);
    text[0]='\0';
    text_add(text,tr(stock_table[stock].kind));text_add(text,": ");text_add(text,name);text_add(text,". ");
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

/* "The Grain Exchange expects La Nina next year" */
void futures_line(char* text,struct game* game) {
    text[0]='\0';
    if (game->year<FUTURESYEAR) { text_add(text,tr("The Board of Trade doesn't open until 1848."));return; }
    text_add(text,tr("You can sell"));text_add(text," ");text_add_int(text,futures_room(game));text_add(text," ");
    text_add(text,tr("more loads ahead."));
    if (weather.next_enso>=ENSOON) { text_add(text," ");text_add(text,tr("The Grain Exchange expects El Nino next year."));}
    if (weather.next_enso<=-ENSOON) { text_add(text," ");text_add(text,tr("The Grain Exchange expects La Nina next year.")); }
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

void print_exchange_prices(struct game* game) {
    char text[200],name[60];
    int n,index=keep_between(game->year-1800,0,GAMEYEARS-1),then=keep_between(index-10,0,GAMEYEARS-1);
    say("10 years ago, and now\n");
    for (n=0;n<STOCKCOUNT;n++) {
        if (!exchange.open[n]) { continue; }
        stock_name(name,game,n);
        text[0]='\0';text_add(text,name);text_add(text,": ");
        if (exchange.past_price[n][then]>0) { text_add_price(text,exchange.past_price[n][then]);text_add(text," -> "); }
        text_add_price(text,exchange.past_price[n][index]);text_add(text,"\n");
        print_text(text);
    }
}

void print_exchange_futures(struct game* game) {
    struct crop *crop;
    char text[300];
    int n;
    for (crop=game->crops,n=0;crop!=NULL;crop=crop->next_crop,n++) {
        text[0]='\0';text_add(text,(n==exchange.pick_crop)?"> ":"  ");
        text_add(text,crop->name);text_add(text,": ");text_add(text,tr("this year"));text_add(text," $");text_add_int(text,crop->price);
        text_add(text,", ");text_add(text,tr("next harvest"));text_add(text," $");text_add_int(text,futures_price(crop));text_add(text,"\n");
        print_text(text);
    }
    for (n=0;n<FUTURES;n++) {
        if (exchange.fut_good[n]==NOGOOD) { continue; }
        text[0]='\0';text_add(text,tr("You sold"));text_add(text," ");text_add_int(text,exchange.fut_loads[n]);text_add(text," ");
        text_add(text,good_table[exchange.fut_good[n]].name);text_add(text," ");text_add(text,tr("at"));text_add(text," $");
        text_add_int(text,exchange.fut_price[n]);text_add(text," ");text_add(text,tr("for"));text_add(text," ");
        text_add_int(text,exchange.fut_year[n]);text_add(text,"\n");
        print_text(text);
    }
    futures_line(text,game);print_text(text);say("\n");
}

void print_exchange_view(struct game* game,int view) {
    switch (view) {
        case EXCHPRICES: { print_exchange_prices(game);break; }
        case EXCHFUTURES: { print_exchange_futures(game);break; }
        default: { print_exchange_shares(game);break; }
    }
}

/* ─── GUI ───────────────────────────────────────────────────────── */

int gui_exchange_shares(struct game* game) {
    char text[300],name[60];
    int n,y=GRAPHTOP;
    unsigned int color;
    gfx_draw_string(TABLEX,GRAPHTOP-15,"Shares on the exchange",WHITE);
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

/* every company's share price every year, in dollars */
int gui_exchange_prices(struct game* game) {
    int count=keep_between(game->year-1800+1,1,GAMEYEARS),n,i,most=100,top,tick,x,y,last_x=0,last_y=0,drawn;
    for (n=0;n<STOCKCOUNT;n++) { for (i=0;i<count;i++) { most=bigger(most,exchange.past_price[n][i]); } }
    tick=nice_step(bigger((most/100+4)/5,1));
    top=tick*5;
    gui_graph_frame(0,top,tick,"Share prices every year, in dollars","$",1800,count);
    for (n=0;n<STOCKCOUNT;n++) {
        drawn=0;
        for (i=0;i<count;i++) {
            if (exchange.past_price[n][i]<=0) { drawn=0;continue; }
            x=graph_x(i,count);
            y=graph_y(keep_between(exchange.past_price[n][i],0,top*100),0,top*100);
            if (drawn) { gfx_line(last_x,last_y,x,y,stock_table[n].color); }
            last_x=x;last_y=y;drawn=1;
        }
    }
    x=GRAPHLEFT;y=GRAPHTOP+GRAPHH+20;
    for (n=0;n<STOCKCOUNT;n++) {
        if (!exchange.open[n]) { continue; }
        if (x+12+8*(int)my_strlen(tr(stock_table[n].kind))+16>SCREENW-8) { x=GRAPHLEFT;y+=14; }
        x=legend_item(x,y,stock_table[n].color,stock_table[n].kind);
    }
    y+=16;
    if (exchange.crash_year>0) {
        char text[100];
        text[0]='\0';text_add(text,tr("The last crash was in"));text_add(text," ");text_add_int(text,exchange.crash_year);text_add(text,".");
        y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,RED)+4;
    }
    return y;
}

int gui_exchange_futures(struct game* game) {
    struct crop *crop;
    char text[300];
    int n,y=GRAPHTOP;
    unsigned int color;
    gfx_draw_string(TABLEX,GRAPHTOP-15,"Crops sold ahead of the harvest",WHITE);
    gfx_draw_string(TABLEX,y,"Crop",GRAY);
    gfx_draw_string(TABLEX+120,y,"This year",GRAY);
    gfx_draw_string(TABLEX+216,y,"Next harvest",GRAY);
    y+=TABLEROW+2;
    for (crop=game->crops,n=0;crop!=NULL;crop=crop->next_crop,n++) {
        color=(n==exchange.pick_crop)?YELLOW:crop->color;
        if (n==exchange.pick_crop) { gfx_draw_raw(TABLEX-10,y,">",YELLOW); }
        gfx_draw_raw(TABLEX,y,crop->name,color);
        text[0]='\0';text_add(text,"$");text_add_int(text,crop->price);gfx_draw_raw(TABLEX+120,y,text,color);
        text[0]='\0';
        if (game->year>=FUTURESYEAR) { text_add(text,"$");text_add_int(text,futures_price(crop)); } else { text_add(text,"-"); }
        gfx_draw_raw(TABLEX+216,y,text,color);
        y+=TABLEROW;
    }
    y+=8;
    for (n=0;n<FUTURES;n++) {
        if (exchange.fut_good[n]==NOGOOD) { continue; }
        text[0]='\0';text_add(text,tr("You sold"));text_add(text," ");text_add_int(text,exchange.fut_loads[n]);text_add(text," ");
        text_add(text,good_table[exchange.fut_good[n]].name);text_add(text," ");text_add(text,tr("at"));text_add(text," $");
        text_add_int(text,exchange.fut_price[n]);text_add(text," ");text_add(text,tr("for"));text_add(text," ");
        text_add_int(text,exchange.fut_year[n]);
        gfx_draw_raw(TABLEX,y,text,WHITE);y+=TABLEROW;
    }
    y+=4;
    futures_line(text,game);
    y=gfx_draw_wrapped(TABLEX,y,62,text,WHITE)+4;
    return gfx_draw_wrapped(TABLEX,y,62,tr(futures_about),GRAY);
}

void gui_exchange(struct game* game,int view) {
    static char buy_text[60],sell_text[60],future_text[60];
    struct crop *crop=picked_crop(game);
    int n,stock=exchange.pick_stock;
    if (!gfx_present()) { return; }
    ui_screen("Exchange",GOLD);
    buy_text[0]='\0';text_add(buy_text,tr("Buy 10"));text_add(buy_text," (-$");text_add_int(buy_text,lot_dollars(stock)+broker_fee(lot_dollars(stock)));text_add(buy_text,")");
    sell_text[0]='\0';text_add(sell_text,tr("Sell 10"));text_add(sell_text," (+$");text_add_int(sell_text,lot_dollars(stock)-broker_fee(lot_dollars(stock)));text_add(sell_text,")");
    future_text[0]='\0';text_add(future_text,tr("Sell a Load"));text_add(future_text," ($");text_add_int(future_text,futures_price(crop));text_add(future_text,")");
    for (n=0;n<EXCHOPTIONS;n++) {
        if (n==EXCHBUY) { ui_button(UITOP,n,buy_text,NULL,0);continue; }
        if (n==EXCHSELL) { ui_button(UITOP,n,sell_text,NULL,0);continue; }
        if (n==EXCHFUTURE) { ui_button(UITOP,n,future_text,NULL,0);continue; }
        ui_button(UITOP,n,exch_labels[n],NULL,view==n);
    }
    switch (view) {
        case EXCHPRICES: { gui_exchange_prices(game);break; }
        case EXCHFUTURES: { gui_exchange_futures(game);break; }
        default: { gui_exchange_shares(game);break; }
    }
    ui_hint("Shares pay what the company really made. Futures pay the difference at the harvest.");
}

/* says what a button did, and puts trades in the History */
void exchange_did(struct game* game,int pick,int worked) {
    char text[200],name[60];
    text[0]='\0';
    if (pick==EXCHBUY||pick==EXCHSELL) {
        stock_name(name,game,exchange.pick_stock);
        if (!worked) {
            feedback_update((pick==EXCHBUY)?"Can't buy those shares.\n":"You don't have 10 of those shares.\n");
            return;
        }
        text_add(text,tr((pick==EXCHBUY)?"Bought 10 shares of":"Sold 10 shares of"));text_add(text," ");text_add(text,name);
        text_add(text," ");text_add(text,tr("at"));text_add(text," ");text_add_price(text,exchange.price[exchange.pick_stock]);
        history_add((pick==EXCHBUY)?CYAN:ORANGE,text);
    }
    if (pick==EXCHFUTURE) {
        if (!worked) { feedback_update("Can't sell any more ahead.\n");return; }
        text_add(text,tr("Sold a load of"));text_add(text," ");text_add(text,picked_crop(game)->name);text_add(text," ");
        text_add(text,tr("ahead at"));text_add(text," $");text_add_int(text,futures_price(picked_crop(game)));
        history_add(CYAN,text);
    }
    if (text[0]!='\0') { print_text(text);say("\n"); }
}

void exchange_menu(struct game* game,int* ans) {
    char prompt[300];
    int view=EXCHSHARES,pick,worked;

    if (!exchange.open[exchange.pick_stock]) { next_stock(); }
    say("\n=== ");say("Exchange");say(" ===\n");
    print_exchange_view(game,view);
    options_prompt(prompt,exch_labels,EXCHOPTIONS);
    gui_exchange(game,view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans<1||*ans>EXCHOPTIONS) {
            feedback_update("Num too large.\n");
        } else {
            pick=*ans-1;
            worked=1;
            if (pick<=EXCHVIEWS) { view=pick; }
            if (pick==EXCHNEXTSTOCK) { next_stock();view=EXCHSHARES; }
            if (pick==EXCHBUY) { worked=buy_shares(game,exchange.pick_stock);view=EXCHSHARES; }
            if (pick==EXCHSELL) { worked=sell_shares(game,exchange.pick_stock);view=EXCHSHARES; }
            if (pick==EXCHNEXTCROP) { exchange.pick_crop=(exchange.pick_crop+1)%bigger(count_crops(game->crops),1);view=EXCHFUTURES; }
            if (pick==EXCHFUTURE) { worked=sell_future(game,picked_crop(game));view=EXCHFUTURES; }
            exchange_did(game,pick,worked);
            print_exchange_view(game,view);
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_exchange(game,view);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

#endif
