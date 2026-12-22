#ifndef DEEPSCREEN
#define DEEPSCREEN

/* The woods and the river, and what's under the barn */

/* one animal since 1750, and how close it is to as many as there could be */
void gui_wild(int x,int y,int wide,int high,int kind,int year) {
    int n,count=keep_between(year-WILDFIRST+1,2,WILDYEARS),a,b;
    char t[20];
    for (n=0;n<=4;n++) { t[0]='\0';text_add_int(t,n*25);text_add(t,"%");gfx_draw_raw(x-8-8*(int)my_strlen(t),y+high-n*high/4-4,t,WHITE);gfx_hline(x,x+wide,y+high-n*high/4,COLRGB(40,40,60)); }
    for (n=0;n<count;n++) {
        if ((WILDFIRST+n)%10) { continue; }
        a=x+n*(wide-1)/(count-1);gfx_vline(a,y,y+high,COLRGB(40,40,60));
        if ((WILDFIRST+n)%(count>90?50:25)==0&&a<x+wide-20) { int_to_str(WILDFIRST+n,t);gfx_draw_raw(a,y+high+6,t,WHITE); }
    }
    for (n=1;n<count;n++) {
        a=world.wild.past[kind][n-1];b=world.wild.past[kind][n];
        gfx_line(x+(n-1)*(wide-1)/(count-1),y+high-a*high/1000,x+n*(wide-1)/(count-1),y+high-b*high/1000,wild_table[kind].color);
    }
    gfx_rect(x,y,wide,high,WHITE);
}

void wild_list(char* t,const char* start,int kind,int eaten) {
    int n,count=0;
    for (n=0;n<WILDS;n++) { if (eaten?wild_eats(n,kind):wild_eats(kind,n)) { text_add(t,count++?", ":start);text_add(t,wild_table[n].name); } }
    if (count) { text_add(t,". "); }
}

void wild_menu(struct game* g,int* ans) {
    int n,y,pick,at=WILDDEER,was,part;
    char t[400];
    struct wild *w=&world.wild;
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Woods & river ===\n1-Back\n");
        if (gfx_present()) { ui_screen("Woods & river",GOLD); }
        for (n=0;n<WILDS;n++) {
            y=UITOP+n*26;was=w->past[n][keep_between(g->year-WILDFIRST-5,0,WILDYEARS-1)];
            print_int(n+2);print_text("-");print_text(wild_table[n].name);print_text(" ");print_int(w->now[n]/10);print_text("%\n");
            if (!gfx_present()) { continue; }
            gfx_rect_fill(UILEFT,y,330,23,n==at?COLRGB(40,50,110):NAVY);add_hitbox(UILEFT,y,330,23,n+2);
            gfx_draw_raw(UILEFT+8,y+8,wild_table[n].name,w->gone[n]?GRAY:WHITE);
            if (w->gone[n]) { copy_string(t,"The last one was in ");text_add_int(t,w->gone[n]);gfx_draw_raw(UILEFT+116,y+8,t,GRAY);continue; }
            gfx_rect_fill(UILEFT+116,y+7,120,10,BLACK);gfx_rect_fill(UILEFT+116,y+7,w->now[n]*120/1000,10,wild_table[n].color);
            t[0]='\0';text_add_int(t,w->now[n]/10);text_add(t,"%");gfx_draw_raw(UILEFT+242,y+8,t,w->now[n]>was*5/4?GREEN:w->now[n]<was*4/5?RED:WHITE);
            if (w->rule[n]) { gfx_draw_raw(UILEFT+286,y+8,w->rule[n]==RULEHUNT?"Hunt":"Keep",w->rule[n]==RULEHUNT?ORANGE:CYAN); }
        }
        copy_string(t,wild_table[at].about);text_add(t," ");
        wild_list(t,"Eats: ",at,0);wild_list(t,"Eaten by: ",at,1);
        print_text(t);print_text("\n");
        if (gfx_present()) {
            gfx_draw_string(430,UITOP,wild_table[at].name,wild_table[at].color);
            gfx_draw_raw(430,UITOP+14,"Out of as many as the land could hold",GRAY);
            gui_wild(430,UITOP+32,330,170,at,g->year);
            y=gfx_draw_wrapped(400,UITOP+228,46,t,WHITE)+8;
            if (at>WILDTREES&&!w->gone[at]) {
                add_button(400,y,240,30,(char*)rule_words[w->rule[at]],WILDS+2,0,w->rule[at]!=RULELEAVE);
                gfx_draw_raw(400,y+36,"Click to change it. Every kind you hunt or look after",GRAY);gfx_draw_raw(400,y+48,"takes 1% of the harvest in time.",GRAY);
            }
            copy_string(t,"What they do to your harvest: ");text_add_signed(t,part=wild_harvest());gfx_draw_raw(400,y+72,t,part<0?RED:GREEN);
            gfx_draw_raw(400,y+86,"Bees help. Crows, mice, deer and bugs don't.",GRAY);
            add_button(UILEFT,524,140,30,"Back",1,0,0);
            gfx_draw_raw(190,528,"Green is more than five years ago and red is less.",GRAY);
            gfx_draw_raw(190,542,"Everything here eats something else here.",GRAY);
        }
        print_int(WILDS+2);print_text("-");print_text(rule_words[w->rule[at]]);print_text(" (change)\n");
        pick=wait_for_pick("Which one? ",WILDS+2,ans);
        if (pick==1) { return; }
        if (pick<WILDS+2) { at=pick-2; }
        else if (at>WILDTREES&&!w->gone[at]) { w->rule[at]=(w->rule[at]+1)%3; }
    }
}

