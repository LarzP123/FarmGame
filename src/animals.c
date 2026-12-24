#ifndef ANIMALS
#define ANIMALS

/*
Everything about farm animals on one screen, from Animals at the farmhouse: what's in the pens, what's in the pantry,
what everything costs and what it sells for. Animals grow for 7 seasons and then only eat. The butcher pays a little
less for every load of meat you bring him in the same season.
*/

#define FARMKINDS 3              /* hens, pigs and calves */
#define EXOTICFIRST 4            /* and from here on they came off a boat */
#define EXOTICS 28
#define ANIMALKINDS ANIMALMOST   /* 3 and 28 */
#define EXOTICSTOCK 6            /* how many the animal dealer brings */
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
    { "Camel",110,2,18,GOLD,BROWN,"The circus is done with it. It bites, and it's not sorry.",
        { "....X.....XX","...XXX....XX","..XXXXX..XX.",".XXXXXXXXXX.",".XXXXXXXXX..",".XXXXXXXX...",".X.X..X.X...",".X.X..X.X...",".o.o..o.o..." } },
    { "Llama",60,1,8,COLRGB(230,220,200),BROWN,"It hums. It spits when you hum back.",
        { "..........X.",".........XXX","..........X.","..XXXXXXXXX.",".XXXXXXXXXX.",".XXXXXXXXX..","..X.X..X.X..","..X.X..X.X..","..o.o..o.o.." } },
    { "Ostrich",45,1,7,COLRGB(90,80,90),COLRGB(240,180,160),"Faster than your horse. It knows.",
        { ".........oo.",".........o..",".........o..","..XXXXX..o..",".XXXXXXXXo..","..XXXXXXX...","....o.o.....","....o..o....","...oo.oo...." } },
    { "Peacock",12,0,2,COLRGB(40,120,200),COLRGB(60,190,110),"It screams at four in the morning, and then it's beautiful.",
        { "..o.o.o.o...",".ooooooooo..","ooooooooooo.","ooooXoooooo.",".oooXXooooo.","...XXXX.....","....XX......","....XX......","...X..X....." } },
    { "Elephant",400,9,60,COLRGB(150,150,165),WHITE,"It remembers what you said about it.",
        { "...XXXXXX...","..XXXXXXXXX.",".XXXXXXXXXXX",".XXXXXXXX.XX",".XXXXXXXXoXX",".XXXXXXXX..X",".XX.XX.XX..X",".XX.XX.XX..X",".XX.XX.XX.XX" } },
    { "Giraffe",320,6,40,COLRGB(230,180,70),BROWN,"It eats the top of the barn.",
        { "........oXX.","........XXX.","........Xo..",".......oX...","..XoXXXXX...",".XXXoXXoX...",".XoXXXXX....",".X.X..X.X...",".o.o..o.o..." } },
    { "Zebra",140,2,16,WHITE,BLACK,"You can't put a saddle on it. People have tried, and there's a list.",
        { ".........o.X","........oXXX","..XoXoXoXXoX",".oXoXoXoXo..","o.XoXoXoX...","..XoXoXoX...","..X.X..X.X..","..o.o..o.o..","..X.X..X.X.." } },
    { "Kangaroo",70,1,9,COLRGB(190,120,70),COLRGB(230,190,150),"It hit the mailman. The mailman says it was fair.",
        { "......X.X...","......XXX...","......XXXX..",".....XXX....","....XXXoX...","...XXXoo....","X..XXXX.....",".XXXXXX.....","....XXXXX..." } },
    { "Monkey",25,1,2,COLRGB(130,80,45),COLRGB(240,200,160),"It's learned how the door works, and the stove.",
        { "....XXXX....","...XooooX...","...XoXoXX...","....ooo.....","X..XXXXX....","X.XXoooXX...","X.X.XXX.X...",".XX.X.X.....","...XX.XX...." } },
    { "Parrot",9,0,1,COLRGB(220,40,40),COLRGB(250,210,60),"It used to live with a sailor. Send the children out first.",
        { "....XXXX....","...XXWXoo...","...XXXXXo...","...XXXX.....","..oXXXXX....","..ooXXXX....","...oXXX.....","....XX......","....XX......" } },
    { "Tiger",220,8,14,COLRGB(240,140,40),BLACK,"It's a big cat, and you're a slow mouse.",
        { "............",".........X.X","XX.......XXX",".X.XoXoXXoXX","..XXoXoXoXXX","..XXoXoXoXX.","..XXXXXXXX..","..XX....XX..","..XX....XX.." } },
    { "Lion",240,8,14,COLRGB(220,170,80),COLRGB(130,70,30),"It sleeps twenty hours a day, and you don't, anymore.",
        { "........ooo.",".......ooooo","o......oXXXo",".X.XXXXoXXXo","..XXXXXoooo.","..XXXXXXoo..","..XXXXXXX...","..XX....XX..","..XX....XX.." } },
    { "Rhino",350,7,50,COLRGB(130,130,130),WHITE,"It can't see well, so it runs first and then finds out.",
        { "............","..........o.","..XXXXX...oo",".XXXXXXXXXXo","XXXXXXXXXXXX",".XXXXXXXXXXX",".XXXXXXXX...",".XX.XX.XX...",".XX.XX.XX..." } },
    { "Hippo",330,8,48,COLRGB(150,110,140),COLRGB(250,190,200),"It lives in your pond. It's its pond.",
        { "............",".......X.X..","..XXXXXXXXX.",".XXXXXXXXXXX","XXXXXXXXXXXX","XXXXXXXXoooo",".XXXXXXXXXX.",".XX.XX.XX...",".XX.XX.XX..." } },
    { "Penguin",30,1,3,COLRGB(40,40,60),WHITE,"It loves the winter. In July it sits in the well.",
        { "....XXX.....","...XXoXX....","...XXXXYY...","...XooXX....","..XXoooXX...","..XXoooXX...","...XoooX....","....ooo.....","...YY.YY...." } },
    { "Tortoise",40,0,6,COLRGB(90,130,60),COLRGB(170,160,90),"It's 140 years old and it's met better farmers.",
        { "............","............","...XXXXX....","..XXoXoXX...",".XXoXoXoXX..",".XXXXXXXXXoo",".ooooooooooo","..oo...oo...","............" } },
    { "Alligator",35,2,10,COLRGB(60,110,60),WHITE,"It hasn't moved since Tuesday. Don't check.",
        { "............","............","............","...X.X.X....","..XXXXXXXXX.","XXXXXXXXXXXX",".XXXXXXXooo.","..XX...XX...","............" } },
    { "Yak",90,1,20,COLRGB(70,50,40),COLRGB(200,190,170),"It's a cow that's given up on being looked at.",
        { "............",".........o.o",".XXXXXXXXooo","XXXXXXXXXXXX","XXXXXXXXXXXX","XXXXXXXXXXX.","XXXXXXXXX...","X.XX.XX.X...","..XX.XX....." } },
    { "Reindeer",55,1,12,COLRGB(150,110,80),COLRGB(230,215,190),"The kids ask it questions about its job.",
        { ".......o.o.o",".......oo.oo","........ooo.",".........XX.","..XXXXXXXXXX",".XXXXXXXXo..","..XXXXXXX...","..X.X..X.X..","..X.X..X.X.." } },
    { "Walrus",180,7,40,COLRGB(150,100,80),WHITE,"It smells like the whole sea, all at once.",
        { "............","......XXXX..",".....XXXXXX.","....XXXXXXXX","...XXXXXoXo.","..XXXXXXoXo.",".XXXXXXXXX..","XXXXXXXXXXX.","XX.XX...XX.." } },
    { "Polar bear",260,8,30,WHITE,BLACK,"The butcher won't deliver anymore.",
        { "............",".........X.X","..XXXXXXXXXX",".XXXXXXXXXXo",".XXXXXXXXXX.",".XXXXXXXXX..",".XXX..XXX...",".XX....XX...",".XX....XX..." } },
    { "Flamingo",28,1,3,COLRGB(250,130,160),BLACK,"It stands on one leg and waits. Nobody knows for what.",
        { ".......XX...","......X.Xo..","......X.....",".......X....","...XXXXX....","..XXXXXX....","....X.......","....X.......","....XX......" } },
    { "Python",20,0,2,COLRGB(110,120,50),COLRGB(210,190,90),"It ate in March. It'll eat again when it's ready.",
        { "............",".......XXX..",".......XoXXR",".......XX...","..XoXoXoX...",".Xo.....oX..",".XoXoXoXoX..","..XoXoXoXX..","...........X" } },
    { "Anteater",65,1,7,COLRGB(100,90,90),WHITE,"You don't have ants anymore. You didn't mind the ants.",
        { "............","XX..........","XXX.XXXXX...","XXXXXXXXXX..",".XXXXoooXXX.","..XXXXXX.XXX","..XX.XX....X","..XX.XX.....","............" } },
    { "Sloth",35,0,3,COLRGB(150,130,100),COLRGB(230,210,180),"It started coming over to say hello last spring.",
        { "BBBBBBBBBBBB","..X.....X...","..X.....X...","..XX...XXoo.","..XXXXXXooXo","...XXXXXXoo.","....XXXX....","............","............" } },
    { "Armadillo",10,0,2,COLRGB(160,140,130),COLRGB(220,190,170),"It rolls into a ball, and then it rolls into the road.",
        { "............","............","...XXXXX....","..XoXoXoX.o.",".XXoXoXoXXoo","XXXXXXXXXXXo",".o.oo..oo...","............","............" } },
    { "Porcupine",8,0,2,COLRGB(90,80,70),WHITE,"The dog has met it four times.",
        { "............","..o.o.o.o...",".oXoXoXoXo..","oXoXoXoXoX..",".XXXXXXXXXX.","oXXXXXXXXXXX","..XX...XX...","............","............" } },
    { "Octopus",15,1,1,COLRGB(200,70,110),WHITE,"It came in a barrel. It got out of the barrel, and back in, and put the lid on.",
        { "....XXXX....","...XXXXXX...","...XoXXoX...","...XXXXXX...","..XXXXXXXX..",".X.X.XX.X.X.",".X.X.XX.X.X.","X..X.XX.X..X","..X..X.X..X." } }
};
/* out of 100, how likely a winter here is too much for them */
const int exotic_winter[EXOTICS]={ 72,6,35,12,22,45,30,28,48,18,16,30,26,38,0,10,55,1,1,4,0,50,60,40,52,30,2,44 };
/* End comma spacing override */

