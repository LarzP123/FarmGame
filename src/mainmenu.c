#ifndef MAINMENU
#define MAINMENU

#include "store.c"

extern void print_bytes(const char* buf,int size);
extern void log_bytes(const char* buf,int size);

/*
The title screen, setting up a new game, How to Play, and the end of the game.
*/

#define MENUNEWGAME 1
#define MENULOAD 2
#define MENUHOWTO 3
#define MENUQUIT 4

#define HOWTOPAGES 5
#define RANKCOUNT 7

/* clears the terminal. The log just gets a blank line, so it reads top to bottom when it's printed back out */
void clear_screen() {
    print_bytes("\033[2J\033[H",7);
    log_bytes("\n",1);
}

/* waits for them to pick 1 to option_count from the terminal or a button. Draw the buttons first */
int wait_for_pick(const char* prompt,int option_count,int* ans) {
    print_text(prompt);
    *ans=0;
    while (*ans==0) {
        gfx_present();
        button_detect(ans);
        if (*ans>option_count||*ans<0) {
            feedback_update("Num too large.\n");
            *ans=0;
            print_text(prompt);
        }
    }
    free_buttons();
    return *ans;
}

/* builds "1-New Game, 2-How to Play. What do: " */
void options_prompt(char* prompt,const char** options,int option_count) {
    int n;
    prompt[0]='\0';
    for (n=0;n<option_count;n++) {
        if (n>0) { text_add(prompt,", "); }
        text_add_int(prompt,n+1);text_add(prompt,"-");text_add(prompt,options[n]);
    }
    text_add(prompt,". What do: ");
}

/* ─── the title screen ──────────────────────────────────────────── */

const char* title_art[]={
    "  _____                        ____",
    " |  ___|_ _ _ __ _ __ ___     / ___| __ _ _ __ ___   ___",
    " | |_ / _` | '__| '_ ` _ \\   | |  _ / _` | '_ ` _ \\ / _ \\",
    " |  _| (_| | |  | | | | | |  | |_| | (_| | | | | | |  __/",
    " |_|  \\__,_|_|  |_| |_| |_|   \\____|\\__,_|_| |_| |_|\\___|",
    ""
};

void gui_barn(int left_x,int top_y) {
    int row,half;
    /* the roof is a triangle drawn one line at a time */
    for (row=0;row<70;row+=2) {
        half=row*110/70;
        gfx_hline(left_x+90-half,left_x+90+half,top_y+row,BROWN);
    }
    gfx_line(left_x+90,top_y,left_x-20,top_y+70,WHITE);
    gfx_line(left_x+90,top_y,left_x+200,top_y+70,WHITE);
    /* walls, hay loft, and the big door with an X on it */
    gfx_rect_hatch(left_x,top_y+70,180,130,RED,4);
    gfx_rect(left_x,top_y+70,180,130,RED);
    gfx_rect_hatch(left_x+75,top_y+80,30,25,YELLOW,3);
    gfx_rect(left_x+75,top_y+80,30,25,WHITE);
    gfx_rect_fill(left_x+60,top_y+120,60,80,BLACK);
    gfx_rect(left_x+60,top_y+120,60,80,WHITE);
    gfx_line(left_x+60,top_y+120,left_x+120,top_y+199,WHITE);
    gfx_line(left_x+120,top_y+120,left_x+60,top_y+199,WHITE);
}

void gui_title_screen(const char** options,int option_count) {
    int n,x;
    int one_slice[1]={ 1 };
    const unsigned int sun_color[1]={ YELLOW };
    const unsigned int silo_color[1]={ GRAY };

    if (!gfx_present()) { return; }
    gfx_clear(0);

    /* sun with rays */
    gfx_pie(700,90,40,one_slice,1,sun_color);
    gfx_line(700,30,700,16,YELLOW);gfx_line(700,150,700,170,YELLOW);
    gfx_line(640,90,620,90,YELLOW);gfx_line(760,90,780,90,YELLOW);
    gfx_line(658,48,644,34,YELLOW);gfx_line(742,48,756,34,YELLOW);
    gfx_line(658,132,644,146,YELLOW);gfx_line(742,132,756,146,YELLOW);

    /* the name with a shadow */
    gfx_draw_big_string(188,44,"FARM GAME",6,RED);
    gfx_draw_big_string(184,40,"FARM GAME",6,YELLOW);
    gfx_draw_string(224,104,"Grow crops. Get rich. Watch out for locusts.",GREEN);

    /* silo, then the barn in front of it */
    gfx_pie(300,230,25,one_slice,1,silo_color);
    gfx_rect_fill(275,230,50,200,BLACK);
    gfx_rect_hatch(275,230,50,200,GRAY,4);
    gfx_rect(275,230,50,200,WHITE);
    gui_barn(70,230);

    /* fence */
    gfx_hline(0,799,412,WHITE);
    gfx_hline(0,799,424,WHITE);
    for (x=10;x<800;x+=40) { gfx_vline(x,404,436,WHITE); }

    /* rows of crops */
    for (n=0;n<5;n++) {
        gfx_rect_hatch(0,440+n*32,800,28,(n%2==0)?GREEN:YELLOW,6);
    }

    for (n=0;n<option_count;n++) {
        add_button(480,190+n*50,260,36,(char*)options[n],n+1,0,0);
    }
}

