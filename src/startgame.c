#include "save.c"

extern unsigned long get_time();
extern void set_rand(unsigned long seed);

/* plays from game->year until the game is over */
/* Returns 1 if they played to the end, 0 if they quit to the menu */
int play_game(struct game* game,int* ans) {
    int pick;
    for (;game->year<=game->last_year;game->year++) {
        autosave(game);
        say("Year: ");print_int(game->year);say("\n");
        gui_basic_utils(game->money,game->year);
        yearly_events(game,ans);
        stock_arrivals(game,ans);
        market_harvest(game->market,game->farms,game->crops,game->effects,game->year);
        game->money+=farm_growth_effects(game->farms,game->crops,game->effects,&game->items);
        game->money-=expenses_effects(game->farms,game->effects,game->crops,&game->items);
        market_plan_next_year(game->market,game->crops);
        almanac_news(&game->items,game->market);
        market_record_year(game->market,game->money,game->year);
        gui_basic_utils(game->money,game->year);
        market_report_menu(game->market,game->crops,game->effects,game->money,game->year,ans);
        gui_basic_utils(game->money,game->year);
        while ((pick=purchase_items(&game->farms,&game->money,ans,&game->effects,game->crops))==4||pick==5) {
            if (pick==4) { general_store(game,ans); } else { save_menu(game,ans); }
            gui_basic_utils(game->money,game->year);
        }
        if (pick==6) {
            say("Back to the main menu. The Autosave has the start of ");print_int(game->year);say(".\n");
            return 0;
        }
        gui_basic_utils(game->money,game->year);
        print_crop_prices(game->crops);
        print_farm_minerals(game->farms);
        prompt_new_crops(game->farms,game->crops,ans,game->effects,&game->items);
        game->effects=tick_effects(game->effects);
        say("-------------");
        clear_screen();
    }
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