const char* horse_rows[ANIMALROWS]={ ".........oX.","........ooXX",".......ooXXX","XXXXXXXXXX.X","XXXXXXXXXX..","oXXXXXXXX...","o.XX...XX...",".XX.....XX..",".oo.....oo.." };
/* the horses aren't in a pen. They're out working */
void draw_horse(int x,int y,int scale) {
    int row,col;
    for (row=0;row<ANIMALROWS;row++) { for (col=0;horse_rows[row][col];col++) { if (horse_rows[row][col]!='.') { gfx_rect_fill(x+col*scale,y+row*scale,scale,scale,horse_rows[row][col]=='X'?COLRGB(150,90,50):COLRGB(70,45,30)); } } }
}
void draw_animal(int x,int y,int scale,int kind) {
    int row,col;
    char dot;
    for (row=0;row<ANIMALROWS&&kind>0;row++) {
        for (col=0;animal_table[kind].rows[row][col];col++) {
            dot=animal_table[kind].rows[row][col];
            if (dot!='.') { gfx_rect_fill(x+col*scale,y+row*scale,scale,scale,dot=='X'?animal_table[kind].color:dot=='Y'?ORANGE:dot=='W'?WHITE:dot=='R'?RED:dot=='B'?BROWN:animal_table[kind].second); }
        }
    }
}