const char* title_options[]={ "New Game","Load Game","How to Play","Quit" };

int main_menu(int* ans) {
    char prompt[100];
    int n;
    clear_screen();
    for (n=0;title_art[n][0]!='\0';n++) { print_text(title_art[n]);print_text("\n"); }
    print_text("\nGrow crops. Get rich. Watch out for locusts.\n\n");
    options_prompt(prompt,title_options,4);
    gui_title_screen(title_options,4);
    return wait_for_pick(prompt,4,ans);
}

/* ─── a plain menu screen ───────────────────────────────────────── */

/* big title, some words, then buttons with a note next to each one */
void gui_menu(const char* title,const char* text,const char** options,const char** abouts,int option_count) {
    int n,text_bottom;

    if (!gfx_present()) { return; }
    gfx_clear(15);
    gfx_draw_big_string(40,30,title,2,YELLOW);
    text_bottom=gfx_draw_wrapped(40,60,90,text,WHITE);
    if (text_bottom<100) { text_bottom=100; }
    for (n=0;n<option_count;n++) {
        add_button(40,text_bottom+10+n*45,260,35,(char*)options[n],n+1,0,0);
        if (abouts!=NULL) { gfx_draw_wrapped(315,text_bottom+16+n*45,58,abouts[n],GRAY); }
    }
}

int menu_screen(const char* title,const char* text,const char** options,const char** abouts,int option_count,int* ans) {
    char prompt[200];
    int n;
    print_text("\n=== ");print_text(title);print_text(" ===\n");
    if (text[0]!='\0') { print_text(text);print_text("\n"); }
    if (abouts!=NULL) {
        for (n=0;n<option_count;n++) {
            print_int(n+1);print_text("-");print_text(options[n]);
            if (abouts[n][0]!='\0') { print_text(": ");print_text(abouts[n]); }
            print_text("\n");
        }
    }
    options_prompt(prompt,options,option_count);
    gui_menu(title,text,options,abouts,option_count);
    return wait_for_pick(prompt,option_count,ans);
}

/* ─── how to play ───────────────────────────────────────────────── */

