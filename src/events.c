#ifndef EVENTS
#define EVENTS

#include "people.c"

/* Planting, and everything that can happen to a farm in a year */

/* ═══ planting and buying ═══════════════════════════════════════════════ */

extern void read_text(char* buf,int size);
extern int text_to_int(char* buf,int* out);
extern int has_newline(char *buf,int size);
extern void log_bytes(const char* buf,int size);

/* prints spaces until a column that started str_len chars ago is width wide. Always at least one, so words never run together */
void pad_column(int str_len,int width) {
    do { say(" "); } while (++str_len<width);
}

/* the labels down the side of the crop table */
const char* crop_table_labels[]={ "Crop ID:","Crop Names:","","Adds:","Depletes:","Rivals:","Demand:" };
#define CROPTABLEROWS 7

void print_crop_prices(struct crop* crops) {
    struct crop *crop_iter=crops;
    int str_len,i,label_width=11,column_width=9;

    /* the columns get wider when the labels or crop names are longer in another language. In English they're 11 and 9 */
    for (i=0;i<CROPTABLEROWS;i++) {
        if ((int)my_strlen(tr(crop_table_labels[i]))+1>label_width) { label_width=my_strlen(tr(crop_table_labels[i]))+1; }
    }
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        if ((int)my_strlen(tr(crop_iter->name))+1>column_width) { column_width=my_strlen(tr(crop_iter->name))+1; }
    }

    /* --- PRINT PRICE TABLE --- */
    /* print crop names */
    pad_column(say(crop_table_labels[0]),label_width);
    crop_iter=crops;
    i=1;
    while (crop_iter!=NULL) {
        pad_column(print_int(i),column_width-1);
        crop_iter=crop_iter->next_crop;
        i++;
    }

    say("\n");
    str_len=say(crop_table_labels[1]);
    if (str_len<label_width) { pad_column(str_len,label_width); }
    crop_iter=crops;
    while (crop_iter!=NULL) {
        pad_column(say(crop_iter->name),column_width);
        crop_iter=crop_iter->next_crop;
    }
    say("\n");
    pad_column(0,label_width);
    /* print crop prices */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        str_len=say("$");
        str_len+=print_int(crop_iter->price);
        pad_column(str_len,column_width);
        crop_iter=crop_iter->next_crop;
    }
    say("\n");
    pad_column(say(crop_table_labels[3]),label_width);
    /* print mineral adds */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        say("^");
        str_len=print_text(mineral_names[crop_iter->mineral_add]);
        pad_column(str_len,column_width-1);
        crop_iter=crop_iter->next_crop;
    }
    say("\n");
    pad_column(say(crop_table_labels[4]),label_width);
    /* print mineral removals */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        say("v");
        str_len=print_text(mineral_names[crop_iter->mineral_del]);
        pad_column(str_len,column_width-1);
        crop_iter=crop_iter->next_crop;
    }
    say("\n");
    pad_column(say(crop_table_labels[5]),label_width);
    /* print how many rival farms will grow it next year */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        pad_column(print_int(crop_iter->rival_farms),column_width);
        crop_iter=crop_iter->next_crop;
    }
    say("\n");
    pad_column(say(crop_table_labels[6]),label_width);
    /* print how much the town ate this year */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        pad_column(print_int(crop_iter->demand),column_width);
        crop_iter=crop_iter->next_crop;
    }
    say("\n\n");
}

int farm_growth_effects(int growing,struct farm* farms,struct crop* crops,struct effect* effects,struct items* items) {
    int i,money_increase,profit,soil,ruined,shipped_of[MAXCROPS],full,kept=0;
    char text[120];
    struct farm *farm_iter=farms;
    struct crop *crop_iter;

    money_increase=0;
    for (i=0;i<MAXCROPS;i++) { shipped_of[i]=0; }
    while(farm_iter!=NULL) {
        if (farm_has(farm_iter,ITEMDERRICK)) {
            year_oil_add(east_dollars(DERRICKOIL));
            money_increase+=east_dollars(DERRICKOIL);
        }
        if (farm_iter->current_crop==FARMRESTING) {
            rest_farm(farm_iter);
            feed_soil(items,farm_iter);
            year_harvest_add(farm_iter->name,NULL,0,100,0);
            farm_iter=farm_iter->next_farm;
            continue;
        }
        crop_iter=crops;
        for(i=0;i<farm_iter->current_crop;i++) {
            crop_iter=crop_iter->next_crop;
        }
        soil=soil_percent(farm_iter,crop_iter);
        /* the more of one crop goes to the city, the less the city pays for each one */
        ships_before=(farm_iter->current_crop<MAXCROPS)?shipped_of[farm_iter->current_crop]:0;
        profit=farm_profit(items,effects,farm_iter,crop_iter,growing,work_percent);
        ships_before=0;
        ruined=effect_active(effects,EFFECTDROUGHT,farm_iter->name)||effect_active(effects,EFFECTNOWATER,farm_iter->name)||effect_active(effects,EFFECTBLIGHT,farm_iter->current_crop);
        /* tough seeds bring in something even then, unless there's no water at all */
        if (ruined) { profit=(crop_seed(crop_iter)!=NULL&&effect_active(effects,EFFECTBLIGHT,farm_iter->current_crop))?part_of(profit,seed_tough(crop_seed(crop_iter)),100):0; }
        full=profit;profit=barn_fill(crop_iter,profit);kept+=full-profit;
        if (sold_by!=NOROUTE&&profit>0) {
            freight.shipped[sold_by]+=profit;
            if (farm_iter->current_crop<MAXCROPS) { shipped_of[farm_iter->current_crop]++; }
        }
        year_harvest_add(farm_iter->name,crop_iter,profit,soil,ruined);
        money_increase+=profit;
        add_mineral(farm_iter,crop_iter->mineral_add,1);
        add_mineral(farm_iter,crop_iter->mineral_del,-1);
        feed_soil(items,farm_iter);
        farm_iter=farm_iter->next_farm;
    }
    if (kept>0) { text[0]='\0';text_add(text,"You put $");text_add_int(text,kept);text_add(text," worth of crops in the barn.");history_add(CYAN,text); }
    return money_increase;
}

/* 1 if they typed word (any case) and nothing else */
int typed_word(const char* buf,const char* word) {
    int n;
    for (n=0;word[n]!='\0';n++) {
        if (buf[n]!=word[n]&&buf[n]!=word[n]-'a'+'A') { return 0; }
    }
    return buf[n]=='\n'||buf[n]=='\r'||buf[n]==' '||buf[n]=='\0';
}