/* "a camel" */
void animal_low(char* text,int kind) {
    const char* name=animal_table[kind].name;
    text_add_char(text,(char)(name[0]>='A'&&name[0]<='Z'?name[0]+32:name[0]));text_add(text,name+1);
}
const char* vowel_word(const char* name) { return name[0]=='A'||name[0]=='E'||name[0]=='I'||name[0]=='O'||name[0]=='U'?"an":"a"; }
int is_exotic(int kind) { return kind>=EXOTICFIRST; }
/* what the dealer has this season */
int exotic_stock(int year,int n) { return EXOTICFIRST+((year*4+life.season)*5+n)*11%EXOTICS; }
/* people pay a penny to look over the fence, and after a few animals they've seen it */
int exotic_gate() {
    int n,sum=0,count=0;
    for (n=0;n<PENS;n++) { if (is_exotic(life.animal[n])) { sum+=animal_table[life.animal[n]].cost*5/(++count); } }
    return town_dollars(sum)/100;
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
/* ─── what an animal is made of. The same 12 spots a seed has, and they mean size, health and what it gives you ── */

const char* pen_names[PENNAMES]={ "Button","Duchess","Gravy","Pickles","Old Tom","Sunday","Biscuit","Mud","Queenie","Turnip","Mister","Boots","Clover","Governor","Dumpling","Pearl",
    "Trouble","Moses","Peaches","Bucket","Lady","Whistle","Smokey","Tuesday","Butter","General","Plum","Noodle","Judge","Freckles","Hobo","Hazel" };
#define ANIMALTRAITS 3
const char* animal_traits[ANIMALTRAITS]={ "Size","Health","Eggs, milk & babies" };

/* percent of a plain one's meat */
int beast_size(const struct seed* s) { return keep_between(100+(seed_sum(s,SEEDYIELD)-3)*8+(seed_mixed(s)-5)*2,60,155); }
/* out of 100, how likely the winter gets it */
int beast_winter(int kind,const struct seed* s) { return is_exotic(kind)?keep_between(exotic_winter[kind-EXOTICFIRST]-(seed_sum(s,SEEDDRY)-3)*(exotic_winter[kind-EXOTICFIRST]>9?5:0),0,95):bigger(5-seed_sum(s,SEEDDRY),0); }
/* out of 100 every season, for a grown female */
int beast_gives(int kind,const struct seed* s) { return kind==1||kind==3?seed_sum(s,SEEDTOUGH)*9+10:0; }
/* the judge adds it all up. A plain one gets about 40 out of 100 */
int beast_points(const struct seed* s) { return (seed_sum(s,0)*2+seed_sum(s,1)+seed_sum(s,2)+seed_mixed(s)/2)*100/38; }
/* somebody breeds for years, so the ones for sale get a little better too */
struct seed market_beast(int year,int better) {
    struct seed s;
    int n;
    s.side[0]=new_seed_side();s.side[1]=new_seed_side();
    for (n=0;n<(year-1800)/30+better;n++) { s.side[rand_range(0,1)]|=1<<rand_range(0,SEEDLOCI*SEEDTRAITS-1); }
    return s;
}

int animal_meat(int kind,int age) {
    static const int growth[]={ 0,25,45,68,83,93,98,100 };
    return (kind&&age>0)?1+animal_table[kind].weight*growth[smaller(age,GROWSEASONS)]/100:0;
}
int pen_meat(int n,int age) { int plain=animal_meat(life.animal[n],age);return plain?bigger(plain*beast_size(&life.pen_seed[n])/100,1):0; }
int grown_age(int kind) { return kind==1?2:kind==2?3:4; }
int pen_grown(int n) { return life.animal[n]&&life.age[n]>=grown_age(life.animal[n]); }

void fill_pen(int n,int kind,const struct seed* s,int female) {
    int i,tries;
    life.animal[n]=kind;life.age[n]=0;life.pen_seed[n]=*s;life.pen_female[n]=female;life.pen_due[n]=0;
    for (tries=0;tries<20;tries++) {
        life.pen_name[n]=rand_range(0,PENNAMES-1);
        for (i=0;i<PENS;i++) { if (i!=n&&life.animal[i]&&life.pen_name[i]==life.pen_name[n]) { break; } }
        if (i==PENS) { break; }
    }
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

const char* beast_word(int n) {
    /* Begin comma spacing override so lots of rows fit on a line */
    const char* words[FARMKINDS+1][2]={ { "","" }, { "rooster","hen" }, { "boar","sow" }, { "bull","cow" } };
    /* End comma spacing override */
    static char low[24];
    if (is_exotic(life.animal[n])) { low[0]='\0';animal_low(low,life.animal[n]);return low; }
    return words[life.animal[n]][life.pen_female[n]!=0];
}

/* the babies come. The best ones stay as long as there are pens, and the neighbors buy the rest */
void litter(struct game* g,int mother) {
    struct seed young[8],swap;
    int n,k,kind=life.animal[mother],count,kept=0,lost=0,money=0,pen;
    char t[200];
    const char* called[FARMKINDS+1]={ "","chicks","piglets","calves" };
    count=kind==1?3+seed_sum(&life.pen_seed[mother],SEEDTOUGH)/3:kind==2?2+seed_sum(&life.pen_seed[mother],SEEDTOUGH)/2:rand_range(1,100)<=4+seed_sum(&life.pen_seed[mother],SEEDTOUGH)*3?2:1;
    for (n=0;n<count;) {
        young[n]=cross_seeds(&life.pen_seed[mother],&life.pen_mate[mother]);
        /* the same family over and over, and some of them come out wrong */
        if (seed_mixed(&young[n])<=2&&rand_range(1,3)==1) { count--;lost++; } else { n++; }
    }
    for (n=0;n<count;n++) { for (k=n+1;k<count;k++) { if (beast_points(&young[k])>beast_points(&young[n])) { swap=young[n];young[n]=young[k];young[k]=swap; } } }
    for (n=0;n<count;n++) {
        pen=empty_pen();
        if (pen>=0) { fill_pen(pen,kind,&young[n],rand_range(0,1));kept++; }
        else {
            /* the neighbors only need so many, and the butcher sees them too */
            money+=animal_table[kind].cost*beast_points(&young[n])*(10-smaller(life.sold/BUTCHERFULL*2,8));life.sold+=4;
        }
    }
    money=town_dollars(money/1500);
    t[0]='\0';text_add(t,pen_names[life.pen_name[mother]]);
    if (!count) { text_add(t," lost them all. Both sides of that family are the same family."); }
    else {
        text_add(t," had ");text_add_int(t,count);text_add(t," ");text_add(t,count==1&&kind==3?"calf":called[kind]);text_add(t,". ");
        text_add_int(t,kept);text_add(t,kept==1?" is in your pens":" are in your pens");
        if (count>kept&&!money) { text_add(t," and the rest went to the neighbors, who didn't ask for them"); }
        else if (count>kept) { text_add(t," and the rest sold for $");text_add_int(t,money); }
        text_add(t,".");if (lost) { text_add(t," ");text_add_int(t,lost);text_add(t," came out wrong."); }
    }
    if (money) { g->money+=money;town_pay(JOBFARMHANDS,-money);book_add("Young animals sold",money); }
    town_result(t);
}

void next_season(struct game* g) {
    int n,feed=0;
    char t[120];
    if (life.season<3) {
        life.carry=keep_between(life.carry+evening_work(),-60,30); /* the rest of the bonus gets added at the harvest */
        house.evening=0;
    }
    life.season++;life.sold=0;
    if (life.meat) { life.meat=bigger(0,life.meat-(life.gear&1?1:3)); }
    for (n=0;n<PENS;n++) {
        if (!life.animal[n]) { continue; }
        life.age[n]++;feed+=animal_feed(life.animal[n]);
        if (life.season==1&&rand_range(1,100)<=beast_winter(life.animal[n],&life.pen_seed[n])) {
            t[0]='\0';text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n));text_add(t," did not survive the freeze.");
            life.animal[n]=0;town_result(t);continue;
        }
        if (life.pen_female[n]&&pen_grown(n)&&rand_range(1,100)<=beast_gives(life.animal[n],&life.pen_seed[n])) { life.meat=smaller(100,life.meat+1); }
        if (life.pen_due[n]&&--life.pen_due[n]==0) { litter(g,n); }
    }
    if (life.season==3&&horse_help()) {
        feed+=(freight.horses-2)*bigger(1,town_dollars(2));life.carry=keep_between(life.carry+horse_help(),-60,30);
        t[0]='\0';text_add(t,"Your extra horses pulled a second plow: ");text_add_int(t,horse_help());text_add(t,"% more crops.");town_result(t);
    }
    if (life.season==3&&(n=exotic_gate())>0) { g->money+=n;town_pay(JOBSHOPKEEPERS,-n);book_add("Pennies to see the animals",n);t[0]='\0';text_add(t,"People paid to look at your animals. +$");text_add_int(t,n);town_result(t); }
    if (feed) { g->money-=feed;town_pay(JOBSHOPKEEPERS,feed);book_add("Animal feed",-feed);t[0]='\0';text_add(t,"Animal feed -$");text_add_int(t,feed);town_result(t); }
    if (life.orchard&&life.season==1) {
        int sheltered=life.orchard==2;
        life.orchard=0;
        if (sheltered||rand_range(1,20)==1) { earn(g,145,"Winter oranges"); }
        else { town_result("Frost killed the orange trees."); }
    }
    if (life.ad==1&&rand_range(1,100)<=70) { life.ad=2;town_result("Someone answered the flier. Open Workers to meet them."); }
}

