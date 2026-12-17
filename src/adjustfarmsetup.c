#ifndef ADJUSTFARMSETUP
#define ADJUSTFARMSETUP

extern unsigned long get_rand(void);
extern void read_text(char* buf,int size);
extern int print_int(int num);
extern int print_char(char* c);
extern int text_to_int(char* buf,int* out);
extern int has_newline(char *buf,int size);
extern void log_bytes(const char* buf,int size);

#include "gfx.c"
#include "initfarmsetup.c"
#include "economy.c"
#include "makers.c"
#include "workers.c"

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

int farm_growth_effects(struct farm* farms,struct crop* crops,struct effect* effects,struct items* items) {
    int i,money_increase,profit,soil,ruined,shipped_of[MAXCROPS];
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
        profit=farm_profit(items,effects,farm_iter,crop_iter);
        ships_before=0;
        ruined=effect_active(effects,EFFECTDROUGHT,farm_iter->name)||effect_active(effects,EFFECTNOWATER,farm_iter->name)||effect_active(effects,EFFECTBLIGHT,farm_iter->current_crop);
        if (ruined) { profit=0; }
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

/* about what the crop would make on this farm next year. Every farm you put on a crop makes it sell for less */
int crop_estimate(struct items* items,struct effect* effects,struct farm* farms,struct farm* farm,struct crop* crop,int crop_n) {
    int profit,price_now=crop->price;
    crop->price=next_price(crop,planted_before(farms,farm,crop_n)+1);
    ships_before=planted_before(farms,farm,crop_n);
    profit=farm_profit(items,effects,farm,crop);
    ships_before=0;
    crop->price=price_now;
    return profit;
}

/* what Plant for Me picks: whatever should make the most on this farm. It stays away from using up the last of a
mineral when there's something else that pays. Returns the crop's spot in the list, or FARMRESTING */
int best_crop(struct items* items,struct effect* effects,struct farm* farms,struct farm* farm,struct crop* crops) {
    int n,score,best=FARMRESTING,best_score=0;
    for (n=0;crops!=NULL;crops=crops->next_crop,n++) {
        if (!can_plant(items,effects,farm,crops,n)) { continue; }
        score=crop_estimate(items,effects,farms,farm,crops,n)+1;
        if (farm->minerals[crops->mineral_del]<=1) { score/=2; }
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

    if (!gfx_present()||view==NULL) { return; }
    ui_screen("What to Plant",YELLOW);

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
    gfx_draw_string(column+235,PLANTTOP-14,"Rivals",WHITE);
    row_h=(UIHINTY-8-PLANTTOP)/(count_crops(crops)+(planting?2:0));
    if (row_h>UIROW) { row_h=UIROW; }
    button_h=row_h-8;
    best=best_crop(items,effects,farms,view,crops);
    for (crop_iter=crops,n=0;crop_iter!=NULL;crop_iter=crop_iter->next_crop,n++) {
        y=PLANTTOP+n*row_h;
        if (planting) { add_button(UILEFT,y,UIBUTTONW,button_h,crop_iter->name,n+1,0,0); } else { gfx_draw_string(UILEFT+10,y+10,crop_iter->name,crop_iter->color); }
        if (!can_plant(items,effects,view,crop_iter,n)) {
            gfx_draw_string(column,y+10,(view->minerals[crop_iter->mineral_del]==0)?"No minerals":"Bugs",RED);
        } else {
            int_to_str(crop_estimate(items,effects,farms,view,crop_iter,n),num_buf);
            gfx_draw_raw(gfx_draw_raw(column,y+10,"$",(n==best)?GREEN:WHITE),y+10,num_buf,(n==best)?GREEN:WHITE);
            if (n==best) { gfx_draw_string(column+48,y+10,"best",GREEN); }
        }
        gfx_draw_raw(gfx_draw_char(column+115,y+10,'^',WHITE),y+10,mineral_names[crop_iter->mineral_add],mineral_colors[crop_iter->mineral_add]);
        gfx_draw_raw(gfx_draw_char(column+175,y+10,'v',WHITE),y+10,mineral_names[crop_iter->mineral_del],mineral_colors[crop_iter->mineral_del]);
        int_to_str(crop_iter->rival_farms,num_buf);gfx_draw_raw(column+235,y+10,num_buf,crop_iter->color);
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
    gfx_draw_wrapped(600,PLANTTOP+166,21,"Crops grow better when there's lots of what they use up.",GRAY);

    if (planting&&farms->next_farm!=NULL) { ui_hint("The farm letters show your other farms. Clicking one just looks, it doesn't change who's planting."); }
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
            say("$");print_int(crop_estimate(items,effects,farms,farm,crops,n));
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
            if ((int)(my_strlen(line)+my_strlen(part))>HISTORYLEN-4) { history_add(WHITE,line);copy_string(line,"   ");parts=0; }
            text_add(line,(parts>0)?", ":" ");text_add(line,part);
            parts++;
        }
        if (crop_iter==NULL) { break; }
        crop_iter=crop_iter->next_crop;crop_n++;
    }
    history_add(WHITE,line);
}

/* Plant for Me: the best crop on this farm and every one after it */
void plant_the_rest(struct farm* farms,struct farm* farm_iter,struct crop* crops,struct effect* effects,struct items* items) {
    struct crop *crop_iter;
    int n;
    say("Planted for you");say(": ");
    for (;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
        farm_iter->current_crop=best_crop(items,effects,farms,farm_iter,crops);
        print_char(&farm_iter->name);say(" ");
        if (farm_iter->current_crop==FARMRESTING) {
            say("Rest");
        } else {
            for (crop_iter=crops,n=0;n<farm_iter->current_crop;n++) { crop_iter=crop_iter->next_crop; }
            say(crop_iter->name);
        }
        say((farm_iter->next_farm!=NULL)?", ":"\n");
    }
}

void prompt_new_crops(struct farm* farms,struct crop* crops,int* ans,struct effect* effects,struct items* items,int show_tips) {
    struct farm *farm_iter=farms;
    int i,rest_id=count_crops(crops)+1,auto_id=count_crops(crops)+2;
    char base_prompt[200];

    struct crop* crop_iter=crops;

    if (show_tips) {
        say("Crop ID ");print_int(rest_id);say(" lets a farm rest. It makes nothing, but its 2 lowest minerals go up 10%.\n");
        say("Crops grow better when there's lots of what they use up.\n");
    }
    while (farm_iter!=NULL) {
        ui_planting=farm_iter;
        /* "What crop to grow on farm A (Crop ID): " */
        base_prompt[0]='\0';
        text_add(base_prompt,tr("What crop to grow on farm"));text_add(base_prompt," ");text_add_char(base_prompt,farm_iter->name);
        text_add(base_prompt," (");text_add(base_prompt,tr("Crop ID"));text_add(base_prompt,"): ");
        print_plant_options(farms,farm_iter,crops,effects,items);
        say(base_prompt);

        gui_plant(farms,crops,effects,items,farm_iter->name,farm_iter->name);
        *ans=0;

        while (*ans==0) {
            ui_wait(ans);

            crop_iter=crops;
            if (*ans<0) { /* GUI Selection to look at other farm info, but no action */
                free_buttons();
                gui_plant(farms,crops,effects,items,farm_iter->name,-*ans);
                *ans=0;
                continue;
            }
            if (*ans==rest_id||*ans==auto_id) { break; }
            for (i=1;i<*ans;i++) {
                crop_iter=crop_iter->next_crop;
                if (crop_iter==NULL) {
                    feedback_update("Num greater than crop count, not valid.\n");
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
                feedback_update("Not enough minerals to grow crop.\n");
                *ans=0;
                say(base_prompt);
                continue;
            }
        }
        free_buttons();
        if (*ans==auto_id) {
            plant_the_rest(farms,farm_iter,crops,effects,items);
            ui_planting=NULL;
            history_planting(farms,crops,1);
            return;
        }
        farm_iter->current_crop=(*ans==rest_id)?FARMRESTING:*ans-1;
        farm_iter=farm_iter->next_farm;
    }
    ui_planting=NULL;
    history_planting(farms,crops,0);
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

/* every farm needs hands, at about $10 a farm, plus $1 a farm for every other farm you have. Big farms need foremen
and bookkeepers. Returns what all of them cost together with a full crew. workers.c has the details */
int farm_upkeep(struct effect* effects,int farm_count) {
    return full_crew_cost(effects,farm_count,history_year);
}

/* the wages of the crew you hired this year, the foremen, your kids, and loans and coal */
int expenses_effects(struct farm* farms,struct effect* effects,struct crop* crops,struct items* items) {
    struct effect *effect_iter=effects;
    int overhead=farm_overhead(effects,count_farms(farms)),wages=wage_bill(labor.hired),cost_acc,family=family_cost();
    cost_acc=bigger(overhead+wages,0);
    if (overhead>0) {
        year_cost_add("Wages",wages);
        year_cost_add("Farm upkeep",overhead);
    } else {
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
    int price=town_dollars(40+10*farm_count)+effect_total(effects,EFFECTLANDPRICE,ALLTARGETS);
    return (price<10)?10:price;
}

/* ─── town ──────────────────────────────────────────────────────── */

#define TOWNOPTIONS 10
const char* town_labels[TOWNOPTIONS]={ "Continue","Buy Farm","Sell Farm","General Store","Save Game","Quit to Menu","Bank","Nation","Workers","Shipping" };
char town_note[100]=""; /* what just happened, like "Bought Farm B". It shows once */

/* "Farm price: $80 ($50 + Land Boom $30)". The part in () only shows when something is changing land prices */
void farm_price_text(char* text,struct effect* effects,int farm_count) {
    int changes=0;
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

/* "Buy Farm (-$80)" */
void money_label(char* text,const char* label,const char* sign,int money) {
    text[0]='\0';
    text_add(text,tr(label));text_add(text," (");text_add(text,sign);text_add(text,"$");text_add_int(text,money);text_add(text,")");
}

void gui_town(struct farm* farms,struct effect* effects,int price,int sell_price) {
    char buy_text[60],sell_text[60],price_text[160],sell_note[80],farm_text[40];
    struct farm *farm_iter;
    struct harvest_row *row;
    int x=UILEFT,y;

    if (!gfx_present()) { return; }
    ui_screen("Town",YELLOW);

    money_label(buy_text,"Buy Farm","-",price);
    money_label(sell_text,"Sell Farm","+",sell_price);
    farm_price_text(price_text,effects,count_farms(farms));
    sell_note[0]='\0';
    if (farms->next_farm!=NULL) { text_add(sell_note,tr("Sells your newest farm"));text_add(sell_note,", ");text_add(sell_note,tr("Farm"));text_add(sell_note," ");text_add_char(sell_note,farms->name); }

    ui_button(UITOP,0,town_labels[0],"Go pick what every farm plants next year",0);
    ui_button(UITOP,1,buy_text,price_text,0);
    ui_button(UITOP,2,sell_text,sell_note,0);
    ui_button(UITOP,3,town_labels[3],"Tools, fertilizer, buildings and more",0);
    ui_button(UITOP,4,town_labels[4],"Copy this year's autosave into a save slot",0);
    ui_button(UITOP,5,town_labels[5],"The autosave keeps the start of this year",0);
    ui_button(UITOP,6,town_labels[6],"Interest rates, inflation and where the town's money went",0);
    ui_button(UITOP,7,town_labels[7],"The map, the wars, slavery and taxes",0);
    ui_button(UITOP,8,town_labels[8],"Wages, your crew and your kids",0);
    ui_button(UITOP,9,town_labels[9],"Rivers, canals, railroads and your team",0);

    y=UITOP+TOWNOPTIONS*UIROW+12;
    if (town_note[0]!='\0') { gfx_draw_string(UILEFT,y,town_note,GREEN);town_note[0]='\0'; }
    y+=20;

    /* every farm and what it made this year. Farms bought since the harvest haven't grown anything yet */
    gfx_draw_string(UILEFT,y,"Your farms",WHITE);y+=16;
    for (farm_iter=farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
        farm_text[0]='\0';text_add_char(farm_text,farm_iter->name);text_add(farm_text," ");
        row=year_harvest_for(&this_year,farm_iter->name);
        if (row==NULL) {
            text_add(farm_text,tr("New"));
            gfx_draw_raw(x,y,farm_text,GREEN);
        } else if (row->crop==NULL) {
            text_add(farm_text,tr("Resting"));
            gfx_draw_raw(x,y,farm_text,GRAY);
        } else {
            text_add(farm_text,row->crop->name);text_add(farm_text," $");text_add_int(farm_text,row->money);
            gfx_draw_raw(x,y,farm_text,row->crop->color);
        }
        x+=185;
        if (x>SCREENW-185) { x=UILEFT;y+=12; }
    }
    /* with lots of farms the list runs down to where the tip goes, and the Buy Farm button already says what one costs */
    if (((x==UILEFT)?y:y+12)<=UIHINTY-2) { ui_hint("Every farm you own makes the next one cost $10 more."); }
}

/* Returns what they picked: 1 is Continue, 2 and 3 bought or sold a farm, 4 is the General Store, 5 is Save Game, 6 is Quit to Menu */
int purchase_items(struct farm** farms,int* money,int* ans,struct effect** effects,struct crop* crops,int show_tips) {
    struct farm *sold_farm;
    int price=farm_price(*effects,count_farms(*farms)),sell_price=farm_price(*effects,count_farms(*farms)-1);
    char base_prompt[300],price_text[160];

    /* "1-Continue, 2-Buy Farm(-$50), 3-Sell Farm(+$40), ..." with every option translated on its own */
    base_prompt[0]='\0';
    text_add(base_prompt,"1-");text_add(base_prompt,tr(town_labels[0]));
    text_add(base_prompt,", 2-");text_add(base_prompt,tr(town_labels[1]));text_add(base_prompt,"(-$");text_add_int(base_prompt,price);
    text_add(base_prompt,"), 3-");text_add(base_prompt,tr(town_labels[2]));text_add(base_prompt,"(+$");text_add_int(base_prompt,sell_price);
    text_add(base_prompt,"), 4-");text_add(base_prompt,tr(town_labels[3]));text_add(base_prompt,", 5-");text_add(base_prompt,tr(town_labels[4]));
    text_add(base_prompt,", 6-");text_add(base_prompt,tr(town_labels[5]));
    text_add(base_prompt,", 7-");text_add(base_prompt,tr(town_labels[6]));
    text_add(base_prompt,", 8-");text_add(base_prompt,tr(town_labels[7]));
    text_add(base_prompt,", 9-");text_add(base_prompt,tr(town_labels[8]));
    text_add(base_prompt,", 10-");text_add(base_prompt,tr(town_labels[9]));text_add(base_prompt,". ");text_add(base_prompt,tr("What do"));text_add(base_prompt,": ");

    say("\n=== ");say("Town");say(" ===\n");
    farm_price_text(price_text,*effects,count_farms(*farms));
    print_text(price_text);say("\n");
    if (show_tips) { say("Every farm you own makes the next one cost $10 more.\n"); }
    say("Money: $");print_int(*money);say("\n");

    gui_town(*farms,*effects,price,sell_price);
    say(base_prompt);
    *ans=0;

    while (*ans==0) {
        ui_wait(ans);

        switch (*ans) {
            case 0: { break; } /* no answer given yet. Keep looping */
            case 1: { break; }
            case 4: { break; }
            case 5: { break; }
            case 6: { break; }
            case 7: { break; }
            case 8: { break; }
            case 9: { break; }
            case 10: { break; }
            case 2: {
                if(*money<price) {
                    feedback_update("Do not have enough money.\n");
                    *ans=0;
                    say(base_prompt);
                    continue;
                }
                if (count_farms(*farms)>=MAXFARMS) {
                    feedback_update("You already have 26 farms. There aren't any letters left.\n");
                    *ans=0;
                    say(base_prompt);
                    continue;
                }
                *farms=add_farm(*farms);
                *money-=price;
                town_pay(JOBRICHFOLKS,price); /* the rich people who owned the land */
                say("Farm Purchased -$");print_int(price);say("\n");
                say("Money after purchase: ");print_int(*money);say("\n");
                town_note[0]='\0';text_add(town_note,tr("Bought"));text_add(town_note," ");text_add(town_note,tr("Farm"));text_add(town_note," ");text_add_char(town_note,(*farms)->name);
                text_add(town_note," $");text_add_int(town_note,price);
                history_add(GREEN,town_note);
                break;
            }
            case 3: {
                if((*farms)->next_farm==NULL) {
                    feedback_update("You only have one farm, there are no excess to sell.\n");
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
                feedback_update("Num too large.\n");
                *ans=0;
                say(base_prompt);
                continue;
            }
        }
    }
    free_buttons();
    ui_farms=count_farms(*farms);
    return *ans;
}

#endif
