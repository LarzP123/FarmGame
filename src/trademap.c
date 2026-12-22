#ifndef TRADEMAP
#define TRADEMAP

/*
Supply & demand on the map. The country is split in 16 parts. Every part makes some of a good and uses some of it, and
merchants haul it from where it's cheap to where it's dear for as long as the difference pays for the trip.
- What a part makes goes by how many people live there that year, what they're good at making, and for crops the rain.
- What it uses goes by its people, and by who makes things out of it: cotton goes where the mills are.
- A trip costs by the mile. It's a lot less by river or sea, it gets cheaper as boats and railroads get here, and a
  border with the Confederacy doubles it.
- Cuba, Canada, Mexico and Europe trade too. The tariff goes on top of whatever gets sold into the country, and an
  embargo or a war stops the ships.
- The price around the country averages out to what the good goes for back east, so the map never changes your prices. It
  shows where they come from.
*/

#define PLACES 21
#define PLACECUBA 16
#define PLACEPACIFIC 17
#define PLACECANADA 18
#define PLACEMEXICO 19
#define PLACEEUROPE 20
#define OCEANMILES 170    /* Europe is way off the map, so it counts as this many dots away from every port */
#define PLACEUNITS 4000 /* everything the country uses, cut up in this many pieces */
#define HAULSIZE 8      /* pieces a merchant hauls at a time */
#define HAULS 900
#define BARHIGH 58      /* pixels for the tallest bar */
#define MAPICONS 408    /* where the pictures under the map start */
#define MAPICONWIDE 26
#define FARMCAP 3000    /* thousands of people. Past that a part of the country fills up with cities instead of farms */

struct place {
    const char* name;
    int x;
    int y;
    int area;       /* for the rain */
    int people[4];  /* thousands in 1800, 1840, 1880 and 1920 */
    int water;      /* 1 on the sea, 2 on the rivers, 3 both, 4 on the lakes, which a canal joins to both in 1825 */
    int south;
};

/* Begin comma spacing override so lots of rows fit on a line */
const struct place places[PLACES]={
    { "New England",378,84,SECNEWENGLAND, { 1233,2235,4010,7401 },1,0 },
    { "New York",350,98,SECMIDDLE, { 800,2802,6214,13541 },1,0 },
    { "Pennsylvania",336,124,SECMIDDLE, { 1008,2272,5364,10393 },1,0 },
    { "Virginia",334,157,SECUPPER, { 1358,1993,2912,4868 },1,1 },
    { "Georgia and the Carolinas",313,196,SECDEEP, { 508,1340,2810,5548 },1,1 },
    { "Kentucky and Tennessee",287,170,SECUPPER, { 327,1609,3190,4754 },2,1 },
    { "Ohio Valley",300,136,SECNORTHWEST, { 50,2205,5176,8689 },2,0 },
    { "Great Lakes",270,97,SECNORTHWEST, { 5,350,4500,9500 },4,0 },
    { "Upper Mississippi",246,132,SECNORTHWEST, { 3,520,3200,5400 },2,0 },
    { "Missouri and Arkansas",238,172,SECUPPER, { 5,481,2970,5156 },2,1 },
    { "Gulf Coast",258,220,SECDEEP, { 60,1319,3333,5937 },3,1 },
    { "Texas",203,222,SECDEEP, { 3,60,1650,6691 },1,1 },
    { "Great Plains",190,128,SECPLAINS, { 0,1,1580,4344 },0,0 },
    { "Rocky Mountains",135,140,SECWEST, { 0,1,250,2200 },0,0 },
    { "California",52,160,SECWEST, { 1,5,870,3450 },1,0 },
    { "Oregon and Washington",64,72,SECWEST, { 0,1,300,2700 },1,0 },
    { "Cuba",372,298,SECDEEP, { 400,1008,1632,2889 },1,0 },
    { "British Columbia",66,20,SECWEST, { 0,1,50,525 },1,0 },
    { "Ontario and Quebec",322,64,SECNEWENGLAND, { 300,1500,3300,5300 },4,0 },
    { "Northern Mexico",150,262,SECWEST, { 600,900,1800,3200 },0,0 },
    { "Europe",397,166,SECNEWENGLAND, { 1800,4500,9000,9000 },1,0 } /* only the merchants who trade over here */
};
/* End comma spacing override */

