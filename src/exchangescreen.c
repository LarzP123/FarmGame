#ifndef EXCHANGESCREEN
#define EXCHANGESCREEN

#include "bankscreen.c"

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
        else if (*ans<1||*ans>EXCHOPTIONS) { feedback_update("Num too large.\n");*ans=0;say(prompt);continue; }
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

#endif
