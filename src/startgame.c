#include "tabs.c"
#include "farmhouse.c"
#include "kintree.c"
#include "familytree.c"
#include "kinscreen.c"
#include "seasons.c"
#include "socials.c"
#include "deepscreen.c"
#include "barnscreen.c"
#include "sickscreen.c"
#include "soulscreen.c"
#include "townhall.c"

extern unsigned long get_time();
extern void set_rand(unsigned long seed);

/* plays from game->year until the game is over */
/* Returns 1 if they played to the end, 0 if they quit to the menu */
/* the header goes back to showing nothing about a game */
void ui_game_over() {
    ui_step=-1;ui_last_year=0;ui_farms=0;ui_back=0;ui_at_town=0;
    tab_game=NULL;ui_draw_view=NULL;
    watching=0;watch_to_end=0;watch_quit=0;watch_final=0;
    watch_tab=TABHOME;watch_report_view=VIEWTHISYEAR;enter_pressed=0;
}

/* Back from planting returns here without replaying the harvest or autosave. */
int plan_season(struct game* game,int* ans,int first_year) {
    int pick;
    const char* quit_choices[2]={ "Keep playing","Quit to Menu" };
    int before=game->money;
    trade_in=trade_out=0;
    town_note[0]='\0';
    while (1) {
        ui_step=2;
        if (game->money>before) { trade_in+=game->money-before; }
        else { trade_out+=before-game->money; }
        before=game->money;
        gui_basic_utils(game->money,game->year);
        {
            pick=purchase_items(&game->farms,&game->money,ans,&game->effects,game->crops,first_year);
            book_rest("Land");
            switch (pick) {
                case 1: family_menu(game,ans);book_rest("Family");continue;
                case 11: tavern_menu(game,ans);book_rest("Tavern");if (life.line_ended) { return 1; } continue;
                case 12: animals_menu(game,ans);book_rest("Animals");continue;
                case 13: outing(game,ans,1);book_rest("Fish sold");continue;
                case 14: money_menu(game,ans);continue;
                case 15: town_menu(game,ans);book_rest("Town");if (life.line_ended) { return 1; } continue;
                case 2: hiring_menu(game,ans);book_rest("Workers");continue;
                case 3: workers_menu(game,ans);continue;
                case 4: outing(game,ans,0);book_rest("Market trips");continue;
                case 5:
                    if (game->year<game->last_year&&life.season<3) { next_season(game);book_rest("Animals");continue; }
                    break;
                case 9: save_menu(game,ans);continue;
                case 10:
                    if (menu_screen("Leave the farm?","The autosave is from the start of this year. If you quit, you will replay this harvest and your choices.",quit_choices,NULL,2,ans)==2) { return 0; }
                    continue;
                case TOWNREPORT: market_report_menu(game->market,game->crops,game->effects,game->money,game->year,ans);continue;
                case TOWNBANK: bank_menu(game,ans);book_rest("Bank");continue;
                case TOWNNATION: nation_menu(game,ans);continue;
                case TOWNECONOMY: economy_menu(game,ans);continue;
                case TOWNSHIP: shipping_menu(game,ans);book_rest("Shipping");continue;
                case TOWNTRADE: exchange_menu(game,ans);book_rest("Shares and futures");continue;
                default: continue; /* land transactions have already happened */
            }
            if (game->year==game->last_year) { return 1; }
        }
        ui_step=3;
        gui_basic_utils(game->money,game->year);
        print_crop_prices(game->crops);
        print_farm_minerals(game->farms);
        if (prompt_new_crops(game->farms,game->crops,ans,game->effects,&game->items,first_year)) {
            next_season(game);life.season=0;return 1;
        }
    }
}

