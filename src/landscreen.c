#ifndef LANDSCREEN
#define LANDSCREEN

/* The ground the town's on, the bridges, and what's in the wells */

#define STREETX(col) (UILEFT+(col)*61+34)
#define STREETY(row) (UITOP+(row)*77+56)
#define RIVERHALF 13
#define WATERBLUE COLRGB(60,120,200)
#define GRASS COLRGB(104,146,80)
#define ROADTAN COLRGB(190,164,120)

/* where the middle of the river is on a line of the screen */
int river_middle(int y) {
    const int sway[8]={ -5,6,-4,7,-6,4,-7,5 };
    int k=keep_between((y-UITOP+4)/56,0,6),into=(y-UITOP+4)%56;
    return STREETX(world.land.river-1)+(sway[k]*(56-into)+sway[k+1]*into)/56;
}
void flat_peak(int x,int y,int half,int high,unsigned int color) { int n;for (n=0;n<high;n++) { gfx_hline(x-half*(high-n)/high,x+half*(high-n)/high,y-n,color); } }

void draw_high() {
    const struct land *l=&world.land;
    int x=UILEFT+l->high_x*61,y=UITOP-4+l->high_y*77,w=smaller(l->high_w*61+4,740-l->high_x*61),h=152,n;
    char t[200];
    if (!l->high) { return; }
    if (l->high_y>=3) { h=smaller(h,UITOP+386-y); }
    if (l->high==HIGHHILL) {
        flat_peak(x+w/2-22,y+h,w/2-24,h*3/5,COLRGB(82,126,62));flat_peak(x+w/2+20,y+h,w/2-22,h*2/5,COLRGB(92,136,70));
    } else if (l->high==HIGHMOUNTAIN) {
        flat_peak(x+w/2-40,y+h,w/2-42,h*3/4,COLRGB(120,120,126));flat_peak(x+w/2+40,y+h,w/2-42,h*3/5,COLRGB(134,134,140));flat_peak(x+w/2+4,y+h,w/3,h/2,COLRGB(108,108,114));
    } else if (l->high==HIGHLAKE) {
        /* corners cut off, like the ones on the big map */
        for (n=0;n<h-20;n++) { int in=n<22?22-n:n>h-42?n-(h-42):0;gfx_hline(x+6+in,x+w-6-in,y+10+n,WATERBLUE); }
    } else {
        gfx_rect_fill(x+4,y+8,w-8,h-14,COLRGB(78,104,70));
        for (n=0;n<5;n++) { gfx_rect_fill(x+10+n*23%(w-46),y+18+n*27,34,8,COLRGB(66,96,120)); }
        for (n=0;n<9;n++) { int a=x+12+n*41%(w-24),b=y+22+n*29%(h-40);gfx_vline(a,b,b+10,COLRGB(150,160,80));gfx_vline(a+3,b+3,b+10,COLRGB(150,160,80)); }
    }
    copy_string(t,l->high==HIGHHILL?"Shipping costs 2% more. The street goes around, mostly.":l->high==HIGHMOUNTAIN?"Shipping costs 5% more. Nobody's been to the top and come back with a good story.":l->high==HIGHLAKE?"Everybody's in a better mood. Don't ask about the ladder.":"More people get sick. Somebody could dig a ditch.");
    add_tip(x,y,w,h,high_name(),t);
}

/* one bridge from the side. s is how big, and x is its middle */
void draw_span(int x,int y,int s,const struct bridge* b) {
    const unsigned int wood=COLRGB(140,96,58),dark=COLRGB(98,66,42),steel=COLRGB(96,100,110),stone=COLRGB(150,150,148);
    int n;
    pen_x=x;pen_y=y;pen_s=s;
    if (b->down) {
        /* what's left, and the rest of it in the water */
        pen_box(-24,-2,8,6,b->kind>=SPANSTONE&&b->kind!=SPANIRON?stone:wood);pen_box(16,-2,8,6,b->kind>=SPANSTONE&&b->kind!=SPANIRON?stone:wood);
        pen_box(-17,3,3,7,dark);pen_box(-9,9,10,2,wood);pen_box(3,6,3,8,wood);pen_box(8,11,7,2,dark);return;
    }
    if (b->kind==SPANLOGS) { pen_box(-23,-1,46,8,wood);for (n=0;n<8;n++) { pen_box(-20+n*6,-1,1,8,dark); } return; }
    if (b->kind==SPANCOVERED) { pen_box(-23,-13,46,19,COLRGB(158,62,50));pen_roof(0,-13,52,40,8,COLRGB(84,70,64));pen_box(-19,-4,38,4,COLRGB(60,40,34));return; }
    if (b->kind==SPANIRON) {
        pen_box(-24,0,48,6,steel);pen_box(-18,-13,36,2,steel);
        for (n=0;n<12;n++) { pen_box(-18-n/2,-13+n,2,1,steel);pen_box(17+n/2,-13+n,2,1,steel);pen_box(-17+n,-12+n,2,1,steel);pen_box(15-n,-12+n,2,1,steel); }
        pen_box(-1,-12,2,12,steel);return;
    }
    pen_box(-24,-4,48,12,b->kind==SPANSTONE?stone:COLRGB(190,190,186));pen_box(-24,-6,48,2,b->kind==SPANSTONE?COLRGB(120,120,118):COLRGB(160,160,156));
    for (n=0;n<5;n++) { pen_box(-15+n,8-n,12-n*2,1,WATERBLUE);pen_box(3+n,8-n,12-n*2,1,WATERBLUE); }
}

