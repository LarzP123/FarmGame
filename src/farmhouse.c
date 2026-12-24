#ifndef FARMHOUSE
#define FARMHOUSE

/* The harvest is complete. Purchases and evenings affect the coming season. */
void dashboard_family(char* t) {
    t[0]='\0';
    if (!house.bond) { text_add(t,life.widowed?"Widowed":"Single");return; }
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
            text_add(t,f->minerals[c->mineral_del]?" Bugs":" Empty");gfx_draw_raw(678,y,t,ORANGE);
        }
    }
    y=239+(i-1)*spacing+19;
    gfx_draw_raw(410,y,g->year==g->last_year?"Last harvest. No planting this year.":
        best==FARMRESTING?"Let this field rest to rebuild its soil.":"Estimates use soil, crew and rivals' plans.",GRAY);
}

int harvest_after(struct game* g,int evening);
void harvest_parts(struct game* g,char* text);
void portrait(int x,int y,int s,const struct person* p,int year,int bond);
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
    if (labor.hired) { text_add_wage(t,pay_rate());text_add(t," each"); }
    else { text_add(t,"Payroll $0"); }
    if (raise) {
        text_add(t,"   Wants ");text_add_wage(t,labor.going*pay_steps[house.request]/100);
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
        text_add(t,"After purchase  $");text_add_int(t,g->money-price);
        text_add(t,"   Harvests ");text_add_int(t,forecast_work(&g->items,farms+1,g->year+1,0));text_add(t,"%");
    }
    gfx_draw_raw(410,429,t,g->money<price?GRAY:GOLD);
    if (farms<MAXFARMS) {
        t[0]='\0';text_add(t,"Buy Farm $");text_add_int(t,price);
        add_button(410,448,176,32,t,6,0,0);
    } else { gfx_draw_raw(420,460,"Farm limit reached",GRAY); }
    if (farms>1) {
        t[0]='\0';text_add(t,"Sell ");text_add_char(t,g->farms->name);text_add(t," +$");text_add_int(t,sell_price);
        add_button(594,448,176,32,t,7,0,0);
    } else { gfx_draw_raw(606,460,"Keep your last farm",GRAY); }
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

#include "portraits.c"
void earn(struct game* g,int amount,const char* what);
#include "tavern.c"
#include "kinevents.c"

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

#include "wellbeing.c"
#include "crewscreen.c"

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
    { "Try the tire swing","You hung a swing from the biggest oak." },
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
        text_add_wage(t,pay_rate());text_add(t," each)   ");add_hand_name(t,roster.people[lead].id);text_add(t," leads.");
        if (house.request) {
            text_add(t,labor.pay>=house.request?"   Raise met":"   Wants ");
            if (labor.pay<house.request) { text_add_wage(t,labor.going*pay_steps[house.request]/100); }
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
    copy_string(pay,"Wage ");text_add_wage(pay,pay_rate());text_add(pay," per year, starting next harvest.");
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
            text_add(t,"New wage ");text_add_wage(t,pay_rate());text_add(t," per worker. ");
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