#ifdef _WIN32
static unsigned long __stdcall prompt_num_async(void* arg) {
#else
static long prompt_num_async(void* arg) {
#endif
    int *verified_ans=(int *)arg;
    int num_ans,text_filled_buffer;
    char buf[10];
    while (1) {
        while (*verified_ans!=0) { }
        read_text(buf,sizeof(buf));
        /* More validation should be done in the receiving function, based on variable specific inputs.
        Basic validation is done here though, to make sure we are returning a valid unsigned int and that it's the one the user entered. */
        text_filled_buffer=has_newline(buf,sizeof(buf));

        if(!text_filled_buffer) {
            /* If user input overflowed the buffer, subsequent ReadConsoleAs will contain the rest of the text, so we have to drain it */
            do { read_text(buf,sizeof(buf)); } while(!has_newline(buf,sizeof(buf)));
            say("Input too many chars. Try again\n");
            continue;
        }

        /* in a Just Watch game, Enter is the next year and end skips to the end */
        if (watching&&(buf[0]=='\n'||buf[0]=='\r')) { log_bytes("\n",1);*verified_ans=1;continue; }
        if (watching&&typed_word(buf,"end")) { log_bytes("end\n",4);*verified_ans=ANSEND;continue; }
        if (watching&&typed_word(buf,"menu")) { log_bytes("menu\n",5);*verified_ans=ANSMENU;continue; }
        if (text_to_int(buf,&num_ans)!=1) {
            say("Not a number. Try again.\n");
            continue;
        }
        if (num_ans==0) {
            say("Num is 0, not valid.\n");
            continue;
        }
        if (num_ans<0) {
            say("Num less than 0, not valid.\n");
            continue;
        }
        /* the terminal shows what they typed but it doesn't go through print_text, so put it in the log here */
        for (text_filled_buffer=0;buf[text_filled_buffer]>='0'&&buf[text_filled_buffer]<='9';text_filled_buffer++) { }
        log_bytes(buf,text_filled_buffer);
        log_bytes("\n",1);
        *verified_ans=num_ans;
    }
    return 0;
}

/* ─── planting ──────────────────────────────────────────────────── */

/* 1 if the farm can plant the crop at spot crop_n this year */
int can_plant(struct items* items,struct effect* effects,struct farm* farm,struct crop* crop,int crop_n) {
    if (effect_active(effects,EFFECTBUGS,crop_n)&&!items->owned[ITEMPESTICIDE]) { return 0; }
    return farm->minerals[crop->mineral_del]>0;
}

/* about what the crop sells for next year, going by what rivals plan to plant and how many of your farms grow it.
It reads it off the town's demand curve for this year, just without the weather */
int next_price(struct crop* crop,int my_farms) {
    int supply=crop->rival_farms+my_farms,price;
    if (supply<1) { supply=1; }
    price=market_guess(crop,supply);
    if (price<0) { price=crop->base_price*crop->demand/supply; }
    if (price>crop->base_price*3) { price=crop->base_price*3; }
    if (price<crop->base_price/5) { price=crop->base_price/5; }
    if (crop->price>0) { price=(crop->price*3+price+2)/4; }
    return price;
}

/* how many farms before this one are already down for the crop. Farms get planted in order, so the ones after it haven't picked yet */
int planted_before(struct farm* farms,struct farm* farm,int crop_n) {
    int count=0;
    for (;farms!=NULL&&farms!=farm;farms=farms->next_farm) {
        if (farms->current_crop==crop_n) { count++; }
    }
    return count;
}

/* about what the crop would make on this farm next year. Every farm you put on a crop makes it sell for less.
farm_count is all the farms your crew has to get to. farms is where to start counting who already picked the crop,
so passing the farm itself is what it'd make if this was the only farm growing it */
int crop_estimate(struct items* items,struct effect* effects,int farm_count,struct farm* farms,struct farm* farm,struct crop* crop,int crop_n) {
    int profit,price_now=crop->price,old_route=sold_by,old_ships=ships_before;
    crop->price=next_price(crop,planted_before(farms,farm,crop_n)+1);
    ships_before=planted_before(farms,farm,crop_n);
    /* Replace last season's one-off bonuses with the ones booked for next year. */
    profit=farm_profit(items,effects,farm,crop,100,forecast_work(items,farm_count,history_year+1,0));
    ships_before=old_ships;
    sold_by=old_route;
    crop->price=price_now;
    return profit;
}

/* what Plant for Me picks: whatever should make the most on this farm. It stays away from using up the last of a
mineral when there's something else that pays. Returns the crop's spot in the list, or FARMRESTING */
int best_crop(struct items* items,struct effect* effects,int farm_count,struct farm* farms,struct farm* farm,struct crop* crops) {
    int n,score,best=FARMRESTING,best_score=0;
    for (n=0;crops!=NULL;crops=crops->next_crop,n++) {
        if (!can_plant(items,effects,farm,crops,n)) { continue; }
        score=crop_estimate(items,effects,farm_count,farms,farm,crops,n)+1;
        if (score>best_score) { best_score=score;best=n; }
    }
    return best;
}

struct farm* find_farm(struct farm* farms,char name) {
    while (farms!=NULL&&farms->name!=name) { farms=farms->next_farm; }
    return farms;
}

#define PLANTTABY 56 /* the farm letters, right under the tabs */
#define PLANTTOP 108 /* the first crop */

struct farm* ui_planting=NULL; /* the farm that's picking right now. Farms before it already picked. The Farms tab shows that */

/* the farm tabs, the crops with what they'd make on the farm you're looking at, and its minerals */
void gui_plant(struct farm* farms,struct crop* crops,struct effect* effects,struct items* items,char farm_select,char farm_view) {
    char full_farm_name[40],num_buf[12];
    int tab_x=UILEFT,tab_width,n,y,best,bar_height,column,row_h,button_h;
    struct farm *farm_iter,*view=find_farm(farms,farm_view);
    struct crop *crop_iter;
    int planting=(farm_select==farm_view);

    if (!gfx_ready()||view==NULL) { return; }
    ui_screen("What to Plant",YELLOW);
    ui_back=count_crops(crops)+3;

    /* a tab for every farm. With lots of farms they get skinny and only show the letter */
    tab_width=(SCREENW-2*UILEFT)/count_farms(farms);
    if (tab_width>100) { tab_width=100; }
    for (farm_iter=farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
        copy_string(full_farm_name,(char*)tr("Farm"));
        full_farm_name[my_strlen(full_farm_name)+2]='\0';
        full_farm_name[my_strlen(full_farm_name)+1]=farm_iter->name;
        full_farm_name[my_strlen(full_farm_name)]=' ';
        add_button(tab_x,PLANTTABY,tab_width-2,26,(tab_width==100)?full_farm_name:"",farm_iter->name,1,farm_iter->name==farm_view);
        /* a yellow line under the farm you're looking at */
        if (farm_iter->name==farm_view) { gfx_rect_fill(tab_x,PLANTTABY+28,tab_width-2,2,YELLOW); }
        tab_x+=tab_width;
    }

    /* the crops. The one Plant for Me would pick is green. With lots of crops the rows get a little shorter so they all fit */
    column=UINOTEX;
    gfx_draw_string(UILEFT,PLANTTOP-14,planting?"Pick a crop":"Crop",WHITE);
    gfx_draw_string(column,PLANTTOP-14,"Next year",WHITE);
    gfx_draw_string(column+115,PLANTTOP-14,"Adds",WHITE);
    gfx_draw_string(column+175,PLANTTOP-14,"Uses",WHITE);
    gfx_draw_string(column+235,PLANTTOP-14,"Yield",WHITE);
    row_h=(UIHINTY-8-PLANTTOP)/(count_crops(crops)+(planting?2:0));
    if (row_h>UIROW) { row_h=UIROW; }
    button_h=row_h-8;
    best=best_crop(items,effects,count_farms(farms),farms,view,crops);
    for (crop_iter=crops,n=0;crop_iter!=NULL;crop_iter=crop_iter->next_crop,n++) {
        y=PLANTTOP+n*row_h;
        if (planting) {
            char label[64];
            label[0]='\0';text_add(label,crop_iter->name);text_add(label,"  $");
            text_add_int(label,next_price(crop_iter,planted_before(farms,view,n)+1));
            add_button(UILEFT,y,UIBUTTONW,button_h,label,n+1,0,0);
        } else { gfx_draw_string(UILEFT+10,y+10,crop_iter->name,crop_iter->color); }
        if (!can_plant(items,effects,view,crop_iter,n)) {
            int_to_str(crop_estimate(items,effects,count_farms(farms),farms,view,crop_iter,n),num_buf);
            gfx_draw_raw(gfx_draw_raw(column,y+10,"$",RED),y+10,num_buf,RED);
            if (view->minerals[crop_iter->mineral_del]) { gfx_draw_raw(column+48,y+10,"Bugs",RED); }
            else { gfx_draw_raw(gfx_draw_raw(column+48,y+10,"No ",RED),y+10,mineral_names[crop_iter->mineral_del],RED); }
        } else {
            int_to_str(crop_estimate(items,effects,count_farms(farms),farms,view,crop_iter,n),num_buf);
            gfx_draw_raw(gfx_draw_raw(column,y+10,"$",(n==best)?GREEN:WHITE),y+10,num_buf,(n==best)?GREEN:WHITE);
            if (n==best) { gfx_draw_string(column+48,y+10,"best",GREEN); }
        }
        gfx_draw_raw(gfx_draw_char(column+115,y+10,'^',WHITE),y+10,mineral_names[crop_iter->mineral_add],mineral_colors[crop_iter->mineral_add]);
        gfx_draw_raw(gfx_draw_char(column+175,y+10,'v',WHITE),y+10,mineral_names[crop_iter->mineral_del],mineral_colors[crop_iter->mineral_del]);
        int_to_str(soil_percent(view,crop_iter),num_buf);gfx_draw_raw(gfx_draw_raw(column+235,y+10,num_buf,crop_iter->color),y+10,"%",WHITE);
    }
    if (planting&&count_farms(farms)>farms_you_can_plant(items,history_year+1)) {
        char crew[90];
        copy_string(crew,"You have the workers to plant ");text_add_int(crew,farms_you_can_plant(items,history_year+1));text_add(crew," of your ");text_add_int(crew,count_farms(farms));text_add(crew," farms. The others stay empty.");
        gfx_draw_raw(UILEFT,UIHINTY-14,crew,ORANGE);
    }
    if (planting) {
        add_button(UILEFT,PLANTTOP+n*row_h,UIBUTTONW,button_h,"Rest",n+1,0,best==FARMRESTING);
        gfx_draw_wrapped(column,PLANTTOP+n*row_h+4,34,"Nothing grows. 2 lowest minerals +10%",GRAY);
        add_button(UILEFT,PLANTTOP+(n+1)*row_h,UIBUTTONW,button_h,"Plant for Me",n+2,0,0);
        gfx_draw_wrapped(column,PLANTTOP+(n+1)*row_h+4,34,"The best crop here and on every farm after this one",GRAY);
    }

    /* minerals on the farm you're looking at */
    gfx_draw_string(600,PLANTTOP-14,"Minerals",WHITE);
    gfx_rect(600,PLANTTOP,170,130,WHITE);
    for (n=0;n<MINERALCOUNT;n++) {
        bar_height=12*view->minerals[n];
        if (bar_height>120) { bar_height=120; }
        if (bar_height>0) {
            gfx_rect_hatch(612+n*32,PLANTTOP+126-bar_height,20,bar_height,mineral_colors[n],4);
            gfx_rect(612+n*32,PLANTTOP+126-bar_height,20,bar_height,mineral_colors[n]);
        }
        gfx_draw_raw(612+n*32,PLANTTOP+134,mineral_names[n],mineral_colors[n]);
        int_to_str(view->minerals[n]*10,num_buf);
        gfx_draw_raw(gfx_draw_raw(612+n*32,PLANTTOP+146,num_buf,GRAY),PLANTTOP+146,"%",GRAY);
    }
    int_to_str(wetness[view->name-'A'],num_buf);
    gfx_draw_raw(gfx_draw_raw(600,PLANTTOP+166,"Moisture ",GOLD),PLANTTOP+166,num_buf,WHITE);
    gfx_draw_wrapped(600,PLANTTOP+186,21,"Yield depends on moisture. Empty means no planting. Red shows potential sales. Rest restores moisture.",GRAY);

    add_button(600,460,170,32,planting?(ui_planting==farms?"Farmhouse":"Undo last pick"):"Back to planting",ui_back,0,0);
    if (!planting) { ui_hint("Looking at another farm. Back to planting returns to the current farm."); }
    else if (ui_planting->next_farm) { ui_hint("Pick a crop for the highlighted farm. Plant for Me finishes all remaining farms."); }
    else { ui_hint("Last farm. Picking a crop, Rest or Plant for Me starts the next harvest."); }
}

/* "Farm A would make: 1-Corn $57, 2-Beans $41, 3-Squash no minerals. 4-Rest, 5-Plant for Me" */
void print_plant_options(struct farm* farms,struct farm* farm,struct crop* crops,struct effect* effects,struct items* items) {
    int n;
    say("Farm");say(" ");print_char(&farm->name);say(" ");say("would make");say(": ");
    for (n=0;crops!=NULL;crops=crops->next_crop,n++) {
        if (n>0) { say(", "); }
        print_int(n+1);say("-");say(crops->name);say(" ");
        if (!can_plant(items,effects,farm,crops,n)) {
            say((farm->minerals[crops->mineral_del]==0)?"no minerals":"bugs");
        } else {
            say("$");print_int(crop_estimate(items,effects,count_farms(farms),farms,farm,crops,n));
        }
    }
    say(". ");print_int(n+1);say("-");say("Rest");say(", ");print_int(n+2);say("-");say("Plant for Me");say("\n");
}

/* "Planted: Corn A C, Beans B, Rest D" in the History. With lots of farms it takes more than one line */
void history_planting(struct farm* farms,struct crop* crops,int for_me) {
    char line[HISTORYLEN*2],part[HISTORYLEN];
    struct crop *crop_iter=crops;
    struct farm *farm_iter;
    int crop_n=0,parts=0;
    line[0]='\0';
    text_add(line,tr(for_me?"Plant for Me":"Planted"));text_add(line,":");
    while (1) {
        /* every crop, and then the farms that rested */
        part[0]='\0';
        text_add(part,(crop_iter!=NULL)?crop_iter->name:tr("Rest"));
        for (farm_iter=farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
            if (farm_iter->current_crop==((crop_iter!=NULL)?crop_n:FARMRESTING)) { text_add(part," ");text_add_char(part,farm_iter->name); }
        }
        if (my_strlen(part)>my_strlen((crop_iter!=NULL)?crop_iter->name:tr("Rest"))) {
            if ((int)(my_strlen(line)+my_strlen(part))>HISTORYWIDE-4) { history_add(WHITE,line);copy_string(line,"   ");parts=0; }
            text_add(line,(parts>0)?", ":" ");text_add(line,part);
            parts++;
        }
        if (crop_iter==NULL) { break; }
        crop_iter=crop_iter->next_crop;crop_n++;
    }
    history_add(WHITE,line);
}

/* how many farms before this one have a crop picked */
int planted_so_far(struct farm* farms,struct farm* farm) { int n=0;for (;farms!=farm&&farms!=NULL;farms=farms->next_farm) { n+=farms->current_crop!=FARMRESTING; } return n; }

/* Plant for Me: the best crop on this farm and every one after it, until there's nobody left to plant. The farms that
would make the most go first */
void plant_the_rest(struct farm* farms,struct farm* start,struct crop* crops,struct effect* effects,struct items* items) {
    struct farm *farm_iter,*top;
    struct crop *crop_iter;
    int n,pick,money,most,left=farms_you_can_plant(items,history_year+1)-planted_so_far(farms,start);
    for (farm_iter=start;farm_iter!=NULL;farm_iter=farm_iter->next_farm) { farm_iter->current_crop=FARMRESTING; }
    for (;left>0;left--) {
        top=NULL;most=0;pick=FARMRESTING;
        for (farm_iter=start;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
            if (farm_iter->current_crop!=FARMRESTING) { continue; }
            n=best_crop(items,effects,count_farms(farms),farms,farm_iter,crops);
            if (n==FARMRESTING) { continue; }
            money=crop_estimate(items,effects,count_farms(farms),farms,farm_iter,crop_at(crops,n),n);
            if (top==NULL||money>most) { top=farm_iter;most=money;pick=n; }
        }
        if (top==NULL) { break; }
        top->current_crop=pick;
    }
    say("Planted for you");say(": ");
    for (farm_iter=start;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
        print_char(&farm_iter->name);say(" ");
        if (farm_iter->current_crop==FARMRESTING) { say("Rest"); }
        else { for (crop_iter=crops,n=0;n<farm_iter->current_crop;n++) { crop_iter=crop_iter->next_crop; } say(crop_iter->name); }
        say((farm_iter->next_farm!=NULL)?", ":"\n");
    }
}

/* Back undoes one pick, then returns to town. No effects tick until all farms are planted. */
int prompt_new_crops(struct farm* farms,struct crop* crops,int* ans,struct effect* effects,struct items* items,int show_tips) {
    struct farm *farm_iter=farms;
    int i,rest_id=count_crops(crops)+1,auto_id=count_crops(crops)+2;
    struct farm *picked[MAXFARMS];
    int previous[MAXFARMS],done=0,viewing=0;
    char base_prompt[200];

    struct crop* crop_iter=crops;

    if (show_tips) {
        say("Crop ID ");print_int(rest_id);say(" lets a farm rest. It makes nothing, but its 2 lowest minerals go up 10%.\n");
        say("Crops grow better when there's lots of what they use up.\n");
    }
    while (farm_iter!=NULL) {
        if (planted_so_far(farms,farm_iter)>=farms_you_can_plant(items,history_year+1)) {
            /* everybody who can plant is busy, so the rest stay empty */
            char crew[120];
            copy_string(crew,"Nobody left to plant:");
            for (;farm_iter!=NULL;farm_iter=farm_iter->next_farm) { farm_iter->current_crop=FARMRESTING;text_add(crew," ");text_add_char(crew,farm_iter->name); }
            text_add(crew,". Hire more workers to use those farms.");
            history_add(ORANGE,crew);add_early_news(crew);
            break;
        }
        if (done>=MAXFARMS) {
            plant_the_rest(farms,farm_iter,crops,effects,items);
            break;
        }
        ui_planting=farm_iter;
        /* "What crop to grow on farm A (Crop ID): " */
        base_prompt[0]='\0';
        text_add(base_prompt,tr("What crop to grow on farm"));text_add(base_prompt," ");text_add_char(base_prompt,farm_iter->name);
        text_add(base_prompt," (");text_add(base_prompt,tr("Crop ID"));text_add(base_prompt,"): ");
        print_plant_options(farms,farm_iter,crops,effects,items);
        print_int(auto_id+1);say(done?"-Undo last pick\n":"-Back to farmhouse\n");
        say(base_prompt);

        gui_plant(farms,crops,effects,items,farm_iter->name,farm_iter->name);
        *ans=0;

        while (*ans==0) {
            ui_wait(ans);

            crop_iter=crops;
            if (*ans==auto_id+1) {
                if (!viewing) { break; }
                *ans=-farm_iter->name;
            }
            if (*ans<0) { /* GUI Selection to look at other farm info, but no action */
                viewing=(-*ans!=farm_iter->name);
                free_buttons();
                gui_plant(farms,crops,effects,items,farm_iter->name,-*ans);
                *ans=0;
                continue;
            }
            if (*ans==rest_id||*ans==auto_id) { break; }
            for (i=1;i<*ans;i++) {
                crop_iter=crop_iter->next_crop;
                if (crop_iter==NULL) {
                    feedback_update("There aren't that many crops.\n");
                    *ans=0;
                    say(base_prompt);
                    break;
                }
            }
            if (crop_iter==NULL) { continue; } /* crop ID was too big, ask again */
            if (effect_active(effects,EFFECTBUGS,*ans-1)&&!items->owned[ITEMPESTICIDE]) {
                feedback_update("Bugs are eating all of that crop. Nobody can plant it right now.\n");
                *ans=0;
                say(base_prompt);
                continue;
            }
            if (farm_iter->minerals[crop_iter->mineral_del]==0) {
                feedback_update("That farm is out of the minerals this crop needs.\n");
                *ans=0;
                say(base_prompt);
                continue;
            }
        }
        free_buttons();
        viewing=0;
        if (*ans==auto_id+1) {
            if (done==0) { ui_planting=NULL;return 0; }
            done--;
            farm_iter=picked[done];
            farm_iter->current_crop=previous[done];
            continue;
        }
        if (*ans==auto_id) {
            plant_the_rest(farms,farm_iter,crops,effects,items);
            ui_planting=NULL;
            history_planting(farms,crops,1);
            return 1;
        }
        picked[done]=farm_iter;
        previous[done++]=farm_iter->current_crop;
        farm_iter->current_crop=(*ans==rest_id)?FARMRESTING:*ans-1;
        farm_iter=farm_iter->next_farm;
    }
    ui_planting=NULL;
    history_planting(farms,crops,0);
    return 1;
}

void print_farm_minerals(struct farm* farms) {
    int mineral_n,str_len,label_width=13;
    struct farm *farm_iter=farms;

    /* "Farm A:" and "Minerals:" are different lengths in other languages, so the first column fits the longest */
    if ((int)my_strlen(tr("Minerals:"))+1>label_width) { label_width=my_strlen(tr("Minerals:"))+1; }
    if ((int)my_strlen(tr("Farm"))+6>label_width) { label_width=my_strlen(tr("Farm"))+6; }
    pad_column(say("Minerals:"),label_width);
    for (mineral_n=0;mineral_n<MINERALCOUNT;mineral_n++) {
        str_len=print_text(mineral_names[mineral_n]);
        while (str_len++<7) say(" ");
    }
    say("\n");
    while (farm_iter!=NULL) {
        str_len=say("Farm");str_len+=say(" ");str_len+=print_char(&farm_iter->name);str_len+=say(":");
        pad_column(str_len,label_width-2); /* the numbers have 2 spaces in front of them */
        for (mineral_n=0;mineral_n<MINERALCOUNT;mineral_n++) {
            say("  ");
            if (farm_iter->minerals[mineral_n]==0) { say(" 0%  "); } else { print_int(farm_iter->minerals[mineral_n]);say("0%  "); }
        }
        farm_iter=farm_iter->next_farm;
        say("\n");
    }
}

/* Estimate upkeep with the people already on the payroll. */
int farm_upkeep(struct effect* effects,int farm_count) {
    return bigger(farm_overhead(effects,farm_count)+wage_bill(labor.hired),0);
}

/* the wages of the crew you hired this year, the foremen, your kids, and loans and coal */
int expenses_effects(struct farm* farms,struct effect* effects,struct items* items) {
    struct effect *effect_iter=effects;
    int overhead=farm_overhead(effects,count_farms(farms)),wages=wage_bill(labor.hired),cost_acc,family=family_cost();
    cost_acc=bigger(overhead+wages,0);
    if (overhead>0) {
        if (wages) { year_cost_add("Wages",wages); }
        year_cost_add("Farm upkeep",overhead);
    } else if (cost_acc) {
        year_cost_add("Wages",cost_acc);
    }
    town_pay(JOBFARMHANDS,cost_acc); /* the hands that work your farms */
    if (family>0) {
        year_cost_add("Your family",family);
        town_pay(JOBSHOPKEEPERS,family);
        cost_acc+=family;
    }
    for (;effect_iter!=NULL;effect_iter=effect_iter->next_effect) {
        if (effect_iter->category==EFFECTLOAN) {
            year_cost_add(effect_iter->name,effect_iter->magnitude);
            cost_acc+=effect_iter->magnitude;
        }
    }
    if (items->owned[ITEMTRACTOR]) {
        year_cost_add("Tractor coal",town_dollars(TRACTORCOAL));
        cost_acc+=town_dollars(TRACTORCOAL);
        town_pay(JOBCOALMINERS,town_dollars(TRACTORCOAL));
    }
    return cost_acc;
}

/* what the next farm costs. Every farm you own makes the next one $10 more, since folks know you can pay.
Selling one gets you what it would cost to buy it back */
int farm_price(struct effect* effects,int farm_count) {
    int price=part_of(town_dollars(40+10*farm_count),barn.land,100)+effect_total(effects,EFFECTLANDPRICE,ALLTARGETS);
    return (price<10)?10:price;
}

/* ─── town ──────────────────────────────────────────────────────── */

#define TOWNOPTIONS 15
const char* town_labels[TOWNOPTIONS]={ "You & family","Workers","Pay & school","Market (-4% harvest)","Next season","Buy Farm","Sell Farm","More","Save Game","Quit to Menu","Tavern (-8% harvest)","Animals","Fish (-4% harvest)","Income & costs","Town" };
char town_note[400]=""; /* what just happened, like "Bought Farm B". It shows once */

/* "Farm price: $80 ($50 + Land Boom $30)". The part in () only shows when something is changing land prices */
void farm_price_text(char* text,struct effect* effects,int farm_count) {
    int changes=0;
    if (farm_count>=MAXFARMS) { copy_string(text,"Farm limit reached. Look for machinery in Equipment & supplies.");return; }
    text[0]='\0';
    text_add(text,tr("Farm price"));text_add(text,": $");text_add_int(text,farm_price(effects,farm_count));
    for (;effects!=NULL;effects=effects->next_effect) {
        if (effects->category!=EFFECTLANDPRICE) { continue; }
        text_add(text,(changes==0)?" ($":" ");
        if (changes==0) { text_add_int(text,farm_price(NULL,farm_count)); }
        text_add(text,(effects->magnitude<0)?" - ":" + ");
        text_add(text,tr(effects->name));text_add(text," $");text_add_int(text,abs_val(effects->magnitude));
        changes++;
    }
    if (changes>0) { text_add(text,")"); }
    /* "Upkeep with 4 farms: $52 a year". Upkeep goes up fast once you have lots of farms */
    text_add(text,". ");text_add(text,tr("Upkeep with"));text_add(text," ");text_add_int(text,farm_count+1);text_add(text," ");
    text_add(text,tr("farms"));text_add(text,": $");text_add_int(text,farm_upkeep(effects,farm_count+1));text_add(text," ");text_add(text,tr("a year"));
}

void gui_town(int price,int sell_price);

/* Land transactions happen here. The game loop opens the other menus. */
int purchase_items(struct farm** farms,int* money,int* ans,struct effect** effects,int show_tips) {
    struct farm *sold_farm,*new_farm;
    int price=farm_price(*effects,count_farms(*farms)),sell_price=farm_price(*effects,count_farms(*farms)-1);
    char base_prompt[400],price_text[512];

    town_labels[4]=(history_year==ui_last_year)?"Finish game":life.season<3?"Next season":"Plant crops";
    town_labels[5]=count_farms(*farms)>=MAXFARMS?"Farm limit reached":"Buy Farm";
    options_prompt(base_prompt,town_labels,TOWNOPTIONS);
    say("\n=== ");say("Farmhouse");say(" ===\n");
    farm_price_text(price_text,*effects,count_farms(*farms));
    print_text(price_text);say("\n");
    if (show_tips) { say("More land raises upkeep and the price of the next farm.\n"); }
    say(*money<0?"Money: -$":"Money: $");print_int(abs_val(*money));say("\n");

    ui_at_town=1;
    gui_town(price,sell_price);
    say(base_prompt);
    *ans=0;

    while (*ans==0) {
        ui_wait(ans);

        switch (*ans) {
            case 0: { break; } /* no answer given yet. Keep looping */
            case 1: { break; }
            case 4: { break; }
            case 5: { break; }
            case 2: { break; }
            case 3: { break; }
            case TOWNREPORT: case TOWNBANK: case TOWNNATION: case TOWNSHIP: case TOWNTRADE: case TOWNECONOMY: { break; }
            case 12: case 13: case 14: case 15: case 11: case 9: { break; }
            case 10: { break; }
            case 6: {
                if(*money<price) {
                    feedback_update("You can't pay for that.\n");
                    *ans=0;
                    say(base_prompt);
                    continue;
                }
                if (count_farms(*farms)>=MAXFARMS) {
                    feedback_update("Seven farms is the most you can have. Try a machine from the store.\n");
                    *ans=0;
                    say(base_prompt);
                    continue;
                }
                new_farm=add_farm(*farms);
                if (new_farm==*farms) {
                    feedback_update("Could not add a farm.\n");
                    *ans=0;
                    continue;
                }
                *farms=new_farm;
                *money-=price;
                town_pay(JOBRICHFOLKS,price); /* the rich people who owned the land */
                say("Farm Purchased -$");print_int(price);say("\n");
                say("Money after purchase: ");print_int(*money);say("\n");
                town_note[0]='\0';text_add(town_note,tr("Bought"));text_add(town_note," ");text_add(town_note,tr("Farm"));text_add(town_note," ");text_add_char(town_note,(*farms)->name);
                text_add(town_note," $");text_add_int(town_note,price);
                history_add(GREEN,town_note);
                break;
            }
            case 7: {
                if((*farms)->next_farm==NULL) {
                    feedback_update("You can't sell your last farm.\n");
                    *ans=0;
                    say(base_prompt);
                    continue;
                }
                sold_farm=*farms;
                town_note[0]='\0';text_add(town_note,tr("Sold"));text_add(town_note," ");text_add(town_note,tr("Farm"));text_add(town_note," ");text_add_char(town_note,sold_farm->name);
                text_add(town_note," $");text_add_int(town_note,sell_price);
                history_add(ORANGE,town_note);
                *farms=(*farms)->next_farm; /* grab the next farm before freeing, the memory is gone after */
                *effects=forget_farm(*effects,sold_farm->name);
                mem_free(sold_farm);
                *money+=sell_price;
                town_pay(JOBRICHFOLKS,-sell_price);
                say("Farm Sold +$");print_int(sell_price);say("\n");
                break;
            }
            default: {
                feedback_update("That number isn't one of the choices.\n");
                *ans=0;
                say(base_prompt);
                continue;
            }
        }
    }
    free_buttons();
    ui_at_town=0;
    ui_farms=count_farms(*farms);
    return *ans;
}

/* ═══ everything that can happen ════════════════════════════════════════ */

/*
Random events. Every year there's a good chance something happens, sometimes two things.
Each event is a row in the events table: its name, a letter for it, its color,
how likely it is, what years it can happen in, if it can only happen once, what it needs, and
the function that makes it happen. The function gets its own row so it can show itself.
Events with a weight of 0 are history. They only happen in their years and they're pretty likely to.
To add an event: write an event_ function, add a row to the table, and bump EVENTCOUNT.
*/

#define EVENTCOUNT 111
#define EVENTTEXTLEN 700

/* what an event needs to be able to happen */
#define NEEDNOTHING 0
#define NEEDTWOFARMS 1
#define NEEDCROPROOM 2
#define NEEDMONEY 3
#define NEEDOILFARM 4
#define NEEDPOLITICS 5  /* never on its own. politics.c, labor.c or trade.c does it now */
#define NEEDHOMESTEAD 6 /* Congress can pass it once the South isn't there to vote it down */
#define NEEDRAILROAD 7  /* the railroad is being built through the county */
#define NEEDDRY 8       /* Prohibition */
#define NEEDDRYYEAR 9   /* a dry year at home. economy.c has the rain */
#define NEEDWETYEAR 10
#define NEEDFAIRYEAR 11
#define NEEDDUST 12     /* dust storms on the Plains */
#define NEEDDRYPLAINS 13
#define NEEDITEM 100 /* NEEDITEM+ITEMMULE means you need a Mule */

int homestead_ok=0; /* politics.c sets it */
int homestead_north=0; /* 1 when your farm is in Canada, which had its own law about it */

struct game {
    int year;
    int last_year; /* the game is over after this year */
    int money;
    struct farm* farms;
    struct crop* crops;
    struct market* market;
    struct effect* effects;
    struct items items;
    int event_counts[EVENTCOUNT]; /* how many times each event has happened */
};

struct event_info {
    const char* name;
    char icon;
    unsigned int color;
    int weight;
    int first_year;
    int last_year;
    int once;
    int needs;
    void(*happen)(struct game*,const struct event_info*,int*,char*);
};

void new_game(struct game* game) {
    game->year=1800;
    game->last_year=LASTYEAR;
    game->money=50;
    game->crops=create_initial_crops();
    game->farms=add_farm(NULL);
    game->market=create_market();
    market_settle(game->market,game->crops);
    game->effects=NULL;
    create_items(&game->items);
    makers_draw(&game->items);
    mem_set(game->event_counts,0,sizeof(game->event_counts));
    history_clear();
    year_clear();
}

/* ─── helpers for events ────────────────────────────────────────── */

struct farm* random_farm(struct game* game) {
    struct farm *farm_iter=game->farms;
    int pick=rand_range(0,count_farms(game->farms)-1);
    while (pick-->0) { farm_iter=farm_iter->next_farm; }
    return farm_iter;
}

int random_crop(struct game* game) {
    return rand_range(0,count_crops(game->crops)-1);
}

/* gets rid of a farm that isn't the last one. Returns 0 if it couldn't */
int remove_farm(struct game* game,struct farm* gone) {
    struct farm *farm_iter=game->farms;
    if (game->farms->next_farm==NULL) { return 0; }
    if (game->farms==gone) {
        game->farms=gone->next_farm;
    } else {
        while (farm_iter->next_farm!=gone) { farm_iter=farm_iter->next_farm; }
        farm_iter->next_farm=gone->next_farm;
    }
    game->effects=forget_farm(game->effects,gone->name);
    mem_free(gone);
    return 1;
}

/* what all your farms would sell for, one at a time */
int land_worth(struct game* game) {
    int count=count_farms(game->farms),total=0;
    while (count-->0) { total+=farm_price(game->effects,count); }
    return total;
}

/* When you owe the bank more than FORECLOSESHARE percent of what your land would sell for, it forecloses: it sells your
newest farm, then the next one, until you owe less than that. It always leaves you one farm, and writes off what that
one can't cover */
#define FORECLOSESHARE 80
void foreclose(struct game* game) {
    struct farm *gone;
    char text[160];
    int price,forgive;
    while (game->money<0&&-game->money*100>land_worth(game)*FORECLOSESHARE&&game->farms->next_farm!=NULL) {
        gone=game->farms;
        price=farm_price(game->effects,count_farms(game->farms)-1);
        text[0]='\0';text_add(text,tr("The bank foreclosed on"));text_add(text," ");text_add(text,tr("Farm"));text_add(text," ");
        text_add_char(text,gone->name);text_add(text," ");text_add(text,tr("and sold it for"));text_add(text," $");text_add_int(text,price);text_add(text,".");
        history_add(RED,text);
        add_news(game->market,text,"","");
        game->farms=gone->next_farm;
        game->effects=forget_farm(game->effects,gone->name);
        mem_free(gone);
        game->money+=price;
        town_pay(JOBRICHFOLKS,-price); /* the rich people who bought it */
    }
    if (game->money<0&&-game->money*100>land_worth(game)*FORECLOSESHARE) {
        forgive=-game->money-part_of(land_worth(game),FORECLOSESHARE,100);
        game->money+=forgive;
        bank_forgive(&game->market->county,forgive);
        text[0]='\0';text_add(text,tr("The bank wrote off"));text_add(text," $");text_add_int(text,forgive);text_add(text," ");
        text_add(text,tr("of what you owed. Your last farm isn't worth more."));
        history_add(RED,text);
        add_news(game->market,text,"","");
    }
    bank_player_owes(&game->market->county,game->money);
}

void say_farm(char* text,struct farm* farm) {
    text_add(text,"Farm ");text_add_char(text,farm->name);
}

void change_minerals(struct farm* farm,int change) {
    int n;
    for (n=0;n<MINERALCOUNT;n++) { add_mineral(farm,n,change); }
}

/* the crop a farm is growing, or a random one if the farm is resting */
struct crop* farm_crop(struct game* game,struct farm* farm) {
    return crop_at(game->crops,(farm->current_crop==FARMRESTING)?random_crop(game):farm->current_crop);
}

void pay(struct game* game,char* text,int amount) {
    game->money-=amount;
    text_add(text," You paid $");text_add_int(text,amount);text_add(text,".");
}

void get_paid(struct game* game,char* text,int amount) {
    game->money+=amount;
    text_add(text," You got $");text_add_int(text,amount);text_add(text,".");
}

int owns(struct game* game,int item) {
    return has_item(&game->items,game->farms,item);
}

struct farm* farm_with_oil(struct game* game) {
    struct farm *farm_iter;
    for (farm_iter=game->farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
        if (farm_iter->has_oil) { return farm_iter; }
    }
    return NULL;
}

/* ─── showing an event ──────────────────────────────────────────── */

void event_brief(void);
void portrait(int x,int y,int s,const struct person* p,int year,int bond);
void portrait_tall(int x,int y,int s,const struct person* p,int year,int bond);
void portrait_stand(int mid,int floor,int s,int most,const struct person* p,int year,int bond);
/* who it's about. They stand under the picture, as tall as they are */
char event_before[1100]="";       /* what happened the last time, in a story that goes on for years */
const struct person* event_faces[2]={ NULL,NULL };
const char* event_names[2]={ "","" };
const struct person* event_speaker=NULL; /* somebody talking to you in an event, and what they say */
const char* event_speech=NULL;

/* ═══ what came of it ═══════════════════════════════════════════════════ */

void draw_scene(const char* name,int x,int y,int scale);
const char* scene_now=NULL;     /* what picture goes with this event, when it isn't the one its name would get */

/*
What came of a choice. When you pick something in an event the farm gets written down, and as soon as the event is done
with you a screen says what happened and lists everything that's different now: money, the harvest, the crew, the
family. It compares the farm before and after, so every event gets one without doing anything itself.
Events call outcome_say when there's something the numbers don't say.
*/

#define OUTCOMEROWS 19
#define OUTCOMESTORY 700
#define OUTCOMEEFFECTS 60

struct outcome {
    int open;
    int note;       /* only a long message, so it doesn't say what changed */
    char scene[60],name[60],choice[90],story[OUTCOMESTORY];
    unsigned int color;
    char icon;
    int now[OUTCOMEROWS];
    int effect_count;
    struct effect* effects[OUTCOMEEFFECTS];
};
struct outcome outcome;
int wait_for_pick(const char* prompt,int option_count,int* ans);
void text_add_cost(char* text,int wage);
extern struct game* tab_game;

const char* outcome_labels[OUTCOMEROWS]={ "Your money","This harvest","Next harvest","Crew morale","Pay","Workers on the farm","Workers away","Children","Farms","Tools and buildings",
    "Minerals in your soil","Trust at home","Your mood","Work you can do","Jobs done by people helping","Wedding ring","What the town thinks of you","Your stress","Horses" };

void outcome_count(int* now) {
    struct game *g=tab_game;
    struct farm *farm;
    int n,m;
    mem_set(now,0,sizeof(int)*OUTCOMEROWS);
    now[0]=g->money;now[1]=labor.bonus;now[2]=life.carry+evening_work();
    now[3]=labor.morale;now[4]=pay_steps[labor.pay];
    for (n=0;n<roster.count;n++) { if (roster.people[n].away) { now[6]++; } else { now[5]++; } }
    now[7]=labor.kid_count;now[8]=count_farms(g->farms);
    for (n=0;n<ITEMCOUNT;n++) { now[9]+=g->items.owned[n]!=0; }
    for (farm=g->farms;farm!=NULL;farm=farm->next_farm) {
        for (n=0;n<ITEMCOUNT;n++) { now[9]+=(farm->upgrades>>n)&1; }
        for (m=0;m<MINERALCOUNT;m++) { now[10]+=farm->minerals[m]; }
    }
    now[11]=house.married?life.trust:0;now[12]=life.self.mood;now[13]=is_sick(&life.self,g->year+1)?illness_table[life.self.illness].left:100;
    now[14]=house.helper;now[15]=house.married;
    now[16]=town.standing;now[17]=world.mind.stress;now[18]=freight.horses;
}

/* the next question is still the same event, like day two of a trip. It gets one outcome screen, and that one compares
with how things were before the first question */
/* things it did that aren't numbers, like who likes you now. tales.c puts them here */
#define OUTCOMENOTES 6
char outcome_notes[OUTCOMENOTES][90];
unsigned int outcome_note_color[OUTCOMENOTES];
int outcome_note_count=0;
void outcome_note(const char* text,unsigned int color) {
    if (!outcome.open||outcome_note_count>=OUTCOMENOTES||my_strlen(text)>88) { return; }
    copy_string(outcome_notes[outcome_note_count],text);outcome_note_color[outcome_note_count++]=color;
}
int outcome_same=0;
void outcome_more() { if (outcome.open) { outcome.open=0;history_story=NULL;outcome_same=1; } }

void outcome_start(const char* scene,const char* name,char icon,unsigned int color,const char* choice) {
    struct effect *effect;
    int n;
    int same=outcome_same;
    outcome_same=0;
    if (watching||tab_game==NULL) { return; }
    outcome.open=1;outcome.note=0;outcome.story[0]='\0';outcome.color=color;outcome.icon=icon;
    for (n=0;n<59&&name[n];n++) { outcome.name[n]=name[n]; }
    outcome.name[n]='\0';
    copy_string(outcome.scene,scene_now!=NULL?scene_now:scene);
    for (n=0;n<89&&choice[n];n++) { outcome.choice[n]=choice[n]; }
    outcome.choice[n]='\0';
    if (!same) { outcome_note_count=0;outcome.effect_count=0;outcome_count(outcome.now); }
    for (effect=tab_game->effects;!same&&effect!=NULL&&outcome.effect_count<OUTCOMEEFFECTS;effect=effect->next_effect) { outcome.effects[outcome.effect_count++]=effect; }
    history_story=outcome.story;history_story_left=OUTCOMESTORY-1;
}

/* something to tell on the outcome screen. Everything that goes in the History gets told too */
void outcome_say(const char* text) { history_tell(text); }

/* "Your money   $50 > $45   -$5". Returns 0 when nothing changed */
int outcome_row(char* label,char* text,int row,int now,int* good) {
    int was=outcome.now[row],change=now-was;
    if (change==0) { return 0; }
    *good=change>0;
    copy_string(label,outcome_labels[row]);
    text[0]='\0';
    switch (row) {
        case 0: {
            text_add(text,(was<0)?"-$":"$");text_add_int(text,abs_val(was));text_add(text,(now<0)?" > -$":" > $");text_add_int(text,abs_val(now));
            text_add(text,"   ");text_add_money(text,change);break;
        }
        case 1: case 2: { text_add(text,(change<0)?"-":"+");text_add_int(text,abs_val(change));text_add(text,"% of a full harvest");break; }
        case 17: { *good=change<0; }
        /* fall through */
        case 3: case 12: case 16: { text_add_int(text,was);text_add(text," > ");text_add_int(text,now);text_add(text," out of 100");break; }
        case 4: { text_add_cost(text,labor.going*was/100);text_add(text," > ");text_add_cost(text,labor.going*now/100);text_add(text," a worker each year");break; }
        case 6: { *good=change<0;text_add_int(text,was);text_add(text," > ");text_add_int(text,now);break; }
        case 11: { text_add_int(text,was);text_add(text," > ");text_add_int(text,now);text_add(text," out of 5");break; }
        case 13: { text_add_int(text,was);text_add(text,"% > ");text_add_int(text,now);text_add(text,"%");break; }
        case 14: { text_add(text,"Somebody extra is helping out");break; }
        case 15: { text_add(text,now?"You're married":"You're not married anymore");break; }
        default: { text_add_int(text,was);text_add(text," > ");text_add_int(text,now); }
    }
    return 1;
}

/* shows the screen if a choice is waiting for one. Every place that runs an event calls this after */
void outcome_show(int* ans) {
    struct effect *effect;
    int now[OUTCOMEROWS],n,y,good,rows=0;
    char label[60],text[300];
    if (!outcome.open||tab_game==NULL) { return; }
    outcome.open=0;history_story=NULL;
    outcome_count(now);
    for (n=0;n<OUTCOMEROWS;n++) { rows+=now[n]!=outcome.now[n]; }
    for (effect=tab_game->effects;effect!=NULL;effect=effect->next_effect) {
        for (n=0;n<outcome.effect_count&&outcome.effects[n]!=effect;n++) { }
        rows+=n==outcome.effect_count;
    }
    if (outcome.story[0]=='\0') { copy_string(outcome.story,rows?"That's settled then. Here's what it did.":"Life went on like before."); }
    if (rows||outcome_note_count) { outcome.note=0; }
    rows=0;
    gui_basic_utils(tab_game->money,tab_game->year);
    print_text("\n--- What happened ---\n");print_text(outcome.story);print_text("\n");
    y=UITOP;
    if (gfx_ready()) {
        ui_screen("What happened",outcome.color);
        gfx_draw_big_string(UILEFT,y,outcome.name,my_strlen(tr(outcome.name))>39?1:2,outcome.color);y+=24;
        if (outcome.choice[0]) { gfx_draw_raw(UILEFT,y,"You picked:",GRAY);gfx_draw_raw(UILEFT+96,y,outcome.choice,WHITE);y+=20; }
        gfx_rect(SCREENW-UILEFT-100,UITOP,100,100,outcome.color);draw_scene(outcome.scene,SCREENW-UILEFT-98,UITOP+2,3);
        y=bigger(gfx_draw_wrapped(UILEFT,y,78,outcome.story,WHITE)+14,UITOP+116);
        if (!outcome.note) { gfx_hline(UILEFT,770,y-6,NAVY);gfx_draw_string(UILEFT,y,"What's different now",GOLD);y+=20; }
    }
    for (n=0;n<OUTCOMEROWS;n++) {
        if (!outcome_row(label,text,n,now[n],&good)) { continue; }
        rows++;
        print_text(label);print_text("  ");print_text(text);print_text("\n");
        if (gfx_ready()) {
            gfx_rect_fill(UILEFT,y-4,740,18,NAVY);gfx_rect_fill(UILEFT,y-4,5,18,good?GREEN:RED);
            gfx_draw_string(UILEFT+14,y,label,WHITE);gfx_draw_raw(UILEFT+260,y,text,good?GREEN:RED);y+=21;
        }
    }
    for (effect=tab_game->effects;effect!=NULL;effect=effect->next_effect) {
        for (n=0;n<outcome.effect_count&&outcome.effects[n]!=effect;n++) { }
        if (n<outcome.effect_count) { continue; }
        rows++;
        text[0]='\0';effect_description(text,effect,tab_game->crops);
        print_text(text);print_text("\n");
        if (gfx_ready()&&y<470) {
            gfx_rect_fill(UILEFT,y-4,740,18,NAVY);gfx_rect_fill(UILEFT,y-4,5,18,GOLD);
            gfx_draw_raw(UILEFT+14,y,text,GOLD);y+=21;
        }
    }
    for (n=0;n<outcome_note_count;n++) {
        rows++;
        print_text(outcome_notes[n]);print_text("\n");
        if (gfx_ready()&&y<490) { gfx_rect_fill(UILEFT,y-4,740,18,NAVY);gfx_rect_fill(UILEFT,y-4,5,18,outcome_note_color[n]);gfx_draw_raw(UILEFT+14,y,outcome_notes[n],outcome_note_color[n]);y+=21; }
    }
    if (!rows&&!outcome.note) {
        print_text("Nothing about the farm changed.\n");
        if (gfx_ready()) { gfx_draw_string(UILEFT+14,y,"Nothing about the farm changed.",GRAY);y+=21; }
    }
    if (gfx_ready()) { add_button(UILEFT,smaller(y+12,520),200,UIBUTTONH,"Okay",1,0,1);ui_hint("Okay goes on with the year."); }
    wait_for_pick("1-Okay: ",1,ans);
    *ans=0;
    gui_basic_utils(tab_game->money,tab_game->year);
}

/* ═══ everything that can happen ════════════════════════════════════════ */

int event_portrait(int x,int y);
void person_strip(int mid,int y,int scale,int wide,const struct person* p,const char* trait,int year);

/* ═══ little pictures for events ════════════════════════════════════════ */

/*
A little picture for every event. A picture is a background with up to five things on it, and the things are letters:
K black, W white, G and g gray, R red, r dark pink, P pink, O orange, Y yellow, D gold, L and l green, C and B and b blue,
M purple, N and n brown, T tan, S skin and o dust. The pictures of goods come from economy.c.
scene_table goes from top to bottom and stops at the first name that's in the event's name, so the general ones go last.
*/

#define SCENESIZE 32
#define SCENETHINGS 5
#define SCENEGOOD 100 /* SCENEGOOD+GOODCORN is a picture of Corn */

#define SCENEDAY 0
#define SCENEDRY 1
#define SCENESNOW 2
#define SCENERAIN 3
#define SCENERIVER 4
#define SCENEROOM 5
#define SCENENIGHT 6
#define SCENEROAD 7
#define SCENERAILS 8
#define SCENEDUSTY 9

#define SPRNONE 0
#define SPRMAN 1
#define SPRBANDIT 2
#define SPRWOMAN 3
#define SPRKID 4
#define SPRSOLDIER 5
#define SPRSUIT 6
#define SPRCOW 7
#define SPRPIG 8
#define SPRHORSE 9
#define SPRDOG 10
#define SPRCROW 11
#define SPRBUG 12
#define SPRBEAVER 13
#define SPRCHICKEN 14
#define SPRBARN 15
#define SPRHOUSE 16
#define SPRCHURCH 17
#define SPRTENT 18
#define SPRBANK 19
#define SPRCAPITOL 20
#define SPRTREE 21
#define SPRPINE 22
#define SPRSCARECROW 23
#define SPRWAGON 24
#define SPRWHEEL 25
#define SPRTRAIN 26
#define SPRSTEAMBOAT 27
#define SPRFLATBOAT 28
#define SPRCAR 29
#define SPRTRACTOR 30
#define SPRPLANE 31
#define SPRFIRE 32
#define SPRMONEY 33
#define SPRCOINS 34
#define SPRCHEST 35
#define SPRCARDS 36
#define SPRBOTTLE 37
#define SPRORB 38
#define SPRMETEOR 39
#define SPRTORNADO 40
#define SPRFLAKE 41
#define SPRSUN 42
#define SPRCLOUD 43
#define SPRBOLT 44
#define SPRGHOST 45
#define SPRSIGN 46
#define SPRPAPER 47
#define SPRBOOK 48
#define SPRDERRICK 49
#define SPRHEART 50
#define SPRBED 51
#define SPRPLOW 52
#define SPRFENCE 53
#define SPRPHONE 54
#define SPRRADIO 55
#define SPRSCREEN 56
#define SPRFLAG 57
#define SPRGRAVE 58
#define SPRROCKS 59
#define SPRBRIDGE 60
#define SPRCRACK 61
#define SPRPICKET 62
#define SPRBOOM 63
#define SPRBABY 64
#define SPRLANTERN 65
#define SPRFIDDLE 66
#define SPRSTUMP 67
#define SPRROWS 68
#define SPRGUN 69
#define SPRBELL 70
#define SPRMASK 71
#define SPRBUNK 72
#define SPRSHOP 73
#define SPRDUST 74
#define SPRCAGE 75
#define SPRITES 76
#define SPRITEROWS 14

/* Begin comma spacing override so lots of rows fit on a line */
const char* sprite_rows[SPRITES][SPRITEROWS]={
    { NULL },
    /* man */ { "..nnnn",".nnnnnn","..SSSS","..SKSK","..SSSS",".BBBBBB","SBBBBBBS","S.BBBB.S","..nnnn","..n..n","..n..n",".KK..KK" },
    /* bandit */ { "..KKKK",".KKKKKK","..SSSS","..KWKW","..RRRR",".gggggg","SggggggS","SggggggK","..KKKK","..K..K","..K..K",".KK..KK" },
    /* woman */ { "..nnnn",".nnnnnn",".nSSSSn",".nSKSKn","..SSSS",".MMMMMM","SMMMMMMS","S.MMMM.S","..MMMM",".MMMMMM",".MMMMMM","..K..K" },
    /* kid */ { ".NNNN",".SSSS",".SKSK",".SSSS","SLLLLS",".LLLL",".nnnn",".n..n",".K..K" },
    /* soldier */ { "..bbbb..g","..bbbbb.g","..SSSS..g","..SKSK..g","..SSSS..N",".bbYYbb.N","SbbbbbbSS","S.bbbb..N","..CCCC","..C..C","..C..C",".KK..KK" },
    /* suit */ { "..KKKK","..KKKK",".KKKKKK","..SKSK","..SSSS",".KKWWKK","SKKRKKKS","SKKWKKKS","..KKKK","..K..K","..K..K",".KK..KK" },
    /* cow */ { ".WW","WWWW......W","KWWWWWWWWWWW","PPWWKKWWWWK","PPWWKKKWWWW","...WWWWWWWW","...WW...WW","...WW...WW","...KK...KK" },
    /* pig */ { ".P......PP","PPPPPPPPP","KPPPPPPPP","rrPPPPPPP",".PPPPPPPP","..PP..PP","..rr..rr" },
    /* horse */ { ".nN","NNNn","NKNNn","NNNNNNNNNNNn","N..NNNNNNNNn","...NNNNNNNNn","...NNNNNNNN","...NN...NN","...NN...NN","...KK...KK" },
    /* dog */ { ".nN","nNNN...N","KNNN..NN",".WNNNNNN","..NNNNN","..NN.NN","..NN.NN" },
    /* crow */ { "..KK","OKWK","..KKKKK","...KKKKK","....O" },
    /* bug */ { ".K....K","..K..K",".LLLLLL","KLlLlLlK",".LLLLLL","K.K..K.K" },
    /* beaver */ { ".nn","nnnnnn","KnnnnnnnKKK","WnnnnnnnKgK",".nnnnnnnKKK","..n...n" },
    /* chicken */ { "..RR","..WW...W","OWKW..WW",".RWWWWWW","..WWWWW","...WWW","...O.O" },
    /* barn */ { ".....RR","...RRRRRR","..RRRRRRRR",".RRRRWWRRRR","nRRRRWWRRRRn",".RRRRRRRRRR",".RRWWWWWWRR",".RRWRWWRWRR",".RRWWRRWWRR",".RRWWRRWWRR",".RRWRWWRWRR",".RRWWWWWWRR" },
    /* house */ { ".........gg","....nn...gg","..nnnnnn.gg",".nnnnnnnnnn","nnnnnnnnnnnn",".TTTTTTTTTT",".TYYTTTTYYT",".TYYTNNTYYT",".TTTTNNTTTT",".TTTTNNTTTT" },
    /* church */ { "....Y","...YYY","....Y","...WWW","..WWWWW","..WWKWW","..WWWWWnnn","..WWWWnnnn","..WWWWWWWW","..WWCWWCWW","..WWCWWCWW","..WNNWWWWW","..WNNWWWWW" },
    /* tent */ { "......Y",".....RRR","....RWRWR","...RRWRWRR","..RRWWRWWRR",".RRRWWRWWRRR","RRRWWRRRWWRRR",".RWWWRKRWWWR",".RWWWRKRWWWR",".RWWWKKKWWWR" },
    /* bank */ { ".....TT","...TTTTTT",".TTTTDDTTTT","TTTTTTTTTTTT",".T.TT..TT.T",".T.TT..TT.T",".T.TTnnTT.T",".T.TTnnTT.T","TTTTTTTTTTTT" },
    /* capitol */ { ".......Y","......WWW",".....WWWWW",".....WgWgW","....WWWWWWW",".WWWWWWWWWWWW","WWWWWWWWWWWWWW",".WgWgWgWgWgWg",".WgWgWKKWgWgW",".WgWgWKKWgWgW","WWWWWWWWWWWWWW" },
    /* tree */ { "...LLLL",".LLLLLLLL","LLLlLLLLLL","LLLLLLlLLL",".LLlLLLLL","..LLnnLL","....nn","....nn","....nn" },
    /* pine */ { "...l","..lll","..lll",".lllll","..lll",".lllll","lllllll","...n","...n" },
    /* scarecrow */ { "....nnn","..nnnnnnn","...DDDD","...DKDK","...DDDD","DBBBBBBBBD","D.BBRBBB.D","...BBBB","...NNNN","....NN","....NN","....NN" },
    /* wagon */ { "..WWWWWWWWW",".WWWWWWWWWWW",".WWTWWWTWWWW",".WWTWWWTWWWW","nnnnnnnnnnnnnn",".NNNNNNNNNNN",".nnn....nnn","n.n.n..n.n.n","nnnnn..nnnnn","n.n.n..n.n.n",".nnn....nnn" },
    /* wheel */ { "...nnnnn","..n..n..n",".n.n.n.n.n","n...nnn...n","nnnnnKnnnnn","n...nnn...n",".n.n.n.n.n","..n..n","...nnn...nn" },
    /* train */ { "..gg","..gg....KKKKK",".gggg...K.K.K","..KK....K.K.K",".KKKKKKKKKKKK","KKKKKKKKKKRRR","YKKKKKKKKKRRR","KKKKKKKKKKRRR",".gg.ggg.ggg",".ggggKgggKg","..g..ggg.ggg" },
    /* steamboat */ { "....K...K","....K...K","....K...K","..WWWWWWWWWW","..WCWCWCWCWW.RR",".WWWWWWWWWWWRYYR",".WCWCWCWCWCWYRRY","nnnnnnnnnnnnYRRY",".nnnnnnnnnn.RYYR",".............RR" },
    /* flatboat */ { ".......n",".TTTTT.n",".TnnTT.n.OOO","nTnnTTnnOOOOO","NNNNNNNNNNNNNN",".NNNNNNNNNNNN" },
    /* car */ { "....KKKKKK","...K..K..K","...K..K..K","KKKKKKKKKKKK","KKKKKKKKKKKKY",".ggg...ggg",".gKg...gKg",".ggg...ggg" },
    /* tractor */ { ".g",".g....KKKK","RRRRR.K..K","RRRRRRRRRR","RRRRRRRRR",".ggg.ggggg",".gKggg...gg",".ggg.g.K.g",".....g...g",".....ggggg" },
    /* plane */ { "g.RRRRRRRRR","g...K..K","gRRRRRRRRRRRRR","gRRRRRRRRRRRR","g..K..K","..RRRRRRRRR","...KK" },
    /* fire */ { "...R","...RR.R",".R.ORRR",".RROORRR","RROOOORR","RROYYOOR","ROOYYYOR",".OOYYYO" },
    /* money */ { "...TT","...nn","..TTTT",".TTllTT","TTlTTTTT","TTTllTTT","TTTTTlTT","TTTllTTT",".TTTTTT" },
    /* coins */ { "...DDD","..DYYYD","..DDDDD",".DDDDDDD","DYYYYDDD","DDDDDDDD","DDDDDDDD" },
    /* chest */ { "..nnnnnnn",".nNNNNNNNn","nnnnDDDnnnn","nDYDYDYDYDn","nNNNDKDNNNn","nNNNNNNNNNn","nnnnnnnnnnn" },
    /* cards */ { "WWWWW","WRWWWWWWW","WWRRWKWWW","WWRRWWWKW","WWWWWKKKW","WWWRWWKWW","WWWWWWWWW","....WWWKW" },
    /* bottle */ { "..nn","..LL","..LL",".LLLL","LLLLLL","LWWWWL","LWKKWL","LWWWWL","LLLLLL" },
    /* orb */ { "..CCCC",".CWWCCC","CWWCCMCC","CWCCMMCC","CCCMCCCC",".CCCCCC","..CCCC",".DDDDDD","DDDDDDDD" },
    /* meteor */ { "YY",".YOY","..OROO","...ORROO","....OggggO",".....gKggg",".....ggggK",".....ggKgg","......ggg" },
    /* tornado */ { "gggggggggggg",".GGGGGGGGGG",".gggggggggg","..GGGGGGGG","...ggggggg","...GGGGGG","....ggggg","....GGGG",".....ggg",".....GG","....gg","....G" },
    /* flake */ { "...W",".W.W.W","..WWW","WWWWWWW","..WWW",".W.W.W","...W" },
    /* sun */ { "Y..Y...Y","..YYYY",".YYYYYY","YYYYYYYY",".YYYYYY",".YYYYYY","..YYYY","Y..Y...Y" },
    /* cloud */ { "....GGGG","..GGGGGGGG",".GGGGGGGGGG","GGGGGGGGGGGG",".GGGGGGGGGG" },
    /* bolt */ { "...YY","..YY",".YY","YYYYY","..YY",".YY","YY","Y" },
    /* ghost */ { "..WWWW",".WWWWWW",".WKWWKW",".WKWWKW",".WWWWWW",".WWKKWW",".WWWWWW",".WWWWWW",".W.WW.W" },
    /* sign */ { "NNNNNNNNNN","NWWWWWWWWN","NWRRWRRRWN","NWWWWWWWWN","NWRRRRWWWN","NNNNNNNNNN","....nn","....nn","....nn" },
    /* paper */ { "WWWWWWWW","WKKKKKKW","WWWWWWWW","WGGGGGWW","WWWWWWWW","WGGGGGGW","WWWWWWWW","WGGGWRRW","WWWWWRRW" },
    /* book */ { ".bbbb.bbbb","bWWWWbWWWWb","bWGGWbWGGWb","bWWWWbWWWWb","bWGGWbWGGWb","bWWWWbWWWWb","bbbbbbbbbbb" },
    /* derrick */ { "...KKK","....K","...KKK","...K.K","...KKK","..K.K.K","..KKKKK","..K...K",".K.K.K.K",".KKKKKKK",".K.....K","K..KKK..K" },
    /* heart */ { ".RR.RR","RRRRRRR","RWRRRRR",".RRRRR","..RRR","...R" },
    /* bed */ { "n","n.SSS","nWSKS","nWSSSRRRRRRRRn","nWWWWRWRWRWRRn","nnnnnnnnnnnnnn","n............n" },
    /* plow */ { "n.........n",".n.......n","..nnnnnnn","...nn..n","gg..nnnn",".gggggn","..ggggg","...ggg" },
    /* fence */ { ".N...N...N","NNNNNNNNNNNN",".N...N...N",".N...N...N","NNNNNNNNNNNN",".N...N...N" },
    /* phone */ { ".nnnnnn",".nDnnDn",".nnnnnn","KnnKKnnK","KnnKKnnK",".nnnnnn",".nNNNNn",".nnnnnn" },
    /* radio */ { "...nnnn",".nnnnnnnn","nnNNNNNNnn","nnNnNnNNnn","nnNnNnNNnn","nnNNNNNNnn","nnnDnnDnnn","nnnnnnnnnn" },
    /* screen */ { "RWWWWWWWWWWWWR","RWWKKWWWWWWWWR","RWKKKKWWWKKWWR","RWWKKWWWKKKKWR","RWKKKKWWWKKWWR","RWWKKWWWKKKKWR","RWWWWWWWWWWWWR","nnnnnnnnnnnnnn" },
    /* flag */ { "n","nbbbbRRRRRR","nbWbWWWWWWW","nbbbbRRRRRR","nWWWWWWWWWW","nRRRRRRRRRR","n","n","n","n","n" },
    /* grave */ { "..GGGG",".GGGGGG","GGGKKGGG","GGKKKKGG","GGGKKGGG","GGGKKGGG","GGGGGGGG","GGGGGGGG" },
    /* rocks */ { "....ggg","..ggGGgg",".gGGGgggg","gGGgggGGGg","gggggGGgggg" },
    /* bridge */ { "RRRRR......RRRRR","nNNNn......nNNNn","nNNNnn....nnNNNn","nNNN........NNNn","nN............Nn","gg............gg" },
    /* crack */ { "nnnnn..nnnnnnn","nnnnnK.nnnnnnn","nnnnKK..nnnnnn","nnnnnKK.nnnnnn","nnnnnnK..nnnnn","nnnnnnnK.nnnnn" },
    /* picket */ { "RRRRRRRR","RWWRWWWR","RWRWWRWR","RRRRRRRR","...NN","...NN","...NN","...NN" },
    /* boom */ { ".....Y","R...YY...R",".RYYOOYYR",".YOOWWOOY","YYOWWWWOOYY",".OOWWWWOO",".YOOWWOOY",".RYYOOYYRR","R..YY.Y...R","...Y" },
    /* baby */ { ".SSSS",".SKSKWW",".SSSSWWW","WWWWWWWW","nNNNNNNn",".nNNNNn","n.nnnn.n" },
    /* lantern */ { "..nn",".n..n",".gggg",".YYYY",".YWWY",".YWWY",".YYYY",".gggg" },
    /* fiddle */ { "...n","...n","...K",".NNKNN",".NNKNN","..NKN",".NNKNN","NNNKNNN",".NNNNN" },
    /* stump */ { ".TTTTTT","nNNNNNNn","nnnnnnnn","nnnnnnnn" },
    /* rows */ { ".L..L..L..L..L","LLLLLLLLLLLLLLL",".l..l..l..l..l","nnnnnnnnnnnnnnn" },
    /* gun */ { "..........gggggg","NNNNgggggggggggg","NNNNNNNNNN","NNN..g","NN" },
    /* bell */ { "...DD","..DDDD","..DYDD",".DDYDDD",".DDYDDD","DDDDDDDD","...KK" },
    /* mask */ { "..PPPP",".WWWWWW",".LWWWWL",".WLLLLW",".WWWWWW","..WWWW" },
    /* bunk */ { "nnnnnnnnnnnn",".NNNNNNNNNN",".NYYNNNNYYN",".NYYNnnNYYN",".NNNNnnNNNN",".NNNNnnNNNN" },
    /* shop */ { "RWRWRWRWRWRW","RWRWRWRWRWRW",".TTTTTTTTTT",".TCCCTTnnTT",".TCCCTTnnTT",".TTTTTTnnTT" },
    /* dust */ { "..ooooooo","oooooooooooo",".ooooooooooooo","ooooooooooooo","..oooooooooooo","oooooooooooooo" },
    /* cage */ { "RRRRRRRRRRRR","Y.K.O.K..K.Y","Y.KOOOKO.K.Y","Y.KOKOKOOK.Y","Y.KOOOKOOK.Y","RRRRRRRRRRRR",".gg......gg",".gg......gg" }
};

struct scene { const char* name;int back;int things[SCENETHINGS*3]; }; /* things are what, x and y */
#define SCENECOUNT 373
const struct scene scene_table[SCENECOUNT]={
    { "Something for the wall",SCENEDAY, { SPRSIGN,4,10,SPRMAN,18,14 } },
    { "A man with a homemade badge",SCENEROAD, { SPRMAN,4,14,SPRFENCE,13,17,SPRSIGN,21,4 } },
    { "Tale of the sign",SCENEDAY, { SPRSIGN,3,11,SPRMAN,15,14,SPRWOMAN,22,14 } },
    { "Tale of the winter",SCENESNOW, { SPRMAN,4,13,SPRFLAKE,18,3,SPRFLAKE,24,9 } },
    { "Tale of the ghost",SCENENIGHT, { SPRHOUSE,3,14,SPRGHOST,19,11 } },
    { "Tale of the bell",SCENEDAY, { SPRBELL,4,8,SPRMAN,18,14 } },
    { "Tale of the bank",SCENEROAD, { SPRBANK,3,11,SPRMAN,22,15 } },
    { "Tale of the protest",SCENERAIN, { SPRPICKET,3,12,SPRMAN,13,14,SPRMAN,21,14 } },
    { "Tale of the dog",SCENERIVER, { SPRDOG,4,14,SPRMAN,18,13 } },
    { "Tale of the church",SCENEDAY, { SPRCHURCH,8,6 } },
    { "Tale of the door",SCENEROAD, { SPRHOUSE,3,13,SPRWOMAN,20,14 } },
    { "Tale of the leg",SCENEROOM, { SPRMAN,4,13,SPRSTUMP,18,18 } },
    { "Tale of the tavern",SCENEROOM, { SPRMAN,3,13,SPRBOTTLE,14,14,SPRMAN,21,13 } },
    { "Tale of the house",SCENEDAY, { SPRMAN,4,14,SPRHOUSE,16,13 } },
    { "Tale of the paper",SCENEROOM, { SPRPAPER,5,8,SPRMAN,18,13 } },
    { "Tale of the jail",SCENEROOM, { SPRCAGE,3,10,SPRMAN,21,14 } },
    { "Tale of the pantry",SCENEROOM, { SPRBOTTLE,4,14,SPRWOMAN,12,13,SPRKID,22,15 } },
    { "Tale of the hole",SCENEROAD, { SPRCRACK,4,20,SPRMAN,22,13 } },
    { "Tale of the cats",SCENEROOM, { SPRBED,3,14,SPRWOMAN,21,13 } },
    { "Sacks with holes in them",SCENENIGHT, { SPRBANDIT,3,14,SPRBANDIT,12,15,SPRHORSE,20,18 } },
    { "Sitting on the hill",SCENEDAY, { SPRMAN,3,14,SPRMAN,12,14,SPRPICKET,21,12 } },
    { "The bell at the mine",SCENENIGHT, { SPRBELL,3,6,SPRROCKS,12,19,SPRLANTERN,24,15 } },
    { "A box with noses",SCENEROAD, { SPRCHEST,4,18,SPRDOG,17,18 } },
    { "Two little holes",SCENEROOM, { SPRBED,3,16,SPRGHOST,21,4 } },
    { "Somebody's building something",SCENEDAY, { SPRMAN,3,14,SPRFENCE,14,8,SPRFENCE,14,15 } },
    { "The empty pantry",SCENEROOM, { SPRKID,3,15,SPRMAN,11,13,SPRBOTTLE,24,14 } },
    { "Somebody's got an idea",SCENEDAY, { SPRMAN,5,13,SPRSUN,20,2,SPRBOOK,17,17 } },
    { "A hat full of buttons",SCENEROOM, { SPRMAN,4,13,SPRCOINS,17,18,SPRPAPER,21,5 } },
    { "The snow's over the door",SCENESNOW, { SPRHOUSE,8,14,SPRFLAKE,2,3,SPRFLAKE,22,5 } },
    { "A wagon full of books",SCENEROAD, { SPRWAGON,2,16,SPRBOOK,18,18,SPRBOOK,4,9 } },
    { "The bridge is out",SCENERIVER, { SPRBRIDGE,8,12 } },
    { "The river came in",SCENERIVER, { SPRHOUSE,2,13,SPRHOUSE,18,15 } },
    { "The swamp",SCENERIVER, { SPRTREE,2,9,SPRSTUMP,18,18 } },
    { "A faucet in every kitchen",SCENEROOM, { SPRMAN,4,12,SPRWOMAN,20,14 } },
    { "Something in the coffee",SCENEROOM, { SPRBED,9,16,SPRBOTTLE,2,19 } },
    { "Bandits",SCENEDRY, { SPRBANDIT,2,15,SPRBANDIT,21,15,SPRMONEY,12,18 } },
    { "Pickpocket",SCENEROAD, { SPRSUIT,5,14,SPRBANDIT,13,15,SPRMONEY,23,19 } },
    { "Rich Uncle",SCENEDAY, { SPRSUIT,4,15,SPRMONEY,13,18,SPRMONEY,21,20 } },
    { "Buried Treasure",SCENEDRY, { SPRTREE,20,9,SPRCHEST,5,20 } },
    { "County Fair",SCENEDAY, { SPRTENT,2,13,SPRTENT,17,13 } },
    { "Tax Collector",SCENEROAD, { SPRSUIT,4,15,SPRPAPER,15,13,SPRCOINS,23,21 } },
    { "Loan Offer",SCENEROAD, { SPRBANK,2,15,SPRSUIT,18,15 } },
    { "Gypsy Camp",SCENEROAD, { SPRWAGON,1,17,SPRFIRE,15,20,SPRHORSE,21,16 } },
    { "Snake Oil",SCENEROAD, { SPRSUIT,3,15,SPRBOTTLE,14,18,SPRBOTTLE,22,18 } },
    { "Card Game",SCENEROOM, { SPRCARDS,4,9,SPRCARDS,16,13,SPRCOINS,11,22 } },
    { "Barn Fire",SCENENIGHT, { SPRBARN,5,15,SPRFIRE,3,10,SPRFIRE,13,8,SPRSCARECROW,21,17 } },
    { "Fence Dispute",SCENEDAY, { SPRFENCE,10,21,SPRMAN,1,16,SPRMAN,23,16 } },
    { "Bake Sale",SCENEROOM, { SCENEGOOD+GOODPIE,3,10,SCENEGOOD+GOODPIE,18,10,SCENEGOOD+GOODBREAD,10,20 } },
    { "Meteorite",SCENENIGHT, { SPRMETEOR,4,4,SPRTREE,21,17 } },
    { "Lost Cow",SCENEDAY, { SPRCOW,9,18,SPRTREE,21,9,SPRSIGN,1,7 } },
    { "Broken Plow",SCENEDRY, { SPRPLOW,4,18,SPRBOOM,17,8 } },
    { "Scarecrow Contest",SCENEDAY, { SPRSCARECROW,1,15,SPRSCARECROW,11,13,SPRSCARECROW,21,15 } },
    { "Fortune Teller",SCENEROOM, { SPRWOMAN,3,13,SPRORB,14,15,SPRCARDS,21,5 } },
    { "Mysterious Stranger",SCENENIGHT, { SPRSUIT,12,15,SPRLANTERN,23,17 } },
    { "Bank Panic",SCENERAIN, { SPRBANK,10,13,SPRMAN,1,16,SPRWOMAN,23,16 } },
    { "Drought",SCENEDRY, { SPRSUN,11,3,SPRCRACK,2,22,SPRCRACK,17,22 } },
    { "Flood",SCENERIVER, { SPRCLOUD,3,1,SPRCLOUD,17,3,SPRHOUSE,10,14 } },
    { "Hailstorm",SCENERAIN, { SPRCLOUD,3,2,SPRCLOUD,16,3,SPRROWS,8,24,SPRFLAKE,5,11,SPRFLAKE,19,13 } },
    { "Perfect Rain",SCENERAIN, { SPRCLOUD,10,2,SPRROWS,1,24,SPRROWS,16,24 } },
    { "Tornado",SCENEDRY, { SPRTORNADO,4,3,SPRBARN,19,16 } },
    { "Early Frost",SCENESNOW, { SPRFLAKE,3,4,SPRFLAKE,20,6,SPRROWS,9,23 } },
    { "Locusts",SCENEDRY, { SPRBUG,2,4,SPRBUG,20,3,SPRBUG,12,11,SPRBUG,3,17,SPRROWS,16,23 } },
    { "Grasshoppers",SCENEDRY, { SPRBUG,3,5,SPRBUG,21,10,SPRBUG,11,16,SPRROWS,9,25 } },
    { "Potato Blight",SCENERAIN, { SCENEGOOD+GOODPOTATOES,4,18,SCENEGOOD+GOODPOTATOES,18,19,SPRGRAVE,12,11 } },
    { "Bugs",SCENEDAY, { SPRBUG,4,7,SPRBUG,19,12,SPRROWS,1,23,SPRROWS,16,23 } },
    { "Boll Weevils",SCENEDRY, { SPRBUG,3,5,SPRBUG,21,7,SCENEGOOD+GOODCOTTON,11,16,SPRBUG,2,21 } },
    { "Worn Out Soil",SCENEDRY, { SPRCRACK,2,23,SPRCRACK,17,23,SPRMAN,12,12 } },
    { "Beaver Dam",SCENERIVER, { SPRBEAVER,10,16,SCENEGOOD+GOODTIMBER,1,18,SCENEGOOD+GOODTIMBER,21,18 } },
    { "Year Without Summer",SCENESNOW, { SPRSUN,11,2,SPRFLAKE,2,9,SPRFLAKE,22,9,SPRROWS,9,23 } },
    { "Earthquake",SCENEDRY, { SPRHOUSE,1,11,SPRCRACK,9,22,SPRTREE,21,12 } },
    { "Pig Escape",SCENEDAY, { SPRFENCE,0,19,SPRPIG,11,22,SPRPIG,20,14 } },
    { "A pig in the corn",SCENEDAY, { SCENEGOOD+GOODCORN,2,13,SCENEGOOD+GOODCORN,20,13,SPRPIG,11,21 } },
    { "Crows",SCENEDAY, { SPRCROW,3,5,SPRCROW,19,9,SPRCROW,9,12,SPRROWS,9,24 } },
    { "Land Boom",SCENEDAY, { SPRSIGN,3,15,SPRCOINS,14,22,SPRHOUSE,19,15 } },
    { "Land Bust",SCENEDRY, { SPRSIGN,3,15,SPRCRACK,16,24,SPRHOUSE,18,13 } },
    { "Oil!",SCENEDRY, { SPRDERRICK,12,12,SPRFIRE,1,19,SPRCOINS,23,22 } },
    { "The Oil Man Is Back",SCENEDRY, { SPRDERRICK,3,13,SPRSUIT,14,15,SPRMONEY,23,19 } },
    { "Railroad Survey",SCENEDAY, { SPRPAPER,3,8,SPRMAN,13,16,SPRFENCE,20,22 } },
    { "Homestead Act",SCENEDAY, { SPRHOUSE,4,15,SPRPAPER,20,10 } },
    { "Squatters",SCENENIGHT, { SPRWAGON,2,17,SPRMAN,18,16,SPRFIRE,24,20 } },
    { "Neighbors Moving West",SCENEDRY, { SPRWAGON,13,17,SPRHORSE,0,18 } },
    { "Haunted Barn",SCENENIGHT, { SPRBARN,3,16,SPRGHOST,18,9,SPRGHOST,24,19 } },
    { "Surveyor",SCENEDAY, { SPRPAPER,4,7,SPRSUIT,14,15,SPRFENCE,20,23 } },
    { "New Crop: Wheat",SCENEDAY, { SCENEGOOD+GOODWHEAT,2,12,SCENEGOOD+GOODWHEAT,11,14,SCENEGOOD+GOODWHEAT,20,12 } },
    { "New Crop: Tomatoes",SCENEDAY, { SCENEGOOD+GOODTOMATOES,2,15,SCENEGOOD+GOODTOMATOES,12,18,SCENEGOOD+GOODTOMATOES,21,14 } },
    { "New Crop: Cotton",SCENEDAY, { SCENEGOOD+GOODCOTTON,2,14,SCENEGOOD+GOODCOTTON,11,17,SCENEGOOD+GOODCOTTON,20,14 } },
    { "New Crop: Peanuts",SCENEDAY, { SCENEGOOD+GOODPEANUTS,2,15,SCENEGOOD+GOODPEANUTS,12,18,SCENEGOOD+GOODPEANUTS,21,14 } },
    { "New Crop: Pumpkins",SCENEDAY, { SCENEGOOD+GOODPUMPKINS,2,15,SCENEGOOD+GOODPUMPKINS,12,19,SCENEGOOD+GOODPUMPKINS,21,14 } },
    { "Cigar Craze",SCENEROOM, { SCENEGOOD+GOODTOBACCO,3,9,SCENEGOOD+GOODCIGARS,16,12,SPRSUIT,12,15 } },
    { "Cheap Imports",SCENERIVER, { SPRSTEAMBOAT,8,13,SPRSIGN,1,3 } },
    { "Army Contract",SCENEDAY, { SPRSOLDIER,2,15,SPRSOLDIER,21,15,SPRMONEY,12,18 } },
    { "Army Supply",SCENEDAY, { SPRWAGON,2,17,SPRSOLDIER,20,15 } },
    { "Fad",SCENEROAD, { SPRWOMAN,4,15,SPRHEART,13,6,SPRMAN,20,15 } },
    { "Health Scare",SCENEROOM, { SPRMASK,12,7,SPRBOTTLE,4,18,SCENEGOOD+GOODTOMATOES,18,18 } },
    { "Underground Railroad",SCENENIGHT, { SPRLANTERN,3,14,SPRMAN,11,15,SPRWOMAN,20,15 } },
    { "Railroad Comes to Town",SCENERAILS, { SPRTRAIN,9,16 } },
    { "Gold Rush",SCENEDRY, { SPRMAN,3,15,SPRROCKS,13,23,SPRCOINS,21,17 } },
    { "Wagon Train",SCENEDRY, { SPRWAGON,1,16,SPRWAGON,17,18 } },
    { "Smallpox",SCENEROOM, { SPRBED,9,16,SPRMASK,3,5,SPRBOTTLE,2,19 } },
    { "Measles",SCENEROOM, { SPRBED,9,16,SPRKID,2,17 } },
    { "Scarlet fever",SCENEROOM, { SPRBED,9,16,SPRLANTERN,2,16 } },
    { "Typhoid",SCENERIVER, { SPRHOUSE,2,13,SPRBOTTLE,20,17 } },
    { "The strangles",SCENEROOM, { SPRBED,9,16,SPRSUIT,1,12 } },
    { "The hiccups",SCENEDAY, { SPRMAN,6,14,SPRMAN,15,11,SPRMAN,24,14 } },
    { "The animal tent",SCENEDAY, { SPRTENT,1,13,SPRPIG,15,20,SPRSUIT,23,14 } },
    { "The money vote",SCENEDAY, { SPRBANK,1,14,SPRCOINS,18,6,SPRMAN,22,15 } },
    { "Land fever",SCENEROAD, { SPRSUIT,4,14,SPRPAPER,13,8,SPRSIGN,22,13 } },
    { "Cholera",SCENEROOM, { SPRBED,9,16,SPRBOTTLE,2,19,SPRMASK,14,6 } },
    { "Dysentery",SCENEROOM, { SPRBED,9,16,SPRBOTTLE,2,19 } },
    { "The Flu",SCENEROOM, { SPRBED,9,17,SPRMASK,4,5,SPRMASK,19,6 } },
    { "Erie Canal",SCENERIVER, { SPRFLATBOAT,11,15,SPRHORSE,0,10 } },
    { "Canal",SCENERIVER, { SPRFLATBOAT,9,15,SPRTREE,1,5 } },
    { "Grange",SCENEROOM, { SPRMAN,3,14,SPRWOMAN,12,14,SPRPICKET,22,9 } },
    { "Strike",SCENEROAD, { SPRMAN,3,16,SPRPICKET,12,6,SPRMAN,13,16,SPRPICKET,22,8 } },
    { "Circus",SCENEDAY, { SPRTENT,9,6,SPRCAGE,2,21,SPRKID,23,20 } },
    { "Wedding",SCENEDAY, { SPRCHURCH,1,11,SPRWOMAN,13,16,SPRSUIT,22,16,SPRHEART,17,6 } },
    { "Dry Creek",SCENEDRY, { SPRCRACK,2,22,SPRROCKS,17,23,SPRSUN,3,3 } },
    { "Traveling Salesman",SCENEROAD, { SPRWAGON,1,16,SPRSUIT,16,15,SPRBOTTLE,25,19 } },
    { "Tractor Trouble",SCENEDRY, { SPRTRACTOR,6,17,SPRBOOM,2,5 } },
    { "Puppies!",SCENEDAY, { SPRDOG,2,21,SPRDOG,12,17,SPRDOG,21,21,SPRHEART,13,6 } },
    { "Grain Dust Explosion",SCENENIGHT, { SPRBARN,3,16,SPRBOOM,9,5,SPRBOOM,19,11 } },
    { "The Scarecrow Walks",SCENENIGHT, { SPRSCARECROW,11,13,SPRROWS,1,25,SPRROWS,17,25 } },
    { "Mule Kick",SCENEDAY, { SPRHORSE,2,18,SPRMAN,21,12,SPRBOOM,14,5 } },
    { "Fertilizer Shortage",SCENEDRY, { SPRSHOP,2,20,SPRSIGN,18,13 } },
    { "The Almanac Was Wrong",SCENERAIN, { SPRBOOK,4,12,SPRCLOUD,17,3 } },
    { "Centennial Exposition",SCENEDAY, { SPRFLAG,3,11,SPRTENT,16,13 } },
    { "Patent Office Fire",SCENENIGHT, { SPRBANK,6,18,SPRFIRE,6,10,SPRFIRE,16,9 } },
    { "Mail-Order Catalog",SCENEROOM, { SPRBOOK,4,9,SCENEGOOD+GOODCLOTHES,18,9,SCENEGOOD+GOODFURNITURE,11,19 } },
    { "Party Line",SCENEROOM, { SPRPHONE,12,8,SPRWOMAN,2,14,SPRWOMAN,23,14 } },
    { "Picture Show",SCENEROOM, { SPRSCREEN,9,6,SPRMAN,4,18,SPRWOMAN,19,18 } },
    { "County Agent",SCENEDAY, { SPRSUIT,4,15,SPRBOOK,14,11,SPRROWS,14,24 } },
    { "Tractor Show",SCENEDAY, { SPRTRACTOR,2,17,SPRTRACTOR,17,15 } },
    { "Barnstormer",SCENEDAY, { SPRPLANE,6,4,SPRBARN,18,16,SPRKID,5,21 } },
    { "Bootlegger",SCENENIGHT, { SPRCAR,4,19,SCENEGOOD+GOODWHISKEY,20,18 } },
    { "Chautauqua",SCENEDAY, { SPRTENT,1,13,SPRSUIT,16,15,SPRBOOK,20,4 } },
    { "Tin Can Tourists",SCENEROAD, { SPRCAR,2,19,SPRTREE,19,11 } },
    { "Radio",SCENEROOM, { SPRRADIO,11,10,SPRKID,3,18,SPRKID,23,18 } },
    { "Corn Show",SCENEROOM, { SCENEGOOD+GOODCORN,2,9,SCENEGOOD+GOODCORN,12,13,SCENEGOOD+GOODCORN,21,9,SPRCOINS,13,23 } },
    { "Rainmaker",SCENEDRY, { SPRSUIT,4,15,SPRCLOUD,16,3,SPRWAGON,15,17 } },
    { "Black Blizzard",SCENEDUSTY, { SPRDUST,0,3,SPRDUST,15,5,SPRHOUSE,9,16 } },
    { "Dust Storm Family",SCENEDUSTY, { SPRMAN,3,15,SPRWOMAN,12,15,SPRKID,22,18,SPRDUST,14,3 } },
    { "Dry Farming",SCENEDRY, { SPRMAN,3,14,SPRROWS,13,23,SPRSUN,20,3 } },
    { "Clover",SCENEDAY, { SPRROWS,1,23,SPRROWS,16,23,SPRCOW,8,13 } },
    { "Windbreak",SCENEDAY, { SPRPINE,1,14,SPRPINE,9,12,SPRPINE,17,13,SPRPINE,24,14 } },
    { "Mud Season",SCENERAIN, { SPRWAGON,9,18,SPRCRACK,1,25,SPRCRACK,17,26 } },
    { "Late Planting",SCENERAIN, { SPRMAN,3,14,SPRPLOW,14,19,SPRCLOUD,16,3 } },
    { "Long Warm Fall",SCENEDAY, { SPRSUN,20,3,SCENEGOOD+GOODPUMPKINS,3,19,SCENEGOOD+GOODCORN,14,16,SPRTREE,21,14 } },
    { "Weather Bureau",SCENEDAY, { SPRFLAG,3,11,SPRHOUSE,15,13,SPRCLOUD,18,2 } },
    { "Dust on the Snow",SCENESNOW, { SPRDUST,1,3,SPRDUST,16,6,SPRHOUSE,9,14 } },
    { "Heat Wave",SCENEDRY, { SPRSUN,3,2,SPRSUN,20,2,SPRMAN,12,15 } },
    { "Praying for Rain",SCENEDRY, { SPRCHURCH,2,11,SPRMAN,14,16,SPRWOMAN,22,16 } },
    { "Railroad Jobs",SCENERAILS, { SPRMAN,4,13,SPRMAN,17,13,SCENEGOOD+GOODTOOLS,11,21 } },
    { "Hurt Worker",SCENEROOM, { SPRBED,9,16,SPRMAN,1,14 } },
    { "Harvest Dance",SCENENIGHT, { SPRFIDDLE,2,17,SPRMAN,12,15,SPRWOMAN,20,15,SPRLANTERN,14,3 } },
    { "Napping Workers",SCENEDAY, { SPRTREE,2,9,SPRMAN,14,16,SPRROWS,16,25 } },
    { "Bunkhouse",SCENEDAY, { SPRBUNK,4,17,SPRMAN,20,16 } },
    { "Sundays Off",SCENEDAY, { SPRCHURCH,3,11,SPRMAN,18,16 } },
    { "Newcomers",SCENEROAD, { SPRMAN,2,15,SPRWOMAN,12,15,SPRKID,22,18 } },
    { "Threshing Crew",SCENEDAY, { SPRTRACTOR,2,17,SCENEGOOD+GOODWHEAT,17,16,SPRMAN,24,16 } },
    { "Union",SCENEROAD, { SPRPICKET,3,8,SPRMAN,3,16,SPRPICKET,20,8,SPRMAN,20,16 } },
    { "Barn Raising",SCENEDAY, { SPRBARN,3,14,SPRMAN,16,16,SPRMAN,24,16 } },
    { "barn to raise",SCENEDAY, { SPRBARN,3,14,SPRMAN,17,16,SCENEGOOD+GOODTIMBER,22,6 } },
    { "Chicken Thief",SCENENIGHT, { SPRBANDIT,4,15,SPRCHICKEN,15,21,SPRCHICKEN,23,14 } },
    { "Singing Worker",SCENEDAY, { SPRMAN,4,15,SPRFIDDLE,15,16,SPRBELL,22,5 } },
    { "Rival Farmer",SCENEDAY, { SPRSUIT,3,15,SPRFENCE,11,22,SPRMAN,23,15 } },
    { "Fishing Day",SCENERIVER, { SCENEGOOD+GOODFISH,2,21,SCENEGOOD+GOODFISH,20,21,SPRFLATBOAT,9,14,SPRMAN,11,5 } },
    { "Horse Thief",SCENENIGHT, { SPRHORSE,2,17,SPRBANDIT,17,15 } },
    { "Broken Wheel",SCENEROAD, { SPRWHEEL,3,18,SPRWAGON,16,12 } },
    { "Tipped Over",SCENEROAD, { SPRWHEEL,3,18,SPRWAGON,15,17 } },
    { "Plank Road",SCENEROAD, { SCENEGOOD+GOODTIMBER,2,18,SCENEGOOD+GOODTIMBER,12,20,SCENEGOOD+GOODTIMBER,21,18 } },
    { "Bridge Out",SCENERIVER, { SPRBRIDGE,8,12 } },
    { "Snowed In",SCENESNOW, { SPRHOUSE,10,15,SPRFLAKE,2,5,SPRFLAKE,22,5 } },
    { "Low Water",SCENEDRY, { SPRFLATBOAT,9,18,SPRROCKS,1,24,SPRROCKS,20,24 } },
    { "River Frozen",SCENESNOW, { SPRSTEAMBOAT,8,14,SPRFLAKE,2,3,SPRFLAKE,23,4 } },
    { "Rate Hike",SCENERAILS, { SPRTRAIN,2,16,SPRMONEY,21,6 } },
    { "Train Hits Cow",SCENERAILS, { SPRTRAIN,15,16,SPRCOW,1,17 } },
    { "Sparks",SCENERAILS, { SPRTRAIN,2,16,SPRFIRE,19,17,SPRFIRE,24,10 } },
    { "Spooked Horses",SCENEROAD, { SPRHORSE,2,17,SPRCAR,17,19 } },
    { "Breakdown",SCENEROAD, { SPRCAR,8,18,SPRBOOM,1,7 } },
    { "Coal Strike",SCENEDRY, { SCENEGOOD+GOODCOAL,3,19,SPRMAN,14,15,SPRPICKET,22,9 } },
    { "Sick Team",SCENEDAY, { SPRHORSE,10,17,SPRBOTTLE,3,19 } },
    { "Car Salesman",SCENEROAD, { SPRCAR,2,19,SPRSUIT,19,15 } },
    { "Flat Tire",SCENEROAD, { SPRCAR,3,19,SPRWHEEL,19,19 } },
    { "Speed Trap",SCENEROAD, { SPRCAR,1,20,SPRSOLDIER,18,14 } },
    { "Snag",SCENERIVER, { SPRFLATBOAT,11,14,SPRTREE,0,12 } },
    { "River Pirates",SCENERIVER, { SPRFLATBOAT,9,17,SPRBANDIT,12,6 } },
    { "Glut in New Orleans",SCENERIVER, { SPRFLATBOAT,1,13,SPRFLATBOAT,16,17,SPRFLATBOAT,4,22 } },
    { "Boiler Explosion",SCENERIVER, { SPRSTEAMBOAT,8,14,SPRBOOM,7,3 } },
    { "Steamboat Race",SCENERIVER, { SPRSTEAMBOAT,1,10,SPRSTEAMBOAT,15,19 } },
    { "Muddy Towpath",SCENERIVER, { SPRHORSE,2,9,SPRFLATBOAT,15,17 } },
    { "Train Wreck",SCENERAILS, { SPRTRAIN,10,16,SPRBOOM,1,9,SPRFIRE,23,9 } },
    { "Commission Merchant",SCENEROAD, { SPRSHOP,1,17,SPRSUIT,15,15,SPRMONEY,24,19 } },
    { "Epizootic",SCENEROOM, { SPRHORSE,9,16,SPRMASK,2,8,SPRBOTTLE,24,19 } },
    { "Flatboats",SCENERIVER, { SPRFLATBOAT,9,16 } },
    { "Steamboats",SCENERIVER, { SPRSTEAMBOAT,8,14 } },
    { "Steam Wagon",SCENEROAD, { SPRTRACTOR,9,17 } },
    { "Motor Wagon",SCENEROAD, { SPRCAR,9,18 } },
    { "Refrigerator Cars",SCENERAILS, { SPRTRAIN,9,16,SPRFLAKE,3,4,SPRFLAKE,21,4 } },
    { "Railroad",SCENERAILS, { SPRTRAIN,9,16 } },
    { "Rate War",SCENERAILS, { SPRTRAIN,1,16,SPRTRAIN,17,16 } },
    { "Woods Cut Down",SCENEDRY, { SPRSTUMP,3,23,SPRSTUMP,13,20,SPRSTUMP,22,24 } },
    { "New Orleans Closed",SCENERIVER, { SPRFLATBOAT,9,17,SPRSIGN,11,4 } },
    { "River Closed",SCENERIVER, { SPRFLATBOAT,9,17,SPRSIGN,11,4 } },
    { "Road",SCENEROAD, { SPRWAGON,13,16,SPRHORSE,0,17 } },
    { "New at the General Store",SCENEROAD, { SPRSHOP,3,18,SPRSIGN,19,13 } },
    { "General Store",SCENEROAD, { SPRSHOP,3,18,SPRSIGN,19,13 } },
    { "Smugglers",SCENENIGHT, { SPRFLATBOAT,13,20,SPRBANDIT,3,15,SPRLANTERN,12,12 } },
    { "Draft",SCENEROAD, { SPRSOLDIER,3,15,SPRPAPER,14,11,SPRMAN,23,15 } },
    { "Called up",SCENEROAD, { SPRSOLDIER,3,15,SPRPAPER,14,11,SPRMAN,23,15 } },
    { "War Bonds",SCENEDAY, { SPRFLAG,3,10,SPRPAPER,15,12,SPRCOINS,23,21 } },
    { "letter from the war",SCENEROOM, { SPRPAPER,12,9,SPRSOLDIER,2,15 } },
    { "Home from the war",SCENEDAY, { SPRHOUSE,1,14,SPRSOLDIER,17,15,SPRHEART,23,6 } },
    { "Letter",SCENEROOM, { SPRPAPER,12,10,SPRHEART,22,8 } },
    { "letter",SCENEROOM, { SPRPAPER,12,10,SPRLANTERN,23,14 } },
    { "Sunday caller",SCENEDAY, { SPRHOUSE,1,14,SPRSUIT,15,15,SPRHEART,23,8 } },
    { "knock at the door",SCENEROAD, { SPRHOUSE,2,14,SPRWOMAN,16,15,SPRKID,25,18 } },
    { "High noon",SCENEDRY, { SPRSUN,12,2,SPRMAN,2,15,SPRBANDIT,22,15 } },
    { "visit from Father",SCENEDAY, { SPRHOUSE,1,14,SPRSUIT,14,15,SPRKID,24,18 } },
    { "Fined",SCENEROAD, { SPRSUIT,4,15,SPRPAPER,14,13,SPRCOINS,23,21 } },
    { "Looking for Work",SCENEROAD, { SPRMAN,2,15,SPRWOMAN,12,15,SPRKID,22,18 } },
    { "Exodusters",SCENEDRY, { SPRWAGON,1,16,SPRMAN,16,15,SPRWOMAN,24,15 } },
    { "Moving North",SCENEDRY, { SPRWAGON,1,16,SPRMAN,16,15,SPRWOMAN,24,15 } },
    { "Freedom",SCENEDAY, { SPRMAN,3,15,SPRWOMAN,13,15,SPRSUN,21,3 } },
    { "Fugitive Slave Act",SCENENIGHT, { SPRPAPER,4,10,SPRLANTERN,15,14,SPRSUIT,22,15 } },
    { "Sharecropping",SCENEDRY, { SPRROWS,1,24,SPRPAPER,4,8,SPRMAN,18,14 } },
    { "College",SCENEDAY, { SPRBANK,1,15,SPRBOOK,17,8,SPRKID,20,20 } },
    { "Grown Up",SCENEDAY, { SPRHOUSE,1,14,SPRMAN,17,15,SPRSIGN,22,4 } },
    { "Mischief",SCENEDAY, { SPRKID,4,20,SPRCHICKEN,13,21,SPRKID,23,16 } },
    { "A wedding",SCENEDAY, { SPRCHURCH,2,11,SPRSUIT,14,15,SPRWOMAN,22,15,SPRHEART,19,5 } },
    { "The wedding",SCENEROOM, { SPRSUIT,6,15,SPRWOMAN,15,15,SPRHEART,12,5,SPRFIDDLE,24,18 } },
    { "A funeral",SCENERAIN, { SPRGRAVE,3,19,SPRSUIT,13,14,SPRWOMAN,21,14 } },
    { "The will",SCENEROOM, { SPRPAPER,4,8,SPRSUIT,15,13,SPRCHEST,22,20 } },
    { "Stay the night",SCENENIGHT, { SPRHOUSE,3,14,SPRLANTERN,18,18,SPRHEART,24,6 } },
    { "A late supper",SCENEROOM, { SPRFIRE,2,16,SPRWOMAN,14,14,SPRMAN,23,14 } },
    { "Dad wants a job",SCENEDAY, { SPRBARN,2,14,SPRMAN,15,15,SPRPLOW,22,18 } },
    { "Room for one more",SCENEDAY, { SPRHOUSE,2,14,SPRWOMAN,16,15,SPRMAN,23,15 } },
    { "The farm is yours",SCENEDAY, { SPRBARN,2,14,SPRMAN,15,15,SPRPAPER,22,7 } },
    { "Hat in hand",SCENEDAY, { SPRHOUSE,2,14,SPRSUIT,18,16,SPRCOINS,23,6 } },
    { "The money comes back",SCENEROAD, { SPRWAGON,3,16,SPRMONEY,20,6 } },
    { "The fence line",SCENERIVER, { SPRFENCE,2,18,SPRMAN,17,14 } },
    { "Supper for two",SCENEROOM, { SPRMAN,2,14,SPRWOMAN,23,14,SPRBOLT,14,4 } },
    { "Christmas",SCENESNOW, { SPRPINE,3,12,SPRHOUSE,14,14,SPRFIDDLE,23,4 } },
    { "What you know",SCENEROOM, { SPRPAPER,4,8,SPRMAN,17,14,SPRMASK,23,5 } },
    { "It came out",SCENEROOM, { SPRBOTTLE,3,17,SPRMAN,12,12,SPRWOMAN,22,14 } },
    { "The heirloom",SCENEROOM, { SPRCHEST,3,18,SPRWOMAN,18,14 } },
    { "Somebody was in",SCENENIGHT, { SPRHOUSE,2,13,SPRBANDIT,18,16 } },
    { "The new preacher",SCENEDAY, { SPRTENT,1,13,SPRSUIT,18,15 } },
    { "Running away to sea",SCENERIVER, { SPRKID,4,17,SPRFLATBOAT,14,14 } },
    { "The brown jug",SCENEDAY, { SPRPIG,3,20,SPRBOTTLE,14,19,SPRKID,23,18 } },
    { "Not a farmer",SCENEDAY, { SPRKID,5,17,SPRCROW,16,5,SPRCROW,22,12,SPRPAPER,17,20 } },
    { "The good plate",SCENEROOM, { SPRKID,6,17,SPRCRACK,14,23 } },
    { "Home for good",SCENEDAY, { SPRHOUSE,2,14,SPRMAN,18,16,SPRCHEST,24,24 } },
    { "Who's getting",SCENEDAY, { SPRBARN,3,13,SPRMAN,19,15 } },
    { "The wrong bed",SCENENIGHT, { SPRBED,8,18,SPRBOLT,5,6 } },
    { "Her mother",SCENEROOM, { SPRWOMAN,5,14,SPRWOMAN,15,13,SPRBOLT,23,4 } },
    { "A letter you",SCENEROOM, { SPRPAPER,5,9,SPRWOMAN,18,14 } },
    { "Her cooking",SCENEROOM, { SPRWOMAN,4,14,SPRFIRE,14,20,SPRDOG,22,22 } },
    { "The old man's pipe",SCENEDAY, { SPRBARN,3,14,SPRFIRE,8,5,SPRMAN,20,15 } },
    { "Moving in",SCENEDAY, { SPRHOUSE,2,13,SPRWAGON,15,18 } },
    { "The recipe",SCENEROOM, { SPRBED,2,17,SPRWOMAN,20,14 } },
    { "Brother against",SCENEDAY, { SPRMAN,5,14,SPRMAN,17,14,SPRBOLT,12,3 } },
    { "A partner",SCENEROOM, { SPRSUIT,4,14,SPRPAPER,14,7,SPRMAN,21,14 } },
    { "The hat mill",SCENERIVER, { SPRWHEEL,3,14,SPRHOUSE,14,13 } },
    { "By the pond",SCENERIVER, { SPRMAN,6,13,SPRWOMAN,14,13,SPRHEART,12,3 } },
    { "The cousin from",SCENEDUSTY, { SPRHORSE,3,17,SPRMAN,17,14,SPRGUN,23,8 } },
    { "The letter with no",SCENEROOM, { SPRPAPER,5,9,SPRCARDS,17,17 } },
    { "The Bible with",SCENEROOM, { SPRBOOK,9,11,SPRLANTERN,23,16 } },
    { "Not speaking",SCENEDAY, { SPRHOUSE,2,13,SPRCLOUD,14,3,SPRMAN,20,15 } },
    { "They're building",SCENEDAY, { SPRFENCE,2,17,SPRFENCE,16,17,SPRMAN,12,6 } },
    { "The duel",SCENEDRY, { SPRMAN,2,15,SPRMAN,23,15,SPRGUN,12,14 } },
    { "The poison pen",SCENEROOM, { SPRPAPER,3,8,SPRPAPER,13,14,SPRMASK,22,6 } },
    { "The family picture",SCENEDAY, { SPRMAN,3,15,SPRWOMAN,11,15,SPRKID,19,19,SPRSCREEN,17,3 } },
    { "Out of the will",SCENEROOM, { SPRPAPER,4,8,SPRCRACK,14,16 } },
    { "The seance",SCENENIGHT, { SPRORB,11,17,SPRGHOST,12,3,SPRWOMAN,1,15,SPRWOMAN,24,15 } },
    { "News from the gold",SCENEDRY, { SPRCHEST,9,17,SPRCOINS,12,7 } },
    { "The snake oil",SCENEROAD, { SPRBOTTLE,4,16,SPRSUIT,14,13,SPRWAGON,19,20 } },
    { "The other side",SCENERAIN, { SPRSOLDIER,4,14,SPRPAPER,16,8,SPRDOG,20,22 } },
    { "The telephone",SCENEROOM, { SPRPHONE,5,9,SPRMAN,18,14 } },
    { "The car",SCENEROAD, { SPRCAR,8,18,SPRDUST,1,20 } },
    { "The reunion",SCENEDAY, { SPRTENT,1,12,SPRMAN,14,16,SPRWOMAN,20,16,SPRKID,27,20 } },
    { "The dog",SCENEDAY, { SPRDOG,10,20,SPRHOUSE,17,12 } },
    { "Who broke the wagon",SCENEDAY, { SPRWAGON,2,18,SPRTREE,18,9,SPRWHEEL,20,3 } },
    { "Baby",SCENEROOM, { SPRBABY,12,17,SPRHEART,13,7 } },
    { "School",SCENEDAY, { SPRHOUSE,3,14,SPRBELL,14,4,SPRKID,19,20 } },
    { "Sick Kid",SCENEROOM, { SPRBED,9,16,SPRBOTTLE,2,19 } },
    { "death in the family",SCENEDAY, { SPRGRAVE,12,18,SPRTREE,1,13,SPRCROW,22,5 } },
    { "loss at home",SCENEDAY, { SPRGRAVE,12,18,SPRTREE,1,13,SPRCROW,22,5 } },
    { "gun in the yard",SCENEDAY, { SPRMAN,3,15,SPRGUN,14,14,SPRHOUSE,19,18 } },
    { "neighbor needs money",SCENEROAD, { SPRMAN,4,15,SPRCOINS,15,21,SPRHOUSE,19,12 } },
    { "Your fence",SCENEDAY, { SPRFENCE,0,21,SPRFENCE,12,21,SPRMAN,21,13 } },
    { "Pick a side",SCENEDAY, { SPRHOUSE,10,8,SPRMAN,1,16,SPRMAN,23,16 } },
    { "Fire on the hill",SCENENIGHT, { SPRHOUSE,10,17,SPRFIRE,9,9,SPRFIRE,17,9 } },
    { "Somebody's mad at you",SCENEROAD, { SPRMAN,4,15,SPRBOLT,16,6,SPRSUIT,21,15 } },
    { "church roof",SCENERAIN, { SPRCHURCH,5,12,SPRMAN,20,16 } },
    { "paper wants a word",SCENEROOM, { SPRPAPER,4,9,SPRSUIT,15,14,SPRBOOK,20,3 } },
    { "mayor",SCENEROOM, { SPRSUIT,4,14,SPRPAPER,15,11,SPRBELL,23,8 } },
    { "Walking Off",SCENEROAD, { SPRMAN,3,15,SPRMAN,13,16,SPRMAN,23,17 } },
    { "Men with guns",SCENEDAY, { SPRSOLDIER,1,15,SPRSOLDIER,11,16,SPRSOLDIER,21,15 } },
    { "quartermaster",SCENEDAY, { SPRSOLDIER,2,15,SPRPAPER,13,13,SPRBARN,20,14 } },
    { "Riders at night",SCENENIGHT, { SPRHORSE,1,18,SPRHORSE,17,16,SPRLANTERN,12,8 } },
    { "Deserters",SCENEDAY, { SPRSOLDIER,3,15,SPRSOLDIER,19,15,SCENEGOOD+GOODCORN,11,17 } },
    { "militia",SCENEDAY, { SPRTENT,1,14,SPRSOLDIER,20,15 } },
    { "wagon and a flag",SCENEDAY, { SPRFLAG,1,9,SPRWAGON,14,17 } },
    { "Visitors at the crossing",SCENEDAY, { SPRTREE,1,11,SPRMAN,13,15,SPRWOMAN,22,15 } },
    { "Rebellion",SCENEDAY, { SPRFLAG,2,9,SPRSOLDIER,13,15,SPRSOLDIER,22,15 } },
    { "Invasion",SCENEDAY, { SPRFLAG,2,9,SPRSOLDIER,13,15,SPRSOLDIER,22,15 } },
    { "Wounded Knee",SCENESNOW, { SPRGRAVE,4,19,SPRGRAVE,20,19,SPRFLAKE,13,5 } },
    { "Emancipation",SCENEDAY, { SPRPAPER,3,8,SPRMAN,13,15,SPRWOMAN,22,15 } },
    { "Trail of Tears",SCENESNOW, { SPRMAN,1,15,SPRWOMAN,10,15,SPRKID,19,18,SPRPINE,25,13 } },
    { "Indian Removal",SCENEDAY, { SPRPAPER,3,8,SPRSOLDIER,20,15 } },
    { "Slave Trade",SCENENIGHT, { SPRPAPER,4,10,SPRLANTERN,15,14 } },
    { "Slave Power",SCENEDAY, { SPRCAPITOL,9,12,SPRBOLT,1,5,SPRBOLT,26,5 } },
    { "Embargo",SCENERIVER, { SPRSTEAMBOAT,1,14,SPRSIGN,21,5 } },
    { "Raid",SCENENIGHT, { SPRHORSE,1,18,SPRHORSE,17,16,SPRFIRE,13,9 } },
    { "Federal Reserve",SCENEDAY, { SPRBANK,3,14,SPRCOINS,19,21 } },
    { "Income Tax",SCENEROAD, { SPRSUIT,4,15,SPRPAPER,15,13,SPRCOINS,23,21 } },
    { "Peace in Europe",SCENEDAY, { SPRFLAG,2,9,SPRSOLDIER,14,15,SPRHEART,24,7 } },
    { "Bleeding Kansas",SCENEDRY, { SPRMAN,2,15,SPRBOOM,10,5,SPRMAN,22,15 } },
    { "Border Fight",SCENEDAY, { SPRMAN,2,15,SPRSIGN,11,13,SPRMAN,22,15 } },
    { "Treaty",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "Compromise",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "settlement",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "Pact",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "Nebraska Act",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "Secession",SCENEDAY, { SPRFLAG,1,9,SPRCRACK,16,24,SPRCAPITOL,15,11 } },
    { "Peaceful Split",SCENEDAY, { SPRFLAG,1,9,SPRSUIT,14,15,SPRSUIT,23,15 } },
    { "vote",SCENEROAD, { SPRPAPER,3,8,SPRMAN,13,15,SPRWOMAN,22,15 } },
    { "Nitrogen Fertilizer",SCENEDAY, { SPRSHOP,2,19,SPRROWS,16,24 } },
    { "Peanut Butter",SCENEROOM, { SCENEGOOD+GOODPEANUTS,3,18,SCENEGOOD+GOODPEANUTS,19,18,SPRBOTTLE,13,10 } },
    { "War",SCENEDAY, { SPRSOLDIER,1,15,SPRSOLDIER,21,15,SPRBOOM,10,6 } },
    { "Purchase",SCENEROOM, { SPRPAPER,4,9,SPRSUIT,14,14,SPRMONEY,23,18 } },
    { "Election",SCENEDAY, { SPRCAPITOL,9,12,SPRFLAG,0,2 } },
    { "Gold",SCENEDRY, { SPRMAN,3,15,SPRCOINS,14,21 } },
    { "Tariff",SCENERIVER, { SPRSTEAMBOAT,8,14,SPRSIGN,1,3 } },
    { "Women Vote",SCENEROAD, { SPRWOMAN,2,15,SPRWOMAN,12,15,SPRPICKET,22,8 } },
    { "Prohibition",SCENEROOM, { SPRBOTTLE,5,12,SPRSIGN,15,10 } },
    { "Jury duty",SCENEROOM, { SPRMAN,2,15,SPRPAPER,13,9,SPRSUIT,22,14 } },
    { "The locked barn",SCENENIGHT, { SPRBARN,8,12,SPRLANTERN,2,18 } },
    { "Something in the corn",SCENENIGHT, { SPRROWS,2,24,SPRROWS,17,24,SPRDOG,9,14 } },
    { "A thing with a name",SCENEDAY, { SPRMAN,3,15,SPRCHEST,17,19 } },
    { "What people say",SCENEROOM, { SPRWOMAN,1,14,SPRMAN,12,14,SPRSUIT,22,14 } },
    { "On the fence",SCENEDAY, { SPRFENCE,2,20,SPRMAN,12,11 } },
    { "A club",SCENEROOM, { SPRMAN,1,14,SPRFLAG,11,5,SPRSUIT,22,14 } },
    { "The bell is gone",SCENENIGHT, { SPRCHURCH,2,6,SPRBELL,18,18,SPRBANDIT,23,15 } },
    { "The county seat",SCENEDAY, { SPRCAPITOL,2,12,SPRWAGON,19,18 } },
    { "The ball game",SCENEDAY, { SPRMAN,3,15,SPRPICKET,12,20,SPRSUIT,22,15 } },
    { "A town is dying",SCENEDUSTY, { SPRHOUSE,2,12,SPRSIGN,20,15 } },
    { "A road to the next",SCENEROAD, { SPRWAGON,3,16,SPRMAN,21,15 } },
    { "Fire in town",SCENENIGHT, { SPRHOUSE,1,11,SPRFIRE,4,6,SPRMAN,21,15 } },
    { "A shop went broke",SCENEDAY, { SPRSHOP,2,10,SPRMAN,21,15 } },
    { "Somebody from church",SCENEDAY, { SPRCHURCH,2,7,SPRSUIT,20,15 } },
    { "A song at the store",SCENEROOM, { SPRFIDDLE,4,14,SPRMAN,12,15,SPRWOMAN,22,15 } },
    { "A town holiday",SCENEDAY, { SPRFLAG,1,6,SPRMAN,9,15,SPRKID,18,18,SPRWOMAN,24,15 } },
    { "Behind the tavern",SCENENIGHT, { SPRMAN,5,15,SPRBOOM,13,10,SPRBANDIT,20,15 } },
    { "The empty town",SCENEDUSTY, { SPRHOUSE,2,12,SPRGHOST,20,13 } },
    { "Where it lives",SCENENIGHT, { SPRPINE,1,8,SPRMASK,12,12,SPRMAN,23,15 } },
    { "Down the river",SCENEDAY, { SPRFLATBOAT,3,16,SPRMAN,22,15 } },
    { "In the woods",SCENEDAY, { SPRPINE,1,8,SPRPINE,10,10,SPRMAN,22,15 } },
    { "On the road",SCENEROAD, { SPRWAGON,2,16,SPRHORSE,17,17 } },
    { "A town you don't know",SCENEDAY, { SPRSIGN,2,14,SPRSHOP,10,11,SPRWOMAN,25,15 } },
    { "You sat down in the",SCENEDRY, { SPRMAN,10,16,SPRCROW,2,18,SPRCROW,24,18 } },
    { "You had an idea",SCENENIGHT, { SPRBARN,2,10,SPRLANTERN,22,16 } },
    { "The newspaper came",SCENEROOM, { SPRPAPER,4,14,SPRSUIT,20,15 } },
    { "Somebody's still here",SCENENIGHT, { SPRHOUSE,2,12,SPRGHOST,19,13 } },
    { "Somebody has a plan",SCENENIGHT, { SPRBANDIT,3,15,SPRLANTERN,14,18,SPRMAN,22,15 } },
    { "A wagon full of",SCENEROAD, { SPRWAGON,2,16,SPRCROW,17,12,SPRMAN,23,15 } },
    { "The door under",SCENENIGHT, { SPRROCKS,3,18,SPRLANTERN,14,16,SPRMAN,21,15 } },
    { "Somebody's secret",SCENEDAY, { SPRHORSE,2,17,SPRMAN,20,15 } },
    { "The hissing jug",SCENEROOM, { SPRBOTTLE,13,12,SPRBOOM,12,3 } },
    { "A letter about gas",SCENEROOM, { SPRPAPER,4,9,SPRSUIT,18,14 } },
    { "The steel bottle",SCENENIGHT, { SPRBOTTLE,5,16,SPRMAN,17,15 } },
    { "The propane car",SCENEROAD, { SPRCAR,8,18,SPRBOTTLE,1,17 } },
    { "The oil company",SCENEDAY, { SPRSUIT,3,15,SPRCAR,14,18 } }
};
/* anything that isn't in the table is something Congress did */
const struct scene scene_other={ "",SCENEDAY, { SPRCAPITOL,9,13,SPRFLAG,0,3 } };
/* End comma spacing override */

unsigned int sprite_color(char dot) {
    switch (dot) {
        case 'K': { return COLRGB(34,30,40); }
        case 'W': { return COLRGB(240,240,236); }
        case 'G': { return COLRGB(168,168,176); }
        case 'g': { return COLRGB(98,98,108); }
        case 'R': { return COLRGB(200,48,44); }
        case 'r': { return COLRGB(206,110,116); }
        case 'P': { return COLRGB(244,160,164); }
        case 'O': { return COLRGB(240,136,36); }
        case 'Y': { return COLRGB(250,220,80); }
        case 'D': { return COLRGB(222,170,50); }
        case 'L': { return COLRGB(76,156,66); }
        case 'l': { return COLRGB(40,96,50); }
        case 'C': { return COLRGB(140,200,240); }
        case 'B': { return COLRGB(56,104,190); }
        case 'b': { return COLRGB(40,62,124); }
        case 'M': { return COLRGB(138,76,150); }
        case 'N': { return COLRGB(158,104,60); }
        case 'n': { return COLRGB(98,62,38); }
        case 'T': { return COLRGB(222,194,146); }
        case 'S': { return COLRGB(248,212,182); }
        case 'o': { return COLRGB(166,124,80); }
    }
    return BLACK;
}

/* the graphs give every good its own color, but in a picture a potato looks like a potato */
unsigned int good_paint(int good) {
    switch (good) {
        case GOODCORN: case GOODWHEAT: { return COLRGB(240,200,70); }
        case GOODPOTATOES: case GOODPEANUTS: { return COLRGB(186,136,84); }
        case GOODTOMATOES: { return COLRGB(206,50,42); }
        case GOODCOTTON: { return COLRGB(244,244,240); }
        case GOODPUMPKINS: { return COLRGB(232,120,30); }
        case GOODTOBACCO: { return COLRGB(76,136,60); }
        case GOODFISH: { return COLRGB(150,176,196); }
        case GOODTIMBER: case GOODFURNITURE: case GOODCIGARS: { return COLRGB(140,90,52); }
        case GOODCOAL: { return COLRGB(44,42,50); }
        case GOODCLOTHES: { return COLRGB(74,104,170); }
        case GOODBREAD: case GOODPIE: case GOODWHISKEY: { return COLRGB(206,146,70); }
    }
    return COLRGB(120,124,136);
}

void draw_sprite(int sprite,int x,int y,int scale) {
    int i,j;
    if (sprite>=SCENEGOOD) { draw_icon_as(sprite-SCENEGOOD,x,y,scale,0,good_paint(sprite-SCENEGOOD));return; }
    for (i=0;i<SPRITEROWS&&sprite_rows[sprite][i]!=NULL;i++) {
        for (j=0;sprite_rows[sprite][i][j]!='\0';j++) {
            if (sprite_rows[sprite][i][j]!='.') { gfx_rect_fill(x+j*scale,y+i*scale,scale,scale,sprite_color(sprite_rows[sprite][i][j])); }
        }
    }
}

/* the sky, the ground and whatever's falling. Everything stands on about row 20 to 27 */
void scene_back(int back,int x,int y,int scale) {
    const unsigned int skies[10]={ COLRGB(132,190,232),COLRGB(240,206,140),COLRGB(176,192,210),COLRGB(108,122,142),COLRGB(132,190,232),COLRGB(206,178,134),COLRGB(26,30,66),COLRGB(150,200,232),COLRGB(150,200,232),COLRGB(196,154,104) };
    const unsigned int grounds[10]={ COLRGB(92,168,76),COLRGB(190,146,86),COLRGB(236,240,246),COLRGB(82,120,66),COLRGB(48,104,176),COLRGB(142,102,66),COLRGB(36,62,48),COLRGB(178,148,104),COLRGB(140,160,90),COLRGB(140,102,64) };
    int n;
    gfx_rect_fill(x,y,SCENESIZE*scale,20*scale,skies[back]);
    gfx_rect_fill(x,y+20*scale,SCENESIZE*scale,12*scale,grounds[back]);
    if (back==SCENERAIN) { for (n=0;n<16;n++) { gfx_rect_fill(x+(n*7%31)*scale,y+(3+n*5%25)*scale,scale,2*scale,COLRGB(150,184,226)); } }
    if (back==SCENESNOW) { for (n=0;n<16;n++) { gfx_rect_fill(x+(n*7%31)*scale,y+(n*5%20)*scale,scale,scale,WHITE); } }
    if (back==SCENENIGHT) { gfx_rect_fill(x+25*scale,y+3*scale,4*scale,4*scale,COLRGB(236,232,200));for (n=0;n<9;n++) { gfx_rect_fill(x+(n*11%30)*scale,y+(n*5%14)*scale,scale,scale,WHITE); } }
    if (back==SCENERIVER) { for (n=0;n<9;n++) { gfx_rect_fill(x+(n*11%28)*scale,y+(22+n*4%10)*scale,3*scale,scale,COLRGB(120,170,226)); } }
    if (back==SCENERAILS) {
        for (n=0;n<8;n++) { gfx_rect_fill(x+(n*4+1)*scale,y+27*scale,2*scale,2*scale,COLRGB(98,62,38)); }
        gfx_rect_fill(x,y+27*scale,SCENESIZE*scale,scale,COLRGB(98,98,108));
    }
}

/* 1 if name has part in it */
int name_has(const char* name,const char* part) {
    int n;
    for (;*name;name++) {
        for (n=0;part[n]&&name[n]==part[n];n++) { }
        if (!part[n]) { return 1; }
    }
    return 0;
}

const struct scene* find_scene(const char* name) {
    int n;
    for (n=0;n<SCENECOUNT;n++) { if (name_has(name,scene_table[n].name)) { return &scene_table[n]; } }
    return &scene_other;
}

/* the picture for an event, SCENESIZE*scale dots wide and high. Things that go past the edge get their edge covered by whoever draws the frame */
void draw_scene(const char* name,int x,int y,int scale) {
    const struct scene *scene=find_scene(name);
    int n;
    scene_back(scene->back,x,y,scale);
    for (n=0;n<SCENETHINGS;n++) {
        if (scene->things[n*3]!=SPRNONE) { draw_sprite(scene->things[n*3],x+scene->things[n*3+1]*scale,y+scene->things[n*3+2]*scale,scale); }
    }
}

/* ═══ everything that can happen ════════════════════════════════════════ */

/* event choices can be long, so these buttons go most of the way across */
void event_buttons(const char** options,int option_count,int y) {
    int n;
    for (n=0;n<option_count;n++) { add_button(UILEFT,y+10+n*UIROW,SCREENW-2*UILEFT-120,UIBUTTONH,(char*)options[n],n+1,0,0); }
    ui_hint(ui_step==0?"Pick an answer and the harvest goes on. The tabs let you check your farm first.":"Pick an answer. The tabs let you check your farm first.");
}

void gui_event(const struct event_info* event,const char* text,const char** options,int option_count) {
    int n,text_bottom,top=UITOP;

    if (!gfx_ready()) { return; }
    ui_screen(event->name,event->color);
    if (ui_step==0) { event_brief();top=188; }

    /* the event's picture goes in the corner, where every event puts it */
    gfx_rect(SCREENW-UILEFT-100,top,100,100,event->color);
    if (event_speaker!=NULL) {
        /* they stand in the corner, and what they say comes out in a bubble */
        gfx_rect_fill(SCREENW-UILEFT-99,top+1,98,98,NAVY);
        portrait_stand(SCREENW-UILEFT-50,top+99,4,96,event_speaker,history_year,-1);
        n=8*(int)my_strlen(event_speech)+28;
        gfx_rect_fill(SCREENW-UILEFT-124-n,top+22,n,34,WHITE);
        gfx_rect_fill(SCREENW-UILEFT-126-n,top+26,n+4,26,WHITE);
        for (n=0;n<14;n++) { gfx_hline(SCREENW-UILEFT-122,SCREENW-UILEFT-108+n-4,top+50-n,WHITE); }
        gfx_draw_raw(SCREENW-UILEFT-138-8*(int)my_strlen(event_speech),top+35,event_speech,BLACK);
        text_bottom=gfx_draw_wrapped(UILEFT,top+72,76,text,WHITE);
        event_buttons(options,option_count,bigger(text_bottom,top+100));
        return;
    }
    if (!event_portrait(SCREENW-UILEFT-100,top)) {
        draw_scene(scene_now!=NULL?scene_now:event->name,SCREENW-UILEFT-98,top+2,3);
    }

    if (event_faces[0]!=NULL) {
        int x=SCREENW-UILEFT-100,two=event_faces[1]!=NULL;
        gfx_rect_fill(x,top+106,100,106,NAVY);gfx_rect(x,top+106,100,106,event->color);
        for (n=0;n<=two;n++) {
            portrait_stand(two?x+26+n*48:x+50,top+176,3,68,event_faces[n],history_year,-1);
            person_strip(two?x+26+n*48:x+50,top+178,1,two?46:96,event_faces[n],"",history_year);
            gfx_draw_raw(two?(n?x+96-8*(int)my_strlen(event_names[1]):x+4):x+50-4*(int)my_strlen(event_names[0]),top+189+n*11,event_names[n],n?CYAN:GOLD);
        }
    }
    /* the tab only fits so much of its name */
    text_bottom=top;
    if (scene_now!=NULL) { gfx_draw_string(UILEFT,top,event->name,event->color);text_bottom+=18; }
    if (event_before[0]) { text_bottom=gfx_draw_wrapped(UILEFT,text_bottom,76,event_before,GRAY)+10; }
    text_bottom=gfx_draw_wrapped(UILEFT,text_bottom,76,text,WHITE);
    event_buttons(options,option_count,bigger(text_bottom,top+100));
}

/* shows the event in the terminal and GUI. Returns which option they picked */
void remember_event_text(const char* text) {
    int i;
    char* d=history_at(history_count-1)->detail;
    for(i=0;i<399&&text[i];i++) { d[i]=text[i]=='\n'?' ':text[i]; }
    d[i]='\0';
}
/* About one thing a year stops you to ask something. turn_roll picks what kind gets to go first this year, and the other
kinds only get in now and then. Weddings, funerals, war and sick kids don't wait for anybody */
#define TURNTOWN 0
#define TURNTALE 1
#define TURNFAMILY 2
#define TURNFARM 3
int turn_events=0;      /* how many times something asked you this year */
int turn_kind=0;
int turn_open(int kind) { return watching||(!turn_events&&(kind==turn_kind||rand_range(1,100)<=20)); }

int show_event(const struct event_info* event,const char* text,const char** options,int option_count,int* ans) {
    char prompt[300];
    if (option_count>1) { outcome_show(ans); }
    options_prompt(prompt,options,option_count);

    say("\n*** ");say(event->name);say(" ***\n");
    if (event_before[0]) { say(event_before);say("\n"); }
    say(text);say("\n");
    if (option_count==1) {
        char *story=history_story;
        history_tell(text);
        history_story=NULL;history_add(GRAY,tr(event->name));history_story=story;
        remember_event_text(text);
        if (outcome.open) { return 1; } /* the outcome screen is about to say it */
    }
    /* news that only needs an OK waits for the Year Report, so it doesn't stop you every time */
    if (option_count==1&&year_news_add(event->name,event->color,text)) { return 1; }
    /* nobody's there to pick in a Just Watch game, so the farm passes on everything */
    if (watching) {
        say(prompt);say(tr(options[option_count-1]));say("\n");
        return option_count;
    }
    if (option_count>1) { turn_events++; }
    gui_event(event,text,options,option_count);
    wait_for_pick(prompt,option_count,ans);
    /* "Loan Offer: Take the loan" so the History has what you picked */
    if (option_count>1) {
        prompt[0]='\0';
        text_add(prompt,tr(event->name));text_add(prompt,": ");text_add(prompt,tr(options[*ans-1]));
        history_add(event->color,prompt);
        remember_event_text(text);
        outcome_start(event->name,tr(event->name),event->icon,event->color,tr(options[*ans-1]));
    }
    return *ans;
}

const char* option_ok[]={ "OK" };

/* most events just tell you what happened */
void tell_event(const struct event_info* event,const char* text,int* ans) {
    show_event(event,text,option_ok,1,ans);
}

/* ─── the events ────────────────────────────────────────────────── */
/* every event gets its row in the table and an empty text buffer to describe what happened */

/* money */

void event_bandits(struct game* game,const struct event_info* event,int* ans,char* text) {
    int lost=game->money*rand_range(10,30)/100;
    if (lost<10) { lost=10; }
    text_add(text,"Bandits rode through town and tried to rob your strongbox!");
    if (owns(game,ITEMGUARDDOG)) {
        text_add(text," Your Guard Dog chased them all the way to the next county.");
    } else {
        pay(game,text,lost);
    }
    tell_event(event,text,ans);
}

void event_pickpocket(struct game* game,const struct event_info* event,int* ans,char* text) {
    if (owns(game,ITEMGUARDDOG)) {
        text_add(text,"A pickpocket tried to get you at the general store. Your Guard Dog bit him on the behind.");
    } else {
        text_add(text,"A pickpocket got you at the general store.");
        pay(game,text,rand_range(5,20));
    }
    tell_event(event,text,ans);
}

void event_rich_uncle(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Your rich uncle from Boston passed away and left you some money. You didn't know you had a rich uncle.");
    get_paid(game,text,rand_range(50,150));
    tell_event(event,text,ans);
}

void event_buried_treasure(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"The plow on ");say_farm(text,farm);text_add(text," hit a chest full of old coins!");
    get_paid(game,text,rand_range(20,60));
    tell_event(event,text,ans);
}

