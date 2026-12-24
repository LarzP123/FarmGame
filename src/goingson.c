#ifndef GOINGSON
#define GOINGSON

/* Everything that's going on in town at once: what they're building, who's robbing it, what's under it and what's in the window */

int card_x,card_y;
#define CARDWIDE 364
void card(int col,int row,int high,const char* name,unsigned int color) { card_x=UILEFT+col*376;card_y=row;gfx_rect_fill(card_x,card_y,CARDWIDE,high,COLRGB(24,28,62));gfx_rect(card_x,card_y,CARDWIDE,high,color);gfx_draw_string(card_x+8,card_y+6,name,color);card_y+=26; }
void card_line(int in,const char* text,unsigned int color) { if (gfx_ready()) { card_y=gfx_draw_wrapped(card_x+8+in,card_y,(CARDWIDE-16-in)/8,text,color)+3; } print_text(text);print_text("\n"); }
void card_bar(const char* name,int share,unsigned int color) { char t[20];gfx_draw_raw(card_x+8,card_y,name,GRAY);gfx_rect_fill(card_x+96,card_y,200,8,NAVY);gfx_rect_fill(card_x+96,card_y,share*2,8,color);t[0]='\0';text_add_int(t,share);text_add(t,"%");gfx_draw_raw(card_x+304,card_y,t,WHITE);card_y+=13; }

/* a cat is six boxes and a dog is seven */
void draw_pet(int x,int y,int s,const struct pet* p) {
    const unsigned int coats[5]={ COLRGB(220,140,60),COLRGB(70,70,80),COLRGB(230,226,216),COLRGB(130,90,60),COLRGB(150,150,160) };
    unsigned int c=coats[p->color];
    if (p->dog) { gfx_rect_fill(x,y+3*s,8*s,4*s,c);gfx_rect_fill(x+7*s,y,4*s,4*s,c);gfx_rect_fill(x+6*s,y+s,s,3*s,tone(c,60));gfx_rect_fill(x+11*s,y+2*s,s,s,BLACK);gfx_rect_fill(x,y+7*s,s,3*s,c);gfx_rect_fill(x+7*s,y+7*s,s,3*s,c);gfx_rect_fill(x-s,y+s,s,3*s,c); }
    else { gfx_rect_fill(x+s,y+4*s,6*s,4*s,c);gfx_rect_fill(x+6*s,y+2*s,4*s,4*s,c);gfx_rect_fill(x+6*s,y+s,s,s,c);gfx_rect_fill(x+9*s,y+s,s,s,c);gfx_rect_fill(x+7*s,y+3*s,s,s,GREEN);gfx_rect_fill(x+9*s,y+3*s,s,s,GREEN);gfx_rect_fill(x+s,y+8*s,s,2*s,c);gfx_rect_fill(x+6*s,y+8*s,s,2*s,c);gfx_rect_fill(x,y+s,s,4*s,c); }
}

