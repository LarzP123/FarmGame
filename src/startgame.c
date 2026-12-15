#include "events.c"

extern unsigned long get_time();
extern void set_rand(unsigned long seed);

int main() {
    int ans=5;
    struct game game;
    create_thread(0,0,prompt_num_async,&ans,0,0);
    new_game(&game);

    if (!gfx_init("My Graphics")) { return 1; }
    set_rand(get_time());

    for (game.year=1800;game.year<1900;game.year++) {
        print_text("Year: ");print_int(game.year);print_text("\n");
        gui_basic_utils(game.money,game.year);
        yearly_events(&game,&ans);
        market_harvest(game.market,game.farms,game.crops,game.effects,game.year);
        game.money+=farm_growth_effects(game.farms,game.crops,game.effects);
        game.money-=expenses_effects(game.farms,game.effects,game.crops);
        market_plan_next_year(game.market,game.crops);
        market_record_year(game.market,game.money,game.year);
        gui_basic_utils(game.money,game.year);
        market_report_menu(game.market,game.crops,game.effects,game.money,game.year,&ans);
        gui_basic_utils(game.money,game.year);
        purchase_items(&game.farms,&game.money,&ans,game.effects,game.crops);
        gui_basic_utils(game.money,game.year);
        print_crop_prices(game.crops);
        print_farm_minerals(game.farms);
        prompt_new_crops(game.farms,game.crops,&ans,game.effects);
        game.effects=tick_effects(game.effects);
        print_text("-------------");
        print_text("\033[2J\033[H");
    }

    gfx_shutdown();
    return 0;
}