/* how good every part of the country is at making a good, 0 to 9 */
const char* place_makes[GOODCOUNT]={
    /* Corn */ "124547949834701021381",
    /* Beans */ "343333373222345331481",
    /* Squash */ "444444555444425322461",
    /* Potatoes */ "785312484211453614825",
    /* Wheat */ "046413766503936803832",
    /* Tomatoes */ "246543533333118141372",
    /* Cotton */ "000195000399001010020",
    /* Peanuts */ "000982000134000020020",
    /* Pumpkins */ "455323767311313221531",
    /* Tobacco */ "202959410300000090230",
    /* Milk */ "896323696422334522824",
    /* Fish */ "954631152163015959524",
    /* Timber */ "655464393462034929922",
    /* Coal */ "009614605211130106118",
    /* Iron */ "138222491330020021337",
    /* Wool */ "654213764416395502635",
    /* Flour */ "266413669613624501633",
    /* Bread */ "555555555555555555555",
    /* Pie */ "555555555555555555555",
    /* Whiskey */ "238319616300001011725",
    /* Clothes */ "898332433311112111529",
    /* Furniture */ "465533694311112321525",
    /* Tools */ "968211765311112211418",
    /* Cigars */ "498552432321002090332",
    /* Canned */ "467411446221219618413",
    /* Brittle */ "134863222232001030131",
    /* Steel */ "239121883100031000309"
};
/* what a good gets made into, so it's wanted where that gets made */
const int place_uses[GOODCOUNT]={ 19,NOGOOD,NOGOOD,NOGOOD,16,24,20,25,NOGOOD,23,NOGOOD,NOGOOD,21,26,26,20,17,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,22 };

int map_good=0;                         /* the good on the map */
int place_made[PLACES],place_used[PLACES],place_price[PLACES],place_moved[PLACES][PLACES];
int place_here[PLACES];                 /* 1 once enough people live there */
int trade_rate=30;                      /* cents to haul a load one dot on the map over land */
int trade_base=50;
int trade_grid[MAPW/8+3][MAPH/8+3];     /* the price in percent of back east's, every 8 dots */
#define TRADESHADES 7
const unsigned int trade_shades[TRADESHADES]={ COLRGB(20,110,50),COLRGB(60,130,55),COLRGB(110,145,60),COLRGB(165,150,60),COLRGB(185,120,50),COLRGB(180,80,45),COLRGB(150,40,40) };

int place_people(int place,int year) {
    int step=smaller((year-1800)/40,2),from=1800+40*step;
    const int *people=places[place].people;
    return people[step]+(people[step+1]-people[step])*keep_between(year-from,0,40)/40;
}

int map_distance(int x_0,int y_0,int x_1,int y_1) { return root((x_1-x_0)*(x_1-x_0)+(y_1-y_0)*(y_1-y_0)); }

/* which country a part of the map trades with, 0 for the US */
int place_country(int n) {
    switch (n) {
        case PLACECUBA: { return (nation.cuba==2)?0:1; }
        case PLACEPACIFIC: case PLACECANADA: { return american_canada()?0:2; }
        case PLACEMEXICO: { return 3; }
        case PLACEEUROPE: { return 4; }
    }
    return 0;
}

/* in percent of the price. The country charges the tariff on what comes in, and other countries charge a little too */
int border_tax(int from,int to) {
    int a=place_country(from),b=place_country(to);
    if (a==b) { return 0; }
    if (nation.embargo>0&&(a==0||b==0)) { return 400; }
    if ((a+b==2&&war_going(CBRITAIN)>=0)||((a==3||b==3)&&(war_going(CMEXICO)>=0||war_going(CMEXICO2)>=0))) { return 400; }
    return (b==0)?nation.tariff:8;
}

/* dollars to haul a load from one part of the country to another */
int haul_cost(int from,int to,int year) {
    int cost=map_distance(places[from].x,places[from].y,places[to].x,places[to].y)*trade_rate,a=places[from].water,b=places[to].water;
    if (a==4) { a=(year>=1825)?7:4; }
    if (b==4) { b=(year>=1825)?7:4; }
    if (from==PLACEEUROPE||to==PLACEEUROPE) { cost=(OCEANMILES+((a&b)?0:120))*trade_rate; }
    if (a&b) { cost=cost*45/100; }
    if (count_owned(OWNERSOUTH)>0&&places[from].south!=places[to].south) { cost*=2; }
    cost+=trade_base*border_tax(from,to);
    return bigger(cost/100,1);
}

int place_cost(int place,int stock) { return keep_between(trade_base*place_used[place]/bigger(stock,1),trade_base/4+1,trade_base*4); }