int play_game(struct game* game,int* ans) {
    int first_year,history_start;
    char text[HISTORYLEN];
    ui_last_year=game->last_year;
    tab_game=game;
    book_money=&game->money;
    if (this_year.year==0) { this_year.money_start=game->money; }
    outcome.open=0;history_story=NULL;
    ui_draw_view=draw_tab;
    watch_tab=TABHOME;
    for (;game->year<=game->last_year;game->year++) {
        first_year=(game->year==1800); /* the tips only get printed the first year, after that you know */
        if (!watching) { autosave(game); }
        ui_farms=count_farms(game->farms);
        ui_step=0;
        history_year=game->year;
        history_start=history_first;
        year_start(game->year);
        turn_roll();
        say("Year: ");print_int(game->year);say("\n");
        gui_basic_utils(game->money,game->year);
        weather_year(game);
        if (!watching) { ground_year(game); }
        nation_year(game,ans);
        if (watching) {
            market_harvest(game->market,NULL,game->crops,game->effects,game->year);
            makers_year(&game->items,game->market,game->year);
            market_plan_next_year(game->market,game->crops);
            town_turn(NULL,game->year,NULL);land_year(game->market,game->year);
            market_record_year(game->market,0,game->year);
            /* Follow a viewed event as the oldest history entries expire. */
            if (watch_tab==TABHISTORY&&detail_spot>=0) {
                detail_spot-=(history_first-history_start+HISTORYMAX)%HISTORYMAX;
            }
            ui_step=1;
            watch_final=game->year==game->last_year;
            if (watch_final) { watch_to_end=0; }
            market_report_menu(game->market,game->crops,game->effects,0,game->year,ans);
            if (watch_quit) { break; }
            game->effects=tick_effects(game->effects);
            continue;
        }
        town_turn(game,game->year,ans);
        outcome_show(ans);book_rest("Town");
        labor_year(game,ans);
        if (life.line_ended) {
            game->last_year=game->year;
            ui_game_over();return 1;
        }
        freight_year(game,ans);
        yearly_events(game,ans);
        stock_arrivals(game,ans);
        outcome_show(ans);
        book_rest("Other events");
        year_events_done();
        market_harvest(game->market,game->farms,game->crops,game->effects,game->year);
        makers_year(&game->items,game->market,game->year);
        exchange_year(game);
        tools_wear(game);
        game->money+=farm_growth_effects(growing_percent,game->farms,game->crops,game->effects,&game->items);
        insurance_pays(game);
        soil_weather(game);
        ship_season(game,ans);
        book_rest("Shipping");outcome_show(ans);
        game->money-=expenses_effects(game->farms,game->effects,game->crops,&game->items);
        game->money-=nation_taxes(game);
        book_rest("Federal taxes");
        pay_town_tax(game);mortgage_year(game);
        game->money+=bank_interest(game->market,game->money);
        book_rest("Bank interest");
        foreclose(game);
        book_rest("Farms the bank took");
        /* "Harvest: Made $94, spent $25: +$69" */
        text[0]='\0';text_add(text,tr("Harvest"));text_add(text,": ");
        year_total_text(&this_year,text+my_strlen(text));
        money_record(game);
        history_add((this_year.income>=this_year.expenses)?GREEN:RED,text);
        market_plan_next_year(game->market,game->crops);
        almanac_news(&game->items,game->market);
        land_year(game->market,game->year);barn_year();
        market_record_year(game->market,game->money,game->year);
        ui_step=1;
        gui_basic_utils(game->money,game->year);
        data_add_year(game);
        if (!plan_season(game,ans,first_year)) {
            say("Back to the main menu. The Autosave has the start of ");print_int(game->year);say(".\n");
            ui_game_over();
            return 0;
        }
        money_past.out[keep_between(game->year-1800,0,GAMEYEARS-1)]=this_year.expenses;
        if (life.line_ended) { game->last_year=game->year;break; }
        game->effects=tick_effects(game->effects);
        say("-------------");
        clear_screen();
    }
    if (watching) { ui_game_over();return 0; }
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
            new_game_setup(&game,&ans);
            if (!watching) { start_log(1);data_start(&game); }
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