/* "Gravy the sow, 3 seasons old. 7 portions now, 9 when it's grown. $21 at the butcher" */
void pen_text(char* t,int n,int year) {
    int kind=life.animal[n],now=pen_meat(n,life.age[n]);
    t[0]='\0';
    if (!kind) { text_add(t,"Empty");return; }
    text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n));text_add(t,", ");text_add_int(t,life.age[n]);text_add(t,life.age[n]==1?" season old. ":" seasons old. ");
    text_add_int(t,now);text_add(t," portions now, ");text_add_int(t,pen_meat(n,GROWSEASONS));text_add(t," when it's grown. $");
    text_add_int(t,meat_worth(year,now));text_add(t," at the butcher today.");
}

/* both strands, one over the other. Green is a good copy. Two different ones over each other is a mixed spot */
void beast_strands(int x,int y,const struct seed* s) {
    const unsigned int colors[SEEDTRAITS]={ GREEN,CYAN,GOLD };
    int n,i,at;
    for (n=0;n<SEEDLOCI*SEEDTRAITS;n++) {
        at=x+n*15+(n/SEEDLOCI)*14;
        for (i=0;i<2;i++) { gfx_rect_fill(at,y+i*13,12,10,(s->side[i]>>n)&1?colors[n/SEEDLOCI]:NAVY);gfx_rect(at,y+i*13,12,10,GRAY); }
    }
}

void slaughter(int n) {
    char t[160];
    int meat=pen_meat(n,life.age[n]);
    t[0]='\0';text_add_int(t,meat);text_add(t," portions of ");
    text_add(t,life.animal[n]==1?"chicken":life.animal[n]==2?"pork":life.animal[n]==3?"beef":beast_word(n));text_add(t," went in the pantry. Goodbye, ");text_add(t,pen_names[life.pen_name[n]]);text_add(t,".");
    life.meat=smaller(100,life.meat+meat);life.animal[n]=0;life.pen_due[n]=0;town_result(t);
}

