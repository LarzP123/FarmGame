#ifndef COUNTYSCREEN
#define COUNTYSCREEN

#include "landscreen.c"

/* The county from above, and the town from above */

#define COUNTYX 30
#define COUNTYY 64
#define COUNTYW 420
#define COUNTYH 400
int near_x(int n) { return COUNTYX+world.near[n].x*COUNTYW/100; }
int near_y(int n) { return COUNTYY+world.near[n].y*COUNTYH/100; }
int near_size(int n) { int p=world.near[n].people;return p<60?3:p<200?4:p<800?6:p<2500?8:10; }
unsigned int near_color(int feel) { return feel>=20?GREEN:feel<=-20?RED:WHITE; }

void gui_county(int at) {
    int n,k,x,y;
    gfx_rect_fill(COUNTYX,COUNTYY,COUNTYW,COUNTYH,COLRGB(96,140,72));
    for (n=0;n<world.wild.now[WILDTREES]/9;n++) {
        x=COUNTYX+6+(n*97+31)%(COUNTYW-16);y=COUNTYY+8+(n*61+17)%(COUNTYH-18);
        for (k=0;k<5;k++) { gfx_hline(x+4-k,x+4+k,y+k,COLRGB(46,92,50)); }
    }
    if (world.land.high==HIGHHILL||world.land.high==HIGHMOUNTAIN) { for (n=0;n<3;n++) { flat_peak(near_x(0)+(world.land.high_x?34:-34)+n*13-13,near_y(0)+(n%2?2:9),10,world.land.high==HIGHMOUNTAIN?17:10,world.land.high==HIGHMOUNTAIN?COLRGB(120,120,126):COLRGB(76,118,58)); } }
    if (world.land.high==HIGHLAKE) { for (n=0;n<14;n++) { k=n<4?4-n:n>9?n-9:0;gfx_hline(near_x(0)+(world.land.high_x?20:-42)+k,near_x(0)+(world.land.high_x?42:-20)-k,near_y(0)-7+n,COLRGB(60,120,200)); } }
    for (n=0;n<NEARBENDS-1;n++) {
        for (k=0;k<6;k++) { gfx_line(COUNTYX+smaller(world.bends[n]*COUNTYW/100+k,COUNTYW-1),COUNTYY+n*COUNTYH/(NEARBENDS-1),COUNTYX+smaller(world.bends[n+1]*COUNTYW/100+k,COUNTYW-1),COUNTYY+(n+1)*COUNTYH/(NEARBENDS-1)-1,COLRGB(60,120,200)); }
    }
    for (n=1;n<NEARS;n++) {
        if (!world.near[n].used) { continue; }
        for (k=0;k<(world.near[n].road?3:1);k++) { gfx_line(near_x(0),near_y(0)+k,near_x(n),near_y(n)+k,world.near[n].gone?COLRGB(110,130,80):COLRGB(200,170,110)); }
    }
    /* the tracks go from one town to the next one that has them */
    for (n=0,k=-1;n<NEARS;n++) {
        if (!near_here(n)||!world.near[n].rail) { continue; }
        if (k>=0) { gfx_line(near_x(k),near_y(k)-3,near_x(n),near_y(n)-3,BLACK);gfx_line(near_x(k),near_y(k)-5,near_x(n),near_y(n)-5,BLACK); }
        k=n;
    }
    for (n=0;n<NEARS;n++) {
        const struct near *t=&world.near[n];
        char text[260],who[60];
        int size=near_size(n);
        if (!t->used) { continue; }
        x=near_x(n);y=near_y(n);
        gfx_rect_fill(x-size,y-size,size*2,size*2,t->gone?COLRGB(120,120,110):n==NEARHOME?GOLD:WHITE);gfx_rect(x-size,y-size,size*2,size*2,n==at?RED:BLACK);
        if (world.seat==n&&!t->gone) { gfx_vline(x,y-size-12,y-size,BLACK);gfx_rect_fill(x+1,y-size-12,9,6,RED); }
        text[0]='\0';
        if (t->gone) { text_add(text,"Nobody's there anymore. The last ones left in ");text_add_int(text,t->gone);text_add(text,"."); }
        else {
            text_add_int(text,t->people);text_add(text," people. Since ");text_add_int(text,t->since);text_add(text,". ");
            if (n) { copy_string(who,town_men[t->first]);text_add(who," ");text_add(who,surnames[t->family]);text_add(text,near_kinds[t->kind]);text_add(text,". ");text_add(text,who);text_add(text," runs it. "); }
            if (t->rail) { text_add(text,"Railroad since ");text_add_int(text,t->rail);text_add(text,". "); }
            if (world.seat==n) { text_add(text,"The county seat. "); }
            if (world.bell==n&&n) { text_add(text,"They have your bell."); }
        }
        add_tip(x-size-4,y-size-4,size*2+8,size*2+8,near_name(n),text);add_hitbox(x-size-4,y-size-4,size*2+8,size*2+8,n+2);
    }
    gfx_rect(COUNTYX,COUNTYY,COUNTYW,COUNTYH,WHITE);
}