/* works out who makes a good, who uses it, and hauls it around until no trip pays */
void trade_solve(int thing,int year) {
    int stock[PLACES],n,i,size,load=1,made=0,used=0,people,weight,good=is_machine(thing)?GOODTOOLS:thing,from=0,to=0,best,gain,trips;
    trade_base=bigger(is_machine(thing)?machine_normal_price(thing-GOODCOUNT):world_price(thing),2);
    trade_rate=bigger(at_level(30,world_level)*cheapest_route(year)/bigger(cheapest_route(1800),1),1);
    for (n=0;n<PLACES;n++) {
        people=place_people(n,year);
        place_here[n]=people>=20;
        if (!place_here[n]) { people=0; }
        weight=is_machine(thing)?2+place_makes[GOODCORN][n]-'0'+place_makes[GOODWHEAT][n]-'0':place_uses[thing]==NOGOOD?6:2+place_makes[place_uses[thing]][n]-'0';
        place_used[n]=people*weight/8;
        if (!is_machine(thing)&&good_table[thing].is_crop) {
            people=smaller(people,FARMCAP)+bigger(people-FARMCAP,0)/8;
            people=people*keep_between(weather.rain[places[n].area],40,130)/100;
        }
        place_made[n]=people*(place_makes[good][n]-'0')/8;
        made+=place_made[n];used+=place_used[n];
        for (i=0;i<PLACES;i++) { place_moved[n][i]=0; }
    }
    for (n=0;n<PLACES;n++) {
        place_made[n]=place_made[n]*100/bigger(made*100/PLACEUNITS,1);
        place_used[n]=place_used[n]*100/bigger(used*100/PLACEUNITS,1);
        stock[n]=place_made[n];
    }
    for (trips=0;trips<HAULS;trips++) {
        best=0;
        for (n=0;n<PLACES;n++) {
            if (stock[n]<=1) { continue; }
            for (i=0;i<PLACES;i++) {
                if (i==n||place_used[i]<=0) { continue; }
                size=smaller(smaller(HAULSIZE,place_used[i]/4+1),stock[n]-1);
                /* what it goes for once the load is there, so nobody hauls it right back */
                gain=place_cost(i,stock[i]+size)-place_cost(n,stock[n]-size)-haul_cost(n,i,year);
                if (gain>best) { best=gain;from=n;to=i;load=size; }
            }
        }
        if (best<=0) { break; }
        stock[from]-=load;stock[to]+=load;place_moved[from][to]+=load;
    }
    for (n=0;n<PLACES;n++) {
        place_price[n]=place_cost(n,stock[n]);
        for (i=0;i<n;i++) {
            load=smaller(place_moved[n][i],place_moved[i][n]);
            place_moved[n][i]-=load;place_moved[i][n]-=load;
        }
    }
}

/* what it would cost at every spot: the cheapest part of the country to haul it from */
void trade_surface() {
    int i,j,n,price;
    for (i=0;i<MAPW/8+3;i++) {
        for (j=0;j<MAPH/8+3;j++) {
            price=trade_base*4;
            for (n=0;n<PLACES;n++) {
                if (place_here[n]&&n!=PLACEEUROPE) { price=smaller(price,place_price[n]+map_distance(i*8,j*8,places[n].x,places[n].y)*trade_rate/100); }
            }
            trade_grid[i][j]=price*100/trade_base;
        }
    }
}

int trade_shade(int percent) { return percent<65?0:percent<80?1:percent<95?2:percent<110?3:percent<135?4:percent<180?5:6; }

unsigned int trade_overlay(int x,int y) {
    int i=x/8,j=y/8,a=x%8,b=y%8;
    return trade_shades[trade_shade(((trade_grid[i][j]*(8-a)+trade_grid[i+1][j]*a)*(8-b)+(trade_grid[i][j+1]*(8-a)+trade_grid[i+1][j+1]*a)*b)/64)];
}

/* a bar with a side and a top, so it stands up off the map */
void trade_bar(int x,int y,int high,unsigned int color,unsigned int side) {
    int n;
    if (high<=0) { return; }
    gfx_rect_fill(x-1,y-high-1,9,high+2,BLACK);
    gfx_rect_fill(x,y-high,7,high,color);
    for (n=0;n<3;n++) { gfx_vline(x+7+n,y-high-n,y-1-n,side);gfx_hline(x+n,x+7+n,y-high-n,WHITE); }
}