/* who do you think it is? The year on everybody's Legends page is the one they gave when they came */
void suspects_menu(struct game* g,int* ans) {
    struct stranger *s=&world.night;
    int list[12],count=0,n,k,i,pick,x,y,best,used[TOWNSPOTS];
    char t[300],name[60];
    for (n=0;n<TOWNSPOTS;n++) { used[n]=0; }
    /* the ones who've been here longest for how old they look */
    for (k=0;k<12;k++) {
        for (best=-1,n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&!used[n]&&resident_age(n,g->year)>=24&&(best<0||(n*7+g->year*3)%11+(rec_of(n)==s->rec?99:0)>(best*7+g->year*3)%11+(rec_of(best)==s->rec?99:0))) { best=n; } }
        if (best<0) { break; } used[best]=1;list[count++]=best;
    }
    /* shuffled the same way all year, so first in line doesn't mean anything */
    for (n=0;n<count;n++) { k=(n*5+g->year)%count;i=list[n];list[n]=list[k];list[k]=i; }
    for (;;) {
        gui_basic_utils(g->money,g->year);print_text("\n=== Who doesn't get older? ===\n1-Back\n");
        if (gfx_ready()) { ui_screen("Who doesn't get older?",MAGENTA);gfx_draw_wrapped(UILEFT,UITOP-4,92,"Somebody here has had the same birthday for a long time. Point at a face to hear what people remember. Click one to say it out loud, in front of everybody. You'd better be right.",WHITE); }
        for (n=0;n<count;n++) {
            i=list[n];x=UILEFT+n%4*186;y=UITOP+34+n/4*142;name[0]='\0';add_record(name,rec_of(i));print_int(n+2);print_text("-");print_text(name);print_text("\n");
            t[0]='\0';text_add(t,"Looks ");text_add_int(t,resident_age(i,g->year));text_add(t,". ");
            for (k=0,best=0;k<TOWNSPOTS;k++) { if (town.who[k].used&&k!=i&&(town.who[k].father==i||town.who[k].mother==i)) { best++; } }
            if (best) { text_add_int(t,best);text_add(t,best==1?" kid in town. ":" kids in town. "); } else { text_add(t,"No kids here. "); }
            k=rec_of(i)==s->rec?s->since:town.who[i].father!=NOBODY||town.who[i].mother!=NOBODY?0:bigger(town.who[i].person.born+20+rec_of(i)%9,1750);
            if (k) { text_add(t,"People say they turned up around ");text_add_int(t,k/5*5);text_add(t,"."); } else { text_add(t,"The doctor remembers them being born."); }
            if (!gfx_ready()) { print_text(t);print_text("\n");continue; }
            gfx_rect(x,y,178,134,GRAY);portrait(x+53,y+4,4,&town.who[i].person,g->year,2);person_strip(x+89,y+98,2,170,&town.who[i].person,"",g->year);name[21]='\0';gfx_draw_raw(x+6,y+120,name,WHITE);add_tip(x,y,178,134,name,t);add_hitbox(x,y,178,134,n+2);
        }
        if (gfx_ready()) { add_button(UILEFT,524,140,30,"Back",1,0,0); }
        pick=wait_for_pick("Who? ",count+1,ans);
        if (pick==1) { return; }
        i=list[pick-2];
        if (rec_of(i)==s->rec) {
            deed_add(DEEDFOUNDOUT,s->rec,0,-1);k=bigger(1,town_dollars(20));g->money+=k;book_add("A very old coin purse",k);standing_add(15);resident_gone(i);night_ends(g->year);
            town_result("You were right. They bowed, said it's been lovely, and left you a purse of old coins.");return;
        }
        bond_add(i,-5);standing_add(-12);world.soul[i].stress=smaller(world.soul[i].stress+25,100);deed_add(DEEDBLAMED,rec_of(i),0,-1);town_result("It wasn't. You said it in church. It got very quiet, and the real one coughed.");return;
    }
}

