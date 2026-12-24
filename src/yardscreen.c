#ifndef YARDSCREEN
#define YARDSCREEN

/* The yard behind the store, who owes who, what people know, and what they call it */

/* a little line of what it cost every year, on its own scale */
void gui_price_line(int x,int y,int wide,int high,const int* past,int count,unsigned int color) {
    int n,most=200,px=0,py=0,ax,ay,step=50;
    char t[20];
    for (n=0;n<count;n++) { most=bigger(most,past[n]); }
    gfx_rect_fill(x,y,wide,high,NAVY);
    for (n=0;n<count;n+=step) { ax=x+n*(wide-1)/bigger(count-1,1);gfx_vline(ax,y,y+high,COLRGB(50,56,110));t[0]='\0';text_add_int(t,WILDFIRST+n);if (ax<x+wide-30) { gfx_draw_raw(ax+2,y+high+4,t,GRAY); } }
    ay=y+high-1-100*(high-2)/most;for (n=x;n<x+wide;n+=6) { gfx_hline(n,n+2,ay,GRAY); }
    for (n=0;n<count;n++) { ax=x+n*(wide-1)/bigger(count-1,1);ay=y+high-1-past[n]*(high-2)/most;if (n) { gfx_line(px,py,ax,ay,color); } px=ax;py=ay; }
    gfx_rect(x,y,wide,high,WHITE);
}