const char* howto_titles[HOWTOPAGES]={ "The Basics","Crops and Minerals","The Market","Random Events","The General Store" };
const char* howto_pages[HOWTOPAGES]={
    "It's 1800 and you just got your first farm. Every year goes like this:\n"
    "1. Something might happen. Bandits, droughts, rich uncles, who knows.\n"
    "2. Your farms harvest and you get paid for whatever they grew.\n"
    "3. You pay to run your farms.\n"
    "4. The Market Report shows what's going on in town.\n"
    "5. You can buy a farm, sell a farm, go to the General Store, or save.\n"
    "6. You pick what every farm plants next year.\n\n"
    "Type the number of what you want in the terminal, or click a button. "
    "When the game is over you get a rank for how rich you are.\n\n"
    "The game saves itself at the start of every year. Load Game on the main menu picks up where you left off "
    "and prints everything that happened back out in the terminal.",

    "Every farm has 5 minerals: N, K, Mo, P and C. Every crop adds 10% of one and uses up 10% of another. "
    "You can't plant a crop on a farm that is out of what it uses up.\n\n"
    "Beans, Corn, Squash and Potatoes go in a circle, so if you rotate them a farm can go forever. "
    "Corn pays the best but eats Nitrogen, and only Beans put it back.\n\n"
    "Crops grow better when there's lots of what they use up, from 90% up to 120%. "
    "If nothing will grow, let the farm rest for a year.",

    "Crop prices come from supply and demand. Everybody in town eats, and rival farmers grow crops too. "
    "Your farms count, so if every farm you have grows Corn you will crash the Corn price yourself.\n\n"
    "Rival farmers chase last year's prices. Whatever paid great this year will have lots of farmers next year, "
    "and then the price drops. Check Rival Plans in the Market Report to see what they're planting.\n\n"
    "Every farm you own makes the next one cost $10 more.",

    "Lots of things can happen: droughts, locusts, card games, snake oil, new crops showing up, "
    "and real history like the Gold Rush. Some events ask you what to do.\n\n"
    "Some things stick around for a while. They show up as Ongoing in the Market Report. "
    "A few stay until you do something about them, like a Dry Creek that needs an Aqueduct.",

    "Pick General Store on the buy and sell farms menu. New things show up as the years go by, "
    "and every game gets a different set.\n\n"
    "Tools make harvests bigger. Fertilizer keeps minerals up. Mills and kitchens make one crop sell for more. "
    "A Guard Dog keeps the bandits away.\n\n"
    "Traveling salesmen sometimes come by with a deal on something the store doesn't have."
};
const char* howto_options[]={ "Main Menu","Next Page","Previous Page" };

void how_to_play(int* ans) {
    char title[60];
    int page=0,pick;
    while (1) {
        title[0]='\0';
        text_add(title,"How to Play ");text_add_int(title,page+1);text_add(title,"/");text_add_int(title,HOWTOPAGES);
        text_add(title,": ");text_add(title,howto_titles[page]);
        pick=menu_screen(title,howto_pages[page],howto_options,NULL,3,ans);
        if (pick==1) { return; }
        page=(pick==2)?(page+1)%HOWTOPAGES:(page+HOWTOPAGES-1)%HOWTOPAGES;
    }
}

/* ─── starting a game ───────────────────────────────────────────── */

const char* length_options[]={ "Short","Medium","The Whole Century" };
const char* length_abouts[]={ "1800 to 1825","1800 to 1850","1800 to 1900" };
const int length_last_years[]={ 1824,1849,1899 };
const char* start_options[]={ "Rich Uncle","Regular Farmer","Dirt Poor" };
const char* start_abouts[]={ "Start with $200","Start with $50","Start with $10 and tired soil" };

void new_game_setup(struct game* game,int* ans) {
    int pick,n;
    new_game(game);
    pick=menu_screen("How long do you want to farm?","",length_options,length_abouts,3,ans);
    game->last_year=length_last_years[pick-1];
    pick=menu_screen("How do you want to start?","",start_options,start_abouts,3,ans);
    switch (pick) {
        case 1: { game->money=200;break; }
        case 3: {
            game->money=10;
            for (n=0;n<MINERALCOUNT;n++) { game->farms->minerals[n]=1; }
            game->farms->minerals[3]=6; /* it's all P, so start with Beans */
            break;
        }
        default: { game->money=50;break; }
    }
}

/* ─── the end of the game ───────────────────────────────────────── */

const char* rank_names[RANKCOUNT]={ "Flat Broke","Dirt Farmer","Homesteader","Gentleman Farmer","Land Baron","Crop Tycoon","Emperor of Agriculture" };
const char* rank_jokes[RANKCOUNT]={
    "The bank owns the cows now.",
    "At least you have dirt.",
    "A nice little spread. The neighbors wave.",
    "You own a top hat now.",
    "Folks take their hats off when you walk by.",
    "They named a town after you.",
    "There's a statue of you in the square. A pigeon lives on it."
};
const int rank_worth[RANKCOUNT]={ 0,300,1500,6000,20000,50000,0 }; /* for a whole century. Shorter games need less */

int net_worth(struct game* game) {
    return game->money+50*count_farms(game->farms);
}

int game_rank(struct game* game) {
    int rank,years=game->last_year-1799,worth=net_worth(game);
    if (worth<0) { return 0; }
    for (rank=1;rank<RANKCOUNT-1;rank++) {
        if (worth<rank_worth[rank]*years/100) { return rank; }
    }
    return RANKCOUNT-1;
}

