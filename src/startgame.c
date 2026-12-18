#include "tabs.c"

extern unsigned long get_time();
extern void set_rand(unsigned long seed);

/* plays from game->year until the game is over */
/* Returns 1 if they played to the end, 0 if they quit to the menu */
/* the header goes back to showing nothing about a game */
void ui_game_over() {
    ui_step=-1;ui_last_year=0;ui_farms=0;
    tab_game=NULL;ui_draw_view=NULL;
    watching=0;watch_to_end=0;watch_quit=0;
}

/* in a Just Watch game the farm buys another farm when it has 3 times what one costs, the harvest made money and
there's still a whole year of costs left after. It never sells one */
void watch_town(struct game* game) {
    int price=farm_price(game->effects,count_farms(game->farms));
    char text[HISTORYLEN];
    if (game->money<price*3||game->money-price<this_year.expenses*2||this_year.income<=this_year.expenses||count_farms(game->farms)>=MAXFARMS) { return; }
    game->farms=add_farm(game->farms);
    game->money-=price;
    town_pay(JOBRICHFOLKS,price); /* the rich people who owned the land */
    text[0]='\0';text_add(text,tr("Bought"));text_add(text," ");text_add(text,tr("Farm"));text_add(text," ");text_add_char(text,game->farms->name);
    text_add(text," $");text_add_int(text,price);
    say(text);say("\n");
    history_add(GREEN,text);
    ui_farms=count_farms(game->farms);
}

int play_game(struct game* game,int* ans) {
    int pick,first_year;
    char text[HISTORYLEN];
    ui_last_year=game->last_year;
    tab_game=game;
    ui_draw_view=draw_tab;
    for (;game->year<=game->last_year;game->year++) {
        first_year=(game->year==1800); /* the tips only get printed the first year, after that you know */
        autosave(game);
        ui_farms=count_farms(game->farms);
        ui_step=0;
        history_year=game->year;
        year_start(game->year);
        say("Year: ");print_int(game->year);say("\n");
        gui_basic_utils(game->money,game->year);
        weather_year(game);
        nation_year(game,ans);
        labor_year(game,ans);
        freight_year(game,ans);
        yearly_events(game,ans);
        stock_arrivals(game,ans);
        year_events_done();
        market_harvest(game->market,game->farms,game->crops,game->effects,game->year);
        makers_year(&game->items,game->market,game->year);
        exchange_year(game);
        tools_wear(game);
        game->money+=farm_growth_effects(game->farms,game->crops,game->effects,&game->items);
        soil_weather(game);
        ship_season(game,ans);
        game->money-=expenses_effects(game->farms,game->effects,game->crops,&game->items);
        game->money-=nation_taxes(game);
        game->money+=bank_interest(game->market,game->money);
        foreclose(game);
        /* "Harvest: Made $94, spent $25: +$69" */
        text[0]='\0';text_add(text,tr("Harvest"));text_add(text,": ");
        year_total_text(&this_year,text+my_strlen(text));
        history_add((this_year.income>=this_year.expenses)?GREEN:RED,text);
        market_plan_next_year(game->market,game->crops);
        almanac_news(&game->items,game->market);
        market_record_year(game->market,game->money,game->year);
        ui_step=1;
        gui_basic_utils(game->money,game->year);
        market_report_menu(game->market,game->crops,game->effects,game->money,game->year,ans);
        data_add_year(game);
        ui_step=2;
        gui_basic_utils(game->money,game->year);
        pick=1;
        if (watching) {
            watch_town(game);
            if (watch_quit) { pick=6; }
        } else {
            /* you stay in town until you're done buying, selling and shopping */
            while ((pick=purchase_items(&game->farms,&game->money,ans,&game->effects,game->crops,first_year))!=1&&pick!=6) {
                if (pick==4) { general_store(game,ans); }
                if (pick==5) { save_menu(game,ans); }
                if (pick==7) { bank_menu(game,ans); }
                if (pick==8) { nation_menu(game,ans); }
                if (pick==9) { workers_menu(game,ans); }
                if (pick==10) { shipping_menu(game,ans); }
                gui_basic_utils(game->money,game->year);
            }
        }
        if (pick==6) {
            say("Back to the main menu. The Autosave has the start of ");print_int(game->year);say(".\n");
            ui_game_over();
            return 0;
        }
        ui_step=3;
        gui_basic_utils(game->money,game->year);
        print_crop_prices(game->crops);
        print_farm_minerals(game->farms);
        if (watching) {
            plant_the_rest(game->farms,game->farms,game->crops,game->effects,&game->items);
            history_planting(game->farms,game->crops,1);
        } else {
            prompt_new_crops(game->farms,game->crops,ans,game->effects,&game->items,first_year);
        }
        game->effects=tick_effects(game->effects);
        say("-------------");
        clear_screen();
    }
    ui_game_over();
    return 1;
}

int main() {
    int ans=5,menu_pick;
    struct game game;
    create_thread(0,0,prompt_num_async,&ans,0,0);
    set_rand(get_time());
    load_settings(); /* before new_game, so every game gets different things at the General Store */

    if (!gfx_init("Farm Game")) { return 1; }

    while (1) {
        menu_pick=main_menu(&ans);
        if (menu_pick==MENUQUIT) { break; }
        if (menu_pick==MENUHOWTO) { how_to_play(&ans);continue; }
        if (menu_pick==MENUSETTINGS) { settings_menu(&ans);continue; }
        if (menu_pick==MENULOAD) {
            if (!load_menu(&game,&ans)) { continue; }
        } else {
            start_log(1);
            new_game_setup(&game,&ans);
            data_start(&game);
        }
        if (!play_game(&game,&ans)) { end_game(&game);stop_log();continue; }
        menu_pick=game_over(&game,&ans);
        end_game(&game);
        stop_log();
        if (menu_pick==2) { break; }
    }

    gfx_shutdown();
    return 0;
}