void county_menu(struct game* g,int* ans) {
    int n,k,y,pick,at=NEARHOME,shown;
    char t[300];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== The county ===\n1-Back\n");
        if (gfx_ready()) { ui_screen("The county",GOLD);gui_county(at);gfx_draw_string(466,UITOP,"Town",GOLD);gfx_draw_string(626,UITOP,"People",GOLD);gfx_draw_string(690,UITOP,"Likes you",GOLD); }
        for (n=0,y=UITOP+16;n<NEARS;n++) {
            const struct near *x=&world.near[n];
            if (!x->used) { continue; }
            print_int(n+2);print_text("-");print_text(near_name(n));print_text(" ");print_int(x->people);print_text("\n");
            if (!gfx_ready()) { continue; }
            if (n==at) { gfx_rect_fill(462,y-3,308,14,COLRGB(40,50,110)); }
            add_hitbox(462,y-3,308,14,n+2);
            gfx_draw_raw(466,y,near_name(n),x->gone?GRAY:n==NEARHOME?GOLD:WHITE);
            if (x->gone) { gfx_draw_raw(646,y,"Empty",GRAY); }
            else {
                t[0]='\0';text_add_int(t,x->people);gfx_draw_raw(626,y,t,WHITE);
                if (n) { k=x->feel[NEARHOME];gfx_draw_raw(690,y,k>=50?"A lot":k>=20?"Yes":k>-20?"Sort of":k>-50?"No":"Hates you",near_color(k)); }
            }
            y+=15;
        }
        y+=8;copy_string(t,at==NEARHOME?"What happened around here":near_name(at));
        if (gfx_ready()) { gfx_draw_string(466,y,t,GOLD);y+=16; }
        for (n=world.near_told-1,shown=0;n>=bigger(world.near_told-NEARNEWS,0)&&shown<8&&y<430;n--) {
            const struct near_news *d=&world.near_log[n%NEARNEWS];
            if (at!=NEARHOME&&d->a!=at&&d->b!=at) { continue; }
            t[0]='\0';near_story(t,near_words(d),d->a,d->b);print_int(d->year);print_text(" ");print_text(t);print_text("\n");shown++;
            if (gfx_ready()) { k=y;y=gfx_draw_wrapped(502,y,33,t,news_table[d->kind].color)+5;t[0]='\0';text_add_int(t,d->year);gfx_draw_raw(466,k,t,GRAY); }
        }
        if (gfx_ready()) {
            gfx_draw_raw(UILEFT,474,"The flag is the county seat. Land by it is worth more.",GRAY);
            gfx_draw_raw(UILEFT,488,world.bell==NEARHOME?"You have your own bell.":"Another town has your bell.",world.bell==NEARHOME?GRAY:ORANGE);
            add_button(UILEFT,524,140,30,"Back",1,0,0);
        }
        pick=wait_for_pick("Which town? ",NEARS+1,ans);
        if (pick==1) { return; }
        if (world.near[pick-2].used) { at=pick-2; }
    }
}