int stud_fee(int kind,int champion) { return bigger(1,town_dollars(animal_table[kind].cost*(champion?90:25)/100)); }

/* one animal: what it's made of, and who it could have babies with */
#define PENCHOICES 12
void pen_page(struct game* g,int n,int* ans) {
    int pick,i,k,count,does[PENCHOICES],mate[PENCHOICES],kind,y,live;
    char t[300],labels[PENCHOICES][60];
    struct seed *s=&life.pen_seed[n],father;
    unsigned int color;
    for (;;) {
        kind=life.animal[n];if (!kind) { return; }
        live=is_exotic(kind)?animal_cost(kind)/2:bigger(1,animal_cost(kind)*beast_points(s)*smaller(life.age[n]+2,8)/400);
        count=0;
        copy_string(labels[count],"Back");does[count++]=0;
        if (life.age[n]) { copy_string(labels[count],"Slaughter, ");text_add_int(labels[count],pen_meat(n,life.age[n]));text_add(labels[count]," meat");does[count++]=1; }
        copy_string(labels[count],"Sell alive $");text_add_int(labels[count],live);does[count++]=2;
        if (!is_exotic(kind)&&life.pen_female[n]&&pen_grown(n)&&!life.pen_due[n]) {
            for (i=0;i<PENS;i++) {
                if (life.animal[i]!=kind||life.pen_female[i]||!pen_grown(i)) { continue; }
                copy_string(labels[count],"Breed with ");text_add(labels[count],pen_names[life.pen_name[i]]);mate[count]=i;does[count++]=3;
            }
            copy_string(labels[count],"The neighbor's $");text_add_int(labels[count],stud_fee(kind,0));does[count++]=4;
            copy_string(labels[count],"A prize one $");text_add_int(labels[count],stud_fee(kind,1));does[count++]=5;
        }
        gui_basic_utils(g->money,g->year);
        print_text("\n=== ");print_text(pen_names[life.pen_name[n]]);print_text(" ===\n");pen_text(t,n,g->year);print_text(t);print_text("\n");
        for (i=0;i<count;i++) { print_int(i+1);print_text("-");print_text(labels[i]);print_text("\n"); }
        if (gfx_ready()) {
            ui_screen("Farm animals",GREEN);
            gfx_rect_fill(UILEFT,62,150,110,COLRGB(24,40,24));gfx_rect(UILEFT,62,150,110,BROWN);draw_animal(UILEFT+15,72,10,kind);
            t[0]='\0';text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n));gfx_draw_big_string(196,64,t,2,GOLD);
            pen_text(t,n,g->year);y=gfx_draw_wrapped(196,90,71,t,WHITE)+6;
            if (life.pen_due[n]) { t[0]='\0';text_add(t,"Babies in ");text_add_int(t,life.pen_due[n]);text_add(t,life.pen_due[n]==1?" season.":" seasons.");gfx_draw_raw(196,y,t,GREEN); }
            else if (is_exotic(kind)) { copy_string(t,"There isn't another ");text_add(t,beast_word(n));text_add(t," in the state, so no babies.");gfx_draw_raw(196,y,t,GRAY); }
            else if (!pen_grown(n)) { t[0]='\0';text_add(t,"Old enough for babies in ");text_add_int(t,grown_age(kind)-life.age[n]);text_add(t,grown_age(kind)-life.age[n]==1?" season.":" seasons.");gfx_draw_raw(196,y,t,GRAY); }
            else if (!life.pen_female[n]) { gfx_draw_raw(196,y,"Click a female to breed them.",GRAY); }
            else { gfx_draw_raw(196,y,"Old enough for babies. Pick a father.",GREEN); }
            t[0]='\0';text_add(t,"The fair would give it ");text_add_int(t,beast_points(s));text_add(t," points out of 100");gfx_draw_raw(196,y+16,t,GOLD);
            gfx_draw_raw(UILEFT,192,"What it's made of",GOLD);
            for (i=0;i<ANIMALTRAITS;i++) { gfx_draw_raw(230+i*74,192,i==2?"Gives":animal_traits[i],i==0?GREEN:i==1?CYAN:GOLD); }
            gfx_draw_raw(UILEFT,210,"From its mother",GRAY);gfx_draw_raw(UILEFT,223,"From its father",GRAY);
            beast_strands(230,208,s);
            for (i=0;i<ANIMALTRAITS;i++) {
                k=seed_sum(s,i);color=k>=5?GREEN:k>=3?WHITE:ORANGE;
                gfx_draw_raw(UILEFT,246+i*14,animal_traits[i],WHITE);
                gfx_rect_fill(230,246+i*14,160,8,NAVY);gfx_rect_fill(230,246+i*14,k*20,8,color);
                t[0]='\0';
                if (i==0) { text_add_int(t,beast_size(s));text_add(t,"% of a plain one's meat"); }
                else if (i==1) { text_add_int(t,beast_winter(kind,s));text_add(t,"% likely to die in a winter"); }
                else if (beast_gives(kind,s)) { text_add(t,life.pen_female[n]?"":"Daughters: ");text_add_int(t,beast_gives(kind,s));text_add(t,"% for 1 portion a season"); } else { text_add(t,"More babies"); }
                gfx_draw_raw(400,246+i*14,t,color);
            }
            t[0]='\0';text_add_int(t,seed_mixed(s));text_add(t," of 12 spots are mixed. ");
            text_add(t,seed_mixed(s)<=3?"That's low. The same family over and over makes small, sick babies.":"Mixed spots make it bigger. A father from somewhere else mixes more.");
            gfx_draw_raw(UILEFT,292,t,seed_mixed(s)<=3?ORANGE:GRAY);
            for (i=0;i<count;i++) {
                y=316+(i/2)*40;
                add_button(UILEFT+(i%2)*250,y,240,32,labels[i],i+1,0,0);
            }
            gfx_draw_raw(UILEFT,506,town_note,CYAN);
            ui_hint("Babies get one strand from each side, mixed up. A bad copy can hide under a good one.");
        }
        pick=wait_for_pick("What do you do? ",count,ans)-1;*ans=0;
        town_note[0]='\0';
        if (does[pick]==0) { return; }
        if (does[pick]==1) { slaughter(n);return; }
        if (does[pick]==2) {
            t[0]='\0';text_add(t,"You sold ");text_add(t,pen_names[life.pen_name[n]]);text_add(t," for $");text_add_int(t,live);text_add(t,". It looked back once.");
            life.animal[n]=0;g->money+=live;town_pay(JOBFARMHANDS,-live);book_add("Animals sold",live);town_result(t);return;
        }
        if (does[pick]==3) { father=life.pen_seed[mate[pick]]; }
        else {
            if (!town_spend(g,stud_fee(kind,does[pick]==5),JOBFARMHANDS)) { continue; }
            book_rest("Breeding animals");father=market_beast(g->year,does[pick]==5?6:0);
        }
        life.pen_mate[n]=father;life.pen_due[n]=kind==1?1:kind==2?2:3;
        t[0]='\0';text_add(t,pen_names[life.pen_name[n]]);text_add(t,"'s babies come in ");text_add_int(t,life.pen_due[n]);text_add(t,life.pen_due[n]==1?" season.":" seasons.");town_result(t);
    }
}

