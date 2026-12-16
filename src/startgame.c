#include "store.c"

extern unsigned long get_time();
extern void set_rand(unsigned long seed);

int main() {
    int ans=5;
    struct game game;
    create_thread(0,0,prompt_num_async,&ans,0,0);
    set_rand(get_time()); /* before new_game, so every game gets different things at the General Store */
    new_game(&game);

    if (!gfx_init("My Graphics")) { return 1; }

    for (game.year=1800;game.year<1900;game.year++) {
        print_text("Year: ");print_int(game.year);print_text("\n");
        gui_basic_utils(game.money,game.year);
        yearly_events(&game,&ans);
        stock_arrivals(&game,&ans);
        market_harvest(game.market,game.farms,game.crops,game.effects,game.year);
        game.money+=farm_growth_effects(game.farms,game.crops,game.effects,&game.items);
        game.money-=expenses_effects(game.farms,game.effects,game.crops,&game.items);
        market_plan_next_year(game.market,game.crops);
        almanac_news(&game.items,game.market);
        market_record_year(game.market,game.money,game.year);
        gui_basic_utils(game.money,game.year);
        market_report_menu(game.market,game.crops,game.effects,game.money,game.year,&ans);
        gui_basic_utils(game.money,game.year);
        while (purchase_items(&game.farms,&game.money,&ans,&game.effects,game.crops)==4) {
            general_store(&game,&ans);
            gui_basic_utils(game.money,game.year);
        }
        gui_basic_utils(game.money,game.year);
        print_crop_prices(game.crops);
        print_farm_minerals(game.farms);
        prompt_new_crops(game.farms,game.crops,&ans,game.effects,&game.items);
        game.effects=tick_effects(game.effects);
        print_text("-------------");
        print_text("\033[2J\033[H");
    }

    gfx_shutdown();
    return 0;
}
