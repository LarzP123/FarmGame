#ifndef ANIMALS
#define ANIMALS

/*
Everything about farm animals on one screen, from Animals at the farmhouse: what's in the pens, what's in the pantry,
what everything costs and what it sells for. Animals grow for 7 seasons and then only eat. The butcher pays a little
less for every load of meat you bring him in the same season.
*/

#define ANIMALKINDS 4
#define ANIMALROWS 9
#define GROWSEASONS 7
#define SAWCOST 6
#define ORCHARDCOST 80
#define BUTCHERFULL 10 /* he pays a dollar less after this many portions */

struct animal_info {
    const char* name;
    int cost;       /* dollars in 1800 */
    int feed;       /* dollars every season */
    int weight;     /* portions of meat when it's grown, besides the first one */
    unsigned int color,second;
    const char* about;
    const char* rows[ANIMALROWS];
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct animal_info animal_table[ANIMALKINDS+1]={
    { "Empty",0,0,0,GRAY,GRAY,"", { "","","","","","","","","" } },
    { "Hen",3,0,3,WHITE,RED,"Eats bugs and scraps, so feeding one is free.",
        { "........o...",".......XXo..",".X.....XX...",".XX...XXX...",".XXXXXXXX...","..XXXXXXX...","...XXXXX....",".....o.o....","....oo.oo..." } },
    { "Pig",9,1,8,MAGENTA,BLACK,"Eats anything. Mostly your corn.",
        { "............","..........X.","X..XXXXXXXX.",".XXXXXXXXoXX","..XXXXXXXXXX","..XXXXXXXXX.","..XXXXXXXX..","..XX...XX...","..XX...XX..." } },
    { "Calf",18,1,15,BROWN,WHITE,"Takes a while and turns into a cow.",
        { "..........oo","X.........XX","X.XXXXXXXXXX","XXXooXXXXXXX",".XXoooXXX.XX",".XXXXXXXX...",".XX....XX...",".XX....XX...",".oo....oo..." } },
    { "Camel",110,2,18,GOLD,BROWN,"The Army is done with it. Most of them freeze their first winter.",
        { "....X.....XX","...XXX....XX","..XXXXX..XX.",".XXXXXXXXXX.",".XXXXXXXXX..",".XXXXXXXX...",".X.X..X.X...",".X.X..X.X...",".o.o..o.o..." } }
};
/* End comma spacing override */

void draw_animal(int x,int y,int scale,int kind) {
    int row,col;
    char dot;
    for (row=0;row<ANIMALROWS&&kind>0;row++) {
        for (col=0;animal_table[kind].rows[row][col];col++) {
            dot=animal_table[kind].rows[row][col];
            if (dot!='.') { gfx_rect_fill(x+col*scale,y+row*scale,scale,scale,dot=='X'?animal_table[kind].color:animal_table[kind].second); }
        }
    }
}

int animal_cost(int kind) { return bigger(1,town_dollars(animal_table[kind].cost)); }
int animal_feed(int kind) { return animal_table[kind].feed?bigger(1,town_dollars(animal_table[kind].feed)):0; }

/* what the butcher pays for the next portion */
int meat_price(int year) { return bigger(1,town_dollars(2+((year*4+life.season)/2)%4)*(10-smaller(life.sold/BUTCHERFULL*2,8))/10); }
int meat_worth(int year,int portions) {
    int sold=life.sold,sum=0;
    for (;portions>0;portions--) { sum+=meat_price(year);life.sold++; }
    life.sold=sold;
    return sum;
}
int animal_meat(int kind,int age) {
    static const int growth[]={ 0,25,45,68,83,93,98,100 };
    return (kind&&age>0)?1+animal_table[kind].weight*growth[smaller(age,GROWSEASONS)]/100:0;
}
int empty_pen() {
    int n;
    for (n=0;n<PENS;n++) { if (!life.animal[n]) { return n; } }
    return -1;
}

void earn(struct game* g,int amount,const char* what) {
    char t[120];
    g->money+=amount;t[0]='\0';text_add(t,what);text_add(t," +$");text_add_int(t,amount);town_result(t);
}

void sell_meat(struct game* g,int portions) {
    int worth;
    portions=smaller(portions,life.meat);
    worth=meat_worth(g->year,portions);
    life.meat-=portions;life.sold+=portions;
    earn(g,worth,"Sold meat");
}

void next_season(struct game* g) {
    int n,feed=0;
    char t[120];
    if (life.season<3) {
        life.carry=planned_work_bonus()-house.helper*6;
        house.evening=0;
    }
    life.season++;life.sold=0;
    if (life.meat) { life.meat=bigger(0,life.meat-(life.gear&1?1:3)); }
    for (n=0;n<PENS;n++) {
        if (!life.animal[n]) { continue; }
        life.age[n]++;feed+=animal_feed(life.animal[n]);
        if (life.animal[n]==4&&life.season==1&&rand_range(1,10)<=9) {
            life.animal[n]=0;town_result("The camel did not survive the freeze.");
        }
    }
    if (feed) { g->money-=feed;town_pay(JOBSHOPKEEPERS,feed);book_add("Animal feed",-feed);t[0]='\0';text_add(t,"Animal feed -$");text_add_int(t,feed);town_result(t); }
    if (life.orchard&&life.season==1) {
        int sheltered=life.orchard==2;
        life.orchard=0;
        if (sheltered||rand_range(1,20)==1) { earn(g,145,"Winter oranges"); }
        else { town_result("Frost killed the orange trees."); }
    }
    if (life.ad==1&&rand_range(1,100)<=70) { life.ad=2;town_result("Someone answered the flier. Open Workers to meet them."); }
}

/* "Pig, 3 seasons old. 7 portions now, 9 when it's grown. $21 at the butcher" */
void pen_text(char* t,int n,int year) {
    int kind=life.animal[n],now=animal_meat(kind,life.age[n]);
    t[0]='\0';
    if (!kind) { text_add(t,"Empty");return; }
    text_add(t,animal_table[kind].name);text_add(t,", ");text_add_int(t,life.age[n]);text_add(t,life.age[n]==1?" season old. ":" seasons old. ");
    text_add_int(t,now);text_add(t," portions now, ");text_add_int(t,animal_meat(kind,GROWSEASONS));text_add(t," when it's grown. $");
    text_add_int(t,meat_worth(year,now));text_add(t," at the butcher today.");
}

#define ANSPEN 2
#define ANSBUY (ANSPEN+PENS)
#define ANSSELL (ANSBUY+ANIMALKINDS)
#define ANSSELLSOME (ANSSELL+1)
#define ANSSAW (ANSSELL+2)
#define ANSORCHARD (ANSSELL+3)

void gui_animals(struct game* g) {
    int n,x,y,now,grown,here,room=empty_pen()>=0;
    struct farm *farm;
    char t[160];
    ui_screen("Farm animals",GREEN);
    t[0]='\0';text_add(t,"The butcher pays $");text_add_int(t,meat_price(g->year));
    text_add(t," a portion today. It goes down as you sell and changes with the seasons.");
    gfx_draw_raw(UILEFT,62,t,GOLD);
    for (n=0;n<PENS;n++) {
        int kind=life.animal[n];
        x=UILEFT+n*250;y=82;
        gfx_rect_fill(x,y,240,128,COLRGB(24,40,24));gfx_rect(x,y,240,128,BROWN);
        for (now=0;now<240;now+=20) { gfx_vline(x+now,y+4,y+12,BROWN); }
        gfx_hline(x,x+239,y+7,BROWN);
        if (!kind) { gfx_draw_raw(x+82,y+58,"Empty pen",GRAY);continue; }
        draw_animal(x+12,y+24,4,kind);
        now=animal_meat(kind,life.age[n]);grown=animal_meat(kind,GROWSEASONS);
        gfx_draw_string(x+72,y+22,animal_table[kind].name,WHITE);
        t[0]='\0';text_add(t,"Meat ");text_add_int(t,now);text_add(t," of ");text_add_int(t,grown);gfx_draw_raw(x+72,y+36,t,WHITE);
        gfx_rect_fill(x+72,y+49,150,7,BLACK);gfx_rect_fill(x+72,y+49,150*now/grown,7,now==grown?GREEN:ORANGE);
        t[0]='\0';
        if (now==grown) { text_add(t,"Done growing"); }
        else { text_add_int(t,GROWSEASONS-life.age[n]);text_add(t," seasons to go"); }
        gfx_draw_raw(x+72,y+62,t,now==grown?GREEN:GRAY);
        t[0]='\0';text_add(t,"Worth $");text_add_int(t,meat_worth(g->year,now));text_add(t," today");gfx_draw_raw(x+72,y+76,t,GOLD);
        if (now) { add_button(x+10,y+92,220,30,"Slaughter",ANSPEN+n,0,now==grown); }
        else { gfx_draw_raw(x+72,y+102,"Just got here",GRAY); }
    }
    y=222;
    gfx_draw_big_string(UILEFT,y,"Buy an animal",2,GOLD);
    gfx_draw_raw(UILEFT+230,y+4,room?"The drover brings it to your farm.":"All your pens are full.",room?GRAY:ORANGE);
    y+=24;
    gfx_draw_raw(UILEFT+190,y,"Feed",GRAY);gfx_draw_raw(UILEFT+290,y,"Meat when grown",GRAY);gfx_draw_raw(UILEFT+430,y,"Would sell for",GRAY);
    for (n=1;n<=ANIMALKINDS;n++) {
        y=258+(n-1)*38;
        gfx_rect_fill(UILEFT,y,740,34,NAVY);
        draw_animal(UILEFT+8,y+4,3,n);
        gfx_draw_string(UILEFT+56,y+13,animal_table[n].name,WHITE);
        t[0]='\0';text_add(t,"$");text_add_int(t,animal_cost(n));gfx_draw_raw(UILEFT+120,y+13,t,GOLD);
        t[0]='\0';
        if (animal_feed(n)) { text_add(t,"$");text_add_int(t,animal_feed(n));text_add(t," a season"); } else { text_add(t,"Free"); }
        gfx_draw_raw(UILEFT+190,y+13,t,WHITE);
        grown=animal_meat(n,GROWSEASONS);
        t[0]='\0';text_add_int(t,grown);text_add(t," portions");gfx_draw_raw(UILEFT+290,y+13,t,WHITE);
        t[0]='\0';text_add(t,"$");text_add_int(t,meat_worth(g->year,grown));gfx_draw_raw(UILEFT+430,y+13,t,GREEN);
        add_tip(UILEFT,y,560,34,animal_table[n].name,animal_table[n].about);
        if (room&&g->money>=animal_cost(n)) { t[0]='\0';text_add(t,"Buy ");text_add(t,animal_table[n].name);add_button(UILEFT+580,y+1,156,32,t,ANSBUY+n-1,0,0); }
        else { gfx_draw_raw(UILEFT+590,y+13,room?"Can't afford it":"No room",GRAY); }
    }
    y=418;
    gfx_draw_big_string(UILEFT,y,"Pantry",2,GOLD);
    t[0]='\0';text_add_int(t,life.meat);text_add(t," portions of meat, worth $");text_add_int(t,meat_worth(g->year,life.meat));text_add(t," today.");
    gfx_draw_raw(UILEFT+120,y+4,t,WHITE);
    gfx_draw_raw(UILEFT,y+24,life.gear&1?"Your ice keeps it cold. 1 portion spoils every season.":"3 portions spoil every season. With an ice saw it's only 1, and you can fish in winter.",GRAY);
    if (life.meat) { add_button(UILEFT,460,180,32,"Sell all the meat",ANSSELL,0,0);add_button(UILEFT+190,460,180,32,"Sell 5 portions",ANSSELLSOME,0,0); }
    if (!(life.gear&1)) { t[0]='\0';text_add(t,"Ice saw $");text_add_int(t,SAWCOST);add_button(UILEFT+380,460,170,32,t,ANSSAW,0,0); }
    if (life.orchard) { gfx_draw_raw(UILEFT+572,473,"Orange trees planted",ORANGE); }
    else { t[0]='\0';text_add(t,"Orange trees $");text_add_int(t,ORCHARDCOST);add_button(UILEFT+560,460,180,32,t,ANSORCHARD,0,0); }
    /* the tools in the barn */
    t[0]='\0';
    for (n=0;n<ITEMCOUNT;n++) {
        here=g->items.owned[n];
        for (farm=g->farms;farm!=NULL;farm=farm->next_farm) { here|=(farm->upgrades>>n)&1; }
        if (!here) { continue; }
        if ((int)my_strlen(t)+(int)my_strlen(items_table[n].name)>78) { text_add(t," ...");break; }
        if (t[0]) { text_add(t,", "); }
        text_add(t,items_table[n].name);
    }
    gfx_draw_raw(UILEFT+190,532,"In the barn",GOLD);gfx_draw_wrapped(UILEFT+190,545,68,t[0]?t:"No tools yet. The smith sells them on Market day.",WHITE);
    gfx_draw_raw(UILEFT,506,town_note,CYAN);
    add_button(UILEFT,526,180,32,"Back",1,0,0);
}

void animals_menu(struct game* g,int* ans) {
    int pick,n;
    char t[200];
    town_note[0]='\0';
    for (;;) {
        gui_basic_utils(g->money,g->year);
        if (gfx_present()) { gui_animals(g); }
        t[0]='\0';text_add(t,"\n=== Farm animals ===\nMeat sells for $");text_add_int(t,meat_price(g->year));text_add(t," a portion. Pantry: ");text_add_int(t,life.meat);text_add(t,"\n1-Back\n");print_text(t);
        for (n=0;n<PENS;n++) { print_int(ANSPEN+n);print_text("-Slaughter: ");pen_text(t,n,g->year);print_text(t);print_text("\n"); }
        for (n=1;n<=ANIMALKINDS;n++) {
            t[0]='\0';text_add_int(t,ANSBUY+n-1);text_add(t,"-Buy ");text_add(t,animal_table[n].name);text_add(t," $");text_add_int(t,animal_cost(n));
            text_add(t,", feed $");text_add_int(t,animal_feed(n));text_add(t," a season, ");text_add_int(t,animal_meat(n,GROWSEASONS));text_add(t," portions when grown\n");print_text(t);
        }
        print_int(ANSSELL);print_text("-Sell all the meat, ");print_int(ANSSELLSOME);print_text("-Sell 5, ");print_int(ANSSAW);print_text("-Ice saw $6, ");print_int(ANSORCHARD);print_text("-Orange trees $80\n");
        pick=wait_for_pick("What do you do? ",ANSORCHARD,ans);
        if (pick==1) { return; }
        if (pick<ANSBUY) {
            n=pick-ANSPEN;
            if (!life.animal[n]) { town_result("That pen is empty.");continue; }
            if (!life.age[n]) { town_result("It just got here. Give it a season to grow.");continue; }
            t[0]='\0';text_add_int(t,animal_meat(life.animal[n],life.age[n]));text_add(t," portions of ");
            text_add(t,life.animal[n]==1?"chicken":life.animal[n]==2?"pork":life.animal[n]==3?"beef":"camel");text_add(t," went in the pantry.");
            life.meat=smaller(100,life.meat+animal_meat(life.animal[n],life.age[n]));life.animal[n]=0;town_result(t);
        } else if (pick<ANSSELL) {
            n=empty_pen();
            if (n<0) { town_result("All your pens are full.");continue; }
            if (!town_spend(g,animal_cost(pick-ANSBUY+1),JOBFARMHANDS)) { continue; }
            life.animal[n]=pick-ANSBUY+1;life.age[n]=0;book_rest("Animals bought");
            t[0]='\0';text_add(t,"You bought a ");text_add(t,animal_table[life.animal[n]].name);text_add(t," for $");text_add_int(t,animal_cost(life.animal[n]));text_add(t,". It's in a pen.");town_result(t);
        } else if (pick==ANSSELL||pick==ANSSELLSOME) {
            if (!life.meat) { town_result("There's no meat in the pantry.");continue; }
            sell_meat(g,pick==ANSSELL?life.meat:5);book_rest("Meat sold");
        } else if (pick==ANSSAW) {
            if (life.gear&1) { town_result("You already have an ice saw.");continue; }
            if (town_spend(g,SAWCOST,JOBSHOPKEEPERS)) { life.gear|=1;book_rest("Ice saw");town_result("The ice saw is in the barn. Meat keeps longer and you can fish in winter."); }
        } else if (pick==ANSORCHARD) {
            if (life.orchard) { town_result("You already planted them.");continue; }
            if (!town_spend(g,ORCHARDCOST,JOBSHOPKEEPERS)) { continue; }
            life.orchard=1;book_rest("Orange trees");town_result("You planted orange trees. Everybody in town says you're crazy.");
            if (rand_range(1,12)==1) {
                const char* omen[]={ "Plant by the barn","Try the old spring" };
                if (menu_screen("The drover's dream","He saw golden fruit under snow, beside the warm spring. He insists you plant there.",omen,NULL,2,ans)==2) { life.orchard=2; }
            }
        }
    }
}

#endif