void place_text(char* text,int place,int thing,int year) {
    int n,from=-1,to=-1;
    text[0]='\0';
    text_add(text,"Makes ");text_add_int(text,place_made[place]*100/PLACEUNITS);text_add(text,"% of all of it and uses ");
    text_add_int(text,place_used[place]*100/PLACEUNITS);text_add(text,"%. It costs about $");text_add_int(text,place_price[place]);
    text_add(text,is_machine(thing)?".":" a load.");
    for (n=0;n<PLACES;n++) {
        if (place_moved[n][place]>0&&(from<0||place_moved[n][place]>place_moved[from][place])) { from=n; }
        if (place_moved[place][n]>0&&(to<0||place_moved[place][n]>place_moved[place][to])) { to=n; }
    }
    if (from>=0) { text_add(text," Most of what it buys comes from ");text_add(text,places[from].name);text_add(text,", $");text_add_int(text,haul_cost(from,place,year));text_add(text," to haul."); }
    else if (to>=0) { text_add(text," Most of what it sells goes to ");text_add(text,places[to].name);text_add(text,", $");text_add_int(text,haul_cost(place,to,year));text_add(text," to haul."); }
}

#define TRADEARROWS 8
void trade_arrow(int from,int to,int amount,unsigned int color) {
    int path[6],wide=1+smaller(amount*100/PLACEUNITS/3,3),k;
    path[0]=GRAPHLEFT+places[from].x;path[1]=GRAPHTOP+places[from].y+3;
    path[4]=GRAPHLEFT+places[to].x;path[5]=GRAPHTOP+places[to].y+3;
    path[2]=(path[0]+path[4])/2+(path[5]-path[1])/5;path[3]=(path[1]+path[5])/2-(path[4]-path[0])/5;
    for (k=0;k<6;k++) { path[k]++; }
    curvy_arrow(path,3,BLACK);
    for (k=0;k<6;k++) { path[k]--; }
    for (k=0;k<wide;k++) { curvy_arrow(path,3,color);path[1]++;path[3]++;path[5]++; }
}

/* white is hauled around the country, and gold is trade with another one. Every other country gets its biggest one */
void trade_arrows() {
    int drawn[PLACES][PLACES],count,n,i,from=0,to=0,best,abroad;
    mem_set(drawn,0,sizeof(drawn));
    for (count=0;count<TRADEARROWS+5;count++) {
        abroad=count-TRADEARROWS+PLACECUBA;
        best=(count<TRADEARROWS)?PLACEUNITS/100:0;
        i=0;
        for (n=0;n<PLACES;n++) {
            for (i=0;i<PLACES;i++) {
                if (drawn[n][i]||place_moved[n][i]<=best||(count>=TRADEARROWS&&n!=abroad&&i!=abroad)) { continue; }
                best=place_moved[n][i];from=n;to=i;
            }
        }
        if (best<=0||(count<TRADEARROWS&&best<=PLACEUNITS/100)) { continue; }
        drawn[from][to]=1;
        trade_arrow(from,to,best,place_country(from)!=place_country(to)?GOLD:WHITE);
    }
}

/* how much gets sold to other countries and bought from them, in pieces */
void trade_abroad(int* out,int* in) {
    int n,i;
    *out=*in=0;
    for (n=0;n<PLACES;n++) {
        for (i=0;i<PLACES;i++) {
            if (!place_country(n)&&place_country(i)) { *out+=place_moved[n][i]; }
            if (place_country(n)&&!place_country(i)) { *in+=place_moved[n][i]; }
        }
    }
}

/* the pictures under the map, two rows of 16 */
void trade_icons(struct county* county) {
    int thing,x,y;
    char text[TIPTEXT];
    for (thing=0;thing<THINGCOUNT;thing++) {
        x=GRAPHLEFT+(thing%16)*MAPICONWIDE;y=MAPICONS+(thing/16)*MAPICONWIDE;
        add_hitbox(x,y,MAPICONWIDE-2,MAPICONWIDE-2,icon_code(thing));
        gfx_rect_fill(x,y,MAPICONWIDE-2,MAPICONWIDE-2,(thing==map_good)?COLRGB(70,64,20):COLRGB(16,20,44));
        gfx_rect(x,y,MAPICONWIDE-2,MAPICONWIDE-2,(thing==map_good)?YELLOW:NAVY);
        draw_icon(thing,x+2,y+2,2,0);
        thing_text(text,county,thing);
        add_tip(x,y,MAPICONWIDE-2,MAPICONWIDE-2,thing_name(thing),text);
    }
}