int debt_price(const struct debt* d) { int i=spot_of(d->who);return bigger(1,d->amount*keep_between(88-d->missed*18-(i!=NOBODY&&town.who[i].money<4?14:0)-(world.now>d->due?12:0),20,90)/100); }
#define RINGMOST 18
void owes_menu(struct game* g,int* ans) {
    const int way_x[RINGMOST]={ 0,34,64,87,98,98,87,64,34,0,-34,-64,-87,-98,-98,-87,-64,-34 },way_y[RINGMOST]={ -100,-94,-77,-50,-17,17,50,77,94,100,94,77,50,17,-17,-50,-77,-94 };
    int ring[RINGMOST],count,n,k,a,b,pick,y,at=0,list[DEBTS],shown,cost,x_1,y_1,x_2,y_2,i,sum,skip=0;
    char t[300],label[60];
    for (;;) {
        count=0;shown=0;sum=0;
        for (n=0;n<DEBTS;n++) {
            const struct debt *d=&world.debt[n];
            if (!d->used) { continue; }
            list[shown++]=n;sum+=d->amount;
            for (k=0;k<2;k++) { a=k?d->to:d->who;for (b=0;b<count&&ring[b]!=a;b++) { } if (b==count&&count<RINGMOST) { ring[count++]=a; } }
        }
        at=keep_between(at,0,bigger(shown-1,0));skip=keep_between(skip,bigger(at-14,0),at);
        gui_basic_utils(g->money,g->year);print_text("\n=== Who owes who ===\n1-Back\n");
        if (gfx_ready()) {
            ui_screen("Who owes who",GOLD);gfx_rect_fill(UILEFT,UITOP-4,330,360,COLRGB(30,34,72));
            for (n=0;n<shown;n++) {
                const struct debt *d=&world.debt[list[n]];
                for (a=0;a<count&&ring[a]!=d->who;a++) { } for (b=0;b<count&&ring[b]!=d->to;b++) { }
                if (a==count||b==count) { continue; }
                x_1=UILEFT+165+way_x[a*RINGMOST/count]*120/100;y_1=UITOP+176+way_y[a*RINGMOST/count]*130/100;x_2=UILEFT+165+way_x[b*RINGMOST/count]*120/100;y_2=UITOP+176+way_y[b*RINGMOST/count]*130/100;
                for (k=0;k<=smaller(d->amount/6,3)+(n==at);k++) { gfx_line(x_1+k,y_1,x_2+k,y_2,n==at?WHITE:d->missed>=2?RED:d->missed?ORANGE:COLRGB(110,170,110)); }
                x_1=x_1+(x_2-x_1)*7/10;y_1=y_1+(y_2-y_1)*7/10;gfx_rect_fill(x_1-3,y_1-3,7,7,n==at?WHITE:d->missed>=2?RED:d->missed?ORANGE:COLRGB(110,170,110));
            }
            for (n=0;n<count;n++) {
                x_1=UILEFT+165+way_x[n*RINGMOST/count]*120/100;y_1=UITOP+176+way_y[n*RINGMOST/count]*130/100;i=spot_of(ring[n]);
                gfx_rect_fill(x_1-18,y_1-20,36,40,COLRGB(30,34,72));portrait(x_1-17,y_1-19,2,ring[n]==RECYOU?&life.self:i==NOBODY?&world.rec[ring[n]].person:&town.who[i].person,g->year,1);
                label[0]='\0';add_record(label,ring[n]);t[0]='\0';text_add(t,"Owes $");text_add_int(t,owed_by(ring[n]));text_add(t,", is owed $");text_add_int(t,owed_to(ring[n]));if (i!=NOBODY) { text_add(t,". Has $");text_add_int(t,town.who[i].money); }
                add_tip(x_1-18,y_1-20,36,40,label,t);
            }
            if (!shown) { gfx_draw_wrapped(UILEFT+50,UITOP+150,30,"Nobody owes anybody anything. Somebody will.",WHITE); }
            gfx_draw_raw(UILEFT,UITOP+362,"The square's nearer whoever gets paid. Red missed two.",GRAY);
            t[0]='\0';text_add(t,"$");text_add_int(t,sum);text_add(t," owed in all. ");text_add_int(t,world.failed);text_add(t,world.failed==1?" couldn't pay this year.":" couldn't pay this year.");if (world.panic) { text_add(t," Last panic: ");text_add_int(t,world.panic); }
            gfx_draw_raw(UILEFT,UITOP+380,t,world.failed>=3?RED:WHITE);gfx_draw_raw(UILEFT,UITOP+394,"When one can't pay, the next one might not either.",GRAY);
        }
        for (n=skip;n<shown&&n<skip+14;n++) {
            const struct debt *d=&world.debt[list[n]];
            t[0]='\0';world_story(t,d->who==RECYOU?"You owe # $%":"@ owes # $%",d->who,d->to,XNUMBER,d->amount);print_int(n+4);print_text("-");print_text(t);print_text("\n");
            y=UITOP+(n-skip)*25;if (!gfx_ready()) { continue; }
            if (n==at) { gfx_rect_fill(376,y-3,394,24,COLRGB(40,50,110)); } add_hitbox(376,y-3,394,24,n+4);
            for (k=0;t[k]&&k<48;k++) { } t[k]='\0';gfx_draw_raw(380,y,t,d->to==RECYOU?GOLD:d->who==RECYOU?ORANGE:WHITE);
            t[0]='\0';text_add(t,"For ");text_add(t,owe_whys[d->why]);text_add(t,", by ");text_add_int(t,d->due);if (d->missed) { text_add(t,". Missed ");text_add_int(t,d->missed); }
            gfx_draw_raw(380,y+11,t,d->missed?ORANGE:GRAY);
        }
        label[0]='\0';cost=0;
        if (shown) { struct debt *d=&world.debt[list[at]];if (d->to==RECYOU) { copy_string(label,"Let them off"); } else if (d->who!=RECYOU&&spot_of(d->to)!=NOBODY) { cost=debt_price(d);copy_string(label,"Buy this one $");text_add_int(label,cost); } }
        if (gfx_ready()) { add_button(UILEFT,524,140,30,"Back",1,0,0);if (label[0]) { add_button(UILEFT+156,524,190,30,label,2,0,0); } if (town_note[0]) { gfx_draw_raw(UILEFT,506,town_note,CYAN); } }
        town_note[0]='\0';pick=wait_for_pick("Which one? ",3+DEBTS,ans);
        if (pick==1) { return; }
        if (pick>=4) { if (pick-4<shown) { at=pick-4; } continue; }
        if (pick!=2||!label[0]) { continue; }
        n=list[at];
        if (world.debt[n].to==RECYOU) { i=spot_of(world.debt[n].who);bond_add(i,2);standing_add(3);mem_set(&world.debt[n],0,sizeof(struct debt));town_result("They asked if you were sure, and then ran."); }
        else if (g->money<cost) { town_result("You can't pay for that."); }
        else { g->money-=cost;book_add("Bought a debt",-cost);town.who[spot_of(world.debt[n].to)].money+=cost;world.debt[n].to=RECYOU;town_result("They owe you now. It gets paid a bit every year, if they have it."); }
    }
}

