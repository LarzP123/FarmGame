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
#include "items.c"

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
    int i,money_increase,profit,soil;
    struct farm *farm_iter=farms;
    struct crop *crop_iter;

    money_increase=0;
    while(farm_iter!=NULL) {
        if (farm_has(farm_iter,ITEMDERRICK)) {
            say("Farm ");print_char(&farm_iter->name);say("'s Oil Derrick pumped $");print_int(DERRICKOIL);say("\n");
            money_increase+=DERRICKOIL;
        }
        if (farm_iter->current_crop==FARMRESTING) {
            rest_farm(farm_iter);
            feed_soil(items,farm_iter);
            farm_iter=farm_iter->next_farm;
            continue;
        }
        crop_iter=crops;
        for(i=0;i<farm_iter->current_crop;i++) {
            crop_iter=crop_iter->next_crop;
        }
        soil=soil_percent(farm_iter,crop_iter);
        profit=farm_profit(items,effects,farm_iter,crop_iter);
        if (effect_active(effects,EFFECTDROUGHT,farm_iter->name)||effect_active(effects,EFFECTNOWATER,farm_iter->name)||effect_active(effects,EFFECTBLIGHT,farm_iter->current_crop)) { profit=0; }
        say("Farm ");print_char(&farm_iter->name);
        say(" profits from ");say(crop_iter->name);say(" $");
        print_int(profit);
        if (profit!=crop_iter->price) { say(" (market price $");print_int(crop_iter->price);say(")"); }
        if (soil>100) { say(" Rich soil +");print_int(soil-100);say("%"); }
        if (soil<100) { say(" Tired soil -");print_int(100-soil);say("%"); }
        say("\n");
        money_increase+=profit;
        add_mineral(farm_iter,crop_iter->mineral_add,1);
        add_mineral(farm_iter,crop_iter->mineral_del,-1);
        feed_soil(items,farm_iter);
        farm_iter=farm_iter->next_farm;
    }
    return money_increase;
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

void prompt_new_crops(struct farm* farms,struct crop* crops,int* ans,struct effect* effects,struct items* items) {
    void *prompt_thread,*button_thread;
    struct farm *farm_iter=farms;
    int i,rest_id=count_crops(crops)+1;
    char base_prompt[200];

    struct crop* crop_iter=crops;

    say("Crop ID ");print_int(rest_id);say(" lets a farm rest. It makes nothing, but its 2 lowest minerals go up 10%.\n");
    say("Crops grow better when there's lots of what they use up.\n");
    while (farm_iter!=NULL) {
        /* "What crop to grow on farm A (Crop ID): " */
        base_prompt[0]='\0';
        text_add(base_prompt,tr("What crop to grow on farm"));text_add(base_prompt," ");text_add_char(base_prompt,farm_iter->name);
        text_add(base_prompt," (");text_add(base_prompt,tr("Crop ID"));text_add(base_prompt,"): ");
        say(base_prompt);

        gui_farm_minerals(farms,crops,farm_iter->name,farm_iter->name);
        *ans=0;

        while (*ans==0) {
            while (*ans==0) {
                gfx_present();
                button_detect(ans); /* skip mineral check if crop was invalid */
            }

            crop_iter=crops;
            if (*ans<0) { /* GUI Selection to look at other farm info, but no action */
                gui_farm_minerals(farms,crops,farm_iter->name,-*ans);
                *ans=0;
                continue;
            }
            if (*ans==rest_id) { break; }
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
        farm_iter->current_crop=(*ans==rest_id)?FARMRESTING:*ans-1;
        farm_iter=farm_iter->next_farm;
        free_buttons();
    }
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
            say("  ");print_int(farm_iter->minerals[mineral_n]);say("0%  ");
        }
        farm_iter=farm_iter->next_farm;
        say("\n");
    }
}