void trade_summary(char* text,int year) {
    int n,maker=0,user=0,cheap=-1,dear=-1,out,in,made=0,used=0;
    for (n=0;n<PLACES;n++) {
        if (!place_here[n]) { continue; }
        if (place_made[n]>place_made[maker]) { maker=n; }
        if (place_used[n]>place_used[user]) { user=n; }
        if (cheap<0||place_price[n]<place_price[cheap]) { cheap=n; }
        if (dear<0||place_price[n]>place_price[dear]) { dear=n; }
    }
    trade_abroad(&out,&in);
    for (n=0;n<PLACES;n++) { if (!place_country(n)) { made+=place_made[n];used+=place_used[n]; } }
    text[0]='\0';
    if (nation.embargo>0) { text_add(text,"The embargo stopped trade with other countries. "); }
    else if (out>in) { text_add(text,"The country sells ");text_add_int(text,smaller(out*100/bigger(made,1),100));text_add(text,"% of what it makes abroad. "); }
    else if (in>0) { text_add(text,"The country buys ");text_add_int(text,smaller(in*100/bigger(used,1),100));text_add(text,"% of what it uses from abroad, with a ");text_add_int(text,nation.tariff);text_add(text,"% tariff. "); }
    text_add(text,places[maker].name);text_add(text," makes the most and ");text_add(text,places[user].name);text_add(text," uses the most. It costs $");
    text_add_int(text,place_price[cheap]);text_add(text," in ");text_add(text,places[cheap].name);text_add(text," and $");
    text_add_int(text,place_price[dear]);text_add(text," in ");text_add(text,places[dear].name);
    text_add(text,". Hauling a load 500 miles over land costs about $");text_add_int(text,bigger(trade_rate*75/100,1));
    text_add(text,", and less than half that by water.");
}

void gui_trade_map(int year) {
    int n,x,y,most=1,thing=keep_between(map_good,0,THINGCOUNT-1);
    char text[TIPTEXT*2];
    map_good=thing;
    if (guess_market==NULL) { return; }
    trade_solve(thing,year);trade_surface();
    text[0]='\0';text_add(text,tr(thing_name(thing)));text_add(text,": who has it and what it costs");
    gfx_draw_raw(GRAPHLEFT,69,text,GOLD);
    map_draw(year,3);
    trade_arrows();
    for (n=0;n<PLACES;n++) { most=bigger(most,bigger(place_made[n],place_used[n])); }
    for (n=0;n<PLACES;n++) {
        if (!place_here[n]) { continue; }
        x=GRAPHLEFT+places[n].x;y=GRAPHTOP+places[n].y;
        trade_bar(x-11,y,place_made[n]*BARHIGH/most,ORANGE,COLRGB(150,80,0));
        trade_bar(x+1,y,place_used[n]*BARHIGH/most,CYAN,COLRGB(0,110,130));
        text[0]='$';int_to_str(place_price[n],text+1);
        map_label(x-4*(int)my_strlen(text),y+3,text,WHITE,BLACK);
        place_text(text,n,thing,year);
        add_tip(x-16,y-BARHIGH/2,34,BARHIGH/2+14,places[n].name,text);
    }
    y=GRAPHTOP+MAPH;
    if (thing>=0) { gfx_draw_raw(GRAPHLEFT+places[PLACEEUROPE].x-26,GRAPHTOP+places[PLACEEUROPE].y+18,"Europe",GOLD); }
    x=legend_item(GRAPHLEFT,y+1,ORANGE,"Supply");x=legend_item(x,y+1,CYAN,"Demand");
    x=gfx_draw_raw(x,y+1,"Cheap ",GRAY);
    for (n=0;n<TRADESHADES;n++) { gfx_rect_fill(x+n*14,y,14,9,trade_shades[n]); }
    x=gfx_draw_raw(x+TRADESHADES*14+6,y+1,"Dear",GRAY);
    trade_icons(&guess_market->county);
    trade_summary(text,year);
    y=gfx_draw_wrapped(GRAPHLEFT,MAPICONS+2*MAPICONWIDE+6,52,text,WHITE)+3;
    if (!is_machine(thing)&&guess_market->county.have[thing]&&!watching) {
        text[0]='\0';text_add(text,"Your town, the *, pays $");text_add_int(text,guess_market->county.price[thing]);text_add(text,".");
        gfx_draw_raw(GRAPHLEFT,y,text,GOLD);
    }
}

void print_trade_map(int year) {
    char text[TIPTEXT*2];
    int n;
    if (guess_market==NULL) { return; }
    trade_solve(map_good,year);
    print_text(thing_name(map_good));print_text("\n");
    for (n=0;n<PLACES;n++) {
        if (!place_here[n]) { continue; }
        text[0]='\0';text_add(text,places[n].name);text_add(text,": ");print_text(text);
        place_text(text,n,map_good,year);print_text(text);print_text("\n");
    }
    print_text("Type 100 for the first good, 101 for the next and so on.\n");
}

#endif