void yard_menu(struct game* g,int* ans) {
    int n,y,pick,at=STUFFFIREWOOD,need,buy,sell,k,first,load;
    char t[300],label[2][60];
    struct yard *yd=&world.yard;
    for (;;) {
        /* a whole wagon if there's one left, or whatever's in the corner */
        load=keep_between(yd->have[at],1,10);buy=bigger(1,town_dollars(stuff_table[at].cost*yd->price[at]*36*load/10000));sell=town_dollars(stuff_table[at].cost*yd->price[at]*24*smaller(yd->yours[at],10)/10000);
        copy_string(label[0],load==10?"Buy a wagon $":"Buy what's left $");text_add_int(label[0],buy);copy_string(label[1],"Sell yours $");text_add_int(label[1],sell);
        gui_basic_utils(g->money,g->year);print_text("\n=== The yard ===\n1-Back\n2-");print_text(label[0]);print_text("\n3-");print_text(label[1]);print_text("\n4-Who owes who\n");
        if (gfx_ready()) {
            ui_screen("The yard",GOLD);gfx_draw_raw(UILEFT+100,UITOP-4,"What people needed",GRAY);gfx_draw_raw(UILEFT+300,UITOP-4,"Price",GRAY);
        }
        for (n=0;n<STUFFS;n++) {
            y=UITOP+12+n*24;need=town_needs(n);first=yd->have[n]+yd->used[n];
            print_int(n+5);print_text("-");print_text(stuff_table[n].name);print_text(" ");print_int(yd->price[n]);print_text("%\n");
            if (!gfx_ready()) { continue; }
            if (n==at) { gfx_rect_fill(UILEFT-4,y-4,376,23,COLRGB(40,50,110)); } add_hitbox(UILEFT-4,y-4,376,23,n+5);
            gfx_rect_fill(UILEFT,y+1,10,10,stuff_table[n].color);gfx_draw_raw(UILEFT+16,y+3,stuff_table[n].name,WHITE);
            gfx_rect_fill(UILEFT+100,y+1,180,11,NAVY);k=smaller(yd->used[n]*90/need,180);gfx_rect_fill(UILEFT+100,y+1,k,11,stuff_table[n].color);
            gfx_rect_fill(UILEFT+100+k,y+4,smaller(yd->have[n]*90/need,180-k),5,stuff_table[n].color);gfx_vline(UILEFT+190,y-1,y+13,WHITE);
            t[0]='\0';text_add_int(t,yd->price[n]);text_add(t,"%");gfx_draw_raw(UILEFT+300,y+3,t,yd->price[n]>=170?RED:yd->price[n]>=125?ORANGE:yd->price[n]<=85?GREEN:WHITE);
            if (yd->yours[n]) { gfx_rect_fill(UILEFT+350,y+1,10,10,GOLD); }
            t[0]='\0';text_add(t,"Had ");text_add_tenths(t,first);text_add(t," wagons, needed ");text_add_tenths(t,need);text_add(t,".");add_tip(UILEFT+96,y-4,190,23,stuff_table[n].name,t);
        }
        if (gfx_ready()) {
            gfx_draw_string(424,UITOP-4,stuff_table[at].name,stuff_table[at].color);y=gfx_draw_wrapped(424,UITOP+14,42,stuff_table[at].from,GRAY)+6;
            t[0]='\0';text_add(t,"Made here ");text_add_tenths(t,yd->made[at]);text_add(t,", came by wagon ");text_add_tenths(t,yd->came[at]);gfx_draw_raw(424,y,t,WHITE);y+=14;
            t[0]='\0';text_add(t,"Used ");text_add_tenths(t,yd->used[at]);text_add(t,", went away ");text_add_tenths(t,yd->went[at]);text_add(t,", left ");text_add_tenths(t,yd->have[at]);gfx_draw_raw(424,y,t,WHITE);y+=14;
            for (n=0,t[0]='\0';n<YARDJOBS;n++) { if (yard_jobs[n].uses==at||yard_jobs[n].uses_2==at) { text_add(t,t[0]?", ":"Turns into: ");text_add(t,stuff_table[yard_jobs[n].makes].name); } } if (at==STUFFGRAIN||at==STUFFBARRELS) { text_add(t,t[0]?", Whiskey":"Turns into: Whiskey"); } gfx_draw_raw(424,y,t[0]?t:"People use it up.",CYAN);y+=22;
            gfx_draw_raw(424,y,"Price since 1750. The dashes are the usual",GRAY);gui_price_line(424,y+14,340,120,yd->past[at],keep_between(world.now-WILDFIRST+1,1,YARDYEARS),stuff_table[at].color);y+=160;
            gfx_draw_string(424,y,"Last winter",GOLD);gfx_rect_fill(540,y+1,200,12,NAVY);gfx_rect_fill(540,y+1,yd->winter*2,12,yd->winter>=70?CYAN:COLRGB(110,140,190));y+=18;
            t[0]='\0';text_add_int(t,yd->hungry);text_add(t,yd->hungry==1?" house ran out of food. ":" houses ran out of food. ");text_add_int(t,yd->cold);text_add(t," people were cold.");gfx_draw_raw(424,y,t,yd->hungry>=4||yd->cold>=9?ORANGE:WHITE);y+=14;
            t[0]='\0';text_add_int(t,yd->wagons);text_add(t," wagons came from other towns");if (yd->robbed) { text_add(t,", ");text_add_int(t,yd->robbed);text_add(t," robbed"); } text_add(t,"."); gfx_draw_raw(424,y,t,WHITE);y+=20;
            t[0]='\0';text_add(t,"Yours: ");text_add_tenths(t,yd->yours[at]);text_add(t," wagons");if (yd->yours[at]) { text_add(t,", you paid $");text_add_int(t,yd->paid[at]); } gfx_draw_raw(424,y,t,yd->yours[at]?GOLD:GRAY);
            gfx_draw_raw(UILEFT,UITOP+400,"Thick is what got used, thin is what's left, and the white line is enough. Gold is yours.",GRAY);
            gfx_draw_raw(UILEFT,UITOP+414,"Hides turn into shoes and grain turns into whiskey, if somebody knows how.",GRAY);
            if (town_note[0]) { gfx_draw_raw(UILEFT,UITOP+434,town_note,CYAN); }
            add_button(UILEFT,524,100,30,"Back",1,0,0);add_button(UILEFT+112,524,190,30,label[0],2,0,0);if (yd->yours[at]) { add_button(UILEFT+314,524,190,30,label[1],3,0,0); } add_button(UILEFT+516,524,180,30,"Who owes who",4,0,0);
        }
        town_note[0]='\0';pick=wait_for_pick("What now? ",STUFFS+4,ans);
        if (pick==1) { return; }
        if (pick>=5) { at=pick-5;continue; }
        if (pick==4) { owes_menu(g,ans);continue; }
        if (pick==2) {
            if (yd->have[at]<1) { town_result("There isn't any left. Try again after the wagons come."); }
            else if (yd->yours[at]>=50) { town_result("Your shed's full. The mice are in charge of it."); }
            else if (g->money<buy) { town_result("You can't pay for that."); }
            else { pay_town(g,buy,"From the yard");yd->have[at]-=load;yd->yours[at]+=load;yd->paid[at]+=buy;yd->price[at]=smaller(yd->price[at]*108/100+1,400);town_result("It's in your shed. The price went up a little when they saw you coming."); }
        }
        if (pick==3&&yd->yours[at]) {
            load=smaller(yd->yours[at],10); g->money+=sell;town_pay(JOBSHOPKEEPERS,-sell);book_add("Sold at the yard",sell);yd->paid[at]-=yd->paid[at]*load/yd->yours[at];yd->yours[at]-=load;yd->have[at]=smaller(yd->have[at]+load,999);yd->price[at]=bigger(yd->price[at]*92/100,25);town_result("Sold. The price went down a little when they saw how much."); }
    }
}