/* ─── under the barn ────────────────────────────────────────────── */

void dig_door(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Knock","Open it","Put the granite back" };
    char text[300];
    int pick,i=pick_resident(g->year,0,NOBODY),n;
    town_event(&e,"The door under the farm",MAGENTA);
    pick=show_event(&e,"There's a door. It's under your barn, under the granite, and it has a knob. There's light under it. Somebody on the other side just stopped talking.",options,3,ans);
    if (pick==3) { remember_home("You put it all back. Some nights you can hear them moving chairs.",GRAY);return; }
    world.digs.door=1;text[0]='\0';
    if (pick==1&&i!=NOBODY) {
        bond_add(i,4);feel_add(pick_resident(g->year,0,i),i,20);
        world_story(text,"It was @. They started digging from the other side of town in the spring. You had lunch down there. You're best friends now.",rec_of(i),0,XNOTHING,0);remember_home(text,GREEN);
    } else {
        n=new_thing(rand_range(0,THINGKINDS-2),0,RECYOU,24);world.thing[n].quality=5;world.thing[n].worth=thing_worth(5);
        world_story(text,"It was a very small room with a warm stove, two chairs and nobody in it. % was on the wall. It's yours, you guess.",0,0,XTHING,pack_thing(n));remember_home(text,GOLD);
    }
    deed_add(DEEDDOOR,RECYOU,0,-1);
}

/* you dig one square. t gets what happened */
void dig_square(struct game* g,int r,int c,char* t,int* ans) {
    struct digs *d=&world.digs;
    int kind=dig_kind(r,c),n,pay=0,span;
    const char* what="";
    d->picks-=kind==DIGGRANITE?2:1;d->picks=bigger(d->picks,0);
    dig_set(r,c,kind,DIGOPEN);d->deepest=bigger(d->deepest,r);
    copy_string(t,dig_table[kind].name);text_add(t,". ");text_add(t,dig_table[kind].about);
    switch (kind) {
        case DIGCOAL: { pay=3;what="Coal from under the barn";break; }
        case DIGLEAD: { pay=4;what="Lead from under the barn";break; }
        case DIGSALT: { pay=2;what="Salt from under the barn";life.meat=smaller(life.meat+1,100);break; }
        case DIGSPRING: { dig_set(r,c,DIGGRAVEL,DIGWET);copy_string(t,"Water! It's coming in. A little is a well. A lot is a pond with a barn on it.");break; }
        case DIGBONES: {
            d->found++;pay=rand_range(3,6);what="Sold a very big bone";
            copy_string(t,"A bone as long as a wagon. A professor back east bought it and asked you not to dig with a fork.");
            break;
        }
        case DIGARROWS: { d->found++;life.self.mood=smaller(100,life.self.mood+4);copy_string(t,"An arrowhead, older than anybody's stories. You keep it on the windowsill.");break; }
        case DIGCHEST: {
            d->found++;n=new_thing(rand_range(0,THINGKINDS-2),0,RECYOU,rand_range(8,22));
            copy_string(t,"A box! ");world_story(t,"% was in it. Nobody knows who buried it.",0,0,XTHING,pack_thing(n));deed_add(DEEDDUG,RECYOU,0,pack_thing(n));
            break;
        }
        case DIGCAVE: {
            d->found++;n=rand_range(1,100);
            if (n<=30) {
                n=new_beast(g->year,10);copy_string(t,"A hole, and something in it. ");world_story(t,"% lives down there, and now there's a door.",0,0,XBEAST,pack_beast(n));
            } else if (n<=60) { pay=1;what="Sold a blind fish";copy_string(t,"A cave with a river in it and white fish that can't see you. You sold one to a man who wanted to know where."); }
            else if (n<=80) { life.self.mood=smaller(100,life.self.mood+10);copy_string(t,"A cave full of glass teeth. You stood there with the lamp until it went out."); }
            else { copy_string(t,"A cave. Somebody wrote 'turn around' on the wall. It's in your handwriting."); }
            break;
        }
        case DIGGAS: {
            if (d->bird) { d->bird=0;copy_string(t,"The canary stopped singing, so you ran. You're fine. The canary got a funeral."); }
            else { labor.bonus-=5;life.self.mood=bigger(0,life.self.mood-10);copy_string(t,"Bad air. You woke up in the yard with the dog on you. -5% harvest. A canary would have known."); }
            break;
        }
    }
    if (pay) { pay=bigger(town_dollars(pay),1);g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add(what,pay);text_add(t," +$");text_add_int(t,pay); }
    if (dig_kind(r,c)==DIGDEEPDOOR) { if (!d->door) { dig_door(g,ans); } copy_string(t,"There was a door."); }
    n=dig_flood();if (n) { text_add(t," The water got to ");text_add_int(t,n);text_add(t," more."); }
    /* the roof */
    span=dig_span(r,c);
    if (span>=3&&dig_state(r,c)==DIGOPEN&&rand_range(1,100)<=dig_soft(kind)*(span-2)) {
        d->caved++;
        for (n=c;n>=0&&dig_state(r,n)==DIGOPEN;n--) { dig_set(r,n,r<3?DIGSOIL:DIGGRAVEL,DIGNOTDUG); }
        for (n=c+1;n<DIGCOLS&&dig_state(r,n)==DIGOPEN;n++) { dig_set(r,n,r<3?DIGSOIL:DIGGRAVEL,DIGNOTDUG); }
        d->picks=0;labor.bonus-=3;
        if (rand_range(1,3)==1) { life.self.scar=1; }
        copy_string(t,"It came down. The whole row's full of dirt again, and so are your ears. -3% harvest. Timber would have held it.");
        deed_add(DEEDCAVEIN,RECYOU,0,-1);
    }
}