/* the county fair's animal tent. Once a year, and only when you have one worth washing */
void animal_fair(struct game* g,int* ans) {
    struct event_info e;
    int n,best=-1,points,rival,prize,pick,sum=0;
    char text[EVENTTEXTLEN],a[60],b[60];
    const char* options[3];
    const char* judges[4]={ "a man who once saw a pig in France","the preacher, who's afraid of cows","two brothers who never agree","a very old woman with a very big stick" };
    for (n=0;n<PENS;n++) { if (pen_grown(n)&&!is_exotic(life.animal[n])&&(best<0||beast_points(&life.pen_seed[n])>beast_points(&life.pen_seed[best]))) { best=n; } }
    if (best<0||life.fair_year==g->year||rand_range(1,100)>38) { return; }
    life.fair_year=g->year;points=beast_points(&life.pen_seed[best]);
    rival=rand_range(38,62)+(g->year-1800)/8;prize=bigger(2,town_dollars(20+animal_table[life.animal[best]].cost));
    labor_event(&e,"The animal tent",GOLD);
    copy_string(text,"The county fair has a tent for the best animal. The judge is ");text_add(text,judges[g->year%4]);text_add(text,". ");
    text_add(text,pen_names[life.pen_name[best]]);text_add(text," the ");text_add(text,beast_word(best));text_add(text," would get about ");text_add_int(text,points);
    text_add(text," points. Somebody from over the ridge has one that gets about ");text_add_int(text,rival);text_add(text,". First prize is $");text_add_int(text,prize);text_add(text,".");
    copy_string(a,"Wash ");text_add(a,pen_names[life.pen_name[best]]);text_add(a,", -2% harvest");
    copy_string(b,"Give the judge a pie $");text_add_int(b,bigger(1,town_dollars(1)));
    options[0]=a;options[1]=b;options[2]="Stay home";
    pick=show_event(&e,text,options,3,ans);
    if (pick==3) { return; }
    if (pick==1) { labor.bonus-=2;sum=6; }
    else { n=bigger(1,town_dollars(1));g->money-=n;year_cost_add("Pie for the judge",n);town_pay(JOBSHOPKEEPERS,n);sum=rand_range(0,1)?14:-10; }
    copy_string(text,pen_names[life.pen_name[best]]);
    if (points+sum+rand_range(-8,8)>=rival) {
        life.ribbons++;g->money+=prize;town_pay(JOBSHOPKEEPERS,-prize);book_add("Fair prize",prize);
        text_add(text," won! $");text_add_int(text,prize);text_add(text," and a ribbon, which got eaten.");life.self.mood=smaller(100,life.self.mood+8);remember_home(text,GREEN);history_add(GREEN,text);
    } else { text_add(text,sum<0?" came last. The judge doesn't like pie, or you.":" came second. The one that won couldn't fit through the tent door.");remember_home(text,GRAY); }
}

