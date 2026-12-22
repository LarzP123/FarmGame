#ifndef BARNSCREEN
#define BARNSCREEN

/* ─── the barn and the seeds ────────────────────────────────────── */

#define KEEPSTEPS 5
const int keep_steps[KEEPSTEPS]={ 0,25,50,75,100 };

/* a seedling: taller with more yield, greener when it likes dry years, and spots when bugs like it */
void draw_plant(int x,int y,const struct seed* s,unsigned int color) {
    int high=34+seed_sum(s,SEEDYIELD)*7,n,dry=seed_sum(s,SEEDDRY),tough=seed_sum(s,SEEDTOUGH);
    unsigned int leaf=dry>=5?GREEN:dry>=3?COLRGB(70,170,70):OLIVE;
    gfx_rect_fill(x-2,y-high,4,high,leaf);
    for (n=0;n<seed_sum(s,SEEDYIELD)/2+2;n++) {
        gfx_rect_fill(n%2?x+2:x-18,y-12-n*14,16,5,leaf);
        if (tough<=2) { gfx_rect_fill(n%2?x+8:x-12,y-11-n*14,3,3,BLACK); }
    }
    gfx_rect_fill(x-6,y-high-10,12,14,color);
    gfx_hline(x-24,x+24,y,BROWN);gfx_hline(x-24,x+24,y+1,BROWN);
}

void seed_pips(int x,int y,const struct seed* s) {
    const unsigned int colors[SEEDTRAITS]={ GREEN,GOLD,CYAN };
    int n,i;
    for (n=0;n<SEEDTRAITS;n++) { for (i=0;i<SEEDLOCI*2;i++) { gfx_rect_fill(x+i*9,y+n*12,7,8,i<seed_sum(s,n)?colors[n]:NAVY); } }
}
void seed_text(char* t,const struct seed* s) {
    text_add(t,"Harvest ");text_add_signed(t,seed_yield(s));text_add(t,"  dry years ");text_add_int(t,seed_dry(s));text_add(t,"%  bugs ");text_add_int(t,seed_tough(s));text_add(t,"%");
}