void bridge_text(char* t,int n) {
    const struct bridge *b=&world.land.bridge[n];
    if (!b->kind) { text_add(t,"No bridge here. You roll up your pants, or take the raft.");return; }
    if (b->down) { text_add(t,"It fell in, in ");text_add_int(t,b->down);text_add(t,". Shipping costs more until there's one across.");return; }
    text_add(t,span_table[b->kind].name);text_add(t,". ");add_record(t,b->rec);text_add(t,b->rec==RECYOU?" built it in ":" built it in ");text_add_int(t,b->built);
    text_add(t,b->shape>=70?". It holds.":b->shape>=45?". It creaks.":b->shape>=25?". It leans when a cow's on it.":". People run across it, one at a time.");
}

/* everything that goes under the houses */
void draw_ground() {
    const struct land *l=&world.land;
    int n,y,x,left,right;
    char t[200],name[40];
    gfx_rect_fill(UILEFT,UITOP-4,740,390,GRASS);
    for (n=0;n<PLOTS/PLOTSWIDE;n++) {
        left=UILEFT;right=UILEFT+740;
        if (l->high&&n>=l->high_y&&n<l->high_y+2) { if (l->high_x) { right=UILEFT+l->high_x*61; } else { left=UILEFT+l->high_w*61+4; } }
        gfx_rect_fill(left,STREETY(n)+2,right-left,13,ROADTAN);
    }
    draw_high();
    if (!l->river) { return; }
    for (y=UITOP-4;y<UITOP+386;y++) {
        x=river_middle(y);if (l->levee) { gfx_hline(x-RIVERHALF-5,x+RIVERHALF+5,y,COLRGB(150,126,90)); }
        gfx_hline(x-RIVERHALF,x+RIVERHALF,y,WATERBLUE);
    }
    add_tip(STREETX(l->river-1)-14,UITOP-4,28,34,river_name(),l->levee?"There's a wall on both sides now.":l->flood?"It's been in the houses before.":"It hasn't been in anybody's kitchen yet.");
    for (n=0;n<BRIDGES;n++) {
        x=river_middle(STREETY(n)+8);y=STREETY(n)+5;
        if (l->bridge[n].kind) { draw_span(x,y,1,&l->bridge[n]); }
        else if (n==2) { gfx_rect_fill(x-7,y,15,7,COLRGB(140,96,58));gfx_vline(x,y-10,y,COLRGB(98,66,42)); }
        t[0]='\0';bridge_text(t,n);add_tip(x-24,y-18,48,34,bridge_name(name,n),t);add_hitbox(x-24,y-18,48,34,PLOTS+2+n);
    }
}