void event_county_fair(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"The ");text_add(text,farm_crop(game,farm)->name);text_add(text," from ");say_farm(text,farm);
    text_add(text," won a blue ribbon at the county fair!");
    get_paid(game,text,25);
    tell_event(event,text,ans);
}

void event_tax_collector(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"The tax collector came by. It's $5 for every farm you own.");
    pay(game,text,5*count_farms(game->farms));
    tell_event(event,text,ans);
}

const char* option_loan[]={ "Take the loan","No thanks" };
void event_loan_offer(struct game* game,const struct event_info* event,int* ans,char* text) {
    /* the bank lends at the town's rate. Paying it back over 10 years, the interest comes to a bit over half of a
    year's interest on all of it every year */
    int rate=(guess_county!=NULL)?guess_county->bank.rate:60,amount=town_dollars(100),payment;
    payment=amount/10+(amount*rate*55+99999)/100000;
    text_add(text,"The bank offers you $");text_add_int(text,amount);text_add(text," right now at ");
    text_add_int(text,rate/10);text_add(text,".");text_add_int(text,rate%10);text_add(text,"% a year. You'd pay back $");
    text_add_int(text,payment);text_add(text," a year for 10 years.");
    if (show_event(event,text,option_loan,2,ans)==1) {
        game->money+=amount;
        game->effects=add_effect(game->effects,EFFECTLOAN,10,payment,ALLTARGETS,"Bank Loan");
    }
}

