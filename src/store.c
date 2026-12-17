#ifndef STORE
#define STORE

#include "events.c"

/*
The General Store. New things show up on its shelves as the years go by, and what shows up is different every game.
It's split up into aisles so everything fits on the screen.
*/

#define STOREROWS 30
#define STORELABELLEN 40
#define STORENOTELEN 120

/* new things showed up at the store this year. Tells you about all of them on one screen */
void stock_arrivals(struct game* game,int* ans) {
    struct event_info arrival;
    char text[EVENTTEXTLEN];
    int n,count=0,first=0,weevils_leaving=0;

    text[0]='\0';
    text_add(text,"The General Store just got in");
    for (n=0;n<ITEMCOUNT;n++) {
        if (game->items.in_stock[n]||game->items.arrive_year[n]==0||game->year<game->items.arrive_year[n]) { continue; }
        if (!item_ready(&game->items,game->crops,game->farms,n)) { continue; } /* it waits until there's a crop or oil for it */
        game->items.in_stock[n]=1;
        if (n==ITEMPESTICIDE) { weevils_leaving=end_forever_effects(game->effects,EFFECTBUGS,rand_range(3,6)); }
        if (!items_table[n].per_farm&&game->items.owned[n]) { continue; } /* you already got one from a salesman */
        if (count==0) { first=n; }
        if (count<6) {
            text_add(text,(count==0)?" ":", ");
            text_add(text,items_table[n].name);text_add(text," ($");text_add_int(text,item_price(&game->items,n));text_add(text,")");
        }
        if (count==6) { text_add(text," and more"); }
        count++;
    }
    if (count==0&&!weevils_leaving) { return; }
    if (count==0) { text_add(text," more Pesticide");first=ITEMPESTICIDE; }
    text_add(text,". Stop by when you're buying farms.");
    if (weevils_leaving) { text_add(text," Rival farmers are going to buy Pesticide too, so the Boll Weevils will be gone in a few years."); }

    arrival.name="New at the General Store";
    arrival.icon=items_table[first].icon;
    arrival.color=items_table[first].color;
    arrival.weight=0;arrival.first_year=0;arrival.last_year=0;arrival.once=0;arrival.needs=NEEDNOTHING;
    arrival.happen=0;
    tell_event(&arrival,text,ans);
}

/* ─── drawing the store ─────────────────────────────────────────── */

void gui_store(const char* title,char labels[][STORELABELLEN],const char** abouts,const unsigned int* colors,int count,const char* note,const char* footer) {
    int n,x,y,width;

    if (!gfx_present()) { return; }
    ui_screen(title,YELLOW);

    /* the sign out front, up next to the tabs if there's room */
    if (ui_tabs_end<SCREENW-UILEFT-180) {
        gfx_rect(SCREENW-UILEFT-170,TABY-2,170,32,ORANGE);
        gfx_rect_hatch(SCREENW-UILEFT-169,TABY-1,168,30,BROWN,4);
        gfx_draw_big_string(SCREENW-UILEFT-117,TABY+6,"OPEN",2,WHITE);
    }

    /* with lots of rows (like lots of farms) the buttons go in columns and there's no room to say anything about them */
    width=(count>10)?240:UIBUTTONW;
    for (n=0;n<count;n++) {
        x=UILEFT+(n/10)*250;
        y=UITOP+(n%10)*UIROW;
        add_button(x,y,width,UIBUTTONH,labels[n],n+1,0,0);
        if (count<=10&&abouts!=NULL) { gfx_draw_wrapped(UINOTEX,y+4,UINOTECHARS,abouts[n],colors[n]); }
    }

    if (note[0]!='\0') { gfx_draw_wrapped(UILEFT,UITOP+10*UIROW+8,92,note,GREEN); }
    gfx_draw_wrapped(UILEFT,UITOP+10*UIROW+36,92,footer,WHITE);
}

/* shows a store screen in the terminal and the GUI. Row 1 is always Leave or Back. Returns what they picked */
int store_menu(struct game* game,const char* title,char labels[][STORELABELLEN],const char** abouts,const unsigned int* colors,int count,char* note,int* ans) {
    char footer[EVENTTEXTLEN+40],owned[EVENTTEXTLEN-30];
    int n;

    footer[0]='\0';
    text_add(footer,tr("Money"));text_add(footer,": $");text_add_int(footer,game->money);
    owned_list(owned,sizeof(owned),&game->items,game->farms);
    text_add(footer,"\n");text_add(footer,tr("You own"));text_add(footer,": ");text_add(footer,owned);

    say("\n=== ");say(title);say(" ===\n");
    if (note[0]!='\0') { say(note);say("\n"); }
    for (n=0;n<count;n++) {
        print_int(n+1);say("-");say(labels[n]);
        if (abouts!=NULL&&abouts[n][0]!='\0') { say(": ");say(abouts[n]); }
        say("\n");
    }
    say(footer);say("\nWhat do: ");

    gui_basic_utils(game->money,game->year);
    gui_store(title,labels,abouts,colors,count,note,footer);
    *ans=0;

    while (*ans==0) {
        ui_wait(ans);
        if (*ans>count||*ans<0) {
            feedback_update("Num too large.\n");
            *ans=0;
            say("What do: ");
        }
    }
    free_buttons();
    note[0]='\0'; /* they've seen it */
    return *ans;
}

/* for things that go on one farm. Returns NULL if they went back */
struct farm* pick_farm(struct game* game,int item,char* note,int* ans) {
    char labels[STOREROWS][STORELABELLEN];char title[STORELABELLEN+20];
    struct farm *row_farms[STOREROWS],*farm_iter;
    int count=1;