/* six young plants from this year's seeds. The one you pick is what you plant from now on */
void breed_seeds(struct game* g,struct crop* crop,int* ans) {
    struct seed *mine=&barn.seeds[good_for_crop(crop)],young[SEEDLINGS],other;
    const char* ways[3]={ "Back","Your two best rows","Trade with a neighbor first" };
    const char* abouts[3]={ "","Both parents come from your field. You know what you're getting, but do it for years and the plants get tired.","One parent is somebody else's. A bigger mix grows better, and you might get anything." };
    char t[300];
    int n,x,pick;
    t[0]='\0';text_add(t,"Your ");text_add(t,crop->name);text_add(t," now: ");seed_text(t,mine);text_add(t,". You can do this once a year.");
    pick=menu_screen("Pick the seeds",t,ways,abouts,3,ans);*ans=0;
    if (pick==1) { return; }
    other=*mine;
    if (pick==3) { other.side[0]=new_seed_side();other.side[1]=new_seed_side(); }
    for (n=0;n<SEEDLINGS;n++) { young[n]=cross_seeds(mine,&other); }
    gui_basic_utils(g->money,g->year);
    print_text("\nPick the plant you'll save seeds from.\n");
    if (gfx_present()) {
        ui_screen("Pick the best plant",GOLD);
        gfx_draw_raw(UILEFT,UITOP,"Six young plants, all from the same two parents. You plant the seeds of the one you pick.",WHITE);
        gfx_draw_raw(UILEFT,UITOP+16,"Tall is a bigger harvest. Bright green likes dry years. Black spots mean bugs like it.",GRAY);
    }
    for (n=0;n<=SEEDLINGS;n++) {
        const struct seed *s=n==SEEDLINGS?mine:&young[n];
        t[0]='\0';text_add_int(t,n+1);text_add(t,"-");seed_text(t,s);text_add(t,n==SEEDLINGS?" (keep what you have)\n":"\n");print_text(t);
        if (!gfx_present()) { continue; }
        x=UILEFT+n*107;
        gfx_rect_fill(x,UITOP+40,98,250,n==SEEDLINGS?COLRGB(40,30,20):NAVY);gfx_rect(x,UITOP+40,98,250,n==SEEDLINGS?GRAY:WHITE);
        draw_plant(x+49,UITOP+190,s,crop->color);
        seed_pips(x+13,UITOP+204,s);
        t[0]='\0';text_add_signed(t,seed_yield(s));gfx_draw_raw(x+49-4*(int)my_strlen(t),UITOP+250,t,seed_yield(s)>=0?GREEN:RED);
        gfx_draw_raw(x+13,UITOP+268,n==SEEDLINGS?"Yours now":"",GOLD);
        add_hitbox(x,UITOP+40,98,250,n+1);
        copy_string(t,n==SEEDLINGS?"Keep":"Pick");add_button(x,UITOP+300,98,32,t,n+1,0,0);
    }
    if (gfx_present()) {
        gfx_draw_raw(UILEFT,UITOP+350,"Green: yield. Gold: how much of a dry year's damage it gets around. Blue: the same for bugs and blight.",WHITE);
        gfx_draw_raw(UILEFT,UITOP+366,"Every plant has two copies of 12 genes, like you do. Two different copies grow better than two of the same.",GRAY);
    }
    pick=wait_for_pick("Which one? ",SEEDLINGS+1,ans);*ans=0;
    barn.bred=g->year;
    if (pick<=SEEDLINGS) { *mine=young[pick-1]; }
    copy_string(t,"You saved ");text_add(t,crop->name);text_add(t," seeds. ");seed_text(t,mine);town_result(t);
}

/* what the barn's loads go for. Selling a lot at once brings the price down a little */
int barn_worth(struct crop* crop) {
    int good=good_for_crop(crop),loads;
    if (good==NOGOOD) { return 0; }
    loads=barn.loads[good];
    return part_of(part_of(loads,crop->price,100),100-smaller(loads/100*2,30),100);
}