/* ─── the town's streets ────────────────────────────────────────── */

/* one building up close: who built it, who lost it, and what you can do about it */
void building_text(char* t,int n) {
    const struct building *p=&world.plot[n];
    int kind=p->used-1;
    if (kind==PLOTASHES) { text_add(t,"It burned down in ");text_add_int(t,p->built);text_add(t,".");return; }
    if (kind>PLOTASHES) {
        const struct worksite *s=site_at(n)<0?NULL:&world.site[site_at(n)];
        if (s==NULL) { return; }
        if (s->used==SITESTATUE+1&&s->who) { text_add(t,"It's of ");add_record(t,s->who);text_add(t,". "); }
        if (s->done) { text_add(t,"Finished in ");text_add_int(t,s->done);text_add(t," by ");add_record(t,s->boss);text_add(t,". ");text_add(t,site_table[s->used-1].does); }
        else { text_add_int(t,s->share);text_add(t,"% done. Started in ");text_add_int(t,s->start);text_add(t,". ");add_record(t,s->boss);text_add(t,s->stuck?" is out of money and says it's supposed to look like that.":" is up on it right now."); }
        if (s->hurt) { text_add(t," ");text_add_int(t,s->hurt);text_add(t," fell off it."); }
        return;
    }
    /* the sign might be in French, or only say The Thirsty Widow */
    if (plot_table[kind].shop&&((kind==PLOTTAVERN&&p->title%TITLES>=2)||!same_text(place_words[p->title/TITLES%KINDS][kind-1],plot_table[kind].name))) {
        text_add(t,"It's the ");text_add_char(t,(char)(plot_table[kind].name[0]+32));text_add(t,plot_table[kind].name+1);text_add(t,". ");
    }
    if (p->owner) { add_record(t,p->owner);text_add(t,kind==PLOTHOUSE?" lives here. ":kind==PLOTCHURCH?" preaches here. ":" runs it. "); }
    if (kind==PLOTCHURCH) { text_add(t,p->sect?creed_table[world.sect[p->sect-1].creed].name:"Nobody's");text_add(t,", "); }
    else { text_add(t,look_names[style_kind(p->style)][style_era(p->style)]);text_add(t,", "); }
    text_add(t,native_home(p->style)&&kind!=PLOTCHURCH?"built in ":p->brick?"brick, built in ":"wood, built in ");text_add_int(t,p->built);
    if (p->redone) { text_add(t,", redone in ");text_add_int(t,p->redone); }
    text_add(t,p->shape>=70?". Good roof.":p->shape>=40?". It leans.":". Falling down.");
    if (p->closed&&kind!=PLOTCHURCH) { text_add(t," For sale since ");text_add_int(t,p->closed);text_add(t,"."); }
    else if (plot_table[kind].shop&&!p->owner) { text_add(t," Nobody's running it right now."); }
    else if (plot_table[kind].shop) { text_add(t,p->cash>=30?" The cash box is heavy.":p->cash>=8?" It pays the bills.":" The cash box is mostly buttons."); }
    if (kind==PLOTMILL&&!p->closed) { text_add(t,river_side(n)?(weather.rain[home_area()]<80?" The river's too low to turn the wheel.":" The river turns the wheel for free."):" It goes when the wind does."); }
    if (p->yours) { text_add(t," Part of it is yours."); }
}
void building_page(struct game* g,int n,int* ans) {
    struct building *p=&world.plot[n];
    char t[500],name[90],buy[40];
    const char* buttons[4];
    int does[4],count,k,x,y,pick,price,owner;
    for (;p->used;) {
        count=0;owner=spot_of(p->owner);name[0]='\0';plot_name(name,n);price=shop_price(p);
        buttons[count]="Back";does[count++]=0;
        if (owner!=NOBODY&&!p->closed) { buttons[count]=p->used-1==PLOTCHURCH?"Meet the preacher":p->used-1>PLOTASHES?"Meet the builder":p->used-1==PLOTHOUSE?"Knock":"Meet the owner";does[count++]=1; }
        if (p->closed&&plot_table[p->used-1].shop) { copy_string(buy,"Buy it $");text_add_int(buy,price);buttons[count]=buy;does[count++]=2; }
        gui_basic_utils(g->money,g->year);t[0]='\0';building_text(t,n);
        print_text("\n=== ");print_text(name);print_text(" ===\n");print_text(t);print_text("\n");
        if (gfx_ready()) {
            ui_screen(name,GOLD);gfx_rect_fill(UILEFT,UITOP-4,360,330,COLRGB(120,170,214));gfx_rect_fill(UILEFT,UITOP+256,360,70,COLRGB(104,146,80));gfx_rect_fill(UILEFT,UITOP+286,360,22,COLRGB(190,164,120));
            if (p->used-1==PLOTMILL&&river_side(n)) { gfx_rect_fill(river_side(n)<0?UILEFT:UILEFT+304,UITOP+272,56,54,WATERBLUE); }
            draw_building(UILEFT+180-(p->used-1==PLOTMILL?river_side(n)*20:0),UITOP+278,p->used-1==PLOTCHURCH?5:6,p);
            y=gfx_draw_wrapped(410,UITOP,44,t,WHITE)+10;
            if (p->ran) { t[0]='\0';world_story(t,"@ went broke in here.",p->ran,0,XNOTHING,0);y=gfx_draw_wrapped(410,y,44,t,ORANGE)+10; }
            if (p->used-1==PLOTCHURCH&&p->sect) {
                const struct sect *s=&world.sect[p->sect-1];
                t[0]='\0';text_add(t,creed_table[s->creed].preacher);text_add(t," ");add_record(t,s->preacher);text_add(t,". ");for (k=0;k<TENETS;k++) { text_add(t,tenet_table[s->tenet[k]].text);text_add(t,". "); }
                text_add(t,creed_table[s->creed].divorce?"They'll let you get divorced, slowly.":"Nobody gets divorced here.");y=gfx_draw_wrapped(410,y,44,t,GOLD)+10;
            }
            gfx_draw_raw(410,y,!p->owner||p->closed?"Nobody's in here":p->used-1==PLOTCHURCH?"Who comes":p->used-1==PLOTHOUSE?"Who sleeps here":"Who works here",GRAY);y+=14;
            for (k=0,x=410;k<TOWNSPOTS&&y<430;k++) {
                if (!town.who[k].used||p->closed||(p->used-1==PLOTCHURCH?!p->sect||world.soul[k].faith!=p->sect:p->used-1==PLOTHOUSE?home_plot(k)!=n:k!=owner)) { continue; }
                portrait(x,y,2,&town.who[k].person,g->year,town.who[k].bond);t[0]='\0';add_resident(t,k);
                { char marks[TIPTEXT];marks[0]='\0';person_words(marks,&town.who[k].person,"",g->year);add_tip(x,y,34,38,t,marks); }
                x+=40;if (x>730) { x=410;y+=42; }
            }
        }
        for (k=0;k<count;k++) { print_int(k+1);print_text("-");print_text(buttons[k]);print_text("\n");if (gfx_ready()) { add_button(UILEFT+k*186,524,176,30,(char*)buttons[k],k+1,0,0); } }
        if (gfx_ready()&&town_note[0]) { gfx_draw_raw(UILEFT,UITOP+340,town_note,CYAN); }
        town_note[0]='\0';
        pick=does[wait_for_pick("What now? ",count,ans)-1];
        if (!pick) { return; }
        if (pick==1) { resident_page(g,owner,ans); }
        if (pick==2) {
            if (g->money<price) { town_result("You can't pay for that. You can look at it.");continue; }
            pay_town(g,price,"A shop");k=spot_of(p->ran);
            sell_shop(n,k,g->year);p->yours=1;standing_add(4);if (k!=NOBODY) { bond_add(k,2); }
            town_result(k==NOBODY?"It's yours. Somebody will turn up who knows how it works.":"It's yours, and the one who lost it runs it for you. They cried on the shelf.");
        }
    }
}