void gui_dig(int x,int y,int size) {
    int r,c,kind,state,seen,n;
    gfx_rect_fill(x,y-22,DIGCOLS*size,22,COLRGB(120,180,230));
    draw_sprite(SPRBARN,x+DIGDOOR*size-5,y-22,2);
    for (r=0;r<DIGROWS;r++) {
        for (c=0;c<DIGCOLS;c++) {
            int left=x+c*size,top=y+r*size;
            kind=dig_kind(r,c);state=dig_state(r,c);seen=state!=DIGNOTDUG||r==0||dig_next(r,c);
            if (!seen) { gfx_rect_fill(left,top,size,size,COLRGB(24,20,24));continue; }
            if (state==DIGNOTDUG) {
                gfx_rect_fill(left,top,size,size,dig_table[kind].color);
                if (dig_table[kind].dots) { for (n=0;n<5;n++) { gfx_rect_fill(left+3+(n*7+r*3)%(size-6),top+3+(n*5+c*3)%(size-6),3,3,dig_table[kind].dots); } }
                if (can_dig(r,c)) { gfx_rect(left,top,size,size,COLRGB(230,220,190)); }
            } else {
                gfx_rect_fill(left,top,size,size,state==DIGWET?COLRGB(40,90,170):COLRGB(54,42,36));
                if (state==DIGWET) { gfx_hline(left+3,left+9,top+6,COLRGB(120,170,226));gfx_hline(left+11,left+18,top+14,COLRGB(120,170,226)); }
                if (state==DIGWOOD) { gfx_rect_fill(left,top,size,3,COLRGB(150,100,60));gfx_rect_fill(left+2,top,3,size,COLRGB(150,100,60));gfx_rect_fill(left+size-5,top,3,size,COLRGB(150,100,60)); }
            }
        }
    }
    gfx_rect(x,y-22,DIGCOLS*size,DIGROWS*size+22,WHITE);
}

