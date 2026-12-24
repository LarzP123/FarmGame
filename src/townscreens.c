#ifndef TOWNSCREENS
#define TOWNSCREENS

#include "familyscreens.c"

/* Everything you can open in town */

/* ═══ the woods and the cellar ══════════════════════════════════════════ */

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

/* "Hunting: Deer, Wolves." */
void wild_doing(char* t,const char* start,int rule) {
    int n,count=0;
    for (n=0;n<WILDS;n++) { if (world.wild.rule[n]==rule) { text_add(t,count++?", ":start);text_add(t,wild_table[n].name); } }
    if (count) { text_add(t,".  "); }
}
/* what hunting this one got you */
void wild_bag(char* t,int kind) {
    int bag=world.wild.bag[kind];
    text_add(t,"Last year you got ");text_add_int(t,bag);text_add(t," of them");
    if (bag&&wild_meat(kind)) { text_add(t,": +");text_add_int(t,bag*wild_meat(kind));text_add(t," meat in the pantry"); }
    text_add(t,".");
}

#define WILDSET (WILDS+2) /* leave them, hunt them and look after them */
const char* wild_now[3]={ "Left alone","Hunting","Protected" };
const char* wild_does[3]={ "You leave them alone. It doesn't cost anything.","You're hunting them. There'll be fewer every year.","You look after them. There'll be more every year." };
void wild_menu(struct game* g,int* ans) {
    int n,y,pick,at=WILDDEER,was,part,rule;
    char t[400];
    const unsigned int colors[3]={ GRAY,ORANGE,CYAN };
    struct wild *w=&world.wild;
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Woods & river ===\n1-Back\n");
        if (gfx_ready()) {
            ui_screen("Woods & river",GOLD);
            gfx_draw_raw(UILEFT+8,UITOP,"Animal",GRAY);gfx_draw_raw(UILEFT+116,UITOP,"How many are left",GRAY);gfx_draw_raw(UILEFT+278,UITOP,"You",GRAY);
        }
        for (n=0;n<WILDS;n++) {
            y=UITOP+12+n*25;was=w->past[n][keep_between(g->year-WILDFIRST-5,0,WILDYEARS-1)];
            print_int(n+2);print_text("-");print_text(wild_table[n].name);print_text(" ");print_int(w->now[n]/10);print_text("%  ");print_text(n>WILDTREES?wild_now[w->rule[n]]:"");print_text("\n");
            if (!gfx_ready()) { continue; }
            gfx_rect_fill(UILEFT,y,362,22,n==at?COLRGB(40,50,110):NAVY);add_hitbox(UILEFT,y,362,22,n+2);
            gfx_draw_raw(UILEFT+8,y+7,wild_table[n].name,w->gone[n]?GRAY:WHITE);
            if (w->gone[n]) { copy_string(t,"The last one was in ");text_add_int(t,w->gone[n]);gfx_draw_raw(UILEFT+116,y+7,t,GRAY);continue; }
            gfx_rect_fill(UILEFT+116,y+6,110,10,BLACK);gfx_rect_fill(UILEFT+116,y+6,w->now[n]*110/1000,10,wild_table[n].color);
            t[0]='\0';text_add_int(t,w->now[n]/10);text_add(t,"%");gfx_draw_raw(UILEFT+234,y+7,t,w->now[n]>was*5/4?GREEN:w->now[n]<was*4/5?RED:WHITE);
            if (n>WILDTREES) { gfx_draw_raw(UILEFT+278,y+7,wild_now[w->rule[n]],colors[w->rule[n]]); }
        }
        copy_string(t,wild_table[at].about);text_add(t," ");
        wild_list(t,"Eats: ",at,0);wild_list(t,"Eaten by: ",at,1);
        print_text(t);print_text("\n");
        rule=w->rule[at];
        if (gfx_ready()) {
            gfx_draw_string(440,UITOP,wild_table[at].name,wild_table[at].color);
            gfx_draw_raw(440,UITOP+14,"Out of as many as the land could hold",GRAY);
            gui_wild(440,UITOP+30,320,130,at,g->year);
            y=gfx_draw_wrapped(406,UITOP+182,45,t,WHITE)+8;
            if (at>WILDTREES&&!w->gone[at]) {
                add_button(406,y,136,30,"Leave alone",WILDSET,0,rule==RULELEAVE);
                add_button(548,y,96,30,"Hunt",WILDSET+1,0,rule==RULEHUNT);
                add_button(650,y,116,30,"Protect",WILDSET+2,0,rule==RULEKEEP);
                gfx_draw_wrapped(406,y+38,45,wild_does[rule],colors[rule]);
                if (rule==RULEHUNT) { t[0]='\0';wild_bag(t,at);gfx_draw_wrapped(406,y+62,45,t,WHITE); }
                y+=92;
            }
            gfx_hline(406,766,y,NAVY);y+=8;
            gfx_draw_raw(406,y,"What you're doing out there",GOLD);
            t[0]='\0';wild_doing(t,"Hunting: ",RULEHUNT);wild_doing(t,"Protecting: ",RULEKEEP);
            if (!t[0]) { copy_string(t,"Nothing. All your time goes to the farm."); }
            else { text_add(t,"That takes time away from the field, so ");text_add_int(t,wild_chores());text_add(t,"% less gets picked this year, 1% for each kind."); }
            y=gfx_draw_wrapped(406,y+14,45,t,wild_chores()?ORANGE:WHITE)+6;
            copy_string(t,"And what the animals do to your crops: ");text_add_signed(t,part=wild_harvest());gfx_draw_raw(406,y,t,part<0?RED:GREEN);
            add_tip(406,y-2,360,14,"Animals and your crops","Bees help. Crows, mice, deer, rabbits and grasshoppers eat them.");
            add_button(UILEFT,524,140,30,"Back",1,0,0);
            gfx_draw_raw(190,528,"Green is more than five years ago and red is less.",GRAY);
            gfx_draw_raw(190,542,"Click an animal, and then say what you want to do about it.",GRAY);
        }
        print_int(WILDSET);print_text("-Leave alone, ");print_int(WILDSET+1);print_text("-Hunt, ");print_int(WILDSET+2);print_text("-Protect. Now: ");print_text(wild_now[rule]);print_text("\n");
        pick=wait_for_pick("Which one? ",WILDSET+2,ans);
        if (pick==1) { return; }
        if (pick<WILDSET) { at=pick-2; }
        else if (at>WILDTREES&&!w->gone[at]) { w->rule[at]=pick-WILDSET; }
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
        print_text("\n=== Under the barn ===\n1-Back\n2-Dig this season (a day off the farm, so 4% less grows)\n3-Timber\n4-Pump\n5-Canary\n");
        for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { if (can_dig(r,c)) { print_int(DIGPICK+r*DIGCOLS+c);print_text(" ");print_text(dig_table[dig_kind(r,c)].name);print_text("\n"); } } }
        print_text(t);print_text("\n");
        if (gfx_ready()) {
            ui_screen("Under the barn",GOLD);gui_dig(x,y,size);
            for (r=0;r<DIGROWS;r++) {
                for (c=0;c<DIGCOLS;c++) {
                    if (can_dig(r,c)) { add_hitbox(x+c*size,y+r*size,size,size,DIGPICK+r*DIGCOLS+c);add_tip(x+c*size,y+r*size,size,size,dig_table[dig_kind(r,c)].name,dig_table[dig_kind(r,c)].about); }
                }
            }
            gfx_draw_wrapped(UILEFT,464,90,t,CYAN);
            line[0]='\0';text_add(line,"Digs left: ");text_add_int(line,d->picks);text_add(line,"   Cellar squares: ");text_add_int(line,cellar_size());text_add(line," (");text_add_int(line,barn_rot());text_add(line,"% of the barn rots)   Well squares: ");text_add_int(line,dig_well());text_add(line,d->bird?"   You have a canary":"   No canary");
            gfx_draw_raw(UILEFT,496,line,GOLD);
            add_button(UILEFT,514,90,30,"Back",1,0,0);
            add_button(UILEFT+98,514,240,30,house.evening?"Already went out":"Dig today, 4% less crops",2,0,!house.evening&&!d->picks);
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

/* ═══ barn, seed and land ═══════════════════════════════════════════════ */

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
    if (gfx_ready()) {
        ui_screen("Pick the best plant",GOLD);
        gfx_draw_raw(UILEFT,UITOP,"Six young plants, all from the same two parents. You plant the seeds of the one you pick.",WHITE);
        gfx_draw_raw(UILEFT,UITOP+16,"Tall is a bigger harvest. Bright green likes dry years. Black spots mean bugs like it.",GRAY);
    }
    for (n=0;n<=SEEDLINGS;n++) {
        const struct seed *s=n==SEEDLINGS?mine:&young[n];
        t[0]='\0';text_add_int(t,n+1);text_add(t,"-");seed_text(t,s);text_add(t,n==SEEDLINGS?" (keep what you have)\n":"\n");print_text(t);
        if (!gfx_ready()) { continue; }
        x=UILEFT+n*107;
        gfx_rect_fill(x,UITOP+40,98,250,n==SEEDLINGS?COLRGB(40,30,20):NAVY);gfx_rect(x,UITOP+40,98,250,n==SEEDLINGS?GRAY:WHITE);
        draw_plant(x+49,UITOP+190,s,crop->color);
        seed_pips(x+13,UITOP+204,s);
        t[0]='\0';text_add_signed(t,seed_yield(s));gfx_draw_raw(x+49-4*(int)my_strlen(t),UITOP+250,t,seed_yield(s)>=0?GREEN:RED);
        gfx_draw_raw(x+13,UITOP+268,n==SEEDLINGS?"Yours now":"",GOLD);
        add_hitbox(x,UITOP+40,98,250,n+1);
        copy_string(t,n==SEEDLINGS?"Keep":"Pick");add_button(x,UITOP+300,98,32,t,n+1,0,0);
    }
    if (gfx_ready()) {
        gfx_draw_raw(UILEFT,UITOP+350,"Green: how much grows. Gold: how little dry years hurt. Blue: how little bugs hurt.",WHITE);
        gfx_draw_wrapped(UILEFT,UITOP+366,90,"Every plant has two copies of 12 genes, like you do. Two different copies grow better than two of the same.",GRAY);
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
        if (gfx_ready()) {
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
            if (gfx_ready()) {
                gfx_draw_raw(UILEFT,y+10,c->name,c->color);gfx_draw_raw(140,y+10,t,barn.loads[good]?WHITE:GRAY);
                if (barn.loads[good]>=10) { copy_string(t,"Sell $");text_add_int(t,worth);add_button(236,y,150,30,t,3+count*2,0,0); }
                seed_pips(400,y,&barn.seeds[good]);
                t[0]='\0';text_add_signed(t,seed_yield(&barn.seeds[good]));gfx_draw_raw(486,y+10,t,seed_yield(&barn.seeds[good])>=0?GREEN:RED);
                if (barn.bred!=g->year) { add_button(540,y,200,30,"Pick better seeds",4+count*2,0,0); }
            }
            count++;
        }
        if (gfx_ready()) {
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
    x=legend_item(GRAPHLEFT-20,GRAPHTOP-15,ORANGE,"Land price");x=legend_item(x,GRAPHTOP-15,GREEN,"Fundamental value (from crops)");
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
        if (gfx_ready()) {
            ui_screen("Land & loans",GOLD);
            for (n=0;n<rows;n++) { add_button(UILEFT,UITOP+n*UIROW,UIBUTTONW,UIBUTTONH,(char*)labels[n],n+1,0,n==2&&barn.insured); }
            land_chart(g->year);
            y=GRAPHTOP+154;
            gfx_draw_raw(330,y,"Speculative buyers",WHITE);gfx_rect_fill(560,y,200,9,NAVY);gfx_rect_fill(560,y,barn.crowd*2,9,barn.crowd>=60?RED:barn.crowd>=30?ORANGE:GREEN);y+=16;
            t[0]='\0';text_add(t,"Land is ");text_add_int(t,barn.land);text_add(t,"% of normal, ");text_add(t,barn.land_push>=0?"up ":"down ");text_add_int(t,abs_val(barn.land_push));
            text_add(t," this year. Good crop prices and cheap loans make it worth more. Anything over the fundamental value is a speculative bubble, and one year it pops.");
            y=gfx_draw_wrapped(330,y,55,t,WHITE)+8;
            gfx_draw_string(330,y,"Lots and gold",GOLD);y+=14;
            t[0]='\0';text_add(t,"You have ");if (barn.lots) { text_add_int(t,barn.lots); } else { text_add(t,"no"); } text_add(t,barn.lots==1?" lot":" lots");
            if (barn.lots) { text_add(t," you paid $");text_add_int(t,barn.lot_paid);text_add(t," for"); }
            text_add(t," and ");if (barn.coins) { text_add_int(t,barn.coins); } else { text_add(t,"no"); } text_add(t,barn.coins==1?" gold coin":" gold coins");if (barn.coins) { text_add(t," you paid $");text_add_int(t,barn.coin_paid);text_add(t," for"); }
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

/* ═══ the sickness map ══════════════════════════════════════════════════ */

/* the sickness page: which houses had it, how it went week by week, and who's safe from what */

void sick_house(int x,int y,int state) {
    const unsigned int walls[4]={ BLACK,COLRGB(200,190,170),ORANGE,RED };
    int n;
    if (!state) { gfx_rect(x+3,y+8,14,10,COLRGB(40,70,40));return; }
    for (n=0;n<8;n++) { gfx_hline(x+10-n,x+10+n,y+n,state==1?BROWN:state==2?BROWN:BLACK); }
    gfx_rect_fill(x+4,y+8,13,10,walls[state]);gfx_rect_fill(x+9,y+12,4,6,BLACK);
}

void sick_menu(struct game* g,int* ans) {
    int n,k,x,y,times,died,safe,need,most=0,most_week=0,weeks=0;
    unsigned int line[1];
    char t[200];
    const struct sick_info *info=&sick_table[sick.kind];
    gui_basic_utils(g->money,g->year);
    print_text("\n=== Sickness ===\n");
    for (n=0;n<SICKWEEKS;n++) { if (sick.weeks[n]>most) { most=sick.weeks[n];most_week=n; } if (sick.weeks[n]) { weeks=n+1; } }
    if (gfx_ready()) {
        ui_screen("Sickness",GOLD);
        t[0]='\0';
        if (sick.year) { text_add(t,info->name);text_add(t,", ");text_add_int(t,sick.year); } else { text_add(t,"Nothing yet"); }
        gfx_draw_raw(UILEFT,UITOP,t,info->color);
        /* the town: four rows of houses, the river on top and your farm at the end of the road */
        gfx_rect_fill(UILEFT,UITOP+14,340,150,COLRGB(24,54,24));
        if (world.land.river) { gfx_rect_fill(UILEFT,UITOP+14,340,12,BLUE); } gfx_rect_fill(UILEFT,UITOP+88,340,5,BROWN);
        for (n=0;n<TOWNSPOTS;n++) { sick_house(UILEFT+8+(n%LOTSWIDE)*26,UITOP+(n/LOTSWIDE<2?32:36)+(n/LOTSWIDE)*30,sick.house[n]); }
        sick_house(UILEFT+308,UITOP+66,sick.home);gfx_draw_raw(UILEFT+302,UITOP+54,"You",GOLD);
        gfx_rect_fill(UILEFT,UITOP+171,8,8,COLRGB(200,190,170));gfx_draw_raw(UILEFT+12,UITOP+171,"Fine",WHITE);
        gfx_rect_fill(UILEFT+60,UITOP+171,8,8,ORANGE);gfx_draw_raw(UILEFT+72,UITOP+171,"Sick",WHITE);
        gfx_rect_fill(UILEFT+120,UITOP+171,8,8,RED);gfx_draw_raw(UILEFT+132,UITOP+171,"Somebody died",WHITE);
        if (world.land.river) { gfx_draw_raw(UILEFT+252,UITOP+171,"River on top",BLUE); }
        /* how it went */
        line[0]=info->color;
        gfx_draw_raw(430,UITOP,"People sick, by week",WHITE);
        small_graph(430,UITOP+14,340,96,sick.weeks,1,SICKWEEKS,line,1,"",0);
        t[0]='\0';
        if (sick.year) {
            text_add(t,"It took ");text_add_int(t,weeks);text_add(t,weeks==1?" week. ":" weeks. ");text_add_int(t,most);text_add(t," had it at once in week ");text_add_int(t,most_week+1);
            text_add(t,". The first ones gave it to ");text_add_tenths(t,sick.spread);text_add(t," people each. ");text_add_int(t,sick.open);text_add(t,"% of the town could catch it when it came.");
        }
        gfx_draw_wrapped(400,UITOP+134,46,t,GRAY);
        y=UITOP+192;
        gfx_draw_raw(UILEFT,y,"Sickness",GOLD);gfx_draw_raw(150,y,"Gives it to",GRAY);gfx_draw_raw(250,y,"Dies",GRAY);gfx_draw_raw(300,y,"Safe now, and enough to stop it",GRAY);gfx_draw_raw(570,y,"You",GRAY);gfx_draw_raw(630,y,"Times",GRAY);gfx_draw_raw(690,y,"Died here",GRAY);
    }
    for (k=0;k<SICKS;k++) {
        info=&sick_table[k];
        for (n=0,times=0,died=0;n<sick.count;n++) { if (sick.log[n].kind==k) { times++;died+=sick.log[n].dead; } }
        safe=info->once?safe_share(k):0;need=safe_enough(k);
        print_text(info->name);print_text(" safe ");print_int(safe);print_text("% needs ");print_int(need);print_text("%\n");
        if (!gfx_ready()) { continue; }
        y=UITOP+206+k*14;
        gfx_draw_raw(UILEFT,y,info->name,info->color);
        t[0]='\0';text_add_tenths(t,info->gives);text_add(t," others");gfx_draw_raw(150,y,t,WHITE);
        t[0]='\0';text_add_tenths(t,info->death);text_add(t,"%");gfx_draw_raw(250,y,t,info->death>=100?RED:WHITE);
        if (info->once) {
            gfx_rect_fill(300,y,200,8,NAVY);gfx_rect_fill(300,y,safe*2,8,safe>=need?GREEN:ORANGE);gfx_rect_fill(300+need*2,y-2,2,12,WHITE);
            t[0]='\0';text_add_int(t,safe);text_add(t,"%");gfx_draw_raw(508,y,t,safe>=need?GREEN:ORANGE);
            gfx_draw_raw(570,y,is_safe(&life.self,k)?"Safe":"No",is_safe(&life.self,k)?GREEN:GRAY);
        } else { gfx_draw_raw(300,y,"You can get it again",GRAY);gfx_draw_raw(570,y,"No",GRAY); }
        t[0]='\0';text_add_int(t,times);gfx_draw_raw(646,y,t,times?WHITE:GRAY);
        t[0]='\0';text_add_int(t,died);gfx_draw_raw(714,y,t,died?ORANGE:GRAY);
    }
    if (gfx_ready()) {
        gfx_draw_raw(UILEFT,UITOP+328,"What came to town",GOLD);
        for (n=0;n<18&&n<sick.count;n++) {
            const struct outbreak *o=&sick.log[sick.count-1-n];
            x=UILEFT+(n/9)*376;y=UITOP+344+(n%9)*12;
            t[0]='\0';text_add_int(t,o->year);gfx_draw_raw(x,y,t,GRAY);
            gfx_draw_raw(x+40,y,sick_table[o->kind].name,sick_table[o->kind].color);
            t[0]='\0';text_add_int(t,o->cases);text_add(t," sick");gfx_draw_raw(x+154,y,t,WHITE);
            t[0]='\0';text_add_int(t,o->dead);text_add(t," died");gfx_draw_raw(x+222,y,t,o->dead?ORANGE:GRAY);
            if (o->home) { t[0]='\0';text_add_int(t,o->home);text_add(t," yours");gfx_draw_raw(x+290,y,t,GOLD); }
        }
        add_button(UILEFT,520,140,32,"Back",1,0,0);
        ui_hint("Past the white line it runs out of people and stops. Kids who never had it bring it back.");
    }
    wait_for_pick("1-Back: ",1,ans);*ans=0;
}

/* ═══ Legends ═══════════════════════════════════════════════════════════ */

/* The legends: everybody who ever lived here, the things and animals with names, who did what and who can't stand who.
Nobody has to look at any of this */

#define LEGENDTABS 12
const char* legend_tabs[LEGENDTABS]={ "Everybody","Things","Animals","Crimes","Talk","Clubs","Opinions","How it is","Churches","Songs","Holidays","Fights" };

const char* nature_word(int i,int n) { return world.soul[i].nature[n]>=70?nature_high[n]:world.soul[i].nature[n]<=30?nature_low[n]:""; }
const char* skill_word(int level) { return level>=18?"Legendary":level>=SKILLMASTER?"Master":level>=10?"Very good":level>=6?"Good":level>=3?"Learning":"Bad at it"; }
const char* feel_word(int n) { return n>=80?"loves":n>=45?"really likes":n>=15?"likes":n>-15?"doesn't mind":n>-45?"doesn't like":n>-80?"can't stand":"hates"; }
const char* stress_word(int n) { return n>=80?"About to throw a chair":n>=60?"Worn thin":n>=40?"Getting by":n>=20?"Doing fine":"Whistles all day"; }

/* a bar with its name in front. Returns the next line down */
int soul_bar(int x,int y,const char* name,int value,int most,unsigned int color) {
    gfx_draw_raw(x,y,name,WHITE);
    gfx_rect_fill(x+92,y,102,8,NAVY);gfx_rect_fill(x+93,y+1,value*100/most,6,color);
    return y+13;
}

/* one line of somebody's life or the town's, with the year in front */
int deed_line(int x,int y,int wide,const struct deed* d) {
    char t[300];
    t[0]='\0';text_add_int(t,d->year);
    print_text(t);print_text(" ");
    if (gfx_ready()) { gfx_draw_raw(x,y,t,GRAY); }
    t[0]='\0';deed_text(t,d);print_text(t);print_text("\n");
    return gfx_ready()?gfx_draw_wrapped(x+42,y,wide,t,deed_table[d->kind].color)+4:y;
}

/* what goes on inside somebody */
void soul_page(struct game* g,int i,int* ans) {
    const struct soul *s=&world.soul[i];
    char t[300],name[60];
    int n,k,y,yy,best,used[TOWNSPOTS];
    name[0]='\0';add_resident(name,i);
    gui_basic_utils(g->money,g->year);
    print_text("\n=== ");print_text(name);print_text(" ===\n");
    if (gfx_ready()) { ui_screen(name,GOLD);portrait(UILEFT,UITOP,4,&town.who[i].person,g->year,town.who[i].bond);person_row(560,UITOP+75,2,208,&town.who[i].person,"",g->year); }
    copy_string(t,stress_word(s->stress));
    if (s->jail) { text_add(t,". In jail until ");text_add_int(t,s->jail); }
    print_text(t);print_text("\n");
    if (gfx_ready()) {
        gfx_draw_raw(UILEFT+80,UITOP+2,t,s->stress>=60?RED:s->stress>=40?YELLOW:GREEN);
        soul_bar(UILEFT+80,UITOP+18,"Stress",s->stress,100,s->stress>=60?RED:ORANGE);
        t[0]='\0';text_add(t,"Loves ");text_add(t,thing_name(s->likes));text_add(t,". Won't touch ");text_add(t,thing_name(s->hates));text_add(t,".");
        gfx_draw_raw(UILEFT+80,UITOP+34,t,WHITE);
        t[0]='\0';text_add(t,s->wish_year?"Got to ":"Wants to ");text_add(t,wish_names[s->wish]);if (s->wish_year) { text_add(t," in ");text_add_int(t,s->wish_year); } text_add(t,".");
        if (my_strlen(t)>47) { t[45]=t[46]='.';t[47]='\0'; } gfx_draw_raw(UILEFT+80,UITOP+48,t,s->wish_year?GREEN:CYAN);
        if (s->faith) { t[0]='\0';add_sect(t,s->faith-1);text_add(t,".");gfx_draw_raw(UILEFT+80,UITOP+75,t,GOLD); }
        if (s->club) { copy_string(t,world.club[s->club-1].leader==s->rec?"Runs the ":"In the ");text_add(t,club_names[world.club[s->club-1].name]);text_add(t,".");gfx_draw_raw(UILEFT+80,UITOP+62,t,GOLD); }
    }
    /* what they're like */
    y=156;
    if (gfx_ready()) { gfx_draw_string(UILEFT,y,"What they're like",GOLD); }
    for (n=0,y+=15;n<NATURES;n++) {
        print_text(nature_names[n]);print_text(" ");print_int(s->nature[n]);print_text("  ");print_text(nature_word(i,n));print_text("\n");
        if (gfx_ready()) { yy=y;y=soul_bar(UILEFT,y,nature_names[n],s->nature[n],100,s->nature[n]>=70?GREEN:s->nature[n]<=30?RED:GRAY);gfx_draw_raw(UILEFT+202,yy,nature_word(i,n),GRAY); }
    }
    y+=6;
    if (gfx_ready()) { gfx_draw_string(UILEFT,y,"What they need",GOLD); }
    for (n=0,y+=15;n<NEEDS;n++) {
        print_text(need_names[n]);print_text(" ");print_int(s->need[n]);print_text("\n");
        if (gfx_ready()) { y=soul_bar(UILEFT,y,need_names[n],s->need[n],100,s->need[n]<25?RED:s->need[n]<50?YELLOW:GREEN); }
    }
    y+=6;
    if (gfx_ready()) { gfx_draw_string(UILEFT,y,"On their mind",GOLD);y+=15; }
    for (n=0;n<MEMORIES;n++) {
        if (abs_val(s->weight[n])<6) { continue; }
        t[0]='\0';world_story(t,memory_text[s->memory[n]],s->about[n],0,XNOTHING,0);print_text(t);print_text("\n");
        if (gfx_ready()&&y<510) { yy=y;y=gfx_draw_wrapped(UILEFT+42,y,43,t,s->weight[n]>0?GREEN:ORANGE)+3;t[0]='\0';text_add_int(t,s->when[n]);gfx_draw_raw(UILEFT,yy,t,GRAY); }
    }
    for (n=0;n<WOUNDS;n++) {
        if (!s->wound[n]) { continue; }
        copy_string(t,"Has ");text_add(t,wound_names[s->wound[n]]);text_add(t,".");print_text(t);print_text("\n");
        if (gfx_ready()&&y<510) { gfx_draw_raw(UILEFT+42,y,t,RED);y+=13; }
    }
    /* what they're good at, and who they like */
    y=UITOP;
    if (gfx_ready()) { gfx_draw_string(494,y,"What they're good at",GOLD);y+=15; }
    for (n=0;n<SKILLS;n++) {
        print_text(skill_names[n]);print_text(" ");print_text(skill_word(s->skill[n]));print_text("\n");
        if (gfx_ready()) { yy=y;y=soul_bar(494,y,skill_names[n],s->skill[n],SKILLMOST,s->skill[n]>=SKILLMASTER?GOLD:CYAN);gfx_draw_raw(696,yy,skill_word(s->skill[n]),GRAY); }
    }
    for (n=0;n<TOWNSPOTS;n++) { used[n]=!town.who[n].used||n==i||!world.feel[i][n]; }
    y+=6;
    if (gfx_ready()) { gfx_draw_string(494,y,"What they think of people",GOLD);y+=15; }
    for (k=0;k<8;k++) {
        for (best=-1,n=0;n<TOWNSPOTS;n++) { if (!used[n]&&(best<0||(k<4?world.feel[i][n]>world.feel[i][best]:world.feel[i][n]<world.feel[i][best]))) { best=n; } }
        if (best<0) { break; }
        used[best]=1;copy_string(t,feel_word(world.feel[i][best]));t[0]=(char)(t[0]-32);text_add(t," ");add_resident(t,best);
        print_text(t);print_text("\n");
        if (gfx_ready()) { gfx_draw_raw(494,y,t,world.feel[i][best]>=15?GREEN:world.feel[i][best]<=-15?RED:GRAY);y+=13; }
    }
    y+=6;
    if (gfx_ready()) { gfx_draw_string(494,y,"What they did",GOLD);y+=15; }
    for (n=world.deeds-1,k=0;n>=bigger(world.deeds-DEEDS,0)&&k<6&&y<490;n--) {
        const struct deed *d=deed_at(n);
        if (d==NULL||(d->a!=s->rec&&d->b!=s->rec)||(deed_table[d->kind].loud==0&&d->kind!=DEEDWED&&d->kind!=DEEDJOINED)) { continue; }
        y=deed_line(494,y,29,d);k++;
    }
    if (gfx_ready()) { add_button(UILEFT,524,140,30,"Back",1,0,0); }
    wait_for_pick("1-Back: ",1,ans);
}

/* somebody's whole life, even if it's over */
void record_page(struct game* g,int rec,int* ans) {
    const struct record *r=&world.rec[rec];
    char t[400],name[60];
    int n,y,kids=0,page=0,pick,shown,skip,year;
    name[0]='\0';add_record(name,rec);
    if (spot_of(rec)!=NOBODY) { soul_page(g,spot_of(rec),ans);return; }
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== ");print_text(name);print_text(" ===\n");
        year=smaller(r->person.born+38,bigger(r->gone,r->person.born+1));
        if (gfx_ready()) { ui_screen(name,GOLD);portrait(UILEFT,UITOP,5,&r->person,year,2);person_row(UILEFT,UITOP+100,2,220,&r->person,"",year); }
        t[0]='\0';text_add_int(t,r->person.born);text_add(t," to ");
        if (r->fate==FATEDEAD) { text_add_int(t,r->gone); } else { text_add(t,"nobody knows. ");text_add(t,r->fate==FATEPRISON?"Went to the state prison in ":"Left town in ");text_add_int(t,r->gone); }
        text_add(t,". ");text_add(t,family_words[r->person.origin]);text_add(t," family. ");
        if (r->gone-r->person.born>=16) { text_add(t,r->job==WORKHOME&&!r->person.female?"Odd jobs":work_table[r->job].name);text_add(t,". ");if (r->skill%100>=3) { text_add(t,"Best at ");text_add(t,skill_names[r->skill/100%SKILLS]);text_add(t,": ");text_add(t,skill_word(r->skill%100));text_add(t,". "); } }
        if (r->from) { text_add(t,"Came from ");text_add(t,near_name(r->from-1));text_add(t,". "); }
        if (r->went) { text_add(t,"Went to ");text_add(t,near_name(r->went-1));text_add(t,". "); }
        if (r->father&&r->mother) { world_story(t,"Child of @ and #. ",r->father,r->mother,XNOTHING,0); }
        else if (r->father||r->mother) { world_story(t,"Child of @. ",r->father?r->father:r->mother,0,XNOTHING,0); }
        if (r->spouse) { world_story(t,"Married @. ",r->spouse,0,XNOTHING,0); }
        for (n=0;n<RECORDS&&kids<10;n++) { if (world.rec[n].used&&(world.rec[n].father==rec||world.rec[n].mother==rec)) { text_add(t,kids++?", ":"Kids: ");text_add(t,person_first(&world.rec[n].person,world.rec[n].name)); } }
        if (kids) { text_add(t,"."); }
        kids=0;print_text(t);print_text("\n");
        y=186;
        if (gfx_ready()) { gfx_draw_wrapped(UILEFT+104,UITOP+2,78,t,WHITE);gfx_draw_string(UILEFT,y,"What people still tell",GOLD);y+=18; }
        for (n=bigger(world.deeds-DEEDS,0),shown=0,skip=page*14;n<world.deeds&&shown<14&&y<490;n++) {
            const struct deed *d=deed_at(n);
            if (d->a!=rec&&d->b!=rec) { continue; }
            if (skip>0) { skip--;continue; }
            y=deed_line(UILEFT,y,86,d);shown++;
        }
        if (!shown&&gfx_ready()) { gfx_draw_raw(UILEFT,y,page?"That's all of it.":"Nothing. They kept to themselves.",GRAY); }
        if (gfx_ready()) { add_button(UILEFT,524,140,30,"Back",1,0,0);if (page||shown==14) { add_button(UILEFT+156,524,140,30,shown==14?"More":"Start over",2,0,0); } }
        pick=wait_for_pick("1-Back, 2-More: ",2,ans);
        if (pick==1) { return; }
        page=shown==14?page+1:0;
    }
}

int legend_everybody(int page,int* list) {
    int n,k,at=0,count=0,x,y,born=9999,last=RECORDS,best;
    char t[120];
    for (n=RECYOU+1;n<RECORDS;n++) { count+=world.rec[n].used; }
    /* the youngest first */
    for (at=0;at<count&&at<page*36+36;at++) {
        const struct record *r;
        for (best=0,k=RECYOU+1;k<RECORDS;k++) {
            int b=world.rec[k].person.born;
            if (!world.rec[k].used||b>born||(b==born&&k>=last)) { continue; }
            if (!best||b>world.rec[best].person.born||(b==world.rec[best].person.born&&k>best)) { best=k; }
        }
        if (!best) { break; }
        n=best;r=&world.rec[n];born=r->person.born;last=n;
        if (at<page*36) { continue; }
        x=UILEFT+(at-page*36)%3*248;y=112+(at-page*36)/3*32;list[at-page*36]=n;
        t[0]='\0';add_record(t,n);
        print_int(at-page*36+16);print_text("-");print_text(t);print_text("\n");
        if (gfx_ready()) {
            gfx_rect_fill(x,y,244,29,NAVY);portrait(x+4,y+4,1,&r->person,smaller(r->person.born+38,r->fate==FATEHERE?world.now:r->gone),2);
            gfx_draw_raw(x+28,y+4,t,r->fate==FATEHERE?WHITE:GRAY);
            t[0]='\0';text_add_int(t,r->person.born);text_add(t,"-");if (r->fate!=FATEHERE) { text_add_int(t,r->gone);text_add(t,r->fate==FATEDEAD?"":r->fate==FATEPRISON?" prison":" left"); }
            gfx_draw_raw(x+28,y+16,t,GRAY);person_row(x+164,y+16,1,78,&r->person,"",smaller(r->person.born+38,r->fate==FATEHERE?world.now:r->gone));add_hitbox(x,y,244,29,at-page*36+16);
        }
    }
    at-=page*36;
    if (gfx_ready()) { copy_string(t,"");text_add_int(t,count);text_add(t," people since the wagons stopped. The gray ones are gone.");gfx_draw_raw(UILEFT,500,t,GRAY); }
    return bigger(at,0);
}

void legend_things(int page) {
    int n,at=0,y=112;
    char t[500];
    for (n=0;n<RELICS;n++) {
        const struct thing *h=&world.thing[n];
        if (!h->used||at++<page*7||y>470) { continue; }
        t[0]='\0';add_thing(t,n);text_add(t,". ");text_add(t,quality_names[h->quality]);text_add(t,". ");
        print_text(t);print_text("\n");
        if (gfx_ready()) { gfx_draw_raw(UILEFT,y,t,h->owner==RECYOU?GREEN:h->quality>=4?GOLD:WHITE); }
        t[0]='\0';world_story(t,h->kind==THINGRUG?"@ got it in ":"@ made it in ",h->maker,0,XNOTHING,0);text_add_int(t,h->year);text_add(t,h->owner==RECYOU?". It's yours":h->owner?". It belongs to ":". It's lost");if (h->owner&&h->owner!=RECYOU) { add_record(t,h->owner); } text_add(t,". ");
        if (deed_at(h->shows)!=NULL) { text_add(t,"It has a picture on it: ");deed_text(t,deed_at(h->shows)); }
        if (gfx_ready()) { y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,GRAY)+7; }
    }
    if (!at) { say("Nobody made anything worth a name yet.\n");if (gfx_ready()) { gfx_draw_raw(UILEFT,y,"Nobody made anything worth a name yet.",GRAY); } }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,500,"Green is yours. Each shovel you own is +1% harvest, up to 3. A rifle helps with animals.",GRAY); }
}
void legend_beasts() {
    int n,y=112,at=0;
    char t[400];
    for (n=0;n<BEASTS;n++) {
        const struct beast *b=&world.beast[n];
        if (!b->used) { continue; }
        at++;t[0]='\0';add_beast(t,n);print_text(t);print_text("\n");
        if (gfx_ready()) { gfx_draw_raw(UILEFT,y,t,b->gone?GRAY:RED); }
        t[0]='\0';text_add(t,b->gone?"Lived at ":"Lives at ");text_add(t,lair_names[b->lair]);text_add(t,". Came in ");text_add_int(t,b->came);text_add(t,". Farms raided: ");text_add_int(t,b->raids);
        if (b->kills) { text_add(t,". People killed: ");text_add_int(t,b->kills); }
        text_add(t,". ");
        if (b->gone) { if (b->killer) { add_record(t,b->killer);text_add(t," got it in "); } else { text_add(t,"Nobody has seen it since "); } text_add_int(t,b->gone);text_add(t,"."); }
        if (gfx_ready()) { y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,WHITE)+7; }
    }
    if (!at&&gfx_ready()) { gfx_draw_raw(UILEFT,y,"It's been quiet.",GRAY); }
}
void legend_crimes(int page) {
    int n,k,y=112,at=0,year;
    char t[400];
    for (year=world.now;year>world.now-120&&y<470;year--) {
        for (n=0;n<CRIMES;n++) {
            const struct crime *c=&world.crime[n];
            if (!c->used||c->year!=year||at++<page*8||y>=470) { continue; }
            t[0]='\0';text_add_int(t,c->year);text_add(t," ");text_add(t,crime_names[c->kind]);print_text(t);
            if (gfx_ready()) { gfx_draw_raw(UILEFT,y,t,c->kind==4?RED:ORANGE); }
            copy_string(t,"Happened to ");add_record(t,c->victim);text_add(t,". ");text_add(t,crime_states[c->state]);
            /* the page only knows what the town knows */
            if (c->suspect&&c->state!=CRIMETOLD) { text_add(t,": ");add_record(t,c->suspect); }
            if (c->state==CRIMETOLD) { text_add(t,": ");add_record(t,c->who);if (c->suspect&&c->suspect!=c->who) { text_add(t,". ");add_record(t,c->suspect);text_add(t," got blamed for it first"); } }
            text_add(t,".");print_text("  ");print_text(t);print_text("\n");
            if (gfx_ready()) { y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,WHITE)+6; }
        }
    }
    for (k=0,n=0;n<TOWNSPOTS;n++) { k+=town.who[n].used&&world.soul[n].jail>world.now; }
    if (!at&&gfx_ready()) { gfx_draw_raw(UILEFT,y,"Nobody did anything. That anybody knows of.",GRAY); }
    if (gfx_ready()) { t[0]='\0';text_add_int(t,k);text_add(t," in jail now. What the jury says and what happened aren't always the same.");gfx_draw_raw(UILEFT,500,t,GRAY); }
}
void legend_talk() {
    int n,y=112,at=0;
    char t[300];
    for (n=0;n<RUMORS;n++) {
        const struct rumor *r=&world.rumor[n];
        if (!r->used) { continue; }
        at++;t[0]='\0';world_story(t,"@ %.",r->about,0,XRUMOR,r->kind);print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,rumor_bite[r->kind]<0?ORANGE:GREEN);
        gfx_rect_fill(520,y,200,8,NAVY);gfx_rect_fill(520,y,rumor_count(r)*200/bigger(town_count(),1),8,YELLOW);
        t[0]='\0';text_add_int(t,rumor_count(r));gfx_draw_raw(728,y,t,WHITE);y+=22;
    }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,500,at?"The bar is how many people heard it. Some of it's even true.":"Nobody's talking.",GRAY); }
}
void legend_clubs() {
    int n,i,x,y=112,at=0;
    char t[300];
    for (n=0;n<CLUBS;n++) {
        const struct club *c=&world.club[n];
        if (!c->used) { continue; }
        at++;copy_string(t,club_names[c->name]);text_add(t,"  ");text_add_int(t,c->year);text_add(t,"-");if (c->gone) { text_add_int(t,c->gone); }
        print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,c->gone?GRAY:world.your_club==n+1?GREEN:GOLD);
        t[0]='\0';world_story(t,c->gone?"Started by @.":"Started by @. # runs it.",c->founder,c->leader,XNOTHING,0);if (c->after) { text_add(t," They split off over a chair."); }
        gfx_draw_raw(UILEFT+20,y+13,t,WHITE);
        for (i=0,x=UILEFT+20;i<TOWNSPOTS&&x<750;i++) {
            if (!town.who[i].used||world.soul[i].club!=n+1) { continue; }
            portrait(x,y+25,1,&town.who[i].person,world.now,2);t[0]='\0';add_resident(t,i);
                { char marks[TIPTEXT];marks[0]='\0';person_words(marks,&town.who[i].person,"",world.now);add_tip(x,y+25,17,19,t,marks); }
                x+=20;
        }
        y+=50;if (y>450) { break; }
    }
    if (!at&&gfx_ready()) { gfx_draw_raw(UILEFT,y,"No clubs. People eat supper at home.",GRAY); }
}
/* one square for what every person thinks of every other one */
void legend_web() {
    int a,b,n,count=0,list[TOWNSPOTS],size;
    char t[160],name[60];
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { list[count++]=n; } }
    if (!gfx_ready()||!count) { print_text("A picture of who likes who.\n");return; }
    size=390/count;
    for (a=0;a<count;a++) {
        for (b=0;b<count;b++) {
            n=world.feel[list[a]][list[b]];
            gfx_rect_fill(UILEFT+b*size,112+a*size,size-1,size-1,a==b?BLACK:n>=80?COLRGB(80,230,110):n>=45?COLRGB(50,160,80):n>=15?COLRGB(36,90,56):n>-15?COLRGB(40,40,60):n>-45?COLRGB(110,50,40):n>-80?COLRGB(180,50,40):COLRGB(250,60,50));
        }
        name[0]='\0';add_resident(name,list[a]);
        /* the tips go by rows of 4 squares, because there's only so many */
        for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&world.feel[list[a]][n]<=-80) { break; } }
        copy_string(t,"What the town thinks of them: ");n=town_opinion(list[a]);text_add_int(t,n);text_add(t,", from -100 to 100. ");text_add(t,stress_word(world.soul[list[a]].stress));text_add(t,".");
        add_tip(UILEFT,112+a*size,count*size,size,name,t);
    }
    n=UILEFT+count*size+20;
    gfx_draw_wrapped(n,112,38,"Every row is one person, and every square is what they think of somebody. Green is good and red is bad. Point at a row to see whose it is.",WHITE);
    for (a=0;a<5;a++) {
        const unsigned int colors[5]={ COLRGB(80,230,110),COLRGB(36,90,56),COLRGB(40,40,60),COLRGB(110,50,40),COLRGB(250,60,50) };
        const int feels[5]={ 90,20,0,-20,-90 };
        gfx_rect_fill(n,190+a*16,10,10,colors[a]);copy_string(t,feel_word(feels[a]));t[0]=(char)(t[0]-32);gfx_draw_raw(n+18,191+a*16,t,WHITE);
    }
}
void legend_now() {
    int n,k,sum,count,y=112;
    char t[200];
    if (!gfx_ready()) { print_text("How the town is doing.\n");return; }
    gfx_draw_string(UILEFT,y,"What the town needs, on average",GOLD);
    for (n=0,y+=18;n<NEEDS;n++) { for (sum=0,count=0,k=0;k<TOWNSPOTS;k++) { if (town.who[k].used&&resident_age(k,world.now)>=6) { sum+=world.soul[k].need[n];count++; } } sum/=bigger(count,1);y=soul_bar(UILEFT,y,need_names[n],sum,100,sum<35?RED:sum<55?YELLOW:GREEN); }
    y+=10;gfx_draw_string(UILEFT,y,"What people are like, on average",GOLD);
    for (n=0,y+=18;n<NATURES;n++) { for (sum=0,count=0,k=0;k<TOWNSPOTS;k++) { if (town.who[k].used) { sum+=world.soul[k].nature[n];count++; } } sum/=bigger(count,1);y=soul_bar(UILEFT,y,nature_names[n],sum,100,CYAN); }
    y=112;gfx_draw_string(390,y,"The best in town",GOLD);
    for (n=0,y+=18;n<SKILLS;n++) { k=best_at(n);if (k==NOBODY) { continue; } gfx_draw_raw(390,y,skill_names[n],WHITE);t[0]='\0';add_resident(t,k);gfx_draw_raw(480,y,t,world.soul[k].skill[n]>=SKILLMASTER?GOLD:WHITE);gfx_draw_raw(680,y,skill_word(world.soul[k].skill[n]),GRAY);y+=14; }
    y+=10;gfx_draw_string(390,y,"Closest to throwing a chair",GOLD);y+=18;
    for (sum=101,count=0;count<6&&sum>0;sum--) { for (k=0;k<TOWNSPOTS&&count<6;k++) { if (town.who[k].used&&world.soul[k].stress==sum) { t[0]='\0';add_resident(t,k);y=soul_bar(390,y,"",sum,100,sum>=60?RED:ORANGE);gfx_draw_raw(590,y-13,t,WHITE);count++; } } }
}

