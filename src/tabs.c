#ifndef TABS
#define TABS

#include "shipscreen.c"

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
#include "cropland.c"
#include "charts.c"
#include "econscreen.c"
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
    text_add(text,tr("Upkeep"));text_add(text," $");text_add_int(text,farm_upkeep(game->effects,count));text_add(text," ");text_add(text,tr("a year"));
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
    int view;
    for (view=1;view<=ECONVIEWS;view++) {
        add_plain_button(UILEFT,UITOP+(view-1)*UIROW,UIBUTTONW,UIBUTTONH,econ_labels[view],VIEWCODE-view,view==econ_view);
    }
    gui_econ_view(&game->market->county,econ_view);
    gui_econ_numbers(&game->market->county,UITOP+ECONVIEWS*UIROW+8);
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
    if (tab==TABECONOMY&&click!=0) { econ_view=keep_between(VIEWCODE-click,1,ECONVIEWS); }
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