void bridge_page(struct game* g,int n,int* ans) {
    struct bridge *b=&world.land.bridge[n];
    char t[300],name[40],buy[60],line[200];
    int cost,pick,y,k;
    for (;;) {
        cost=bigger(1,town_dollars(b->kind&&!b->down?3:10));bridge_name(name,n);t[0]='\0';bridge_text(t,n);
        copy_string(buy,b->kind&&!b->down?"Fix it up $":"Build one $");text_add_int(buy,cost);
        gui_basic_utils(g->money,g->year);
        print_text("\n=== ");print_text(name);print_text(" ===\n");print_text(t);print_text("\n1-Back\n2-");print_text(buy);print_text("\n");
        if (gfx_present()) {
            ui_screen(name,GOLD);gfx_rect_fill(UILEFT,UITOP-4,360,330,COLRGB(120,170,214));gfx_rect_fill(UILEFT,UITOP+176,360,150,GRASS);gfx_rect_fill(UILEFT,UITOP+186,360,30,ROADTAN);
            for (k=0;k<150;k++) { gfx_hline(UILEFT+110-k/8,UILEFT+250+k/8,UITOP+176+k,WATERBLUE); }
            if (b->kind) { draw_span(UILEFT+180,UITOP+190,5,b); } else { gfx_rect_fill(UILEFT+145,UITOP+206,70,24,COLRGB(140,96,58));gfx_rect_fill(UILEFT+178,UITOP+140,5,66,COLRGB(98,66,42)); }
            y=gfx_draw_wrapped(410,UITOP,44,t,WHITE)+10;
            t[0]='\0';text_add(t,"Over ");text_add(t,river_name());text_add(t,". ");
            if (world.land.falls) { text_add_int(t,world.land.falls);text_add(t,world.land.falls==1?" bridge has fallen in it.":" bridges have fallen in it."); }
            y=gfx_draw_wrapped(410,y,44,t,GRAY)+10;
            if (b->kind&&!b->down) {
                gfx_draw_raw(410,y,"How it's holding up",WHITE);gfx_rect_fill(410,y+14,200,12,NAVY);gfx_rect_fill(410,y+14,smaller(b->shape,100)*2,12,b->shape>=70?GREEN:b->shape>=45?YELLOW:RED);y+=38;
                k=bridge_risk(n,weather.rain[home_area()]);t[0]='\0';text_add(t,"Odds of falling in this year: ");text_add_tenths(t,k);text_add(t,"%");gfx_draw_raw(410,y,t,k>=20?RED:k>=8?ORANGE:GRAY);
                gfx_draw_wrapped(410,y+18,44,"Old ones, log ones and wet years are the worst.",GRAY);
            }
            if (town_note[0]) { gfx_draw_wrapped(UILEFT,UITOP+340,90,town_note,CYAN); }
            add_button(UILEFT,524,140,30,"Back",1,0,0);if (!b->kind||b->down||b->shape<95) { add_button(UILEFT+160,524,180,30,buy,2,0,0); }
        }
        town_note[0]='\0';
        pick=wait_for_pick("What now? ",2,ans);
        if (pick==1) { return; }
        if (b->kind&&!b->down&&b->shape>=95) { continue; }
        if (g->money<cost) { town_result("You can't pay for that.");continue; }
        pay_town(g,cost,"A bridge");standing_add(b->kind&&!b->down?2:9);
        if (b->kind&&!b->down) { b->shape=100;town_result("New planks, new nails, and somebody's hat you found under it."); }
        else { build_bridge(n,g->year,TOWNYOU);line[0]='\0';text_add(line,"You were the first one across. The cow was second.");town_result(line); }
    }
}

/* ─── what's in the wells ───────────────────────────────────────── */

unsigned int well_shade(unsigned int color,int part) {
    int k,out=0;
    for (k=0;k<3;k++) { int c=(int)((color>>(k*8))&255),low=30+k*4;out|=(low+(c-low)*part/100)<<(k*8); }
    return (unsigned int)out;
}
/* the ground from the side, and how far down your well goes. It doesn't tell where the lead is */
void gui_ground(int x,int y) {
    int r,c,k;
    for (r=0;r<DIGROWS;r++) {
        for (c=0;c<DIGCOLS;c++) {
            k=dig_kind(r,c);if (k==DIGLEAD||k==DIGSALT) { k=DIGLIME; } if (k==DIGCOAL||k==DIGGAS) { k=DIGSHALE; } if (k==DIGDEEPDOOR) { k=DIGGRANITE; } if (k==DIGBONES||k==DIGCHEST) { k=DIGCLAY; } if (k==DIGARROWS) { k=DIGSOIL; } if (k==DIGCAVE) { k=DIGLIME; }
            gfx_rect_fill(x+c*11,y+r*5,11,5,dig_table[k].color);
        }
    }
    gfx_rect_fill(x+world.land.well_at*11+3,y-8,5,world.land.well_deep*5+13,BLACK);gfx_rect_fill(x+world.land.well_at*11+3,y+world.land.well_deep*5-6,5,11,WATERBLUE);
    gfx_rect(x+world.land.well_at*11,y-9,11,9,BROWN);
}
/* one square for every lot */
void gui_wells(int x,int y,int kind,int known) {
    int n,part;
    char t[200],name[90];
    for (n=0;n<PLOTS;n++) {
        int a=x+n%PLOTSWIDE*28,b=y+n/PLOTSWIDE*26,ground=plot_land(n);
        part=town_water(n,kind);
        gfx_rect_fill(a,b,27,25,ground==LANDRIVER?WATERBLUE:ground==LANDHIGH?COLRGB(110,110,110):known?well_shade(water_table[kind].color,smaller(kind==WATERLEAD?part*2:part,100)):COLRGB(40,40,52));
        if (!world.plot[n].used||ground) { continue; }
        gfx_rect(a+8,b+8,11,10,BLACK);flat_peak(a+13,b+8,8,6,BLACK);
        t[0]='\0';if (known) { text_add_int(t,part);text_add(t," of 100"); } else { text_add(t,"Nobody knows"); } name[0]='\0';plot_name(name,n);add_tip(a,b,27,25,name,t);
    }
    gfx_rect(x-1,y-1,PLOTSWIDE*28+1,PLOTS/PLOTSWIDE*26+1,WHITE);
}
int water_known(int kind) { return water_table[kind].taste||world.land.tested>0; }
const char* lead_word(int lead,int known) { return lead<8?"Fine":lead<LEADTIRED?(known?"A little":"Fine"):lead<LEADSHAKES?"Tired and cross":lead<LEADDEADLY?"Shaky hands":"Very sick"; }