/* ═══ churches and songs in Legends ═════════════════════════════════════ */

/* The Legends pages about what people believe, sing, celebrate and hit each other with */

void legend_sects() {
    int n,i,k,x,y=112,at=0;
    char t[400];
    for (n=0;n<SECTS;n++) {
        const struct sect *s=&world.sect[n];
        if (!s->used) { continue; }
        if (y>414) { break; }
        at++;t[0]='\0';add_sect(t,n);text_add(t,"  ");text_add_int(t,s->year);text_add(t,"-");if (s->gone) { text_add_int(t,s->gone); }
        print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,s->gone?GRAY:world.your_sect==n+1?GREEN:GOLD);
        t[0]='\0';for (k=0;k<TENETS;k++) { text_add(t,tenet_table[s->tenet[k]].text);text_add(t,". "); }
        k=gfx_draw_wrapped(UILEFT+20,y+13,88,t,s->gone?GRAY:WHITE);
        t[0]='\0';world_story(t,s->gone?"Started by @.":"Started by @. # gives the sermon.",s->founder,s->preacher,XNOTHING,0);
        if (s->after) { text_add(t," They walked out over a rule."); }
        y=gfx_draw_wrapped(UILEFT+20,k+1,88,t,GRAY)+1;
        if (s->gone) { y+=8;continue; }
        for (i=0,x=UILEFT+20;i<TOWNSPOTS&&x<750;i++) {
            if (!town.who[i].used||world.soul[i].faith!=n+1) { continue; }
            portrait(x,y,1,&town.who[i].person,world.now,2);t[0]='\0';add_resident(t,i);
                { char marks[TIPTEXT];marks[0]='\0';person_words(marks,&town.who[i].person,"",world.now);add_tip(x,y,17,19,t,marks); }
                x+=20;
        }
        y+=28;
    }
    if (!at&&gfx_ready()) { gfx_draw_raw(UILEFT,y,"Everybody prays at home.",GRAY); }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,y>492?556:500,"Green is yours. When somebody can't stand the preacher they start another one.",GRAY); }
}
void legend_songs() {
    int n,k,best,y=112,used[SONGS],at=0;
    char t[400];
    for (n=0;n<SONGS;n++) { used[n]=!world.song[n].used; }
    for (k=0;k<SONGS&&y<450;k++) {
        for (best=-1,n=0;n<SONGS;n++) { if (!used[n]&&(best<0||world.song[n].known>world.song[best].known)) { best=n; } }
        if (best<0) { break; }
        used[best]=1;at++;
        t[0]='\0';song_title(t,&world.song[best]);print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,world.song[best].a==RECYOU?GREEN:GOLD);
        gfx_rect_fill(560,y,150,8,NAVY);gfx_rect_fill(560,y,world.song[best].known*150/100,8,CYAN);t[0]='\0';text_add_int(t,world.song[best].known);text_add(t,"%");gfx_draw_raw(718,y,t,WHITE);
        if (!k) {
            y=gfx_draw_wrapped(UILEFT+20,y+16,64,song_starts[world.song[best].tune],WHITE);
            t[0]='\0';copied_deed(t,world.song[best].kind,world.song[best].a,world.song[best].b,world.song[best].x);y=gfx_draw_wrapped(UILEFT+20,y,64,t,WHITE);
            y=gfx_draw_wrapped(UILEFT+20,y,64,song_ends[world.song[best].tune],WHITE)-9;
        }
        t[0]='\0';world_story(t,"By @, ",world.song[best].writer,0,XNOTHING,0);text_add_int(t,world.song[best].year);text_add(t,". About ");text_add_int(t,world.song[best].about);text_add(t,k?": ":".");if (k) { copied_deed(t,world.song[best].kind,world.song[best].a,world.song[best].b,world.song[best].x); }
        y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,GRAY)+7;
    }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,at?500:y,at?"The bar is how many people know the words. When nobody does, it's gone.":"Nobody wrote anything worth humming.",GRAY); }
}
void legend_feasts() {
    int n,y=112,at=0;
    char t[400];
    for (n=0;n<FEASTS&&y<460;n++) {
        const struct feast *f=&world.feast[n];
        if (!f->used) { continue; }
        at++;t[0]='\0';add_feast_name(t,f->name);if (t[0]>='a'&&t[0]<='z') { t[0]-=32; } text_add(t,", every ");text_add(t,month_names[f->month]);text_add(t,"  ");text_add_int(t,f->since);text_add(t,"-");if (f->gone) { text_add_int(t,f->gone); }
        print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,f->gone?GRAY:GOLD);
        if (!f->gone) { gfx_rect_fill(560,y,150,8,NAVY);gfx_rect_fill(560,y,f->size*150/100,8,MAGENTA); }
        t[0]='\0';text_add(t,"Because of ");text_add_int(t,f->about);text_add(t,": ");copied_deed(t,f->kind,f->a,f->b,f->x);text_add(t," Everybody eats ");text_add_char(t,(char)(thing_name(f->food)[0]+32));text_add(t,thing_name(f->food)+1);text_add(t,".");
        y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,f->gone?GRAY:WHITE)+8;
    }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,at?500:y,at?"The bar is how many people still come.":"Nothing happened yet that anybody wants to do again.",GRAY); }
}
void legend_fights(int page) {
    int n=world.fights-1-page,k,y=112;
    char t[300];
    const struct fight *f;
    if (n<0||n<world.fights-FIGHTLOG) { if (gfx_ready()) { gfx_draw_raw(UILEFT,y,page?"Nobody remembers further back than that.":"Nobody hit anybody.",GRAY); } return; }
    f=&world.fight[n%FIGHTLOG];
    t[0]='\0';text_add_int(t,f->used);text_add(t,"  ");world_story(t,"@ against #",f->a,f->b,XNOTHING,0);print_text(t);print_text("\n");
    if (gfx_ready()) {
        gfx_draw_string(UILEFT,y,t,GOLD);
        portrait(620,y,4,f->a==RECYOU?&life.self:&world.rec[f->a].person,f->used,2);portrait(694,y,4,f->b==RECYOU?&life.self:&world.rec[f->b].person,f->used,2);
    }
    for (y+=20,k=0;k<f->count;k++) {
        t[0]='\0';blow_text(t,f,f->blow[k]);print_text(t);print_text("\n");
        if (gfx_ready()) { y=gfx_draw_wrapped(UILEFT,y,68,t,f->blow[k]%10==9?GRAY:f->blow[k]/100000?ORANGE:CYAN)+5; }
    }
    t[0]='\0';world_story(t,f->won==1?"@ won.":"# won.",f->a,f->b,XNOTHING,0);print_text(t);print_text("\n");
    if (gfx_ready()) { gfx_draw_raw(UILEFT,y+4,t,GREEN);gfx_draw_raw(UILEFT,500,"More goes back to older ones.",GRAY); }
}