#define DIGPICK 10
void dig_menu(struct game* g,int* ans) {
    struct digs *d=&world.digs;
    char t[400],line[160],money[60],pump[60],bird[60];
    int pick,r,c,n,cost=bigger(1,town_dollars(1)),pumping=bigger(2,town_dollars(3)),size=23,x=UILEFT+20,y=88;
    copy_string(t,"Click a square next to one you dug. What you find depends on how deep it is.");
    for (;;) {
        gui_basic_utils(g->money,g->year);
        copy_string(money,"Timber $");text_add_int(money,cost);copy_string(pump,"Pump $");text_add_int(pump,pumping);copy_string(bird,"Canary $");text_add_int(bird,cost);
        print_text("\n=== Under the barn ===\n1-Back\n2-Dig this season (-4% harvest)\n3-Timber\n4-Pump\n5-Canary\n");
        for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { if (can_dig(r,c)) { print_int(DIGPICK+r*DIGCOLS+c);print_text(" ");print_text(dig_table[dig_kind(r,c)].name);print_text("\n"); } } }
        print_text(t);print_text("\n");
        if (gfx_present()) {
            ui_screen("Under the barn",GOLD);gui_dig(x,y,size);
            for (r=0;r<DIGROWS;r++) {
                for (c=0;c<DIGCOLS;c++) {
                    if (can_dig(r,c)) { add_hitbox(x+c*size,y+r*size,size,size,DIGPICK+r*DIGCOLS+c);add_tip(x+c*size,y+r*size,size,size,dig_table[dig_kind(r,c)].name,dig_table[dig_kind(r,c)].about); }
                }
            }
            gfx_draw_wrapped(UILEFT,464,90,t,CYAN);
            line[0]='\0';text_add(line,"Dig left: ");text_add_int(line,d->picks);text_add(line,"   Cellar: ");text_add_int(line,cellar_size());text_add(line," (barn rots ");text_add_int(line,barn_rot());text_add(line,"%)   Well: ");text_add_int(line,dig_well());text_add(line,d->bird?"   You have a canary":"   No canary");
            gfx_draw_raw(UILEFT,496,line,GOLD);
            add_button(UILEFT,514,90,30,"Back",1,0,0);
            add_button(UILEFT+98,514,240,30,house.evening?"Already went out":"Dig this season -4%",2,0,!house.evening&&!d->picks);
            add_button(UILEFT+346,514,116,30,money,3,0,0);add_button(UILEFT+470,514,116,30,pump,4,0,0);add_button(UILEFT+594,514,130,30,bird,5,0,0);
            gfx_draw_raw(UILEFT,552,"Timber holds up everything you've dug. The pump empties it. A canary finds bad air first.",GRAY);
        }
        pick=wait_for_pick("What do you do? ",DIGPICK+DIGROWS*DIGCOLS-1,ans);
        if (pick==1) { return; }
        if (pick==2) {
            if (g->year>=g->last_year) { copy_string(t,"This was the final harvest. Leave it for the next people.");continue; }
            if (house.evening) { copy_string(t,"You already went out this season. The ground will wait.");continue; }
            house.evening=4;d->picks=keep_between(4+gene_sum(&life.self,GENEMUSCLE)/2+smaller(roster.count,3),3,12);
            copy_string(t,"You brought a lamp, a shovel and a sandwich. Pick a square.");
        } else if (pick==3) {
            for (n=0,r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { n+=dig_state(r,c)==DIGOPEN; } }
            if (!n) { copy_string(t,"There's nothing to hold up.");continue; }
            if (!town_spend(g,cost,JOBLUMBERJACKS)) { copy_string(t,"Not enough cash.");continue; }
            book_add("Mine timber",-cost);
            for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { if (dig_state(r,c)==DIGOPEN) { world.digs.ground[r][c]+=DIGWOOD-DIGOPEN; } } }
            copy_string(t,"All of it has timber now. It creaks, but in a good way.");
        } else if (pick==4) {
            if (!dig_well()) { copy_string(t,"There's no water down there to pump.");continue; }
            if (!town_spend(g,pumping,JOBBLACKSMITHS)) { copy_string(t,"Not enough cash.");continue; }
            book_add("Pumped out the hole",-pumping);
            for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { if (dig_state(r,c)==DIGWET) { dig_set(r,c,DIGCLAY,DIGWOOD); } } }
            copy_string(t,"It's dry, and you packed the wet spots with clay. You found your other boot.");
        } else if (pick==5) {
            if (d->bird) { copy_string(t,"You have one. It doesn't want a friend.");continue; }
            if (!town_spend(g,cost,JOBSHOPKEEPERS)) { copy_string(t,"Not enough cash.");continue; }
            book_add("Canary",-cost);d->bird=1;copy_string(t,"You bought a canary. It sings the same four notes, and that's how you know you're alive.");
        } else if (pick>=DIGPICK) {
            r=(pick-DIGPICK)/DIGCOLS;c=(pick-DIGPICK)%DIGCOLS;
            if (!can_dig(r,c)) { continue; }
            if (d->picks<=0) { copy_string(t,house.evening?"You're done digging for this season.":"Start with \"Dig this season\".");continue; }
            dig_square(g,r,c,t,ans);history_add(CYAN,t);
        }
    }
}

#endif