    copy_string(labels[0],"Back");
    for (farm_iter=game->farms;farm_iter!=NULL&&count<STOREROWS;farm_iter=farm_iter->next_farm) {
        if (farm_has(farm_iter,item)||(item==ITEMDERRICK&&!farm_iter->has_oil)) { continue; }
        labels[count][0]='\0';
        say_farm(labels[count],farm_iter);
        if (effect_active(game->effects,EFFECTNOWATER,farm_iter->name)) { text_add(labels[count]," (no water!)"); }
        row_farms[count++]=farm_iter;
    }
    title[0]='\0';
    text_add(title,"Where does the ");text_add(title,items_table[item].name);text_add(title," go?");
    count=store_menu(game,title,labels,NULL,NULL,count,note,ans);
    return (count==1)?NULL:row_farms[count-1];
}

void buy_item(struct game* game,int item,char* note,int* ans) {
    char history_text[HISTORYLEN+40];
    struct farm *farm=NULL;
    int price=item_price(&game->items,item),was_dry;

    note[0]='\0';
    if (game->money<price) {
        text_add(note,"You can't afford the ");text_add(note,items_table[item].name);text_add(note,". The shopkeeper is giving you a look.");
        return;
    }
    if (items_table[item].per_farm) {
        farm=pick_farm(game,item,note,ans);
        if (farm==NULL) { return; }
    }
    was_dry=(farm!=NULL)&&effect_active(game->effects,EFFECTNOWATER,farm->name);
    game->money-=price;
    town_pay(JOBSHOPKEEPERS,price/4); /* the shopkeeper's cut. The rest goes back east to whoever made it */
    game->effects=give_item(&game->items,farm,item,game->effects);
    text_add(note,"You bought the ");text_add(note,items_table[item].name);text_add(note," for $");text_add_int(note,price);text_add(note,"!");
    if (farm!=NULL) { text_add(note," It's on ");say_farm(note,farm);text_add(note,"."); }
    /* "Bought Mule $40" or "Bought Aqueduct $90, Farm B" */
    history_text[0]='\0';
    text_add(history_text,tr("Bought"));text_add(history_text," ");text_add(history_text,tr(items_table[item].name));
    text_add(history_text," $");text_add_int(history_text,price);
    if (farm!=NULL) { text_add(history_text,", ");text_add(history_text,tr("Farm"));text_add(history_text," ");text_add_char(history_text,farm->name); }
    history_add(GOLD,history_text);
    if (item==ITEMAQUEDUCT&&was_dry) { text_add(note," Water is flowing again."); }
}

/* one aisle of the store. Stays in the aisle until they go back */
void store_aisle(struct game* game,int aisle,char* note,int* ans) {
    char labels[STOREROWS][STORELABELLEN];
    const char* abouts[STOREROWS];
    unsigned int colors[STOREROWS];
    int row_items[STOREROWS];
    int n,count,pick;

    while (1) {
        count=1;
        copy_string(labels[0],"Back");abouts[0]="";colors[0]=WHITE;
        for (n=0;n<ITEMCOUNT;n++) {
            if (items_table[n].aisle!=aisle||!item_for_sale(&game->items,game->crops,game->farms,n)) { continue; }
            labels[count][0]='\0';
            text_add(labels[count],items_table[n].name);text_add(labels[count]," $");text_add_int(labels[count],item_price(&game->items,n));
            abouts[count]=items_table[n].about;
            colors[count]=(game->money>=item_price(&game->items,n))?WHITE:GRAY;
            row_items[count++]=n;
        }
        if (count==1) {
            if (note[0]=='\0') { text_add(note,"There's nothing left in this aisle. The shopkeeper says to check back next year."); }
            return;
        }
        pick=store_menu(game,aisle_names[aisle],labels,abouts,colors,count,note,ans);
        if (pick==1) { return; }
        buy_item(game,row_items[pick-1],note,ans);
    }
}

void general_store(struct game* game,int* ans) {
    char labels[AISLECOUNT+1][STORELABELLEN];
    char about_text[AISLECOUNT+1][60];
    const char* abouts[AISLECOUNT+1];
    unsigned int colors[AISLECOUNT+1];
    char note[STORENOTELEN];
    int aisle,n,for_sale,pick;

    note[0]='\0';
    while (1) {
        copy_string(labels[0],"Leave the Store");abouts[0]="";colors[0]=WHITE;
        for (aisle=0;aisle<AISLECOUNT;aisle++) {
            for_sale=0;
            for (n=0;n<ITEMCOUNT;n++) {
                if (items_table[n].aisle==aisle&&item_for_sale(&game->items,game->crops,game->farms,n)) { for_sale++; }
            }
            copy_string(labels[aisle+1],(char*)aisle_names[aisle]);
            about_text[aisle+1][0]='\0';
            if (for_sale==0) {
                text_add(about_text[aisle+1],"Nothing for sale right now");
            } else {
                text_add_int(about_text[aisle+1],for_sale);text_add(about_text[aisle+1]," ");text_add(about_text[aisle+1],tr((for_sale==1)?"thing for sale":"things for sale"));
            }
            abouts[aisle+1]=about_text[aisle+1];
            colors[aisle+1]=(for_sale>0)?GREEN:GRAY;
        }
        pick=store_menu(game,"General Store",labels,abouts,colors,AISLECOUNT+1,note,ans);
        if (pick==1) { return; }
        store_aisle(game,pick-2,note,ans);
    }
}

#endif
