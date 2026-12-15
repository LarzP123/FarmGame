#ifndef ADJUSTFARMSETUP
#define ADJUSTFARMSETUP

extern unsigned long get_rand(void);
extern void read_text(char* buf,int size);
extern int print_int(int num);
extern int print_char(char* c);
extern int text_to_int(char* buf,int* out);
extern int has_newline(char *buf,int size);

#include "gfx.c"
#include "initfarmsetup.c"
#include "economy.c"
#include "items.c"

void print_crop_prices(struct crop* crops) {
    struct crop *crop_iter=crops;
    int str_len,i;

    /* --- PRINT PRICE TABLE --- */
    /* print crop names */
    print_text("Crop ID:   ");
    crop_iter=crops;
    i=1;
    while (crop_iter!=NULL) {
        str_len=print_int(i);
        while (str_len++<8) print_text(" ");
        crop_iter=crop_iter->next_crop;
        i++;
    }

    print_text("\nCrop Names:");
    crop_iter=crops;
    while (crop_iter!=NULL) {
        str_len=print_text(crop_iter->name);
        while (str_len++<9) print_text(" ");
        crop_iter=crop_iter->next_crop;
    }
    print_text("\n           ");
    /* print crop prices */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        print_text("$");
        print_int(crop_iter->price);
        print_text("      ");
        crop_iter=crop_iter->next_crop;
    }
    print_text("\nAdds:      ");
    /* print mineral adds */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        print_text("^");
        str_len=print_text(mineral_names[crop_iter->mineral_add]);
        while (str_len++<8) print_text(" ");
        crop_iter=crop_iter->next_crop;
    }
    print_text("\nDepletes:  ");
    /* print mineral removals */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        print_text("v");
        str_len=print_text(mineral_names[crop_iter->mineral_del]);
        while (str_len++<8) print_text(" ");
        crop_iter=crop_iter->next_crop;
    }
    print_text("\nRivals:    ");
    /* print how many rival farms will grow it next year */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        str_len=print_int(crop_iter->rival_farms);
        while (str_len++<9) print_text(" ");
        crop_iter=crop_iter->next_crop;
    }
    print_text("\nDemand:    ");
    /* print how much the town ate this year */
    crop_iter=crops;
    while (crop_iter!=NULL) {
        str_len=print_int(crop_iter->demand);
        while (str_len++<9) print_text(" ");
        crop_iter=crop_iter->next_crop;
    }
    print_text("\n\n");
}

int farm_growth_effects(struct farm* farms,struct crop* crops,struct effect* effects,struct items* items) {
    int i,money_increase,profit;
    struct farm *farm_iter=farms;
    struct crop *crop_iter;

    money_increase=0;
    while(farm_iter!=NULL) {
        crop_iter=crops;
        for(i=0;i<farm_iter->current_crop;i++) {
            crop_iter=crop_iter->next_crop;
        }
        profit=farm_profit(items,effects,farm_iter,crop_iter);
        if (effect_active(effects,EFFECTDROUGHT,farm_iter->name)||effect_active(effects,EFFECTNOWATER,farm_iter->name)||effect_active(effects,EFFECTBLIGHT,farm_iter->current_crop)) { profit=0; }
        print_text("Farm ");print_char(&farm_iter->name);
        print_text(" profits from ");print_text(crop_iter->name);print_text(" $");
        print_int(profit);
        if (profit!=crop_iter->price) { print_text(" (market price $");print_int(crop_iter->price);print_text(")"); }
        print_text("\n");
        money_increase+=profit;
        if (farm_has(farm_iter,ITEMDERRICK)) {
            print_text("Farm ");print_char(&farm_iter->name);print_text("'s Oil Derrick pumped $");print_int(DERRICKOIL);print_text("\n");
            money_increase+=DERRICKOIL;
        }
        farm_iter->minerals[crop_iter->mineral_add]++;
        farm_iter->minerals[crop_iter->mineral_del]--;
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
            print_text("Input too many chars. Try again\n");
            continue;
        }

        if (text_to_int(buf,&num_ans)!=1) {
            print_text("Not a number. Try again.\n");
            continue;
        }
        if (num_ans==0) {
            print_text("Num is 0, not valid.\n");
            continue;
        }
        if (num_ans<0) {
            print_text("Num less than 0, not valid.\n");
            continue;
        }
        *verified_ans=num_ans;
    }
    return 0;
}

void prompt_new_crops(struct farm* farms,struct crop* crops,int* ans,struct effect* effects,struct items* items) {
    void *prompt_thread,*button_thread;
    struct farm *farm_iter=farms;
    int i;
    char base_prompt[]="What crop to grow on farm _ (Crop ID): ";

    struct crop* crop_iter=crops;

    while (farm_iter!=NULL) {
        base_prompt[26]=farm_iter->name;
        print_text(base_prompt);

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
            for (i=1;i<*ans;i++) {
                crop_iter=crop_iter->next_crop;
                if (crop_iter==NULL) {
                    feedback_update("Num greater than crop count, not valid.\n");
                    *ans=0;
                    print_text(base_prompt);
                    break;
                }
            }
            if (crop_iter==NULL) { continue; } /* crop ID was too big, ask again */
            if (effect_active(effects,EFFECTBUGS,*ans-1)&&!items->owned[ITEMPESTICIDE]) {
                feedback_update("Bugs are eating all of that crop. Nobody can plant it right now.\n");
                *ans=0;
                print_text(base_prompt);
                continue;
            }
            if (farm_iter->minerals[crop_iter->mineral_del]==0) {
                feedback_update("Not enough minerals to grow crop.\n");
                *ans=0;
                print_text(base_prompt);
                continue;
            }
        }
        farm_iter->current_crop=*ans-1;
        farm_iter=farm_iter->next_farm;
        free_buttons();
    }
}