/* ═══ Legends ═══════════════════════════════════════════════════════════ */

void legends_menu(struct game* g,int* ans) {
    int tab=0,page=0,pick,n,shown=0,list[40];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Legends ===\n1-Back\n");
        if (gfx_ready()) { ui_screen("Legends",GOLD); }
        for (n=0;n<LEGENDTABS;n++) {
            print_int(n+2);print_text("-");print_text(legend_tabs[n]);print_text("\n");
            if (gfx_ready()) { add_button(UILEFT+n%6*124,UITOP-4+n/6*24,120,21,(char*)legend_tabs[n],n+2,0,n==tab); }
        }
        print_text("14-Older\n15-Newer\n");
        shown=0;
        switch (tab) {
            case 0: { shown=legend_everybody(page,list);break; }
            case 1: { legend_things(page);break; }
            case 2: { legend_beasts();break; }
            case 3: { legend_crimes(page);break; }
            case 4: { legend_talk();break; }
            case 5: { legend_clubs();break; }
            case 6: { legend_web();break; }
            case 7: { legend_now();break; }
            case 8: { legend_sects();break; }
            case 9: { legend_songs();break; }
            case 10: { legend_feasts();break; }
            default: { legend_fights(page); }
        }
        if (gfx_ready()) {
            add_button(UILEFT,524,140,30,"Back",1,0,0);
            if (tab==0||tab==1||tab==3||tab==11) { add_button(UILEFT+156,524,100,30,"More",14,0,0);add_button(UILEFT+272,524,100,30,"Less",15,0,0); }
        }
        pick=wait_for_pick("Look at: ",15+shown,ans);
        if (pick==1) { return; }
        if (pick<=13) { tab=pick-2;page=0; }
        else if (pick==14) { page=page<10&&(tab!=0||shown==36)?page+1:0; }
        else if (pick==15) { page=bigger(page-1,0); }
        else { record_page(g,list[pick-16],ans); }
    }
}