#define ANSPEN 2
#define ANSBUY (ANSPEN+PENS)
#define ANSEXOTIC (ANSBUY+FARMKINDS)
#define ANSHORSE (ANSEXOTIC+1)      /* buy one, and the next one sells one */
#define ANSSELL (ANSHORSE+2)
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
        x=UILEFT+n*124;y=82;
        gfx_rect_fill(x,y,118,128,COLRGB(24,40,24));gfx_rect(x,y,118,128,life.pen_due[n]?GREEN:BROWN);
        for (now=0;now<118;now+=20) { gfx_vline(x+now,y+4,y+12,BROWN); }
        gfx_hline(x,x+117,y+7,BROWN);
        if (!kind) { gfx_draw_raw(x+22,y+58,"Empty pen",GRAY);continue; }
        draw_animal(x+41,y+18,3,kind);
        now=pen_meat(n,life.age[n]);grown=pen_meat(n,GROWSEASONS);
        copy_string(t,pen_names[life.pen_name[n]]);gfx_draw_raw(x+59-4*(int)my_strlen(t),y+50,t,WHITE);
        t[0]='\0';text_add(t,beast_word(n));text_add(t,", ");text_add_int(t,beast_points(&life.pen_seed[n]));gfx_draw_raw(x+59-4*(int)my_strlen(t),y+62,t,GOLD);
        gfx_rect_fill(x+9,y+76,100,6,BLACK);gfx_rect_fill(x+9,y+76,100*now/bigger(grown,1),6,now==grown?GREEN:ORANGE);
        t[0]='\0';text_add_int(t,now);text_add(t," of ");text_add_int(t,grown);text_add(t," meat");gfx_draw_raw(x+59-4*(int)my_strlen(t),y+86,t,WHITE);
        add_button(x+7,y+98,104,26,life.pen_due[n]?"Babies":"Look",ANSPEN+n,0,now==grown);
    }
    y=222;
    gfx_draw_big_string(UILEFT,y,"Buy an animal",2,GOLD);
    gfx_draw_raw(UILEFT+230,y+4,room?"The drover brings it to your farm.":"All your pens are full.",room?GRAY:ORANGE);
    y+=24;
    gfx_draw_raw(UILEFT+190,y,"Feed",GRAY);gfx_draw_raw(UILEFT+290,y,"Meat when grown",GRAY);gfx_draw_raw(UILEFT+430,y,"Would sell for",GRAY);
    for (n=1;n<=FARMKINDS;n++) {
        y=258+(n-1)*32;
        gfx_rect_fill(UILEFT,y,740,30,NAVY);
        draw_animal(UILEFT+8,y+2,3,n);
        gfx_draw_string(UILEFT+56,y+13,animal_table[n].name,WHITE);
        t[0]='\0';text_add(t,"$");text_add_int(t,animal_cost(n));gfx_draw_raw(UILEFT+120,y+13,t,GOLD);
        t[0]='\0';
        if (animal_feed(n)) { text_add(t,"$");text_add_int(t,animal_feed(n));text_add(t," a season"); } else { text_add(t,"Free"); }
        gfx_draw_raw(UILEFT+190,y+13,t,WHITE);
        grown=animal_meat(n,GROWSEASONS);
        t[0]='\0';text_add_int(t,grown);text_add(t," portions");gfx_draw_raw(UILEFT+290,y+13,t,WHITE);
        t[0]='\0';text_add(t,"$");text_add_int(t,meat_worth(g->year,grown));gfx_draw_raw(UILEFT+430,y+13,t,GREEN);
        add_tip(UILEFT,y,560,30,animal_table[n].name,animal_table[n].about);
        if (room&&g->money>=animal_cost(n)) { t[0]='\0';text_add(t,"Buy ");text_add(t,animal_table[n].name);add_button(UILEFT+580,y+1,156,28,t,ANSBUY+n-1,0,0); }
        else { gfx_draw_raw(UILEFT+590,y+13,room?"Can't afford it":"No room",GRAY); }
    }
    y=354;
    gfx_rect_fill(UILEFT,y,740,30,NAVY);draw_horse(UILEFT+8,y+2,3);
    t[0]='\0';text_add(t,"You own ");text_add_int(t,freight.horses);text_add(t,freight.horses==1?" horse":" horses");gfx_draw_string(UILEFT+56,y+6,t,GOLD);
    gfx_draw_raw(UILEFT+56,y+18,freight.team==TEAMHORSES?"2 pull the wagon. Up to 4 more plow: +1% crops each":"Every one past 2 plows for you: +1% crops, up to 4",WHITE);
    t[0]='\0';text_add(t,"Sell $");text_add_int(t,horse_price()*3/4);
    if (freight.horses>(freight.team==TEAMHORSES?2:0)) { add_button(UILEFT+478,y+1,98,28,t,ANSHORSE+1,0,0); }
    t[0]='\0';text_add(t,"Buy a horse $");text_add_int(t,horse_price());
    if (g->money>=horse_price()&&freight.horses<HORSEMOST) { add_button(UILEFT+580,y+1,156,28,t,ANSHORSE,0,0); } else { gfx_draw_raw(UILEFT+590,y+11,freight.horses<HORSEMOST?"Can't afford it":"The barn's full",GRAY); }
    y=386;
    gfx_rect_fill(UILEFT,y,740,30,NAVY);draw_animal(UILEFT+8,y+2,3,exotic_stock(g->year,0));
    gfx_draw_raw(UILEFT+56,y+11,"The animal dealer's in town. None of it is from around here.",WHITE);
    add_button(UILEFT+580,y+1,156,28,"Exotic animals",ANSEXOTIC,0,0);
    y=422;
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