const char* option_snake_oil[]={ "Buy a bottle for $20","Run him out of town" };
void event_snake_oil(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"A man in a fancy hat is selling Miracle Tonic. He says one drop doubles any harvest.");
    if (show_event(event,text,option_snake_oil,2,ans)==1) {
        game->money-=20;
        text[0]='\0';
        switch (rand_range(1,labor.hired?3:2)) {
            case 1: {
                text_add(text,"You poured it on ");say_farm(text,farm);text_add(text,". It actually worked! It will make double this year.");
                game->effects=add_effect(game->effects,EFFECTHARVEST,1,200,farm->name,"Miracle Tonic");
                break;
            }
            case 2: { text_add(text,"It was swamp water. The man in the fancy hat is long gone.");break; }
            default: {
                text_add(text,"Your farm workers drank it instead. They all took the year off. Farms cost $5 more to run this year.");
                game->effects=add_effect(game->effects,EFFECTEXPENSES,1,5,ALLTARGETS,"Tonic Hangover");
                break;
            }
        }
        tell_event(event,text,ans);
    }
}

const char* option_cards[]={ "Bet $20","Go home" };
void event_card_game(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Some fellows at the saloon invite you to a game of cards.");
    if (show_event(event,text,option_cards,2,ans)==1) {
        text[0]='\0';
        if (rand_range(1,100)<=45) {
            text_add(text,"You won the pot!");
            get_paid(game,text,25);
        } else {
            game->money-=20;
            text_add(text,"You lost $20. The fellow with the mustache was definitely cheating.");
        }
        tell_event(event,text,ans);
    }
}