void water_menu(struct game* g,int* ans) {
    int n,k,y,pick,at=WATERLEAD,level,known,town_knows,cost[4],shown;
    char t[400],label[4][60];
    struct land *l=&world.land;
    for (;;) {
        known=water_known(at);town_knows=water_table[at].taste||(at==WATERLEAD?l->told:l->tested>0);
        cost[0]=bigger(1,town_dollars(2));cost[1]=bigger(1,town_dollars(5));cost[2]=bigger(2,town_dollars(14));cost[3]=bigger(1,town_dollars(7));
        copy_string(label[0],"Test it $");copy_string(label[1],"New well $");copy_string(label[2],"Deep well $");copy_string(label[3],"Rain barrels $");for (n=0;n<4;n++) { text_add_int(label[n],cost[n]); }
        gui_basic_utils(g->money,g->year);print_text("\n=== Well water ===\n1-Back\n");
        for (n=0;n<4;n++) { print_int(n+2);print_text("-");print_text(label[n]);print_text("\n"); }
        if (gfx_present()) {
            ui_screen("Well water",GOLD);
            t[0]='\0';text_add(t,"Town: ");text_add(t,water_table[at].name);gfx_draw_string(UILEFT,UITOP,t,water_table[at].color);
            gui_wells(UILEFT+1,UITOP+16,at,town_knows);
            t[0]='\0';text_add(t,pipe_names[l->pipes]);if (l->pipe_year) { text_add(t," since ");text_add_int(t,l->pipe_year); } text_add(t,". ");
            if (at==WATERLEAD&&l->told) { text_add(t,"They shut the bad wells in ");text_add_int(t,l->shut);text_add(t,". ");text_add_int(t,lead_sick());text_add(t," people still have it in them."); }
            else if (!town_knows) { text_add(t,at==WATERLEAD?"Nobody's found any lead, and nobody's looked.":"Test yours to learn what to look for."); }
            gfx_draw_wrapped(UILEFT,UITOP+156,42,t,GRAY);
            gfx_draw_string(410,UITOP,"Your well",GOLD);
            t[0]='\0';text_add(t,l->well_deep>8?"Deep":"Shallow");text_add(t,l->barrel?", rain barrel":"");if (l->tested) { text_add(t,", tested ");text_add_int(t,l->tested); } gfx_draw_raw(500,UITOP+2,t,GRAY);
        }
        for (n=0;n<WATERS;n++) {
            level=home_water(n);y=UITOP+18+n*20;
            print_int(n+6);print_text("-");print_text(water_table[n].name);print_text(" ");if (water_known(n)) { print_int(level); } else { print_text("?"); } print_text("\n");
            if (!gfx_present()) { continue; }
            if (n==at) { gfx_rect_fill(406,y-4,364,18,COLRGB(40,50,110)); }
            add_hitbox(406,y-4,364,18,n+6);gfx_draw_raw(410,y,water_table[n].name,water_table[n].color);
            gfx_rect_fill(490,y-1,200,10,NAVY);
            if (water_known(n)) { gfx_rect_fill(490,y-1,level*2,10,water_table[n].color);t[0]='\0';text_add_int(t,level);gfx_draw_raw(700,y,t,WHITE); } else { gfx_draw_raw(700,y,"?",ORANGE); }
        }
        if (gfx_present()) {
            level=home_water(at);
            gfx_draw_wrapped(410,UITOP+164,44,!known?"You can't taste it. Somebody has to boil it down and look in the pan.":at==WATERLEAD?(level>=20?water_table[at].lots:water_table[at].little):level>=45?water_table[at].lots:level<20?water_table[at].little:"Not enough to notice.",WHITE);
            t[0]='\0';text_add(t,"All of it together: ");text_add_signed(t,water_harvest());text_add(t," harvest, ");text_add_signed(t,water_mood());text_add(t," mood");gfx_draw_raw(410,UITOP+200,t,water_harvest()+water_mood()<0?ORANGE:GREEN);
            /* who has how much of it in them */
            gfx_draw_string(UILEFT,UITOP+200,"Lead in everybody at home",GOLD);
        }
        find_patients(g->year,1);
        for (n=0,shown=0;n<patient_count;n++) {
            const struct patient *p=&patients[n];
            int lead=p->who->lead,knows=l->tested||l->told;
            if (!p->sort||shown>=14) { continue; }
            copy_string(t,p->sort==1?"You":"");
            if (p->sort==2) { text_add(t,local_name(house.partner)); } if (p->sort==3) { text_add(t,kid_names[labor.kids[p->spot].name]); } if (p->sort==4) { add_hand_name(t,roster.people[p->spot].id); }
            print_text(t);print_text(" ");print_text(lead_word(lead,knows));print_text("\n");
            if (gfx_present()) {
                k=UILEFT+shown%2*376;y=UITOP+220+shown/2*24;
                t[12]='\0';gfx_draw_raw(k,y+2,t,WHITE);gfx_rect_fill(k+100,y,120,12,NAVY);
                if (knows) { gfx_rect_fill(k+100,y,lead*120/100,12,lead<LEADTIRED?GRAY:lead<LEADSHAKES?ORANGE:RED);gfx_vline(k+100+LEADTIRED*120/100,y-2,y+13,WHITE); }
                if (p->who->dull) { gfx_draw_raw(k+226,y+14,p->who->dull>=3?"Very slow at school":"Slow at school",ORANGE); }
                copy_string(t,lead_word(lead,knows));
                gfx_draw_raw(k+226,y+2,t,lead<LEADTIRED?GRAY:lead<LEADSHAKES?ORANGE:RED);
            }
            shown++;
        }
        if (gfx_present()) {
            if (shown<=6) {
                gui_ground(UILEFT,UITOP+304);gfx_draw_raw(410,UITOP+304,"Soil, clay, gravel, limestone, shale",GRAY);gfx_draw_raw(410,UITOP+318,"and then granite. Lead's in the limestone,",GRAY);gfx_draw_raw(410,UITOP+332,"when there is any. So is the lime.",GRAY);
            }
            gfx_draw_raw(UILEFT,UITOP+392,"Past the white line people get tired and cross. In kids it never quite goes away.",GRAY);
            gfx_draw_raw(UILEFT,UITOP+404,"A deep well keeps cholera out, but there's more rock down there, and what's in it.",GRAY);
            if (town_note[0]) { gfx_draw_raw(UILEFT,UITOP+424,town_note,CYAN); }
            add_button(UILEFT,524,100,30,"Back",1,0,0);
            for (n=0;n<4;n++) { if (n!=3||!l->barrel) { add_button(UILEFT+112+n*158,524,150,30,label[n],n+2,0,0); } }
        }
        town_note[0]='\0';
        pick=wait_for_pick("What now? ",5+WATERS,ans);
        if (pick==1) { return; }
        if (pick>=6) { at=pick-6;continue; }
        if (pick==5&&l->barrel) { continue; }
        if (g->money<cost[pick-2]) { town_result("You can't pay for that.");continue; }
        pay_town(g,cost[pick-2],pick==2?"Tested the well":pick==5?"Rain barrels":"Dug a well");
        if (pick==2) { l->tested=g->year;town_result(home_water(WATERLEAD)>=20?"There's lead in the pan.":"The pan's clean enough."); }
        if (pick==3||pick==4) { for (k=l->well_at;abs_val(k-l->well_at)<5;) { k=rand_range(3,DIGCOLS-4); } l->well_at=k;l->well_deep=pick==3?6:12;l->tested=0;town_result("New hole, new water. Nobody knows what's in it until it's tested."); }
        if (pick==5) { l->barrel=1;town_result("Most of what you drink fell on the roof now. So did a bird."); }
    }
}

#endif