void lingo_menu(struct game* g,int* ans) {
    int n,k,y,list[WORDS],count,best;
    char t[300],name[60];
    gui_basic_utils(g->money,g->year);print_text("\n=== What people say ===\n");
    if (gfx_ready()) { ui_screen("What people say",GOLD);gfx_draw_wrapped(UILEFT,UITOP-4,90,"When somebody does something nobody ever did before, the town names it after them. They don't get a say.",GRAY); }
    for (count=0,n=0;n<WORDS;n++) { if (world.word[n].used) { list[count++]=n; } }
    for (n=0;n<count;n++) { for (best=n,k=n;k<count;k++) { if (world.word[list[k]].known>world.word[list[best]].known) { best=k; } } k=list[n];list[n]=list[best];list[best]=k; }
    for (n=0;n<count;n++) {
        const struct coined *w=&world.word[list[n]];
        if (n>=12) { break; }
        y=UITOP+28+n*37;name[0]='\0';text_add(name,"to ");add_coined(name,list[n]);copy_string(t,saying_of(w->kind)+3);
        print_text(name);print_text(": to ");print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_string(UILEFT,y,name,w->known>=60?GOLD:w->known>=25?WHITE:GRAY);gfx_draw_raw(UILEFT+230,y+3,"To ",WHITE);gfx_draw_raw(UILEFT+254,y+3,t,WHITE);
        t[0]='\0';text_add(t,"After ");add_record(t,w->rec);text_add(t,", ");text_add_int(t,w->year);gfx_draw_raw(UILEFT+230,y+16,t,GRAY);
        gfx_rect_fill(UILEFT+600,y+14,100,8,NAVY);gfx_rect_fill(UILEFT+600,y+14,w->known,8,w->known>=60?GOLD:CYAN);t[0]='\0';text_add_int(t,w->known);text_add(t,"%");gfx_draw_raw(UILEFT+708,y+14,t,GRAY);
    }
    if (gfx_ready()) { if (!count) { gfx_draw_raw(UILEFT,UITOP+40,"Nobody's done anything yet that needed a new word.",WHITE); } add_button(UILEFT,524,140,30,"Back",1,0,0); }
    wait_for_pick("1-Back: ",1,ans);
}