/* ═══ the town view ═════════════════════════════════════════════════════ */

/* The Town button at the farmhouse: what's on this season, who lives here, the town's book and the politics */

#define PEOPLECOLS 9
#define BOOKLINES 15

void town_faces(int x,int y,int who,int year) {
    if (who==TOWNYOU) { portrait(x,y,3,&life.self,year,3); }
    else if (who>=0) { portrait(x,y,3,&town.who[who].person,year,town.who[who].bond); }
}

const char* standing_word() {
    return town.standing>=80?"The town loves you":town.standing>=60?"People like you":town.standing>=40?"People know you":town.standing>=20?"Some people wave":"People cross the street";
}

/* the families of the people you hear about, their feuds and their genes */
void resident_page(struct game* g,int i,int* ans) {
    const char *choices[5]={ "Back" },*notes[5]={ "Back to everybody." };
    struct resident *r=&town.who[i];
    int n=1,k,pick,visit=0,gift=0,mind,peace=0,cost=bigger(1,town_dollars(3)),kids=0,age=resident_age(i,g->year);
    char t[600],name[50],role[70],money[30];
    name[0]='\0';add_resident(name,i);
    copy_string(role,age<18?"Child":resident_work(i));
    if (town.mayor==i) { text_add(role,", mayor"); }
    t[0]='\0';
    if (age>=6) { text_add(t,"\"");text_add(t,r->person.origin==LAKOTA&&r->person.female?"H\202\213!":family_hello[r->person.origin]);text_add(t,"\" "); }
    text_add(t,family_words[r->person.origin]);text_add(t," family. ");
    if (r->spouse!=NOBODY) { town_story(t,"Married to #. ",i,r->spouse); }
    if (r->father!=NOBODY&&r->mother!=NOBODY) { town_story(t,"Child of @ and #. ",r->father,r->mother); }
    else if (r->father!=NOBODY||r->mother!=NOBODY) { town_story(t,"Child of @. ",r->father!=NOBODY?r->father:r->mother,NOBODY); }
    for (k=0;k<TOWNSPOTS;k++) {
        if (!town.who[k].used||(town.who[k].father!=i&&town.who[k].mother!=i)) { continue; }
        text_add(t,kids?", ":"Kids: ");text_add(t,first_name(k));kids++;
        if (kids==9) { break; }
    }
    if (kids) { text_add(t,". "); }
    if (r->foe!=NOBODY) { town_story(t,"\nFeuding with #. ",i,r->foe); }
    if (r->pal!=NOBODY&&r->pal!=r->spouse&&r->pal!=r->father&&r->pal!=r->mother) { town_story(t,"\nGood friends with #. ",i,r->pal); }
    if (age>=18) { text_add(t,r->money>=80?"\nRich, for around here.":r->money>=25?"\nDoing all right.":"\nCounts every penny."); }
    if (r->owes) { text_add(t," Owes you $");text_add_int(t,r->owes*6/5+1);text_add(t," in ");text_add_int(t,r->due);text_add(t,"."); }
    if (age>=18&&r->bond>=4&&r->job==WORKFARMER) { text_add(t,"\nHelps at your harvest. +1%, for up to 3 friends."); }
    if (age>=18&&!house.evening&&g->year<g->last_year&&farmer_age(g->year)>=18) {
        visit=n+1;choices[n]="Spend the day with them";notes[n++]="+2 bond. A day off the farm, so 4% less grows.";
        if (r->foe!=NOBODY) { peace=n+1;choices[n]="Try to end the feud";notes[n++]="Takes the day. Works better when they like you."; }
    }
    if (age>=18) { copy_string(money,"Bring a gift $");text_add_int(money,cost);gift=n+1;choices[n]=money;notes[n++]="+1 bond, once in a while."; }
    mind=n+1;choices[n]="What goes on in there";notes[n++]="What they're like, what they want and who they can't stand.";
    pick=person_menu(g,&r->person,name,role,"",r->bond,t,choices,notes,n,ans);
    if (pick==1) { return; }
    if (pick==mind) { soul_page(g,i,ans);return; }
    t[0]='\0';
    if (pick==visit) {
        house.evening=4;bond_add(i,2);soul_memory(i,MEMGIFT,RECYOU,30);
        text_add(t,"A day with ");text_add(t,name);text_add(t,". You fixed a gate and ate a pie. +2 bond.");
    } else if (pick==gift) {
        if (!town_spend(g,cost,JOBSHOPKEEPERS)) { return; }
        book_add("Gifts",-cost);
        if (r->bond<4) { bond_add(i,1);text_add(t,name);text_add(t," liked the jam. +1 bond."); }
        else { text_add(t,name);text_add(t," has a whole shelf of your jam now."); }
    } else if (pick==peace) {
        house.evening=4;k=r->foe;
        if (rand_range(1,100)<=25+r->bond*9+town.who[k].bond*6+town.standing/5) {
            r->foe=NOBODY;town.who[k].foe=NOBODY;standing_add(7);bond_add(i,1);bond_add(k,1);
            town_story(t,"@ and # shook hands.",i,k);town_log(g->year,GREEN,t);
        } else { bond_add(i,-1);text_add(t,"You talked all day. ");text_add(t,name);text_add(t," is madder than before."); }
    }
    town_result(t);
}

