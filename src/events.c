#ifndef EVENTS
#define EVENTS

#include "adjustfarmsetup.c"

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
#define NEEDPOLITICS 5  /* never on its own. politics.c, labor.c or shipping.c does it now */
#define NEEDHOMESTEAD 6 /* Congress can pass it once the South isn't there to vote it down */
#define NEEDRAILROAD 7  /* the railroad is being built through the county */
#define NEEDDRY 8       /* Prohibition */
#define NEEDDRYYEAR 9   /* a dry year at home. weather.c has the rain */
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
#include "outcome.c"
int event_portrait(int x,int y);
void person_strip(int mid,int y,int scale,int wide,const struct person* p,const char* trait,int year);
#include "scenes.c"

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
        if (text_bottom<top+100) { text_bottom=top+100; }
        for (n=0;n<option_count;n++) { add_button(UILEFT,text_bottom+10+n*UIROW,SCREENW-2*UILEFT-120,UIBUTTONH,(char*)options[n],n+1,0,0); }
        ui_hint("Choose an answer to continue the harvest. The tabs let you check your farm first.");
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
    if (text_bottom<top+100) { text_bottom=top+100; }
    /* event choices can be long, so these buttons go most of the way across */
    for (n=0;n<option_count;n++) { add_button(UILEFT,text_bottom+10+n*UIROW,SCREENW-2*UILEFT-120,UIBUTTONH,(char*)options[n],n+1,0,0); }
    ui_hint("Choose an answer to continue the harvest. The tabs let you check your farm first.");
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
    int n;

    if (option_count>1) { outcome_show(ans); }
    prompt[0]='\0';
    for (n=0;n<option_count;n++) {
        if (n>0) { text_add(prompt,", "); }
        text_add_int(prompt,n+1);text_add(prompt,"-");text_add(prompt,tr(options[n]));
    }
    text_add(prompt,". ");text_add(prompt,tr("What do"));text_add(prompt,": ");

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
    say(prompt);
    *ans=0;

    while (*ans==0) {
        ui_wait(ans);
        if (*ans>option_count||*ans<0) {
            feedback_update("Num too large.\n");
            *ans=0;
            say(prompt);
        }
    }
    free_buttons();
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
        if (game->items.in_stock[item]||!item_ready(&game->items,game->crops,game->farms,item)) { continue; }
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
