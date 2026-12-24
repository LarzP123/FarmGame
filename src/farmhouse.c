#ifndef FARMHOUSE
#define FARMHOUSE

#include "tabs.c"

/* The farmhouse: portraits, the tavern, weddings and funerals, and you and your family */

/* ═══ the farmhouse ═════════════════════════════════════════════════════ */

/* The harvest is complete. Purchases and evenings affect the coming season. */
void dashboard_family(char* t) {
    t[0]='\0';
    if (!house.bond&&!house.married) { text_add(t,life.widowed?"Widowed":"Single");return; }
    text_add(t,house.married?spouse_role():"Courting");text_add(t," ");text_add(t,local_name(house.partner));
    text_add(t,"  ");text_add_int(t,house.bond);text_add(t,"/5");
}

void dashboard_crew(char* t) {
    t[0]='\0';
    if (!roster.count) { text_add(t,kids_at_home()?"Family farm   0 hired workers":"Just you   0 hired workers");return; }
    text_add_int(t,labor.hired/10);text_add(t,labor.hired==10?" worker":" workers");
    if (labor.drafted) { text_add(t,"   Away ");text_add_int(t,labor.drafted/10); }
    if (!labor.hired) { return; }
    text_add(t,"   Morale ");
    text_add_int(t,labor.morale);text_add(t,"/100");
}

void season_line(char* t) {
    t[0]='\0';text_add(t,home_drought()?"Drought":home_flood()?"Flood":"Rain");
    text_add(t," ");text_add_int(t,weather.rain[home_area()]);
    text_add(t,"% of normal  /  Growth ");text_add_int(t,growing_percent);text_add(t,"%");
}

/* A small version of the title barn. The field and sky follow this year's rain. */
/* a barn looks like the town does, until 1900 when everybody's is red: walls, roof and trim */
const unsigned int barn_colors[KINDS][3]={
    { COLRGB(130,120,110),COLRGB(90,70,50),WHITE },
    { COLRGB(170,60,50),COLRGB(110,110,120),COLRGB(240,200,80) },
    { COLRGB(200,200,190),COLRGB(190,160,80),COLRGB(60,150,80) },
    { COLRGB(180,160,120),COLRGB(80,90,120),COLRGB(80,110,200) },
    { COLRGB(140,90,50),COLRGB(110,80,50),COLRGB(200,120,60) },
    { COLRGB(120,90,70),COLRGB(80,60,50),COLRGB(100,160,190) },
    { COLRGB(180,40,40),COLRGB(70,120,60),WHITE },
    { COLRGB(130,90,50),COLRGB(190,150,70),COLRGB(220,70,70) }
};
void farmhouse_scene() {
    int i,x,kind=is_native(life.self.origin)&&history_year<1860?KINDNATIVE:town_culture(history_year);
    unsigned int wall=history_year>=1900?RED:barn_colors[kind][0],roof=history_year>=1900?BROWN:barn_colors[kind][1],trim=history_year>=1900?WHITE:barn_colors[kind][2];
    unsigned int field=home_drought()?BROWN:home_flood()?NAVY:GREEN;
    if (weather.rain[home_area()]>108) {
        gfx_rect_fill(109,77,36,5,GRAY);
        gfx_rect_fill(116,72,21,5,GRAY);
        for (i=0;i<5;i++) { gfx_line(115+i*7,86,112+i*7,92,WHITE); }
    } else {
        for (i=0;i<15;i++) { gfx_hline(121,135,72+i,YELLOW); }
        gfx_hline(116,140,79,YELLOW);gfx_vline(128,67,91,YELLOW);
        gfx_line(119,70,137,88,YELLOW);gfx_line(119,88,137,70,YELLOW);
    }
    gfx_rect_hatch(36,91,24,49,GRAY,3);
    gfx_rect(36,91,24,49,WHITE);
    for (i=0;i<8;i++) { gfx_hline(47-i*3/2,48+i*3/2,83+i,GRAY); }
    gfx_rect_fill(56,106,52,34,BLACK);
    gfx_rect_hatch(56,106,52,34,wall,3);
    gfx_rect(56,106,52,34,wall);
    for (i=0;i<22;i++) { gfx_hline(82-i*3/2,82+i*3/2,84+i,roof); }
    gfx_line(49,106,82,84,trim);gfx_line(82,84,115,106,trim);
    gfx_rect_fill(76,108,12,8,YELLOW);gfx_rect(76,108,12,8,WHITE);
    gfx_rect_fill(72,120,20,20,BLACK);gfx_rect(72,120,20,20,trim);
    gfx_line(72,120,91,139,trim);gfx_line(72,139,91,120,trim);
    for (x=114;x<153;x+=12) { gfx_vline(x,124,139,WHITE); }
    gfx_hline(108,153,128,WHITE);gfx_hline(108,153,135,WHITE);
    gfx_rect_hatch(30,141,124,6,field,3);gfx_rect_hatch(30,149,124,5,GOLD,3);
}

/* Some choices change the harvest. Show the last known prices until it clears. */
void event_brief(void) {
    struct crop *c;
    char t[160];
    int i=0;
    farmhouse_scene();
    gfx_draw_big_string(178,67,"Harvest in progress",2,YELLOW);
    dashboard_family(t);text_add(t,"   Kids at home ");text_add_int(t,kids_at_home());
    if (labor.baby_due) { text_add(t,"   Baby due ");text_add_int(t,labor.baby_due); }
    gfx_draw_raw(178,94,t,GOLD);
    dashboard_crew(t);text_add(t,"   Rain ");text_add_int(t,weather.rain[home_area()]);text_add(t,"% of normal");
    gfx_draw_raw(178,110,t,WHITE);
    gfx_draw_raw(178,127,"Last prices",GRAY);
    for (c=tab_game->crops;c&&i<MAXCROPS;c=c->next_crop) {
        if (!c->history) { continue; }
        t[0]='\0';text_add(t,c->name);text_add(t," $");text_add_int(t,c->history->price);
        gfx_draw_raw(282+(i%4)*124,127+(i/4)*16,t,c->color);
        i++;
    }
    gfx_hline(UILEFT,SCREENW-UILEFT,167,NAVY);
}

/* Only one line of news here. This Year keeps the full breakdown. */
void dashboard_harvest() {
    int i,net=this_year.income-this_year.expenses,ruined=0,total=0;
    char t[320];
    farmhouse_scene();
    gfx_draw_big_string(178,67,"Harvest",2,YELLOW);
    t[0]='\0';text_add_money(t,net);
    gfx_draw_big_string(314,67,t,2,net<0?RED:GREEN);
    t[0]='\0';text_add(t,"Income $");text_add_int(t,this_year.income);
    text_add(t,"   Costs $");text_add_int(t,this_year.expenses);
    gfx_draw_raw(508,72,t,WHITE);
    if (this_year.harvest_count==1) { harvest_row_text(t,&this_year.harvest[0]); }
    else {
        for (i=0;i<this_year.harvest_count;i++) {
            total+=this_year.harvest[i].money;
            ruined+=this_year.harvest[i].ruined;
        }
        t[0]='\0';text_add_int(t,this_year.harvest_count);text_add(t," farms   Crops sold for $");text_add_int(t,total);
        if (ruined) { text_add(t,"   Crops lost on ");text_add_int(t,ruined);text_add(t,ruined==1?" farm":" farms"); }
    }
    gfx_draw_raw(178,98,t,WHITE);
    season_line(t);text_add(t,"  /  Work done ");text_add_int(t,labor.work);text_add(t,"%");
    if (this_year.bonds) { text_add(t,"   Bonds +");text_add_int(t,this_year.bonds); }
    gfx_draw_raw(178,118,t,home_drought()||home_flood()?ORANGE:WHITE);
    t[0]='\0';
    if (this_year.evening) { text_add(t,this_year.evening==1?"Tavern: 8% of the work didn't get done   ":this_year.evening>=4?"A day off the farm: 4% of the work didn't get done   ":this_year.evening==2?"Supper +2%   ":"Talked at home   "); }
    if (this_year.helper) { text_add(t,"Help +6%   "); }
    if (this_year.visit) { text_add(t,"Crop plan +3%   "); }
    if (this_year.raise) {
        text_add(t,this_year.raise>0?"Raise +":"Missed raise ");text_add_int(t,this_year.raise);text_add(t," morale");
    }
    if (!t[0]&&this_year.news_count) {
        text_add(t,"News  ");text_add(t,this_year.news[0].name);
        text_add(t,"   See This Year for details.");
    }
    gfx_draw_raw(178,138,t[0]?t:"Open This Year for farm earnings, costs and news.",GOLD);
    gfx_hline(UILEFT,SCREENW-UILEFT,167,NAVY);
}

void dashboard_prices(struct game* g) {
    struct crop *c;
    struct farm *f=g->farms;
    int i,y,change,valid,amount,best=best_crop(&g->items,g->effects,count_farms(g->farms),f,f,g->crops);
    int spacing=smaller(30,154/count_crops(g->crops));
    char t[128];
    gfx_draw_big_string(410,184,"Crop prices",2,GOLD);
    gfx_draw_raw(410,214,"Crop",WHITE);gfx_draw_raw(514,214,"Now",WHITE);
    gfx_draw_raw(578,214,"Change",WHITE);
    t[0]='\0';text_add(t,"Farm ");text_add_char(t,f->name);text_add(t," est.");
    gfx_draw_raw(678,214,t,WHITE);
    gfx_hline(410,770,228,NAVY);
    for (i=0,c=g->crops;c!=NULL;c=c->next_crop,i++) {
        y=239+i*spacing;
        gfx_draw_raw(410,y,c->name,c->color);
        t[0]='\0';text_add(t,"$");text_add_int(t,c->price);
        gfx_draw_raw(514,y,t,WHITE);
        if (c->history&&c->history->next_year) {
            change=c->price-c->history->next_year->price;
            t[0]='\0';text_add_money(t,change);
            gfx_draw_raw(578,y,change?t:"--",change>0?GREEN:change<0?ORANGE:GRAY);
        } else { gfx_draw_raw(578,y,"New",GOLD); }
        valid=can_plant(&g->items,g->effects,f,c,i);
        if (g->year==g->last_year) { gfx_draw_raw(678,y,"--",GRAY); }
        else if (valid) {
            amount=crop_estimate(&g->items,g->effects,count_farms(g->farms),f,f,c,i);
            t[0]='\0';text_add(t,"$");text_add_int(t,amount);
            gfx_draw_raw(678,y,t,i==best?GREEN:WHITE);
            if (i==best) { gfx_draw_raw(736,y,"best",GREEN); }
        } else {
            t[0]='\0';text_add(t,"$");text_add_int(t,crop_estimate(&g->items,g->effects,count_farms(g->farms),f,f,c,i));
            if (f->minerals[c->mineral_del]) { text_add(t," Bugs"); } else { text_add(t," No ");text_add(t,mineral_names[c->mineral_del]); }
            gfx_draw_raw(678,y,t,ORANGE);
        }
    }
    y=239+(i-1)*spacing+19;
    gfx_draw_raw(410,y,g->year==g->last_year?"Last harvest. No planting this year.":
        best==FARMRESTING?"Let this field rest to rebuild its soil.":"Estimates use soil, crew and rivals' plans.",GRAY);
}

int harvest_after(struct game* g,int evening);
void harvest_parts(struct game* g,char* text);
const char* social_name(int year);
void dashboard_people(struct game* g) {
    int i,offer=-1,raise=house.request>labor.pay;
    char t[300];
    gfx_draw_big_string(UILEFT,184,"Family",2,GOLD);
    portrait(148,180,1,&life.self,g->year,-1);
    gfx_draw_raw(174,187,farmer_name(),WHITE);
    gfx_draw_raw(278,187,farmer_traits[labor.farmer].name,GOLD);
    add_hitbox(30,179,350,26,1);
    dashboard_family(t);
    if (!house.bond&&farmer_age(g->year)>=18) { text_add(t,house.evening?"   Evening spent":"   One evening free"); }
    gfx_draw_raw(UILEFT,214,t,WHITE);
    if (house.bond) {
        for (i=0;i<5;i++) { gfx_rect_fill(307+15*i,214,11,8,i<house.bond?GOLD:NAVY); }
    }
    t[0]='\0';
    if (house.married) {
        text_add(t,"Kids ");text_add_int(t,kids_at_home());
        if (labor.baby_due) { text_add(t,"   Baby due ");text_add_int(t,labor.baby_due); }
        else if (!house.evening) { text_add(t,!crew_space()?"   Crew full":"   Trust "); }
        if (!labor.baby_due&&!house.evening&&crew_space()) { text_add_int(t,life.trust);text_add(t,"/5"); }
    } else if (!house.evening) {
        if (farmer_age(g->year)<18) { text_add(t,"A caretaker helps until you turn 18."); }
        else if (!house.bond) { text_add(t,"Go to Town to meet somebody."); }
        else if (house.bond>=3) { text_add(t,"You can propose tonight!"); }
        else { text_add(t,"Reach 3 bond to propose."); }
    }
    if (house.evening) {
        if (t[0]) { text_add(t,"  "); }
        text_add(t,house.evening==1?"Tavern, 8% less crops":house.evening>=4?"Day off, 4% less crops":house.evening==2?"Supper, 2% more crops":"Talked at home");
    }
    gfx_draw_raw(UILEFT,232,t,house.evening==1?ORANGE:GOLD);
    add_button(UILEFT,250,124,32,"You & family",1,0,!house.evening&&house.bond>=3&&!house.married);
    if (!house.evening&&g->year<g->last_year&&farmer_age(g->year)>=18) {
        add_button(262,250,118,32,"Tavern -8%",11,0,0);
    } else { gfx_draw_raw(262,263,farmer_age(g->year)<18?"Tavern at 18":house.evening?"Went out":"Last harvest",GRAY); }
    add_button(160,250,96,32,"Town",15,0,!house.evening&&!house.bond&&farmer_age(g->year)>=18);
    copy_string(t,"Going to something costs a day of farm work, so 4% less grows. Just looking around is free. This season: ");text_add(t,social_name(g->year));text_add(t,". The mayor and the laws, everybody in town, your barn and seeds, land and loans.");
    add_tip(160,250,96,32,"Town",t);

    gfx_draw_big_string(UILEFT,303,"Workers",2,GOLD);
    t[0]='\0';text_add_int(t,CREWCAP-crew_space());text_add(t,"/12");
    if (labor.hired||kids_at_home()) { text_add(t,roster.visit_year==g->year?"    Visit spent":"    Visit available"); }
    gfx_draw_raw(158,308,t,WHITE);
    dashboard_crew(t);gfx_draw_raw(UILEFT,333,t,mood_color());
    t[0]='\0';text_add(t,"Next harvest ");text_add_int(t,forecast_work(&g->items,count_farms(g->farms),g->year+1,0));
    text_add(t,"%   ");
    if (labor.hired) { text_add_cost(t,pay_rate());text_add(t," each"); }
    else { text_add(t,"Payroll $0"); }
    if (raise) {
        text_add(t,"   Wants ");text_add_cost(t,labor.going*pay_steps[house.request]/100);
    } else if (house.request) { text_add(t,"   Raise met"); }
    gfx_draw_raw(UILEFT,351,t,raise?YELLOW:WHITE);
    add_button(UILEFT,369,160,32,"Workers",2,0,raise);
    add_button(198,369,182,32,"Pay & school",3,0,0);

    for (i=0;i<ITEMCOUNT;i++) {
        if (items_table[i].aisle!=AISLETOOLS||!item_for_sale(&g->items,g->crops,g->farms,i)) { continue; }
        if (i==ITEMREAPER||i==ITEMTRACTOR) { offer=i;break; }
        if (offer<0||item_price(&g->items,i)<item_price(&g->items,offer)) { offer=i; }
    }
    if (offer<0) { gfx_draw_raw(UILEFT,429,"A day away is a day you don't farm.",GRAY); }
    else {
        t[0]='\0';text_add(t,offer==ITEMREAPER?"Reaper":items_table[offer].name);
        text_add(t,recipe_of(offer)>=0?" from $":" $");text_add_int(t,item_price(&g->items,offer));
        if (offer==ITEMREAPER||offer==ITEMTRACTOR) { text_add(t,"  -1 job/farm"); }
        else if (items_table[offer].harvest) {
            text_add(t,"   +");text_add_int(t,items_table[offer].harvest);text_add(t,"% harvest");
        }
        gfx_draw_raw(UILEFT,429,t,GOLD);
    }
    add_button(UILEFT,448,124,32,"Market -4%",4,0,0);
    add_button(160,448,104,32,"Animals",12,0,0);
    add_button(271,448,109,32,"Fish -4%",13,0,0);
}

void trip_tip(struct game* g,int x,int y,int w,int evening,const char* title,const char* text) {
    char t[TIPTEXT];
    copy_string(t,text);
    text_add(t," Next harvest ");text_add_int(t,forecast_work(&g->items,count_farms(g->farms),g->year+1,0));
    text_add(t,"% > ");text_add_int(t,harvest_after(g,evening));text_add(t,"% of a full one.");
    add_tip(x,y,w,32,title,t);
}

void town_tips(struct game* g) {
    char t[TIPTEXT];
    if (g->year==g->last_year) { return; }
    if (!house.evening) {
        if (farmer_age(g->year)>=18) {
            trip_tip(g,262,250,118,1,"An evening at the tavern","Poker, arm wrestling and drinks with the men in town, or cheer up the crew. It costs a few dollars. You're in bed till noon the next day, so 8% of the farm work doesn't get done and that much less grows.");
        }
        trip_tip(g,UILEFT,448,124,4,"A day at the market","Buy tools and fertilizer or look for workers. While you're gone nobody weeds or plants for you, so 4% less grows.");
        trip_tip(g,271,448,109,4,"A day fishing","Sell what you catch for a few dollars. While you're gone nobody weeds or plants for you, so 4% less grows.");
    }
    harvest_parts(g,t);text_add(t," of a full harvest. Open Workers to see who does what.");
    add_tip(UILEFT,328,350,34,"How much gets harvested",t);
}

void gui_town(int price,int sell_price) {
    struct game* g=tab_game;
    int farms=count_farms(g->farms),last=g->year==g->last_year;
    char t[200];
    dashboard_family(t);say(t);say("\n");
    dashboard_crew(t);say(t);say(house.request>labor.pay?"  Raise requested\n":"\n");
    season_line(t);say(t);say("\n");print_crop_prices(g->crops);
    if (!gfx_ready()) { return; }
    { const char* seasons[]={ "Fall   1/4","Winter   2/4","Spring   3/4","Summer   4/4" };ui_screen(last?"Final harvest":seasons[life.season],YELLOW); }
    dashboard_harvest();
    gfx_vline(395,183,479,NAVY);
    dashboard_people(g);
    dashboard_prices(g);
    town_tips(g);
    t[0]='\0';
    if (farms>=MAXFARMS) {
        text_add(t,"Jobs per farm ");text_add_int(t,hands_a_farm(&g->items));
        text_add(t,hands_a_farm(&g->items)==2?"   Fully mechanized":"   Machines save work.");
    }
    else if (g->money<price) {
        text_add(t,"Need $");text_add_int(t,price-g->money);text_add(t," more to buy a farm.");
    } else {
        text_add(t,"If you buy: $");text_add_int(t,g->money-price);
        text_add(t," left, harvest ");text_add_int(t,forecast_work(&g->items,farms+1,g->year+1,0));text_add(t,"%");
    }
    gfx_draw_raw(410,429,t,g->money<price?GRAY:GOLD);
    if (farms<MAXFARMS) {
        t[0]='\0';text_add(t,"Buy Farm $");text_add_int(t,price);
        add_button(410,448,176,32,t,6,0,0);
    } else { gfx_draw_raw(420,460,"Farm limit reached",GRAY); }
    if (farms>1) {
        t[0]='\0';text_add(t,"Sell ");text_add_char(t,g->farms->name);text_add(t," +$");text_add_int(t,sell_price);
        add_button(594,448,176,32,t,7,0,0);
    } else { gfx_draw_raw(606,460,"Can't sell last farm",GRAY); }
    gfx_hline(UILEFT,SCREENW-UILEFT,499,NAVY);
    add_button(UILEFT,517,160,32,"Save Game",9,0,0);
    add_button(198,517,182,32,"Quit to Menu",10,0,0);
    t[0]='\0';
    if (last) { text_add(t,"Finish game >"); }
    else if (life.season<3) { const char* next[]={ "Winter >","Spring >","Summer >" };text_add(t,next[life.season]); }
    else { text_add(t,"Plant for ");text_add_int(t,g->year+1);text_add(t," >"); }
    add_button(410,517,166,32,"Income & costs",14,0,0);
    add_button(584,517,186,32,t,5,0,1);
    if (town_note[0]) { gfx_draw_raw(UILEFT,568,town_note,GOLD); }
    else if (last) { gfx_draw_raw(UILEFT,568,"Final year. Finish to see your rank.",GOLD); }
    else if (farmer_age(g->year)<18) { gfx_draw_raw(UILEFT,568,"Your caretaker covers one job. Manage the farm and plant for next year.",GOLD); }
    else if (house.request>labor.pay) { gfx_draw_raw(UILEFT,568,"The crew wants a raise. Open Workers before planting.",YELLOW); }
    else if (!roster.count&&!kids_at_home()&&crew_shortage(farms,hands_a_farm(&g->items),g->year+1)>0) {
        gfx_draw_raw(UILEFT,568,"Post a flier in Workers. More workers bring in more of the harvest.",GOLD);
    }
    else if (!house.evening) { gfx_draw_raw(UILEFT,568,"One outing a season. A day away is a day you don't farm. Point at a button to see its cost.",GOLD); }
    else { gfx_draw_raw(UILEFT,568,"Outing spent. Check your crew and fields, then advance the season.",GRAY); }
    town_note[0]='\0';
}

#define NOTEFITS 92
void town_result(const char* note) {
    int ans=1;
    say(note);say("\n");
    /* too long for one line at the bottom, so it gets a page of its own */
    if (my_strlen(note)>NOTEFITS&&!outcome.open&&!watching&&tab_game!=NULL) {
        town_note[0]='\0';outcome_start("The farm is yours","That's that",'*',GOLD,"");outcome.note=1;history_add(CYAN,note);outcome_show(&ans);
        return;
    }
    town_note[0]='\0';text_add(town_note,note);history_add(CYAN,note);
}

int town_spend(struct game* g,int amount,int job) {
    if (g->money<amount) { town_result("Not enough cash.");return 0; }
    g->money-=amount;town_pay(job,amount);
    return 1;
}

/* ═══ portraits ═════════════════════════════════════════════════════════ */

/* The same pixel portrait and badges appear before and after a hire. */
const unsigned int eyes[]={ COLRGB(52,123,222),COLRGB(27,141,83),COLRGB(155,118,40),COLRGB(91,49,27) };
const unsigned int hair_colors[]={ COLRGB(255,204,108),COLRGB(192,68,28),COLRGB(140,75,38),COLRGB(83,43,33),COLRGB(29,21,33) };
const unsigned int complexions[]={ 0xfff3eb,0xffeee3,0xffecdf,0xffe7da,0xffe6d5,0xffe1cf,0xffdfca };
const unsigned int coats[]={ COLRGB(181,65,41),COLRGB(46,133,81),COLRGB(180,107,22),COLRGB(110,74,156),COLRGB(42,94,154),COLRGB(160,48,88) };
const unsigned int black_skin[3]={ COLRGB(122,78,52),COLRGB(100,62,42),COLRGB(146,96,64) };
const unsigned int native_skin[3]={ COLRGB(176,116,78),COLRGB(160,102,66),COLRGB(188,130,90) };