void barn_menu(struct game* g,int* ans) {
    struct crop *c,*list[MAXCROPS];
    int n,count,y,pick,worth,good,crop_y=UITOP+104;
    char t[200];
    town_note[0]='\0';
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Barn & seeds ===\n1-Back\n");
        t[0]='\0';text_add(t,"2-Next harvest, hold back ");text_add_int(t,barn.keep);text_add(t,"%\n");print_text(t);
        if (gfx_present()) {
            ui_screen("Barn & seeds",GOLD);
            gfx_draw_wrapped(UILEFT,UITOP,90,law_on(LAWGRANARY)?"Prices go up and down. Put crops in the town granary and sell them when they're worth more. Nothing rots there.":"Prices go up and down. Put crops in the barn and sell them when they're worth more. Some rots every year, less if you dig a cellar.",WHITE);
            t[0]='\0';text_add(t,"Next harvest, hold back ");text_add_int(t,barn.keep);text_add(t,"%");add_button(UILEFT,UITOP+34,300,32,t,2,0,barn.keep>0);
            gfx_draw_raw(346,UITOP+46,"Click to change it. The rest gets sold right away.",GRAY);
            gfx_draw_raw(UILEFT,crop_y-18,"Crop",GRAY);gfx_draw_raw(140,crop_y-18,"In the barn",GRAY);gfx_draw_raw(400,crop_y-18,"Your seeds: yield, dry, bugs",GRAY);
        }
        for (c=g->crops,count=0;c!=NULL&&count<MAXCROPS;c=c->next_crop) {
            good=good_for_crop(c);
            if (good==NOGOOD) { continue; }
            list[count]=c;y=crop_y+count*42;worth=barn_worth(c);
            t[0]='\0';text_add_tenths(t,barn.loads[good]/10);text_add(t," loads");
            print_int(3+count*2);print_text("-Sell ");print_text(c->name);print_text(" ");print_text(t);print_text(" $");print_int(worth);print_text("   ");
            print_int(4+count*2);print_text("-Breed it\n");
            if (gfx_present()) {
                gfx_draw_raw(UILEFT,y+10,c->name,c->color);gfx_draw_raw(140,y+10,t,barn.loads[good]?WHITE:GRAY);
                if (barn.loads[good]>=10) { copy_string(t,"Sell $");text_add_int(t,worth);add_button(236,y,150,30,t,3+count*2,0,0); }
                seed_pips(400,y,&barn.seeds[good]);
                t[0]='\0';text_add_signed(t,seed_yield(&barn.seeds[good]));gfx_draw_raw(486,y+10,t,seed_yield(&barn.seeds[good])>=0?GREEN:RED);
                if (barn.bred!=g->year) { add_button(540,y,200,30,"Pick better seeds",4+count*2,0,0); }
            }
            count++;
        }
        if (gfx_present()) {
            if (barn.bred==g->year) { gfx_draw_raw(540,crop_y-18,"Seeds picked for this year",GRAY); }
            gfx_draw_raw(UILEFT,502,town_note,CYAN);
            add_button(UILEFT,518,160,32,"Back",1,0,0);add_button(UILEFT+176,518,240,32,"Dig under the barn",3+count*2,0,0);
        }
        print_int(3+count*2);print_text("-Dig under the barn\n");
        town_note[0]='\0';
        pick=wait_for_pick("What do you do? ",3+count*2,ans);
        if (pick==1) { return; }
        if (pick==3+count*2) { dig_menu(g,ans);continue; }
        if (pick==2) { for (n=0;n<KEEPSTEPS&&keep_steps[n]!=barn.keep;n++) { } barn.keep=keep_steps[(n+1)%KEEPSTEPS];continue; }
        c=list[(pick-3)/2];good=good_for_crop(c);
        if (pick%2==0) {
            if (barn.bred==g->year) { town_result("You already picked seeds this year."); } else { breed_seeds(g,c,ans); }
            continue;
        }
        worth=barn_worth(c);
        if (worth<=0) { town_result("There isn't enough of it to sell.");continue; }
        g->money+=worth;town_pay(JOBSHOPKEEPERS,-worth);book_add("Sold from the barn",worth);
        barn.sold[good]+=barn.loads[good];barn.loads[good]=0;
        t[0]='\0';text_add(t,"Sold the ");text_add(t,c->name);text_add(t," in the barn. +$");text_add_int(t,worth);town_result(t);
    }
}

/* ─── land and loans ────────────────────────────────────────────── */

/* what land went for and what the crops on it say it should, the last 70 years. The space in between is hope */
void land_chart(int year) {
    int line[LANDYEARS*2],n,count=keep_between(year-LANDSTART+1,1,70),first=year-count+1-LANDSTART,x;
    unsigned int colors[2];
    for (n=0;n<count;n++) { line[n]=barn.past_land[first+n];line[count+n]=barn.past_worth[first+n]; }
    if (!line[count-1]) { line[count-1]=barn.land;line[2*count-1]=barn.worth; }
    colors[0]=ORANGE;colors[1]=GREEN;
    x=legend_item(GRAPHLEFT-20,GRAPHTOP-15,ORANGE,"What land goes for");x=legend_item(x,GRAPHTOP-15,GREEN,"What crops say it's worth");
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,130,line,2,count,colors,LANDSTART+first,"",40);
}

