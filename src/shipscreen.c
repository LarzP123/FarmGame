#ifndef SHIPSCREEN
#define SHIPSCREEN

#include "laborscreen.c"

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

/* "$3.65" from hundredths at 1800 prices */
void text_add_freight(char* text,int hundredths) {
    int cents=town_dollars(hundredths);
    text_add(text,"$");text_add_int(text,cents/100);text_add(text,".");
    if (cents%100<10) { text_add(text,"0"); }
    text_add_int(text,cents%100);
}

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
        text_add(text,tr("Hauling a harvest to the landing costs"));text_add(text," ");text_add_freight(text,team_haul(freight.team,year));text_add(text,".");
        return 1;
    }
    if (line==row++) { return 1; }
    for (route=0;route<ROUTES;route++) {
        if (line==row++) {
            text_add(text,tr(route_table[route].name));text_add(text,": ");
            if (route_open(route,year)) {
                text_add_freight(text,route_cost(route,year));text_add(text," ");text_add(text,tr("a harvest"));text_add(text,", ");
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
            if (freight.past_cost[route][index]>0) { text_add_freight(text,freight.past_cost[route][index]); } else { text_add(text,"-"); }
            str_len=print_text(text);
            while (str_len++<8) { say(" "); }
        }
        say("\n");
    }
}

void team_line(char* text,int team,int year) {
    text[0]='\0';
    text_add(text,tr(team_table[team].name));text_add(text,": $");text_add_int(text,team_price(team));text_add(text,", ");
    text_add(text,tr("hauls for"));text_add(text," ");text_add_freight(text,team_haul(team,year));text_add(text,". ");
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
        t[0]='\0';text_add_freight(t,values[n]);gfx_draw_raw(TABLEX+398,y+2,values[n]?t:"Shut",values[n]?WHITE:GRAY);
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
        if (best==NOROUTE) { text_add(text,"-"); } else { text_add(text,"$");text_add_int(text,net); }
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

/* one way's cost over the years. It isn't drawn in the years it wasn't running */
void ship_series(const int* values,int count,int top,unsigned int color) {
    int i,x,y,last_x=0,last_y=0,drawn=0;
    for (i=0;i<count;i++) {
        if (values[i]<=0) { drawn=0;continue; }
        x=graph_x(i,count);
        y=graph_y(keep_between(values[i],0,top),0,bigger(top,1));
        if (drawn) { gfx_line(last_x,last_y,x,y,color); }
        if (count<=40||i==count-1) { gfx_rect_fill(x-1,y-1,3,3,color); }
        last_x=x;last_y=y;drawn=1;
    }
}

void gui_ship_costs(struct game* game) {
    int count=nation_points(game->year),i,route,highest=10,low,high,tick,x,y;
    for (route=0;route<ROUTES;route++) {
        for (i=0;i<count;i++) { highest=bigger(highest,(freight.past_cost[route][i]+99)/100); }
    }
    nice_range(0,highest,&low,&high,&tick);
    gui_graph_frame(low,high,tick,"What it costs to ship a harvest","$",1800,count);
    for (route=0;route<ROUTES;route++) { ship_series(freight.past_cost[route],count,high*100,route_table[route].color); }
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    for (route=0;route<ROUTES;route++) { legend_wrap(&x,&y,route_table[route].color,route_table[route].name); }
    y+=14;
    gui_bank_note(y,"Dollars for one farm's harvest, with price changes taken out, with your team hauling it to the landing. A gap means that way wasn't running.",GRAY);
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
    if (route==NOROUTE) { text_add(text,"-"); } else { text_add(text,"$");text_add_int(text,net); }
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
            feedback_update("Num too large.\n");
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

#endif