int best_money(struct market* market,int* best_year) {
    struct market_year *year_iter=market->history;
    int best=0;
    *best_year=1800;
    for (;year_iter!=NULL;year_iter=year_iter->next_year) {
        if (year_iter->money>best) { best=year_iter->money;*best_year=year_iter->year; }
    }
    return best;
}

/* builds the list of how the game went */
void game_stats(char* text,struct game* game) {
    int n,count=0,best,best_year;
    text[0]='\0';
    text_add(text,"Money: $");text_add_int(text,game->money);
    text_add(text,"\nFarms: ");text_add_int(text,count_farms(game->farms));text_add(text," (worth about $50 each)");
    text_add(text,"\nNet worth: $");text_add_int(text,net_worth(game));
    best=best_money(game->market,&best_year);
    text_add(text,"\nMost money: $");text_add_int(text,best);text_add(text," in ");text_add_int(text,best_year);
    for (n=0;n<EVENTCOUNT;n++) { count+=game->event_counts[n]; }
    text_add(text,"\nThings that happened: ");text_add_int(text,count);
    count=0;
    for (n=0;n<ITEMCOUNT;n++) { count+=has_item(&game->items,game->farms,n); }
    text_add(text,"\nThings from the store: ");text_add_int(text,count);
    text_add(text,"\nCrops in the county: ");text_add_int(text,count_crops(game->crops));
    text_add(text,"\nTownsfolk: ");text_add_int(text,game->market->population);
}

const char* over_options[]={ "Main Menu","Quit" };

/* Returns 1 to go back to the main menu, 2 to quit */
int game_over(struct game* game,int* ans) {
    char stats[400],prompt[60],year_text[40];
    int values[GRAPHYEARS],count,rank=game_rank(game);
    const unsigned int money_color[1]={ GREEN };

    year_text[0]='\0';
    text_add(year_text,"It's ");text_add_int(year_text,game->last_year+1);text_add(year_text,". Time to retire!");
    game_stats(stats,game);

    clear_screen();
    print_text("\n=== ");print_text(year_text);print_text(" ===\n");
    print_text(stats);print_text("\n\nYou are a... ");print_text(rank_names[rank]);print_text("!\n");
    print_text(rank_jokes[rank]);print_text("\n");
    print_market_graph(game->market,game->crops,6);
    options_prompt(prompt,over_options,2);

    gui_basic_utils(game->money,game->last_year+1);
    if (gfx_present()) {
        gfx_clear(15);
        gfx_draw_big_string(10,25,year_text,2,YELLOW);
        gfx_draw_wrapped(10,70,30,stats,WHITE);
        count=market_history(game->market,FIELDMONEY,values);
        if (count>1) { gui_line_graph(values,1,count,money_color,"Your Money","$",first_graph_year(game->market,count)); }
        gfx_draw_string(10,410,"You are a...",WHITE);
        gfx_draw_big_string(10,425,rank_names[rank],3,GOLD);
        gfx_draw_string(10,455,rank_jokes[rank],WHITE);
        add_button(10,490,260,35,(char*)over_options[0],1,0,0);
        add_button(10,535,260,35,(char*)over_options[1],2,0,0);
    }
    return wait_for_pick(prompt,2,ans);
}

/* gives back all the memory a game used, so the next game starts clean */
void end_game(struct game* game) {
    struct farm *farm_next;
    struct crop *crop_iter,*crop_next;
    struct crop_year *crop_year_next;
    struct market_year *market_year_next;
    struct effect *effect_next;
    int crop_n=0;

    while (game->farms!=NULL) { farm_next=game->farms->next_farm;mem_free(game->farms);game->farms=farm_next; }
    while (game->effects!=NULL) { effect_next=game->effects->next_effect;mem_free(game->effects);game->effects=effect_next; }
    while (game->market->history!=NULL) {
        market_year_next=game->market->history->next_year;mem_free(game->market->history);game->market->history=market_year_next;
    }
    mem_free(game->market);
    /* the first 4 crops were made together in one block. New crops from events were made one at a time */
    for (crop_iter=game->crops;crop_iter!=NULL;crop_iter=crop_next) {
        crop_next=crop_iter->next_crop;
        while (crop_iter->history!=NULL) { crop_year_next=crop_iter->history->next_year;mem_free(crop_iter->history);crop_iter->history=crop_year_next; }
        if (crop_n>=4) { mem_free(crop_iter); }
        crop_n++;
    }
    mem_free(game->crops);
    game->crops=NULL;
}

#endif