/* 17 by 19, drawn directly at integer scales in the game's own palette. */
/* what people have on their heads. A dot leaves whatever is there, and a space takes it away.
K is the hat, D its shadow, F feathers and lace, R ribbon, Y straw and G flowers. The men's hats are
k black, g gray, N and n brown, l green, u blue and t red */
#define WEARNOTHING -1
#define WEARPLUME 0
#define WEARFLOWERS 1
#define WEARSTRAW 2
#define WEARBONNET 3
#define WEARSCARF 4
#define WEARBOW 5
#define WEARTOP 6     /* the men's start here */
#define WEARWIDE 7
#define WEARFELT 8
#define WEARCAP 9
#define WEARBERET 10
#define WEARTOQUE 11
#define WEARKNIT 12
#define WEARFUR 13
#define WEARBOWLER 14
#define WEARCLOCHE 15
/* the 1600s and 1700s back in Europe */
#define WEARMOB 16
#define WEARPURITAN 17
#define WEARKOLPAK 18
#define WEARMITRE 19
#define WEARGLIB 20
#define WEARCOIF 21
#define WEARFONTANGE 22
#define WEARGOLDCAP 23
#define WEARWREATH 24
#define WEARHOOD 25
/* and the 1400s and 1500s, and the towns in West Africa */
#define WEARHENNIN 26
#define WEARHORNED 27
#define WEARWIMPLE 28
#define WEARCHAPERON 29
#define WEARBOWL 30
#define WEARPOINTED 31
#define WEARGABLE 32
#define WEARFRENCHHOOD 33
#define WEARFLATCAP 34
#define WEARTALLHAT 35
#define WEARKUFI 36
#define WEARTURBAN 37
#define WEARGELE 38
#define WEARGRAND 39  /* from here on they're 19 across, so they stick out past the picture */
#define WEARPICTURE 40
#define WEARTRICORNE 41
#define WEARTRIWIG 42
#define WEARWIG 43
#define WEARFULLWIG 44
#define WEARCAVALIER 45
#define WEARPOUF 46
#define WEARWINGBOW 47
#define WEARSLASHED 48
#define WEARS 49
#define WEARROWS 19
const char* wear_rows[WEARS][WEARROWS]={
    { "    FFFF  FF     ",
      "   FFFFFFFFFF    ",
      "    KKFFFKKKK    ",
      "    RRRRRRRRR    ",
      "KKKKKKKKKKKKKKKKK",
      ".DDDhhhhhhhhhDDD." },
    { "        G GG     ",
      "    KKKGFGFGG    ",
      "   KKKKKGFGKKK   ",
      "   RRRRRRRRRRR   ",
      " KKKKKKKKKKKKKKK ",
      ".DDhhhhhhhhhhhDD." },
    { "                 ",
      "    YYYYYYYYY    ",
      "    YYYYYYYYY    ",
      "    RRRRRRRRR    ",
      " YYYYYYYYYYYYYYY ",
      "..hhhhhhhhhhhhh.." },
    { "     KKKKKKK     ",
      "   KKKKKKKKKKK   ",
      "  KKKKKKKKKKKKK  ",
      " KRRRRRRRRRRRRRK ",
      "KKFFFFFFFFFFFFFKK",
      "KF.............FK",
      "KF.............FK",
      "KF.............FK",
      "KF.............FK",
      " KF...........FK ",
      " KF...........FK ",
      "  K...........K  ",
      "  R...........R  ",
      "   R.........R   ",
      "   .R.......R.   ",
      "  ....RR.RR....  ",
      ".......RRR.......",
      "......R...R......" },
    { "      KKKKK      ",
      "    KKFKKKFKK    ",
      "   KKKKKFKKKKK   ",
      "  KKFKKKKKKKFKK  ",
      "  KKKKKFKKKFKKK  ",
      "  KDDDDDDDDDDDK  ",
      "..............KKK",
      "..............KK.",
      "...............KK" },
    { "..........RR.RR..",
      "..........RRDRR..",
      "..........RR.RR.." },
    { "    kkkkkkkkk    ",
      "    kkkkkkkkk    ",
      "    kkkkkkkkk    ",
      "    ggggggggg    ",
      " kkkkkkkkkkkkkkk " },
    { "                 ",
      "     NNNNNNN     ",
      "    NNNNNNNNN    ",
      "    nnnnnnnnn    ",
      "NNNNNNNNNNNNNNNNN" },
    { "           F     ",
      "     lllllFF     ",
      "    lllllllFl    ",
      "    SSSSSSSSS    ",
      "  lllllllllllll  " },
    { "                 ",
      "                 ",
      "     ggggggggg   ",
      "   gggggggggggg  ",
      "  ggggggggggggggg" },
    { "        k        ",
      "    kkkkkkkkkk   ",
      "  kkkkkkkkkkkkkk ",
      "   kkkkkkkkkkkk  ",
      "...kkkkkkkkkkk..." },
    { "  tt   ttt       ",
      "   tttttttttt    ",
      "   ttttttttttt   ",
      "  ttttttttttttt  ",
      "  FFFFFFFFFFFFF  " },
    { "       FFF       ",
      "     uuuuuuu     ",
      "    uuuuuuuuu    ",
      "   uuuuuuuuuuu   ",
      "  FuFuFuFuFuFuF  " },
    { "    nnnnnnnnn    ",
      "   nnnnnnnnnnn   ",
      "  nnnnnnnnnnnnn  ",
      "  nnnnnnnnnnnnn  ",
      "  NNNNNNNNNNNNN  " },
    { "                 ",
      "     kkkkkkk     ",
      "    kkkkkkkkk    ",
      "    ggggggggg    ",
      "  kkkkkkkkkkkkk  " },
    { "                 ",
      "    KKKKKKKKK    ",
      "   KKKKKKKKKKK   ",
      "  KKKKKKKKKGKKK  ",
      "  RRRRRRRRGGGRR  ",
      " KKKKKKKKKKGKKKK " },
    { "     FWFFFWF     ",
      "   FFFFFFFFFFF   ",
      "  FFFFFFFFFFFFF  ",
      " FFFFFFFFFFFFFFF ",
      " RRRRRRRRRRRRRRR ",
      "WxWxWxWxWxWxWxWxW",
      "xWx...........xWx",
      "WxW...........WxW",
      " x.............x " },
    { "     kkkkkkk     ",
      "     kkkkkkk     ",
      "    kkkkkkkkk    ",
      "    gggSwSggg    ",
      "kkkkkkkkkkkkkkkkk",
      ".kkkkkkkkkkkkkkk.",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh " },
    { "     tttttt  FF  ",
      "   ttttttttSFF   ",
      "  tttttttttSStt  ",
      " nNnnnNnnnNnnnNn ",
      "nnnNnnnNnnnNnnnNn",
      " nnNnnnNnnnNnnnN ",
      ".................",
      ".................",
      ".................",
      ".................",
      ".................",
      ".................",
      "....dddd.dddd....",
      "...dd.......dd...",
      "...d.........d..." },
    { "       RFR       ",
      "      SSSSS      ",
      "     SSStSSS     ",
      "    SSStwtSSS    ",
      "    SSSStSSSS    ",
      "   RRSRRSRRSRR   ",
      ".................",
      ".................",
      ".FF...........FF.",
      ".xx...........xx.",
      ".FF...........FF.",
      ".xx...........xx.",
      "....dddd.dddd...." },
    { "    hhhhhhhhh    ",
      "  hhhHhhhHhhhHh  ",
      " hhHhhhHhhhHhhhh ",
      " hHhhhHhhhHhhhHh ",
      "hhhhHhhhHhhhHhhhh",
      "hhHhhhHhhHhhhHhhh",
      "hHh.hh.h.hh.h.hHh",
      "hhH...........Hhh",
      "Hhh...........hhH",
      "hhH...........Hhh",
      "Hhh...........hhH",
      "hhH...........Hhh",
      "Hhh...........hhH",
      "hhH...........Hhh",
      "Hhh...........hhH",
      "hhH...........Hhh" },
    { "     FFFFFFF     ",
      "   FFFFFFFFFFF   ",
      "  FFFFFFFFFFFFF  ",
      " FFFFFFFFFFFFFFF ",
      " FFFxWxWxWxWxFFF ",
      " FFx.........xFF ",
      " FF...........FF ",
      " Fx...........xF ",
      " FF...........FF ",
      " Fx...........xF ",
      " FF...........FF ",
      " Fx...........xF ",
      "  xF.........Fx  ",
      "   xF.......Fx   ",
      "  .............  ",
      "  .............  " },
    { "  WxWxWxWxWxWxW  ",
      "  WxWxWxWxWxWxW  ",
      "  RWRWRWRWRWRWR  ",
      "  RRRRRRRRRRRRR  ",
      " hhhHhhhHhhhHhhh ",
      " hHhhh.....hhhHh ",
      " hHh.........hHh ",
      " Hhh.........hhH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH " },
    { "     SSSSSSS     ",
      "   SSYSSYSSYSS   ",
      "  SYSSYSSYSSYSS  ",
      " SSSYSSYSSYSSYSS ",
      " SYSSYSSYSSYSSYS ",
      " SSxWxWxWxWxWxSS ",
      " SS...........SS ",
      " SY...........YS ",
      " SS...........SS ",
      " YS...........SY ",
      " RR...........RR ",
      " R.............R ",
      "RR.............RR" },
    { "                 ",
      "   hhhhhhhhhhh   ",
      "  GlwlGlYlGlwlG  ",
      " lGGlYYlGGlYYlGl ",
      " .lGlwlGlwlGlwl. ",
      ".................",
      " tY.............t",
      " tY.............t",
      "tuY............tu",
      "tuY............tu",
      "tuY............tu",
      "tuY............tu",
      "tuY............tu",
      "tu..............u" },
    { "    KKKKKKKKK    ",
      "  KKKKKKKKKKKKK  ",
      " KKKKDDDDDDDKKKK ",
      " KKDhhhhhhhhhDKK ",
      "KKDhhhhh.hhhhhDKK",
      "KKD...........DKK",
      "KKK...........KKK",
      "KKD...........DKK",
      "KKK...........KKK",
      "KKD...........DKK",
      "KKK...........KKK",
      "KKD...........DKK",
      "KKK...........KKK",
      "KKD...........DKK",
      "KKKD.........DKKK",
      "KKKKD.......DKKKK",
      "KKKKKK.....KKKKKK" },
    { "        K        ",
      "       KKK       ",
      "      KKSKK      ",
      "     KKKKKKK     ",
      "    KKSKKKSKK    ",
      "  WWWWWWWWWWWWW  ",
      " WW...........WW ",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "Wx.............xW" },
    { "KKK           KKK",
      "KKKKK       KKKKK",
      "WKKKKKKKKKKKKKKKW",
      "WWKKSKKSKSKKSKKWW",
      "WW KKKKKKKKKKK WW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "WWx...........xWW",
      "Wx.............xW" },
    { "                 ",
      "    WWWWWWWWW    ",
      "   WWWWWWWWWWW   ",
      "  WWWWWWWWWWWWW  ",
      " WWWWxWWWWWxWWWW ",
      " WWx.........xWW ",
      " WW...........WW ",
      " WW...........WW ",
      " WW...........WW ",
      " WW...........WW ",
      " WW...........WW ",
      " WW...........WW ",
      " WW...........WW ",
      " WWx.........xWW ",
      " WWWW.......WWWW ",
      " WWWWWWWWWWWWWWW ",
      "  WxWxWxWxWxWxW  " },
    { "    KK   KKK     ",
      "   KKKKKKKKKKK   ",
      "  KDKKDKKDKKDKK  ",
      " KKKKKKKKKKKKKKK ",
      " DKKDKKDKKDKKDKK ",
      "..............KKK",
      "..............KK.",
      "..............KK.",
      "..............KK.",
      "..............KK.",
      "..............KK.",
      "..............KK.",
      "..............KK.",
      "..............KK.",
      "..............D.." },
    { "     hhhhhhh     ",
      "   hhhhHhhhhhh   ",
      "  hhhHhhhhHhhhh  ",
      " hhhhhhhhhhhhhhh ",
      " hHhhhhhhhhhhhHh ",
      " hhhhHhhhhhHhhhh ",
      " hh...........hh ",
      " hH...........Hh ",
      " hh...........hh " },
    { "            FF   ",
      "     lllll FF    ",
      "    lllllllFl    ",
      "  lllllllllllll  ",
      "llllgggggggggllll" },
    { "       kkk       ",
      "     kkSkSkk     ",
      "   kkSkkkkkSkk   ",
      "  kSkkWWWWWkkSk  ",
      " kSkWW.....WWkSk ",
      " kSW.........WSk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk " },
    { "                 ",
      "     kkkkkkk     ",
      "   kkSSSSSSSkk   ",
      "  kSSWWWWWWWSSk  ",
      "  SWhhhhhhhhhWS  ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk ",
      " kk...........kk " },
    { "           FF    ",
      "   kkkkkkkFFkk   ",
      " kkkkkkkkkFkkkkk ",
      " kkkkkkkkkkkkkkk ",
      "   SkSkSkSkSkS   " },
    { "     kkkkkkk     ",
      "     kkkkkkk     ",
      "    kkkkkkkkk    ",
      "    RRRRRRRRR    ",
      " kkkkkkkkkkkkkkk " },
    { "                 ",
      "    tSuStSuSt    ",
      "   StSuStSuStS   ",
      "   ttttttttttt   " },
    { "     WWWWWWW     ",
      "   WWxWWWxWWWW   ",
      "  WWWWxWWWxWWWW  ",
      "  WxWWWWxWWWWxW  ",
      "  WWWxWWWWxWWWW  " },
    { "  KKK  KKKK KK   ",
      "  KKSKKKKSKKKKK  ",
      "  KKKKSKKKKSKKK  ",
      "   KSKKKKSKKKS   ",
      "   SSSSSSSSSSS   " },
    { "    FFF GGG  FF    ",
      "   FFFFGGFGGFFFF   ",
      "  KFFFFFGGGFFFFKK  ",
      "  RRRRRRRRRRRRRRR  ",
      "KKKKKKKKKKKKKKKKKKK",
      "KKKKKKKKKKKKKKKKKKK",
      "..DD...........DD.." },
    { "      FFFFFFF      ",
      "    FFFFFFFFFFF    ",
      "   FFGFFFGFFFGFF   ",
      "  RRRRRRRRRRRRRRR  ",
      "FFFFFFFFFFFFFFFFFFF",
      "wFwFwFwFwFwFwFwFwFw",
      "..ww...........ww.." },
    { "      kkkkkkk      ",
      "  kkkkkkkkkkkkkkk  ",
      "kkkkkkkkkkkkkwtkkkk",
      "SSkkkkkkkkkkkkkkkSS",
      "..SSSkkkkkkkkkSSS..",
      ".....SSSkkkSSS.....",
      "........SSS........",
      "...................",
      "  hH...........Hh  ",
      "  Hh...........hH  ",
      "  hH...........Hh  ",
      "  Hh...........hH  ",
      "  hH...........Hh  ",
      "...................",
      "....kk.......kk....",
      "...kkkk.....kkkk..." },
    { "      kkkkkkk      ",
      "  kkkkkkkkkkkkkkk  ",
      "kkkkkkkkkkkkkwtkkkk",
      "SSkkkkkkkkkkkkkkkSS",
      "..SSSkkkkkkkkkSSS..",
      "  FFFSSSkkkSSSFFF  ",
      "  FFF...SSS...FFF  ",
      " xxx...........xxx ",
      " FFF...........FFF ",
      " xxx...........xxx ",
      " FFF...........FFF ",
      " xxx...........xxx ",
      "  FF...........FF  ",
      "...................",
      "....kk.......kk....",
      "...kkkk.....kkkk..." },
    { "      FFFFFFF      ",
      "    FFFxFFFxFFF    ",
      "   FFxFFFxFFFxFF   ",
      "  FFFFFFFFFFFFFFF  ",
      "  FFxFFF...FFFxFF  ",
      "  FFFF.......FFFF  ",
      " xxxx.........xxxx ",
      "FFFF...........FFFF",
      "FxxF...........FxxF",
      "xFFx...........xFFx",
      "FxxF...........FxxF",
      "xFFx...........xFFx",
      " xx.............xx ",
      "...................",
      "....kk.......kk....",
      "...kkkk.....kkkk..." },
    { "   hhHhhh hhhHhh   ",
      "  hHhhhHh hHhhhHh  ",
      " hhhHhhhHhHhhhHhhh ",
      "hHhhhHhhh hhhHhhhHh",
      "hhhHhhh.....hhhHhhh",
      "hHhhhh.......hhhhHh",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hHhhh.........hhhHh",
      ".HhhH.........HhhH.",
      "..hHh.........hHh.." },
    { "        KKKKK   FFF",
      "    KKKKKKKKK FFFF ",
      "    KKKKKKKKKFFFxF ",
      "    RRRRRRSRRFxF   ",
      "KKKKKKKKKKKKKKKKKKK",
      "DKKKKKKKKKKKKKKKKKD",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh " },
    { "    FFFFxFxFFFF    ",
      "  FFxFFFFRRRFFxFF  ",
      " FFFFxFFRRSRRFFFFF ",
      " FxFFFFFFRRRFFxFFF ",
      " FFFFxFFFFFFFFFFxF ",
      "  FFFFFF...FFFFFF  ",
      "  FFF.........FFF  ",
      "xxxx...........xxxx",
      "FFFF...........FFFF",
      "xxxx...........xxxx",
      " FF.............FF ",
      " xx...........FFxx ",
      " FF...........xx   ",
      " xx...........FF   ",
      "...............xx  ",
      "...............FF  ",
      "...............x.  " },
    { " kkkkkkk   kkkkkkk ",
      "kkkkkkkkk kkkkkkkkk",
      "kkgkkkkkkkkkkkkkgkk",
      "kkkgkkkkgkgkkkkgkkk",
      " kkkkhhhkkkhhhkkkk ",
      "  kk.hhhh.hhhh.kk  " },
    { "   tt  SSS  tt  FF ",
      "  tFFttSSSttFFtFFt ",
      " ttFFttFSSFttFFttFt",
      "tSSttSSttSSttSSttSS",
      "  ttttttttttttttt  " }
};
const unsigned int wear_colors[7]={ COLRGB(60,70,120),COLRGB(120,50,60),COLRGB(50,46,54),COLRGB(214,200,170),COLRGB(70,110,80),COLRGB(140,90,130),COLRGB(178,120,60) };
const unsigned int ribbon_colors[5]={ COLRGB(200,60,60),COLRGB(80,130,210),COLRGB(240,200,80),COLRGB(236,236,236),COLRGB(130,70,150) };

/* what goes around the neck, from the chin down. W is white and x is the shadow in the folds */
#define NECKNOTHING -1
#define NECKRUFF 0
#define NECKLACE 1
#define NECKJABOT 2
#define NECKSTOCK 3
#define NECKMANTLE 4
#define NECKSCARF 5
#define NECKGOLD 6
#define NECKFUR 7
#define NECKSQUARE 8
#define NECKCORAL 9
#define NECKS 10
#define NECKTOP 14
#define NECKROWS 5
const char* neck_rows[NECKS][NECKROWS]={
    { ".xW...........Wx.",
      "xWxWx.......xWxWx",
      "WxWxWxWxWxWxWxWxW",
      ".WxWxWxWxWxWxWxW.",
      "................." },
    { ".................",
      "....WWW...WWW....",
      "..WWWWWWxWWWWWW..",
      ".WWWWWWWxWWWWWWW.",
      ".xWxWxW.x.WxWxWx." },
    { ".................",
      ".....WWWWWWW.....",
      ".....xWWxWWx.....",
      ".....WxWWWxW.....",
      "......xWxWx......" },
    { ".................",
      ".....kkkkkkk.....",
      ".....kkkkkkk.....",
      "......WxWxW......",
      ".......WWW......." },
    { "nNn...........nNn",
      "NnNnn.......nnNnN",
      "nNnNnNn...nNnNnNn",
      "NnNnNnNnSnNnNnNnN",
      "nNnNn.......nNnNn" },
    { ".................",
      ".....RRRRRRR.....",
      "....WWWsssWWW....",
      "..xWxWWWWWWWxWx..",
      "...xWxWWRWWxWx..." },
    { ".................",
      ".....SSSSSSS.....",
      ".......cSc.......",
      ".....SSSSSSS.....",
      ".......cSc......." },
    { "nN.............Nn",
      "NnN...........NnN",
      ".nNnN.......NnNn.",
      "..NnNnN...NnNnN..",
      "....nNnNnNnNn...." },
    { ".................",
      "...WxWxWxWxWxW...",
      "...WWWWWWWWWWW...",
      "...SSSSSSSSSSS...",
      "................." },
    { "....t.......t....",
      ".....ttttttt.....",
      "......StStS......",
      ".....t.t.t.t.....",
      "................." }
};

/* somebody who was grown before the 1800s got going dresses like it was still going on, and like they never got off the
boat. Anybody born before 1690 is a 1600s person. Everybody else quits keeping up around 45. year is when you're looking
at them, and dress_year is the year their clothes are from */
#define OLDCENTURY 1690
int dress_year(const struct person* p,int year) { return smaller(year,p->born+45); }
int old_dress(const struct person* p,int year) { return p->born<OLDNAMEYEAR&&!is_native(p->origin)&&year-p->born>=4; }

/* which old clothes. Hoods and pointed hats in the 1400s, flat caps in the 1500s, then ruffs, then lace, then wigs */
#define OLDHOODS 0
#define OLDCAPS 1
#define OLDRUFFS 2
#define OLDLACE 3
#define OLDWIGS 4
int old_time(const struct person* p) { return p->born<1480?OLDHOODS:p->born<1553?OLDCAPS:p->born<1622?OLDRUFFS:p->born<OLDCENTURY?OLDLACE:OLDWIGS; }
/* before their families were brought over */
int in_africa(const struct person* p) { return p->origin==BLACKFAMILY&&p->born<1700; }

int older_hat(const struct person* p,int age,int pick) {
    int time=old_time(p);
    if (age<16) { return p->female?(time==OLDHOODS?WEARNOTHING:WEARCOIF):time==OLDHOODS?WEARBOWL:pick<40?WEARFLATCAP:WEARNOTHING; }
    if (p->female) {
        if (time==OLDHOODS) {
            if (p->origin==SLAVIC&&pick<35) { return WEARWREATH; }
            if (age>=50) { return WEARWIMPLE; }
            return pick<(p->origin==FRENCH?45:20)?WEARHENNIN:pick<(p->origin==LOCALFAMILY||p->origin==FRENCH?65:35)?WEARHORNED:pick<65?WEARSCARF:pick<80?WEARNOTHING:WEARWIMPLE;
        }
        switch (p->origin) {
            case LOCALFAMILY: { return time==OLDCAPS?(pick<65?WEARGABLE:WEARFRENCHHOOD):pick<45?WEARFRENCHHOOD:WEARCOIF; }
            case GERMAN: { return time==OLDCAPS&&pick<35?WEARFLATCAP:pick<60?WEARGOLDCAP:WEARCOIF; }
            case IRISH: { return pick<55?WEARHOOD:WEARWIMPLE; }
            case FRENCH: { return pick<75?WEARFRENCHHOOD:WEARCOIF; }
            case SLAVIC: { return pick<40?WEARWREATH:pick<75?WEARSCARF:pick<85?WEARWIMPLE:WEARCOIF; }
        }
        return pick<40?WEARCOIF:pick<65?WEARSCARF:pick<78?WEARWIMPLE:WEARNOTHING;
    }
    if (p->origin==IRISH&&pick<70) { return WEARGLIB; }
    if (p->origin==SLAVIC&&pick<70) { return WEARKOLPAK; }
    if (time==OLDHOODS) { return pick<35?WEARBOWL:pick<70?WEARCHAPERON:WEARPOINTED; }
    if (p->origin==NORDIC&&pick<35) { return WEARKNIT; }
    if (time==OLDCAPS) { return p->origin==GERMAN&&pick<55?WEARSLASHED:pick<80?WEARFLATCAP:WEARBOWL; }
    return pick<60?WEARTALLHAT:pick<85?WEARFLATCAP:WEARNOTHING;
}
int old_hat(const struct person* p,int age) {
    int pick=(p->style*7+p->side[0]%89)%100,first=p->born<OLDCENTURY,late=p->born>=1745;
    if (in_africa(p)) { return age<12?WEARNOTHING:p->female?WEARGELE:pick<45?WEARKUFI:pick<65?WEARTURBAN:WEARNOTHING; }
    if (old_time(p)<OLDLACE&&p->origin!=BLACKFAMILY) { return older_hat(p,age,pick); }
    if (age<16) { return p->female?WEARMOB:pick<40?WEARTRICORNE:WEARNOTHING; }
    if (p->origin==BLACKFAMILY) { return p->female?WEARSCARF:WEARWIDE; }
    if (p->female) {
        switch (p->origin) {
            case GERMAN: { return first?(pick<50?WEARCOIF:WEARGOLDCAP):pick<42?WEARGOLDCAP:pick<76?WEARWINGBOW:WEARMOB; }
            case IRISH: { return pick<65?WEARHOOD:first?WEARCOIF:WEARMOB; }
            case FRENCH: { return first?WEARFONTANGE:pick<70?WEARPOUF:WEARMOB; }
            case SLAVIC: { return pick<55?WEARWREATH:pick<80?WEARSCARF:WEARCOIF; }
        }
        if (first) { return pick<35?WEARPURITAN:WEARCOIF; }
        return pick<(late?20:45)?WEARPOUF:WEARMOB;
    }
    switch (p->origin) {
        case GERMAN: { return first?(pick<60?WEARCAVALIER:WEARFULLWIG):pick<30?WEARTRICORNE:pick<55?WEARTRIWIG:pick<70?WEARMITRE:WEARWIG; }
        case IRISH: { return first?(pick<65?WEARGLIB:WEARCAVALIER):pick<30?WEARGLIB:pick<75?WEARTRICORNE:WEARWIG; }
        case FRENCH: { return first?(pick<60?WEARFULLWIG:WEARCAVALIER):pick<45?WEARTRIWIG:WEARWIG; }
        case SLAVIC: { return WEARKOLPAK; }
    }
    if (first) { return pick<45?WEARPURITAN:pick<75?WEARCAVALIER:WEARFULLWIG; }
    return pick<(late?50:25)?WEARTRICORNE:pick<65?WEARTRIWIG:WEARWIG;
}
int old_neck(const struct person* p) {
    int time=old_time(p),first=p->born<OLDCENTURY,wear=p->origin==BLACKFAMILY?WEARNOTHING:old_hat(p,40);
    if (in_africa(p)) { return NECKCORAL; }
    if (wear==WEARHOOD||wear==WEARWIMPLE) { return NECKNOTHING; }
    if (wear==WEARGLIB) { return NECKMANTLE; }
    if (p->origin==SLAVIC&&!p->female) { return NECKGOLD; }
    if (time==OLDHOODS) { return p->style%3==0?NECKNOTHING:NECKFUR; }
    if (time==OLDCAPS) { return p->female?NECKSQUARE:p->style%3==0?NECKNOTHING:NECKFUR; }
    if (time==OLDRUFFS) { return NECKRUFF; }
    if (first) { return p->origin==GERMAN||p->style%4==0?NECKRUFF:NECKLACE; }
    return p->female?NECKSCARF:p->origin==GERMAN?NECKSTOCK:NECKJABOT;
}
/* gray for the Germans and red for the British, with gold down the front */
unsigned int old_clothes(const struct person* p,int i,int j) {
    const unsigned int cream=COLRGB(232,224,204),black=COLRGB(38,36,44);
    const unsigned int gown[4]={ COLRGB(150,96,92),COLRGB(92,112,136),COLRGB(126,130,88),COLRGB(140,110,66) };
    const unsigned int cloth[6]={ COLRGB(152,40,44),COLRGB(40,76,130),COLRGB(52,104,62),COLRGB(176,132,48),COLRGB(98,58,118),COLRGB(120,84,54) };
    const unsigned int strip[4]={ COLRGB(214,160,40),COLRGB(40,120,70),COLRGB(178,44,40),COLRGB(44,66,140) };
    unsigned int c=COLRGB(96,80,64),other;
    int time=old_time(p);
    if (in_africa(p)) { return i%3==0?strip[(p->style+j/3)%4]:j%3==0?strip[(p->style+i/3+1)%4]:strip[p->style%4]; } /* woven in strips */
    if (time<OLDRUFFS&&p->origin!=BLACKFAMILY) {
        c=cloth[p->style%6];other=cloth[(p->style/6+1+p->style%6)%6];
        if (time==OLDHOODS&&!p->female&&p->style%3==0) { return j<8?c:other==c?cream:other; } /* one color on each side */
        if (time==OLDHOODS) { return j%4==0?shade(c):c; }
        if (p->female) { return i==20?GOLD:j==5||j==11?GOLD:j%4==0?shade(c):c; }
        return p->origin==GERMAN||p->style%2?((i+j)%3==0?(other==c?cream:other):c):j==5||j==11?black:c; /* the other color shows through the slashes */
    }
    switch (p->origin) {
        case LOCALFAMILY: { c=COLRGB(186,36,40);break; }
        case GERMAN: { c=COLRGB(116,120,128);break; }
        case IRISH: { c=COLRGB(36,100,60);break; }
        case FRENCH: { c=COLRGB(44,66,140);break; }
        case SLAVIC: { c=COLRGB(136,30,52);break; }
        case NORDIC: { c=COLRGB(48,92,132);break; }
    }
    if (p->female) {
        if (old_hat(p,40)==WEARHOOD) { return wear_colors[p->style%7]; }
        if (p->style%2) { c=gown[(p->style/2)%4]; }
        if (j>=7&&j<=9) { return i%2?ribbon_colors[(p->style/7)%5]:cream; }
        return j%4==0?shade(c):c;
    }
    if (p->born<OLDCENTURY) { return j==8?GOLD:p->style%3==0&&p->origin!=LOCALFAMILY?(j%3==0?c:black):j%3==0?cream:c; } /* slashes in the sleeves */
    if (p->origin==SLAVIC) { return i>=20?GOLD:j>=6&&j<=10&&i%2?GOLD:c; }
    if (j>=6&&j<=10) { return j==8&&i%2?GOLD:cream; } /* a long vest */
    if (j==5||j==11) { return GOLD; }
    return i%2&&(j==4||j==12)?GOLD:c;
}

/* families dress like the old country at first. Every year more of them buy the same clothes as everybody else. The
Germans hang on to their flannel the longest */
int dresses_plain(const struct person* p,int year) {
    int pick=(p->style*11+p->side[1]%83)%100,since=year-(p->origin==FRENCH?1845:p->origin==GERMAN?1895:1875);
    return p->origin==LOCALFAMILY||p->origin==BLACKFAMILY||pick<since*2;
}

/* Under half of the men bother with a hat */
int man_wear(const struct person* p,int year) {
    int pick=(p->style*7+p->side[0]%89)%100,age=year-p->born;
    if (is_native(p->origin)||age<4) { return WEARNOTHING; }
    year=dress_year(p,year);
    if (age<16) { return year>=1890&&pick<40?WEARCAP:WEARNOTHING; }
    if (dresses_plain(p,year)) {
        if (year<1850) { return pick<20?WEARTOP:pick<42?WEARWIDE:WEARNOTHING; }
        if (year<1885) { return pick<26?WEARWIDE:pick<34?WEARTOP:pick<44?WEARBOWLER:WEARNOTHING; }
        return pick<18?WEARWIDE:pick<34?WEARBOWLER:pick<44?WEARCAP:pick<50?WEARSTRAW:WEARNOTHING;
    }
    switch (p->origin) {
        case GERMAN: { return pick<34?WEARFELT:WEARNOTHING; }
        case IRISH: { return pick<40?WEARCAP:WEARNOTHING; }
        case FRENCH: { return pick<45?(year<1850?WEARTOQUE:WEARBERET):WEARNOTHING; }
        case NORDIC: { return pick<30?WEARKNIT:WEARNOTHING; }
        case SLAVIC: { return pick<36?WEARFUR:WEARNOTHING; }
    }
    return WEARNOTHING;
}
/* what everybody else wore, by the year. A tall white collar and a tailcoat, then a black coat and a vest, then a suit
and a skinny tie or a farmer's overalls. The women went from pale dresses to dark ones with a white collar to white
blouses with a bow */
unsigned int plain_clothes(const struct person* p,int year,int age,int i,int j,unsigned int c) {
    const unsigned int cream=COLRGB(232,224,204),black=COLRGB(38,36,44),denim=COLRGB(62,88,140);
    const unsigned int pale[4]={ COLRGB(226,214,190),COLRGB(198,212,226),COLRGB(230,200,204),COLRGB(206,220,190) };
    const unsigned int dark[4]={ COLRGB(92,48,58),COLRGB(48,62,96),COLRGB(66,82,58),COLRGB(94,72,52) };
    int middle=j>=7&&j<=9,look=p->style%3;
    if (p->female) {
        if (year<1832) { return i==18&&j>3&&j<13?coats[p->style%6]:pale[p->style%4]; }
        if (year<1886) { return i<=17&&j>=6&&j<=10?WHITE:(i+j*2)%5==0?shade(shade(dark[p->style%4])):dark[p->style%4]; }
        if (year<1916) { return i>=17&&i<=18&&(j==7||j==9||(j==8&&i==17))?ribbon_colors[(p->style/7)%5]:j%4==0&&i>=18?COLRGB(208,206,212):COLRGB(240,240,238); }
        return i<=18&&(j==5||j==11||j==6||j==10)?cream:(p->style%2)?pale[p->style%4]:coats[p->style%6];
    }
    if (age<14) { return year>=1890?(i==17&&j>=6&&j<=10?WHITE:c):c; }
    if (year<1840) { return middle?(i<=18?WHITE:c):look==0?black:look==1?COLRGB(74,56,44):COLRGB(44,58,92); }
    if (year<1890) {
        if (look==2) { return c; }
        if (look==0) { c=(p->style>>3)%2?COLRGB(44,48,72):COLRGB(74,56,44);return j==8?black:middle?WHITE:c; }
        return j==8?black:middle||j<4||j>12?cream:COLRGB(104,72,46);
    }
    if (look==2) { return j==4||j==5||j==11||j==12||i>=19?denim:(i+j)%3==0?COLRGB(196,188,170):cream; }
    c=look==0?COLRGB(64,66,76):(p->style>>3)%2?COLRGB(110,92,70):COLRGB(44,48,72);
    return j==8?ribbon_colors[(p->style/7)%5]:middle?WHITE:(p->style>>4)%2&&j%3==0?shade(c):c;
}

/* a dot of somebody's shirt. i and j are the row and column, and c is the coat they'd have had */
unsigned int shirt_color(const struct person* p,int year,int i,int j,unsigned int c) {
    const unsigned int cream=COLRGB(232,224,204),black=COLRGB(38,36,44),red=COLRGB(178,44,40);
    int middle=j>=7&&j<=9,look=p->style%3,age=year-p->born;
    if (age<4) { return c; }
    if (old_dress(p,year)) { return old_clothes(p,i,j); }
    year=dress_year(p,year);
    if (dresses_plain(p,year)) { return plain_clothes(p,year,age,i,j,c); }
    switch (p->origin) {
        case GERMAN: {
            /* flannel, with suspenders later on. The women have an apron over it, and then a white blouse */
            c=look==0?red:look==1?COLRGB(48,104,66):COLRGB(52,78,140);
            if (p->female&&j>=5&&j<=11&&i>16) { return year<1886?cream:j==8&&i==17?ribbon_colors[(p->style/7)%5]:COLRGB(240,240,238); }
            if (!p->female&&year>=1860&&(j==5||j==11)) { return black; }
            if (j%4==0&&i==17) { return black; }
            return (j%4==0||i==17)?shade(shade(c)):c;
        }
        case IRISH: {
            c=look==0?COLRGB(36,120,62):look==1?COLRGB(60,104,52):COLRGB(28,92,72);
            if (p->female) { return year>=1886&&j>=6&&j<=10?COLRGB(240,240,238):(i+j)%4==0?shade(c):c; } /* a wool shawl */
            if (year>=1860) { return j==8?c:middle||j<4||j>12?cream:COLRGB(92,70,50); } /* a brown vest and a green tie */
            return middle||j<4||j>12?cream:c;
        }
        case FRENCH: {
            if (i==16&&(!p->female||look==0)) { return red; } /* a neckerchief */
            if (year>=1835&&!p->female) { return j%3==0?COLRGB(50,78,130):COLRGB(74,106,166); } /* a blue work shirt */
            if (year>=1835) { return j%2?cream:COLRGB(96,122,176); }
            return i==17?COLRGB(40,58,120):cream;
        }
        case NORDIC: {
            c=look==0?COLRGB(60,92,150):look==1?COLRGB(150,46,52):COLRGB(96,104,116);
            if (year>=1895&&(j<5||j>11)) { return black; } /* a store coat over the sweater */
            return i==17&&j%2?WHITE:c;
        }
        case SLAVIC: {
            if (middle) { return (i+j)%2?red:cream; }
            if (year>=1900) { return COLRGB(58,56,66); }
            return j<4||j>12?cream:look==0?black:look==1?COLRGB(100,40,60):COLRGB(70,60,40);
        }
    }
    return c;
}

/* bonnets first, then little hats with feathers. From the 1890s they're as big as a wagon wheel with a garden on top, and
after the war in Europe they shrink again. A lot of women don't wear anything */
int head_wear(const struct person* p,int year) {
    int age=year-p->born,pick=(p->style*5+p->side[1]%97)%10,grand;
    if (old_dress(p,year)) { return old_hat(p,age); }
    if (!p->female) { return man_wear(p,year); }
    if (age<4||is_native(p->origin)) { return WEARNOTHING; }
    year=dress_year(p,year);grand=year>=1890&&year<1916;
    if (age<14) { return grand&&pick<4?WEARPICTURE:pick<4?WEARBOW:pick<6?(year<1890?WEARBONNET:WEARBOW):pick<7?WEARSTRAW:WEARNOTHING; }
    if (p->origin==SLAVIC&&pick<5&&!dresses_plain(p,year)) { return WEARSCARF; }
    if (grand) { return pick<4?WEARGRAND:pick==4?WEARPICTURE:pick==5?WEARSTRAW:pick==6?WEARBOW:pick==7&&age>=60?WEARBONNET:WEARNOTHING; }
    if (year>=1916) { return pick<4?WEARCLOCHE:pick==4?WEARSTRAW:pick==5?WEARFLOWERS:WEARNOTHING; }
    switch (pick) {
        case 0: case 1: { return year>=1870?WEARPLUME:WEARBONNET; }
        case 2: { return year>=1850?WEARFLOWERS:WEARBONNET; }
        case 3: { return year>=1840?WEARSTRAW:WEARBONNET; }
        case 4: { return year<1870?WEARBONNET:WEARFLOWERS; }
        case 5: { return WEARSCARF; }
        case 6: { return WEARBOW; }
    }
    return WEARNOTHING;
}

/* ─── mustaches ─────────────────────────────────────────────────── */

/* some men do something about theirs. Which one goes by the year and where their family is from. h is hair, H is darker
hair, d is a thin line and S is a gold ring */
#define STACHENONE 0
#define STACHEKAISER 1
#define STACHEGRENADIER 2
#define STACHEHANDLEBAR 3
#define STACHECURLS 4
#define STACHEWALRUS 5
#define STACHEDROOP 6
#define STACHEHORSESHOE 7
#define STACHEBRAIDS 8
#define STACHEPENCIL 9
#define STACHECHOPS 10
#define STACHEIMPERIAL 11
#define STACHES 12
#define STACHETOP 8
#define STACHEROWS 11
struct stache { const char* name;const char* about;const char* rows[STACHEROWS]; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct stache stache_table[STACHES]={
    { "","", { NULL } },
    { "Kaiser mustache","The ends point straight up. There's wax in it, and a little pride.", {
        "h...............h","hh.............hh",".hh...........hh.","..hh.........hh..",
        "...hhhh.h.hhhh..." } },
    { "Grenadier mustache","It goes past his ears. In the old army they measured these.", {
        ".hh...........hh.","h..h.........h..h","h...............h","hhh...........hhh",
        ".hhhhhhhhhhhhhhh.","....hhh...hhh...." } },
    { "Handlebar mustache","He could hang a coat on it.", {
        ".................",".................","h...............h","hh.............hh",
        ".hhhhhh.h.hhhhhh." } },
    { "Curled mustache","Two perfect circles. He does it with a warm spoon.", {
        ".................",".hh...........hh.","h..h.........h..h","h...............h",
        ".hh.hhhh.hhhh.hh." } },
    { "Walrus mustache","Nobody has seen his mouth in years. There's soup in there.", {
        ".................",".................",".................","....hhhh.hhhh....",
        "...hhhhhhhhhhh...","...hhhhhhhhhhh...","....hhh...hhh...." } },
    { "Long Polish mustache","It hangs down past the chin, like his grandfather's and that man's horse's.", {
        ".................",".................",".................","......hhhhh......",
        "....hhhhhhhhh....","...hhh.....hhh...","...hh.......hh...","...hh.......hh...",
        "...hh.......hh...","....h.......h...." } },
    { "Horseshoe mustache","Down one side and down the other. For luck, he says.", {
        ".................",".................",".................","......hhhhh......",
        "....hhhhhhhhh....","....hh.....hh....","....hh.....hh....","....hh.....hh....",
        "....hh.....hh...." } },
    { "Braided mustache","Two braids with a ring on each. His mother does them on Sundays.", {
        ".................",".................",".................","......hhhhh......",
        "....hhhhhhhhh....","...hhh.....hhh...","...hh.......hh...","...HH.......HH...",
        "...hh.......hh...","...SS.......SS...","...hh.......hh..." } },
    { "Pencil mustache","It takes him an hour every morning, and you have to stand close to see it.", {
        ".................",".................",".................",".................",
        ".....ddd.ddd....." } },
    { "Mustache and sideburns","It starts at one ear, goes under his nose and ends at the other ear.", {
        "..hh.........hh..","..hhh.......hhh..","..hhh.......hhh..","..hhhhh.h.hhhhh..",
        "...hhhhhhhhhhh...","....hhh...hhh...." } },
    { "Imperial mustache","Waxed points and a tuft on the chin, like the emperor of France.", {
        ".................",".................","..h...........h..","...hh.......hh...",
        "....hhhhhhhhh....",".................","........h........",".......hhh.......",
        ".......hhh.......","........h........" } }
};
/* End comma spacing override */

/* what he does with it. 200 kinds of men, and most of them just have a mustache */
int stache_of(const struct person* p,int year) {
    int age=year-p->born,pick=(p->side[0]/7+p->style*13)%200,old=p->born<OLDNAMEYEAR;
    if (p->female||age<20||!gene_copies(p,GENEBEARD)||is_native(p->origin)) { return STACHENONE; }
    switch (p->origin) {
        case GERMAN: {
            if (old||year<1840) { return pick<(old?26:18)&&p->born>=OLDCENTURY?STACHEGRENADIER:STACHENONE; }
            if (year<1871) { return pick<12?STACHEGRENADIER:pick<30?STACHECHOPS:STACHENONE; }
            if (year<1919) { return pick<34?STACHEKAISER:pick<44?STACHEWALRUS:pick<50?STACHECHOPS:STACHENONE; }
            return pick<12?STACHEKAISER:pick<34?STACHECURLS:pick<44?STACHEPENCIL:STACHENONE;
        }
        case SLAVIC: {
            if (year<1900) { return pick<(old?70:45)?STACHEDROOP:STACHENONE; }
            return pick<22?STACHEDROOP:pick<36?STACHEWALRUS:year>=1915&&pick<50?STACHECURLS:STACHENONE;
        }
        case NORDIC: {
            if (year<1880) { return pick<20?STACHEBRAIDS:pick<30?STACHEWALRUS:STACHENONE; }
            return pick<8?STACHEBRAIDS:pick<36?STACHEWALRUS:year>=1915&&pick<48?STACHECURLS:STACHENONE;
        }
        case FRENCH: {
            if (old||year<1848) { return !old&&pick<12?STACHEIMPERIAL:STACHENONE; }
            if (year<1885) { return pick<46?STACHEIMPERIAL:STACHENONE; }
            return pick<(year<1915?34:42)?STACHECURLS:year>=1915&&pick<62?STACHEPENCIL:pick<48?STACHEIMPERIAL:STACHENONE;
        }
    }
    if (old||year<1850) { return STACHENONE; }
    if (year<1880) { return pick<22?STACHECHOPS:pick<36?STACHEWALRUS:pick<44?STACHEHORSESHOE:STACHENONE; }
    if (year<1914) { return pick<26?STACHEHANDLEBAR:pick<42?STACHEWALRUS:pick<48?STACHEHORSESHOE:STACHENONE; }
    return pick<28?STACHECURLS:pick<44?STACHEPENCIL:pick<50?STACHEHANDLEBAR:STACHENONE;
}

/* ─── what makes a face somebody's ──────────────────────────────── */

#define FACEROWS 21
#define FACECOLS 17
char face_grid[FACEROWS][FACECOLS+1];

/* the same skin with more blood in it */
unsigned int mix_red(unsigned int c) { return (c&0xff0000)|((((c&0xff00)*3)>>2)&0xff00)|((((c&0xff)*3)>>2)&0xff); }

/* a dot on the face. It only goes on skin, so hair and hats stay on top */
void face_dot(int i,int j,char dot) {
    char* at=&face_grid[i][j];
    if (*at=='s'||*at=='o'||*at=='m'||*at=='b') { *at=dot; }
}
/* the skin from j to last */
void face_line(int i,int j,int last,char dot) { for (;j<=last;j++) { face_dot(i,j,dot); } }

/* makes a row of the face wider on both sides, or narrower */
void face_widen(int i,int more) {
    char* row=face_grid[i];
    int left=0,right=FACECOLS-1,j;
    while (left<8&&row[left]==' ') { left++; }
    while (right>8&&row[right]==' ') { right--; }
    if (row[left]=='h'||row[right]=='h') { return; }
    if (more>0) {
        for (j=1;j<=more;j++) { if (left-j>=0) { row[left-j]='s'; } if (right+j<FACECOLS) { row[right+j]='s'; } }
        row[left]=row[right]='s';
    } else { for (j=0;j<-more;j++) { row[left+j]=row[right-j]=' '; } }
    row[bigger(left-more,0)]=row[smaller(right+more,FACECOLS-1)]='o';
}

/* eyes, brows, mouths, noses and everything age does. v is a number that stays the same all their life, and it's
different for everybody. How wide the face is, a big nose, heavy brows and a gap in the teeth come from their parents */
void face_details(const struct person* p,int year,int bond) {
    int age=year-p->born,v=p->side[0]%211+p->side[1]%197+p->style*3,mark=face_mark(p,year),i,j;
    int wide=hidden_copies(p,HIDFACE)+hidden_copies(p,HIDFACE+1)-2,look=v%5,brow=(v/5)%6,mouth=(v/7)%7,nose=(v/11)%4;
    int happy=bond>=3||p->mood>=MOODHIGH,cross=p->mood<MOODLOW,hairless=born_shows(p,BORNHAIRLESS,year);

    /* the jaw. Babies are all round */
    if (age<6) { wide=1; }
    if (mark==MARKROUND) { for (i=9;i<=14;i++) { face_widen(i,i==9?1:2); } }
    else if (wide>0) { for (i=wide>1?10:11;i<=14;i++) { face_widen(i,1); } }
    else if (wide<0) { for (i=wide<-1?10:12;i<=13;i++) { face_widen(i,-1); } }

    if (rare_copies(p,RAREJAW)==2&&age>=14) { for (i=13;i<=14;i++) { face_widen(i,1); } }
    if (rare_copies(p,RARECHIN)&&age>=8) { face_dot(14,8,'m'); }
    if (rare_copies(p,RAREPEAK)&&age>=8) { for (i=4;i<=5;i++) { if (face_grid[i][8]=='s') { face_grid[i][8]='h'; } } }

    /* from the big set of genes. The ears first */
    if (born_with(p,BORNJUGEARS)) { face_grid[8][0]=face_grid[8][16]=face_grid[9][0]=face_grid[9][16]='o'; }
    if (born_with(p,BORNPOINTS)) { face_grid[7][1]=face_grid[7][15]='o'; }
    if (born_with(p,BORNSMALLCHIN)&&age>=6) { face_widen(14,-1); }
    if (born_with(p,BORNCOWLICK)&&age>=3&&!hairless&&face_grid[1][11]=='h') { face_grid[0][12]=face_grid[0][13]='h'; }

    /* the nose */
    for (i=9;i<=11;i++) { face_line(i,7,10,'s'); }
    if (nose==0) { face_dot(10,9,'m');face_line(11,8,9,'m'); }
    if (nose==1) { face_line(11,7,9,'m'); }
    if (nose==2) { face_dot(9,8,'m');face_dot(10,8,'m');face_line(11,8,9,'m'); }
    if (nose==3) { face_dot(10,8,'m');face_line(11,7,8,'m'); }
    if (hidden_copies(p,HIDNOSE)&&age>=10) { face_dot(9,9,'m');face_line(10,8,9,'m');face_line(11,7,10,'m'); }

    /* where they're looking */
    if (look==1) { face_grid[8][5]=face_grid[8][10]='e';face_grid[8][6]=face_grid[8][11]='w';face_grid[9][5]=face_grid[9][10]='b';face_grid[9][6]=face_grid[9][11]='w'; }
    if (look==2) { face_grid[8][5]=face_grid[8][10]='w';face_grid[8][6]=face_grid[8][11]='e';face_grid[9][5]=face_grid[9][10]='w';face_grid[9][6]=face_grid[9][11]='b'; }
    if (look==3) { face_line(8,5,6,'o');face_line(8,10,11,'o');for (j=5;j<=11;j++) { if (face_grid[8][j]=='w'||face_grid[8][j]=='e') { face_grid[8][j]='o'; } } } /* half asleep */
    if (mark==MARKLAZY) { face_grid[8][5]='e';face_grid[8][6]='w';face_grid[9][5]='b';face_grid[9][6]='w';face_grid[8][10]='w';face_grid[8][11]='e';face_grid[9][10]='w';face_grid[9][11]='b'; }

    /* the brows go with the hair, and they don't have to match */
    face_line(6,4,12,'s');face_line(7,4,12,'s');
    if (cross) { brow=1; }
    if (brow==0) { face_line(6,5,6,'d');face_line(6,10,11,'d'); }
    if (brow==1) { face_dot(6,5,'d');face_dot(7,6,'d');face_dot(6,11,'d');face_dot(7,10,'d'); }
    if (brow==2) { face_dot(7,5,'d');face_dot(6,6,'d');face_dot(7,11,'d');face_dot(6,10,'d'); }
    if (brow==3) { face_line(7,5,6,'d');face_line(6,10,11,'d'); }
    if (brow==4) { face_line(6,4,6,'d');face_line(6,10,12,'d'); }
    if (brow==5) { face_line(6,5,6,'d');face_dot(6,10,'d');face_dot(7,11,'d'); }
    if (hidden_copies(p,HIDBROWS)==2&&age>=14) { face_line(6,4,6,'d');face_line(6,10,12,'d');face_line(7,5,6,'d');face_line(7,10,11,'d'); }
    if (mark==MARKUNIBROW) { face_line(6,5,11,'d');face_dot(7,8,'d'); }

    /* the mouth goes with their mood, and then with whatever face they always make */
    face_line(12,5,11,'s');face_line(13,6,10,'s');
    if (cross) { face_line(12,7,9,'b');face_dot(13,6,'b');face_dot(13,10,'b'); }
    else if (happy&&mouth<3) { face_line(12,6,10,'b');face_line(13,7,9,'w'); }
    else if (happy) { face_dot(12,6,'b');face_dot(12,10,'b');face_line(13,7,9,'b'); }
    else if (mouth==1) { face_dot(12,10,'b');face_line(13,7,9,'b'); }
    else if (mouth==2) { face_line(13,7,8,'b'); }
    else if (mouth==3) { face_line(13,6,10,'b'); }
    else if (mouth==4) { face_line(13,7,9,'b');face_dot(14,8,'m'); }
    else if (mouth==5) { face_dot(12,6,'b');face_line(13,7,9,'b'); }
    else if (mouth==6) { face_line(12,7,9,'P');face_line(13,7,9,'b'); }
    else { face_line(13,7,9,'b'); }
    if (hidden_copies(p,HIDGAP)==2&&age>=8&&!cross) { face_dot(13,8,'w'); }
    if (mark==MARKCROOKED) { face_line(12,5,11,'s');face_line(13,6,10,'s');face_line(12,9,10,'b');face_line(13,7,8,'b');face_dot(14,6,'b');face_dot(9,11,'o'); }
    if (mark==MARKTEETH) { face_line(12,6,10,'b');face_line(13,6,10,'b');face_dot(12,7,'w');face_dot(12,10,'w'); }

    if (born_with(p,BORNLIPS)&&age>=6) { face_line(14,7,9,'P'); }
    if (born_shows(p,BORNOVERBITE,year)&&!cross) { face_line(14,7,8,'w'); }
    if (born_with(p,BORNSPLITLIP)) { face_dot(11,7,'q');face_dot(12,7,'q'); }
    if (born_with(p,BORNLASHES)) { face_dot(7,4,'b');face_dot(7,12,'b'); }
    if (born_with(p,BORNDROOP)) { j=v%2?10:5;face_grid[8][j]=face_grid[8][j+1]='o'; }
    if (hairless) { for (i=6;i<=7;i++) { for (j=4;j<=12;j++) { if (face_grid[i][j]=='d') { face_grid[i][j]='s'; } } } }

    /* red cheeks, a mole, and whatever the years did */
    if (age<14||(v/13)%5==0) { face_dot(11,4,'p');face_dot(11,12,'p'); }
    if (hidden_copies(p,HIDDRINK)==2&&age>=30) { face_line(11,8,9,'p'); }
    if ((v/17)%9==0) { face_dot(v%2?12:11,v%2?5:12,'n'); }
    if (born_shows(p,BORNMOLES,year)) { face_dot(10,12,'n');face_dot(13,5,'n');face_dot(5,9,'n'); }
    if (born_with(p,BORNCOFFEE)) { face_line(12,v%2?4:11,v%2?5:12,'f'); }
    if (born_shows(p,BORNROSY,year)) { face_line(10,4,5,'p');face_line(10,11,12,'p');face_line(11,4,5,'p');face_line(11,11,12,'p');face_line(11,7,9,'p'); }
    if (born_shows(p,BORNPATCHES,year)) { face_line(6,10,12,'F');face_line(7,11,12,'F');face_line(12,4,5,'F');face_dot(13,5,'F'); }
    if (born_shows(p,BORNGOITER,year)) { for (j=5;j<=11;j++) { face_grid[15][j]=j==5||j==11?'o':'s'; } face_line(14,6,10,'s');face_grid[14][5]=face_grid[14][11]='o';face_dot(15,8,'m'); }
    if (!p->female&&!is_native(p->origin)&&age>=20&&(v/19)%4==0) { for (i=12;i<=14;i++) { for (j=4;j<=12;j++) { if ((i+j)%2&&face_grid[i][j]=='s') { face_dot(i,j,'o'); } } } }
    if (age>=45) { face_dot(10,5,'o');face_dot(10,11,'o'); }
    if (age>=55) { face_line(5,6,10,'o');face_dot(12,4,'o');face_dot(12,12,'o'); }
    if (age>=68) { face_dot(10,6,'o');face_dot(10,10,'o');face_dot(11,5,'o');face_dot(11,11,'o'); }

    j=v%2?10:5; /* which side */
    if (mark==MARKCLOUDY) { for (i=8;i<=9;i++) { face_grid[i][j]=face_grid[i][j+1]='y'; } }
    if (mark==MARKPATCH) {
        face_line(6,3,13,'k');
        for (i=7;i<=9;i++) { face_grid[i][j]=face_grid[i][j+1]='k'; }
        face_dot(8,j-1,'k');face_dot(8,j+2,'k');
    }
    if (mark==MARKRASH) { for (i=9;i<=14;i++) { for (j=3;j<=13;j++) { if ((i*7+j*5+v)%4==0&&face_grid[i][j]=='s') { face_dot(i,j,'p'); } } } }
    if (mark==MARKSTAIN) { for (i=5;i<=10;i++) { face_line(i,j-1+(i==5),j+2-(i==10),'q'); } }
}

int portrait_high=19; /* the big ones go 2 rows further down, so you can see the top of the shirt */
void portrait(int x,int y,int s,const struct person* p,int year,int bond) {
    const char* rows[]={
        "      hhhhh      ","    hhhhhhhhh    ","   hhhHHHHhhhh   ",
        "  hhhhhhhhhhhhh  ","  hhhhssssshhhh  ","  hhssssssssshh  ",
        "  hhssbbsssbssh  ","  hsssssssssssh  "," oshswesssewshso ",
        " ossswbsssbwssso ","  osssssmssssso  ","   ssssssmmsss   ",
        "   ossssssssso   ","    ossbbbssm    ","     osssssm     ",
        "      msssm      ","    ccwssswcc    ","  cccccwSwccccc  ",
        " cccCcccccccCccc ","cccCcccccccccCccc","cccCcccccccccCccc"};
    int i,j,age=year-p->born,h=hair_color(p),skin=feature(p,SKIN);
    unsigned int col,c=coats[p->style%6],hair=age>=gray_age(p)?COLRGB(196,188,166):hair_colors[h];
    int native=is_native(p->origin),black=p->origin==BLACKFAMILY,stache=stache_of(p,year),shaved=old_dress(p,year)&&old_time(p)==OLDHOODS&&p->style%4,beard=!native&&!stache&&!shaved&&face_hair(p,age)==FACEBEARD,style=(p->style>>5)%3,bald=native?0:baldness(p,age),build=body_build(p,age);
    unsigned int face=native?native_skin[skin%3]:black?black_skin[skin%3]:complexions[skin],eye=eyes[eye_color(p)];
    int chops=p->origin==LOCALFAMILY&&!p->female&&age>=25&&year<1890&&p->born>=1745&&p->style%4==1&&face_hair(p,age)==FACEBARE&&!stache;
    int wear=head_wear(p,year),neck=old_dress(p,year)?old_neck(p):NECKNOTHING;
    int pointed=neck!=NECKNOTHING&&!p->female&&p->born<OLDCENTURY&&old_time(p)>=OLDRUFFS&&p->origin!=BLACKFAMILY&&age>=20&&!stache&&p->style%4; /* a little beard like a king's */
    int blue=born_with(p,BORNBLUE),pale=born_with(p,BORNPALE),streak=!pale&&(born_with(p,BORNSTREAK)||born_with(p,BORNPIEBALD)||born_with(p,BORNBLUEEYES)),odd=born_with(p,BORNODDEYE);
    int hairless=born_shows(p,BORNHAIRLESS,year),furry=!hairless&&born_with(p,BORNHAIRY),brittle=born_with(p,BORNBRITTLE);
    const char* under=build==0?" ccCcccccccccCcc ":"cccCcccccccccCccc"; /* more shirt, for as far down as it goes */
    if (native) {
        /* long black hair in two braids, a beaded band and beadwork on a hide shirt, or on a cloth one from the trading post later */
        c=year<1850?COLRGB(170,122,70):p->style%2?COLRGB(56,74,120):COLRGB(120,48,52);style=0;
        if (age<gray_age(p)) { hair=hair_colors[4]; }
    }
    if (blue) { face=COLRGB(142,168,214); }
    if (pale) { hair=COLRGB(240,236,226);eye=COLRGB(150,190,220); }
    if (born_with(p,BORNBLUEEYES)) { eye=COLRGB(90,176,250); }
    if (born_with(p,BORNNORING)) { eye=COLRGB(34,28,32); }
    if (hairless) { bald=2;stache=STACHENONE;beard=chops=pointed=0; }
    if (hidden_copies(p,HIDEARS)==2) { rows[8]="osshswesssewshsso";rows[9]="osssswbsssbwsssso"; }
    if (copies(p,CURL)==2||born_with(p,BORNWOOLLY)) { rows[1]="   hhHhhHhhHhh   ";rows[4]=" hhhshshshsshhh  "; }
    else if (!copies(p,CURL)) { rows[4]="  hhhssssssshhh  "; }
    if (p->female&&style==1) { rows[0]="    hhhh hhhh    ";rows[2]="  hhhhHH HHhhhh  ";rows[4]=" hhhhhhssshhhhhh "; }
    if (p->female&&style==2) { rows[0]="   hhhHHHhhh     ";rows[4]="  hhhhhhhssshhh  ";rows[5]="  hhhhssssssshh  "; }
    if (!p->female&&style==1&&age>40) { rows[1]="    hhhhhhhhh    ";rows[4]="  hhssssssssshh  "; }
    if (bald==1) { rows[0]="                 ";rows[1]="     sssssss     ";rows[2]="   hsssssssssh   ";rows[3]="  hhsssssssssh   "; }
    if (bald==2) { rows[0]=rows[1]="                 ";rows[2]="     sssssss     ";rows[3]="   sssssssssss   ";rows[4]="  sssssssssssss  "; }
    if (build==2) { rows[17]=" cccccwSwcccccc  ";rows[18]="cccCcccccccCccccc"; }
    if (build==0) { rows[17]="   ccccwSwcccc   ";rows[18]="  ccCcccccccCcc  "; }
    if (build==0) { rows[19]=rows[20]=" ccCcccccccccCcc "; }
    /* the shirt sits fuller on some women. You only see the top of it */
    if (figure(p,age)==1) { rows[19]="ccCcccccccccccCcc";rows[20]="ccCcccccCcccccCcc"; }
    if (figure(p,age)==2) { rows[19]="ccCcccccCcccccCcc";rows[20]="cCcccccCCCcccccCc"; }
    if (native) {
        rows[0]="       hhh       ";rows[1]="    hhhhhhhhh    ";rows[2]="   hhhhHhHhhhh   ";rows[3]="  hhhhhhHhhhhhh  ";
        rows[4]="  tBtBtBtBtBtBt  ";rows[5]="  hhssssssssshh  ";
        rows[16]="    ccBsssBcc    ";rows[17]="  ccccBtBtBcccc  ";
    }
    if (age<4) { rows[0]="                 ";rows[1]="      hhhhh      "; }
    if (hairless) { rows[0]=rows[1]="                 ";rows[2]="     sssssss     ";rows[3]="   sssssssssss   ";rows[4]=rows[5]="  sssssssssssss  "; }
    for (i=0;i<FACEROWS;i++) { copy_string(face_grid[i],rows[i]);if (hairless) { for (j=0;j<FACECOLS;j++) { if (face_grid[i][j]=='h'||face_grid[i][j]=='H') { face_grid[i][j]='s'; } } } }
    face_details(p,year,bond);
    if (!native&&!stache&&!shaved&&face_hair(p,age)==FACEMUSTACHE) { for (j=5;j<=11;j++) { if (face_grid[12][j]!=' ') { face_grid[12][j]='h'; } } }
    for (i=0;i<portrait_high;i++) {
        for (j=-1;j<18;j++) {
            char q=(j<0||j>16)?' ':i<FACEROWS?face_grid[i][j]:under[j];
            if (native&&!hairless&&i>=6&&i<=17&&((j>=1&&j<3)||(j>13&&j<=15))) { q=i==15?'t':i==17&&(j==1||j==15)?' ':'h'; }
            if (!native&&!hairless&&p->female&&i>=7&&i<=(style==0?16:style==1?12:14)&&((j>=1&&j<3)||(j>13&&j<=15))) { q='h'; }
            if (furry&&i>=9&&i<=13&&(j==3||j==4||j==12||j==13)&&q!=' ') { q='h'; }
            if (!hairless&&p->female&&style==2&&i>=14&&i<=18&&(j==2||j==3)) { q=(i==17?'c':'h'); }
            if (p->female&&style==1&&i==11&&(j==2||j==14)) { q='w'; }
            if (beard&&i>=12&&i<=14&&(q=='o'||q=='m'||(i==14&&q=='s'))) { q='h'; }
            if (beard&&i==15&&j>=6&&j<=10) { q='h'; }
            if (beard&&i>=9&&i<=12&&(j==3||j==13)) { q='h'; }
            if (wear>=WEARGRAND) { if (i<WEARROWS&&wear_rows[wear][i]!=NULL&&wear_rows[wear][i][j+1]!='.') { q=wear_rows[wear][i][j+1]; } }
            else if (j>=0&&j<=16&&i<WEARROWS&&wear!=WEARNOTHING&&wear_rows[wear][i]!=NULL&&wear_rows[wear][i][j]!='.') { q=wear_rows[wear][i][j]; }
            if (neck!=NECKNOTHING&&j>=0&&j<=16&&i>=NECKTOP&&i<NECKTOP+NECKROWS&&neck_rows[neck][i-NECKTOP][j]!='.') { q=neck_rows[neck][i-NECKTOP][j]; }
            if (pointed&&((i==12&&j>=6&&j<=10)||(i==14&&j>=7&&j<=9)||(i==15&&j==8))) { q='h'; }
            if (stache&&j>=0&&j<=16&&i>=STACHETOP&&i<STACHETOP+STACHEROWS&&stache_table[stache].rows[i-STACHETOP]!=NULL&&stache_table[stache].rows[i-STACHETOP][j]!='.') { q=stache_table[stache].rows[i-STACHETOP][j];q=q=='h'?'j':q=='H'?'d':q; } /* a little darker than the hair, so you can see it */
            if (!p->female&&i>=16&&q=='c'&&(j%4==0||(style&&i==18))) { q='C'; }
            if (chops&&i>=8&&i<=11&&(j==3||j==13)) { q='h'; }
            if (p->scar&&i>=9&&i<=12&&j==22-i) { q='r'; }
            if (!p->scar&&copies(p,FRECKLE)==2&&i==11&&(j==4||j==6||j==10||j==12)) { q='f'; }
            if (p->origin==IRISH&&copies(p,FRECKLE)&&i==10&&(j==4||j==5||j==11||j==12)) { q='f'; }
            if (i==13&&copies(p,DIMPLE)==2&&(j==5||j==11)) { q='m'; }
            if (streak&&(q=='h'||q=='H')&&i<=6&&(j==5||j==6)) { q='W'; }
            switch(q) {
                case 'h': col=hair;break;
                case 'H': col=age>=48?GRAY:shade(hair);break;
                case 'j': col=age>=gray_age(p)?COLRGB(150,142,124):shade(hair);break;
                case 's': col=face;break;
                case 'o': case 'm': col=shade(face);break;
                case 'w': col=brittle&&i<11?COLRGB(172,198,232):WHITE;break;
                case 'e': col=odd&&j>8?eyes[(eye_color(p)+2)%4]:eye;break;
                case 'K': col=wear_colors[p->style%7];break;
                case 'D': col=shade(wear_colors[p->style%7]);break;
                case 'F': col=COLRGB(240,234,220);break;
                case 'R': col=ribbon_colors[(p->style/7)%5];break;
                case 'Y': col=COLRGB(222,188,112);break;
                case 'G': col=COLRGB(226,96,120);break;
                case 't': col=RED;break;
                case 'B': col=year<1700?COLRGB(222,188,112):CYAN;break; /* quills, until somebody sold them glass beads */
                case 'r': col=COLRGB(174,64,53);break;
                case 'b': col=COLRGB(39,21,24);break;
                case 'f': col=COLRGB(214,140,96);break;
                case 'd': col=age>=gray_age(p)?COLRGB(120,112,100):shade(shade(hair));break;
                case 'p': col=mix_red(face);break;
                case 'q': col=COLRGB(168,84,98);break;
                case 'P': col=COLRGB(206,96,96);break;
                case 'y': col=COLRGB(206,216,222);break;
                case 'W': col=COLRGB(250,248,240);break;
                case 'x': col=COLRGB(158,164,180);break;
                case 'k': col=COLRGB(44,42,50);break;
                case 'g': col=COLRGB(120,116,108);break;
                case 'N': col=COLRGB(140,98,58);break;
                case 'n': col=COLRGB(92,62,38);break;
                case 'l': col=COLRGB(46,84,58);break;
                case 'u': col=COLRGB(50,80,150);break;
                case 'C': col=native?shade(c):i>=19&&figure(p,age)?shade(shirt_color(p,year,i,j,c)):shirt_color(p,year,i,j,shade(c));break;
                case 'c': col=native?c:shirt_color(p,year,i,j,c);break;
                case 'S': col=GOLD;break;
                default:continue;
            }
            gfx_rect_fill(x+s*j,y+s*i,s,s,col);
        }
    }
    if (age>=6&&born_with(p,BORNEYES)) {
        gfx_rect(x+4*s,y+7*s,4*s,3*s,GOLD);gfx_rect(x+9*s,y+7*s,4*s,3*s,GOLD);gfx_hline(x+8*s,x+9*s,y+8*s,GOLD);
    }
}

/* one with more of the shirt in it, 21 rows high */
void portrait_tall(int x,int y,int s,const struct person* p,int year,int bond) {
    portrait_high=21;portrait(x,y,s,p,year,bond);portrait_high=19;
}

/* how tall somebody is, in percent of a grown man. Kids shoot up, and everybody comes back down a little */
const int kid_height[19]={ 34,42,48,53,58,62,66,70,73,76,79,82,85,89,93,96,98,99,100 };
int stature(const struct person* p,int year) {
    int age=keep_between(year-p->born,0,120),tall=kid_height[smaller(age,18)],full=100;
    if (p->female) { full=93;if (age>=12&&age<18) { tall=smaller(tall+4,100); } }
    if (p->female&&age<12) { full=99; }
    if (age>=14) { full+=gene_sum(p,GENEMUSCLE)*2-5+rare_tall(p)+p->style%3-1; }
    if (born_with(p,BORNSHORT)) { full=full*(age<6?92:80)/100; }
    if (born_with(p,BORNSMALL)) { full=full*(age<6?95:82)/100; }
    if (age>=16&&born_with(p,BORNGIANT)) { full+=smaller(age-15,14); }
    if (age>=10&&born_with(p,BORNLOOSE)) { full+=6; }
    if (age>60) { full-=smaller((age-60)/4,7); }
    return tall*full/100;
}
/* the same face, but standing on the floor as tall as they are. Kids are drawn smaller, and what's left over is more or
less shirt. mid is the middle of them, s is for a grown man and most is how many dots there's room for */
void portrait_stand(int mid,int floor,int s,int most,const struct person* p,int year,int bond) {
    int high=smaller(s*22*stature(p,year)/100,most),dot=bigger((high*20+215)/430,1);
    if (year-p->born<4) { dot=(high+16)/17; } /* babies are mostly head */
    if (dot>s) { dot=s; }
    portrait_high=bigger(high/dot,17);
    portrait(mid-17*dot/2,floor-portrait_high*dot,dot,p,year,bond);
    portrait_high=19;
}
const char* disposition(const struct person* p,int age,int bond) {
    if (age<3) { return "Still growing"; }
    if (bond>=4) { return "Trusting"; }
    if (age>=18&&p->style%7==1) { return "Flirtatious"; }
    return p->style%3==0?"Soft-spoken":p->style%3==1?"Bold":"Curious";
}
/* the main traits' pictures. What each one does is worked out from the same numbers the game uses */
#define MAINTRAITS (KIDTRAITS+3+FARMERTRAITS+3)
struct main_trait { const char* name;int icon;unsigned int color; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct main_trait main_traits[MAINTRAITS]={
    { "Hard-working",ICONHAMMER,GREEN }, { "Lazy",ICONZZZ,ORANGE }, { "Clever",ICONCANDLE,YELLOW },
    { "Restless",ICONCOMPASS,CYAN }, { "Homebody",ICONHOUSE,GOLD }, { "Strong",ICONWEIGHT,GREEN },
    { "Bookish",ICONBOOK,WHITE }, { "Mischievous",ICONIMP,RED }, { "Charming",ICONFLOWER,MAGENTA },
    { "Ambitious",ICONARROW,GREEN }, { "Sociable",ICONPEOPLE,CYAN }, { "Steady",ICONANCHOR,GOLD },
    { "Kindly",ICONHEART,RED }, { "Stern",ICONFROWN,ORANGE }, { "Thrifty",ICONCOIN,GOLD },
    { "Jolly",ICONSMILE,YELLOW }, { "Stubborn",ICONROCK,GRAY }, { "Pious",ICONCROSS,WHITE },
    { "Spirited",ICONFLAME,ORANGE }, { "Musical",ICONNOTE,CYAN }, { "Quick-witted",ICONCANDLE,YELLOW }
};
/* End comma spacing override */
const char* crew_trait_text[3]={
    "Leading the crew, they ask for a raise every 3 years. Anybody else asks every 5.",
    "Leading the crew, a night at the tavern adds 16 morale. With anybody else it adds 10.",
    "Leading the crew, a raise you turn down costs 4 morale. With anybody else it costs 10."
};
const char* local_trait_text[3]={
    "Dancing with her builds your bond twice as fast.","Playing a tune with her builds your bond twice as fast.",
    "Playing cards with her builds your bond twice as fast."
};

void main_trait_text(char* text,int n) {
    text[0]='\0';
    if (n<KIDTRAITS) {
        text_add(text,kid_traits[n].about);text_add(text,".");
        if (kid_traits[n].work) {
            text_add(text," Does ");text_add_tenths(text,abs_val(kid_traits[n].work));
            text_add(text,kid_traits[n].work>0?" of a job more than other kids.":" of a job less than other kids.");
        }
        if (n==TRAITBOOKISH) { text_add(text," Four years of school add 3% to the harvest, not 1%."); }
        if (n==TRAITCHARMING) { text_add(text," +4 crew morale from age 13."); }
        if (n==TRAITMISCHIEF) { text_add(text," Pranks cost you a little money some years."); }
        text_add(text," Once grown, a ");text_add_int(text,kid_traits[n].leave);text_add(text,"% chance each year to leave home.");
        return;
    }
    n-=KIDTRAITS;
    if (n<3) { text_add(text,crew_trait_text[n]);return; }
    n-=3;
    if (n<FARMERTRAITS) {
        text_add(text,farmer_traits[n].about);
        text_add_effects(text,farmer_traits[n].work,farmer_traits[n].morale);
        return;
    }
    text_add(text,local_trait_text[n-FARMERTRAITS]);
}

void trait_icon(int x,int y,int scale,int icon,unsigned int color) {
    int i,j;
    for (i=0;i<8;i++) { for (j=0;j<8;j++) {
        if (trait_icons[icon][i]&(128>>j)) { gfx_rect_fill(x+j*scale,y+i*scale,scale,scale,color); }
    } }
}

/* one trait: its picture, its name when there's room, and the box you see when you hover over it. Returns the next x */
#define MARKMOST 24
struct person_mark { int icon;unsigned int color;const char* name;char text[TIPTEXT]; };
struct person_mark person_marks[MARKMOST];
int marking=0,mark_count=0; /* 1 lists the traits in person_marks and draws nothing */
int draw_trait(int x,int y,int scale,int named,int icon,unsigned int color,const char* name,const char* text) {
    if (marking) {
        if (mark_count<MARKMOST) { struct person_mark *m=&person_marks[mark_count++];m->icon=icon;m->color=color;m->name=name;copy_string(m->text,text); }
        return x;
    }
    trait_icon(x,y,scale,icon,color);
    if (named) { gfx_draw_raw(x+8*scale+6,y+4*scale-4,name,WHITE); }
    add_tip(x-2,y-2,named?150:8*scale+4,8*scale+4,name,text);
    return x+(named?154:8*scale+5);
}

/* what they were born with, a picture for each. Stops at x most */
int draw_born(int x,int y,int scale,int most,const struct person* p,int year) {
    char text[TIPTEXT];
    int n;
    /* what anybody can see comes first */
    n=stache_of(p,year);
    if (n) { x=draw_trait(x,y,scale,0,ICONFACE,GOLD,stache_table[n].name,stache_table[n].about); }
    if (face_mark(p,year)) { x=draw_trait(x,y,scale,0,ICONFACE,ORANGE,mark_table[p->mark].name,mark_table[p->mark].about); }
    for (n=0;n<BORNCOUNT&&x+8*scale<=most;n++) {
        if (born_table[n].usual||!born_shows(p,n,year)) { continue; }
        born_text(text,n);
        x=draw_trait(x,y,scale,0,born_table[n].icon,born_table[n].color,born_table[n].name,text);
    }
    return x;
}

/* everything about somebody: the main trait, their two quirks, and sleep apnea if they have it */
int draw_traits(int x,int y,int scale,int named,const struct person* p,const char* trait,int age) {
    char text[TIPTEXT];
    int n;
    for (n=0;n<MAINTRAITS;n++) {
        if (!same_text(main_traits[n].name,trait)) { continue; }
        main_trait_text(text,n);
        x=draw_trait(x,y,scale,named,main_traits[n].icon,main_traits[n].color,trait,text);
    }
    if (age<4) { return draw_trait(x,y,scale,named,ICONQUESTION,GRAY,"Still growing","Their personality shows up at age 4. Time together now shapes who they become."); }
    for (n=0;n<QUIRKSEACH;n++) {
        quirk_text(text,p->quirks[n]);
        if (age<13) { text_add(text," Kids don't do this until they're 13."); }
        x=draw_trait(x,y,scale,named,quirk_table[p->quirks[n]].icon,quirk_table[p->quirks[n]].color,quirk_table[p->quirks[n]].name,text);
    }
    if (poor_sleep(p)&&age>=6) {
        x=draw_trait(x,y,scale,named,ICONMOON,RED,"Sleep apnea","Snores and wakes up tired. About one year in five, a rough night costs 2% of the harvest.");
    }
    return x;
}
/* everything there is to know about somebody, wherever their face is small. Personality first, then what they were born with */
int marks_of(const struct person* p,const char* trait,int year) {
    marking=1;mark_count=0;
    draw_traits(0,0,1,0,p,trait,year-p->born);draw_born(0,0,1,30000,p,year);
    marking=0;
    return mark_count;
}
void draw_mark(int x,int y,int scale,int n) { draw_trait(x,y,scale,0,person_marks[n].icon,person_marks[n].color,person_marks[n].name,person_marks[n].text); }
/* a row of them that starts at x, or has mid in its middle, and is never wider than wide */
void person_row(int x,int y,int scale,int wide,const struct person* p,const char* trait,int year) {
    int n,count=smaller(marks_of(p,trait,year),(wide+scale*2)/(10*scale));
    for (n=0;n<count;n++) { draw_mark(x+n*10*scale,y,scale,n); }
}
void person_strip(int mid,int y,int scale,int wide,const struct person* p,const char* trait,int year) {
    int count=smaller(marks_of(p,trait,year),(wide+scale*2)/(10*scale));
    person_row(mid-(count*10-2)*scale/2,y,scale,wide,p,trait,year);
}
/* down both sides of a face in a box, high of them on each side */
void person_sides(int x,int y,int wide,int scale,int high,const struct person* p,const char* trait,int year) {
    int n,count=smaller(marks_of(p,trait,year),high*2);
    for (n=0;n<count;n++) { draw_mark(n%2?x+wide-8*scale:x,y+n/2*10*scale,scale,n); }
}
/* the same thing in words, for the box over a tiny face */
void person_words(char* t,const struct person* p,const char* trait,int year) {
    int n,count=marks_of(p,trait,year);
    for (n=0;n<count&&my_strlen(t)<200;n++) { text_add(t,person_marks[n].name);text_add(t,". "); }
}
/* names in a box this wide. The letters scoot together when it's a long one */
void draw_fitted(int x,int y,int wide,const char* text,unsigned int color) {
    int n,count=(int)my_strlen(text),step=8;
    char one[2];
    one[1]='\0';
    while (step>6&&count*step>wide) { step--; }
    for (n=0;n<count&&(n+1)*step<=wide+1;n++) { one[0]=text[n];gfx_draw_raw(x+n*step,y,one,color); }
}
void draw_middle(int x,int y,int wide,const char* text,unsigned int color) {
    int step=8,count=(int)my_strlen(text);
    while (step>6&&count*step>wide) { step--; }
    draw_fitted(x+bigger(wide-step*count,0)/2,y,wide,text,color);
}
void person_panel(const struct person* p,const char* name,const char* role,const char* trait,int year,int bond) {
    char t[160];
    int age=year-p->born;
    gfx_rect_fill(30,64,102,109,NAVY);
    gfx_rect(30,64,102,109,GOLD);
    portrait_stand(81,172,5,105,p,year,bond);
    gfx_draw_big_string(156,68,name,2,GOLD);
    t[0]='\0';text_add(t,role);text_add(t,"   Age ");text_add_int(t,age);
    if (bond>=0) { text_add(t,"   Bond ");text_add_int(t,bond);text_add(t,"/5"); }
    gfx_draw_raw(156,96,t,WHITE);
    draw_traits(158,120,3,1,p,trait,age);
    draw_born(bigger(520,164+16*(int)my_strlen(name)),68,3,768,p,year);
    gfx_draw_raw(156,158,"Hover over a trait to see what it does.",GRAY);
    gfx_hline(UILEFT,770,177,NAVY);
}
void person_text(const struct person* p,const char* name,int year) {
    say("\n");say(name);say("   Age ");print_int(year-p->born);say("   ");
    say(disposition(p,year-p->born,0));say("\n");
}
void person_tree(struct game* g,const struct person* p,const char* name,int* ans);
void gene_page(struct game* g,const struct person* p,const char* name,int year,int* ans);
/* somebody's page. The last answer is always their family tree, and then it comes back here */
int person_menu(struct game* g,const struct person* p,const char* name,const char* role,const char* trait,int bond,
        const char* description,const char** choices,const char** notes,int n,int* ans) {
    int i,pick;
    char prompt[480];
again:
    gui_basic_utils(g->money,g->year);
    person_text(p,name,g->year);say(role);say("   ");say(trait);say("\n");say(description);say("\n");
    if (gfx_ready()) {
        ui_screen(name,GOLD);
        person_panel(p,name,role,trait,g->year,bond);
        gfx_draw_wrapped(UILEFT,198,90,description,WHITE);
        for (i=0;i<n;i++) { ui_button(275,i,choices[i],notes[i],0); }
        add_button(566,146,122,26,"Family tree",n+1,0,0);add_button(694,146,76,26,"Genes",n+2,0,0);
        ui_hint("Esc takes the first option.");
    }
    for (i=0;i<n;i++) { say(choices[i]);say("  ");say(notes[i]);say("\n"); }
    options_prompt(prompt,choices,n);
    print_int(n+1);print_text("-Family tree\n");print_int(n+2);print_text("-Genes\n");
    pick=wait_for_pick(prompt,n+2,ans);
    if (pick>n) { *ans=0;if (pick==n+1) { person_tree(g,p,name,ans); } else { gene_page(g,p,name,g->year,ans); } *ans=0;goto again; }
    return pick;
}

/* ═══ the farmhouse ═════════════════════════════════════════════════════ */

void earn(struct game* g,int amount,const char* what);

/* ═══ the tavern ════════════════════════════════════════════════════════ */

const char* interests[]={ "She teaches a lively reel on market nights.","She knows every verse the fiddler forgets.","She keeps a lucky ace behind her ear." };
const char* invitations[][3]={
    { "\"Save me the first dance?\"","\"Do you know the tune he's playing?\"","\"A game before the lamps go out?\"" },
    { "\"My father taught me this waltz. Your hand?\"","\"I learned this song on the road from Bremen.\"","\"Cut the deck for me, will you?\"" },
    { "\"A reel, if the fiddler's up to it!\"","\"My sister sent me a song from Cork. Want to hear?\"","\"Last time I played here I won a horse.\"" },
    { "\"Bonsoir ! Vous dansez avec moi ?\"","\"Vous connaissez cet air ? Je peux chanter avec vous.\"","\"Une partie de cartes ? Je vous laisse distribuer.\"" },
    { "\"Dance?\"","\"Sing with me.\"","\"Cards?\"" },
    { "\"Dance?\"","\"Sing with me.\"","\"Cards?\"" },
    { "\"This one goes around in a circle. Come on.\"","\"My uncle plays this on a fiddle with nine strings.\"","\"I only bet herring.\"" },
    { "\"It's a polka. Hold on to something.\"","\"My mother sang this one over the soup. Want to hear?\"","\"Loser peels the potatoes.\"" },
    { "\"They're playing the good one. Come on.\"","\"I know a better verse than that one.\"","\"Deal, and I'm watching your sleeves.\"" }
};
const char* reply_fr[]={ "\"Encore une danse ! La nuit est encore jeune.\"",
    "\"Tu joues bien ! Demain, je te montrerai un autre air.\"","\"Tu as du talent. Je veux ma revanche !\""};

void household_detail(struct game* g,int* ans) {
    const char *choices[5]={ "Back" },*notes[5]={ "Back to the Farmhouse." };
    struct contact* c=&life.town[house.partner];
    int n=1,pick,supper=0,propose=0,repair=0,leave=0;
    char t[420];
    t[0]='\0';
    if (c->person.origin==FRENCH) {
        text_add(t,!house.married?"\"J'aime nos promenades. Et toi ?\"":life.trust<3?
            "\"Il faut qu'on parle de tes nuits dehors.\"":labor.baby_due?
            "\"Viens voir le petit berceau que j'ai fait.\"":"\"Le pain est encore chaud. Tu restes ce soir ?\"");
    } else { text_add(t,interests[house.partner]); }
    if (house.married) {
        text_add(t,"\nTrust ");text_add_int(t,life.trust);text_add(t,"/5   ");
        if (labor.baby_due) { text_add(t,"Baby due ");text_add_int(t,labor.baby_due); }
        else if (mother_age(g->year)>=45) { text_add(t,"Past the baby years."); }
        else if (!crew_space()) { text_add(t,"No room for a baby. All 12 places are taken."); }
        else { text_add(t,house.bond+life.trust>=9?"You can't keep your hands off each other. ":house.bond+life.trust>=6?"You're close. ":house.bond+life.trust>=3?"You're polite to each other. ":"You sleep on two sides of the bed. ");text_add_int(t,family_chance(g->year));text_add(t,"% chance of a baby this year."); }
        n=g->year-life.last_supper;
        if (n>=3) { text_add(t,"\nIt's been ");text_add_int(t,n);text_add(t," years since you two had an evening. She's counted."); }
        else { text_add(t,"\nBabies come when they come. The more bond and trust you two have, the more often."); }
        n=1;
        if (!house.evening) {
            supper=n+1;choices[n]="Family supper";notes[n++]="+1 bond, +1 trust, +2% harvest. A baby is more likely.";
            if (life.trust<4) {
                repair=n+1;choices[n]="Talk things through";notes[n++]="Give her your evening. +2 trust and +1 bond.";
            }
        }
        if (life.trust<=1&&n<5) { leave=n+1;choices[n]="Talk about ending it";notes[n++]=creed_table[your_creed()].divorce?"Your church lets you. The judge wants a fee.":"Your church doesn't allow it. There are ways."; }
    } else {
        text_add(t,"\nSee her at the next get-together in Town. At 3 bond you can propose at home.");
        if (house.bond>=3&&!house.evening) {
            int gift=c->person.style%5?bigger(1,town_dollars(6)):0;
            text_add(t,"  Bride price $");text_add_int(t,gift);
            propose=n+1;choices[n]="Propose marriage";notes[n++]="Pay the bride price and celebrate together.";
        }
    }
    pick=person_menu(g,&c->person,local_name(house.partner),house.married?"Wife":"Courting",
                     local_traits[house.partner],house.bond,t,choices,notes,n,ans);
    if (pick==1) { return; }
    if (pick==leave) { divorce_talk(g,0,ans);outcome_show(ans);return; }
    if (pick==propose) {
        if (c->person.style%5&&!town_spend(g,bigger(1,town_dollars(6)),JOBFARMHANDS)) { return; }
        marry_contact(house.partner);house.evening=2;
        town_result(c->person.origin==FRENCH?"\"Oui, de tout mon coeur !\" You marry. Next harvest +2%.":
            "She said yes! You celebrate at home. Next harvest +2%.");
        your_wedding(g,ans);
    } else if (pick==repair||pick==supper) {
        house.evening=pick==repair?3:2;life.last_supper=g->year;
        house.bond=smaller(5,house.bond+1);c->bond=house.bond;
        life.trust=smaller(5,life.trust+(pick==repair?2:1));
        town_result(pick==repair?"You talked until the lamp went out. Trust and bond improved.":
            "Supper together. Trust and bond improved. +2% next harvest.");
    }
}

void farmer_profile(struct game* g,int* ans) {
    const char* choices[1]={ "Back" },*notes[1]={ "Back to the family tree." };
    int i,age=farmer_age(g->year);
    struct heir_option sons[CREWCAP+LOCALS];
    int count=list_sons(sons);
    char t[560];
    t[0]='\0';text_add(t,farmer_traits[labor.farmer].about);
    text_add(t,"\nGeneration ");text_add_int(t,life.generation+1);
    text_add(t,age<18?"   Caretaker covers ":"   Jobs you cover ");text_add_tenths(t,owner_work(g->year));
    text_add(t,"   Children at home ");text_add_int(t,kids_at_home());
    text_add(t,"   Support $");text_add_int(t,support_bill(g->year+1));text_add(t,"/year");
    text_add(t,age<18?"\nYour caretaker runs the farm until you turn 18.":"\nWork declines after 40. A son must inherit when you die.");
    if (count) {
        text_add(t,"\nSons who can inherit   ");
        for (i=0;i<smaller(count,5);i++) {
            if (i) { text_add(t,", "); }
            text_add(t,kid_names[sons[i].name]);
        }
        if (count>5) { text_add(t," +");text_add_int(t,count-5); }
    } else if (age>=18) { text_add(t,"\nNo heir yet. The game ends if you die without a living son."); }
    if (!house.bond&&age>=18) { text_add(t,"\nChoose Town at the Farmhouse and go to whatever is on this season to meet someone."); }
    person_menu(g,&life.self,farmer_name(),"Farmer",farmer_traits[labor.farmer].name,-1,t,choices,notes,1,ans);
}

/* dancing, music or a game with one of the women in town. place is where you are */
/* staying the night. Either it went well or you got the floor */
#define NIGHTLINES 5
const char* nights_together[NIGHTLINES]={
    "She blew out the lamp and you didn't sleep on the floor. You didn't sleep much at all. You walked home at sunrise with your shirt on inside out.",
    "One bed, one blanket, and nobody complained. In the morning you couldn't find your boots, and she wasn't helping.",
    "You kissed on the stairs, and again at the top of them, and she shut the door behind you both. The neighbors have been very polite to you since.",
    "It rained all night, and neither of you noticed until breakfast. You ate it at noon.",
    "You spent the night together. The bed lost a leg around midnight, and it's propped up on her hymn book now."
};
const char* nights_alone[NIGHTLINES]={
    "She gave you a blanket and the floor by the stove. You slept alone, unless you count the cat.",
    "Her aunt was home. You slept alone in the kitchen, sitting up, with her aunt watching.",
    "She fell asleep in the middle of your story about the fence. You slept alone in a chair.",
    "You slept alone in the hayloft. A goat lives there, and he made that clear.",
    "She said goodnight at her door and shut it with her on the other side. You slept alone on the porch bench."
};

void meet_woman(struct game* g,int i,const char* place,int* ans) {
    const char* choices[4]={ "Back","Dance","Play a tune","Play a game" };
    const char* notes[4]={ "Look around the room." };
    const char* next[4]={ "Say goodnight","Walk her home","Stay the night" };
    const char* costs[4]={ "Part as friends.","Walk back together.","It's late. The more she likes you, the better that goes." };
    const char* moments[]={ "You dance until the floorboards creak.","You play a tune while she hums along.","You lose by one point and she makes you say it out loud." };
    char t[400];
    int j,pick,answer,n=2,together=0;
    struct contact* c=&life.town[i];
    t[0]='\0';text_add(t,invitations[c->person.origin][i]);
    text_add(t,"\nChoose one activity.");
    if (house.married) { text_add(t,"\nYou're married. Word of a private walk can travel home."); }
    for (j=0;j<3;j++) { notes[j+1]=j==i?"Her favorite. +2 bond.":"+1 bond."; }
    pick=person_menu(g,&c->person,local_name(i),place,local_traits[i],c->bond,t,choices,notes,4,ans);
    if (pick==1) { *ans=0;return; }
    c->bond=smaller(5,c->bond+1+(pick-2==i));
    if (!house.married&&(!house.bond||house.partner==i)) { house.partner=i;house.bond=c->bond; }
    t[0]='\0';
    if (c->person.origin==FRENCH) { text_add(t,reply_fr[pick-2]);text_add(t,"\n"); }
    text_add(t,moments[pick-2]);text_add(t,"\nPeople start to go home. ");text_add(t,local_name(i));
    text_add(t," waits with you by the door.");
    if (life.pending<0&&!c->support_start&&g->year-c->person.born<45&&c->bond>=2) { n=3; }
    if (house.married) { costs[1]="Flirt. Risk a loss of trust at home."; }
    else if (house.bond&&house.partner!=i) { costs[1]="Court her instead. +1 bond."; }
    answer=person_menu(g,&c->person,local_name(i),"Time to go home",local_traits[i],c->bond,t,next,costs,n,ans);
    /* the night gets a page of its own, with what came of it */
    if (answer==3) { outcome_start("Stay the night",local_name(i),'*',MAGENTA,"Stay the night"); }
    if (answer>1) {
        together=answer==3&&rand_range(1,100)<=c->bond*20-10;
        if (answer==2||together) { c->bond=smaller(5,c->bond+1); }
        if (together&&rand_range(1,100)<=25) { life.pending=i; }
        if (!house.married) { house.partner=i;house.bond=c->bond; }
        else if (answer==3||rand_range(1,100)<=50) {
            if (answer==3) { history_add(GRAY,together?"You didn't sleep at home, or alone.":"You didn't sleep at home."); }
            life.trust=bigger(0,life.trust-(answer==3?3:2));
            house.bond=bigger(1,house.bond-1);
            life.town[house.partner].bond=house.bond;
            if (answer==3) { outcome_say((together?nights_together:nights_alone)[rand_range(0,NIGHTLINES-1)]);outcome_say("Word got home first. Your wife's trust and bond fell.");outcome_show(ans); }
            else { town_result("Word got home first. Your wife's trust and bond fell. Talk to her next year."); }
            return;
        }
    }
    t[0]='\0';
    if (answer==3) {
        text_add(t,"You stayed the night at ");text_add(t,local_name(i));text_add(t,"'s.");history_add(MAGENTA,t);
        copy_string(t,(together?nights_together:nights_alone)[rand_range(0,NIGHTLINES-1)]);
    } else {
        text_add(t,local_name(i));
        if (c->person.origin==FRENCH) { text_add(t,answer==1?"   \"Bonne nuit !\"":"   \"Reste un peu avec moi.\""); }
        else { text_add(t,answer==1?" waved goodnight.":" talked to you at her gate until the lamps went out."); }
    }
    text_add(t," Bond ");text_add_int(t,c->bond);text_add(t,"/5.");
    if (!house.married&&house.bond>=3) { text_add(t," You can propose next season."); }
    if (answer==3) { outcome_say(t);outcome_show(ans); } else { town_result(t); }
}

void back_room(struct game* g,int* ans) {
    const char* opts[]={ "Back","Ask about work","Ask about the back room","Play cards $3","Join a fight","Try a crooked deal","Buy a mystery tonic $4" };
    int rare=rand_range(1,30)==1,p;
    struct person man;
    const char* notes[]={ "","Find someone looking for work.","Listen to the rumors.","Stake $3.","Bare knuckles.","Pitch a worthless deed.","An unmarked bottle." };
    man=life.self;man.born=g->year-32;man.style=69;man.scar=1;
    man.side[0]=2389011;man.side[1]=1620441;
    p=person_menu(g,&man,"Henry","Traveler","Gambler",-1,life.clubs?
        "\"Cards in the cellar. Fights out back. Keep it quiet.\"":"\"Looking for work or looking for trouble?\"",opts,notes,life.clubs?6+rare:3,ans);
    if(p==2) { life.ad=2;town_result("A worker will call at the farm. Look under Workers."); }
    if(p==3) { life.clubs=1;town_result("Henry told you about a card club and a fight ring. Find him another evening."); }
    if(p==4&&town_spend(g,3,JOBSHOPKEEPERS)) {
        if(rand_range(1,10)<=4) { earn(g,7,"Won at cards"); }
        else { town_result("Marked cards. Your stake is gone."); }
    }
    if(p==5) {
        if(rand_range(1,2)==1) { earn(g,6,"Fight purse"); }
        else { life.carry=bigger(life.carry-6,-60);life.self.scar=1;town_result("A split cheek. You lose another 6% of the harvest."); }
    }
    if(p==6) {
        if(rand_range(1,3)==1) { earn(g,8,"Sold a worthless deed"); }
        else { g->money-=10;town_result("The sheriff caught you. $10 fine."); }
    }
    if(p==7&&town_spend(g,4,JOBSHOPKEEPERS)) {
        if(rand_range(1,6)==1) { life.died_of=CAUSETONIC;inherit_farm(g,ans); }
        else { town_result("You woke on the porch. The bottle was gone."); }
    }
}

/* ═══ poker ═════════════════════════════════════════════════════════════ */

/*
Five card draw with the men at the Copper Hen. Everybody puts a dollar in, you swap the cards you don't want, and then
you bet, call or fold. How they play goes by who they are: gamblers bluff, preachers don't, and bold men raise.
*/

#define HANDSIZE 5
#define SEATS 4          /* you and three men */
#define DECK 52
#define POKERROUNDS 4

const char* hand_ranks[9]={ "nothing","a pair","two pairs","three of a kind","a straight","a flush","a full house","four of a kind","a straight flush" };
const char* card_names[13]={ "2","3","4","5","6","7","8","9","10","J","Q","K","A" };

/* suits as 7 by 7 dots: spade, heart, club, diamond */
/* Begin comma spacing override so lots of rows fit on a line */
const unsigned char suit_dots[4][7]={
    { 8,28,62,127,127,8,28 }, { 54,127,127,127,62,28,8 }, { 28,28,107,127,107,8,28 }, { 8,28,62,127,62,28,8 }
};
/* End comma spacing override */

struct poker {
    int deck[DECK],at;
    int cards[SEATS][HANDSIZE];
    int who[SEATS];      /* the first seat is you */
    int in[SEATS];
    int pot,ante;
};

int card_rank(int card) { return card%13; }

/* for two hands of the same kind: the cards there are most of count first, then the high ones */
int hand_score(const int* cards) {
    int count[13],n,m,score=0,size;
    mem_set(count,0,sizeof(count));
    for (n=0;n<HANDSIZE;n++) { count[card_rank(cards[n])]++; }
    /* an ace can go under a 2, and then it's the lowest straight there is */
    if (count[12]==1&&count[0]==1&&count[1]==1&&count[2]==1&&count[3]==1) { return 3; }
    for (size=4;size>0;size--) { for (n=12;n>=0;n--) { if (count[n]==size) { score=score*13+n; } } }
    for (n=0,m=0;n<13;n++) { m+=count[n]>0; }
    for (;m<HANDSIZE;m++) { score*=13; }
    return score;
}
/* a spot in hand_ranks */
int hand_kind(const int* cards) {
    int count[13],n,m,best=0,pairs=0,threes=0,flush=1,straight=0;
    mem_set(count,0,sizeof(count));
    for (n=0;n<HANDSIZE;n++) { count[card_rank(cards[n])]++;if (cards[n]/13!=cards[0]/13) { flush=0; } }
    for (n=0;n<13;n++) { best=bigger(best,count[n]);threes+=count[n]==3;pairs+=count[n]==2; }
    for (n=0;n+4<13;n++) { for (m=0;m<5&&count[n+m]==1;m++) { } straight|=m==5; }
    straight|=count[12]==1&&count[0]==1&&count[1]==1&&count[2]==1&&count[3]==1;
    return straight&&flush?8:best==4?7:threes&&pairs?6:flush?5:straight?4:threes?3:pairs;
}
int beats(const int* a,const int* b) {
    int x=hand_kind(a),y=hand_kind(b);
    return x!=y?x>y:hand_score(a)>hand_score(b);
}

void draw_card(int x,int y,int card,int hidden,int swapped) {
    int i,j;
    unsigned int color=(card/13)%2?RED:BLACK;
    gfx_rect_fill(x,y,58,82,hidden?BROWN:swapped?GRAY:WHITE);gfx_rect(x,y,58,82,swapped?YELLOW:GRAY);
    if (hidden) { gfx_rect_hatch(x+5,y+5,48,72,ORANGE,4);return; }
    gfx_draw_big_string(x+6,y+7,card_names[card_rank(card)],2,color);
    for (i=0;i<7;i++) { for (j=0;j<7;j++) { if (suit_dots[card/13][i]&(64>>j)) { gfx_rect_fill(x+15+j*4,y+38+i*4,4,4,color); } } }
}

void poker_table(struct game* g,struct poker* p,const int* swap,int shown,const char* line) {
    int n,x,i;
    char t[60];
    ui_screen("Poker club",GOLD);
    gfx_draw_big_string(UILEFT,UITOP-4,"The back table",2,GOLD);
    t[0]='\0';text_add(t,"Pot $");text_add_int(t,p->pot);gfx_draw_big_string(560,UITOP-4,t,2,GREEN);
    gfx_rect_fill(UILEFT,UITOP+20,740,362,COLRGB(18,60,34));gfx_rect(UILEFT,UITOP+20,740,362,BROWN);
    for (n=1;n<SEATS;n++) {
        x=UILEFT+18+(n-1)*240;
        portrait(x,UITOP+28,3,&town.who[p->who[n]].person,g->year,town.who[p->who[n]].bond);
        t[0]='\0';add_resident(t,p->who[n]);if (my_strlen(t)>21) { t[21]='\0'; }
        gfx_draw_raw(x+58,UITOP+36,t,p->in[n]?WHITE:GRAY);
        gfx_draw_raw(x+58,UITOP+52,p->in[n]?resident_work(p->who[n]):"Folded",p->in[n]?GOLD:GRAY);
        person_row(x+58,UITOP+80,1,160,&town.who[p->who[n]].person,"",g->year);
        if (shown&&p->in[n]) { gfx_draw_raw(x+58,UITOP+68,hand_ranks[hand_kind(p->cards[n])],CYAN); }
        for (i=0;i<HANDSIZE;i++) { draw_card(x+i*40,UITOP+94,p->cards[n][i],!shown||!p->in[n],0); }
    }
    gfx_draw_raw(UILEFT+18,UITOP+196,line,WHITE);
    for (i=0;i<HANDSIZE;i++) {
        draw_card(UILEFT+150+i*80,UITOP+228,p->cards[0][i],0,swap!=NULL&&swap[i]);
        if (swap!=NULL) { add_hitbox(UILEFT+150+i*80,UITOP+228,58,82,i+3);gfx_draw_raw(UILEFT+175+i*80,UITOP+316,swap[i]?"X":"-",swap[i]?YELLOW:GRAY); }
    }
    t[0]='\0';text_add(t,"You have ");text_add(t,hand_ranks[hand_kind(p->cards[0])]);text_add(t,".");
    gfx_draw_raw(UILEFT+150,UITOP+340,t,GOLD);
}

void print_hand(const int* cards) {
    const char* suits[4]={ " of spades"," of hearts"," of clubs"," of diamonds" };
    int i;
    for (i=0;i<HANDSIZE;i++) { print_int(i+3);print_text(": ");print_text(card_names[card_rank(cards[i])]);print_text(suits[cards[i]/13]);print_text("  "); }
    print_text("\n");
}

/* what a man keeps: anything he has two of, or his best card */
void man_draws(struct poker* p,int seat) {
    int count[13],i,best=0;
    if (hand_kind(p->cards[seat])>=4) { return; }
    mem_set(count,0,sizeof(count));
    for (i=0;i<HANDSIZE;i++) { count[card_rank(p->cards[seat][i])]++;best=bigger(best,card_rank(p->cards[seat][i])); }
    for (i=0;i<HANDSIZE;i++) {
        int rank=card_rank(p->cards[seat][i]);
        if (count[rank]>=2||(rank==best&&hand_kind(p->cards[seat])==0)) { continue; }
        p->cards[seat][i]=p->deck[p->at++];
    }
}

/* how good a man acts like his hand is, 0 to 100 */
int man_nerve(struct poker* p,int seat) {
    const struct resident *r=&town.who[p->who[seat]];
    int kind=hand_kind(p->cards[seat]),sure=kind==0?12:kind==1?46:kind==2?70:90;
    if (r->job==WORKGAMBLER&&rand_range(1,100)<=30) { sure=88; }
    if (r->job==WORKPREACHER) { sure-=8; }
    return keep_between(sure+rand_range(-16,16)+(r->person.style%3==1?8:0),0,100);
}

/* one hand. Returns 0 when you've had enough */
int poker_hand(struct game* g,struct poker* p,int round,int* ans) {
    int n,i,j,swap[HANDSIZE]={ 0,0,0,0,0 },pick,win,raise=0,bet=p->ante*2,paid=0;
    char line[300],label[4][40];
    for (n=0;n<DECK;n++) { p->deck[n]=n; }
    for (n=DECK-1;n>0;n--) { i=rand_range(0,n);j=p->deck[n];p->deck[n]=p->deck[i];p->deck[i]=j; }
    p->at=0;p->pot=0;
    for (n=0;n<SEATS;n++) { p->in[n]=1;p->pot+=p->ante;for (i=0;i<HANDSIZE;i++) { p->cards[n][i]=p->deck[p->at++]; } }
    g->money-=p->ante;paid=p->ante;
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\nYour cards. X means you're swapping it.\n");print_hand(p->cards[0]);
        for (i=0;i<HANDSIZE;i++) { if (swap[i]) { print_text("X on ");print_int(i+3);print_text(" "); } }
        if (gfx_ready()) {
            poker_table(g,p,swap,0,"Click the cards you don't want, then swap them.");
            add_button(UILEFT,UITOP+396,220,32,"Swap the X cards",1,0,1);
            add_button(UILEFT+234,UITOP+396,220,32,"Fold",2,0,0);
        }
        pick=wait_for_pick("1-Swap the X cards, 2-Fold, 3 to 7 marks a card: ",7,ans);*ans=0;
        if (pick>2) { swap[pick-3]=!swap[pick-3];continue; }
        break;
    }
    if (pick==2) { p->in[0]=0; }
    else { for (i=0;i<HANDSIZE;i++) { if (swap[i]) { p->cards[0][i]=p->deck[p->at++]; } } }
    for (n=1;n<SEATS;n++) { man_draws(p,n); }
    if (p->in[0]) {
        copy_string(label[0],"Bet $");text_add_int(label[0],bet);
        gui_basic_utils(g->money,g->year);
        print_hand(p->cards[0]);print_text(hand_ranks[hand_kind(p->cards[0])]);print_text("\n");
        if (gfx_ready()) {
            poker_table(g,p,NULL,0,"Everybody looks at you.");
            add_button(UILEFT,UITOP+396,220,32,"Wait and see",1,0,0);
            add_button(UILEFT+234,UITOP+396,220,32,label[0],2,0,0);
            add_button(UILEFT+468,UITOP+396,220,32,"Fold",3,0,0);
        }
        pick=wait_for_pick("1-Wait and see, 2-Bet, 3-Fold: ",3,ans);*ans=0;
        if (pick==2&&g->money>=bet) { raise=1;g->money-=bet;p->pot+=bet;paid+=bet; }
        if (pick==3) { p->in[0]=0; }
    }
    /* the men call, fold, or bet if nobody has */
    line[0]='\0';
    for (n=1;n<SEATS;n++) {
        i=man_nerve(p,n);
        if (raise) {
            if (i<44) { p->in[n]=0; } else { p->pot+=bet; }
        } else if (i>=76) {
            raise=2;p->pot+=bet;
            text_add(line,first_name(p->who[n]));text_add(line," bets $");text_add_int(line,bet);text_add(line,". ");
            for (j=1;j<n;j++) { if (p->in[j]&&man_nerve(p,j)<48) { p->in[j]=0; } else if (p->in[j]) { p->pot+=bet; } }
        }
    }
    if (raise==2&&p->in[0]) {
        text_add(line,"Are you in?");
        copy_string(label[1],"Call $");text_add_int(label[1],bet);
        gui_basic_utils(g->money,g->year);
        print_text(line);print_text("\n");
        if (gfx_ready()) {
            poker_table(g,p,NULL,0,line);
            add_button(UILEFT,UITOP+396,220,32,label[1],1,0,0);
            add_button(UILEFT+234,UITOP+396,220,32,"Fold",2,0,0);
        }
        pick=wait_for_pick("1-Call, 2-Fold: ",2,ans);*ans=0;
        if (pick==1&&g->money>=bet) { g->money-=bet;p->pot+=bet;paid+=bet; } else { p->in[0]=0; }
    }
    win=-1;
    for (n=0;n<SEATS;n++) { if (p->in[n]&&(win<0||beats(p->cards[n],p->cards[win]))) { win=n; } }
    if (win<0) { win=rand_range(1,SEATS-1);p->in[win]=1; }
    line[0]='\0';
    if (win==0) {
        g->money+=p->pot;town_pay(JOBDRIFTERS,paid-p->pot);book_add("Poker",p->pot-paid);
        text_add(line,"You win $");text_add_int(line,p->pot);text_add(line," with ");text_add(line,hand_ranks[hand_kind(p->cards[0])]);text_add(line,"!");
    } else {
        town_pay(JOBDRIFTERS,paid);book_add("Poker",-paid);
        add_resident(line,p->who[win]);text_add(line," wins with ");text_add(line,hand_ranks[hand_kind(p->cards[win])]);text_add(line,".");
        town.who[p->who[win]].money+=2;
    }
    history_add(win==0?GREEN:ORANGE,line);
    gui_basic_utils(g->money,g->year);
    print_text(line);print_text("\n");
    if (gfx_ready()) {
        poker_table(g,p,NULL,1,line);
        add_button(UILEFT,UITOP+396,220,32,round<POKERROUNDS?"Another hand":"Go home",1,0,1);
        if (round<POKERROUNDS) { add_button(UILEFT+234,UITOP+396,220,32,"That's enough",2,0,0); }
    }
    pick=wait_for_pick(round<POKERROUNDS?"1-Another hand, 2-That's enough: ":"1-Go home: ",round<POKERROUNDS?2:1,ans);*ans=0;
    return pick==1;
}

void poker_club(struct game* g,const int* men,int count,int* ans) {
    struct poker p;
    int n,round,before=g->money;
    char t[160];
    p.ante=bigger(1,town_dollars(1));
    if (count<SEATS-1) { town_result("Not enough men for a game tonight.");return; }
    for (n=1;n<SEATS;n++) { p.who[n]=men[n-1]; }
    p.who[0]=TOWNYOU;
    for (round=1;round<=POKERROUNDS;round++) {
        if (g->money<p.ante*3) { town_result("They don't deal to people who can't pay.");break; }
        if (!poker_hand(g,&p,round,ans)) { break; }
    }
    for (n=1;n<SEATS;n++) { if (rand_range(0,1)) { bond_add(p.who[n],1); } }
    t[0]='\0';text_add(t,g->money>=before?"Up $":"Down $");text_add_int(t,abs_val(g->money-before));text_add(t," at the poker table. They'll save you a chair.");
    town_result(t);
}

/* ═══ the tavern ════════════════════════════════════════════════════════ */

#define MENOUT 4       /* the most men at the bar in one night */
#define NIGHTTHINGS 3  /* what you have time for before they close */

const char* bar_talk[10]={
    "\"My mule can open doors. Don't tell the other mules.\"",
    "\"They say it'll rain. They always say it'll rain.\"",
    "\"You ever look at a chicken? I mean really look at one?\"",
    "\"I had a hat just like yours. A goat ate it.\"",
    "\"The trick to a good fence is having good neighbors, and I don't have a good fence.\"",
    "\"I'm not saying I saw a ghost. I'm saying it knew my name.\"",
    "\"Beans. That's where the money is. Beans.\"",
    "\"I've been thinking about moving west. I've been thinking about it for 20 years.\"",
    "\"If I sit very still my wife thinks I'm a coat.\"",
    "\"You can tell a man by how he treats a borrowed shovel.\""
};

/* best of one. Strong people win more, and so do people who pick right */
void arm_wrestle(struct game* g,int i,int* ans) {
    const char* moves[3]={ "Slam it down fast","Hold still and wait","Tell him his shoe's untied" };
    const char* notes[3]={ "Beats somebody who waits.","Beats somebody who looks away.","Beats somebody who goes fast." };
    struct resident *r=&town.who[i];
    int his=r->person.style%2?rand_range(0,2):(r->person.style/2)%3,pick,odds;
    char t[200],name[50];
    name[0]='\0';add_resident(name,i);
    copy_string(t,name);text_add(t," rolls up a sleeve. ");
    text_add(t,his==0?"He's breathing like a bull.":his==1?"He hasn't blinked in a while.":"He keeps looking at the pie on the bar.");
    pick=person_menu(g,&r->person,name,"Arm wrestling",resident_work(i),r->bond,t,moves,notes,3,ans);*ans=0;
    odds=50+(gene_sum(&life.self,GENEMUSCLE)-gene_sum(&r->person,GENEMUSCLE))*9;
    if ((pick==1&&his==1)||(pick==2&&his==2)||(pick==3&&his==0)) { odds+=30; }
    if ((pick==1&&his==2)||(pick==2&&his==0)||(pick==3&&his==1)) { odds-=18; }
    bond_add(i,1);
    /* nobody practices against a left hand */
    odds+=(hidden_copies(&life.self,HIDLEFT)==2)*8-(hidden_copies(&r->person,HIDLEFT)==2)*8;
    if (rand_range(1,100)<=odds) { standing_add(3);copy_string(t,"You beat ");text_add(t,name);text_add(t," at arm wrestling. The table broke a little. +1 bond."); }
    else { copy_string(t,name);text_add(t," put your hand through the pretzels. +1 bond for being nice about it."); }
    town_result(t);
}

/* a talk with one of the men. Returns 1 if it took some of the night */
int tavern_man(struct game* g,int i,int* ans) {
    const char *choices[6],*notes[6];
    struct resident *r=&town.who[i];
    int n=1,pick,peace=-1,pay=bigger(1,town_dollars(1)),k;
    char t[400],name[50],drink[40],role[60];
    name[0]='\0';add_resident(name,i);
    copy_string(t,bar_talk[(r->person.style+g->year+i)%10]);
    if (r->foe!=NOBODY) { town_story(t,"\nHe isn't speaking to #.",i,r->foe); }
    if (r->pal!=NOBODY) { town_story(t,"\nHe and # are good friends.",i,r->pal); }
    if (r->owes) { text_add(t,"\nHe owes you $");text_add_int(t,r->owes*6/5+1);text_add(t," in ");text_add_int(t,r->due);text_add(t,"."); }
    choices[0]="Back";notes[0]="Look around the room.";
    copy_string(drink,"Buy him a drink $");text_add_int(drink,pay);
    choices[n]=drink;notes[n++]="+1 bond. Friends lend a hand and pay you back.";
    choices[n]="Arm wrestle";notes[n++]="Strength runs in families. So does losing.";
    choices[n]="Ask what's new";notes[n++]="He tells you something about somebody.";
    if (r->foe!=NOBODY) { peace=n+1;choices[n]="Talk him into making up";notes[n++]="Works better when he likes you."; }
    copy_string(role,resident_work(i));
    pick=person_menu(g,&r->person,name,role,"",r->bond,t,choices,notes,n,ans);*ans=0;
    if (pick==1) { return 0; }
    t[0]='\0';
    if (pick==2) {
        if (!town_spend(g,pay,JOBSHOPKEEPERS)) { return 0; }
        book_add("Drinks",-pay);bond_add(i,1);
        text_add(t,"You and ");text_add(t,name);text_add(t," drank to the mule. +1 bond.");
    } else if (pick==3) { arm_wrestle(g,i,ans);return 1; }
    else if (pick==4) {
        for (k=town.log_count-1;k>0&&(town_line_at(k)->year<g->year-6||rand_range(0,3));k--) { }
        text_add(t,"\"Did you hear? ");text_add(t,town_line_at(k)->text);text_add(t,"\"");
        history_add(CYAN,t);if (my_strlen(t)>90) { copy_string(t+86,"...\""); }
        copy_string(town_note,t);return 1;
    } else if (pick==peace) {
        if (rand_range(1,100)<=20+r->bond*12+town.standing/4) {
            k=r->foe;r->foe=NOBODY;town.who[k].foe=NOBODY;bond_add(k,1);standing_add(4);
            town_story(t,"@ bought # a drink. It's over.",i,k);town_log(g->year,GREEN,t);
        } else { bond_add(i,-1);text_add(t,name);text_add(t," got up and sat somewhere else. -1 bond."); }
    }
    town_result(t);
    return 1;
}

void tavern_room(struct game* g,int* men,int count,int crew,int left) {
    int i,x,y,at=count+2;
    char t[120],buy[60];
    copy_string(buy,"Everybody gets ");text_add(buy,town_word(SAYDRINK,g->year));
    ui_screen("Tavern",GOLD);town_bunting(g->year);
    /* whoever has the tavern put their name on it */
    copy_string(t,"The Copper Hen");
    for (i=0;i<PLOTS;i++) { if (world.plot[i].used&&plot_kind(i)==PLOTTAVERN&&!world.plot[i].closed) { t[0]='\0';plot_name(t,i);break; } }
    if (my_strlen(t)>19) { gfx_draw_raw(30,77,t,GOLD); } else { gfx_draw_big_string(30,70,t,2,GOLD); }
    gfx_draw_raw(350,77,"You won't farm much tomorrow, so 8% less grows",ORANGE);
    t[0]='\0';text_add(t,"Time for ");text_add_int(t,left);text_add(t,left==1?" more thing tonight.":" more things tonight.");
    gfx_draw_raw(30,102,town_note[0]?town_note:t,town_note[0]?CYAN:WHITE);
    if (town_note[0]) { gfx_draw_raw(30,118,t,WHITE); }
    /* a timber wall, two lanterns and the bar */
    gfx_rect_fill(30,136,740,201,tavern_walls[town_culture(g->year)]);
    for (y=136;y<334;y+=24) { gfx_hline(30,769,y,COLRGB(94,52,31)); }
    for (x=50;x<=750;x+=700) { gfx_vline(x,136,174,BROWN);gfx_rect_fill(x-9,175,19,28,BROWN);gfx_rect_fill(x-6,179,13,20,ORANGE); }
    for (i=0;i<count;i++) {
        struct resident *r=&town.who[men[i]];
        x=400+(2*i-count+1)*85;
        portrait_stand(x,274,5,125,&r->person,g->year,r->bond);
        gfx_rect_fill(x-80,274,160,60,NAVY);
        t[0]='\0';add_resident(t,men[i]);if (my_strlen(t)>19) { t[19]='\0'; }
        gfx_draw_raw(x-4*(int)my_strlen(t),279,t,GOLD);
        copy_string(t,resident_work(men[i]));
        gfx_draw_raw(x-4*(int)my_strlen(t),291,t,WHITE);person_strip(x,303,2,154,&r->person,"",g->year);
        for (y=0;y<5;y++) { gfx_rect_fill(x-29+12*y,324,9,7,y<r->bond?GOLD:BLACK); }
        add_hitbox(x-80,150,160,184,i+2);
    }
    gfx_rect_fill(30,336,740,23,BROWN);gfx_hline(30,769,336,GOLD);
    if (!count) { gfx_draw_raw(300,230,"A quiet night. Just you and the hen.",WHITE); }
    add_button(30,376,236,32,"Head home",1,0,0);
    add_button(282,376,236,32,"Poker club",at,0,0);
    add_button(534,376,236,32,buy,at+1,0,0);
    add_button(30,418,236,32,"Henry at the bar",at+2,0,0);
    if (crew) { add_button(282,418,236,32,"Join your workers",at+3,0,0); }
    gfx_draw_raw(30,470,"Click a man to talk, drink or arm wrestle. Poker is five card draw with whoever's here.",WHITE);
    if (house.married) { gfx_draw_raw(30,490,"Your wife is waiting at home. Two nights out in a row strain her trust.",GOLD); }
    ui_hint("Women don't come in here much. Meet them at whatever's on this season, under Town.");
}

void tavern_menu(struct game* g,int* ans) {
    int men[MENOUT],count=0,i,j,pick,left=NIGHTTHINGS,tries,crew=labor.hired>0,round;
    int cost=bigger(1,town_dollars(2));
    char t[160];
    if (farmer_age(g->year)<18) { town_result("The tavern is open to adults only.");return; }
    if (house.evening||g->year>=g->last_year) { town_result("No evening left this season.");return; }
    if (!town_spend(g,cost,JOBSHOPKEEPERS)) { return; }
    house.evening=1;mind_need(NEEDDRINK,35);mind_need(NEEDCOMPANY,18);mind_calm(8);
    if (house.married&&life.last_outing>=g->year-1) {
        life.trust=bigger(0,life.trust-1);history_add(ORANGE,"Two nights out in a row. Trust fell at home.");
    }
    life.last_outing=g->year;
    history_add(CYAN,"You spent the evening at the tavern and the next day in bed. 8% less grows this year.");
    town_note[0]='\0';
    for (tries=0;tries<60&&count<MENOUT;tries++) {
        i=pick_resident(g->year,1,NOBODY);
        for (j=0;j<count&&men[j]!=i;j++) { }
        if (i==NOBODY||j<count||resident_age(i,g->year)<21||(town.who[i].job==WORKPREACHER&&rand_range(0,3))) { continue; }
        men[count++]=i;
    }
    while (left>0) {
        gui_basic_utils(g->money,g->year);
        if (gfx_ready()) { tavern_room(g,men,count,crew,left); }
        print_text("\nThe Copper Hen. Time for ");print_int(left);print_text(" more.\n1-Head home\n");
        for (i=0;i<count;i++) { t[0]='\0';text_add_int(t,i+2);text_add(t,"-");add_resident(t,men[i]);text_add(t,", ");text_add(t,resident_work(men[i]));text_add(t,"\n");print_text(t); }
        print_int(count+2);print_text("-Poker club\n");print_int(count+3);print_text("-Buy everybody a round\n");print_int(count+4);print_text("-Henry at the bar\n");
        if (crew) { print_int(count+5);print_text("-Join your workers\n"); }
        pick=wait_for_pick("What do you do? ",count+4+crew,ans);
        town_note[0]='\0';
        if (pick==1) { return; }
        if (pick<=count+1) { left-=tavern_man(g,men[pick-2],ans);continue; }
        if (pick==count+2) { poker_club(g,men,count,ans);left-=2;continue; }
        if (pick==count+3) {
            round=bigger(2,town_dollars(3));
            if (town_spend(g,round,JOBSHOPKEEPERS)) {
                book_add("Drinks",-round);for (i=0;i<count;i++) { bond_add(men[i],1); }
                standing_add(4);town_result("Everybody drank to your health, twice. +1 bond with every man here.");left--;
            }
            continue;
        }
        if (pick==count+4) { back_room(g,ans);return; }
        morale_add(house.lead==1?16:10);
        town_result("You swap stories with your workers. Morale improved.");left--;
    }
}
int select_heir(struct game* g,struct heir_option* sons,int count,int* ans) {
    int i,x,y,age,visible;
    char text[160];
    if (watching) { return 0; }
    gui_basic_utils(g->money,g->year);
    visible=gfx_ready();
    if (visible) {
        ui_screen("Inheritance",GOLD);
        gfx_draw_big_string(30,68,"Who inherits the farm?",2,GOLD);
        copy_string(text,"The farmer died at age ");text_add_int(text,farmer_age(g->year));
        text_add(text,". Land, equipment, workers and debts stay with the farm.");
        gfx_draw_raw(30,103,text,WHITE);
        gfx_draw_raw(30,123,"Choose a son. A caretaker covers one job until a young heir reaches 18.",WHITE);
    }
    say("\nThe farmer has died. Choose a son to inherit the farm.\n");
    for (i=0;i<count;i++) {
        struct person* p=sons[i].person;
        age=g->year-p->born;
        text[0]='\0';text_add_int(text,i+1);text_add(text,"  ");text_add(text,kid_names[sons[i].name]);
        text_add(text,"   Age ");text_add_int(text,age);text_add(text,age<18?"   Caretaker":"   Take over");
        say(text);say("\n");
        if (!visible) { continue; }
        x=30+(i%2)*376;y=154+(i/2)*50;
        gfx_rect_fill(x,y,364,46,NAVY);gfx_rect(x,y,364,46,WHITE);
        portrait(x+6,y+4,2,p,g->year,4);
        gfx_draw_raw(x+52,y+9,text,GOLD);
        text[0]='\0';person_row(x+52,y+24,2,304,p,"",g->year);add_hitbox(x,y,364,46,i+1);
    }
    return wait_for_pick("Who inherits? ",count,ans)-1;
}

/* ═══ weddings, funerals and family news ════════════════════════════════ */

/*
Weddings, funerals and family trouble. A wedding or a funeral is a room full of people like the tavern is: you have time for a
few things, and everybody there knows something. Family trouble comes to you.
*/

int courting_spot(void);

/* ─── what people tell you ──────────────────────────────────────── */

#define HEARDMAX 5
#define HEARDLEN 170
char heard[HEARDMAX][HEARDLEN];
unsigned int heard_color[HEARDMAX];
int heard_count=0;

void hear(const char* text,unsigned int color) {
    int n;
    if (heard_count==HEARDMAX) { for (n=1;n<HEARDMAX;n++) { copy_string(heard[n-1],heard[n]);heard_color[n-1]=heard_color[n]; } heard_count--; }
    for (n=0;text[n]&&n<HEARDLEN-1;n++) { heard[heard_count][n]=text[n]; }
    heard[heard_count][n]='\0';heard_color[heard_count++]=color;
    history_add(color,text);town_note[0]='\0';
}

/* somebody else's secret, if there's one you don't know yet. Whoever tells you doesn't tell you their own */
int hear_secret(int teller) {
    int n,list[RELATIVES],count=0;
    char text[300];
    for (n=1;n<=kin.count;n++) { if (kin_alive(n)&&n!=teller&&n!=kin.self&&kin.who[n].secret&&!kin.who[n].known&&kin_close(n)>=2) { list[count++]=n; } }
    if (!count) { return 0; }
    n=list[rand_range(0,count-1)];
    kin.who[n].known=1;
    text[0]='\0';kin_story(text,"Between us, about your ~ @: ",n,0,0);
    kin_story(text,secret_table[kin.who[n].secret].text,n,0,secret_money(n));
    hear(text,MAGENTA);
    return 1;
}
void hear_grudge(int about) {
    char text[300];
    int n,k;
    for (n=0;n<kin.count;n++) {
        k=(about+n)%kin.count+1;
        if (!kin_alive(k)||!kin.who[k].grudge||kin_close(k)<2) { continue; }
        text[0]='\0';kin_story(text,grudge_table[kin.who[k].why],k,kin.who[k].grudge,0);
        if (text[0]>='a'&&text[0]<='z') { text[0]-=32; }
        hear(text,ORANGE);return;
    }
    hear("Everybody in the family is getting along. It's making people nervous.",GREEN);
}
void hear_story(int teller,int year) {
    char text[300];
    int n,tries;
    struct kin_line *line;
    for (tries=0;tries<30;tries++) {
        n=rand_range(0,kin.log_count-1);line=kin_line_at(n);
        if (line->year<year-90||(tries<20&&line->year>year-15)) { continue; }
        text[0]='\0';text_add_int(text,line->year);text_add(text,": ");text_add(text,line->text);
        hear(text,CYAN);return;
    }
    hear(legend_table[(teller+year)%LEGENDS],CYAN);
}
/* something true about money. Whoever's asking at a wedding gets it a year before the paper has it */
void hear_prices(struct game* g) {
    char text[300];
    struct crop *c,*best=NULL;
    struct bank *bank=&g->market->county.bank;
    int kind=rand_range(0,4),good,rain;
    text[0]='\0';
    if (kind==0) {
        text_add(text,barn.land_push>4?"\"Land's going up and everybody's buying. That's when I'd sell.\" ":barn.land_push<-4?"\"Land's falling. My brother bought at the top. He cries in the barn.\" ":"\"Land isn't going anywhere this year.\" ");
        text_add(text,"It costs ");text_add_int(text,barn.land);text_add(text,"% of normal.");
    } else if (kind==1) {
        rain=weather.next_enso;
        text_add(text,rain>=ENSOON?"\"The sea's warm down in Peru. Next year's wet down South.\"":rain<=-ENSOON?"\"A sailor told me the sea's cold. Watch the Plains dry up next year.\"":"\"The sailors say the sea is just the sea. An ordinary year coming.\"");
    } else if (kind==2) {
        for (c=g->crops;c!=NULL;c=c->next_crop) { good=good_for_crop(c);if (good!=NOGOOD&&(best==NULL||c->price*100/bigger(normal_price(good),1)>best->price*100/bigger(normal_price(good_for_crop(best)),1))) { best=c; } }
        if (best==NULL) { return; }
        text_add(text,"\"If I had a field right now it'd be all ");text_add(text,best->name);text_add(text,".\" It pays ");
        text_add_int(text,best->price*100/bigger(normal_price(good_for_crop(best)),1));text_add(text,"% of normal.");
    } else if (kind==3) {
        text_add(text,bank->eco.count&&bank->eco.flipped[0]?"\"Short loans cost more than long ones. My uncle says that's how it always starts.\"":bank->confidence<80?"\"I'd take my money out of that bank. I did. It's in a boot.\"":"\"The bank's fine. The banker bought his wife a hat.\"");
        text_add(text," Loans are at ");text_add_tenths(text,bank->rate);text_add(text,"%.");
    } else {
        text_add(text,nation.tension>=60?"\"There'll be a war. Buy cotton and hide your sons.\"":nation.tension>=30?"\"They're yelling at each other in Washington again.\"":"\"It's quiet out there. Quiet is good for wheat.\"");
        text_add(text," The tariff is ");text_add_int(text,nation.tariff);text_add(text,"%.");
    }
    hear(text,GOLD);
}

/* ─── who's there ───────────────────────────────────────────────── */

#define GUESTS 5
#define GUESTKIN 0
#define GUESTTOWN 1
#define GUESTWOMAN 2
struct guest { int kind,at,talked; }; /* at is a spot in the book, in the town or in life.town */

const struct person* guest_person(const struct guest* t) { return t->kind==GUESTKIN?&kin.who[t->at].person:t->kind==GUESTTOWN?&town.who[t->at].person:&life.town[t->at].person; }
void guest_name(char* text,const struct guest* t) {
    if (t->kind==GUESTKIN) { kin_full(text,t->at); } else if (t->kind==GUESTTOWN) { add_resident(text,t->at); } else { text_add(text,local_name(t->at)); }
}
void guest_likes(const struct guest* t) { if (t->kind==GUESTKIN) { kin_bond(t->at,1); } else if (t->kind==GUESTTOWN) { bond_add(t->at,1); } }
int guest_bond(const struct guest* t) { return t->kind==GUESTKIN?kin.who[t->at].bond:t->kind==GUESTTOWN?town.who[t->at].bond:life.town[t->at].bond; }

/* one of the four cousins who could still say yes: a grown woman, not married, and so are you */
int cousin_free(int book,int year) {
    int n;
    struct relative *r=kin_at(book);
    if (!book||!kin_alive(book)||!r->person.female||kin_age(book,year)<18||kin_age(book,year)>42||farmer_age(year)<18||house.married) { return NOPERSON; }
    if (r->spouse&&kin_alive(r->spouse)) { return NOPERSON; }
    for (n=0;n<COUSINS;n++) { if (life.cousins[n].book==book&&hand_index(life.cousins[n].id)<0) { return n; } }
    return NOPERSON;
}

int guest_list(struct game* g,const struct party* p,struct guest* list) {
    int n,k,i,count=0,tries,old=life.farm_from&&life.farm_from==p->a,want=old?GUESTS-1:p->a?3:1,close,best;
    for (;count<want;) {
        best=0;close=1;
        for (n=1;n<=kin.count;n++) {
            if (!kin_alive(n)||n==kin.self||n==p->a||n==p->b||kin_age(n,g->year)<14) { continue; }
            if (house.married&&life.town[house.partner].book==n) { continue; }
            for (i=0;i<count&&list[i].at!=n;i++) { }
            if (i<count) { continue; }
            k=kin_close(n)+rand_range(0,6)+(kin.who[n].grudge==kin.self?3:0);
            /* his own children come before anybody */
            if (old&&kin.who[n].father==p->a) { k+=20; }
            if (k>close) { close=k;best=n; }
        }
        if (!best) { break; }
        list[count].kind=GUESTKIN;list[count].talked=0;list[count++].at=best;
    }
    /* the family's kids, and if there aren't any, somebody else's */
    for (tries=p->a&&house.married&&!old?2:1;tries>0&&count<GUESTS;tries--) {
        best=0;close=1;
        for (n=1;n<=kin.count;n++) {
            if (!kin_alive(n)||kin_age(n,g->year)<4||kin_age(n,g->year)>=14||n==kin.self) { continue; }
            for (i=0;i<count&&list[i].at!=n;i++) { }
            if (i<count) { continue; }
            k=kin_close(n)+rand_range(0,6);
            if (k>close) { close=k;best=n; }
        }
        list[count].kind=GUESTKIN;list[count].talked=0;
        if (best) { list[count++].at=best;continue; }
        k=rand_range(0,TOWNSPOTS-1);
        for (n=0;n<TOWNSPOTS;n++) {
            i=(k+n)%TOWNSPOTS;
            if (town.who[i].used&&resident_age(i,g->year)>=4&&resident_age(i,g->year)<14) { list[count].kind=GUESTTOWN;list[count++].at=i;break; }
        }
        break;
    }
    /* somebody to dance with. Nobody brings a date to a funeral */
    if (p->kind==PARTYWEDDING&&farmer_age(g->year)>=18&&!house.married&&count<GUESTS) {
        for (tries=0;tries<12;tries++) {
            n=rand_range(0,LOCALS-1);
            if (life.town[n].support_start||life.pending==n||g->year-life.town[n].person.born<18||life.town[n].cousin) { continue; }
            list[count].kind=GUESTWOMAN;list[count].talked=0;list[count++].at=n;break;
        }
    }
    for (tries=0;tries<40&&count<GUESTS;tries++) {
        n=pick_resident(g->year,0,NOBODY);
        for (i=0;i<count&&(list[i].kind!=GUESTTOWN||list[i].at!=n);i++) { }
        if (n==NOBODY||i<count) { continue; }
        list[count].kind=GUESTTOWN;list[count].talked=0;list[count++].at=n;
    }
    return count;
}

const char* kid_talk[8]={
    "\"I ate the little man off the cake. Don't look at me like that.\"",
    "\"I'm under this table because of a bet.\"",
    "\"My shoes are my brother's. They're also my cousin's.\"",
    "\"Do you want to see a frog? You have to say yes before I show you.\"",
    "\"They said I can't yell in here. They didn't say anything about singing.\"",
    "\"I can burp the whole alphabet up to M.\"",
    "\"Are you old? You look old. How old is the oldest you ever saw?\"",
    "\"I lost a tooth in the punch. I'm not telling which one.\""
};
/* the short ones know everything, because nobody sees them down there */
void party_kid(struct game* g,struct guest* t,const char* name,int* ans) {
    const char *choices[4]={ "Pat them on the head","Ask what they heard","Sneak them more dessert","Look at the frog" };
    const char *notes[4]={ "They hate that.","Kids repeat everything, and they do the voices.","+1 bond. Their mother is watching you.","It's a good frog. Your mood goes up." };
    const struct person *who=guest_person(t);
    char role[60];
    int pick;
    role[0]='\0';if (t->kind==GUESTKIN) { kin_word(role,kin.self,t->at);if (role[0]>='a') { role[0]-=32; } } else { text_add(role,"A kid from town"); }
    pick=person_menu(g,who,name,role,"",guest_bond(t),kid_talk[(who->style+t->at)%8],choices,notes,4,ans);*ans=0;
    if (pick==1) { return; }
    t->talked=1;
    if (pick==2) { if (!hear_secret(0)) { hear_grudge(t->at*7+g->year); } }
    else if (pick==3) { if (t->kind==GUESTKIN) { kin_bond(t->at,1);kin_mood(t->at,8); } else { bond_add(t->at,1); } hear("You passed a plate under the table. A small hand took it. +1 bond.",GREEN); }
    else { life.self.mood=smaller(life.self.mood+4,100);hear("You looked at the frog. It got out. The rest of the room met the frog too.",GREEN); }
}

/* ─── a cousin ──────────────────────────────────────────────────── */

const char* cousin_no[4]={
    "\"We're cousins. That's weird. No.\"",
    "\"No! You're my cousin. That's so weird. Go get some punch.\"",
    "\"My grandmother is your grandmother. That's weird. I'm going to go stand over there.\"",
    "\"You're sweet and you're my cousin, and that's weird. No.\""
};
/* she goes from the cousins to spot i of the people you're courting, and another cousin turns up on the tree */
void cousin_courted(int at,int i,int year) {
    struct cousin was=life.cousins[at];
    kin_at(was.book)->live=LIVECOURTED;new_cousin(at,year);
    mem_set(&life.town[i],0,sizeof(struct contact));
    life.town[i].person=was.person;life.town[i].bond=was.bond;life.town[i].cousin=was.id+1;life.town[i].book=was.book;
}

/* from here on she's somebody you're courting, and another cousin turns up on the tree. Returns 0 if she said no */
int ask_cousin(struct game* g,int at,char* said) {
    struct cousin *c=&life.cousins[at],was=*c;
    int i=courting_spot();
    said[0]='\0';text_add(said,hand_first_name(c->id,c->person.origin));text_add(said,": ");
    if (i<0||c->person.style%5<3) {
        kin_bond(c->book,-1);c->bond=bigger(c->bond-1,0);
        text_add(said,cousin_no[c->person.style%4]);text_add(said," -1 bond.");return 0;
    }
    cousin_courted(at,i,g->year);life.town[i].bond=bigger(was.bond,2);
    house.partner=i;house.bond=life.town[i].bond;
    text_add(said,"\"I was wondering when you'd ask.\" You're courting now.");
    return 1;
}

/* puts them under the picture until the event is over. Either one can be NULL */
void show_faces(const struct person* a,const char* a_name,const struct person* b,const char* b_name) {
    event_faces[0]=a;event_names[0]=a_name;event_faces[1]=b;event_names[1]=b_name;
}
/* a cousin who's in town, a late supper, and a wife who went to bed early. It hardly ever comes to anything */
void cousin_night(struct game* g,int at,int* ans) {
    struct cousin *c=&life.cousins[at];
    struct event_info e;
    const char* options[3]={ "Walk her back to town","Sit up and talk","Kiss her" };
    char text[EVENTTEXTLEN],name[40];
    int age=g->year-c->person.born,i,pick;
    if (!house.married||!c->person.female||age<18||age>44||farmer_age(g->year)<18||rand_range(1,100)>18) { return; }
    copy_string(name,hand_first_name(c->id,c->person.origin));
    text[0]='\0';text_add(text,"Your cousin ");text_add(text,name);text_add(text," came for supper and it got late. Your wife went to bed. The fire's low, ");text_add(text,name);
    text_add(text," is telling you about somebody who left her, and she's sitting closer than she was an hour ago.");
    labor_event(&e,"A late supper",MAGENTA);show_faces(&c->person,name,NULL,NULL);
    pick=show_event(&e,text,options,3,ans);show_faces(NULL,"",NULL,"");
    if (pick==1) { c->bond=smaller(c->bond+1,5);copy_string(text,"You walked her back with a lantern. Your wife was awake when you got home, and she was glad to see you. +1 bond with ");text_add(text,name);text_add(text,".");outcome_say(text);return; }
    if (pick==2) { c->bond=smaller(c->bond+2,5);copy_string(text,"You talked till the fire went out, and then she slept in the good chair. +2 bond with ");text_add(text,name);text_add(text,".");outcome_say(text);return; }
    if (rand_range(1,100)>30+c->bond*8) {
        c->bond=bigger(c->bond-1,0);copy_string(text,name);text_add(text,": ");text_add(text,cousin_no[c->person.style%4]);text_add(text," -1 bond. You both agreed it was the cider.");outcome_say(text);return;
    }
    c->bond=5;copy_string(text,"She kissed you back. You blew out the lamp, and she didn't get back to the boarding house until morning.");
    if (rand_range(1,100)<=45) {
        life.trust=bigger(life.trust-3,0);house.bond=bigger(house.bond-2,1);life.town[house.partner].bond=house.bond;
        text_add(text," Your wife found a hairpin that isn't hers. She put it next to your plate at breakfast and didn't say anything. Her trust and bond fell.");
    } else { text_add(text," Nobody knows but the dog."); }
    i=courting_spot();
    if (i>=0&&life.pending<0&&rand_range(1,100)<=30) {
        /* she takes a room in town, and you'll hear from her */
        cousin_courted(at,i,g->year);life.pending=i;
        text_add(text," She's taken a room in town for the year, and won't say why.");
    }
    outcome_say(text);
}

/* ─── talking to somebody ───────────────────────────────────────── */

const char* wedding_talk[10]={
    "\"I give it six years. I gave the last one six years and it's been thirty.\"",
    "\"The cake is mostly plaster. Don't tell anybody. Eat around it.\"",
    "\"I cried at the part with the goat.\"",
    "\"I wore this to my own wedding, and to the trial.\"",
    "\"Is that the good punch or the preacher's punch?\"",
    "\"They look happy. Somebody should check on them.\"",
    "\"I'm not dancing. My knee knows what's coming.\"",
    "\"I sat on somebody's present. It was a vase.\"",
    "\"You haven't changed. I mean it. Is that the same shirt?\"",
    "\"I only came for the ham and to be seen near the ham.\""
};
const char* funeral_talk[8]={
    "\"They would've hated the flowers.\"",
    "\"They still had my good shovel.\"",
    "\"Never sick a day. Then sick one day.\"",
    "\"I keep looking at the door like they'll come in and complain.\"",
    "\"Nice ham. They always said they wanted a nice ham.\"",
    "\"The preacher said the wrong name twice. They would've laughed.\"",
    "\"You have their eyes. I don't mean anything by it.\"",
    "\"Somebody has to take the dog.\""
};

int party_guest(struct game* g,const struct party* p,struct guest* t,int* ans) {
    const char *choices[7],*notes[7];
    char text[700],name[60],role[90];
    int n=1,pick,news=0,lore=0,money=0,dance=0,peace=0,known=0,wedding=p->kind==PARTYWEDDING,at=NOPERSON,roll;
    const struct person *who=guest_person(t);
    struct relative *r=t->kind==GUESTKIN?&kin.who[t->at]:NULL;
    t->talked=1;
    if (t->kind==GUESTWOMAN) { meet_woman(g,t->at,wedding?"At the wedding":"At the funeral",ans);return 1; }
    name[0]='\0';guest_name(name,t);role[0]='\0';
    if (g->year-who->born<14) { party_kid(g,t,name,ans);return t->talked; }
    if (r) { kin_word(role,kin.self,t->at);text_add(role,", ");text_add(role,kin_job_name(t->at));text_add(role,", ");text_add(role,kin_places[r->place]);if (role[0]>='a') { role[0]-=32; } }
    else { text_add(role,resident_work(t->at)); }
    copy_string(text,wedding?wedding_talk[(who->style+t->at)%10]:funeral_talk[(who->style+t->at)%8]);
    text_add(text,"\n");
    if (r) {
        text_add(text,"Likes ");text_add(text,kin_like(who->style,0));text_add(text," and ");text_add(text,kin_like(who->style,1));
        text_add(text,". Can't stand ");text_add(text,kin_hates[who->style%KINHATES]);text_add(text,".");
        if (r->grudge) { text_add(text,"\n");kin_story(text,grudge_table[r->why],t->at,r->grudge,0); }
        if (r->secret&&r->known) { text_add(text,"\nYou know something: ");kin_story(text,secret_table[r->secret].text,t->at,0,secret_money(t->at)); }
        at=wedding?cousin_free(t->at,g->year):NOPERSON;
    }
    choices[0]="Just say hello";notes[0]="And that's them done.";
    news=n+1;choices[n]="Ask who isn't speaking";notes[n++]="Grudges and secrets. People talk at these things.";
    lore=n+1;choices[n]=r?"Ask about the old days":"Ask about the family";notes[n++]="+1 bond. A story from the family book.";
    money=n+1;choices[n]="Talk about money";notes[n++]="Prices, land, the bank and the weather.";
    if (r&&r->grudge==kin.self) { peace=n+1;choices[n]="Say you're sorry";notes[n++]="Works better the more they like you."; }
    else if (r&&r->grudge) { peace=n+1;choices[n]="Talk them into making up";notes[n++]="Works better the more they like you."; }
    if (r&&r->secret&&r->known==1) { known=n+1;choices[n]="Say what you know";notes[n++]="They might pay you to forget it, or never forgive you."; }
    if (at>=0&&n<7) { dance=n+1;choices[n]="Ask her to dance";notes[n++]="+1 bond."; }
    pick=person_menu(g,who,name,role,"",guest_bond(t),text,choices,notes,n,ans);*ans=0;
    if (pick==1) { return 0; }
    text[0]='\0';
    if (pick==news) {
        if (!hear_secret(r?t->at:0)||rand_range(0,3)==0) { hear_grudge(t->at*7+g->year); }
    } else if (pick==lore) {
        hear_story(t->at,g->year);if (r) { kin_bond(t->at,1); } else { bond_add(t->at,1); }
    } else if (pick==money) { hear_prices(g); }
    else if (pick==peace) {
        roll=25+r->bond*13+town.standing/8+(p->kind==PARTYFUNERAL?20:0);
        if (rand_range(1,100)<=roll) {
            kin_story(text,"@ and # shook hands. Somebody's aunt clapped.",t->at,r->grudge,0);
            kin_forgive(t->at,g->year);kin_bond(t->at,1);hear(text,GREEN);
        } else { kin_story(text,"@ said \"hm\" and went to look at the ham. -1 bond.",t->at,0,0);kin_bond(t->at,-1);hear(text,ORANGE); }
    } else if (pick==known) {
        roll=secret_table[r->secret].bad;
        if (rand_range(1,100)<=45) {
            money=bigger(town_dollars(1+smaller(r->money,60)/8),1);
            kin_story(text,"@ gave you $ and asked you to forget it. You forgot it.",t->at,0,money);
            g->money+=money;town_pay(JOBSHOPKEEPERS,-money);book_add("To forget it",money);r->money=bigger(r->money-10,0);kin_bond(t->at,-1);hear(text,GOLD);
        } else if (rand_range(1,100)<=roll) { secret_out(t->at,g->year,kin.self);kin_story(text,"@ yelled it out loud. Now everybody knows.",t->at,0,0);hear(text,RED); }
        else { kin_story(text,"@ laughed for a long time. \"That? Everybody knows that.\" +1 bond.",t->at,0,0);r->known=2;kin_bond(t->at,1);hear(text,GREEN); }
    } else if (pick==dance) {
        const char *next[2]={ "Say goodnight","Walk her home" },*costs[2]={ "She has to help with the plates.","It's a long road and a nice night." };
        kin_bond(t->at,1);
        kin_story(text,"You and @ danced until the fiddler ran out of songs.",t->at,0,0);
        /* most of the time it's only a dance */
        if (house.bond||rand_range(1,100)>40||courting_spot()<0) { hear(text,CYAN);return 1; }
        text_add(text,"\nShe isn't in a hurry to sit down.");
        if (person_menu(g,who,name,"At the wedding","",r->bond,text,next,costs,2,ans)==2) { ask_cousin(g,at,text);hear(text,GOLD); }
        else { hear("You said goodnight and stacked some plates.",WHITE); }
        *ans=0;
    }
    return 1;
}

/* ─── the room ──────────────────────────────────────────────────── */

const char* wedding_ends[12]={
    "The cake fell over. It was already leaning when you got there and you have witnesses.",
    "The fiddler and the preacher ran off together to start a band.",
    "Somebody's goat ate the vows. They did them again from memory and they were better.",
    "The two grandmothers arm wrestled. It isn't over.",
    "It rained. The hats all became one hat.",
    "The best man lost the ring, found a different ring, and nobody asked.",
    "The punch was mostly turpentine. Everybody had seconds.",
    "The wagon with the presents left early, on its own.",
    "A dog got married too, by accident. It's legal.",
    "The bride's father gave a toast that's still going.",
    "The barn floor gave out and the party went on in the cellar.",
    "Everybody went home happy, which nobody was ready for."
};

/* and what went on because of who was there */
const char* wedding_ours[KINDS][3]={
    { "Everybody said it was lovely and nobody said what they meant.","There was a queue for the cake. It was the best part.","It rained, and they all agreed it hadn't." },
    { "They had to saw a log in half before anybody could eat. It was a very thick log.","Everybody broke a plate for luck, and then there were no plates.","They stole the bride, as you do, and forgot which tavern." },
    { "The fight was at nine, so it was over in time for the dancing.","Somebody sang all ninety verses. People wept, mostly at eighty.","They rang a little bell to stop the arguments. It's cracked." },
    { "They banged pots under the window until somebody came out with wine.","The cake was a tower of cream puffs. It had a view.","There were nine courses. The sixth was a rest." },
    { "They wrapped the two of them in one blanket, and that was that.","The drum went until sunup and nobody was tired.","The grandmothers gave a speech each. The whole river was quiet." },
    { "They jumped the broom, and then the preacher did.","The choir came to sing one song, and it's Tuesday.","There was enough food for everybody, twice, and somebody's aunt had made all of it." },
    { "Every time somebody hit a glass they had to kiss. There were a lot of glasses.","The bride's crown weighed nine pounds. She never put a foot wrong.","The speeches were short. One of them was \"yes\"." },
    { "It was day three, and they'd only just started on the soup.","They met them with bread and salt, and then with vodka, and then with a chair.","Everybody shouted \"bitter\" until they kissed, and then shouted it some more." }
};

void party_room(struct game* g,const struct party* p,const struct guest* list,int count,int next,int did,int mine) {
    int n,x,y,wedding=p->kind==PARTYWEDDING,left=0;
    char t[200];
    const struct person *a=p->a?&kin.who[p->a].person:&p->who[0],*b=p->b?&kin.who[p->b].person:&p->who[1];
    const char *name=wedding?"The wedding":"The funeral";
    unsigned int wall=wedding?COLRGB(70,40,60):COLRGB(34,34,44);
    ui_screen(name,wedding?GOLD:GRAY);
    t[0]='\0';if (p->a) { kin_full(t,p->a); } else { text_add(t,p->name[0]); }
    if (wedding) { text_add(t," & ");if (p->b) { text_add(t,kin_at(p->b)->name); } else { text_add(t,p->name[1]); } }
    gfx_draw_big_string(30,64,t,my_strlen(t)>34?1:2,wedding?GOLD:WHITE);
    t[0]='\0';
    if (p->a==kin.self) { text_add(t,"Your "); } else if (p->a) { text_add(t,"Your ");kin_word(t,kin.self,p->a);text_add(t,"'s "); } else { text_add(t,"A "); }
    text_add(t,wedding?"wedding":"funeral");text_add(t,p->a?"":" in town");
    for (n=0;n<count;n++) { left+=!list[n].talked; }
    text_add(t,mine?".  ":". Two days away, so 3% less grows. ");
    if (left) { text_add_int(t,left);text_add(t,left==1?" person left to talk to.":" people to talk to."); } else { text_add(t,"You talked to everybody."); }
    y=gfx_draw_wrapped(30,82,wedding?76:74,t,WHITE);
    gfx_draw_wrapped(30,y+2,wedding?76:74,town_note,CYAN);
    /* the happy couple, or whoever it's all about */
    gfx_rect_fill(30,126,740,214,wall);
    gfx_rect_fill(30,284,740,56,wedding?BROWN:COLRGB(60,50,44));
    if (wedding) {
        for (x=0;x<18;x++) { for (y=0;y<9;y++) { gfx_hline(48+x*40+y/2,62+x*40-y/2,136+y,x%3==0?RED:x%3==1?GOLD:WHITE); } }
        gfx_hline(30,769,135,WHITE);
        portrait_stand(690,124,3,70,a,g->year,3);portrait_stand(744,124,3,70,b,g->year,3);
        draw_sprite(SPRHEART,707,56,2);
    } else {
        for (x=60;x<760;x+=136) { gfx_rect_fill(x,150,6,40,WHITE);gfx_rect_fill(x+1,142,4,8,ORANGE); }
        gfx_rect_fill(640,62,130,58,BROWN);gfx_rect(640,62,130,58,GOLD);
        portrait(676,63,3,a,p->a&&kin.who[p->a].died?kin.who[p->a].died:g->year,-1);
        gfx_rect_hatch(676,63,56,56,COLRGB(60,40,24),4);
    }
    for (n=0;n<count;n++) {
        const struct person *who=guest_person(&list[n]);
        int bond=guest_bond(&list[n]);
        x=400+(2*n-count+1)*73;
        portrait_stand(x,284,5,138,who,g->year,bond);
        gfx_rect_fill(x-71,284,142,54,NAVY);
        if (list[n].kind==GUESTKIN&&kin.who[list[n].at].grudge==kin.self) { gfx_rect(x-71,284,142,54,RED); }
        t[0]='\0';guest_name(t,&list[n]);if (my_strlen(t)>17) { for (y=0;t[y]!=' ';y++) { } t[y]='\0'; }
        gfx_draw_raw(x-4*(int)my_strlen(t),287,t,GOLD);
        person_strip(x,309,2,138,who,list[n].kind==GUESTKIN||list[n].kind==GUESTTOWN?"":local_traits[list[n].at],g->year);
        t[0]='\0';
        if (list[n].kind==GUESTKIN) { kin_word(t,kin.self,list[n].at);if (t[0]>='a') { t[0]-=32; } }
        else { text_add(t,list[n].kind==GUESTTOWN?(g->year-who->born<14?"From town":resident_work(list[n].at)):local_traits[list[n].at]); }
        /* the ones you already talked to are gray */
        text_add(t,", ");text_add_int(t,g->year-who->born);draw_middle(x-69,298,138,t,list[n].talked?GRAY:WHITE);
        /* a green sign when you're done with them, and a gold one when you aren't */
        gfx_rect_fill(x-44,141,88,15,list[n].talked?COLRGB(20,110,50):COLRGB(120,86,10));gfx_rect(x-44,141,88,15,list[n].talked?GREEN:GOLD);
        gfx_draw_raw(x-(list[n].talked?26:32),145,list[n].talked?"Talked":"Say hello",WHITE);
        if (list[n].talked) { gfx_line(x+28,148,x+31,152,WHITE);gfx_line(x+31,152,x+38,143,WHITE); }
        for (y=0;y<5;y++) { gfx_rect_fill(x-29+12*y,329,9,7,y<bond?GOLD:BLACK); }
        if (!list[n].talked) { add_hitbox(x-71,140,142,198,n+2); }
    }
    if (next<0) { copy_string(t,"Go home"); }
    else { copy_string(t,"Talk to ");n=(int)my_strlen(t);guest_name(t,&list[next]);while (t[n]&&t[n]!=' ') { n++; } t[n]='\0'; }
    add_button(30,352,176,32,t,1,0,next<0);
    if (!(did&1)) { add_button(218,352,176,32,wedding?"Give a toast":"Say a few words",count+2,0,0); }
    if (!(did&2)) { add_button(406,352,176,32,wedding?"Eat some cake":"Eat some ham",count+3,0,0); }
    if (!(did&4)) { add_button(594,352,176,32,wedding?"Dance":"Dig",count+4,0,0); }
    gfx_draw_raw(30,398,"What you've heard so far",GOLD);
    for (n=0,y=416;n<heard_count;n++) { y=gfx_draw_wrapped(30,y,92,heard[n],heard_color[n])+5; }
    if (!heard_count) { gfx_draw_raw(30,416,"Nothing yet. Click somebody and ask them something.",GRAY); }
    ui_hint(!left?"You talked to everybody, so you can go home now.":wedding?"You can't leave until you've talked to everybody. A red frame means they're mad at you.":"Talk to everybody before you go. People forgive things at funerals.");
}

/* a toast or a eulogy: what you say, and whether it lands */
void party_speech(struct game* g,const struct party* p,const struct guest* list,int count,int* ans) {
    const char* toast[4]={ "Tell a funny story","Say something kind","Keep it short","Tell the truth" };
    const char* words[4]={ "Tell a funny story","Say what they were like","Keep it short","Tell the truth" };
    const char* notes[4]={ "Wits help. It might be the wrong story.","Safe. +1 bond with some of them.","Nobody ever got mad at a short one.","Something comes out." };
    char text[300],name[60];
    int pick,n,wits=gene_sum(&life.self,GENEWITS)+rand_range(-2,4),wedding=p->kind==PARTYWEDDING;
    copy_string(name,farmer_name());
    copy_string(text,wedding?"Everybody stops chewing and looks at you. Somebody taps a glass and breaks it.":"The preacher asks if anybody has something to say. The room goes quiet, and then looks at you.");
    pick=person_menu(g,&life.self,name,wedding?"The toast":"A few words","",-1,text,wedding?toast:words,notes,4,ans);*ans=0;
    if (pick==1) {
        if (wits>=3) { for (n=0;n<count;n++) { guest_likes(&list[n]); } standing_add(5);hear("You told the one about the mule and the bishop. A man fell off his chair. +1 bond with everybody here.",GREEN); }
        else {
            hear("You told the wrong story. Half the room looked at the other half.",RED);standing_add(-3);
            for (n=0;n<count;n++) { if (list[n].kind==GUESTKIN&&rand_range(0,1)) { kin_grudge(list[n].at,kin.self,GRUDGEPARTY,g->year);break; } }
        }
    } else if (pick==2) {
        for (n=0;n<count;n++) { if (rand_range(0,1)) { guest_likes(&list[n]); } }
        life.self.mood=smaller(life.self.mood+4,100);hear(wedding?"You said something nice and meant it. Two aunts cried. +1 bond with some of them.":"You said what they were like. People nodded at the right parts. +1 bond with some of them.",GREEN);
    } else if (pick==3) { standing_add(2);hear(wedding?"\"To them.\" Everybody drank. Best toast of the night.":"\"They were here, and now it's quieter.\" The preacher wrote it down.",WHITE); }
    else {
        for (n=0;n<count;n++) { if (list[n].kind==GUESTKIN&&kin.who[list[n].at].secret&&kin.who[list[n].at].known<2) { break; } }
        if (n<count) { hear("You told the truth. All of it. Somebody dropped the potatoes.",MAGENTA);secret_out(list[n].at,g->year,kin.self); }
        else { hear("You told the truth. It turns out everybody already knew.",WHITE);standing_add(1); }
    }
}

/* ─── the will ──────────────────────────────────────────────────── */

void read_will(struct game* g,int dead,int* ans) {
    struct event_info e;
    const char* options[3];
    char text[EVENTTEXTLEN],share[60],extra[80];
    struct relative *r=kin_at(dead);
    int list[16],count=kin_children(dead,list,16,1),n,other=0,mine=0,thing=-1,pick,cash,heir=0,widow=r->spouse&&kin_alive(r->spouse);
    if (r->father==kin.self||r->mother==kin.self||dead==kin.who[kin.self].spouse) { kin_divide(dead,g->year);return; }
    for (n=0;n<count;n++) { if (list[n]==kin.self) { heir=1; } else if (kin_age(list[n],g->year)>=16&&!other) { other=list[n]; } }
    /* somebody without kids leaves it to whoever wrote to them */
    if (!count&&!widow&&r->bond>=2) { heir=1; }
    if (!heir) { kin_divide(dead,g->year);return; }
    for (n=0;n<HEIRLOOMS;n++) { if (kin.things[n].made&&kin.things[n].owner==dead&&(thing<0||rand_range(0,1))) { thing=n; } }
    mine=count?r->money/bigger(count+widow,1):r->money;
    cash=mine>0?bigger(town_dollars(mine),1):0;
    text[0]='\0';kin_story(text,"A lawyer with a cold reads what @ left. ",dead,0,0);
    if (cash) { text_add(text,"You get $");text_add_int(text,cash);text_add(text,thing>=0?" and ":". "); }
    if (thing>=0) { text_add(text,cash?"":"You get ");text_add(text,heirloom_name(thing));text_add(text,". ");text_add(text,heirloom_table[kin.things[thing].kind].about);text_add(text," "); }
    if (!cash&&thing<0) { text_add(text,"It's a drawer of string, and advice. ");if (rand_range(0,1)) { return; } }
    if (other) { kin_story(text,"Your ~ @ is sitting very still.",other,0,0); } else { text_add(text,"Nobody else came."); }
    options[0]="Take what it says";
    copy_string(share,"Split it down the middle");
    if (other) { share[0]='\0';kin_story(share,thing>=0?"Give @ the best part":"Split yours with @",other,0,0); }
    copy_string(extra,"Say there should've been more");
    options[1]=share;options[2]=extra;
    labor_event(&e,"The will",GOLD);
    pick=show_event(&e,text,options,other?3:1,ans);
    r->money=bigger(r->money-mine,0);
    if (pick==2) {
        cash/=2;if (thing>=0) { heirloom_to(thing,other,g->year,0);thing=-1; }
        kin_bond(other,2);if (kin.who[other].grudge==kin.self) { kin_forgive(other,g->year); }
        kin_mood(other,10);text[0]='\0';kin_story(text,"@ hugged you too hard and left with it. +2 bond.",other,0,0);remember_home(text,GREEN);
    } else if (pick==3) {
        if (rand_range(1,100)<=35+gene_sum(&life.self,GENEWITS)*5) { cash+=bigger(town_dollars(bigger(r->money/2,6)),1);remember_home("The lawyer found another page. It was stuck to his lunch.",GOLD); }
        else { cash=cash*2/3;remember_home("The lawyer billed you for the argument.",ORANGE); }
        kin_grudge(other,kin.self,GRUDGEWILL,g->year);
    } else if (other&&thing>=0&&rand_range(1,100)<=40) { kin_grudge(other,kin.self,GRUDGEWILL,g->year); }
    if (cash>0) { g->money+=cash;town_pay(JOBRICHFOLKS,-cash);book_add("Inheritance",cash); }
    if (thing>=0) { heirloom_to(thing,kin.self,g->year,0); }
    kin_divide(dead,g->year);
}

/* your brothers and sisters, after the farm went to you */
void divide_farm(struct game* g,int old,int* ans) {
    struct event_info e;
    const char* options[3];
    char text[EVENTTEXTLEN],pay[60],some[60];
    int list[16],count=kin_children(old,list,16,1),n,others=0,each=bigger(town_dollars(8),1),total,pick,thing;
    for (n=0;n<count;n++) { if (list[n]!=kin.self&&kin_age(list[n],g->year)>=12) { list[others++]=list[n]; } }
    for (thing=0;thing<HEIRLOOMS;thing++) { if (kin.things[thing].made&&kin.things[thing].owner==old) { heirloom_to(thing,kin.self,g->year,0); } }
    if (!others) { return; }
    total=each*others;
    text[0]='\0';text_add(text,"The farm is yours. ");
    for (n=0;n<smaller(others,4);n++) { text_add(text,n?", ":"");text_add(text,kin.who[list[n]].name); }
    text_add(text,others==1?" got a clock and a firm handshake, and is looking at you.":" got a clock and a firm handshake to share, and they're all looking at you.");
    copy_string(pay,"Give each of them $");text_add_int(pay,each);
    copy_string(some,"Promise them Christmas on the farm");
    options[0]=pay;options[1]=some;options[2]="A farm is a farm";
    labor_event(&e,"The farm is yours",GOLD);
    pick=show_event(&e,text,options,3,ans);
    if (pick==1&&g->money<total) { remember_home("You counted the money twice. There isn't enough of it.",ORANGE);pick=2; }
    if (pick==1) { g->money-=total;town_pay(JOBSHOPKEEPERS,total);book_add("Brothers and sisters",-total); }
    for (n=0;n<others;n++) {
        if (pick==1) { kin_bond(list[n],2);kin_mood(list[n],10);kin.who[list[n]].money+=8; }
        else if (rand_range(1,100)<=(pick==2?25:60)) { kin_grudge(list[n],kin.self,GRUDGEFARM,g->year); }
    }
    remember_home(pick==1?"Nobody can say you weren't fair, and two of them tried.":pick==2?"They'll be here every Christmas until you die.":"They left without finishing the pie.",pick==1?GREEN:pick==2?WHITE:ORANGE);
}

/* ─── going ─────────────────────────────────────────────────────── */

/* the names, like "Your cousin Rose is marrying Otto" */
void party_title(char* text,const struct party* p) {
    if (p->a) { text_add(text,"Your ");kin_word(text,kin.self,p->a);text_add(text," ");text_add(text,kin_at(p->a)->name); }
    else { text_add(text,p->name[0]); }
    if (p->kind==PARTYFUNERAL) { return; }
    text_add(text," is marrying ");text_add(text,p->b?kin_at(p->b)->name:p->name[1]);
}

void run_party(struct game* g,struct party* p,int mine,int* ans) {
    struct guest list[GUESTS+1];
    int count=guest_list(g,p,list),next,did=0,pick,n,wedding=p->kind==PARTYWEDDING; /* did: 1 the speech, 2 the food, 4 the dancing */
    char text[200];
    const char* end;
    heard_count=0;town_note[0]='\0';kin.parties++;
    if (!mine) { labor.bonus-=3; }
    for (;;) {
        for (next=0;next<count&&list[next].talked;next++) { }
        if (next==count) { next=-1; }
        gui_basic_utils(g->money,g->year);
        print_text(wedding?"\n=== The wedding ===\n":"\n=== The funeral ===\n");print_text(next<0?"1-Go home\n":"1-Talk to the next one\n");
        for (n=0;n<count;n++) { text[0]='\0';text_add_int(text,n+2);text_add(text,"-");guest_name(text,&list[n]);text_add(text,list[n].talked?", done\n":"\n");print_text(text); }
        if (!(did&1)) { print_int(count+2);print_text(wedding?"-Give a toast\n":"-Say a few words\n"); }
        print_int(count+3);print_text("-Eat\n");print_int(count+4);print_text(wedding?"-Dance\n":"-Dig\n");
        for (n=0;n<heard_count;n++) { print_text(heard[n]);print_text("\n"); }
        if (gfx_ready()) { party_room(g,p,list,count,next,did,mine); }
        pick=wait_for_pick("What do you do? ",count+4,ans);*ans=0;town_note[0]='\0';
        if (pick==1&&next<0) { break; }
        if (pick==1) { pick=next+2; }
        if (pick<count+2) { if (!list[pick-2].talked) { party_guest(g,p,&list[pick-2],ans); } continue; }
        n=1<<(pick-count-2);
        if (did&n) { continue; }
        did|=n;
        if (n==1) { party_speech(g,p,list,count,ans); }
        else if (n==2) { hear(wedding?"The cake was good, except for the plaster part. You feel better.":"It was a very nice ham.",WHITE);life.self.mood=smaller(life.self.mood+3,100); }
        else if (wedding) {
            for (n=0;n<count;n++) { if (rand_range(0,2)==0) { guest_likes(&list[n]); } }
            standing_add(3);hear("You danced with a grandmother, a judge and a chair. The town likes you a little more.",CYAN);
        } else { standing_add(4);for (n=0;n<count;n++) { if (list[n].kind==GUESTKIN&&list[n].at&&rand_range(0,1)) { kin_bond(list[n].at,1); } } hear("You took a turn with the shovel. People remember who took a turn. The town likes you a little more.",WHITE); }
    }
    hear(wedding?"The lamps burned down and everybody found their hats.":"They filled it in, and everybody walked back slowly.",GRAY);
    if (wedding) {
        n=rand_range(0,11);
        end=rand_range(0,1)?wedding_ours[town_culture(g->year)][n%3]:wedding_ends[n];
        if (p->a) { kin_log(g->year,GOLD,end,p->a,p->b,0); }
        remember_home(end,GOLD);
        if (n==3||n==9) { standing_add(1); }
        if (p->a) { kin_bond(p->a,1); }
    }
}

/* a wedding or a funeral you've heard about */
void party_invite(struct game* g,struct party* p,int* ans) {
    struct event_info e;
    const char* options[4];
    char text[EVENTTEXTLEN],gift[60];
    int cost=bigger(1,town_dollars(3)),pick,wedding=p->kind==PARTYWEDDING;
    text[0]='\0';party_title(text,p);
    if (wedding) {
        text_add(text,". ");
        if (p->a) { text_add(text,kin.who[p->a].live==LIVEHOME?"It's on your own farm, and everybody is coming. ":"They want you there. It's two days on the road each way, and everybody in the family who can still sit on a wagon is going. "); }
        else { text_add(text,"The whole town is going. "); }
        text_add(text,"Weddings are where you find out who's mad, who's broke and who can dance.");
        copy_string(gift,"Go, with a present $");text_add_int(gift,cost);
        options[0]=gift;options[1]="Go, and eat";options[2]="Send a nice letter";
    } else {
        text_add(text," died ");text_add(text,cause_words[p->cause]);text_add(text,". The funeral is on Saturday. ");
        text_add(text,p->a?"The family will be there, and so will the lawyer.":"There will be ham.");
        copy_string(gift,"Go, and pay for the flowers $");text_add_int(gift,cost);
        options[0]=gift;options[1]="Go";options[2]="Stay home and work";
    }
    labor_event(&e,wedding?"A wedding":"A funeral",wedding?GOLD:GRAY);
    if (p->a) { show_faces(&kin.who[p->a].person,kin.who[p->a].name,wedding&&p->b?&kin.who[p->b].person:NULL,kin_at(p->b)->name); }
    else { show_faces(&p->who[0],"",wedding?&p->who[1]:NULL,""); }
    pick=show_event(&e,text,options,3,ans);
    show_faces(NULL,"",NULL,"");
    if (pick==1&&g->money<cost) { pick=2; }
    if (pick==1) {
        g->money-=cost;town_pay(JOBSHOPKEEPERS,cost);book_add(wedding?"Wedding present":"Flowers",-cost);
        if (p->a) { kin_bond(wedding?p->a:kin_at(p->a)->spouse,1);if (wedding) { kin_bond(p->b,1); } }
        standing_add(2);
    }
    if (pick==3) {
        if (p->a&&wedding&&rand_range(1,100)<=22) { kin_grudge(p->a,kin.self,GRUDGECHILD,g->year); }
        remember_home(wedding?"You wrote four pages and crossed out three.":"You worked through it. It was a quiet day.",GRAY);
        if (!wedding&&p->a) { kin_divide(p->a,g->year); }
        return;
    }
    run_party(g,p,0,ans);
    if (!wedding&&p->a) { read_will(g,p->a,ans); }
}

/* the day you get married, or the day you marry into whatever this is */
void your_wedding(struct game* g,int* ans) {
    struct party p;
    mem_set(&p,0,sizeof(p));
    p.kind=PARTYWEDDING;p.a=kin.self;p.b=kin.who[kin.self].spouse;
    if (!p.b||kin.who[p.b].died) { return; }
    run_party(g,&p,1,ans);
    copy_string(town_note,"You're married. Everybody is still in the yard.");
}

/* ─── family trouble ────────────────────────────────────────────── */

#define WHOKIN 0        /* anybody grown who lives somewhere else */
#define WHOPARENT 1
#define WHOSIBLING 2
#define WHOKID 3        /* 8 to 17, at home */
#define WHOGROWN 4      /* a kid of yours over 18 */
#define WHOWIFE 5
#define WHOCOUSIN 6
#define WHOMAD 7        /* somebody with a grudge against you. */
#define WHOFEUD 8       /* a is mad at b */
#define WHOSECRET 9     /* you know theirs */
#define WHOOWNER 10     /* has an heirloom */
#define WHOYOUOWN 11    /* anybody, while you have an heirloom */
#define WHONEVER 12     /* only comes after something else */

#define DONOTHING 0
#define DOMADYOU 1      /* a gets mad at you */
#define DOMADB 2        /* a gets mad at b */
#define DOPEACE 3       /* a stops being mad */
#define DOSECRET 4      /* what a is hiding comes out */
#define DOTAKE 5        /* you get a's heirloom */
#define DOGIVE 6        /* a gets one of yours */
#define DOVISIT 7       /* a comes to town, if a is one of the four cousins */
#define DOLATER 8       /* the next thing in the table happens, in a couple of years */
#define DOMARRY 9

struct drama {
    const char* name;
    const char* text;
    int who,first;
    const char* pick[3];
    int cost;                   /* of the first choice, in dollars at 1800 prices. $ in the text is this one */
    const char* good[3];
    const char* bad[3];         /* NULL when it always works */
    int odds[3];                /* percent it goes the good way */
    int does[3][6];             /* money, bond with a, bond with b, your mood, percent of the harvest, and one of the DO numbers */
    int fails[3];               /* the DO number when it goes the bad way */
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct drama drama_table[DRAMAS]={
    { "Hat in hand","Your ~ @ is at the gate, hat in hand. The business with the $ hats didn't work out. Could you lend that much, just until spring?",WHOKIN,0,
        { "Lend $","Give them a week of work","Say no" },8,
        { "@ promised twice. That's one more than usual.","@ fixed the fence and ate like three people. +3% harvest.","@ said it was fine in a voice that wasn't." }, { NULL,NULL,"@ went home and told everybody." }, { 100,100,55 },
        { { -8,2,0,0,0,DOLATER }, { 0,1,0,0,3,0 }, { 0,-1,0,-2,0,0 } }, { 0,0,DOMADYOU } },
    { "The money comes back","Two years ago you lent your ~ @ money for hats. Today a wagon stops at the gate.",WHONEVER,0,
        { "Go out and look" },0, { "It's all there, and a hat. The hat is terrible." }, { "It isn't money. It's 200 hats." }, { 60 }, { { 11,1,0,3,0,0 } }, { 0 } },
    { "The fence line","Your ^ # wrote. @ moved the fence again and # wants you to say whose side of the creek it is.",WHOFEUD,0,
        { "Say @ is right","Say # is right","Say the creek is right" },0,
        { "@ framed your letter.","# read it out loud in church.","They both agree that you're no help. It's the first thing they've agreed on." }, { NULL,NULL,"Now they're both mad, but not at each other." }, { 100,100,45 },
        { { 0,2,-1,0,0,0 }, { 0,-1,2,0,0,0 }, { 0,1,1,0,0,DOPEACE } }, { 0,0,DOPEACE } },
    { "Supper for two enemies","@ still won't talk to #. Your mother's old trick was to lock both of them in the smokehouse with one ham.",WHOFEUD,0,
        { "Lock them in","Write them both a letter","Leave it" },0,
        { "They came out friends. There was no ham left.","It took three letters and a drawing.","Not everything needs you." }, { "They came out with a chair leg each.","@ corrected your spelling and sent it back.",NULL }, { 55,40,100 },
        { { 0,1,1,4,0,DOPEACE }, { 0,1,1,2,0,DOPEACE }, { 0,0,0,0,0,0 } }, { DOMADYOU,0,0 } },
    { "Christmas","It's your turn to have everybody for Christmas. @ and 14 others are on the way, and one of them is bringing a tuba.",WHOKIN,0,
        { "Do it right $","Do it cheap","Hide in the barn" },6,
        { "Nobody cried, or everybody did at the same time. It was a good one.","You served turnips six ways. They still talk about the fourth way.","They sang at the house for an hour and then ate everything." }, { NULL,"Somebody counted the potatoes out loud.","They found you. You were wearing the horse blanket." }, { 100,60,50 },
        { { -6,2,0,8,0,0 }, { -1,1,0,2,0,0 }, { 0,-1,0,3,0,0 } }, { 0,DOMADYOU,DOMADYOU } },
    { "What you know","Your ~ @ sent a very polite letter. They heard that you heard about the thing. They'd like to know what you plan to do.",WHOSECRET,0,
        { "Promise to say nothing","Ask for something nice","Tell everybody" },0,
        { "@ sent a cheese. You both know what the cheese means.","A box came with no name on it. There was money in it.","It went around the family in nine days. A record." }, { NULL,"@ told on themselves first and blamed you.",NULL }, { 100,55,100 },
        { { 0,2,0,2,0,0 }, { 9,-2,0,0,0,0 }, { 0,-3,0,0,0,DOSECRET } }, { 0,DOSECRET,0 } },
    { "It came out at supper","Everybody was having a nice time. Then your ~ @ had a third cup of cider and stood up.",WHOKIN,0,
        { "Pull them back down","Let them talk","Start singing" },0,
        { "@ sat. Whatever it was, it was close.","Well. Now everybody knows.","Everybody joined in, out of fear." }, { "@ said it from the floor.",NULL,"You don't have the voice for it, and it came out anyway." }, { 60,100,50 },
        { { 0,1,0,0,0,0 }, { 0,0,0,2,0,DOSECRET }, { 0,1,0,3,0,0 } }, { DOSECRET,0,DOSECRET } },
    { "The heirloom","Your ~ @ has the thing you were always going to get. Everybody knows it. Grandma said so, once, near a window.",WHOOWNER,0,
        { "Buy it for $","Take it when they're asleep","Let it go" },12,
        { "@ counted the money and then handed it over with both hands.","It was easier than it should've been.","It's just a thing. You think about it every day." }, { "@ took the money and gave you a different one.","The floor had one loud board, and you found it.",NULL }, { 85,50,100 },
        { { -12,0,0,5,0,DOTAKE }, { 0,-2,0,2,0,DOTAKE }, { 0,1,0,-2,0,0 } }, { 0,DOMADYOU,0 } },
    { "Somebody was in the house","Nothing is missing, except the one thing. There's a wagon track that leans to the left, and your ~ @ has a wagon that leans to the left.",WHOYOUOWN,0,
        { "Ride after them","Say they can keep it","Tell the sheriff" },0,
        { "You caught up at the bridge. @ said it fell into the wagon.","@ sent a letter with one word in it. The word was \"good\".","The sheriff brought it back and wants to know what it is." }, { "The road forked. You picked the other one.",NULL,"The sheriff says it's a family matter. The sheriff is also family." }, { 60,100,50 },
        { { 0,-1,0,3,-2,0 }, { 0,2,0,-4,0,DOGIVE }, { 0,-2,0,0,0,0 } }, { DOGIVE,0,DOGIVE } },
    { "The new preacher","Your ~ @ has started a church in a tent. There are rules about hats. @ wants the whole family to come, and to bring shovels.",WHOKIN,1820,
        { "Go once","Send $ for the tent","Say you're busy until you die" },4,
        { "It was mostly singing and digging. You don't know what the hole was for.","@ put your name on a pole.","@ is praying for you. Loudly, on Tuesdays." }, { "You joined by accident. It took a month to get out. -4% harvest.",NULL,NULL }, { 65,100,100 },
        { { 0,1,0,3,-1,0 }, { -4,2,0,0,0,0 }, { 0,-1,0,1,0,0 } }, { 0,0,0 } },
    { "A baby on the porch","There's a basket on the porch. In it is a note from your ~ @ and a goat. The note says \"just for a while\".",WHOKIN,0,
        { "Keep the goat","Take it back","Name it after @" },0,
        { "It eats the laundry, the fence and one hymn book. You're attached to it.","It beat you home.","@ is honored. The goat is not." }, { NULL,NULL,"@ did not think it was funny." }, { 100,100,60 },
        { { 0,1,0,5,-1,0 }, { 0,-1,0,0,-1,0 }, { 0,1,0,4,0,0 } }, { 0,0,DOMADYOU } },
    { "Running away to sea","@ is packing a bag with a spoon and two potatoes. They heard about pirates and it sounded better than the turnips.",WHOKID,0,
        { "Give them the big speech","Pack them a lunch","Hide the potatoes" },0,
        { "@ cried, you cried, the dog cried. The turnips are fine.","They got as far as the creek and were home for supper.","No one goes to sea without potatoes." }, { "@ said pirates don't give speeches.",NULL,"@ found your potatoes too." }, { 70,100,70 },
        { { 0,1,0,2,0,0 }, { 0,2,0,3,-1,0 }, { 0,0,0,1,0,0 } }, { DOMADYOU,0,0 } },
    { "The brown jug","You found @ asleep in the corn next to an empty brown jug. @ says it was the pig. The pig does look happy.",WHOKID,0,
        { "Have a long talk","Laugh","Make them plow" },0,
        { "They listened to nearly half of it.","You both know a pig that likes cider now.","The straightest rows you've ever had. +2% harvest." }, { "@ says you're the one who left it by the pig.",NULL,"The rows spell something." }, { 70,100,75 },
        { { 0,1,0,0,0,0 }, { 0,2,0,3,0,0 }, { 0,-1,0,0,2,0 } }, { 0,0,DOMADYOU } },
    { "Not a farmer","@ came home from school and said it out loud: they don't want to be a farmer. They want to draw birds.",WHOKID,0,
        { "Buy the paints $","Say birds don't pay","Ask to see the birds" },3,
        { "The barn has a heron on it now. It's a good heron.","@ went quiet and planted beans.","They're good birds. You didn't know that about @." }, { NULL,"@ drew you. As a vulture.",NULL }, { 100,50,100 },
        { { -3,3,0,5,0,0 }, { 0,-2,0,-3,1,0 }, { 0,2,0,4,0,0 } }, { 0,DOMADYOU,0 } },
    { "The good plate","The good plate is broken. @ says it was the cat. You don't have a cat.",WHOKID,0,
        { "Ask again","Get a cat","Let it be the cat" },0,
        { "It was @. It was also you, a little. You left it on the edge.","Now you have a cat, and it breaks plates.","@ knows that you know. It's working on them." }, { "@ stuck to it. There's a drawing of the cat now.",NULL,NULL }, { 70,100,100 },
        { { 0,1,0,0,0,0 }, { -1,2,0,6,0,0 }, { 0,1,0,0,0,0 } }, { 0,0,0 } },
    { "Home for good","@ is back, with one suitcase and a face you know not to ask about. \"Just for a while.\"",WHOGROWN,0,
        { "Set another plate","Ask what happened","Say it's a small house" },0,
        { "@ stayed a month, fixed the roof and left happier. +3% harvest.","It was about money, and a horse, and money.","@ found a room in town. You see them at church. They wave." }, { NULL,"@ said it was nothing, and slammed the nothing.","@ left without the suitcase. It's still on the porch." }, { 100,65,40 },
        { { 0,2,0,5,3,0 }, { 0,1,0,0,0,0 }, { 0,-2,0,-6,0,0 } }, { 0,0,DOMADYOU } },
    { "Who's getting the farm","@ wants to know, not for any reason, just wondering, who's getting the farm.",WHOGROWN,0,
        { "Say it hasn't been decided","Say you're not dead yet","Talk about it for real" },0,
        { "It hasn't. That's the problem.","@ laughed. A little early, but they laughed.","It took all night. You both feel better, and older." }, { "@ wrote it down with the date.","@ said \"I know\", and it wasn't how you'd want it said.",NULL }, { 65,60,100 },
        { { 0,0,0,0,0,0 }, { 0,1,0,1,0,0 }, { 0,2,0,3,-1,0 } }, { DOMADYOU,DOMADYOU,0 } },
    { "The wrong bed","Your wife moved the bed to the other wall. You've walked into it nine times. She says it's better there.",WHOWIFE,0,
        { "Say it's better there","Move it back at night","Sleep in the barn" },0,
        { "She smiled. You bought peace for one shin.","She moved it to the porch. You sleep on the porch now.","The cow is quieter than you'd think." }, { NULL,"She heard. She let you finish, and then she lit the lamp.",NULL }, { 100,40,100 },
        { { 0,2,0,2,0,0 }, { 0,0,0,1,0,0 }, { 0,-2,0,-4,0,0 } }, { 0,DOMADYOU,0 } },
    { "Her mother","Your wife's mother is coming to stay. She has views about the floor, the kids, the bread and your face.",WHOWIFE,0,
        { "Be nice for a month","Have a lot of work to do","Agree with everything" },0,
        { "Nobody has ever been so nice for so long. Your wife noticed.","The far field has never looked better. +3% harvest.","She ran out of views on the ninth day and went home." }, { "You made it to the 26th.","She found the far field.",NULL }, { 65,70,100 },
        { { 0,2,0,-3,0,0 }, { 0,-1,0,2,3,0 }, { 0,1,0,-5,0,0 } }, { 0,0,0 } },
    { "A letter you weren't supposed to see","There's a letter to your wife in a man's handwriting. It smells like horses.",WHOWIFE,0,
        { "Ask her","Read it","Put it back" },0,
        { "It's from her brother. He wants money.","It's from her brother. Now you have to pretend you don't know he wants money.","You put it back exactly how it was. She knew anyway, and she liked that." }, { "She said that you should've known, and it's a fair point.","She was standing right behind you.",NULL }, { 75,50,100 },
        { { 0,1,0,0,0,0 }, { 0,0,0,-2,0,0 }, { 0,2,0,0,0,0 } }, { 0,DOMADYOU,0 } },
    { "Her cooking","It's a new recipe. It's gray. It moved. Everybody is looking at you.",WHOWIFE,0,
        { "Ask for more","Feed it to the dog","Tell the truth" },0,
        { "You were sick for a week, and loved for a year. -2% harvest.","The dog buried it. Then the dog buried the bowl.","She tasted it. You had bread. It was the best supper in months." }, { NULL,"The dog brought it back.","She put down the spoon and went for a very long walk." }, { 100,60,55 },
        { { 0,3,0,0,-2,0 }, { 0,0,0,1,0,0 }, { 0,1,0,4,0,0 } }, { 0,DOMADYOU,DOMADYOU } },
    { "The old man's pipe","Your ~ @ fell asleep with a lit pipe in the hayloft. There's still a loft. There's less hay.",WHOPARENT,0,
        { "Take the pipe away","Build a bench by the pond $","Say nothing" },2,
        { "@ has another pipe. There's always another pipe.","@ sits there every evening and tells the ducks what's wrong with them.","@ knows. There was pie on your table that night." }, { "@ has not said one word since. It's been nice, and then it wasn't.",NULL,NULL }, { 60,100,100 },
        { { 0,-1,0,0,0,0 }, { -2,3,0,5,0,0 }, { 0,1,0,1,-1,0 } }, { DOMADYOU,0,0 } },
    { "Moving in","Your ~ @ can't do the stairs any more. Somebody has to take them. Everybody in the family has written to say how much they'd like to, and can't.",WHOPARENT,0,
        { "Take them in","Send $ every year","Write that you'd like to, and can't" },5,
        { "@ has the warm room, and opinions about how you hold a hammer. The kids love it.","It pays for a nurse named Gertrude. They play cards for matches.","So it went around the family twice." }, { NULL,NULL,"@ kept the letters." }, { 100,100,40 },
        { { -1,3,0,4,-2,0 }, { -5,1,0,0,0,0 }, { 0,-2,0,-6,0,0 } }, { 0,0,DOMADYOU } },
    { "The recipe","Your ~ @ has never told anybody what's in the stew. There's a doctor on the way and she's waving you closer.",WHOPARENT,0,
        { "Lean in","Get everybody else","Say you already know" },0,
        { "It was nutmeg. She feels better now. You're not allowed to tell.","She told all nine of you. It was the dog's favorite too.","She laughed so hard that she got better." }, { "She said \"nice try\" and went back to sleep.",NULL,"You did not already know." }, { 70,100,50 },
        { { 0,1,0,4,0,0 }, { 0,1,0,2,0,0 }, { 0,2,0,5,0,0 } }, { 0,0,0 } },
    { "Brother against brother","Your ~ @ says you got the farm because you cried the most. You did not cry the most.",WHOSIBLING,0,
        { "Say you're sorry anyway","Bring up the boat","Wrestle in the yard" },0,
        { "@ wasn't ready for that, and stayed for supper.","You both laughed about the boat. Somebody has to.","You both lost. It helped." }, { "@ said you never could finish a sentence.","You should never have brought up the boat.","@ still has the elbow. -3% harvest." }, { 65,45,55 },
        { { 0,2,0,3,0,DOPEACE }, { 0,1,0,3,0,DOPEACE }, { 0,2,0,4,0,DOPEACE } }, { 0,DOMADYOU,DOMADYOU } },
    { "A partner","Your ~ @ has an idea. It's a mill, but for hats. You put in $ and they put in the idea.",WHOSIBLING,0,
        { "Put in $","Offer to feed them instead","Explain what a mill is" },15,
        { "@ says the first hat is nearly done.","@ ate for two weeks and forgot about the mill.","@ nodded all the way through and still wants to build it." }, { NULL,NULL,"@ knows what a mill is." }, { 100,100,60 },
        { { -15,2,0,0,0,DOLATER }, { -1,1,0,0,0,0 }, { 0,0,0,0,0,0 } }, { 0,0,DOMADYOU } },
    { "The hat mill","Your ~ @ is running up the road with papers. It's about the mill.",WHONEVER,0,
        { "Read the papers" },0, { "It worked. Nobody can explain it. They're wearing them in Boston." }, { "It burned down. Hats burn very well." }, { 45 }, { { 38,1,0,6,0,0 } }, { 0 } },
    { "By the pond","Your ~ @ was seen holding hands by the pond with a juggler. Nobody in the family likes jugglers.",WHOKIN,0,
        { "Say you're happy for them","Say what everybody else is saying","Go look at the pond" },0,
        { "@ says you're the only one who did.","The family is glad you're sensible. @ isn't.","It's a nice pond." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { 0,2,0,3,0,0 }, { 0,-2,0,0,0,DOMADYOU }, { 0,0,0,2,0,0 } }, { 0,0,0 } },
    { "The cousin from out west","@ rode in with a new coat, two pistols and a story that changes. They need a place to stay until some men stop looking.",WHOCOUSIN,1820,
        { "Let them stay","Give them $ and a head start","Tell the men" },4,
        { "@ was good company, and the men never came. +2% harvest.","A year later a gold watch came in the mail. It had somebody's name on it.","The men paid you and were polite about it." }, { "The men came. They took the coat, the watch and some of yours.",NULL,NULL }, { 65,100,100 },
        { { 0,2,0,3,2,DOVISIT }, { 3,2,0,0,0,0 }, { 7,-4,0,-6,0,DOMADYOU } }, { DOSECRET,0,0 } },
    { "The letter with no stamp","@ writes that # is telling people you won the farm at cards. You'd like to know which cards.",WHOKIN,0,
        { "Write to # and ask","Tell a worse story about #","Frame it" },0,
        { "# says it was a compliment.","It's about # and a duck. It's spreading.","It's a better story than the real one." }, { "# says it's true.","# heard it, and it's not the kind of story you get back.",NULL }, { 60,50,100 },
        { { 0,0,1,0,0,0 }, { 0,1,-2,3,0,0 }, { 0,1,0,4,0,0 } }, { 0,0,0 } },
    { "A name for the baby","@ is having a baby and wants to name it after you. # says that name is cursed, and has a list.",WHOKIN,0,
        { "Say you're honored","Say # has a point","Ask to see the list" },0,
        { "The baby has your name and, sadly, your ears.","They named it after the dog. Everybody liked the dog.","It's a long list. You burned it." }, { NULL,"@ named it that anyway, at you.",NULL }, { 100,60,100 },
        { { 0,2,-1,5,0,0 }, { 0,-1,2,0,0,0 }, { 0,1,1,-1,0,0 } }, { 0,DOMADYOU,0 } },
    { "The Bible with a page missing","@ was reading the family Bible and there's a page cut out of the births. The one right after you.",WHOKIN,0,
        { "Ask the oldest person you know","Leave it","Write your own page" },0,
        { "She closed her eyes and told you. You wrote it in the back, small.","Some things got cut out on purpose.","You have an older brother now named Magnificent." }, { "She said to ask your father, and laughed at something.",NULL,NULL }, { 60,100,100 },
        { { 0,1,0,-2,0,DOSECRET }, { 0,0,0,0,0,0 }, { 0,1,0,4,0,0 } }, { 0,0,0 } },
    { "Not speaking to you","It's been a while since you heard from your ~ @. Then a pie came, with a bite out of it and no note.",WHOMAD,0,
        { "Send a pie back","Ride over there","Eat the pie" },0,
        { "@ ate all of it. It's over.","You talked through a door for an hour. Then the door opened.","It's a good pie. You're both stubborn." }, { "@ sent back the plate. In pieces.","It was the wrong door.",NULL }, { 60,70,100 },
        { { 0,2,0,3,0,DOPEACE }, { 0,2,0,3,-2,DOPEACE }, { 0,0,0,1,0,0 } }, { 0,0,0 } },
    { "They're building a fence","Your ~ @ bought the land next to yours, just to put a fence on it. It's a very tall fence. There's a face painted on your side.",WHOMAD,0,
        { "Paint a bigger face","Say you're sorry","Plant beans on it" },0,
        { "@ laughed. You heard it through the fence.","@ handed you a brush. You did the hat together.","The best beans in the county. +2% harvest." }, { "Now there's a tower.","@ said \"for what?\", and you got it wrong.",NULL }, { 45,65,100 },
        { { 0,1,0,4,0,DOPEACE }, { 0,2,0,2,0,DOPEACE }, { 0,-1,0,2,2,0 } }, { 0,0,0 } },
    { "The duel","Your ~ @ says there's only one way to settle this, and it's in the yard at six in the morning.",WHOMAD,0,
        { "Show up with breakfast","Show up","Don't show up" },0,
        { "Nobody can shoot anybody over eggs.","You both missed on purpose, and hit the same goose.","@ waited until noon and got sunburned." }, { "@ ate the eggs first.","You got it in the shoulder. @ drove you to the doctor and cried. -8% harvest.",NULL }, { 75,60,100 },
        { { 0,3,0,3,0,DOPEACE }, { 0,3,0,2,0,DOPEACE }, { 0,-1,0,-4,0,0 } }, { 0,DOPEACE,0 } },
    { "The poison pen","Letters are going around with no name on them. They say that @ has a wooden heart and that # smells like the dentist. The handwriting looks like yours.",WHOKIN,0,
        { "Swear it wasn't you","Find out who","Write a nice one about each" },0,
        { "They believe you. Mostly because of the spelling.","It was the schoolteacher, for practice.","Nobody knows what to think now." }, { "Swearing made it worse.","You went to eleven houses, and got one letter yourself.",NULL }, { 65,50,100 },
        { { 0,0,0,0,0,0 }, { 0,1,1,3,-1,0 }, { 0,1,1,1,0,0 } }, { DOMADYOU,DOMADYOU,0 } },
    { "The family picture","A man with a box on three legs is taking everybody's picture. You have to hold still for two minutes. @ is next to # and somebody has already sneezed.",WHOKIN,1845,
        { "Pay for a good one $","Take the one with the sneeze","Stand at the end and make a face" },4,
        { "It's on the wall. Nobody in it is smiling and everybody was happy.","@ is a blur. It's a good likeness.","In a hundred years they'll wonder about you." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { -4,2,1,6,0,0 }, { -1,1,1,3,0,0 }, { 0,0,0,5,0,0 } }, { 0,0,0 } },
    { "Out of the will","Your ~ @ has changed the will again. You were in it on Monday. There's a lawyer who lives with them now.",WHOPARENT,0,
        { "Visit more","Say you don't want it","Bribe the lawyer $" },6,
        { "@ wasn't mad. @ was bored. The lawyer plays cards.","@ put you back in, out of spite.","He's a very good lawyer." }, { NULL,"@ said \"good\", and rang a bell.","He's also @'s nephew." }, { 100,60,55 },
        { { 0,2,0,2,-2,0 }, { 0,1,0,0,0,0 }, { -6,0,0,0,0,0 } }, { 0,0,DOMADYOU } },
    { "The seance","Your ~ @ found a lady in a shawl who can talk to grandpa. He says to look under the floor. He also says hello, and that he misses ham.",WHOKIN,1848,
        { "Pull up the floor","Ask him something","Ask for your $ back" },2,
        { "There was a jar. There was money in the jar. Nobody has slept since.","He got it right. He got it right and you don't like it.","She saw that coming." }, { "There's no floor now, and no jar.","He said \"yes\" to everything.",NULL }, { 35,50,100 },
        { { 14,1,0,4,0,0 }, { 0,1,0,-3,0,0 }, { 2,-1,0,0,0,0 } }, { 0,0,0 } },
    { "Gold","Your ~ @ writes that you pick it up off the ground like apples. They need $ for a shovel and they'll split everything.",WHOKIN,1849,
        { "Send $","Send your own shovel","Write back about apples" },9,
        { "@ bought a very good shovel.","It's your second-best shovel, and @ can tell.","@ says you'll be sorry." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { -9,2,0,0,0,DOLATER }, { -1,1,0,0,0,DOLATER }, { 0,-1,0,0,0,0 } }, { 0,0,0 } },
    { "News from the gold fields","A box from your ~ @. It's heavy, and it rattles.",WHONEVER,1849,
        { "Open it" },0, { "It's gold. It's real gold. The bank man bit it and lost a tooth." }, { "It's apples. They were apples." }, { 35 }, { { 44,1,0,8,0,0 } }, { 0 } },
    { "The snake oil","@ is selling a medicine that cures everything and is mostly lamp oil. There's a picture of you on the bottle, looking cured.",WHOKIN,1840,
        { "Ask for your share","Ask them to stop","Try some" },0,
        { "A nickel a bottle, and you get recognized at the store.","@ put a mustache on you. It's something.","You feel terrific. You can see sounds." }, { "They ran @ out of Kentucky. There's a poster, with your face.","It's a bigger picture now.","You were cured of eating for a week. -3% harvest." }, { 55,60,40 },
        { { 9,1,0,0,0,0 }, { 0,0,0,0,0,0 }, { 0,1,0,6,0,0 } }, { 0,0,0 } },
    { "The other side of the war","Your ~ @ joined the other army. The letter got here with holes cut in it, and it asks about the dog.",WHOKIN,1861,
        { "Write back about the dog","Burn the letter","Keep it and say nothing" },0,
        { "You wrote two pages about the dog. It got there.","The fire didn't help.","It's in the clock. Everybody knows it's in the clock." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { 0,3,0,2,0,0 }, { 0,-3,0,-6,0,DOMADYOU }, { 0,0,0,-2,0,0 } }, { 0,0,0 } },
    { "The telephone","Your ~ @ got a telephone and calls the store every day at noon to ask if you're there. You're a farmer. It's noon.",WHOKIN,1890,
        { "Go once a week","Get one yourself $","Have the store say you died" },7,
        { "They tell you what they had for lunch. You've started looking forward to it.","It rings. It never stops ringing. You know what everybody had for lunch.","They sent flowers to the store." }, { NULL,NULL,"They came to the funeral. There wasn't one." }, { 100,100,45 },
        { { 0,2,0,4,-2,0 }, { -7,3,0,2,0,0 }, { 0,0,0,2,0,0 } }, { 0,0,DOMADYOU } },
    { "The car","Your ~ @ drove here in a car. They'd like to show you how it stops. It hasn't yet.",WHOKIN,1905,
        { "Open the barn doors","Jump on","Stand in front and wave" },0,
        { "Straight through, both doors, and into the pond. Beautiful.","You were in the next county in an hour, and the county after that.","It stopped. An inch. You both sat down for a while." }, { "They picked the wall.","It ran out of gas in a church. During church.","It didn't stop. -5% harvest." }, { 70,65,45 },
        { { 0,1,0,4,0,0 }, { 0,2,0,7,-1,0 }, { 0,2,0,0,0,0 } }, { 0,0,0 } },
    { "The reunion","41 people with your nose are coming on Saturday. @ is in charge of the games and # is in charge of @.",WHOKIN,0,
        { "Rent the good tent $","Say it's in the field","Win every game" },7,
        { "Nobody got rained on, and nobody left until Tuesday.","It rained. They'll tell it to their grandkids as a good thing.","You beat a nine year old at sacks. You'd do it again." }, { NULL,NULL,"You lost to a grandmother and she let everybody know." }, { 100,100,60 },
        { { -7,2,2,7,0,0 }, { 0,1,1,2,0,0 }, { 0,0,0,5,0,0 } }, { 0,0,0 } },
    { "The dog","Your ~ @ died a little inside when they had to move to the city, and they'd like you to take the dog. It's a big dog. It bites one kind of person, and you don't know which yet.",WHOKIN,0,
        { "Take the dog","Find somebody in town","Say no to the dog" },0,
        { "It's preachers. It bites preachers.","The undertaker took it. They look alike.","You said it to the dog's face." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { 0,2,0,6,1,0 }, { 0,1,0,0,0,0 }, { 0,-1,0,-4,0,0 } }, { 0,0,0 } },
    { "Who broke the wagon","The wagon is broken. @ says it was #. # says it was @. There's a wheel in a tree.",WHOKIN,0,
        { "Blame @","Blame #","Blame the tree" },0,
        { "@ paid for the wheel and has started a list.","# paid for the wheel and has started a list.","The tree is coming down on Saturday. Everybody's helping. +1% harvest." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { 2,-2,1,0,0,DOMADYOU }, { 2,1,-2,0,0,0 }, { 0,1,1,3,1,0 } }, { 0,0,0 } }
};
/* End comma spacing override */

int pick_kin(int who,int year,int never) {
    int n,k,list[RELATIVES],count=0,a,b;
    for (n=1;n<=kin.count;n++) {
        struct relative *r=&kin.who[n];
        if (r->died||n==kin.self||n==never) { continue; }
        k=kin_age(n,year);a=b=0;
        switch (who) {
            case WHOPARENT: { if (n!=kin.who[kin.self].father&&n!=kin.who[kin.self].mother) { continue; } break; }
            case WHOSIBLING: { if (k<16||!kin_steps(kin.self,n,&a,&b)||a!=1||b!=1) { continue; } break; }
            case WHOKID: { if (k<8||k>17||r->live!=LIVEHOME||r->father!=kin.self) { continue; } break; }
            case WHOGROWN: { if (k<18||r->father!=kin.self) { continue; } break; }
            case WHOWIFE: { if (!house.married||n!=kin.who[kin.self].spouse) { continue; } break; }
            case WHOCOUSIN: { for (a=0;a<COUSINS&&life.cousins[a].book!=n;a++) { } if (a==COUSINS||k<18) { continue; } break; }
            case WHOMAD: { if (r->grudge!=kin.self||k<16) { continue; } break; }
            case WHOFEUD: { if (!r->grudge||r->grudge==kin.self||k<14||kin_close(n)<2) { continue; } break; }
            case WHOSECRET: { if (!r->secret||r->known!=1||k<18) { continue; } break; }
            case WHOOWNER: { if (!heirlooms_of(n)||k<18||kin_close(n)<2) { continue; } break; }
            default: { if (k<18||r->live==LIVEHOME||kin_close(n)<2) { continue; } }
        }
        list[count++]=n;
    }
    return count?list[rand_range(0,count-1)]:0;
}

void drama_does(struct game* g,int what,int a,int b,int at) {
    int n;
    switch (what) {
        case DOMADYOU: { kin_grudge(a,kin.self,rand_range(GRUDGERANDOM,GRUDGES-1),g->year);break; }
        case DOMADB: { kin_grudge(a,b,rand_range(GRUDGERANDOM,GRUDGES-1),g->year);break; }
        case DOPEACE: { kin_forgive(a,g->year);break; }
        case DOSECRET: {
            if (!kin.who[a].secret) { do { kin.who[a].secret=rand_range(SECRETRANDOM,SECRETS-1); } while (secret_table[kin.who[a].secret].adult>kin_age(a,g->year)); }
            secret_out(a,g->year,0);break;
        }
        case DOTAKE: { for (n=0;n<HEIRLOOMS;n++) { if (kin.things[n].made&&kin.things[n].owner==a) { heirloom_to(n,kin.self,g->year,0);remember_home(heirloom_table[kin.things[n].kind].about,GOLD);return; } } break; }
        case DOGIVE: { for (n=0;n<HEIRLOOMS;n++) { if (kin.things[n].made&&kin.things[n].owner==kin.self) { heirloom_to(n,a,g->year,1);return; } } break; }
        case DOVISIT: { for (n=0;n<COUSINS;n++) { if (life.cousins[n].book==a) { life.cousins[n].here=g->year; } } break; }
        case DOLATER: { for (n=0;n<KINTHREADS;n++) { if (!kin.threads[n].year) { kin.threads[n].drama=at+1;kin.threads[n].a=a;kin.threads[n].b=b;kin.threads[n].year=g->year+2;return; } } }
    }
}

void run_drama(struct game* g,int at,int a,int b,int* ans) {
    const struct drama *d=&drama_table[at];
    struct event_info e;
    char text[EVENTTEXTLEN],said[3][90];
    const char* options[3];
    int cost=bigger(town_dollars(d->cost),1),n,count=0,pick,good;
    const int *does;
    for (n=0;n<3;n++) { if (d->pick[n]!=NULL) { said[n][0]='\0';kin_story(said[n],d->pick[n],a,b,cost);options[count++]=said[n]; } }
    text[0]='\0';kin_story(text,d->text,a,b,cost);
    if (text[0]>='a'&&text[0]<='z') { text[0]-=32; }
    labor_event(&e,d->name,GOLD);
    kin.last_drama[2]=kin.last_drama[1];kin.last_drama[1]=kin.last_drama[0];kin.last_drama[0]=at+1;
    if (count>1) {
        /* b is only there if the story says so */
        good=b&&a!=b&&(name_has(d->text,"#")||name_has(options[0],kin_at(b)->name));
        show_faces(&kin.who[a].person,kin.who[a].name,good?&kin.who[b].person:NULL,kin_at(b)->name);
        pick=show_event(&e,text,options,count,ans)-1;
        show_faces(NULL,"",NULL,"");
    }
    else { remember_home(text,WHITE);pick=0; }
    does=d->does[pick];
    if (does[0]<0&&g->money<town_dollars(-does[0])) { remember_home("You turned out your pockets. There was a button.",ORANGE);kin_bond(a,-1);return; }
    good=rand_range(1,100)<=d->odds[pick]||d->bad[pick]==NULL;
    if (good||does[0]<0) {
        n=does[0]>0?bigger(town_dollars(does[0]),1):-bigger(town_dollars(-does[0]),does[0]!=0);
        if (n) { g->money+=n;town_pay(JOBSHOPKEEPERS,-n);book_add("Family",n); }
    }
    if (good) { kin_bond(a,does[1]);if (b) { kin_bond(b,does[2]); } life.self.mood=keep_between(life.self.mood+does[3],0,100);labor.bonus+=does[4];drama_does(g,does[5],a,b,at); }
    else { kin_bond(a,-1);life.self.mood=bigger(life.self.mood-4,0);if (does[4]<0||name_has(d->bad[pick],"harvest")) { labor.bonus-=3; } drama_does(g,d->fails[pick],a,b,at); }
    text[0]='\0';kin_story(text,good?d->good[pick]:d->bad[pick],a,b,cost);
    if (text[0]>='a'&&text[0]<='z') { text[0]-=32; }
    remember_home(text,good?GREEN:ORANGE);
    if (count==1) { kid_news(d->name,good?GREEN:ORANGE,text,ans); }
    kin_log(g->year,good?WHITE:ORANGE,good?d->good[pick]:d->bad[pick],a,b,cost);
    if (life.town[house.partner].book==a&&house.married) { life.trust=keep_between(life.trust+(does[1]>1&&good)-(!good),0,5); }
}

/* what the family is up to this year: at most one party and one bit of trouble */

/* ═══ your parents ══════════════════════════════════════════════════════ */

/*
Your father and mother, once you've left. Now and then one of them ends up alone, or old, or out of money, and wants to live
in your spare room or work for you. In the spare room they eat, do some of the work and have opinions. A father on the crew
is a worker like anybody else, and you pay him.
*/

int parent_book(int mother) { return mother?kin.who[kin.self].mother:kin.who[kin.self].father; }
int parent_gone(int mother) { return !kin_alive(parent_book(mother)); }

/* percent they say yes, if you're the one asking */
int parent_says(int mother,int work,int year) {
    int book=parent_book(mother),age=year-life.parent[mother].born,chance=kin_at(book)->bond*8+5;
    if (work) { return keep_between(chance+(kin_at(book)->money<15?25:0),10,75); }
    return keep_between(chance+(parent_gone(!mother)?40:0)+(age>=66?25:0)-(age<56?20:0),5,95);
}

void hire_dad(struct game* g) {
    struct person looking=life.applicant;
    int next=roster.next,ad=life.ad,id=kin_at(parent_book(0))->hand;
    while (id<0||name_taken(id)||cousin_with_id(id)>=0) { id=hand_for(0); }
    kin_at(parent_book(0))->hand=id;
    life.applicant=life.parent[0];roster.next=id;
    if (hire_hand(g->year)) { roster.people[roster.count-1].friend.bond=kin_at(parent_book(0))->bond;life.dad_hand=id+1;life.roomers&=~1; }
    life.applicant=looking;roster.next=next;life.ad=ad;
}

/* whoever's left comes along, so the two of them never live apart */
void parent_moves_in(struct game* g,int mother,char* text) {
    int both=!parent_gone(!mother)&&!(mother&&dad_works());
    life.roomers|=1<<mother;if (both) { life.roomers|=1<<!mother; }
    copy_string(text,both?"Your parents live":mother?"Your mother lives":"Your father lives");text_add(text," in your spare room now.");
    text_add(text,both?" They eat your food, and they help with the work.":mother?" She eats your food, and she helps with the work.":" He eats your food, and he helps with the work.");
    if (house.married&&rand_range(1,100)<=45) { life.trust=bigger(life.trust-1,0);text_add(text," Your wife says it's fine. She says it twice. -1 trust at home."); }
    history_add(GOLD,both?"Your parents moved in with you.":mother?"Your mother moved in with you.":"Your father moved in with you.");
    (void)g;
}

/* one of them shows up. Returns 1 if they did */
int parents_year(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3];
    char text[400],send[60];
    int mother=rand_range(0,1),n,book,age,alone,poor,chance,cost=bigger(3,town_dollars(12)),pick,job;
    for (n=0;n<2;n++) { if (parent_gone(n)) { life.roomers&=~(1<<n); } }
    if (life.dad_hand&&!dad_works()) { life.dad_hand=0; }
    if (parent_gone(mother)) { mother=!mother; }
    if (parent_gone(mother)||(life.roomers&(1<<mother))||(!mother&&dad_works())||g->year-life.asked_in<4||farmer_age(g->year)<18) { return 0; }
    book=parent_book(mother);age=g->year-life.parent[mother].born;alone=parent_gone(!mother);poor=kin.who[book].money<10;
    chance=2+(alone?14:0)+(age>=68?8:0)+(poor?5:0);
    if (rand_range(1,100)>chance) { return 0; }
    life.asked_in=g->year;
    job=!mother&&crew_space()&&age<PARENTWORKS&&rand_range(0,1);
    text[0]='\0';
    if (job) {
        text_add(text,"Your father is at the door with his own shovel. He's out of work. He says he'd rather work for you than for a stranger, and that you're holding yours wrong.");
        options[0]="Hire him";options[1]="Give him the spare room";options[2]="Say no";
    } else {
        if (alone) { text_add(text,mother?"Your mother has been alone since your father died. ":"Your father has been alone since your mother died. "); }
        else if (age>=68) { text_add(text,mother?"Your mother is ":"Your father is ");text_add_int(text,age);text_add(text,mother?" and fell on the ice last week. ":" and fell off his own roof last week. "); }
        else { text_add(text,"Your parents lost their house to the bank. "); }
        text_add(text,alone||age>=68?(mother?"She wants to come live with you. She already packed.":"He wants to come live with you. He already packed."):"They want to come live with you. They already packed.");
        copy_string(send,"Send money instead $");text_add_int(send,cost);
        options[0]=alone?(mother?"Give her the spare room":"Give him the spare room"):"Give them the spare room";options[1]=send;options[2]="Say no";
    }
    labor_event(&e,job?"Dad wants a job":"Room for one more",GOLD);
    pick=show_event(&e,text,options,3,ans);
    if (job&&pick==1) { hire_dad(g);history_add(GOLD,"Your father came to work for you.");outcome_say("Your father works for you now, and gets paid like everybody else. He's already told two of them how to do it."); }
    else if (pick==1||(job&&pick==2)) { parent_moves_in(g,mother,text);outcome_say(text); }
    else if (pick==2&&g->money>=cost) {
        g->money-=cost;year_cost_add("Money for your parents",cost);kin.who[book].money+=12;kin_bond(book,1);
        outcome_say(mother?"She wrote back to say thank you, and that you should eat more. +1 bond.":"He wrote back to say thank you, and that he'd have managed. +1 bond.");
    } else {
        kin_bond(book,-2);outcome_say(pick==2?"You don't have that much. It was an awkward talk. -2 bond.":mother?"She said she understood. She didn't. -2 bond.":"He said he understood. He didn't. -2 bond.");
    }
    return 1;
}

/* ═══ weddings, funerals and family news ════════════════════════════════ */

void family_events(struct game* g,int* ans) {
    int n,best=-1,at,a=0,b=0,tries,wait=kin.funeral;
    struct party p;
    if (!kin.count) { return; }
    if (wait) {
        kin.funeral=0;
        if (kin.who[kin.self].father==wait&&life.farm_from==wait) {
            /* the old farmer. Everybody comes here */
            mem_set(&p,0,sizeof(p));p.kind=PARTYFUNERAL;p.a=wait;p.cause=kin.who[wait].cause;p.close=20;
            if (farmer_age(g->year)>=6) { run_party(g,&p,1,ans);outcome_show(ans);divide_farm(g,wait,ans); } else { kin_divide(wait,g->year); }
            life.farm_from=0;outcome_show(ans);return;
        }
        mem_set(&p,0,sizeof(p));p.kind=PARTYFUNERAL;p.a=wait;p.cause=kin.who[wait].cause;p.close=20;
        party_invite(g,&p,ans);outcome_show(ans);
    } else {
        for (n=0;n<party_count;n++) {
            if (parties[n].a&&parties[n].kind==PARTYWEDDING&&(kin.who[parties[n].a].died||kin.who[parties[n].b].died)) { continue; }
            if (best<0||parties[n].close+rand_range(0,2)+(parties[n].kind==PARTYWEDDING?3:0)>parties[best].close) { best=n; }
        }
        if (best>=0&&farmer_age(g->year)>=14&&(parties[best].close>=6||!turn_events)&&(parties[best].close>=6||rand_range(1,100)<=(parties[best].kind==PARTYWEDDING?80:35))) { p=parties[best];party_invite(g,&p,ans);outcome_show(ans); }
    }
    party_count=0;
    if (life.line_ended||farmer_age(g->year)<14||!turn_open(TURNFAMILY)||parents_year(g,ans)) { return; }
    for (n=0;n<KINTHREADS;n++) {
        struct kin_thread *t=&kin.threads[n];
        if (!t->year||t->year>g->year) { continue; }
        t->year=0;if (!kin_alive(t->a)) { continue; }
        run_drama(g,t->drama,t->a,t->b,ans);outcome_show(ans);return;
    }
    if (rand_range(1,100)>52) { return; }
    for (tries=0;tries<30;tries++) {
        at=rand_range(0,DRAMAS-1);
        if (drama_table[at].who==WHONEVER||drama_table[at].first>g->year||at+1==kin.last_drama[0]||at+1==kin.last_drama[1]||at+1==kin.last_drama[2]) { continue; }
        if (same_text(drama_table[at].name,"The other side of the war")&&!draft_war_going()) { continue; }
        if (drama_table[at].who==WHOYOUOWN&&!heirlooms_of(kin.self)) { continue; }
        a=pick_kin(drama_table[at].who,g->year,0);
        if (!a) { continue; }
        if (same_text(drama_table[at].name,"The recipe")&&!kin.who[a].person.female) { continue; }
        b=drama_table[at].who==WHOFEUD?kin.who[a].grudge:pick_kin(WHOKIN,g->year,a);
        if (!b&&name_has(drama_table[at].text,"#")) { continue; }
        run_drama(g,at,a,b,ans);outcome_show(ans);return;
    }
}

/* ═══ the farmhouse ═════════════════════════════════════════════════════ */

int seasonal_cost(void) {
    return bigger(1,(town_dollars(pay_rate())+99)/100);
}

int hiring_gap(struct game* g) {
    int missing=crew_shortage(count_farms(g->farms),hands_a_farm(&g->items),g->year+1);
    if (roster.hire_year==g->year||roster.pass_year==g->year) { return 0; }
    return smaller((missing+9)/10,crew_space());
}

void crew_summary(struct game* g,char* t) {
    int year=g->year+(ui_step!=0);
    t[0]='\0';text_add(t,"Jobs ");text_add_int(t,hands_a_farm(&g->items)*count_farms(g->farms));
    text_add(t,"    You ");text_add_tenths(t,owner_work(year));text_add(t,"   Family ");text_add_tenths(t,family_tenths(year));
    text_add(t,"   Hired ");text_add_int(t,hired_hands());
    text_add(t,"    Bonds +");text_add_int(t,crew_bonds(year));text_add(t," work    Payroll $");
    text_add_int(t,wage_bill(labor.hired));text_add(t,"/yr");
}

void offer_summary(struct game* g,char* t) {
    int farms=count_farms(g->farms);
    t[0]='\0';
    if (g->year==g->last_year) { text_add(t,"Final harvest. No more jobs to fill.");return; }
    if (!crew_space()) {
        text_add(t,"All 12 places taken. ");
        text_add(t,hands_a_farm(&g->items)>2?"A reaper or tractor saves one job on every farm.":"Both machines are working. Build bonds to improve the harvest.");
        return;
    }
    if (roster.pass_year==g->year) { text_add(t,"You passed on this applicant. Check again next year.");return; }
    if (roster.hire_year==g->year) { text_add(t,"New hire this year. Visit someone now or check for a new applicant next year.");return; }
    if (!hiring_gap(g)) { text_add(t,"All jobs covered. Buy another farm to expand or build bonds here.");return; }
    if (life.ad!=2) { text_add(t,life.ad?"Flier posted. Waiting for replies.":"Post a flier or ask around in town.");return; }
    text_add(t,"Hire ");add_hand_name(t,roster.next);
    text_add(t," (");text_add(t,hand_traits[roster.next%3]);text_add(t,")   Harvest ");
    text_add_int(t,forecast_work(&g->items,farms,g->year+1,0));text_add(t,"% -> ");
    text_add_int(t,forecast_work(&g->items,farms,g->year+1,10));text_add(t,"%   Payroll $");
    text_add_int(t,wage_bill(labor.hired));text_add(t," -> $");text_add_int(t,wage_bill(labor.hired+10));
}

/* The same row numbers drive the window, the terminal and the profile. */
struct crew_member {
    struct hand* hand;
    struct kid* kid;
    struct friendship* f;
    char name[24],role[32];
    const char *trait,*status;
    struct person* person;
    int away;
};

const char* child_status(struct kid* k,int year) {
    if (k==kid_in_event) { return "! In event"; }
    if (k->status==KIDCOLLEGE) { return "College"; }
    if (k->status==KIDWAR) { return "At war"; }
    if (kid_in_school(k,year)) { return "School"; }
    if (!kid_tenths(k,year)) { return "At home"; }
    return kid_age(k,year)<8?"Chores":"Farm";
}

int crew_at(int row,int year,struct crew_member* m) {
    int i;
    mem_set(m,0,sizeof(*m));
    if (row<0) { return 0; }
    if (row<roster.count) {
        struct hand* h=&roster.people[row];
        m->hand=h;m->f=&h->friend;m->away=h->away;m->person=&h->person;
        add_hand_name(m->name,h->id);
        text_add(m->role,h->id+1==life.dad_hand?"Your father, hired ":cousin_with_id(h->id)>=0?"Cousin, hired ":"Hired ");text_add_int(m->role,h->since);
        m->trait=hand_traits[h->id%3];
        m->status=row==hand_in_event?"! In event":h->away?"Drafted":row==active_hand(0)?"Crew lead":"Working";
        return 1;
    }
    row-=roster.count;
    for (i=0;i<labor.kid_count;i++) {
        struct kid* k=&labor.kids[i];
        if (k->status==KIDGONE||row--!=0) { continue; }
        m->kid=k;m->f=&k->friend;m->away=k->status==KIDCOLLEGE||k->status==KIDWAR;m->person=&k->person;
        text_add(m->name,kid_names[k->name]);
        text_add(m->role,k->kin?"Kin":k->person.female?"Daughter":"Son");
        if (k->suitor>0) { text_add(m->role," *"); }
        m->trait=kid_age(k,year)<4?"Growing":kid_traits[k->trait].name;
        m->status=child_status(k,year);
        return 1;
    }
    return 0;
}

void crew_face(int x,int y,int scale,struct crew_member* m) {
    portrait(x,y,scale/2,m->person,history_year,m->f->bond);
}

void bond_meter(int x,int y,int bond) {
    int i;
    for (i=0;i<5;i++) {
        if (i<bond) { gfx_rect_fill(x+12*i,y,9,8,GOLD); }
        else { gfx_rect(x+12*i,y,9,8,GRAY); }
    }
}

int event_portrait(int x,int y) {
    struct crew_member m;
    int row=0;
    if (hand_in_event<0&&!kid_in_event) { return 0; }
    while (crew_at(row,history_year,&m)) {
        if (row==hand_in_event||(kid_in_event&&m.kid==kid_in_event)) {
            portrait_stand(x+50,y+68,3,66,m.person,history_year,m.f->bond);
            person_strip(x+50,y+70,1,96,m.person,m.trait,history_year);
            bond_meter(x+21,y+85,m.f->bond);
            return 1;
        }
        row++;
    }
    return 0;
}

/* ═══ mood and health ═══════════════════════════════════════════════════ */

/*
Who's sick and how everybody feels. It all gets worked out after the harvest, so you see it at the Farmhouse and have the
whole year to do something about it: call the doctor, visit somebody, pay more, or hire enough people.
- Mood goes halfway to its goal every year. The goal comes from pay, how much they like you, their quirks, being sick,
  and how much of the work nobody else is doing.
- Unhappy people do less. After that workers run off, kids run away, and somebody furious might come at you with a gun.
*/

/* the parts of somebody's mood goal, so the hover box can list them. Returns the goal */
#define MOODPARTS 14
struct mood_part { const char* name;int value; };

int mood_goal(const struct crew_member* m,struct game* g,struct mood_part* parts,int* count) {
    int n=0,goal=50,i,staffed;
    const struct person *p=m?m->person:&life.self;
    int needed=hands_a_farm(&g->items)*10*count_farms(g->farms);
#define PART(label,number) if ((number)!=0) { parts[n].name=label;parts[n].value=(number);n++; }
    staffed=planned_coverage(needed,g->year+1,0);
    if (m==NULL) {
        int home=0;
        for (i=0;i<labor.kid_count;i++) { if (labor.kids[i].status==KIDHOME) { home++; } }
        PART("Marriage",house.married?(life.trust-2)*8:0);
        PART("Kids at home",smaller(home*4,12));
        PART("Your parents at home",life.roomers?(kin_at(life.roomers&1?kin.who[kin.self].father:kin.who[kin.self].mother)->bond-2)*3:0);
        PART("Things from the family",smaller(heirlooms_of(kin.self)*2,8));
        PART("Money trouble",g->money<0?-20:0);
        PART("Money in the bank",g->money>=town_dollars(300)?8:0);
    } else if (m->hand) {
        PART("Pay",keep_between((pay_steps[labor.pay]-100)*6/5,-30,24));
        PART("They like you",m->f->bond*6-6);
        PART("The bunkhouse",labor.bunkhouse?8:0);
        PART("Too much work",staffed<90?-smaller((90-staffed)/2,22):0);
    } else {
        PART("They like you",m->f->bond*8-4);
        PART("In school",kid_in_school(m->kid,g->year+1)?6:0);
        PART("Farm work so young",kid_age(m->kid,g->year+1)<13&&kid_tenths(m->kid,g->year+1)>3?-12:0);
        PART("Too much work",kid_age(m->kid,g->year+1)>=8&&staffed<90?-smaller((90-staffed)/4,10):0);
    }
    PART("Your personality",m?farmer_traits[labor.farmer].morale:0);
    PART("Their quirks",quirk_morale(p)*3);
    PART("The water",water_mood());
    PART("Lead in them",p->lead>=LEADTIRED?-p->lead/6:0);
    PART("Being sick",is_sick(p,g->year+1)?-15:0);
#undef PART
    for (i=0;i<n;i++) { goal+=parts[i].value; }
    *count=n;
    return keep_between(goal,0,100);
}

/* what the hover box over a mood says */
void mood_text(char* text,const struct crew_member* m,struct game* g) {
    struct mood_part parts[MOODPARTS];
    const struct person *p=m?m->person:&life.self;
    int count,n,goal=mood_goal(m,g,parts,&count);
    text[0]='\0';text_add_int(text,p->mood);text_add(text," of 100, heading for ");text_add_int(text,goal);text_add(text,". ");
    for (n=0;n<count;n++) {
        text_add(text,parts[n].name);text_add(text,parts[n].value>0?" +":" ");text_add_int(text,parts[n].value);text_add(text,". ");
    }
    if (p->mood<MOODLOW) { text_add(text,"Does 20% less work and could walk off."); }
    if (p->mood>=MOODHIGH) { text_add(text,"Does 10% more work."); }
}

int doctor_cost() { return bigger(1,town_dollars(law_on(LAWDOCTOR)||friend_doctor()?1:3)); }

/* somebody new might get sick. Clumsy people break things, and some of those are arms */
void maybe_sick(struct person* p,const char* name,int year) {
    int pick,n;
    char text[180];
    const int helps[ILLPICKS]={ HIDFLU,HIDAGUE,NOGENE,NOGENE,NOGENE,NOGENE,HIDLUNGS };
    if (is_sick(p,year+1)) { return; }
    if (rand_range(1,100)>bigger(7+(world.land.high==HIGHSWAMP?3:0)-(home_water(WATERSULFUR)>=45?1:0)+(year-p->born>50?5:0)+born_sick(p,year)-(law_on(LAWDOCTOR)?2:0)-(world.your_ideas&1)-(world.your_ideas>>11&1)+(world.your_ideas>>15&1),2)) { return; }
    pick=rand_range(1,100);
    for (n=0;n<ILLPICKS-1&&pick>illness_table[n].odds;n++) { pick-=illness_table[n].odds; }
    if (n==5&&year-p->born<40) { n=0; }
    /* some families hardly ever catch some things */
    if (rand_range(1,100)>catches(p,helps[n])) { return; }
    p->illness=n;p->sick_until=year+illness_table[n].years;
    text[0]='\0';text_add(text,name);text_add(text,": ");text_add(text,illness_table[n].name);text_add(text,". ");
    text_add(text,same_text(name,"You")?"You do ":"They do ");text_add_int(text,illness_table[n].left);text_add(text,same_text(name,"You")?"% of your":"% of their");text_add(text," usual work next harvest. Open Workers to call the doctor.");
    remember_home(text,ORANGE);
}

/* a furious worker with a gun. The year before, the news said they were furious */
void gun_event(struct game* g,int index,int* ans) {
    struct event_info e;
    const char* options[3]={ "Pay them what they ask","Talk to them","Run for the barn" };
    struct hand *hand=&roster.people[index];
    int pay=bigger(1,town_dollars(8)),pick,odds;
    char text[EVENTTEXTLEN],name[24];
    name[0]='\0';add_hand_name(name,hand->id);
    labor_event(&e,"A gun in the yard",RED);
    text[0]='\0';text_add(text,name);text_add(text," is standing in the yard with a rifle, yelling about their pay. They want $");
    text_add_int(text,pay);text_add(text," and a way out of the county. Somebody could get shot.");
    pick=show_event(&e,text,options,3,ans);
    if (pick==1&&g->money>=pay) {
        g->money-=pay;year_cost_add("Paid off a worker",pay);town_pay(JOBFARMHANDS,pay);
        copy_string(text,name);text_add(text," took the money and rode off.");
        release_hand(index);labor.quit+=10;remember_home(text,ORANGE);return;
    }
    odds=(pick==2)?35+hand->friend.bond*12+(labor.farmer==FARMERKIND||labor.farmer==FARMERJOLLY?20:0):60;
    if (rand_range(1,100)<=odds) {
        copy_string(text,name);
        if (pick==2) { text_add(text," put the rifle down and cried. They stayed.");hand->person.mood=45;hand->friend.bond=smaller(5,hand->friend.bond+1); }
        else { text_add(text," shot the barn door and ran off.");release_hand(index);labor.quit+=10; }
        remember_home(text,GOLD);return;
    }
    release_hand(index);labor.quit+=10;
    if (rand_range(1,100)<=12) {
        copy_string(text,name);text_add(text," shot you and ran. You didn't make it through the night.");
        remember_home(text,RED);history_add(RED,text);life.died_of=CAUSEGUN;inherit_farm(g,ans);return;
    }
    life.self.illness=ILLSHOT;life.self.sick_until=g->year+illness_table[ILLSHOT].years;
    copy_string(text,name);text_add(text," shot you in the leg and ran. You'll do 20% of your usual work for two harvests.");
    remember_home(text,RED);history_add(RED,text);
}

void wellbeing_year(struct game* g,int* ans) {
    struct mood_part parts[MOODPARTS];
    struct crew_member m;
    int row,count,n,old,mood_sum=0,hands=0;
    char text[200];
    maybe_sick(&life.self,"You",g->year);
    life.self.mood=keep_between((life.self.mood+mood_goal(NULL,g,parts,&count)+hidden_mood(&life.self))/2,0,100);
    for (row=0;crew_at(row,g->year,&m);row++) {
        if (m.away) { continue; }
        if (m.hand||kid_age(m.kid,g->year)>=5) { maybe_sick(m.person,m.name,g->year); }
        old=m.person->mood;
        m.person->mood=keep_between((old+mood_goal(&m,g,parts,&count)+hidden_mood(m.person))/2,0,100);
        if (old>=MOODAWFUL&&m.person->mood<MOODAWFUL&&m.hand) {
            text[0]='\0';text_add(text,m.name);text_add(text," is furious. Visit them or raise the pay before somebody does something stupid.");
            remember_home(text,RED);
        }
    }
    /* workers who run off in the night */
    for (n=roster.count-1;n>=0;n--) {
        struct hand *hand=&roster.people[n];
        int mood=hand->person.mood,odds;
        if (hand->away||hand->since==g->year||mood>=MOODLOW) { continue; }
        if (mood<MOODAWFUL&&rand_range(1,100)<=18) { gun_event(g,n,ans);outcome_show(ans);if (life.line_ended) { return; } continue; }
        odds=(MOODLOW-mood)*2+10;
        if (quirk_leave(&hand->person)>0) { odds*=2; }
        if (quirk_leave(&hand->person)<0) { odds/=2; }
        if (rand_range(1,100)>odds) { continue; }
        text[0]='\0';add_hand_name(text,hand->id);
        if (rand_range(1,3)==1&&g->money>town_dollars(4)) {
            old=bigger(1,town_dollars(2));g->money-=old;year_cost_add("Stolen",old);
            text_add(text," ran off in the night with $");text_add_int(text,old);text_add(text," from the kitchen.");
        } else { text_add(text,rand_range(0,1)?" quit. \"I've had enough of this place.\"":" ran off in the night. The bed was still made."); }
        release_hand(n);labor.quit+=10;remember_home(text,ORANGE);history_add(ORANGE,text);
    }
    /* and kids */
    for (n=0;n<labor.kid_count;n++) {
        struct kid *kid=&labor.kids[n];
        if (kid->status!=KIDHOME||kid_age(kid,g->year)<13||kid->person.mood>=MOODLOW||rand_range(1,100)>(MOODLOW-kid->person.mood)*2) { continue; }
        text[0]='\0';add_kid_name(text,kid);
        if (rand_range(0,1)) {
            text_add(text,"ran away. They got as far as the next town and came home hungry.");
            kid->person.mood=45;
        } else {
            kid->status=KIDGONE;kid->left=g->year;kid->place=0;
            text_add(text,"packed a bag, climbed out the window and never came back.");
        }
        remember_home(text,RED);history_add(RED,text);
    }
    /* the crew's morale is how the workers feel, on average */
    for (n=0;n<roster.count;n++) { if (!roster.people[n].away) { mood_sum+=roster.people[n].person.mood;hands++; } }
    if (hands) { labor.morale=(labor.morale+mood_sum/hands)/2; }
}

/* ═══ your crew ═════════════════════════════════════════════════════════ */

/*
The Workers screen's charts: how many of the farm's jobs are covered, who covers them, and how many workers are worth paying.
A job is an equal share of a full harvest, so on a farm with 4 jobs each one is worth 25%.
*/

#define CHARTX 480
#define CHARTW 290
#define SLICES 15
#define CREWMORE 3   /* the crew curve goes this many workers past a full crew */

const unsigned int slice_colors[SLICES-1]={
    GOLD,CYAN,GREEN,ORANGE,MAGENTA,COLRGB(120,170,255),YELLOW,OLIVE,RED,WHITE,BROWN,COLRGB(150,255,190),COLRGB(255,170,200)
};

/* what your farms would sell for with everything done and the best crop on each */
int full_harvest_sales(struct game* g) {
    struct farm *f;
    struct crop *c;
    int base=0,n;
    for (f=g->farms;f!=NULL;f=f->next_farm) {
        n=best_crop(&g->items,g->effects,count_farms(g->farms),g->farms,f,g->crops);
        if (n<0) { continue; }
        c=crop_at(g->crops,n);
        if (c!=NULL) { base+=c->price*soil_percent(f,c)/100; }
    }
    return base;
}

/* next harvest if you spent the rest of this season on something: 1 is the tavern and 4 is a day away */
int harvest_after(struct game* g,int evening) {
    int old=house.evening,work;
    house.evening=evening;
    work=forecast_work(&g->items,count_farms(g->farms),g->year+1,0);
    house.evening=old;
    return work;
}

void text_add_signed(char* text,int value) {
    text_add(text,value>0?"+":"");text_add_int(text,value);text_add(text,"%");
}

int parts_little=0,parts_lumped=0; /* parts this small go together when the line gets too long */
void add_part(char* text,const char* name,int value) {
    if (value==0) { return; }
    if (abs_val(value)<=parts_little) { parts_lumped+=value;return; }
    text_add(text,"  ");text_add(text,name);text_add(text," ");text_add_signed(text,value);
}

/* "Jobs covered 50%  Trips -8%  Bonds +2%  = Next harvest 44% of a full one" */
void harvest_line(struct game* g,char* text) {
    int farms=count_farms(g->farms),year=g->year+(ui_step!=0),needed=hands_a_farm(&g->items)*10*(ui_step==0?bigger(1,farms_planted(g->farms)):smaller(farms,farms_you_can_plant(&g->items,year)));
    int covered=crew_made(needed,year,0),sum=covered,part,total;
    text[0]='\0';
    text_add(text,"Crew ");text_add_int(text,covered);text_add(text,"%");
    part=ui_step==0?labor.bonus:planned_work_bonus()-house.helper*6-law_harvest()-neighbor_help()-tool_help()-wild_harvest()+wild_chores()-mind_harvest()-water_harvest();sum+=part;add_part(text,ui_step==0?"This year":"Days you were away",part);
    if (ui_step!=0) {
        part=house.helper*6;sum+=part;add_part(text,"Seasonal help",part);
        part=law_harvest();sum+=part;add_part(text,"Town laws",part);
        part=neighbor_help();sum+=part;add_part(text,"Neighbors",part);
        part=tool_help();sum+=part;add_part(text,"Named tools",part);
        part=wild_harvest()-wild_chores();sum+=part;add_part(text,"Wild animals",part);
        part=mind_harvest();sum+=part;add_part(text,"Your mood",part);
        part=water_harvest();sum+=part;add_part(text,"Well water",part);
        part=roster.visit_bonus;sum+=part;add_part(text,"Crop plan",part);
    }
    part=crew_bonds(year);sum+=part;add_part(text,"Bonds",part);
    part=crew_quirks(year,0)+farmer_traits[labor.farmer].work;sum+=part;add_part(text,"Traits",part);
    part=kid_bonus(year);sum+=part;add_part(text,"Schooling",part);
    total=crew_output(covered,year,ui_step==0?labor.bonus:planned_work_bonus()+roster.visit_bonus,labor.hired);
    if (labor.hired&&labor.union_deal) { add_part(text,"Union rules",-1);sum--; }
    if (parts_lumped) { text_add(text,"  Little things ");text_add_signed(text,parts_lumped); }
    if (total>sum) { text_add(text,"  (never under 20%)"); }
    if (total<sum) { text_add(text,"  (125% at most)"); }
    text_add(text,"  =  ");text_add_int(text,total);text_add(text,"%");
}

#define PARTSWIDE 74
void harvest_parts(struct game* g,char* text) {
    for (parts_little=0;parts_little<9;parts_little++) {
        parts_lumped=0;harvest_line(g,text);
        if (my_strlen(text)<=PARTSWIDE) { break; }
    }
    parts_little=0;
}

/* everybody's tenths of a job, you first. The rest is what nobody does. Returns how many there are */
int work_slices(struct game* g,int* tenths,char names[SLICES][24]) {
    int year=g->year+(ui_step!=0),row,count=1;
    struct crew_member m;
    tenths[0]=owner_work(year);copy_string(names[0],"You");
    for (row=0;crew_at(row,g->year,&m)&&count<SLICES-1;row++) {
        tenths[count]=m.away?0:(m.kid?kid_tenths(m.kid,year):hand_tenths(m.hand,year));
        copy_string(names[count],m.name);
        count++;
    }
    if (life.roomers&&count<SLICES-1) { tenths[count]=parent_tenths(year);copy_string(names[count++],life.roomers==3?"Parents":life.roomers==1?"Father":"Mother"); }
    return count;
}

/* one box for every job there is. Empty boxes are jobs nobody does */
void capacity_bar(int x,int y,int w,int h,const int* tenths,int count,int needed) {
    int n,at=0,from,to,jobs=needed/10;
    gfx_rect_fill(x,y,w,h,BLACK);
    for (n=0;n<count;n++) {
        from=smaller(at,needed);at+=tenths[n];to=smaller(at,needed);
        if (to>from) { gfx_rect_fill(x+w*from/needed,y,w*to/needed-w*from/needed,h,slice_colors[n]); }
    }
    for (n=0;n<=jobs;n++) { gfx_vline(smaller(x+w*n/jobs,x+w-1),y,y+h-1,n==0||n==jobs?WHITE:GRAY); }
    gfx_hline(x,x+w-1,y,WHITE);gfx_hline(x,x+w-1,y+h-1,WHITE);
}

/* who does the work. The black part is what nobody does */
void work_pie(int y,const int* tenths,char names[SLICES][24],int count,int needed) {
    int values[SLICES],n,total=0,row=0,room;
    unsigned int colors[SLICES];
    char text[60];
    gfx_draw_raw(CHARTX,y,"Who does the work",GOLD);
    for (n=0;n<count;n++) { values[n]=tenths[n];colors[n]=slice_colors[n];total+=tenths[n]; }
    values[count]=bigger(needed-total,0);colors[count]=BLACK;
    gfx_pie(CHARTX+56,y+76,54,values,count+1,colors);
    room=(count>9)?10:13;
    for (n=0;n<=count;n++) {
        if (values[n]<=0) { continue; }
        gfx_rect_fill(CHARTX+122,y+16+row*room,8,8,colors[n]);gfx_rect(CHARTX+122,y+16+row*room,8,8,WHITE);
        text[0]='\0';text_add_tenths(text,values[n]);text_add(text," ");text_add(text,n==count?"nobody":names[n]);
        gfx_draw_raw(CHARTX+136,y+16+row*room,text,n==count?ORANGE:WHITE);
        row++;
    }
    if (total>needed) { gfx_draw_raw(CHARTX+122,y+16+row*room,"No jobs left over",GRAY); }
}

/*
What it costs to grow one farm's worth of harvest, by how much you grow. All of it comes from the same curve the harvest
does (crew_curve_made), what you pay and what the farms cost. The first workers make each other faster, so the next bit
gets cheaper. After that everybody gets in the way, and it gets expensive in a hurry. It pays to hire until the red line
is over the price. Your family's work counts as if you paid for it.
*/
#define COSTSTEPS 90
#define COSTFROM 90      /* where the curves start, out of 1000 of the work there is */
#define COSTMC 0
#define COSTATC 1
#define COSTAVC 2
#define COSTAFC 3
int cost_at(int curve,int work,int wages,int fixed) {
    int made=bigger(crew_curve_made(work),1),avc,afc;
    if (curve==COSTMC) { return wages*10/bigger(crew_curve_next(work)/10,1)*10; }
    avc=wages/made*work+wages%made*work/made;
    afc=fixed/made*1000+fixed%made*1000/made;
    return curve==COSTAVC?avc:curve==COSTAFC?afc:avc+afc;
}
void crew_curve(struct game* g,int top) {
    const char* names[4]={ "MC","ATC","AVC","AFC" };
    const unsigned int colors[4]={ RED,COLRGB(90,150,255),GREEN,ORANGE };
    int farms=count_farms(g->farms),year=g->year+(ui_step!=0),needed=hands_a_farm(&g->items)*10*farms;
    int base=full_harvest_sales(g),have=labor.hired/10,n,i,k,best=0,most=-1000000,kept=0,now=0,price,wages,fixed,work,high,x,y,last_x,last_y,low;
    int name_y=1000,x_0=CHARTX+30,w=CHARTW-60,h=112,y_0=top+36;
    char text[90];
    /* the best number of workers, one at a time, the way the harvest works it out */
    n=keep_between(needed/10+2,4,CREWCAP+CREWMORE);
    for (i=0;i<=n;i++) {
        k=smaller(farms,farms_with_crew(&g->items,year,i*10-labor.hired));
        kept=base*k/farms*forecast_work(&g->items,farms,year,i*10-labor.hired)/100-wage_bill(i*10);
        if (kept>most) { most=kept;best=i; }
        if (i==have) { now=kept; }
    }
    /* cents for one farm's harvest */
    price=base*100/farms;wages=town_dollars(hands_a_farm(&g->items)*pay_rate());
    fixed=bigger(farm_overhead(g->effects,farms)+town_dollars(farms*HANDSAFARM*BASEWAGE)/100,0)*100/farms;
    low=cost_at(COSTATC,COSTFROM,wages,fixed);
    for (i=COSTFROM;i<1250;i+=10) { low=smaller(low,cost_at(COSTATC,i,wages,fixed)); }
    high=bigger(bigger(low*5/2,price*5/4),100);
#define COSTX(v) (x_0+w*crew_curve_made(v)/1160)
#define COSTY(v) (y_0+h-h*((v)/10)/bigger(high/10,1))
    gfx_draw_raw(CHARTX,top,"What the next bit costs to grow",GOLD);
    for (i=1;i<4;i++) { gfx_hline(x_0,x_0+w,y_0+h*i/4,NAVY); }
    gfx_vline(x_0,y_0,y_0+h,WHITE);gfx_hline(x_0,x_0+w,y_0+h,WHITE);
    /* what a farm's harvest sells for */
    y=COSTY(price);
    if (price>0) { gfx_hline(x_0,x_0+w,y,YELLOW);gfx_draw_raw(x_0+w*6/10,y-10,"Price",YELLOW); }
    for (k=3;k>=0;k--) {
        last_x=-1;last_y=0;
        for (i=0;i<=COSTSTEPS;i++) {
            work=COSTFROM+(CREWMOST-20-COSTFROM)*i/COSTSTEPS;
            low=cost_at(k,work,wages,fixed);
            if (low>high) { if (last_x>=0) { gfx_line(last_x,last_y,smaller(last_x+2,x_0+w),y_0,colors[k]);break; } continue; }
            x=COSTX(work);y=COSTY(low);
            if (last_x>=0&&(k!=COSTAFC||i%4<2)) { gfx_line(last_x,last_y,x,y,colors[k]); }
            last_x=x;last_y=y;
        }
        /* names that would land on each other move up */
        if (last_x>=0&&k!=COSTMC) { if (last_y-3>name_y-9) { last_y=name_y-6; } name_y=keep_between(last_y-3,y_0,y_0+h-8); }
        if (last_x>=0) { gfx_draw_raw(k==COSTMC?smaller(last_x-22,x_0+w-20):x_0+w+4,k==COSTMC?y_0+2:keep_between(last_y-3,y_0,y_0+h-8),names[k],colors[k]); }
    }
    /* where the red line crosses the bottoms of the other two */
    for (k=COSTATC;k<=COSTAVC;k++) {
        for (work=COSTFROM,i=COSTFROM;i<CREWMOST-20;i+=5) { if (cost_at(k,i,wages,fixed)<cost_at(k,work,wages,fixed)) { work=i; } }
        gfx_rect_fill(COSTX(work)-2,COSTY(cost_at(k,work,wages,fixed))-2,5,5,WHITE);
    }
    /* you're here */
    x=COSTX(work_there_is(year,0)*1000/bigger(needed,1));
    for (i=y_0;i<y_0+h;i+=6) { gfx_vline(x,i,i+2,WHITE); }
    gfx_draw_raw(keep_between(x-12,x_0+2,x_0+w-24),y_0-10,"You",WHITE);
    for (i=0;i<=100;i+=50) { text[0]='\0';text_add_int(text,i);text_add(text,"%");gfx_draw_raw(x_0+w*i*10/1160-(i?12:4),y_0+h+5,text,GRAY); }
    text[0]='\0';text_add(text,"$");text_add_int(text,high/100);gfx_draw_raw(CHARTX-6,y_0,text,GRAY);
    if (price>0) { text[0]='\0';text_add(text,"$");text_add_int(text,price/100);y=COSTY(price)-3;gfx_draw_raw(CHARTX-6,y<y_0+10?y_0+10:y,text,YELLOW); }
    gfx_draw_raw(CHARTX,top+12,"Cost of one farm's harvest",GRAY);
    text[0]='\0';text_add(text,"You have ");text_add_int(text,have);text_add(text,". Best is ");text_add_int(text,best);
    if (best!=have&&have<=n&&most>now) { text_add(text,": ");text_add_money(text,most-now);text_add(text," a year"); }
    gfx_draw_raw(CHARTX,y_0+h+19,text,best==have?GREEN:YELLOW);
    add_tip(CHARTX,top,CHARTW,h+60,"What the next bit costs to grow",
        "X axis: output. MC is marginal cost, ATC average total cost, AVC average variable cost (wages) and AFC average fixed cost (land). Profit is highest where MC equals the price.");
#undef COSTX
#undef COSTY
}

/* everything on the right side of the Workers screen */
void gui_crew_charts(struct game* g) {
    int tenths[SLICES],count,needed=hands_a_farm(&g->items)*10*count_farms(g->farms);
    char names[SLICES][24];
    count=work_slices(g,tenths,names);
    work_pie(142,tenths,names,count,needed);
    crew_curve(g,296);
}

/* ═══ the farmhouse ═════════════════════════════════════════════════════ */

#define YOUROW 18     /* the answer for clicking your own row. Everybody else is their row plus 6 */
#define ROWHIGH 24

/* a face that shows how somebody feels. Hover over it to see why */
void mood_face(int x,int y,const struct crew_member* m,struct game* g) {
    int mood=m?m->person->mood:life.self.mood;
    char text[TIPTEXT];
    trait_icon(x,y,2,mood>=50?ICONSMILE:ICONFROWN,mood<MOODLOW?RED:mood<50?ORANGE:mood<MOODHIGH?YELLOW:GREEN);
    mood_text(text,m,g);
    add_tip(x-2,y-2,20,20,feeling(mood),text);
}

/* how much work somebody does next harvest, in words */
void job_text(char* text,int tenths,struct game* g) {
    int needed=hands_a_farm(&g->items)*10*count_farms(g->farms);
    text[0]='\0';text_add(text,"Does ");text_add_tenths(text,tenths);text_add(text,tenths==10?" job. That's ":" jobs. That's ");
    text_add_int(text,100*tenths/bigger(needed,1));text_add(text,"% of a full harvest.");
}

void roster_row(int row,struct game* g,int managing,const struct crew_member* m) {
    int y=160+row*ROWHIGH,year=g->year+(ui_step!=0),tenths;
    const struct person *p=m?m->person:&life.self;
    unsigned int color=WHITE;
    char t[TIPTEXT];
    if (m) { color=row-1==hand_in_event||(kid_in_event&&m->kid==kid_in_event)?YELLOW:m->away?GRAY:WHITE; }
    if (!(row%2)) { gfx_rect_fill(UILEFT,y,438,ROWHIGH-1,NAVY); }
    if (managing) { add_hitbox(UILEFT,y,438,ROWHIGH-1,m?row+5:YOUROW); }
    if (m) { struct crew_member copy=*m;crew_face(36,y+1,2,&copy); } else { portrait(36,y+1,1,p,g->year,-1); }
    gfx_rect_fill(58,y+2,3,19,slice_colors[row]); /* the same color as their slice of the pie */
    draw_traits(176,y+4,2,0,p,m?m->trait:farmer_traits[labor.farmer].name,g->year-p->born);
    if (!m||g->year-p->born>=5) { mood_face(268,y+4,m,g); }
    y+=8;
    gui_cut(66,y,m?m->name:"You",10,m?color:GOLD);
    int_to_str(g->year-p->born,t);gfx_draw_raw(152,y,t,color);
    if (m) { bond_meter(296,y,m->f->bond); }
    if (is_sick(p,year)&&!(m&&m->away)) {
        const struct illness *ill=&illness_table[p->illness];
        gui_cut(364,y,ill->name,13,ORANGE);
        copy_string(t,ill->about);text_add(t," They do ");text_add_int(t,ill->left);text_add(t,"% of their usual work. ");
        if (!m) { copy_string(t,"You do ");text_add_int(t,ill->left);text_add(t,"% of your usual work. "); }
        text_add(t,"Better by ");text_add_int(t,p->sick_until+1);text_add(t,", or now if you call the doctor for $");text_add_int(t,doctor_cost());text_add(t,".");
        add_tip(362,y-6,106,20,ill->name,t);
        return;
    }
    tenths=!m?owner_work(year):m->kid?kid_tenths(m->kid,year):hand_tenths(m->hand,year);
    gui_cut(364,y,!m?(farmer_age(year)<18?"Caretaker":"Farming"):m->status,13,color);
    job_text(t,tenths,g);
    if (m&&m->away) { copy_string(t,m->kid?"Away at college. They come home after 4 years.":"Drafted. They come back when the war ends."); }
    else if (m&&m->kid&&kid_in_school(m->kid,year)) { text_add(t," School takes half their day, but four years of it help the harvest later."); }
    add_tip(362,y-6,106,20,"Work",t);
}

void hand_rows(struct game* g,int managing) {
    int row,y;
    char t[100];
    struct crew_member m;
    gfx_draw_raw(64,146,"Name",GOLD);gfx_draw_raw(146,146,"Age",GOLD);
    gfx_draw_raw(178,146,"Traits",GOLD);gfx_draw_raw(258,146,"Mood",GOLD);gfx_draw_raw(296,146,"Bond",GOLD);
    gfx_draw_raw(364,146,managing&&g->year<g->last_year?"Next year":"Status",GOLD);
    roster_row(0,g,managing,NULL);
    for (row=0;crew_at(row,g->year,&m);row++) {
        if (m.kid&&managing&&g->year<g->last_year) { m.status=child_status(m.kid,g->year+1); }
        roster_row(row+1,g,managing,&m);
    }
    if (row==0&&!labor.baby_due) {
        y=gfx_draw_wrapped(48,206,50,"You do the work of two people and nobody pays you. You do less as you get older.",WHITE)+8;
        y=gfx_draw_wrapped(48,y,50,"Each worker you hire does one more job. They get paid out of each harvest.",WHITE)+8;
        y=gfx_draw_wrapped(48,y,50,"Kids can help from age five. Kids and workers share 12 places.",WHITE)+8;
        y=gfx_draw_wrapped(48,y,50,"Happy people do more. Unhappy ones do less, and might run off or worse.",WHITE)+8;
        y=gfx_draw_wrapped(48,y,50,"A reaper and a tractor each save one job on every farm.",WHITE)+8;
        gfx_draw_wrapped(48,y,50,managing?"Hover over anything to see what it does.":
            "At the Farmhouse, open Workers to hire your first worker.",GOLD);
        return;
    }
    row++;
    if (labor.baby_due) {
        copy_string(t,"One place reserved for the baby in ");text_add_int(t,labor.baby_due);
        gfx_draw_raw(66,168+row*ROWHIGH,t,GOLD);
    }
}

/* A favorite pastime competes with preparing for next year's work. */
struct pastime { const char *label,*story; };
const struct pastime visits[]={
    { "Sketch a better plow","You sketched a plow on the back of a seed bill." },
    { "Play a fiddle duet","You played fiddle tunes until the porch filled up." },
    { "Mend the barn door","You finally silenced that squeaky barn door." },
    { "Build a birdhouse","You built a little house for the swallows." },
    { "Watch the clouds","You found a whole herd of cows in the clouds." },
    { "Solve a riddle","You puzzled out the miller's riddle together." },
    { "Explore the creek","You found a second crossing at the old mill." },
    { "Bake a pie","You baked a pie with apples from the back yard." },
    { "Try the rope swing","You hung a swing from the biggest oak." },
    { "Read the almanac","You read the almanac by lantern light." },
    { "Hide a wooden mouse","You hid a wooden mouse in the flour bin." },
    { "Tell tall tales","You made the neighbors laugh over supper." },
    { "Sing a lullaby","You sang a lullaby on the porch." }
};
const char* crew_memories[MEMCOUNT]={
    "","","You made plans for the farm together.","You paid the doctor so I could get back on my feet.",
    "You covered my chores while I recovered.","You baked my wedding cake.",
    "I paid you back for the chickens.","We sang to the cows.","My pumpkin won the blue ribbon.",
    "I stayed when the neighbors offered me more.","You sent me to college.",
    "You stayed by my bedside until the fever broke.","You welcomed my Sunday caller.","You objected to the match."
};

const struct pastime* pastime_for(struct crew_member* m,int year) {
    if (m->hand) { return &visits[m->hand->id%3]; }
    if (kid_age(m->kid,year)<5) { return &visits[3+KIDTRAITS]; }
    if (kid_age(m->kid,year)>=15) { return &visits[m->kid->trait%3]; } /* too big for the swing */
    return &visits[3+m->kid->trait];
}

/* pays the doctor, and they're better by the next harvest */
void call_doctor(struct game* g,struct person* p,const char* name,char* result) {
    int cost=doctor_cost();
    if (g->money<cost) { copy_string(result,"You can't afford the doctor.");return; }
    g->money-=cost;year_cost_add("The doctor",cost);town_pay(JOBSHOPKEEPERS,cost);
    p->sick_until=g->year;p->mood=smaller(100,p->mood+6);
    copy_string(result,"The doctor came. ");text_add(result,name);text_add(result,same_text(name,"You")?" are better already.":" is better already.");
}

/* clicking your own row */
int visit_yourself(struct game* g,int* ans,char* result) {
    const char* choices[2]={ "Back","Call the doctor" };
    const char* notes[2]={ "Return to your crew.","" };
    char t[560],cost[60];
    int sick=is_sick(&life.self,g->year+1);
    mood_text(t,NULL,g);
    copy_string(result,"Mood: ");text_add(result,feeling(life.self.mood));text_add(result,". ");text_add(result,t);
    copy_string(t,result);text_add(t,"\n");
    job_text(result,owner_work(g->year+1),g);text_add(t,result);result[0]='\0';
    if (sick) { text_add(t,"\n");text_add(t,illness_table[life.self.illness].name);text_add(t,". You do ");text_add_int(t,illness_table[life.self.illness].left);text_add(t,"% of your usual work until you're better."); }
    copy_string(cost,"$");text_add_int(cost,doctor_cost());text_add(cost,". Better before the next harvest.");notes[1]=cost;
    if (person_menu(g,&life.self,farmer_name(),"Farmer",farmer_traits[labor.farmer].name,-1,t,choices,notes,1+sick,ans)!=2) { return 0; }
    call_doctor(g,&life.self,"You",result);
    return 1;
}

int visit_member(struct game* g,int row,int* ans,char* result) {
    struct crew_member m;
    const char* choices[6]={ "Back" };
    const char* notes[6]={ "Return to your crew." };
    const char* confirm[2]={ "Keep this worker","Let go" };
    const struct pastime* favorite;
    int pick,n=1,release=0,school=0,doctor=0,i,old,available,work;
    char t[520],memory[150],prompt[300],subtitle[120],plan[96],cure[80];
    if (!crew_at(row,g->year,&m)) { return 0; }
    favorite=pastime_for(&m,g->year);
    available=!m.away&&roster.visit_year!=g->year;
    copy_string(subtitle,m.role);text_add(subtitle,"    ");text_add(subtitle,m.trait);
    text_add(subtitle,"    ");text_add(subtitle,m.status);text_add(subtitle,"    Bond ");
    text_add_int(subtitle,m.f->bond);text_add(subtitle,"/5");
    t[0]='\0';
    if (m.kid) {
        text_add(t,kid_age(m.kid,g->year)<4?"Still finding a personality":kid_traits[m.kid->trait].about);text_add(t,".\n");
        text_add(t,"At 3 bond, grown children are half as likely to move away.");
        text_add(t,"\nSchool years completed  ");text_add_int(t,m.kid->school);
        if (m.kid->suitor>0) { text_add(t,"    Courting ");text_add(t,suitors[m.kid->suitor-1]); }
        if (kid_age(m.kid,g->year)<14) {
            text_add(t,m.kid->farm_age?"    Individual plan":"    Family plan");
            text_add(t,"   Farm from ");text_add_int(t,farm_age(m.kid));
        }
    } else {
        if (m.person->origin==FRENCH) {
            text_add(t,m.f->bond>=3?"\"Tu peux compter sur moi pour la prochaine moisson.\"\n":
                "\"Bonjour ! Qu'est-ce qu'on fait ensemble aujourd'hui ?\"\n");
        }
        text_add(t,"If they lead your crew   ");text_add(t,lead_effects[m.hand->id%3]);
        text_add(t,"\nAt 3 bond, this worker turns down rival offers.");
    }
    text_add(t,"\nWorking here, they add 1% to the harvest at 3 bond and 2% at 5. Mood: ");text_add(t,feeling(m.person->mood));text_add(t,". A visit cheers them up.");
    memory[0]='\0';
    if (m.f->memory) {
        text_add_int(memory,m.f->year);text_add(memory,"   ");
        text_add(memory,m.f->memory==MEMVISIT?pastime_for(&m,m.f->year)->story:crew_memories[m.f->memory]);
    } else { text_add(memory,m.kid?"Your first visit is still to come.":"You haven't spent a day together yet."); }
    if (available) {
        choices[n]=favorite->label;
        notes[n++]=m.f->bond==5?"A favorite. Your bond is already full.":m.f->bond==4?"A favorite. Reach 5 bond.":"A favorite. +2 bond.";
        if (g->year<g->last_year&&(!m.kid||kid_age(m.kid,g->year)>=5)) {
            choices[n]="Plan the next crop";
            notes[n++]=m.f->bond==5?"Full bond. +3% next harvest.":"+1 bond and +3% next harvest.";
        }
    }
    if (!m.away&&is_sick(m.person,g->year+1)) {
        doctor=n+1;choices[n]="Call the doctor";
        copy_string(cure,illness_table[m.person->illness].name);text_add(cure,". $");text_add_int(cure,doctor_cost());text_add(cure,". Better before the next harvest.");
        notes[n++]=cure;
    }
    if (m.hand&&!m.away) {
        release=n+1;
        choices[n]="Let go...";
        notes[n++]="Review the effect on work and wages first.";
    }
    if (m.kid&&!m.away&&kid_age(m.kid,g->year+1)<14&&g->year<g->last_year) {
        school=n+1;
        choices[n]="School & work";
        copy_string(plan,"Next year  ");
        text_add(plan,child_status(m.kid,g->year+1));
        text_add(plan,", ");text_add_tenths(plan,kid_tenths(m.kid,g->year+1));
        text_add(plan," jobs. No visit needed.");notes[n++]=plan;
    }
    person_text(m.person,m.name,g->year);say(subtitle);say("\n");say(t);say("\n");say(memory);say("\n");
    if (gfx_ready()) {
        ui_screen(m.name,GOLD);
        person_panel(m.person,m.name,m.role,m.trait,g->year,m.f->bond);
        gfx_draw_wrapped(UILEFT,183,91,t,WHITE);
        gfx_draw_raw(UILEFT,249,"Last memory",GOLD);
        gfx_draw_raw(UILEFT,271,memory,WHITE);
        gfx_hline(UILEFT,770,302,NAVY);
        gfx_draw_raw(UILEFT,327,m.away?"Away from the farm. Visit when they return.":available?
            "One visit this year. This is separate from your evening at the Farmhouse.":
            "You've already visited someone this year. Come back next year.",GOLD);
        for (i=0;i<n;i++) { ui_button(n>4?345:358,i,choices[i],notes[i],0); }
        ui_hint("Esc returns to your crew.");
    }
    for (i=0;i<n;i++) { say(choices[i]);say("  ");say(notes[i]);say("\n"); }
    options_prompt(prompt,choices,n);
    pick=wait_for_pick(prompt,n,ans);
    if (pick==1) { return 0; }
    if (pick==doctor) { call_doctor(g,m.person,m.name,result);return 1; }
    if (pick==school) { return choose_school_plan(g,m.kid,ans,result); }
    if (pick==release) {
        copy_string(t,"Let ");text_add(t,m.name);text_add(t," go? ");
        /* Preview without this person's bond, not just one job less. */
        old=m.f->bond;m.f->bond=0;
        work=forecast_work(&g->items,count_farms(g->farms),g->year+1,-10);
        m.f->bond=old;
        text_add(t,"The harvest would be ");text_add_int(t,work);
        text_add(t,"%. Payroll would be $");text_add_int(t,wage_bill(labor.hired-10));text_add(t,".");
        if (menu_screen("Let a worker go?",t,confirm,NULL,2,ans)!=2) { return 0; }
        copy_string(result,m.name);text_add(result," left the farm.");release_hand(row);
        return 1;
    }
    old=m.f->bond;roster.visit_year=g->year;
    roster.visit_bonus=pick==3?3:0;
    remember(m.f,g->year,pick==3?MEMPLAN:MEMVISIT,pick==3?1:2);
    m.person->mood=smaller(100,m.person->mood+(pick==3?8:15));
    if (m.kid&&kid_age(m.kid,g->year)<14&&m.f->bond>=3) {
        if (pick==3&&m.f->memory==MEMPLAN) { m.kid->trait=TRAITCLEVER; }
        else if (kid_age(m.kid,g->year)<4) { m.kid->trait=TRAITHOMEBODY; }
    }
    copy_string(result,m.name);text_add(result,"  ");
    text_add(result,pick==3?"Planned crops together. +3% harvest.":favorite->story);
    text_add(result,"  Bond ");text_add_int(result,old);text_add(result," -> ");text_add_int(result,m.f->bond);
    return 1;
}

void gui_roster(struct game* g,int managing,const char* note) {
    char t[400];
    int lead=active_hand(0),needed=hands_a_farm(&g->items)*10*count_farms(g->farms),covered=0,tenths[SLICES],count,i;
    char names[SLICES][24];
    count=work_slices(g,tenths,names);
    for (i=0;i<count;i++) { covered+=tenths[i]; }
    gfx_draw_big_string(UILEFT,62,"Workers",2,GOLD);
    int_to_str(CREWCAP-crew_space(),t);text_add(t,"/12");gfx_draw_big_string(158,62,t,2,WHITE);
    t[0]='\0';text_add_tenths(t,smaller(covered,needed));text_add(t," of ");text_add_int(t,needed/10);text_add(t," jobs covered: ");
    text_add_int(t,planned_coverage(needed,g->year+(ui_step!=0),0));text_add(t,"%");
    gfx_draw_big_string(SCREENW-UILEFT-16*(int)my_strlen(t),62,t,2,covered>=needed?GREEN:YELLOW);
    capacity_bar(UILEFT,82,740,12,tenths,count,needed);
    add_tip(UILEFT,60,740,36,"How much of the work gets done","Every box is one job, and every job is an equal share of the harvest. Colored boxes have somebody doing them. Black boxes don't get done, so you lose that part of the harvest.");
    harvest_parts(g,t);text_add(t," of a full harvest");
    gfx_draw_raw(UILEFT,101,t,WHITE);
    t[0]='\0';
    if (lead>=0) {
        text_add(t,"Morale ");text_add_int(t,labor.morale);text_add(t,"/100   Payroll $");text_add_int(t,wage_bill(labor.hired));text_add(t," (");
        text_add_cost(t,pay_rate());text_add(t," each)   ");add_hand_name(t,roster.people[lead].id);text_add(t," leads.");
        if (house.request) {
            text_add(t,labor.pay>=house.request?"   Raise met":"   Wants ");
            if (labor.pay<house.request) { text_add_cost(t,labor.going*pay_steps[house.request]/100); }
        }
    } else if (kids_at_home()) { text_add(t,managing?"Select a child to visit or change their school and work plan.":
        "Select a child in Workers at the Farmhouse to set their school and work plan."); }
    else { text_add(t,"No hired workers on duty. You can farm on your own or with your family."); }
    gfx_draw_raw(UILEFT,116,t,house.request>labor.pay?YELLOW:GOLD);
    gfx_hline(UILEFT,770,135,NAVY);
    hand_rows(g,managing);
    gfx_vline(472,140,474,NAVY);
    gui_crew_charts(g);
    gfx_hline(UILEFT,770,477,NAVY);
    if (!managing) {
        add_plain_button(UILEFT,510,190,32,"< Back",TABCODE,0);
        gfx_draw_raw(240,521,"View only. Manage your crew at the Farmhouse.",GRAY);
        ui_hint("Esc returns to your previous screen without making a choice.");
        return;
    }
    offer_summary(g,t);
    if (life.ad!=2&&hiring_gap(g)) { gfx_draw_raw(30,488,life.ad?"Waiting for replies.":"Find workers in town or post a flier.",GOLD); }
    else if (hiring_gap(g)&&g->year<g->last_year) {
        portrait(UILEFT,481,1,&life.applicant,g->year,-1);gfx_draw_raw(56,480,t,GOLD);person_row(56,491,1,200,&life.applicant,hand_traits[roster.next%3],g->year);
    } else { gfx_draw_raw(UILEFT,488,t,GOLD); }
    add_button(UILEFT,510,102,32,"Back",1,0,0);
    if (hiring_gap(g)&&g->year<g->last_year) {
        copy_string(t,"Meet ");add_hand_name(t,roster.next);
        if (life.ad!=2) { copy_string(t,life.ad?"Flier posted":"Post flier $1"); }
        add_button(140,510,174,32,t,2,0,1);
    } else { gfx_draw_raw(154,522,!crew_space()?"Crew full":roster.hire_year==g->year?"Hired this year":"No open jobs",GRAY); }
    if (!house.helper&&crew_space()&&g->year<g->last_year) {
        copy_string(t,"Seasonal $");text_add_int(t,seasonal_cost());
        add_button(322,510,176,32,t,3,0,0);
    } else { gfx_draw_raw(334,522,house.helper?"Help booked":!crew_space()?"Crew full":"Season over",GRAY); }
    add_button(506,510,128,32,"Pay less",4,0,0);
    add_button(642,510,128,32,"Pay more",5,0,house.request>labor.pay);
    gfx_draw_raw(UILEFT,554,"Seasonal help adds 6% to one harvest. Pay changes apply to all hired workers.",GRAY);
    gfx_draw_raw(UILEFT,574,note[0]?note:!roster.count&&!kids_at_home()?"Hiring is optional. You can also meet somebody in Town and start a family.":
        roster.visit_year==g->year?"Visit spent. You can still view each person's story.":
        "Select a row to visit someone, see their story or manage their job.",WHITE);
}

/* who somebody is before they work for you */
#define WORKERSTORIES 14
const char* worker_stories[WORKERSTORIES]={
    "They answered your flier at the post office. They dug canals until the money ran out.",
    "They walked up the road with everything they own in a flour sack. Their own farm washed out last spring.",
    "They drove cattle for a drover who still owes them 3 months of pay.",
    "They grew up two farms over with 9 brothers and sisters, and there wasn't land for all of them.",
    "They worked on a river boat until it hit a snag and sank. They'd like a job that stays dry.",
    "They cooked for a lumber camp all winter and never want to see another bean.",
    "They were on their way west when the wagon broke down. That was in April.",
    "They were a blacksmith's helper until the blacksmith got married and moved.",
    "They came to town with a traveling show. They used to feed the bear.",
    "They heard about you from the shopkeeper, who says you pay on time.",
    "They taught school one county over. The school burned down and it wasn't their fault.",
    "They picked apples all fall and slept in the orchard. They want a roof before winter.",
    "They sold tin pots out of a cart until somebody stole the cart.",
    "They're saving up for land of their own, and they work like it."
};

int meet_worker(struct game* g,int* ans) {
    char t[360],name[28],pay[90];
    const char* choices[]={ "Back","Hire","Pass this year" };
    const char* notes[]={ "Keep this applicant available.","","A different worker will apply next year." };
    int pick;
    notes[1]=pay;
    name[0]='\0';add_hand_name(name,roster.next);offer_summary(g,t);
    if (life.applicant.origin==FRENCH) {
        text_add(t,"\n\"Bonjour ! Vous cherchez quelqu'un pour la moisson ? Je peux commencer demain.\"");
    }
    text_add(t,"\n");text_add(t,worker_stories[(roster.next+life.applicant.style)%WORKERSTORIES]);
    if (is_native(life.applicant.origin)) { text_add(t," They speak a little English now, and they know this land better than anybody."); }
    text_add(t,"\nIf they lead your crew   ");text_add(t,lead_effects[roster.next%3]);
    text_add(t,poor_sleep(&life.applicant)?"\nRough nights sometimes cost 2% of the harvest.":"\nOne regular worker covers one job per harvest.");
    copy_string(pay,"Wage ");text_add_cost(pay,pay_rate());text_add(pay," per year, starting next harvest.");
    pick=person_menu(g,&life.applicant,name,"Looking for work",hand_traits[roster.next%3],-1,t,choices,notes,3,ans);
    if (pick==3) {
        roster.pass_year=g->year;
        roster.next=next_hand_id(roster.next);
        new_applicant(roster.next,g->year+1);life.ad=1;
    }
    return pick==2;
}

void hiring_menu(struct game* g,int* ans) {
    int i,pick,cost,old_pay;
    struct crew_member m;
    char t[256],note[128];
    note[0]='\0';
    while (1) {
        gui_basic_utils(g->money,g->year);
        if (gfx_ready()) {
            ui_screen("Manage workers",YELLOW);
            gui_roster(g,1,note);
        }
        say("\n=== Workers ===\n");
        crew_summary(g,t);say(t);say("\n");
        print_int(YOUROW);say(" You  ");say(farmer_traits[labor.farmer].name);say("  ");say(feeling(life.self.mood));
        if (is_sick(&life.self,g->year+1)) { say("  ");say(illness_table[life.self.illness].name); }
        say("\n");
        for (i=0;crew_at(i,g->year,&m);i++) {
            print_int(i+6);say(" ");say(m.name);say("  ");say(m.role);say("  ");say(m.trait);
            say("  Bond ");print_int(m.f->bond);say("/5  ");say(m.status);say("  ");say(feeling(m.person->mood));
            if (is_sick(m.person,g->year+1)) { say("  ");say(illness_table[m.person->illness].name); }
            say("\n");
        }
        if (note[0]) { say(note);say("\n"); }
        offer_summary(g,t);say(t);say("\n1-Back, 2-Meet applicant, 3-Seasonal ($");print_int(seasonal_cost());
        say("), 4-Pay less, 5-Pay more. Pick a person's number to visit: ");
        *ans=0;ui_wait(ans);pick=*ans;free_buttons();
        if (pick==1) { return; }
        note[0]='\0';t[0]='\0';
        if (pick==2||pick==3) {
            if (g->year==g->last_year) { copy_string(note,"This was your last harvest.");continue; }
            if (!crew_space()) { copy_string(note,"All 12 places are taken.");continue; }
            if (pick==2) {
                if (roster.hire_year==g->year) { copy_string(note,"You already hired this year.");continue; }
                if (!hiring_gap(g)) { offer_summary(g,note);continue; }
                if (life.ad!=2) {
                    if (!life.ad&&g->money>0) { g->money--;life.ad=1; }
                    copy_string(note,life.ad?"Check back next season for replies.":"You need $1 for printing.");continue;
                }
                if (!meet_worker(g,ans)) { continue; }
                add_hand_name(t,roster.next);
                if (!hire_hand(g->year)) { copy_string(note,"No positions available.");continue; }
                text_add(t," joined. First wages due next harvest.");
            } else {
                cost=seasonal_cost();
                if (house.helper) { copy_string(note,"Seasonal help already booked.");continue; }
                if (g->money<cost) { copy_string(note,"Not enough cash to book seasonal help.");continue; }
                g->money-=cost;town_pay(JOBFARMHANDS,cost);house.helper=1;
                text_add(t,"Seasonal help booked for $");text_add_int(t,cost);text_add(t,". Next harvest +6%.");
            }
        } else if (pick==4||pick==5) {
            old_pay=labor.pay;
            labor.pay=keep_between(labor.pay+(pick==5?1:-1),0,PAYSTEPS-1);
            if (old_pay==labor.pay) { copy_string(note,"Wage unchanged. You are at the limit.");continue; }
            text_add(t,"New wage ");text_add_cost(t,pay_rate());text_add(t," per worker. ");
            text_add_int(t,pay_steps[labor.pay]);text_add(t,"% of the going rate.");
        } else if (pick==YOUROW) {
            if (!visit_yourself(g,ans,t)) { continue; }
        } else if (pick>=6&&pick<6+CREWCAP) {
            if (!visit_member(g,pick-6,ans,t)) { continue; }
        } else { copy_string(note,"Pick one of the numbers on the screen.");continue; }
        town_result(t);copy_string(note,t);
    }
}

#endif