void goings_menu(struct game* g,int* ans);
void streets_menu(struct game* g,int* ans) {
    int n,k,x,y,pick,kind,empty=0,brick=0,all=0;
    char t[300],name[80];
    for (;;) {
        gui_basic_utils(g->money,g->year);empty=brick=all=0;
        print_text("\n=== The streets ===\n1-Back\n");
        if (gfx_ready()) { ui_screen("The streets",GOLD);draw_ground(); }
        for (n=0;n<PLOTS;n++) {
            const struct building *p=&world.plot[n];
            x=STREETX(n%PLOTSWIDE);y=STREETY(n/PLOTSWIDE);
            if (!p->used) { continue; }
            kind=plot_kind(n);k=spot_of(p->owner);
            if (kind!=PLOTASHES) { all++;brick+=p->brick;empty+=!p->owner||p->closed; }
            name[0]='\0';plot_name(name,n);t[0]='\0';building_text(t,n);
            print_int(n+2);print_text("-");print_text(name);print_text(". ");print_text(t);print_text("\n");
            if (!gfx_ready()) { continue; }
            draw_building(x,y,1,p);
            if (k!=NOBODY&&!p->closed) { portrait(x+(kind==PLOTHOUSE?13:kind==PLOTCHURCH?17:19),y-17,1,&town.who[k].person,g->year,2); }
            if (p->yours) { gfx_rect(x-26,y-44,54,46,GOLD); }
            add_tip(x-24,y-40,52,44,name,t);add_hitbox(x-24,y-40,52,44,n+2);
        }
        for (n=0;n<BRIDGES&&world.land.river;n++) { print_int(PLOTS+2+n);print_text("-");print_text(bridge_name(name,n));t[0]='\0';bridge_text(t,n);print_text(". ");print_text(t);print_text("\n"); }
        print_int(PLOTS+BRIDGES+2);print_text("-Well water\n");print_int(PLOTS+BRIDGES+3);print_text("-What's going on\n");
        if (gfx_ready()) {
            t[0]='\0';text_add_int(t,all);text_add(t," buildings. Brick: ");text_add_int(t,brick);text_add(t,". Empty: ");text_add_int(t,empty);text_add(t,".");
            if (world.great_fire) { text_add(t," The Great Fire of ");text_add_int(t,world.great_fire);text_add(t," took ");text_add_int(t,world.great_size);text_add(t,"."); }
            gfx_draw_raw(UILEFT,460,t,WHITE);
            gfx_draw_raw(UILEFT,476,"Point at a building to see whose it is. Click it to go in.",GRAY);
            gfx_draw_raw(UILEFT,490,"Fire goes from wood to wood, and mostly stops at brick.",GRAY);
            add_button(UILEFT,524,140,30,"Back",1,0,0);add_button(UILEFT+156,524,160,30,"Well water",PLOTS+BRIDGES+2,0,0);add_button(UILEFT+332,524,200,30,"What's going on",PLOTS+BRIDGES+3,0,0);
        }
        pick=wait_for_pick("Whose door? ",PLOTS+BRIDGES+3,ans);
        if (pick==PLOTS+BRIDGES+3) { goings_menu(g,ans);continue; }
        if (pick==1) { return; }
        if (pick==PLOTS+BRIDGES+2) { water_menu(g,ans);continue; }
        if (pick>=PLOTS+2) { if (world.land.river) { bridge_page(g,pick-PLOTS-2,ans); } continue; }
        if (world.plot[pick-2].used) { building_page(g,pick-2,ans); }
    }
}

#endif