void print_farm_minerals(struct farm* farms) {
    int mineral_n,str_len;
    struct farm *farm_iter=farms;

    print_text("Minerals:    ");
    for (mineral_n=0;mineral_n<MINERALCOUNT;mineral_n++) {
        str_len=print_text(mineral_names[mineral_n]);
        while (str_len++<7) print_text(" ");
    }
    print_text("\n");
    while (farm_iter!=NULL) {
        print_text("Farm");print_char(&farm_iter->name);print_text(":     ");
        for (mineral_n=0;mineral_n<MINERALCOUNT;mineral_n++) {
            print_text("  ");print_int(farm_iter->minerals[mineral_n]);print_text("0%  ");
        }
        farm_iter=farm_iter->next_farm;
        print_text("\n");
    }
}

int expenses_effects(struct farm* farms,struct effect* effects,struct crop* crops,struct items* items) {
    struct farm *farm_iter=farms;struct effect *effect_iter=effects;
    int cost_acc=0,farm_cost=10+effect_total(effects,EFFECTEXPENSES,ALLTARGETS);
    char effect_text[120];
    if (farm_cost<0) { farm_cost=0; }
    while (farm_iter!=NULL) {
        print_text("Farm ");print_char(&farm_iter->name);print_text(" expenses: $");print_int(farm_cost);print_text("\n");
        cost_acc+=farm_cost;
        farm_iter=farm_iter->next_farm;
    }
    while (effect_iter!=NULL) {
        switch (effect_iter->category) {
            case EFFECTLOAN: {
                effect_description(effect_text,effect_iter,crops);
                print_text(effect_text);print_text("\n");
                cost_acc+=effect_iter->magnitude;
                break;
            }
            default: { break; }
        }
        effect_iter=effect_iter->next_effect;
    }
    if (items->owned[ITEMTRACTOR]) {
        print_text("Coal for the Steam Tractor: $");print_int(TRACTORCOAL);print_text("\n");
        cost_acc+=TRACTORCOAL;
    }
    return cost_acc;
}

int farm_price(struct effect* effects) {
    int price=50+effect_total(effects,EFFECTLANDPRICE,ALLTARGETS);
    return (price<10)?10:price;
}

/* Returns what they picked. 4 means they want to go to the General Store */
int purchase_items(struct farm** farms,int* money,int* ans,struct effect** effects,struct crop* crops) {
    void *prompt_thread,*button_thread;
    struct farm *sold_farm;struct effect *effect_iter=*effects;
    int price=farm_price(*effects);
    char base_prompt[120];char effect_text[120];

    base_prompt[0]='\0';
    text_add(base_prompt,"1-Do Nothing, 2-Purchase Farm(-$");text_add_int(base_prompt,price);
    text_add(base_prompt,"), 3-Sell Farm(+$");text_add_int(base_prompt,price);text_add(base_prompt,"), 4-General Store. What do: ");

    for (;effect_iter!=NULL;effect_iter=effect_iter->next_effect) {
        if (effect_iter->category==EFFECTLANDPRICE) {
            effect_description(effect_text,effect_iter,crops);
            print_text(effect_text);print_text("\n");
        }
    }
    if (price!=50) { print_text("Farms normally cost $50. Right now they're $");print_int(price);print_text("\n"); }
    print_text("Money: $");print_int(*money);print_text("\n");

    gui_purchase_items_setup(price);
    print_text(base_prompt);
    *ans=0;

    while (*ans==0) {
        gfx_present();
        button_detect(ans);

        switch (*ans) {
            case 0: { break; } /* no answer given yet. Keep looping */
            case 1: { break; }
            case 4: { break; }
            case 2: {
                if(*money<price) {
                    feedback_update("Do not have enough money.\n");
                    *ans=0;
                    print_text(base_prompt);
                    continue;
                }
                if (count_farms(*farms)>=MAXFARMS) {
                    feedback_update("You already have 26 farms. There aren't any letters left.\n");
                    *ans=0;
                    print_text(base_prompt);
                    continue;
                }
                *farms=add_farm(*farms);
                *money-=price;
                print_text("Farm Purchased -$");print_int(price);print_text("\n");
                print_text("Money after purchase: ");print_int(*money);print_text("\n");
                break;
            }
            case 3: {
                if((*farms)->next_farm==NULL) {
                    feedback_update("You only have one farm, there are no excess to sell.\n");
                    *ans=0;
                    print_text(base_prompt);
                    continue;
                }
                sold_farm=*farms;
                *farms=(*farms)->next_farm; /* grab the next farm before freeing, the memory is gone after */
                *effects=forget_farm(*effects,sold_farm->name);
                mem_free(sold_farm);
                *money+=price;
                print_text("Farm Sold +$");print_int(price);print_text("\n");
                break;
            }
            default: {
                feedback_update("Num too large.\n");
                *ans=0;
                print_text(base_prompt);
                continue;
            }
        }
    }
    free_buttons();
    return *ans;
}

#endif