/* a wagon full of things from somewhere else. It's six different ones every season */
void exotic_menu(struct game* g,int* ans) {
    int n,x,y,pick,kind,at;
    struct seed s;
    char t[300];
    town_note[0]='\0';
    for (;;) {
        gui_basic_utils(g->money,g->year);print_text("\n=== Exotic animals ===\n1-Back\n");
        if (gfx_ready()) {
            ui_screen("Exotic animals",GREEN);
            gfx_draw_raw(UILEFT,62,"There are six of them this season, and six others the next. They need a pen like anything else.",WHITE);
            gfx_draw_raw(UILEFT,76,"Nobody gets rich off an elephant, but people pay a penny to come and look.",GOLD);
        }
        for (n=0;n<EXOTICSTOCK;n++) {
            kind=exotic_stock(g->year,n);x=UILEFT+(n%3)*248;y=94+(n/3)*190;
            t[0]='\0';text_add_int(t,n+2);text_add(t,"-");text_add(t,animal_table[kind].name);text_add(t," $");text_add_int(t,animal_cost(kind));text_add(t,". ");text_add(t,animal_table[kind].about);text_add(t,"\n");print_text(t);
            if (!gfx_ready()) { continue; }
            gfx_rect_fill(x,y,242,184,NAVY);gfx_rect_fill(x+6,y+6,72,54,COLRGB(24,40,24));gfx_rect(x+6,y+6,72,54,BROWN);draw_animal(x+12,y+11,5,kind);
            gfx_draw_string(x+86,y+10,animal_table[kind].name,WHITE);
            t[0]='\0';text_add(t,"$");text_add_int(t,animal_cost(kind));gfx_draw_raw(x+86,y+26,t,GOLD);
            t[0]='\0';text_add(t,"Eats $");text_add_int(t,animal_feed(kind));text_add(t," a season");gfx_draw_raw(x+86,y+40,animal_feed(kind)?t:"Eats what it finds",GRAY);
            t[0]='\0';text_add_int(t,exotic_winter[kind-EXOTICFIRST]);text_add(t,"% die in a winter");gfx_draw_raw(x+86,y+52,t,exotic_winter[kind-EXOTICFIRST]>=40?RED:exotic_winter[kind-EXOTICFIRST]>=15?ORANGE:GREEN);
            gfx_draw_wrapped(x+8,y+72,28,animal_table[kind].about,WHITE);
            if (empty_pen()>=0&&g->money>=animal_cost(kind)) { copy_string(t,"Buy the ");animal_low(t,kind);add_button(x+8,y+148,226,30,t,n+2,0,0); }
            else { gfx_draw_raw(x+8,y+160,empty_pen()<0?"All your pens are full":"Can't afford it",GRAY); }
        }
        if (gfx_ready()) {
            t[0]='\0';
            for (n=0,at=0;n<PENS;n++) { if (is_exotic(life.animal[n])) { text_add(t,at++?", ":"You have ");text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n)); } }
            if (at) { text_add(t,". They bring in $");text_add_int(t,exotic_gate());text_add(t," a year from people looking."); }
            gfx_draw_wrapped(UILEFT,480,92,t,WHITE);gfx_draw_raw(UILEFT,508,town_note,CYAN);add_button(UILEFT,524,180,32,"Back",1,0,0);
        }
        pick=wait_for_pick("Which one? ",EXOTICSTOCK+1,ans);town_note[0]='\0';
        if (pick==1) { return; }
        kind=exotic_stock(g->year,pick-2);n=empty_pen();
        if (n<0) { town_result("All your pens are full.");continue; }
        if (!town_spend(g,animal_cost(kind),JOBSHOPKEEPERS)) { continue; }
        s=market_beast(g->year,0);fill_pen(n,kind,&s,rand_range(0,1));book_rest("Animals bought");
        life.self.mood=smaller(life.self.mood+5,100);standing_add(2);
        copy_string(t,"You own ");text_add(t,vowel_word(animal_table[kind].name));text_add(t," ");text_add(t,beast_word(n));text_add(t," now. It's called ");text_add(t,pen_names[life.pen_name[n]]);text_add(t,". Everybody came out to watch it walk home.");town_result(t);
    }
}

void animals_menu(struct game* g,int* ans) {
    int pick,n;
    struct seed buy;
    char t[200];
    town_note[0]='\0';
    for (;;) {
        gui_basic_utils(g->money,g->year);
        if (gfx_ready()) { gui_animals(g); }
        t[0]='\0';text_add(t,"\n=== Farm animals ===\nMeat sells for $");text_add_int(t,meat_price(g->year));text_add(t," a portion. Pantry: ");text_add_int(t,life.meat);text_add(t,"\n1-Back\n");print_text(t);
        for (n=0;n<PENS;n++) { print_int(ANSPEN+n);print_text("-Look: ");pen_text(t,n,g->year);print_text(t);print_text("\n"); }
        for (n=1;n<=FARMKINDS;n++) {
            t[0]='\0';text_add_int(t,ANSBUY+n-1);text_add(t,"-Buy ");text_add(t,animal_table[n].name);text_add(t," $");text_add_int(t,animal_cost(n));
            text_add(t,", feed $");text_add_int(t,animal_feed(n));text_add(t," a season, ");text_add_int(t,animal_meat(n,GROWSEASONS));text_add(t," portions when grown\n");print_text(t);
        }
        print_int(ANSEXOTIC);print_text("-Exotic animals\n");t[0]='\0';text_add(t,"You own ");text_add_int(t,freight.horses);text_add(t," horses. ");text_add_int(t,ANSHORSE);text_add(t,"-Buy a horse $");text_add_int(t,horse_price());text_add(t,", ");text_add_int(t,ANSHORSE+1);text_add(t,"-Sell a horse $");text_add_int(t,horse_price()*3/4);text_add(t,"\n");print_text(t);print_int(ANSSELL);print_text("-Sell all the meat, ");print_int(ANSSELLSOME);print_text("-Sell 5, ");print_int(ANSSAW);print_text("-Ice saw $6, ");print_int(ANSORCHARD);print_text("-Orange trees $80\n");
        pick=wait_for_pick("What do you do? ",ANSORCHARD,ans);
        if (pick==1) { return; }
        if (pick<ANSBUY) {
            n=pick-ANSPEN;
            if (!life.animal[n]) { town_result("That pen is empty.");continue; }
            pen_page(g,n,ans);
        } else if (pick==ANSEXOTIC) { exotic_menu(g,ans);
        } else if (pick==ANSHORSE) {
            if (freight.horses>=HORSEMOST) { town_result("The barn's full of horses.");continue; }
            if (!town_spend(g,horse_price(),JOBFARMHANDS)) { continue; }
            horses_add(1);book_rest("Horses");copy_string(t,"You own ");text_add_int(t,freight.horses);text_add(t,freight.horses==1?" horse now.":" horses now.");town_result(t);
        } else if (pick==ANSHORSE+1) {
            if (freight.horses<=(freight.team==TEAMHORSES?2:0)) { town_result(freight.horses?"Those two pull your wagon. Get another team at Shipping first.":"You don't have any horses.");continue; }
            horses_add(-1);earn(g,horse_price()*3/4,"Sold a horse");book_rest("Horses");
        } else if (pick<ANSSELL) {
            n=empty_pen();
            if (n<0) { town_result("All your pens are full.");continue; }
            if (!town_spend(g,animal_cost(pick-ANSBUY+1),JOBFARMHANDS)) { continue; }
            buy=market_beast(g->year,0);fill_pen(n,pick-ANSBUY+1,&buy,rand_range(1,100)<=60);book_rest("Animals bought");
            t[0]='\0';text_add(t,"You bought ");text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n));text_add(t," for $");text_add_int(t,animal_cost(life.animal[n]));text_add(t,". It's in a pen.");town_result(t);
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
