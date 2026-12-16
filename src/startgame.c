#include "adjustfarmsetup.c"

extern unsigned long get_time();
extern void set_rand(unsigned long seed);

int main() {
    int year,money=50,ans=5;
    create_thread(0,0,prompt_num_async,&ans,0,0);
    struct crop* crops=create_initial_crops();
    struct farm* farms=add_farm(NULL);
    struct market* market=create_market();

    if (!gfx_init("My Graphics")) { return 1; }
    set_rand(get_time());

    for (year=1800;year<1900;year++) {
        print_text("Year: ");print_int(year);print_text("\n");
        market_harvest(market,farms,crops,year);
        money+=farm_growth_effects(farms,crops);
        money-=expenses_effects(farms);
        market_plan_next_year(market,crops);
        market_record_year(market,money,year);
        gui_basic_utils(money,year);
        market_report_menu(market,crops,money,year,&ans);
        gui_basic_utils(money,year);
        purchase_items(&farms,&money,&ans);
        gui_basic_utils(money,year);
        print_crop_prices(crops);
        print_farm_minerals(farms);
        prompt_new_crops(farms,crops,&ans);
        print_text("-------------");
        print_text("\033[2J\033[H");
    }

    gfx_shutdown();
    return 0;
}