const char* option_fire[]={ "Rebuild the barn for $30","Let the farm sit this year" };
void event_barn_fire(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    if (owns(game,ITEMLIGHTNINGROD)) {
        text_add(text,"Lightning hit the barn on ");say_farm(text,farm);text_add(text,", but the Lightning Rod took it. The barn is fine. The weathervane is spinning.");
        tell_event(event,text,ans);
        return;
    }
    text_add(text,"The barn on ");say_farm(text,farm);text_add(text," burned down! You can't bring in a harvest without a barn.");
    if (show_event(event,text,option_fire,2,ans)==1) {
        game->money-=30;
    } else {
        game->effects=add_effect(game->effects,EFFECTDROUGHT,1,0,farm->name,"No Barn");
    }
}

void event_fence_dispute(struct game* game,const struct event_info* event,int* ans,char* text) {
    if (owns(game,ITEMBARBEDWIRE)) {
        text_add(text,"Your neighbor says your fence is 3 feet onto their land. They tried to move it and got stuck in the Barbed Wire. They dropped it.");
    } else {
        text_add(text,"Your neighbor says your fence is 3 feet onto their land. The judge agreed with them.");
        pay(game,text,25);
    }
    tell_event(event,text,ans);
}

const char* option_bake_sale[]={ "Donate $10","Pretend you didn't see the sign" };
void event_bake_sale(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct crop *crop=farm_crop(game,random_farm(game));
    text_add(text,"The church is having a bake sale. They'd love some help.");
    if (show_event(event,text,option_bake_sale,2,ans)==1) {
        game->money-=10;
        crop->taste+=2;
        text[0]='\0';
        text_add(text,"They made pies out of your ");text_add(text,crop->name);text_add(text,". Now the whole town wants more of it.");
        tell_event(event,text,ans);
    }
}