void goings_menu(struct game* g,int* ans) {
    int n,k,pick,i,cost,share,sell,y,show;
    char t[300],label[3][60];
    for (;;) {
        n=site_going();cost=n<0?0:bigger(1,town_dollars(site_table[world.site[n].used-1].cost/7));share=bigger(2,town_dollars(9));sell=bigger(1,town_dollars(6));
        copy_string(label[0],"Give to the building $");text_add_int(label[0],cost);copy_string(label[1],"Buy into the mine $");text_add_int(label[1],share);copy_string(label[2],"Sell a share $");text_add_int(label[2],sell);
        gui_basic_utils(g->money,g->year);print_text("\n=== What's going on ===\n1-Back\n2-");print_text(label[0]);print_text("\n3-");print_text(label[1]);print_text("\n4-");print_text(label[2]);print_text("\n5-Go after the gang\n6-Take in a stray\n7-Who doesn't get older?\n");
        if (gfx_ready()) { ui_screen("What's going on",GOLD);card(0,UITOP-4,192,"What they're building",CYAN); }
        if (n>=0) {
            const struct worksite *s=&world.site[n];
            t[0]='\0';text_add(t,"A ");text_add(t,site_table[s->used-1].name);if (s->used==SITESTATUE+1&&s->who) { text_add(t," of ");add_record(t,s->who); } text_add(t,", since ");text_add_int(t,s->start);text_add(t,". ");add_record(t,s->boss);text_add(t," runs it.");card_line(0,t,WHITE);
            if (gfx_ready()) { card_bar("Done",s->share,CYAN);card_bar("Money",smaller(s->money*100/site_table[s->used-1].cost,100),GREEN); }
            card_line(0,s->stuck>2?"It's been standing there. Birds live in it.":world.yard.have[STUFFBOARDS]<1&&site_table[s->used-1].boards?"There aren't any boards. See The yard.":site_table[s->used-1].does,s->stuck>2?ORANGE:GRAY);
        } else { card_line(0,"Nothing right now. Somebody proud will want something.",GRAY); }
        if (gfx_ready()) {
            y=card_y;show=0;
            for (k=0;k<WORKSITES;k++) { const struct worksite *s=&world.site[k];if (!s->used||!s->done||show>=5) { continue; } pen_x=card_x+36+show*70;pen_y=UITOP+168;pen_s=1;draw_site(s->used-1,100);t[0]='\0';text_add_int(t,s->done);gfx_draw_raw(pen_x-16,UITOP+174,t,GRAY);add_tip(pen_x-24,UITOP+116,60,68,site_table[s->used-1].name,site_table[s->used-1].does);show++; }
            if (show) { gfx_draw_raw(card_x+8,bigger(y,UITOP+100),"",GRAY); }
            card(1,UITOP-4,192,"The gang",RED);
        }
        if (world.gang.used) {
            struct gang *b=&world.gang;
            t[0]='\0';text_add(t,"They call themselves ");text_add(t,gang_names[b->name]);text_add(t,". Since ");text_add_int(t,b->year);text_add(t,", ");text_add_int(t,b->jobs);text_add(t,b->jobs==1?" job.":" jobs.");card_line(0,t,WHITE);
            if (gfx_ready()) { card_bar("Sheriff",b->heat,b->heat>=50?GREEN:ORANGE); }
            for (k=0,i=0;k<=GANGMOST;k++) {
                int rec=k?b->member[k-1]:b->boss,at=spot_of(rec);
                if (!rec||at==NOBODY) { continue; }
                if (gfx_ready()) { if (b->known>>k&1) { portrait(card_x+8+i*50,card_y,2,&town.who[at].person,g->year,1);t[0]='\0';add_record(t,rec);
                { char marks[TIPTEXT];copy_string(marks,k?"One of them. ":"The boss. ");person_words(marks,&town.who[at].person,"",g->year);add_tip(card_x+8+i*50,card_y,40,40,t,marks); } } else { gfx_rect_fill(card_x+12+i*50,card_y+4,28,32,COLRGB(170,140,90));gfx_rect_fill(card_x+18+i*50,card_y+14,4,5,BLACK);gfx_rect_fill(card_x+29+i*50,card_y+(k%2?17:14),4,5,BLACK);add_tip(card_x+8+i*50,card_y,40,40,"A sack","You don't know who this is. You probably know them."); } } i++;
            }
            card_y+=46;t[0]='\0';if (b->you) { text_add(t,"One of the sacks is yours."); } else { text_add(t,"Look at their boots when they come by."); } card_line(0,t,GRAY);
        } else { card_line(0,world.gang.gone?"Quiet, since the last one. The wagons get here.":"There isn't one. That you know of.",GRAY); }
        if (gfx_ready()) { card(0,UITOP+196,206,"The mine",COLRGB(200,170,120)); }
        if (world.mine.used) {
            struct shaft *m=&world.mine;
            t[0]='\0';add_record(t,m->owner);text_add(t,"'s. ");text_add_int(t,m->crew);text_add(t," people dig ");text_add(t,ore_table[m->ore].name);text_add(t,". ");text_add_int(t,m->deep);text_add(t," rows down since ");text_add_int(t,m->year);text_add(t,".");if (m->ore==ORELEAD) { text_add(t," Some of it gets in the water."); } card_line(0,t,WHITE);
            if (gfx_ready()) { card_bar("Roof",m->timber,m->timber<40?RED:GREEN);card_bar("Water",m->wet,COLRGB(80,140,220));card_bar("Bad air",m->gas,m->gas>=30?RED:GRAY); }
            t[0]='\0';if (m->strike) { text_add(t,"Everybody's sitting on the hill until it gets better."); } else { text_add_int(t,m->hurt);text_add(t," hurt lately. ");text_add(t,m->left>250?"Plenty left.":m->left>90?"The vein's getting thin.":"Nearly gone."); } card_line(0,t,m->strike?ORANGE:GRAY);
            t[0]='\0';text_add(t,"You own ");text_add_int(t,m->yours);text_add(t," of 7 shares");if (m->yours) { text_add(t,". Last year they paid $");text_add_int(t,m->paid); } text_add(t,".");card_line(0,t,m->yours?GOLD:GRAY);
            if (gfx_ready()) { for (k=0;k<30;k++) { gfx_rect_fill(card_x+8+k*11,UITOP+392,11,6,k*3<m->deep?COLRGB(60,44,34):COLRGB(120,90,60)); } }
        } else { card_line(0,world.mine.closed?"There's a hole with boards over it. Nobody's dug in it for a while.":"Nobody's hit anything yet. Somebody will.",GRAY); }
        if (gfx_ready()) { card(1,UITOP+196,206,"Animals, and whoever's at the window",GREEN); }
        t[0]='\0';text_add_int(t,cat_count());text_add(t," cats and ");for (k=0,n=0;n<PETS;n++) { k+=world.pet[n].used&&world.pet[n].dog; } text_add_int(t,k);text_add(t,k==1?" dog live":" dogs live");text_add(t," in town. ");text_add(t,world.wild.now[WILDMICE]>=420?"The mice are winning.":"The mice are careful.");card_line(0,t,WHITE);
        for (n=0,k=0;n<PETS;n++) {
            const struct pet *p=&world.pet[n];
            if (!p->used) { continue; }
            t[0]='\0';text_add_int(t,g->year-p->born);text_add(t," years old. ");if (p->owner) { text_add(t,"Lives with ");if (p->owner==RECYOU) { text_add(t,"you. "); } else { add_record(t,p->owner);text_add(t,". "); } } else { text_add(t,"Doesn't live anywhere. "); } if (!p->dog) { text_add_int(t,p->catches);text_add(t," mice so far. "); } if (p->saved) { text_add(t,"Saved somebody in ");text_add_int(t,p->saved);text_add(t,"."); }
            if (gfx_ready()) { draw_pet(card_x+12+k%12*29,card_y+4+k/12*28,2,p);if (p->owner==RECYOU) { gfx_rect(card_x+8+k%12*29,card_y+k/12*28,28,26,GOLD); } label[0][0]='\0';add_pet(label[0],pack_pet(n));add_tip(card_x+8+k%12*29,card_y+k/12*28,28,26,label[0],t); } k++;
        }
        card_y+=62;
        if (world.night.rec&&world.night.fed>=2) { t[0]='\0';text_add_int(t,world.night.fed);text_add(t," people have woken up pale, with two little holes. Somebody here isn't getting any older.");card_line(0,t,MAGENTA); } else { card_line(0,"Everybody's sleeping fine. Most of them.",GRAY); }
        copy_string(label[0],"Give to the building $");text_add_int(label[0],cost);
        if (gfx_ready()) {
            if (town_note[0]) { gfx_draw_wrapped(UILEFT,UITOP+408,92,town_note,CYAN); }
            add_button(UILEFT,494,80,28,"Back",1,0,0);if (cost) { add_button(UILEFT+90,494,236,28,label[0],2,0,0); }
            if (world.mine.used&&world.mine.yours<7) { add_button(UILEFT+336,494,220,28,label[1],3,0,0); } if (world.mine.used&&world.mine.yours) { add_button(UILEFT+566,494,174,28,label[2],4,0,0); }
            if (world.gang.used) { add_button(UILEFT,528,220,28,world.gang.known?"Tell the sheriff":"Go after the gang",5,0,0); }
            k=world.gang.used?230:0;add_button(UILEFT+k,528,190,28,"Take in a stray",6,0,0);if (world.night.rec&&world.night.fed>=2) { add_button(UILEFT+k+200,528,250,28,"Who doesn't get older?",7,0,0); }
        }
        town_note[0]='\0';pick=wait_for_pick("What now? ",7,ans);
        if (pick==1) { return; }
        if (pick==2&&cost) { n=site_going();if (g->money<cost) { town_result("You can't pay for that."); } else { g->money-=cost;book_add("For the town's building",-cost);world.site[n].money+=site_table[world.site[n].used-1].cost/6;standing_add(3);town_result("They put your name on a brick. It's an inside brick."); } }
        if (pick==3&&world.mine.used&&world.mine.yours<7) { if (g->money<share) { town_result("You can't pay for that."); } else { pay_town(g,share,"A piece of the mine");world.mine.yours++;town_result("You own part of a hole. It pays every year somebody comes up out of it."); } }
        if (pick==4&&world.mine.used&&world.mine.yours) { g->money+=sell;town_pay(JOBSHOPKEEPERS,-sell);book_add("Sold a piece of the mine",sell);world.mine.yours--;town_result("Sold. It's somebody else's hole now."); }
        if (pick==5&&world.gang.used) {
            struct gang *b=&world.gang;
            n=sheriff_spot();
            if (b->known) {
                for (k=0;k<=GANGMOST&&!(b->known>>k&1);k++) { }
                i=k?b->member[k-1]:b->boss;
                if (n==NOBODY) { town_result("There isn't a sheriff. There's a chair."); }
                else if (in_gang(rec_of(n))) { b->known=0;standing_add(-3);town_result("The sheriff wrote it all down, very slowly, and you saw the sack in the drawer."); }
                else { b->known&=~(1<<k);if (rand_range(1,100)<=70) { gang_caught(i,rec_of(n),g->year);standing_add(6);k=bigger(1,town_dollars(5));g->money+=k;book_add("A reward",k);town_result("They got one. There was a reward, and it was in small bills."); if (!b->boss) { gang_ends(g->year); } } else { town_result("They heard you were coming. The house was empty and the stove was warm."); } }
            } else if (world.your_ride==g->year) { town_result("You need a year off from sitting in ditches."); }
            else {
                world.your_ride=g->year;
                if (rand_range(1,100)<=30+world.mind.skill[SKILLSHOOT]*4) { for (k=rand_range(0,GANGMOST);k>0&&!b->member[k-1];k--) { } b->known|=1<<k;t[0]='\0';world_story(t,"You sat in a ditch all night, and it paid off. One of them's @.",k?b->member[k-1]:b->boss,0,XNOTHING,0);town_result(t); }
                else { world.mind.hurt=smaller(world.mind.hurt+15,100);town_result("You sat in the wrong ditch. It was a wet one, too."); }
            }
        }
        if (pick==6) {
            for (k=-1,n=0;n<PETS;n++) { if (world.pet[n].used&&!world.pet[n].owner) { k=n; } }
            if (k<0) { town_result("There aren't any strays. Leave a fish out."); } else { world.pet[k].owner=RECYOU;mind_calm(4);t[0]='\0';world_story(t,"% lives with you now. It looked around first.",0,0,XPET,pack_pet(k));town_result(t); }
        }
        if (pick==7&&world.night.rec&&world.night.fed>=2) { suspects_menu(g,ans); }
    }
}

#endif
