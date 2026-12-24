#ifndef SEASONS
#define SEASONS
int trade_in=0,trade_out=0;
/* every bit of money in and out, from Income & costs at the farmhouse */
void money_menu(struct game* g,int* ans) {
    gui_basic_utils(g->money,g->year);
    book_rest("Everything else");
    print_books(&this_year);
    if (gfx_ready()) {
        ui_screen("Income & costs",GOLD);
        gui_books(&this_year,g->money,UITOP);
        add_button(UILEFT,530,180,32,"Back",1,0,0);
        gfx_draw_raw(230,543,"This year so far. The This Year tab shows it any time.",GRAY);
    }
    wait_for_pick("1-Back: ",1,ans);
}
#include "animals.c"
void outing(struct game* g,int* ans,int fish) {
    const char* choices[]={ "Head home","Smith - equipment","Fertilizer $4","Postmaster - workers" };
    int p,i;
    if (g->year>=g->last_year) { town_result("This was the final harvest.");return; }
    if (house.evening) { town_result("You used this season's outing. Advance to the next season.");return; }
    if (fish&&life.season==1&&!(life.gear&1)) { town_result("Buy an ice saw under Animals before fishing in winter.");return; }
    house.evening=4;
    if (fish) { earn(g,bigger(rand_range(1,life.season==1?9:5)*(50+world.wild.now[WILDFISH]/10)/100,1),"Fish sold");return; }
    gui_basic_utils(g->money,g->year);
    if (gfx_ready()) {
        ui_screen("Market day",GOLD);
        gfx_draw_big_string(30,75,"Market day",2,GOLD);
        gfx_draw_raw(30,112,"You have time for one stop. You're here and not in your field, so 4% less grows this year.",WHITE);
        for (i=0;i<3;i++) {
            struct person seller=life.self;
            seller.side[0]=234578+i*1152911;seller.side[1]=4015331+i*993301;
            seller.style=33+i*53;seller.born=g->year-35-i*7;seller.female=0;
            gfx_rect_fill(30+i*250,144,230,146,NAVY);
            portrait_stand(145+i*250,290,5,125,&seller,g->year,2);
            gfx_rect_fill(30+i*250,144,230,15,i==1?GREEN:BROWN);
            add_hitbox(30+i*250,144,230,146,i+2);
            add_button(30+i*250,292,230,32,(char*)choices[i+1],i+2,0,0);
        }
        add_button(30,398,230,32,"Head home",1,0,0);
        gfx_draw_raw(30,450,"Want an animal? Go to Animals at the Farmhouse. They get walked to your farm.",WHITE);
        gfx_draw_raw(30,470,"Fertilizer puts a little of every mineral back in the ground at Farm A.",WHITE);
    }
    p=wait_for_pick("1 Home 2 Equipment 3 Fertilizer 4 Workers ",4,ans);
    if (p==2) {
        g->items.in_stock[ITEMMULE]=g->items.in_stock[ITEMSEEDDRILL]=1;
        general_store(g,ans);
    }
    if (p==4) { life.ad=2;hiring_menu(g,ans); }
    if (p==3&&town_spend(g,4,JOBSHOPKEEPERS)) {
        int amount=rand_range(1,20)==1?5:1;
        for(i=0;i<MINERALCOUNT;i++) { add_mineral(g->farms,i,amount); }
        town_result(amount==5?"Exceptional fertilizer! +5 of every mineral.":"Fertilized your first farm.");
    }
}
void ground_year(struct game* g) {
    struct farm* f;
    for(f=g->farms;f;f=f->next_farm) {
        int i=f->name-'A',crop=f->current_crop;
        int water=wetness[i]+(weather.rain[home_area()]-90)/3+(crop==FARMRESTING?20:4-4*(crop%4))+(i==0?dig_well():0);
        wetness[i]=keep_between(water,0,100);
        if ((world.your_ideas>>3&1)&&(g->year+i)%3==0) { add_mineral(f,0,1); } /* you turn the fields */
        if (water<15&&crop!=FARMRESTING) { add_mineral(f,0,-1);add_early_news("Dust stripped nitrogen from dry fields. Rest them to recover moisture."); }
    }
}
#endif