int expenses_effects(struct farm* farms,struct effect* effects,struct crop* crops,struct items* items) {
    struct farm *farm_iter=farms;struct effect *effect_iter=effects;
    /* every farm costs $10 to run, plus $1 for every other farm you have. Big farms need foremen and bookkeepers */
    int cost_acc=0,farm_cost=10+(count_farms(farms)-1)+effect_total(effects,EFFECTEXPENSES,ALLTARGETS);
    char effect_text[200];
    if (farm_cost<0) { farm_cost=0; }
    while (farm_iter!=NULL) {
        say("Farm ");print_char(&farm_iter->name);say(" expenses: $");print_int(farm_cost);say("\n");
        cost_acc+=farm_cost;
        farm_iter=farm_iter->next_farm;
    }
    while (effect_iter!=NULL) {
        switch (effect_iter->category) {
            case EFFECTLOAN: {
                effect_description(effect_text,effect_iter,crops);
                say(effect_text);say("\n");
                cost_acc+=effect_iter->magnitude;
                break;
            }
            default: { break; }
        }
        effect_iter=effect_iter->next_effect;
    }
    if (items->owned[ITEMTRACTOR]) {
        say("Coal for the Steam Tractor: $");print_int(TRACTORCOAL);say("\n");
        cost_acc+=TRACTORCOAL;
    }
    return cost_acc;
}

/* what the next farm costs. Every farm you own makes the next one $10 more, since folks know you can pay.
Selling one gets you what it would cost to buy it back */
int farm_price(struct effect* effects,int farm_count) {
    int price=40+10*farm_count+effect_total(effects,EFFECTLANDPRICE,ALLTARGETS);
    return (price<10)?10:price;
}

/* Returns what they picked. 4 means they want to go to the General Store, 5 is Save Game, and 6 is Quit to Menu */
int purchase_items(struct farm** farms,int* money,int* ans,struct effect** effects,struct crop* crops) {
    void *prompt_thread,*button_thread;
    struct farm *sold_farm;struct effect *effect_iter=*effects;
    int price=farm_price(*effects,count_farms(*farms)),sell_price=farm_price(*effects,count_farms(*farms)-1);
    int effect_count_hit=0;
    char base_prompt[300];char effect_text[200];

    /* "1-Do Nothing, 2-Purchase Farm(-$50), 3-Sell Farm(+$40), ..." with every option translated on its own */
    base_prompt[0]='\0';
    text_add(base_prompt,"1-");text_add(base_prompt,tr("Do Nothing"));
    text_add(base_prompt,", 2-");text_add(base_prompt,tr("Purchase Farm"));text_add(base_prompt,"(-$");text_add_int(base_prompt,price);
    text_add(base_prompt,"), 3-");text_add(base_prompt,tr("Sell Farm"));text_add(base_prompt,"(+$");text_add_int(base_prompt,sell_price);
    text_add(base_prompt,"), 4-");text_add(base_prompt,tr("General Store"));text_add(base_prompt,", 5-");text_add(base_prompt,tr("Save Game"));
    text_add(base_prompt,", 6-");text_add(base_prompt,tr("Quit to Menu"));text_add(base_prompt,". ");text_add(base_prompt,tr("What do"));text_add(base_prompt,": ");

    /* the base price, then every land boom or bust on top of it, then what it all adds up to */
    say("Base farm price: $");print_int(farm_price(NULL,count_farms(*farms)));say("\n");
    for (;effect_iter!=NULL;effect_iter=effect_iter->next_effect) {
        if (effect_iter->category==EFFECTLANDPRICE) {
            effect_description(effect_text,effect_iter,crops);
            say(effect_text);say("\n");
            effect_count_hit++;
        }
    }
    if (effect_count_hit!=0) { say("Total farm price: $");print_int(price);say("\n"); }
    say("Every farm you own makes the next one cost $10 more.\n");
    say("Money: $");print_int(*money);say("\n");

    gui_purchase_items_setup(price,sell_price);
    say(base_prompt);
    *ans=0;

    while (*ans==0) {
        gfx_present();
        button_detect(ans);

        switch (*ans) {
            case 0: { break; } /* no answer given yet. Keep looping */
            case 1: { break; }
            case 4: { break; }
            case 5: { break; }
            case 6: { break; }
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
                say("Farm Purchased -$");print_int(price);say("\n");
                say("Money after purchase: ");print_int(*money);say("\n");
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
                *farms=(*farms)->next_farm; /* grab the next farm before freeing, the memory is gone after */
                *effects=forget_farm(*effects,sold_farm->name);
                mem_free(sold_farm);
                *money+=sell_price;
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
    return *ans;
}

#endif