void land_menu(struct game* g,int* ans) {
    const char* labels[8]={ "Back","","","","","","","" };
    char t[300],a[60],b[60],c[60],lot[60],lots[60],coin[60],coins[60];
    int n,pick,loan,cost,rate,farms,rows=8,y;
    town_note[0]='\0';
    for (;;) {
        farms=count_farms(g->farms);
        loan=part_of(farm_price(g->effects,farms-1)*farms,45,100);cost=insurance_cost(farms);
        rate=long_rate(&g->market->county.bank)+14;
        copy_string(a,barn.debt?"Pay off $":"Mortgage +$");text_add_int(a,barn.debt?barn.debt:loan);
        copy_string(b,barn.insured?"Insured":"Insure the crops $");if (!barn.insured) { text_add_int(b,cost); }
        copy_string(c,"A different insurer");
        copy_string(lot,"Buy a town lot $");text_add_int(lot,lot_price());
        copy_string(lots,"Sell your lots $");text_add_int(lots,barn.lots*lot_price());
        copy_string(coin,"Bury a gold coin $");text_add_int(coin,coin_price());
        copy_string(coins,"Dig up the gold $");text_add_int(coins,barn.coins*coin_price());
        labels[1]=a;labels[2]=b;labels[3]=c;labels[4]=lot;labels[5]=lots;labels[6]=coin;labels[7]=coins;
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Land & loans ===\n");
        for (n=0;n<rows;n++) { print_int(n+1);print_text("-");print_text(labels[n]);print_text("\n"); }
        if (gfx_present()) {
            ui_screen("Land & loans",GOLD);
            for (n=0;n<rows;n++) { add_button(UILEFT,UITOP+n*UIROW,UIBUTTONW,UIBUTTONH,(char*)labels[n],n+1,0,n==2&&barn.insured); }
            land_chart(g->year);
            y=GRAPHTOP+154;
            gfx_draw_raw(330,y,"Only buying to sell it again",WHITE);gfx_rect_fill(560,y,200,9,NAVY);gfx_rect_fill(560,y,barn.crowd*2,9,barn.crowd>=60?RED:barn.crowd>=30?ORANGE:GREEN);y+=16;
            t[0]='\0';text_add(t,"Land is ");text_add_int(t,barn.land);text_add(t,"% of normal, ");text_add(t,barn.land_push>=0?"up ":"down ");text_add_int(t,abs_val(barn.land_push));
            text_add(t," this year. Good crop prices and cheap loans make it worth more. The rest is people hoping, and one year they stop.");
            y=gfx_draw_wrapped(330,y,55,t,WHITE)+8;
            gfx_draw_string(330,y,"Lots and gold",GOLD);y+=14;
            t[0]='\0';text_add(t,"You have ");text_add_int(t,barn.lots);text_add(t,barn.lots==1?" lot":" lots");
            if (barn.lots) { text_add(t," you paid $");text_add_int(t,barn.lot_paid);text_add(t," for"); }
            text_add(t," and ");text_add_int(t,barn.coins);text_add(t,barn.coins==1?" gold coin":" gold coins");if (barn.coins) { text_add(t," you paid $");text_add_int(t,barn.coin_paid);text_add(t," for"); }
            text_add(t,". Lots only sell when a lot of people are buying land. Gold goes for more when a dollar is only paper.");
            y=gfx_draw_wrapped(330,y,55,t,WHITE)+8;
            gfx_draw_string(330,y,"Mortgage",GOLD);y+=14;
            t[0]='\0';
            if (barn.debt) {
                text_add(t,"You owe $");text_add_int(t,barn.debt);text_add(t,". $");text_add_int(t,mortgage_due());text_add(t," a year for ");text_add_int(t,barn.years);
                text_add(t," more years. Miss two in a row and they take a farm.");
            } else {
                text_add(t,"A rich man in town lends you 45% of what your land is worth, for 10 years at ");text_add_tenths(t,rate);
                text_add(t,"%. If the town's prices go up, it gets easier to pay back. If they go down, it gets harder.");
            }
            y=gfx_draw_wrapped(330,y,55,t,WHITE)+8;
            gfx_draw_string(330,y,"Crop insurance",GOLD);y+=14;
            t[0]='\0';text_add(t,insurer_names[barn.insurer]);text_add(t,barn.insured?" has your money until the next harvest. ":" sells it. ");
            text_add(t,"It pays most of what a drought, blight or rough year takes, unless they've left town.");
            gfx_draw_wrapped(330,y,55,t,WHITE);
            gfx_draw_wrapped(UILEFT,502,90,town_note,CYAN);
        }
        town_note[0]='\0';
        pick=wait_for_pick("What do you do? ",rows,ans);
        if (pick==1) { return; }
        if (pick==2&&barn.debt) {
            if (!town_spend(g,barn.debt,JOBRICHFOLKS)) { continue; }
            book_add("Mortgage",-barn.debt);barn.debt=0;barn.years=0;barn.missed=0;
            town_result("You paid off the mortgage. You burned the paper in the stove and cooked an egg on it.");
        } else if (pick==2) {
            if (g->money<0||loan<=0) { town_result("Not while you owe the bank.");continue; }
            g->money+=loan;town_pay(JOBRICHFOLKS,-loan);book_add("Mortgage",loan);
            barn.debt=loan;barn.rate=rate;barn.years=10;barn.missed=0;
            t[0]='\0';text_add(t,"You signed a mortgage. +$");text_add_int(t,loan);text_add(t," now, 10 payments later.");town_result(t);
        } else if (pick==3&&!barn.insured) {
            if (!town_spend(g,cost,JOBRICHFOLKS)) { continue; }
            book_add("Crop insurance",-cost);barn.insured=1;
            copy_string(t,insurer_names[barn.insurer]);text_add(t," shook your hand for a long time. The next harvest is insured.");town_result(t);
        } else if (pick==4) { if (barn.insured) { town_result("They already have your money this year."); } else { barn.insurer=(barn.insurer+1)%INSURERS; } }
        else if (pick==5) {
            cost=lot_price();
            if (!lots_wanted()) { town_result("Nobody's selling lots this year. The man with the map left town.");continue; }
            if (barn.lots>=LOTMAX) { town_result("The clerk ran out of paper with your name on it.");continue; }
            if (!town_spend(g,cost,JOBRICHFOLKS)) { continue; }
            book_add("Town lots",-cost);barn.lots++;barn.lot_paid+=cost;town_result("You own a lot in a town with one street. The street is drawn on.");
        } else if (pick==6) {
            if (!barn.lots) { town_result("You don't have any lots.");continue; }
            if (!lots_wanted()) { town_result("Nobody wants a lot in a town that isn't there. Wait until land gets going again.");continue; }
            cost=barn.lots*lot_price();g->money+=cost;town_pay(JOBRICHFOLKS,-cost);book_add("Town lots sold",cost);
            copy_string(t,"You sold your lots. +$");text_add_int(t,cost);text_add(t,cost>=barn.lot_paid?". More than you paid.":". Less than you paid.");town_result(t);barn.lots=barn.lot_paid=0;
        } else if (pick==7) {
            cost=coin_price();
            if (barn.coins>=COINMAX) { town_result("There's no more room under the floor.");continue; }
            if (!town_spend(g,cost,JOBRICHFOLKS)) { continue; }
            book_add("Gold coins",-cost);barn.coins++;barn.coin_paid+=cost;town_result("You buried a gold coin under the floor. The dog watched.");
        } else if (pick==8) {
            if (!barn.coins) { town_result("There's nothing under the floor but floor.");continue; }
            cost=barn.coins*coin_price();g->money+=cost;town_pay(JOBRICHFOLKS,-cost);book_add("Gold coins sold",cost);
            copy_string(t,"You dug up your gold. +$");text_add_int(t,cost);text_add(t,".");town_result(t);barn.coins=barn.coin_paid=0;
        }
    }
}

#endif