void event_meteorite(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"A meteorite crashed through the roof of your outhouse. A museum back east bought it.");
    get_paid(game,text,40);
    tell_event(event,text,ans);
}

const char* option_cow[]={ "Sell the cow for $15","Keep it for the manure" };
void event_lost_cow(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"A cow wandered onto ");say_farm(text,farm);text_add(text,". Nobody has come looking for it.");
    if (show_event(event,text,option_cow,2,ans)==1) {
        game->money+=15;
    } else {
        change_minerals(farm,1);
        text[0]='\0';
        text_add(text,"The cow did its business all over ");say_farm(text,farm);text_add(text,". Every mineral went up 10%.");
        tell_event(event,text,ans);
    }
}

void event_broken_plow(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Your neighbor borrowed your plow and gave it back in 3 pieces.");
    pay(game,text,10);
    tell_event(event,text,ans);
}

void event_scarecrow_contest(struct game* game,const struct event_info* event,int* ans,char* text) {
    if (owns(game,ITEMSCARECROW)) {
        text_add(text,"Your store-bought Scarecrow won the scarecrow contest by a mile. Two crows and a judge fainted.");
        get_paid(game,text,30);
    } else {
        text_add(text,"Your scarecrow won the scarecrow contest. It was so scary a crow fainted.");
        get_paid(game,text,10);
    }
    tell_event(event,text,ans);
}

void standing_add(int n);
void horses_add(int n);
/* the wagons by the creek. Each visit is one of these. Something with odds can also go the other way, and that isn't so bad either */
struct camp_pick { const char* label;int cost,odds;const char* good;int crops,town,mood,horse;const char* bad;int crops2,town2,mood2,horse2; };
struct camp_visit { const char* text;struct camp_pick pick[3]; };
#define CAMPVISITS 11
/* Begin comma spacing override so lots of rows fit on a line */
const struct camp_visit camp_table[CAMPVISITS]={
    { "They mend pots and kettles. Yours has leaked since the day you got it. An old man named Zindelo is looking at it and sighing.", {
        { "Let him mend it",1,100,"It doesn't leak anymore. He fixed the handle too, and gave you a look about the handle.",0,1,4,0,NULL,0,0,0,0 },
        { "Say it's supposed to leak",0,100,"He nodded, very politely. It leaked all the way home.",0,0,-2,0,NULL,0,0,0,0 },
        { "Go home",0,100,"You went home and put a bowl under your kettle.",0,0,0,0,NULL,0,0,0,0 } } },
    { "They have forty horses, and a man with a gold tooth says the gray one is the best in six counties. It's looking at you like it agrees.", {
        { "Buy the gray horse",4,65,"It really is the best horse you've ever had. People stop to look at it, and it knows.",0,1,4,1,"It's a wonderful horse. It only understands Romani, though, so now you're learning Romani.",0,0,7,1 },
        { "Ask how he picks a horse",0,100,"It took two hours, and it was all about knees. You plow better now, somehow.",1,0,3,0,NULL,0,0,0,0 },
        { "Go home",0,100,"The horse watched you leave. It looked sorry for you.",0,0,0,0,NULL,0,0,0,0 } } },
    { "There are three fiddles and a drum going down there every night, and the whole town is pretending it can't hear them.", {
        { "Go down and dance",0,100,"You danced till the sun came up. Your legs quit before the fiddles did.",-1,0,11,0,NULL,0,0,0,0 },
        { "Ask them to play in town",0,70,"Everybody came. The preacher got up to complain and ended up dancing.",0,6,6,0,"Half the town came, and the other half listened behind their curtains.",0,2,4,0 },
        { "Listen from the porch",0,100,"It's a good porch for it.",0,0,4,0,NULL,0,0,0,0 } } },
    { "The sheriff wants them gone by morning. He can't say what for. They've been here two days and fixed nine roofs.", {
        { "Stand up for them",0,55,"You asked him what law it was, and he looked for one till Thursday. They sent you a honey cake.",0,3,7,0,"He made them go anyway. In the morning there was a mended harness hanging on your gate.",1,-2,-2,0 },
        { "Let them camp on your farm",0,100,"When they left, your fence was fixed, your weeds were gone, and some people in town weren't talking to you.",3,-3,5,0,NULL,0,0,0,0 },
        { "Stay out of it",0,100,"They were gone by morning. It's very quiet at the creek now.",0,0,-4,0,NULL,0,0,0,0 } } },
    { "Somebody's getting married down there. People came in wagons from four states. You only walked by, and now you have a plate in your hand.", {
        { "Stay all three days",0,100,"You don't remember all of it, but you gave a speech, and you're somebody's godfather now.",-2,0,13,0,NULL,0,0,0,0 },
        { "Go home and come back with a pie",0,100,"It was gone in a minute, and they sent the dish back full of something better.",0,1,8,0,NULL,0,0,0,0 },
        { "Finish the plate and go home",0,100,"It was the best thing you've ever eaten, and you never found out what it was.",0,0,4,0,NULL,0,0,0,0 } } },
    { "An old woman reads palms by the fire. She already knows your name. It's painted on your wagon.", {
        { "Let her read your palm",1,50,"She says you'll live a long time and be late for all of it. You feel a lot better.",0,0,7,0,"She looked at your hand and told you to plant earlier. So you did.",3,0,2,0 },
        { "Ask how she does it",0,100,"\"People tell you what they want to hear,\" she says. \"Then you say it back slowly.\" You've used it twice already.",0,3,4,0,NULL,0,0,0,0 },
        { "Keep your hands in your pockets",0,100,"\"Cold hands,\" she said, as you walked away. They are, too.",0,0,-1,0,NULL,0,0,0,0 } } },
    { "They have a bear. It's wearing a better coat than you are, and it can dance.", {
        { "Dance with the bear",0,60,"You were good! The bear was better. The whole town clapped.",0,5,10,0,"The bear led.",0,2,6,0 },
        { "Give it an apple",0,100,"It took the apple, and then it took your hat, and then it gave you back the hat.",0,0,5,0,NULL,0,0,0,0 },
        { "Stand way back",0,100,"It waved at you anyway.",0,0,2,0,NULL,0,0,0,0 } } },
    { "They're selling baskets they make out of willow. Yours are all holes with a little basket around them.", {
        { "Buy some baskets",1,100,"You didn't drop half of the harvest on the way to the barn this year.",2,0,2,0,NULL,0,0,0,0 },
        { "Ask them to show you how",0,45,"Yours came out nearly round! They clapped, and meant it.",2,0,5,0,"You made something. The bear sleeps in it.",0,0,4,0 },
        { "Keep the ones you have",0,100,"You had to walk back for most of the potatoes.",-1,0,0,0,NULL,0,0,0,0 } } },
    { "A boy in town got lost, and people were already blaming the camp. Then two of the Gypsies brought him home on a pony, eating a sausage.", {
        { "Say thank you, loudly, in church",0,100,"There was a lot of looking at shoes. Then somebody else said it too.",0,3,5,0,NULL,0,0,0,0 },
        { "Say everybody owes them a sorry",0,45,"They did it! In a line! It took all afternoon, and there was soup.",0,6,8,0,"Nobody said a word to you for a month. You still said it, though.",0,-3,3,0 },
        { "Ask the boy about the sausage",0,100,"It had garlic in it. He wants to go back.",0,0,3,0,NULL,0,0,0,0 } } },
    { "It's the same wagons as the last time, and a small girl runs up. She remembers you by your hat. She'd like to know why it's still that hat.", {
        { "Trade hats with her",0,100,"Hers has a feather in it. It's too small, and you wear it everywhere.",0,1,8,0,NULL,0,0,0,0 },
        { "Bring them a sack of corn",0,100,"They sent back a ham, and wouldn't hear about it.",1,1,5,0,NULL,0,0,0,0 },
        { "Say it's a good hat",0,100,"\"It was,\" she said.",0,0,1,0,NULL,0,0,0,0 } } },
    { "One of their wagons has a broken wheel, and they can't go on until it's fixed. The wheelwright says he's busy. He's sitting down.", {
        { "Help them fix it",0,100,"You worked all day, and they gave you a colt that was born on the road.",-2,0,5,1,NULL,0,0,0,0 },
        { "Pay the wheelwright to get up",2,100,"He got up. They sang about you when they left. You hope it was nice.",0,2,6,0,NULL,0,0,0,0 },
        { "Say it's bad luck",0,100,"It was. They fixed it themselves by noon.",0,0,-2,0,NULL,0,0,0,0 } } }
};
/* End comma spacing override */
void event_gypsies(struct game* game,const struct event_info* event,int* ans,char* text) {
    const struct camp_visit *v=&camp_table[rand_range(0,CAMPVISITS-1)];
    const struct camp_pick *p;
    const char* options[3];
    char labels[3][90];
    int n,cost,good;
    text_add(text,"Gypsies are camped down by the creek, in painted wagons. ");text_add(text,v->text);
    for (n=0;n<3;n++) {
        labels[n][0]='\0';text_add(labels[n],v->pick[n].label);options[n]=labels[n];
        if (v->pick[n].cost) { text_add(labels[n],", $");text_add_int(labels[n],bigger(1,town_dollars(v->pick[n].cost))); }
    }
    p=&v->pick[show_event(event,text,options,3,ans)-1];text[0]='\0';
    cost=p->cost?bigger(1,town_dollars(p->cost)):0;
    if (cost>game->money) { text_add(text,"Your pockets were empty. They laughed, and gave you soup.");tell_event(event,text,ans);return; }
    if (cost) { game->money-=cost;town_pay(JOBSHOPKEEPERS,cost);book_add("The Gypsy camp",-cost); }
    good=rand_range(1,100)<=p->odds;
    text_add(text,good?p->good:p->bad);
    labor.bonus+=good?p->crops:p->crops2;standing_add(good?p->town:p->town2);horses_add(good?p->horse:p->horse2);
    life.self.mood=keep_between(life.self.mood+(good?p->mood:p->mood2),0,100);
    tell_event(event,text,ans);
}

const char* option_fortune[]={ "Pay her $5","No thanks" };
void event_fortune_teller(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct crop *crop_iter,*most=game->crops,*least=game->crops;
    text_add(text,"A fortune teller rolled into town. For $5 she'll tell you what your rivals are planting.");
    if (show_event(event,text,option_fortune,2,ans)==1) {
        game->money-=5;
        for (crop_iter=game->crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
            if (crop_iter->rival_farms*most->base_price/most->rival_farms>crop_iter->base_price) { most=crop_iter; }
            if (crop_iter->rival_farms<least->rival_farms) { least=crop_iter; }
        }
        text[0]='\0';
        text_add(text,"She looks into her crystal ball... \"I see lots and lots of ");text_add(text,most->name);
        text_add(text," in your future. And hardly any ");text_add(text,least->name);text_add(text,".\"");
        tell_event(event,text,ans);
    }
}

const char* option_stranger[]={ "Trade $30 for the beans","Walk away slowly" };
void event_mysterious_stranger(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"A mysterious stranger offers you a handful of magic beans for $30.");
    if (show_event(event,text,option_stranger,2,ans)==1) {
        game->money-=30;
        text[0]='\0';
        if (rand_range(1,4)==1) {
            text_add(text,"The beans grew a beanstalk up into the clouds. There was gold up there!");
            get_paid(game,text,200);
        } else {
            text_add(text,"They were just beans. You ate them.");
        }
        tell_event(event,text,ans);
    }
}

/* a run on the bank. It fails at the harvest, and everybody who had money in it loses part of it, you too */
void event_bank_panic(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"The Panic of ");text_add_int(text,game->year);
    if (reserve_on) {
        text_add(text,"! ");text_add(text,tr("Everybody lined up to get their money out of the bank, but the Federal Reserve lent it cash. Land is cheap for a couple of years."));
        game->effects=add_effect(game->effects,EFFECTLANDPRICE,2,-15,ALLTARGETS,"Bank Panic");
        tell_event(event,text,ans);
        return;
    }
    text_add(text,"! Everybody is lining up to get their money out of the bank. It won't last the year.");
    if (game->money>0) {
        text_add(text," You'll lose about a third of your savings.");
    } else {
        text_add(text," Good thing you didn't have any money in it.");
    }
    if (guess_county!=NULL) { guess_county->bank.panic=1; }
    panic_year=game->year;
    game->effects=add_effect(game->effects,EFFECTLANDPRICE,2,-15,ALLTARGETS,"Bank Panic");
    tell_event(event,text,ans);
}

/* weather and farms */

void event_drought(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"It hasn't rained on ");say_farm(text,farm);text_add(text," in months.");
    if (farm_has(farm,ITEMAQUEDUCT)) {
        text_add(text," Good thing the Aqueduct keeps the water coming.");
    } else if (effect_active(game->effects,EFFECTNOWATER,farm->name)) {
        text_add(text," It was dry already, so nobody noticed.");
    } else {
        text_add(text," It won't make anything for 2 years.");
        game->effects=add_effect(game->effects,EFFECTNOWATER,2,0,farm->name,"Drought");
    }
    tell_event(event,text,ans);
}

void event_flood(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"The river flooded ");say_farm(text,farm);text_add(text,". The crop washed away, but the flood left good silt behind. Every mineral went up 10%.");
    game->effects=add_effect(game->effects,EFFECTDROUGHT,1,0,farm->name,"Flood");
    change_minerals(farm,1);
    tell_event(event,text,ans);
}

void event_hailstorm(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Hail the size of eggs! Everybody's harvest is going to come in short this year.");
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,60,ALLTARGETS,"Hailstorm");
    game->effects=add_effect(game->effects,EFFECTWEATHER,1,70,ALLTARGETS,"Hailstorm");
    tell_event(event,text,ans);
}

void event_perfect_rain(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"It rained just the right amount on ");say_farm(text,farm);text_add(text,". It's going to make double this year!");
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,200,farm->name,"Perfect Rain");
    tell_event(event,text,ans);
}

void event_tornado(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"A tornado tore through ");say_farm(text,farm);text_add(text,". The crop is gone and so is the topsoil. Every mineral went down 10%.");
    if (farm_has(farm,ITEMWINDMILL)) {
        farm->upgrades&=~(1<<ITEMWINDMILL);
        text_add(text," The Windmill is spinning somewhere over the next county now.");
    }
    game->effects=add_effect(game->effects,EFFECTDROUGHT,1,0,farm->name,"Tornado");
    change_minerals(farm,-1);
    tell_event(event,text,ans);
}

void event_early_frost(struct game* game,const struct event_info* event,int* ans,char* text) {
    int crop_n=random_crop(game);
    text_add(text,"An early frost killed all the ");text_add(text,crop_at(game->crops,crop_n)->name);
    text_add(text," in the county before it could be picked.");
    game->effects=add_effect(game->effects,EFFECTBLIGHT,1,0,crop_n,"Early Frost");
    tell_event(event,text,ans);
}

void event_locusts(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"A cloud of locusts blocked out the sun! They ate half of every crop in the county.");
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,50,ALLTARGETS,"Locusts");
    game->effects=add_effect(game->effects,EFFECTWEATHER,1,50,ALLTARGETS,"Locusts");
    tell_event(event,text,ans);
}

void event_potato_blight(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct crop *crop_iter;
    int crop_n=0;
    for (crop_iter=game->crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        if (crop_iter->name[0]=='P'&&crop_iter->name[1]=='o') { break; }
        crop_n++;
    }
    if (crop_iter==NULL) { crop_n=random_crop(game); }
    text_add(text,"A blight is turning the ");text_add(text,crop_at(game->crops,crop_n)->name);
    text_add(text," into black mush. It's going to rot in the fields for 2 years.");
    game->effects=add_effect(game->effects,EFFECTBLIGHT,2,0,crop_n,"Blight");
    tell_event(event,text,ans);
}

void event_bugs(struct game* game,const struct event_info* event,int* ans,char* text) {
    int crop_n=random_crop(game);
    text_add(text,"Bugs are eating all the ");text_add(text,crop_at(game->crops,crop_n)->name);
    text_add(text," in the county! Nobody can plant it for the next 3 years.");
    if (game->items.owned[ITEMPESTICIDE]) { text_add(text," Except you. You have Pesticide."); }
    game->effects=add_effect(game->effects,EFFECTBUGS,3,0,crop_n,"Bugs");
    tell_event(event,text,ans);
}