void people_screen(struct game* g,int* ans) {
    int n,x,y,pick,at,list[TOWNSPOTS];
    char t[120];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== People in town ===\n1-Back\n");
        if (gfx_ready()) { ui_screen("People in town",GOLD); }
        for (n=0,at=0;n<TOWNSPOTS;n++) {
            struct resident *r=&town.who[n];
            if (!r->used) { continue; }
            list[at]=n;x=UILEFT+(at%PEOPLECOLS)*83;y=60+(at/PEOPLECOLS)*89;at++;
            t[0]='\0';text_add_int(t,at+1);text_add(t,"-");add_resident(t,n);text_add(t,", ");text_add_int(t,resident_age(n,g->year));
            text_add(t,resident_age(n,g->year)<18?"":", ");text_add(t,resident_age(n,g->year)<18?"":resident_work(n));text_add(t,"\n");print_text(t);
            if (!gfx_ready()) { continue; }
            gfx_rect_fill(x,y,80,86,NAVY);gfx_rect(x,y,80,86,r->foe!=NOBODY?RED:r->bond>=4?GREEN:COLRGB(60,60,110));
            portrait(x+23,y+3,2,&r->person,g->year,r->bond);
            draw_middle(x+2,y+42,76,first_name(n),WHITE);draw_middle(x+2,y+51,76,surnames[r->family],WHITE);
            copy_string(t,resident_age(n,g->year)<18?"Age ":same_text(resident_work(n),"Mom at home")?"Mom":resident_work(n));
            if (resident_age(n,g->year)<18) { text_add_int(t,resident_age(n,g->year)); }
            draw_middle(x+2,y+60,76,t,GRAY);person_strip(x+40,y+70,1,76,&r->person,"",g->year);
            for (pick=0;pick<r->bond;pick++) { gfx_rect_fill(x+16+pick*10,y+79,8,4,GOLD); }
            add_hitbox(x,y,80,86,at+1);
        }
        if (gfx_ready()) {
            add_button(UILEFT,518,140,32,"Back",1,0,0);
            gfx_draw_raw(190,522,"Red frame: feuding. Green: good friend. Gold marks: they like you.",GRAY);
            gfx_draw_raw(190,538,town_note[0]?town_note:"Click somebody to see their family.",town_note[0]?CYAN:GRAY);
        }
        town_note[0]='\0';
        pick=wait_for_pick("Who? ",at+1,ans);
        if (pick==1) { return; }
        resident_page(g,list[pick-2],ans);
    }
}

void town_book(struct game* g,int* ans) {
    int back=0,n,y,at,pick;
    char t[TOWNLOGLEN+10];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== The town's book ===\n");
        if (gfx_ready()) { ui_screen("The town's book",GOLD); }
        y=UITOP;
        for (n=0;n<BOOKLINES;n++) {
            at=town.log_count-1-back-n;
            if (at<0) { break; }
            t[0]='\0';text_add_int(t,town_line_at(at)->year);
            print_text(t);print_text(" ");print_text(town_line_at(at)->text);print_text("\n");
            if (gfx_ready()) { gfx_draw_raw(UILEFT,y,t,GOLD);y=gfx_draw_wrapped(UILEFT+48,y,86,town_line_at(at)->text,town_line_at(at)->color)+6; }
        }
        if (gfx_ready()) {
            add_button(UILEFT,518,160,32,"Back",1,0,0);
            add_button(UILEFT+176,518,160,32,"Older",2,0,0);
            add_button(UILEFT+352,518,160,32,"Newer",3,0,0);
        }
        pick=wait_for_pick("1-Back, 2-Older, 3-Newer: ",3,ans);
        if (pick==1) { return; }
        back=keep_between(back+(pick==2?BOOKLINES:-BOOKLINES),0,bigger(town.log_count-BOOKLINES,0));
    }
}

/* who lives here, every year since 1750, stacked up to the whole town */
void gui_peoples(int left,int top,int wide,int high,int year) {
    int count=keep_between(year-PEOPLESTART+1,2,PEOPLEYEARS),x,n,index,from,to,sum,step=count>120?25:10;
    char t[20];
    for (x=0;x<wide;x++) {
        index=x*(count-1)/(wide-1);sum=0;
        for (n=0;n<KINDS;n++) {
            from=sum;sum+=peoples.past[n][index];to=sum;
            if (to>from) { gfx_vline(left+x,top+high-to*high/1000,top+high-1-from*high/1000,kind_colors[n]); }
        }
    }
    for (n=0;n<count;n++) {
        if ((PEOPLESTART+n)%step) { continue; }
        x=left+n*(wide-1)/(count-1);
        for (sum=top;sum<top+high;sum+=4) { gfx_put_pixel(x,sum,BLACK); }
        int_to_str(PEOPLESTART+n,t);if (x<left+wide-30) { gfx_draw_raw(x,top+high+6,t,WHITE); }
    }
    for (n=0;n<=4;n++) {
        t[0]='\0';text_add_int(t,n*25);text_add(t,"%");
        gfx_draw_raw(left-8-8*(int)my_strlen(t),top+high-n*high/4-4,t,WHITE);
    }
    gfx_rect(left,top,wide,high,WHITE);
}

void peoples_screen(struct game* g,int* ans) {
    int n,m,y,top[KINDS],k,was,index=keep_between(g->year-PEOPLESTART-20,0,PEOPLEYEARS-1);
    char t[120];
    for (n=0;n<KINDS;n++) { top[n]=n; }
    for (n=0;n<KINDS;n++) { for (m=n+1;m<KINDS;m++) { if (peoples.share[top[m]]>peoples.share[top[n]]) { k=top[n];top[n]=top[m];top[m]=k; } } }
    gui_basic_utils(g->money,g->year);
    print_text("\n=== Who lives here ===\n");
    if (gfx_ready()) {
        ui_screen("Who lives here",GOLD);
        gfx_draw_raw(UILEFT+44,UITOP,"Whose families live in town, out of everybody",WHITE);
        gui_peoples(UILEFT+44,UITOP+16,480,330,g->year);
    }
    for (n=0;n<KINDS;n++) {
        k=top[n];y=UITOP+20+n*38;was=peoples.past[k][index];
        t[0]='\0';text_add(t,kind_names[k]);print_text(t);
        if (gfx_ready()) { gfx_rect_fill(572,y,12,12,kind_colors[k]);gfx_draw_raw(590,y+2,t,WHITE); }
        t[0]='\0';text_add_tenths(t,peoples.share[k]);text_add(t,"%");
        if (peoples.share[k]>was+5) { text_add(t,"   up from ");text_add_tenths(t,was); }
        if (peoples.share[k]<was-5) { text_add(t,"   down from ");text_add_tenths(t,was); }
        print_text(" ");print_text(t);print_text("\n");
        if (gfx_ready()) { gfx_draw_raw(590,y+16,t,peoples.share[k]>was+5?GREEN:peoples.share[k]<was-5?ORANGE:GRAY); }
    }
    if (gfx_ready()) {
        copy_string(t,"Most of the town talks ");text_add(t,kind_talk[top[0]]);
        gfx_draw_wrapped(UILEFT,UITOP+380,90,t,GOLD);
        gfx_draw_raw(UILEFT,UITOP+400,"Up from and down from are 20 years ago. The newcomers are different every game.",GRAY);
        add_button(UILEFT,518,160,32,"Back",1,0,0);
    }
    wait_for_pick("1-Back: ",1,ans);
}

/* the mayor, what people think of you, and what's the law */
void hall_screen(struct game* g,int* ans) {
    int n,y=0,pick,count,cost,on,codes[4];
    char t[400],money[40];
    const char* labels[4];
    town_note[0]='\0';
    for (;;) {
        cost=bigger(2,town_dollars(6));count=0;
        labels[count]="Back";codes[count++]=1;
        copy_string(money,"Pie for everybody $");text_add_int(money,cost);labels[count]=money;codes[count++]=2;
        if (town.mayor==TOWNYOU) {
            if (town.law_year!=g->year) { labels[count]="Make or end a law";codes[count++]=3; }
            labels[count]="Stop being mayor";codes[count++]=4;
        }
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Town hall ===\nMayor: ");t[0]='\0';add_resident(t,town.mayor);print_text(t);print_text("\n");
        if (gfx_ready()) {
            ui_screen("Town hall",GOLD);town_bunting(g->year);
            town_faces(UILEFT,UITOP,town.mayor,g->year);
            gfx_draw_raw(UILEFT+62,UITOP+4,town_word(SAYMAYOR,g->year),GRAY);gfx_draw_raw(UILEFT+62,UITOP+20,t,WHITE);
            t[0]='\0';text_add(t,standing_word());text_add(t,", ");text_add_int(t,town.standing);text_add(t,"/100");
            gfx_draw_raw(UILEFT,UITOP+76,t,WHITE);
            gfx_rect_fill(UILEFT,UITOP+90,250,10,NAVY);gfx_rect_fill(UILEFT,UITOP+90,250*town.standing/100,10,GOLD);
            for (n=0;n<count;n++) { add_button(UILEFT,UITOP+116+n*40,270,32,(char*)labels[n],n+1,0,0); }
            gfx_draw_wrapped(UILEFT,UITOP+126+count*40,34,town.mayor==TOWNYOU?"You're the mayor, so you decide what's a law. If people stop liking you, they'll take the hat back.":
                "The mayor decides what's a law. When one stops, the town gives the hat to somebody it respects. If they like you enough, that's you.",GRAY);
            y=UITOP;
            gfx_draw_string(330,y,"The town's laws",GOLD);y+=18;
        }
        if (world.decree.used) { print_text("There's a sign up: ");print_text(order_table[world.decree.used-1].what);print_text("\n"); }
        print_text("Laws:\n");
        for (on=0,n=0;n<LAWCOUNT;n++) {
            if (!law_on(n)) { continue; }
            on++;t[0]='\0';text_add(t,law_table[n].name);text_add(t,", since ");text_add_int(t,town.laws[n]);
            print_text(t);
            if (gfx_ready()) { gfx_draw_raw(330,y,t,WHITE);add_tip(330,y-2,430,26,law_table[n].name,law_table[n].about); }
            t[0]='\0';law_effects(t,n);print_text(t);print_text("\n");
            if (gfx_ready()) { y=gfx_draw_wrapped(322,y+12,56,t[0]?t:" No effect on the farm.",GRAY)+6; }
        }
        if (gfx_ready()) {
            if (!on) { gfx_draw_raw(330,y,"None yet. Do what you like.",GRAY);y+=20; }
            t[0]='\0';text_add(t,"Your town taxes: $");text_add_int(t,town_tax(count_farms(g->farms)));text_add(t," a year");
            gfx_draw_raw(330,y+4,t,GOLD);
            if (world.decree.used) { t[0]='\0';text_add(t,"There's a sign up: ");add_order(t,world.decree.used-1);text_add(t,". ");if (world.decree.broke) { text_add_int(t,world.decree.broke); } else { text_add(t,"Nobody"); } text_add(t," fined so far.");gfx_draw_wrapped(330,y+22,54,t,CYAN); }
            gfx_draw_wrapped(UILEFT,500,90,town_note,CYAN);
        }
        town_note[0]='\0';
        for (n=0;n<count;n++) { print_int(n+1);print_text("-");print_text(labels[n]);print_text("\n"); }
        pick=codes[wait_for_pick("What do you do? ",count,ans)-1];
        if (pick==1) { return; }
        if (pick==2&&town_spend(g,cost,JOBSHOPKEEPERS)) { book_add("Pie for everybody",-cost);standing_add(3);town_result("Everybody in town got a piece of pie from you. They like you a little more."); }
        if (pick==3) { mayor_laws(g,ans); }
        if (pick==4) { town_log(g->year,YELLOW,"You gave back the mayor's hat.");town.mayor=NOBODY;town.asked=g->year;town_result("You gave back the hat. Somebody else gets it next year."); }
    }
}