void ideas_menu(struct game* g,int* ans) {
    int n,k,y,pick,at=0,share,test=0,told;
    char t[400],label[60];
    for (;;) {
        test=bigger(1,town_dollars(3));copy_string(label,"Try it out $");text_add_int(label,test);
        gui_basic_utils(g->money,g->year);print_text("\n=== What people know ===\n1-Back\n2-");print_text(label);print_text("\n3-Stand on a barrel and tell everybody\n4-What people say\n");
        if (gfx_ready()) { ui_screen("What people know",GOLD);gfx_draw_raw(UILEFT+190,UITOP-6,"How many do it",GRAY);gfx_draw_raw(UILEFT+318,UITOP-6,"You",GRAY); }
        for (n=0;n<IDEAS;n++) {
            y=UITOP+8+n*21;share=idea_share(n);print_int(n+5);print_text("-");print_text(world.idea[n].year?idea_table[n].name:"?");print_text(" ");print_int(share);print_text("%\n");
            if (!gfx_ready()) { continue; }
            if (n==at) { gfx_rect_fill(UILEFT-4,y-5,364,20,COLRGB(40,50,110)); } add_hitbox(UILEFT-4,y-5,364,20,n+5);
            gfx_draw_raw(UILEFT,y,world.idea[n].year||knows(TOWNYOU,n)?idea_table[n].name:world.idea[n].lost?"Something they forgot":"Nobody's thought of it",world.idea[n].year?WHITE:GRAY);
            gfx_rect_fill(UILEFT+190,y,100,8,NAVY);gfx_rect_fill(UILEFT+190,y,share,8,!world.idea[n].tested?CYAN:world.idea[n].works?GREEN:RED);if (in_a_book(n)) { gfx_rect_fill(UILEFT+296,y-1,8,10,COLRGB(170,70,50));gfx_vline(UILEFT+298,y-1,y+8,WHITE); }
            if (knows(TOWNYOU,n)) { gfx_draw_raw(UILEFT+322,y,"X",GOLD); }
        }
        if (gfx_ready()) {
            const struct idea *d=&world.idea[at];
            y=UITOP;
            if (!d->year&&!knows(TOWNYOU,at)) { gfx_draw_wrapped(420,y,42,d->lost?"The last one who knew died, and nobody wrote it down. Somebody will have to be curious all over again.":"It's out there. Somebody curious has to trip over it.",WHITE); }
            else {
                gfx_draw_string(420,y,idea_table[at].name,GOLD);y=gfx_draw_wrapped(420,y+20,42,idea_table[at].about,WHITE)+8;
                t[0]='\0';if (d->first) { add_record(t,d->first);text_add(t,d->from?" brought it from another town in ":" thought of it in "); } else { text_add(t,"People have done it since "); } if (d->year) { text_add_int(t,d->year);text_add(t,".");y=gfx_draw_wrapped(420,y,42,t,GRAY)+6; }
                if (d->lost) { t[0]='\0';text_add(t,"The town forgot it ");text_add_int(t,d->lost);text_add(t,d->lost==1?" time.":" times.");gfx_draw_raw(420,y,t,ORANGE);y+=18; }
                t[0]='\0';if (d->tested) { text_add(t,"You tried it out in ");text_add_int(t,d->tested);text_add(t,d->works?". It works. ":". It doesn't work. ");text_add(t,idea_table[at].truth); } else { text_add(t,"Nobody's checked if it's true. Everybody's sure."); }
                gfx_draw_wrapped(420,y,42,t,!d->tested?GRAY:d->works?GREEN:ORANGE);
            }
            gfx_draw_string(420,UITOP+190,"On the shelf",GOLD);y=UITOP+210;
            for (n=0,k=0;n<BOOKS&&y<UITOP+410;n++) {
                const struct book *b=&world.book[n];
                if (!b->used) { continue; }
                gfx_rect_fill(420,y,6,20,COLRGB(120+n*31%120,60+n*53%120,60+n*17%120));t[0]='\0';text_add(t,"\"");add_book(t,n);text_add(t,"\"");for (k=0;t[k]&&k<42;k++) { } if (t[k]) { t[k-2]=t[k-1]='.'; } t[k]='\0';gfx_draw_raw(432,y,t,WHITE);k=1;
                t[0]='\0';add_record(t,b->writer);text_add(t,", ");text_add_int(t,b->year);text_add(t,", ");text_add_int(t,b->copies);text_add(t,b->copies==1?" copy":" copies");gfx_draw_raw(432,y+11,t,GRAY);
                if (!b->idea) { t[0]='\0';copied_deed(t,b->deed_kind,b->a,b->b,b->x);add_tip(420,y,340,22,"It's about this",t); } y+=26;
            }
            if (!k) { gfx_draw_raw(420,y,"Nobody's written one yet.",GRAY); }
            gfx_draw_raw(UILEFT,UITOP+430,"Red book: it's written down, so it can't get lost. Not everything everybody knows is true.",GRAY);if (town_note[0]) { gfx_draw_raw(UILEFT,506,town_note,CYAN); }
            add_button(UILEFT,524,100,30,"Back",1,0,0);if (!world.idea[at].tested&&(world.idea[at].year||knows(TOWNYOU,at))) { add_button(UILEFT+112,524,170,30,label,2,0,0); } if ((knows(TOWNYOU,at)||(world.idea[at].tested&&!world.idea[at].works))&&world.your_talk!=g->year) { add_button(UILEFT+294,524,200,30,"Tell everybody",3,0,0); } add_button(UILEFT+506,524,190,30,"What people say",4,0,0);
        }
        town_note[0]='\0';pick=wait_for_pick("What now? ",IDEAS+4,ans);
        if (pick==1) { return; }
        if (pick>=5) { at=pick-5;continue; }
        if (pick==4) { lingo_menu(g,ans);continue; }
        if (pick==2&&!world.idea[at].tested&&(world.idea[at].year||knows(TOWNYOU,at))) {
            if (g->money<test) { town_result("You can't pay for that.");continue; }
            pay_town(g,test,"Trying something out");world.idea[at].tested=g->year;mind_learn(idea_table[at].skill,100);if (world.idea[at].works) { world.your_ideas|=1<<at; } else { world.your_ideas&=~(1<<at); }
            town_result(world.idea[at].works?"It works. You did it twice to be sure, and once for fun.":"It doesn't work. You feel like you owe somebody an onion.");
        }
        if (pick==3&&world.your_talk!=g->year&&(knows(TOWNYOU,at)||(world.idea[at].tested&&!world.idea[at].works))) {
            world.your_talk=g->year;told=0;k=!world.idea[at].tested||world.idea[at].works;
            for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&resident_age(n,g->year)>=10&&knows(n,at)!=k&&rand_range(1,100)<=12+town.standing/4+world.mind.skill[SKILLTALK]*2+town.who[n].bond*8-world.soul[n].nature[NATUREPROUD]/5) { world.soul[n].ideas^=1<<at;told++; } }
            if (k&&!world.idea[at].year&&told) { world.idea[at].year=g->year;world.idea[at].first=RECYOU; }
            mind_learn(SKILLTALK,60);t[0]='\0';text_add_int(t,told);text_add(t,k?" people went home and did it.":" people quit doing it.");text_add(t," You can talk again next year.");town_result(t);
        }
    }
}

#endif