void event_worn_out_soil(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"The soil on ");say_farm(text,farm);text_add(text," is all worn out. Every mineral went down 10%.");
    change_minerals(farm,-1);
    tell_event(event,text,ans);
}

void event_beaver_dam(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"Beavers built a dam next to ");say_farm(text,farm);text_add(text,". The pond made the soil rich. Every mineral went up 10%.");
    change_minerals(farm,1);
    tell_event(event,text,ans);
}

void event_no_summer(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"It snowed in June! A volcano on the other side of the world blocked out the sun. This is the Year Without a Summer.");
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,50,ALLTARGETS,"Year Without a Summer");
    game->effects=add_effect(game->effects,EFFECTWEATHER,1,55,ALLTARGETS,"Year Without a Summer");
    tell_event(event,text,ans);
}

void event_earthquake(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    int n,first=farm->minerals[0];
    for (n=0;n<MINERALCOUNT-1;n++) { farm->minerals[n]=farm->minerals[n+1]; }
    farm->minerals[MINERALCOUNT-1]=first;
    text_add(text,"A huge earthquake made the Mississippi River run backwards! The minerals on ");say_farm(text,farm);
    text_add(text," got all shuffled around.");
    tell_event(event,text,ans);
}

void event_pig_escape(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    if (owns(game,ITEMBARBEDWIRE)) {
        text_add(text,"Your pigs tried to break out, but the Barbed Wire held. They look very grumpy.");
        tell_event(event,text,ans);
        return;
    }
    text_add(text,"Your pigs broke out and ate half of the crop on ");say_farm(text,farm);text_add(text,". They look very happy.");
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,50,farm->name,"Pig Escape");
    tell_event(event,text,ans);
}

void event_crows(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    if (owns(game,ITEMSCARECROW)) {
        text_add(text,"A murder of crows flew over ");say_farm(text,farm);text_add(text,", took one look at your Scarecrow, and turned right around.");
        tell_event(event,text,ans);
        return;
    }
    text_add(text,"A murder of crows moved in on ");say_farm(text,farm);text_add(text,". The scarecrow is not helping.");
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,75,farm->name,"Crows");
    tell_event(event,text,ans);
}

/* land */

void event_land_boom(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"People back east are paying crazy money for land out here. Farms are worth $30 more for 3 years.");
    game->effects=add_effect(game->effects,EFFECTLANDPRICE,3,30,ALLTARGETS,"Land Boom");
    tell_event(event,text,ans);
}

void event_land_bust(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Nobody wants to buy land right now. Farms are worth $20 less for 3 years.");
    game->effects=add_effect(game->effects,EFFECTLANDPRICE,3,-20,ALLTARGETS,"Land Bust");
    tell_event(event,text,ans);
}

const char* option_oil[]={ "Sell the farm for $300","Keep farming it" };
void event_oil(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"Black goo is bubbling up out of ");say_farm(text,farm);
    text_add(text,"! A man from the oil company wants to buy the whole farm for $300.");
    if (show_event(event,text,option_oil,2,ans)==1) {
        remove_farm(game,farm);
        game->money+=300;
    } else {
        farm->has_oil=1;
        rush_item(&game->items,ITEMDERRICK,game->year);
    }
}

const char* option_oil_again[]={ "Sell the farm for $450","Still not selling" };
void event_oil_again(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=farm_with_oil(game);
    text_add(text,"The man from the oil company is back. He's wearing a bigger hat. He'll pay $450 for ");say_farm(text,farm);text_add(text," now.");
    if (show_event(event,text,option_oil_again,2,ans)==1) {
        remove_farm(game,farm);
        game->money+=450;
    }
}

const char* option_railroad[]={ "Sell the farm for $150","Tell them to go around" };
void event_railroad_right_of_way(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"The railroad wants to lay track right through ");say_farm(text,farm);text_add(text,". They'll pay $150 for it.");
    if (show_event(event,text,option_railroad,2,ans)==1) {
        remove_farm(game,farm);
        game->money+=150;
    }
}

void event_homestead_act(struct game* game,const struct event_info* event,int* ans,char* text) {
    const char* law=homestead_north?"Parliament passed the Dominion Lands Act. ":"Congress passed the Homestead Act. ";
    if (count_farms(game->farms)>=MAXFARMS) {
        text_add(text,law);text_add(text,"Your farm is already at its limit, so you sold the claim.");
        get_paid(game,text,50);
        tell_event(event,text,ans);
        return;
    }
    game->farms=add_farm(game->farms);
    text_add(text,law);text_add(text,"You got a free farm out west! Say hello to ");say_farm(text,game->farms);text_add(text,".");
    tell_event(event,text,ans);
}

const char* option_squatters[]={ "Pay the sheriff $20 to kick them out","Let them stay this year" };
void event_squatters(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    if (owns(game,ITEMBARBEDWIRE)) {
        text_add(text,"A family of squatters looked at the Barbed Wire around ");say_farm(text,farm);text_add(text," and kept on walking.");
        tell_event(event,text,ans);
        return;
    }
    text_add(text,"A family of squatters moved into ");say_farm(text,farm);text_add(text,". They're eating the crop.");
    if (show_event(event,text,option_squatters,2,ans)==1) {
        game->money-=20;
    } else {
        game->effects=add_effect(game->effects,EFFECTDROUGHT,1,0,farm->name,"Squatters");
    }
}

const char* option_neighbor[]={ "Buy their farm for $25","Wave goodbye" };
void event_neighbor_moving(struct game* game,const struct event_info* event,int* ans,char* text) {
    if (count_farms(game->farms)>=MAXFARMS) {
        text_add(text,"Your neighbors are moving west. With all your land to tend, you helped them pack and waved goodbye.");
        tell_event(event,text,ans);
        return;
    }
    text_add(text,"Your neighbors are moving out west in a hurry. They'll sell you their farm for $25.");
    if (show_event(event,text,option_neighbor,2,ans)==1) {
        game->money-=25;
        game->farms=add_farm(game->farms);
    }
}

void event_haunted_barn(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Kids are saying your barn is haunted. Nobody wants to buy land near you. Farms are worth $10 less for 2 years.");
    game->effects=add_effect(game->effects,EFFECTLANDPRICE,2,-10,ALLTARGETS,"Haunted Barn");
    tell_event(event,text,ans);
}

void event_surveyor(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"A surveyor says your property lines were drawn wrong. Fixing the paperwork isn't free.");
    pay(game,text,15);
    tell_event(event,text,ans);
}

/* new crops. Each one can only show up once and there's only room for so many */

struct crop* discover_crop(struct game* game,char* name,int mineral_add,int mineral_del,int base_price,unsigned int color) {
    struct crop *new_crop=(struct crop*)mem_alloc(sizeof(struct crop));
    struct crop *crop_iter=game->crops;
    set_crop(new_crop,name,mineral_add,mineral_del,base_price,color);
    new_crop->taste=5;      /* townsfolk aren't used to it yet */
    new_crop->rival_farms=2;
    new_crop->next_crop=NULL;
    while (crop_iter->next_crop!=NULL) { crop_iter=crop_iter->next_crop; }
    crop_iter->next_crop=new_crop;
    return new_crop;
}

void tell_new_crop(const struct event_info* event,int* ans,char* text,struct crop* new_crop) {
    text_add(text," You can plant ");text_add(text,new_crop->name);text_add(text," now. It sells for about $");text_add_int(text,new_crop->base_price);
    text_add(text,", adds ");text_add(text,mineral_names[new_crop->mineral_add]);
    text_add(text," and uses up ");text_add(text,mineral_names[new_crop->mineral_del]);text_add(text,".");
    tell_event(event,text,ans);
}

void event_new_wheat(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Settlers brought Wheat seeds from back east. The mill in town will grind it into flour.");
    tell_new_crop(event,ans,text,discover_crop(game,"Wheat",2,0,45,GOLD));
}

void event_new_tomatoes(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Everybody thought Tomatoes were poison until a man ate a whole basket of them on the courthouse steps and didn't die.");
    tell_new_crop(event,ans,text,discover_crop(game,"Tomatoes",4,1,50,MAGENTA));
}

void event_new_cotton(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"A cotton gin opened up in the next county over.");
    tell_new_crop(event,ans,text,discover_crop(game,"Cotton",1,0,60,WHITE));
}

void event_new_peanuts(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"A scientist figured out 300 things you can make out of Peanuts.");
    tell_new_crop(event,ans,text,discover_crop(game,"Peanuts",0,2,40,BROWN));
}

void event_new_pumpkins(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"A traveling salesman sold you giant Pumpkin seeds. The kids want to carve faces in them.");
    tell_new_crop(event,ans,text,discover_crop(game,"Pumpkins",3,4,35,ORANGE));
}

void event_new_tobacco(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct crop *crop;
    int n=0;
    for (crop=game->crops;crop!=NULL&&!same_text(crop->name,"Tobacco");crop=crop->next_crop) { n++; }
    if (crop==NULL) { return; }
    text_add(text,"Everybody in town wants cigars all of a sudden. Demand for Tobacco goes way up for 3 years.");
    crop->taste=smaller(crop->taste+2,14);
    game->effects=add_effect(game->effects,EFFECTDEMAND,3,150,n,"Cigar Craze");
    tell_event(event,text,ans);
}

/* the market */

void event_cheap_imports(struct game* game,const struct event_info* event,int* ans,char* text) {
    int crop_n=random_crop(game);
    text_add(text,"A ship full of ");text_add(text,crop_at(game->crops,crop_n)->name);
    text_add(text," came in from overseas. Nobody will pay a cent for it this year.");
    game->effects=add_effect(game->effects,EFFECTCRASH,1,0,crop_n,"Cheap Imports");
    tell_event(event,text,ans);
}

void event_army_contract(struct game* game,const struct event_info* event,int* ans,char* text) {
    int crop_n=random_crop(game);
    text_add(text,"The army is buying up ");text_add(text,crop_at(game->crops,crop_n)->name);
    text_add(text," for the fort. Demand is way up this year.");
    game->effects=add_effect(game->effects,EFFECTDEMAND,1,160,crop_n,"Army Contract");
    tell_event(event,text,ans);
}

void event_fad(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct crop *crop=crop_at(game->crops,random_crop(game));
    crop->taste+=4;
    text_add(text,"A doctor says ");text_add(text,crop->name);text_add(text," makes your hair shiny. Everybody wants it now.");
    tell_event(event,text,ans);
}

void event_health_scare(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct crop *crop=crop_at(game->crops,random_crop(game));
    crop->taste-=4;
    if (crop->taste<2) { crop->taste=2; }
    text_add(text,"A doctor says ");text_add(text,crop->name);text_add(text," gives you warts. Nobody wants it anymore.");
    tell_event(event,text,ans);
}

void event_railroad_arrives(struct game* game,const struct event_info* event,int* ans,char* text) {
    game->market->population+=game->market->population/5;
    game->market->rival_total+=5;
    text_add(text,"The railroad finally made it to town! New people are pouring in, and so are new farmers.");
    tell_event(event,text,ans);
}

void event_gold_rush(struct game* game,const struct event_info* event,int* ans,char* text) {
    game->market->population-=game->market->population*15/100;
    game->market->rival_total-=5;
    text_add(text,"Gold was found in California! Lots of people in town and a few rival farmers packed up and left to get rich.");
    tell_event(event,text,ans);
}

void event_immigrants(struct game* game,const struct event_info* event,int* ans,char* text) {
    game->market->population+=game->market->population/10;
    text_add(text,"A wagon train of new families settled in town. That's a lot more mouths to feed.");
    tell_event(event,text,ans);
}

void event_cholera(struct game* game,const struct event_info* event,int* ans,char* text) {
    game->market->population-=game->market->population/10;
    text_add(text,"Cholera went up and down the river this year, and every town on it lost people. Fewer of them buy crops now.");
    tell_event(event,text,ans);
}

void event_civil_war(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"The Civil War has started. The armies need food, so demand for everything is up for 4 years. But lots of farm workers left to fight, so farms cost $3 more to run.");
    game->effects=add_effect(game->effects,EFFECTDEMAND,4,130,ALLTARGETS,"Civil War");
    game->effects=add_effect(game->effects,EFFECTEXPENSES,4,3,ALLTARGETS,"Civil War");
    tell_event(event,text,ans);
}

void event_canal(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"The Erie Canal opened. Boats are bringing in crops from all over, so there will be more of everything for a long time.");
    game->effects=add_effect(game->effects,EFFECTRIVALS,40,115,ALLTARGETS,"Erie Canal");
    tell_event(event,text,ans);
}

void event_grange(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Farmers started a Grange. Now everybody buys seed and tools together, so farms cost $3 less to run for 10 years.");
    game->effects=add_effect(game->effects,EFFECTEXPENSES,10,-3,ALLTARGETS,"The Grange");
    tell_event(event,text,ans);
}

void event_strike(struct game* game,const struct event_info* event,int* ans,char* text) {
    if (!labor.hired) { return; }
    text_add(text,"Your farm workers went on strike. You gave them a raise, so farms cost $5 more to run for 2 years.");
    game->effects=add_effect(game->effects,EFFECTEXPENSES,2,5,ALLTARGETS,"Worker Raise");
    tell_event(event,text,ans);
}

void event_circus(struct game* game,const struct event_info* event,int* ans,char* text) {
    int crop_n=random_crop(game);
    text_add(text,"The circus is in town and the elephants are hungry. They want all the ");text_add(text,crop_at(game->crops,crop_n)->name);
    text_add(text," they can get.");
    game->effects=add_effect(game->effects,EFFECTDEMAND,1,150,crop_n,"Hungry Elephants");
    tell_event(event,text,ans);
}

void event_big_wedding(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"The mayor's daughter is getting married and the whole county is invited. Everybody needs more food this year.");
    game->effects=add_effect(game->effects,EFFECTDEMAND,1,120,ALLTARGETS,"Big Wedding");
    tell_event(event,text,ans);
}

/* things from the General Store */

void event_boll_weevils(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct crop *crop_iter;
    int crop_n=0;
    for (crop_iter=game->crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        if (same_text(crop_iter->name,"Cotton")) { break; }
        crop_n++;
    }
    if (crop_iter==NULL) { crop_n=random_crop(game); }
    text_add(text,"Boll Weevils moved into the county and they will not stop eating the ");text_add(text,crop_at(game->crops,crop_n)->name);
    text_add(text,". Nobody can plant it until somebody comes up with a Pesticide.");
    if (game->items.in_stock[ITEMPESTICIDE]) {
        text_add(text," The General Store has some. The rivals will all buy it in a few years.");
        game->effects=add_effect(game->effects,EFFECTBUGS,rand_range(4,8),0,crop_n,"Boll Weevils");
    } else {
        game->effects=add_effect(game->effects,EFFECTBUGS,EFFECTFOREVER,0,crop_n,"Boll Weevils");
        rush_item(&game->items,ITEMPESTICIDE,game->year);
    }
    tell_event(event,text,ans);
}

void event_dry_creek(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,"The creek next to ");say_farm(text,farm);text_add(text," dried up.");
    if (farm_has(farm,ITEMAQUEDUCT)) {
        text_add(text," Who cares? It has an Aqueduct.");
    } else if (effect_active(game->effects,EFFECTNOWATER,farm->name)) {
        text_add(text," It was dry already, so this time it's just the mud. You still need an Aqueduct.");
    } else {
        text_add(text," Nothing is going to grow there until you build it an Aqueduct.");
        game->effects=add_effect(game->effects,EFFECTNOWATER,EFFECTFOREVER,0,farm->name,"Dry Creek");
        rush_item(&game->items,ITEMAQUEDUCT,game->year);
    }
    tell_event(event,text,ans);
}

const char* option_salesman[]={ "Buy it","No thanks" };
void event_traveling_salesman(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=NULL,*farm_iter;
    int item=0,tries,price;
    for (tries=0;tries<20;tries++) {
        item=rand_range(0,ITEMCOUNT-1);
        if (game->items.in_stock[item]||!item_ready(game->crops,game->farms,item)) { continue; }
        if (!items_table[item].per_farm&&game->items.owned[item]) { continue; }
        if (items_table[item].per_farm&&farms_without(game->farms,item)==0) { continue; }
        break;
    }
    if (tries==20) {
        text_add(text,"A traveling salesman came by. All he had left was a used hat and a jar of buttons.");
        tell_event(event,text,ans);
        return;
    }
    if (items_table[item].per_farm) {
        for (farm_iter=game->farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
            if (!farm_has(farm_iter,item)&&(item!=ITEMDERRICK||farm_iter->has_oil)) { farm=farm_iter; }
        }
    }
    price=item_price(&game->items,item)*3/4;
    /* "an Aqueduct", "a Mule" */
    text_add(text,is_vowel(items_table[item].name[0])?"A traveling salesman has an ":"A traveling salesman has a ");text_add(text,items_table[item].name);text_add(text," in his wagon. ");
    text_add(text,items_table[item].about);
    text_add(text," He'll sell it for $");text_add_int(text,price);text_add(text,". The General Store doesn't have one.");
    if (farm!=NULL) { text_add(text," He'll set it up on ");say_farm(text,farm);text_add(text,"."); }
    if (show_event(event,text,option_salesman,2,ans)==1) {
        text[0]='\0';
        if (game->money<price) {
            text_add(text,"You turned out your pockets. He laughed and drove off.");
        } else {
            game->money-=price;
            game->effects=give_item(&game->items,farm,item,game->effects);
            game->items.made_by[item]=NOMAKER;game->items.made_grade[item]=GRADEREGULAR; /* who knows who made it */
            text_add(text,"You bought the ");text_add(text,items_table[item].name);text_add(text,". He was gone before you could ask for a receipt.");
        }
        tell_event(event,text,ans);
    }
}

const char* option_tractor[]={ "Pay the mechanic $40","Fix it yourself" };
void event_tractor_trouble(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"The Steam Tractor threw a rod and is making a noise like a dying goose.");
    if (show_event(event,text,option_tractor,2,ans)==1) {
        game->money-=40;
    } else {
        text[0]='\0';
        if (rand_range(0,1)) {
            text_add(text,"You fixed it with a hairpin and some bad words.");
        } else {
            text_add(text,"Now there are more parts on the ground than in the tractor. The mechanic had to come anyway.");
            pay(game,text,60);
        }
        tell_event(event,text,ans);
    }
}

void event_puppies(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Your Guard Dog had puppies! People in town lined up to buy them.");
    get_paid(game,text,rand_range(15,40));
    tell_event(event,text,ans);
}

void event_dust_explosion(struct game* game,const struct event_info* event,int* ans,char* text) {
    game->items.owned[ITEMSILO]=0;
    game->items.in_stock[ITEMSILO]=1;
    text_add(text,"It turns out grain dust explodes. Who knew? The Silo is gone. Everybody is fine except for their eyebrows. The General Store still has more Silos.");
    tell_event(event,text,ans);
}

void event_scarecrow_walks(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"People swear they saw your Scarecrow walking down Main Street at midnight. The crows are terrified. So is the mailman. Your farms will harvest 10% more this year.");
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,110,ALLTARGETS,"Terrified Crows");
    tell_event(event,text,ans);
}

void event_mule_kick(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"Your Mule kicked the barn door clean off its hinges. It looks proud of itself.");
    pay(game,text,10);
    tell_event(event,text,ans);
}

void event_fertilizer_shortage(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"The boat bringing in Nitrogen Fertilizer got stuck on a sandbar. You had to pay extra to get yours.");
    pay(game,text,15);
    tell_event(event,text,ans);
}

void event_almanac_wrong(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,"The Almanac said sunny skies all week. It rained frogs. The Almanac is usually right about the big stuff though.");
    tell_event(event,text,ans);
}

void event_centennial(struct game* game,const struct event_info* event,int* ans,char* text) {
    int n;
    for (n=0;n<ITEMCOUNT;n++) {
        if (items_table[n].first_year<=game->year&&n!=ITEMDERRICK) { rush_item(&game->items,n,game->year-1); }
    }
    text_add(text,"The Centennial Exposition in Philadelphia showed off every farm machine you can think of. The General Store ordered one of everything.");
    tell_event(event,text,ans);
}

void event_patent_fire(struct game* game,const struct event_info* event,int* ans,char* text) {
    int n;
    for (n=0;n<ITEMCOUNT;n++) {
        if (n==ITEMREAPER||n==ITEMTRACTOR) { continue; }
        if (!game->items.in_stock[n]&&game->items.arrive_year[n]!=0) { game->items.arrive_year[n]+=rand_range(3,8); }
    }
    text_add(text,"The Patent Office in Washington burned down. Inventors have to send in all of their drawings again, so new things are going to take longer to get here.");
    tell_event(event,text,ans);
}

/* the 1900s */

void event_flu(struct game* game,const struct event_info* event,int* ans,char* text) {
    game->market->population-=game->market->population*6/100;
    text_add(text,tr("A terrible flu is going around the whole world. The town lost a lot of people, and so many workers are sick that farms cost $3 more to run this year."));
    game->effects=add_effect(game->effects,EFFECTEXPENSES,1,3,ALLTARGETS,"The Flu");
    tell_event(event,text,ans);
}

const char* option_catalog[]={ "Order the seeds","Just look at the pictures" };
void event_catalog(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    int price=bigger(town_dollars(4),1);
    text_add(text,tr("A mail-order catalog from Chicago came. It's as thick as a Bible and has everything. There's a page of fancy seed for $"));
    text_add_int(text,price);text_add(text,".");
    if (show_event(event,text,option_catalog,2,ans)==1) {
        text[0]='\0';
        if (game->money<price) {
            text_add(text,tr("You can't afford them. You looked at the pictures of stoves all winter instead."));
        } else {
            text_add(text,tr("The seeds came on the mail wagon. You planted them on"));text_add(text," ");say_farm(text,farm);text_add(text,". ");
            text_add(text,tr("It will make 20% more this year."));
            pay(game,text,price);
            game->effects=add_effect(game->effects,EFFECTHARVEST,1,120,farm->name,"Catalog Seeds");
        }
        tell_event(event,text,ans);
    }
}

void event_party_line(struct game* game,const struct event_info* event,int* ans,char* text) {
    int crop_n=random_crop(game);
    text_add(text,tr("The telephone company strung a line out to the farm. Listening in on the party line, you heard that a big buyer wants"));
    text_add(text," ");text_add(text,tr(crop_at(game->crops,crop_n)->name));text_add(text,". ");
    text_add(text,tr("Demand for it is up this year."));
    game->effects=add_effect(game->effects,EFFECTDEMAND,1,125,crop_n,"Party Line");
    tell_event(event,text,ans);
}

void event_picture_show(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("The town opened a picture show. Everybody went to see a train come right at them on the screen, and half of them ducked."));
    pay(game,text,bigger(town_dollars(1),1));
    tell_event(event,text,ans);
}

void event_county_agent(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("The new county agent from the college showed you how to add lime and rotate your crops on"));text_add(text," ");
    say_farm(text,farm);text_add(text,". ");text_add(text,tr("Every mineral went up 10%."));
    change_minerals(farm,1);
    tell_event(event,text,ans);
}

void event_tractor_show(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("A man drove a tractor around the fairgrounds and plowed a whole field before lunch."));
    if (!game->items.in_stock[ITEMTRACTOR]) {
        text_add(text," ");text_add(text,tr("The General Store ordered one."));
        rush_item(&game->items,ITEMTRACTOR,game->year);
    } else {
        text_add(text," ");text_add(text,tr("The chickens looked worried."));
    }
    tell_event(event,text,ans);
}

void event_barnstormer(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("A pilot in a rickety airplane landed in your hay field. He's giving rides all summer and paying you to use it."));
    get_paid(game,text,bigger(town_dollars(3),1));
    tell_event(event,text,ans);
}

const char* option_bootleggers[]={ "Sell them the Corn","Call the sheriff" };
void event_bootleggers(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("Two men in shiny shoes want your Corn for their still in the woods. They pay cash, and a lot of it."));
    if (show_event(event,text,option_bootleggers,2,ans)==1) {
        text[0]='\0';
        if (rand_range(1,100)<=70) {
            text_add(text,tr("They loaded up the Corn and drove off fast."));
            get_paid(game,text,bigger(town_dollars(12),1));
        } else {
            text_add(text,tr("The sheriff was waiting at the end of the road. The fine was more than they paid you."));
            pay(game,text,bigger(town_dollars(10),1));
        }
    } else {
        text[0]='\0';
        text_add(text,tr("The sheriff busted the still and gave you a reward."));
        get_paid(game,text,bigger(town_dollars(2),1));
    }
    tell_event(event,text,ans);
}

void event_chautauqua(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("The Chautauqua tent came to town with a brass band, a famous speaker and a man who talked about dirt for three hours. You took notes for"));
    text_add(text," ");say_farm(text,farm);text_add(text,". ");text_add(text,tr("Every mineral went up 10%."));
    change_minerals(farm,1);
    pay(game,text,bigger(town_dollars(1),1));
    tell_event(event,text,ans);
}

void event_tourists(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("A family driving their motor car across the country camped in your field and left a pile of tin cans. They paid you for the trouble."));
    get_paid(game,text,bigger(town_dollars(1),1));
    tell_event(event,text,ans);
}

void event_radio(struct game* game,const struct event_info* event,int* ans,char* text) {
    int crop_n=random_crop(game);
    text_add(text,tr("Your neighbor built a radio out of wire and an oatmeal box. Every night a man far away reads what crops sell for. Tonight he said everybody wants"));
    text_add(text," ");text_add(text,tr(crop_at(game->crops,crop_n)->name));text_add(text,".");
    game->effects=add_effect(game->effects,EFFECTDEMAND,1,120,crop_n,"Radio");
    tell_event(event,text,ans);
}

void event_corn_show(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("You entered the county corn show and won a blue ribbon for the biggest ear. The judge measured it twice."));
    get_paid(game,text,bigger(town_dollars(2),1));
    tell_event(event,text,ans);
}

/* ─── the weather around the country ────────────────────────────── */

#define MINERALN 0
#define MINERALK 1
#define MINERALC 4