/* ═══ the river and the wells ═══════════════════════════════════════════ */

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
    text_add(t,span_table[b->kind].name);text_add(t,". ");add_record(t,b->rec);text_add(t," built it in ");text_add_int(t,b->built);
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
        if (gfx_ready()) {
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
        t[0]='\0';if (known) { text_add(t,water_table[kind].name);text_add(t," in the water: ");text_add_int(t,part);text_add(t," of 100."); } else { text_add(t,"Nobody has tested the water here."); } name[0]='\0';plot_name(name,n);add_tip(a,b,27,25,name,t);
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
        copy_string(label[0],"Test it $");copy_string(label[1],"New well $");copy_string(label[2],"Deep well $");copy_string(label[3],"Rain barrel $");for (n=0;n<4;n++) { text_add_int(label[n],cost[n]); }
        gui_basic_utils(g->money,g->year);print_text("\n=== Well water ===\n1-Back\n");
        for (n=0;n<4;n++) { print_int(n+2);print_text("-");print_text(label[n]);print_text("\n"); }
        if (gfx_ready()) {
            ui_screen("Well water",GOLD);
            t[0]='\0';text_add(t,"Under the town: ");text_add(t,water_table[at].name);gfx_draw_string(UILEFT,UITOP,t,water_table[at].color);
            gui_wells(UILEFT+1,UITOP+16,at,town_knows);
            t[0]='\0';text_add(t,pipe_names[l->pipes]);if (l->pipe_year) { text_add(t," since ");text_add_int(t,l->pipe_year); } text_add(t,". ");
            if (at==WATERLEAD&&l->told) { text_add(t,"They shut the bad wells in ");text_add_int(t,l->shut);text_add(t,". ");if (lead_sick()) { text_add_int(t,lead_sick());text_add(t,lead_sick()==1?" person still has it in them.":" people still have it in them."); } else { text_add(t,"Nobody has it in them anymore."); } }
            else if (!town_knows) { text_add(t,at==WATERLEAD?"Nobody's found any lead, and nobody's looked.":"Test yours to learn what to look for."); }
            gfx_draw_wrapped(UILEFT,UITOP+156,42,t,GRAY);
            gfx_draw_string(410,UITOP,"Your well",GOLD);
            t[0]='\0';text_add(t,l->well_deep>8?"Deep":"Shallow");text_add(t,l->barrel?", rain barrel":"");if (l->tested) { text_add(t,", tested ");text_add_int(t,l->tested); } gfx_draw_raw(500,UITOP+2,t,GRAY);
        }
        for (n=0;n<WATERS;n++) {
            level=home_water(n);y=UITOP+18+n*20;
            print_int(n+6);print_text("-");print_text(water_table[n].name);print_text(" ");if (water_known(n)) { print_int(level); } else { print_text("?"); } print_text("\n");
            if (!gfx_ready()) { continue; }
            if (n==at) { gfx_rect_fill(406,y-4,364,18,COLRGB(40,50,110)); }
            add_hitbox(406,y-4,364,18,n+6);gfx_draw_raw(410,y,water_table[n].name,water_table[n].color);
            gfx_rect_fill(490,y-1,200,10,NAVY);
            if (water_known(n)) { gfx_rect_fill(490,y-1,level*2,10,water_table[n].color);t[0]='\0';text_add_int(t,level);gfx_draw_raw(700,y,t,WHITE); } else { gfx_draw_raw(700,y,"?",ORANGE); }
        }
        if (gfx_ready()) {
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
            if (gfx_ready()) {
                k=UILEFT+shown%2*376;y=UITOP+220+shown/2*24;
                t[12]='\0';gfx_draw_raw(k,y+2,t,WHITE);gfx_rect_fill(k+100,y,120,12,NAVY);
                if (knows) { gfx_rect_fill(k+100,y,lead*120/100,12,lead<LEADTIRED?GRAY:lead<LEADSHAKES?ORANGE:RED);gfx_vline(k+100+LEADTIRED*120/100,y-2,y+13,WHITE); }
                if (p->who->dull) { gfx_draw_raw(k+226,y+14,p->who->dull>=3?"Very slow at school":"Slow at school",ORANGE); }
                copy_string(t,lead_word(lead,knows));
                gfx_draw_raw(k+226,y+2,t,lead<LEADTIRED?GRAY:lead<LEADSHAKES?ORANGE:RED);
            }
            shown++;
        }
        if (gfx_ready()) {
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

/* ═══ the county and doors in town ══════════════════════════════════════ */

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
    if (plot_table[kind].shop&&((kind==PLOTTAVERN&&p->title%TITLES>=2)||((kind!=PLOTCOFFINS||!same_text(place_words[p->title/TITLES%KINDS][kind-1],"Coffin Shop"))&&!same_text(place_words[p->title/TITLES%KINDS][kind-1],plot_table[kind].name)))) {
        text_add(t,"It's the ");text_add_char(t,(char)(plot_table[kind].name[0]+32));text_add(t,plot_table[kind].name+1);text_add(t,". ");
    }
    if (p->owner&&!p->closed) { add_record(t,p->owner);text_add(t,kind==PLOTHOUSE?" lives here. ":kind==PLOTCHURCH?" preaches here. ":" runs it. "); }
    if (kind==PLOTCHURCH) { text_add(t,p->sect?creed_table[world.sect[p->sect-1].creed].name:"Nobody's");text_add(t,", "); }
    else { text_add(t,look_names[style_kind(p->style)][style_era(p->style)]);text_add(t,", "); }
    text_add(t,native_home(p->style)&&kind!=PLOTCHURCH?"built in ":kind!=PLOTCHURCH&&own_walls(p->style)?"built in ":p->brick?"brick, built in ":"wood, built in ");text_add_int(t,p->built);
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
                t[0]='\0';if (s->preacher) { text_add(t,creed_table[s->creed].preacher);text_add(t," ");add_record(t,s->preacher); } else { text_add(t,"Nobody's preaching here right now"); } text_add(t,". ");for (k=0;k<TENETS;k++) { text_add(t,tenet_table[s->tenet[k]].text);text_add(t,". "); }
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

/* ═══ your head, trips and old papers ═══════════════════════════════════ */

/* You from the inside, where to go with a wagon, and the paper */

#define INK COLRGB(40,36,30)
#define NEWSPRINT COLRGB(226,218,194)

void mind_menu(struct game* g,int* ans) {
    const struct mind *m=&world.mind;
    int n,y,pick;
    char t[300];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== You, inside ===\n");
        for (n=0;n<SKILLS;n++) { print_text(skill_names[n]);print_text(" ");print_int(m->skill[n]);print_text("\n"); }
        print_text("Stress ");print_int(m->stress);print_text("\nYou always wanted to: ");print_text(wish_you[m->wish]);print_text("\n1-Back\n");
        if (gfx_ready()) {
            ui_screen("You, inside",GOLD);
            portrait(UILEFT,UITOP,6,&life.self,g->year,3);person_row(150,UITOP+94,2,460,&life.self,farmer_traits[labor.farmer].name,g->year);
            gfx_draw_string(150,UITOP+4,"You always wanted to",GOLD);gfx_draw_string(150,UITOP+18,wish_you[m->wish],WHITE);
            t[0]='\0';
            if (m->wish_year) { text_add(t,"You did, in ");text_add_int(t,m->wish_year);text_add(t,"."); }
            else { text_add_int(t,wish_now(m->wish));text_add(t," of ");text_add_int(t,wish_goal(m->wish));text_add(t," so far."); }
            gfx_draw_raw(150,UITOP+32,t,m->wish_year?GREEN:CYAN);
            t[0]='\0';text_add(t,"Trips: ");text_add_int(t,m->trips);text_add(t,"   Towns you've seen: ");text_add_int(t,towns_seen());text_add(t,"   Wishes done: ");text_add_int(t,m->wishes);gfx_draw_raw(150,UITOP+50,t,GRAY);
            t[0]='\0';if (world.your_sect) { text_add(t,"You go to ");add_the_sect(t,world.your_sect-1);text_add(t,"."); } else { text_add(t,"You pray at home, mostly for rain."); } gfx_draw_raw(150,UITOP+64,t,GRAY);
            t[0]='\0';text_add(t,"All of it together: ");text_add_signed(t,mind_harvest());text_add(t," harvest");gfx_draw_raw(150,UITOP+82,t,mind_harvest()<0?ORANGE:GREEN);
            y=196;gfx_draw_string(UILEFT,y,"What you need",GOLD);y+=18;
            for (n=0;n<NEEDS;n++) { if (m->fed[n]) { y=soul_bar(UILEFT,y,need_names[n],m->need[n],100,m->need[n]<20?RED:m->need[n]<45?YELLOW:GREEN); } else { gfx_draw_raw(UILEFT,y,need_names[n],GRAY);gfx_draw_raw(UILEFT+92,y,"You don't miss it",GRAY);y+=13; } }
            y+=8;soul_bar(UILEFT,y,"Stress",m->stress,100,m->stress>=70?RED:m->stress>=50?YELLOW:GREEN);gfx_draw_raw(UILEFT+204,y,stress_word(m->stress),WHITE);y+=16;
            if (m->hurt>=10) { soul_bar(UILEFT,y,"Hurt",m->hurt,100,RED);gfx_draw_raw(UILEFT+204,y,m->hurt>=50?"You limp":"It's sore when it rains",WHITE); }
            y=196;gfx_draw_string(440,y,"What you're good at",GOLD);y+=18;
            for (n=0;n<SKILLS;n++) { gfx_draw_raw(642,y,skill_word(m->skill[n]),GRAY);y=soul_bar(440,y,skill_names[n],m->skill[n],SKILLMOST,m->skill[n]>=SKILLMASTER?GOLD:CYAN); }
            y=372;
            y=gfx_draw_wrapped(UILEFT,y,90,"Once you've had something you can miss it. The tavern gives you company and a drink, a church gives you church, trips give you quiet, and a good friend counts every year. At 70 stress you sit down in the field.",GRAY)+4;
            gfx_draw_wrapped(UILEFT,y,90,"Every 4 points of Farming is 1% more harvest. Your kid starts with half of what you know.",GRAY);
            add_button(UILEFT,524,140,30,"Back",1,0,0);
        }
        pick=wait_for_pick("Back? ",1,ans);
        if (pick==1) { return; }
    }
}

#define TRIPPLACES (NEARS+BEASTS)
#define TRIPFRIENDS 12
void trip_menu(struct game* g,int* ans) {
    int sort[TRIPPLACES],which[TRIPPLACES],places,friends[TRIPFRIENDS],taken[TRIPFRIENDS],count=0,n,k,x,y,pick,at=0,cost=bigger(1,town_dollars(3)),party;
    char t[300],name[100];
    for (n=0;n<TOWNSPOTS&&count<TRIPFRIENDS;n++) { if (town.who[n].used&&town.who[n].bond>=2&&resident_age(n,g->year)>=18&&resident_age(n,g->year)<=68&&!world.soul[n].jail) { taken[count]=0;friends[count++]=n; } }
    for (n=0;n<smaller(count,PARTYMOST);n++) { taken[n]=1; }
    copy_string(t,"Pick a place, and up to three friends. Whoever's best at something does it.");
    for (;;) {
        for (places=0,n=1;n<NEARS;n++) { if (world.near[n].used) { sort[places]=world.near[n].gone?1:0;which[places++]=n; } }
        for (n=0;n<BEASTS;n++) { if (world.beast[n].used&&!world.beast[n].gone) { sort[places]=2;which[places++]=n; } }
        for (party=0,n=0;n<count;n++) { party+=taken[n]; }
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Go somewhere ===\n1-Back\n2-Go (a day off the farm, so 4% less grows)\n");
        if (gfx_ready()) { ui_screen("Go somewhere",GOLD);gfx_draw_string(UILEFT,UITOP,"Where",GOLD);gfx_draw_string(420,UITOP,"Who's coming",GOLD); }
        for (n=0,y=UITOP+18;n<places;n++) {
            name[0]='\0';
            if (sort[n]==2) { world_story(name,"%, at ",0,0,XBEAST,pack_beast(which[n]));text_add(name,lair_names[world.beast[which[n]].lair]); }
            else { text_add(name,near_name(which[n]));text_add(name,sort[n]?", which is empty":world.bell==which[n]?". They have your bell":(world.mind.seen>>which[n])&1?". You've been":""); }
            print_int(n+3);print_text("-");print_text(name);print_text("\n");
            if (!gfx_ready()) { continue; }
            gfx_rect_fill(UILEFT,y-3,370,18,n==at?COLRGB(40,50,110):COLRGB(16,20,46));draw_fitted(UILEFT+6,y+1,360,name,sort[n]==2?ORANGE:sort[n]?GRAY:WHITE);add_hitbox(UILEFT,y-3,370,18,n+3);y+=21;
        }
        if (gfx_ready()&&places&&y<360) {
            y+=8;t[0]='\0';k=which[at<places?at:0];
            if (sort[at]==2) {
                const struct beast *b=&world.beast[k];
                text_add(t,"It came in ");text_add_int(t,b->came);text_add(t,". Farms it's been to: ");text_add_int(t,b->raids);text_add(t,". People it got: ");text_add_int(t,b->kills);
                text_add(t,b->size>=5?". It's as big as a shed.":b->size>=3?". It's bigger than it should be.":". It's not that big, but it's angry.");text_add(t," You have to get it three times before it gets you three times.");
            } else if (sort[at]) {
                text_add(t,"Nobody since ");text_add_int(t,world.near[k].gone);text_add(t,". They left some things, and maybe one of them left something of yours.");
            } else {
                text_add(t,near_kinds[world.near[k].kind]);text_add(t,". ");text_add_int(t,world.near[k].people);text_add(t," people. They ");
                n=world.near[k].feel[NEARHOME];text_add(t,n>=50?"love your town.":n>=20?"like your town.":n>-20?"don't think about your town much.":n>-50?"don't like your town.":"hate your town.");
                if (trip_old_friend(k,1)) { text_add(t," Somebody you knew lives there."); }
            }
            gfx_draw_wrapped(UILEFT,y,46,t,CYAN);
        }
        for (n=0;n<count;n++) {
            const struct soul *s=&world.soul[friends[n]];
            for (pick=0,k=1;k<SKILLS;k++) { if (s->skill[k]>s->skill[pick]) { pick=k; } }
            name[0]='\0';add_resident(name,friends[n]);
            print_int(n+3+TRIPPLACES);print_text(taken[n]?"-[x] ":"-[ ] ");print_text(name);print_text("\n");
            if (!gfx_ready()) { continue; }
            x=420;y=UITOP+18+n*31;
            gfx_rect_fill(x,y-3,350,28,taken[n]?COLRGB(30,80,50):COLRGB(16,20,46));portrait(x+4,y,1,&town.who[friends[n]].person,g->year,3);
            gfx_draw_raw(x+30,y+1,name,WHITE);t[0]='\0';
            { char best[60];copy_string(best,skill_names[pick]);text_add(best,": ");text_add(best,skill_word(s->skill[pick]));gfx_draw_raw(x+30,y+13,best,GRAY); }
            person_row(x+212,y+3,2,72,&town.who[friends[n]].person,"",g->year);
            gfx_draw_raw(x+290,y+7,taken[n]?"Coming":"",GREEN);add_hitbox(x,y-3,350,28,n+3+TRIPPLACES);
        }
        if (gfx_ready()) {
            if (!count) { gfx_draw_wrapped(420,UITOP+18,42,"Nobody likes you enough yet. You need 2 bond with somebody in town. You can go by yourself.",GRAY); }
            /* what your wagon can do */
            trip.count=0;for (n=0;n<count;n++) { if (taken[n]) { trip.spot[trip.count++]=friends[n]; } }
            gfx_draw_string(UILEFT,430,"What the wagon's good at",GOLD);
            for (n=0;n<SKILLS;n++) { k=trip_skill(trip_best(n),n);soul_bar(UILEFT+n%3*250,448+n/3*14,skill_names[n],k,SKILLMOST,k>=SKILLMASTER?GOLD:k>=8?GREEN:CYAN); }
            gfx_draw_raw(UILEFT+250,490,house.evening?"You already went out this season.":"Bring food, somebody who shoots and somebody who talks.",house.evening?ORANGE:GRAY);
            name[0]='\0';text_add(name,"Go $");text_add_int(name,cost);text_add(name,", 4% less crops");
            add_button(UILEFT,524,140,30,"Back",1,0,0);add_button(UILEFT+156,524,240,30,name,2,0,!house.evening);
            gfx_draw_wrapped(UILEFT+412,526,42,town_note,CYAN);
        }
        town_note[0]='\0';
        pick=wait_for_pick("Where to? ",2+TRIPPLACES+TRIPFRIENDS,ans);
        if (pick==1) { return; }
        if (pick==2) {
            if (g->year>=g->last_year) { town_result("This was the final harvest.");continue; }
            if (farmer_age(g->year)<18) { town_result("Your mother said no.");continue; }
            if (house.evening) { town_result("You already went out this season. Go to the next season.");continue; }
            if (!places) { continue; }
            if (g->money<cost) { town_result("You can't pay for the food.");continue; }
            pay_town(g,cost,"Food for a trip");house.evening=4;
            trip.count=0;for (n=0;n<count;n++) { if (taken[n]) { trip.spot[trip.count++]=friends[n]; } }
            trip_go(g,sort[at],which[at],ans);outcome_show(ans);return;
        }
        if (pick>=3&&pick<3+places) { at=pick-3; }
        else if (pick>=3+TRIPPLACES&&pick<3+TRIPPLACES+count) {
            n=pick-3-TRIPPLACES;
            if (!taken[n]&&party>=PARTYMOST) { town_result("The wagon has three seats and a bucket."); } else { taken[n]=!taken[n]; }
        }
    }
}

/* Back, Older and Newer along the bottom */
void page_buttons() {
    add_button(UILEFT,524,140,30,"Back",1,0,0);add_button(UILEFT+156,524,110,30,"Older",2,0,0);add_button(UILEFT+274,524,110,30,"Newer",3,0,0);
}

/* one front page. This year's is still being written. The rest come off the shelf the way they were printed */
void paper_page(struct game* g,int year,int* ans) {
    int n,k,y,x,pick,used[8],count,editor,first=bigger(world.near[NEARHOME].since,1760),title,kind,boss;
    const char* const* w;
    char t[400],line[300];
    for (;;) {
        const struct front *s=&world.issue[keep_between(year-PEOPLESTART,0,PAPERYEARS-1)];
        int old=year<g->year;
        boss=paper_editor();title=old?s->title:boss==NOBODY?0:world.paper_title;editor=old?s->editor:boss==NOBODY?0:rec_of(boss);kind=paper_kind(title);w=news_words[kind];
        gui_basic_utils(g->money,g->year);
        t[0]='\0';add_paper(t,title);print_text("\n=== ");print_text(t);print_text(" ");print_int(year);print_text(" ===\n1-Back\n2-Older\n3-Newer\n");
        if (gfx_ready()) {
            ui_screen("The paper",GOLD);gfx_rect_fill(UILEFT,UITOP-6,740,450,year<1860?NEWSPRINT:COLRGB(236,230,214));
            gfx_draw_big_string(UILEFT+370-(int)my_strlen(t)*12,UITOP+2,t,3,INK);
            line[0]='\0';if (paper_means(title)[0]) { text_add(line,"(");text_add(line,paper_means(title));text_add(line,")  -  "); }
            text_add_int(line,year);
            if (!editor) { text_add(line,"  -  Nobody ran it that year, so this one's from the next town"); } else { text_add(line,"  -  Editor: ");add_record(line,editor); }
            gfx_draw_raw(UILEFT+370-(int)my_strlen(line)*4,UITOP+32,line,INK);
            gfx_rect_fill(UILEFT+10,UITOP+43,720,2,news_stripes[kind][0]);gfx_rect_fill(UILEFT+10,UITOP+46,720,2,news_stripes[kind][1]);gfx_vline(UILEFT+490,UITOP+52,UITOP+432,INK);
        }
        for (count=0,y=UITOP+56;count<(old?PAPERLEADS:7)&&y<UITOP+404;count++) {
            struct deed d;
            int slant;
            if (old) { if (!s->kind[count]) { break; } d.kind=s->kind[count]-1;d.a=s->a[count];d.b=s->b[count];d.thing=s->x[count];slant=s->slant[count]; }
            else { n=paper_next(year,used,count);if (n<0) { break; } used[count]=n;d=*deed_at(n);slant=paper_slant(boss,d.a); }
            if (slant>0&&(deed_table[d.kind].color==ORANGE||deed_table[d.kind].color==RED)) { slant=0; }
            line[0]='\0';if (slant) { text_add(line,w[slant<0?NEWSSHAME:NEWSGOOD]); }
            copied_deed(line,d.kind,d.a,d.b,d.thing);print_text(line);print_text("\n");
            if (!gfx_ready()) { continue; }
            if (!count) {
                gfx_draw_big_string(UILEFT+12,y,w[slant<0?NEWSBAD:deed_table[d.kind].loud>=90?NEWSHUGE:deed_table[d.kind].loud>=50?NEWSHAPPENED:NEWSQUIET],2,INK);y+=22;
                if (d.a) { const struct person *p=d.a==RECYOU?&life.self:&world.rec[d.a].person;int i=spot_of(d.a);if (i!=NOBODY) { p=&town.who[i].person; } gfx_rect(UILEFT+12,y,76,82,INK);portrait(UILEFT+16,y+3,4,p,year,3); }
                k=gfx_draw_wrapped(UILEFT+98,y+4,47,line,INK);y=bigger(k,y+82)+10;
            } else { y=gfx_draw_wrapped(UILEFT+12,y,58,line,INK)+4; }
            gfx_hline(UILEFT+12,UILEFT+478,y,COLRGB(170,160,136));y+=7;
        }
        if (!count&&gfx_ready()) { gfx_draw_big_string(UILEFT+12,y,w[NEWSNOTHING],2,INK); }
        if (gfx_ready()) {
            x=UILEFT+500;y=UITOP+56;
            gfx_draw_raw(x,y,w[NEWSCOUNTY],INK);y+=14;
            for (n=bigger(world.near_told-NEARNEWS,0),k=0;n<world.near_told&&k<3;n++) {
                const struct near_news *d=&world.near_log[n%NEARNEWS];
                if (d->year!=year) { continue; }
                line[0]='\0';near_story(line,near_words(d),d->a,d->b);y=gfx_draw_wrapped(x,y,28,line,INK)+5;k++;
            }
            if (!k) { y=gfx_draw_wrapped(x,y,28,"The road was out.",INK)+5; }
            if (editor&&(editor+year)%3==0) { gfx_hline(x,UILEFT+730,y,INK);y=gfx_draw_wrapped(x,y+7,28,paper_fakes[(year*7+editor)%PAPERFAKES],INK)+5; }
            gfx_hline(x,UILEFT+730,y,INK);y+=7;gfx_draw_raw(x,y,w[NEWSBUY],INK);y+=14;
            for (n=0,k=0;n<PLOTS&&k<3&&y<UITOP+370;n++) {
                const struct building *p=&world.plot[(n+year*7)%PLOTS];
                if (!p->used||p->closed||!p->owner||!plot_table[p->used-1].shop||p->built>year) { continue; }
                line[0]='\0';plot_name(line,(n+year*7)%PLOTS);text_add(line," ");text_add(line,paper_ads[(year+n)%PAPERADS]);y=gfx_draw_wrapped(x,y,28,line,INK)+5;k++;
            }
            line[0]='\0';text_add(line,year%2?"WANTED: ":"FREE: ");text_add(line,town_word(year%3?SAYFOOD:SAYPIE,year));text_add(line,year%2?", any amount. Ask for Otto.":", slightly sat on.");if (y<UITOP+410) { gfx_draw_wrapped(x,y,28,line,INK); }
            page_buttons();
            gfx_draw_raw(UILEFT+400,528,"All of it really happened. How it sounds",GRAY);gfx_draw_raw(UILEFT+400,540,"depends on who the editor likes.",GRAY);
        }
        pick=wait_for_pick("Turn the page? ",3,ans);
        if (pick==1) { return; }
        if (pick==2&&year>first) { year--; }
        if (pick==3&&year<g->year) { year++; }
    }
}
/* every paper there ever was, stacked up in the back */
#define SHELFROWS 20
void paper_menu(struct game* g,int* ans) {
    int top=g->year,n,k,y,pick,year,first=1750;
    char t[300],line[300];
    paper_page(g,g->year,ans);
    for (;;) {
        gui_basic_utils(g->money,g->year);print_text("\n=== Old papers ===\n1-Back\n2-Older\n3-Newer\n");
        if (gfx_ready()) { ui_screen("Old papers",GOLD);gfx_draw_raw(UILEFT,UITOP,"Year",GRAY);gfx_draw_raw(UILEFT+50,UITOP,"The paper",GRAY);gfx_draw_raw(UILEFT+300,UITOP,"What was in it",GRAY); }
        for (n=0;n<SHELFROWS;n++) {
            const struct front *s;
            year=top-n;if (year<first) { break; }
            s=&world.issue[keep_between(year-PEOPLESTART,0,PAPERYEARS-1)];y=UITOP+16+n*21;
            t[0]='\0';line[0]='\0';
            if (year==g->year) { add_paper(t,paper_editor()==NOBODY?0:world.paper_title);text_add(line,"Still being written."); }
            else { add_paper(t,s->title);if (s->kind[0]) { copied_deed(line,s->kind[0]-1,s->a[0],s->b[0],s->x[0]); } else { text_add(line,"Nothing. The whole page was a drawing of a horse."); } }
            for (k=0;line[k];k++) { if (k==51) { line[k]=line[k+1]=line[k+2]='.';line[k+3]='\0';break; } }
            print_int(n+4);print_text("-");print_int(year);print_text(" ");print_text(t);print_text(" ");print_text(line);print_text("\n");
            if (!gfx_ready()) { continue; }
            if (s->editor&&year<g->year) { gfx_rect_fill(UILEFT-8,y-4,4,16,news_stripes[paper_kind(s->title)][1]); }
            gfx_rect_fill(UILEFT,y-4,740,18,n%2?NAVY:BLACK);
            gfx_draw_raw(UILEFT+50,y,t,WHITE);gfx_draw_raw(UILEFT+300,y,line,s->title||year==g->year?WHITE:GRAY);t[0]='\0';text_add_int(t,year);gfx_draw_raw(UILEFT+4,y,t,GOLD);
            add_hitbox(UILEFT,y-4,740,18,n+4);
        }
        if (gfx_ready()) {
            page_buttons();
            gfx_draw_raw(UILEFT+400,534,"Click one to read it.",GRAY);
        }
        pick=wait_for_pick("Which one? ",SHELFROWS+3,ans);
        if (pick==1) { return; }
        if (pick==2) { top=bigger(top-SHELFROWS,first+SHELFROWS-1); }
        else if (pick==3) { top=smaller(top+SHELFROWS,g->year); }
        else if (top-(pick-4)>=first) { paper_page(g,top-(pick-4),ans); }
    }
}

/* ═══ the graveyard and secrets ═════════════════════════════════════════ */

/* The graveyard, and the board where you try to work out who's up to what */

#define STONES 48
#define STONECOLS 12
/* the last dead people, newest first. Returns how many */
int find_stones(int* list,int skip) {
    int n,k,best,count=0,used[RECORDS];
    for (n=0;n<RECORDS;n++) { used[n]=n<2||!world.rec[n].used||world.rec[n].fate!=FATEDEAD; }
    for (k=0;k<STONES+skip;k++) {
        for (best=0,n=2;n<RECORDS;n++) { if (!used[n]&&(!best||world.rec[n].gone>world.rec[best].gone)) { best=n; } }
        if (!best) { break; }
        used[best]=1;if (k>=skip) { list[count++]=best; }
    }
    return count;
}
/* the loudest thing they ever did */
void epitaph(char* text,int rec) {
    int n,best=-1;
    for (n=bigger(world.deeds-DEEDS,0);n<world.deeds;n++) { const struct deed *d=deed_at(n);if (d->a==rec&&d->kind!=DEEDGHOST&&(best<0||deed_table[d->kind].loud>deed_table[deed_at(best)->kind].loud)) { best=n; } }
    if (best<0) { text_add(text,"Nobody wrote anything down.");return; }
    text_add_int(text,deed_at(best)->year);text_add(text,": ");copied_deed(text,deed_at(best)->kind,deed_at(best)->a,deed_at(best)->b,deed_at(best)->thing);
}
void grave_menu(struct game* g,int* ans) {
    int list[STONES],count,n,k,x,y,pick,skip=0,h;
    char t[300],name[100];
    for (;;) {
        count=find_stones(list,skip);
        gui_basic_utils(g->money,g->year);print_text("\n=== The graveyard ===\n1-Back\n2-Older\n3-Newer\n");
        if (gfx_ready()) {
            ui_screen("The graveyard",GOLD);gfx_rect_fill(UILEFT,UITOP-4,740,404,COLRGB(28,30,64));gfx_rect_fill(UILEFT,UITOP+26,740,374,COLRGB(58,92,56));
            gfx_rect_fill(UILEFT+676,UITOP+2,18,18,COLRGB(240,236,210));for (n=0;n<14;n++) { gfx_rect_fill(UILEFT+20+n*47,UITOP+2+(n*13)%20,2,2,WHITE); }
            for (n=0;n<37;n++) { gfx_vline(UILEFT+4+n*20,UITOP+16,UITOP+28,BLACK); } gfx_hline(UILEFT,UILEFT+739,UITOP+20,BLACK);
        }
        for (n=0;n<count;n++) {
            const struct record *r=&world.rec[list[n]];
            name[0]='\0';add_record(name,list[n]);text_add(name,"  ");text_add_int(name,r->person.born);text_add(name,"-");text_add_int(name,r->gone);t[0]='\0';epitaph(t,list[n]);
            k=ghost_here(list[n]);if (k>=0) { text_add(t," Their ghost is still here."); }
            print_int(n+4);print_text("-");print_text(name);print_text(". ");print_text(t);print_text("\n");
            if (!gfx_ready()) { continue; }
            x=UILEFT+14+n%STONECOLS*60;y=UITOP+48+n/STONECOLS*88+(n%STONECOLS%2)*8;h=22+(list[n]*7)%10;
            gfx_rect_fill(x,y+40-h,30,h,world.now-r->gone>60?COLRGB(116,126,110):COLRGB(160,160,164));gfx_rect_fill(x+4,y+36-h,22,4,world.now-r->gone>60?COLRGB(116,126,110):COLRGB(160,160,164));
            if (list[n]%3==0) { gfx_vline(x+15,y+43-h,y+53-h,BLACK);gfx_hline(x+11,x+19,y+46-h,BLACK); } else { gfx_hline(x+6,x+24,y+45-h,BLACK);gfx_hline(x+8,x+22,y+49-h,BLACK); }
            gfx_rect_fill(x-3,y+40,36,4,COLRGB(84,62,42));
            if (world.now-r->gone<5) { gfx_rect_fill(x+4,y+36,4,4,RED);gfx_rect_fill(x+22,y+36,4,4,YELLOW); }
            t[0]='\0';text_add(t,person_first(&r->person,r->name));
            draw_middle(x-15,y+48,60,t,WHITE);
            if (k>=0) { gfx_rect_fill(x+20,y-6,18,24,COLRGB(220,230,240));gfx_rect_fill(x+22,y-10,14,4,COLRGB(220,230,240));gfx_rect_fill(x+24,y-2,3,4,BLACK);gfx_rect_fill(x+31,y-2,3,4,BLACK);gfx_rect_fill(x+20,y+18,4,4,COLRGB(220,230,240));gfx_rect_fill(x+27,y+18,4,4,COLRGB(220,230,240));gfx_rect_fill(x+34,y+18,4,4,COLRGB(220,230,240)); }
            t[0]='\0';epitaph(t,list[n]);if (k>=0) { text_add(t," Their ghost is still here."); }
            add_tip(x-4,y-8,42,66,name,t);add_hitbox(x-4,y-8,42,66,n+4);
        }
        if (gfx_ready()) {
            t[0]='\0';text_add_int(t,ghosts_now());text_add(t,ghosts_now()==1?" of them came back as a ghost.":" of them came back as ghosts.");text_add(t," Point at a stone to read it.");gfx_draw_raw(UILEFT,472,count?t:"Nobody's in here yet.",WHITE);
            for (n=0,y=486;n<GHOSTS&&y<512;n++) {
                if (!world.ghost[n].used) { continue; }
                name[0]='\0';text_add(name,"@ ");text_add(name,ghost_whys[world.ghost[n].why]);text_add(name,".");t[0]='\0';world_story(t,name,world.ghost[n].rec,world.ghost[n].about,XNOTHING,0);gfx_draw_raw(UILEFT,y,t,CYAN);y+=12;
            }
            page_buttons();
        }
        pick=wait_for_pick("Whose stone? ",STONES+3,ans);
        if (pick==1) { return; }
        if (pick==2) { if (count==STONES) { skip+=STONECOLS; } }
        else if (pick==3) { skip=bigger(skip-STONECOLS,0); }
        else if (pick-4<count) { record_page(g,list[pick-4],ans); }
    }
}

/* a card with a face on it, or a question mark. Returns where the string goes */
void gui_card(int x,int y,int rec,int known,const char* what) {
    int i=spot_of(rec);
    gfx_rect_fill(x,y,132,58,COLRGB(236,230,210));gfx_rect_fill(x+64,y-3,5,5,RED);
    if (known&&i!=NOBODY) { portrait(x+4,y+8,2,&town.who[i].person,world.now,2);draw_fitted(x+42,y+9,88,person_first(&town.who[i].person,town.who[i].name),BLACK);draw_fitted(x+42,y+21,88,surnames[town.who[i].family],BLACK); }
    else { gfx_draw_big_string(x+12,y+14,"?",4,BLACK);gfx_draw_wrapped(x+42,y+9,11,rec?"Who?":"Nobody else",BLACK); }
    gfx_draw_raw(x+4,y+48,what,RED);
}
void secrets_menu(struct game* g,int* ans) {
    int n,k,y,pick,shown;
    char t[300];
    for (;;) {
        gui_basic_utils(g->money,g->year);print_text("\n=== Secrets ===\n1-Back\n");
        if (gfx_ready()) { ui_screen("Secrets",GOLD);gfx_rect_fill(UILEFT,UITOP-4,740,404,COLRGB(170,124,78));gfx_rect(UILEFT,UITOP-4,740,404,COLRGB(104,70,40)); }
        for (n=0,shown=0,y=UITOP+8;n<SCHEMES;n++) {
            const struct scheme *s=&world.scheme[n];
            if (!s->used||s->known<15||shown>=4) { continue; }
            shown++;t[0]='\0';
            if (s->known>=50) { world_story(t,scheme_table[s->kind].plan,s->boss,s->target,XNOTHING,0); } else { world_story(t,"Somebody's up to something, and it's about @.",s->target,0,XNOTHING,0); }
            print_text(t);print_text("\n");
            if (!gfx_ready()) { continue; }
            for (k=0;k<2;k++) { gfx_line(UILEFT+64,y+k,UILEFT+214,y+k,RED);gfx_line(UILEFT+214,y+k,UILEFT+364,y+k,RED); }
            gui_card(UILEFT+12,y,s->boss,s->known>=50,"Plan");gui_card(UILEFT+162,y,s->helper,s->known>=70||!s->helper,"Help");gui_card(UILEFT+312,y,s->target,1,"Target");
            gfx_rect_fill(UILEFT+440,y,288,58,COLRGB(236,230,210));k=gfx_draw_wrapped(UILEFT+446,y+6,34,t,BLACK);
            t[0]='\0';text_add(t,"Since ");text_add_int(t,s->year);text_add(t,". The town knows ");text_add_int(t,s->known);text_add(t,"%");gfx_draw_raw(UILEFT+446,y+46,t,RED);
            y+=78;
        }
        if (gfx_ready()) {
            if (!shown) { gfx_rect_fill(UILEFT+230,UITOP+60,280,40,COLRGB(236,230,210));gfx_draw_wrapped(UILEFT+240,UITOP+68,32,"You haven't heard anything. That's when you should worry.",BLACK); }
            /* the last few that came out or came true */
            y=UITOP+326;gfx_draw_raw(UILEFT+12,y,"It all comes out",WHITE);y+=14;
            for (n=world.deeds-1,k=0;n>=bigger(world.deeds-DEEDS,0)&&k<4&&y<UITOP+384;n--) {
                const struct deed *d=deed_at(n);
                if (d->kind<DEEDSCHEME||d->kind>=DEEDCAUGHT+SCHEMEKINDS) { continue; }
                t[0]='\0';text_add_int(t,d->year);text_add(t,"  ");copied_deed(t,d->kind,d->a,d->b,d->thing);y=gfx_draw_wrapped(UILEFT+12,y,89,t,d->kind>=DEEDCAUGHT?BLACK:COLRGB(120,20,20))+1;k++;
            }
            gfx_draw_raw(UILEFT,474,"At 100% everybody knows and somebody goes to jail. Friends come by and tell you more.",GRAY);
            add_button(UILEFT,524,140,30,"Back",1,0,0);
        }
        pick=wait_for_pick("Back? ",1,ans);
        if (pick==1) { return; }
    }
}

/* ═══ the yard, debts and ideas ═════════════════════════════════════════ */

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
            t[0]='\0';text_add(t,"$");text_add_int(t,sum);text_add(t," owed in all. ");text_add_int(t,world.failed);text_add(t," couldn't pay this year.");if (world.panic) { text_add(t," Last panic: ");text_add_int(t,world.panic); }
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

/* ═══ what's going on ═══════════════════════════════════════════════════ */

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

/* ═══ the town view ═════════════════════════════════════════════════════ */

#define TOWNROW 47
void town_menu(struct game* g,int* ans) {
    int n,y,at,pick,rows=20;
    char t[TOWNLOGLEN+20],label[60];
    const char *labels[20],*notes[20];
    for (;;) {
        copy_string(label,social_now(g->year)->name);
        labels[0]="Back";labels[1]=label;labels[2]="Town hall";labels[3]="People in town";labels[4]="The town's book";
        labels[5]="Who lives here";labels[6]="Barn & seeds";labels[7]="Land & loans";labels[8]="Sickness";labels[9]="Legends";labels[10]="Woods & river";labels[11]="The county";labels[12]="The streets";
        labels[13]="Go somewhere";labels[14]="The paper";labels[15]="You, inside";labels[16]="The graveyard";labels[17]="Secrets";labels[18]="The yard";labels[19]="What people know";notes[18]="And who owes who";notes[19]="Some of it's true";notes[16]="Who stayed for good";notes[17]="Who's up to something";
        notes[0]="";notes[1]=house.evening?"You already went out":life.social_year==g->year?"One of these a year":"4% less crops";
        notes[2]="The mayor, the laws";notes[3]="Friends and feuds";
        notes[4]="What happened when";notes[5]="Where they came from";
        notes[6]="Save crops and seeds";notes[7]="Insurance and gold";
        notes[8]="What's going around";notes[9]="Everybody ever";notes[10]="Who eats who";
        notes[11]="Who hates you";notes[12]="And what's going on";notes[13]="Bring three friends";
        notes[14]="Says the editor";notes[15]="What you want";
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Town ===\n");
        for (n=0;n<rows;n++) { print_int(n+1);print_text("-");print_text(labels[n]);print_text("  ");print_text(notes[n]);print_text("\n"); }
        if (gfx_ready()) {
            ui_screen("Town",GOLD);town_bunting(g->year);
            for (n=0;n<rows;n++) {
                add_button(UILEFT+n%2*184,UITOP-4+n/2*TOWNROW,180,24,(char*)labels[n],n+1,0,n==1&&!house.evening&&!house.bond&&life.social_year!=g->year);
                gfx_draw_wrapped(UILEFT+4+n%2*184,UITOP+n/2*TOWNROW+23,21,notes[n],GRAY);
            }
            town_faces(410,UITOP,town.mayor,g->year);
            t[0]='\0';if (town.mayor==TOWNYOU) { text_add(t,"You're the mayor"); } else if (town.mayor==NOBODY) { text_add(t,"There's no mayor right now"); } else { text_add(t,town_word(SAYMAYOR,g->year));text_add(t," ");add_resident(t,town.mayor); }
            gfx_draw_raw(472,UITOP+4,t,WHITE);
            gfx_draw_raw(472,UITOP+20,standing_word(),GOLD);
            t[0]='\0';for (n=0,at=0;n<TOWNSPOTS;n++) { at+=town.who[n].used&&town.who[n].foe>n; }
            text_add_int(t,at);text_add(t,at==1?" feud going on":" feuds going on");gfx_draw_raw(472,UITOP+36,t,at?ORANGE:GRAY);
            t[0]='\0';town_greeting(t,g->year);gfx_draw_raw(472,UITOP+52,t,CYAN);
            gfx_draw_string(410,UITOP+74,"Lately",GOLD);
            y=UITOP+92;
            for (n=0;n<8&&y<480;n++) {
                at=town.log_count-1-n;if (at<0) { break; }
                t[0]='\0';text_add_int(t,town_line_at(at)->year);gfx_draw_raw(410,y,t,GRAY);
                y=gfx_draw_wrapped(450,y,40,town_line_at(at)->text,town_line_at(at)->color)+8;
            }
            gfx_draw_wrapped(UILEFT,548,90,town_note,CYAN);
        }
        town_note[0]='\0';
        pick=wait_for_pick("Where to? ",rows,ans);
        switch (pick) {
            case 1: { return; }
            case 2: { social_menu(g,ans);break; }
            case 3: { hall_screen(g,ans);break; }
            case 4: { people_screen(g,ans);break; }
            case 5: { town_book(g,ans);break; }
            case 6: { peoples_screen(g,ans);break; }
            case 7: { barn_menu(g,ans);break; }
            case 8: { land_menu(g,ans);break; }
            case 9: { sick_menu(g,ans);break; }
            case 10: { legends_menu(g,ans);break; }
            case 11: { wild_menu(g,ans);break; }
            case 12: { county_menu(g,ans);break; }
            case 13: { streets_menu(g,ans);break; }
            case 14: { trip_menu(g,ans);break; }
            case 15: { paper_menu(g,ans);break; }
            case 16: { mind_menu(g,ans);break; }
            case 17: { grave_menu(g,ans);break; }
            case 18: { secrets_menu(g,ans);break; }
            case 19: { yard_menu(g,ans);break; }
            default: { ideas_menu(g,ans); }
        }
    }
}

#endif