/* the year's weather comes in, and the newspaper has something to say about it */
void weather_year(struct game* game) {
    int was_enso=weather.enso,was_dust=weather.dust;
    weather_turn(game->year);
    if (weather.enso>=ENSOON&&was_enso<ENSOON) { add_early_news(tr("Fishermen in Peru say El Nino, the warm sea, is back. The South should get a wet year.")); }
    if (weather.enso<=-ENSOON&&was_enso>-ENSOON) { add_early_news(tr("Fishermen in Peru say the sea went cold. That means a dry year on the Plains.")); }
    if (weather.dust>0&&was_dust==0) { add_early_news(tr("Dust storms on the Plains! The plowed-up dirt is blowing away. Wheat is going up.")); }
    else if (weather.dust==0&&was_dust>0) { add_early_news(tr("The dust storms on the Plains stopped. Farmers out there are planting grass again.")); }
    else if (weather.plowed>0&&weather.rain[AREAPLAINS]<DROUGHTRAIN) { add_early_news(tr("A drought on the Plains. Wheat is going up back east.")); }
    else if (weather.plowed>0&&weather.rain[AREAPLAINS]>FLOODRAIN) { add_early_news(tr("A soaking wet year on the Plains. Wheat is cheap back east.")); }
}

/* after the harvest: dirt without enough C to hold it blows off or washes away */
void soil_weather(struct game* game) {
    if (weather_soil(game->farms)==0) { return; }
    if (home_flood()) { add_news(game->market,tr("The flood washed the nitrogen (N) out of your farms that were low on carbon (C)."),"",""); }
    else { add_news(game->market,tr("A dry wind blew minerals off your farms that were low on carbon (C)."),"",""); }
}

/* says what a farm got, like " Farm B's C went up 20%." */
void mineral_up(char* text,struct farm* farm,int mineral,int amount) {
    add_mineral(farm,mineral,amount);
    text_add(text," ");say_farm(text,farm);text_add(text,": ");text_add(text,mineral_names[mineral]);text_add(text," +");
    text_add_int(text,amount*10);text_add(text,"%.");
}

const char* option_rainmaker[]={ "Pay him","Run him off" };
void event_rainmaker(struct game* game,const struct event_info* event,int* ans,char* text) {
    int cost=bigger(town_dollars(4),1);
    text_add(text,tr("A man in a tall hat says he can make it rain by firing cannons at the clouds. He wants"));
    text_add(text," $");text_add_int(text,cost);text_add(text,".");
    if (show_event(event,text,option_rainmaker,2,ans)==1) {
        text[0]='\0';
        if (rand_range(1,100)<=30) {
            text_add(text,tr("Two days later it poured! He took the credit and left town before the next dry spell. Everybody's harvest is going to be better."));
            game->effects=add_effect(game->effects,EFFECTWEATHER,1,110,ALLTARGETS,"Rainmaker");
        } else {
            text_add(text,tr("He fired every cannon he had. Not a drop. He left in the night."));
        }
        pay(game,text,cost);
    } else {
        text[0]='\0';
        text_add(text,tr("He went to the next county. They say it rained there. Probably luck."));
    }
    tell_event(event,text,ans);
}

void event_black_blizzard(struct game* game,const struct event_info* event,int* ans,char* text) {
    if (home_area()==AREAPLAINS) {
        /* your farm is out on the Plains, so it's your own dirt blowing */
        text_add(text,tr("A black wall of dirt rolled over the county at noon and turned it dark as night. Plowed fields all around are blowing away. Everybody's harvest is going to come in way short."));
        game->effects=add_effect(game->effects,EFFECTWEATHER,1,75,ALLTARGETS,"Black Blizzard");
    } else {
        text_add(text,tr("A black wall of dirt from the Plains rolled over the county. It got in the milk, the beds and the crops. Everybody's harvest is going to come in short."));
        game->effects=add_effect(game->effects,EFFECTWEATHER,1,88,ALLTARGETS,"Black Blizzard");
    }
    tell_event(event,text,ans);
}

const char* option_dust_family[]={ "Feed them and give them work","Point them to town" };
void event_dust_family(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("A family's wagon broke down by your fence. Their farm out on the Plains blew away in the dust storms."));
    if (show_event(event,text,option_dust_family,2,ans)==1) {
        text[0]='\0';
        text_add(text,tr("The father knew all about keeping dirt from blowing away. He showed you on"));
        text_add(text," ");say_farm(text,farm);text_add(text,".");
        mineral_up(text,farm,MINERALC,2);
        pay(game,text,bigger(town_dollars(2),1));
    } else {
        text[0]='\0';
        text_add(text,tr("They said thanks and walked on toward town. Somebody will hire them cheap."));
    }
    tell_event(event,text,ans);
}

void event_grasshoppers(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("Grasshoppers from the dry Plains came through. They ate the crop on"));
    text_add(text," ");say_farm(text,farm);text_add(text," ");
    text_add(text,tr("and the handles off the pitchforks."));
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,60,farm->name,"Grasshoppers");
    tell_event(event,text,ans);
}

void event_dry_farming(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("A professor at the Grange hall talked about dry farming: plow deep, pack the dirt down and let a field rest every other year. You tried it on"));
    text_add(text," ");say_farm(text,farm);text_add(text,".");
    mineral_up(text,farm,MINERALC,1);
    pay(game,text,bigger(town_dollars(1),1));
    tell_event(event,text,ans);
}

const char* option_clover[]={ "Plant clover","Too much work" };
void event_clover(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("A man from the college says to plant clover after the harvest. The roots hold the dirt down in a dry year."));
    if (show_event(event,text,option_clover,2,ans)==1) {
        text[0]='\0';
        text_add(text,tr("The clover came up thick."));
        mineral_up(text,farm,MINERALC,2);
        mineral_up(text,farm,MINERALN,1);
        pay(game,text,bigger(town_dollars(1),1));
    } else {
        text[0]='\0';
        text_add(text,tr("He shook his head and wrote something in his little book."));
    }
    tell_event(event,text,ans);
}

void event_windbreak(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("You planted a row of cottonwoods to break the wind. In a dry year it'll keep the dirt where it is."));
    mineral_up(text,farm,MINERALC,1);
    pay(game,text,bigger(town_dollars(1),1));
    tell_event(event,text,ans);
}

void event_mud_season(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("The road to town is a river of mud. The wagon sank to the axles, and a man with two oxen charged you to pull it out."));
    pay(game,text,bigger(town_dollars(2),1));
    tell_event(event,text,ans);
}

void event_late_planting(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    say_farm(text,farm);text_add(text," ");
    text_add(text,tr("was too wet to plow until June. The crop got in late and it's going to come in short."));
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,80,farm->name,"Late Planting");
    tell_event(event,text,ans);
}

void event_warm_fall(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("A long warm fall let everybody get the whole harvest in before the frost."));
    game->effects=add_effect(game->effects,EFFECTWEATHER,1,105,ALLTARGETS,"Long Warm Fall");
    tell_event(event,text,ans);
}

void event_weather_bureau(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("The new Weather Bureau put flags on the post office: white for fair, blue for rain and a black one for a cold wave. You plan your plowing around them now."));
    game->effects=add_effect(game->effects,EFFECTWEATHER,1,103,ALLTARGETS,"Weather Bureau");
    tell_event(event,text,ans);
}

void event_dust_snow(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("The snow came down brown this winter. Old Hiram says it's the Plains blowing away. Some of it landed on"));
    text_add(text," ");say_farm(text,farm);text_add(text,".");
    mineral_up(text,farm,MINERALK,1);
    tell_event(event,text,ans);
}

void event_heat_wave(struct game* game,const struct event_info* event,int* ans,char* text) {
    struct farm *farm=random_farm(game);
    text_add(text,tr("A heat wave! It was so hot the chickens laid hard-boiled eggs. The crop wilted on"));
    text_add(text," ");say_farm(text,farm);text_add(text,".");
    game->effects=add_effect(game->effects,EFFECTHARVEST,1,75,farm->name,"Heat Wave");
    tell_event(event,text,ans);
}

void event_pray_rain(struct game* game,const struct event_info* event,int* ans,char* text) {
    text_add(text,tr("The whole town met at the church to pray for rain."));
    text_add(text," ");
    if (rand_range(1,100)<=40) {
        text_add(text,tr("It rained on the way home. Everybody got soaked and nobody minded."));
        game->effects=add_effect(game->effects,EFFECTWEATHER,1,105,ALLTARGETS,"Praying for Rain");
    } else {
        text_add(text,tr("It didn't rain, but the pie was good."));
    }
    tell_event(event,text,ans);
}

/* ─── the table ─────────────────────────────────────────────────── */

const struct event_info events[EVENTCOUNT]={
    /* Begin comma spacing override so the columns of the table line up */
    /* name                     icon color   weight first last once needs */
    /* money */
    { "Bandits",                '!',RED,    25,1800,LASTYEAR,0,NEEDMONEY,   event_bandits },
    { "Pickpocket",             '!',RED,    15,1800,LASTYEAR,0,NEEDNOTHING, event_pickpocket },
    { "Rich Uncle",             '$',GREEN,  10,1800,LASTYEAR,0,NEEDNOTHING, event_rich_uncle },
    { "Buried Treasure",        '$',GOLD,   10,1800,LASTYEAR,0,NEEDNOTHING, event_buried_treasure },
    { "County Fair",            '*',YELLOW, 15,1800,LASTYEAR,0,NEEDNOTHING, event_county_fair },
    { "Tax Collector",          '$',RED,    20,1800,LASTYEAR,0,NEEDNOTHING, event_tax_collector },
    { "Loan Offer",             '?',YELLOW, 12,1800,LASTYEAR,0,NEEDNOTHING, event_loan_offer },
    { "Snake Oil",              '?',MAGENTA,12,1800,LASTYEAR,0,NEEDNOTHING, event_snake_oil },
    { "Gypsy Camp",             '?',ORANGE, 14,1800,LASTYEAR,0,NEEDNOTHING, event_gypsies },
    { "Card Game",              '?',CYAN,   12,1800,LASTYEAR,0,NEEDMONEY,   event_card_game },
    { "Barn Fire",              '!',ORANGE, 12,1800,LASTYEAR,0,NEEDNOTHING, event_barn_fire },
    { "Fence Dispute",          '!',RED,    10,1800,LASTYEAR,0,NEEDNOTHING, event_fence_dispute },
    { "Bake Sale",              '?',GREEN,  10,1800,LASTYEAR,0,NEEDNOTHING, event_bake_sale },
    { "Meteorite",              '*',CYAN,    4,1800,LASTYEAR,0,NEEDNOTHING, event_meteorite },
    { "Lost Cow",               '?',WHITE,  10,1800,LASTYEAR,0,NEEDNOTHING, event_lost_cow },
    { "Broken Plow",            '!',RED,    10,1800,LASTYEAR,0,NEEDNOTHING, event_broken_plow },
    { "Scarecrow Contest",      '*',YELLOW,  8,1800,LASTYEAR,0,NEEDNOTHING, event_scarecrow_contest },
    { "Fortune Teller",         '?',MAGENTA, 8,1800,LASTYEAR,0,NEEDNOTHING, event_fortune_teller },
    { "Mysterious Stranger",    '?',MAGENTA, 6,1800,LASTYEAR,0,NEEDNOTHING, event_mysterious_stranger },
    { "Bank Panic",             '$',RED,     0,1819,1819,0,NEEDNOTHING, event_bank_panic },
    { "Bank Panic",             '$',RED,     0,1837,1837,0,NEEDNOTHING, event_bank_panic },
    { "Bank Panic",             '$',RED,     0,1857,1857,0,NEEDNOTHING, event_bank_panic },
    { "Bank Panic",             '$',RED,     0,1873,1873,0,NEEDNOTHING, event_bank_panic },
    { "Bank Panic",             '$',RED,     0,1893,1893,0,NEEDNOTHING, event_bank_panic },
    /* weather and farms */
    { "Drought",                '~',YELLOW, 40,1800,LASTYEAR,0,NEEDDRYYEAR, event_drought },
    { "Flood",                  '~',BLUE,   30,1800,LASTYEAR,0,NEEDWETYEAR, event_flood },
    { "Hailstorm",              '*',WHITE,  10,1800,LASTYEAR,0,NEEDNOTHING, event_hailstorm },
    { "Perfect Rain",           '~',CYAN,   20,1800,LASTYEAR,0,NEEDFAIRYEAR,event_perfect_rain },
    { "Tornado",                '@',WHITE,   7,1800,LASTYEAR,0,NEEDNOTHING, event_tornado },
    { "Early Frost",            '*',CYAN,   10,1800,LASTYEAR,0,NEEDNOTHING, event_early_frost },
    { "Locusts",                '!',GREEN,   6,1800,LASTYEAR,0,NEEDNOTHING, event_locusts },
    { "Locusts",                '!',GREEN,   0,1874,1875,0,NEEDNOTHING, event_locusts },
    { "Potato Blight",          '!',BROWN,   0,1845,1846,1,NEEDNOTHING, event_potato_blight },
    { "Bugs",                   '!',GREEN,  10,1800,LASTYEAR,0,NEEDNOTHING, event_bugs },
    { "Worn Out Soil",          '!',BROWN,  10,1800,LASTYEAR,0,NEEDNOTHING, event_worn_out_soil },
    { "Beaver Dam",             '*',BLUE,    8,1800,LASTYEAR,0,NEEDNOTHING, event_beaver_dam },
    { "Year Without Summer",    '*',WHITE,   0,1816,1816,1,NEEDNOTHING, event_no_summer },
    { "Earthquake",             '!',MAGENTA, 0,1811,1812,1,NEEDNOTHING, event_earthquake },
    { "Pig Escape",             '!',MAGENTA,12,1800,LASTYEAR,0,NEEDNOTHING, event_pig_escape },
    { "Crows",                  '!',GRAY,   10,1800,LASTYEAR,0,NEEDNOTHING, event_crows },
    /* land */
    { "Land Boom",              '$',GREEN,   8,1800,LASTYEAR,0,NEEDNOTHING, event_land_boom },
    { "Land Bust",              '$',RED,     8,1800,LASTYEAR,0,NEEDNOTHING, event_land_bust },
    { "Oil!",                   '?',MAGENTA,10,1859,LASTYEAR,0,NEEDTWOFARMS,event_oil },
    { "The Oil Man Is Back",    '$',MAGENTA, 6,1860,LASTYEAR,0,NEEDOILFARM, event_oil_again },
    { "Railroad Survey",        '?',WHITE,   8,1830,LASTYEAR,0,NEEDRAILROAD,event_railroad_right_of_way },
    { "Homestead Act",          '*',GREEN,   0,1862,1885,1,NEEDHOMESTEAD,event_homestead_act },
    { "Squatters",              '?',RED,    10,1800,LASTYEAR,0,NEEDNOTHING, event_squatters },
    { "Neighbors Moving West",  '?',GREEN,  10,1800,LASTYEAR,0,NEEDNOTHING, event_neighbor_moving },
    { "Haunted Barn",           '!',MAGENTA, 5,1800,LASTYEAR,0,NEEDNOTHING, event_haunted_barn },
    { "Surveyor",               '$',RED,     6,1800,LASTYEAR,0,NEEDNOTHING, event_surveyor },
    /* new crops */
    { "New Crop: Wheat",        '*',GOLD,    6,1800,LASTYEAR,1,NEEDCROPROOM,event_new_wheat },
    { "New Crop: Tomatoes",     '*',MAGENTA, 8,1820,LASTYEAR,1,NEEDCROPROOM,event_new_tomatoes },
    { "New Crop: Cotton",       '*',WHITE,   5,1800,LASTYEAR,1,NEEDCROPROOM,event_new_cotton },
    { "New Crop: Peanuts",      '*',BROWN,   8,1880,LASTYEAR,1,NEEDCROPROOM,event_new_peanuts },
    { "New Crop: Pumpkins",     '*',ORANGE,  5,1800,LASTYEAR,1,NEEDCROPROOM,event_new_pumpkins },
    { "Cigar Craze",            '*',OLIVE,   5,1800,LASTYEAR,1,0,event_new_tobacco },
    /* the market */
    { "Cheap Imports",          '$',RED,    10,1800,LASTYEAR,0,NEEDNOTHING, event_cheap_imports },
    { "Army Contract",          '$',GREEN,  10,1800,LASTYEAR,0,NEEDNOTHING, event_army_contract },
    { "Fad",                    '*',MAGENTA,10,1800,LASTYEAR,0,NEEDNOTHING, event_fad },
    { "Health Scare",           '!',RED,    10,1800,LASTYEAR,0,NEEDNOTHING, event_health_scare },
    { "Railroad Comes to Town", '@',WHITE,  15,1830,1860,1,NEEDPOLITICS, event_railroad_arrives },
    { "Gold Rush",              '$',GOLD,    0,1849,1849,1,NEEDNOTHING, event_gold_rush },
    { "Wagon Train",            '*',GREEN,  10,1800,LASTYEAR,0,NEEDNOTHING, event_immigrants },
    { "Cholera",                '!',GREEN,   0,1832,1832,0,NEEDNOTHING, event_cholera },
    { "Cholera",                '!',GREEN,   0,1849,1849,0,NEEDNOTHING, event_cholera },
    { "Cholera",                '!',GREEN,   0,1866,1866,0,NEEDNOTHING, event_cholera },
    { "Civil War",              '!',RED,     0,1861,1861,1,NEEDPOLITICS, event_civil_war },
    { "Erie Canal",             '~',BLUE,    0,1825,1825,1,NEEDPOLITICS, event_canal },
    { "The Grange",             '*',GREEN,   0,1867,1867,1,NEEDNOTHING, event_grange },
    { "Workers Strike",      '!',RED,     8,1800,LASTYEAR,0,NEEDPOLITICS, event_strike },
    { "Circus",                 '*',MAGENTA, 6,1800,LASTYEAR,0,NEEDNOTHING, event_circus },
    { "Big Wedding",            '*',YELLOW,  8,1800,LASTYEAR,0,NEEDNOTHING, event_big_wedding },
    /* things from the General Store */
    { "Boll Weevils",           '!',RED,     5,1800,LASTYEAR,1,NEEDNOTHING, event_boll_weevils },
    { "Dry Creek",              '~',YELLOW,  6,1800,LASTYEAR,0,NEEDNOTHING, event_dry_creek },
    { "Traveling Salesman",     '$',CYAN,   12,1800,LASTYEAR,0,NEEDNOTHING, event_traveling_salesman },
    { "Tractor Trouble",        '!',ORANGE,  8,1868,LASTYEAR,0,NEEDITEM+ITEMTRACTOR,     event_tractor_trouble },
    { "Puppies!",               '*',BROWN,   6,1800,LASTYEAR,0,NEEDITEM+ITEMGUARDDOG,    event_puppies },
    { "Grain Dust Explosion",   '!',ORANGE,  2,1873,LASTYEAR,0,NEEDITEM+ITEMSILO,        event_dust_explosion },
    { "The Scarecrow Walks",    '?',ORANGE,  3,1800,LASTYEAR,0,NEEDITEM+ITEMSCARECROW,   event_scarecrow_walks },
    { "Mule Kick",              '!',BROWN,   6,1800,LASTYEAR,0,NEEDITEM+ITEMMULE,        event_mule_kick },
    { "Fertilizer Shortage",    '$',RED,     6,1840,LASTYEAR,0,NEEDITEM+ITEMNITROGEN,    event_fertilizer_shortage },
    { "The Almanac Was Wrong",  '?',YELLOW,  4,1800,LASTYEAR,0,NEEDITEM+ITEMALMANAC,     event_almanac_wrong },
    { "Centennial Exposition",  '*',GOLD,    0,1876,1876,1,NEEDNOTHING, event_centennial },
    { "Patent Office Fire",     '!',ORANGE,  0,1836,1836,1,NEEDNOTHING, event_patent_fire },
    /* the 1900s */
    { "Bank Panic",             '$',RED,     0,1907,1907,0,NEEDNOTHING, event_bank_panic },
    { "The Flu",                '!',GREEN,   0,1918,1918,1,NEEDNOTHING, event_flu },
    { "Mail-Order Catalog",     '$',CYAN,   10,1897,LASTYEAR,0,NEEDNOTHING, event_catalog },
    { "Party Line",             '?',YELLOW,  8,1900,LASTYEAR,0,NEEDNOTHING, event_party_line },
    { "Picture Show",           '*',MAGENTA, 8,1905,LASTYEAR,0,NEEDNOTHING, event_picture_show },
    { "County Agent",           '*',GREEN,   8,1914,LASTYEAR,0,NEEDNOTHING, event_county_agent },
    { "Tractor Show",           '*',ORANGE,  6,1905,LASTYEAR,0,NEEDNOTHING, event_tractor_show },
    { "Barnstormer",            '*',CYAN,    6,1910,LASTYEAR,0,NEEDNOTHING, event_barnstormer },
    { "Bootleggers",            '$',MAGENTA,12,1910,LASTYEAR,0,NEEDDRY,     event_bootleggers },
    { "Chautauqua",             '*',YELLOW,  8,1900,LASTYEAR,0,NEEDNOTHING, event_chautauqua },
    { "Tin Can Tourists",       '*',GRAY,    6,1915,LASTYEAR,0,NEEDNOTHING, event_tourists },
    { "Radio",                  '?',CYAN,    6,1920,LASTYEAR,0,NEEDNOTHING, event_radio },
    { "Corn Show",              '*',GOLD,    6,1900,LASTYEAR,0,NEEDNOTHING, event_corn_show },
    /* the weather around the country */
    { "Rainmaker",              '~',CYAN,    8,1870,LASTYEAR,0,NEEDDRYYEAR, event_rainmaker },
    { "Black Blizzard",         '#',GRAY,   40,1800,LASTYEAR,0,NEEDDUST,    event_black_blizzard },
    { "Dust Storm Family",      '@',ORANGE, 25,1800,LASTYEAR,0,NEEDDUST,    event_dust_family },
    { "Grasshoppers",           '!',GREEN,  10,1800,LASTYEAR,0,NEEDDRYPLAINS,event_grasshoppers },
    { "Dry Farming",            '*',YELLOW,  6,1880,LASTYEAR,0,NEEDDRYPLAINS,event_dry_farming },
    { "Clover",                 '*',GREEN,   6,1890,LASTYEAR,0,NEEDNOTHING, event_clover },
    { "Windbreak",              '^',GREEN,   5,1860,LASTYEAR,0,NEEDNOTHING, event_windbreak },
    { "Mud Season",             '~',OLIVE,   8,1800,LASTYEAR,0,NEEDWETYEAR, event_mud_season },
    { "Late Planting",          '~',BLUE,    8,1800,LASTYEAR,0,NEEDWETYEAR, event_late_planting },
    { "Long Warm Fall",         '*',ORANGE,  6,1800,LASTYEAR,0,NEEDFAIRYEAR,event_warm_fall },
    { "Weather Bureau",         '~',CYAN,    0,1890,1893,1,NEEDNOTHING,     event_weather_bureau },
    { "Dust on the Snow",       '#',GRAY,   10,1800,LASTYEAR,0,NEEDDUST,    event_dust_snow },
    { "Heat Wave",              '*',RED,     8,1800,LASTYEAR,0,NEEDDRYYEAR, event_heat_wave },
    { "Praying for Rain",       '+',WHITE,   5,1800,LASTYEAR,0,NEEDDRYYEAR, event_pray_rain }
    /* End comma spacing override */
};

int event_possible(struct game* game,int event_n) {
    const struct event_info *event=&events[event_n];
    if (game->year<event->first_year||game->year>event->last_year) { return 0; }
    if (event->once&&game->event_counts[event_n]>0) { return 0; }
    switch (event->needs) {
        case NEEDTWOFARMS: { return game->farms->next_farm!=NULL; }
        case NEEDCROPROOM: { return count_crops(game->crops)<MAXCROPS; }
        case NEEDMONEY: { return game->money>0; }
        case NEEDOILFARM: { return farm_with_oil(game)!=NULL&&game->farms->next_farm!=NULL; }
        case NEEDPOLITICS: { return 0; }
        case NEEDHOMESTEAD: { return homestead_ok; }
        case NEEDRAILROAD: { return railroad_building(game->year)&&game->farms->next_farm!=NULL; }
        case NEEDDRY: { return dry_pct<100; }
        case NEEDDRYYEAR: { return weather.rain[home_area()]<92; }
        case NEEDWETYEAR: { return weather.rain[home_area()]>108; }
        case NEEDFAIRYEAR: { return weather.rain[home_area()]>=92&&weather.rain[home_area()]<=112; }
        case NEEDDUST: { return weather.dust>0; }
        case NEEDDRYPLAINS: { return weather.plowed>0&&weather.rain[AREAPLAINS]<85; }
        default: { break; }
    }
    if (event->needs>=NEEDITEM) { return owns(game,event->needs-NEEDITEM); }
    return 1;
}

void run_event(struct game* game,int event_n,int* ans) {
    char text[EVENTTEXTLEN];
    text[0]='\0';
    game->event_counts[event_n]++;
    events[event_n].happen(game,&events[event_n],ans,text);
    book_rest(events[event_n].name);
    outcome_show(ans);
    gui_basic_utils(game->money,game->year);
}

/* picks a random event, where events with a bigger weight are more likely */
int pick_event(struct game* game) {
    int event_n,weight_sum=0,roll;
    for (event_n=0;event_n<EVENTCOUNT;event_n++) {
        if (event_possible(game,event_n)) { weight_sum+=events[event_n].weight; }
    }
    if (weight_sum==0) { return -1; }
    roll=rand_range(1,weight_sum);
    for (event_n=0;event_n<EVENTCOUNT;event_n++) {
        if (!event_possible(game,event_n)) { continue; }
        roll-=events[event_n].weight;
        if (roll<=0) { return event_n; }
    }
    return -1;
}

void yearly_events(struct game* game,int* ans) {
    int event_n,count;

    /* history happens on schedule, most of the time */
    for (event_n=0;event_n<EVENTCOUNT;event_n++) {
        if (events[event_n].weight==0&&event_possible(game,event_n)&&(events[event_n].icon!='?'||!turn_events)&&rand_range(1,100)<=75) { run_event(game,event_n,ans); }
    }

    /* then 0, 1, or 2 random things */
    count=(rand_range(1,100)<=65)?1:0;
    if (count==1&&rand_range(1,100)<=25) { count=2; }
    while (count-->0) {
        event_n=pick_event(game);
        if (event_n>=0&&(events[event_n].icon!='?'||turn_open(TURNFARM))) { run_event(game,event_n,ans); }
    }
}

#endif
